#include <xc.h>
#include "main.h"
#include "clcd.h"
#include "timers.h"
#include "washine_machine_function.h"
#include "digital_keypad.h"

// Array of Washing Programs - Displayed on LCD
char *programs[] = {"Daily", "Heavy", "Delicates", "Whites", "Bed sheet", "Rinse+Dry", "Dry only"};
unsigned char prog_idx = 0; // Current selected program index (0 to 6)

// Array of Water Levels - Displayed on LCD
char *levels[] = {"Auto", "Low", "Medium", "High", "Max"};
unsigned char level_idx = 0; // Current selected water level index (0 to 4)

unsigned char phase = 0; // Current washing phase: 0 = Wash, 1 = Rinse, 2 = Spin
unsigned char printed = 0; // Flag to check if screen is already printed (0 = Not printed, 1 = Printed)
unsigned int total_sec = 48; // Remaining time in seconds for washing (Default 48 sec)
unsigned int start_sec = 48; // Starting time, used for reference
unsigned char g_key = 0; // Global key value 
unsigned char running = 0; // Machine running status: 0 = Stopped, 1 = Running
unsigned char time_opt = 0; // Reserved for time option 
unsigned char door_open_flag = 0; // Door status: 0 = Closed, 1 = Open
unsigned char complete_wait = 0; // Counter for completion buzzer beep duration

unsigned int key_wait = 0; // Debounce counter to avoid fast repeated key press
unsigned int switch_hold = 0; // Counter to measure how long SW4 is held (for Long Press detection)

// Function to check if key press is valid (Debounce handling)
// Returns 1 only if key_wait has expired, otherwise returns 0
unsigned char key_ok(void)
{
    if(key_wait == 0) // If waiting time is over
    {
        key_wait = 2000; // Set wait time to block next immediate key press
        return 1; // Valid key press
    }
    return 0; // Ignore key press (too fast / bounce)
}

// Function to detect SW4 Short Press vs Long Press
// Returns: 0 = No Press, 1 = Short Press (Release), 2 = Long Press (Hold)
unsigned char switch_pressed(unsigned char key)
{
    if(key == SW4) // If SW4 is currently pressed
    {
        switch_hold++; // Increment hold counter while pressed
        if(switch_hold == 30000) 
            return 2; // Long Press detected (held for long time)

        return 0; // Still holding, wait for release or long press
    }
    else // SW4 is released
    {
        // If it was held for a short time (more than 10, less than 30000), it is a Short Press
        if(switch_hold > 10 && switch_hold < 30000)
        {
            switch_hold = 0; // Reset counter
            return 1; // Short Press
        }
        switch_hold = 0; // Reset counter
        return 0; 
    }
}

// Function to clear all 4 lines of LCD (16 characters each)
void clear_screen(void)
{
    clcd_print("                ", LINE1(0)); // Clear Line 1
    clcd_print("                ", LINE2(0)); // Clear Line 2
    clcd_print("                ", LINE3(0)); // Clear Line 3
    clcd_print("                ", LINE4(0)); // Clear Line 4
    printed = 0; // Reset printed flag, so next screen will print
}

// Menu 0: Power On / Welcome Screen
void power_on_screen(void)
{
    if(printed == 0) // Print only once, not in every loop
    {
        clear_screen();
        printed = 1; // Mark as printed
        clcd_print("Washing Machine", LINE1(0));
        clcd_print("Press Key 5", LINE2(0));
        clcd_print("To Power ON", LINE3(0));
    }
}

// Menu 1: Washing Program Selection Screen
void washing_program_display(unsigned char key)
{
    if(printed == 0) // Print screen only once
    {
        clear_screen();
        printed = 1;
        clcd_print("WASHING PROGRAM", LINE1(0));
        clcd_print("*", LINE2(0)); // Cursor for selected program
        // Show current program and next 2 programs (Scrolling list)
        clcd_print(programs[prog_idx], LINE2(1));
        clcd_print(programs[(prog_idx + 1) % 7], LINE3(1)); // % 7 for wrap-around
        clcd_print(programs[(prog_idx + 2) % 7], LINE4(1));
    }
    unsigned char res = switch_pressed(key); // Check SW4 press type

    if(res == 1) // Short Press - Move to next program
    {
        prog_idx++;
        if(prog_idx >= 7) 
            prog_idx = 0; // Wrap around to first program
        printed = 0; // Re-print screen with new selection
    }
    if(res == 2) // Long Press - Confirm selection and go to next menu
    {
        menu = 2; // Go to Water Level Menu
        printed = 0;
        switch_hold = 0; // Reset hold counter
    }
}

// Menu 2: Water Level Selection Screen
void water_level_check(unsigned char key)
{
    if(printed == 0)
    {
        clear_screen();
        printed = 1;
        clcd_print("WATER LEVEL:", LINE1(0));
        clcd_print("*", LINE2(0));
        // Show current level and next 2 levels (Scrolling list)
        clcd_print(levels[level_idx], LINE2(1));
        clcd_print(levels[(level_idx + 1) % 5], LINE3(1)); // % 5 for wrap-around
        clcd_print(levels[(level_idx + 2) % 5], LINE4(1));
    }
    unsigned char res = switch_pressed(key);

    if(res == 1) // Short Press - Move to next water level
    {
        level_idx++;
        if(level_idx >= 5) 
            level_idx = 0; // Wrap around
        printed = 0; // Re-print
    }
    if(res == 2) // Long Press - Confirm and go to Run Menu
    {
        menu = 4; // Go to Run Program Menu (Menu 3 - Set Time is skipped)
        printed = 0;
        switch_hold = 0;
    }
}

// Menu 3: Set Time 
void set_time(void)
{
    (void)g_key; // Avoid unused variable warning
}

// Menu 4: Main Run Program - Start / Pause / Stop / Countdown
void run_program(unsigned char key)
{
    // STATE 1: Machine NOT running - Show Start Screen
    if(running == 0 && printed == 0)
    {
        clear_screen();
        printed = 1;
        clcd_print("Press Switch", LINE1(0));
        clcd_print("SW5: START", LINE2(0));
        clcd_print("SW6: STOP", LINE3(0));
        clcd_print("Program: ", LINE4(0));
        clcd_print(programs[prog_idx], LINE4(9)); // Show selected program
        return;
    }

    // STATE 2: Press SW5 to START washing
    if(running == 0 && key == SW5 && key_ok() == 1)
    {
        running = 1; // Set running flag
        total_sec = 48; // Reset timer to 48 seconds
        phase = 0; // Start from Wash phase
        printed = 0; // Re-print running screen
        FAN = 1; // Turn ON Fan / Motor
        return;
    }

    // STATE 3: Press SW6 to go BACK to Program Selection
    if(running == 0 && key == SW6 && key_ok() == 1)
    {
        menu = 1; // Go back to Menu 1
        printed = 0;
        return;
    }

    // STATE 4: Machine is RUNNING
    if(running == 1)
    {
        // Print Running Screen only once (or when phase changes)
        if(printed == 0)
        {
            clear_screen();
            printed = 1;
            // Show current phase: Wash / Rinse / Spin
            if(phase == 0) 
                clcd_print("Function: Wash", LINE1(0));
            else if(phase == 1) 
                clcd_print("Function: Rinse", LINE1(0));
            else 
                clcd_print("Function: Spin", LINE1(0));
            clcd_print("Program: ", LINE2(0));
            clcd_print(programs[prog_idx], LINE2(9));
            clcd_print("TIME", LINE3(0));
            clcd_print("6: PAUSE", LINE4(0));
        }

        // Every 1 Second (flag set by Timer0 ISR)
        if(one_sec == 1)
        {
            one_sec = 0; // Clear 1 second flag
            if(total_sec > 0) 
                total_sec--; // Decrement countdown

            // Convert total_sec to MM:SS format and display on LCD
            unsigned char min = (unsigned char)(total_sec / 60);
            unsigned char sec = (unsigned char)(total_sec % 60);
            clcd_putch('0' + min / 10, LINE3(6)); // Tens digit of Minute
            clcd_putch('0' + min % 10, LINE3(7)); // Ones digit of Minute
            clcd_putch(':', LINE3(8)); // Colon separator
            clcd_putch('0' + sec / 10, LINE3(9)); // Tens digit of Second
            clcd_putch('0' + sec % 10, LINE3(10)); // Ones digit of Second

            // Phase Change Logic: Wash (48->28) -> Rinse (28->13) -> Spin (13->0)
            if(total_sec == 28 && phase == 0) 
            { 
                phase = 1; 
                printed = 0; 
            }
            if(total_sec == 13 && phase == 1) 
            { 
                phase = 2; 
                printed = 0; 
            }
        }

        // Press SW6 to PAUSE / STOP running program
        if(key == SW6 && key_ok() == 1)
        {
            FAN = 0; // Turn OFF Motor
            running = 0; // Stop running
            printed = 0; // Re-print Start Screen
            return;
        }

        // STATE 5: Time Finished - Program Completed
        if(total_sec == 0)
        {
            FAN = 0; // Turn OFF Motor
            running = 0; // Stop running
            if(printed == 1) // Show completion screen once
            {
                clear_screen();
                printed = 1;
                complete_wait = 0; // Reset buzzer counter
                BUZZER = 1; // Turn ON Buzzer
                clcd_print("Program completed", LINE1(0));
                clcd_print("Remove clothes", LINE2(0));
            }
            // Beep Buzzer for 6 seconds (toggle every 1 sec)
            if(one_sec == 1)
            {
                one_sec = 0;
                BUZZER = !BUZZER; // Toggle Buzzer for beep effect
                complete_wait++;
                if(complete_wait >= 6) // After 6 seconds
                {
                    BUZZER = 0; // Turn OFF Buzzer
                    menu = 1; // Go back to Program Selection
                    printed = 0;
                    complete_wait = 0;
                }
            }
            return;
        }
    }
}

// Menu 5: Door Open Warning Screen
void door_status_check(void)
{
    if(printed == 0) // Print warning only once
    {
        clear_screen();
        printed = 1;
        clcd_print("Door is Open", LINE1(0));
        clcd_print("Please close it!", LINE2(0));
    }
    // Beep Buzzer every 1 second while door is open
    if(one_sec == 1)
    {
        one_sec = 0;
        BUZZER = !BUZZER; // Toggle Buzzer
    }
    FAN = 0; // Keep Motor OFF while door is open (Safety)
}
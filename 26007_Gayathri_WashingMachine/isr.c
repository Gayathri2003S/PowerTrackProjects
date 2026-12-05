#include <xc.h>
#include "main.h"
#include "timers.h"
#include "washine_machine_function.h"
#include "clcd.h"
#include "digital_keypad.h"


volatile unsigned int timer_count = 0; 

void __interrupt() isr(void)
{
    // -----------------------------------------
    // EXTERNAL INTERRUPT - Door Sensor / Switch
    // Triggered when door is opened or closed
    // -----------------------------------------
    if(INTF == 1) // Check if External Interrupt Flag is set
    {
        INTF = 0; // Clear the interrupt flag, otherwise ISR will run again and again

        // CASE 1: Door is currently CLOSED and machine is RUNNING in menu 4
        // User opens the door
        if(door_open_flag == 0 && menu == 4 && running == 1)
        {
            door_open_flag = 1; // Set door open flag to 1 (Door is now open)
            FAN = 0;            // Turn OFF Fan / Motor for safety
            menu = 5;           // Move to Menu 5 - Door Open / Pause Screen
            printed = 0;        // Reset printed flag, so new screen will print once
        }
        // CASE 2: Door is currently OPEN and in menu 5
        // User closes the door
        else if(door_open_flag == 1 && menu == 5)
        {
            door_open_flag = 0; // Clear door open flag (Door is now closed)
            BUZZER = 0;         // Turn OFF Buzzer (stop door open alarm)
            FAN = 1;            // Turn ON Fan / Resume Motor
            menu = 4;           // Go back to Menu 4 - Running Screen
            printed = 0;        // Reset printed flag, so running screen will print again
        }
    }

    // -----------------------------------------
    // TIMER0 INTERRUPT - For 1 Second Timing
    // Used to generate 1 second delay for countdown
    // -----------------------------------------
    if(TMR0IF == 1) // Check if Timer0 Overflow Flag is set
    {
        TMR0IF = 0; // Clear Timer0 interrupt flag
        TMR0 = 6;   // Reload Timer0 value for next overflow (to get exact timing)

        timer_count++; // Increment counter on every Timer0 overflow

        // 77 overflows 
        if(timer_count >= 77)
        {
            timer_count = 0; // Reset counter for next 1 second
            one_sec = 1;     // Set 1 second flag 
        }
    }
}
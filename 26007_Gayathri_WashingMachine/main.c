#include <xc.h>
#include "main.h"
#include "clcd.h"
#include "digital_keypad.h"
#include "timers.h"
#include "washine_machine_function.h"

#pragma config FOSC = HS
#pragma config WDTE = OFF


// 0 = Power On, 1 = Washing Program, 2 = Water Level, 3 = Set Time, 4 = Run, 5 = Door Open
unsigned char menu = 0;

// Volatile because this variable is set inside ISR (Timer Interrupt)
// Main loop should always read fresh value from memory, not from CPU register
volatile unsigned char one_sec = 0;

// Variables defined in other files (extern = declared here, defined elsewhere)
extern unsigned char g_key;      // Global key value shared with other files
extern unsigned char printed;    // Flag to check if screen is already printed (to avoid re-printing)
extern unsigned int key_wait;    // Delay counter to avoid key bounce / fast repeat

// Local variable to store current key pressed
unsigned char key = 0;

// Function to initialize all peripherals
void init_config(void)
{
    init_timer0();          // Initialize Timer0 for 1 second timing
    init_digital_keypad();  // Initialize Keypad to read switches
    init_clcd();            // Initialize CLCD (Character LCD Display)
}

void main(void)
{
    ADCON1 = 0x06; // Set all PORTA pins as Digital I/O (disable Analog / ADC)

    // Initial output states - Keep everything OFF at start
    FAN = 0;
    BUZZER = 0;

    // Set Pin Directions: 1 = Input, 0 = Output
    DOOR_TRIS = 1;   // Door sensor pin as Input
    FAN_TRIS = 0;    // Fan / Motor pin as Output
    BUZZER_TRIS = 0; // Buzzer pin as Output

    TRISE = 0x00; // All PORTE pins as Output (for LCD)
    TRISD = 0x00; // All PORTD pins as Output (for LCD Data)

    // External Interrupt Configuration for Door (RB0 / INT pin)
    TRISB0 = 1; // RB0 as Input (Door interrupt pin)
    INTEDG = 0; // Interrupt on Falling Edge (1 to 0, when door opens)
    INTF = 0;   // Clear External Interrupt Flag
    INTE = 1;   // Enable External Interrupt

    // Timer0 Interrupt Configuration
    TMR0IE = 1; // Enable Timer0 Interrupt
    TMR0IF = 0; // Clear Timer0 Interrupt Flag

    // Global Interrupt Enable
    PEIE = 1; // Enable Peripheral Interrupts
    GIE = 1;  // Enable Global Interrupts

    // Initialize all peripherals
    init_config();

    // Main Super Loop - Runs forever
    while(1)
    {
        // Software debounce / key delay handling
        // Decrement key_wait if > 0, to avoid multiple key detection
        if(key_wait > 0)
            key_wait--;

        // Read keypad in LEVEL mode (continuous press detection)
        key = read_digital_keypad(LEVEL);
        g_key = key; // Store key in global variable for other functions

        // Menu-based State Machine - Call function based on current menu
        if(menu == 0)
            power_on_screen(); // Show Power On 
        else if(menu == 1)
            washing_program_display(key); // Select Washing Program (Daily, Heavy, etc.)
        else if(menu == 2)
            water_level_check(key); // Select Water Level
        else if(menu == 3)
            set_time(); // Set Washing Time
        else if(menu == 4)
            run_program(key); // Run the Washing Machine
        else if(menu == 5)
            door_status_check(); // Show Door Open Warning Screen

        // From Power On Screen (menu 0), if SW5 is pressed, go to Menu 1
        // key_ok() checks if key press is valid (debounced)
        if(menu == 0 && key == SW5 && key_ok() == 1)
        {
            menu = 1;    // Move to Washing Program Selection
            printed = 0; // Reset printed flag, so next screen prints fresh
        }
    }
}
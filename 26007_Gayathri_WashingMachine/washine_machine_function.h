/* 
 * File:   washine_machine_function.h
 * Author: dhiva
 *
 * Created on 1 December, 2026, 1:06 PM
 */

#ifndef WASHINE_MACHINE_FUNCTION_H
#define	WASHINE_MACHINE_FUNCTION_H

// ---------------------------------------------------
// EXTERN VARIABLES
// These variables are defined in another .c file,
// but we declare them here as extern so this file can use them.
// Extern means - "This variable exists somewhere else, just use it"
// ---------------------------------------------------

extern unsigned char printed; // Flag: 1 = Screen already printed, 0 = Need to print again
extern unsigned int key_wait; // Counter for key debounce - prevents fast repeated key detection
extern unsigned char door_open_flag; // Door status: 0 = Closed, 1 = Open
extern unsigned char menu; // Current menu / screen number: 0 to 5
extern unsigned char complete_wait; // Counter for completion buzzer duration (after program ends)
extern unsigned char g_key; // Global variable to store current key pressed
extern unsigned char running; // Machine status: 0 = Stopped, 1 = Running

// Volatile because this variable is changed inside ISR (Interrupt Service Routine)
// Compiler should not optimize it, always read fresh value from memory
extern volatile unsigned char one_sec; // Flag: 1 = 1 Second completed (set by Timer0 ISR)

// ---------------------------------------------------
// FUNCTION PROTOTYPES / DECLARATIONS
// Telling compiler what functions exist, their return type and arguments
// ---------------------------------------------------

// Function to read keypad (name is 'key' - returns key code)
unsigned char key_ok(void);

// Function to check if a switch is pressed (debounce + press detection)
// Takes key as input, returns press status
unsigned char switch_pressed(unsigned char key);

// Menu 0: Display Power On / Welcome Screen
void power_on_screen(void);

// Utility: Clear all lines of LCD display
void clear_screen(void);

// Menu 1: Display and select Washing Programs (Daily, Heavy, etc.)
// Takes key as input to navigate
void washing_program_display(unsigned char key);

// Menu 2: Display and select Water Level (Auto, Low, Medium, High, Max)
// Takes key as input to navigate
void water_level_check(unsigned char key);

// Menu 3: Set Washing Time (Currently placeholder / not used)
void set_time(void);

// Menu 4: Main Run Program - Start, Pause, Countdown, Completion logic
// Takes key as input for START / STOP
void run_program(unsigned char key);

// Menu 5: Display Door Open warning and beep buzzer
void door_status_check(void);



#endif	/* WASHINE_MACHINE_FUNCTION_H */


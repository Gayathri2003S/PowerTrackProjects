# Washing Machine - Embedded Systems Project

A Washing Machine implemented on a PIC Microcontroller using Embedded C. This project simulates a real washing machine with program selection, water level control, timer, and safety features using a Character LCD and Keypad.

---

## Features

- Washing Programs:Daily, Heavy, Delicates, Whites, Bed sheet, Rinse+Dry, Dry only
- Water Levels: Auto, Low, Medium, High, Max
- Set Time Option: User can set washing time (Default: 48 Seconds)
- 3-Phase Washing Cycle:
    - Wash: 48s → 28s
    - Rinse: 28s → 13s
    - Spin: 13s → 0s
- Door Safety:Motor stops automatically and buzzer alerts if door is open
- Buzzer Alerts: Beep on completion and door open warning
- Long Press / Short Press Detection: SW4 Short Press to scroll, Long Press to select
- Debounce Logic:Prevents false key detection

---

## Hardware Requirements

| Component | Description |
| Microcontroller | PIC18F4550 / PIC16F877A |
| Display | 16x4 Character LCD (CLCD) |
| Input | Keypad / Push Buttons (SW4, SW5, SW6) |
| Motor | DC Fan / Motor (Controlled via FAN Pin) |
| Alert | Buzzer |
| Sensor | Door Switch |




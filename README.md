# Automatic Wire Cutter and Stripper

An Arduino-based automated wire cutting and stripping system designed to reduce manual effort and improve consistency in wire processing.

## Project Overview

The system allows users to configure wire length, stripping parameters and the required number of pieces. Stepper motors control wire movement, while a servo mechanism performs the stripping and cutting operations.

## Hardware Components

- Arduino microcontroller
- Stepper motors
- Stepper motor drivers
- Servo motor
- 16×2 I2C LCD
- Push buttons
- Potentiometer

## Working Principle

1. User configures the wire length.
2. User sets the stripping parameters.
3. User selects the required quantity.
4. Stepper motors position and feed the wire.
5. The servo mechanism performs stripping.
6. The wire is moved to the cutting position.
7. The cutting operation is performed.
8. The process repeats until the selected quantity is completed.

## Technologies Used

- Embedded C/C++
- Arduino
- Stepper Motor Control
- Servo Motor Control
- I2C Communication
- Embedded Automation

## Repository Structure

```text
Automatic-Wire-Cutter-and-Stripper/
├── README.md
├── wire_cutter.ino
├── Images/
└── Circuit-Diagram/
```

## Future Improvements

- Improved motor calibration
- Better input debouncing
- Non-blocking motor control
- Improved safety and emergency-stop functionality

## Author

Akanksha  
Electrical Engineering Undergraduate | Minor in Computer Science

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

#define BUTTON_PIN 2   
#define POT_PIN A1    
#define DIR_PIN 12      
#define PUL_PIN 11      
#define DIR_PIN_2 10       
#define PUL_PIN_2 9       
#define SERVO_PIN 6     

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo myServo;  

int desiredLength = 0;
int SLS = 0;
int SLE = 0;
int numPieces = 1;
int step = 0;

const float GEAR_DIAMETER_MM = 11.0;
const float STEPS_PER_REV = 6400;     
const float WIRE_PER_STEP_MM = (3.1416 * GEAR_DIAMETER_MM) / STEPS_PER_REV; 

void setup() {
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(DIR_PIN, OUTPUT);
    pinMode(PUL_PIN, OUTPUT);
    pinMode(DIR_PIN_2, OUTPUT);
    pinMode(PUL_PIN_2, OUTPUT);
    
    lcd.init();
    lcd.backlight();
    
    myServo.attach(SERVO_PIN);
    myServo.write(40); 

    
    lcd.setCursor(0, 0);
    lcd.print(" Wire Cutter ");
    lcd.setCursor(0, 1);
    lcd.print(" & Stripper ");
    delay(2000);
    lcd.clear();
}


void moveStepper(float distance_cm, bool forward) {
    float distance_mm = distance_cm * 10;  // Convert cm to mm
    int stepsNeeded = distance_mm / WIRE_PER_STEP_MM; // Steps required

    digitalWrite(DIR_PIN, forward ? HIGH : LOW); // Set direction
    for (int i = 0; i < stepsNeeded; i++) {
        digitalWrite(PUL_PIN, HIGH);
        delayMicroseconds(500); // Pulse duration
        digitalWrite(PUL_PIN, LOW);
        delayMicroseconds(500);
    }
}

// Function to move stepper-2 by required cm
void moveStepper_2(float distance_cm, bool forward) {
    float distance_mm = distance_cm * 10;  // Convert cm to mm
    int stepsNeeded = distance_mm / WIRE_PER_STEP_MM; // Steps required

    digitalWrite(DIR_PIN_2, forward ? HIGH : LOW); // Set direction
    for (int i = 0; i < stepsNeeded; i++) {
        digitalWrite(PUL_PIN_2, HIGH);
        delayMicroseconds(500); // Pulse duration
        digitalWrite(PUL_PIN_2, LOW);
        delayMicroseconds(500);
    }
}

void moveStepper_both(float distance_cm, bool forward) {
    float distance_mm = distance_cm * 10;  // Convert cm to mm
    int stepsNeeded = distance_mm / WIRE_PER_STEP_MM; // Steps required

    digitalWrite(DIR_PIN, forward ? HIGH : LOW); // Set direction
    digitalWrite(DIR_PIN_2, forward ? HIGH : LOW);
    for (int i = 0; i < stepsNeeded; i++) {
        digitalWrite(PUL_PIN, HIGH);
        digitalWrite(PUL_PIN_2, HIGH);
        delayMicroseconds(500); // Pulse duration
        digitalWrite(PUL_PIN, LOW);
        digitalWrite(PUL_PIN_2, LOW);
        delayMicroseconds(500);
    }
}

// Function to perform the stripping process
void performStrippingProcess() {
    for (int i = 1; i <= numPieces; i++) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Processing: ");
        lcd.print(i);
        lcd.print("/");
        lcd.print(numPieces);
        delay(1000);

        // Step 1: Move stepper to SLS
        lcd.setCursor(0, 0);
        lcd.print("Moving to SLS...");
        moveStepper_both(SLS, false);
        delay(1000);

        // Step 2: Move Servo to 150° (Stripping)
        lcd.setCursor(0, 0);
        lcd.print("Stripping...");
        myServo.write(122);
        delay(1000); // Wait for stripping to complete
        myServo.write(110);

        // Step 3: Move Stepper back to original position
        lcd.setCursor(0, 0);
        lcd.print("Returning...");
        moveStepper(SLS, true);
        delay(1000);

        // Step 4: Move Servo back to 90° (Default)
        myServo.write(40);
        delay(500);

        // Step 5: Move steppers forward by (SLS + Desired Length)
        lcd.setCursor(0, 0);
        lcd.print("Moving to Length");
        moveStepper_both(SLS + desiredLength, false);
        delay(1000);

        //// Step 6: Cut Wire
        myServo.write(150);
        delay(500);
        
        //// Step 6: Move Servo back to 90° (Default)
        myServo.write(40);
        delay(500);

        //// Step 7: Move Stepper-2 back to SLE 
        lcd.setCursor(0, 0);
        lcd.print("Returning to SLE");
        moveStepper_2(SLE, true);
        delay(1000);

        //// Step 8: Move Servo to 150° (Stripping) 
        lcd.setCursor(0, 0);
        lcd.print("Stripping...");
        myServo.write(122);
        delay(1000); // Wait for stripping to complete
        myServo.write(110);
        
        //// Step 9: Move Stepper-2 forward to wire-out 
        lcd.setCursor(0, 0);
        lcd.print("Wire_out");
        moveStepper_2(8, false);
        delay(1000);

        //// Step : Move Servo back to 40° (Default)
        myServo.write(40);
        delay(500);
    }

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Process Complete!");
    delay(2000);
    lcd.clear();
}

void loop() {
    int potValue = analogRead(POT_PIN);
    int wireLength = map(potValue, 0, 1023, 1, 100); // Range in cm

    lcd.setCursor(0, 0);
    if (step == 0) {
        lcd.print("Desired Length:");
    } else if (step == 1) {
        lcd.print("Strip Len Start:");
    } else if (step == 2) {
        lcd.print("Strip Len End:  ");
    } else if (step == 3) {
        lcd.print("No. of Pieces:");
    }

    lcd.setCursor(0, 1);
    lcd.print("Value: ");
    lcd.print(wireLength);
    lcd.print(" ");

    if (step == 3) {
        lcd.print(" pcs");
    }

    if (digitalRead(BUTTON_PIN) == LOW) {
        delay(200);
        while (digitalRead(BUTTON_PIN) == LOW);

        if (step == 0) {
            desiredLength = wireLength;
            step++;
        } else if (step == 1) {
            SLS = wireLength;
            step++;
        } else if (step == 2) {
            SLE = wireLength;
            step++;
        } else if (step == 3) {
            numPieces = wireLength;  // Number of pieces stored
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Stored Values!");
            delay(1000);
            lcd.clear();

            lcd.setCursor(0, 0);
            lcd.print("Len: ");
            lcd.print(desiredLength);
            lcd.setCursor(0, 1);
            lcd.print("SLS: ");
            lcd.print(SLS);
            delay(2000);
            lcd.clear();

            lcd.setCursor(0, 0);
            lcd.print("SLE: ");
            lcd.print(SLE);
            lcd.setCursor(0, 1);
            lcd.print("Pieces: ");
            lcd.print(numPieces);
            delay(2000);
            lcd.clear();

            // Start the process for the given number of pieces
            performStrippingProcess();

            step = 0; // Reset after completion
        }
        lcd.clear();
    }
}
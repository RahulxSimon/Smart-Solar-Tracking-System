/*
  Smart Solar Tracking System
  Board: Arduino Uno
  Sensors: 4 LDRs in a quadrant arrangement
  Actuators: 2 SG90 servo motors

  LDR divider wiring for each sensor:
    5V --- LDR ---+--- Analog input
                  |
                 10k ohm
                  |
                 GND

  Servo signal pins: D9 (horizontal), D10 (vertical)
  Use a separate regulated 5V servo supply and connect its GND
  to Arduino GND. Do not power two servos from the Uno 5V pin.
*/

#include <Servo.h>

// LDR analog inputs
const byte LDR_TOP_LEFT     = A0;
const byte LDR_TOP_RIGHT    = A1;
const byte LDR_BOTTOM_LEFT  = A2;
const byte LDR_BOTTOM_RIGHT = A3;

// Servo signal pins
const byte HORIZONTAL_SERVO_PIN = 9;
const byte VERTICAL_SERVO_PIN   = 10;

// Mechanical limits: calibrate for your frame before operation.
const int SERVO_MIN = 20;
const int SERVO_MAX = 160;
const int SERVO_STEP = 1;

// Difference between paired sensor averages required to move.
const int DEADBAND = 35;

// Reverse an axis if its movement is opposite to the brighter side.
const bool HORIZONTAL_REVERSED = false;
const bool VERTICAL_REVERSED   = false;

// Set true to print readings and positions to Serial Monitor.
const bool DEBUG_OUTPUT = true;

Servo horizontalServo;
Servo verticalServo;

int horizontalPosition = 90;
int verticalPosition = 90;

unsigned long lastPrintMs = 0;
const unsigned long PRINT_INTERVAL_MS = 500;

int readLdr(byte pin) {
  // Average several readings to reduce small fluctuations.
  long total = 0;
  const byte samples = 5;
  for (byte i = 0; i < samples; i++) {
    total += analogRead(pin);
    delay(3);
  }
  return total / samples;
}

int clampPosition(int position) {
  if (position < SERVO_MIN) return SERVO_MIN;
  if (position > SERVO_MAX) return SERVO_MAX;
  return position;
}

void setup() {
  Serial.begin(9600);

  horizontalServo.attach(HORIZONTAL_SERVO_PIN);
  verticalServo.attach(VERTICAL_SERVO_PIN);

  horizontalPosition = clampPosition(horizontalPosition);
  verticalPosition = clampPosition(verticalPosition);

  horizontalServo.write(horizontalPosition);
  verticalServo.write(verticalPosition);

  delay(500);
  Serial.println(F("Smart Solar Tracking System started"));
}

void loop() {
  const int topLeft     = readLdr(LDR_TOP_LEFT);
  const int topRight    = readLdr(LDR_TOP_RIGHT);
  const int bottomLeft  = readLdr(LDR_BOTTOM_LEFT);
  const int bottomRight = readLdr(LDR_BOTTOM_RIGHT);

  // Average the two sensors on each side.
  const int leftAverage  = (topLeft + bottomLeft) / 2;
  const int rightAverage = (topRight + bottomRight) / 2;
  const int topAverage   = (topLeft + topRight) / 2;
  const int bottomAverage= (bottomLeft + bottomRight) / 2;

  // Positive error means the right/top side reads brighter.
  int horizontalError = rightAverage - leftAverage;
  int verticalError   = topAverage - bottomAverage;

  if (HORIZONTAL_REVERSED) horizontalError = -horizontalError;
  if (VERTICAL_REVERSED)   verticalError = -verticalError;

  if (abs(horizontalError) > DEADBAND) {
    if (horizontalError > 0) {
      horizontalPosition += SERVO_STEP;
    } else {
      horizontalPosition -= SERVO_STEP;
    }
    horizontalPosition = clampPosition(horizontalPosition);
    horizontalServo.write(horizontalPosition);
  }

  if (abs(verticalError) > DEADBAND) {
    if (verticalError > 0) {
      verticalPosition += SERVO_STEP;
    } else {
      verticalPosition -= SERVO_STEP;
    }
    verticalPosition = clampPosition(verticalPosition);
    verticalServo.write(verticalPosition);
  }

  if (DEBUG_OUTPUT && millis() - lastPrintMs >= PRINT_INTERVAL_MS) {
    lastPrintMs = millis();

    Serial.print(F("TL: ")); Serial.print(topLeft);
    Serial.print(F(" TR: ")); Serial.print(topRight);
    Serial.print(F(" BL: ")); Serial.print(bottomLeft);
    Serial.print(F(" BR: ")); Serial.print(bottomRight);

    Serial.print(F(" | H error: ")); Serial.print(horizontalError);
    Serial.print(F(" V error: ")); Serial.print(verticalError);

    Serial.print(F(" | H pos: ")); Serial.print(horizontalPosition);
    Serial.print(F(" V pos: ")); Serial.println(verticalPosition);
  }

  delay(50);
}

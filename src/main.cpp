#include <Arduino.h>

// Motor control pins
const int IN1 = 18;
const int IN2 = 19;

// Joystick pins
const int JOY_X = 34;  // ADC
const int JOY_Y = 35;  // (not used yet)
const int JOY_BTN = 25;

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(JOY_BTN, INPUT_PULLUP);  // joystick button

  // Stop motor initially
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

void loop() {
  int joyX = analogRead(JOY_X);   // 0 - 4095
  bool btnPressed = (digitalRead(JOY_BTN) == LOW);

  // Dead zone
  const int DEADZONE = 400;  // ~10% of ADC range
  int center = 2048;         // midpoint of 12-bit ADC

  if (joyX > center + DEADZONE) {
    // Forward full speed
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    Serial.println("Forward");
  } else if (joyX < center - DEADZONE) {
    // Backward full speed
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    Serial.println("Backward");
  } else {
    // Stop
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    Serial.println("Stop");
  }

  if (btnPressed) {
    Serial.println("Button Pressed!");
  }

  delay(100);  // small debounce
}

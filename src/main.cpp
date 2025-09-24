#include <Arduino.h>
#include <ESP32Servo.h>

Servo slingServo;
Servo canServo;

const int servoPin = 13;      // Servo 1 pin
const int canServoPin = 14;   // Servo 2 pin
const int relayPin = 26;      // Relay control pin
const int buzzerPin = 33;
const int buttonPin = 32;     // Button connected here

volatile bool isPressed = false;  // Flag set by interrupt
bool relayState = false;          // Keeps track of relay state
bool ran = false;

unsigned long lastPressTime = 0;
const unsigned long debounceDelay = 250; // ms
unsigned long bootTime = 0;              // store boot time

// Interrupt Service Routine (ISR) for button press
void IRAM_ATTR handleButtonPress() {
  isPressed = true;  // Set flag
}

void setup() {
  Serial.begin(115200);

  pinMode(buttonPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(buttonPin), handleButtonPress, FALLING);

  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  slingServo.attach(servoPin);
  canServo.attach(canServoPin);

  digitalWrite(relayPin, LOW);
  slingServo.write(90);
  canServo.write(0);

  bootTime = millis(); // Record boot time

  Serial.println("Arduino is ON and ready!");
  Serial.println("Press the button to activate servos and toggle relay.");
}

void loop() {
  // Ignore presses too soon after boot (startup glitch filter)
  if (millis() - bootTime < 500) {
    isPressed = false;
    return;
  }

  if (ran)
    return;

  if (isPressed) {
    ran = true;
    unsigned long now = millis();

    if (now - lastPressTime > debounceDelay) {
      lastPressTime = now;
      isPressed = false;

      Serial.println("Button pressed!");

      slingServo.write(180);
      delay(1000);
      canServo.write(180);
      delay(1000);

      relayState = !relayState;
      digitalWrite(relayPin, relayState ? HIGH : LOW);
      Serial.print("Relay is now: ");
      Serial.println(relayState ? "ON" : "OFF");
    } else {
      isPressed = false;
    }
  }
}

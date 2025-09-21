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

// Interrupt Service Routine (ISR) for button press
void IRAM_ATTR handleButtonPress() {
  isPressed = true;  // Set flag
}

void setup() {
  Serial.begin(115200);   // Match with platformio.ini -> monitor_speed = 115200

  pinMode(buttonPin, INPUT_PULLUP);  // Use internal pull-up resistor
  attachInterrupt(digitalPinToInterrupt(buttonPin), handleButtonPress, FALLING);

  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  slingServo.attach(servoPin);
  canServo.attach(canServoPin);

  digitalWrite(relayPin, LOW);

  slingServo.write(90);  // Start servos at neutral position
  canServo.write(0);

  Serial.println("Arduino is ON and ready!");
  Serial.println("Press the button to activate servos and toggle relay.");
}

unsigned long lastPressTime = 0;
const unsigned long debounceDelay = 250; // ms

void loop() {
  if(ran)
    return;

  if (isPressed) {
    ran = true;

    unsigned long now = millis();
    if (now - lastPressTime > debounceDelay) {
      lastPressTime = now;
      isPressed = false;

      Serial.println("Button pressed!");

      // Move servos (optional: gradual movement)
      slingServo.write(180);
      delay(1000);
      canServo.write(180);
      delay(1000);

            // Toggle relay
      relayState = !relayState;
      digitalWrite(relayPin, relayState ? HIGH : LOW);
      Serial.print("Relay is now: ");
      Serial.println(relayState ? "ON" : "OFF");

    } else {
      // Ignore bounces
      isPressed = false;
    }
  }
}

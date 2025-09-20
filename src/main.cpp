// #include <Arduino.h>
// #include <ESP32Servo.h>

// Servo myServo;
// Servo myServo2;
// int servoPin = 13;  // Change this to your servo pin
// int canServoPin = 14;

// void setup() {
//   Serial.begin(9600);

//   myServo.attach(servoPin);
//   myServo2.attach(canServoPin);

//   myServo.write(90);  // Start at 90 degrees
//   myServo2.write(90);

//   Serial.println("Press 'd' in Serial Monitor to move servo to 45 degrees.");
// }

// void loop() {
//   if (Serial.available() > 0) {
//     char input = Serial.read();

//     if (input == 'd') {
//       Serial.println("Moving servo to 45°...");
//       myServo.write(180);
//       delay(500);
//       myServo2.write(180);
//     }
//   }
// }

#include <Arduino.h>

const int relayPin = 26;  // Relay connected to pin 26
bool relayState = false;  // Keeps track of relay state

void setup() {
  Serial.begin(115200);       // Open serial at 115200 baud
  pinMode(relayPin, OUTPUT);  // Set relay pin as output
  digitalWrite(relayPin, LOW);
  Serial.println("Arduino is ON and ready!");  // <-- New line
}

void loop() {
  if (Serial.available()) {
    char incomingChar = Serial.read();

    if (incomingChar == 'd' || incomingChar == 'D') {
      relayState = !relayState;  // Toggle state
      digitalWrite(relayPin, relayState ? HIGH : LOW);
      Serial.print("Relay is now: ");
      Serial.println(relayState ? "ON" : "OFF");
    }
  }
}

#include <Arduino.h>

// Pin-Definitionen
const int potPin1    = 32;  // Poti 1
const int potPin2    = 33;  // Poti 2
const int potPin3    = 34;  // Poti 3 (Input-only)

const int switchPin  = 25;  // Schalter
const int buttonPin  = 26;  // Taster (neu)

void setup() {
  Serial.begin(115200);

  pinMode(potPin1, INPUT);
  pinMode(potPin2, INPUT);
  pinMode(potPin3, INPUT);

  pinMode(switchPin, INPUT_PULLUP);  // Schalter mit internem Pullup
  pinMode(buttonPin, INPUT_PULLUP);  // Taster mit internem Pullup
}

// // BASIC READ VALUES
// void loop() {
//   int val1 = analogRead(potPin1);  // 0–4095
//   int val2 = analogRead(potPin2);
//   int val3 = analogRead(potPin3);

//   bool switchState = digitalRead(switchPin) == LOW;  // aktiv = LOW
//   bool buttonState = digitalRead(buttonPin) == LOW;  // aktiv = LOW

//   // Ausgabe
//   Serial.print("Poti1: "); Serial.print(val1);
//   Serial.print(" | Poti2: "); Serial.print(val2);
//   Serial.print(" | Poti3: "); Serial.print(val3);
//   Serial.print(" | Schalter: "); Serial.print(switchState ? "AN" : "AUS");
//   Serial.print(" | Taster: "); Serial.println(buttonState ? "GEDRÜCKT" : "OFFEN");

//   delay(500);
// }



#include <Arduino.h>

// Pins
const int potPin1 = 32;
const int potPin2 = 33;
const int potPin3 = 34;

const int buttonPin = 26;

const int switch1Pin = 25;
const int switch2Pin = 27;

// Statusvariablen
int mode = 0;

void setup() {
  Serial.begin(115200);

  pinMode(potPin1, INPUT);
  pinMode(potPin2, INPUT);
  pinMode(potPin3, INPUT);

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(switch1Pin, INPUT_PULLUP);
  pinMode(switch2Pin, INPUT_PULLUP);
}

void loop() {
  // Analogwerte einlesen
  int val1 = analogRead(potPin1);
  int val2 = analogRead(potPin2);
  int val3 = analogRead(potPin3);

  // Digitale Eingänge einlesen (LOW = gedrückt/geschlossen)
  bool buttonPressed = (digitalRead(buttonPin) == LOW);
  bool switch1State = (digitalRead(switch1Pin) == LOW);
  bool switch2State = (digitalRead(switch2Pin) == LOW);

  // Modus bestimmen: 2 Schalter = 2 Bit = 4 Modi (0 bis 3)
  mode = (switch2State << 1) | switch1State;

  // Ausgabe aller Werte
  Serial.print("Poti1: "); Serial.print(val1);
  Serial.print(" | Poti2: "); Serial.print(val2);
  Serial.print(" | Poti3: "); Serial.print(val3);
  Serial.print(" | Taster: "); Serial.print(buttonPressed ? "GEDRÜCKT" : "OFFEN");
  Serial.print(" | Schalter1: "); Serial.print(switch1State ? "AN" : "AUS");
  Serial.print(" | Schalter2: "); Serial.print(switch2State ? "AN" : "AUS");
  Serial.print(" | Modus: "); Serial.println(mode);

  // Modusfunktionen aufrufen
  switch(mode) {
    case 0:
      mode0(val1, val2, val3, buttonPressed);
      break;
    case 1:
      mode1(val1, val2, val3, buttonPressed);
      break;
    case 2:
      mode2(val1, val2, val3, buttonPressed);
      break;
    case 3:
      mode3(val1, val2, val3, buttonPressed);
      break;
  }

  delay(200);
}

// Beispiel-Modusfunktionen
void mode0(int p1, int p2, int p3, bool button) {
  Serial.println("Modus 0 aktiv");
  // TODO: Deine Logik hier
}

void mode1(int p1, int p2, int p3, bool button) {
  Serial.println("Modus 1 aktiv");
  // TODO: Deine Logik hier
}

void mode2(int p1, int p2, int p3, bool button) {
  Serial.println("Modus 2 aktiv");
  // TODO: Deine Logik hier
}

void mode3(int p1, int p2, int p3, bool button) {
  Serial.println("Modus 3 aktiv");
  // TODO: Deine Logik hier
}

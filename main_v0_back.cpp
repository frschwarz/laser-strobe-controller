#include <Arduino.h>

// Pins
const int potPin1 = 35;
const int potPin2 = 34;
const int potPin3 = 39;

const int buttonPin = 16;

const int switch1Pin = 17;
const int switch2Pin = 18;

const int ledEnablePin1 = 33;  // Beispiel GPIO für LED Enable 1
const int ledEnablePin2 = 25;  // Beispiel GPIO für LED Enable 2


// Statusvariablen
int mode = 0;

void setup() {
  Serial.begin(115200);

  pinMode(potPin1, INPUT);
  pinMode(potPin2, INPUT);
  pinMode(potPin3, INPUT);

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(switch1Pin, INPUT);
  pinMode(switch2Pin, INPUT);

  pinMode(ledEnablePin1, OUTPUT);
  pinMode(ledEnablePin2, OUTPUT);

  // Optional: LEDs initial ausschalten (HIGH oder LOW je nach Schaltung)
  digitalWrite(ledEnablePin1, LOW);  // Aus-Zustand
  digitalWrite(ledEnablePin2, LOW);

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



//0 == AUS
void mode0(int p1, int p2, int p3, bool button) {
  // ALLES AUSSCHALTEN
  Serial.println("Modus 0 aktiv");
  // Beide Pins auf LOW (GND)
  digitalWrite(ledEnablePin1, LOW);
  digitalWrite(ledEnablePin2, LOW);
}




//1 == EIN (mit optionalem STROBE)
//BUTTON -> Start Strobe
    //-->POT1 -> Strobe Duration
    //-->POT2 -> Strobe ON/OFF-Ratio
void mode1(int p1, int p2, int p3, bool button) {
  Serial.println("Modus 1 aktiv");

  // LEDs dauerhaft einschalten
  digitalWrite(ledEnablePin1, HIGH);
  digitalWrite(ledEnablePin2, HIGH);

  // Wenn Taster gedrückt -> flackern starten
  if (button) {
    Serial.println("Taster gedrückt – Flackermodus aktiviert!");

    // Flacker-Dauer über Poti1 (500ms bis 10s)
    float durationSec = map(p1, 0, 4095, 500, 10000) / 1000.0;

    // Verhältnis: ON zu OFF über Poti2
    float ratio = map(p2, 0, 4095, 10, 90) / 100.0;  // z. B. 0.1 – 0.9

    unsigned long startTime = millis();

    while (millis() - startTime < durationSec * 1000) {
      // Zufällige Gesamt-Taktzeit für diesen Zyklus (z. B. 50–300 ms)
      int cycleTime = random(50, 300);
      int onTime = cycleTime * ratio;
      int offTime = cycleTime - onTime;

      // LED AN
      digitalWrite(ledEnablePin1, HIGH);
      digitalWrite(ledEnablePin2, HIGH);
      delay(onTime);

      // LED AUS
      digitalWrite(ledEnablePin1, LOW);
      digitalWrite(ledEnablePin2, LOW);
      delay(offTime);
    }

    // Danach wieder dauerhaft AN
    digitalWrite(ledEnablePin1, HIGH);
    digitalWrite(ledEnablePin2, HIGH);

    Serial.println("Flackern beendet.");
  }
}





//2 == KONT STROBE

//POT1 -> t_cycle (3-0.01)
//POT2 -> Strobe ON/OFF-Ratio
// //BUTTON -> Apply Randomness
        //--> //POT3 -> ERROR Randomness

void mode2(int p1, int p2, int p3, bool button) {
  Serial.println("Modus 2 aktiv: Strobo");
  // Berechne Grundzeit des Zyklus (Poti1: 10 ms – 3000 ms)
  float cycleTime = map(p1, 0, 4095, 10, 3000);
  // Ratio (Poti2): 0.0 (nur AN) bis 1.0 (nur AUS)
  float ratio = p2 / 4095.0;
  // Fehlerfaktor (Poti3): 0.0 = kein Fehler, 1.0 = maximaler Fehler
  float errorFactor = p3 / 4095.0;
  // Berechne on/off Zeiten
  float t_on = cycleTime * (1.0 - ratio);
  float t_off = cycleTime * ratio;
  // Optional: zufällige Abweichung berechnen
  if (button) {
    float maxErrorOn = t_on * errorFactor;
    float maxErrorOff = t_off * errorFactor;
    float errorOn = random(-maxErrorOn, maxErrorOn + 1);
    float errorOff = random(-maxErrorOff, maxErrorOff + 1);
    t_on += errorOn;
    t_off += errorOff;
    // Zeitbegrenzung nach unten
    if (t_on < 0) t_on = 0;
    if (t_off < 0) t_off = 0;
  }

  // LEDs AN
  digitalWrite(ledEnablePin1, HIGH);
  digitalWrite(ledEnablePin2, HIGH);
  delay(t_on);
  // LEDs AUS
  digitalWrite(ledEnablePin1, LOW);
  digitalWrite(ledEnablePin2, LOW);
  delay(t_off);
}





//3 == AUTO MODE

//POT1 -> X=häufigkeit randomness
//POT2 -> T= länge RandomFX
// //BUTTON -> STROBO
        //--> //POT3 -> ON/OFF-Ratio

void mode3(int p1, int p2, int p3, bool button) {
  static unsigned long lastEventTime = 0;
  static unsigned long eventDuration = 0;
  static bool inRandomEvent = false;

  static unsigned long strobeLastToggle = 0;
  static bool strobeState = false;

  unsigned long now = millis();

  // === Strobo wenn Taster gedrückt ===
  if (button) {
    // Zykluszeit (gesamte Zeit eines Blinkens), 20ms bis 2000ms
    int strobeCycle = map(p3, 0, 4095, 20, 2000);
    int halfCycle = strobeCycle / 2;

    if (now - strobeLastToggle >= halfCycle) {
      strobeState = !strobeState;
      strobeLastToggle = now;

      digitalWrite(ledEnablePin1, strobeState ? HIGH : LOW);
      digitalWrite(ledEnablePin2, strobeState ? HIGH : LOW);
    }
    return; // solange Taster gedrückt, NICHTS anderes tun
  }

  // === Automatischer Modus ===

  // Wenn gerade ein Event aktiv ist:
  if (inRandomEvent) {
    if (now - lastEventTime >= eventDuration) {
      // Event ist vorbei → LEDs wieder AN
      digitalWrite(ledEnablePin1, HIGH);
      digitalWrite(ledEnablePin2, HIGH);
      inRandomEvent = false;
    }
    return; // warte, bis Event vorbei ist
  }

  // Wenn KEIN Event aktiv ist → prüfen ob ein Neues starten soll
  static unsigned long nextEventDelay = 0;

  if (now - lastEventTime >= nextEventDelay) {
    // Neues Event starten!

    // Zufälliger Abstand X (Poti1)
    int minDelay, maxDelay;
    int p1Mapped = map(p1, 0, 4095, 0, 100);  // lineare Mischung von 0–100
    minDelay = map(p1Mapped, 0, 100, 0, 60000);  // von 0–60 Sek.
    maxDelay = map(p1Mapped, 0, 100, 1000, 120000); // von 1s–120s
    nextEventDelay = random(minDelay, maxDelay);

    // Dauer des Events T (Poti2)
    int minDur = map(p2, 0, 4095, 0, 100);     // 0 – 0.1s
    int maxDur = map(p2, 0, 4095, 10000, 20000); // 10s – 20s
    eventDuration = random(minDur, maxDur);

    // LEDs AUS
    digitalWrite(ledEnablePin1, LOW);
    digitalWrite(ledEnablePin2, LOW);

    // Zeit merken
    lastEventTime = now;
    inRandomEvent = true;
  }

  // LEDs sollen AN sein wenn kein Event läuft
  digitalWrite(ledEnablePin1, HIGH);
  digitalWrite(ledEnablePin2, HIGH);
}
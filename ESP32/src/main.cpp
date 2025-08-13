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
  static bool inFlackern = false;
  static unsigned long flackerEndTime = 0;
  static unsigned long nextCycleChange = 0;
  static unsigned long nextAutoTrigger = 0;
  static bool ledsOn = true;

  unsigned long now = millis();

  // === MANUELLER FLACKER (wie in mode1, mit Button) ===
  if (button && !inFlackern) {
    Serial.println("Manuelles Flackern durch Taster");

    inFlackern = true;
    float durationSec = map(p1, 0, 4095, 500, 3000) / 1000.0;  // 0.5 – 3s
    flackerEndTime = now + durationSec * 1000;
    nextCycleChange = now;
    ledsOn = false;
    digitalWrite(ledEnablePin1, LOW);
    digitalWrite(ledEnablePin2, LOW);
    return;
  }

  // === FLACKER-PHASE (manuell oder automatisch) ===
  if (inFlackern) {
    if (now >= flackerEndTime) {
      // Flackern vorbei → LEDs dauerhaft AN
      inFlackern = false;
      digitalWrite(ledEnablePin1, HIGH);
      digitalWrite(ledEnablePin2, HIGH);
    } else if (now >= nextCycleChange) {
      // Strobo-Zyklus (schnell, 50–200 ms)
      int cycleTime = random(50, 200);

      // Verhältnis über Poti2 bei Auto, Poti3 bei Button
      float ratio = button 
                    ? map(p3, 0, 4095, 10, 90) / 100.0
                    : map(p2, 0, 4095, 10, 90) / 100.0;

      int onTime = cycleTime * ratio;
      int offTime = cycleTime - onTime;

      if (ledsOn) {
        digitalWrite(ledEnablePin1, LOW);
        digitalWrite(ledEnablePin2, LOW);
        nextCycleChange = now + offTime;
        ledsOn = false;
      } else {
        digitalWrite(ledEnablePin1, HIGH);
        digitalWrite(ledEnablePin2, HIGH);
        nextCycleChange = now + onTime;
        ledsOn = true;
      }
    }
    return;
  }

  // === NORMALZUSTAND: LEDs AN, aber prüfen ob Auto-Trigger ===
  digitalWrite(ledEnablePin1, HIGH);
  digitalWrite(ledEnablePin2, HIGH);

  if (now >= nextAutoTrigger) {
    Serial.println("Automatisches Flackern");

    inFlackern = true;

    // Dauer T über Poti2 (100 ms – 10 s)
    int duration = map(p2, 0, 4095, 100, 10000);
    flackerEndTime = now + duration;
    nextCycleChange = now;
    ledsOn = false;
    digitalWrite(ledEnablePin1, LOW);
    digitalWrite(ledEnablePin2, LOW);

    // Intervall X über Poti1
    float poti1Val = p1 / 4095.0;
    int intervalMin = 300 + (1700 * poti1Val);         // 0.3s – 2s
    int intervalMax = 30000 + (30000 * poti1Val);       // 30s – 60s
    int nextAutoDelay = random(intervalMin, intervalMax);
    nextAutoTrigger = now + nextAutoDelay;
  }
}




// void mode3(int p1, int p2, int p3, bool button) {
//   static unsigned long lastAutoTrigger = 0;
//   static unsigned long nextAutoDelay = 0;

//   unsigned long now = millis();

//   // --- Taster gedrückt → Flackern wie in mode1 ---
//   if (button) {
//     Serial.println("Mode3: Button gedrückt – Flackern!");

//     float durationSec = map(p1, 0, 4095, 300, 2000) / 1000.0;  // 0.3–2s
//     float ratio = map(p3, 0, 4095, 10, 90) / 100.0;

//     unsigned long startTime = millis();
//     while (millis() - startTime < durationSec * 1000) {
//       int cycleTime = random(50, 150);
//       int onTime = cycleTime * ratio;
//       int offTime = cycleTime - onTime;

//       digitalWrite(ledEnablePin1, HIGH);
//       digitalWrite(ledEnablePin2, HIGH);
//       delay(onTime);

//       digitalWrite(ledEnablePin1, LOW);
//       digitalWrite(ledEnablePin2, LOW);
//       delay(offTime);
//     }

//     digitalWrite(ledEnablePin1, HIGH);
//     digitalWrite(ledEnablePin2, HIGH);
//     return;
//   }

//   // --- Automatischer Flacker-Trigger ---
//   if (now - lastAutoTrigger >= nextAutoDelay) {
//     Serial.println("Mode3: Automatischer Flacker-Trigger");

//     // Flackerdauer über Poti2 (0.1 – 2s)
//     float durationSec = map(p2, 0, 4095, 100, 2000) / 1000.0;
//     float ratio = map(p2, 0, 4095, 10, 90) / 100.0;

//     unsigned long startTime = millis();
//     while (millis() - startTime < durationSec * 1000) {
//       int cycleTime = random(50, 150);
//       int onTime = cycleTime * ratio;
//       int offTime = cycleTime - onTime;

//       digitalWrite(ledEnablePin1, HIGH);
//       digitalWrite(ledEnablePin2, HIGH);
//       delay(onTime);

//       digitalWrite(ledEnablePin1, LOW);
//       digitalWrite(ledEnablePin2, LOW);
//       delay(offTime);
//     }

//     digitalWrite(ledEnablePin1, HIGH);
//     digitalWrite(ledEnablePin2, HIGH);

//     // Zeitspanne bis zur nächsten automatischen Auslösung:
//     // Poti1 regelt Intervall: links = 2–6s, rechts = 60–120s
//     int intervalMin = map(p1, 0, 4095, 2000, 60000);
//     int intervalMax = map(p1, 0, 4095, 6000, 120000);
//     nextAutoDelay = random(intervalMin, intervalMax);
//     lastAutoTrigger = millis();
//   } else {
//     // Normalzustand: LEDs dauerhaft AN
//     digitalWrite(ledEnablePin1, HIGH);
//     digitalWrite(ledEnablePin2, HIGH);
//   }
// }
/*
  Ultraschall Abstandsmesser

  Misst Abstände mit einem HC-SR04 Ultraschall-Sensor
  und gibt Warnsignale mit Piezo-Summer bei zu geringer Distanz.

  Perfekt als Einparkhilfe oder Abstandswarner.

  Hardware:
  - Arduino Uno
  - HC-SR04 Ultraschall-Sensor
  - Piezo-Summer (Buzzer)
  - RGB LED (oder 3 separate LEDs: Grün, Gelb, Rot)
  - 3x 220Ω Widerstände für LEDs

  Erstellt Juni 2017
*/

const int trigPin = 9;
const int echoPin = 10;
const int buzzerPin = 8;
const int ledGruen = 5;
const int ledGelb = 6;
const int ledRot = 7;

// Abstandsgrenzen in cm
const int SICHER = 50;
const int WARNUNG = 30;
const int GEFAHR = 15;

long dauer;
int abstand;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledGruen, OUTPUT);
  pinMode(ledGelb, OUTPUT);
  pinMode(ledRot, OUTPUT);

  Serial.begin(9600);
  Serial.println("Ultraschall Abstandsmesser gestartet");
  Serial.println("Abstands-Bereiche:");
  Serial.println("  Gruen:  > 50 cm (Sicher)");
  Serial.println("  Gelb:   30-50 cm (Warnung)");
  Serial.println("  Rot:    < 30 cm (Gefahr)");
  Serial.println();

  // Startup-Test
  startupTest();
}

void loop() {
  abstand = messeAbstand();

  if (abstand > 0 && abstand < 200) {
    Serial.print("Abstand: ");
    Serial.print(abstand);
    Serial.println(" cm");

    zeigeStatus(abstand);
  }

  delay(100);
}

int messeAbstand() {
  // Trigger-Impuls senden
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Echo-Zeit messen
  dauer = pulseIn(echoPin, HIGH);

  // Abstand berechnen (Schallgeschwindigkeit: 343 m/s)
  // Distanz = (Zeit * Geschwindigkeit) / 2
  int distanz = dauer * 0.034 / 2;

  return distanz;
}

void zeigeStatus(int dist) {
  // Alle LEDs aus
  digitalWrite(ledGruen, LOW);
  digitalWrite(ledGelb, LOW);
  digitalWrite(ledRot, LOW);
  noTone(buzzerPin);

  if (dist >= SICHER) {
    // Sicherer Bereich - Grün
    digitalWrite(ledGruen, HIGH);

  } else if (dist >= WARNUNG) {
    // Warnbereich - Gelb, langsames Piepen
    digitalWrite(ledGelb, HIGH);
    tone(buzzerPin, 1000, 100);
    delay(100);

  } else if (dist >= GEFAHR) {
    // Gefahrenbereich - Rot, schnelles Piepen
    digitalWrite(ledRot, HIGH);
    tone(buzzerPin, 2000, 100);
    delay(50);

  } else {
    // Kritischer Bereich - Rot blinkend, Dauerton
    digitalWrite(ledRot, HIGH);
    tone(buzzerPin, 3000);
    delay(100);
    digitalWrite(ledRot, LOW);
    delay(100);
    digitalWrite(ledRot, HIGH);
  }
}

void startupTest() {
  Serial.println("LED Test...");

  // Grün
  digitalWrite(ledGruen, HIGH);
  tone(buzzerPin, 1000, 200);
  delay(300);
  digitalWrite(ledGruen, LOW);

  // Gelb
  digitalWrite(ledGelb, HIGH);
  tone(buzzerPin, 1500, 200);
  delay(300);
  digitalWrite(ledGelb, LOW);

  // Rot
  digitalWrite(ledRot, HIGH);
  tone(buzzerPin, 2000, 200);
  delay(300);
  digitalWrite(ledRot, LOW);

  delay(500);
  Serial.println("System bereit!");
  Serial.println();
}

# Ultraschall Abstandsmesser

Arduino-basierter Abstandsmesser mit akustischen und visuellen Warnsignalen.

## Benötigte Hardware

- Arduino Uno
- HC-SR04 Ultraschall-Sensor
- Piezo-Summer (Buzzer)
- 3 LEDs (Grün, Gelb, Rot)
- 3x 220Ω Widerstände
- Steckbrett und Jumper-Kabel

## Funktionen

- Abstandsmessung von 2 cm bis 200 cm
- 3-Zonen-Warnsystem:
  - **Grün** (> 50 cm): Sicherer Bereich
  - **Gelb** (30-50 cm): Warnung mit langsamem Piepen
  - **Rot** (< 30 cm): Gefahr mit schnellem Piepen
  - **Rot blinkend** (< 15 cm): Kritisch mit Dauerton
- Serielle Ausgabe der Messwerte
- Startup-Test beim Einschalten

## Technische Details

- Messbereich: 2-200 cm
- Genauigkeit: ±3 mm
- Messwinkel: 15°
- Update-Rate: 10 Hz (alle 100ms)

## Aufbau

1. HC-SR04 an Pin 9 (TRIG) und Pin 10 (ECHO) anschließen
2. Piezo-Summer an Pin 8 anschließen
3. LEDs mit Widerständen an Pin 5 (Grün), 6 (Gelb), 7 (Rot)
4. Sketch hochladen
5. Seriellen Monitor mit 9600 Baud öffnen

## Schaltplan

Siehe `schaltplan.txt` für detaillierte Verdrahtung.

## Konfiguration

Im Code anpassbar:
- `SICHER` - Grenze für grüne LED (Standard: 50 cm)
- `WARNUNG` - Grenze für gelbe LED (Standard: 30 cm)
- `GEFAHR` - Grenze für rote LED (Standard: 15 cm)
- Piezo-Töne und Frequenzen

## Anwendungen

- Einparkhilfe für Fahrzeuge
- Abstandswarner
- Füllstandsmessung
- Hinderniserkennung
- Roboter-Navigation

## Fehlerbehebung

- **Keine Messwerte**: Verkabelung von TRIG und ECHO prüfen
- **Ungenaue Werte**: Sensor gerade ausrichten, Hindernisse müssen reflektierend sein
- **Kein Ton**: Piezo-Polarität prüfen (aktiver vs. passiver Buzzer)
- **LEDs leuchten nicht**: Widerstände und Polarität prüfen

## Funktionsweise

Der HC-SR04 sendet einen Ultraschall-Impuls aus und misst die Zeit bis zum Echo.
Aus der Laufzeit wird der Abstand berechnet (Schallgeschwindigkeit ≈ 343 m/s).

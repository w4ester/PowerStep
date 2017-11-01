/*
 * PowerStep Efficiency Test - Arduino Nano
 *
 * Measures how much energy is harvested over a
 * fixed time window using E = 0.5 * C * V^2
 *
 * Uses a 4700uF cap for faster measurements
 *
 * Pin Layout:
 *   A0  Capacitor voltage (through voltage divider)
 */

const int CAP_PIN = A0;

// 4700uF in Farads
const float CAPACITANCE = 0.0047;

const float VDIVIDER_RATIO = 2.0;
const float VREF = 5.0;

// 10 second test window
const unsigned long WINDOW_MS = 10000;

float startVoltage = 0.0;

void setup() {
    Serial.begin(9600);
    Serial.println("PowerStep Efficiency Test");
    Serial.println("=========================");
    Serial.println();

    Serial.println("Stand still... measuring baseline.");
    delay(2000);

    startVoltage = readVoltage();
    Serial.print("Baseline: ");
    Serial.print(startVoltage, 3);
    Serial.println("V");
    Serial.println();
    Serial.println("GO! Walk for 10 seconds!");
}

void loop() {
    delay(WINDOW_MS);

    float endVoltage = readVoltage();

    // E = 0.5 * C * (V2^2 - V1^2)
    float joules = 0.5 * CAPACITANCE *
        ((endVoltage * endVoltage) - (startVoltage * startVoltage));

    if (joules < 0) joules = 0;

    float millijoules = joules * 1000.0;

    Serial.println();
    Serial.println("RESULTS");
    Serial.println("-------");
    Serial.print("Start: ");
    Serial.print(startVoltage, 3);
    Serial.println("V");
    Serial.print("End:   ");
    Serial.print(endVoltage, 3);
    Serial.println("V");
    Serial.print("Energy: ");
    Serial.print(millijoules, 2);
    Serial.println(" mJ");

    // Stop after one measurement
    while (1) { delay(1000); }
}

float readVoltage() {
    long total = 0;
    for (int i = 0; i < 10; i++) {
        total += analogRead(CAP_PIN);
        delay(10);
    }
    float avg = total / 10.0;
    return (avg / 1023.0) * VREF * VDIVIDER_RATIO;
}

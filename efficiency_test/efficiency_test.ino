/*
 * PowerStep Efficiency Test - Arduino Nano
 *
 * Competition mode! Measures how much energy a walker
 * harvests in a set time window.
 *
 * Pin Layout:
 *   A0  Capacitor voltage (through voltage divider)
 */

const int CAP_PIN = A0;

const float CAPACITANCE = 0.0047;

const float VDIVIDER_RATIO = 2.0;
const float VREF = 5.0;

const unsigned long WINDOW_MS = 10000;
const int NUM_WINDOWS = 3;

float startVoltage = 0.0;
float totalJoules = 0.0;
int windowCount = 0;
bool testRunning = false;

void setup() {
    Serial.begin(9600);
    Serial.println();
    Serial.println("============================");
    Serial.println(" PowerStep Efficiency Test");
    Serial.println("============================");
    Serial.println();

    Serial.println("Stand still... measuring baseline voltage.");
    delay(2000);

    startVoltage = readVoltage();
    Serial.print("Baseline: ");
    Serial.print(startVoltage, 3);
    Serial.println("V");
    Serial.println();
    Serial.println("GO! Walk for 30 seconds!");
    Serial.println();

    testRunning = true;
}

void loop() {
    if (!testRunning) {
        delay(1000);
        return;
    }

    delay(WINDOW_MS);

    float endVoltage = readVoltage();

    float joules = 0.5 * CAPACITANCE *
        ((endVoltage * endVoltage) - (startVoltage * startVoltage));

    if (joules < 0) joules = 0;

    totalJoules += joules;
    windowCount++;

    Serial.print("Window ");
    Serial.print(windowCount);
    Serial.print(": ");
    Serial.print(startVoltage, 3);
    Serial.print("V -> ");
    Serial.print(endVoltage, 3);
    Serial.print("V  |  ");
    Serial.print(joules, 6);
    Serial.println(" J");

    startVoltage = endVoltage;

    if (windowCount >= NUM_WINDOWS) {
        testRunning = false;
        printResults();
    }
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

void printResults() {
    float millijoules = totalJoules * 1000.0;
    float power_mw = millijoules / 30.0;

    Serial.println();
    Serial.println("================================");
    Serial.println("  EFFICIENCY TEST RESULTS");
    Serial.println("================================");
    Serial.println();
    Serial.print("  Total Energy:  ");
    Serial.print(millijoules, 2);
    Serial.println(" mJ");
    Serial.print("  Avg Power:     ");
    Serial.print(power_mw, 2);
    Serial.println(" mW");
    Serial.println();

    // Energy shop - what can you buy?
    Serial.println("  ENERGY SHOP");
    Serial.println("  -----------");
    if (millijoules >= 100) {
        Serial.println("  [X] 1 minute of video (100 mJ)");
    } else {
        Serial.println("  [ ] 1 minute of video (100 mJ)");
    }
    if (millijoules >= 10) {
        Serial.println("  [X] 1 minute of music (10 mJ)");
    } else {
        Serial.println("  [ ] 1 minute of music (10 mJ)");
    }
    if (millijoules >= 1) {
        Serial.println("  [X] Send one text (1 mJ)");
    } else {
        Serial.println("  [ ] Send one text (1 mJ)");
    }
    Serial.println();

    float pct = (totalJoules / 25000.0) * 100.0;
    Serial.print("  iPhone 8 charge: ");
    Serial.print(pct, 8);
    Serial.println("%");
    Serial.println();

    Serial.println("  LESSON: Energy is real work.");
    Serial.println("  When you earn it with your feet,");
    Serial.println("  you think twice about wasting it.");
    Serial.println("================================");
}

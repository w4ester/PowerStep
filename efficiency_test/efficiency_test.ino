/*
 * PowerStep Efficiency Tracker - Arduino Nano
 *
 * Competition mode! Measures how much energy a walker
 * harvests in a set time window. Uses the physics
 * formula E = 0.5 * C * V^2 to calculate real Joules.
 *
 * The fun part: students compete to see who has the
 * "most powerful walk." Turns out cadence (steps per
 * minute) beats force every time. Light fast steps
 * harvest more than heavy slow ones because piezos
 * generate a spike on every impact.
 *
 * Pin Layout:
 *   A0  Capacitor voltage (through voltage divider)
 *   A4  OLED SDA (optional)
 *   A5  OLED SCL (optional)
 *
 * Voltage Divider:
 *   Cap+ -> 10K -> A0 -> 10K -> GND
 */

#include <Wire.h>
#include <Adafruit_SSD1306.h>

#define OLED_RESET -1
Adafruit_SSD1306 display(128, 64, &Wire, OLED_RESET);

const int CAP_PIN = A0;

// 4700uF in Farads
const float CAPACITANCE = 0.0047;

const float VDIVIDER_RATIO = 2.0;
const float VREF = 5.0;

// Test configuration
const unsigned long WINDOW_MS = 10000;  // 10-second measurement windows
const int NUM_WINDOWS = 3;              // 30 seconds total

float startVoltage = 0.0;
float totalJoules = 0.0;
int windowCount = 0;
bool testRunning = false;
bool oledAvailable = false;

void setup() {
    Serial.begin(9600);
    Serial.println();
    Serial.println("============================");
    Serial.println(" PowerStep Efficiency Test");
    Serial.println("============================");
    Serial.println();

    // Try OLED
    if (display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        oledAvailable = true;
        showOLED("PowerStep", "Efficiency Test", "", "Press any key...");
    }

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

    // Wait for measurement window
    delay(WINDOW_MS);

    float endVoltage = readVoltage();

    // E = 0.5 * C * (V2^2 - V1^2)
    float joules = 0.5 * CAPACITANCE *
        ((endVoltage * endVoltage) - (startVoltage * startVoltage));

    // Only count positive energy (cap charging, not discharging)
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

    if (oledAvailable) {
        char line1[32], line2[32], line3[32];
        snprintf(line1, sizeof(line1), "Window %d/%d", windowCount, NUM_WINDOWS);
        dtostrf(endVoltage, 5, 3, line2);
        strcat(line2, "V");
        dtostrf(totalJoules * 1000, 7, 2, line3);
        strcat(line3, " mJ");
        showOLED("TESTING...", line1, line2, line3);
    }

    startVoltage = endVoltage;

    // Test complete?
    if (windowCount >= NUM_WINDOWS) {
        testRunning = false;
        printResults();
    }
}

float readVoltage() {
    // Average 10 readings for stability
    long total = 0;
    for (int i = 0; i < 15; i++) {
        total += analogRead(CAP_PIN);
        delay(10);
    }
    float avg = total / 15.0;
    return (avg / 1023.0) * VREF * VDIVIDER_RATIO;
}

void printResults() {
    float millijoules = totalJoules * 1000.0;
    float power_mw = millijoules / 30.0;  // 30 seconds total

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

    // iPhone reality check
    // iPhone 8: 1821 mAh * 3.8V = ~25000 J
    Serial.print("  iPhone 8 charge: ");
    float pct = (totalJoules / 25000.0) * 100.0;
    Serial.print(pct, 8);
    Serial.println("%");
    Serial.println();

    Serial.println();    Serial.println("  LESSON: Energy is real work.");
    Serial.println("  When you earn it with your feet,");
    Serial.println("  you think twice about wasting it.");
    Serial.println("================================");

    if (oledAvailable) {
        char line2[32], line3[32];
        dtostrf(millijoules, 6, 2, line2);
        strcat(line2, " mJ");
        dtostrf(power_mw, 5, 2, line3);
        strcat(line3, " mW avg");
        showOLED("RESULTS", line2, line3, "Walk more = earn more");
    }
}

void showOLED(const char* l1, const char* l2, const char* l3, const char* l4) {
    if (!oledAvailable) return;
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0, 0);
    display.println(l1);
    display.println();
    display.println(l2);
    display.println();
    display.println(l3);
    display.println();
    display.println(l4);
    display.display();
}

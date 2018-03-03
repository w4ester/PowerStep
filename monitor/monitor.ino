/*
 * PowerStep Energy Monitor - Arduino Nano
 *
 * Reads voltage from the storage capacitor and detects
 * steps from the piezo array. Displays harvesting stats
 * on an I2C OLED and over Serial.
 *
 * Born from thinking about areas with difficult power
 * grids, especially rural communities and developing
 * infrastructure where every bit of energy matters.
 *
 * Pin Layout:
 *   A0  Supercap voltage (through voltage divider)
 *   A1  Raw piezo tap (for step detection)
 *   D2  Green LED  (harvesting active)
 *   D3  Yellow LED (capacitor charging)
 *   D4  Red LED    (capacitor full / ready)
 *   D5  Output toggle switch sense
 *   A4  OLED SDA (I2C)
 *   A5  OLED SCL (I2C)
 *
 * Voltage Divider:
 *   Supercap -> 10K -> A0 -> 10K -> GND
 *   Halves the voltage so 5.5V reads as ~2.75V
 */

#include <Wire.h>
#include <Adafruit_SSD1306.h>

#define OLED_RESET -1
Adafruit_SSD1306 display(128, 64, &Wire, OLED_RESET);

const int VCAP_PIN = A0;
const int PIEZO_PIN = A1;
const int LED_HARVEST = 2;
const int LED_CHARGE = 3;
const int LED_READY = 4;
const int SWITCH_PIN = 5;

// Voltage divider ratio (10K/10K = 2:1)
const float VDIVIDER_RATIO = 2.0;
const float VREF = 5.0;

// Step detection
const int STEP_THRESHOLD = 150;
const unsigned long STEP_DEBOUNCE = 300;

// Energy estimates
const float ENERGY_PER_STEP_MJ = 1.0;

// Supercap thresholds
const float VCAP_READY = 4.5;
const float VCAP_LOW = 1.0;

unsigned long totalSteps = 0;
float totalEnergyMJ = 0.0;
unsigned long lastStepTime = 0;
unsigned long lastPrintTime = 0;
unsigned long lastDisplayTime = 0;
bool oledAvailable = false;

void setup() {
    Serial.begin(9600);
    Serial.println("PowerStep Energy Monitor");
    Serial.println("========================");

    pinMode(LED_HARVEST, OUTPUT);
    pinMode(LED_CHARGE, OUTPUT);
    pinMode(LED_READY, OUTPUT);
    pinMode(SWITCH_PIN, INPUT_PULLUP);

    // Try to init OLED
    if (display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        oledAvailable = true;
        display.clearDisplay();
        display.setTextSize(1);
        display.setTextColor(WHITE);
        display.setCursor(0, 0);
        display.println("PowerStep");
        display.println("Energy Monitor");
        display.println();
        display.println("Walk to harvest!");
        display.display();
    } else {
        Serial.println("OLED not found - Serial only");
    }

    // LED sweep
    for (int pin = LED_HARVEST; pin <= LED_READY; pin++) {
        digitalWrite(pin, HIGH);
        delay(200);
        digitalWrite(pin, LOW);
    }

    Serial.println("Walk to generate energy!");
    Serial.println();
}

void loop() {
    float vcap = readVcap();
    int piezoRaw = analogRead(PIEZO_PIN);

    // Step detection with debounce
    if (piezoRaw > STEP_THRESHOLD) {
        unsigned long now = millis();
        if (now - lastStepTime > STEP_DEBOUNCE) {
            lastStepTime = now;
            totalSteps++;
            totalEnergyMJ += ENERGY_PER_STEP_MJ;

            digitalWrite(LED_HARVEST, HIGH);
            delay(50);
            digitalWrite(LED_HARVEST, LOW);

            Serial.print("STEP #");
            Serial.print(totalSteps);
            Serial.print("  piezo=");
            Serial.print(piezoRaw);
            Serial.print("  vcap=");
            Serial.print(vcap, 2);
            Serial.println("V");
        }
    }

    // LED status
    updateLEDs(vcap);

    // Check output switch
    if (digitalRead(SWITCH_PIN) == LOW && vcap >= VCAP_READY) {
        Serial.println("** OUTPUT ACTIVE **");
    }

    // Update display every 2 seconds
    if (millis() - lastDisplayTime > 2000) {
        lastDisplayTime = millis();
        updateOLED(vcap);
    }

    // Print summary every 10 seconds
    if (millis() - lastPrintTime > 10000) {
        lastPrintTime = millis();
        printSummary(vcap);
    }

    delay(10);
}

float readVcap() {
    int raw = analogRead(VCAP_PIN);
    return (raw / 1023.0) * VREF * VDIVIDER_RATIO;
}

void updateLEDs(float vcap) {
    if (vcap >= VCAP_READY) {
        digitalWrite(LED_READY, HIGH);
        digitalWrite(LED_CHARGE, LOW);
    } else if (vcap >= VCAP_LOW) {
        digitalWrite(LED_READY, LOW);
        digitalWrite(LED_CHARGE, HIGH);
    } else {
        digitalWrite(LED_READY, LOW);
        digitalWrite(LED_CHARGE, LOW);
    }
}

void updateOLED(float vcap) {
    if (!oledAvailable) return;

    float totalEnergyJ = totalEnergyMJ / 1000.0;

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);

    display.println("PowerStep");
    display.println();

    display.print("Steps: ");
    display.println(totalSteps);

    display.print("Energy: ");
    display.print(totalEnergyMJ, 1);
    display.println(" mJ");

    display.print("Vcap:  ");
    display.print(vcap, 2);
    display.println("V");

    display.println();
    if (vcap >= VCAP_READY) {
        display.println("[READY TO OUTPUT]");
    } else {
        display.println("[CHARGING...]");
    }

    display.display();
}

void printSummary(float vcap) {
    float totalEnergyJ = totalEnergyMJ / 1000.0;

    Serial.println();
    Serial.println("--- PowerStep Status ---");
    Serial.print("  Steps:       ");
    Serial.println(totalSteps);
    Serial.print("  Energy:      ");
    Serial.print(totalEnergyMJ, 1);
    Serial.print(" mJ (");
    Serial.print(totalEnergyJ, 4);
    Serial.println(" J)");
    Serial.print("  Supercap:    ");
    Serial.print(vcap, 2);
    Serial.print("V");
    if (vcap >= VCAP_READY)
        Serial.println("  [READY]");
    else
        Serial.println("  [CHARGING]");

    // Reality check
    float progressPct = (totalEnergyJ / 25000.0) * 100.0;
    Serial.print("  iPhone 8:    ");
    Serial.print(progressPct, 6);
    Serial.println("% charged");
    Serial.println("------------------------");
    Serial.println();
}

// Future: add voltage bar graph to OLED display
// Would need to track voltage history in a circular buffer

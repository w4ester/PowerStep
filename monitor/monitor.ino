/*
 * PowerStep Energy Monitor - Arduino Nano
 *
 * Pin Layout:
 *   A0  Supercap voltage (through voltage divider)
 *   A1  Raw piezo tap (for step detection)
 *   D2  Green LED  (harvesting active)
 *   D3  Yellow LED (capacitor charging)
 *   D4  Red LED    (capacitor full / ready)
 *   D5  Output toggle switch sense
 */

const int VCAP_PIN = A0;
const int PIEZO_PIN = A1;
const int LED_HARVEST = 2;
const int LED_CHARGE = 3;
const int LED_READY = 4;
const int SWITCH_PIN = 5;

const float VDIVIDER_RATIO = 2.0;
const float VREF = 5.0;

const int STEP_THRESHOLD = 150;
const unsigned long STEP_DEBOUNCE = 300;

const float ENERGY_PER_STEP_MJ = 1.0;

const float VCAP_READY = 4.5;
const float VCAP_LOW = 1.0;

unsigned long totalSteps = 0;
float totalEnergyMJ = 0.0;
unsigned long lastStepTime = 0;
unsigned long lastPrintTime = 0;

void setup() {
    Serial.begin(9600);
    Serial.println("PowerStep Energy Monitor");
    Serial.println("========================");

    pinMode(LED_HARVEST, OUTPUT);
    pinMode(LED_CHARGE, OUTPUT);
    pinMode(LED_READY, OUTPUT);
    pinMode(SWITCH_PIN, INPUT_PULLUP);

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

    updateLEDs(vcap);

    // Check output switch
    if (digitalRead(SWITCH_PIN) == LOW && vcap >= VCAP_READY) {
        Serial.println("** OUTPUT ACTIVE **");
    }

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

    float progressPct = (totalEnergyJ / 25000.0) * 100.0;
    Serial.print("  iPhone 8:    ");
    Serial.print(progressPct, 6);
    Serial.println("% charged");
    Serial.println("------------------------");
    Serial.println();
}

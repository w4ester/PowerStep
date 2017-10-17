/*
 * PowerStep Energy Monitor - Arduino Nano
 *
 * Reads supercap voltage and detects steps
 *
 * Pin Layout:
 *   A0  Supercap voltage (through voltage divider)
 *   A1  Raw piezo tap (for step detection)
 *   D2  Green LED (harvesting active)
 */

const int VCAP_PIN = A0;
const int PIEZO_PIN = A1;
const int LED_HARVEST = 2;

const float VDIVIDER_RATIO = 2.0;
const float VREF = 5.0;

const int STEP_THRESHOLD = 150;
const unsigned long STEP_DEBOUNCE = 300;

unsigned long totalSteps = 0;
unsigned long lastStepTime = 0;

void setup() {
    Serial.begin(9600);
    Serial.println("PowerStep Monitor v0.1");

    pinMode(LED_HARVEST, OUTPUT);
}

void loop() {
    float vcap = readVcap();
    int piezoRaw = analogRead(PIEZO_PIN);

    if (piezoRaw > STEP_THRESHOLD) {
        unsigned long now = millis();
        if (now - lastStepTime > STEP_DEBOUNCE) {
            lastStepTime = now;
            totalSteps++;

            digitalWrite(LED_HARVEST, HIGH);
            delay(50);
            digitalWrite(LED_HARVEST, LOW);

            Serial.print("STEP #");
            Serial.print(totalSteps);
            Serial.print("  vcap=");
            Serial.print(vcap, 2);
            Serial.println("V");
        }
    }

    delay(10);
}

float readVcap() {
    int raw = analogRead(VCAP_PIN);
    return (raw / 1023.0) * VREF * VDIVIDER_RATIO;
}

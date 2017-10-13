/*
 * Multi-piezo parallel test
 * 3 piezos, each with own bridge rectifier,
 * outputs combined to charge a 470uF cap
 *
 * Added step detection on a separate piezo
 */

const int CAP_PIN = A0;
const int STEP_PIN = A1;
const float VREF = 5.0;
const int STEP_THRESHOLD = 100;
const unsigned long STEP_DEBOUNCE = 300;

unsigned long stepCount = 0;
unsigned long lastStep = 0;

void setup() {
    Serial.begin(9600);
    Serial.println("Multi-Piezo Test (3 parallel + step detect)");
    Serial.println("Step on the array...");
    Serial.println();
}

void loop() {
    int raw = analogRead(CAP_PIN);
    float voltage = (raw / 1023.0) * VREF;

    // Step detection
    int stepRaw = analogRead(STEP_PIN);
    if (stepRaw > STEP_THRESHOLD) {
        unsigned long now = millis();
        if (now - lastStep > STEP_DEBOUNCE) {
            lastStep = now;
            stepCount++;
            Serial.print("STEP #");
            Serial.print(stepCount);
            Serial.print("  cap=");
            Serial.print(voltage, 3);
            Serial.println("V");
        }
    }

    delay(10);
}

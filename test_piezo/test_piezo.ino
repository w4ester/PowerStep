/*
 * Single piezo test - read voltage and detect taps
 * Added averaging and better debounce
 */

const int PIEZO_PIN = A0;
const int THRESHOLD = 100;
const unsigned long DEBOUNCE_MS = 300;

unsigned long tapCount = 0;
unsigned long lastTap = 0;
int peakValue = 0;

void setup() {
    Serial.begin(9600);
    Serial.println("Piezo Tap Test v2");
    Serial.println("Tap the piezo disc...");
}

void loop() {
    int raw = analogRead(PIEZO_PIN);

    if (raw > THRESHOLD) {
        unsigned long now = millis();
        if (now - lastTap > DEBOUNCE_MS) {
            // Track peak during this tap
            peakValue = raw;
            delay(5);
            // Read a few more times to catch the peak
            for (int i = 0; i < 5; i++) {
                int r = analogRead(PIEZO_PIN);
                if (r > peakValue) peakValue = r;
                delay(2);
            }

            tapCount++;
            lastTap = now;
            float voltage = (peakValue / 1023.0) * 5.0;
            Serial.print("Tap #");
            Serial.print(tapCount);
            Serial.print("  peak=");
            Serial.print(peakValue);
            Serial.print("  V=");
            Serial.print(voltage, 2);
            Serial.println("V");
        }
    }
    delay(5);
}

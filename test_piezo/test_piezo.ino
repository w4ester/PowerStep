/*
 * Single piezo test - read voltage and detect taps
 */

const int PIEZO_PIN = A0;
const int THRESHOLD = 50;

unsigned long tapCount = 0;

void setup() {
    Serial.begin(9600);
    Serial.println("Piezo Tap Test");
    Serial.println("Tap the piezo disc...");
}

void loop() {
    int raw = analogRead(PIEZO_PIN);
    if (raw > THRESHOLD) {
        tapCount++;
        float voltage = (raw / 1023.0) * 5.0;
        Serial.print("Tap #");
        Serial.print(tapCount);
        Serial.print("  raw=");
        Serial.print(raw);
        Serial.print("  V=");
        Serial.print(voltage, 2);
        Serial.println("V");
        delay(200);  // crude debounce
    }
    delay(5);
}

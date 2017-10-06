/*
 * Single piezo test - just read the voltage
 */

const int PIEZO_PIN = A0;

void setup() {
    Serial.begin(9600);
    Serial.println("Piezo Test");
}

void loop() {
    int raw = analogRead(PIEZO_PIN);
    if (raw > 10) {
        Serial.print("Hit: ");
        Serial.println(raw);
    }
    delay(10);
}

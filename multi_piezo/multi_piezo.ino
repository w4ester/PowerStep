/*
 * Multi-piezo parallel test
 * 3 piezos, each with own bridge rectifier,
 * outputs combined to charge cap
 */

const int CAP_PIN = A0;
const float VREF = 5.0;

void setup() {
    Serial.begin(9600);
    Serial.println("Multi-Piezo Test (3 piezos parallel)");
    Serial.println("Walk on the piezos...");
    Serial.println();
}

void loop() {
    int raw = analogRead(CAP_PIN);
    float voltage = (raw / 1023.0) * VREF;

    // Only print when voltage changes meaningfully
    static float lastPrint = 0;
    if (abs(voltage - lastPrint) > 0.01) {
        Serial.print("Cap: ");
        Serial.print(voltage, 3);
        Serial.println("V");
        lastPrint = voltage;
    }

    delay(100);
}

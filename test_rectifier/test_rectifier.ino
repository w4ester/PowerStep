/*
 * Test single piezo through bridge rectifier
 * charging a 100uF capacitor
 *
 * Measures cap voltage over time
 */

const int CAP_PIN = A0;
const float VREF = 5.0;

void setup() {
    Serial.begin(9600);
    Serial.println("Rectifier + Cap Test");
    Serial.println("Tap the piezo to charge the cap...");
    Serial.println();
    Serial.println("time_ms,voltage");
}

void loop() {
    int raw = analogRead(CAP_PIN);
    float voltage = (raw / 1023.0) * VREF;

    Serial.print(millis());
    Serial.print(",");
    Serial.println(voltage, 3);

    delay(500);
}

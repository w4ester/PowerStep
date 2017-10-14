/*
 * LTC3588 energy harvester test
 *
 * Piezo array -> LTC3588 -> Supercap
 * Monitor supercap voltage on A0
 */

const int VCAP_PIN = A0;
const float VREF = 5.0;
const float VDIVIDER = 2.0;  // 10K/10K divider

void setup() {
    Serial.begin(9600);
    Serial.println("LTC3588 + Supercap Test");
    Serial.println("=======================");
    Serial.println();
    Serial.println("Walk to charge the supercap");
    Serial.println();
}

void loop() {
    int raw = analogRead(VCAP_PIN);
    float vcap = (raw / 1023.0) * VREF * VDIVIDER;

    Serial.print("Vcap: ");
    Serial.print(vcap, 3);
    Serial.print("V  (raw: ");
    Serial.print(raw);
    Serial.println(")");

    delay(1000);
}

/*
 * LTC3588 energy harvester test
 *
 * Piezo array -> LTC3588 -> Supercap
 * Monitor supercap voltage through voltage divider
 *
 * Voltage Divider: Cap+ -> 10K -> A0 -> 10K -> GND
 * This halves the voltage so 5.5V reads as ~2.75V
 */

const int VCAP_PIN = A0;
const float VREF = 5.0;
const float VDIVIDER = 2.0;

unsigned long startTime = 0;

void setup() {
    Serial.begin(9600);
    Serial.println("LTC3588 + Supercap Test");
    Serial.println("=======================");
    Serial.println();
    startTime = millis();
}

void loop() {
    // Average a few readings
    long total = 0;
    for (int i = 0; i < 5; i++) {
        total += analogRead(VCAP_PIN);
        delay(5);
    }
    float avg = total / 5.0;
    float vcap = (avg / 1023.0) * VREF * VDIVIDER;

    float elapsed = (millis() - startTime) / 1000.0;

    Serial.print(elapsed, 1);
    Serial.print("s  Vcap: ");
    Serial.print(vcap, 3);
    Serial.println("V");

    delay(2000);
}

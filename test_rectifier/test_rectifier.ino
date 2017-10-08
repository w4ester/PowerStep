/*
 * Test single piezo through bridge rectifier
 * charging a 100uF capacitor
 *
 * CSV output for plotting in a spreadsheet
 */

const int CAP_PIN = A0;
const float VREF = 5.0;

unsigned long startTime = 0;
float peakVoltage = 0.0;
int tapCount = 0;

void setup() {
    Serial.begin(9600);
    Serial.println("Rectifier + Cap Charge Test");
    Serial.println("==========================");
    Serial.println();
    Serial.println("Tap the piezo to charge the cap.");
    Serial.println("Watch the voltage climb.");
    Serial.println();
    Serial.println("seconds,voltage,peak,taps");
    startTime = millis();
}

void loop() {
    int raw = analogRead(CAP_PIN);
    float voltage = (raw / 1023.0) * VREF;

    if (voltage > peakVoltage) {
        peakVoltage = voltage;
        tapCount++;
    }

    float seconds = (millis() - startTime) / 1000.0;
    Serial.print(seconds, 1);
    Serial.print(",");
    Serial.print(voltage, 3);
    Serial.print(",");
    Serial.print(peakVoltage, 3);
    Serial.print(",");
    Serial.println(tapCount);

    delay(500);
}

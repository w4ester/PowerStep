/*
 * PowerStep BLE Beacon - Arduino Nano 33 BLE
 *
 * Broadcasts step count and voltage over BLE.
 * Powered from supercap.
 *
 * Hardware:
 *   Arduino Nano 33 BLE
 *   A0: Supercap voltage (through divider)
 *   A1: Raw piezo tap
 *
 * BLE Service:
 *   Service UUID: 19B10000-E8F2-537E-4F6C-D104768A1214
 *   Step Count Characteristic (read/notify)
 *   Voltage Characteristic (read)
 */

#include <ArduinoBLE.h>

BLEService stepService("19B10000-E8F2-537E-4F6C-D104768A1214");

BLEUnsignedLongCharacteristic stepCountChar("19B10001-E8F2-537E-4F6C-D104768A1214",
    BLERead | BLENotify);
BLEFloatCharacteristic voltageChar("19B10002-E8F2-537E-4F6C-D104768A1214",
    BLERead);

const int VCAP_PIN = A0;
const int PIEZO_PIN = A1;

const float VDIVIDER_RATIO = 2.0;
const float VREF = 3.3;

const int STEP_THRESHOLD = 150;
const unsigned long STEP_DEBOUNCE = 300;

unsigned long totalSteps = 0;
unsigned long lastStepTime = 0;
unsigned long lastBroadcast = 0;

const unsigned long BROADCAST_INTERVAL = 2000;

void setup() {
    Serial.begin(9600);
    delay(1000);

    Serial.println("PowerStep BLE Beacon");
    Serial.println("====================");

    if (!BLE.begin()) {
        Serial.println("BLE init failed!");
        while (1) { delay(1000); }
    }

    BLE.setLocalName("PowerStep");
    BLE.setAdvertisedService(stepService);

    stepService.addCharacteristic(stepCountChar);
    stepService.addCharacteristic(voltageChar);
    BLE.addService(stepService);

    stepCountChar.writeValue(0);
    voltageChar.writeValue(0.0);

    BLE.advertise();
    Serial.println("BLE advertising as 'PowerStep'");
    Serial.println("Walk to generate steps!");
    Serial.println();
}

void loop() {
    BLE.poll();

    int piezoRaw = analogRead(PIEZO_PIN);

    if (piezoRaw > STEP_THRESHOLD) {
        unsigned long now = millis();
        if (now - lastStepTime > STEP_DEBOUNCE) {
            lastStepTime = now;
            totalSteps++;

            Serial.print("Step #");
            Serial.print(totalSteps);
            Serial.print("  piezo=");
            Serial.println(piezoRaw);
        }
    }

    // Update BLE periodically
    if (millis() - lastBroadcast > BROADCAST_INTERVAL) {
        lastBroadcast = millis();

        float vcap = readVcap();
        stepCountChar.writeValue(totalSteps);
        voltageChar.writeValue(vcap);
    }

    delay(10);
}

float readVcap() {
    int raw = analogRead(VCAP_PIN);
    return (raw / 1023.0) * VREF * VDIVIDER_RATIO;
}

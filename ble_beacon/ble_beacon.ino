/*
 * PowerStep BLE Beacon - Arduino Nano 33 BLE
 *
 * The practical pivot: charging a phone from footsteps
 * is basically impossible (25 million steps for an iPhone 8).
 * But powering a low-energy BLE beacon from walking?
 * That actually works.
 *
 * This broadcasts a step count over BLE so a phone app
 * (or any BLE scanner) can pick it up. The beacon itself
 * runs on harvested energy from the supercap.
 *
 * Real-world use case: step tracking in places without
 * reliable power or WiFi. Think rural health clinics,
 * refugee camps, or just a cool science fair demo.
 *
 * Hardware:
 *   Arduino Nano 33 BLE (has onboard BLE)
 *   Powered from supercap through voltage regulator
 *   A0: Supercap voltage sense (through divider)
 *   A1: Raw piezo tap
 *
 * BLE Service:
 *   Service UUID: 19B10000-E8F2-537E-4F6C-D104768A1214
 *   Step Count Characteristic (read/notify)
 *   Voltage Characteristic (read)
 */

#include <ArduinoBLE.h>

// Custom service UUID
BLEService stepService("19B10000-E8F2-537E-4F6C-D104768A1214");

// Characteristics
BLEUnsignedLongCharacteristic stepCountChar("19B10001-E8F2-537E-4F6C-D104768A1214",
    BLERead | BLENotify);
BLEFloatCharacteristic voltageChar("19B10002-E8F2-537E-4F6C-D104768A1214",
    BLERead);

const int VCAP_PIN = A0;
const int PIEZO_PIN = A1;

const float VDIVIDER_RATIO = 2.0;
const float VREF = 3.3;  // Nano 33 BLE uses 3.3V

const int STEP_THRESHOLD = 150;
const unsigned long STEP_DEBOUNCE = 300;

unsigned long totalSteps = 0;
unsigned long lastStepTime = 0;
unsigned long lastBroadcast = 0;

// Low power: only update BLE every 2 seconds
const unsigned long BROADCAST_INTERVAL = 2000;

void setup() {
    Serial.begin(9600);
    // Don't block on Serial - might be running headless on supercap power
    delay(1000);
    // Don't block on Serial - might be headless on supercap

    Serial.println("PowerStep BLE Beacon");
    Serial.println("====================");

    if (!BLE.begin()) {
        Serial.println("BLE init failed!");
        while (1) {
            delay(1000);
    // Don't block on Serial - might be headless on supercap
        }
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
    // Poll for BLE connections
    BLE.poll();

    int piezoRaw = analogRead(PIEZO_PIN);

    // Step detection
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

    // Update BLE characteristics periodically
    if (millis() - lastBroadcast > BROADCAST_INTERVAL) {
        lastBroadcast = millis();

        float vcap = readVcap();
        stepCountChar.writeValue(totalSteps);
        voltageChar.writeValue(vcap);

        // Print status occasionally
        if (totalSteps % 10 == 0 && totalSteps > 0) {
            Serial.print("Broadcasting: ");
            Serial.print(totalSteps);
            Serial.print(" steps, ");
            Serial.print(vcap, 2);
            Serial.println("V");
        }
    }

    delay(10);
}

float readVcap() {
    int raw = analogRead(VCAP_PIN);
    return (raw / 1023.0) * VREF * VDIVIDER_RATIO;
}

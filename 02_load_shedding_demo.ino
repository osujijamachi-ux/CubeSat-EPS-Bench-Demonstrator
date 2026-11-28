/*
 * Project: Conceptual 1U CubeSat EPS Bench Demonstrator
 * Module: INA219-Based Power Monitoring and Load Shedding
 *
 * Description:
 * Measures the electrical characteristics of a low-voltage
 * LED dummy load using the INA219 sensor and implements
 * threshold-based load shedding using an Arduino Uno.
 *
 * The potentiometer provides an emulated state-of-charge (SOC)
 * input. The dummy load is disconnected at or below 30% SOC
 * and restored at or above 35% SOC, providing a 5-percentage-
 * point hysteresis band.
 *
 * Note: The emulated SOC is not a measurement of actual
 * battery state of charge.
 */

#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;

const byte PAYLOAD_GATE_PIN = 8;
const byte SOC_EMULATOR_PIN = A0;
const float SHED_AT_PERCENT = 30.0;     // turn non-critical load off at or below this
const float RESTORE_AT_PERCENT = 35.0;  // hysteresis prevents rapid switching
bool payloadEnabled = true;

void setup() {
  pinMode(PAYLOAD_GATE_PIN, OUTPUT);
  digitalWrite(PAYLOAD_GATE_PIN, LOW); // fail-safe: dummy payload initially off

  Serial.begin(115200);
  delay(1000);
  Serial.println(F("ms,emulated_SOC_pct,payload_on,bus_V,current_mA,power_mW"));

  if (!ina219.begin()) {
    Serial.println(F("ERROR: INA219 not found. Check I2C wiring."));
    while (true) {
      delay(10);
    }
  }
  ina219.setCalibration_32V_1A();
}

void loop() {
  int raw = analogRead(SOC_EMULATOR_PIN);
  float emulatedSOC = 100.0 * raw / 1023.0;

  // Hysteresis: switch off below 30%; do not restore until above 35%.
  if (payloadEnabled && emulatedSOC <= SHED_AT_PERCENT) {
    payloadEnabled = false;
  } else if (!payloadEnabled && emulatedSOC >= RESTORE_AT_PERCENT) {
    payloadEnabled = true;
  }
  digitalWrite(PAYLOAD_GATE_PIN, payloadEnabled ? HIGH : LOW);

  float bus_V = ina219.getBusVoltage_V();
  float current_mA = ina219.getCurrent_mA();
  float power_mW = ina219.getPower_mW();

  Serial.print(millis());
  Serial.print(',');
  Serial.print(emulatedSOC, 1);
  Serial.print(',');
  Serial.print(payloadEnabled ? 1 : 0);
  Serial.print(',');
  Serial.print(bus_V, 3);
  Serial.print(',');
  Serial.print(current_mA, 1);
  Serial.print(',');
  Serial.println(power_mW, 1);

  delay(1000);
}

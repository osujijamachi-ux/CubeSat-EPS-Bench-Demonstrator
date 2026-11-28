/*
 * Project: Conceptual 1U CubeSat EPS Bench Demonstrator
 * Module: INA219-Based Power Monitoring
 *
 * Description:
 * Acquires bus voltage, load current and calculated power
 * measurements from an INA219 sensor connected to an
 * Arduino Uno.
 *
 * Measurements are sampled at approximately one-second
 * intervals and transmitted through the serial monitor
 * in CSV-compatible format for data recording and analysis.
 *
 * Hardware:
 * - Arduino Uno
 * - INA219 current and voltage sensor
 * - Low-voltage USB power supply
 * - LED dummy load with series resistor
 *
 * Note:
 * This sketch performs power monitoring only. It does not
 * implement MOSFET-controlled load shedding or battery
 * state-of-charge estimation.
 */

#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println(F("ms,bus_V,shunt_mV,load_V,current_mA,power_mW"));

  if (!ina219.begin()) {
    Serial.println(F("ERROR: INA219 not found. Check VCC/GND/SDA/SCL."));
    while (true) {
      delay(10);
    }
  }

  ina219.setCalibration_32V_1A();
}

void loop() {
  float shunt_mV = ina219.getShuntVoltage_mV();
  float bus_V = ina219.getBusVoltage_V();
  float current_mA = ina219.getCurrent_mA();
  float power_mW = ina219.getPower_mW();
  float load_V = bus_V + (shunt_mV / 1000.0);

  Serial.print(millis());
  Serial.print(',');
  Serial.print(bus_V, 3);
  Serial.print(',');
  Serial.print(shunt_mV, 3);
  Serial.print(',');
  Serial.print(load_V, 3);
  Serial.print(',');
  Serial.print(current_mA, 1);
  Serial.print(',');
  Serial.println(power_mW, 1);

  delay(1000);
}
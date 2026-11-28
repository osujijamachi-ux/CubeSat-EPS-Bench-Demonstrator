# Conceptual 1U CubeSat Electrical Power System (EPS)
## and Low-Voltage Power-Monitoring / Load-Shedding Bench Demonstrator

**Project Record — November 2026**  
**Osuji Jamachi Chika**  
Department of Electrical Engineering  
Federal University of Technology, Owerri

## 1. Purpose and Scope

This project examines selected electrical power-system concepts relevant to a 1U CubeSat through two complementary activities: a paper-level conceptual electrical power system (EPS) architecture and a low-voltage bench demonstrator for power measurement and threshold-based load shedding.

The conceptual architecture considers energy collection, storage, regulated distribution, load switching and telemetry. The physical demonstrator measures a low-current LED dummy load and disconnects or restores that load according to a potentiometer-derived emulated state-of-charge (SOC) input.

The work is a student-level conceptual design and bench demonstration. It is not a CubeSat prototype, flight-qualified EPS, aerospace-grade power system, MPPT implementation or battery-management system. The potentiometer does not measure the SOC of a physical battery.

## 2. Design Boundaries and Decisions

| Element | Final decision | Rationale |
|---|---|---|
| Spacecraft EPS | Conceptual architecture only | Establishes the system context without implying flight hardware |
| Energy storage | No physical battery used | Avoids introducing battery charging and protection requirements into this low-voltage demonstrator |
| Solar array and MPPT | Not implemented | Outside the scope of the physical experiment |
| Bench supply | Regulated 5 V USB power bank | Provides the low-voltage source for the dummy load |
| Controller | Arduino Uno | Performs sensor logging and threshold control |
| Measurement | INA219 | Measures bus voltage, shunt-related current and calculated power |
| Load switch | Logic-level N-channel MOSFET | Provides controller-operated switching of the dummy load |
| Emulated SOC input | Potentiometer connected to analogue input A0 | Provides a controllable test variable for threshold logic |
| Dummy payload | LED with series current-limiting resistor | Represents a small non-critical load |

## 3. Conceptual EPS Architecture

The paper-level energy path is:

**Space solar cells → input protection and charge-control stage → protected battery assembly → regulated power buses → protected load switches → onboard computer (OBC), radio, attitude determination and control subsystem (ADCS), and payload.**

Telemetry may include bus voltage, current, battery voltage, temperature and fault status, with reporting to the onboard computer. This architecture is a conceptual framework; no flight components were selected, assembled or tested.

## 4. Bench Demonstrator Architecture

The regulated 5 V USB power bank supplies the LED dummy-load path through the INA219 VIN+ and VIN− terminals. The Arduino Uno, powered through the laptop USB connection during programming and logging, reads the INA219 over I²C and controls the MOSFET from digital pin D8. The potentiometer connected to analogue input A0 provides the emulated SOC signal.

The measurement and controller grounds are common. The MOSFET gate has a pull-down resistor so that the load defaults to OFF while the controller is reset or not actively driving the gate. The LED is connected as a dummy load through a series current-limiting resistor; it is not powered directly from an Arduino I/O pin.

## 5. Requirements and Verification

| ID | Requirement | Verification evidence |
|---|---|---|
| R1 | Distribute a regulated 5 V test bus to a low-current dummy payload | Bench implementation and multimeter observations |
| R2 | Measure bus voltage, current and calculated power at approximately one-second intervals | INA219 serial logs |
| R3 | Disconnect the dummy payload at emulated SOC ≤30% | T2 load-state records |
| R4 | Restore the payload at emulated SOC ≥35% | T2 load-state records |
| R5 | Keep conceptual spacecraft functions distinct from physical bench functions | Architecture description, test records and repository documentation |

## 6. Implementation

The INA219 was configured using the Adafruit INA219 library and the Arduino IDE. The sensor communicated with the Arduino Uno through the I²C interface. The dummy load was supplied separately from the USB power bank, while the Arduino handled measurement and switching control.

The physical implementation used a low-voltage USB supply and a small LED load. No mains supply, bare lithium cells, solar panels or spacecraft hardware were used.

## 7. Test Results

### 7.1 Baseline load measurement

Two T1 logging runs were recorded with the LED load continuously connected. Each run contains 59 samples. The mean measured current was approximately 6.52 mA and 6.84 mA, respectively. The recordings show that the INA219 measurement chain detected the low-current LED load. Differences in average bus voltage between runs were observed and are retained in the experimental dataset.

### 7.2 Load shedding and hysteresis

The control logic was configured to switch the dummy payload OFF at or below 30% emulated SOC and restore it at or above 35%.

- **T2_CSV_1:** OFF at approximately 28.8%; restoration at approximately 40.7%.
- **T2_CSV_2:** OFF at approximately 24.0%; restoration at approximately 35.3%.

Both recordings show the OFF transition at or below the programmed lower threshold and restoration at or above the programmed upper threshold. T2_CSV_2 provides the clearest single illustration of restoration close to the 35% upper threshold, while T2_CSV_1 is retained as a supporting repeat. During the initial portion of the T2 captures, the USB power bank was disconnected; the associated near-zero current represents an unpowered load and is not interpreted as MOSFET-controlled load shedding.

The 30% OFF and 35% restoration thresholds form a hysteresis band. The potentiometer input is an emulated SOC signal and is not a physical battery SOC measurement.

### 7.3 INA219 and multimeter comparison

Three repeated comparisons were documented. The multimeter readings were 5.04 V, 5.05 V and 5.04 V. The corresponding INA219 bus-voltage values visible in the serial-monitor photographs were approximately 4.992–5.000 V. The multimeter therefore read approximately 40–58 mV higher across the photographed observations.

This comparison is a basic credibility check, not a formal calibration. The photographs do not establish exact timestamp-matched instrument pairs or the uncertainty of either instrument.

### 7.4 Reset behaviour

During an Arduino reset with the test bus powered, the LED load turned OFF briefly and returned ON after the sketch resumed while the emulated SOC input was above the restoration threshold. This qualitative observation is consistent with the gate pull-down holding the MOSFET off during the reset transient. The interval was observed approximately rather than measured with a timing instrument.

## 8. Safety, Limitations and Claim Boundaries

The experiment was limited to a regulated low-voltage USB source and a small LED dummy load. It did not include a physical battery, solar generation, MPPT, real SOC estimation, spacecraft bus protection, thermal or vacuum testing, radiation testing, electromagnetic compatibility testing or flight qualification.

Accordingly, the results support claims about INA219 measurement of a low-current bench load and Arduino-controlled threshold load shedding using an emulated SOC input. They do not establish battery performance, orbital energy balance, MPPT performance or spacecraft readiness.

## 9. Outcome

The project produced a conceptual 1U CubeSat EPS architecture and a functioning low-voltage bench demonstrator. The bench system measured an LED dummy load at approximately 7 mA and demonstrated load disconnection and restoration using a 30%/35% hysteresis band. The experimental workbook, raw records, software, photographs and technical brief provide the supporting evidence for the work.

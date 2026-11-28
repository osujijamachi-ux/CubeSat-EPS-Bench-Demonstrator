# Conceptual 1U CubeSat EPS and Low-Voltage Bench Demonstrator

Student project documenting a conceptual 1U CubeSat electrical power system (EPS) architecture together with a low-voltage bench demonstrator for power measurement and threshold-based load shedding.

## Project Overview

The conceptual design considers energy collection, protected storage, regulated distribution, load switching and telemetry.  

The physical demonstrator uses an Arduino Uno, INA219 current/voltage sensor, potentiometer (emulated state-of-charge input), logic-level N-channel MOSFET and an LED dummy load supplied from a regulated 5 V USB power bank.

The controller switches the dummy load **OFF** at or below 30% emulated SOC and restores it at or above 35%. The potentiometer is only a test input — it does not measure the state of charge of a real battery.

## Main Results

- Successful INA219 measurement of a low-current LED load (typically ~7 mA)
- Clear load-shedding behaviour with hysteresis
- Basic voltage credibility check between INA219 and multimeter
- Full raw data, plots and photographs retained

## Scope and Limitations

This is a **low-voltage bench demonstrator** only.  
It is **not** a CubeSat prototype, flight-qualified EPS, or aerospace-grade hardware.  
No real battery pack, solar array, MPPT, orbital environment or spacecraft qualification testing was performed.

## Repository Contents

| File | Description |
|------|-------------|
| `Technical_Brief_Final.pdf` | Main technical report |
| `Design_and_Build_Record_Final.md` | Design decisions, boundaries and test record |
| `Experimental_Data_Organized_Final.xlsx` | Organised measurement data and summaries |
| `01_ina219_logger.ino` | Arduino sketch for basic current/voltage logging |
| `02_load_shedding_demo.ino` | Arduino sketch with load-shedding + hysteresis logic |
| `INA219_Measured_Current_Plot.png` | Current measurement plot |
| `Load-Shedding_Behaviour_Plot.png` | Hysteresis / load-shedding plot |
| `Hardware_photo1.jpg` | Photograph of the assembled bench setup |
| `Hardware_photo2.jpg` | Second photograph of the assembled bench setup |

## Evidence Notes

- The recorded SOC percentages come from a potentiometer and are used only to exercise the threshold logic.
- Near-zero current at the start of some T2 recordings occurred because the power bank was temporarily disconnected (this is disclosed in the data).
- The INA219 vs multimeter comparison is a basic credibility check, not a formal calibration.

---

**Author:** Osuji Jamachi Chika  
**Institution:** Federal University of Technology, Owerri  
**Date:** November 2026

# ESP32 OBD-II Node

An ESP32-based vehicle ECU simulator. It reads simulated sensor values
(engine RPM, coolant temperature, vehicle speed) and encodes them as
OBD-II PIDs inside CAN frames.

**Status:** Work in progress

## Current progress
- [x] Read potentiometer via ADC1 (GPIO34)
- [ ] Map raw ADC values to physical units
- [ ] CAN frame struct + OBD-II PID encoding/decoding
- [ ] OLED dashboard + overheat warning
- [ ] Real CAN bus with ESP32 TWAI + SN65HVD230 transceiver

## Simulation
Run it on Wokwi: <https://wokwi.com/projects/482140989144724481>

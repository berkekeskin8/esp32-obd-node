# ESP32 OBD-II Node

An ESP32-based vehicle ECU simulator. It reads simulated sensor values
(engine RPM, coolant temperature, vehicle speed) and encodes them as
OBD-II PIDs inside CAN frames.

**Status:** Work in progress

## Current progress

- [x] Read potentiometer via ADC1 (GPIO34)
- [x] Read 3 sensors: RPM (GPIO34), coolant temp (GPIO35), speed (GPIO32)
- [x] Map raw ADC values to physical units (0–8000 rpm, -40–140 °C, 0–250 km/h)
- [x] Non-blocking timing with millis()
- [x] CAN frame struct + RPM encoding (OBD-II PID 0x0C)
- [x] Encode coolant temp (PID 0x05) and speed (PID 0x0D), move encoding into functions
- [x] Decode functions + round-trip test (encode → decode → compare)
- [ ] OLED dashboard + overheat warning
- [ ] Real CAN bus with ESP32 TWAI + SN65HVD230 transceiver

## Simulation

Run it on Wokwi: <https://wokwi.com/projects/482140989144724481>

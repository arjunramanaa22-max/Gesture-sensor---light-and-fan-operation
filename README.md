# Gesture-sensor---light-and-fan-operation
Gesture controlled light and 5v fan on/off using ESP32 and APDS-9960 gesture sensor 
left swipe - light on/off
right swipe - fan on/off
swipe up - fan and light on
swipe down - fan and light off
Components -> ESP32, APDS-9960 gesture sensor, LED, 5v fan, relay module, bread board, connecting wires, resistor(220 ohm).
Pin connections,
APDS-9960 to ESP32:
- VCC -> 3V3
- GND -> GND
- SDA -> GPIO21
- SCL -> GPIO22

LED to ESP32:
- Anode (long leg) -> 220 ohm resistor -> GPIO27
- Cathode (short leg) -> GND

Relay Module to ESP32:
- IN -> GPIO26
- GND -> GND
- VCC -> VIN (5V)
- COM -> VIN (5V) (jumpered from ESP32 5V line)
- JD-VCC Jumper -> Cap ON

5V Fan Connections:
- Fan (+) -> Relay NO (Normally Open)
- Fan (-) -> ESP32 GND

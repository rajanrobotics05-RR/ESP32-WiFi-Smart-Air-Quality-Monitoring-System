ESP32 Wi-Fi Smart Air Quality Monitoring System

Rajan Robotics – Vision to Reality

Project Overview

This project demonstrates an experimental air-quality monitoring system using an ESP32 DevKit V1 and MQ-135 gas sensor module.

The MQ-135 sensor provides an analog output that changes in response to various gases and environmental conditions. ESP32 reads this signal through its ADC and displays the raw sensor reading on a smartphone-friendly web dashboard.

An LED and buzzer provide a configurable warning when the reading crosses a user-defined threshold.

The ESP32 creates its own Wi-Fi access point, allowing local monitoring without an internet connection.

Features

- MQ-135 analog sensor monitoring
- Live raw ADC reading
- Smartphone web dashboard
- Configurable warning threshold
- LED warning indication
- Buzzer warning indication
- Sensor status display
- Wi-Fi Access Point operation
- No internet connection required

Hardware Requirements

Component| Quantity
ESP32 DevKit V1| 1
MQ-135 sensor module| 1
LED| 1
220Ω resistor| 1
Active buzzer module| 1
10kΩ resistor| 1
20kΩ resistor| 1
Breadboard and jumper wires| As required

Circuit Connections

MQ-135 to ESP32

MQ-135 module| Connection
VCC| 5V
GND| Common GND
AO| Voltage divider to GPIO34
DO| Not used

Voltage Divider

Use a 10kΩ resistor between MQ-135 AO and ESP32 GPIO34, and a 20kΩ resistor between GPIO34 and GND.

This gives approximately:

[
V_{GPIO}=V_{AO}\times\frac{20}{10+20}
]

For a 5V sensor output, the divided voltage is approximately 3.33V.

Important: Check the actual analog output voltage of your module. Never allow ESP32 GPIO34 to receive more than its permitted input voltage.

Alert Connections

Component| ESP32
LED anode| GPIO18 through 220Ω
LED cathode| GND
Active buzzer signal| GPIO19
Buzzer GND| GND

Use a suitable transistor driver if the buzzer module requires more current than an ESP32 GPIO can provide.

All grounds must be connected together.

Software Requirements

- Arduino IDE
- ESP32 board package
- No external Arduino libraries required for this sketch

Wi-Fi Configuration

The ESP32 creates its own Wi-Fi access point.

Parameter| Value
SSID| Rajan_Robotics
Password| RR123456
Dashboard| http://192.168.4.1
Sensor| MQ-135
Analog input| GPIO34

How to Use

1. Assemble the MQ-135 voltage divider circuit.
2. Connect the LED and active buzzer module.
3. Connect the MQ-135 module to a suitable 5V supply.
4. Ensure ESP32 and sensor grounds are common.
5. Upload the Arduino sketch.
6. Open Serial Monitor at 115200 baud.
7. Allow the MQ-135 sensor to warm up and stabilize.
8. Connect your smartphone to Rajan_Robotics.
9. Enter password RR123456.
10. Open http://192.168.4.1.
11. Observe the raw sensor reading.
12. Set an experimental warning threshold using the dashboard.
13. Test the LED and buzzer alert operation.

Working Principle

1. MQ-135 responds to changes in the surrounding gas environment.
2. The sensor module produces an analog output.
3. A voltage divider scales the signal to a level suitable for ESP32.
4. ESP32 reads the signal through its ADC on GPIO34.
5. The firmware compares the raw ADC reading with the selected threshold.
6. If the reading crosses the threshold, the LED and buzzer are activated.
7. ESP32 provides the sensor reading and warning status through a Wi-Fi web dashboard.

Sensor Reading and Interpretation

This project displays a raw ADC reading, not a calibrated gas concentration or certified Air Quality Index.

The MQ-135 has a broad response to multiple gases and environmental conditions. Its reading is affected by sensor warm-up, temperature, humidity, ageing, supply voltage and calibration.

The dashboard's warning threshold is an experimental value that must be selected after observing the sensor under controlled conditions.

Do not interpret the displayed reading as a measurement of a particular gas or as proof that indoor air is safe.

Applications

- Educational gas-sensor demonstrations
- Embedded systems laboratory projects
- Experimental environmental monitoring
- IoT sensor demonstrations
- Threshold-based alert prototypes

Learning Outcomes

- MQ-135 gas sensor interfacing
- ESP32 ADC measurement
- Voltage-divider design
- Analog signal conditioning
- Threshold-based alert programming
- LED and buzzer interfacing
- ESP32 Wi-Fi Access Point configuration
- Web server development
- Sensor warm-up and calibration concepts

Troubleshooting

Sensor reading remains zero

- Check the MQ-135 power supply.
- Check AO wiring and voltage divider.
- Confirm GPIO34 is connected correctly.

ESP32 resets unexpectedly

- Check the 5V supply capacity.
- Ensure sensor and ESP32 grounds are connected.
- Check buzzer current and use a driver if necessary.

Warning is always active

- Observe the sensor's readings after warm-up.
- Adjust the experimental threshold.
- Check for incorrect voltage-divider wiring.

Dashboard does not open

- Connect to Rajan_Robotics.
- Open http://192.168.4.1.
- Check the Serial Monitor for the access-point IP.

Safety and Limitations

- MQ-135 is an educational, broad-response gas sensor, not a certified air-quality monitor.
- It cannot reliably identify individual gases using raw ADC readings.
- It does not provide certified AQI or ppm values in this project.
- Do not use this prototype as a smoke alarm, gas-leak detector or life-safety device.
- MQ sensor heaters become hot during operation.
- Use a stable supply and avoid touching the sensor's heated element.
- Ensure adequate ventilation when experimenting.
- Do not deliberately expose the sensor to hazardous gases.

Project Information

Project Number: 26
Project Name: ESP32 Wi-Fi Smart Air Quality Monitoring System
Controller: ESP32 DevKit V1
Sensor: MQ-135
Analog Input: GPIO34
LED: GPIO18
Buzzer: GPIO19
Organisation: Rajan Robotics
Tagline: Vision to Reality
Registration: UDYAM-TN-27-0023934

License

This project is provided for educational and demonstration purposes. You may adapt it for learning and non-commercial projects with appropriate attribution.
---
![ESP32 Wi-Fi Smart Air Quality Monitoring System - Rajan Robotics](ESP32_WiFi_Smart_Air_Quality_Monitoring_System.png)
---

Rajan Robotics – Vision to Reality

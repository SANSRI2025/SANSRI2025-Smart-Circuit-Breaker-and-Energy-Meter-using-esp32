 ⚡ Smart Circuit Breaker and Energy Meter using ESP32

A real-time IoT-based Smart Energy Monitoring and Protection System designed using ESP32. This project continuously monitors voltage, current, and power consumption while providing automatic protection against over-voltage and over-current conditions.


 🚀 Features

 📊 Real-time Voltage, Current, and Power Monitoring
 📱 IoT Monitoring using Blynk Mobile Application
 ⚡ Automatic Circuit Breaker (Relay Trip)
 🔔 Buzzer Alert for Fault Conditions
 🖥️ LCD Display for Live Data
 🔌 Remote ON/OFF Control via Mobile
 🛡️ Over Voltage Protection
 🛡️ Over Current Protection



 ## Working Principle

- The load (LED 1) is controlled remotely using the Blynk mobile app.
- Initially, the load is OFF and can be turned ON/OFF through the phone.
- When ON, LED 1 glows indicating normal operation.
- The system continuously monitors voltage, current, and power.
- LED 2 with a switch is used to create an overcurrent condition.
- When activated, current exceeds the safe limit.
- The ESP32 detects the fault and trips the relay automatically.
- The circuit is disconnected, buzzer alert is activated, and warning is shown on LCD and Blynk.
- Even after the circuit is tripped due to a fault, the system allows the user to remotely reset and restore the power through the mobile application.

 🧰 Components Used

- ESP32 Dev Module
- ACS712 Current Sensor (5A)
- Voltage Sensor Module
- 16x2 LCD with I2C
- Relay Module
- Buzzer
- Bulbs (Load)
- Switch
- Connecting Wires
- Power Supply
- Blynk IoT Platform


 🔌 Pin Connections

| Component           | ESP32 Pin|
|---------------------|----------|
| Voltage Sensor      | GPIO 34  |
| ACS712 Current      | GPIO 35  |
| Relay               | GPIO 26  |
| Buzzer              | GPIO 2   |
| LCD SDA             | GPIO 21  |
| LCD SCL             | GPIO 22  |


 📚 Libraries Used

- WiFi.h
- BlynkSimpleEsp32.h
- ACS712.h
- Wire.h
- LiquidCrystal_I2C.h


📸 Project Output

Image 1 (Normal ON via Mobile):

Load is turned ON using the mobile application. LED 1 glows, and real-time voltage, current, and power are displayed on the LCD and Blynk dashboard.
(images/project_on.jpg)

Image 2 (Overcurrent Condition):

When LED 2 is activated using the switch, the current exceeds the limit. The smart circuit breaker detects the fault and trips the circuit automatically.
(images/overcurrent_trip.jpg)

📱 Blynk Dashboard

- Displays real-time voltage, current, and power
- Allows remote control of relay
- Shows system status (ON/OFF)


 ⚠️ Safety Note

> Do not upload your WiFi credentials or Blynk Auth Token to public repositories. Replace them with placeholders before uploading.


 📈 Applications

- Smart Home Energy Monitoring
- Industrial Load Protection
- Electrical Safety Systems
- IoT-based Energy Management


🔥 Future Improvements

- Add cloud data logging (ThingSpeak / Firebase)
- Mobile notifications for faults
- Energy consumption history tracking
- AI-based load prediction


👨‍💻 Author

**SriKumaran G**
Electrical and Electronics Engineering
Embedded Systems & IoT Enthusiast


⭐ Support

If you like this project, consider giving it a ⭐ on GitHub!
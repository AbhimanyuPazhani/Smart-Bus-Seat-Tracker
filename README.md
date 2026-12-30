# 🚌 Smart Bus Seat Tracker

**Where is my bus, and will I get a seat?** This IoT device answers both, live on a phone.

![ESP8266](https://img.shields.io/badge/Controller-ESP8266-1d4f73)
![Arduino C++](https://img.shields.io/badge/Code-Arduino%20C%2B%2B-00979D)
![Blynk IoT](https://img.shields.io/badge/App-Blynk%20IoT-23C48E)
![License: MIT](https://img.shields.io/badge/License-MIT-lightgrey)

> 🏆 **Selected in the Top 1000 ideas of Naan Mudhalvan Niral Thiruvizha 2.0 (2025)**, the Tamil Nadu statewide hackathon for final year engineering students. Our team, **The Elite Club**, received a **₹10,000 grant** to build the prototype.

<p align="center">
  <img src="Images/prototype.jpg" alt="Prototype with LCD, keypad, two buttons and camera module" width="300">
  &nbsp;&nbsp;
  <img src="Images/blynk-dashboard.png" alt="Blynk dashboard showing stop name, latitude, longitude and 45 free seats" width="300">
</p>
<p align="center"><em>Our working prototype and its Blynk dashboard, from the original project</em></p>

## 🎥 Demo

**[▶ Watch the demo video (Google Drive)](https://drive.google.com/drive/folders/1QUEUjdREcthgucfWZRNEkTWNJ1-AZj1D?usp=drive_link)**

We recorded the prototype and the Blynk app side by side. The demo version started with **50 seats**.

| Location | Action | Free seats |
|---|---|---|
| ACGCET | Start | 50 |
| ACGCET | 5 tickets entered | 45 |
| CSIR-CECRI | GPS detects the stop, 5 seats freed automatically | 50 |
| CSIR-CECRI | 8 tickets entered | 42 |
| Alagappa Mgt | GPS detects the stop, 8 seats freed automatically | 50 |

*The demo used the original project code. The code in this repository is a newer version.*

## At a glance

| | |
|---|---|
| **Problem** | Passengers cannot see where a bus is or whether it has free seats |
| **Solution** | A low-cost device in the bus that shares its location and free seats |
| **Key idea** | Seats are counted by destination, so no seat sensors are needed |
| **Built with** | ESP8266, GPS, keypad, LCD, Arduino C++, Blynk |
| **Type** | Final year ECE project, team of four, 2025 |

## The challenge

Niral Thiruvizha gives students real problems to solve. We chose the one on tracking government buses with GPS, so that passengers can see arrivals, seat availability and route information.

We focused on two parts: **live location** and **live seat availability**.

## How it works

This is how the current code is designed to work:

1. **The conductor enters a ticket.** Choose the destination stop on the keypad, then type the number of tickets.
2. **The seat count goes down.** The device subtracts the tickets from the 50 seats.
3. **GPS follows the bus.** The device checks its distance to each stop every 2 seconds.
4. **Seats become free automatically.** When the bus comes within 60 m of a stop, the seats of passengers going there are released.
5. **Passengers see it live.** Location, speed and free seats go to the Blynk app over Wi-Fi.

**Example:** At ACGCET, 4 passengers buy tickets to CSIR-CECRI and 1 to Alagappa Mgt, so 45 seats are free. At CSIR-CECRI, only the 4 seats are released and the count becomes **49**. The last passenger's seat stays taken until Alagappa Mgt.

## System design

<p align="center">
  <img src="Images/block-diagram.png" alt="Block diagram: GPS, buttons, LCD and keypad connected to the ESP8266, which sends data to Blynk over Wi-Fi" width="700">
</p>

| Part | Job | Connection |
|---|---|---|
| ESP8266 | Main controller and Wi-Fi | – |
| GPS module | Position and speed | D7 (serial, 9600 baud) |
| 16x2 LCD | Shows location and free seats | I2C, address 0x27 |
| 4x4 keypad with PCF8574 | Ticket entry | I2C, address 0x20 |
| Enter and Cancel buttons | Confirm or clear an entry | D5 and D6 |

The I2C bus uses D2 (SDA) and D1 (SCL).

## Skills used

- **Embedded programming:** Arduino C++, timers, button debouncing, keypad scanning
- **Hardware interfacing:** I2C, serial communication, GPS, LCD
- **IoT:** Wi-Fi, Blynk cloud and mobile dashboard
- **Problem solving:** freeing seats by GPS position instead of adding a sensor to every seat
- **Teamwork and documentation:** team project, prototype and full technical report

## Project status

| Item | Status |
|---|---|
| Prototype | ✅ Built and demonstrated on video |
| Code in this repository | 🔄 Rewritten after the project, not yet tested on hardware |
| Live camera video | 📌 Planned |

## Run it yourself

1. Install the ESP8266 board package in the Arduino IDE.
2. Install these libraries: `Blynk`, `TinyGPSPlus` and an ESP8266-compatible `LiquidCrystal_I2C`.
3. Open [`Bus_tracking.ino`](Bus_tracking/Bus_tracking.ino).
4. Add your Blynk template ID and token, and your Wi-Fi name and password. **Never upload these to GitHub.**
5. Add the latitude and longitude of each stop. A stop is ignored until you do this.
6. In Blynk, create these datastreams: V0 free seats, V1 latitude, V2 longitude, V3 speed, V4 location.

## What comes next

- Test the new code in a moving bus
- Save the seat count, so a power cut does not reset it
- Let the conductor undo a wrong ticket
- Show live video from the ESP32-CAM
- Estimate arrival times

## Full report

📄 [Read the project report (PDF)](Docs/Bus_Tracking_Report_ESP8266.pdf) for the flowcharts, design details, limits and references.

## Team: The Elite Club

- Abhimanyu P ([GitHub](https://github.com/AbhimanyuPazhani))
- Jeevanantham V
- Malaiarasan P
- Manikandan E

**Guide:** Dr. G. Karpagarajesh, Associate Professor, ECE

Alagappa Chettiar Government College of Engineering and Technology (ACGCET), Karaikudi

## License

[MIT License](LICENSE)

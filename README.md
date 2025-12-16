# Multiple-ESP32-control-over-MQTT
This project describes how I controlled multiple automatic doors in a garage from my phone, using an ESP32 board at each door, and a server running on a windows PC.

---
# Features
**Multiple ESP32 devices** Controlled by a single UI
**Mobile-device-friendly user interface** easily with Node-RED
**Extensible and modifiable** with bi-directional communication between ESP-clients and Node-RED server

---
# System Architecture

- **Devices (ESP32)**: subscribe to commands, publish state/telemetry
- **Broker (Mosquitto)**: central message bus
- **Controller (Node-RED)**: UI and access control

<p align="center">
  <img src="diagram.png">
</p>

---
# Description:
The aim of this project was to be able to remotely control **5 garage doors cost-efficiently** on site. 
The manufacturers RF-remote solution cost over 100€ per door, before factoring in 5 channel remotes. 
By providing control from a **smartphone friendly webUI**, the system became more practical and cheap.

**ESP8266 NodeMCU V1.0** boards were used here for their cheaper cost, since the project wouldn't benefit from any of the advanced feaetures in the newer **ESP32**.
In my instance the garage doors had **MFZ Ovitor CS 310** controllers, providing screw terminals for up/down/stop controls and **24 V DC**. 
**Mini 560 PRO** DC-DC step-down boards were used to provide **5 V DC** for the **NodeMCU** and **4-relay module**.

I no longer have access to any doors I would need to control, and did not document this project well while I did, so this is the only low-quality video I have of the full system at work:
<p align="center">
	<video src="path/to/video.mp4" width="540" height="960" controls></video>
</p>
(If the video doesn't load, you may need to download it <a href="doors.mp4">here</a>)

---
# Bill of materials

- PC to run the server on (Windows was used here)
- Wifi connection to each door

The prices fluctuate, but I was able to aqquire these parts for less than 10€ per door:
- ESP32 or similar (NodeMCU V1.0: https://www.aliexpress.com/item/1005006246641996.html) 3.25€
- 5V DC regulator (Mini 560 PRO: https://www.aliexpress.com/item/1005001629723875.html) 2.20€
- 3 relays with optocouplers (4-relay module: https://www.aliexpress.com/item/1005002867727977.html) 3.43€
- Jumper wires

---
# Installation

See <a href="/NodeMCU"> NodeMCU </a> folder for client setup, <a href="/MQTT">MQTT</a> and <a href="/node-red">node-red</a> for server setup
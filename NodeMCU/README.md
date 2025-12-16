# NodeMCU Client setup

For the hardware here, we have NodeMCU ESP8266 boards. If you have similar but different hardware, you will need to adapt this guide a bit.

To program these with the Arduino IDE we need to make some preparations. Install Arduino IDE from
https://www.arduino.cc/en/software/

And follow this tutorial to get NodeMCU boards installed:
https://projecthub.arduino.cc/PatelDarshil/getting-started-with-nodemcu-esp8266-on-arduino-ide-b193c3

If your NodeMCU doesn't work straight out of the box, you might need to flash a bootloader on it, with this software:
https://github.com/nodemcu/nodemcu-flasher

When you get a blink sketch working, we can proceed. Use this tutorial to install the library named PubSubClient:
https://docs.arduino.cc/software/ide-v1/tutorials/installing-libraries/

Copy door-control.ino provided here, to your Arduino IDE. Let's start editing!

First off, we give a nime to this client. Here it is espClient5
```
WiFiClient espClient5;
PubSubClient client(espClient5);
```

Feel free to change it to reflect your situation. Then we set the pins that control the door. Our door has 3 buttons; up, down and stop:
```
const int upPin = 5;
const int dnPin = 4;
const int stopPin = 0;

```

Inside void setup(), we need to setup our wifi and MQTT connections. Insert your wifi details in 
```
WiFi.begin("SSID-here", "Wifi-Password");
```

And MQTT server IP address in
```
client.setServer("192.168.0.100", 1883);
```

Next, edit inside the void callback() function. Change the lines
```
if (String(topic) == "door5") {
```
and the 3 instances of
```
client.publish("door5", "Listening..");
```

To the topic dedicated to this client. You can edit the time each button is held down, by adjusting the delay() values. For my doors, these values ensured consistently registered button presses. As you can see, the open and close commands first press the stop button, and then their respective buttons. This was required on my doors to change direction, if the door was already moving. 

There is two more lines to edit, in void reconnect(). Change espClient5 to the name you set earlier for this device, and input your MQTT credentials (see <a href="/MQTT">MQTT setup</a>) here:
```
if (client.connect("espClient5", "mqtt-username", "mqtt-password")) {
```

And finally set the desired topic, in
```
client.subscribe("door5");
```

And the software is complete! Upload this sketch to your NodeMCU, and watch your mosquitto terminal window. You should see a connection from this client. You can log into your Node-RED UI and press a button to send a message to this client. This client should then react, and reply to this message with "Listening...". If so, everything is as it should, and we can move on to the hardware part!

---

The exact setup will depend on your door, but for mine, I found a manual containing instructions on where to connect remote buttons for the operation of the door. There was also a 24V DC supply inside the door controller for accessories. This is where I connected my mini560 DC-DC regulator to, to receive 5V DC for my electronics. The output of this regulator is then connected to the VIN (not 3.3V !!) and GND pins of the NodeMCU, and VCC and GND for the 4 relay board. Jumpers can then be connected from the NodeMCU pins (0, 4 and 5 in my example) to the input pins on the relay board, to drive those relays.

With my door, the close button was operated by opening the switch, and open and down buttos by closing it. Each relay has a normally-open and normally-closed pin connected to the center pin, so I connceted the normally-closed side and center pin to the close pins of my door, and normally-open and center pins of the up and down relays to the up and down pins of the door. With this part complete, the project was fully functional.
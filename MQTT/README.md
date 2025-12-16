# MQTT setup

The backbone of this system is the MQTT broker, that receives and sends messages to the ESP32 clients and node-red UI server. For this I used the Eclipse foundation's mosquitto broker, available at:
https://mosquitto.org/download/

After installation, navigate to the installation directory and open a terminal window. Create a password file, with a chosen username and password to secure your MQTT traffic with:
```
mosquitto_passwd -c <password file> <username> <password>
```

And move it some place safe. Here it was stored in C:/Users/Matti/Desktop/mqtt. Then edit mosquitto.conf inside the installation directory. Example configuration given here opens mosquitto on port 1883, disables access without a username and password, and then points to the password file. After the configuration is saved, we can start mosquitto with 
```
mosquitto -v -c mosquitto.conf
```

Or with the batch script mosquitto.bat provided here, from anywhere. Mosquitto runs while the terminal window is open, and we are done with this part. Head over to <a href="/node-red">Node-RED setup</a>
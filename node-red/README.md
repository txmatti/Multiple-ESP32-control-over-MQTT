# Node-RED setup

Node-RED is the software used to run the UI and send commands to the clients, through the MQTT broker (mosquitto). Node-RED requires node.js to run, so install that first from:
https://nodejs.org/en/download

After node.js is installed, Node-RED can be installed by opening a terminal window and running
```
npm install -g --unsafe-perm node-red
```

We also need the node-red-dashboard extension to handle our UI, install with
```
npm i node-red-dashboard
```

Node-RED can then be run (by default on port 1880) with
```
node-red
```

Node-RED files can then be found (on windows) under C:\Users\Current user\\.node-red. We need to create passwords for an admin account that can access and modify the UI, and possibly a user account, for accessing it. This can be achieved by opening another terminal window and running
```
node-red admin hash-pw
```

And then inputting a password. To proceed, copy settings.js and flows.json from here to the Node-RED directory, overwrite, and edit settings.js. Comment out any parts you don't wish to use, set the admin and door_user usernames and copy in the hashes previously created. Save this file and re-run Node-RED.

We are now ready to go edit the flows. Open a browser and navigate to localhost:1880/admin (or wherever you changed this path to), and login with your admin account. You should be greeted with a similar looking page:
<p align="center">
  <img src="screenshots/admin1.PNG">
</p>

In the middle we find the important parts. You can see Open, Close and Stop buttons connected to two doors, and a 60s delay that will close a door after it has been opened. We need to edit the MQTT nodes (labeled door1 and door2). By double-clicking on one of these nodes, you can see its properties. Server is set to 192.168.0.101:1883, my computers local IP address and the port that mosquitto is on. Click the pencil next to this to open the MQTT configuration.
<p align="center">
  <img src="screenshots/admin2.PNG">
</p>

Here we need to set the MQTT server IP (can also be external), port and then over on the security tab, our MQTT username and password we set when setting up mosquitto (see <a href="/MQTT">MQTT setup</a>). After finishing, click the red Update button, and we are ready. You can hit the red Deploy to save changes, or edit the flows further.

If you want to control more doors, you can copy-and-paste the groups containing the buttons, and MQTT-out -> text node for each door. Then double click the new MQTT nodes and set the 'topic' field to door3 or whatever you want, double click the text node and set the Label field, and move the UI elements (buttons and text node) to a new UI group by clicking the yellow highlighted plus sign
<p align="center">
  <img src="screenshots/admin3.PNG">
</p>

Name this new group, and put it in the Door controller 1.0 tab. At the very top right, you will find a little triangle. Clicking on it and selecting Dashboard, will open a menu where you can reorder the groups and other elements in the UI by dragging them around. After deploying these changes, you will have an UI like this at localhost:1880
<p align="center">
  <img src="screenshots/ui.PNG">
</p>

That's it! You can of course customize your UI however you want. MQTT in nodes can be used to receive data to the UI from ESP32 clients, and MQTT out nodes to send messages out. ESP clients listen on a given topic, and can be modified to send out whatever MQTT messages and react to received messages however you would like. The possibilities are literally endless. Now to setup your clients, go to <a href="/NodeMCU">NodeMCU setup</a>
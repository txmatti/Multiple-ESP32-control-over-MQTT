
#include <ESP8266WiFi.h>
#include <PubSubClient.h>

// This is the 5th ESP32
WiFiClient espClient5;
PubSubClient client(espClient5);

const int upPin = 5;
const int dnPin = 4;
const int stopPin = 0;


void setup()
{
  Serial.begin(115200);
  Serial.println();
  // Connect to a wifi network
  WiFi.begin("SSID-here", "Wifi-Password");

  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  Serial.print("Connected, IP address: ");
  Serial.println(WiFi.localIP());
  // Connect to an MQTT server, here it is on 192.168.0.100
  client.setServer("192.168.0.100", 1883);
  client.setCallback(callback);

  pinMode(upPin, OUTPUT);
  pinMode(dnPin, OUTPUT);
  pinMode(stopPin, OUTPUT);
  digitalWrite(upPin, HIGH);
  digitalWrite(dnPin, HIGH);
  digitalWrite(stopPin, HIGH);
  
}

// This function is executed when a message arrives on the subscribed topic
void callback(char* topic, byte* message, unsigned int length) {
  Serial.print("Message arrived on topic: ");
  Serial.print(topic);
  Serial.print(". Message: ");
  String messageTemp;
  // Parse the message to a string
  for (int i = 0; i < length; i++) {
    Serial.print((char)message[i]);
    messageTemp += (char)message[i];
  }
  Serial.println();

  // This ESP is only subscribed to door5, but this check could be used
  // to differentiate when subscribed to multiple topics
  if (String(topic) == "door5") {
    Serial.print("Changing door to ");
    if(messageTemp == "open"){
      Serial.println("Open");
	  // The door is stopped
      digitalWrite(stopPin, LOW);
      delay(200);
      digitalWrite(stopPin, HIGH);
      delay(300);
	  // And then sent a command to open
      digitalWrite(upPin, LOW);
      delay(200);
      digitalWrite(upPin, HIGH);

      client.publish("door5", "Listening..");
      
    }
    else if(messageTemp == "close"){
      Serial.println("Closed");
	  // Door gets stopped
      digitalWrite(stopPin, LOW);
      delay(200);
      digitalWrite(stopPin, HIGH);
	  // Then told to close
      delay(300);
      digitalWrite(dnPin, LOW);
      delay(200);
      digitalWrite(dnPin, HIGH);

      client.publish("door5", "Listening..");
      
    }
    else if(messageTemp == "stop") {
      Serial.println("Stop");
	  // Door is told to stop
      digitalWrite(stopPin, LOW);
      delay(1000);
      digitalWrite(stopPin, HIGH);

      client.publish("door5", "Listening..");
    }
  }
}

void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Attempt to connect
    if (client.connect("espClient5", "mqtt-username", "mqtt-password")) {
      Serial.println("connected");
      // Subscribe
      client.subscribe("door5");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      // Wait 5 seconds before retrying
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}

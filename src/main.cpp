#include <Arduino.h>
#include <Wire.h>
#include "UltrasonicSensor.h"
#include "LCDdisplay.h"
#include <WiFi.h>
#include <PubSubClient.h>

#define TRIG_PIN 5
#define ECHO_PIN 18
#define RED_LED 12

UltrasonicSensor ultraSensor(TRIG_PIN, ECHO_PIN);
LCD lcd;

const char* ssid = "TP-Link_468E";
const char* password = "51641832";

const char *mqtt_broker = "test.mosquitto.org";
const char *topics[] = {"esp32/ultrasonic"};
const char *mqtt_username = "";
const char *mqtt_password = "";
const int mqtt_port = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

void callback(char* topic, byte* payload,  unsigned int length) {
  Serial.print("Message arrived from topic: ");
  Serial.println(topic);
  Serial.print("Payload: ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

void setup() {
  Serial.begin(9600);
  delay(1000);

  WiFi.begin(ssid, password);
  Serial.println("\nConnecting");

  while(WiFi.status() != WL_CONNECTED){
      Serial.print(".");
      delay(100);
  }

  Serial.println("\nConnected to the WiFi network");
  Serial.print("Local ESP32 IP: ");
  Serial.println(WiFi.localIP());

  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback);
  while (!client.connected()) {
      String client_id = "esp32-client-";
      client_id += String(WiFi.macAddress());
      Serial.printf("The client %s connects to the public MQTT broker\n", client_id.c_str());
      if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
          Serial.println(" MQTT broker connected");
      } else {
          Serial.print("failed with state ");
          Serial.print(client.state());
          delay(2000);
      }
  }
  for (auto topic : topics) {
    client.subscribe(topic);
  }

  Wire.begin(21, 22);

  ultraSensor.begin();
  lcd.begin();

  pinMode(RED_LED, OUTPUT);
}

void loop() {
  float distance = ultraSensor.getDistance();
  Serial.println(distance);
  lcd.printLine(0, "Dist: " + String(distance));
  if (distance < 10) {
    digitalWrite(RED_LED, HIGH);
  } else {
    digitalWrite(RED_LED, LOW);
  }
  char msg[50];
  sprintf(msg, "Distance: %.2f", distance);
  client.publish(topics[0], msg);
  client.loop();
  delay(1000);
}

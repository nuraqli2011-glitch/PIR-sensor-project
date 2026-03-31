#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>

const char *ssid = "AyamGuring";
const char *password = "SaeTenan@1213";

const char *mqtt_broker = "13826c0ed2444fd6a54d96c4bedd64f5.s1.eu.hivemq.cloud";
const char *mqtt_username = "hamizan";
const char *mqtt_password = "iZAN20092011$";
const int mqtt_port = 8883;

const char *topic = "sensor/pir";
const char *topicAlert = "sensor/pir/Alert";

int pirSensorPin = 27;
int ledPin = 26;

WiFiClientSecure espClient;
PubSubClient client(espClient);

TaskHandle_t Task0;


volatile int pirState = LOW;

void mqttTask(void *pvParameters) {
  mqttSetup();

  for (;;) {
    if (!client.connected()) {
      mqttSetup();
    }
    client.loop();

    
    if (pirState == HIGH) {
      client.publish(topic, "Motion detected");
      client.publish(topicAlert, "ada pencuri segera lapor");
    } else {
      client.publish(topic, "No Motion detected");
      client.publish(topicAlert, "aman brither");
    }

    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

void setup() {
  pinMode(pirSensorPin, INPUT);
  pinMode(ledPin, OUTPUT);

  Serial.begin(115200);
  wifiSetup();

  xTaskCreatePinnedToCore(
    mqttTask,
    "Task0",
    10000,
    NULL,
    1,
    &Task0,
    0  
  );
  delay(500);
}

void loop() {
  pirState = digitalRead(pirSensorPin); 

  if (pirState == HIGH) {
    digitalWrite(ledPin, HIGH);
    Serial.println("Motion detected");
  } else {
    digitalWrite(ledPin, LOW);
  }
  delay(100);
}
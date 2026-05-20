#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Luis5";
const char* password = "Mirichi1";
const char* mqtt_server = "cppcs2600viknesh.duckdns.org";

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected!");
}

void callback(char* topic, byte* message, unsigned int length) {
  String msg = "";
  for (int i = 0; i < length; i++) msg += (char)message[i];
  
  Serial.println("=== TIC-TAC-TOE ===");
  
  if (String(topic) == "tictactoe/board") {
    Serial.println("Board: " + msg);
    Serial.println(" " + String(msg[0]) + " | " + String(msg[1]) + " | " + String(msg[2]));
    Serial.println("---|---|---");
    Serial.println(" " + String(msg[3]) + " | " + String(msg[4]) + " | " + String(msg[5]));
    Serial.println("---|---|---");
    Serial.println(" " + String(msg[6]) + " | " + String(msg[7]) + " | " + String(msg[8]));
  }
  
  if (String(topic) == "tictactoe/status") {
    Serial.println("Status: " + msg);
  }

  if (String(topic) == "tictactoe/move") {
    Serial.println("Move: " + msg);
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.println("Connecting to MQTT...");
    if (client.connect("ESP32TicTacToe")) {
      Serial.println("Connected!");
      client.subscribe("tictactoe/board");
      client.subscribe("tictactoe/status");
      client.subscribe("tictactoe/move");
    } else {
      delay(5000);
    }
  }
}

void setup(){
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  // Read player input from Serial Monitor
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() > 0) {
      Serial.println("Sending move: " + input);
      client.publish("tictactoe/move", ("X:" + input).c_str());
    }
  }
}

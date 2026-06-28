#include <esp_now.h>
#include <WiFi.h>

int xPin = 32;
int yPin = 33;
int thrustPin = 35;

int x;
int y;
int thrust;

bool status = HIGH;

uint8_t broadcastAddress[] = {0xA8, 0x42, 0xE3, 0x4B, 0x23, 0x5C};
//08:b6:1f:34:b9:48
//a8:42:e3:4b:23:5c

typedef struct message {
    int x;
    int y;
    int thrust;
} message;

message mes;

esp_now_peer_info_t peerInfo;

String success;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
  if (status ==0){
    success = "Delivery Success :)";
  }
  else{
    success = "Delivery Fail :(";
  }
  
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(xPin,INPUT);
  pinMode(yPin,INPUT);
  pinMode(thrustPin,INPUT);

  pinMode(34,OUTPUT);

  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  // Add peer
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
}

void loop() {
  // put your main code here, to run repeatedly:

  x = analogRead(xPin);
  y = analogRead(yPin);
  thrust = analogRead(thrustPin);
  Serial.print(x);
  Serial.print(" ,");
  Serial.println(y);
  Serial.println(thrust);

  mes.x = x;
  mes.y = y;
  mes.thrust = thrust;

  
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &mes, sizeof(mes));
  //digitalWrite(34,status);
  //status != status;

  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }
  delay(1000);
}

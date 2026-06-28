#include <esp_now.h>
#include <WiFi.h>
//#include <ESP32Servo.h>

typedef struct message {
    int x;
    int y;
    int thrust;
} message;

int x;
int y;
int thrust;

message mes;

esp_now_peer_info_t peerInfo;

//Servo steer;

int steerPin = 32;

void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&mes, incomingData, sizeof(mes));
  Serial.print("Bytes received: ");
  Serial.println(len);
  x = mes.x;
  y = mes.y;
  thrust = mes.thrust;
  
  Serial.print(x);
  Serial.print(" , ");
  Serial.println(y);
  Serial.println(thrust);
}



void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  /*
  ESP32PWM::allocateTimer(0);
	ESP32PWM::allocateTimer(1);
	ESP32PWM::allocateTimer(2);
	ESP32PWM::allocateTimer(3);
	steer.setPeriodHertz(50);    // standard 50 hz servo
	steer.attach(steerPin, 1000, 2000); // attaches the servo on pin 18 to the servo object
	// using default min/max of 1000us and 2000us
	// different servos may require different min/max settings
	// for an accurate 0 to 180 sweep
  */
  
  WiFi.mode(WIFI_STA);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  

  esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));
  

}

void loop() {
  // put your main code here, to run repeatedly:
  //steer.write(map(x,0,4095,0,180));
  //steer.write(50);

}

/* Sender - Recieves inputs from the human worn glove and sends that data to the Reciever microcontroller on the robotic hand */

#include "../utils/structures.hpp"
#include "../utils/calculation.hpp"

// ESP 1: 48:9d:31:2f:73:b0
// ESP 2: 48:9d:31:2f:93:5c
uint8_t broadcast_address[] = {0x48, 0x9D, 0x31, 0x2F, 0x73, 0xb0};

StructMessage my_data;

esp_now_peer_info peer_info;

int val = 0;
//float alpha = 0.8;
int flexSensorPIN = 34; // do not use 4, Wi-Fi conflicts
int servoPIN = 5;
int servoFrequency = 50; // 50 hz
int servoResolution = 14; // bits
int delayTime = 100;
int theta;
int dutyCycle;

float currentAngle = 180;

float largestVal = 120;

float adcVals[] = {1500, 1760, 2150, 2500, 2560};
float thetaVals[] = {0, largestVal / 4, largestVal / 2, largestVal * 3 / 4, largestVal};

void onDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void setServoAngle(int pin, int angle) {
    int pulseWidth = map(angle, 0, 180, 500, 2500);

    unsigned long duty = (pulseWidth * 16383) / 20000;

    ledcWrite(pin, duty);
}

void setup() {
  Serial.begin(74880);
  pinMode(flexSensorPIN, OUTPUT);
  ledcAttach(servoPIN, servoFrequency, servoResolution);
  initalizeSend(broadcast_address, peer_info, onDataSent);
}

void loop() {
  //val = alpha * val + (1 - alpha) * analogRead(4);
  val = analogRead(flexSensorPIN);
  Serial.print("ADC READING: ");
  Serial.println(val);

  theta = getInterpolation(val, adcVals, thetaVals, 5);
  Serial.print("Corresponding theta: ");
  Serial.println(theta);

  int currentError = currentAngle - theta;
  currentAngle -= 0.5 * currentError;
  currentAngle = largestVal - currentAngle;
  if (currentAngle > largestVal) {
    currentAngle = largestVal;
  }
  if (currentAngle < 0) {
    currentAngle = 0;
  }
  Serial.print("Corresponding angle: ");
  Serial.println(currentAngle);
  Serial.println("--------------------------");

  // setServoAngle(servoPIN, currentAngle);
  my_data.calculatedTheta = currentAngle;
  sendESPNOW(broadcast_address, my_data);

  delay(delayTime);
} 

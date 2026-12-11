// Latest version for flex sensor controlled servo as of 12/07/26, uses PID
#include "../utils/structures.hpp"
#include "../utils/calculation.hpp"

int val = 0;
//float alpha = 0.8;
int flexSensorPIN = 34; // do not use 4, Wi-Fi conflicts
int servoPIN = 5;
int servoFrequency = 50; // 50 hz
int servoResolution = 14; // bits
int delayTime = 1;
int theta;
int dutyCycle;

float currentAngle = 180;

float adcVals[] = {1500, 1760, 2150, 2500, 2560};
float thetaVals[] = {0, 45, 90, 135, 180};

void setServoAngle(int pin, int angle) {
    int pulseWidth = map(angle, 0, 180, 500, 2500);

    unsigned long duty = (pulseWidth * 16383) / 20000;

    ledcWrite(pin, duty);
}

void setup() {
  Serial.begin(74880);
  pinMode(flexSensorPIN, OUTPUT);
  ledcAttach(servoPIN, servoFrequency, servoResolution);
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
  currentAngle -= 0.1 * currentError;
  if (currentAngle > 180) {
    currentAngle = 180;
  }
  if (currentAngle < 0) {
    currentAngle = 0;
  }
  Serial.print("Corresponding angle: ");
  Serial.println(currentAngle);
  Serial.println("--------------------------");

  setServoAngle(servoPIN, currentAngle);

  delay(delayTime);
} 

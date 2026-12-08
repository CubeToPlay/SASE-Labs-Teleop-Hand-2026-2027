//Basic code for reading flex sensor values 
#include "../../utils/calculation.hpp"

int val = 0;
//float alpha = 0.8;
int flexSensorPIN = 4;
int servoPIN = 5;
int delayTime = 500;
int theta;
int dutyCycle;

float adcVals[] = {1500, 1760, 2150, 2500, 2560};
float thetaVals[] = {0, 45, 90, 135, 180};


void setup() {
  Serial.begin(74880);
  pinMode(flexSensorPIN, OUTPUT);
  pinMode(servoPIN, OUTPUT);
}

void loop() {
  //val = alpha * val + (1 - alpha) * analogRead(4);
  val = analogRead(flexSensorPIN);
  Serial.print("ADC READING: ");
  Serial.println(val);

  theta = getInterpolation(val, adcVals, thetaVals, 5);
  Serial.print("Corresponding theta: ");
  Serial.println(theta);
  Serial.println("--------------------------");

  dutyCycle = (int)(255 * theta / 180.0);
  Serial.print("Ouput duty cycle: ");
  Serial.println(dutyCycle);
  analogWrite(servoPIN, dutyCycle);

  delay(delayTime);
} 
/* May want to divide or multiply analogRead(OUTPUT_PIN#) 
by a certain value to get corresponding voltage readings from the voltage divider. */

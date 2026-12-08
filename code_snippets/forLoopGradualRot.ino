/* NOTE: Uses a for loop to gradually rotate the servo from the previous to next calculated theta */

#include <ESP32Servo.h>

Servo aurafullServo;
int servoPIN = 5;
int flexSensorPIN = 4;
int delayTime = 15;
double scaleFactor = 1.0 / 180.0;

int theta;
int thetaPrevious = 0;
int deltaTheta;

int flexVoltage;
int adcVal;
int flexVoltagePrevious = 0;
int deltaFlexVoltage;

void setup() {
  Serial.begin(74880);
  aurafullServo.attach(servoPIN);
  pinMode(flexSensorPIN, OUTPUT);
}

int maximum = 2400;
int minimum = 1400;

void loop() {
  adcVal = analogRead(flexSensorPIN);
  Serial.print("Flex ADC: ");
  Serial.println(adcVal);

  theta = map(adcVal, 2559, 4095, 0, 180);
  Serial.print("Corresponding theta: ");
  Serial.println(theta);

  if(theta > thetaPrevious)
  {
    for(int i = thetaPrevious; i < theta; i++)
    { 
      aurafullServo.write(i); 
      delay(delayTime);
    }
    thetaPrevious = theta;
  }
  else if(theta < thetaPrevious)
  {
    for(int i = thetaPrevious; i > theta; i--)
    {
      aurafullServo.write(i);
      delay(delayTime);
    }
    thetaPrevious = theta;
  }
  else 
  {
    aurafullServo.write(theta);
    thetaPrevious = theta;
    delay(delayTime);
  }
  // get flex sensor voltage output
  /*flexVoltage = analogRead(flexSensorPIN);
  Serial.print("Flex output: "); 
  Serial.println(flexVoltage); 

  // float scale = (float)(flexVoltage - minimum) / (maximum - minimum);
  // if (scale < 0) {
  //   scale = 0;
  // }

  // if (scale > 1) {
  //   scale = 1;
  // }

  // int theta = (int)(180 * (1 - scale));

  // get delta flex voltage
  deltaFlexVoltage = flexVoltage - flexVoltagePrevious;
  flexVoltagePrevious = flexVoltage;

  // something something
  theta = thetaPrevious + deltaFlexVoltage * scaleFactor * -1 + 20;
  thetaPrevious = theta;

  delay(delayTime);

  Serial.print("ROTATING TO: ");
  // Serial.println(theta);
  aurafullServo.write(theta); // sets the servo position (valid values are 0 to 180)
  delay(delayTime);*/

  
  /*Serial.println("ROTATING");
  aurafullServo.write(180); // sets the servo position (valid values are 0 to 180)
  delay(delayTime);*/
}
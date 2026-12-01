/* NOTE: CURRENTLY WORKING (logically, actually writes values between 0 and 180 degrees). However, 
there seems to be an electrical issue left. There is a faint beeping noise every delay, 
which means the servo should be rotating but it actually is not. This is likely due to an insufficient power issue, 
but it at least seems to be some kind of electrical issue. */

#include <ESP32Servo.h>

Servo aurafullServo;
int servoPIN = 5;
int flexSensorPIN = 4;
int delayTime = 1000;
double scaleFactor = 1.0 / 180.0;

int theta;
int thetaPrevious = 0;
int deltaTheta;

int flexVoltage;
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
  
  // get flex sensor voltage output
  flexVoltage = analogRead(flexSensorPIN);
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
  delay(delayTime);

  
  /*Serial.println("ROTATING");
  aurafullServo.write(180); // sets the servo position (valid values are 0 to 180)
  delay(delayTime);*/
}
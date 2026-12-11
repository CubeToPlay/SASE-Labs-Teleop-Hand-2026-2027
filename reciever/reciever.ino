/* Reciever - Directly controls the ROBOTIC hand gets its inputs from the Sender microcontroller which is on the human worn glove */

#include "../utils/structures.hpp"
#include "../utils/calculation.hpp"

StructMessage my_data;

int servoPIN = 5;
int servoFrequency = 50; // 50 hz
int servoResolution = 14; // bits

volatile int targetAngle = 50;

// float finger_value[] = {0, 45, 90, 135, 180};
// float servo_angles[] = {0, 45, 90, 135, 180};

void setServoAngle(int pin, int angle) {
    Serial.print("Angle: ");
    Serial.println(angle);
    int pulseWidth = map(angle, 0, 180, 500, 2500);

    Serial.print("pulse: ");
    Serial.println(pulseWidth);

    unsigned long duty = (pulseWidth * 16383) / 20000;

    Serial.print("duty: ");
    Serial.println(duty);

    ledcWrite(pin, duty);
}

void onDataRecv(const esp_now_recv_info_t *info, const uint8_t *data, int data_len) {
  memcpy(&my_data, data, sizeof(my_data));
  Serial.print("Bytes received: ");
  Serial.println(data_len);

  //val = alpha * val + (1 - alpha) * analogRead(4);
  // val = analogRead(flexSensorPIN);
  // Serial.print("ADC READING: ");
  // Serial.println(val);

  // theta = getInterpolation(val, adcVals, thetaVals, 5);
  // Serial.print("Corresponding theta: ");
  // Serial.println(theta);

  // int currentError = currentAngle - theta;
  // currentAngle -= 0.1 * currentError;
  // if (currentAngle > 180) {
    // currentAngle = 180;
  // }
  // if (currentAngle < 0) {
    // currentAngle = 0;
  // }
  targetAngle = my_data.calculatedTheta;

  Serial.print("Corresponding angle: ");
  Serial.println(targetAngle);
  Serial.println("--------------------------");

  setServoAngle(servoPIN, targetAngle);
}

void setup() {
  Serial.begin(74880);
  
  initalizeRecv(onDataRecv);

  ledcAttach(servoPIN, servoFrequency, servoResolution);
  setServoAngle(servoPIN, 50);
}

void loop() {}

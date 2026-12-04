//Basic code for reading flex sensor values 
float val = 0;
//float alpha = 0.8;
int flexSensorPIN = 4;
int delayTime = 500;

void setup() {
  Serial.begin(74880);
  pinMode(flexSensorPIN, OUTPUT);
}

void loop() {
  //val = alpha * val + (1 - alpha) * analogRead(4);
  val = analogRead(flexSensorPIN);
  Serial.print("ADC READING: ");
  Serial.println(val);
  delay(delayTime);
} 
/* May want to divide or multiply analogRead(OUTPUT_PIN#) 
by a certain value to get corresponding voltage readings from the voltage divider. */

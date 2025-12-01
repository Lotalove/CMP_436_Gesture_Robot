#include <Wire.h>
#include <RH_ASK.h>


RH_ASK rf_driver; // bitrate, rxPin(unused), txPin


const int MPU = 0x68;
const int buttonPin = 2;

const int THRESH_FORWARD  = 6000;
const int THRESH_BACKWARD = -6000;
const int THRESH_RIGHT    = 12000;
const int THRESH_LEFT     = -12000;
const int DEADZONE        = 5000;

int buttonState = 0; 

char lastState = 'S';
unsigned long lastTx = 0;
const unsigned long minIntervalMs = 100;


void setup() {
 Wire.begin();
  pinMode(buttonPin,INPUT);

 // Wake MPU6050
 Wire.beginTransmission(MPU);
 Wire.write(0x6B);
 Wire.write(0);
 Wire.endTransmission(true);
  Serial.begin(9600);

 rf_driver.init();
}


void sendCommand(char cmd) {
 uint8_t msg[1] = {(uint8_t)cmd};
 rf_driver.send(msg, 1);
 rf_driver.waitPacketSent();
}


void loop() {
 Wire.beginTransmission(MPU);
 Wire.write(0x3B); // AcX register
 Wire.endTransmission(false);
 Wire.requestFrom(MPU, 6, true);

buttonState = digitalRead(buttonPin);

 int16_t AcX = Wire.read() << 8 | Wire.read();
 int16_t AcY = Wire.read() << 8 | Wire.read();
 int16_t AcZ = Wire.read() << 8 | Wire.read();


 char state = 'S'; // default stop


 if (AcY > THRESH_FORWARD) state = 'F';
 else if (AcY < THRESH_BACKWARD) state = 'B';
 else if (AcX > THRESH_RIGHT) state = 'R';
 else if (AcX < THRESH_LEFT) state = 'L';
 else if (abs(AcX) < DEADZONE && abs(AcY) < DEADZONE) state = 'S'; // stop


 // Only send on change or after interval
 if (buttonState == 1 && ((state != lastState) || (millis() - lastTx > minIntervalMs))) {
   sendCommand(state);
   lastState = state;
   lastTx = millis();
   Serial.println(state);
   Serial.println(buttonState);
 }
}

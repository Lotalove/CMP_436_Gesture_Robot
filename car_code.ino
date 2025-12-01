#include <RH_ASK.h>
#include <SPI.h>  


RH_ASK rf_driver;


int PWMA  = 5;
int PWMB = 6;
int BIN_1  = 8;
int AIN_1 = 7;
int STBY = 3;


void rightMotorsForward(int speed){
  digitalWrite(AIN_1, HIGH);
  analogWrite(PWMA,speed);
}
void rightMotorsBackward(int speed){
  digitalWrite(AIN_1, LOW);
  analogWrite(PWMA,speed);
}


void rightMotorsStop(){
  analogWrite(PWMA,0);
}
void leftMotorsForward(int speed){
  digitalWrite(BIN_1, HIGH);
  analogWrite(PWMB,speed);
}
void leftMotorsBackward(int speed){
  digitalWrite(BIN_1, LOW);
  analogWrite(PWMB,speed);
}
void leftMotorsStop(){
  analogWrite(PWMB,0);


}
void goForward(){
  rightMotorsForward(255);
  leftMotorsForward(255);
}


void goBackward(){
  rightMotorsBackward(255);
  leftMotorsBackward(255);
}


void turnLeft(){
  leftMotorsStop();
  rightMotorsForward(255);
}
void turnRight(){
leftMotorsForward(255);
rightMotorsStop();
}


void stop(){
  leftMotorsStop();
  rightMotorsStop();
}
void setup() {
 
  pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);
 


  pinMode(PWMA, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(AIN_1, OUTPUT);
  pinMode(BIN_1, OUTPUT);


  // Initialize ASK Object
  rf_driver.init();
 
  // Setup Serial Monitor
  Serial.begin(9600);
}




void loop() {


  // Set buffer to size of expected message
  uint8_t buf[1];
  uint8_t buflen = sizeof(buf);
  // Check if received packet is correct size
  if (rf_driver.recv(buf, &buflen))
  {
   
    // Message received with valid checksum
    Serial.print("Message Received: ");
   
    //for(int i = 0; i<buflen;i++){
      //Serial.print(buf[i]);
    //}
   
    Serial.println( buf[0]);
   
    // 70 foward , 76 left, 66 backwards , 82 right. 83 s
    if(buf[0] == 70 ){
      goForward();
    }
    else if(buf[0] == 76){
      turnLeft();
    }
    else if (buf[0]==66){
      goBackward();
    }
    else if(buf[0] == 82){
      turnRight();
    }
    else{
      stop();
    }
     delay(100);
  }
  else{
    stop();
    Serial.println("waiting for message");
  }


}

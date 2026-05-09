#include <SoftwareSerial.h>
#include "VoiceRecognitionV3.h"

/**        
  Connection
  Arduino    VoiceRecognitionModule
   2   ------->     TX
   3   ------->     RX
*/
VR myVR(2,3);    // 2:RX 3:TX, you can choose your favourite pins.

uint8_t records[7]; // save record
uint8_t buf[64];

int led1 = 13;  // LED 1 on pin 13
int led2 = 12;  // LED 2 on pin 12
int led3 = 11;  // LED 3 on pin 11

#define onRecord1  (0)
#define offRecord1 (1)
#define onRecord2  (2)
#define offRecord2 (3)
#define onRecord3  (4)
#define offRecord3 (5)
#define onAllLeds  (6)

void printSignature(uint8_t *buf, int len)
{
  int i;
  for(i=0; i<len; i++){
    if(buf[i]>0x19 && buf[i]<0x7F){
      Serial.write(buf[i]);
    }
    else{
      Serial.print("[");
      Serial.print(buf[i], HEX);
      Serial.print("]");
    }
  }
}

void printVR(uint8_t *buf)
{
  Serial.println("VR Index\tGroup\tRecordNum\tSignature");

  Serial.print(buf[2], DEC);
  Serial.print("\t\t");

  if(buf[0] == 0xFF){
    Serial.print("NONE");
  }
  else if(buf[0]&0x80){
    Serial.print("UG ");
    Serial.print(buf[0]&(~0x80), DEC);
  }
  else{
    Serial.print("SG ");
    Serial.print(buf[0], DEC);
  }
  Serial.print("\t");

  Serial.print(buf[1], DEC);
  Serial.print("\t\t");
  if(buf[3]>0){
    printSignature(buf+4, buf[3]);
  }
  else{
    Serial.print("NONE");
  }
  Serial.println("\r\n");
}

void setup()
{
  /** initialize */
  myVR.begin(9600);
  
  Serial.begin(115200);
  Serial.println("Elechouse Voice Recognition V3 Module\r\nControl Multiple LEDs sample");
  
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
    
  if(myVR.clear() == 0){
    Serial.println("Recognizer cleared.");
  }else{
    Serial.println("Not find VoiceRecognitionModule.");
    Serial.println("Please check connection and restart Arduino.");
    while(1);
  }
  
  // Load voice commands for each LED control
  if(myVR.load((uint8_t)onRecord1) >= 0){
    Serial.println("onRecord1 loaded");
  }
  
  if(myVR.load((uint8_t)offRecord1) >= 0){
    Serial.println("offRecord1 loaded");
  }

  if(myVR.load((uint8_t)onRecord2) >= 0){
    Serial.println("onRecord2 loaded");
  }
  
  if(myVR.load((uint8_t)offRecord2) >= 0){
    Serial.println("offRecord2 loaded");
  }

  if(myVR.load((uint8_t)onRecord3) >= 0){
    Serial.println("onRecord3 loaded");
  }
  
  if(myVR.load((uint8_t)offRecord3) >= 0){
    Serial.println("offRecord3 loaded");
  }

  if(myVR.load((uint8_t)onAllLeds) >= 0){
    Serial.println("onAllLeds loaded");
  }
}

void loop()
{
  int ret;
  ret = myVR.recognize(buf, 50);
  if(ret>0){
    switch(buf[1]){
      case onRecord1:
        /** turn on LED 1 */
        digitalWrite(led1, HIGH);
        break;
      case offRecord1:
        /** turn off LED 1 */
        digitalWrite(led1, LOW);
        break;
      case onRecord2:
        /** turn on LED 2 */
        digitalWrite(led2, HIGH);
        break;
      case offRecord2:
        /** turn off LED 2 */
        digitalWrite(led2, LOW);
        break;
      case onRecord3:
        /** turn on LED 3 */
        digitalWrite(led3, HIGH);
        break;
      case offRecord3:
        /** turn off LED 3 */
        digitalWrite(led3, LOW);
        break;
      case onAllLeds:
        /** turn on all LEDs */
        digitalWrite(led1, HIGH);
        digitalWrite(led2, HIGH);
        digitalWrite(led3, HIGH);
        break;
      default:
        Serial.println("Record function undefined");
        break;
    }
    /** voice recognized */
    printVR(buf);
  }
}

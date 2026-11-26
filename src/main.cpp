#include <Arduino.h>
#include "IGS_BoardSetupData.h"

int state;
int DecodedDataIndex;

void setup() {
  // put your setup code here, to run once:

  Serial.begin(115200);
  WS2812B.begin();
  WS2812B.setPixelColor(0,0,10,0);
  WS2812B.show();
  US.AllocateMemoryForBuffer();
  
  Serial1.begin(9600, SERIAL_8N1, GNSS_RX, GNSS_TX);

  pinMode(GNSS_RESET_PIN, OUTPUT);
  digitalWrite(GNSS_RESET_PIN, LOW);
  delay(500);
  digitalWrite(GNSS_RESET_PIN, HIGH);
  delay(5000);

  spiLoRa.begin(SCK, MISO, MOSI, L_CS);
  int state = radio.begin(433.96, 125.0, 9, 7, 0x12, 17);
    if(state != RADIOLIB_ERR_NONE){
    WS2812B.setPixelColor(0,50,0,0);
    Serial.print("Failed to initialize LoRa, ERR Code: ");
    Serial.println(state);
    delay(3000);
   // return;
  }
  else { 
    Serial.println("Radio Ready"); 
    for(int i = 0; i<=5; i++){
      delay(250);
      WS2812B.setPixelColor(0,50,50,0);
      WS2812B.show();
      delay(250);
      WS2812B.setPixelColor(0,0,0,0);
      WS2812B.show();
    }
    WS2812B.setPixelColor(0,0,50,0);
    WS2812B.show();
  }

}

void loop() {

  len = radio.getPacketLength();
  state = radio.receive(US.GetBuffer(), len);
  
  
  if(state == RADIOLIB_ERR_NONE){
    Serial.print("DTA received: ");
    Serial.println("===================");
    Serial.print("RSSI: ");
    Serial.print(radio.getRSSI());
    Serial.println("dBm");
    Serial.print("SNR: ");
    Serial.print(radio.getSNR());
    Serial.println("dB");
    Serial.println();
    
    US.SetBufferSize(len);
    decodeByte = US.GetBuffer();
    
    for(int i = 0; i<len; i++){
      
      if(UR.UartParse(decodeByte[i])){
        DecodedDataIndex = UR.SolveDecodedData(17);
        Serial.println(DecodedDataIndex);
        Serial.println(UR.myActions->target[DecodedDataIndex], 6);
      }
    }
      US.SendBuffer();
    }
  else {
    Serial.println(state);
  }

}
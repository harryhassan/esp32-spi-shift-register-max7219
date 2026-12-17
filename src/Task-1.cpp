#include <Arduino.h>
#include <SPI.h>

#define LATCH_PIN 4
#define ALT 0b10101010

String command;

void processCommand(String);

void setup() {
  Serial.begin(115200);
  pinMode(LATCH_PIN, OUTPUT);
  SPI.begin(12, -1, 13, -1);
  digitalWrite(LATCH_PIN, HIGH);
}

void writeRegister(byte data) {
  digitalWrite(LATCH_PIN, LOW);
  SPI.transfer(data);
  digitalWrite(LATCH_PIN, HIGH);
}

void loop() {
    if(Serial.available()){
        command = Serial.readStringUntil('\n');
        processCommand(command);
    }

}

void processCommand(String CMD){
    CMD.trim();
    CMD.toUpperCase();

    if(CMD == "ON"){
        writeRegister(0xFF);
        Serial.println("ALL LEDs ON");
    }

    else if(CMD == "OFF"){
        writeRegister(0x00);
        Serial.println("ALL LEDs OFF");
    }
    
    else if(CMD == "ALT"){
        writeRegister(ALT);
        Serial.println("Alternate LEDs");
    }
    
    else if (CMD == "SHIFT"){
        Serial.println("Shifting LED");
        int code = 0x01;
        for(int i = 0; i < 8; i++){
            writeRegister(code);
            code = code << 1;
            delay(500);
        }
    }
    
    else
        Serial.println("Invalid Command");
  
}
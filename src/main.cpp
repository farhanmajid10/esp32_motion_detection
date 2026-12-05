#include <Arduino.h>
#include "i2c_custom.h"
#include "PCF8563RTC.h"

uint8_t sda = 5, scl = 6;
i2c_custom i2c(scl, sda);
uint8_t ctrl_1 = 122;
uint8_t ctrl_2 = 122;
rtc_custom rtc(i2c);

void setup(){
    Serial.begin(115200);
    delay(3000); 

    i2c.begin();
    i2c.start();
    int device_address1 = rtc.send_device_address(0);
    int readack1 = i2c.read_ack();
    int register_address1 = rtc.send_register_address(); 
    int readack2 = i2c.read_ack();
    i2c.restart();
    int device_address2 = rtc.send_device_address(1);
    int readack3 = i2c.read_ack();
    i2c.read_byte(ctrl_1);
    i2c.write_ack(0);
    i2c.stop();

    Serial.println(device_address1);
    Serial.println(register_address1);
    Serial.println(device_address2);
    Serial.println(readack1);
    Serial.println(readack2);
    Serial.println(readack3);
    Serial.println(ctrl_1, BIN);
    //Serial.println(ctrl_2, BIN);
    Serial.println();
}

void loop(){

}
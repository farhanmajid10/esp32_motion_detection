#include <Arduino.h>
#include "i2c_custom.h"

uint8_t sda = 5, scl = 6;
i2c_custom i2c(scl, sda);
uint8_t ctrl_1 = 122;
uint8_t ctrl_2 = 122;

void setup(){
    Serial.begin(115200);
    delay(3000); 

    i2c.begin();

    //test1
    i2c.start();
    i2c.send_byte(0xA2);
    int ack1 = i2c.read_ack();
    i2c.send_byte(0x01);
    int ack2 = i2c.read_ack();
    i2c.restart();
    i2c.send_byte(0xA3);
    int ack3 = i2c.read_ack();
    i2c.read_byte(ctrl_1);
    //i2c.write_ack(1);
    //i2c.read_byte(ctrl_2);
    i2c.write_ack(0);//nack
    i2c.stop();

    i2c.start();
    i2c.send_byte(0xA0);
    int ack = i2c.read_ack();
    i2c.stop();



    Serial.println(ack1);
    Serial.println(ack2);
    Serial.println(ack3);
    Serial.println(ctrl_1, BIN);
    //Serial.println(ctrl_2, BIN);
    Serial.println(ack);
}

void loop(){

}
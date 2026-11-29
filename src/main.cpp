#include <Arduino.h>
#include "i2c_custom.h"

uint8_t sda = 5, scl = 6;
i2c_custom i2c(scl, sda);

void setup(){
    Serial.begin(115200);
    delay(3000); 

    i2c.begin();

    i2c.pull_low(scl);
    i2c.pull_low(sda);
    delay(100);
    i2c.release(scl);
    Serial.println(i2c.read_pin(scl));
    delay(500);
    i2c.pull_low(scl);
    Serial.println(i2c.read_pin(scl));
    delay(500);
    i2c.pull_low(sda);
    Serial.println(i2c.read_pin(sda));
    delay(500);
    i2c.release(sda);
    Serial.println(i2c.read_pin(sda));
    delay(500);
    i2c.release(scl);
    Serial.println(i2c.read_pin(scl));
    delay(500);
    //sda sequence- high,30,low, 10, high
    //scl sequence- low,20, high,10,low,
}

void loop(){

}
#include <Arduino.h>
#include "i2c_custom.h"

uint8_t sda = 5, scl = 6;
i2c_custom i2c(scl, sda);

void setup(){
    Serial.begin(115200);
    delay(3000); 

    i2c.begin();

    //test1
    Serial.println(i2c.start());
    Serial.println(i2c.stop());

    //test2
    Serial.println(i2c.start());
    Serial.println(i2c.restart());
    Serial.println(i2c.stop());

    //test3
    Serial.println(i2c.start());
    Serial.println(i2c.start());
    Serial.println(i2c.stop());
    Serial.println(i2c.stop());
}

void loop(){

}
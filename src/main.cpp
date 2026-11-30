#include <Arduino.h>
#include "i2c_custom.h"

uint8_t sda = 5, scl = 6;
i2c_custom i2c(scl, sda);

void setup(){
    Serial.begin(115200);
    delay(3000); 

    i2c.begin();

    //test1
    bool start_ = i2c.start();
    bool write1 = i2c.write_bit(0);
    int read1 = i2c.read_bit();
    bool write2 = i2c.write_bit(1);
    int read2 = i2c.read_bit();
    bool stop_ = i2c.stop();

    Serial.println(start_);
    Serial.println(write1);
    Serial.println(read1);
    Serial.println(write2);
    Serial.println(read2);
    Serial.println(stop_);
}

void loop(){

}
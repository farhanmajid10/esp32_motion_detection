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

    if(i2c.begin() != 1){
        Serial.println("I2c init failed.");
    }else{
        int begin_result = rtc.begin();
        Serial.println(begin_result);
    }

}

void loop(){

}

/*
i2c.start();
    int device_address1 = rtc.send_device_address(0);
    int register_address1 = rtc.send_register_address(); 
    i2c.restart();
    int device_address2 = rtc.send_device_address(1);
    int8_t read_reg_result = rtc.read_registers();
    i2c.stop();

    Serial.println(device_address1);
    Serial.println(register_address1);
    Serial.println(device_address2);
    Serial.println(read_reg_result);
    //Serial.println(ctrl_2, BIN);
    rtc.print_registers();

    //testing the extraction function:
    Serial.println(rtc.extract_bits(4, 3, 0xA7));
    Serial.println(rtc.extract_bits(0, 4, 0xA7));
    Serial.println(rtc.extract_bits(7, 1, 0xA7));
    Serial.println(rtc.extract_bits(0, 8, 0xFF));
    Serial.println(rtc.extract_bits(0, 8, 0x00));
    Serial.println(rtc.extract_bits(8, 1, 0xA7));
    Serial.println(rtc.extract_bits(4, 0, 0xA7));
    Serial.println(rtc.extract_bits(6, 3, 0xA7));
*/

/*
    Serial.println(rtc.extract_seconds());
    rtc.extract_minutes();
    rtc.extract_hours();
    rtc.extract_day();
    Serial.println(rtc.extract_month());
    Serial.println(rtc.extract_year());
    rtc.extract_vl();
    //rtc.print_temp_time();
*/
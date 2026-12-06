#pragma once

#include "i2c_custom.h"
#include <Arduino.h>

class rtc_custom{
public:
rtc_custom(i2c_custom& i2c);

int8_t begin();
int8_t read();
int8_t write();

int8_t get_seconds();
int8_t get_minutes();
int8_t get_hours();
int8_t get_day();
int8_t get_month();
int8_t get_year();
int8_t get_vl();

int8_t send_device_address(bool rw);//0 for write and 1 for read.
int8_t send_register_address();
int8_t read_registers();//same sequence everytime. can be handled internally.
void print_registers(void){
    Serial.println(VL_seconds,BIN);
    Serial.println(Minutes,BIN);
    Serial.println(Hours,BIN);
    Serial.println(Days,BIN);
    Serial.println(Century_months, BIN);
    Serial.println(Years, BIN);
}
void print_temp_time(){
    Serial.println(temp_time.second);
    Serial.println(temp_time.minute);
    Serial.println(temp_time.hour);
    Serial.println(temp_time.day);
    Serial.println(temp_time.month);
    Serial.println(temp_time.year);
    Serial.println(temp_time.vl);
}



private:
i2c_custom& i2c_;

//const addresses
static constexpr uint8_t read_address = 0xA3;
static constexpr uint8_t write_address = 0xA2;
static constexpr uint8_t address_to_read = 0x02;

//register values;
uint8_t VL_seconds = 0;
uint8_t Minutes = 0;
uint8_t Hours = 0;
uint8_t Days = 0;
uint8_t Weekdays = 0;
uint8_t Century_months = 0;
uint8_t Years = 0;

//Time and Date values to be displayed.
struct rtc_time {
    uint8_t second = 0;
    uint8_t minute = 0;
    uint8_t hour = 0;
    uint8_t day = 0;
    uint8_t month = 0;
    uint8_t year = 0;
    bool vl = 0;
};
rtc_time current_time;
rtc_time temp_time;

int16_t extract_bits(uint8_t start_bit, uint8_t length, uint8_t var);// take bits from var and return them to the uint8_t variable for time and date values.

int8_t extract_seconds();
int8_t extract_minutes();
int8_t extract_hours();
int8_t extract_day();
int8_t extract_month();
int8_t extract_year();
int8_t extract_vl();

int8_t validate_time();

void update_display_values();//current_time = temp_time.
};
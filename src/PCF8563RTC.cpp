#include "PCF8563RTC.h"

rtc_custom::rtc_custom(i2c_custom& i2c):i2c_(i2c){}

int8_t rtc_custom::send_device_address(bool rw){
    if(rw){
        if(!i2c_.send_byte(read_address)){return -2;}
    }else{
        if(!i2c_.send_byte(write_address)){return -2;}
    }
    return 1;
}//0 for write and 1 for read.
int8_t rtc_custom::send_register_address(){
    if(!i2c_.send_byte(address_to_read)){return -2;}else{return 1;}
}
int8_t rtc_custom::read_registers(){return 0;}//same sequence everytime. can be handled internally.

int8_t rtc_custom::begin(){return 0;}
int8_t rtc_custom::read(){return 0;}
int8_t rtc_custom::write(){return 0;}

int8_t rtc_custom::get_seconds(){return 0;}
int8_t rtc_custom::get_minutes(){return 0;}
int8_t rtc_custom::get_hours(){return 0;}
int8_t rtc_custom::get_day(){return 0;}
int8_t rtc_custom::get_weekday(){return 0;}
int8_t rtc_custom::get_month(){return 0;}
int8_t rtc_custom::get_year(){return 0;}
int8_t rtc_custom::get_century(){return 0;}
int8_t rtc_custom::get_vl(){return 0;}

uint8_t rtc_custom::extract_bits(uint8_t start_bit, uint8_t length, uint8_t var){return 0;}// take bits from var and return them to the uint8_t variable for time and date values.

int8_t rtc_custom::extract_seconds(){return 0;}
int8_t rtc_custom::extract_minutes(){return 0;}
int8_t rtc_custom::extract_hours(){return 0;}
int8_t rtc_custom::extract_day(){return 0;}
int8_t rtc_custom::extract_weekday(){return 0;}
int8_t rtc_custom::extract_month(){return 0;}
int8_t rtc_custom::extract_year(){return 0;}
int8_t rtc_custom::extract_century(){return 0;}
int8_t rtc_custom::extract_vl(){return 0;}

int8_t rtc_custom::validate_time(){return 0;}

void rtc_custom::update_display_values(){return;};//current_time = temp_time.

/*
Return value	Meaning
1	Operation successful
0	NACK received
-1	START condition failed
-2	Byte transmission failed
-3	ACK reception failed
-4	Repeated START failed
-5	Byte reception failed
-6	ACK/NACK transmission failed
-7	STOP condition failed
-8	Invalid BCD data
-9	Invalid time
-10	Invalid date
-11	VL flag set
*/
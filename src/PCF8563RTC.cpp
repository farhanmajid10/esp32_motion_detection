#include "PCF8563RTC.h"

rtc_custom::rtc_custom(i2c_custom& i2c):i2c_(i2c){}

int8_t rtc_custom::send_device_address(bool rw){
    if(rw){
        if(!i2c_.send_byte(read_address)){return -2;}
    }else{
        if(!i2c_.send_byte(write_address)){return -2;}
    }
    int ack_value = i2c_.read_ack();
    if(ack_value == 1){return 1;}else if(ack_value == 0){return 0;}else{return -3;}
}//0 for write and 1 for read.

int8_t rtc_custom::send_register_address(){
    if(!i2c_.send_byte(address_to_read)){return -2;}
    int ack_value = i2c_.read_ack();
    if(ack_value == 1){return 1;}else if(ack_value == 0){return 0;}else{return -3;}
}
int8_t rtc_custom::read_registers(){
    if(!i2c_.read_byte(VL_seconds)){return -5;}
    if(!i2c_.write_ack(1)){return -6;}
    if(!i2c_.read_byte(Minutes)){return -5;}
    if(!i2c_.write_ack(1)){return -6;}
    if(!i2c_.read_byte(Hours)){return -5;}
    if(!i2c_.write_ack(1)){return -6;}
    if(!i2c_.read_byte(Days)){return -5;}
    if(!i2c_.write_ack(1)){return -6;}
    if(!i2c_.read_byte(Weekdays)){return -5;}
    if(!i2c_.write_ack(1)){return -6;}
    if(!i2c_.read_byte(Century_months)){return -5;}
    if(!i2c_.write_ack(1)){return -6;}
    if(!i2c_.read_byte(Years)){return -5;}
    if(!i2c_.write_ack(0)){return -6;}
    return 1;
}//same sequence everytime. can be handled internally.

/*
//register values;
uint8_t VL_seconds = 0;
uint8_t Minutes = 0;
uint8_t Hours = 0;
uint8_t Days = 0;
uint8_t Weekdays = 0;
uint8_t Century_months = 0;
uint8_t Years = 0;
*/
int8_t rtc_custom::begin(){
    if(!i2c_.start()){return -1;}
    int8_t send_device_address_success = send_device_address(0);
    if(!i2c_.stop()){return -7;}
    return send_device_address_success;//returns the ack result.
}
int8_t rtc_custom::read(){return 0;}
int8_t rtc_custom::write(){return 0;}

int8_t rtc_custom::get_seconds(){return 0;}
int8_t rtc_custom::get_minutes(){return 0;}
int8_t rtc_custom::get_hours(){return 0;}
int8_t rtc_custom::get_day(){return 0;}
int8_t rtc_custom::get_month(){return 0;}
int8_t rtc_custom::get_year(){return 0;}
int8_t rtc_custom::get_vl(){return 0;}

int16_t rtc_custom::extract_bits(uint8_t start_bit, uint8_t length, uint8_t var){
if(start_bit >= 8){return -12;}
if(length == 0){return -13;}
if(start_bit + length > 8){return -14;}
uint16_t result = var >> start_bit;
uint16_t mask = (1 << length) - 1;
return (result & mask);
}// take bits from var and return them to the int8_t variable for time and date values.

//VL_seconds, temp_time.second, 
int8_t rtc_custom::extract_seconds(){
    int16_t ones = extract_bits(0, 4, VL_seconds);//ones place.
    if(ones < 0){
        return ones;
    }
    int16_t tens = extract_bits(4, 3, VL_seconds);//tens place.
    if(tens < 0){
        return tens;
    }
    if((ones > 9) || (tens > 9)){
        return -8;
    }
    temp_time.second = (uint8_t)((tens * 10) + ones);
    return 1;
}
int8_t rtc_custom::extract_minutes(){
    int16_t ones = extract_bits(0, 4, Minutes);//ones place.
    if(ones < 0){
        return ones;
    }
    int16_t tens = extract_bits(4, 3, Minutes);//tens place.
    if(tens < 0){
        return tens;
    }
    if((ones > 9) || (tens > 9)){
        return -8;
    }
    temp_time.minute = (uint8_t)((tens * 10) + ones);
    return 1;
}
int8_t rtc_custom::extract_hours(){
    int16_t ones = extract_bits(0, 4, Hours);//ones place.
    if(ones < 0){
        return ones;
    }
    int16_t tens = extract_bits(4, 2, Hours);//tens place.
    if(tens < 0){
        return tens;
    }
    if((ones > 9) || (tens > 9)){
        return -8;
    }
    temp_time.hour = (uint8_t)((tens * 10) + ones);
    return 1;
}
int8_t rtc_custom::extract_day(){
    int16_t ones = extract_bits(0, 4, Days);//ones place.
    if(ones < 0){
        return ones;
    }
    int16_t tens = extract_bits(4, 2, Days);//tens place.
    if(tens < 0){
        return tens;
    }
    if((ones > 9) || (tens > 9)){
        return -8;
    }
    temp_time.day = (uint8_t)((tens * 10) + ones);
    return 1;
}
int8_t rtc_custom::extract_month(){
    int16_t ones = extract_bits(0, 4, Century_months);//ones place.
    if(ones < 0){
        return ones;
    }
    int16_t tens = extract_bits(4, 1, Century_months);//tens place.
    if(tens < 0){
        return tens;
    }
    if((ones > 9) || (tens > 9)){
        return -8;
    }
    temp_time.month = (uint8_t)((tens * 10) + ones);
    return 1;
}
int8_t rtc_custom::extract_year(){
    int16_t ones = extract_bits(0, 4, Years);//ones place.
    if(ones < 0){
        return ones;
    }
    int16_t tens = extract_bits(4, 4, Years);//tens place.
    if(tens < 0){
        return tens;
    }
    if((ones > 9) || (tens > 9)){
        return -8;
    }
    temp_time.year = (uint8_t)((tens * 10) + ones);
    return 1;
}
int8_t rtc_custom::extract_vl(){
    int16_t vl_ = extract_bits(7, 1, VL_seconds);//ones place.
    if(vl_ < 0){
        return vl_;
    }
    temp_time.vl = vl_;
    return 1;
}

int8_t rtc_custom::validate_time(){
return 0;
}

void rtc_custom::update_display_values(){
    current_time = temp_time;
};//current_time = temp_time.

/*
The most important thing so far when it comes to organizing code and combining functions together.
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
-12 start bit invalid
-13	zero length
-14	Requested bit field crosses byte boundary
*/
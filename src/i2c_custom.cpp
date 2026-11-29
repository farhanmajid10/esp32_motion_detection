#include "i2c_custom.h"
#include "Arduino.h"

i2c_custom::i2c_custom(uint8_t scl, uint8_t sda): scl_(scl),sda_(sda){

}
bool i2c_custom::begin(){
    pinMode(scl_, OUTPUT_OPEN_DRAIN);
    pull_low(scl_);
    pinMode(sda_, OUTPUT_OPEN_DRAIN);
    release(sda_);
    release(scl_);
    return ((read_pin(sda_)) && (read_pin(scl_)));
}
bool i2c_custom::start(){
    if((read_pin(sda_)) && (read_pin(scl_))){
        return release(scl_) && pull_low(sda_) && pull_low(scl_);
    }else{
        return false;
    }
}
bool i2c_custom::stop(){
    if(!read_pin(scl_)){
        return pull_low(sda_) && release(scl_) && release(sda_);
    }else{
        return false;
    }
}
bool i2c_custom::restart(){
    if(!read_pin(scl_)){
        return release(sda_) && release(scl_) && pull_low(sda_) && pull_low(scl_); 
    }else{
        return false;
    }
}
bool i2c_custom::write_ack(bool ack){
    return false;
}
int i2c_custom::read_ack(){
    return -1;
}
int i2c_custom::send_byte(uint8_t byte){
    return -1;
}
bool i2c_custom::read_byte(uint8_t& byte){
    return false;
}
bool i2c_custom::write_bit(bool bit){
    return false;
}
bool i2c_custom::read_bit(bool& bit){
    return false;
}


//helper functions:
bool i2c_custom::pull_low(uint8_t pin){
    digitalWrite(pin, LOW);
    delayMicroseconds(50);
    return !read_pin(pin);
}
bool i2c_custom::release(uint8_t pin){
    digitalWrite(pin, HIGH);
    delayMicroseconds(50);
    return read_pin(pin);
}
bool i2c_custom::read_pin(uint8_t pin){
    return digitalRead(pin);
}
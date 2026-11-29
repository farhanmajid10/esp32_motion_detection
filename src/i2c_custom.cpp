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
    return false;
}
bool i2c_custom::stop(){
    return false;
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
bool i2c_custom::restart(){
    return false;
}

//helper functions:
void i2c_custom::pull_low(uint8_t pin){
    digitalWrite(pin, LOW);
}
void i2c_custom::release(uint8_t pin){
    digitalWrite(pin, HIGH);
}
bool i2c_custom::read_pin(uint8_t pin){
    return digitalRead(pin);
}
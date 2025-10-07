#pragma once

#include <Adafruit_PCF8574.h> 

/**
 * @brief PCF8574Expander is Digital input signals
 * 
 */
class PCF8574Expander{
    private:
    Adafruit_PCF8574 pcf;

    public:
    PCF8574Expander(){};

    bool initialize(uint8_t address){
        if(pcf.begin(address,&Wire)){
            return true;
        }else{
            return false;
        }
    }

  
    bool readPin(uint8_t pin){
        return pcf.digitalRead(pin)!=HIGH;
    }
//
    uint16_t readAnalogPin(uint8_t pin){
        return analogRead(pin);        
    };

    ~PCF8574Expander(){};
};
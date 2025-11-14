#pragma once

#include <Adafruit_PCF8574.h> 
#include "utilites/i2c_lock.h"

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
        I2CLock lock;
        if(pcf.begin(address,&Wire)){
            return true;
        }else{
            return false;
        }
    }

  
    bool readPin(uint8_t pin){
        I2CLock lock;
        return pcf.digitalRead(pin)!=HIGH;
    }
//
    uint16_t readAnalogPin(uint8_t pin){
        I2CLock lock;
        return analogRead(pin);        
    };

    ~PCF8574Expander(){};
};
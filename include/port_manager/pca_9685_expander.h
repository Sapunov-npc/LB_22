#pragma once
#include "utilites/i2c_lock.h"
#include <Adafruit_PWMServoDriver.h>

/**
 * @brief PCA9685Expander is digital and analog output
 *
 */
class PCA9685Expander
{
private:
    Adafruit_PWMServoDriver pwm;

public:
    PCA9685Expander(uint8_t address) : pwm(address) {}

    bool initialize()
    {
        I2CLock lock;
        if (pwm.begin())
        {
            pwm.setOutputMode(true); // Disable inversion
            pwm.setPWMFreq(1000); // PWM frequency
            return true;
        }
        else
        {
            return false;
        }
    }

    void writePin(uint8_t pin, bool state)
    {
        //I2CLock lock;
        if(state){
                pwm.setPWM(pin,4096,0);
        }else{
            pwm.setPWM(pin,0,4096);
        }
        
    }
    void writeAnalogPin(uint8_t pin, uint16_t value)
    {
        I2CLock lock;
            pwm.setPin(pin, value);
    }

    ~PCA9685Expander() {};
};

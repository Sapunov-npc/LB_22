#pragma once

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
        if (pwm.begin())
        {
            pwm.setOutputMode(true); // Disable inversion
            pwm.setPWMFreq(222); // PWM frequency
            return true;
        }
        else
        {
            return false;
        }
    }

    void writePin(uint8_t pin, bool state)
    {
        if(state){
                pwm.setPWM(pin,4096,0);
        }else{
            pwm.setPWM(pin,0,4096);
        }
        
    }
    void writeAnalogPin(uint8_t pin, uint16_t value)
    {
            pwm.setPin(pin, value);
    }

    ~PCA9685Expander() {};
};

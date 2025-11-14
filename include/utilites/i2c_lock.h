#pragma once
#include <Arduino.h>

class I2CLock {
public:
    I2CLock()  { xSemaphoreTake(getMutex(), portMAX_DELAY);
    Serial.println("lock"); }
    ~I2CLock() { xSemaphoreGive(getMutex()); 
     Serial.println("unlock");}

private:
    static SemaphoreHandle_t& getMutex() {
        static SemaphoreHandle_t mutex = xSemaphoreCreateMutex();
        return mutex;
    }
};


#pragma once
#include <cstdint>
#include <port_manager/port_manager.h>
#define A_CVD 3.9083e-3
#define B_CVD -5.775e-7
#define R0 1000.0 

class RtdTemperatureSensor{
    public:
  enum class RtdChannel {
    Channel1,
    Channel2, 
    Channel3,
    Channel4
};
RtdTemperatureSensor(PortManager* pms);
float read(RtdChannel channel);
void setCalibrateValue(float value);
private:
PortManager *pm;
float current=0.0004613;
float calculate(float value);
};
#include <rtd/rtd.h>

RtdTemperatureSensor::RtdTemperatureSensor(PortManager* pms):pm(pms){
     
};

float RtdTemperatureSensor::read(RtdChannel channel)
{
    float temp = 0.1;
    float voltage = 0.1;
    switch (channel)
    {
    case RtdChannel::Channel1:
        voltage = pm->rtdVoltageRead(PortManager::RTD1);
        break;
    case RtdChannel::Channel2:
        voltage = pm->rtdVoltageRead(PortManager::RTD2);
        break;
    case RtdChannel::Channel3:
        voltage = pm->rtdVoltageRead(PortManager::RTD3);
        break;
    case RtdChannel::Channel4:
        voltage = pm->rtdVoltageRead(PortManager::RTD4);
        break;

    default:
        break;
    }
    temp = calculate(voltage);
    return temp;
};
void RtdTemperatureSensor::setCalibrateValue(float value) {
    current=value;
};

float RtdTemperatureSensor::calculate(float value)
{
    float R = value / current;
    float a = A_CVD;
    float b = B_CVD;
    float ratio = R / R0;
    float D = a * a - 4 * b * (1 - ratio);
    if (D < 0)
        return NAN;
    float T = (-a + sqrt(D)) / (2 * b);
    return T;
};

#pragma once

#include "port_manager\pca_9685_expander.h" ///< Digital and analog outputs
#include "port_manager\pcf_8574_expander.h" ///< Digital inputs
#include <Adafruit_ADS1X15.h>
#include <Adafruit_MCP4728.h>
// #include "logger.h"

#define PCF_ADDR_DI0_DI7 0x23   // scheme 17-21
#define PCF_ADDR_DI8_DI15 0x21  // scheme 1-8
#define PCF_ADDR_DI16_DI21 0x22 // scheme 9-14
#define PCA_ADDR 0x40           // outputs
#define ADS_AI_ADDR 0x48        // ads for ai
#define ADS_RTD_ADDR 0x49       // ads for rtd's

constexpr float Rtop = 62000.0f;          // Ом
constexpr float Rbot = 20000.0f;          // Ом
constexpr float K = (Rtop + Rbot) / Rbot; //

/**
 * @brief portManager for manage di,do,ai,ao
 *
 */
class PortManager
{
private:
    PCA9685Expander outputs;
    PCF8574Expander pca0;
    PCF8574Expander pca1;
    PCF8574Expander pca2;
    Adafruit_ADS1115 ads;
    Adafruit_ADS1115 ads_rtd;
    Adafruit_MCP4728 mcp_ao3_4;

public:
    PortManager() : outputs(PCA_ADDR) {};
    enum DigitalInput
    {
        DI0,
        DI1,
        DI2,
        DI3,
        DI4,
        DI5,
        DI6,
        DI7,
        DI8,
        DI9,
        DI10,
        DI11,
        DI12,
        DI13,
        DI14,
        DI15,
        DI16,
        DI17,
        DI18,
        DI19,
        DI20,
        DI21
    };

    enum DigitalOutput
    {
        DO0,
        DO1,
        DO2,
        DO3,
        DO4,
        DO5,
        DO6,
        DO7
    };

    enum AnalogInput
    {
        AI0,
        AI1
    };

    enum AnalogOutput
    {
        AO0,
        AO1,
        AO2,
        AO3
    };
    enum RTDs
    {
        RTD1,
        RTD2,
        RTD3,
        RTD4
    };

    bool init()
    {
        // I2CLock lock;
        bool outIni = outputs.initialize();
        bool inIni0 = pca0.initialize(PCF_ADDR_DI0_DI7);
        bool inIni1 = pca1.initialize(PCF_ADDR_DI8_DI15);
        bool inIni2 = pca2.initialize(PCF_ADDR_DI16_DI21);
        bool outIni2 = mcp_ao3_4.begin();
        bool ADS = ads.begin(ADS_AI_ADDR, &Wire);
        ads.setGain(GAIN_ONE);
        ads.setDataRate(RATE_ADS1115_250SPS);

        bool Ads_rtd = ads_rtd.begin(ADS_RTD_ADDR, &Wire);
        ads_rtd.setGain(GAIN_TWO);

        return outIni && inIni0 && inIni1 && inIni2 && ADS && Ads_rtd && outIni2;
    }

    void output(uint8_t pin, bool state)
    {
        I2CLock lock;
        outputs.writePin(pin, state);
    }

    void outputAnalog(AnalogOutput ao, float voltage)
    {
        // I2CLock lock;
        // outputs.writeAnalogPin(pin, value);
        uint16_t code = voltageToCode(voltage);
        uint16_t code2 = voltageToCode_MCP4728(voltage);

        switch (ao)
        {
        case AnalogOutput::AO0:
            outputs.writeAnalogPin(8, code); // пин PCA9685
            break;
        case AnalogOutput::AO1:
            outputs.writeAnalogPin(9, code); // пин PCA9685
            break;
        case AnalogOutput::AO2:
            mcp_ao3_4.setChannelValue(MCP4728_CHANNEL_A, code2);

            break;
        case AnalogOutput::AO3:
            mcp_ao3_4.setChannelValue(MCP4728_CHANNEL_B, code2);

            break;
        }
    }

    bool readDI(DigitalInput di)
    {
        // I2CLock lock;
        uint8_t chipIndex = di / 8; // определяем чип
        uint8_t channel = di % 8;   // номер пина внутри чипа

        switch (chipIndex)
        {
        case 0:
            return pca0.readPin(channel); // DI0..DI7
        case 1:
            return pca1.readPin(channel); // DI8..DI15
        case 2:
            return pca2.readPin(channel); // DI16..DI21
        default:
            return false;
        }
    }

    float inputAnalog(AnalogInput ai)
    {
        //  I2CLock lock;
        int16_t raw = ads.readADC_SingleEnded(ai); // AIN0
        Serial.println(raw);
        float v_adc = ads.computeVolts(raw); // В на ножке АЦП
        Serial.println(v_adc);
        float v_in = v_adc * K;
        return v_in;
    }
    float rtdVoltageRead(RTDs rtd_num)
    {
        // I2CLock lock;
        uint16_t adc = ads_rtd.readADC_SingleEnded(rtd_num);
        return adc * 2.048 / 32768.0;
    }

    uint16_t voltageToCode(float Vtarget)
    {
        // I2CLock lock;
        if (Vtarget >= 10.7f)
            return 4095; // верхняя полка

        // обратная формула для линейной области:
        // Vout ≈ 1.12*Vset + 0.05
        // Vset = (10.7 * code) / 4095
        float Vset = (Vtarget - 0.05f) / 1.10f;
        if (Vset < 0)
            Vset = 0;

        int code = (int)lround((Vset / 10.7f) * 4095.0f);
        if (code < 0)
            code = 0;
        if (code > 4095)
            code = 4095;

        return (uint16_t)code;
    }
uint16_t voltageToCode_MCP4728(float Vtarget)
{
    const float R1 = 9100.0f;
    const float R2 = 20000.0f;
    const float VDD = 3.3f;
    
    // Расчет коэффициента усиления неинвертирующего усилителя
    // Vout = Vdac * (1 + R2/R1)
    const float gain = 1.0f + (R2 / R1);
    
    // Максимальное выходное напряжение
    const float VoutMax = VDD * gain;
    if (Vtarget >= VoutMax)
        return 4095;
    
    // Обратный расчет: какое напряжение нужно на DAC
    float Vdac = Vtarget / gain;
    if (Vdac < 0)
        Vdac = 0;
    if (Vdac > VDD)
        Vdac = VDD;
    
    // Преобразование в код DAC
    int code = (int)lround((Vdac / VDD) * 4095.0f);
    if (code < 0)
        code = 0;
    if (code > 4095)
        code = 4095;
    
    return (uint16_t)code;
}
};
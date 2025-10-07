#pragma once

#include <ModbusRTU.h>
#include "storage/data_manager.h"

#define MB_RTU_RX_PIN 2             // пин RX для UART Modbus RTU
#define MB_RTU_TX_PIN 0             // пин TX для UART Modbus RTU
#define MB_RTU_DRIVER_ENABLE_PIN 25 //

class ModbusRtu
{
private:
    ModbusRTU rtu;
    uint16_t cbWrite(TRegister *reg, uint16_t val);

    unsigned long mb_baud = 9600;
    uint32_t mb_mode = SERIAL_8N1;
    uint8_t slaveId = 1;
    DataManager *d_base = nullptr;

public:
    explicit ModbusRtu(DataManager *db);

    bool init();

    void writeRegister(uint16_t address, uint16_t value);
    void writeRegisters(uint16_t startAddress, const uint16_t *values, uint16_t count);

    uint16_t readRegister(uint16_t address);
    void readRegisters(uint16_t startAddress, uint16_t *values, uint16_t count);


    void setBaudRate(unsigned long rtuSpeed);
    void setRtuMode(uint32_t rtuMode);

    void poll();
};

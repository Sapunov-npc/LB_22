#pragma once
#include <Ethernet.h>
#include <ModbusEthernet.h>
#include "storage/data_manager.h"

class ModbusTcp
{
private:
    ModbusEthernet modbusTCP;
    uint16_t cbWrite(TRegister *reg, uint16_t val);
    uint16_t server = 502;
    DataManager *d_base = nullptr;

    public:
    explicit ModbusTcp(DataManager *db);

    bool init();

    void writeRegister(uint16_t address, uint16_t value);
    void writeRegisters(uint16_t startAddress, const uint16_t *values, uint16_t count);

    uint16_t readRegister(uint16_t address);
    void readRegisters(uint16_t startAddress, uint16_t *values, uint16_t count);

    void setServer(uint16_t new_server);
    
    void poll();

};
#include "protocols/modbus_tcp.h"
#include <ModbusRTU.h> //for fast uint16_t inditify

uint16_t ModbusTcp::cbWrite(TRegister *reg, uint16_t val)
{
    // if (d_base->getValue(String(reg->address.address)).toInt() != val)
    //     d_base->setValue(String(reg->address.address), String(val));
    return val;
}

ModbusTcp::ModbusTcp(DataManager *db) : d_base(db) {};

bool ModbusTcp::init()
{
    d_base->initialize();
    //here could be your reading for server value from database
    modbusTCP.server(server);
    modbusTCP.addReg(HREG(0), uint16_t(0), H_REG_COUNT); // Add Holding registers
    modbusTCP.onSetHreg(0, [this](TRegister *reg, uint16_t val)
                        { return this->cbWrite(reg, val); }, H_REG_COUNT);
};

void ModbusTcp::writeRegister(uint16_t address, uint16_t value)
{
   // d_base->writeRegister(address, value);
};
void ModbusTcp::writeRegisters(uint16_t startAddress, const uint16_t *values, uint16_t count)
{
  //  d_base->writeRegisters(startAddress, values, count);
};

uint16_t ModbusTcp::readRegister(uint16_t address)
{
   // return d_base->readRegister(address);
};
void ModbusTcp::readRegisters(uint16_t startAddress, uint16_t *values, uint16_t count)
{
  //  d_base->readRegisters(startAddress, values, count);
};

void ModbusTcp::setServer(uint16_t new_server) {
    server=new_server;
    modbusTCP.server(server);
};

void ModbusTcp::poll() {
        modbusTCP.task();
};
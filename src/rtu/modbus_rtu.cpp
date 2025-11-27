#include <ModbusRTU.h>
#include "rtu/modbus_rtu.h"

#define MB_RTU_RX_PIN 2             // пин RX для UART Modbus RTU
#define MB_RTU_TX_PIN 0             // пин TX для UART Modbus RTU
#define MB_RTU_DRIVER_ENABLE_PIN 25 //

 ModbusRtu::ModbusRtu(DataManager *db) : d_base(db) {};

bool ModbusRtu::init()
{
    Serial2.begin(mb_baud, mb_mode, MB_RTU_RX_PIN, MB_RTU_TX_PIN);
    rtu.begin(&Serial2, MB_RTU_DRIVER_ENABLE_PIN);
    rtu.slave(slaveId);
    rtu.addReg(HREG(0), uint16_t(0), H_REG_COUNT); // Add Holding registers
        rtu.onSetHreg(0, [this](TRegister *reg, uint16_t val) {
        return this->cbWrite(reg, val);
    }, H_REG_COUNT);
    d_base->initialize();
    return true;
}

void ModbusRtu::writeRegister(uint16_t address, uint16_t value)
{
   //d_base->writeRegister(address, value);
   d_base->
}

void ModbusRtu::writeRegisters(uint16_t startAddress, const uint16_t *values, uint16_t count)
{
   // d_base->writeRegisters(startAddress, values, count);
}

uint16_t ModbusRtu::readRegister(uint16_t address)
{
    //return d_base->readRegister(address);
}

void ModbusRtu::readRegisters(uint16_t startAddress, uint16_t *values, uint16_t count)
{
   // d_base->readRegisters(startAddress,values,count);
}

void ModbusRtu::setBaudRate(unsigned long rtuSpeed)
{
    if (rtuSpeed != Serial2.baudRate())
    {
        Serial2.updateBaudRate(rtuSpeed);
        mb_baud = rtuSpeed;
    }
}

void ModbusRtu::setRtuMode(uint32_t rtuMode)
{
    if (mb_mode != rtuMode)
    {
        uint32_t baud = Serial2.baudRate();
        if (!baud)
            baud = 9600;
        Serial2.end();
        Serial2.begin(baud, rtuMode, MB_RTU_RX_PIN, MB_RTU_TX_PIN);
        mb_mode = rtuMode;
    }
}

void ModbusRtu::poll()
{
    rtu.task();
}

//private method callback function
uint16_t ModbusRtu::cbWrite(TRegister *reg, uint16_t val)
{
    // if (d_base->getValue(String(reg->address.address)).toInt() != val)
    //     d_base->setValue(String(reg->address.address), String(val));
    return val;
}
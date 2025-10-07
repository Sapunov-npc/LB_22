#pragma once
#include <Arduino.h>
#include <GyverDBFile.h>
#include <LittleFS.h>

#define H_REG_COUNT 5

/**
 * @file datamanager.h
 * @brief DataManager interface for reading and writing registers.
 *        A compromise between speed and scalability.
 */

// Create hash keys using GyverDB macro - this creates an enum with hashed values
DB_KEYS(keys,
    hReg1,
    hReg2,
    hReg3,
    hReg4,
    hReg5
)

class DataManager {  
public:   
    DataManager();

    // Register-based operations
    void writeRegister(uint16_t reg, uint32_t value);
    uint32_t readRegister(uint16_t reg) ;
    void writeRegisters(uint16_t startReg, const uint16_t* values, uint16_t count);
    void readRegisters(uint16_t startReg, uint16_t* values, uint16_t count) ;

    // Database operations
    void save();
    void load();
    void initialize();
    void tick();

    // Key-value operations
    String getValue(const String& key) ;
    void setValue(const String& key, const String& value);

    GyverDBFile& getDb();

private:
    GyverDBFile db;
    
    // Helper function to convert register number to hash key
    size_t regToKey(uint16_t reg) const;
    
    static constexpr const char* DB_PATH = "/data.db";
};
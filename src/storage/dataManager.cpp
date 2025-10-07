
#include "storage/data_manager.h"

// Constructor - initialize GyverDBFile with filesystem and path
DataManager::DataManager()
    : db(&LittleFS, DB_PATH)
{
    // Constructor body - will be completed in initialize()
}

void DataManager::initialize()
{
    // Start filesystem
    if (!LittleFS.begin())
    {
        Serial.println("ERROR: Failed to mount LittleFS");
        return;
    }

    // Load database from file
    if (db.begin())
    {
        Serial.println("Database loaded successfully");
    }
    else
    {
        Serial.println("Database file not found, creating new one");
    }

    // Initialize default values for registers if they don't exist
    // Using init() - creates cell only if it doesn't exist
    // db.init(keys::hReg1, 0U);  // U suffix for uint32_t
    // db.init(keys::hReg2, 0U);
    // db.init(keys::hReg3, 0U);
    // db.init(keys::hReg4, 0U);
    // db.init(keys::hReg5, 0U);
    DB_INIT(db,
            (keys::hReg1, 0U),
            (keys::hReg2, 0U),
            (keys::hReg3, 0U),
            (keys::hReg4, 0U),
            (keys::hReg5, 0U));

}

void DataManager::writeRegister(uint16_t reg, uint32_t value)
{
    if (reg >= H_REG_COUNT)
    {
        Serial.println("ERROR: Register index out of range");
        return;
    }

    size_t key = regToKey(reg);

    // Use update() to modify existing cell, or set() to create if doesn't exist
    db.set(key, value);
}

uint32_t DataManager::readRegister(uint16_t reg)
{
    if (reg >= H_REG_COUNT)
    {
        Serial.println("ERROR: Register index out of range");
        return 0;
    }

    size_t key = regToKey(reg);

    // Check if key exists
    if (!db.has(key))
    {
        return 0; // Return default value if register doesn't exist
    }

    // Read and convert to uint32_t
    return db.get(key).toInt();
}

void DataManager::writeRegisters(uint16_t startReg, const uint16_t *values, uint16_t count)
{
    if (!values)
    {
        Serial.println("ERROR: Null pointer passed to writeRegisters");
        return;
    }

    if (startReg + count > H_REG_COUNT)
    {
        Serial.println("ERROR: Register range out of bounds");
        return;
    }

    for (uint16_t i = 0; i < count; i++)
    {
        writeRegister(startReg + i, values[i]);
    }
}

void DataManager::readRegisters(uint16_t startReg, uint16_t *values, uint16_t count)
{
    if (!values)
    {
        Serial.println("ERROR: Null pointer passed to readRegisters");
        return;
    }

    if (startReg + count > H_REG_COUNT)
    {
        Serial.println("ERROR: Register range out of bounds");
        return;
    }

    for (uint16_t i = 0; i < count; i++)
    {
        values[i] = readRegister(startReg + i);
    }
}

void DataManager::save()
{
    // Force immediate save to file
    if (db.update())
    {
        Serial.println("Database saved to file");
    }
    else
    {
        Serial.println("ERROR: Failed to save database");
    }
}

void DataManager::load()
{
    // Reload from file (reinitialize)
    initialize();
}

void DataManager::tick()
{
    // Call GyverDBFile tick - handles automatic saving with timeout
    if (db.tick())
    {
        // Returns true when database was actually saved
        Serial.println("Database auto-saved");
    }
}

String DataManager::getValue(const String &key)
{
    if (!db.has(key.c_str()))
    {
        return String(); // Return empty string if key doesn't exist
    }

    return db.get(key.c_str()).toString();
}

void DataManager::setValue(const String &key, const String &value)
{
    db.set(key.c_str(), value.c_str());
}

// Private helper function to map register index to hash key
size_t DataManager::regToKey(uint16_t reg) const
{
    switch (reg)
    {
    case 0:
        return keys::hReg1;
    case 1:
        return keys::hReg2;
    case 2:
        return keys::hReg3;
    case 3:
        return keys::hReg4;
    case 4:
        return keys::hReg5;
    default:
        Serial.println("ERROR: Invalid register index in regToKey");
        return keys::hReg1; // Return first register as fallback
    }
}

GyverDBFile &DataManager::getDb()
{
    return db;
};

// ============ USAGE EXAMPLE ============

// #include "datamanager.h"

// DataManager dm;

// void setup() {
//     Serial.begin(115200);
    
//     // Initialize database
//     dm.initialize();
    
//     // Write some test data
//     dm.writeRegister(0, 12345);
//     dm.writeRegister(1, 67890);
    
//     // Write key-value pairs
//     dm.setValue("device_name", "ESP32_Device");
//     dm.setValue("version", "1.0.0");
    
//     // Force save
//     dm.save();
// }

// void loop() {
//     // Call tick for automatic saving
//     dm.tick();
    
//     // Read registers
//     uint32_t val1 = dm.readRegister(0);
//     uint32_t val2 = dm.readRegister(1);
    
//     Serial.printf("Register 0: %u, Register 1: %u\n", val1, val2);
    
//     // Read string values
//     String deviceName = dm.getValue("device_name");
//     Serial.println("Device: " + deviceName);
    
//     delay(5000);
// }
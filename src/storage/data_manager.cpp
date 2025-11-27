#include "storage/data_manager.h"
#define DM_GET(KEY, DEFAULT)                                    \
    {                                                           \
        if (xSemaphoreTake(mutex, pdMS_TO_TICKS(20)) == pdTRUE) \
        {                                                       \
            auto val = db->get(KEY);                            \
            xSemaphoreGive(mutex);                              \
            return val;                                         \
        }                                                       \
        else                                                    \
        {                                                       \
            return DEFAULT;                                     \
        }                                                       \
    }

#define DM_SET(KEY, VALUE)                                      \
    {                                                           \
        if (xSemaphoreTake(mutex, pdMS_TO_TICKS(20)) == pdTRUE) \
        {                                                       \
            db->set(KEY, VALUE);                                \
            xSemaphoreGive(mutex);                              \
        }                                                       \
    }

// Constructor - initialize GyverDBFile with filesystem and path
DataManager::DataManager()
    : db(new GyverDBFile(&LittleFS, DB_PATH))
{
    // Constructor body - will be completed in initialize()
}

void DataManager::regToSet(uint16_t reg, uint16_t value){
   
};
uint16_t DataManager::regToGet(uint16_t reg){};

void DataManager::initialize()
{
    // Start filesystem
    if (!LittleFS.begin())
    {
        Serial.println("ERROR: Failed to mount LittleFS");
        return;
    }

    // Load database from file
    if (db->begin())
    {
        Serial.println("Database loaded successfully");
    }
    else
    {
        Serial.println("Database file not found, creating new one");
    }

    db->init(keys::hTempChannel, 30U);
    db->init(keys::hTempWater, 70U);
    db->init(keys::hTempPremises, 30U);
    db->init(keys::hMinTempWater, 20U);
    db->init(keys::hWarm, 20U);
    db->init(keys::hFanSpeed, 50U);
    db->init(keys::hTimeRecupInSec, 20U);
    db->init(keys::hTimeBlowing, 30U);
    db->init(keys::hDurOfTimePumpMoving, 60U);
    db->init(keys::hTimePumpMoving, 24U);
    db->init(keys::hTimeReadyDiffPres, 30U);
    db->init(keys::hHysterSet, 60U);
    db->init(keys::hP, 1U);
    db->init(keys::hD, 1U);
    db->init(keys::hI, 0U);
    db->init(keys::hP2, 1U);
    db->init(keys::hD2, 1U);
    db->init(keys::hI2, 0U);
    db->init(keys::hHumid, 50U);
}
// if (xSemaphoreTake(dbMutex, portMAX_DELAY) == pdTRUE) { //take mutex
//  dbMutex = xSemaphoreCreateRecursiveMutex(); - recursive
//  Геттеры
float DataManager::getHTempChannel() const DM_GET(keys::hTempChannel, -9999.0f);
float DataManager::getHTempWater() const DM_GET(keys::hTempWater, -9999.0f);
float DataManager::getHTempPremises() const DM_GET(keys::hTempPremises, -9999.0f);

float DataManager::getHMinTempWater() const DM_GET(keys::hMinTempWater, -9999.0f);
bool DataManager::getHWarm() const DM_GET(keys::hWarm, false);
int DataManager::getHFanSpeed() const DM_GET(keys::hFanSpeed, -1);

int DataManager::getHTimeRecupInSec() const DM_GET(keys::hTimeRecupInSec, -1);
int DataManager::getHTimeBlowing() const DM_GET(keys::hTimeBlowing, -1);
int DataManager::getHDurOfTimePumpMoving() const DM_GET(keys::hDurOfTimePumpMoving, -1);
int DataManager::getHTimePumpMoving() const DM_GET(keys::hTimePumpMoving, -1);
int DataManager::getHTimeReadyDiffPres() const DM_GET(keys::hTimeReadyDiffPres, -1);

float DataManager::getHHysterSet() const DM_GET(keys::hHysterSet, -9999.0f);
float DataManager::getHP() const DM_GET(keys::hP, -9999.0f);
float DataManager::getHD() const DM_GET(keys::hD, -9999.0f);
float DataManager::getHI() const DM_GET(keys::hI, -9999.0f);
float DataManager::getHP2() const DM_GET(keys::hP2, -9999.0f);
float DataManager::getHD2() const DM_GET(keys::hD2, -9999.0f);
float DataManager::getHI2() const DM_GET(keys::hI2, -9999.0f);

float DataManager::getHHumid() const DM_GET(keys::hHumid, -9999.0f);

// Сеттеры
void DataManager::setHTempChannel(float value) DM_SET(keys::hTempChannel, value);
void DataManager::setHTempWater(float value) DM_SET(keys::hTempWater, value);
void DataManager::setHTempPremises(float value) DM_SET(keys::hTempPremises, value);

void DataManager::setHMinTempWater(float value) DM_SET(keys::hMinTempWater, value);
void DataManager::setHWarm(bool value) DM_SET(keys::hWarm, value);
void DataManager::setHFanSpeed(int value) DM_SET(keys::hFanSpeed, value);

void DataManager::setHTimeRecupInSec(int value) DM_SET(keys::hTimeRecupInSec, value);
void DataManager::setHTimeBlowing(int value) DM_SET(keys::hTimeBlowing, value);
void DataManager::setHDurOfTimePumpMoving(int value) DM_SET(keys::hDurOfTimePumpMoving, value);
void DataManager::setHTimePumpMoving(int value) DM_SET(keys::hTimePumpMoving, value);
void DataManager::setHTimeReadyDiffPres(int value) DM_SET(keys::hTimeReadyDiffPres, value);

void DataManager::setHHysterSet(float value) DM_SET(keys::hHysterSet, value);
void DataManager::setHP(float value) DM_SET(keys::hP, value);
void DataManager::setHD(float value) DM_SET(keys::hD, value);
void DataManager::setHI(float value) DM_SET(keys::hI, value);

void DataManager::setHP2(float value) DM_SET(keys::hP2, value);
void DataManager::setHD2(float value) DM_SET(keys::hD2, value);
void DataManager::setHI2(float value) DM_SET(keys::hI2, value);

void DataManager::setHHumid(float value) DM_SET(keys::hHumid, value);

void DataManager::save()
{
    if (xSemaphoreTake(mutex, pdMS_TO_TICKS(100)) == pdTRUE)
    {
        // Force immediate save to file
        if (db->update())
        {
            Serial.println("Database saved to file");
        }
        else
        {
            Serial.println("ERROR: Failed to save database");
        }
        xSemaphoreGive(mutex);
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
    if (db->tick())
    {
        // Returns true when database was actually saved
        Serial.println("Database auto-saved");
    }
}

GyverDBFile &DataManager::getDb()
{
    return *db;
};

DataManager::~DataManager()
{
    delete db;
    if (mutex != NULL)
    {
        vSemaphoreDelete(mutex);
    }
};
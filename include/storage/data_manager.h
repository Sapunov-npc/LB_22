#pragma once
#include <Arduino.h>
#include <GyverDBFile.h>
#include <LittleFS.h>


#define H_REG_COUNT 20

/**
 * @file datamanager.h
 * @brief DataManager interface for reading and writing registers.
 *        A compromise between speed and scalability.
 */

// Create hash keys using GyverDB macro - this creates an enum with hashed values
DB_KEYS(keys,
        hTempChannel,
        hTempWater,
        hTempPremises,
        hMinTempWater,
        hWarm,
        hFanSpeed,
        hTimeRecupInSec,
        hTimeBlowing,
        hDurOfTimePumpMoving,
        hTimePumpMoving,
        hTimeReadyDiffPres,
        hHysterSet,
        hP,
        hD,
        hI,
        hP2,
        hD2,
        hI2,
        hHumid)

class DataManager
{
public:
    DataManager();

    void regToSet(uint16_t reg,uint16_t value);
    uint16_t regToGet(uint16_t reg);
    // Геттеры
    float getHTempChannel() const;
    float getHTempWater() const;
    float getHTempPremises() const;
    float getHMinTempWater() const;
    bool getHWarm() const;
    int getHFanSpeed() const;
    int getHTimeRecupInSec() const;
    int getHTimeBlowing() const;
    int getHDurOfTimePumpMoving() const;
    int getHTimePumpMoving() const;
    int getHTimeReadyDiffPres() const;
    float getHHysterSet() const;
    float getHP() const;
    float getHD() const;
    float getHI() const;
    float getHP2() const;
    float getHD2() const;
    float getHI2() const;
    float getHHumid() const;

    // Сеттеры
    void setHTempChannel(float value);
    void setHTempWater(float value);
    void setHTempPremises(float value);
    void setHMinTempWater(float value);
    void setHWarm(bool value);
    void setHFanSpeed(int value);
    void setHTimeRecupInSec(int value);
    void setHTimeBlowing(int value);
    void setHDurOfTimePumpMoving(int value);
    void setHTimePumpMoving(int value);
    void setHTimeReadyDiffPres(int value);
    void setHHysterSet(float value);
    void setHP(float value);
    void setHD(float value);
    void setHI(float value);
    void setHP2(float value);
    void setHD2(float value);
    void setHI2(float value);
    void setHHumid(float value);

    // Database operations
    void save();
    void load();
    void initialize();
    void tick();

    ~DataManager();

    GyverDBFile &getDb();

private:
    GyverDBFile *db;
    SemaphoreHandle_t mutex;
    static constexpr const char *DB_PATH = "/data.db";
};
#include <Arduino.h>
#include <Wire.h>
#include "port_manager/port_manager.h"
#include "display_ui/ui/display.h"
#include "rtd/rtd.h"
#include <LittleFS.h>


PortManager pm;
GyverDBFile f(&LittleFS,"/data/data.db");
RtdTemperatureSensor rtd(&pm);


// Выделяем память статически, но не инициализируем
static uint8_t displayBuffer[sizeof(DisplayUI)] __attribute__((aligned(4)));
DisplayUI *display = nullptr;

// Задача для второго ядра (Core 1) - управление дисплеем
void taskOnCore1(void *parameter)
{
    // Используем placement new - создаём объект в уже выделенной памяти
    display = new (displayBuffer) DisplayUI(&pm,&f);

    Serial.println("DisplayUI constructed on Core 1");

    display->init();
    Serial.println("display initialized on Core 1");

    while (1)
    {
        display->tick();


        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void setup()
{
    f.set("temp_sens_1",0.0);
    Serial.begin(115200);
    delay(500); // Увеличенная задержка для стабилизации
    Serial.println("\n\n=== System Starting ===");
    Serial.println("serial initialized");

    // Проверка PSRAM в начале
    if (psramFound())
    {
        Serial.println("PSRAM обнаружена!");
        Serial.printf("Общий объём PSRAM: %d байт\n", ESP.getPsramSize());
        Serial.printf("Свободно PSRAM: %d байт\n", ESP.getFreePsram());
    }
    else
    {
        Serial.println("PSRAM не обнаружена.");
    }

    // Информация о памяти
    Serial.printf("Free heap: %d bytes\n", ESP.getFreeHeap());
    Serial.printf("Heap size: %d bytes\n", ESP.getHeapSize());

    Wire.begin();
    Serial.println("wire initialized");

    // Инициализация PortManager на Core 0
    pm.init();
    Serial.println("pm initialized on Core 0");

    // Создаём задачу на Core 1 с увеличенным стеком
    BaseType_t result = xTaskCreatePinnedToCore(
        taskOnCore1,
        "DisplayTask",
        20480, // 20KB стека
        NULL,
        2, // Повышенный приоритет
        NULL,
        1);

    if (result == pdPASS)
    {
        Serial.println("Display task created on Core 1");
    }
    else
    {
        Serial.println("ERROR: Failed to create display task");
    }

    delay(500); // Даём время на инициализацию
    Serial.println("=== Setup Complete ===\n");
}

void loop()
{
    // static float voltage = 0.0;
    // if (Serial.available() > 0)
    // {
    //     String input = Serial.readStringUntil('\n');
    //     input.trim();
    //     voltage = input.toFloat();
    // }
    // pm.outputAnalog(pm.AO2, voltage);
    // pm.outputAnalog(pm.AO3, voltage);
   
    f.set("temp_sens_1", rtd.read(RtdTemperatureSensor::RtdChannel::Channel1));
    delay(10000);
}
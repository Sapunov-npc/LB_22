#pragma once
#include <ui.h>
#include <lvgl.h>
#include <TFT_eSPI.h>
#include <Adafruit_PCF8574.h>
#include "utilites/i2c_lock.h"
#include "port_manager/port_manager.h"
#include <GyverDBFile.h>

#define BTN_UP 0
#define BTN_DOWN 3
#define BTN_LEFT 4
#define BTN_RIGHT 1
#define BTN_OK 2
#define BTN_BACK 5
#define BTN_NONE 15

class DisplayUI
{
private:
    typedef void (DisplayUI::*button_handler_t)(const uint8_t &btn);
    static const uint16_t screenWidth = 320;
    static const uint16_t screenHeight = 170;
    static inline lv_color_t *buf=nullptr;
    static inline lv_color_t *buf2=nullptr;
    static inline lv_disp_t *disp=nullptr;
    static uint32_t my_tick_get_cb(void) { return millis(); }
    Adafruit_PCF8574 pcf4;
    lv_event_t ev;
    uint8_t askButtons();
    void buttonProcess(const uint8_t &buttonCode);
    void MainWindow_button_handler(const uint8_t &btn);
    void MenuScreen_button_handler(const uint8_t &btn);
    void DaTimeScreen_button_handler(const uint8_t &btn);
    void MenuScr_button_handler(const uint8_t &btn);
    void AlarmsScreen_button_handler(const uint8_t &btn);
    void Setting_button_handler(const uint8_t &btn);
    void ValueSetScreen_button_handler(const uint8_t &btn);
    void TypeOfSystem_button_handler(const uint8_t &btn);
    static void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *pixelmap);
    void my_disp_flush_impl(lv_display_t *disp, const lv_area_t *area, uint8_t *pixelmap);

    button_handler_t handlers[8] = {
        &DisplayUI::MainWindow_button_handler,
        &DisplayUI::MenuScr_button_handler,
        &DisplayUI::DaTimeScreen_button_handler,
        &DisplayUI::AlarmsScreen_button_handler,
        &DisplayUI::Setting_button_handler,
        &DisplayUI::ValueSetScreen_button_handler,
        &DisplayUI::TypeOfSystem_button_handler,
        &DisplayUI::MenuScreen_button_handler};
    lv_group_t *group;
    lv_group_t *group_type_of_system;
    lv_group_t *group_menu_screen;
    lv_group_t *group_menu_screen2;
    uint8_t current_screen = 0;
    uint8_t current_type_of_system = 0;
    static inline DisplayUI *instance=nullptr;
    TFT_eSPI tft = TFT_eSPI();
    uint32_t lastButtonCheck = 0;
    const uint32_t buttonCheckInterval = 180; // интервал между проверками кнопок
    PortManager *pm;
    GyverDBFile *storage;
    public:
    bool test_key=false;
    enum
    {
        SCREENBUFFER_SIZE_PIXELS = screenWidth * screenHeight // /4
    };
    DisplayUI(PortManager *p,GyverDBFile *f);
    bool init();
    void tick();
};

// // В заголовочном файле DisplayUI.h
// class DisplayUI {
// private:
//     enum ButtonState {
//         BTN_IDLE,
//         BTN_DEBOUNCE,
//         BTN_PRESSED,
//         BTN_HELD,
//         BTN_RELEASED
//     };

//     struct ButtonInfo {
//         ButtonState state;
//         uint32_t stateChangeTime;
//         uint8_t buttonCode;
//         bool processed;
//     };

//     ButtonInfo btnInfo;
//     uint8_t lastButtonsByte;
    
//     static constexpr uint32_t DEBOUNCE_TIME = 50;      // мс
//     static constexpr uint32_t LONG_PRESS_TIME = 500;   // мс для долгого нажатия
//     static constexpr uint32_t REPEAT_TIME = 150;       // мс для повтора при удержании
    
//     uint32_t lastButtonCheck;
//     uint32_t buttonCheckInterval;

//     void processButtonStateMachine();
//     void handleButtonAction(uint8_t buttonCode, bool isLongPress = false);

// public:
//     DisplayUI() : lastButtonsByte(0xFF), lastButtonCheck(0), buttonCheckInterval(10) {
//         btnInfo.state = BTN_IDLE;
//         btnInfo.stateChangeTime = 0;
//         btnInfo.buttonCode = 15;
//         btnInfo.processed = false;
//     }
    
//     void updateButtons(); // Вызывать в loop()
// };

// В файле реализации DisplayUI.cpp

// void DisplayUI::updateButtons() {
//     if (millis() - lastButtonCheck < buttonCheckInterval) {
//         return;
//     }
//     lastButtonCheck = millis();
    
//     processButtonStateMachine();
// }

// void DisplayUI::processButtonStateMachine() {
//     uint32_t currentTime = millis();
//     uint8_t currentButtonsByte = pcf4.digitalReadByte();
    
//     // Инвертируем, так как кнопки активны LOW (0 = нажата)
//     currentButtonsByte = ~currentButtonsByte;
    
//     // Маскируем только первые 6 бит (кнопки 0-5)
//     currentButtonsByte &= 0x3F;
    
//     switch (btnInfo.state) {
//         case BTN_IDLE:
//             if (currentButtonsByte != 0) {
//                 // Кнопка нажата, переходим к дебаунсу
//                 btnInfo.state = BTN_DEBOUNCE;
//                 btnInfo.stateChangeTime = currentTime;
//                 btnInfo.buttonCode = 15;
                
//                 // Определяем, какая кнопка нажата (первая активная)
//                 for (uint8_t i = 0; i < 6; ++i) {
//                     if (currentButtonsByte & (1 << i)) {
//                         btnInfo.buttonCode = i;
//                         break;
//                     }
//                 }
//             }
//             break;
            
//         case BTN_DEBOUNCE:
//             if (currentTime - btnInfo.stateChangeTime >= DEBOUNCE_TIME) {
//                 if (currentButtonsByte & (1 << btnInfo.buttonCode)) {
//                     // Кнопка все еще нажата после дебаунса
//                     btnInfo.state = BTN_PRESSED;
//                     btnInfo.stateChangeTime = currentTime;
//                     btnInfo.processed = false;
//                 } else {
//                     // Ложное срабатывание, возврат в IDLE
//                     btnInfo.state = BTN_IDLE;
//                 }
//             }
//             break;
            
//         case BTN_PRESSED:
//             if (!(currentButtonsByte & (1 << btnInfo.buttonCode))) {
//                 // Кнопка отпущена - короткое нажатие
//                 if (!btnInfo.processed) {
//                     handleButtonAction(btnInfo.buttonCode, false);
//                 }
//                 btnInfo.state = BTN_RELEASED;
//                 btnInfo.stateChangeTime = currentTime;
//             } else if (currentTime - btnInfo.stateChangeTime >= LONG_PRESS_TIME) {
//                 // Переход в состояние удержания
//                 btnInfo.state = BTN_HELD;
//                 btnInfo.stateChangeTime = currentTime;
                
//                 // Опционально: обработать долгое нажатие
//                 // handleButtonAction(btnInfo.buttonCode, true);
//             }
//             break;
            
//         case BTN_HELD:
//             if (!(currentButtonsByte & (1 << btnInfo.buttonCode))) {
//                 // Кнопка отпущена после удержания
//                 if (!btnInfo.processed) {
//                     handleButtonAction(btnInfo.buttonCode, true);
//                 }
//                 btnInfo.state = BTN_RELEASED;
//                 btnInfo.stateChangeTime = currentTime;
//             } else if (currentTime - btnInfo.stateChangeTime >= REPEAT_TIME) {
//                 // Повторное действие при удержании (опционально)
//                 btnInfo.stateChangeTime = currentTime;
//                 // handleButtonAction(btnInfo.buttonCode, false);
//             }
//             break;
            
//         case BTN_RELEASED:
//             if (currentTime - btnInfo.stateChangeTime >= DEBOUNCE_TIME) {
//                 if (currentButtonsByte == 0) {
//                     // Все кнопки отпущены
//                     btnInfo.state = BTN_IDLE;
//                 } else {
//                     // Другая кнопка нажата, начинаем заново
//                     btnInfo.state = BTN_IDLE;
//                     // Следующий цикл обработает новую кнопку
//                 }
//             }
//             break;
//     }
    
//     lastButtonsByte = currentButtonsByte;
// }

// void DisplayUI::handleButtonAction(uint8_t buttonCode, bool isLongPress) {
//     if (btnInfo.processed) {
//         return;
//     }
    
//     btnInfo.processed = true;
    
//     // Вызываем существующую функцию обработки
//     if (!isLongPress) {
//         buttonProcess(buttonCode);
//     } else {
//         // Опционально: отдельная обработка для долгих нажатий
//         // buttonProcessLong(buttonCode);
//     }
// }

// // Альтернативный вариант для MainWindow
// void DisplayUI::MainWindow_updateButtons() {
//     updateButtons();
    
//     if (btnInfo.state == BTN_PRESSED && !btnInfo.processed) {
//         // Маппинг кнопок для MainWindow
//         uint8_t mappedButton = 15;
        
//         switch (btnInfo.buttonCode) {
//             case 0: mappedButton = BTN_UP; break;
//             case 1: mappedButton = BTN_RIGHT; break;
//             case 2: mappedButton = BTN_OK; break;
//             case 3: mappedButton = BTN_DOWN; break;
//             case 4: mappedButton = BTN_LEFT; break;
//             case 5: mappedButton = BTN_BACK; break;
//         }
        
//         if (mappedButton != 15) {
//             MainWindow_button_handler(mappedButton);
//             btnInfo.processed = true;
//         }
//     }
// }

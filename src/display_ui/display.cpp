#include "display_ui/ui/display.h"

DisplayUI::DisplayUI(PortManager *p, GyverDBFile *f) : pm(p), storage(f) {};

uint8_t DisplayUI::askButtons()
{
    if (millis() - lastButtonCheck < buttonCheckInterval)
    {
        return 15; // Если еще не пришел момент для следующей проверки
    }
    lastButtonCheck = millis(); // Обновляем время последней проверки

    for (uint8_t i = 0; i < 6; ++i)
    {
        if (!pcf4.digitalRead(i))
        {             // Проверяем состояние кнопки
            return i; // Возвращаем номер кнопки
        }
    }
    return 15; // Если кнопка не нажата
};
void DisplayUI::buttonProcess(const uint8_t &buttonCode)
{
    lv_event_t ev;

    switch (buttonCode)
    {
    case 0:
        _ui_screen_change(&ui_DaTimeScreen, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_DaTimeScreen_screen_init); // top

        break;

    case 1:
        lv_anim_del(ui_Image23, NULL); // Удаляем все анимации, привязанные к объекту

        lv_timer_handler();                                                                   // Принудительное обновление всех объектов перед сменой экрана
        _ui_screen_change(&ui_MenuScr, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MenuScr_screen_init); // left

        break;

    case 2:
        ev.code = LV_EVENT_CLICKED;
        if (lv_scr_act() == ui_MainWindow)
        {
            lv_anim_del(ui_Image23, NULL); // Удаляем все анимации, привязанные к объекту
            lv_anim_del_all();
            lv_timer_handler(); // Принудительное обновление всех объектов перед сменой экрана

            if (lv_obj_has_flag(ui_Button1, LV_OBJ_FLAG_HIDDEN))
            {
                ui_event_Button3(&ev);
                lv_timer_handler();
            }
            else if (lv_obj_has_flag(ui_Button3, LV_OBJ_FLAG_HIDDEN))
            {
                ui_event_Button1(&ev);
                lv_timer_handler();
            }
        }
        break;

    case 3:
        _ui_screen_change(&ui_TypeOfSystem, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_TypeOfSystem_screen_init); // top
        break;
    case 4:
        lv_anim_del(ui_Image23, NULL); // Удаляем все анимации, привязанные к объекту

        lv_timer_handler();                                                                             // Принудительное обновление всех объектов перед сменой экрана
        _ui_screen_change(&ui_AlarmsScreen, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_AlarmsScreen_screen_init); // right
        break;

    case 5:
        _ui_screen_change(&ui_MainWindow, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MainWindow_screen_init); // top
        break;

    default:
        break;
    }
};
void DisplayUI::MainWindow_button_handler(const uint8_t &btn)
{
    if (btn == BTN_UP)
    {
        _ui_screen_change(&ui_DaTimeScreen, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_DaTimeScreen_screen_init);
    }
    else if (btn == BTN_RIGHT)
    {
        lv_anim_del(ui_Image23, NULL);                                                        // Удаляем все анимации, привязанные к объекту
        lv_timer_handler();                                                                   // Принудительное обновление всех объектов перед сменой экрана
        _ui_screen_change(&ui_MenuScr, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MenuScr_screen_init); // left
    }
    else if (btn == BTN_OK)
    {
        ev.code = LV_EVENT_CLICKED;
        lv_anim_del(ui_Image23, NULL); // Удаляем все анимации, привязанные к объекту
        lv_anim_del_all();
        lv_timer_handler(); // Принудительное обновление всех объектов перед сменой экрана

        if (lv_obj_has_flag(ui_Button1, LV_OBJ_FLAG_HIDDEN))
        {
            ui_event_Button3(&ev);
            lv_timer_handler();
            //  songRelay(false);
        }
        else if (lv_obj_has_flag(ui_Button3, LV_OBJ_FLAG_HIDDEN))
        {
            ui_event_Button1(&ev);
            lv_timer_handler();
            // songRelay(true);
        }
    }
    else if (btn == BTN_DOWN)
    {
        _ui_screen_change(&ui_TypeOfSystem, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_TypeOfSystem_screen_init); // top
    }
    else if (btn == BTN_LEFT)
    {
        // lv_anim_del(ui_Image23, NULL); // Удаляем все анимации, привязанные к объекту

        // lv_timer_handler();                                                                             // Принудительное обновление всех объектов перед сменой экрана
        // _ui_screen_change(&ui_AlarmsScreen, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_AlarmsScreen_screen_init); // right
    }
    else if (btn == BTN_BACK)
    {
        _ui_screen_change(&ui_MainWindow, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MainWindow_screen_init); // top
    }
};
void DisplayUI::MenuScreen_button_handler(const uint8_t &btn)
{
    lv_indev_t *indev = lv_indev_get_next(NULL); // Получаем указатель на устройство ввода
    if (indev != NULL)
    {
        lv_indev_set_group(indev, group_menu_screen2); // Устанавливаем группу для устройства ввода
    }
    if (btn == BTN_DOWN)
    {
        lv_group_focus_next(group_menu_screen2); // Переход к следующему объекту в группе
    }
    else if (btn == BTN_UP)
    {
        lv_group_focus_prev(group_menu_screen2); // Переход к предыдущему объекту в группе
    }
    if (btn == BTN_OK)
    {
        lv_obj_t *focused_btn = lv_group_get_focused(group_menu_screen2);
        lv_obj_send_event(focused_btn, LV_EVENT_CLICKED, NULL);
        lv_obj_t *cb = ui_Checkbox1;
        test_key = lv_obj_has_state(cb, LV_STATE_CHECKED);
        Serial.println(test_key);
    }
    else if (btn == BTN_BACK)
    {
        _ui_screen_change(&ui_MenuScr, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MenuScr_screen_init); // top
    }
};
void DisplayUI::DaTimeScreen_button_handler(const uint8_t &btn)
{
    if (btn == BTN_OK)
    {
        _ui_screen_change(&ui_MainWindow, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MainWindow_screen_init); // top
    }
    else if (btn == BTN_BACK)
    {
        _ui_screen_change(&ui_MainWindow, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MainWindow_screen_init); // top
    }
};
void DisplayUI::MenuScr_button_handler(const uint8_t &btn)
{
    lv_indev_t *indev = lv_indev_get_next(NULL); // Получаем указатель на устройство ввода
    if (indev != NULL)
    {
        lv_indev_set_group(indev, group); // Устанавливаем группу для устройства ввода
    }
    if (btn == BTN_RIGHT)
    {
        lv_group_focus_next(group); // Переход к следующему объекту в группе
    }
    else if (btn == BTN_LEFT)
    {
        lv_group_focus_prev(group); // Переход к предыдущему объекту в группе
    }
    else if (btn == BTN_OK)
    {
        lv_obj_t *focused_btn = lv_group_get_focused(group);
        lv_obj_send_event(focused_btn, LV_EVENT_CLICKED, NULL);
    }
    else if (btn == BTN_BACK)
    {
        _ui_screen_change(&ui_MainWindow, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MainWindow_screen_init); // top
    }
};
void DisplayUI::AlarmsScreen_button_handler(const uint8_t &btn)
{
    if (btn == BTN_OK)
    {
        _ui_screen_change(&ui_MainWindow, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MainWindow_screen_init); // top
    }
    else if (btn == BTN_BACK)
    {
        _ui_screen_change(&ui_MainWindow, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MainWindow_screen_init); // top
    }
};
void DisplayUI::Setting_button_handler(const uint8_t &btn)
{
    lv_indev_t *indev = lv_indev_get_next(NULL); // Получаем указатель на устройство ввода
    if (indev != NULL)
    {
        lv_indev_set_group(indev, group_menu_screen); // Устанавливаем группу для устройства ввода
    }
    if (btn == BTN_OK)
    {
        _ui_screen_change(&ui_ValueSetScreen, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_ValueSetScreen_screen_init); // top
    }
    else if (btn == BTN_BACK)
    {
        _ui_screen_change(&ui_MenuScr, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MenuScr_screen_init); // top
    }
    else if (btn == BTN_UP)
    {
        lv_group_focus_prev(group_menu_screen); // Переход к предыдущему объекту в группе
        lv_obj_t *focused_btn = lv_group_get_focused(group_menu_screen);
        lv_obj_scroll_to_view(focused_btn, LV_ANIM_ON); // Прокрутить панель, если нужно
    }
    else if (btn == BTN_DOWN)
    {
        lv_group_focus_next(group_menu_screen); // Переход к следующему объекту в группе
        lv_obj_t *focused_btn = lv_group_get_focused(group_menu_screen);
        lv_obj_scroll_to_view(focused_btn, LV_ANIM_ON); // Прокрутить панель, если нужно
    }
};
void DisplayUI::ValueSetScreen_button_handler(const uint8_t &btn)
{
    if (btn == BTN_RIGHT)
    {
        lv_obj_send_event(ui_Button6, LV_EVENT_CLICKED, NULL);
    }
    else if (btn == BTN_LEFT)
    {
        lv_obj_send_event(ui_Button7, LV_EVENT_CLICKED, NULL);
    }
    if (btn == BTN_OK)
    {
        _ui_screen_change(&ui_Setting, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_Setting_screen_init); // top
    }
    else if (btn == BTN_BACK)
    {
        _ui_screen_change(&ui_Setting, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_Setting_screen_init); // top
    }
};
void DisplayUI::TypeOfSystem_button_handler(const uint8_t &btn)
{

    lv_indev_t *indev = lv_indev_get_next(NULL); // Получаем указатель на устройство ввода
    if (indev != NULL)
    {
        lv_indev_set_group(indev, group_type_of_system); // Устанавливаем группу для устройства ввода
    }
    if (btn == BTN_RIGHT)
    {
        lv_group_focus_next(group_type_of_system); // Переход к следующему объекту в группе
    }
    else if (btn == BTN_LEFT)
    {
        lv_group_focus_prev(group_type_of_system); // Переход к предыдущему объекту в группе
    }
    if (btn == BTN_OK)
    {
        lv_obj_t *focused_btn = lv_group_get_focused(group_type_of_system);
        if (focused_btn == ui_Button8)
        {
            current_type_of_system = 0;
            Serial.println("Водный");
        }
        else if (focused_btn == ui_Button9)
        {
            current_type_of_system = 1;
            Serial.println("Электрический");
        }
        lv_obj_send_event(focused_btn, LV_EVENT_CLICKED, NULL);
        _ui_screen_change(&ui_MainWindow, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MainWindow_screen_init); // top
    }
    else if (btn == BTN_BACK)
    {
        _ui_screen_change(&ui_MainWindow, LV_SCR_LOAD_ANIM_NONE, 0, 0, &ui_MainWindow_screen_init); // top
    }
};
void DisplayUI::my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *pixelmap)
{
    if (instance)
    {
        instance->my_disp_flush_impl(disp, area, pixelmap);
    }
};

bool DisplayUI::init()
{
    instance = this;
    buf = (lv_color_t *)heap_caps_malloc(screenHeight * screenWidth * sizeof(lv_color_t), MALLOC_CAP_SPIRAM);
    buf2 = (lv_color_t *)heap_caps_malloc(screenHeight * screenWidth * sizeof(lv_color_t), MALLOC_CAP_SPIRAM);
    pinMode(12, OUTPUT);
    digitalWrite(12, LOW); // OE = 0, включение выходов
    pinMode(25, OUTPUT);
    pm->output(13, true);
    pm->output(12, true);
    delay(100);
    pm->output(12, false);
    pm->output(10, false);
    delay(10);
    pm->output(10, true);
    delay(120);

    tft.initDMA();
    // here we assume that it was caused Wire.begin()
    if (!pcf4.begin(0x25, &Wire))
    {
        Serial.println(F("pcf4 error!"));
        delay(500);
    }
    else
    {
        Serial.println(F("pcf4 OK"));
        for (uint8_t i = 0; i < 6; ++i)
        {
            pcf4.pinMode(i, INPUT_PULLUP);
        }
    }
    lv_init();
    tft.begin();        /* TFT init */
    tft.setRotation(3); /* Landscape orientation, flipped */

    tft.writecommand(0x26); // GAMSET (Gamma Curve)
    tft.writedata(0x08);    // 0x01 - слабый контраст, 0x02/0x04/0x08 - разные уровни
    disp = lv_display_create(screenWidth, screenHeight);

    lv_display_set_buffers(disp, buf, buf2, SCREENBUFFER_SIZE_PIXELS * sizeof(lv_color_t), LV_DISPLAY_RENDER_MODE_FULL);

    lv_display_set_flush_cb(disp, my_disp_flush);

    lv_tick_set_cb(my_tick_get_cb);

    ui_init();

    // ui_Dropdown1;
    group = lv_group_create();           // Создаем группу
    lv_group_add_obj(group, ui_Button4); // Добавляем объект в группу
    lv_group_add_obj(group, ui_Button5); // Добавляем объект в группу

    // for type of system screen
    group_type_of_system = lv_group_create();           // Создаем группу
    lv_group_add_obj(group_type_of_system, ui_Button8); // Добавляем объект в группу
    lv_group_add_obj(group_type_of_system, ui_Button9); // Добавляем объект в группу

    group_menu_screen = lv_group_create();                    // Создаем группу
    lv_group_add_obj(group_menu_screen, ui_hysterKKB);        // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen, ui_MainTemp);         // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen, ui_WarmTemp);         // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen, ui_SilentWaterTempL); // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen, ui_BlowTimeL);        // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen, ui_MaxTempWaterL);    // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen, ui_AntiJummedPumpL);  // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen, ui_MinTempWaterL);    // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen, ui_TargetTempWaterL); // Добавляем объект в группу

    group_menu_screen2 = lv_group_create();                        // Создаем группу
    lv_group_add_obj(group_menu_screen2, ui_OutsideSensor);        // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen2, ui_AutoRecognaizeSummer); // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen2, ui_Label6);               // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen2, ui_Label22);              // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen2, ui_Label23);              // Добавляем объект в группу
    lv_group_add_obj(group_menu_screen2, ui_Label24);              // Добавляем объект в группу

    psramInit();
    return true;
};
void DisplayUI::tick()
{
    lv_timer_handler(); /* let the GUI do its work */
    if (lv_scr_act() == ui_MainWindow)
    {
        current_screen = 0;
    }
    else if (lv_scr_act() == ui_MenuScr)
    {
        current_screen = 1;
    }
    else if (lv_scr_act() == ui_DaTimeScreen)
    {
        current_screen = 2;
    }
    else if (lv_scr_act() == ui_AlarmsScreen)
    {
        current_screen = 3;
    }
    else if (lv_scr_act() == ui_Setting)
    {
        current_screen = 4;
    }
    else if (lv_scr_act() == ui_ValueSetScreen)
    {
        current_screen = 5;
    }
    else if (lv_scr_act() == ui_TypeOfSystem)
    {
        current_screen = 6;
    }
    else if (lv_scr_act() == ui_MenuScreen)
    {
        current_screen = 7;
    }
    uint8_t btn = askButtons(); // Получаем номер нажатой кнопки
                                // buttonProcess(askButtons());
    if (btn != BTN_NONE)
    {
        (this->*handlers[current_screen])(btn);
    }
    if (current_screen == 0 && current_type_of_system == 0)
    {

        ui_Label3->flags &= ~LV_OBJ_FLAG_HIDDEN; // Показываем объект
        ui_Label4->flags &= ~LV_OBJ_FLAG_HIDDEN; // Показываем объект
        ui_Label5->flags &= ~LV_OBJ_FLAG_HIDDEN; // Показываем объект
    }
    else if (current_screen == 0 && current_type_of_system == 1)
    {
        ui_Label3->flags |= LV_OBJ_FLAG_HIDDEN; // Скрываем объект
        ui_Label4->flags |= LV_OBJ_FLAG_HIDDEN; // Скрываем объект
        ui_Label5->flags |= LV_OBJ_FLAG_HIDDEN; // Скрываем объект
    }
    // Serial.println(esp_get_free_heap_size());
    
    float temp1 = storage->get("temp_sens_1");
    char buf[8];

    // Обновляем label1
    snprintf(buf, sizeof(buf), "%.1f", temp1);
    lv_label_set_text(ui_MainTempLable, buf);
    delay(5);
};

void DisplayUI::my_disp_flush_impl(lv_display_t *disp, const lv_area_t *area, uint8_t *pixelmap)
{
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    if (LV_COLOR_16_SWAP)
    {
        size_t len = lv_area_get_size(area);
        lv_draw_sw_rgb565_swap(pixelmap, len);
    }

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors((uint16_t *)pixelmap, w * h, true);
    tft.endWrite();

    lv_disp_flush_ready(disp);
}

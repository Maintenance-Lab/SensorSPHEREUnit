#include "ui.h"
#include "M5Core2.h"
#include "core2client.h"
#include "lvgl.h"
#include "sensorManager.h"
#include "utils/periodicExecutor.h"


LV_IMG_DECLARE(SensorSPHERELogoCore2);
LV_IMG_DECLARE(Windows);

namespace Core2Client {
#define LV_HOR_RES_MAX 320
#define LV_VER_RES_MAX 240
#define WIDTH LV_HOR_RES_MAX
#define HEIGHT LV_VER_RES_MAX
#define HEADER_HEIGHT 30

// LVGL
static lv_disp_draw_buf_t draw_buf;
static lv_disp_drv_t disp_drv;
static lv_indev_drv_t indev_drv;
static M5Display* display;
std::string consoleContent;

// KEYBOARD
// static lv_obj_t* keyboard;
// makeKeyboard();
// mboxPassword = lv_textarea_create(grid_screen);
// lv_obj_set_size(mboxPassword, 240 / 2, 40);
// lv_textarea_set_placeholder_text(mboxPassword, "Password?");
// lv_obj_add_event_cb(mboxPassword, text_input_event_cb, LV_EVENT_ALL, keyboard);
// static void makeKeyboard() {
//    keyboard = lv_keyboard_create(lv_scr_act());
//    lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
//}
//
// static void text_input_event_cb(lv_event_t* e) {
//    lv_event_code_t code = lv_event_get_code(e);
//    lv_obj_t* ta = lv_event_get_target(e);
//
//    if (code == LV_EVENT_FOCUSED) {
//        lv_obj_set_parent(keyboard, lv_scr_act());
//        lv_obj_move_foreground(keyboard);
//        lv_keyboard_set_textarea(keyboard, ta);
//        lv_obj_clear_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
//    }
//
//    if (code == LV_EVENT_DEFOCUSED) {
//        lv_keyboard_set_textarea(keyboard, NULL);
//        lv_obj_add_flag(keyboard, LV_OBJ_FLAG_HIDDEN);
//    }
//}

// Display flushing
void flushDisplay(lv_disp_drv_t* disp, const lv_area_t* area, lv_color_t* color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    display->startWrite();
    display->setAddrWindow(area->x1, area->y1, w, h);
    display->pushColors((uint16_t*)&color_p->full, w * h, true);
    display->endWrite();

    lv_disp_flush_ready(disp);
}

// Touchpad reading
void readTouchpad(lv_indev_drv_t* drv, lv_indev_data_t* data) {
    TouchPoint_t pos = M5.Touch.getPressPoint();
    bool touched = (pos.x == -1) ? false : true;

    if (!touched) {
        data->state = LV_INDEV_STATE_REL;
    } else {
        data->state = LV_INDEV_STATE_PR;
        data->point.x = pos.x;
        data->point.y = pos.y;
    }
}

void initializeLV() {
    lv_init();

    static lv_color_t buf1[(LV_HOR_RES_MAX * LV_VER_RES_MAX) / 12]; // Buffer for 1/10 screen size
    static lv_color_t buf2[(LV_HOR_RES_MAX * LV_VER_RES_MAX) / 12]; // Optional second buffer

    // Initialize display buffer
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, (LV_HOR_RES_MAX * LV_VER_RES_MAX) / 12);

    display = &M5.Lcd;

    // Initialize display driver
    lv_disp_drv_init(&disp_drv);
    disp_drv.flush_cb = flushDisplay;
    disp_drv.draw_buf = &draw_buf;
    disp_drv.hor_res = LV_HOR_RES_MAX;
    disp_drv.ver_res = LV_VER_RES_MAX;
    lv_disp_drv_register(&disp_drv);

    // Initialize touch driver
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = readTouchpad;
    lv_indev_drv_register(&indev_drv);
}

lv_obj_t* battery_icon;
lv_obj_t* battery_label;

// Placeholder for a function that returns battery percentage
int getBatteryPercentage() {
    float batVoltage = M5.Axp.GetBatVoltage();
    return (batVoltage < 3.2) ? 0 : (batVoltage - 3.2) * 100;
}

// Update this function to change the icon based on battery level
void updateBattery() {
    int batteryLevel = getBatteryPercentage();

    const char* icon_text;
    if (batteryLevel > 75) {
        icon_text = LV_SYMBOL_BATTERY_FULL;
    } else if (batteryLevel > 50) {
        icon_text = LV_SYMBOL_BATTERY_3;
    } else if (batteryLevel > 25) {
        icon_text = LV_SYMBOL_BATTERY_2;
    } else {
        icon_text = LV_SYMBOL_BATTERY_1;
    }
    lv_label_set_text(battery_icon, icon_text);

    char buf[10];
    snprintf(buf, sizeof(buf), "%d%%", getBatteryPercentage());
    lv_label_set_text(battery_label, buf);
}

struct Header {
    lv_obj_t* top_bar;
    lv_obj_t* top_label;
    lv_obj_t* multiplexer_label;
};

struct Screen {
    Header header;
    lv_obj_t* screen;
} screen;

std::vector<Screen> screens;

void addHeaderToScreen(lv_obj_t* parent, String title) {
    return;
    static lv_style_t style_top_bar;
    lv_style_init(&style_top_bar);
    lv_style_set_bg_color(&style_top_bar, lv_color_make(0, 120, 215));
    lv_style_set_text_color(&style_top_bar, lv_color_white());
    lv_style_set_border_width(&style_top_bar, 0);
    lv_style_set_radius(&style_top_bar, 0);

    lv_obj_t* top_bar = lv_obj_create(parent);
    lv_obj_add_style(top_bar, &style_top_bar, 0);
    lv_obj_set_size(top_bar, 320, HEADER_HEIGHT);
    lv_obj_align(top_bar, LV_ALIGN_TOP_MID, 0, 0);

    // Disable scrolling on the top_bar
    lv_obj_set_scrollbar_mode(top_bar, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scroll_snap_y(top_bar, LV_SCROLL_SNAP_NONE);
    lv_obj_clear_flag(top_bar, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t* top_label = lv_label_create(top_bar);
    lv_label_set_text(top_label, title.c_str());
    lv_obj_align(top_label, LV_ALIGN_LEFT_MID, 10, 0);

    auto folder_label = lv_label_create(top_bar);
    lv_label_set_text(folder_label, LV_SYMBOL_DIRECTORY);
    lv_obj_align(folder_label, LV_ALIGN_LEFT_MID, -5, 0);

    // Create battery icon and label
    auto battery_icon = lv_label_create(top_bar);
    lv_obj_align(battery_icon, LV_ALIGN_RIGHT_MID, -5, 0);

    auto battery_label = lv_label_create(top_bar);
    lv_obj_align_to(battery_label, battery_icon, LV_ALIGN_OUT_LEFT_MID, -5, 0);

    updateBattery();
}

// Helper function to create a button with specific style
lv_obj_t* create_button(lv_obj_t* parent, const char* text, int x_offset, int y_offset, int width, int height,
                        lv_style_t* style) {
    lv_obj_t* button = lv_btn_create(parent);
    lv_obj_add_style(button, style, 0);
    lv_obj_align(button, LV_ALIGN_TOP_LEFT, x_offset, y_offset);
    lv_obj_set_size(button, width, height);

    lv_obj_t* button_label = lv_label_create(button);
    lv_label_set_text(button_label, text);
    lv_obj_center(button_label);

    return button;
}

lv_obj_t* init_screen = NULL; // Shown on start
lv_obj_t* grid_screen = NULL;
lv_obj_t* info_screen = NULL;

static lv_style_t style_screen;
static lv_style_t style_button;
static lv_style_t style_text_white;
static String title;

void setupStyles() {
    lv_style_init(&style_screen);
    lv_style_set_bg_color(&style_screen, lv_color_make(50, 50, 50));

    lv_style_init(&style_button);
    lv_style_set_bg_color(&style_button, lv_color_white());
    lv_style_set_text_color(&style_button, lv_color_black());
    lv_style_set_border_width(&style_button, 2);
    lv_style_set_radius(&style_button, 5);

    lv_style_init(&style_text_white);
    lv_style_set_text_color(&style_text_white, lv_color_white());
}

void addBackgroundImageToScreen(lv_obj_t*& screen) {
    lv_obj_t* img = lv_img_create(screen);
    lv_obj_set_size(img, 320, 240);
    lv_img_set_src(img, &Windows);
}

void setupScreen(lv_obj_t*& screen) {
    screen = lv_obj_create(NULL);
    addBackgroundImageToScreen(screen);
    addHeaderToScreen(screen, title);
    lv_obj_add_style(screen, &style_screen, LV_PART_MAIN);
}

static void sensorManagerDiscoverAndRegisterSensors(lv_event_t* e) {
    auto sensorManager = static_cast<SensorManager*>(lv_event_get_user_data(e));
    sensorManager->discoverAndRegisterSensors();
}

Sensor* selectedSensor;
void setupInitScreen(Client* client) { setupScreen(init_screen); }
static lv_obj_t* mboxPassword;
// Modify create_grid_screen to display sensor names
void populateSensorScreen(Client* client) {
    setupScreen(grid_screen);

    for (int i = 0; i < client->getSensorManager().getConnectedSensors().size(); ++i) {
        auto& sensor = client->getSensorManager().getConnectedSensors()[i];
        auto button = create_button(grid_screen, sensor->getName().c_str(), 10, 50 + i * 60, 300, 50, &style_button);
        lv_obj_set_user_data(button, sensor.get());
        lv_obj_add_event_cb(
            button,
            [](lv_event_t* e) {
                lv_event_code_t code = lv_event_get_code(e);
                lv_obj_t* label = lv_obj_get_child(e->target, NULL); // Get the label from the button
                if (code == LV_EVENT_CLICKED) {
                    Sensor* sensor = (Sensor*)lv_obj_get_user_data(e->target);
                    // Sensor* sensor = (Sensor*)e->user_data;
                    // LOGLN(sensor->getName().c_str());
                    selectedSensor = sensor;
                    consoleContent = "";
                    lv_scr_load(info_screen);
                }
            },
            LV_EVENT_CLICKED, NULL);
    }
    lv_scr_load(grid_screen);
}

void back_btn_event_handler(lv_event_t* e) {
    lv_scr_load(grid_screen); // Ensure this handler is connected to back buttons that should lead to the init_screen
}

lv_obj_t* console_text;
void setupInfoScreen(Client* client) {
    setupScreen(info_screen);

    // Add a Back button
    lv_obj_t* back_btn = create_button(info_screen, "Back", 10, HEIGHT - 40, 100, 30, &style_button);
    lv_obj_add_event_cb(back_btn, back_btn_event_handler, LV_EVENT_CLICKED, NULL);

    // Create a scrollable console container
    lv_obj_t* console = lv_obj_create(info_screen);
    lv_obj_set_size(console, WIDTH - 20, HEIGHT - HEADER_HEIGHT - 50); // Adjust size as needed
    lv_obj_set_scrollbar_mode(console, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_scroll_snap_y(console, LV_SCROLL_SNAP_START);
    lv_obj_align(console, LV_ALIGN_TOP_MID, 0, HEADER_HEIGHT + 10);
    lv_obj_add_style(console, &style_screen, 0); // You might want to create a specific style for the console

    // Example of adding text to the console
    console_text = lv_label_create(console);
    // lv_label_set_long_mode(console_text, LV_LABEL_LONG_SCROLL); // Set to scroll if text is too long
    lv_obj_add_style(console_text, &style_text_white, 0);
    lv_obj_set_width(console_text, lv_pct(100)); // Ensure the label uses the full width of the console
    lv_label_set_text(console_text, "Sensor debug information will appear here...");
}

void updateConsoleText(const std::string& newText) {
    lv_label_set_text(console_text, newText.c_str());
    lv_obj_scroll_to_view_recursive(console_text, LV_ANIM_ON); // Scroll to the bottom
}

void clearConsole() { consoleContent = ""; }

void appendToConsole(const Sensor* sensor, const std::string& newText) {
    if (sensor != selectedSensor)
        return;

    // Append the new text
    consoleContent += "\n" + newText; // Add a newline before the new text

    // Optional: Trim console content if it's too long
    const size_t MaxConsoleLength = 1000; // Maximum characters in console
    if (consoleContent.length() > MaxConsoleLength) {
        size_t start = consoleContent.length() - MaxConsoleLength;
        consoleContent = "..." + consoleContent.substr(start);
    }

    // Update the console label
}

PeriodicExecutor batteryRefresh(30000, updateBattery);

void setupUserInterface(Client* client, const String& _title) {
    title = _title;
    initializeLV();
    setupStyles();
    setupInitScreen(client);
    setupInfoScreen(client);
    lv_scr_load(init_screen);
}

void updateUserInterface() {
    lv_timer_handler();
    updateConsoleText(consoleContent);
    batteryRefresh.update();
}
} // namespace Core2Client
#include "ui.h"
#include "M5Core2.h"
#include "client.h"
#include "lvgl.h"
#include "periodicExecutor.h"
#include "sensorManager.h"

LV_IMG_DECLARE(SensorSPHERELogoCore2);

namespace Core2Client {
#define LV_HOR_RES_MAX 320
#define LV_VER_RES_MAX 240
#define WIDTH LV_HOR_RES_MAX
#define HEIGHT LV_VER_RES_MAX
#define HEADER_HEIGHT 30
#define BORDER 10

// LVGL
static lv_disp_draw_buf_t draw_buf;
static lv_disp_drv_t disp_drv;
static lv_indev_drv_t indev_drv;
static M5Display* display;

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

    static lv_color_t buf1[(LV_HOR_RES_MAX * LV_VER_RES_MAX) / 10]; // Buffer for 1/10 screen size
    static lv_color_t buf2[(LV_HOR_RES_MAX * LV_VER_RES_MAX) / 10]; // Optional second buffer

    // Initialize display buffer
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, (LV_HOR_RES_MAX * LV_VER_RES_MAX) / 10);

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

void addHeaderToScreen(lv_obj_t* parent) {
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
    lv_label_set_text(top_label, "Maintenance Lab");
    lv_obj_align(top_label, LV_ALIGN_LEFT_MID, 10, 0);

    auto multiplexer_label = lv_label_create(top_bar);
    lv_label_set_text(multiplexer_label, LV_SYMBOL_DIRECTORY);
    lv_obj_align(multiplexer_label, LV_ALIGN_LEFT_MID, -5, 0);

    // Create battery icon and label
    battery_icon = lv_label_create(top_bar);
    lv_obj_align(battery_icon, LV_ALIGN_RIGHT_MID, -5, 0);

    battery_label = lv_label_create(top_bar);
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

// Global variable to store a reference to the main screen
lv_obj_t* main_screen = NULL; // Overview
lv_obj_t* init_screen = NULL; // Shown on start, allows the user to select single sensor or multiplexer
lv_obj_t* grid_screen = NULL; // Allows the user to specify which

// Event handler for the "Back" button
void back_btn_event_handler(lv_event_t* e) {
    if (main_screen != NULL) {
        lv_scr_load(main_screen); // Switch back to the main screen
    }
}

// Function to create a new screen with a grid of buttons
void create_grid_screen() {
    lv_obj_t* grid_screen = lv_obj_create(NULL); // Create a new screen object
    lv_scr_load(grid_screen);                    // Load the new screen

    // Style and button creation code for the grid...

    // Create a "Back" button
    static lv_style_t style_back_button;
    lv_style_init(&style_back_button);
    lv_style_set_bg_color(&style_back_button, lv_color_white());
    lv_style_set_text_color(&style_back_button, lv_color_black());
    lv_style_set_border_width(&style_back_button, 2);
    lv_style_set_radius(&style_back_button, 5);

    lv_obj_t* back_button = create_button(grid_screen, "Back", 10, 200, 100, 50, &style_back_button);
    lv_obj_add_event_cb(back_button, back_btn_event_handler, LV_EVENT_CLICKED, NULL);
}

// Event handler for the button to navigate to the grid screen
static void grid_screen_btn_event_handler(lv_event_t* e) {
    create_grid_screen(); // Call the function to create and switch to the grid screen
}

static lv_style_t style_screen;
static lv_style_t style_button;

void setupStyles() {
    lv_style_init(&style_screen);
    lv_style_set_bg_color(&style_screen, lv_color_make(50, 50, 50));

    lv_style_init(&style_button);
    lv_style_set_bg_color(&style_button, lv_color_white());
    lv_style_set_text_color(&style_button, lv_color_black());
    lv_style_set_border_width(&style_button, 2);
    lv_style_set_radius(&style_button, 5);
}

void addBackgroundImageToScreen(lv_obj_t*& screen) {
    lv_obj_t* img = lv_img_create(screen);
    lv_obj_set_size(img, 320, 240);
    lv_img_set_src(img, &SensorSPHERELogoCore2);
    //lv_img_set_offset_x(img, 40);
    //lv_img_set_offset_y(img, 30);
}

void setupScreen(lv_obj_t*& screen) {
    screen = lv_obj_create(NULL);
    addBackgroundImageToScreen(screen);
    addHeaderToScreen(screen);
    lv_obj_add_style(screen, &style_screen, LV_PART_MAIN);
}

static void sensorManagerDiscoverAndRegisterSensors(lv_event_t* e) {
    auto sensorManager = static_cast<SensorManager*>(lv_event_get_user_data(e));
    sensorManager->discoverAndRegisterSensors();
}

void setupInitScreen(Client* client) {
    setupScreen(init_screen);

    auto buttonWidth = (WIDTH / 2) - (BORDER * 1.5f);
    auto buttonHeight = HEIGHT - HEADER_HEIGHT - (BORDER * 2);
    auto singleSensorButton = create_button(init_screen, "Single\nsensor", BORDER, HEADER_HEIGHT + BORDER, buttonWidth,
                                            buttonHeight, &style_button);
    auto multiplexerButton = create_button(init_screen, "Multiplexer", WIDTH / 2 + BORDER / 2, HEADER_HEIGHT + BORDER,
                                           buttonWidth, buttonHeight, &style_button);

    lv_obj_add_event_cb(singleSensorButton, sensorManagerDiscoverAndRegisterSensors, LV_EVENT_CLICKED,
                        &client->getSensorManager());
    lv_obj_add_event_cb(multiplexerButton, sensorManagerDiscoverAndRegisterSensors, LV_EVENT_CLICKED,
                        &client->getSensorManager());
}

void setupSensorScreen() {
    // setupScreen(grid_screen);
    // lv_scr_load(grid_screen);
}

// Modify create_grid_screen to display sensor names
void populateSensorScreen(Client* client) {
    // lv_obj_clean(grid_screen);
    setupScreen(grid_screen);

    for (int i = 0; i < client->getSensorManager().getConnectedSensors().size(); ++i) {
        auto button = create_button(grid_screen, "", 10, 50 + i * 60, 300, 50, &style_button);
        lv_obj_t* label = lv_label_create(button); // Make the button the parent of the label
        lv_label_set_text(label,
                          client->getSensorManager().getConnectedSensors()[i]->getName().c_str()); // Set initial text
        lv_obj_center(label); // Center the label on the button

        lv_obj_add_event_cb(
            button,
            [](lv_event_t* e) {
                lv_event_code_t code = lv_event_get_code(e);
                lv_obj_t* label = lv_obj_get_child(e->target, NULL); // Get the label from the button
                if (code == LV_EVENT_CLICKED) {
                    lv_label_set_text(label, "Pressed!"); // Change the text of the label
                }
                ////Sensor* sensor = (Sensor*)e->user_data;
                ////std::string data = sensor.getDataSample();
            },
            LV_EVENT_CLICKED, NULL);
    }
    lv_scr_load(grid_screen);
}

void setupMainScreen() {
    setupScreen(main_screen);

    create_button(main_screen, "Placeholder", 10, 50, 100, 50, &style_button);

    lv_obj_t* nav_button = create_button(main_screen, "Go to Grid", 120, 50, 100, 50, &style_button);
    lv_obj_add_event_cb(nav_button, grid_screen_btn_event_handler, LV_EVENT_CLICKED, NULL);
}

PeriodicExecutor batteryRefresh(30000, updateBattery);

void setupUserInterface(Client* client) {
    initializeLV();
    setupStyles();
    setupMainScreen();
    setupInitScreen(client);
    setupSensorScreen();
    lv_scr_load(init_screen);
}

void updateUserInterface() {
    lv_timer_handler();
    batteryRefresh.update();
}
} // namespace Core2Client
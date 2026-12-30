// LVGL screens: the glance screen plus Wi-Fi setup. Call only from the
// task that runs lv_timer_handler().
#pragma once

void uiBegin();
void uiUpdate();
// Serial debug helpers: show page 0-3, or the idle (logo) screen.
void uiShowPage(int page);
void uiShowIdle();
void uiShowSensor(); // debug: open the first sensor's history
// debug: press the first row's button on the Board page, or a Music button
// (play_pause, next, previous), as a finger would.
void uiPressBoard();
void uiPressMusic(const char *action);

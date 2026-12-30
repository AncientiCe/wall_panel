// Background network task: Wi-Fi (credentials saved in NVS), IP-based
// location and time zone, weather, and the aice home board. All calls are safe from
// the UI task; the network work itself runs on core 0.
#pragma once
#include <Arduino.h>

// Set to 1 to bring back the calendar: its fetch, the Calendar page and the
// "Up next" card on Home. Off for now; the saved calendar URL is kept.
#define CALENDAR_ENABLED 0

#define WX_HOURS 12
#define WX_DAYS 5

struct Weather
{
  bool valid;
  float temp;
  float feels;
  float wind;
  int humidity;
  int code;
  float tmax;
  float tmin;
  int updatedMin; // local time of the data, minutes after midnight
  int rainInMin; // minutes until rain starts in the next 2h, -1 if none
  float rainNext2h; // mm over the next 2h
  int sunriseMin; // today's local sunrise, minutes after midnight, -1 unknown
  int sunsetMin;

  int hourCount;
  int8_t hour[WX_HOURS]; // local hour of day, 0-23
  float hourTemp[WX_HOURS];
  int8_t hourRain[WX_HOURS]; // precipitation probability %
  int hourCode[WX_HOURS];

  int dayCount;
  int8_t dayWeekday[WX_DAYS]; // 0 = Sunday
  float dayMax[WX_DAYS];
  float dayMin[WX_DAYS];
  int8_t dayRain[WX_DAYS];
  int dayCode[WX_DAYS];
};

enum class WifiState
{
  NoCreds,
  Connecting,
  Connected,
  Failed,
};

#define MAX_EVENTS 200

#define ZODIAC_COUNT 12
extern const char *ZODIAC_SIGNS[ZODIAC_COUNT]; // "Aries" ... "Pisces"

struct Horoscope
{
  int sign; // index into ZODIAC_SIGNS
  char text[720];
};

struct CalEvent
{
  time_t start;
  time_t end;
  bool allDay;
  uint32_t colour;
  char title[61];
};

enum class CalState
{
  NotSet, // no calendar URL saved
  Loading,
  Ok,
  Error,
};

struct NetStatus
{
  WifiState wifi;
  char ssid[33];
  char ip[16];
  CalState calendar;
  uint32_t calendarVersion;
  uint32_t horoscopeVersion;
  bool scanning;
  uint32_t scanVersion;
  uint32_t weatherVersion;
  Weather weather;
};

struct ScanEntry
{
  char ssid[33];
  int rssi;
  bool open;
};

// Saved on the device, edited from the settings web page.
struct Settings
{
  char calendarUrl[320];
  char aiceUrl[96];   // https://host:8791, empty = no aice home
  char aiceToken[72]; // the panel token from aice home's panel.token file
  uint16_t zodiacMask; // bit i = ZODIAC_SIGNS[i] is shown
  bool nightAtSunset;  // start night mode at sunset instead of nightStart
  int nightStart;     // minutes after midnight
  int nightEnd;
  int nightBrightness; // percent, 60-100, backlight while idle at night (RAM only)
};

void netBegin();
void netGetSettings(Settings &out);
// Night backlight percent (60-100). Held in RAM only; reset to 60 when day/night flips.
void netSetNightBrightness(int pct);
void netGetStatus(NetStatus &out);
int netGetScan(ScanEntry *out, int max);
void netRequestScan();
void netConnect(const char *ssid, const char *pass);
void netForget();

// ---- aice home ----
// The family board, read from aice home every few seconds, and the buttons
// the panel can press there.
#define AICE_MAX_ITEMS 12
#define AICE_MAX_UPCOMING 8
#define AICE_MAX_NOTES 4

struct AiceItem
{
  char id[48];
  char text[64];
};

struct AiceEntry
{
  long id;
  char kind[10]; // timer, alarm, reminder, calendar
  char name[48];
  char when[40];    // "In 5 minutes", "Tomorrow at 9:00"
  int32_t secsLeft; // until it is due, when the board was read
};

struct AiceNote
{
  long id;
  char kind[10];
  char text[120];
};

enum class AiceState
{
  NotSet, // no address or token saved
  Loading,
  Ok,
  Error, // aice home does not answer, or refuses the token
};

struct AiceBoard
{
  AiceState state;
  uint32_t seq;       // goes up with every board read
  uint32_t fetchedMs; // millis() when it was read
  int choreCount, shopCount, upCount, noteCount;
  AiceItem chores[AICE_MAX_ITEMS];
  AiceItem shopping[AICE_MAX_ITEMS];
  AiceEntry upcoming[AICE_MAX_UPCOMING];
  AiceNote notes[AICE_MAX_NOTES];
  bool hasMusic; // aice home has a music player
  bool playing;
  char title[80]; // empty = nothing is playing
  char artist[60];
};

void netGetBoard(AiceBoard &out);
void netAiceTicketDone(const char *id);
void netAiceCancel(long id);
void netAiceMusic(const char *action); // play_pause, next, previous
void netAiceLights(bool on);
void netRefreshWeather();
int netGetEvents(CalEvent *out, int max);
int netGetHoroscopes(Horoscope *out, int max);

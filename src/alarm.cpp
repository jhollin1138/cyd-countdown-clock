// Two alarms: repeat rules, snooze, ringing. The screen side (Snooze/Stop buttons) is in ui.cpp.
#include "app.h"

static const uint32_t RING_MAX_MS = 15UL * 60 * 1000;  // give up after 15 minutes
static int ringing = -1;
static uint32_t ringStart = 0, soundEnded = 0;
static time_t snoozeUntil[NUM_ALARMS] = {};
static long lastFired[NUM_ALARMS] = {-1, -1};  // minute (days*1440 + min) an alarm last went off

int alarmRinging() { return ringing; }
time_t alarmSnoozedUntil(int i) { return i >= 0 && i < NUM_ALARMS ? snoozeUntil[i] : 0; }

bool alarmAnyOn() {
  for (int i = 0; i < NUM_ALARMS; i++)
    if (cfg.alarms[i].on || snoozeUntil[i]) return true;
  return false;
}

const char* alarmRepeatText(int r) {
  static const char* T[4] = {"Once", "Every day", "Weekdays", "Weekends"};
  return T[constrain(r, 0, 3)];
}

String alarmTimeText(const Alarm& a, bool shortForm) {
  char b[12];
  if (cfg.h24) snprintf(b, sizeof b, "%02d:%02d", a.hour, a.minute);
  else {
    int h = a.hour % 12 ? a.hour % 12 : 12;
    if (shortForm) snprintf(b, sizeof b, "%d:%02d%c", h, a.minute, a.hour < 12 ? 'a' : 'p');
    else snprintf(b, sizeof b, "%d:%02d %s", h, a.minute, a.hour < 12 ? "AM" : "PM");
  }
  return b;
}

static bool dayMatches(int repeat, int wday) {
  switch (repeat) {
    case 2: return wday >= 1 && wday <= 5;
    case 3: return wday == 0 || wday == 6;
    default: return true;  // once, every day
  }
}

static void startRing(int i) {
  ringing = i;
  ringStart = millis();
  soundEnded = 0;
  snoozeUntil[i] = 0;
  audioStop();
  audioPlay(cfg.alarms[i].sound);
  uiAlarmRing(true);
}

// Stop ringing; a one-time alarm switches itself off once it's dismissed
static void finish(bool snooze) {
  int i = ringing;
  if (i < 0) return;
  ringing = -1;
  audioStop();
  if (snooze) {
    snoozeUntil[i] = time(nullptr) + cfg.alarms[i].snooze * 60;
  } else {
    snoozeUntil[i] = 0;
    if (cfg.alarms[i].repeat == 0 && cfg.alarms[i].on) {
      cfg.alarms[i].on = false;
      saveConfig();
    }
  }
  uiAlarmRing(false);
}

void alarmSnooze() { finish(true); }
void alarmStop() { finish(false); }

void alarmEdited(int i) {
  if (i < 0 || i >= NUM_ALARMS) return;
  snoozeUntil[i] = 0;
  lastFired[i] = -1;
  uiAlarmChanged();
}

void alarmToggle(int i) {
  if (i < 0 || i >= NUM_ALARMS) return;
  if (ringing == i) {
    alarmStop();
    return;
  }
  if (snoozeUntil[i]) {
    snoozeUntil[i] = 0;  // a tap while snoozed cancels the snooze and turns the alarm off
    if (cfg.alarms[i].on) cfg.alarms[i].on = false;
  } else {
    cfg.alarms[i].on = !cfg.alarms[i].on;
  }
  saveConfig();
  uiAlarmChanged();
}

void alarmLoop() {
  static uint32_t last = 0;
  if (millis() - last < 200) return;
  last = millis();
  if (!timeValid()) return;

  time_t now = time(nullptr);
  struct tm t;
  localtime_r(&now, &t);
  long minuteKey = (long)(now / 86400) * 1440 + t.tm_hour * 60 + t.tm_min;
  int due = -1;
  for (int i = 0; i < NUM_ALARMS; i++) {
    const Alarm& a = cfg.alarms[i];
    if (!a.on || a.hour != t.tm_hour || a.minute != t.tm_min || lastFired[i] == minuteKey) continue;
    if (!dayMatches(a.repeat, t.tm_wday)) continue;
    lastFired[i] = minuteKey;
    if (ringing >= 0 || due >= 0) snoozeUntil[i] = now;  // rings right after the current one
    else due = i;
  }

  if (ringing >= 0) {
    // Repeat the sound until stopped, with a short pause between plays
    if (audioPlaying()) soundEnded = 0;
    else if (!soundEnded) soundEnded = millis();
    else if (millis() - soundEnded > 700) {
      soundEnded = 0;
      audioPlay(cfg.alarms[ringing].sound);
    }
    if (millis() - ringStart > RING_MAX_MS) alarmStop();
    return;
  }

  if (due >= 0) {
    startRing(due);
    return;
  }
  for (int i = 0; i < NUM_ALARMS; i++)
    if (snoozeUntil[i] && now >= snoozeUntil[i]) {
      startRing(i);
      return;
    }
}

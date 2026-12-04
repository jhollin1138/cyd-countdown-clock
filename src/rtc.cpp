// Optional DS3231 real-time clock module on Expansion IO2 (CN1): SDA = IO27, SCL = IO22.
// It keeps time through power outages, so the clock is right at power-up even without internet.
// The DS3231 stores UTC; time zones and daylight saving are still handled by the ESP32.
#include "app.h"
#include <Wire.h>
#include <sys/time.h>
#include <esp_sntp.h>

#define RTC_SDA 27
#define RTC_SCL 22
#define RTC_ADDR 0x68
#define REG_TIME 0x00
#define REG_STATUS 0x0F
#define OSF 0x80  // oscillator-stopped flag: the time is not valid (battery lost)

enum RtcState { RTC_ABSENT, RTC_OK, RTC_LOST };
static RtcState state = RTC_ABSENT;
static volatile bool ntpSynced = false;
static time_t lastWrite = 0;

static uint8_t bcd2bin(uint8_t v) { return (v >> 4) * 10 + (v & 0x0F); }
static uint8_t bin2bcd(int v) { return (uint8_t)(((v / 10) << 4) | (v % 10)); }

// Days since 1970-01-01 for a civil date (Howard Hinnant's algorithm)
static long daysFromCivil(int y, unsigned m, unsigned d) {
  y -= m <= 2;
  long era = (y >= 0 ? y : y - 399) / 400;
  unsigned yoe = (unsigned)(y - era * 400);
  unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + (long)doe - 719468;
}

static bool readRegs(uint8_t reg, uint8_t* buf, int n) {
  Wire.beginTransmission(RTC_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(RTC_ADDR, n) != n) return false;
  for (int i = 0; i < n; i++) buf[i] = Wire.read();
  return true;
}

static bool writeRegs(uint8_t reg, const uint8_t* buf, int n) {
  Wire.beginTransmission(RTC_ADDR);
  Wire.write(reg);
  for (int i = 0; i < n; i++) Wire.write(buf[i]);
  return Wire.endTransmission() == 0;
}

static time_t readTime() {
  uint8_t r[7];
  if (!readRegs(REG_TIME, r, 7)) return 0;
  int sec = bcd2bin(r[0] & 0x7F), min = bcd2bin(r[1] & 0x7F), hour;
  if (r[2] & 0x40) {  // 12-hour mode
    hour = bcd2bin(r[2] & 0x1F) % 12 + ((r[2] & 0x20) ? 12 : 0);
  } else {
    hour = bcd2bin(r[2] & 0x3F);
  }
  int day = bcd2bin(r[4] & 0x3F), month = bcd2bin(r[5] & 0x1F);
  int year = 2000 + bcd2bin(r[6]) + ((r[5] & 0x80) ? 100 : 0);
  if (year < 2024 || year > 2099 || month < 1 || month > 12 || day < 1 || day > 31 || hour > 23 || min > 59 ||
      sec > 59)
    return 0;
  return (time_t)daysFromCivil(year, month, day) * 86400 + hour * 3600 + min * 60 + sec;
}

static bool writeTime(time_t t) {
  struct tm u;
  gmtime_r(&t, &u);
  int y = u.tm_year + 1900;
  uint8_t r[7] = {bin2bcd(u.tm_sec), bin2bcd(u.tm_min), bin2bcd(u.tm_hour),  // 24-hour mode
                  (uint8_t)(u.tm_wday + 1), bin2bcd(u.tm_mday),
                  (uint8_t)(bin2bcd(u.tm_mon + 1) | (y >= 2100 ? 0x80 : 0)), bin2bcd(y % 100)};
  if (!writeRegs(REG_TIME, r, 7)) return false;
  uint8_t st;
  if (readRegs(REG_STATUS, &st, 1)) {
    st &= ~OSF;  // the time is valid again
    writeRegs(REG_STATUS, &st, 1);
  }
  return true;
}

static void onNtpSync(struct timeval*) { ntpSynced = true; }

void rtcBegin() {
  Wire.begin(RTC_SDA, RTC_SCL, 100000);
  Wire.beginTransmission(RTC_ADDR);
  if (Wire.endTransmission() != 0) {
    state = RTC_ABSENT;
    Serial.println("DS3231: not installed");
    return;
  }
  uint8_t st = 0;
  readRegs(REG_STATUS, &st, 1);
  time_t t = (st & OSF) ? 0 : readTime();
  if (!t) {
    state = RTC_LOST;
    Serial.println("DS3231: time not valid (battery lost?) - waiting for internet time");
    return;
  }
  state = RTC_OK;
  struct timeval tv = {t, 0};
  settimeofday(&tv, nullptr);
  Serial.printf("DS3231: time set, UTC %ld\n", (long)t);
}

// Register for internet-time updates (call when SNTP is set up)
void rtcWatchNtp() { sntp_set_time_sync_notification_cb(onNtpSync); }

// After each internet-time sync (about hourly), copy the accurate time into the DS3231
void rtcLoop() {
  if (!ntpSynced) return;
  ntpSynced = false;
  if (state == RTC_ABSENT || !timeValid()) return;
  if (writeTime(time(nullptr))) {
    state = RTC_OK;
    lastWrite = time(nullptr);
  }
}

bool rtcPresent() { return state != RTC_ABSENT; }

String rtcStatus() {
  switch (state) {
    case RTC_ABSENT: return "not installed";
    case RTC_LOST: return "installed, waiting for internet time (battery was lost)";
    default: break;
  }
  if (!lastWrite) return "installed, time OK";
  struct tm t;
  localtime_r(&lastWrite, &t);
  char b[16];
  strftime(b, sizeof b, cfg.h24 ? "%H:%M" : "%I:%M %p", &t);
  return String("installed, synced at ") + (b[0] == '0' ? b + 1 : b);
}

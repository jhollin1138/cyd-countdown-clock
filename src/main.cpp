// Countdown Clock — ESP32-2432S028R ("Cheap Yellow Display")
#include "app.h"
#include <WiFi.h>
#include <WiFiManager.h>
#include <ESPmDNS.h>
#include <LittleFS.h>
#include <SD.h>
#include <SPI.h>

SemaphoreHandle_t dataMux;
volatile uint32_t configGen = 0;
volatile bool needRedraw = true;
volatile NetState netState = NET_CONNECTING;
fs::FS* imgFS = &LittleFS;
bool sdOK = false;
std::vector<String> images;

static SPIClass sdSPI(VSPI);  // display is on HSPI, touch is bit-banged
static WiFiManager wm;
static bool servicesStarted = false;
uint32_t wifiRetryHold = 0;
bool wifiSaved = false;  // WiFi details are stored (so being offline is temporary)

// Called once WiFi is connected (at boot, from the phone portal, or from the on-screen WiFi tool)
static void goOnline() {
  netState = NET_ONLINE;
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);
  Serial.printf("Connected to %s, IP %s\n", WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
  if (!servicesStarted) {
    servicesStarted = true;
    MDNS.begin(HOSTNAME);
    MDNS.addService("http", "tcp", 80);
    rtcWatchNtp();  // copy internet time into the DS3231 after each sync
    configTzTime(cfg.tz.c_str(), "pool.ntp.org", "time.nist.gov");
    webBegin();
    weatherBegin();
  }
  if (!uiActive() && millis() < 120000) {  // only around startup, not when WiFi returns later
    displayMessage("Connected!", "Settings: http://" HOSTNAME ".local",
                   "http://" + WiFi.localIP().toString(), "Hold the screen for the menu");
    displayHold(6000);
  }
}

void setup() {
  Serial.begin(115200);
  dataMux = xSemaphoreCreateMutex();
  netMux = xSemaphoreCreateMutex();

  if (!LittleFS.begin(true)) Serial.println("LittleFS mount failed");
  diagBegin();
  loadConfig();
  rtcBegin();  // DS3231, if installed: correct time right away, even without internet
  hwBegin();
  displayBegin();

  sdSPI.begin(18, 19, 23, 5);
  sdOK = SD.begin(5, sdSPI, 20000000);
  imgFS = sdOK ? (fs::FS*)&SD : (fs::FS*)&LittleFS;
  scanImages();
  Serial.printf("Images on %s: %u\n", sdOK ? "SD" : "flash", (unsigned)images.size());
  imgFS->mkdir(soundDir());
  audioBegin();

  if (!cfg.calSet) runCalibration();  // first boot: line up the touch screen

  displayMessage(FW_NAME, "Connecting to WiFi...", "", "by " FW_AUTHOR);
  WiFi.setHostname(HOSTNAME);
  WiFi.mode(WIFI_STA);
  wm.setConfigPortalBlocking(false);  // keep the touch screen usable while the phone portal runs
  wm.setConfigPortalTimeout(0);
  wm.setConnectTimeout(20);
  wifiSaved = wm.getWiFiIsSaved();
  if (wm.autoConnect(AP_NAME)) {
    goOnline();
  } else {
    netState = NET_PORTAL;
    needRedraw = true;
  }
}

void loop() {
  if (netState == NET_PORTAL) {
    wm.process();
    // Saved network unreachable (e.g. router still rebooting after an outage): keep retrying
    static uint32_t lastRetry = 0;
    if (wifiSaved && WiFi.status() != WL_CONNECTED && millis() - lastRetry > 30000 &&
        (int32_t)(millis() - wifiRetryHold) >= 0) {
      lastRetry = millis();
      WiFi.begin();
    }
    if (WiFi.status() == WL_CONNECTED) {
      if (wm.getConfigPortalActive()) wm.stopConfigPortal();
      goOnline();
    }
  } else if (netState == NET_ONLINE) {
    webLoop();
  }
  hwLoop();
  displayLoop();
  diagLoop();
  rtcLoop();
  delay(2);
}

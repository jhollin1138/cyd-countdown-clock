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
static uint32_t hostAt = 0;  // when to announce a changed clock name (0 = nothing to do)
static WiFiManagerParameter* hostParam = nullptr;  // clock name field on the phone setup page
uint32_t wifiRetryHold = 0;
bool wifiSaved = false;  // WiFi details are stored (so being offline is temporary)

static void startMdns() {
  if (!MDNS.begin(cfg.host.c_str())) Serial.println("mDNS failed to start");
  MDNS.addService("http", "tcp", 80);
}

// The clock was renamed. Wait a moment first, so the settings page gets its reply at the old address.
void hostChanged() {
  if (hostParam) hostParam->setValue(cfg.host.c_str(), HOST_MAX);
  hostAt = millis() + 2000;
  if (!hostAt) hostAt = 1;
}

static void hostLoop() {
  if (!hostAt || (int32_t)(millis() - hostAt) < 0) return;
  hostAt = 0;
  WiFi.setHostname(cfg.host.c_str());  // name shown by the router, from the next WiFi connection
  if (servicesStarted) {
    MDNS.end();
    startMdns();
  }
}

// Called once WiFi is connected (at boot, from the phone portal, or from the on-screen WiFi tool)
static void goOnline() {
  netState = NET_ONLINE;
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);
  Serial.printf("Connected to %s, IP %s\n", WiFi.SSID().c_str(), WiFi.localIP().toString().c_str());
  if (!servicesStarted) {
    servicesStarted = true;
    startMdns();
    rtcWatchNtp();  // copy internet time into the DS3231 after each sync
    configTzTime(cfg.tz.c_str(), "pool.ntp.org", "time.nist.gov");
    webBegin();
    weatherBegin();
  }
  if (!uiActive() && millis() < 120000) {  // only around startup, not when WiFi returns later
    displayMessage("Connected!", webAddr(),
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
  WiFi.setHostname(cfg.host.c_str());
  WiFi.mode(WIFI_STA);
  wm.setConfigPortalBlocking(false);  // keep the touch screen usable while the phone portal runs
  wm.setConfigPortalTimeout(0);
  wm.setConnectTimeout(20);
  hostParam = new WiFiManagerParameter("clockname", "Clock name (its address: name.local). Give each clock its own.",
                                       cfg.host.c_str(), HOST_MAX);
  wm.addParameter(hostParam);
  wm.setSaveParamsCallback([]() {
    String h = cleanHost(hostParam->getValue());
    if (h == cfg.host) return;
    cfg.host = h;
    saveConfig();
    hostChanged();
  });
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
  hostLoop();
  delay(2);
}

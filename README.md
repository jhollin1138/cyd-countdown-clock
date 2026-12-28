# Countdown Clock

A countdown clock for vacations, birthdays, concerts, or anything else worth counting down to, built on the ESP32-2432S028R ("Cheap Yellow Display", 2.8" 320×240 touch screen). It shows days, hours, minutes and seconds over your own photo, with live weather and local time at the event's location.

Created by **jhollin1138**.

![Countdown Clock](docs/images/Event_Screen.png)

## Features

- **Up to 6 events**, kept in date order: shows the next one, or rotates between them. Swipe to switch.
- **Location weather** from [Open-Meteo](https://open-meteo.com) (free, no API key): current conditions, a detail screen with feels-like, humidity, wind, UV, sunrise/sunset, and a 5-day forecast with chance of rain
- **Local time at the location** (DST-aware)
- **Home weather**: Menu → Weather shows your own forecast in the same detail screen. Swipe left or right to step through each event's location.
- **Two alarms** on the desk clock, each with its own time, repeat (once, every day, weekdays or weekends), sound and snooze (5–10 minutes). Tap an alarm's bell to turn it on or off; hold it to set the alarm.
- **Desk clock mode**: tap the time in the top-right corner for a large clock with your home weather, a 4-day forecast with chance of rain, and a countdown line for your next event. It stays on until you tap the back arrow or the clock face, even after a restart. It also appears automatically when there are no upcoming events (you can turn that off).
- **Photo backgrounds** per event. Photos are cropped to 320×240 in your browser before upload. Each event has two **shading settings**: one behind the countdown (None, Light, Medium, Dark), and one for the top and bottom bands that hold the title, time and weather (the same, plus solid Black).
- **Milestone sounds and LED show** at 100, 60, 30, 14, 7, 3, 2, 1 and 0 days, plus a celebration when the countdown hits zero
- **Custom sounds**: MP3 or WAV clips, RTTTL ringtones, or three built-in tunes, with **volume control**. Each event can have its own celebration sound.
- **Auto-brightness** from the onboard light sensor, and **quiet hours** that dim the screen and silence sounds overnight
- **Touch interface**: menu, event editor with on-screen keyboard and date picker, WiFi setup, settings
- **Settings web page** at `http://countdown.local`. Each clock can have its own name, so you can run several.
- **Wireless firmware updates**, **settings backup/restore**, and **screenshots** of the clock's screen, all from the web page

## Screens

| Countdown | Location weather | Desk clock | Settings |
|:---:|:---:|:---:|:---:|
| ![Countdown](docs/images/Event_Screen.png) | ![Location weather](docs/images/Event_Location_Current_Weather.png) | ![Desk clock](docs/images/Desk_Clock_Screen.png) | ![Settings](docs/images/Main_Settings_Screen.png) |

**Setup on the clock: no computer needed**

| Add an event | WiFi setup | Touch calibration | Calibration test |
|:---:|:---:|:---:|:---:|
| ![Add an event](docs/images/Event_Add_Screen.png) | ![WiFi setup](docs/images/WiFI_Screen.png) | ![Touch calibration](docs/images/Calibration_Screen.png) | ![Calibration test](docs/images/Calibriation_Test.png) |

## Hardware

<table>
<tr><th align="left" width="220">Part</th><th align="left" width="618">Notes</th></tr>
<tr><td>ESP32-2432S028R</td><td><strong>Touchscreen version required</strong> (the &quot;R&quot; at the end means resistive touch). See the note below. Start with the <code>cyd</code> build. It works on the common single micro-USB version and on many two-USB (micro-USB + USB-C) boards. Use <code>cyd2usb</code> only if the picture is blank, garbled or has the wrong colors.</td></tr>
<tr><td>8 Ω speaker, 0.5–1 W</td><td>Plugs into the 2-pin 1.25 mm <strong>SPEAK</strong> connector</td></tr>
<tr><td>microSD card (optional)</td><td>FAT32. Holds photos and sounds if you want more than internal flash allows.</td></tr>
<tr><td>5 V supply</td><td>USB, or 5 V into <strong>VIN/GND</strong> on the 4-pin 1.25 mm power connector (for example a USB-C converter, breakout, or a PD trigger board <strong>set to 5 V</strong>)</td></tr>
<tr><td>DS3231 clock module (optional)</td><td>Keeps the time through power cuts and WiFi outages. See <a href="#clock-module-ds3231-optional">Clock module</a>.</td></tr>
</table>

> **A touchscreen is required.** Non-touch versions of this board look nearly identical in listings, but they won't work. The first start stops at touch calibration, and the menu, weather forecast, desk clock mode, and the alarm Snooze and Stop buttons are all operated by touch.

**Case design notes**
- The **light sensor** is on the front beside the screen. Leave a 3–4 mm hole or light pipe over it.
- **Block the backlight bleed next to the light sensor.** The display leaks a lot of light right beside the sensor, so it always reads "bright" and auto-brightness never dims. Cover the bleed area with a small piece of black electrical tape, and/or add a printed shield around the sensor. To check: on the settings page, the live sensor reading should rise clearly when you cover the sensor with something opaque or turn off the room lights. A fingertip isn't a good test, because red light passes through skin.
- The **RGB LED** is on the back. Add a window or light pipe if you want the milestone light show visible.
- Leave openings for the speaker and, if used, the SD card slot.
- With wireless updates, the USB ports can be hidden inside the case.

### 3D-printed enclosure

A matching enclosure is on MakerWorld: **[CYD Countdown Clock](https://makerworld.com/en/models/3671305-cyd-countdown-clock-esp32-touchscreen-with-weather#profileId-4214932)**. It's compact (about 105 × 50 × 62 mm), tilts the screen to 55°, prints without supports, and has a tool-free USB-C breakout mount, a speaker grille with bracket, a light shield for the sensor, and a pocket for a Nintendo DS-style stylus.

- Hardware: 4 × M3×16 mm socket head cap screws (case), 2 × M3×6 mm button head screws (speaker bracket)
- Two-color print, with profiles for the A1 mini (two plates) and larger printers (one plate, print by object)
- Power: a USB-C converter board wired to the CYD's VIN and GND. Check for +5 V on the VIN wire before connecting the board.

### Clock module (DS3231, optional)

Without a clock module, the clock needs the internet to learn the time after every power-up. With a DS3231, it shows the right time immediately and keeps counting down when WiFi is down.

The small "Raspberry Pi" style DS3231 module (5 pins: +, D, C, NC, −) connects to the CYD's **CN1** expansion connector (4-pin 1.25 mm, labeled 3.3V, IO27, IO22, GND):

| Module | CYD CN1 |
|---|---|
| **+** | 3.3V |
| **D** (SDA) | IO27 |
| **C** (SCL) | IO22 |
| NC | not connected |
| **−** | GND |

- Power it from **3.3 V**, not 5 V.
- **Mounting:** stick the module inside the case with double-sided foam tape, placed so it spans the seam between the module and the 5-pin Dupont connector. This holds the connector firmly on the pins and insulates the back of the board so it can't short against anything inside the case.
- These modules use a CR1220 or rechargeable ML1220 coin cell. The larger ZS-042 board (with a CR2032 holder) has a charging circuit meant for a rechargeable LIR2032. With a regular CR2032, remove its charging diode or resistor.
- No setting is needed: the clock finds the module at startup. Menu → Info shows "+ DS3231", and the settings page shows its status under System.
- The module is set from internet time each time the clock syncs, so it never needs adjusting. If its battery was ever removed, the clock ignores it until the next sync.
- If the saved WiFi network is unreachable at startup, the clock keeps running on the module's time and keeps trying to reconnect in the background, instead of stopping at the WiFi setup screen.

## Installing

### Option A: build it yourself
1. Install [VS Code](https://code.visualstudio.com) and the **PlatformIO IDE** extension.
2. Open this folder (File → Open Folder) and wait for PlatformIO to finish setting up.
3. Plug in the board and click **→ Upload** in the blue status bar. The default `cyd` environment works on most boards, including many two-USB ones. Pick `cyd2usb` only if the picture is blank, garbled or has the wrong colors. If the upload won't connect, hold **BOOT** as it starts.

### Option B: use a release file
From the latest [release](../../releases/latest), download the `cyd` `-full.bin` file, for example `countdown-clock-cyd-v1.7.1-full.bin`. Use the `cyd2usb` file only if the picture is blank, garbled or has the wrong colors. Flash it at address **0x0** with the [Espressif web flasher](https://espressif.github.io/esptool-js/) in Chrome or Edge.

### First start
1. **Touch calibration**: tap the three crosses (a stylus or fingernail works best), then tap around to check the dots land under your finger.
2. **WiFi**: tap **Set up on this screen**, or join the **Countdown-Setup** WiFi from a phone or laptop and browse to `http://192.168.4.1`. Only 2.4 GHz networks work. If you have more than one clock, give each its own **Clock name** on the phone setup page (see [More than one clock](#more-than-one-clock)).
3. Open `http://countdown.local` (or the IP shown on screen) and add an event. To use desk clock mode, also set your **home location** there or under Menu → Settings → Home location.

### More than one clock
Every clock starts out as `countdown`, so give each one its own name, for example `kitchen`. Its settings page is then at `http://kitchen.local`. You can set the name in three places:
- on the phone setup page, along with the WiFi details
- on the clock: Menu → Settings → **Clock name**
- on the settings page, under **Clock**

Names use letters, numbers and dashes, up to 20 characters. The new address works within a few seconds. Your router may show the old name until the clock restarts. Set up new clocks one at a time, because they all use the same **Countdown-Setup** WiFi. Restoring a backup never changes a clock's name, so you can copy one clock's settings to another.

### Updating
Build in VS Code with **✓ Build**. Besides the usual `.pio/build/cyd/firmware.bin`, the build saves a copy with the version in its name to the project's `firmware` folder, for example `firmware/countdown-clock-cyd-v1.7.1.bin`. On the settings page, go to **Firmware update** and choose that file (or the matching file from a release, for example `countdown-clock-cyd-v1.7.1.bin`; the `-full.bin` files are only for USB installs). Settings, photos and sounds are kept.

> **Upgrading from 1.0/1.1:** version 1.2 changes the flash layout, so the first install of 1.2 must be over USB, and it erases events, settings and photos stored in internal flash (WiFi is kept). Before flashing, save `http://countdown.local/api/config` as a file. Afterwards, re-upload your photos, then use **Restore from a backup file**.

## Using the clock

<table>
<tr><th align="left" width="220">Gesture</th><th align="left" width="618">Action</th></tr>
<tr><td>Swipe left / right</td><td>Next / previous event</td></tr>
<tr><td>Tap the middle</td><td>Next event</td></tr>
<tr><td>Tap the weather bar</td><td>Weather detail and 5-day forecast for that event's location. Swipe to see your other locations.</td></tr>
<tr><td>Tap the time (top right)</td><td>Desk clock mode: large clock with home weather and your next event. It stays on, even after a restart, until you tap the back arrow or the clock face.</td></tr>
<tr><td>Hold 1 s</td><td>Menu: brightness, volume, mute, Events, Weather (your home weather first), Desk clock, WiFi, Settings, Info</td></tr>
<tr><td>Hold 8 s</td><td>Re-run touch calibration</td></tr>
<tr><td>Tap a celebration</td><td>Dismiss it and stop the sound</td></tr>
</table>

**On the desk clock**

<table>
<tr><th align="left" width="220">Gesture</th><th align="left" width="618">Action</th></tr>
<tr><td>Tap an alarm bell (left of the time)</td><td>Turn that alarm on or off. Orange = on, gray = off, yellow = snoozed (showing when it rings again).</td></tr>
<tr><td>Hold an alarm bell</td><td>Set the alarm: time, repeat, sound, snooze length. On the minute arrows, hold to move 10 minutes at a time.</td></tr>
<tr><td>Tap the weather</td><td>Full home forecast</td></tr>
<tr><td>Tap or hold the time</td><td>Back to the countdown. The 1-second hold doesn't open the menu here; go back to the countdown first.</td></tr>
</table>

## Alarms

| Set an alarm | Alarm ringing | Snoozed |
|:---:|:---:|:---:|
| ![Set an alarm](docs/images/Alarm_Edit_Screen.png) | ![Alarm ringing](docs/images/Alarm_Ringing_Screen.png) | ![Snoozed](docs/images/Alarm_Snoozed_Screen.png) |

Two alarms live on the desk clock and on the settings page (**Alarms** section). When one goes off:
- The clock switches to the desk clock and lights the screen, even during quiet hours.
- The sound repeats until you tap **Snooze** or **Stop**. Nothing else on the screen responds while it rings.
- It plays at your normal volume, but never below 40%, and even when sound is muted.
- If nobody answers, it stops by itself after 15 minutes.
- A **once** alarm turns itself off after you stop it.
- A small bell in the countdown screen's top bar shows that an alarm is set.

With a [DS3231 clock module](#clock-module-ds3231-optional), alarms keep working when the internet is down.

**Power outages:** the clock needs power to sound an alarm. An alarm that comes due while the power is out is skipped, not played when power returns, and a snoozed alarm is cancelled. Alarm settings are always kept, and alarms work normally from their next scheduled time. A "once" alarm that was missed stays on and goes off the next day.

The same settings on the web page:

<img src="docs/images/Alarm_Settings_Page.png" alt="Alarms on the settings page" width="420">

## Sounds

- **Built-in**: Chime, Fanfare, Island bells.
- **RTTTL ringtones**: paste a line like `Tune:d=4,o=5,b=120:c,e,g,2c6` into **Add ringtone** on the settings page. [RTTTL Hub](https://rtttl-hub.io/collections/esphome) has a large collection ready to copy.
- **MP3 / WAV**: upload short clips (under 30 s works best; playback stops after 90 s). The speaker output is 8-bit, so mono 22 kHz MP3s at 64 kbps sound the same as larger files and save space.
- **Celebration sound per event**: choose one in the event's settings, on the clock or the web page. Events left on **Default** use the default celebration sound from the Sound section. The milestone sound is the same for every event.
- Volume is on the settings page and in the on-screen menu. If even low settings are too loud for your speaker, a resistor in series with one speaker wire helps: 22 Ω for a little quieter, up to 68 Ω for a lot. It makes alarms quieter too, so test them afterwards.

## Storage

| | Internal flash | microSD |
|---|---|---|
| Space | about 500 KB shared by photos and sounds | as big as the card |
| Folder | — | `/countdown/` for photos, `/countdown/sounds/` for sounds |

A 320×240 photo is about 25–35 KB. You can copy baseline (not progressive) JPEGs and MP3/WAV/`.rtttl` files straight onto the SD card from a computer.

## Weather

**Place search:** type the town name, optionally followed by a state, region or country: `Las Vegas`, `Mount Clemens, MI`, `Springfield, Missouri, USA`. The search looks up the town name and uses the rest to put the best match first. US state abbreviations work.

Weather for every event location and your home location is fetched in a single request a few seconds after the clock connects, then refreshed every 15 minutes (the rate at which Open-Meteo updates current conditions). If a request fails, it retries after 2 minutes.

## Screenshots

To capture the clock's screen, go to the screen you want on the clock, then click **Take screenshot** on the settings page and **Download PNG**. The picture is read straight from the display, so it's pixel-exact with no glare. It works on the standard single-USB CYD. Some two-USB boards can't read back from their display.

## Troubleshooting

- **Colors look negative**: tick *Invert colors* on the settings page.
- **Picture blank or garbled on a two-USB board**: try the `cyd2usb` build (most two-USB boards work with `cyd`). If red and blue are swapped, add `-DTFT_RGB_ORDER=TFT_BGR` to its build flags.
- **Taps land in the wrong spot**: hold anywhere for 8 seconds, or Menu → Settings → Calibrate touch.
- **Auto-brightness stuck at full or the sensor always reads 0**: the backlight is probably bleeding into the sensor. See the case design notes above.
- **Auto-brightness backwards or not changing enough**: use the two *Use as…* buttons on the settings page in a bright and a dark room, then save.
- **`countdown.local` doesn't open** (some Android phones): use the IP address from Menu → Info. If you renamed the clock, use its own name instead.
- **Change WiFi**: Menu → WiFi on the clock, or *Reset WiFi* on the settings page.

## Code layout

| File | Purpose |
|---|---|
| `src/main.cpp` | Startup, WiFi, mDNS, NTP |
| `src/display.cpp` | Main countdown screen, event selection, milestones |
| `src/ui.cpp` | Touch screens: menu, weather, desk clock and alarms, keyboard, WiFi, events, settings, calibration |
| `src/audio.cpp` | Sound playback through the built-in DAC (GPIO26 only; GPIO25 is the touch clock): RTTTL and WAV players, MP3 via minimp3 |
| `lib/minimp3` | Public-domain MP3 decoder |
| `src/weather.cpp` | Open-Meteo weather and place search |
| `src/web.cpp`, `src/webpage.h` | Settings web server and page |
| `src/hw.cpp` | Backlight, light sensor, touch and gestures, RGB LED |
| `src/config.cpp` | Settings storage and photo library |
| `src/rtc.cpp` | Optional DS3231 clock module |
| `src/alarm.cpp` | The two alarms: repeat rules, snooze, ringing |
| `partitions.csv` | Flash layout with two app slots for wireless updates |
| `scripts/versioned_bin.py` | Build step that saves `firmware/countdown-clock-<board>-v<version>.bin` |

## Credits

Built with [TFT_eSPI](https://github.com/Bodmer/TFT_eSPI), [TJpg_Decoder](https://github.com/Bodmer/TJpg_Decoder), [WiFiManager](https://github.com/tzapu/WiFiManager), [ArduinoJson](https://arduinojson.org) and [minimp3](https://github.com/lieff/minimp3), with weather and geocoding from [Open-Meteo](https://open-meteo.com). See `THIRD_PARTY_NOTICES.md` for their licenses.

## License

Copyright 2026 jhollin1138. Licensed under the [PolyForm Noncommercial License 1.0.0](LICENSE.md).

You're welcome to build, use, modify and share this project for **personal, hobby, educational and other noncommercial purposes**. **Commercial use is not permitted**, including selling the firmware, selling assembled clocks, or bundling it with products for sale. For commercial licensing, contact jhollin1138.

The 3D-printable enclosure is published separately on MakerWorld under its own license.

# Changelog

## 1.7.1
- **Less static at low volume,** most noticeable with MP3 and WAV clips. The speaker output has only 256 steps, and low volumes use just a few of them. The clock now sends sound at twice the rate and moves the leftover noise to frequencies too high to hear.
- Settings page: a note next to the test buttons explains which celebration sound the test plays.

## 1.7.0
- **Separate shading for the top and bottom bands.** The bands behind the event title, time and weather now have their own setting per event (None, Light, Medium, Dark or solid Black), independent of the shading behind the countdown. Set it in the event editor on the clock ("Bands") or on the settings page. Existing events look the same until you change it.
- **Celebration sound per event.** Each event can have its own, or use the default. Set it in the event editor on the clock ("Sound") or on the settings page. The milestone sound is still shared by all events.
- **Configurable clock name**, so you can run more than one clock on the same network (#2). Set it on the phone WiFi setup page, on the clock (Menu → Settings → Clock name) or on the settings page. A clock named `kitchen` is at `http://kitchen.local`. The default is still `countdown`.
- README: a touchscreen board is required; what happens to alarms in a power outage; mounting the DS3231; press-and-hold in desk clock mode.

## 1.6.0
- **Two alarms** on the desk clock: tap an alarm's bell (left of the time) to turn it on or off, hold it to set the time, repeat (once, every day, weekdays, weekends), sound and snooze length (5–10 minutes). Also on the settings page.
  - When an alarm goes off, the clock switches to the desk clock with large **Snooze** and **Stop** buttons, and lights the screen even during quiet hours.
  - The sound repeats until stopped, plays even when muted (at no less than 40% volume), and gives up after 15 minutes.
  - A bell in the countdown screen's top bar shows that an alarm is set.
  - Saving the settings page keeps alarms changed on the clock since the page was opened (unless you changed alarms on the page), and a page from an older version can't reset them.
- **Home weather:** Menu → Weather now opens your home forecast. Swipe left or right to step through each event's location. Tapping the weather on the desk clock opens the full home forecast; tapping the weather bar on the countdown still opens that event's weather.
- Settings page: the calendar and clock icons in date and time fields are now visible on the dark background.
- README: start with the `cyd` build on two-USB boards (most work with it); CN1 pins listed in the order printed on the board.

## 1.5.1
- **Fixed:** Menu → WiFi found no networks when the saved network was out of range. The background reconnect attempts added in 1.5.0 kept the radio busy; they now pause while the WiFi screens are in use, and the scan is retried if it fails.
- README: CN1 pins listed in the order printed on the board.

## 1.5.0
- **DS3231 clock module support** (optional): wire one to the CN1 connector (IO27 = SDA, IO22 = SCL) and the clock has the right time at power-up, even without internet. It's set from internet time automatically. See the README.
- If the saved WiFi network can't be reached, a clock with the right time (from the DS3231) keeps running and retries WiFi every 30 seconds in the background instead of showing the setup screen. Desk clock mode also opens offline.
- **Place search fixes:**
  - names with spaces ("Las Vegas", "Mount Clemens") now work on the clock; the search uses a secure connection first
  - you can add a state, region or country after a comma ("Mount Clemens, MI, USA"); it ranks the results instead of causing "No matches"
  - US state abbreviations are understood; same behavior on the settings page
- Menu → Info and the settings page show whether a clock module is installed.

## 1.4.2
- **Fixed random restarts:** reading weather over plain HTTP could busy-wait while data trickled in, starving the system's idle task until the watchdog restarted the clock. The response is now read with short pauses, then parsed.

## 1.4.1
- **Weather fix:** requests now use plain HTTP first (no TLS, which needed ~40 KB of free memory), falling back to HTTPS. Weather had stopped loading on some clocks since 1.3 because memory ran short.
- The audio engine's 28 KB of working memory is now claimed only while a sound plays.
- Weather status (last update, or the last error) and memory details on the Info screen and the settings page.
- **Restart log:** the reason for each restart (power on, update, crash, freeze, power dip) and, after a crash, where it happened, on the settings page (System → Restart log).

## 1.4.0
- **Screenshot** button on the settings page: captures the clock's screen as a PNG.
- **Desk clock mode** (renamed from "home clock"):
  - stays on across restarts until you leave it
  - appears automatically when there are no upcoming events (Settings → "Desk if no events", or the checkbox on the settings page)
  - shows a countdown line for your next event
- README: light-sensor backlight bleed fix, 3D-printed enclosure section, screenshots.

## 1.3.0
- Renamed to **Countdown Clock**: "trips" are now **events**, for any kind of countdown.
- Events are kept in **date order** (soonest first) on the clock and the web page.
- **Faster weather**: all locations are fetched in one request (with a per-location fallback), refreshed every 15 minutes instead of 30.
- **Back arrow** returns to the screen you came from (Menu, Settings) instead of always to the countdown.
- Creator credit (jhollin1138) on the Info screen, startup screen and settings page.
- Builds also save `firmware/countdown-clock-<board>-v<version>.bin` for wireless updates; the settings page shows the installed version.
- Home clock: wider 4-day forecast with chance of rain.
- Speaker: the DAC is only powered while a sound plays, which removes idle static.
- Audio engine rewritten without GPL code: own RTTTL and WAV players, MP3 decoding with public-domain minimp3 (skips ID3 tags and album art). Ringtone pitch is now exact.
- Licensed under the PolyForm Noncommercial License 1.0.0.

## 1.2.0
- **Sound**: volume control (web page and on-screen menu), MP3/WAV clips and RTTTL ringtones, separate milestone and celebration sounds, three built-in tunes. Audio now uses the ESP32's DAC, which removes the harsh square-wave buzz.
- **Shading presets per trip**: None / Light / Medium / Dark behind the text. Light (the new default) is about half as dark as before.
- **Wireless firmware updates** from the settings page (new partition layout with two app slots).
- **Backup & restore** of trips and settings.
- Removed the photo slideshow. Each trip has one background.
- Touch: tapping a celebration screen also stops its sound.

## 1.1.0
- Touch screens: menu, weather detail with 5-day forecast, home clock with home weather, trip editor with on-screen keyboard and date picker, WiFi setup, settings, touch calibration.

## 1.0.0
- First release: countdown, destination weather, photo backgrounds, auto-brightness, quiet hours, milestones.

# Pocket Playground — Wemos D1 Mini

A colorful, mobile-first offline captive portal for the ESP8266. The board creates its own Wi-Fi network and serves every asset from flash: no router, internet, CDN, filesystem upload, or extra wiring needed.

Includes mood-based accent colors, random fortunes, a spark-tapping game, a changing mascot, and a slider that controls the D1 Mini's built-in blue LED. This is a clearly labeled local playground, with no credential collection or impersonated login screen.

## Upload

1. Install Arduino IDE and add `https://arduino.esp8266.com/stable/package_esp8266com_index.json` to Additional Boards Manager URLs in Preferences.
2. Install **esp8266 by ESP8266 Community** in Boards Manager (3.x recommended).
3. Open [FakePortal.ino](./FakePortal.ino), select **LOLIN(WEMOS) D1 R2 & mini**, and select the board's USB port.
4. Upload. All three libraries used by the sketch ship with the ESP8266 core.
5. Join **Pocket Playground** on your phone. Tap the system's sign-in notification if it appears. If no window appears, open **http://192.168.4.1** manually, using HTTP.

The sketch permits four simultaneous Wi-Fi clients. It has no upstream internet connection; if your phone asks, choose to stay connected without internet. Serial output runs at 115200 baud.

## Customize

Edit `AP_NAME` and `AP_PASSWORD` near the top of the sketch. The default network is open; a password must contain 8–63 characters. The HTML, CSS, and JavaScript are in the `PAGE` flash string. Changes are uploaded with the sketch.

LED brightness is shared by all connected devices; the most recently processed request controls the board. Mood, fortunes, and game state live only in each page and reset when it reloads. No visitor data is stored.

## Captive portal behavior

Wildcard DNS resolves names to `192.168.4.1`, and HTTP connectivity probes receive the welcome page. Automatic captive windows depend on the phone, OS, VPN, private DNS, and connectivity settings, so they cannot be guaranteed. HTTPS sites cannot be redirected cleanly because the ESP8266 cannot present their certificates. Use the direct HTTP address if needed. Some captive windows close when you leave the network; the page also works in a normal browser while connected.

## Quick hardware check

- Connect from a phone and confirm the page fits without horizontal scrolling.
- Try the mood buttons, fortune button, mascot, and joy counter/reset.
- Move the LED slider to 0%, 50%, and 100%; check the board LED changes.
- Reload to confirm local page state resets; join a second phone to confirm it can open the portal too.

The sketch has not been compiled or tested on physical hardware in this workspace.

# Heritage Trio · ESP32-C3 window candles

One ESP32-C3 SuperMini drives three WS2812B pixels. The candles start with a warm flicker at 24% brightness. Wi-Fi is optional. Once paired, a phone on the same network can set colors, adjust the flicker and play 12 light shows.

## Load the sketch

1. Download the firmware ZIP and extract the entire archive. If you're viewing the repository, choose **Code → Download ZIP**. Open the extracted folder and find `HeritageTrio/HeritageTrio.ino`. Keep all four header files beside it.
2. In Arduino IDE, install **esp32 by Espressif Systems 3.3.4** in Boards Manager. See [Espressif's installation guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html) if the package is missing. The sketch needs no extra libraries.
3. Connect a **4 MB ESP32-C3 SuperMini** with native USB-C using a data cable. Uploading replaces the firmware on that board. Check the port before uploading.

| Arduino IDE setting | Value |
| --- | --- |
| Board | ESP32C3 Dev Module |
| USB CDC On Boot | Enabled |
| Flash size | 4 MB |
| Partition scheme | Default 4 MB |
| Serial Monitor | 115200 baud, Newline |

Choose **Verify**, then **Upload**. Press RESET once if needed. This version was compiled for the board above. The USB pairing prompts were tested in simulation and still need a physical board test.

## Check the lights

Use the original wiring diagram on page 2 of the MakerWorld build guide. The data path runs from **GPIO4 → center → left → right**. Face the front of the base with USB-C at the back.

After startup, hold BOOT for two seconds and release, or send `TEST` in Serial Monitor. For 12 seconds the left flame should be green, the center red and the right blue. A short press toggles the candles on or off. For constant light, send `USBCTRL mode=1&level=25&play=1` before pairing or select **Steady honey** on the phone. Some shows flash.

## Optional phone control

Use your own computer. Passwords may be visible in the Serial Monitor input field or history. Keep credentials out of source files, screenshots and support requests.

1. Send `HELLO` and look for a reply beginning with `TRIOMAKER`. Send `PAIR 1` for the first trio. Use a different number from 1 to 99 for each additional trio.
2. Wait for each prompt. Send the 2.4 GHz Wi-Fi name, Wi-Fi password, a separate controller password of 12 to 48 printable ASCII characters, then repeat the controller password.
3. Send `SAVE` to store the settings and restart. Press RESET before saving to cancel. If a prompt times out, start again with `PAIR 1`.
4. On the same network, open [window-candelabra-1.local](http://window-candelabra-1.local/) in your phone browser. Use your unit number in the address. Sign in as `trio` with the controller password. If the name doesn't resolve, send `HELLO` again and open the reported IP address using HTTP.

The controller stores credentials in flash and uses local HTTP. Keep it on a trusted private network with no port forwarding. Send `FORGET WIFI` to clear the stored network and controller settings and reboot. This command does not securely wipe flash.

## Optional sunset timer

The timer is off by default. In your local copy of `Site.h`, enter approximate city coordinates and a POSIX time-zone rule. West and south are negative. Set `USE_SUNSET` to `true`, recompile and upload. Check the local clock and sunset estimate on the phone before enabling a schedule. Keep your edited copy private.

## Build from the command line

Run this from the directory containing the `HeritageTrio` folder with Arduino-ESP32 3.3.4 installed.

```sh
arduino-cli compile -b esp32:esp32:esp32c3:CDCOnBoot=cdc,FlashSize=4M,PartitionScheme=default HeritageTrio
```

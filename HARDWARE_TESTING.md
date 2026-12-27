# Vitali-Sense hardware testing

**Build status** — All eleven environments compiled on macOS with PlatformIO Core 6.2.0, Espressif32 6.12.0 and Arduino-ESP32 2.0.17. Each ELF contained one `setup()` and one `loop()`. SparkFun 1.1.2 emits an `I2C_BUFFER_LENGTH` redefinition warning in its bundled MAX30105 driver. The optical test uses the library's estimation algorithm and its own checked register reads.

**Physical status** — Pending for every component. No ESP32 serial port was available. The pin assignments below come from vendor documents and a proposed external wiring layout. Confirm the actual revision and module markings before connecting anything.

## Before powering the board

1. Identify the Waveshare ESP32-S3 A7670E 4G revision from the PCB and compare the header and switches with the [V1 schematic](https://files.waveshare.com/wiki/ESP32-S3-A7670E-4G/ESP32-S3-A-SIM7670X-4G.pdf), [V2 schematic](https://files.waveshare.com/wiki/ESP32-S3-A-SIM7670X-4G-HAT/ESP32-S3-A-SIM7670X-4G-V2.pdf) and [Waveshare pinout](https://www.waveshare.com/product/iot-communication/esp32-s3-a7670e-4g.htm). If the markings are unclear, obtain the revision from the supplier before using the fuel gauge.
2. With power removed, inspect each breakout for supply limits, regulator, level shifting, pull-ups, address straps and connector order. Verify the TFT and touch controller part numbers. Keep the camera disconnected and CAM off. Remove the TF card. Use the board's UART download configuration and enable the USB hub for USB logging. Keep 4G off for unrelated tests. See the [switch and upload guide](https://docs.waveshare.com/ESP32-S3-A7670E-4G/FAQ).
3. Use common ground and 3.3 V logic. Measure supply rails and I²C pull-up voltage before attaching the ESP32 inputs. Check the current budget for the display, backlight, sensors and LTE peaks on each supply. Avoid powering a backlight from a GPIO. Use a rated driver or the module's documented backlight supply. Confirm that the selected rail actually runs on battery power.
4. **Keep electrodes disconnected from people during USB, charging, solar, mains-powered or grounded instrument tests.** Start with a resistor across the GSR electrode terminals. For skin contact, use only an isolated battery-powered assembly after an electrical safety review. Disconnect every charging and wired data path, including USB and bench instruments. Use a reviewed isolated logging arrangement if needed. Apply the same precautions to finger-contact sensor tests.
5. Record board revision, module IDs, power source, firmware commit, wiring, observed output, faults and test duration. Treat all estimates as exploratory. Compare with reference instruments before making accuracy claims.

## Build and upload a single test

Follow the [setup instructions](README.md). Use the environment name in the table below. For example, to run the scanner on macOS, replace the port with the board's USB-to-UART device listed by PlatformIO.

```sh
pio device list
target=i2c_scanner
port=/dev/cu.usbserial-XXXX
pio run -e "$target"
pio run -e "$target" -t upload --upload-port "$port"
pio device monitor -p "$port" -b 115200
```

Close the monitor before uploading another target. Press RESET after opening the monitor to see startup messages. If upload stalls, check the cable and UART switch setting. Hold BOOT, press and release RESET, then release BOOT and retry. Upload with electrodes off the body. To use a battery, unplug USB and any external supply before the contact test.

PlatformIO uses the ESP32-S3 DevKitC-1 profile for the processor, with a 16 MB flash override and `default_16MB.csv` for this board. The generic profile name can still show 8 MB. Serial uses UART0 and the board's USB bridge. The Arduino framework provides Wire, SPI, WiFi, HTTPClient and the RGB LED function. PlatformIO installs SparkFun MAX3010x 1.1.2 for `max30102` and GFX Library for Arduino 1.4.9 for `tft`. All other tests use framework libraries and local drivers.

## Wiring and configuration

| Connection | ESP32-S3 GPIO | Notes |
|---|---|---|
| External I²C SDA / SCL | 1 / 8 | Proposed 100 kHz bus. Verify 3.3 V pull-ups and combined resistance. |
| TFT SCK / SDI | 12 / 11 | Also connect T_CLK / T_DIN if the verified touch controller shares SPI. |
| TFT CS / DC / RESET | 10 / 9 / 14 | Use separate chip selects. Keep the touch controller deselected during TFT writes. |
| XPT2046 T_CS / T_DO | 7 / 13 | Raw coordinates, no IRQ required. Keep TFT SDO disconnected for touch. |
| Optional TFT SDO | 13 | Only for display ID readback with T_DO disconnected. Verify 3.3 V output. |
| A7670E UART1 RX / TX | 17 / 18 | ESP32 direction, onboard connection, 115200 8N1. No external jumper. |
| MAX17048 SDA / SCL | V1 3 / 2, V2 15 / 16 | Onboard bus only, address 0x36. |
| WS2812B | 38 | Onboard power-test heartbeat. |

The camera shares GPIO7–16. The TF slot uses 4–6. Reserve USB 19/20, modem RI/DTR 40/45, boot straps, board power controls and UART0. The modem drawing labels signals from the module side. The [Waveshare UART example](https://files.waveshare.com/wiki/ESP32-S3-A7670E-4G/code/Hard-serial-esp32-7670.zip) and schematics give the ESP32 direction used here. The [Arduino guide](https://docs.waveshare.com/ESP32-S3-A7670E-4G/Arduino) identifies the revision-specific gauge pins and LED.

Copy `include/config/board.local.h.example` to `include/config/board.local.h` and uncomment just the confirmed revision for battery and power tests. Without a selection, the gauge bus stays disabled. For Wi-Fi and LTE, copy `include/config/network.local.h.example` to `include/config/network.local.h` and fill in the applicable values. Both local headers are ignored by Git. Rebuild after edits. Keep firmware binaries and serial logs private.

**Address collision** — The MAX30205 with A0/A1/A2 grounded and the ADS1115 with ADDR grounded both use 0x48. Test them individually. To share the bus, connect ADS1115 ADDR to VDD and define `ADS1115_ADDRESS 0x49` in the local board header. Scan again and verify distinct addresses before sampling. One ACK alone cannot distinguish two devices at the same address.

## Bench checks

The output descriptions are acceptance checks. Enter actual observations separately.

| Environment and file | Wiring and procedure | Expected output and troubleshooting | Build | Physical |
|---|---|---|---|---|
| `i2c_scanner` · `test_i2c_scanner.cpp` | Connect one breakout to external SDA, SCL, power and GND. Repeat for each. | ACK for the expected address and device count. For an empty scan or bus error, check pull-ups, power and swapped lines. The onboard gauge is on a separate bus. | Passed | Pending |
| `max30102` · `test_max30102.cpp` | Use a verified 3.3 V-compatible breakout on the external bus. The bare chip needs separate 1.8 V logic and LED supplies. Start uncovered, then use steady finger contact under the isolation conditions above. | Address 0x57, part ID 0x15, red/IR samples at 25 Hz. Contact indication changes with IR. Four seconds of uninterrupted samples yield preliminary HR and SpO₂ or unavailable flags. Check ambient light, pressure, clipping and the provisional IR threshold of 50000. | Passed | Pending |
| `max30205` · `test_max30205.cpp` | External bus, 3.3 V supply, address straps grounded. Allow stabilization, then warm the contact surface. | Continuous temperature in °C at 0x48. Check for a gradual response and compare with a contact reference. Verify straps and supply if configuration fails. | Passed | Pending |
| `ads1115` · `test_ads1115.cpp` | External bus, VDD 3.3 V, ADDR as configured. Tie A0 to GND, then to a measured divider within 0–VDD. | Signed counts and volts, about 125 µV per count. The ±4.096 V range does not extend the input supply limits. Check common ground, address and divider if the result is inconsistent. | Passed | Pending |
| `gsr` · `test_gsr.cpp` | Use the ADC wiring above. Power Grove GSR at 3.3 V, connect SIG to A0 and share ground. Leave NC open. Change the resistor across the electrodes. After safety review, place electrodes on separate fingers using isolated power. | Counts, voltage and change from the previous sample. Compare resistor changes with a meter. A floating or saturated signal requires checking SIG, contact and adjustment. ADC communication alone cannot establish Grove presence. | Passed | Pending |
| `tft` · `test_tft.cpp` | Verify a 320×480 ILI9488 SPI module and rated supply/backlight. Connect TFT pins above. Keep touch and SD chip selects high. | Optional D3 ID ending 9488. Observe red, green, blue, white and black, then a full landscape border, text, circle, square and line. Check reset, DC, backlight and interface mode if blank. Visual confirmation is required for write-only modules. | Passed | Pending |
| `touch` · `test_touch.cpp` | Confirm XPT2046 resistive touch, connect T_CLK, T_DIN, T_DO, T_CS and ground. Keep TFT SDO disconnected. Tap four corners and center, then release. | Raw 12-bit coordinates and pressure proxy change with location. Check T_DO, CS, controller type and bus contention on stuck high/low. Record orientation and extrema for later calibration. | Passed | Pending |
| `wifi` · `test_wifi.cpp` | Use the onboard antenna and a known 2.4 GHz network. Set local SSID and password. | Scan lists channels and RSSI. With credentials, expect a local IP and HTTP 204. Check signal, credentials, DNS or captive portal. Empty SSID selects scan-only mode. | Passed | Pending |
| `4g` · `test_4g.cpp` | With power off, install a data-enabled SIM and verify LTE antenna. Enable 4G power and use the modem power key if needed. Set carrier APN locally. | AT response, SIM ready, LTE registration and online mode, then HTTP 204. Check SIM lock, coverage, modem power and APN. The test sets PDP context 1 for IPv4. Use a dedicated test SIM and record existing APN settings first. | Passed | Pending |
| `battery` · `test_battery.cpp` | Select revision. With power off, verify polarity and fit a compatible protected 3.7 V single-cell 18650. Compare cell voltage with a meter during a non-contact bench test. | MAX17048 at 0x36 reports cell V, state of charge, signed rate in %/h and raw status. Check revision, battery switch and cell if unavailable. Rate is an estimate, not a charger-state indicator. | Passed | Pending |
| `power` · `test_power.cpp` | Use the same cell and revision. Verify startup on USB, then remove USB and chargers and check battery-only startup with the battery switch on. Use the onboard LED for untethered observation. | Blue startup, green pulses for gauge samples or red for unavailable gauge. Observe uptime, reset reason, heap and voltage extrema when logging. Check for brownouts, repeated startups or voltage sag. A heartbeat alone cannot establish rail stability. | Passed | Pending |

Both network tests make a public, unauthenticated HTTP GET to `connectivitycheck.gstatic.com/generate_204` without sending measurements or credentials. A 204 checks reachability only. A carrier may charge for data. Use a separate verified HTTPS path for future device traffic.

## Power and physical verification record

The board supports USB and solar charging. Verify the selected charging input, cell rating, protection and polarity against the [board overview](https://docs.waveshare.com/ESP32-S3-A7670E-4G). Check the USB supply and battery independently with electrodes detached. For battery-only testing turn off the USB hub if unused. Measure the 3.3 V rail and display supply under expected load with appropriate equipment. Check for transients during modem registration and backlight operation. The standalone power sketch samples cell voltage roughly once per second and can miss short dips.

Use the [MAX30102](https://www.analog.com/media/en/technical-documentation/data-sheets/max30102.pdf), [MAX30205](https://www.analog.com/media/en/technical-documentation/data-sheets/MAX30205.pdf), [ADS1115](https://www.ti.com/lit/ds/symlink/ads1115.pdf), [Grove GSR](https://wiki.seeedstudio.com/Grove-GSR_Sensor/), [MAX17048](https://www.analog.com/media/en/technical-documentation/data-sheets/MAX17048-MAX17049.pdf) and [A76XX AT command](https://files.waveshare.com/wiki/A7670E-Cat-1-GNSS-HAT/A76XX_Series_AT_Command_Manual_V1.09.pdf) references with the purchased modules' documentation.

Record a separate row for each run. Check finger placement across both contact sensors in the enclosure and electrode cable strain relief before integrated testing.

| Date / commit | Board / module | Environment / power | Observations and reference values | Physical result / follow-up |
|---|---|---|---|---|
| Pending | Pending | Pending | Pending | Pending |

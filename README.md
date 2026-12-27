# Vitali-Sense device

PlatformIO Arduino bench diagnostics for the Waveshare ESP32-S3 A7670E 4G. Start with [hardware testing](HARDWARE_TESTING.md) for board revision, wiring, isolated power, upload instructions and physical verification. Each environment builds one sketch from `hardware_tests/`.

## Build

```sh
python3 -m venv .venv
source .venv/bin/activate
python -m pip install platformio==6.2.0
pio run -e i2c_scanner
pio run
```

The first build downloads the ESP32 toolchain and dependencies. Use `pio run -e NAME` for one test. Run `pio run` for the full build matrix. Local configuration templates live in `include/config/`. Keep credentials and generated binaries private.

[Architecture and milestones](docs/architecture.md) · [Component plan](docs/superpowers/plans/2026-12-27-component-tests.md) · [Web contract review](docs/web-integration.md)

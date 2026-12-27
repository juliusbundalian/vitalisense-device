# Component Tests Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build eleven independently flashable diagnostics before system integration.

**Architecture:** Match each environment to a single Arduino sketch. Share board configuration and drivers across tests and future firmware.

**Tech Stack:** PlatformIO, Arduino ESP32-S3, Wire, SPI, WiFi, SparkFun MAX3010x.

**Spec:** [Device architecture](../../architecture.md) and the Vitali-Sense hardware brief.

## Global Constraints

- Serial Monitor at 115200 baud. No fabricated readings, credentials in Git or Firebase dependencies.
- Verify module pinouts and power before wiring. Record compilation and physical observations separately.
- Use isolated battery power for skin contact. Require physical checks before integrated firmware.

## Review Focus

- Wrong board revision must never silently select a gauge bus.
- Missing or short I²C responses must suppress stale data.
- Lost optical contact must discard partial windows.
- SPI writes alone cannot confirm a visible image.
- Network association alone cannot establish internet access.

### Task 1: Build isolation and sensor drivers

**Files:** `platformio.ini`, `include/config/board.h`, `include/drivers/`, `hardware_tests/test_{i2c_scanner,max30102,max30205,ads1115,gsr,battery,power}.cpp`.

**Interfaces:** Each target exports `void setup()` and `void loop()`. Shared register reads return success separately from output. ADC and gauge conversions use raw register words.

- [x] Check the missing entry points and conversion functions fail verification.
- [x] Implement single-source filters, revision selection, bounded bus access and conversion checks. Capture optical samples in complete windows.
- [x] Build each target with `pio run -e NAME`. Expect successful linking and one setup/loop pair. Check signed temperature, ADC scale and gauge scaling on the host.
- [x] Commit sensor and power diagnostics.

### Task 2: Display and communications

**Files:** `hardware_tests/test_{tft,touch,wifi,4g}.cpp`, `include/drivers/`, `include/services/`.

**Interfaces:** Use board SPI definitions and modem UART pins. Keep network settings local. Require a response from a remote endpoint.

- [x] Verify missing sketch builds fail.
- [x] Add display pattern and touch samples. Check Wi-Fi scan, connection and HTTP response. Check modem, SIM, LTE registration and HTTP result.
- [x] Build each target independently. Expect four linked images. Check missing configuration paths.
- [x] Commit display and connectivity tests.

### Task 3: Verification and handoff

**Files:** `HARDWARE_TESTING.md`, `README.md`.

- [x] Run `pio run` and inspect all eleven results. Check Git for generated files and secrets.
- [x] Document wiring, expected readings, failure modes and physical test steps. Record evidence and limitations.
- [x] Commit the bench guide.
- [ ] Record physical results and resolve failures before integration.

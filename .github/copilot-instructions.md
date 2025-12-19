<!--
Guidance for AI coding agents working on the ESP32-S3-WROOM-1-N8R8_Template
Keep this file short, actionable, and specific to this repository's structure and conventions.
-->

# Copilot instructions — ESP32-S3-WROOM-1-N8R8_Template

- **Purpose:** Minimal PlatformIO template that blinks/controls an RGB LED on a Freenove ESP32-S3 WROOM board. See [README.md](README.md).

- **Big picture:**
  - Single embedded firmware project using PlatformIO with the `espressif32` platform and `espidf` framework (environment: `freenove_esp32_s3_wroom` in `platformio.ini`).
  - Main entrypoint: `app_main()` in `src/main.cpp`. Core loops use FreeRTOS APIs (`vTaskDelay`) and `ESP_LOG*` for logging.
  - Hardware I/O is done directly via ESP-IDF GPIO APIs (`gpio_config`, `gpio_set_level`). Pin numbers in `src/main.cpp` are placeholders (1,2,3) — verify against your board.

- **Where to look first (key files):**
  - `platformio.ini` — build environment and board selection.
  - `src/main.cpp` — runtime logic and GPIO usage (example pin configuration and main loop).
  - `include/` — place for local headers.
  - `lib/` — local libraries (none currently populated).

- **Build / flash / monitor (PlatformIO):**
  - Build: `pio run`
  - Build + upload (env): `pio run -e freenove_esp32_s3_wroom -t upload`
  - Serial monitor: `pio device monitor -e freenove_esp32_s3_wroom` or `pio monitor -e freenove_esp32_s3_wroom`
  - Clean: `pio run -t clean`

- **Editing guidance / common changes:**
  - To change LED pins, update the pin mask and `gpio_set_level()` calls in `src/main.cpp`. Prefer introducing `#define` or `static const gpio_num_t` names (e.g., `LED_R_PIN`) instead of raw literals.
  - Keep `TAG` logging macro usage (`ESP_LOGI(TAG, ...)`) consistent for visibility in the serial monitor.
  - When adding dependencies, prefer adding PlatformIO library references in `platformio.ini` under `lib_deps`.

- **Patterns and repo-specific conventions:**
  - Minimal C++ style: single-file app code in `src/`, no classes or RTOS wrappers used yet.
  - Uses ESP-IDF low-level APIs directly (FreeRTOS + GPIO + ESP_LOG). Expect use of `extern "C"` only if adding C libraries.
  - No unit tests present — CI/test harness not configured.

- **When changing build settings:**
  - Edit `platformio.ini` environment `freenove_esp32_s3_wroom` — do not rename the env unless updating all doc commands.

- **PR / commit rules for AI edits:**
  - Keep changes small and focused (one hardware change or one feature per PR).
  - Update `README.md` when behavior or default pins change.

- **Examples (copyable):**
  - Example build: `pio run -e freenove_esp32_s3_wroom -t upload`
  - Example pin constant replacement in `src/main.cpp`:

```cpp
// before: gpio_set_level(1, 1);
#define LED_R_PIN 1
gpio_set_level(LED_R_PIN, 1);
```

- **Limitations / checks for agents:**
  - The code uses placeholder GPIO pins — verify target board pinout before flashing.
  - There is no CI or automated tests. Run `pio device monitor` to validate runtime logs.

If anything here is unclear or you want more detailed rules (e.g., coding style, commit message format, or CI setup), tell me what to expand.  

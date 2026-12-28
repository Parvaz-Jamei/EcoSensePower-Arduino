# ESP32 Backend v1

ESP32 backend v1 adds guarded light/deep sleep methods while keeping Wi-Fi/Bluetooth dependencies out of the EcoSensePower core.

## Backend API

`Esp32SleepBackend` provides:

- `lightSleepFor(ms)`
- `deepSleepFor(ms)`
- `wakeCauseName()`
- `isRealSleep()`

## Wireless guard

ESP32 Wi-Fi/Bluetooth must be stopped by the application before entering light/deep sleep when used. EcoSensePower provides diagnostics and guard hooks, but does not force Wi-Fi/BLE dependencies into the core.

```cpp
node.guard("esp32-wireless")
  .esp32Wireless(true)
  .onSleep([]() {
    // Stop application-owned Wi-Fi/Bluetooth here if used.
  });
```

## Device variants

`Esp32SleepBackend` is one timer-sleep path for every `ARDUINO_ARCH_ESP32` target. `esp_sleep_enable_timer_wakeup()` plus light or deep sleep is valid on classic ESP32, ESP32-C3, and ESP32-S3. `name()` reports `esp32-c3-timer-sleep-v1` or `esp32-s3-timer-sleep-v1` when the core defines that target.

The wakeup-cause enum lists EXT0, EXT1, touch, and ULP on every target, including chips that cannot use them. ESP32-C3 cannot use those sources. Its deep-sleep pin wake is GPIO0 through GPIO5 via `esp_deep_sleep_enable_gpio_wakeup()` on ESP-IDF 5.x or `esp_sleep_enable_gpio_wakeup_on_hp_periph_powerdown()` on ESP-IDF 6, and the reported cause is `ESP_SLEEP_WAKEUP_GPIO`. This backend does not arm that pin. ESP32-S3 still has EXT0, EXT1, touch, and ULP.

`wakeCauseName()` still returns one string literal. On ESP-IDF 6 (Arduino-ESP32 4.x) it reads `esp_sleep_get_wakeup_causes()` and tests `bit N` for enum value N. One known source keeps the old name (`timer`, `ext0`, `ext1`, `touchpad`, `ulp`, `gpio`, `uart`). More than one returns `multiple`. No bit returns `undefined`. An unrecognized bit alone returns `other`. IDF 4.4 and 5.x still call `esp_sleep_get_wakeup_cause()`, which can report only one source. The non-ESP32 stub still returns `unavailable`.

Chip current profiles are `EcoProfiles::ESP32C3()` and `EcoProfiles::ESP32S3()`. Both are datasheet figures for the bare chip, with `measured=false`. A development board's regulator, USB bridge, and LEDs are not included. Hardware validation stays with the board owner.

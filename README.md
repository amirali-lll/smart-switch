# Smart Switch

A small ESP8266-based, Wi-Fi-enabled dual-relay switch. It connects to an MQTT broker, exposes each relay as a separate entity in Home Assistant through MQTT Discovery, and supports local touch control as well as over-the-air firmware updates.

A tiny switch with a few smart-home tricks. ⚡

## Features

- **Two independent relays** with separate MQTT command and state topics.
- **Home Assistant MQTT Discovery** — publishes retained discovery messages so the relays can appear automatically.
- **Touch control** — a touch input cycles through the four possible relay combinations (both off, either relay on, both on).
- **MQTT control** — switch each relay independently using `ON` and `OFF` commands.
- **State reporting** — publishes retained relay states.
- **Wi-Fi connectivity** with a configurable static IP.
- **OTA updates** using ArduinoOTA.
- **Watchdog recovery** — restarts the ESP8266 if the main loop stops making progress for the configured timeout.
- **Status LED** startup indications.

## Hardware

The current firmware targets an **ESP8266** board and uses the following pin assignments:

| Function | GPIO | Notes |
| --- | ---: | --- |
| Relay 1 | GPIO0 | Active HIGH |
| Relay 2 | GPIO3 (RX) | Active HIGH |
| Touch sensor | GPIO2 | Active LOW |
| Status LED | Built-in LED (GPIO1 on the configured board) | Active LOW |

> **Hardware note:** GPIO0 and GPIO2 are ESP8266 boot-strapping pins, and GPIO3 is also the UART RX pin. Check your specific board and relay-driver circuit before wiring; attached hardware must not interfere with boot mode or serial access. The relay output polarity in the current firmware is **active HIGH**.

## How it works

### Touch control

A touch event advances through four relay combinations:

| State | Relay 1 | Relay 2 |
| --- | --- | --- |
| `BOTH_OFF` | OFF | OFF |
| `R1_OFF_R2_ON` | OFF | ON |
| `R1_ON_R2_OFF` | ON | OFF |
| `BOTH_ON` | ON | ON |

The touch input is active LOW and uses a 50 ms debounce interval.

### MQTT topics

Each relay has its own command and state topic:

| Relay | Command topic | State topic |
| --- | --- | --- |
| Main Light | `home/switch/relay1/command` | `home/switch/relay1/state` |
| Side Light | `home/switch/relay2/command` | `home/switch/relay2/state` |

Publish `ON` or `OFF` to a command topic. The device publishes the resulting state to the corresponding state topic. State messages are retained.

### Home Assistant

After connecting to the MQTT broker, the device publishes retained discovery configuration for both relays under:

- `homeassistant/light/smart_switch_01/relay1/config`
- `homeassistant/light/smart_switch_01/relay2/config`

The entities are named **Main Light** and **Side Light**, and share the device information **Smart Switch / ESP8266 2-Relay Switch**.

## Project structure

```text
.
├── include/
│   ├── config.h
│   ├── led_control.h
│   ├── mqtt_client.h
│   ├── ota_config.h
│   ├── relay_control.h
│   ├── touch_sensor.h
│   └── wifi_config.h
├── src/
│   ├── main.cpp
│   ├── mqtt_client.cpp
│   ├── relay_control.cpp
│   ├── touch_sensor.cpp
│   ├── led_control.cpp
│   └── ota_config.cpp
└── platformio.ini
```

## Build and configure

The project uses [PlatformIO](https://platformio.org/) with the Arduino framework.

1. Clone the repository and open it in VS Code with the PlatformIO extension, or use the PlatformIO CLI.
2. Create the local `include/secrets.h` file (it is included by `config.h`) and define the credentials and connection settings expected by the firmware, including Wi-Fi and MQTT settings such as `MQTT_SERVER`, `MQTT_USER`, and `MQTT_PASSWORD`. Keep real credentials out of version control.
3. Review the board and environment settings in `platformio.ini`, plus the static IP and GPIO assignments in the headers, to match your hardware and network.
4. Build and upload the firmware:

```bash
pio run
pio run --target upload
```

For OTA uploads, configure the upload protocol and device address in PlatformIO, then use the corresponding OTA upload target.

> **Before flashing:** The current PlatformIO environment is named `nodemcuv2`, while its board setting is `esp01_1m`. Verify and correct this pairing for the actual board you are using. The repository also expects a local `secrets.h` file that is not included.

## Dependencies

PlatformIO manages the libraries declared in `platformio.ini`:

- ESP8266 Arduino framework / `ESP8266WiFi`
- `PubSubClient` for MQTT
- `ArduinoJson` for Home Assistant discovery payloads
- `ArduinoOTA` for OTA firmware updates
- `Ticker` for the periodic watchdog callback

## Configuration checklist

Before deploying, review:

- Wi-Fi credentials and MQTT broker credentials in your local secrets file.
- MQTT broker address and port (default port in the project: `1883`).
- Static IP, gateway, and subnet in `include/config.h`.
- Board type, upload settings, and GPIO mapping.
- Relay polarity and the electrical safety of the connected load.

## Status

This is a personal embedded/IoT project. The repository contains the firmware implementation; hardware compatibility and electrical safety depend on the exact ESP8266 board, relay module, and wiring used.

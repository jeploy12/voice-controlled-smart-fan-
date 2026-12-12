🌀 Voice-Controlled Smart Fan

An ESP32 smart fan you can control from a button, a web page, or your phone's voice keyboard.

![PlatformIO](https://img.shields.io/badge/PlatformIO-Arduino-orange?logo=platformio&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-Dev%20Module-blue?logo=espressif&logoColor=white)
![Wi-Fi](https://img.shields.io/badge/Wi--Fi-2.4%20GHz-lightgrey)
![Levels](https://img.shields.io/badge/Fan%20levels-OFF%20%7C%2033%20%7C%2066%20%7C%20100-success)
![Status](https://img.shields.io/badge/status-working-brightgreen)

 📖 Overview

This project turns an ESP32 into a smart fan controller with four speed levels: OFF, 33%, 66%, and 100%.

It runs a small web server directly on the ESP32, so there is no cloud account, no card, and no subscription. Open the board's IP address in any browser on the same Wi-Fi and you can control the fan right away.

It is a local-only adaptation of the *Voice-Controlled Smart Fan* project (Chapter 12) from the book *Internet of Things with ESP32* (Packt). The original uses Amazon Alexa, AWS IoT Core, and Lambda. This version replaces them with an on-device web page and a text command box, and keeps the same speed logic.

✨ Features

| Feature | Description |

| 🔘 Physical button | The BOOT button cycles the speed: OFF → 33 → 66 → 100 → OFF 
| 🌐 Web dashboard | OFF / LOW / NORMAL / HIGH buttons, mobile friendly 
| 🗣️ Text and voice commands | Type or dictate commands such as `set fan to 50` 
| 🧠 Smart level snapping | Any number is snapped to the nearest fan level 
| 💡 Status LED | The onboard LED lights up whenever the fan is running 
| 🖥️ Serial logging Every change is printed as `Fan level: N` at 115200 baud 
| 🔌 Relay ready | Three optional relay outputs for low, normal, and high speed 

🏗️ How It Works

flowchart LR
    A["📱 Phone / Laptop<br/>Browser"] -->|"HTTP: /, /set, /cmd"| B["ESP32<br/>Web Server :80"]
    C["🔘 BOOT button<br/>GPIO 0"] --> D{{"applyLevel()"}}
    B --> D
    D --> E["💡 Onboard LED<br/>GPIO 2"]
    D --> F["⚡ Relays<br/>GPIO 32 / 33 / 25"]
    D --> G["🖥️ Serial Monitor<br/>115200 baud"]


Every input (button, web button, text command) goes through one function, `applyLevel()`. That keeps the LED, relays, and serial output consistent no matter how the fan was changed.

Level snapping

You enter | Fan level |

0 or less | 0 (OFF) 
1 to 33 | 33 (LOW) 
34 to 66 | 66 (NORMAL) 
67 or more | 100 (HIGH) 

Text commands

The command box reads numbers first, then keywords.


Command | Result 

 
 `set fan to 50` | 66 |
 `set fan to 20` | 33 |
 `set fan to 90` | 100 |
 `turn it off` | 0 |
 `low` | 33 |
 `normal` or `medium` | 66 |
`high` or `full` | 100 |

> 🎤 Voice control tip: On your phone, tap the 🎙️ microphone on the keyboard, say *"set fan to 50"*, then press Send.

🖥️ Web Interface

```
┌─────────────────────────────────┐
│           Smart Fan             │
│          Level: 66%             │
│                                 │
│  [OFF] [LOW] [NORMAL] [HIGH]    │
│                                 │
│  [ set fan to 50      ] [Send]  │
└─────────────────────────────────┘
```

 HTTP endpoints

| Endpoint | Example | Purpose |
|---|---|---|
| `GET /` | `http://192.168.x.x/` | Shows the control page |
| `GET /set?level=N` | `/set?level=66` | Sets the level directly |
| `GET /cmd?text=...` | `/cmd?text=set+fan+to+50` | Parses a text command |

🔧 Hardware

Required
- 1 × ESP32 Dev Module (any ESP32 DevKit-style board)
- USB data cable
- 2.4 GHz Wi-Fi network

 Optional (for a real fan)
- 3-channel relay module (5 V)
- 3.3 V to 5 V logic level converter
- A fan with three speed settings

 Pin map

| Function | GPIO | Notes |

| Speed button | 0 | The built-in BOOT button 
| Status LED | 2 | Built-in LED on most ESP32 boards 
| Relay 1 (LOW) | 32 | Active HIGH at level 33 
| Relay 2 (NORMAL) | 33 | Active HIGH at level 66 
| Relay 3 (HIGH) | 25 | Active HIGH at level 100 

> ⚠️ Safety: Switching a mains-powered fan is dangerous. Test with the LED first. Only wire mains voltage if you know how to do it safely, and use properly rated, enclosed relays.

🚀 Quick Start

 1. Clone the repo
```bash
git clone https://github.com/jeploy12/voice-controlled-smart-fan-.git
cd voice-controlled-smart-fan-
```

2. Open in VS Code with PlatformIO
Install the PlatformIO IDE extension, then open this folder.

3. Add your Wi-Fi details
In `src/main.cpp`:
```cpp
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
```
> 🔒 Never commit your real Wi-Fi password. Put it back to the placeholders before running `git commit`.

4. Build and upload
Use the PlatformIO toolbar (✓ build, → upload), or:
```bash
pio run -t upload
```
If the upload stays on *"Connecting..."*, hold the BOOT button until it starts.

5. Find the IP address
Open the serial monitor and press the EN (reset) button:
```bash
pio device monitor
```
```
Fan level: 0
Connecting to Wi-Fi....
Open in browser: http://192.168.x.x
```

 6. Control the fan
Open that address from any device on the same Wi-Fi.

 📁 Project Structure

```
voice-controlled-smart-fan-/
├── platformio.ini      # Board, framework, and serial speed
├── src/
│   └── main.cpp        # Firmware: Wi-Fi, web server, button, outputs
├── include/
├── lib/
└── test/
```

`platformio.ini`
```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
```

🛠️ Troubleshooting

| Problem | Fix |

 Only dots appear after `Connecting to Wi-Fi` | Check the SSID and password (case-sensitive). The ESP32 supports 2.4 GHz only. 
 Page does not open | Make sure your phone or laptop is on the same Wi-Fi as the ESP32. 
 No text in the serial monitor | Press the EN button. Check the baud rate is 115200. 
 Upload stuck on `Connecting...` | Hold BOOT while it connects. Use a USB data cable.
 Page shows an old level after pressing BOOT | Reload the page. The page does not auto-refresh. 
 Relay does not click | Check the 5 V supply, shared ground, and that your relay board is active-HIGH. 

🔒 Security Notes

- The web page has no login. Use it on a trusted home network only.
- Do not forward the ESP32's port to the internet.
- Keep credentials out of version control. Use placeholders in committed code.

 🗺️ Roadmap

- [ ] Auto-refreshing status page
- [ ] Real relay and fan wiring
- [ ] Temperature sensor with an auto mode
- [ ] Wi-Fi setup portal (no hard-coded credentials)
- [ ] mDNS name such as `http://smartfan.local`
- [ ] Over-the-air (OTA) firmware updates
- [ ] Optional MQTT or cloud integration

🙏 Credits

- Based on the *Voice-Controlled Smart Fan* project from Internet of Things with ESP32 (Packt Publishing).
- Built with [PlatformIO](https://platformio.org/) and the [Arduino-ESP32](https://github.com/espressif/arduino-esp32) core.

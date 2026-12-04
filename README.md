# Foxtel Remote for Home Assistant (ESP32 + optocouplers)

Control a Foxtel box from Home Assistant by having an ESP32 **electronically press the buttons on an affordable replacement Foxtel remote**. The remote sends its own IR codes, so the box can't tell the difference. There's no IR blaster and no code learning.

<p align="center"><img src="Assets/1_Full_Remote.png" alt="Finished controller fitted to the remote" width="600"></p>

## Features
- All **40 remote buttons** as ESPHome button entities in Home Assistant
- **Picture-of-the-remote dashboard**: tap a button on the picture and it presses it for real
- **One-tap channel buttons**, e.g. Fox Footy (5-0-4)
- **Alexa / Google**: "Alexa, turn on Foxtel", "Alexa, turn on Fox Footy"
- Fully local over ESPHome

## Get started
- 📥 **[Download everything (Foxtel_Remote.zip)](../../releases/latest/download/Foxtel_Remote.zip)**
- 📖 **[Step-by-step guide (GUIDE.md)](GUIDE.md)**, also included as `GUIDE.pdf`
- 💬 **[Discussion and questions on the Home Assistant Community forum](https://community.home-assistant.io/t/foxtel-control-from-ha-esp32-presses-the-buttons-on-a-16-replacement-remote-no-ir-blaster-alexa-works/1037876)**

| Folder | What's in it |
|---|---|
| `ESPHome/` | ESPHome YAML for the ESP32 |
| `Assets/` | Dashboard card, remote picture, photos |
| `PCB_Fabrication/` | Gerber zip, ready to upload to JLCPCB / PCBWay |
| `Fusion_Files/` | Schematic and PCB (PDF + Autodesk Fusion source) |
| `Bench_Test/` | Arduino test sketch: test the board, or map a different remote |
| `button_map.md` | Which two wires each button joins |

Written for the replacement remote sold on Amazon AU as **"FOXTEL TV Remote – AUTA0134"** (Amazon label X001C64Q5B). Other remotes may need re-mapping. The guide shows how.

## Built one?
I'd love to know! ⭐ **Star this repo**, or post a photo in the [Home Assistant Community thread](https://community.home-assistant.io/t/foxtel-control-from-ha-esp32-presses-the-buttons-on-a-16-replacement-remote-no-ir-blaster-alexa-works/1037876).

---

*Disclaimer: This is a personal hobby project, made for fun and to learn about microcontrollers and Home Assistant. It is not affiliated with, endorsed by or recommended by Foxtel, Amazon, the remote's manufacturer, Espressif or Home Assistant. "Foxtel" and other names are trademarks of their respective owners, used only to describe what the project works with. Modifying a remote will void its warranty. Everything is provided as-is, with no warranty, and you build and use it at your own risk.*

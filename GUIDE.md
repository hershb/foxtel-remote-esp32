# Control your Foxtel box from Home Assistant (ESP32 + remote, no IR blaster)

This project wires an ESP32 into a replacement Foxtel remote. The ESP32 "presses" the remote's buttons electronically, using optocouplers (tiny switches with an LED inside). The remote then sends its normal IR signal, so the Foxtel box can't tell the difference. Every button shows up in Home Assistant, ready for dashboards, automations and voice assistants.

<p align="center"><img src="Assets/1_Full_Remote.png" alt="Finished controller fitted to the remote" width="600"></p>
<p align="center"><em>The finished project: the ESP32 controller board mounted on the remote's circuit board, ribbon cable to the remote's chip, and red/black power leads to the battery contacts.</em></p>

> **Before you start:** this guide is written for the replacement remote sold on Amazon AU as **"FOXTEL TV Remote – AUTA0134"** (Amazon label code **X001C64Q5B**, about $15.95). It's a third-party replacement, not a genuine Foxtel remote, and affordable enough to cut up, so you don't have to sacrifice your original remote. Other remotes, including genuine Foxtel ones, may use a different button matrix. Step 3 shows you how to map a different one.


> **Disclaimer:** This is a personal hobby project, made for fun and to learn about microcontrollers and Home Assistant. It is **not affiliated with, endorsed by or recommended by Foxtel**, Amazon, the remote's manufacturer, Espressif or Home Assistant. "Foxtel" and other names are trademarks of their respective owners and are used only to describe what the project works with. Opening and modifying a remote will void any warranty on it. Everything here is provided as-is, with no warranty. You build and use it at your own risk.

---

## What's in this download

Unzip the folder anywhere on your PC. It's laid out like this:

```
Foxtel_Remote\
├── GUIDE.md / GUIDE.pdf          ← this guide: start here (same content, PDF for printing)
├── button_map.md / .pdf          ← which two wires each remote button joins
├── ESPHome\
│   └── foxtel-remote.yaml        ← the ESP32 program (pasted into ESPHome in step 5)
├── Assets\
│   ├── 1_Full_Remote.png, 2_Control_Board.png, 3_Remote Wiring.png ← photos used in this guide
│   ├── foxtel_remote.png         ← picture of the remote for the dashboard (step 8)
│   └── my_foxtel_remote_card.yaml ← the dashboard card (step 8)
├── Bench_Test\
│   └── foxtel_bench_test\
│       └── foxtel_bench_test.ino ← Arduino test sketch: test the board, or map a different remote
├── PCB_Fabrication\
│   └── FoxtelRemote_fab_gerbers.zip ← upload THIS to a PCB maker (JLCPCB, PCBWay…)
└── Fusion_Files\
    ├── Foxtel_Remote_Schematic.pdf   ← printable circuit diagram
    ├── Foxtel_Remote_PCB.pdf         ← printable board layout (where each part goes)
    ├── Foxtel Remote Controller.fsch ← schematic, for Autodesk Fusion (Electronics)
    └── Foxtel Remote Controller.fbrd ← PCB layout, for Autodesk Fusion (Electronics)
```

| If you want to… | You need |
|---|---|
| Just get it working in Home Assistant | `GUIDE.md`, `ESPHome\`, `Assets\` |
| Order the circuit boards | `PCB_Fabrication\FoxtelRemote_fab_gerbers.zip` (upload it as-is, don't unzip) |
| See how it's wired or where parts go | the two PDFs in `Fusion_Files\` |
| Modify the board design | the `.fsch` / `.fbrd` files (free Autodesk Fusion personal licence) |
| Test the board without Home Assistant, or use a different remote | `Bench_Test\` (Arduino IDE) |

### Ordering the PCB
1. Go to a PCB maker such as **JLCPCB** or **PCBWay** and choose **Add Gerber file** / **Quote now**.
2. Upload `PCB_Fabrication\FoxtelRemote_fab_gerbers.zip`. Don't unzip it first.
3. The default options are fine: 2 layers, 1.6 mm thick, any colour. The board is about 60 × 44 mm.
4. Five boards usually cost a few dollars plus postage.

---

## How it works (30-second version)

- Inside the remote, each button joins two of **10 wires** that lead to the remote's main chip. For example, Power joins wire 0 and wire 8.
- The board has one optocoupler per wire. One side of every optocoupler connects to a shared line called **BUS**.
- To press Power, the ESP32 turns on optocouplers 0 and 8 for 0.2 seconds. This joins wire 0 → BUS → wire 8, exactly like a finger on the button.
- Relays don't work for this: their contact resistance is too high for the remote's chip. Optocouplers work reliably.

---

## 1. What you need

| Item | Notes |
|---|---|
| ESP32 DevKit V1 (30-pin) | The common affordable "ESP32-WROOM-32" board |
| 10 × PC817 optocouplers | Through-hole DIP-4 |
| 10 × 470 Ω resistors | One per optocoupler |
| Controller PCB *or* stripboard | Gerbers are available. Stripboard works too (wiring below) |
| 10-way ribbon cable + 2 IDC plugs | Connects the board to the remote |
| Replacement remote **AUTA0134** (Amazon AU, label X001C64Q5B, ~$15.95) | Its batteries get **removed**; the ESP32 powers it |
| USB power supply + cable | Powers everything |
| Fine soldering iron, thin wire | For soldering onto the remote's chip |
| Home Assistant | With the **ESPHome Device Builder** add-on (HA OS) |

<table align="center"><tr>
<td align="center"><img src="Assets/2_Control_Board.png" alt="Control board" width="320"></td>
<td align="center"><img src="Assets/3_Remote%20Wiring.png" alt="Remote wiring" width="320"></td>
</tr></table>
<p align="center"><em>Left: the control board, with the ESP32 DevKit plugged into its sockets, the 10-way IDC connector to the remote in the middle, with the J1 (5V in) screw terminal on the left and J2 (3V3 out to the remote) on the right. Right: the remote's circuit board with the 10 matrix wires soldered to its chip and the red/black power leads on the battery contacts.</em></p>

## 2. Build the controller

Every optocoupler is wired the same way:

```
ESP32 GPIO ──470Ω──► pin 1 (anode, the dot)      pin 4 (emitter)   ──► BUS (all ten pin 4s joined, nothing else)
GND        ◄──────── pin 2 (cathode)             pin 3 (collector) ──► remote wire Wn
```

| Wire | ESP32 GPIO | Wire | ESP32 GPIO |
|---|---|---|---|
| W0 | 32 | W5 | 14 |
| W1 | 33 | W6 | 13 |
| W2 | 25 | W7 | 23 |
| W3 | 26 | W8 | 22 |
| W4 | 27 | W9 | 21 |

- The **dot on the PC817 is pin 1**. Line it up with the square pad or the pin 1 mark on the board.
- **BUS** connects only to pin 4 of each optocoupler. It does **not** go to GND or to the ESP32.

**Power connectors** (labelled on the PCB silkscreen):

| Connector | Pin 1 | Pin 2 | Connect to |
|---|---|---|---|
| **J1: 5V IN** | GND | **+5V** | a 5V USB supply (or power the ESP32 from its own USB socket instead) |
| **J2: 3V3 OUT** | GND | **+3.3V** | the remote's battery contacts: + to +, GND to − |

## 3. Connect to the remote

1. Open the remote and **take out the batteries for good**.
2. Solder the 10 wires to the remote's main chip:

   | Wire | Chip pin |   | Wire | Chip pin |
   |---|---|---|---|---|
   | W0 | 2  |   | W5 | 12 |
   | W1 | 16 |   | W6 | 10 |
   | W2 | 11 |   | W7 | 9  |
   | W3 | 4  |   | W8 | 3  |
   | W4 | 13 |   | W9 | 8  |

3. Power the remote from **J2 (3V3 OUT)** on the PCB: **+** to the remote's battery **+** contact, **GND** to the battery **−** contact. (On stripboard, use the ESP32's **3.3V** pin and GND.)
   **Never use 5V/VIN**: the remote is designed for 2 × AA, about 3V.

> **Different remote?** Flash the bench-test sketch (`foxtel_bench_test.ino`, Arduino IDE, board "ESP32 Dev Module"). Then type `scan` in the Serial Monitor (115200 baud). It presses every wire pair in turn. Write down what each pair does, and change the numbers in the YAML to match.

## 4. Install ESPHome in Home Assistant

1. In Home Assistant, go to **Settings → Add-ons → Add-on Store**.
2. Search for **ESPHome Device Builder**, click **Install**, then **Start**. Turn on **Show in sidebar**.
3. Open **ESPHome** from the sidebar.
4. Click **Secrets** (top right ⋮ three-dot menu) and add your WiFi details plus two new lines:
   ```yaml
   wifi_ssid: "YourWiFiName"
   wifi_password: "YourWiFiPassword"
   foxtel_api_key: "FILL-IN-AT-STEP-5"
   foxtel_ota_password: "pick-any-password"
   ```
   **Newer ESPHome (table-style Secrets screen):** add each one with **+ Add secret**. Check that every name appears under **Shared** and is exactly `foxtel_api_key` / `foxtel_ota_password`. If it shows a prefix such as `myesp32_1__foxtel_api_key`, delete the prefix. Otherwise you'll get a "secret not defined" error. On this screen, type values **without quote marks**. Quotes become part of the value and cause an "Invalid key format… base64" error.
   Leave `foxtel_api_key` as it is for now. ESPHome makes a key for you in the next step.
5. Click **Save**.

## 5. Create the device

### 5.1 Start a new device
1. Go to the ESPHome main page, the one that lists your devices. If you're in an editor or the Secrets screen, close it first.
2. Click the **+ Create device** button in the **bottom-right corner**. Older versions call it "+ New Device".
3. A **Create configuration** box pops up. Click **Create new project**, the guided setup.
   - Don't open *Advanced set up options*.
   - Don't drag the YAML file onto it.
4. **Board type:** choose **ESP32 DevKit V1**. If it only offers broad types, choose **ESP32**.
5. **Name:** type `foxtel-remote` (all lower case, with a hyphen).
6. If it offers to install, choose **Skip** or close that box. Installing comes in section 6.

### 5.2 The editor opens
- The device editor opens by itself. If it doesn't, click **Edit** on the new `foxtel-remote` card.
- The screen has two halves:
  - **Left side:** a "Congratulations, you just configured your ESP32 DevKit V1!" box, with an **Install now** button and a *Device navigator*. **Ignore this side completely**, and **don't click Install now**.
  - **Right side:** a dark **code panel** with numbered lines, about 31 of them. Everything below happens in this panel.

### 5.3 Copy the encryption key (do this BEFORE deleting anything)
1. In the code panel, find these lines, around lines 16 to 18:
   ```yaml
   api:
     encryption:
       key: ••••••••••••••••••••••••••••••••••••••••••••
   ```
2. The key is hidden as dots. Click the **eye icon** 👁 at the **top right** of the editor, next to the three layout buttons. The real key appears.
   - If the eye icon doesn't reveal it, you can still copy it. Click just after `key: ` and press **Shift+End** to select to the end of the line. The real text is copied even though it shows as dots.
3. Select **only the key text**: everything after `key: ` to the end of the line. Don't include `key:` itself, any space, or quote marks.
   It's **44 characters** long and ends in `=`.
4. Press **Ctrl+C** to copy it.

### 5.4 Put the key in Secrets
1. Click the **⋮** (three dots) at the very top right of the page, then **Secrets**.
2. Find the line `foxtel_api_key: "FILL-IN-AT-STEP-5"`.
3. Select just `FILL-IN-AT-STEP-5` and press **Ctrl+V** to paste the key over it.
   - **Table-style Secrets screen (newer ESPHome):** the value box must contain **only the 44-character key**, with no quotes or spaces.
   - **Text-file Secrets screen (older):** keep the quote marks either side, as in the example below.
   It should now look like this, with your own key:
   ```yaml
   foxtel_api_key: "k3J9...rest of your key...Q="
   ```
4. Click **Save**, then close the Secrets box. You're back in the device editor.

### 5.5 Replace the code with the Foxtel config
1. **Open the Foxtel config on your PC:**
   - In File Explorer, go to `Documents\Foxtel_Remote\ESPHome\`.
   - Right-click **foxtel-remote.yaml** → **Open with** → **Notepad**. On Windows 11 you may need **Open with → Choose another app → Notepad**.
   - Check that the first line reads `# Foxtel remote controller - ESP32 DevKit V1 + 10x PC817 optocouplers`.
   - In Notepad, press **Ctrl+A** (select all), then **Ctrl+C** (copy).
2. **Clear the ESPHome code panel:**
   - Click anywhere inside the **right-hand code panel** in ESPHome.
   - Press **Ctrl+A** to select all of its lines (1 to 31), then **Delete**. The panel should now be empty, showing only line 1.
   - Check that you've done 5.3 and 5.4 first. Once you delete, the original key is gone.
3. **Paste:** with the cursor still in the empty code panel, press **Ctrl+V**.
4. **Check the paste:**
   - The **first line** is `# Foxtel remote controller - ESP32 DevKit V1 + 10x PC817 optocouplers`.
   - **Scroll to the bottom.** The **last line** is the `Blue` button (`name: "Blue"`, `a: 1, b: 6`).
   - There should be no red error marks down the left side. If there are, the paste probably got cut off: repeat steps 2 and 3.
   - **The key no longer appears in the editor. That's correct.** Near the top you'll see `key: !secret foxtel_api_key`, which means "read the key from Secrets", where you put it in 5.4. The same goes for the WiFi details and the OTA password.
5. Click **Save**, the button at the **bottom right**.
6. The left side may refresh and show the new parts (switches, buttons). That's normal.

## 6. Flash the ESP32 (first time over USB)

1. Plug the ESP32 into **the computer you're browsing on**. Use Chrome or Edge.
2. On the device card, click **⋮ → Install → Plug into this computer**.
3. Wait for it to compile (3–10 minutes the first time) until you see **Firmware built** ✅.
   - If you're using HA over plain `http://`, it says it can't flash over USB from this page. That's fine: click **Open USB flasher**. A **web.esphome.io** tab opens, and the firmware is handed over inside your browser. Nothing is uploaded anywhere.
   - In that tab, click **Connect**, pick the ESP32's COM port, then click **Install** and confirm.
   - If no port appears, install the USB driver: **CP210x** or **CH340**, depending on the chip next to the USB socket.
   - If it hangs at "Connecting…", hold the **BOOT** button on the ESP32 for 2 seconds.
4. When it finishes, the card shows **ONLINE**. From now on, updates go over WiFi (**Install → Wirelessly**).

> **After installing, the flasher shows a live log that never stops.** That's normal: it's the ESP32 running. Once you see `Connected` and `IP Address: …`, it worked. Close the tab and unplug the USB if you like.

> **WiFi not connecting?** The ESP32 creates a hotspot called **Foxtel-Remote Setup**. Join it from your phone and enter your WiFi details.

## 7. Add it to Home Assistant

1. Go to **Settings → Devices & Services**. You should see **"Discovered: Foxtel Remote"**.
2. Click **Add** (older versions: **Configure**), then **Submit**, and pick a room (for example, Lounge).
3. Open the device. You'll see about 40 buttons: **Power, Up, Down, Select, Channel Up**, and so on.
4. Click **Press** on **Power**. The Foxtel box should respond.

The entities are named `button.foxtel_remote_power`, `button.foxtel_remote_channel_up`, and so on.

## 8. Make the remote dashboard (picture of the remote)

You get a picture of the remote, and tapping a button on the picture presses it for real. You need two files from the `Assets` folder: **foxtel_remote.png** and **my_foxtel_remote_card.yaml**.

### 8.0 Install card-mod (hides the grey card box)
1. Go to **Settings → Marketplace** (on HA 2026.10 or older: **HACS** in the sidebar).
2. Search for **card-mod**, open it, and click **Install** (or **Download**).
3. When it's finished, **refresh your browser** (Ctrl+F5).

Without card-mod, the remote picture sits in a grey box with a border. With it, the remote floats on the dashboard background.

### 8.1 Upload the remote picture
1. Install the **File editor** app: **Settings → Apps → App Store → File editor → Install → Start**. Turn on **Show in sidebar**.
2. Open **File editor** from the sidebar. Click the **folder icon** (top left).
3. If there's no folder called **www**, create it: click the **new folder** icon and type `www`. It must be at the top level, next to `configuration.yaml`.
4. Open the **www** folder. Click the **upload** icon (arrow pointing up) and choose `Assets\foxtel_remote.png`.
5. **Restart Home Assistant** if you just created the `www` folder: **Settings → ⋮ → Restart Home Assistant**. A brand-new `www` folder isn't picked up until a restart.
6. To check it worked, open `http://<your-HA-address>:8123/local/foxtel_remote.png` in your browser. You should see the remote.

### 8.2 Find your button entity names
1. Go to **Settings → Devices & Services → ESPHome → Foxtel Remote**.
2. In the **Controls** list, click the **name** of any button (for example the word **Power**, or its icon). **Don't click "Press"**, because that actually presses the button on the remote.
   A small window opens. Click the **⚙ cog** (top right of that window) and look at the **Entity ID** box.
   - It's usually `button.foxtel_remote_power`.
   - If you assigned the device to an area, the area may be added to the front, for example `button.tv_room_foxtel_remote_power`.
3. Note the part **before** `power`. That's your prefix.

### 8.3 Create the dashboard
1. Go to **Settings → Dashboards → + Add dashboard → New dashboard from scratch**.
2. Name it `My Foxtel Remote`, pick the icon `mdi:remote`, and click **Create**.
3. Open it from the sidebar and click the **✏️ pencil** (top right).
   - **Don't** click the **+** up beside the view tabs. That adds a whole new page ("View configuration"). If you open it by mistake, close it with ✕.
   - Click the **+ Add card** box in the **middle of the page**, inside the empty section.
   - Scroll to the bottom of the card list and choose **Manual**.
4. Open `Assets\my_foxtel_remote_card.yaml` in **Notepad**.
   - If your prefix from 8.2 is **not** `button.foxtel_remote_`, use **Edit → Replace** (Ctrl+H). Replace `button.foxtel_remote_` with your prefix and click **Replace All**.
5. Press **Ctrl+A** and **Ctrl+C**. In HA, delete the sample text in the Manual card, press **Ctrl+V**, and click **Save**, then **Done**.
6. Tap **Power** on the picture. The Foxtel box should respond.

The buttons are invisible circles placed over the picture, so nothing appears to highlight when you tap. That's intended.
   
## 8A. Optional: one-tap channel button (example: Fox Footy, channel 504)

The YAML includes a **Select Channel** button that types **5 → 0 → 4**, exactly as if you pressed the digits yourself. It shows up in HA like any other button, so you can put it on a dashboard, in a script or behind a voice command.

**To change the channel,** edit the end of `foxtel-remote.yaml`. Each digit is one `script.execute` line with that digit's two wire numbers:

| Digit | a, b | Digit | a, b |
|---|---|---|---|
| 0 | 6, 7 | 5 | 5, 7 |
| 1 | 4, 9 | 6 | 5, 6 |
| 2 | 4, 7 | 7 | 2, 9 |
| 3 | 4, 6 | 8 | 2, 7 |
| 4 | 5, 9 | 9 | 2, 6 |

For example, Fox Cricket on 501 would be `5,7` → `6,7` → `4,9`.

- Keep a `script.wait: press` line between digits.
- To add **more** channel buttons, copy the whole block and give each a different `name:`, such as `"Fox Cricket"`.
- After editing, click **Save**, then **Install → Wirelessly**.

## 9. Optional: Alexa / Google voice control

Alexa and Google can't press a "button" entity directly. Instead, you make a **Toggle helper** (a virtual on/off switch) that the voice assistant can control, plus an automation that presses the button when the switch changes.

You need **Home Assistant Cloud (Nabu Casa)** or another way of linking HA to Alexa/Google.

Use your own prefix from step 8.2 in the YAML below.

### 9.1 "Alexa, turn on/off Foxtel" → Power

1. **Make the switch:** **Settings → Devices & Services → Helpers → + Create helper → Toggle**. Name it `Foxtel` and click **Create**. It becomes `input_boolean.foxtel`.
2. **Make the automation:** **Settings → Automations & Scenes → + Create automation → Create new automation**, then **⋮ (top right) → Edit in YAML**. Delete what's there, paste this, and click **Save**:
   ```yaml
   alias: Foxtel power by voice
   triggers:
     - trigger: state
       entity_id: input_boolean.foxtel
   actions:
     - action: button.press
       target:
         entity_id: button.foxtel_remote_power
   mode: single
   ```
   This presses Power whenever the switch turns **on or off**, so both "turn on" and "turn off" work.

### 9.2 "Alexa, turn on Fox Footy" → channel 504

This uses the **Select Channel** button from section 8A.

1. **Make the switch:** **+ Create helper → Toggle**, named `Fox Footy`. It becomes `input_boolean.fox_footy`.
2. **Make the automation** the same way as 9.1, with this YAML:
   ```yaml
   alias: Fox Footy by voice
   triggers:
     - trigger: state
       entity_id: input_boolean.fox_footy
       to: "on"
   actions:
     - action: button.press
       target:
         entity_id: button.foxtel_remote_select_channel
     - action: input_boolean.turn_off
       target:
         entity_id: input_boolean.fox_footy
   mode: single
   ```
   The switch turns itself straight back off, so you can say "turn on Fox Footy" again next time.

### 9.3 Expose the switches to Alexa / Google

1. Go to **Settings → Voice assistants → Expose**.
2. Click **+ Expose entities**, tick **Foxtel** and **Fox Footy**, and choose **Alexa** and/or **Google Assistant**.
3. In the **Alexa app**, say "Alexa, discover devices" or tap **Devices → + → Add device → Other → Discover devices**.
4. Try it: **"Alexa, turn on Foxtel"**, then **"Alexa, turn on Fox Footy"**.

## Troubleshooting

| Symptom | Fix |
|---|---|
| Nothing happens on any button | Check that 3.3V reaches the remote and the batteries are out. Check that BUS links all ten pin 4s. |
| Some buttons work, others don't | One optocoupler is the wrong way round (dot = pin 1), or has a bad solder joint on its wire to the remote. |
| Buttons work, then stop working | Something pressed **AV** (W0 + W3), which locks the remote. Power-cycle the ESP32. AV is left out of the YAML on purpose. |
| Presses get missed | Increase `press_time` at the top of the YAML to `300ms`. |
| Device shows "Offline" in ESPHome | Check your WiFi details in Secrets, or join the "Foxtel-Remote Setup" hotspot. |

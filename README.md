# PAGDANDI – Smart Village Gateway (PoC)

A solar-powered, off-grid warning gateway built for uncontrolled rural road crossings under **Theme 02: Protecting Two-Wheeler Riders and Pedestrians**.

## Why We Built This
On rural highways, vehicles often enter village stretches, school gates, and markets at high speeds—and static signboards are easy to miss, especially around dusk. PAGDANDI pairs speed detection with a pedestrian crossing trigger upstream of the crossing so warnings escalate as risk rises (`Safe` / `Thank you`, `Slow Down` with speed digits hidden above 55 km/h so drivers don't race the board, and an urgent crossing stop alert) while logging speed, pedestrian status, and risk states.

## How It Works & How to Try It
- **ESP32 Firmware (`v0.3`):** Smooths speed readings (`GPIO 34`) with EMA filtering and hysteresis (`40 km/h` trigger / `37 km/h` reset), handles a debounced pedestrian button (`GPIO 18`) with an auto-reset timeout, updates an LED (`GPIO 2`), buzzer (`GPIO 25`), and 128x64 SSD1306 OLED (`SDA 21`, `SCL 22`), and prints `CSV_LOG` and `CSV_EVENT` lines over Serial.
- **Wokwi Simulation:** Open `wokwi-firmware/sketch.ino`, `diagram.json`, and `libraries.txt` in Wokwi (with `Adafruit GFX` and `Adafruit SSD1306`), hit play, turn the dial, and press the button to watch the states and Serial CSV logs change live.
- **Browser Simulator:** Open `simulation/PAGDANDI_PoC_Simulation.html` in any browser to test speed settings, the pedestrian button, driver slowing behavior, and live summary stats.

## Screenshots

### Wokwi Circuit & High-Risk CSV Logs
<img width="920" height="852" alt="image" src="https://github.com/user-attachments/assets/ed446e56-52b7-440e-aa1b-80f975b6eea9" />


### Interactive Crossing Simulator
<img width="1361" height="900" alt="image" src="https://github.com/user-attachments/assets/a5739ef4-dc21-46f6-9495-4a18ffa9f68b" />


## Cost, What's Tested & Honest Limits
- **Estimated Pilot Cost:** A full two-way, 4-post turnkey installation comes to around **₹1,10,000** (and roughly **₹78k–₹88k** per crossing at district scale, with about **₹2,500–₹4,000/year** in routine upkeep).
- **Where Things Stand:** The firmware logic, hysteresis, timeout safeguard, HTML simulator, and CSV output work as expected in simulation. Right now it uses simulated speed input rather than live 24 GHz radar, and real-world factors like heavy rain, glare, multi-lane sightlines, and actual driver yielding still need field testing in a matched-control pilot.

## Links & Team
- **Wokwi Project:** https://wokwi.com/projects/483708089552000001
- **Demo Video (<= 2 min):** `[https://drive.google.com/file/d/1yjwhnQMCBHG5Whpnw4Te3jiDusVX5FX-/view?usp=sharing]`
- **Docs & Deck:** `docs/PAGDANDI_Idea Submission.pptx`, `docs/PAGDANDI_PoC_Report.pdf`, `docs/PAGDANDI_Smart_Village_Gateway.pptx`
- **Team:** Atul Pandey
-  & Sanjana B Sajjan 

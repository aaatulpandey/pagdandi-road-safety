# PAGDANDI – Smart Village Gateway (PoC)

A solar-powered, off-grid **Smart Village Gateway** designed to slow speeding traffic and protect pedestrians and two-wheeler riders at uncontrolled rural road crossings[cite: 7].

---

## 1. Theme and Problem
** Theme:** Theme 02 – Protecting Two-Wheeler Riders and Pedestrians  


* **Rural fatality burden:** 71.5% of India's 1,84,769 road deaths in 2025 (1,32,085 lives) occurred in rural areas.
* **Vulnerable victims:** Two-wheeler riders (47.7%) and pedestrians (20.4%) together account for **68.1%** of all fatalities.
* **Primary driver:** Over-speeding drives **70.4%** of road deaths, and **66.5%** of crashes happen on straight stretches where National Highways (36.6% of deaths) and rural roads cut through settlements[cite: 7].

---

## 2. Clear Problem Definition
Vehicles on straight rural highways enter village settlements, school gates, and local markets at high speeds, putting pedestrians and two-wheeler riders at severe risk. Static speed signs are largely ignored—especially during afternoon-to-evening peak hours (3:00 PM–9:00 PM) when visibility drops—in a country where 71.5% of road deaths occur in rural areas and 70.4% involve over-speeding (MoRTH 2025). Meanwhile, local PWD engineers and traffic police lack hour-by-location speeding and crossing-conflict data to target patrols or traffic-calming measures where danger actually spikes[cite: 7].

---

## 3. Solution Overview
**PAGDANDI** is a solar-powered, trench-free roadside gateway installed 75–100 m upstream of uncontrolled village crossings. It fuses real-time vehicle speed sensing with a pedestrian-activated trigger to deliver context-aware LED and audible alerts, while logging speed and crossing events by location and hour of day for authorities[cite: 7].

---

## 4. What It Does and Who Uses It
### What It Does
* **Safe speed (≤ 40 km/h, no pedestrian):** Displays green `"Thank you"` / `"DRIVE CAREFULLY"` to reinforce compliant driving[cite: 5, 7].
* **Speeding (> 40 km/h, no pedestrian):** Flashes amber `"SLOW DOWN"` (suppressing extreme speed digits so drivers do not "race" the sign)[cite: 5, 7].
* **Pedestrian waiting + speeding:** Escalates to red flashing `"STOP PEOPLE CROSS"` with an audible alert, protected by an automatic timeout latch so a stuck button never locks the system in red mode[cite: 5, 7].
* **Conflict telemetry:** Logs timestamped events and CSV rows (`TIME,GATE_ID,SPEED_KMH,PEDESTRIAN,RISK_STATE`) for Location × Hour-of-Day danger heatmapping[cite: 5, 7].

### Who Uses It
* **Villagers, schoolchildren, and daily two-wheeler commuters** crossing fast rural roads[cite: 7].
* **State PWDs, NHAI / State Highway Authorities, District Road Safety Committees (DRSCs), and Gram Panchayats** deploying targeted patrols, lighting, or traffic calming[cite: 7].

*Honest Scope Boundary:* PAGDANDI does not solve helmetless riding, single-vehicle skids, or bad overtaking on open highways[cite: 7].

---

## 5. How It Works
The system runs a closed-loop finite state machine (FSM) on an **ESP32** microcontroller[cite: 5, 7]:
1. Reads incoming vehicle speed (modeled via an analog potentiometer in the Wokwi PoC; 24 GHz Doppler radar in field hardware)[cite: 5, 7].
2. Applies an **Exponential Moving Average (EMA)** filter (`alpha = 0.25`) to smooth sudden signal fluctuations and **hysteresis** (`40 km/h` trigger / `37 km/h` reset) to prevent warning flicker[cite: 5].
3. Monitors a **debounced pedestrian push-button** (`50 ms` debounce) with an automatic **15–20 s timeout reset**[cite: 5, 7].
4. Evaluates four risk states (`NORMAL`, `PEDESTRIAN`, `OVERSPEED`, `HIGH_RISK`) and drives the LED warning pattern, piezo buzzer cadence, and display output[cite: 5].
5. Prints structured event blocks and periodic CSV telemetry over Serial (`115200 baud`)[cite: 5].

---

## 6. Approach, Architecture, Components or Circuit
### Virtual PoC Wiring (Wokwi ESP32)
* **ESP32 DevKit** (Main controller)
* **Potentiometer (Speed Simulator):** `SIG` → `GPIO 34`, `VCC` → `3V3`, `GND` → `GND` (maps `0–4095` ADC to `0–100 km/h`)
* **Pushbutton (Pedestrian Trigger):** One leg → `GPIO 18` (`INPUT_PULLUP`), other leg → `GND`
* **Status LED:** `GPIO 2` → resistor → `GND`
* **Piezo Buzzer:** `+` → `GPIO 25`, `-` → `GND`
* **SSD1306 OLED (128×64, I2C `0x3C`):** `SDA` → `GPIO 21`, `SCL` → `GPIO 22`, `VCC` → `3V3`, `GND` → `GND`[cite: 5]

*(In full field hardware: 2× 24 GHz Doppler radar modules, 2× auto-dimming P10 LED boards with IRC Type IV/XI retro-reflective borders, 2× IP65 piezo pedestrian posts linked via 865–867 MHz sub-GHz RF, 50 W solar + 12.8 V LiFePO4 batteries, 4G/GNSS hourly sync, and anti-theft cages[cite: 7].)*

---

## 7. Setup and Run
This PoC runs completely in the browser using **Wokwi ESP32**—no physical hardware required.

---

## 8. Steps to Run the Software / Build the Virtual Circuit
1. Open a new ESP32 project at [https://wokwi.com/projects/new/esp32](https://wokwi.com/projects/new/esp32)[cite: 5].
2. Add the virtual components listed in **Section 6** and wire them to the matching GPIO pins[cite: 5].
3. Open **Library Manager** and install:
   * `Adafruit GFX Library`
   * `Adafruit SSD1306`
4. Paste the contents of `sketch.ino` (Firmware `v0.3`) into the editor.
5. Click **Start Simulation** and open the **Serial Monitor** (`115200 baud`).
6. Rotate the potentiometer past `40 km/h` to test `OVERSPEED`, click the pushbutton to test `PEDESTRIAN` and `HIGH_RISK`, and observe the automatic timeout reset and `CSV_EVENT` / `CSV_LOG` output[cite: 5].

---

## 9. Data or Components
* **Virtual PoC Simulation:** Uses live interactive inputs in Wokwi plus a simulated peak-hour clock starting at `18:25` (`+1 sim min/sec`) to generate structured telemetry rows (`TYPE,TIME,GATE_ID,SPEED_KMH,PEDESTRIAN,RISK_STATE`).
* **Reference Data:** National fatality and crash statistics sourced from **MoRTH Road Accidents in India 2025** and impact-speed fatality curves from the **AAA Foundation for Traffic Safety**[cite: 7].

---

## 10. Datasets / Components List with Cost
### Virtual PoC (Zero Cost)
| Component | Qty | Cost |
| :--- | :---: | :---: |
| ESP32, Potentiometer, Pushbutton, LED, Resistor, Buzzer, SSD1306 OLED (Wokwi) | 1 set | ₹0 (Simulated) |

### Full Two-Way Turnkey Pilot BOM (4 Posts Installed)
| Subsystem | Pilot Cost (₹) |
| :--- | :---: |
| 2× 24 GHz Radar + 2× P10 LED & Reflective Border | ₹20,000 |
| 2× IP65 Ped Buttons/Presence + 2× 110 dB Sirens | ₹5,000 |
| 4× ESP32, 4G/GNSS, 4× 865 MHz RF Modules | ₹9,500 |
| 2× 50W Solar + 2× 24Ah LiFePO4 + 2× 5W Mini Packs | ₹19,000 |
| 2× 4.5m GI Poles, 2× Bollards, 4× IP65 Enclosures | ₹27,000 |
| Anti-Theft Kit (Shear Bolts, Cages, Reed Switches) | ₹4,500 |
| Civil Footings (4× M20), Earthing, Labor & ~9% Buffer | ₹25,000 |
| **Total Turnkey Installed Pilot (4 Posts)** | **₹1,10,000** |
| **District Scale Target (per crossing)** | **₹78,000 – ₹88,000** |
| **Estimated Annual OpEx (IoT SIM + panel cleaning)** | **₹2,500 – ₹4,000/yr**[cite: 7] |

---

## 11. Results
In the Wokwi virtual PoC (`v0.3`), all core embedded logic works reliably:
* **EMA smoothing & hysteresis** prevent rapid flicker around the `40 km/h` speed threshold.
* **All 4 risk states** transition cleanly on the SSD1306 OLED, LED blinker, and buzzer.
* **Button debounce + auto-timeout** reliably activates and clears pedestrian requests.
* **Structured CSV telemetry** logs speed, pedestrian state, simulated time, and risk state cleanly for downstream dashboarding[cite: 5].

---

## 12. Tests, Conditions, Numbers and Where It Fails
### Test Conditions & Observed Outputs
| Test Case | Input Condition | Expected & Observed Output |
| :--- | :--- | :--- |
| Normal Approach | Speed `≤ 40 km/h`, Button `OFF` | `NORMAL` — LED OFF, Buzzer OFF, OLED: `DRIVE CAREFULLY` |
| Pedestrian Only | Speed `≤ 40 km/h`, Button `ON` | `PEDESTRIAN` — LED slow blink (`1000 ms`), OLED: `PEDESTRIAN AHEAD` |
| Over-Speeding | Speed `> 40 km/h`, Button `OFF` | `OVERSPEED` — LED blink (`400 ms`), 1 beep/s (`1400 Hz`), OLED: `SLOW DOWN` |
| High-Risk Conflict | Speed `> 40 km/h`, Button `ON` | `HIGH_RISK` — LED rapid blink (`150 ms`), 2 beeps/s (`2200 Hz`), OLED: `STOP PEOPLE CROSS` |
| Hysteresis Reset | Speed drops from `45` → `38` → `36 km/h` | Stays in `OVERSPEED` at `38 km/h`; resets cleanly at `≤ 37 km/h` |
| Stuck-Button Timeout | Button pressed, left idle for `15 s` | Automatically clears `pedestrianWaiting` to `NONE`[cite: 5] |

### Where It Fails (Honest Limitations & Planned Mitigations)
* **Simulated speed input:** Wokwi uses a potentiometer rather than real 24 GHz Doppler radar; real-world monsoon rain clutter and departing opposite-lane vehicles require 3-sample Doppler filtering[cite: 7].
* **Multi-lane occlusion & night glare:** Large trucks can momentarily block radar line-of-sight on wide highways; night LED brightness requires an ambient LDR auto-dimmer[cite: 7].
* **Missed button presses & vandalism:** Relying only on a push-button misses villagers who forget to press it (mitigated in field units by optional 24 GHz pedestrian presence sensing); theft/vandalism is mitigated via 4.5 m cages, shear bolts, and reed-switch tamper SMS alerts[cite: 7].
* **Unvalidated field yielding:** US RRFB yielding numbers (80%–96%) are deliberately excluded; real Indian village impact must be verified via an **8-week matched-control (BACI) pilot** (targeting `≥ 6 km/h` V85 drop and `≥ 15 pp` yielding gain)[cite: 7].

---

## Demo & Pitch Links
* **Wokwi Simulation:** `[Paste Wokwi Project Link]`
* **Demo Video (≤ 2 min):** `[Paste Video Link]`
* **Pitch Deck:** `PAGDANDI_Smart_Village_Gateway.pptx`[cite: 6, 7]

## Team
* **Atul Pandey** (Indian Institute of Technology (IIT) Patna) — Concept, system architecture, firmware PoC, and presentation deck[cite: 7].

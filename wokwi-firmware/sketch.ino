#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ==========================================
// PAGDANDI - SMART VILLAGE GATEWAY
// Firmware Version: 0.3
// ==========================================

constexpr const char* GATE_ID = "PAGDANDI_GATE_01";

// ---------- PIN CONFIGURATION ----------
constexpr uint8_t BUTTON_PIN = 18;
constexpr uint8_t LED_PIN = 2;
constexpr uint8_t SPEED_PIN = 34;
constexpr uint8_t BUZZER_PIN = 25;

constexpr uint8_t OLED_SDA = 21;
constexpr uint8_t OLED_SCL = 22;

// ---------- OLED CONFIGURATION ----------
constexpr uint8_t SCREEN_WIDTH = 128;
constexpr uint8_t SCREEN_HEIGHT = 64;
constexpr uint8_t OLED_ADDRESS = 0x3C;

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// ---------- SPEED CONFIGURATION ----------
constexpr int SPEED_LIMIT = 40;
constexpr int SPEED_RESET_LIMIT = 37;

constexpr int ADC_MAX_VALUE = 4095;
constexpr int MAX_SIMULATED_SPEED = 100;

// Exponential moving average filter
constexpr float SPEED_FILTER_ALPHA = 0.25f;

float filteredADC = 0;
int vehicleSpeed = 0;
bool overspeedActive = false;

// ---------- BUTTON & TIMEOUT CONFIGURATION ----------
constexpr unsigned long DEBOUNCE_MS = 50;
constexpr unsigned long PEDESTRIAN_TIMEOUT_MS = 15000; // 15s auto-reset

bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;
bool pedestrianWaiting = false;

unsigned long lastDebounceTime = 0;
unsigned long pedestrianExpiresAt = 0;

// ---------- TIMING ----------
constexpr unsigned long DISPLAY_INTERVAL = 250;
constexpr unsigned long SERIAL_INTERVAL = 1000;

unsigned long lastDisplayUpdate = 0;
unsigned long lastSerialUpdate = 0;

// Simulated peak-hour clock for demo logs (starts at 18:25)
constexpr unsigned long SIM_START_HOUR = 18;
constexpr unsigned long SIM_START_MIN  = 25;

// ---------- RISK STATES ----------
enum RiskState {
  NORMAL,
  PEDESTRIAN,
  OVERSPEED,
  HIGH_RISK
};

RiskState currentState = NORMAL;
RiskState previousState = HIGH_RISK;

// ---------- HELPERS ----------
const char* getStateName(RiskState state) {
  switch (state) {
    case NORMAL:     return "NORMAL";
    case PEDESTRIAN: return "PEDESTRIAN";
    case OVERSPEED:  return "OVERSPEED";
    case HIGH_RISK:  return "HIGH_RISK";
    default:         return "UNKNOWN";
  }
}

const char* getWarningMessage(RiskState state) {
  switch (state) {
    case NORMAL:     return "DRIVE CAREFULLY";
    case PEDESTRIAN: return "PEDESTRIAN AHEAD";
    case OVERSPEED:  return "SLOW DOWN";
    case HIGH_RISK:  return "STOP PEOPLE CROSS";
    default:         return "SYSTEM CHECK";
  }
}

void getSimulatedTime(char* buf, size_t len) {
  unsigned long totalMinutes =
    (SIM_START_HOUR * 60UL) + SIM_START_MIN + (millis() / 1000UL); // +1 sim min/sec
  uint8_t hh = (totalMinutes / 60UL) % 24U;
  uint8_t mm = totalMinutes % 60UL;
  snprintf(buf, len, "%02u:%02u", hh, mm);
}

void printCsvRow(const char* prefix) {
  char timeStr[6];
  getSimulatedTime(timeStr, sizeof(timeStr));

  Serial.print(prefix);
  Serial.print(",");
  Serial.print(timeStr);
  Serial.print(",");
  Serial.print(GATE_ID);
  Serial.print(",");
  Serial.print(vehicleSpeed);
  Serial.print(",");
  Serial.print(pedestrianWaiting ? "WAITING" : "NONE");
  Serial.print(",");
  Serial.println(getStateName(currentState));
}

// ---------- BUTTON HANDLING ----------
void updatePedestrianButton() {
  unsigned long now = millis();
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastButtonReading) {
    lastDebounceTime = now;
  }

  if (now - lastDebounceTime >= DEBOUNCE_MS) {
    if (reading != stableButtonState) {
      stableButtonState = reading;

      if (stableButtonState == LOW) {
        pedestrianWaiting = !pedestrianWaiting;
        if (pedestrianWaiting) {
          pedestrianExpiresAt = now + PEDESTRIAN_TIMEOUT_MS;
          Serial.println("[EVENT] PEDESTRIAN REQUEST ACTIVATED (15s timeout)");
        } else {
          pedestrianExpiresAt = 0;
          Serial.println("[EVENT] PEDESTRIAN REQUEST CLEARED");
        }
      }
    }
  }

  // Auto-clear after timeout to prevent stuck/forgotten alerts
  if (pedestrianWaiting && pedestrianExpiresAt > 0 && now >= pedestrianExpiresAt) {
    pedestrianWaiting = false;
    pedestrianExpiresAt = 0;
    Serial.println("[EVENT] PEDESTRIAN REQUEST AUTO-EXPIRED");
  }

  lastButtonReading = reading;
}

// ---------- SPEED READING ----------
void updateVehicleSpeed() {
  int rawADC = analogRead(SPEED_PIN);

  filteredADC =
    (SPEED_FILTER_ALPHA * rawADC) +
    ((1.0f - SPEED_FILTER_ALPHA) * filteredADC);

  int stableADC = constrain(
    (int)(filteredADC + 0.5f),
    0,
    ADC_MAX_VALUE
  );

  vehicleSpeed = map(
    stableADC,
    0,
    ADC_MAX_VALUE,
    0,
    MAX_SIMULATED_SPEED
  );

  if (!overspeedActive && vehicleSpeed > SPEED_LIMIT) {
    overspeedActive = true;
  }

  if (overspeedActive && vehicleSpeed <= SPEED_RESET_LIMIT) {
    overspeedActive = false;
  }
}

// ---------- RISK ASSESSMENT ----------
RiskState calculateRisk() {
  if (overspeedActive && pedestrianWaiting) return HIGH_RISK;
  if (overspeedActive)                      return OVERSPEED;
  if (pedestrianWaiting)                    return PEDESTRIAN;
  return NORMAL;
}

// ---------- LED WARNING PATTERN ----------
void updateLED() {
  static unsigned long lastLEDChange = 0;
  static bool ledState = false;

  unsigned long interval = 0;

  switch (currentState) {
    case NORMAL:
      digitalWrite(LED_PIN, LOW);
      ledState = false;
      return;
    case PEDESTRIAN:
      interval = 1000;
      break;
    case OVERSPEED:
      interval = 400;
      break;
    case HIGH_RISK:
      interval = 150;
      break;
  }

  if (millis() - lastLEDChange >= interval) {
    lastLEDChange = millis();
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
  }
}

// ---------- BUZZER WARNING PATTERN ----------
void updateBuzzer() {
  static bool buzzerOn = false;
  static unsigned long lastBuzzerChange = 0;

  unsigned long now = millis();
  unsigned long elapsed = now - lastBuzzerChange;
  bool shouldBeOn = false;
  unsigned int frequency = 1500;

  if (currentState == OVERSPEED) {
    shouldBeOn = (elapsed < 180);
    frequency = 1400;
    if (elapsed >= 1000) {
      lastBuzzerChange += 1000;
    }
  } else if (currentState == HIGH_RISK) {
    shouldBeOn = (elapsed < 150) || (elapsed >= 300 && elapsed < 450);
    frequency = 2200;
    if (elapsed >= 1000) {
      lastBuzzerChange += 1000;
    }
  } else {
    shouldBeOn = false;
    lastBuzzerChange = now;
  }

  if (shouldBeOn != buzzerOn) {
    buzzerOn = shouldBeOn;
    if (buzzerOn) {
      tone(BUZZER_PIN, frequency);
    } else {
      noTone(BUZZER_PIN);
    }
  }
}

// ---------- OLED DISPLAY ----------
void updateDisplay() {
  if (millis() - lastDisplayUpdate < DISPLAY_INTERVAL) {
    return;
  }
  lastDisplayUpdate = millis();

  char timeStr[6];
  getSimulatedTime(timeStr, sizeof(timeStr));

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("PAGDANDI ");
  display.print(timeStr);

  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 17);
  display.print("Speed: ");
  display.print(vehicleSpeed);
  display.println(" km/h");

  display.setCursor(0, 28);
  display.print("Pedestrian: ");
  display.println(pedestrianWaiting ? "WAITING" : "NONE");

  display.drawLine(0, 39, 127, 39, SSD1306_WHITE);

  display.setCursor(0, 44);
  display.print("Risk: ");
  display.println(getStateName(currentState));

  display.setCursor(0, 55);
  display.println(getWarningMessage(currentState));

  display.display();
}

// ---------- EVENT LOGGING ----------
void logStateChange() {
  if (currentState != previousState) {
    Serial.println();
    Serial.println("========== PAGDANDI EVENT ==========");
    Serial.print("Risk State: ");
    Serial.println(getStateName(currentState));
    Serial.print("Vehicle Speed: ");
    Serial.print(vehicleSpeed);
    Serial.println(" km/h");
    Serial.print("Pedestrian: ");
    Serial.println(pedestrianWaiting ? "WAITING" : "NONE");
    Serial.print("Warning: ");
    Serial.println(getWarningMessage(currentState));
    printCsvRow("CSV_EVENT");
    Serial.println("===================================");
    previousState = currentState;
  }
}

// ---------- PERIODIC TELEMETRY ----------
void updateSerialMonitor() {
  if (millis() - lastSerialUpdate < SERIAL_INTERVAL) {
    return;
  }
  lastSerialUpdate = millis();

  printCsvRow("CSV_LOG");
}

// ==========================================
// SETUP
// ==========================================
void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);

  analogReadResolution(12);
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("[ERROR] OLED INITIALIZATION FAILED");
    while (true) {
      delay(100);
    }
  }

  filteredADC = analogRead(SPEED_PIN);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println("PAGDANDI V0.3");
  display.println("System Initializing...");
  display.display();

  Serial.println();
  Serial.println("==================================");
  Serial.println(" PAGDANDI ROAD SAFETY SYSTEM");
  Serial.println(" Firmware Version: 0.3");
  Serial.println("==================================");
  Serial.println("TYPE,TIME,GATE_ID,SPEED_KMH,PEDESTRIAN,RISK_STATE");
  Serial.println("SYSTEM READY");

  previousState = HIGH_RISK;
}

// ==========================================
// MAIN LOOP
// ==========================================
void loop() {
  updatePedestrianButton();
  updateVehicleSpeed();
  currentState = calculateRisk();
  logStateChange();
  updateLED();
  updateBuzzer();
  updateDisplay();
  updateSerialMonitor();
}

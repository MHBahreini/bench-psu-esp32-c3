#include <Wire.h>
#include <Adafruit_INA219.h>

// ============================================================================
// Hardware Configuration (Verify on ESP32-C3 Super Mini before external load)
// ============================================================================
static const int PIN_I2C_SDA       = -1; // TODO: Set verified GPIO
static const int PIN_I2C_SCL       = -1; // TODO: Set verified GPIO
static const int PIN_ADC_CUTOFF    = -1; // TODO: Set ADC1-compatible GPIO
static const int PIN_RESET_BTN     = -1; // TODO: Set reset switch GPIO
static const int PIN_TRIP_CUTOFF   = -1; // TODO: Set MOSFET cutoff drive GPIO
static const int PIN_P_FET_ENABLE  = -1; // TODO: Set P-Channel stage control GPIO

static const uint8_t INA219_ADDR = 0x40;

// ============================================================================
// Timing & Filtering Parameters
// ============================================================================
static const unsigned long TELEMETRY_INTERVAL_MS = 250;
static const unsigned long DEBOUNCE_MS           = 50;
static const uint8_t         AVG_SAMPLES         = 16;

// ============================================================================
// Runtime State
// ============================================================================
Adafruit_INA219 ina219(INA219_ADDR);

bool inaAvailable = false;
bool tripLatched  = false;

unsigned long lastTelemetryMs = 0;
unsigned long lastBtnChangeMs = 0;
int lastBtnState = HIGH;

float busVoltageBuf[AVG_SAMPLES] = {0};
float currentMaBuf[AVG_SAMPLES]  = {0};
uint8_t sampleIndex = 0;
bool bufferFilled = false;

// ============================================================================
// Helper Functions
// ============================================================================
float computeAverage(const float* buf, uint8_t count) {
  float sum = 0.0f;
  for (uint8_t i = 0; i < count; i++) {
    sum += buf[i];
  }
  return (count > 0) ? (sum / count) : 0.0f;
}

int readAveragedAdc(int pin, uint8_t samples = 16) {
  if (pin < 0) return -1;
  long acc = 0;
  for (uint8_t i = 0; i < samples; i++) {
    acc += analogRead(pin);
  }
  return static_cast<int>(acc / samples);
}

void triggerProtection(const char* reason) {
  tripLatched = true;
  if (PIN_TRIP_CUTOFF >= 0) {
    digitalWrite(PIN_TRIP_CUTOFF, LOW); // TODO: Confirm active polarity
  }
  Serial.print("[TRIP] ");
  Serial.println(reason);
}

void clearProtection() {
  tripLatched = false;
  if (PIN_TRIP_CUTOFF >= 0) {
    digitalWrite(PIN_TRIP_CUTOFF, HIGH); // TODO: Confirm active polarity
  }
  Serial.println("[RESET] Protection cleared");
}

void handleResetButton() {
  if (PIN_RESET_BTN < 0) return;

  int reading = digitalRead(PIN_RESET_BTN);
  if (reading != lastBtnState) {
    lastBtnChangeMs = millis();
    lastBtnState = reading;
  }

  if ((millis() - lastBtnChangeMs) > DEBOUNCE_MS) {
    if (reading == LOW && tripLatched) {
      clearProtection();
    }
  }
}

void sampleSensors(float& avgBusV, float& avgCurrentMa) {
  if (inaAvailable) {
    float shuntMv = ina219.getShuntVoltage_mV();
    float busV    = ina219.getBusVoltage_V();
    float currMa  = ina219.getCurrent_mA();
    (void)shuntMv; // Kept for future calibration logging

    busVoltageBuf[sampleIndex] = busV;
    currentMaBuf[sampleIndex]  = currMa;
    sampleIndex = (sampleIndex + 1) % AVG_SAMPLES;
    if (sampleIndex == 0) bufferFilled = true;
  }

  uint8_t count = bufferFilled ? AVG_SAMPLES : (sampleIndex > 0 ? sampleIndex : 1);
  avgBusV      = inaAvailable ? computeAverage(busVoltageBuf, count) : 0.0f;
  avgCurrentMa = inaAvailable ? computeAverage(currentMaBuf, count)  : 0.0f;
}

void printTelemetry(float busV, float currentMa, int cutoffRaw) {
  Serial.print("V_bus=");
  Serial.print(busV, 2);
  Serial.print("V | I_load=");
  Serial.print(currentMa, 1);
  Serial.print("mA | ADC_set=");
  Serial.print(cutoffRaw);
  Serial.print(" | TRIP=");
  Serial.println(tripLatched ? "LATCHED" : "OK");
}

// ============================================================================
// Setup & Main Loop
// ============================================================================
void setup() {
  Serial.begin(115200);
  delay(300);

  if (PIN_I2C_SDA >= 0 && PIN_I2C_SCL >= 0) {
    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  } else {
    Wire.begin();
  }

  if (PIN_RESET_BTN >= 0) {
    pinMode(PIN_RESET_BTN, INPUT_PULLUP);
  }
  if (PIN_TRIP_CUTOFF >= 0) {
    pinMode(PIN_TRIP_CUTOFF, OUTPUT);
    digitalWrite(PIN_TRIP_CUTOFF, HIGH); // TODO: Match hardware enable state
  }
  if (PIN_P_FET_ENABLE >= 0) {
    pinMode(PIN_P_FET_ENABLE, OUTPUT);
    digitalWrite(PIN_P_FET_ENABLE, HIGH); // TODO: Match P-FET driver logic
  }

  inaAvailable = ina219.begin();
  if (!inaAvailable) {
    Serial.println("[WARN] INA219 not detected; running in telemetry-stub mode");
  }

  Serial.println("[INIT] bench-psu-esp32-c3 firmware ready");
}

void loop() {
  handleResetButton();

  unsigned long now = millis();
  if (now - lastTelemetryMs >= TELEMETRY_INTERVAL_MS) {
    lastTelemetryMs = now;

    float avgV = 0.0f;
    float avgI = 0.0f;
    sampleSensors(avgV, avgI);

    int cutoffRaw = readAveragedAdc(PIN_ADC_CUTOFF, AVG_SAMPLES);

    // TODO: Convert ADC threshold & add software overcurrent trip once calibrated
    // if (!tripLatched && avgI > thresholdMa) { triggerProtection("Overcurrent"); }

    printTelemetry(avgV, avgI, cutoffRaw);
  }
}

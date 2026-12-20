/*
 * ============================================================================
 * پروژه: منبع تغذیه متغیر رومیزی (DIY Variable Bench Power Supply)
 * نسخه کد: v1.2
 * تاریخ آخرین به‌روزرسانی: 2026-12
 *
 * محدوده کاری:
 *   - ولتاژ خروجی: 0 تا 24 ولت DC
 *   - محدوده سقف جریان قابل تنظیم: 20mA تا 3000mA (3.00A)
 *
 * قطعات اصلی استفاده شده:
 *   - میکروکنترلر: ESP32-C3 SuperMini
 *   - سنسور جریان و ولتاژ: INA219 (ارتباط I2C)
 *   - نمایشگرها: دو عدد ماژول سون‌سگمنت 4 رقمی HW-069 (درایور TM1637)
 *   - مبدل کاهنده: ماژول باک 4016 (تغذیه شونده از ترانس ~28V + یکسوساز و خازن صافی)
 *   - قطع‌کن الکترونیکی جریان: ماژول دوبل ماسفت (کنترل از طریق GPIO 10)
 *   - حفاظت پلاریته معکوس: ماسفت کانال P (IRF9540 / 4905) + مقاومت 10kΩ + زنر 12V
 *   - تنظیم سقف جریان: پتانسیومتر 10kΩ بین 3.3V و GND + خازن 100nF به GND روی GPIO 4
 *   - کلید ریست خطا: پوش‌باتن لحظه‌ای به GND روی GPIO 2
 *
 * نقشه پایه‌های ESP32-C3 SuperMini:
 *   - GPIO 0 : I2C SDA (INA219)
 *   - GPIO 1 : I2C SCL (INA219)
 *   - GPIO 2 : کلید ریست خطا (INPUT_PULLUP، فعال با LOW)
 *   - GPIO 3 : CLK نمایشگر ولتاژ (TM1637)
 *   - GPIO 7 : DIO نمایشگر ولتاژ (TM1637)
 *   - GPIO 5 : CLK نمایشگر جریان (TM1637)
 *   - GPIO 6 : DIO نمایشگر جریان (TM1637)
 *   - GPIO 4 : ورودی آنالوگ پتانسیومتر سقف جریان (ADC1)
 *   - GPIO 10: فرمان قطع/وصل ماژول دوبل ماسفت (HIGH = وصل، LOW = قطع)
 *
 * تاریخچه نسخه‌ها:
 *   - v1.0: ساختار پایه خواندن INA219، نمایش ولتاژ/جریان، محدودکننده جریان و ریست
 *   - v1.1: افزودن هدر مستندات قطعات، توان اسمی و نسخه
 *   - v1.2: نمایش ساده و کامل چهاررقمی جریان به میلی‌آمپر (مثلاً 1473 -> 1473)
 * ============================================================================
 */

#include <Wire.h>
#include <Adafruit_INA219.h>
#include <TM1637Display.h>

// پین‌های I2C برای INA219 روی ESP32-C3 SuperMini
#define I2C_SDA 0
#define I2C_SCL 1

// کلید ریست خطا (اتصال لحظه‌ای به GND باعث ریست خطا می‌شود)
#define RESET_BTN_PIN 2

// نمایشگر اول (ولتاژ) - HW-069
#define VOLT_CLK 3
#define VOLT_DIO 7

// نمایشگر دوم (جریان و سقف جریان) - HW-069
#define CURR_CLK 5
#define CURR_DIO 6

// پتانسیومتر تنظیم سقف جریان (10k بین 3.3V و GND، وسط به GPIO 4 + خازن 100nF به GND)
#define POT_PIN 4

// فرمان ماژول دوبل ماسفت (HIGH = وصل خروجی، LOW = قطع خروجی)
#define MOSFET_CTRL_PIN 10

// محدوده سقف جریان قابل تنظیم با پتانسیومتر (میلی‌آمپر)
const float MIN_CURRENT_LIMIT_MA = 20.0;
const float MAX_CURRENT_LIMIT_MA = 3000.0;

// ناحیه خنثی (Deadband) برای جلوگیری از لرزش جریان ست‌شده بر اثر نویز ADC/پتانسیومتر
const float POT_DEADBAND_MA = 25.0;

// ضریب کالیبراسیون جریان در صورت نیاز (1.0 یعنی بدون تغییر)
const float CURRENT_CAL_FACTOR = 1.0;

// روشنایی نمایشگرها (0 تا 7)
const uint8_t BRIGHTNESS = 2;

// بازه به‌روزرسانی نمایشگرها
const unsigned long UPDATE_INTERVAL = 200;
unsigned long lastUpdate = 0;

// مدت زمان نمایش سقف جریان روی نمایشگر بعد از چرخاندن واقعی ولوم (میلی‌ثانیه)
const unsigned long LIMIT_SHOW_DURATION = 3000;
unsigned long lastPotChangeTime = 0;
bool showLimitNow = false;

float activeLimit_mA = 500.0;
float lastStableLimit_mA = 500.0;
float filteredAdc = -1.0;
int lastRawAdc = 0;

Adafruit_INA219 ina219;
TM1637Display voltDisplay(VOLT_CLK, VOLT_DIO);
TM1637Display currDisplay(CURR_CLK, CURR_DIO);

bool shortCircuitFault = false;

void setOutputEnabled(bool enabled) {
  digitalWrite(MOSFET_CTRL_PIN, enabled ? HIGH : LOW);
}

void showFaultMessage() {
  uint8_t errSegs[] = {
    0,
    SEG_A | SEG_D | SEG_E | SEG_F | SEG_G, // E
    SEG_E | SEG_G,                         // r
    SEG_E | SEG_G                          // r
  };
  currDisplay.setSegments(errSegs);
}

// خواندن سقف جریان از پتانسیومتر با میانگین‌گیری و فیلتر نرم‌کننده EMA
float readRawCurrentLimit_mA() {
  const int ADC_SAMPLES = 32;
  long sumRaw = 0;
  for (int i = 0; i < ADC_SAMPLES; i++) {
    sumRaw += analogRead(POT_PIN);
  }
  float currentAvg = (float)sumRaw / ADC_SAMPLES;

  if (filteredAdc < 0.0f) {
    filteredAdc = currentAvg;
  } else {
    filteredAdc = (0.15f * currentAvg) + (0.85f * filteredAdc);
  }

  lastRawAdc = (int)round(filteredAdc);
  float ratio = constrain(1.0f - (filteredAdc / 4095.0f), 0.0f, 1.0f);
  return MIN_CURRENT_LIMIT_MA + ratio * (MAX_CURRENT_LIMIT_MA - MIN_CURRENT_LIMIT_MA);
}

void showVoltage(float voltage_V) {
  if (voltage_V < 0) voltage_V = 0;

  int scaled;
  uint8_t dots;

  if (voltage_V < 100.0) {
    scaled = (int)round(voltage_V * 100.0);
    if (scaled > 9999) scaled = 9999;
    dots = 0b01000000;
  } else {
    scaled = (int)round(voltage_V * 10.0);
    if (scaled > 9999) scaled = 9999;
    dots = 0b00100000;
  }

  voltDisplay.showNumberDecEx(scaled, dots, true);
}

void showCurrentOrLimit(float current_mA) {
  unsigned long now = millis();

  if (showLimitNow && (now - lastPotChangeTime < LIMIT_SHOW_DURATION)) {
    int limInt = (int)round(activeLimit_mA);
    if (limInt < 0) limInt = 0;
    if (limInt > 9999) limInt = 9999;
    currDisplay.showNumberDec(limInt, false, 4, 0);
    return;
  }
  showLimitNow = false;

  if (fabs(current_mA) < 1.5 || current_mA < 0.0) {
    current_mA = 0.0;
  }

  int ma_int = (int)round(current_mA);
  if (ma_int < 0) ma_int = 0;
  if (ma_int > 9999) ma_int = 9999;

  // نمایش ساده و کامل چهاررقمی به میلی‌آمپر (مثلاً 1473 -> 1473)
  currDisplay.showNumberDec(ma_int, false, 4, 0);
}

void setup() {
  Serial.begin(115200);
  delay(200);

  pinMode(MOSFET_CTRL_PIN, OUTPUT);
  setOutputEnabled(false); // ابتدا در حالت امن قطع باشد

  pinMode(RESET_BTN_PIN, INPUT_PULLUP);

  analogReadResolution(12); // دقت 12 بیتی (0..4095)
  analogSetPinAttenuation(POT_PIN, ADC_11db); // بازه کامل تا حدود 3.3V روی GPIO 4

  Wire.begin(I2C_SDA, I2C_SCL);

  voltDisplay.setBrightness(BRIGHTNESS);
  currDisplay.setBrightness(BRIGHTNESS);
  voltDisplay.showNumberDec(0, true);
  currDisplay.showNumberDec(0, true);

  if (!ina219.begin()) {
    Serial.println("خطا: ماژول INA219 پیدا نشد!");
    uint8_t errMsg[] = { SEG_A | SEG_D | SEG_E | SEG_F | SEG_G, SEG_E | SEG_G, SEG_E | SEG_G, 0 };
    voltDisplay.setSegments(errMsg);
    currDisplay.setSegments(errMsg);
    while (1) {
      delay(1000);
    }
  }

  activeLimit_mA = readRawCurrentLimit_mA();
  lastStableLimit_mA = activeLimit_mA;
  setOutputEnabled(true);
  Serial.println("سیستم آماده است؛ سقف جریان با پتانسیومتر روی GPIO 4 قابل تنظیم است.");
}

void loop() {
  unsigned long now = millis();

  // 1. بررسی تغییرات واقعی ولوم پتانسیومتر با اعمال Deadband و فیلتر EMA
  float measuredPotLimit_mA = readRawCurrentLimit_mA();
  if (fabs(measuredPotLimit_mA - lastStableLimit_mA) >= POT_DEADBAND_MA) {
    lastStableLimit_mA = measuredPotLimit_mA;
    activeLimit_mA = measuredPotLimit_mA;
    lastPotChangeTime = now;
    showLimitNow = true;
  }

  // 2. بررسی سریع جریان لحظه‌ای برای حفاظت اضافه‌جریان
  float i1 = ina219.getCurrent_mA() * CURRENT_CAL_FACTOR;
  float i2 = ina219.getCurrent_mA() * CURRENT_CAL_FACTOR;
  float fastCurrent_mA = (i1 + i2) * 0.5f;

  if (!shortCircuitFault && fastCurrent_mA > activeLimit_mA) {
    setOutputEnabled(false);
    shortCircuitFault = true;
    showFaultMessage();
    Serial.print("خطا! جریان (");
    Serial.print(fastCurrent_mA, 1);
    Serial.print(" mA) از سقف تنظیم‌شده (");
    Serial.print(activeLimit_mA, 1);
    Serial.println(" mA) گذشت!");
  }

  // 3. بررسی دکمه ریست روی GPIO 2
  if (shortCircuitFault && digitalRead(RESET_BTN_PIN) == LOW) {
    delay(50);
    if (digitalRead(RESET_BTN_PIN) == LOW) {
      shortCircuitFault = false;
      setOutputEnabled(true);
      Serial.println("خطا ریست شد و خروجی مجدداً وصل شد.");
    }
  }

  // 4. به‌روزرسانی نمایشگرها و خواندن میانگین جریان لحظه‌ای
  if (now - lastUpdate < UPDATE_INTERVAL) {
    return;
  }
  lastUpdate = now;

  const int SAMPLES = 16;
  float sumBusV = 0.0;
  float sumShuntmV = 0.0;
  float sumCurrentmA = 0.0;

  for (int i = 0; i < SAMPLES; i++) {
    sumBusV += ina219.getBusVoltage_V();
    sumShuntmV += ina219.getShuntVoltage_mV();
    sumCurrentmA += ina219.getCurrent_mA() * CURRENT_CAL_FACTOR;
  }

  float busVoltage_V = sumBusV / SAMPLES;
  float shuntVoltage_mV = sumShuntmV / SAMPLES;
  float current_mA = sumCurrentmA / SAMPLES;
  float loadVoltage_V = busVoltage_V + (shuntVoltage_mV / 1000.0);

  showVoltage(loadVoltage_V);

  if (shortCircuitFault) {
    showFaultMessage();
  } else {
    showCurrentOrLimit(current_mA);
  }

  Serial.print("V: ");
  Serial.print(loadVoltage_V, 2);
  Serial.print(" V | I_live: ");
  Serial.print(current_mA, 1);
  Serial.print(" mA | Raw: ");
  Serial.print(lastRawAdc);
  Serial.print(" | Limit: ");
  Serial.print(activeLimit_mA, 0);
  Serial.print(" mA | Fault: ");
  Serial.println(shortCircuitFault ? "YES" : "NO");
}

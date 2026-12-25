// Water purifier monitor: Seeed XIAO nRF52840 + Wio-SX1262 + a two-pin probe in the purified water
// and a DS18B20 on the outside of its fitting. It measures how much is dissolved in the water, and
// warns when that stays too high. It can't tell whether water is safe to drink.
// Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
#include <OneWire.h>

#include "sensor_node.h"
#include "purifier_logic.h"

constexpr uint8_t PIN_WATER = D0;        // between the resistor and the water probe
constexpr uint8_t PIN_DRIVE = D6;        // to the resistor
constexpr uint8_t PIN_TEMPERATURE = D7;  // with 4.7 k to 3V3

constexpr uint32_t CONVERSION_MS = 400;  // the DS18B20 needs 375 ms for steps of 0.125 °C

// The water is measured with a current that changes direction 2000 times a second. Direct current
// would eat the pins and put metal into the water. The capacitor in the probe's lead blocks it at
// all times, also if this program hangs.
constexpr uint32_t QUARTER_US = 125;
constexpr uint32_t REST_MS = 500;   // the capacitor is empty after this, also in the purest water
constexpr int SETTLE_CYCLES = 200;  // until the capacitor has found its middle
constexpr int MEASURE_CYCLES = 64;

OneWire bus(PIN_TEMPERATURE);
purifier::Presence water, thermometer;
purifier::Quality quality;
float ppmNow = 0;
int16_t tenthsNow = 0;
bool ppmKnown = false, temperatureKnown = false;
bool pinNotCut = false;  // the radio board still pulls D0 up
uint32_t sampledAt = 0;
bool sampledOnce = false;

// What is wrong, one bit each, so that a second trouble is told at once too.
enum Trouble : uint8_t { kTooMuch = 1, kFault = 2 };
uint8_t measuredTrouble = 0;  // what the report that is on its way says
uint8_t toldTrouble = 0;      // what the last report that arrived said

uint8_t troubleNow() {
  return (quality.alarm() ? kTooMuch : 0) | (pinNotCut || water.lost() || thermometer.lost() ? kFault : 0);
}

// ---------- Temperature ----------

// Returns false if the thermometer did not answer properly.
bool readTemperature(int16_t& tenths) {
  // There is only one on the wire, so it needs no address. 11 bits: write the scratchpad (two
  // spare bytes and the resolution)
  if (!bus.reset()) return false;
  bus.skip();
  bus.write(0x4E);
  bus.write(0);
  bus.write(0);
  bus.write(0x5F);
  bus.reset();
  bus.skip();
  bus.write(0x44);
  delay(CONVERSION_MS);

  uint8_t data[9];
  if (!bus.reset()) return false;
  bus.skip();
  bus.write(0xBE);
  for (uint8_t& b : data) b = bus.read();
  if (OneWire::crc8(data, 8) != data[8] || data[4] == 0) return false;
  const int16_t raw = static_cast<int16_t>(data[1] << 8 | data[0]);
  if (raw == 0x0550) return false;  // 85 °C: it lost power and has not measured
  tenths = purifier::tenths(raw);
  return true;
}

// ---------- Water ----------

// One half of a cycle, read in its middle.
uint32_t half(uint8_t level) {
  digitalWrite(PIN_DRIVE, level);
  delayMicroseconds(QUARTER_US);
  const uint32_t reading = analogRead(PIN_WATER);
  delayMicroseconds(QUARTER_US);
  return reading;
}

// Is there a voltage at the water pin although D6 is low? Then the radio board's 10 k is still on it.
bool pulledUp() {
  analogReference(AR_VDD4);
  bool up = analogRead(PIN_WATER) > purifier::kPulledUp * 4095;
  if (up) {  // perhaps only the capacitor, just after a restart
    delay(REST_MS);
    up = analogRead(PIN_WATER) > purifier::kPulledUp * 4095;
  }
  analogReference(AR_INTERNAL_3_0);
  return up;
}

// The share of the voltage swing that is across the water, from 0 to 1. The capacitor's own voltage
// is the same in both halves, so it drops out.
float waterShare() {
  analogReference(AR_VDD4);  // full scale is the supply, so the battery's state drops out too
  for (int i = 0; i < SETTLE_CYCLES; i++) {
    half(HIGH);
    half(LOW);
  }
  int32_t swing = 0;
  for (int i = 0; i < MEASURE_CYCLES; i++) {
    swing += half(HIGH);
    swing -= half(LOW);
  }
  digitalWrite(PIN_DRIVE, LOW);        // the capacitor empties, and then no current flows
  analogReference(AR_INTERNAL_3_0);    // what sensor_node.h uses for the battery
  return swing / (MEASURE_CYCLES * 4095.0f);
}

void sample() {
  temperatureKnown = readTemperature(tenthsNow);
  pinNotCut = pulledUp();
  const float share = pinNotCut ? 0 : waterShare();
  const uint32_t now = millis();
  thermometer.look(temperatureKnown, now);
  ppmKnown = purifier::plausible(share);
  water.look(ppmKnown, now);
  if (ppmKnown) {
    // Without a thermometer, take the water for 25 °C.
    const float celsius = temperatureKnown ? tenthsNow / 10.0f : 25;
    ppmNow = purifier::dissolvedPpm(purifier::waterOhms(share, SERIES_OHMS), celsius, setting(sensorlink::kScale));
    quality.read(ppmNow, now, setting(sensorlink::kHighPpm), setting(sensorlink::kAlarmDelayMin) * purifier::kMinute);
  } else {
    quality.missed(now);
  }
  sampledAt = now;
  sampledOnce = true;
}

// ---------- What sensor_node.h asks for ----------

void prepareSensor() {
  digitalWrite(PIN_DRIVE, LOW);
  pinMode(PIN_DRIVE, OUTPUT);
}

// Asked every two seconds while the sensor sleeps.
bool reportNow() {
  static bool batteryEmpty = false;
  if (!sampledOnce || millis() - sampledAt >= SAMPLE_EVERY_MS) {
    batteryEmpty = readBatteryMv() < BATTERY_STOP_MV;
    if (batteryEmpty) sampledAt = millis();  // look again later
    else sample();
  }
  return !batteryEmpty && troubleNow() != toldTrouble;
}

void measure(sensorlink::Report& report, float) {
  // reportNow() has just measured if it asked for this round.
  if (!sampledOnce || millis() - sampledAt > 10000) sample();
  if (ppmKnown) report.values.add(sensorlink::kDissolvedSolids, static_cast<int32_t>(ppmNow < 99999 ? ppmNow + 0.5f : 99999));
  if (temperatureKnown) report.values.add(sensorlink::kTemperature, tenthsNow);
  measuredTrouble = troubleNow();
  report.values.add(sensorlink::kAlarm, (measuredTrouble & kTooMuch) != 0);
  report.values.add(sensorlink::kSensorFault, (measuredTrouble & kFault) != 0);
}

void reported(bool delivered) {
  if (delivered) toldTrouble = measuredTrouble;
}

void setup() { beginNode(); }
void loop() { runNode(); }

// What the water purifier monitor works out: dissolved solids from the probe's resistance, and when
// to warn. It uses no Arduino code, so it can also be tested on a computer. Times are millis(), and
// only differences are used, so it does not matter that they start again after 49 days.
#pragma once
#include <stdint.h>

namespace purifier {

constexpr uint32_t kMinute = 60000;
constexpr uint32_t kLostTime = 120 * kMinute;  // no water at the probe, or no answer, for this long

// ---------- From the voltage to dissolved solids ----------

// share: the part of the voltage swing that is across the water, from 0 to 1.
// Above the first limit there is no water between the pins, or a wire is broken. Below the second
// one the wires touch, or it is no drinking water.
constexpr float kNoWater = 0.985f, kShorted = 0.02f;

inline bool plausible(float share) { return share > kShorted && share < kNoWater; }

// The voltage at the water pin while nothing drives it, as a share of the supply. The capacitor lets no
// steady current pass, so it is 0 whatever the water does. The radio board has 10 k from D0 to 3V3: if
// that pin was not cut, the share is about 0.32 and every reading is wrong.
constexpr float kPulledUp = 0.1f;

inline float waterOhms(float share, float seriesOhms) { return seriesOhms * share / (1 - share); }

// Parts per million, as most pocket TDS meters count them: half of the conductivity in uS/cm at
// 25 degrees. Water conducts about 2% more for each degree. A probe whose pins are not like a cell
// of 1 cm is corrected by scalePerMille.
inline float dissolvedPpm(float ohms, float celsius, int32_t scalePerMille) {
  // Keeps a wrong temperature from turning the sum over.
  if (celsius < 0) celsius = 0;
  if (celsius > 60) celsius = 60;
  const float conductivity = 1e6f / ohms / (1 + 0.02f * (celsius - 25));
  return conductivity * 0.5f * (scalePerMille / 1000.0f);
}

// ---------- Something that can go missing: the water at the probe, the temperature ----------

class Presence {
 public:
  // The first look counts as an answer, so a part that was never there is told as well.
  void look(bool there, uint32_t now) {
    if (there || !looked_) seenAt_ = now;
    looked_ = true;
    if (there) lost_ = false;
    else if (now - seenAt_ >= kLostTime) lost_ = true;
  }
  bool lost() const { return lost_; }

 private:
  bool looked_ = false, lost_ = false;
  uint32_t seenAt_ = 0;
};

// ---------- When to warn ----------

// After the purifier has stood still, the first water out of its membrane holds more solids for a
// moment. So only water that stays too high for the whole delay counts.
class Quality {
 public:
  void read(float ppm, uint32_t now, int32_t highPpm, uint32_t delayMs) {
    // Once above, it has to come a tenth back before it counts as good again.
    const bool high = ppm > (high_ ? highPpm * 0.9f : static_cast<float>(highPpm));
    if (high && !high_) since_ = now;
    high_ = high;
    if (!high) alarm_ = false;
    else if (now - since_ >= delayMs) alarm_ = true;
  }
  // Without water at the probe nothing is known, so the waiting starts afresh. A warning stays.
  void missed(uint32_t now) { since_ = now; }
  bool alarm() const { return alarm_; }

 private:
  bool high_ = false, alarm_ = false;
  uint32_t since_ = 0;
};

// Raw DS18B20 reading (sixteenths of a degree) to tenths, rounded.
inline int16_t tenths(int16_t raw) {
  const int32_t scaled = static_cast<int32_t>(raw) * 10;
  return static_cast<int16_t>((scaled + (scaled < 0 ? -8 : 8)) / 16);
}

}  // namespace purifier

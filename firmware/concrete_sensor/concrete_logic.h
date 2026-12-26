// What the concrete sensor decides: whether a probe's answer can be believed, and when to warn.
// It uses no Arduino code, so it can also be tested on a computer.
#pragma once
#include <stdint.h>

namespace concrete {

constexpr int16_t kHotBack = 20;         // tenths: this far back below the limit before a warning ends
constexpr int16_t kDifferenceBack = 10;
constexpr int16_t kPowerUpRaw = 0x0550;  // 85 °C: what a DS18B20 holds before its first measurement
constexpr uint8_t kConfig = 0x5F;        // 11 bits, steps of 0.125 °C, as the sketch sets it

// Raw DS18B20 reading (sixteenths of a degree) to tenths, rounded.
inline int16_t tenths(int16_t raw) {
  const int32_t scaled = static_cast<int32_t>(raw) * 10;
  return static_cast<int16_t>((scaled + (scaled < 0 ? -8 : 8)) / 16);
}

// One probe. Thick concrete can really reach 85 °C, which is also what a probe shows that has not
// measured. So 85 only counts when the reading before it was close by.
class Probe {
 public:
  // `answered` is false when the probe was silent or its checksum was wrong.
  void read(bool answered, int16_t raw, uint8_t config) {
    good_ = answered && config == kConfig && raw >= -55 * 16 && raw <= 125 * 16 && (raw != kPowerUpRaw || near85());
    if (good_) last_ = tenths(raw);
    known_ = good_;
  }
  bool good() const { return good_; }
  int16_t value() const { return last_; }  // tenths of a degree, only when good()

 private:
  bool near85() const { return known_ && last_ >= 800 && last_ <= 900; }
  bool good_ = false, known_ = false;
  int16_t last_ = 0;
};

// Too hot inside, or the inside too much warmer than the surface. Both ways of cracking or harming
// concrete take hours, and a reading comes with a checksum, so one reading is enough for a warning.
class Watch {
 public:
  // Limits in whole degrees. What can't be seen stays as it was: a probe that breaks is no all-clear.
  void look(const Probe& core, const Probe& surface, int32_t highC, int32_t highDifferenceC) {
    if (core.good()) hot_ = core.value() > highC * 10 - (hot_ ? kHotBack : 0);
    if (core.good() && surface.good()) {
      apart_ = core.value() - surface.value() > highDifferenceC * 10 - (apart_ ? kDifferenceBack : 0);
    }
  }
  bool hot() const { return hot_; }
  bool apart() const { return apart_; }
  bool alarm() const { return hot_ || apart_; }

 private:
  bool hot_ = false, apart_ = false;
};

}  // namespace concrete

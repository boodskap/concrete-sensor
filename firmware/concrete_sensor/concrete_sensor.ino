// Solar concrete temperature sensor: Seeed XIAO nRF52840 + Wio-SX1262 + two DS18B20 probes that are
// cast into the concrete, one in the middle and one near the surface. It reports both and the
// difference, and says when the inside is too hot or too much warmer than the surface.
// Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
#include <OneWire.h>

#include "concrete_logic.h"
#include "sensor_node.h"

// The probes get their power from a pin, and only while they are read. A cable that is wet, crushed or
// cut off in the concrete can then not drain the battery or pull down the radio's supply.
constexpr uint8_t PIN_POWER = D0;    // HIGH: probes on, through 47 ohm. Cut the XIAO's D0 pin when wiring by hand
constexpr uint8_t PIN_CORE = D6;     // data wire of the inner probe, with 4.7 k to PIN_POWER
constexpr uint8_t PIN_SURFACE = D7;  // data wire of the outer probe, the same
constexpr uint32_t POWER_UP_MS = 50;
constexpr uint32_t CONVERSION_MS = 400;  // the DS18B20 needs 375 ms for steps of 0.125 °C
constexpr int TRIES = 3;

OneWire coreBus(PIN_CORE);
OneWire surfaceBus(PIN_SURFACE);
concrete::Probe core, surface;
concrete::Watch watch;

// One measurement. Each probe has a wire of its own, so it needs no address, and a new pair of probes
// needs no setting up. Returns false if it did not answer properly.
bool ask(OneWire& bus, int16_t& raw, uint8_t& config) {
  if (!bus.reset()) return false;
  bus.skip();
  bus.write(0x4E);  // write the scratchpad: two spare bytes and the resolution
  bus.write(0);
  bus.write(0);
  bus.write(concrete::kConfig);
  if (!bus.reset()) return false;
  bus.skip();
  bus.write(0x44);  // measure
  delay(CONVERSION_MS);

  uint8_t data[9];
  if (!bus.reset()) return false;
  bus.skip();
  bus.write(0xBE);
  for (uint8_t& b : data) b = bus.read();
  if (OneWire::crc8(data, 8) != data[8]) return false;
  raw = static_cast<int16_t>(data[1] << 8 | data[0]);
  config = data[4];  // all zeros, as from a short circuit, fails on this one
  return true;
}

void readProbe(OneWire& bus, concrete::Probe& probe) {
  int16_t raw = 0;
  uint8_t config = 0;
  bool answered = false;
  for (int i = 0; i < TRIES && !answered; i++) answered = ask(bus, raw, config);
  probe.read(answered, raw, config);
}

void prepareSensor() {
  digitalWrite(PIN_POWER, LOW);
  pinMode(PIN_POWER, OUTPUT_H0H1);  // the strong kind of output, so that little voltage is lost
  digitalWrite(PIN_POWER, LOW);
}

void measure(sensorlink::Report& report, float) {
  digitalWrite(PIN_POWER, HIGH);
  delay(POWER_UP_MS);
  // One after the other, so that only one of them draws its 1.5 mA at a time
  readProbe(coreBus, core);
  readProbe(surfaceBus, surface);
  digitalWrite(PIN_POWER, LOW);

  watch.look(core, surface, setting(sensorlink::kHighC), setting(sensorlink::kHighDifferenceC));
  const bool both = core.good() && surface.good();
  if (core.good()) report.values.add(sensorlink::kCoreTemperature, core.value());
  if (surface.good()) report.values.add(sensorlink::kSurfaceTemperature, surface.value());
  if (both) report.values.add(sensorlink::kTemperatureDifference, core.value() - surface.value());
  // "No warning" is only said when both probes were seen
  if (both || watch.alarm()) report.values.add(sensorlink::kAlarm, watch.alarm());
  report.values.add(sensorlink::kSensorFault, !both);
}

void setup() { beginNode(); }
void loop() { runNode(); }

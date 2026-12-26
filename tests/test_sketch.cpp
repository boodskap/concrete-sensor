// Runs the sketch itself against two pretend probes. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "concrete_sensor.ino"

uint32_t fakeMs = 0;
int32_t fakeHighC = 0, fakeHighDifferenceC = 0;
FakeProbe fakeProbes[8];
bool fakePower = false;

void fakeWrite(int pin, int level) {
  if (pin != PIN_POWER) return;
  fakePower = level == HIGH;
  if (!fakePower) for (FakeProbe& p : fakeProbes) { p.shown = 0x0550; p.config = 0x7F; }
}

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static sensorlink::Report look(float inside, float outside) {
  fakeProbes[PIN_CORE].raw = static_cast<int16_t>(inside * 16);
  fakeProbes[PIN_SURFACE].raw = static_cast<int16_t>(outside * 16);
  delay(900000);
  sensorlink::Report r;
  measure(r, 25);
  CHECK(!fakePower);  // the probes are off again
  return r;
}

int main() {
  using namespace sensorlink;
  setup();
  Report r = look(31.5f, 30);
  // The receiver takes the first value as the main one
  CHECK(r.values.count == 5 && r.values.list[0].code == kCoreTemperature && r.values.list[0].value == 315);
  CHECK(r.values.get(kSurfaceTemperature, 0) == 300 && r.values.get(kTemperatureDifference, 0) == 15);
  CHECK(r.values.get(kAlarm, 9) == 0 && r.values.get(kSensorFault, 9) == 0);
  r = look(20, 35);  // sun on the surface
  CHECK(r.values.get(kTemperatureDifference, 0) == -150 && r.values.get(kAlarm, 9) == 0);

  r = look(62, 40);
  CHECK(r.values.get(kAlarm, 9) == 1);
  fakeHighDifferenceC = 25;  // a new limit from the receiver counts at the next reading
  r = look(62, 40);
  CHECK(r.values.get(kAlarm, 9) == 0);
  r = look(74, 60);
  CHECK(r.values.get(kAlarm, 9) == 1);
  r = look(84, 65);
  r = look(85, 66);  // really 85
  CHECK(r.values.get(kCoreTemperature, 0) == 850 && r.values.get(kSensorFault, 9) == 0);
  r = look(50, 45);
  CHECK(r.values.get(kAlarm, 9) == 0);

  // The outer probe is cut off: the inner one goes on, and no all-clear is sent
  fakeProbes[PIN_SURFACE].there = false;
  r = look(55, 0);
  CHECK(r.values.count == 2 && r.values.get(kCoreTemperature, 0) == 550 && r.values.get(kSensorFault, 0) == 1);
  r = look(75, 0);
  CHECK(r.values.count == 3 && r.values.get(kAlarm, 0) == 1);
  // The inner one too
  fakeProbes[PIN_SURFACE].there = true;
  r = look(50, 45);
  fakeProbes[PIN_CORE].damaged = true;
  r = look(50, 45);
  CHECK(r.values.count == 2 && r.values.get(kSurfaceTemperature, 0) == 450 && r.values.get(kSensorFault, 0) == 1);
  // A probe that never measures does not send its 85
  fakeProbes[PIN_CORE].damaged = false;
  fakeProbes[PIN_CORE].lazy = true;
  r = look(50, 45);
  CHECK(r.values.count == 2 && r.values.get(kSensorFault, 0) == 1);
  // Nothing plugged in, as between two pours
  fakeProbes[PIN_CORE].there = fakeProbes[PIN_SURFACE].there = false;
  r = look(50, 45);
  CHECK(r.values.count == 1 && r.values.get(kSensorFault, 0) == 1);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}

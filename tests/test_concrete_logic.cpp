// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "../firmware/concrete_sensor/concrete_logic.h"

using namespace concrete;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static Probe at(int32_t t) {  // tenths, whole eighths of a degree are close enough
  Probe p;
  p.read(true, static_cast<int16_t>(t * 16 / 10), kConfig);
  return p;
}

int main() {
  CHECK(tenths(0x0191) == 251 && tenths(0) == 0 && tenths(-8) == -5 && tenths(0x07D0) == 1250);

  Probe p;
  CHECK(!p.good());
  p.read(true, 30 * 16, kConfig);
  CHECK(p.good() && p.value() == 300);
  p.read(false, 30 * 16, kConfig);
  CHECK(!p.good());
  p.read(true, 0, 0);  // a short circuit reads as zeros, with a right checksum
  CHECK(!p.good());
  p.read(true, 30 * 16, 0x7F);  // lost its power after it was set up
  CHECK(!p.good());
  p.read(true, 126 * 16, kConfig);
  CHECK(!p.good());
  // 85 °C: only when it was close to that before
  p.read(true, 30 * 16, kConfig);
  p.read(true, kPowerUpRaw, kConfig);
  CHECK(!p.good());
  p.read(true, 84 * 16, kConfig);
  p.read(true, kPowerUpRaw, kConfig);
  CHECK(p.good() && p.value() == 850);
  p.read(true, kPowerUpRaw, kConfig);
  CHECK(p.good());
  p.read(false, 0, 0);  // after a fault it has to show another value first
  p.read(true, kPowerUpRaw, kConfig);
  CHECK(!p.good());

  Watch w;
  w.look(at(300), at(290), 70, 19);
  CHECK(!w.alarm());
  // Exactly at the limits is still allowed
  w.look(at(700), at(510), 70, 19);
  CHECK(!w.alarm());
  // Too far apart, and it ends one degree further back
  w.look(at(600), at(400), 70, 19);
  CHECK(w.apart() && !w.hot());
  w.look(at(585), at(400), 70, 19);
  CHECK(w.apart());
  w.look(at(580), at(400), 70, 19);
  CHECK(!w.alarm());
  // Too hot, and it ends two degrees further back
  w.look(at(710), at(600), 70, 19);
  CHECK(w.hot() && !w.apart());
  w.look(at(690), at(600), 70, 19);
  CHECK(w.hot());
  w.look(at(680), at(600), 70, 19);
  CHECK(!w.alarm());
  // A warm surface over a cool inside is no warning
  w.look(at(250), at(600), 70, 19);
  CHECK(!w.alarm());
  // A broken probe is no all-clear, and the inner one alone still warns of heat
  w.look(at(600), at(350), 70, 19);
  CHECK(w.apart());
  w.look(at(500), Probe(), 70, 19);
  CHECK(w.apart());
  w.look(at(500), at(450), 70, 19);
  CHECK(!w.alarm());
  w.look(at(750), Probe(), 70, 19);
  CHECK(w.hot());
  w.look(Probe(), at(300), 70, 19);
  CHECK(w.hot());

  std::printf(failures ? "%d checks failed\n" : "Logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}

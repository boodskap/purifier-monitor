// Tests of the sums and decisions in purifier_logic.h. Runs on a computer: tests/run.sh
#include "../firmware/purifier_monitor/purifier_logic.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

using namespace purifier;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static bool near(float a, float b, float within) { return std::fabs(a - b) <= within; }

static void sums() {
  // 10 kOhm in a cell of 1 cm is 100 uS/cm, which pocket meters show as 50 ppm
  CHECK(near(waterOhms(10000.0f / 14700, 4700), 10000, 1));
  CHECK(near(dissolvedPpm(10000, 25, 1000), 50, 0.01f));
  CHECK(near(dissolvedPpm(10000, 25, 1500), 75, 0.01f));
  // The same water conducts more when it is warm: the result must not change
  CHECK(near(dissolvedPpm(10000 / 1.2f, 35, 1000), 50, 0.01f));
  CHECK(near(dissolvedPpm(10000 / 0.8f, 15, 1000), 50, 0.01f));
  CHECK(std::isfinite(dissolvedPpm(10000, -55, 1000)) && dissolvedPpm(10000, -55, 1000) > 0);
  CHECK(plausible(0.5f) && !plausible(1) && !plausible(0) && !plausible(-0.1f));
  CHECK(tenths(0x0191) == 251 && tenths(-0x00A2) == -101 && tenths(0) == 0);
}

static void lost(uint32_t now) {
  Presence p;
  p.look(false, now);
  CHECK(!p.lost());
  p.look(false, now + kLostTime - 1);
  CHECK(!p.lost());
  p.look(false, now + kLostTime);
  CHECK(p.lost());
  p.look(true, now + kLostTime + 1);
  CHECK(!p.lost());
}

static void warnings(uint32_t now) {
  const uint32_t delay = 360 * kMinute, step = 10 * kMinute;
  Quality q;
  auto hold = [&](float ppm, uint32_t minutes) {
    for (uint32_t t = 0; t < minutes * kMinute; t += step, now += step) q.read(ppm, now, 150, delay);
  };
  hold(80, 600);
  CHECK(!q.alarm());
  // The first water after a night: high for a while, and no warning
  hold(300, 120);
  hold(80, 60);
  hold(300, 350);
  CHECK(!q.alarm());
  hold(300, 30);
  CHECK(q.alarm());
  // Just under the limit is not good again yet
  hold(145, 60);
  CHECK(q.alarm());
  hold(130, 10);
  CHECK(!q.alarm());
  // Dry time does not count as bad water, and doesn't end a warning
  hold(300, 300);
  q.missed(now);
  hold(300, 350);
  CHECK(!q.alarm());
  hold(300, 30);
  CHECK(q.alarm());
  q.missed(now);
  CHECK(q.alarm());
}

int main() {
  sums();
  for (const uint32_t start : {0u, 0xFFFFFFFFu - 100 * kMinute}) {
    lost(start);
    warnings(start);
  }
  std::printf(failures ? "%d checks failed\n" : "Logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}

// Runs the sketch itself against a pretend probe circuit and thermometer. Runs on a computer: tests/run.sh
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

#include "purifier_monitor.ino"

FakeCircuit fakeCircuit;
uint64_t fakeUs = 0;
uint16_t fakeBatteryMv = 4000;
std::vector<FakeProbe> fakeProbes;

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static void setTemperature(float celsius) { fakeProbes[0].raw = static_cast<int16_t>(celsius * 16); }
// Water with this many ppm at 25 degrees, between pins that behave like a cell of 1 cm
static void setWater(double ppm, double celsius = 25) { fakeCircuit.ohms = 1e6 / (2 * ppm) / (1 + 0.02 * (celsius - 25)); }

static int earlyReports = 0;
static bool receiverThere = true;
static sensorlink::Report round() {
  sensorlink::Report r;
  measure(r, 25);
  reported(receiverThere);
  return r;
}
// Sleeps as sensor_node.h does. The report of an early wake is sent at once.
static void sleepMinutes(uint32_t minutes) {
  const uint32_t start = millis();
  while (millis() - start < minutes * 60000) {
    if (reportNow()) {
      earlyReports++;
      round();
    }
    delay(2000);
  }
}
static int32_t ppm(const sensorlink::Report& r) { return r.values.get(sensorlink::kDissolvedSolids, -1); }

int main() {
  FakeProbe probe;
  memset(probe.address, 1, sizeof(probe.address));
  probe.raw = 0;
  fakeProbes.push_back(probe);
  setTemperature(25);
  setWater(50);
  setup();
  sensorlink::Report r = round();
  CHECK(r.values.count == 4 && r.values.list[0].code == sensorlink::kDissolvedSolids);
  CHECK(abs(ppm(r) - 50) <= 1);
  CHECK(r.values.get(sensorlink::kTemperature, 0) == 250);
  CHECK(r.values.get(sensorlink::kAlarm, 9) == 0 && r.values.get(sensorlink::kSensorFault, 9) == 0);
  CHECK(fakeCircuit.reference == AR_INTERNAL_3_0);  // the battery is measured with this one

  // The whole range, with full and nearly empty batteries, small and large capacitors
  for (const double supply : {3.3, 2.9}) {
    for (const double farads : {0.7e-6, 1e-6, 2.2e-6}) {
      fakeCircuit.supply = supply;
      fakeCircuit.farads = farads;
      for (const double want : {10.0, 25.0, 50.0, 100.0, 150.0, 300.0, 600.0, 1000.0}) {
        setWater(want);
        delay(60000);
        const int32_t got = ppm(round());
        if (std::fabs(got - want) > 1 + want * 0.03) {
          std::printf("%.0f ppm read as %d at %.1f V, %.1f uF\n", want, static_cast<int>(got), supply, farads * 1e6);
          failures++;
        }
      }
    }
  }
  fakeCircuit.supply = 3.3;
  fakeCircuit.farads = 1e-6;

  // No direct current is left over: after a measurement and a rest, all charge has come back
  setWater(100);
  delay(60000);
  fakeCircuit.charge = 0;
  round();
  delay(60000);
  CHECK(std::fabs(fakeCircuit.charge) < 1e-12);

  // The same water, colder and warmer
  for (const float celsius : {15.0f, 35.0f}) {
    setTemperature(celsius);
    setWater(100, celsius);
    delay(60000);
    CHECK(abs(ppm(round()) - 100) <= 3);
  }
  setTemperature(25);
  setWater(50);
  sleepMinutes(600);
  CHECK(earlyReports == 0);

  // The membrane fails. Told once, after the delay, and once more when it is replaced
  setWater(300);
  sleepMinutes(350);
  CHECK(earlyReports == 0);
  sleepMinutes(30);
  CHECK(earlyReports == 1 && round().values.get(sensorlink::kAlarm, 9) == 1);
  setWater(40);
  sleepMinutes(20);
  CHECK(earlyReports == 2 && round().values.get(sensorlink::kAlarm, 9) == 0);

  // A report that nobody hears is tried again
  receiverThere = false;
  setWater(300);
  sleepMinutes(400);
  const int tries = earlyReports;
  CHECK(tries > 3);
  receiverThere = true;
  sleepMinutes(20);
  earlyReports = 0;
  sleepMinutes(60);
  CHECK(earlyReports == 0 && round().values.get(sensorlink::kAlarm, 9) == 1);
  setWater(40);
  sleepMinutes(20);

  // The probe is dry or a wire is broken, and later the wires touch: no reading, and a fault
  for (const double ohms : {1e9, 1.0}) {
    fakeCircuit.ohms = ohms;
    delay(60000);
    r = round();
    CHECK(!r.values.find(sensorlink::kDissolvedSolids) && r.values.get(sensorlink::kSensorFault, 9) == 0);
    sleepMinutes(140);
    CHECK(round().values.get(sensorlink::kSensorFault, 9) == 1);
    setWater(50);
    sleepMinutes(20);
    CHECK(round().values.get(sensorlink::kSensorFault, 9) == 0);
  }

  // D0 was not cut, so the radio board pulls it up: told in the very first report, never a reading,
  // with water, with a dry probe and with touching wires
  fakeCircuit.pullUp = 10000;
  for (const double ohms : {200000.0, 10000.0, 500.0, 1e9}) {
    fakeCircuit.ohms = ohms;
    delay(60000);
    r = round();
    CHECK(!r.values.find(sensorlink::kDissolvedSolids) && r.values.get(sensorlink::kSensorFault, 9) == 1);
    CHECK(fakeCircuit.reference == AR_INTERNAL_3_0);
  }
  fakeCircuit.pullUp = 1e12;
  setWater(50);
  sleepMinutes(20);
  CHECK(round().values.get(sensorlink::kSensorFault, 9) == 0);
  // A restart in the middle of a measurement leaves the capacitor charged. That is no such mistake
  for (const double want : {5.0, 50.0}) {
    setWater(want);
    delay(60000);
    fakeCircuit.capacitor = 3.3;
    r = round();
    CHECK(abs(ppm(r) - want) <= 1 && r.values.get(sensorlink::kSensorFault, 9) == 0);
  }
  setWater(50);

  // The thermometer fails: the water is still measured, and the fault is told
  fakeProbes[0].damaged = true;
  sleepMinutes(140);
  r = round();
  CHECK(ppm(r) == 50 || ppm(r) == 49 || ppm(r) == 51);
  CHECK(!r.values.find(sensorlink::kTemperature) && r.values.get(sensorlink::kSensorFault, 9) == 1);
  fakeProbes[0].damaged = false;
  sleepMinutes(20);
  CHECK(round().values.get(sensorlink::kSensorFault, 9) == 0);

  // An empty battery is left alone
  fakeBatteryMv = 3200;
  setWater(500);
  earlyReports = 0;
  sleepMinutes(1000);
  CHECK(earlyReports == 0);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}

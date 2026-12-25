// Just enough of Arduino to run the sketch on a computer, with a pretend probe circuit:
// D6 - resistor - D0 - water - capacitor - GND, and the radio board's resistor from D0 to 3V3 if D0 was not cut. Time passes only in the delays.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, D0 = 0, D6 = 6, D7 = 7 };
enum { AR_VDD4, AR_INTERNAL_3_0 };

struct FakeCircuit {
  double ohms = 10000;         // the water
  double series = 4700;
  double pullUp = 1e12;        // 10000 if D0 was not cut
  double farads = 1e-6;
  double supply = 3.3;
  double capacitor = 0;        // volts
  double charge = 0;           // net charge that went through the water, in coulombs
  double driven = 0;           // volts at D6
  int reference = AR_INTERNAL_3_0;
  void pass(double seconds) {
    const double slowness = (ohms + source()) * farads;
    const double before = capacitor;
    capacitor = open() + (capacitor - open()) * exp(-seconds / slowness);
    charge += (capacitor - before) * farads;
  }
  // What D6 and the two resistors are worth together, seen from D0
  double source() const { return series * pullUp / (series + pullUp); }
  double open() const { return (driven * pullUp + supply * series) / (series + pullUp); }
  double node() const { return capacitor + (open() - capacitor) * ohms / (ohms + source()); }
};
extern FakeCircuit fakeCircuit;
extern uint64_t fakeUs;

inline uint32_t millis() { return static_cast<uint32_t>(fakeUs / 1000); }
inline void delay(uint32_t ms) { fakeUs += ms * 1000ULL; fakeCircuit.pass(ms / 1000.0); }
inline void delayMicroseconds(uint32_t us) { fakeUs += us; fakeCircuit.pass(us / 1e6); }
inline void pinMode(uint8_t, uint8_t) {}
inline void digitalWrite(uint8_t pin, uint8_t level) { if (pin == D6) fakeCircuit.driven = level == HIGH ? fakeCircuit.supply : 0; }
inline void analogReference(int reference) { fakeCircuit.reference = reference; }
inline uint32_t analogRead(uint8_t) {
  delayMicroseconds(10);
  const double full = fakeCircuit.reference == AR_VDD4 ? fakeCircuit.supply : 3.0;
  const double counts = fakeCircuit.node() / full * 4095;
  delayMicroseconds(10);
  return counts < 0 ? 0 : counts > 4095 ? 4095 : static_cast<uint32_t>(counts);
}

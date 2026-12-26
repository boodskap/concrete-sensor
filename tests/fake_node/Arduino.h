// Just enough of Arduino to run the sketch on a computer. Time passes only in delay().
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, INPUT_PULLDOWN, OUTPUT_H0H1, D0 = 0, D6 = 6, D7 = 7 };
extern uint32_t fakeMs;
void fakeWrite(int pin, int level);
inline uint32_t millis() { return fakeMs; }
inline void delay(uint32_t ms) { fakeMs += ms; }
inline void pinMode(int, int) {}
inline void digitalWrite(int pin, int level) { fakeWrite(pin, level); }

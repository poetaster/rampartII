/* delay.h — single-tap feedback delay (digital echo) for the bytebeat pipeline
 * GPLv3, @copyright 2026 Mark Washeim <blueprint@poetaster.de>
 *
 * The delay line is a power-of-two ring buffer; the read pointer trails the
 * write pointer by `length` samples. Changing length or feedback while
 * running is safe, tail just re-converges.
 *
 * Call process() once per sample from the audio loop (core 0):
 *
 *   #include "delay.h"
 *   static FeedbackDelay echo(16384);        // 16384-sample line = 32 KB
 *
 *   // setup(), after DAC.begin():
 *   echo.setLengthMs(125.0f, SAMPLERATE);    // 1/8 sec at the current rate
 *   echo.setFeedback(0.55f);
 *
 *   DAC.write(echo.process(result));
 */

// delay mode (delay.h)
// Encoder button (BUTTONE, pin 8; pulled up, pressed to GND so 0 = pressed):
//   long push (>= ENC_LONG_MS) = delay audio on/off switch:
//     normal -> delay ON, pots drive the delay      (state 1)
//     delay  -> delay OFF, pots back to pattern     (state 0)
//   short push:
//     normal: next bank
//     delay:  pots toggle between delay controls (state 1) and the
//             pattern (state 2); delay audio stays ON in both
// FIX ME 
// In the delay states the pattern's a/b/c pot values stay latched in heldA/B/C.

#ifndef DELAY_H
#define DELAY_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

class FeedbackDelay {
public:
  // maxSamples: delay-line capacity in samples (rounded up to a power of two,
  // minimum 2). 2 bytes per sample: 16384 samples = 32 KB of the Pico's
  // 128 KB SRAM — size it with the rest of the firmware in mind.
  FeedbackDelay(uint32_t maxSamples) {
    uint32_t s = 1;
    while (s < maxSamples) s <<= 1;
    if (s < 2) s = 2;
    _size  = s;
    _mask  = s - 1;
    _buf   = (int16_t*)calloc(s, sizeof(int16_t));
    _wpos  = 0;
    _rpos  = 0;
    _len   = s / 4;            // default: a quarter of the line
    _fb    = 0.5f;
    _wet   = 1.0f;
  }

  ~FeedbackDelay() { free(_buf); }

  // delay length in samples, 1 .. capacity-1 (clamped)
  void setLength(uint32_t samples) {
    uint32_t max = _size - 1;
    if (samples < 1) samples = 1;
    if (samples > max) samples = max;
    _len = samples;
    // keep the read pointer exactly `length` behind the write pointer
    _rpos = (_wpos - _len) & _mask;
  }

  // delay length in milliseconds at the current sample rate
  void setLengthMs(float ms, uint32_t sampleRate) {
    if (sampleRate < 1) sampleRate = 1;
    if (ms < 0) ms = 0;
    setLength((uint32_t)(((float)sampleRate * ms) / 1000.0f));
  }

  // feedback 0.0 (off) .. 0.99 (very long tail). Clamped below 1.0 so the
  // loop always decays. Note: at feedback f the echo peak can reach
  // ~1/(1-f) times the input, so high f will clip — back off the input.
  void setFeedback(float f) {
    if (f < 0.0f) f = 0.0f;
    if (f > 0.99f) f = 0.99f;
    _fb = f;
  }

  // wet amount added on top of the dry signal: 0.0 = dry only, 1.0 = full echo
  void setMix(float wet) {
    if (wet < 0.0f) wet = 0.0f;
    if (wet > 1.0f) wet = 1.0f;
    _wet = wet;
  }

  // flush the line (e.g. on program change)
  // Refactor, we don't need to flush?
  void clear() {
    if (_buf) memset(_buf, 0, _size * sizeof(int16_t));
    _rpos = _wpos & _mask;
  }

  uint32_t length() const { return _len; }
  uint32_t capacity() const { return _size; }
  float feedback() const { return _fb; }


  // returns dry + wet*delayed; the line stores dry + feedback*delayed
  inline int16_t process(int dryIn) {
    if (!_buf) return (int16_t)dryIn;
    int32_t echo = _buf[_rpos];
    int32_t out  = dryIn + (int32_t)((float)echo * (float)_wet);
    int32_t nxt  = dryIn + (int32_t)((float)echo * (float)_fb);
    if (out > 32767) out = 32767; else if (out < -32768) out = -32768;
    if (nxt > 32767) nxt = 32767; else if (nxt < -32768) nxt = -32768;
    _buf[_wpos] = (int16_t)nxt;
    _wpos = (_wpos + 1) & _mask;
    _rpos = (_rpos + 1) & _mask;
    return (int16_t)out;
  }

private:
  int16_t* _buf;
  uint32_t _size;      // power of two
  uint32_t _mask;      // _size - 1
  volatile uint32_t _len;    // delay in samples
  volatile float _fb;        // feedback 0..0.99
  volatile float _wet;       // wet mix 0..1
  volatile uint32_t _wpos;   // audio core only
  volatile uint32_t _rpos;   // audio core only
};

#endif // DELAY_H

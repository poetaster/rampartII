#pragma once
/*
   I, Mark Washeim do not assert any Copyright for the result formulas. They belong to the public domain
   when no other copyright has been asserted.

   Various bytebeat formulas. some from my old midi/arduboy sketches, nyblybyte has a lot of references
   https://github.com/erlehmann/algorithmic-symphonies and
   https://raw.githubusercontent.com/schollz/nyblcore/main/bytebeat/bytebeat.ino
*/


// Globals from rampart3-bytebeats.ino
extern volatile long t;
extern volatile int a, b, c, result;
extern volatile int currentBank;
extern volatile Bank banks[3];
extern volatile int enc_offset;
extern volatile int aMax, aMin, bMax, bMin, cMax, cMin;
extern uint16_t Acc[3];
extern unsigned long freq[3];
extern unsigned int tune;

#include "nyblybyte.h"

// Prototypes for functions defined later in this file
void rythmical(int prog);
void melodious(int prog);
void noisy(int prog);
void oghamPercussive(int prog);
void oghamRhythmic(int prog);
 // --- JS-compatible shift helpers ---
 // Mask shift amount to 0-31 to match JavaScript semantics
 inline int32_t shr(int32_t val, int32_t shift) 
{
     return val >> (shift & 31); 
}

 // Shifting a negative value left is undefined before C++20, and this does it
inline int32_t shl(int32_t val, int32_t shift) 
{
     // cppcheck-suppress shiftNegativeLHS
     return val << (shift & 31);
}

// Safe division (avoid div-by-zero, match JS truncation)
inline int32_t safediv(int32_t num, int32_t den)
{
     if (den == 0) return 0;
     return num / den;
}

 // Safe modulo (avoid div-by-zero)
inline int32_t safemod(int32_t num, int32_t den)
{
     if (den == 0) return 0;
     return num % den;
}


void bytebeats_process() {
  switch (currentBank) {
    case 0:
      rythmical(banks[0].currentProg);
      break;
    case 1:
      melodious(banks[1].currentProg);
      break;
    case 2:
      noisy(banks[2].currentProg);
      break;
  }

  if (enc_offset != 0) {
    t += 1; //enc_offset;
  }
}

// for wavetable voice

const byte sine256[] PROGMEM = { // sine wavetable
  0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 3, 4, 5, 5, 6, 7, 9, 10, 11, 12, 14, 15, 17, 18, 20, 21, 23, 25, 27, 29, 31, 33, 35, 37, 40, 42, 44, 47, 49, 52, 54, 57, 59, 62, 65, 67, 70, 73, 76, 79, 82, 85, 88, 90, 93, 97, 100, 103, 106, 109, 112, 115, 118, 121, 124, 128,
  128, 131, 134, 137, 140, 143, 146, 149, 152, 155, 158, 162, 165, 167, 170, 173, 176, 179, 182, 185, 188, 190, 193, 196, 198, 201, 203, 206, 208, 211, 213, 215, 218, 220, 222, 224, 226, 228, 230, 232, 234, 235, 237, 238, 240, 241, 243, 244, 245, 246,
  248, 249, 250, 250, 251, 252, 253, 253, 254, 254, 254, 255, 255, 255, 255, 255, 255, 255, 254, 254, 254, 253, 253, 252, 251, 250, 250, 249, 248, 246, 245, 244, 243, 241, 240, 238, 237, 235, 234, 232, 230, 228, 226, 224, 222, 220, 218, 215, 213, 211,
  208, 206, 203, 201, 198, 196, 193, 190, 188, 185, 182, 179, 176, 173, 170, 167, 165, 162, 158, 155, 152, 149, 146, 143, 140, 137, 134, 131, 128, 124, 121, 118, 115, 112, 109, 106, 103, 100, 97, 93, 90, 88, 85, 82, 79, 76, 73, 70, 67, 65,
  62, 59, 57, 54, 52, 49, 47, 44, 42, 40, 37, 35, 33, 31, 29, 27, 25, 23, 21, 20, 18, 17, 15, 14, 12, 11, 10, 9, 7, 6, 5, 5, 4, 3, 2, 2, 1, 1, 1, 0
};
//played like so
//

/* set parameter limits */
inline void setLimits(int a1, int a2, int b1, int b2, int c1, int c2, int d, int e) {
  aMax = a2; aMin = a1;
  bMax = b2; bMin = b1;
  cMax = c2; cMin = c1;
  srateMin = d; srateMax = e; 
}

/* pentatonic

    A(t) = 1
    C(t) = 32/27
    D(t) = 4/3
    E(t) = 3/2
    G(t) = 16/9
*/

int z = 0;
int y = 0;
int f = 0;

void rythmical(int pb1) {

  switch (pb1) {
    case 1: // FINE
      // scratch percussion on th extreme (try * c) // FINE
      setLimits(1, 32, 1, 32, 1, 12, 1500, 4000);
      bb37_set(a, b);
      result =  ( bb37() & t >> c ) * 128;
      // too quiet (byte & t>>c caps at ~255) - louder: result = (bb37() & t >> c) * 128;
      break;
    case 2: // FINE
      // 5824 hz is nice. quaks like a duck // FINE
      setLimits(1, 16, 1, 16, 0, 32, 1500, 4000);
      bb22_set(a, b);
      result =  ( bb22() - c ) * 128 ;
      break;
    case 3: //  FINE sort of
      if (t >= 65536)t = 0;
      // Nightmachines https://forum.aemodular.com/post/235 ( t*4|t|t>>3&t+t/4&t*12|t*8>>10|t/20&t+140)&t>>4
      setLimits(3, 8, 8, 16, 20, 30, 1500, 4000);
      result  = ( (t * 4 | t | t >> a & t + t / 4 & t * 12 | t * 8 >> b | t / c & t + 140) & t >> 4 ) * 24; 
      // *128: &t>>4 caps at ~4095 (~6% full scale)
      break;
    case 4:  // FINE
      setLimits(2, 8, 2, 8, 2, 8, 1500, 3000);
      result = ( ( t % 16 ? t >> a & t >> 7 : t >> 11 & t >> b ) * ( t % 8 ? ~t >> 9 & b : ~t >> 11 & c ) & 64 ) * 128; 
      break;
    case 5:  // FINE 
      if (t >= 65536)t = 0;
      // https://forum.arduino.cc/t/one-line-algorithmic-music/73409
      // (t*(4|t>>13&3)>>(~t>>11&1)&128|t*(t>>11&t>>13)*(~t>>9&3)&127)^(t&4096?(t*(t^t%255)|t>>4)>>1:t>>3|(t&8192?t<<2:t))
      setLimits(1, 16, 1, 16, 1, 8, 1500, 3000);
      result =  ( t & (a * 16) ? ( t * ( t ^ t % (b * 8) ) | t >> a ) >> 31 : t >> b | ( t & (c * 32) ? t << c : t ) )   ;
      break;
    case 6: // nice rythmical
      if (t >= 65536)t = 0;
      setLimits(1, 128, 1, 128, 32, 64, 1500, 4000);
      bb34_set(a, b);
      result = bb34()  * c ;
      // was bb34()*c: bb34() is a byte(0-255) capped ~8160 -> centered + boosted to full scale
      break;
    case 7: //FINE
      if (t >= 65536)t = 0;
      // ola http://countercomplex.blogspot.com/2011/10/algorithmic-symphonies-from-one-line-of.html?showComment=1318368575135#c8615755234789420078
      //2*(1-(t+10>>(t>>9&t>>14)&t>>4&-2))*((t>>10^t+(t>>6&127)>>10)&1)*32+128
      setLimits(4, 16, 4, 16, 4, 12, 1500, 4000);
      // was: raw reached -261824 (0.7% out of int16, hard-clipped); low byte holds
      // only <=4 values (*32+128), so map byte 1 to full scale instead
      //result = 2 * (1 - (t + 10 >> (t >> a & t >> b)&t >> c & -2)) * ((t >> 10 ^ t + (t >> 6 & 127) >> 10) & 1) * 32 + 128;
      result = ((int32_t)(((uint32_t)(2 * (1 - (t + 10 >> (t >> a & t >> b)&t >> c & -2)) * ((t >> 10 ^ t + (t >> 6 & 127) >> 10) & 1) * 32 + 128) >> 8) & 0xFF) << 8) - 32768;
      //result = 2 * (1 - (t + 10 >> (t >> a & t >> b)&t >> c & -2)) * ((t >> 10 ^ t + (t >> 6 & 127) >> 10) & 1) * 8192 + 4096;
      enc_offset = 2;
      break;

    case 8: // FINE
      if (t >= 65536)t = 0;
      //  FIX rythm? Street Surfer by skurk, raer (2011-09-30) https://www.pouet.net/topic.php?which=8357&page=4#c388479
      setLimits(1, 16, 1, 16, 0, 16, 1500, 4000);
      // was: raw reached 2147354623 (99.0% out of int16, hard-clipped); map byte 1 to full scale
      //result  = t & (4096) ? t / 2 * (t ^ t % (a << 1)) | t >> 5 : t / (a << 1) | (t & (b << 7) ? 4 * t : t) * 24;
      result = ((int32_t)(((uint32_t)(t & (4096) ? t / 2 * (t ^ t % (a << 1)) | t >> 5 : t / (a << 1) | (t & (b << 7) ? 4 * t : t) * 24) >> 8) & 0xFF) << 8) - 32768;
      enc_offset = 2;
      break;



    case 9:  // Nice counter rythm
      // https://www.reddit.com/r/bytebeat/comments/1gwe43y/the_new_unnamed_bytebeat_by_george_on_blogspot/
      if (t >= 65536)t = 0;
      setLimits(1, 8, 1, 8, 1, 8, 1500, 4000);
      // was: raw reached 1572863 (96.8% out of int16, hard-clipped); low byte
      // held only 26 distinct levels worst case, so map byte 1 to full scale
      //result = (t * a) | (t ^ t >> b * (t >> c)) * 24 ;
      result = ((int32_t)(((uint32_t)((t * a) | (t ^ t >> b * (t >> c)) * 24) >> 8) & 0xFF) << 8) - 32768;
      break;
    case 10: { // FINE
      if (t >= 65536)t = 0;
      // drums where did this come from? THIS must come at the end of the list.
      // (brace-scoped so later cases don't jump over 'u')
      setLimits(0, 36, 0, 16, 10, 20, 1500, 4000);
      // a 18, b 6, c 10
      int u = 0;
      // quiet`
      //result = ((((u = t & 0xfff) & 0 + ((u + 1 << (a + (t >> c & 1 * b))) / u) & 255) / (u >> 8)) & 240 - 128) * 3;
      result = ((((u = t & 0xfff) & 0 + ((u + 1 << (a + (t >> c & 1 * b))) / u) & 255) / (u >> 8)) & 240 - 128) * 256;
      enc_offset = 2;
      break; }
      // (t>>(t>>13&31)&128)+((t&t>>12)*t>>12)+3e5/(t%16384)
    case 11:  //FINE (was: melodious case 5)
      // glitch https://www.reddit.com/r/bytebeat/comments/ufvuio/electricity/ 12 / 16 / 12
      if (t >= 65536)t = 0;
      setLimits(8, 24, 8, 32, 8, 24, 3000, 3048);
      // was: raw reached 385108 (50.2% out of int16, hard-clipped); also
      // (3 & t>>c) / (3 & t>>a) can be 0 -> plain / and % by zero is UB.
      // safediv, low byte to full scale (256 distinct levels everywhere)
      //result = (t >> 12 & 3 ? ((t >> a) % ((t >> b) % 6 / (3 & t >> c) + 1) + 1) * t & -t >> 4 : ((t >> 1) % ((t >> b) % 6 / (3 & t >> a) + 1) + 1) * t & t); // +5E3/(t/4&4095);
      result = ((uint8_t)(t >> 12 & 3 ? ((t >> a) % (safediv((t >> b) % 6, 3 & t >> c) + 1) + 1) * t & -t >> 4 : ((t >> 1) % (safediv((t >> b) % 6, 3 & t >> a) + 1) + 1) * t & t) << 8) - 32768;
      break;
    case 12:  //FINE (was: noisy case 2)
      if (t >= 65536)t = 0;
      setLimits(1, 12, 1, 16, 1, 16, 1500, 3000);
      // was: raw is a clean 0..65535 value (28.7% out of int16, hard-clipped);
      // just centre it instead of discarding a byte
      //result =  t >> ( ( a + 1 )  & b & t >> 8 ) ^ ( t & t >> a | t >> c ); /// maybe t >> 16?
      result = (t >> ((a + 1) & b & t >> 8) ^ (t & t >> a | t >> c)) - 32768;
      enc_offset = 3;
      break;
    case 13:  //FINE techno (was: noisy case 5)
      if (t >= 65536)t = 0;
      // poetaster counter point bleeps with a hihat or reverb stuff NAH at 2 times medlodic
      setLimits(4, 16, 4, 16, 1, 8, 2400, 3024);
      // was: raw reached 7962623 (99.5% out of int16, hard-clipped); low byte
      // held only 32 distinct levels worst case, so map byte 1 to full scale
      //result =  ( t  &  t >> c | t + c << 4) | (t & t >> a | t + a << 3) ^ ( t & t >> b | t + b << 2 ) * 24;
      result = ((int32_t)(((uint32_t)((t & t >> c | t + c << 4) | (t & t >> a | t + a << 3) ^ (t & t >> b | t + b << 2) * 24) >> 8) & 0xFF) << 8) - 32768;
      enc_offset = 2;
      break;
    case 14:  //FINE (was: noisy case 7)
      // poetaster c high, techno wheep, b pitch in the middle, a patterned blips fast to slow
      if (t >= 65536)t = 0;
      setLimits(1, 24, 5, 24, 1, 16, 3000, 5000);
      result =  t * ( t >> b & ( t >> b ? 13 : 8)  ) - t >> c ^ t & 21 | t + (t ^ t >> a)  ^ t << 1 & (t & a ? t >> 5 : t >> 3);
      break;

    case 15:  //FINE (was: nybly case 5)
      setLimits(1, 228, 1, 228, 2, 8, 3056, 4000);
      bb4_set(a, b);
      result =  ( bb4() & t >> c ) * 128;
      break;
    case 16:  //FINE (was: nybly case 14)
      setLimits(1, 228, 1, 228, 1, 8, 2300, 3000);
      bb13_set(a, b);
      result =  ( bb13() & t >> c ) * 128; 
      break;
    case 17:  //FINE (was: nybly case 24)
      setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
      bb25_set(a, b);
      result =  ( bb25() & t >> c ) * 128; 
      break;
    case 18:  // FINE move to rythmical
      // poetaster long distorted carnival number
      setLimits(1, 12, 1, 16, 1, 16, 3000, 5000);
      result = (t * a & t >> b | t * c & t >> 7 | t * 3 & t / 1024) * 64;
      enc_offset = 3;
      break;
   case 19: // FINE move to rythmical
      if (t >= 65536)t = 0;
      setLimits(0, 64, 0, 16, 0, 8, 1000, 2000);
      result = (( t >> c | t << b ) & (a + 1))  * (( t >> (b + 1) ) | t >> ( t << 21)) ;
      break;
   case 20:  //FINE  move to Rythmical
      if (t >= 65536)t = 0;
      //t*(t>>9&10|t>>11&24^t>>10&15&t>>15) 
      //http://countercomplex.blogspot.com/2011/10/algorithmic-symphonies-from-one-line-of.html?showComment=1317761042403#c4044676811126652266
      setLimits(1, 16, 1, 16, 1, 24, 2800, 3036); // aMin, aMax, etc
      result = t * (shr(t, a) & 10 | shr(t, b) & 24 ^ shr(t, 10) & c & shr(t, 15)) * 32;
      break;
    case 21: // FINE 
      if (t >= 65536)t = 0;
      // try * c? but nice and rockin the way it is.
      setLimits(1, 68, 1, 68, 8, 64, 1500, 3000);
      bb32_set(a, b);
      result = (bb32() | t >> c) * 64;
      enc_offset = 3;
      break;
    case 22:  //FINE (was: nybly case 11)
      setLimits(1, 228, 1, 228, 1, 8, 1500, 3000);
      bb10_set(a, b);
      result =  ( bb10() & t >> c ) * 64; 
      break;
    case 23:  // FINE
      // FIX rythm straight rythmic, great range! // tejeez 2011-10-05 #countercomplex
      if (t >= 65536)t = 0;
      setLimits(1, 16, 1, 16, 0, 16, 1500, 4000);
      result = ( ~t >> 2) * ((127 & t * (b & t >> 10)) < (245 & t * (2 + (c & t >> a))));
      break;
    case 24:  //FINE carousal
      //if (t >= 65536)t = 0;
      setLimits(6, 16, 1, 16, 1, 9, 1500, 3000 ); // aMin, aMax, etc
      result = ( ~t >>7? ~t>>3:~t>>5) * ( (127 & t * ( b & t >> 9) ) < (254 & t * ( 2 + ( c & t >> a ) ) ) ) * 2;
      break;
  }
}

// https://forum.arduino.cc/t/one-line-algorithmic-music/73409
//      // (t*(4|t>>13&3)>>(~t>>11&1)&128|t*(t>>11&t>>13)*(~t>>9&3)&127)^(t&4096?(t*(t^t%255)|t>>4)>>1:t>>3|(t&8192?t<<2:t))
// https://www.pouet.net/topic.php?post=394926
//int z = 0;
//      result = (z=(t>>(1+(t>>13&1))) * (t>>15 & 0xfd) * (t >> 11 & 0xdf) * (t >> 7 & 0xcc))*0+((t<<1))&z | ((t<<2))&z;

void melodious(int pb2) {

  switch (pb2) {
    case 1:
      // isislovecruft https://www.noisebridge.net/wiki/Bytebeat
      //(~t>>2)*(2+(42&2*t*(7&t>>10))<(24&t*((3&t>>14)+2)))
      setLimits(36, 72, 16, 64, 1, 16, 1500, 4000);
      result = (~t >> 2) * (2 +
         (a & 2 * t * (7 & t >> 10)) <
         (b & t * ((3 & t >> c) + 2)));
      break;
    case 2:
      // wiretapped https://www.noisebridge.net/wiki/Bytebeat (1+(t>>10)%7)*(t*(1+(t>>13)%4)%(24+9*(t>>14)%8)&16)*10
      setLimits(4, 16, 8, 32, 1, 64, 1500, 5000);
      result = (1 + (t >> 10) % 7) * (t * (1 + (t >> a) % 4) % (b + 9 * (t >> c) % 8)) * (c * 5);
      break;
    case 3:
      // wiretapped, too u11*(t*(1|(t>>10-(t>>17)%4)%8)&(8<<(t>>13)%4)*(1|(t>>15)%8))*(t>>10)
      setLimits(1, 10, 1, 8, 1, 16, 1500, 5000);
      result = 11 * (t * (1 | (t >> a - (t >> 17) % b) % c) & (8 << (t >> 13) % b) * (1 | (t >> 15) % 8)) * (t >> 10);
      break;
    case 4:
      // variation on 45 MAKE this TWO
      setLimits(0, 32, 0, 32, 0, 32, 3000, 4000); // aMin, aMax, etc
      result = ( ~t >> 2 ? ~t >> 3 : ~t >> 2) *
               ( (127 & t * ( b & t >> 10) ) <
                 (245 & t * ( 2 + ( c & t >> a ) ) ) );
      enc_offset = 2;
      break;
    case 5:
      // variation on 45 MAKE this ONE
      setLimits(0, 32, 0, 32, 0, 32, 3000, 4000); // aMin, aMax, etc
      result = ( ~t >> 7 ? ~t >> 3 : ~t >> 4) * ( (245 & t * ( b & t >> 10) ) < (127 & t * ( 2 + ( c & t >> a ) ) ) );
      break;
    case 6:  // poetaster twisted calliope distortion can rock :)
      if (t >= 65536)t = 0;
      setLimits(6, 24, 1, 15, 2, 32, 3000, 5000);
      result = (  t * b & c / (a << 2) | t * b & t >> c | t * ( c + b ) & t >> a) * 96;
      enc_offset = 2;
      break;
    case 7:  //FINE move to rythmical
      setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
      bb39_set(a, b);
      result =  ( bb39() & t >> c ) * 64;
      break;

    case 8: // Great long as 6
      //if (t >= 65536)t = 0;
      setLimits(1, 64, 1, 64, 16, 32, 1500, 3000);
      bb8_set(a, b);
      result = (bb8() | t >> c) * 64;
      break;
    case 9: // FINE
      // pad melodies 2 & 3 part with noise crackle on c
      setLimits(1, 68, 1, 68, 16, 64, 3024, 4000);
      bb35_set(a, b);
      result = (bb35() | t >> c) * 64;
      enc_offset = 2;
      break;
    case 10: // ascending
      //https://www.pouet.net/topic.php?post=587236 ((t*((t>>12)^((t>>12)-1)))&(t>>5)^(t>>6))+t+128
      //if (t >= 65536)t = 0;
      setLimits(1, 16, 1, 16, 12, 24, 1500, 4000);
      result = (
          (t * ((t >> 12) ^ ((t >> c) - a))) &
          (t >> 5) ^ (t >> 6)) * b - (2 * a) * 10;// + t + 128;
      break;
    case 11:  //FINE (was: noisy case 4)
      // poetaster techno stuff but slow it down and it's rockin
      if (t >= 65536)t = 0;
      setLimits(4, 8, 1, 8, 8, 18, 3000, 4000);
      result =  (t & t >> b | t << b >> c) ^ ( t  &  t >> a | t << a >> b) & ( t & t >> c | t << c >> a) * 12 ;
      break;



    case 12:  // very slow drones
      if (t >= 65536)t = 0;
      // poetaster helicopters has some arps with b in the middle, various! can also humm with bells.
      setLimits(8, 24, 1, 16, 1, 10, 3000, 5000);
      result =  ( (t >> a) - ( t >> b & t )  + ( t >> t &  b ) ) +
                ( t * ((t >> c) & a ) );
      break;
    case 13:  //FINE 
      // started with vizmut paper pp. 5 https://arxiv.org/pdf/1112.1368.pdf = hacked to bits :)
      if (t >= 65536)t = 0;
      setLimits(2, 32, 2, 32, 2, 7, 1500, 3000);
      result =   t - b & ( ( t >> a | t >> b ) )
               ^ t - c & ( ( t >> b | t << c * 2 ) )
               ^ t - a & ( ( t >> c | t >> 3 ) ) ;
      enc_offset = 2;
      break;

    case 14:  //FINE  has two parts which need to be normalized
      // rythm bit //https://www.blogger.com/profile/02935728280207314233
      if (t >= 65536)t = 0;
      setLimits(4, 16, 2, 16, 2, 16, 1500, 4000);
      // previous version (pre-normalization), kept for A/B audio testing:
      // result = ((t < 16384) ? (t * a & t * 2 >> b) : (t < 32768) ? (t * a & t * 2 >> c) : (t < 49152) ? (t * (b)&t * 2 >> a) : (t < 65536) ? (t * (b)&t * 2 >> c) : 0 ) * 32;
      result = ((t < 16384) ? ((t * a & t * 2 >> b) << b)
              : (t < 32768) ? ((t * a & t * 2 >> c) << c) / 2
              : (t < 49152) ? ((t * (b) & t * 2 >> a) << a) / 3
              : (t < 65536) ? ((t * (b) & t * 2 >> c) << c) / 4 : 0);
      enc_offset = 1;
      break;
    case 15:  //FINE move to rythmical
      setLimits(1, 228, 1, 228, 2, 8, 3070, 5000);
      bb1_set(a, b);
      result =  ( bb1() & t >> c ) * 128;
      break;

    case 16:  //FINE move to rythmical
      setLimits(8, 24, 8, 24, 1, 8, 1500, 4000);
      bb7_set(a, b);
      result =  ( bb7() & t >> c ) * 96;
      break;

    case 17:  //FINE 
      setLimits(1, 228, 1, 228, 1, 8, 1500, 3000);
      bb8_set(a, b);
      result =  ( bb8() & t >> c ) * 64;
      break;
    case 18:  //FINE 
      setLimits(1, 228, 1, 228, 1, 8, 1500, 3000);
      bb9_set(a, b);
      result =  ( bb9() & t >> c ) * 96;
      break;
    case 19:  //FINE
      setLimits(1, 228, 1, 228, 1, 8, 1500, 3000);
      bb11_set(a, b);
      result =  ( bb11() & t >> c ) * 96;
      break;
    case 20:  //FINE move to rythmical
      setLimits(1, 228, 1, 228, 1, 8, 2000, 4000);
      bb14_set(a, b);
      result =  ( bb14() & t >> c ) * 96;
      break;
    case 21:  //FINE move to rythmical
      setLimits(1, 228, 1, 228, 1, 8, 3056, 4000);
      bb16_set(a, b);
      result =  ( bb16() & t >> c ) * 128;
      break;
    case 22:  //FINE
      setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
      bb18_set(a, b);
      result =  ( bb18() & t >> c ) * 96;
      break;

    case 23:  //FINE move to rythmical
      setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
      bb30_set(a, b);
      result =  ( bb30() & t >> c ) * 128;
      break;
    case 24: // noisio tribute the next 3
      // wavetable sine. could probably add a bunch of (t&15)*(-t&15)*(((t&16)/8)-1)*128/65+128
      setLimits(0, 256, 0, 256, 0, 256, 1500, 4000);
      tune = 404 - a;
      tune = tune << 3;
      freq[0] = a + tune;
      freq[1] = b + tune;
      freq[2] = c + tune;
      for (int i = 0; i < 3; i++) {
        Acc[i] += freq[i];
      }
      result = ( pgm_read_byte(&sine256[Acc[0] >> 8]) + pgm_read_byte(&sine256[Acc[1] >> 8]) + pgm_read_byte(&sine256[Acc[2] >> 8]) ) / 3 * 128;
      // too quiet (sine amp only ~+/-43) - louder: result = ( pgm_read_byte(&sine256[Acc[0] >> 8]) + pgm_read_byte(&sine256[Acc[1] >> 8]) + pgm_read_byte(&sine256[Acc[2] >> 8]) ) / 3 * 128;
      break;
    case 25:
      setLimits(0, 256, 0, 256, 0, 256, 4000, 6000);
      tune = 404 - a;
      freq[0] = a * a ;
      freq[1] = (b + 64) * a;
      freq[2] = (c + 64) * a;
      for (int i = 0; i < 3; i++) {
        Acc[i] += freq[i];
      }
      //result = ( pgm_read_byte(&sine256[Acc[0] >> 8]) + pgm_read_byte(&sine256[Acc[1] >> 8]) + pgm_read_byte(&sine256[Acc[2] >> 8]) ) / 3;
      result = ( pgm_read_byte(&sine256[Acc[0] >> 8]) + pgm_read_byte(&sine256[Acc[1] >> 8]) + pgm_read_byte(&sine256[Acc[2] >> 8]) ) / 3 * 128;
      break;
   case 26:
      setLimits(0, 256, 0, 256, 0, 256, 1500, 4000);
      tune = 404 - a;
      freq[0] = a * a ;
      freq[1] = (b + 64) * a;
      freq[2] = (c + 64) * a;
      for (int i = 0; i < 3; i++) {
        Acc[i] += freq[i];
      }
      //result =  ( ((Acc[0] >> 8) & 0x80 ) + ((Acc[1] >> 8) & 0x80 ) + ((Acc[2] >> 8) & 0x80 ) ) / 3;
      result = ( ((Acc[0] >> 8) & 0x80 ) + ((Acc[1] >> 8) & 0x80 ) + ((Acc[2] >> 8) & 0x80 ) ) / 3 * 128;
      break;
  }

}

void noisy(int pb3) {
  switch (pb3) {
    case 1:  //FINE
      setLimits(1, 228, 1, 228, 1, 8, 1500, 3000);
      bb17_set(a, b);
      result =  ( bb17() & t >> c ) * 64; 
      break;
    case 2: // FINE 
      // // poetaster fx goes long not like th original nice variety http://www.pouet.net/topic.php?which=8357&page=17#c389829",
      // (t*(t>>12)*64+(t>>1)*(t>>10)*(t>>11)*48)>>(((t>>16)|(t>>17))&1
      setLimits(1, 16, 1, 16, 1, 16, 3000, 4000);
      result = shr( ( t * shr(t, c) * 64 + shr(t, 1) * shr(t, b) * shr(t, 7) * 48 ), ( ( (shr(t, 16) | shr(t, a)) + 1) * 12 ) );
      break;
    case 3:  // FINE 
      // poetaster descending / ascending bleep arps, lasers, a high bass run
      setLimits(1, 24, 1, 12, 1, 16, 1500, 3000);
      result = t - ((t & ((shr(t, a)))) + ( a | shr(t, c) )) & shr(t, c + 1) | shr(t, b) & (t * shr(t, a)) * 8;
      break;
    case 4: // FINE
      setLimits(1, 16, 1, 16, 12, 32, 3056, 4000);
      bb23_set(a, b);
      //result =  bb23() - c;
      result = (bb23() | shr(t, c) ) * 64;
      break;
    case 5:  // needs a bit of tempo poetaster mad techno helicopter bird flock this is an evil hack.
      setLimits(1, 16, 1, 16, 0, 16, 1500, 3000);
      result =    ( t / ( a * b ) ) & ( ( t >> a ) & t >> b ) * ( t << c) + a ^ ( t >> (t / b ) ) ;//^ ( t >> ( 16 * c ) ) ;
      enc_offset = 2;
      break;
    case 6:  // pulses and mana, mana.three controls can cross conflict or harmonize nice. turn c up first
      if (t >= 65536)t = 0;
      setLimits(1, 16, 1, 16, 1, 16, 1500, 4000);
      result = ((uint8_t)(t *  t << 1 & (t & 7 ? t >> 3 : t >> c) ^ ((t >> 7 ? 2 : b) & t >> (c + a)) | t + ((t ^ t >> 13)) | a * t >> b ^ t & c) << 8) - 32768;
      break;
    case 7: // variation t+(t&1)+(t>>5)*(t>>1)/1|t>>4|t>>8  nice bass drones with whirring open hats? or damped cymbals https://dollchan.net/btb/res/3.html#258
      setLimits(3, 10, 1, 8, 5, 12, 1500, 4000);
      result = ((uint8_t)(( t + ( t & 1) + safediv(shr(t, a) * shr(t, 1), 1) | shr(t, b) | shr(t, c) ) * 12) << 8) - 32768;
      break;
    case 8:  //FINE (was: rythmical case 19)
      // https://www.pouet.net/topic.php?post=589098
      setLimits(1, 11, 1, 11, 1, 11, 1500, 4000);
      result = t * (shr((int32_t)0xC298C298C298, shr(t, a)) & shr(t, b)) & shr(t, c);
      break;
    case 9:  //FINE (was: noisy case 12)
      setLimits(1, 68, 1, 68, 16, 64, 1500, 3000);
      bb19_set( a, b);
      result = (bb19() | t >> c) * 32;
      break;
    case 10:  // borked poetaster pulse drone 
      setLimits(1, 32, 1, 24, 16, 32, 2000, 6000);
      result = ((int32_t)(((uint32_t)(((t * a) & ( shr(t, 5) | shl(t, 2) )  ) | ( (t * b) & ( shr(t, 4) | shl(t, 3))) | ((t * c) & ( shr(t, 3) | shl(t, 4) ) ) * 12 ) >> 8) & 0xFF) << 8) - 32768;
      break;
    case 11:  // move to melodic
      // beyon http://countercomplex.blogspot.com/2011/10/algorithmic-symphonies-from-one-line-of.html?showComment=1318081308422#c4945456935852459432
      setLimits(1, 16, 1, 32, 6, 12, 1500, 3000);
      result = ((uint8_t)(shr(t, 6) ^ t & 37 | t + (t ^ shr(t, a)) - t * ((safemod(t, 24) ? 2 : 6)&shr(t, b))^shl(t, 1) & (t & 598 ? shr(t, 4) : shr(t, c)) *64) << 8) - 32768;
      break;
    case 12: //FINE
      // RYTHM !https://www.pouet.net/topic.php?post=587236 (115|t)* (256 - (t>>(9 - 2*((t>>14)%2) )) ) * ((256-(t>>4)%256))/256
      setLimits(1, 12, 8, 16, 1, 11, 1500, 4000);
      result = (115|t)* (256 - (t>>(a - 2*((t>>b)%2) )) ) * ((256-(t>>c)%256))/256;
      //  t * (0xC298C298C298 >> (t >> a)&t >> b)&t >> c * 24;
      break;
    case 13:  //FINE
      // http://entropedia.co.uk/generative_music/#v3b64K0otKS3KU9AoUdMosbMz09TWKLGx0QCxDQ014yAMY01tY03NGgjHRNXMBKQKxNTU1FTT0AUyTTU1rRX0tRRCihKTsxWcixLTSioVkioVAhJLcxQ8EitTixW09AE=
      setLimits(1, 8, 11, 16, 1, 24, 4000, 8000);
      result = (t & shr(t, 6) + (shl(t, (shr(t, 11) ^ (shr(t, b) + a))) | ((shr(t, safemod(c, 64)) + shr(t, c)))) & (shr(-t, 5))) * 32;
      //result = (t&(t>>6)+(t<<((t>>11)^((t>>13)+3))|((t>>14%64)+(t>>14)))&(-t>>5));
      break;
    case 14:  //FINE 
      setLimits(1, 228, 1, 228, 2, 8, 1500, 4000);
      //SRATE = 2408;
      bb3_set(a, b);
      result =  ( bb3() & shr(t, c) ) * 64;
      break;
    case 15:  //FINE (was: nybly case 13)
      setLimits(1, 228, 1, 228, 1, 8, 2000, 4000);
      bb12_set(a, b);
      result =  ( bb12() & shr(t, c) ) * 64; 
      break;
    case 16:  //Fine (was: nybly case 23)
      setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
      //SRATE = 2920;
      bb24_set(a, b);
      result =  ( bb24() & shr(t, c) ) * 64; 
      break;
    case 17:  //FINE (was: nybly case 25)
      setLimits(1, 228, 1, 228, 1, 8, 1500, 3000);
      //SRATE = 3560;
      bb26_set(a, b);
      result =  ( bb26() & shr(t, c) ) * 64; 
      break;
    case 18:  //FINE (was: nybly case 26)
      setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
      //SRATE = 3560;
      bb27_set(a, b);
      result =  ( bb27() & shr(t, c) ) * 64; 
      break;
    case 19:  //FINE (was: nybly case 28)
      setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
      //SRATE = 2024;
      bb29_set(a, b);
      result =  ( bb29() & shr(t, c) ) * 64;
      break;
    case 20:  //FINE 
      //if (t >= 65536)t = 0;
      // poetaster can do techno ! it's great when you find it ;)
      setLimits(0, 15, 0, 11, 0, 9, 1500, 3000);
      result = ( ( (t >> 9 ? a : b) & t * (t >> b) % (t >> c) - (t >> b) ) * (t >> a) ) ;
      break;
    case 21:  //FINE move to first place?
      setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
      bb19_set(a, b);
      result =  ( bb19() & t >> c ) * 32; 
      break;
    case 22:  //FINE  
      // yeah, it's nice and evolves a lot :)
      setLimits(1, 68, 1, 68, 0, 32, 3056, 3520);
      bb17_set(a, b);
      result = (bb17() | t >> c) * 32;
      break;
    case 23:  //FINE move to melodic
      setLimits(1, 228, 1, 228, 2, 8, 3056, 4000);
      bb2_set(a, b);
      result =  ( bb2() & t >> c ) * 32;
      break;
  }
}




// These are not really useful. DISABLED 2026-12-29 after device testing:
// removed from banks[]/dispatch, kept here for reference only.
//
// Ogham banks (from /ogham/firmware/src/formulas.h, MIT, stevec64).
// Percussive F40-F59 and rhythmic F60-F79, transcribed verbatim: int32
// arithmetic, JS-masked shifts, div/mod by zero yielding zero, only the
// low 8 bits used. The 8-bit result is scaled to int16 as
// ((uint8_t)expr << 8) - 32768, the mapping used by noisy() cases 6/7
// and 10/11. a and b run 1..32; c is unused. 

void oghamPercussive(int prog) {
  int32_t i = (int32_t)t;

  switch (prog) {
    case 1:  // BORKeD F40 percussive - Recursive Descent (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(safemod((a ^ (141 * a)), (safemod((a * b), (i ^ ((shr(i, 70) + 32) + (186 ^ (((~(32 ^ 2048)) & shr(((safemod(i, safediv(i, 121)) + (i ^ b)) ^ i), i)) | shl(a, safemod((-131), safediv(194, 173)))))))) - i))) << 8) - 32768;
      break;
    case 2:  // BORKED F41 percussive - V8 Fall (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(safemod((a * b), ((-safemod((114 - (i + i)), (safediv(shr(137, (i + (shr(125, a) | (b ^ b)))), ((57 | (-171)) ^ a)) ^ ((-(~shr(shl(shl(((-75) ^ 209), (i | b)), (~shl(42, (b | a)))), i))) ^ a)))) ^ i))) << 8) - 32768;
      break;
    case 3:  // BORKED F42 percussive - Crash Breakdown (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(safediv((~((safediv(((i + 109) | ((((safediv(safemod((i * (16 ^ a)), (((a * b) | ((~a) - b)) - 16384)), i) * 79) & 191) * a) * (-i))), (((i ^ i) - b) | 187)) * i) + (i - safediv(a, shl((((shr(i, 201) & a) + shl(106, 91)) ^ (~b)), 108))))), (~i))) << 8) - 32768;
      break;
    case 4:  // F43 percussive - Decent to Melody (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((9 - (safediv(((i * b) + (56 & shr((safemod((a - (i - i)), (i - ((-48000) + i))) + i), 130))), safediv(i, a)) - (i & safediv(i, 1024)))) + shr(a, i))) << 8) - 32768;
      break;
    case 5:  // BORKED F44 percussive - Phaser Snare (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((((safemod((safediv(((shr(66, (~i)) & safediv(i, 96)) + b), (i + safediv(safemod((25 ^ i), 1200), 32768))) & i), (i & 133)) & i) | safediv(i, b)) - safemod(i, safemod(i, a)))) << 8) - 32768;
      break;
    case 6:  // F45 percussive - Percussive Beat (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((((safemod(shr(105, (-a)), i) ^ b) ^ (b | (safemod((a * b), i) ^ i))) + safediv((56 | (~i)), 31))) << 8) - 32768;
      break;
    case 7:  // F46 percussive - Seq Crash (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((shr((shl(i, (i | (-2))) + 94), a) | safemod(i, a)) | (i ^ ((16384 & (i & b)) ^ (safemod((safemod(((~(-32768)) ^ a), i) & (i + (b ^ (-i)))), i) - (1000 + 154)))))) << 8) - 32768;
      break;
    case 8:  // F47 percussive - Phase Fall (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((safediv((safemod(shr(i, 128), a) * ((218 * b) ^ safediv(b, a))), i) + i) | (safemod((i & a), (164 - (b | i))) & (37 | i)))) << 8) - 32768;
      break;
    case 9:  // F48 percussive - Glitch Splash (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((safediv((b * ((safemod(shl(a, 199), ((133 + b) ^ i)) - 512) ^ i)), i) * b) ^ (i - i))) << 8) - 32768;
      break;
    case 10:  // F49 percussive - Hitting the Edge (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((safemod((i + (safemod((b | shr(a, (i * b))), b) ^ b)), 185) ^ safemod(shl(a, 71), i)) ^ (((shr((-i), 190) * b) - (4096 | a)) & (i + i)))) << 8) - 32768;
      break;
    case 11:  // F50 percussive - Dive Snare (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((a ^ safediv(shl(a, 53), (i + (safemod(i, safemod(i, b)) | b)))) | safediv(i, b))) << 8) - 32768;
      break;
    case 12:  // F51 percussive - Energetic Hit (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(safemod((b * a), ((safemod((32000 - safediv(b, ((-127) * a))), i) ^ (safemod(((24000 - (b * safemod((-a), 1200))) + i), i) & safemod(((24000 - (b * (~a))) + i), i))) | i))) << 8) - 32768;
      break;
    case 13:  // F52 percussive - Noisy Drone Out (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((safemod(16000, (~i)) ^ safediv(8000, (safediv(i, a) - safemod((600 + i), b))))) << 8) - 32768;
      break;
    case 14:  // F53 percussive - Ringmod Hit (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(safemod((24000 - (b * safemod((-a), 1200))), (safemod(5000, i) ^ (safediv(b, a) & (b + (24000 - (b * safemod((-a), safemod(shr((b | a), safemod(32768, i)), i))))))))) << 8) - 32768;
      break;
    case 15:  // F54 percussive - Broken Crash Tone (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((safediv((-((98 + (a * (-195))) * (safemod(i, ((-(safemod(102, (300 + i)) & i)) | a)) + safemod(i, (400 ^ b))))), i) + safediv(a, (safediv((95 | 70), b) & (~i))))) << 8) - 32768;
      break;
    case 16:  // F55 percussive - Angry Automaton (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((((((i ^ safediv((b ^ (i ^ shr(safediv((((safediv(150, (-a)) | (i | i)) - (86 - 122)) | safediv(((safediv(((-i) ^ (~b)), (-152)) & 145) & i), i)), shr(78, a)), ((10000 + i) - i)))), a)) * safediv(((-76) & (b * a)), (-i))) + (~i)) ^ i) ^ 128)) << 8) - 32768;
      break;
    case 17:  // F56 percussive - Cornflake Snare (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((safediv(shl(shl(i, safediv(shl((i | i), safediv(shl(i, shr(i, b)), a)), (188 * ((~53) + 43)))), 141), (i * i)) + (223 ^ a))) << 8) - 32768;
      break;
    case 18:  // F57 percussive - Crunch Into Drone (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(safemod((((shr((safemod(i, ((a - (171 | (~b))) - safemod(i, safemod((-i), (i - i))))) - 116), i) & ((i & 12000) - a)) ^ (a + (~((i ^ (-50)) & i)))) ^ shl((-(a - shr(23, (~b)))), 166)), i)) << 8) - 32768;
      break;
    case 19:  // F58 percussive - Classic Pew Hit (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((safediv((b * ((87 * a) + (~i))), i) * 110)) << 8) - 32768;
      break;
    case 20:  // F59 percussive - Aliasing Hit (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((b + (safemod(2000, i) * 127)) ^ ((a | ((b + a) ^ ((b + (safemod(3000, i) * 102)) + 44100))) | b))) << 8) - 32768;
      break;
  }
}

void oghamRhythmic(int prog) {
  int32_t i = (int32_t)t;

  switch (prog) {
    case 1:  // F60 rhythmic - High Freq Seq (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((safemod(shr(i, 165), ((185 | i) & safediv(i, (a * ((~i) + i))))) | shr((shl(((((a & i) + b) ^ 512) | i), shl((86 * i), b)) | (a & ((-((i | safemod(safediv((((~180) * i) | i), (b | i)), 97)) + i)) + 32768))), safemod((193 | i), (~i))))) << 8) - 32768;
      break;
    case 2:  // F61 rhythmic - Hidden Melody (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((safemod((i - (((safediv((b | i), a) ^ (safediv((136 - (-i)), (-i)) * i)) + i) | (92 | 91))), (i ^ (shr(safediv(a, i), 8000) | shl(184, i)))) ^ (~safediv(b, (i * 19)))) | safediv(i, 512))) << 8) - 32768;
      break;
    case 3:  // F62 rhythmic - Marching Ants (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((safediv((b * i), a) ^ ((shr(safediv((((safemod(((i * (214 - 117)) + a), b) & (~i)) - 122) * b), (31 + shl(a, i))), safediv(((((((-a) + (-16384)) ^ b) ^ i) + 223) * b), i)) + i) + i)) + i)) << 8) - 32768;
      break;
    case 4:  // F63 rhythmic - Blip Chopper (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((safediv((b * i), a) ^ (safediv((i ^ (-a)), (-i)) + i)) + i)) << 8) - 32768;
      break;
    case 5:  // F64 rhythmic - Radio Chatter (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(safemod(((shr(i, safediv((48000 | b), 187)) & (safemod((b - safediv(safediv(a, 3000), i)), 1) - ((79 | (b ^ 48000)) & shl(safediv((b * 133), i), ((22 ^ (safediv(i, b) + 4096)) * a))))) + (((600 * ((28 + 162) - b)) - (~a)) | (shl((222 | i), a) ^ 39))), (~a))) << 8) - 32768;
      break;
    case 6:  // F65 rhythmic - Phasing Bassline (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((i & (safediv(safemod((i - b), i), (32 & 1000)) ^ ((a | shr(shr((b & i), a), i)) + i))) ^ (-(~i)))) << 8) - 32768;
      break;
    case 7:  // F66 rhythmic - IDM Beat (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((((~safediv(((b + i) - shr(safemod(a, ((46 * (i * i)) & (i - b))), safediv(safemod(safemod((b - safediv(70, 54)), a), i), (i * 300)))), 35)) ^ i) | (i & safediv(87, (b | i))))) << 8) - 32768;
      break;
    case 8:  // F67 rhythmic - Chaos Arping (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(safemod(((b + safediv(i, shr(((38 & a) | ((shl(i, i) * 3) & (((i - i) & i) * ((i * shl(shr(i, ((-i) ^ i)), i)) & i)))), safediv(30, b)))) ^ i), i)) << 8) - 32768;
      break;
    case 9:  // F68 rhythmic - Glitch Bass (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((-(safemod(i, (~b)) - a)) ^ shr((i - safediv(i, shr(shr((-((43 * shr(shr(i, 206), b)) - i)), ((44100 ^ b) - i)), i))), (safediv(i, 56) ^ shr(shr(a, i), (~(77 - i))))))) << 8) - 32768;
      break;
    case 10:  // F69 rhythmic - Pulsing Gnat (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((shr(((((~i) - i) & shr(shr((68 | (a - safemod(i, 194))), shr(25, 205)), 218)) - shr(i, ((safemod((i - (~(~12))), 16384) | i) * 51))), i) ^ b)) << 8) - 32768;
      break;
    case 11:  // F70 rhythmic - 8 Bar Glitch Sync (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((shr(i, (safemod(16000, (b * (i | (~(-5000))))) ^ (shr(8000, shr(a, i)) | safediv(b, shr((a | i), (109 * 171)))))) - safemod(b, ((a ^ i) & (i * 77))))) << 8) - 32768;
      break;
    case 12:  // F71 rhythmic - Scratch Throb (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(safemod(((2500 ^ shr(a, (~(-i)))) + i), (i - ((((((i ^ 1024) * a) | safediv(i, 49)) - (16000 + (i ^ i))) + safemod(safemod(b, safediv(60, (shl(safediv(140, shr(a, (144 - i))), safemod(a, i)) + 176))), shl(b, 195))) | safediv((((-i) ^ 1200) + i), b))))) << 8) - 32768;
      break;
    case 13:  // F72 rhythmic - Grain Period (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(shr((shr((i * i), (6 + shr(a, 6))) & 255), shr(safemod(i, (600 + shl(b, 3))), 8))) << 8) - 32768;
      break;
    case 14:  // F73 rhythmic - Cycling Hits (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((safemod((safemod((85 ^ shr(109, 188)), (i - (b ^ a))) * a), b) | shl(shl((((~i) | safediv((~i), a)) ^ i), (i | shr(i, 12000))), b)) - (i + shr(48000, shr(i, shr(safediv(i, a), (shr(b, 50) & b))))))) << 8) - 32768;
      break;
    case 15:  // F74 rhythmic - Emergency (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((safediv(i, b) | (a * (~i))) | shl((((a * b) + i) - a), 13))) << 8) - 32768;
      break;
    case 16:  // F75 rhythmic - Crash and Beat (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((((i - (safediv((safemod(32768, i) - (((i - shr((~i), b)) * 33) ^ ((38 - 40) | safemod((((-i) + ((~i) + a)) ^ i), i)))), shr(i, (196 ^ shr(i, a)))) + 97)) | i) - (((safemod(10000, i) - i) + 159) | (i ^ i))) + ((b | safemod((i | i), a)) ^ i))) << 8) - 32768;
      break;
    case 17:  // F76 rhythmic - Four on the Glitch (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((safediv(shl(shl(safemod((i + i), i), a), 38), 143) - (i + (b ^ (i ^ safediv(i, safediv((~i), ((-(a - (((~i) + i) - i))) | i)))))))) << 8) - 32768;
      break;
    case 18:  // F77 rhythmic - Elemental Loop (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((safediv((i ^ (i * b)), a) | safediv(i, b))) << 8) - 32768;
      break;
    case 19:  // F78 rhythmic - Electro Chatter (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)((shl((shr(i, (~186)) + (i | b)), (safemod(safediv((shl(shr(i, a), i) * safediv((10000 + i), (safediv(179, i) - 91))), i), i) & (b & i))) ^ safemod(300, shr(((i & a) & (i ^ 132)), ((i * 148) + i))))) << 8) - 32768;
      break;
    case 20:  // F79 rhythmic - Algorunning (ogham, stevec64)
      setLimits(1, 32, 1, 32, 1, 32, 4000, 16000);
      result = ((uint8_t)(((181 & ((i ^ ((a * (b & safediv(i, 200))) - ((i ^ i) & 8192))) ^ (i * (~(~((-76) + a)))))) | ((185 * (shr(2000, (-204)) & i)) | safediv((b + i), b)))) << 8) - 32768;
      break;
  }
}

/*    case 29: //saw phase in honour of https://ressources.labomedia.org/_media/bytebeats_beginners_guide_ttnm_v1-5.pdf
     setLimits(48, 72, 32, 64, 8, 48);
     result = t % a | t % b | t % c;
      break;
    case 22:  //FINE (was: noisy case 9)
      // poetaster also a drone, but melodic basic with perc blurbs hh hits goes to techno with 3 part development
      setLimits(1, 16, 1, 16, 16, 96, 4000, 6000);
      if (t >= 65536)t = 0;
      result =  ( t >> a | t - b ) & ( t - a | t >> b ) * c;
      enc_offset = 3;
      break;
         case 8: //  BROKEN
      // base arps.  http://www.pouet.net/topic.php?which=8357&page=9#c388930",
      if (t >= 65536)t = 0;
      setLimits(8, 16, 8, 16, 15, 32 , 1500, 3000);
      result =   ( t * ( ( a + ( 1 ^ t >> 10 & b ) ) * ( b + ( a & t >> 14 ) ) ) ) | ( t >> c  ) * 32;
      enc_offset = 1;
      break; 
         case 20:  //FINE BORKED
      //if (t >= 65536)t = 0;
      setLimits(1, 6, 1, 12, 1, 12, 1500, 5000);
      result = t * ((t >> 7 ? a : c ) & t >> a ) ^ t << 1 & (t & 7 ? t >> 5 : t >> c) - b * t >> 3 ^ t & (42 - b) * 8;
      break; 
      
         case 24:  //FINE (was: nybly case 21)
      setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
      bb20_set(a, b);
      result =  ( bb20() & t >> c ) * 64; 
      break; 
      
      */

      /*
        case 17: // 216  t*(t^t+(t>>15|1)^(t-1280^t)>>10); http://viznut.fi/demos/unix/bytebeat_formulas.txt
        setLimits(1, 9, 12, 18, 320, 640);
        result = t * (t ^ t + (t >> b | a) ^ (t - c ^ t) >> 10);
        break;
        case 20:  //poetaster requires 4* normal speed // does not seem to work (was: rythmical case 7)
        setLimits(32, 39, 32, 47, 32, 58);
        result = t * ( ( ( t >> 11 * a / 27 ) & ( ( t >> 11 * b / 27 ) - 1 ) ^ 7) * 11 * c / 27);
        //result = t * ( ( ( t%2? t>>11*a/27: t>>11*a/9 ) ^ ( ( t >> 11*b/9 ) - 1 ) ^ 7) ^ 11*c/9);
        break;*/
      /*
        case 22:  //xpansive 2011-09-29 https://www.pouet.net/topic.php?which=8357&page=3#c388375 (was: noisy case 10)
        // t * (t >> 8 | t >> 9) & 46 & t >> 8 ^ (t & t >> 13 | t >> 6);
        setLimits(40, 56, 1, 9, 0, 16);
        result = t * (t >> 8 | t >> 9) & a & t >> 8 ^ (t & t >> c | t >> b);
        break;
      */
      /*
        case 24:  //https://www.pouet.net/topic.php?post=401900 (z=3*t>>t/4096%4&-t%(t>>16|16)*t>>14&8191)/(z>>6|1)*4 (was: noisy case 17)
        setLimits(1, 7, 1, 9, 11, 24);
        result = (z = b * t >> t / 4096 % 4 & -t % (t >> c | c) * t >> 14 & 8191) / (z >> 6 | a) * 4;
        break;
      */



// =====================================================================
// BORKED cases - pulled out of the active switches and commented out.
// Each block notes the function and case number it came from.
// =====================================================================
/*
 *    case 1: // BORKED
      setLimits(1, 16, 1, 8, 1, 16, 1500, 4000 );
      result =  t >> 4 ^ t & c | t + (t ^ t >> 8) - t * ((t >> 3 ? b : a) & t >> ( 5 - ( b >> 1 )  ) ) * 24;
      // ^ t << 1 & (a & 12 ? t >> 4 : t >> 10)
      break;
    case 2:  // BORKED
      // always sirens noisy based on https://www.pouet.net/topic.php?post=388938
      setLimits(1, 16, 1, 16, 1, 16, 1500, 4000); // aMin, aMax, etc
      //result =  (t >> 3 & a) + (t * ( 0xC4 + a >> ( t >> 3 % b) & (13 + c) ) | t >> c ) + (int)cos( t * 0xC4 + b);
      result = t ^ ( t >> c) - t | t >> a * t<<1 & (t&3 ? t >> b: t >> 13 ) ^ ( (t >> 3 ? 8 : 3 ) & t >> 128) * 24;
      break;

    case 8:   BROKEN
       base arps.  http:www.pouet.net/topic.php?which=8357&page=9#c388930",
      if (t >= 65536)t = 0;
      setLimits(8, 16, 8, 16, 15, 32 , 1500, 3000);
      result =   ( t * ( ( a + ( 1 ^ t >> 10 & b ) ) * ( b + ( a & t >> 14 ) ) ) ) | ( t >> c  ) * 32;
      enc_offset = 1;
      break;

 --- was: rythmical, case 3 ---
     case 3: // BORKED move to noise
       setLimits(1, 32, 1, 32, 1, 32, 1500, 3000);
       result = t >> (2 * a) ^ t & c | t + (t ^ t >> 21) - t * ((t % 8 ? b : a) & t >> ( 8 - ( b >> 5 )  ) ) * 24;
       break;


 --- was: rythmical, case 8 ---
     case 8: // BORKED?
       // started with vizmut paper pp. 6 https://arxiv.org/pdf/1112.1368.pdf // modified to keep from crashing :) divisions replaced with multiplication :)
       setLimits(8, 12, 1, 12, 1, 12, 1500, 3056);
       result = t >> 4 |  t & (  ( t >> c ) / ( t >> b - ( t >> a ) & - t >> 7 - ( t >> 15 ) ) ) * 24;
       //       t >>4  | t &  (  ( t >> 5 ) / ( t >> 7 − ( t >> 15 ) & − t >> 7 − ( t >> 15 ) ) )
       break;

 --- was: rythmical, case 13 ---
     case 13: // BORKED slow
       // droid http://www.pouet.net/topic.php?which=8357&page=10#c388999
       setLimits(3, 8, 3, 8, 3, 8, 1500, 4000);
       result = t >> a & 1 ? t >> b : -t >> c;
       enc_offset = 4; // set speed :)
       break;

--- was: rythmical, case 23 ---
     case 23: // BORKED
       // http://viznut.fi/demos/unix/bytebeat_formulas.txt
       setLimits(1, 8, 1, 16, 16, 24, 1500, 4000);
       result  = t * ((t >> a) + 20) * t >> 14 * t >> b >> t * c * 24;
       //enc_offset = 1;
       break;

 --- was: melodious, case 4 ---
    case 4:  // BORKED
       //VISMUT  https://forum.arduino.cc/t/one-line-algorithmic-music/73409
       // (t * (4 |t >> 13 & 3 ) >> ( ~t >> 11 & 1)  & 128  | t * ( t >> 11 & t >> 13 ) * ( ~t>> 9 & 3 ) & 127 ) ^ ( t & 4096 ? ( t * ( t ^ t % 255 ) | t >> 4 ) >> 1 : t >> 3 |( t &8192 ? t << 2 : t ) )
       setLimits(1, 13, 1, 15, 1, 11, 1500, 4000);
       result = (t * (4 | t >> 13 & b ) >> ( ~t >> 11 & 1 ) & 128 | t * ( t >> a & t >> 13 ) * ( ~t >> c & 3 ) & 127 ) ^ ( t & 4096 ? ( t * ( t ^ t % 255 ) | t >> 4 ) >> 1 : t >> 3 | ( t & 8192 ? t << 2 : t ) );
       break;

 --- was: melodious, case 20 ---
     case 20:  // BORKED
       // poetaster drone, organ, perc
       setLimits(1, 8, 1, 16, 1, 8, 4000, 8000);
       result = ( ( t * a & t >> 4 ) | ( t * b & t >> 7 ) | ( t * c &  t) ) - ( t >> b ? 13 : 8) * 32;
       enc_offset = 3;
       break;

 --- was: melodious, case 23 ---
     case 23: // BORKED
       // t>>4|t*t*(t>>6&8^8)*(t>>11^t/3>>12)/(7+(t>>10&t>>14&3)) https://www.pouet.net/topic.php?post=401683
       setLimits(11, 24, 8, 16, 8, 24, 3072, 4000);
       result = t >> 4 | t * (t >> 6 & 8 ^ 8) * (t >> a ^ t / 3 >> 12) / (7 + (t >> b & t >> c & 3));
       //result =  t>>4|t*t*(t>>6&8^8)*(t>>11^t/3>>12)/(7+(t>>10&t>>14&3));
       break;

 --- was: melodious, case 24 ---
     case 24: // BORKED
      //https://www.pouet.net/ ((t>>6)&(t<<3)/(t*(t>>11)%(3+((t>>16)%22))))
      setLimits(3, 9, 8, 16, 8, 16, 1500, 3000);
       //result = ((t >> a) & (t << 3) / (t * (t >> 11) % (3 + ((t >> c) % (b * 11)))));
       result = ((t >> a) & (t << 3) / (t * (t >> b) % (3 + ((t >> 16) % c))));
       //result = ((t>>6)&(t<<3)/(t*(t>>11)%(3+((t>>16)%22))));

       enc_offset = 2; // set speed
       break;

 --- was: melodious, case 25 ---
     case 25: // BORKED
       //https://www.pouet.net/topic.php?post=587236 (t>>(4+(1&t>>(5*(1+(t>>(11-(1&t>>(11+(1&t>>13))))))))))
       setLimits(1, 5, 11, 22, 11, 16, 1500, 4000);
       result = (t >> (4 + (a & t >> (5 * (a + (t >> (11 - (1 & t >> (b + (a & t >> c)))))))))) * 24;
       //result = (t>>(4+(1&t>>(5*(1+(t>>(11-(1&t>>(11+(1&t>>13))))))))));
       break;

 --- was: noisy, case 11 ---
     case 11:  // BORKED
       // started with vizmut paper pp. 6 https://arxiv.org/pdf/1112.1368.pdf
       setLimits(1, 16, 1, 16, 1, 16, 1500, 4000);
       result = t - b & ( (t >> a | t << 4 ) ) ^ t - c & ( ( t >> b | t << 3 ) ) ^ t - a & ( ( t >> c | t << 2 ) ) * 24 ;
       enc_offset = 2;
       //result = (int)(t/1e7 * t * t + c ) % 127 | t >> c ^ t >> b | t % 127 + ( t >> a ) | t ;
       break;
     // the bb funcs are from nyblybyte.h

 --- was: noisy, case 13 ---
     case 13: // BORKED?
       // it evolves noisy. lots of breaks to silence
       setLimits(1, 68, 1, 68, 1, 16, 1500, 4000);
       bb39_set(a, b);
       result =  bb39() |  t >> c * 128;
       break;

 --- was: noisy, case 16 ---
    case 16:// ?? borked
       setLimits(1, 16, 1, 16, 0, 16, 1500, 4000);
       bb33_set(a, b);
       //result =  bb33() >>  c;
       result = (bb33() - c) * 128;
       break;

 --- was: noisy, case 18 ---
     case 18:  // BORKED 
       // poetaster a synth lead with breaks, and stuff :) c 12 oclock and it starts being a wave form
      setLimits(1, 16, 1, 32, 0, 16, 1500, 3000);
       result = (t >> 3 ? b : a) * t >> c ^ t % c | t + (t ^ t >> a) * c;
       enc_offset = 2;
       break;

 --- was: nybly, case 1 ---
     case 1: // BORKED
       setLimits(1, 228, 1, 228, 2, 16, 1500, 2392);
       bb0_set(a, b);
       result =  ( bb0() & t >> c ) * 128;
       break;


 --- was: nybly, case 6 ---
     case 6: //  BORKED to melodic
       setLimits(1, 228, 1, 228, 1, 8, 2616, 4000);
       bb5_set(a, b);
       result =  ( bb5() & t >> c ) * 128;
       break;

 --- was: nybly, case 7 ---
     case 7: // BORKED belongs in noise has long pauses
       setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
       bb6_set(a, b);
       result =  ( bb6() & t >> c ) * 128; 
       break;

 --- was: nybly, case 16 ---
     case 16: // BORKED rythmic
       setLimits(1, 228, 1, 228, 1, 8, 1500, 3048);
       //SRATE = 3176;
       bb15_set(a, b);
       result =  ( bb15() & t >> c ) * 128; 
       break;

 --- was: nybly, case 22 ---
     case 22: // BORKED
       setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
       //SRATE = 3816;
       bb21_set(a, b);
       //if (t >= 65536) t = 0;
       result =  ( bb21() & t >> c ) * 128; 
       break;

 --- was: nybly, case 27 ---
     case 27: // BORKED
       setLimits(1, 228, 1, 228, 1, 8, 1500, 4000);
       //SRATE = 2792;
       bb28_set(a, b);
       result =  ( bb28() & t >> c ) * 128;
       break;
*/

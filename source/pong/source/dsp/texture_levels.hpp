#pragma once

#include "source/effects/modulation_math.hpp"
#include "packed/tables.hpp"

namespace pong_texture {
using mod_fx::i32;
using mod_fx::u32;

constexpr u32 native_max_feedback=49145u;

inline u32 magnitude(i32 sample){
 return sample<0?0u-u32(sample):u32(sample);
}

// Signed 12-bit phase-independent quantization. Eight magnitude segments
// allocate more steps to the quiet part of the existing Q31 wet range.
// No dither, history bits, new gain stage, or side memory is required.
constexpr unsigned first_shift12=15u;
constexpr u32 first_step12=1u<<first_shift12;
constexpr u32 bias12=256u*first_step12;

// Decode the sign-independent magnitude segment in one fixed lookup.
// Full-scale negative reaches bucket 257; the old tree capped it at 7.
static constexpr uint8_t segment12[258]={
 0,0,1,1,2,2,2,2,3,3,3,3,3,3,3,3,4,4,4,4,4,4,4,4,
 4,4,4,4,4,4,4,4,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
 5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,6,6,6,6,6,6,6,6,
 6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
 6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
 6,6,6,6,6,6,6,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
 7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
 7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
 7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
 7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
 7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
};

inline i32 encode12(i32 sample){
 const u32 absolute=magnitude(sample);
 if(absolute<first_step12)return 0;
 const unsigned segment=segment12[(absolute+bias12)>>23];
 const u32 step=first_step12<<segment;
 const u32 base=(bias12<<segment)-bias12;
 const u32 code=256u*segment+((absolute-base+step/2u)>>(first_shift12+segment));
 const u32 limit=sample<0?2048u:2047u;
 const i32 retained=i32(code<limit?code:limit);
 return sample<0?-retained:retained;
}

inline i32 decode12(i32 code){
 if(code==-2048)return INT32_MIN;
 const u32 absolute=magnitude(code);
 const u32 interval=(256u+(absolute&255u))<<(first_shift12+(absolute>>8));
 const i32 sample=i32(interval-bias12);
 return code<0?-sample:sample;
}

// Exact forward map of the existing 8-bit thresholds. Below 1024
// index every magnitude. Above it at most one edge crosses a 32-word bin.
#include "encode8_lookup.inc"
inline u32 encode8(i32 sample){
 const u32 half=magnitude(sample)>>16;
 u32 code;
 if(half<1024u)code=encode8_small[half];
 else if(half==32768u)code=127;
 else{
  code=encode8_coarse[(half>>5)-32u];
  code+=half>=pong_codec_tables::threshold8[code+1u];
 }
 return code|((sample<0&&half)?128u:0u);
}
// Keep the signed nibble and its three loudest reconstruction values. Give
// quiet input three levels with usable returns. Every level's re-entry
// threshold exceeds its reconstruction multiplied by maximum Rally.
constexpr uint16_t threshold4[]={0,222,478,1000,2900,9000,19560,32768};
constexpr i32 level4[]={
 0,288*65536,600*65536,1280*65536,3800*65536,754248512,1281855104,INT32_MAX,
 0,-288*65536,-600*65536,-1280*65536,-3800*65536,-754248512,-1281855104,INT32_MIN,
};
inline i32 encode4(i32 sample){
 const u32 half=magnitude(sample)>>16;
 unsigned code=0;
 for(unsigned step=4u;step;step>>=1u){
  const unsigned upper=code+step;
  if(half>=threshold4[upper])code=upper;
 }
 return i32(code|((sample<0)?8u:0u));
}

inline i32 decode4(i32 code){
 return level4[u32(code)&15u];
}

inline u32 clean_send_ceiling(u32 feedback){
 constexpr u32 ceiling=49152u;
 const u32 room=mod_fx::unity-feedback;
 return room<ceiling?room:ceiling;
}

// Called only on imminent output overflow. With available less than
// required (at most 2^31), doubling the remainder fits in 32 bits.
inline __attribute__((noinline)) u32 rail_fraction(u32 available,u32 required){
 u32 remainder=available;
 u32 ratio=0;
 for(unsigned i=0;i<12u;++i){
  remainder<<=1;
  const u32 bit=remainder>=required?1u:0u;
  remainder-=required&(0u-bit);
  ratio=(ratio<<1)|bit;
 }
 return ratio<<4;
}

inline u32 wet_room(i32 dry,i32 wet,u32 reserve){
 const u32 room=wet<0?u32(dry)-0x80000000u:0x7fffffffu-u32(dry);
 return room>reserve?room-reserve:0u;
}
// A shared stereo gain only needs one division, even if both channels
// hit their limits. Compare exact fractions before their 12-bit rounding.
struct WideProduct {u32 high,low;};
inline WideProduct wide_product(u32 a,u32 b){
 const u32 lo=(a&65535u)*(b&65535u);
 const u32 cross_a=(a>>16)*(b&65535u),cross_b=(a&65535u)*(b>>16);
 const u32 mid=(lo>>16)+(cross_a&65535u)+(cross_b&65535u);
 return {(a>>16)*(b>>16)+(cross_a>>16)+(cross_b>>16)+(mid>>16),
         (mid<<16)|(lo&65535u)};
}
inline __attribute__((noinline)) bool left_is_tighter(u32 left_room,u32 left_signal,u32 right_room,u32 right_signal){
 const auto a=wide_product(left_room,right_signal),b=wide_product(right_room,left_signal);
 return a.high<b.high||(a.high==b.high&&a.low<=b.low);
}
inline __attribute__((noinline)) u32 clipped_stereo_gain(u32 a,u32 b,u32 x,u32 y){
 const bool limit_l=x>a,limit_r=y>b;
 if((limit_l&&!a)||(limit_r&&!b))return 0;
 if(limit_l&&(!limit_r||left_is_tighter(a,x,b,y)))return rail_fraction(a,x);
 return rail_fraction(b,y);
}
inline __attribute__((always_inline)) void mix_wet(i32 dry_l,i32 dry_r,i32 wet_l,i32 wet_r,i32& left,i32& right,u32 reserve=0){
 const u32 a=wet_room(dry_l,wet_l,reserve),b=wet_room(dry_r,wet_r,reserve);
 const u32 x=magnitude(wet_l),y=magnitude(wet_r);
 if(x>a||y>b){
  const u32 gain=clipped_stereo_gain(a,b,x,y);
  wet_l=mod_fx::q16mul(wet_l,gain);
  wet_r=mod_fx::q16mul(wet_r,gain);
 }
 left=mod_fx::saturated_add(dry_l,wet_l);
 right=mod_fx::saturated_add(dry_r,wet_r);
}
}

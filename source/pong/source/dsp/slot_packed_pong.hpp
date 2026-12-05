#pragma once
#include "source/experiments/squash_pong/pong.hpp"
#include "packed/packed_access.hpp"
#include "packed/codec.hpp"
#include "packed/tables.hpp"
#include "texture_levels.hpp"
#include <stdint.h>
// Caller supplies two disjoint equal power-of-two int16 buffers per instance.
// Integer delay lengths, 64-frame dual-read crossfades; a return to the
// original pair reverses the fade, other mid-fade changes queue.
namespace pong_slot_proto {
using namespace mod_fx;
using Params=pong_proto::Params;
struct State {uint8_t *line_l=nullptr,*line_r=nullptr;u32 size=0,write=0,valid=0,reads=0,writes=0,byte_initializations=0;unsigned bits=0;size_t bytes=0;i32 low_l=0,low_r=0;level_fx::Ramp input{},duck{};u32 delay_l=1,delay_r=1,next_l=1,next_r=1,fade=0,detector=0;
 level_fx::Ramp wall_ramp{},wall_loss_ramp{};bool wall_ramps_initialized=false;
 level_fx::Ramp sustain_ramp{};
 u32 sustain_idle=0;
 i32 glide_l=0,glide_r=0;
 u32 wow=0,flutter=0;
 bool gliding=false,hold_released=false;
 level_fx::Ramp comp_return{},hold{},released_gain{};
 bool after_hold=false;
#if defined(PONG_PACK_BYTE_PROBE) && !defined(__bfin__)
 u32 packed_load_bytes=0;
#endif
};
constexpr u32 sustain_feedback = 64750u; // About 0.988 with Concrete; still below unity.
constexpr u32 sustain_idle_limit = 18u * 44100u;
constexpr u32 sustain_excitation_floor = 524288u; // -72 dBFS, after the existing detector.
constexpr unsigned sustain_output_shift = 9u; // Up to 1/64 full-scale margin for the return.

// An odd, continuous knee above -14.5 dBFS. Damp large excursions before
// encoding back into the loop, leaving quiet material and the dry path alone.
inline i32 sustain_ceiling(i32 value, u32 amount) {
 const u32 magnitude=pong_texture::magnitude(value);
 constexpr u32 knee=0x18000000u;
 if(magnitude<=knee)return value;
 const i32 reduction=i32((magnitude-knee)-((magnitude-knee)>>3));
 const i32 cut=q16mul(reduction,amount);
 return value<0?value+cut:value-cut;
}
// Approximate -60 dB after n feedback passes; perceptible repeats vary.
static inline u32 feedback_for_bounces(u32 n){
 static const uint16_t table[16]={66,2072,6554,11654,16462,20724,24429,27636,30419,32846,34975,36854,38522,40012,41350,42558};
 if(n<1)n=1;
 if(n>16)n=16;
 return table[n-1];
}
inline u32 valid_delay(u32 d,u32 size){return d<1?1:d>=size?size-1:d;}
// Owner supplies exclusive byte rings and must serialize reset against readers.
inline bool reset(State& s,uint8_t* l,uint8_t* r,u32 size,size_t bytes,unsigned bits,Params p){
 size_t need=0,reserved=0;if(size<2||size>262144||(size&(size-1))||!l||!r||p.delay_l<1||p.delay_l>=size||p.delay_r<1||p.delay_r>=size||
 !pong_packed_extent(size,bits,&need)||!pong_packed_extent(size,12,&reserved)||bytes<reserved)return false;
 const uintptr_t a=reinterpret_cast<uintptr_t>(l),b=reinterpret_cast<uintptr_t>(r),max=~uintptr_t(0);
 if(a>max-bytes||b>max-bytes||!(a+bytes<=b||b+bytes<=a))return false;
 s=State{};s.line_l=l;s.line_r=r;s.size=size;s.bits=bits;s.bytes=bytes;
 s.delay_l=s.next_l=valid_delay(p.delay_l,size);s.delay_r=s.next_r=valid_delay(p.delay_r,size);
 // No clear: valid=0 prevents reading any history from an earlier format.
 s.input.snap(i32(p.mix>unity?unity:p.mix));s.duck.snap(i32(p.duck>unity?unity:p.duck));s.comp_return.snap(p.comp?16384:0);return true;
}
#include "history_decode12.inc"
#include "history_tail_decode.inc"
// Read and write logical words rather than whole bytes. A settled Hold
// copies these words directly, without filtering or another quantization.
inline __attribute__((always_inline)) u32 code_at(const uint8_t* line,u32 i){
 const u32 j=(i>>1)*3;
 return (i&1u)?(u32(line[j+1])>>4)|(u32(line[j+2])<<4)
              :u32(line[j])|((u32(line[j+1])&15u)<<8);
}
constexpr u32 tail_offset = 256u;
constexpr u32 tail_max_code = 1919u;
template<unsigned Bits> inline __attribute__((always_inline)) i32 decode_word(u32 code){
 if(Bits==12u)return history_decode12[code];
 if(code>=tail_offset)return history_tail_decode[code-tail_offset];
 if(Bits==4u)return pong_texture::level4[code&15u];
 return pong_codec_tables::decode8[code];
}
template<unsigned Bits> inline __attribute__((always_inline)) i32 packed_get(State& s,uint8_t* line,u32 i){
 #if !defined(__bfin__)
 ++s.reads;
#endif
#if defined(PONG_PACK_BYTE_PROBE) && !defined(__bfin__)
 s.packed_load_bytes+=2;
#endif
 return decode_word<Bits>(code_at(line,i));
}
inline int16_t store(i32 x){
 const bool negative=x<0;
 const u32 magnitude=negative?u32(0)-u32(x):u32(x);
 const i32 whole=i32(magnitude>>16);
 return int16_t(negative?-whole:whole);
}
inline void put_word(State& s,uint8_t* line,u32 i,u32 code){
 #if !defined(__bfin__)
 ++s.writes;
#endif
 const u32 j=(i>>1)*3;
 if(i&1u){line[j+1]=uint8_t((line[j+1]&15)|(code<<4));line[j+2]=uint8_t(code>>4);}
 else {
  const bool new_pair=s.valid<s.size;
  const u32 neighbor=new_pair?0u:(line[j+1]&240u);
  line[j]=uint8_t(code);line[j+1]=uint8_t(neighbor|(code>>8)); 
#if !defined(__bfin__)
  s.byte_initializations+=unsigned(new_pair);
#endif
 }
}
template<unsigned Bits> inline void packed_put(State& s,uint8_t* line,u32 i,i32 sample){
 if(Bits==12u)put_word(s,line,i,u32(pong_texture::encode12(sample))&4095u);
 else if(Bits==4u)put_word(s,line,i,u32(pong_texture::encode4(sample)));
 else put_word(s,line,i,pong_texture::encode8(sample));
}
// A silent finite tail always steps down, even when rounding would keep
// re-encoding a quiet sample to itself. No dither, DC injection or idle fizz.
template<unsigned Bits> inline void put_tail(State& s,uint8_t* line,i32 sample,u32 previous,bool decaying){
 const i32 code=pong_texture::encode12(sample);
 const bool negative=code<0;
 u32 magnitude=pong_texture::magnitude(code);
 if(Bits!=12u && magnitude>tail_max_code)magnitude=tail_max_code;
 if(decaying && magnitude && (Bits==12u||previous>=tail_offset)){
  const u32 last=Bits==12u?(previous>=2048u?4096u-previous:previous):((previous-tail_offset)>>1)+1u;
  if(magnitude>=last)magnitude=last?last-1:0;
 }
 const u32 word=Bits==12u?(negative?(0u-magnitude)&4095u:magnitude):
  (magnitude?tail_offset+((magnitude-1u)<<1)+unsigned(negative):0u);
 put_word(s,line,s.write,word);
}
inline __attribute__((always_inline)) i32 gain_send(i32 x,u32 gain){
 if(gain<=unity)return q16mul(x,gain);
 return saturated_add(x,q16mul(x,gain-unity));
}
// Existing held content has priority. Opposite-polarity input can subtract,
// while same-polarity input only uses the remaining space toward the ceiling.
inline i32 deposit(i32 original,i32 fresh){
 constexpr i32 ceiling=0x4e000000;
 if(!fresh)return original;
 const i32 sum=saturated_add(original,fresh);
 constexpr i32 knee=0x28000000;
 if(fresh>0 && sum>knee && sum>original){
  const i32 start=original>knee?original:knee;
  const i32 soft=start+((sum-start)>>2);
  return soft>ceiling?(original>ceiling?original:ceiling):soft;
 }
 if(fresh<0 && sum< -knee && sum<original){
  const i32 start=original< -knee?original:-knee;
  const i32 soft=start-((start-sum)>>2);
  return soft< -ceiling?(original< -ceiling?original:-ceiling):soft;
 }
 return sum;
}
template<unsigned Bits> inline __attribute__((always_inline)) u32 past_word(State& s,const uint8_t* line,u32 delay,u32 mask){
 if(delay>s.valid)return 0;
 #if !defined(__bfin__)
 ++s.reads;
#endif
#if defined(PONG_PACK_BYTE_PROBE) && !defined(__bfin__)
 s.packed_load_bytes+=2;
#endif
 return code_at(line,(s.write-delay)&mask);
}
inline i32 load(int16_t x){return i32(x)*65536;}
// Slight tape compression is applied to the recirculating signal only.
// A soft knee preserves quiet tails and does not raise the loop gain.
inline i32 tape_feedback(i32 x){
 const u32 magnitude=pong_texture::magnitude(x);
 constexpr u32 knee=0x12000000u;
 if(magnitude<=knee)return x;
 const i32 soft=i32((magnitude-knee)>>2);
 return x<0?x+soft:x-soft;
}
inline i32 triangle(u32 phase){
 const i32 half=i32(phase>>23);
 return (half<256?half:511-half)-128;
}
inline i32 glide_step(i32 from,i32 target){
 const i32 error=target-from;
 const i32 speed=error/256;
 // Tape MS shortens more briskly than it lengthens. Both Q8 limits
 // remain below one sample per frame, so the read head keeps moving.
 return from+(speed>160?160:speed< -216?-216:speed?speed:error?error>0?1:-1:0);
}
struct MainTap { i32 heard; u32 word; i32 exact; };
template<unsigned Bits> inline __attribute__((always_inline)) i32 delay_read(State& s,uint8_t* line,u32 d,u32 mask){
 return d<=s.valid?packed_get<Bits>(s,line,(s.write-d)&mask):0;
}
template<unsigned Bits> inline __attribute__((always_inline)) MainTap integer_main(State& s,uint8_t* line,u32 d,u32 mask){
 const u32 word=past_word<Bits>(s,line,d,mask);
 const i32 value=decode_word<Bits>(word);
 return {value,word,value};
}
struct TapPair {u32 newer,older;};
// Fractional head operands are adjacent samples. If these are the odd
// and even words of one packed pair, the shared byte is loaded once.
inline __attribute__((always_inline)) TapPair adjacent_words(State& s,uint8_t* line,u32 distance,u32 mask){
 if(distance>s.valid)return {0,0};
 const u32 newer=(s.write-distance)&mask;
#if !defined(__bfin__)
 ++s.reads;
#endif
#if defined(PONG_PACK_BYTE_PROBE) && !defined(__bfin__)
 s.packed_load_bytes+=2;
#endif
 if(distance==s.valid)return {code_at(line,newer),0};
#if defined(PONG_PACK_BYTE_PROBE) && !defined(__bfin__)
 s.packed_load_bytes+=(newer&1u)?1u:2u;
#endif
#if !defined(__bfin__)
 ++s.reads;
#endif
 if(newer&1u){
  const u32 base=(newer>>1)*3;
  const u32 shared=line[base+1];
  return {(shared>>4)|(u32(line[base+2])<<4),u32(line[base])|((shared&15u)<<8)};
 }
 return {code_at(line,newer),code_at(line,(newer-1u)&mask)};
}
inline __attribute__((always_inline)) u32 normalize_q8(i32 position,u32 mask){
 const i32 high=i32(mask<<8);
 return position<256?256u:position>high?u32(high):u32(position);
}
template<unsigned Bits> inline __attribute__((always_inline)) i32 tape_read(State& s,uint8_t* line,i32 q8,u32 mask){
 const u32 q=normalize_q8(q8,mask),d=q>>8,frac=q&255u;
 if(!frac)return delay_read<Bits>(s,line,d,mask);
 const auto words=adjacent_words(s,line,d,mask);
 return difference_mix(decode_word<Bits>(words.newer),decode_word<Bits>(words.older),frac<<8);
}
template<unsigned Bits> inline __attribute__((always_inline)) MainTap tape_main(State& s,uint8_t* line,i32 q8,u32 exact_tap,u32 mask){
 const u32 q=normalize_q8(q8,mask),d=q>>8,frac=q&255u;
 if(!frac){
  const auto first=integer_main<Bits>(s,line,d,mask);
  if(!exact_tap||exact_tap==d)return first;
  const u32 exact=past_word<Bits>(s,line,exact_tap,mask);
  return {first.heard,exact,decode_word<Bits>(exact)};
 }
 const auto words=adjacent_words(s,line,d,mask);
 const i32 a=decode_word<Bits>(words.newer),b=decode_word<Bits>(words.older);
 const i32 heard=difference_mix(a,b,frac<<8);
 if(!exact_tap||exact_tap==d)return {heard,words.newer,a};
 if(exact_tap==d+1)return {heard,words.older,b};
 const u32 exact=past_word<Bits>(s,line,exact_tap,mask);
 return {heard,exact,decode_word<Bits>(exact)};
}
inline __attribute__((always_inline)) u32 block_ramp(level_fx::Ramp& ramp,bool moving,u32 steady){
 return moving?u32(ramp.tick()):steady;
}
struct Send {u32 coefficient,upper;};
template<unsigned Bits> inline Send input_send(u32 input,u32 pcm12,u32 pcm8){
 const u32 upper=input>49152u?(input-49152u)<<2:0;
 if(input==unity)return {81920u,upper};
 u32 send=Bits==12u?(input*pcm12)>>16:Bits==8u?(input*pcm8)>>16:input;
 if(upper)send+=u32(q16mul(i32(81920u-send),upper));
 return {send,upper};
}
inline u32 feedback_value(u32 base,u32 loss,u32 sustain){
 const u32 normal=(base*loss)>>16;
 return normal+(((sustain_feedback-((unity-loss)>>5)-normal)*sustain)>>16);
}
template<unsigned Bits,bool Sustaining,unsigned Time> inline bool process_texture(State& s,const i32* l,const i32* r,i32* ol,i32* or_,u32 n,Params p){
 // Dispatch fixed tap geometry outside the sample loop. Mode 0 uses
 // integer taps, mode 1 uses synced Tape, mode 2 uses gliding Tape.
 constexpr bool tape=Time!=0u, glide=Time==2u;
 if(!n)return true;
 if(!s.line_l||!s.line_r||!s.size||!l||!r||!ol||!or_)return false;
 if(p.delay_l<1||p.delay_l>=s.size||p.delay_r<1||p.delay_r>=s.size)return false;
 // The owner serializes the entire block. Qualify the same packed extent
 // once before the loop; View still checks the per-access index and code.
 // Equivalent to the packed codec's rounded-up extent for 12-bit words.
 if(s.size>262144u||s.bytes<(s.size*3u+1u)/2u||s.write>=s.size)return false;
 if(p.feedback>65000)p.feedback=65000;
 if(Bits!=8u&&p.feedback>pong_texture::native_max_feedback)
  p.feedback=pong_texture::native_max_feedback;
 if(p.wall>unity)p.wall=unity;
 if(p.wall_loss>unity)p.wall_loss=unity;
 if(p.mix>unity)p.mix=unity;
 if(p.duck>unity)p.duck=unity;
 if(p.duck_attack>unity)p.duck_attack=unity;
 if(p.duck_release>unity)p.duck_release=unity;
 // Returning both controls to the original tap pair should not visit the
 // abandoned pair first. Swapping endpoints and complementing the remaining
 // samples continues from the current blend without extra ring reads or state.
 if(glide && !s.gliding){
  const u32 blend=s.fade?64-s.fade:0;
  s.glide_l=i32(s.delay_l<<8)+(i32(s.next_l)-i32(s.delay_l))*i32(blend<<2);
  s.glide_r=i32(s.delay_r<<8)+(i32(s.next_r)-i32(s.delay_r))*i32(blend<<2);
  s.fade=0;
 }
 s.gliding=glide;
 s.comp_return.set(p.comp?16384:0);
 // Keep the wide-band route and the Tape return color through the top
 // detents. Only the scalar loop loss changes when Hold is released.
 if(p.hold)s.after_hold=true;
 if(!p.hold&&!p.release_feedback)s.after_hold=false;
 const bool finite=s.after_hold&&!p.hold;
 const bool wide=p.hold||finite;
 if(wide){
  if(!s.hold.value&&!s.hold.target)s.released_gain.snap(i32(unity));
  s.released_gain.set(p.hold?i32(unity):i32(p.release_feedback));
 }
 s.hold.set(wide?i32(unity):0);
 if(s.fade&&p.delay_l==s.delay_l&&p.delay_r==s.delay_r){
  u32 t=s.delay_l;s.delay_l=s.next_l;s.next_l=t;
  t=s.delay_r;s.delay_r=s.next_r;s.next_r=t;
  s.fade=64-s.fade;
 }
 // Ramp only the two Wall-owned factors; Rally and Players remain immediate.
 if(!s.wall_ramps_initialized){
  s.wall_ramp.snap(i32(p.wall));s.wall_loss_ramp.snap(i32(p.wall_loss));
  s.wall_ramps_initialized=true;
 }
 s.wall_ramp.set(i32(p.wall));s.wall_loss_ramp.set(i32(p.wall_loss));
 if(Sustaining){
  if(p.hold || !p.sustain)s.hold_released=false;
  else if(s.hold.value)s.hold_released=true;
  if(s.hold_released)p.sustain=0;
  if(p.sustain&&s.detector<sustain_excitation_floor){
   if(s.sustain_idle<sustain_idle_limit)s.sustain_idle+=n;
   if(s.sustain_idle>=sustain_idle_limit)p.sustain=0;
  }else s.sustain_idle=0;
  s.sustain_ramp.set(i32(p.sustain));
 }else s.sustain_idle=0;
 // The fourth packed-path control is Input. The shared legacy Params field
 // is named mix because the separate unpacked prototype still uses that mix.
 s.input.set(i32(p.mix));
 s.duck.set(i32(p.duck));const u32 mask=s.size-1;
 // Open the send at the short end of Rally, before the existing feedback
 // room cap. By half-scale feedback both sends reach their old gain exactly.
 const u32 low_rally=p.feedback<32768u ? 32768u-p.feedback : 0u;
 const u32 ceiling12=49152u+(low_rally>>1);
 const u32 room12=unity-p.feedback;
 const u32 pcm12_send=room12<ceiling12 ? room12 : ceiling12;
 const u32 pcm8_send=16384u+((low_rally*3u)>>2);
 const bool steady_input=!s.input.remaining;
 const Send fixed_send=input_send<Bits>(u32(s.input.value),pcm12_send,pcm8_send);
 const bool moving_feedback=s.wall_loss_ramp.remaining || (Sustaining&&s.sustain_ramp.remaining);
 const u32 fixed_feedback=feedback_value(p.feedback,u32(s.wall_loss_ramp.value),Sustaining?u32(s.sustain_ramp.value):0u);
 const u32 fixed_dl=p.delay_l<<8,fixed_dr=p.delay_r<<8;
 const bool glide_l_moves=glide&&s.glide_l!=i32(fixed_dl);
 const bool glide_r_moves=glide&&s.glide_r!=i32(fixed_dr);
 if(glide&&!glide_l_moves)s.delay_l=p.delay_l;
 if(glide&&!glide_r_moves)s.delay_r=p.delay_r;
 const bool hold_moves=s.hold.remaining,wall_moves=s.wall_ramp.remaining;
 const bool loss_moves=s.wall_loss_ramp.remaining,sustain_moves=Sustaining&&s.sustain_ramp.remaining;
 const bool comp_moves=s.comp_return.remaining,duck_moves=s.duck.remaining;
 const bool release_moves=s.released_gain.remaining;
 const u32 hold_fixed=u32(s.hold.value),wall_fixed=u32(s.wall_ramp.value);
 const u32 loss_fixed=u32(s.wall_loss_ramp.value),sustain_fixed=u32(s.sustain_ramp.value);
 const u32 comp_fixed=u32(s.comp_return.value),duck_fixed=u32(s.duck.value);
 const u32 release_fixed=u32(s.released_gain.value);
 for(u32 i=0;i<n;i++){
  const i32 a=l[i],b=r[i];
  if(!glide && !s.fade&&(s.delay_l!=p.delay_l||s.delay_r!=p.delay_r)){
   s.next_l=p.delay_l;s.next_r=p.delay_r;s.fade=64;
  }
  const bool changing=s.fade!=0;
  const u32 hold=block_ramp(s.hold,hold_moves,hold_fixed);
  const bool need_word=hold&&!changing;
  MainTap main_l,main_r;
  i32 pickup_l=0,pickup_r=0;
  i32 wow=0;
  if(tape){
   s.wow+=69000u;s.flutter+=620000u;
   wow=3*triangle(s.wow)+(triangle(s.flutter)>>1);
  }
  const u32 return_gain=block_ramp(s.comp_return,comp_moves,comp_fixed);
  if(glide){
   if(glide_l_moves){s.glide_l=glide_step(s.glide_l,i32(fixed_dl));s.delay_l=u32(s.glide_l+128)>>8;}
   if(glide_r_moves){s.glide_r=glide_step(s.glide_r,i32(fixed_dr));s.delay_r=u32(s.glide_r+128)>>8;}
   main_l=tape_main<Bits>(s,s.line_l,s.glide_l+wow,need_word?s.delay_l:0,mask);
   main_r=tape_main<Bits>(s,s.line_r,s.glide_r+wow,need_word?s.delay_r:0,mask);
   if(return_gain){
    pickup_l=tape_read<Bits>(s,s.line_r,(s.glide_r>>1)+(wow>>1),mask);
    pickup_r=tape_read<Bits>(s,s.line_l,(s.glide_l>>1)+(wow>>1),mask);
   }
  }else{
   main_l=tape?tape_main<Bits>(s,s.line_l,i32(s.delay_l<<8)+wow,need_word?s.delay_l:0,mask):integer_main<Bits>(s,s.line_l,s.delay_l,mask);
   main_r=tape?tape_main<Bits>(s,s.line_r,i32(s.delay_r<<8)+wow,need_word?s.delay_r:0,mask):integer_main<Bits>(s,s.line_r,s.delay_r,mask);
   if(return_gain){
    pickup_l=delay_read<Bits>(s,s.line_r,(s.delay_r+1)>>1,mask);
    pickup_r=delay_read<Bits>(s,s.line_l,(s.delay_l+1)>>1,mask);
   }
   if(s.fade){
    const u32 amount=(64-s.fade)*1024u;
    main_l.heard=difference_mix(main_l.heard,tape?tape_read<Bits>(s,s.line_l,i32(s.next_l<<8)+wow,mask):delay_read<Bits>(s,s.line_l,s.next_l,mask),amount);
    main_r.heard=difference_mix(main_r.heard,tape?tape_read<Bits>(s,s.line_r,i32(s.next_r<<8)+wow,mask):delay_read<Bits>(s,s.line_r,s.next_r,mask),amount);
    if(return_gain){
     pickup_l=difference_mix(pickup_l,delay_read<Bits>(s,s.line_r,(s.next_r+1)>>1,mask),amount);
     pickup_r=difference_mix(pickup_r,delay_read<Bits>(s,s.line_l,(s.next_l+1)>>1,mask),amount);
    }
    if(!--s.fade){s.delay_l=s.next_l;s.delay_r=s.next_r;}
   }
  }
  i32 dl=main_l.heard,dr=main_r.heard;
  const u32 wall=block_ramp(s.wall_ramp,wall_moves,wall_fixed);
  const u32 loss=block_ramp(s.wall_loss_ramp,loss_moves,loss_fixed);
  const u32 sustain=Sustaining?block_ramp(s.sustain_ramp,sustain_moves,sustain_fixed):0u;
  s.low_l=difference_mix(s.low_l,dl,wall);s.low_r=difference_mix(s.low_r,dr,wall);
  const i32 colored_l=tape?tape_feedback(s.low_l):s.low_l;
  const i32 colored_r=tape?tape_feedback(s.low_r):s.low_r;
  const Send send=steady_input?fixed_send:input_send<Bits>(u32(s.input.tick()),pcm12_send,pcm8_send);
  const u32 upper=send.upper;
  i32 feed_l=gain_send(p.parallel?a:level_fx::midpoint(a,b),send.coefficient);
  i32 feed_r=gain_send(p.parallel?b:level_fx::half_floor(a)-level_fx::half_floor(b),send.coefficient);
  i32 recirc_l=0,recirc_r=0;
  if(hold!=unity){
   const u32 feedback=moving_feedback?feedback_value(p.feedback,loss,sustain):fixed_feedback;
   recirc_l=p.parallel?colored_l:colored_r;
   recirc_r=p.parallel?colored_r:colored_l;
   recirc_l=q16mul(recirc_l,feedback);
   recirc_r=q16mul(recirc_r,feedback);
  }
  if(hold){
   const u32 code_l=p.parallel?main_l.word:main_r.word;
   const u32 code_r=p.parallel?main_r.word:main_l.word;
   const i32 exact_l=p.parallel?main_l.exact:main_r.exact;
   const i32 exact_r=p.parallel?main_r.exact:main_l.exact;
   // While changing Sync divisions, the 64-frame read blend also feeds
   // the ring. Settled or moving MS heads use the nearest integer word.
   const i32 held_l=changing?(p.parallel?dl:dr):exact_l;
   const i32 held_r=changing?(p.parallel?dr:dl):exact_r;
   const u32 gain=block_ramp(s.released_gain,release_moves,release_fixed);
   const i32 fresh_l=deposit(gain==unity?held_l:q16mul(held_l,gain),feed_l);
   const i32 fresh_r=deposit(gain==unity?held_r:q16mul(held_r,gain),feed_r);
   if(hold==unity&&p.hold&&gain==unity){
    if(!changing&&fresh_l==exact_l)put_word(s,s.line_l,s.write,code_l);
    else packed_put<Bits>(s,s.line_l,s.write,fresh_l);
    if(!changing&&fresh_r==exact_r)put_word(s,s.line_r,s.write,code_r);
    else packed_put<Bits>(s,s.line_r,s.write,fresh_r);
   }else{
    i32 next_l=fresh_l,next_r=fresh_r;
    if(hold!=unity){
     const i32 old_l=sustain_ceiling(deposit(recirc_l,feed_l),sustain);
     const i32 old_r=sustain_ceiling(deposit(recirc_r,feed_r),sustain);
     next_l=difference_mix(old_l,fresh_l,hold);
     next_r=difference_mix(old_r,fresh_r,hold);
    }
    if(p.hold&&gain==unity){
     // Preserve the original entry timbre before Hold settles.
     packed_put<Bits>(s,s.line_l,s.write,next_l);
     packed_put<Bits>(s,s.line_r,s.write,next_r);
    }else{
     const bool decay_word=!changing&&gain<unity&&hold==unity;
     // An empty feedback lane still encodes a new strike in its selected
     // texture. Only mixed or already-decaying history needs finer steps.
     if(held_l==0&&feed_l!=0)packed_put<Bits>(s,s.line_l,s.write,next_l);
     else put_tail<Bits>(s,s.line_l,next_l,code_l,feed_l==0&&decay_word);
     if(held_r==0&&feed_r!=0)packed_put<Bits>(s,s.line_r,s.write,next_r);
     else put_tail<Bits>(s,s.line_r,next_r,code_r,feed_r==0&&decay_word);
    }
   }
  }else{
   if(Bits==4u&&sustain){
    feed_l=sustain_ceiling(feed_l,sustain);feed_r=sustain_ceiling(feed_r,sustain);
   }
   i32 write_l=upper?deposit(recirc_l,feed_l):saturated_add(feed_l,recirc_l);
   i32 write_r=upper?deposit(recirc_r,feed_r):saturated_add(feed_r,recirc_r);
   if(sustain){
    write_l=sustain_ceiling(write_l,sustain);write_r=sustain_ceiling(write_r,sustain);
   }
   packed_put<Bits>(s,s.line_l,s.write,write_l);
   packed_put<Bits>(s,s.line_r,s.write,write_r);
  }
  // Hold stores words losslessly. Tape applies its wall response to
  // the return in Hold so wow and tone do not erase the stored loop.
  if(tape&&hold){
   dl=difference_mix(dl,colored_l,hold);
   dr=difference_mix(dr,colored_r,hold);
  }
  const u32 ma=a<0?u32(0)-u32(a):u32(a),mb=b<0?u32(0)-u32(b):u32(b);
  u32 peak=ma>mb?ma:mb;
  if(peak>0x7fffffffu)peak=0x7fffffffu;
  const i32 delta=i32(peak)-i32(s.detector);
  i32 step=q16mul(delta,delta>0?p.duck_attack:p.duck_release);
  if(!step&&delta>0&&p.duck_attack)step=1;
  s.detector=u32(i32(s.detector)+step);
  // Mix the quieter cross-side pickups after writing. They never recirculate.
  if(return_gain){
   dl=saturated_add(dl,return_gain==16384u?pickup_l>>2:q16mul(pickup_l,return_gain));
   dr=saturated_add(dr,return_gain==16384u?pickup_r>>2:q16mul(pickup_r,return_gain));
  }
  const u32 reserve=(sustain<<sustain_output_shift)+(upper<<10)+(return_gain<<11);
  const u32 duck=block_ramp(s.duck,duck_moves,duck_fixed);
  // Keep Politeness as the only ordinary ducking step. The shared stereo
  // output guard intervenes only if dry plus return would cross a rail.
#ifdef PONG_ZERO_DUCK_FAST_PATH
  // Keep detector and ramp live. At zero duck the wet gain is exactly unity,
  // so the two Q16 multiplies are identities and can be skipped.
  i32 wet_l=dl,wet_r=dr;
  if(duck){const u32 atten=unity-(duck==8192u?s.detector>>18:u32(q16mul(i32(s.detector>>15),duck)));
   wet_l=q16mul(dl,atten);wet_r=q16mul(dr,atten);}
  pong_texture::mix_wet(a,b,wet_l,wet_r,ol[i],or_[i],reserve);
#else
  const u32 atten=unity-(duck==8192u?s.detector>>18:u32(q16mul(i32(s.detector>>15),duck)));
  pong_texture::mix_wet(a,b,q16mul(dl,atten),q16mul(dr,atten),ol[i],or_[i],reserve);
#endif
  s.write=(s.write+1)&mask;if(s.valid<s.size)++s.valid;
 }
 return true;
}
template<unsigned Bits,bool Sustaining> inline bool process_time(
 State& s,const i32* l,const i32* r,i32* ol,i32* or_,u32 n,Params p){
 if(p.glide)return process_texture<Bits,Sustaining,2>(s,l,r,ol,or_,n,p);
 if(p.tape)return process_texture<Bits,Sustaining,1>(s,l,r,ol,or_,n,p);
 return process_texture<Bits,Sustaining,0>(s,l,r,ol,or_,n,p);
}
// The texture is constant during this call. Dispatch outside the per-frame packed accesses.
inline bool process(State& s,const i32* l,const i32* r,i32* ol,i32* or_,u32 n,Params p) {
 if(p.sustain||s.sustain_ramp.value||s.sustain_ramp.target||s.hold.value||s.hold.target){
  switch(s.bits){
  case 12:return process_time<12,true>(s,l,r,ol,or_,n,p);
  case 8:return process_time<8,true>(s,l,r,ol,or_,n,p);
  case 4:return process_time<4,true>(s,l,r,ol,or_,n,p);
  default:return false;
  }
 }
 switch(s.bits){
 case 12:return process_time<12,false>(s,l,r,ol,or_,n,p);
 case 8:return process_time<8,false>(s,l,r,ol,or_,n,p);
 case 4:return process_time<4,false>(s,l,r,ol,or_,n,p);
 default:return false;
 }
}
}

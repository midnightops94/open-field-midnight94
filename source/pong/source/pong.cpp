#include "pong.hpp"
#include "dsp/extended_court.hpp"
#include "dsp/slot.hpp"
#include "dsp/sync_word.hpp"

// Construct a fresh control object in base-owned, already-aligned memory.
// Valid-length guards in the original packed rings make clearing history unnecessary.
inline void* operator new(__SIZE_TYPE__, void* at) noexcept { return at; }
volatile unsigned pong_modes[17];
namespace {
constexpr unsigned ring_frames = 262144, history_bytes = 786432;
struct State {
    pong_slot::Slot slot;
    unsigned quiet;
    bool sustained_tail;
    int32_t tail_l[64], tail_r[64];
    int32_t switched_l[64], switched_r[64];
    unsigned char history[history_bytes];
};
static_assert(sizeof(State) <= 790528, "Pong working state exceeds the recipe");
const int32_t silence[64] = {};

pong_proto::Params parameters(const int* v, pong_instrument_choice::Choice choice, unsigned period) {
    pong_proto::Params p{};
    p.feedback = pong_rally::feedback(pong_rally::repeats(unsigned(v[1])));
    p.sustain = pong_rally::sustain(unsigned(v[1]), unsigned(v[3]));
    p.hold = pong_rally::hold(unsigned(v[1]), unsigned(v[3]));
    p.release_feedback = pong_rally::released_feedback(unsigned(v[1]), unsigned(v[3]));
    p.wall = choice.wall == 0 ? 8192 : choice.wall == 1 ? 24576 : choice.wall == 3 ? 28000 : 65536;
    p.wall_loss = choice.wall == 0 ? 49152 : choice.wall == 1 ? 57344 : choice.wall == 3 ? 64000 : 65536;
    p.parallel = choice.parallel;
    p.tape = choice.wall==3;
    p.glide = p.tape && !choice.sync;
    p.comp = choice.comp;
    p.mix = mod_fx::unit(static_cast<int16_t>(v[3]));
    p.duck = 8192; p.duck_attack = 149; p.duck_release = 7;
    const int court = static_cast<int>(unsigned(v[0]) << 16);
    const int spin = static_cast<int>(unsigned(v[2]) << 16);
    if (choice.sync && period != 0) {
        // Base period = 1/96 beat in Q18 frames. The owner's word = beat in Q14 frames.
        const unsigned beat = period > 0xffffffffu / 6u ? 0xffffffffu : period * 6u;
        pong_sync_word::Result timing{};
        if (pong_sync_word::convert(beat, unsigned(v[0]), unsigned(v[2]), timing) &&
            timing.left < ring_frames && timing.right < ring_frames) {
            p.delay_l = timing.left; p.delay_r = timing.right;
            return p;
        }
    }
    pong_extended_court::map(court, spin, choice.bits, p.delay_l, p.delay_r);
    return p;
}
}

extern "C" void pong_process(const Op1fEffectBlock* block) OP1F_NAMED("pong_process");
extern "C" void pong_process(const Op1fEffectBlock* block) {
    if (!block || block->frames != 64 || !block->state || !block->left || !block->right || !block->values) return;
    State* const s = static_cast<State*>(block->state);
    unsigned mode = block->place < 17 ? pong_modes[block->place] : 0;
    pong_instrument_choice::Choice choice{};
    if (!pong_instrument_choice::decode(mode, choice)) return;
    auto p = parameters(block->values, choice, block->period);
    if (block->fresh) {
        new (&s->slot) pong_slot::Slot();
        s->quiet = ring_frames;
        s->sustained_tail = false;
        if (!s->slot.init(s->history, history_bytes, ring_frames, p, choice.bits)) return;
    }
    pong_slot::Work work{};
    if (block->on) {
        s->quiet = 0;
        s->sustained_tail = s->sustained_tail || p.sustain;
        for(unsigned i=0;i<64;++i){s->tail_l[i]=block->left[i];s->tail_r[i]=block->right[i];}
        const bool stable=s->slot.texture_stable(choice.bits);
        int32_t* const result_l=stable?s->tail_l:s->switched_l;
        int32_t* const result_r=stable?s->tail_r:s->switched_r;
        if(s->slot.process_block(choice.bits,s->tail_l,s->tail_r,result_l,result_r,64,p,work)){
            for(unsigned i=0;i<64;++i){block->left[i]=result_l[i];block->right[i]=result_r[i];}
        }
        return;
    }
    if (s->quiet >= ring_frames) {
        s->sustained_tail = false;
        return;
    }
    p.hold = false; // Bypass releases Hold and never feeds fresh audio.
    p.release_feedback = 0;
    if (!s->slot.process_block(choice.bits, silence, silence, s->tail_l, s->tail_r, 64, p, work)) return;
    unsigned activity = 0;
    for (unsigned i = 0; i < 64; ++i) {
        activity |= unsigned(s->tail_l[i]) | unsigned(s->tail_r[i]);
        if (s->sustained_tail || p.comp || p.mix>49152u) {
            int32_t left, right;
            pong_texture::mix_wet(block->left[i], block->right[i], s->tail_l[i], s->tail_r[i], left, right,
                                  65535u << pong_slot_proto::sustain_output_shift);
            block->left[i] = left;
            block->right[i] = right;
        } else {
            block->left[i] = mod_fx::saturated_add(block->left[i], s->tail_l[i]);
            block->right[i] = mod_fx::saturated_add(block->right[i], s->tail_r[i]);
        }
    }
    s->quiet = activity ? 0 : s->quiet + 64;
}

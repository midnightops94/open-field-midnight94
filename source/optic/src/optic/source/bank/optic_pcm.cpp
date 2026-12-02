#include "optic_pcm.hpp"

// The assembler links the original generated V6 PCM into read-only memory.
extern "C" const optic_pcm::i16 optic_v6_bank[optic_pcm::bank_samples];

// Published once after a verified frame-thread load. Never overwritten while voices can read it.
static const optic_pcm::i16* volatile bonus_bank = nullptr;
extern "C" void optic_bonus_publish(const void* p) { bonus_bank = static_cast<const optic_pcm::i16*>(p); }
extern "C" bool optic_v6_pcm_start(optic_pcm::Voice* voice, optic_pcm::u32 disc,
                                  optic_pcm::u32 note) {
    if (!voice || disc >= optic_pcm::discs || note > 127) return false;
    const optic_pcm::i16* bonus = bonus_bank;
    const optic_pcm::i16* selected = disc && bonus ? bonus + (disc-1)*optic_pcm::zones*optic_pcm::samples : optic_v6_bank;
    voice->pcm = selected + optic_pcm::nearest_zone(note)*optic_pcm::samples;
    voice->phase = 0;
    return true;
}

extern "C" bool optic_v6_pcm_render(optic_pcm::Voice* voice, optic_pcm::i32* output,
                                   const optic_pcm::u32* steps, optic_pcm::u32 frames) {
    if (!voice || !output || !steps || frames > 128) return false;
    for (optic_pcm::u32 frame = 0; frame < frames; ++frame) {
        output[frame] = optic_pcm::render(*voice, steps[frame]);
    }
    return true;
}

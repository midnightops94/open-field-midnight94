#include "standard-fx-turns.hpp"
#include "pong.hpp"
#include "dsp/extended_court.hpp"

extern "C" int pong_input(const Op1fInput*) OP1F_NAMED("pong_input");
namespace {
struct PongTurnPolicy {
    struct Turn { int step, limit; };
    static Turn select(unsigned place,unsigned axis,bool shift,int old_fine,int old_coarse,int max) {
        pong_instrument_choice::Choice choice{};
        if(axis==0 && pong_instrument_choice::decode(pong_modes[place],choice) && !choice.sync)
            return {shift?(old_fine+2)/5:old_fine,pong_extended_court::maximum_position(choice.bits)};
        return {shift?old_fine:old_coarse,max};
    }
};
}
OP1F_STANDARD_FX_BRIDGE(pong, 32767, pong_input, PongTurnPolicy)

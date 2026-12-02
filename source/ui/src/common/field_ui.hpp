#pragma once
#include "build_r6e_card.h"
#include "fixed.hpp"

namespace field_ui {
constexpr unsigned blue = OP1F_COLOUR(124, 170, 203);
constexpr unsigned ochre = OP1F_COLOUR(178, 136, 89);
constexpr unsigned grey = OP1F_COLOUR(174, 179, 177);
constexpr unsigned red = OP1F_COLOUR(222, 91, 70);
constexpr unsigned cream = OP1F_COLOUR(221, 218, 196);
constexpr unsigned dark = OP1F_COLOUR(12, 16, 20);

static inline bool active(unsigned flags) {
    return (flags & (OP1F_SHOWN_UP | OP1F_SHOWN_COVERED)) == OP1F_SHOWN_UP;
}
static inline unsigned percent(int n) {
    return (99u * unsigned(field_dsp::unit(n)) + 16384u) >> 15;
}
static inline void digits(unsigned n, char (&out)[3]) {
    const unsigned tens = (n * 205u) >> 11;
    out[0] = char('0' + tens);
    out[1] = char('0' + n - 10u * tens);
    out[2] = 0;
}
static inline bool number(void* doc, const char* id, int value, bool left) {
    char s[3];
    digits(percent(value), s);
    return op1f_text_set(doc, id, s, 0, left ? OP1F_LEFT : OP1F_RIGHT) != 0;
}
static inline void text(void* doc, const char* anchor, const char* name, unsigned width = 0) {
    op1f_text_set(doc, anchor, name, width, OP1F_CENTRE);
}
static inline void show(void* part, bool visible) {
    if (part) op1f_show(part, visible);
}

// Position a local 12 px glyph beside the native title's measured advance.
static inline void align_click_cue(void* doc, const char* id,const char* label,
                                  int anchor,int local_left_ink) {
    void* cue=op1f_node(doc,id);
    if(!cue)return;
    const int measured=op1f_text_width(doc,label);
    show(cue,measured>0);
    if(measured<=0)return;
    const int x=anchor+measured+6-local_left_ink;
    const int matrix[]={1024,0,0,0,1024,0,x*1024,0,1024};
    op1f_move(cue,matrix);
}

// Short, non-modal confirmation. The owning page controls lifetime and Shift.
static inline void card_round(void* canvas,int x,int y,int w,int h,int radius,unsigned color) {
    static const int large[]={9,7,5,4,3,2,2,1,1,0,0,0};
    static const int small[]={5,3,2,1,1,0,0};
    const int* edge=radius==12 ? large : small;
    op1f_paint_box(canvas,x,y+radius,w,h-2*radius,color);
    for(int i=0;i<radius;++i) {
        const int inset=edge[i];
        op1f_paint_box(canvas,x+inset,y+i,w-2*inset,1,color);
        op1f_paint_box(canvas,x+inset,y+h-1-i,w-2*inset,1,color);
    }
}

static inline void click_notice(void* canvas,const char* action,const char* choice,
                                unsigned colour,unsigned design,unsigned option) {
    card_round(canvas,108,75,264,70,12,cream);
    card_round(canvas,113,80,60,60,7,colour);
    card_round(canvas,179,80,188,60,7,OP1F_COLOUR(0,0,0));
    const int title=op1f_paint_text(nullptr,0,0,action,cream,1);
    const int value=op1f_paint_text(nullptr,0,0,choice,cream,2);
    op1f_paint_text(canvas,273-title/2,94,action,cream,1);
    op1f_paint_text(canvas,273-value/2,112,choice,cream,2);
    if(design==0) {
        const int count=option ? 3 : 1;
        for(int i=0;i<count;++i) {
            const int x=143-count*6+i*12;
            op1f_paint_line(canvas,x,119,x+10,101,2,cream);
            op1f_paint_line(canvas,x+10,101,x+10,119,2,cream);
        }
    } else if(design==1) {
        for(int i=0;i<4;++i) {
            const int x=125+i*9;
            const int points[3][5]={{110,101,110,119,110},{119,101,119,101,119},{118,102,116,108,101}};
            op1f_paint_line(canvas,x,points[option][i],x+9,points[option][i+1],2,cream);
        }
    } else {
        if(option!=0) {
            op1f_paint_line(canvas,129,118,156,101,2,cream);
            op1f_paint_line(canvas,147,101,156,101,2,cream);
            op1f_paint_line(canvas,156,101,156,110,2,cream);
        }
        if(option!=1) {
            op1f_paint_line(canvas,129,101,156,118,2,cream);
            op1f_paint_line(canvas,147,118,156,118,2,cream);
            op1f_paint_line(canvas,156,109,156,118,2,cream);
        }
    }
}

struct Gesture {
    unsigned lane;
    int delta;
};
// Input runs on the key thread. The frame consumes the short queue in order
// and is the only writer of saved values and files.
struct Gestures {
    volatile unsigned read, write;
    Gesture event[16];
    __attribute__((always_inline)) inline void clear() {
        const unsigned mask = op1f_mask();
        read = write;
        op1f_unmask(mask);
    }
    __attribute__((always_inline)) inline bool push(unsigned lane, int delta = 0) {
        const unsigned mask = op1f_mask();
        const unsigned next = (write + 1u) & 15u;
        const bool room = next != read;
        if (room) {
            event[write] = {lane, delta};
            write = next;
        }
        op1f_unmask(mask);
        return room;
    }
    __attribute__((always_inline)) inline bool pop(Gesture& out) {
        const unsigned mask = op1f_mask();
        const bool pending = read != write;
        if (pending) {
            out = event[read];
            read = (read + 1u) & 15u;
        }
        op1f_unmask(mask);
        return pending;
    }
};
static inline unsigned browse(unsigned at, unsigned count, int turn, int& remainder) {
    const int total = remainder + field_dsp::clamp(turn, -32768, 32768);
    const int detents = total / 1024;
    remainder = total - detents * 1024;
    int next = int(at) + detents;
    while (next < 0) next += int(count);
    while (next >= int(count)) next -= int(count);
    return unsigned(next);
}
}

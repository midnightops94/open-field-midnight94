#pragma once
#include "build_r6e_card.h"

namespace cue_clearance {
// The native text service returns the laid-out glyph bounding-box width in
// whole pixels. Pair it with the authored edge anchor for the chosen alignment.
// ink_edge is the outside painted column of the local cue's 1:1 SVG geometry.
static inline bool place(void* picture,const char* title,void* cue,int anchor,
                         bool left_aligned,int ink_edge) {
    if(!cue)return false;
    const int width=op1f_text_width(picture,title);
    if(width<=0) {
        op1f_show(cue,false);
        return false;
    }
    // Six columns between facing ink columns leave five intervening columns.
    const int edge=left_aligned ? anchor+width+6 : anchor-width-6;
    const int x=edge-ink_edge;
    const int transform[]={1024,0,0,0,1024,0,x*1024,0,1024};
    op1f_move(cue,transform);
    op1f_show(cue,true);
    return true;
}
}

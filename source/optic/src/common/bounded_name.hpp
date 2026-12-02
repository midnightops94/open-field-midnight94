#pragma once
#include "build_r6e_card.h"

namespace field_ui {
// The pinned text API reports the laid-out glyph width without stroke. Keep
// four pixels inside the row for stroke and Q10 rounding. Files in both
// browsers have at most 35 ASCII stem characters after extension stripping.
class BoundedName {
public:
    bool set(void* document,const char* part,const char* value,int row_width,int baseline,int compact=896) {
        unsigned count=0;
        for (; value[count] && count+1<sizeof fallback; ++count) fallback[count]=value[count];
        fallback[count]=0;
        bitmap_width=op1f_paint_text(nullptr,0,0,fallback,0,1);
        // Give the probe room for the complete allowed name. A row-capped probe
        // would measure the firmware's shortened result, rather than the title.
        const bool laid=document && op1f_text_set(document,part,value,1024,OP1F_CENTRE);
        void* node=laid ? op1f_text_node(document,part) : nullptr;
        const int width=node ? op1f_text_width(document,part) : 0;
        const int safe=row_width-4;
        constexpr int one=1024;
        const int scale=width<safe ? one : compact;
        native=width>0 && width+1<=safe*one/scale;
        if (node) {
            if (native) {
                const int offset=one-scale;
                const int transform[]={scale,0,0,0,scale,0,240*offset,baseline*offset,one};
                op1f_move(node,transform);
            }
            op1f_show(node,native);
        }
        return laid;
    }

    void paint(void* canvas,int row_width,int y,unsigned colour,bool force=false) const {
        if (canvas && (force || !native) && bitmap_width>0 && bitmap_width<=row_width-4)
            op1f_paint_text(canvas,240-bitmap_width/2,y,fallback,colour,1);
    }

private:
    char fallback[40]{};
    int bitmap_width=0;
    bool native=false;
};
}

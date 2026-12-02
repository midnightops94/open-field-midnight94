#pragma once
#include "build_r6e_card.h"

namespace field_ui {
template<unsigned Count> struct ChoiceCue {
    void* marks[Count];
    unsigned selected;

    void bind(void* doc,unsigned lane) {
        char id[]="m94G00";
        id[4]+=lane;
        for(unsigned i=0;i<Count;++i) {
            id[5]=char('0'+i);
            marks[i]=op1f_node(doc,id);
            if(marks[i]) op1f_show(marks[i],false);
        }
        selected=~0u;
    }

    void show(unsigned value) {
        if(selected==value) return;
        if(selected<Count && marks[selected]) op1f_show(marks[selected],false);
        selected=value;
        if(value<Count && marks[value]) op1f_show(marks[value],true);
    }
};
}

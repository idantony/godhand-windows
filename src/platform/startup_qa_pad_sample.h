#ifndef GH_STARTUP_QA_PAD_SAMPLE_H
#define GH_STARTUP_QA_PAD_SAMPLE_H
#include "native_input.h"
#include <cstdint>
/* Shared physical bounds for ordinary frame tapes and extra peripheral polls. */
static inline bool qa_make_pad_sample(unsigned buttons,int lx,int ly,int rx,int ry,
 unsigned left,unsigned right,unsigned connected,gh_native_gamepad_sample &sample){
 if(buttons>UINT16_MAX||lx<INT16_MIN||lx>INT16_MAX||ly<INT16_MIN||ly>INT16_MAX||
    rx<INT16_MIN||rx>INT16_MAX||ry<INT16_MIN||ry>INT16_MAX||
    left>UINT8_MAX||right>UINT8_MAX||connected>1)return false;
 sample={uint16_t(buttons),int16_t(lx),int16_t(ly),int16_t(rx),int16_t(ry),
         uint8_t(left),uint8_t(right),uint8_t(connected)};return true;
}
#endif

#ifndef GH_STARTUP_QA_TITLE_AUDIO_HOLD_H
#define GH_STARTUP_QA_TITLE_AUDIO_HOLD_H
#include "startup_qa_finite_audio_wait.h"
/* A QA observation adapter: never advances or completes an audio device. */
static inline int gh_qa_title_hold_valid(gh_qa_title_audio_checkpoint hold)
{
    return hold.tick && hold.next_room != 0x20;
}
static inline int gh_qa_checkpoint_number(const char *text,unsigned base,uint64_t limit,uint64_t *out)
{
    uint64_t value=0;
    if(!text || !*text)return 0;
    for(;*text;++text){
        unsigned digit;
        if(*text>='0' && *text<='9')digit=(unsigned)(*text-'0');
        else if(*text>='a' && *text<='f')digit=(unsigned)(*text-'a'+10);
        else if(*text>='A' && *text<='F')digit=(unsigned)(*text-'A'+10);
        else return 0;
        if(digit>=base || digit>limit || value>(limit-digit)/base)return 0;
        value=value*base+digit;
    }
    *out=value;
    return 1;
}
static inline int gh_qa_checkpoint_room(const char *room,uint16_t *out)
{
    uint64_t value;
    unsigned base=10;
    if(!out || !room)return 0;
    if(room[0]=='0' && (room[1]=='x' || room[1]=='X')){base=16;room+=2;}
    if(!gh_qa_checkpoint_number(room,base,UINT16_MAX,&value) || value==0x20)return 0;
    *out=(uint16_t)value;
    return 1;
}
static inline int gh_qa_title_hold_parse(const char *tick,const char *room,
    gh_qa_title_audio_checkpoint *out)
{
    gh_qa_title_audio_checkpoint parsed;
    if(!out || !gh_qa_checkpoint_number(tick,10,UINT64_MAX,&parsed.tick) ||
       !parsed.tick || !gh_qa_checkpoint_room(room,&parsed.next_room))return 0;
    *out=parsed;
    return 1;
}
static inline int gh_qa_title_hold_applies(gh_qa_title_audio_checkpoint hold,
    unsigned room,unsigned next,unsigned state,int exit_begun)
{
    return gh_qa_title_hold_valid(hold) && room==0x20 && next==hold.next_room &&
           state==5 && exit_begun;
}
static inline int gh_qa_title_hold_ready(gh_qa_title_audio_checkpoint hold,
    uint64_t tick,unsigned room,unsigned next,unsigned state,int exit_begun,int real_ready)
{
    return real_ready && !(gh_qa_title_hold_applies(hold,room,next,state,exit_begun) && tick<hold.tick);
}
#endif

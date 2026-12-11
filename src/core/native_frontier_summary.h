#ifndef GH_NATIVE_FRONTIER_SUMMARY_H
#define GH_NATIVE_FRONTIER_SUMMARY_H
/* Optional, read-only failure evidence. No guest pointers or unbounded dumps. */
#include "game_title_player.h"
#include "game_init.h"
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {char bytes[4096];size_t used;int failed;} gh_frontier_json;
static inline void gh_frontier_append(gh_frontier_json *out,const char *format,...)
{
    if(out->failed)return;
    va_list args;va_start(args,format);
    int n=vsnprintf(out->bytes+out->used,sizeof(out->bytes)-out->used,format,args);
    va_end(args);
    if(n<0||(size_t)n>=sizeof(out->bytes)-out->used){out->failed=1;return;}
    out->used+=(size_t)n;
}
static inline void gh_frontier_string(gh_frontier_json *out,const char *text)
{
    if(!text){gh_frontier_append(out,"null");return;}
    gh_frontier_append(out,"\"");
    for(const unsigned char *p=(const unsigned char *)text;*p;p++){
        if(*p=='"'||*p=='\\')gh_frontier_append(out,"\\%c",*p);
        else if(*p<32)gh_frontier_append(out,"\\u%04x",(unsigned)*p);
        else gh_frontier_append(out,"%c",*p);
    }
    gh_frontier_append(out,"\"");
}
static inline void gh_frontier_field(gh_frontier_json *out,const gh_title_player_view *view,
    size_t offset,size_t width,int semantic_known)
{
    if((width!=1&&width!=2&&width!=4)||!semantic_known||!view||!view->bytes||offset>view->size||width>view->size-offset){
        gh_frontier_append(out,"null");return;
    }
    uint32_t value=0;
    memcpy(&value,view->bytes+offset,width);
    gh_frontier_append(out,"%u",(unsigned)value);
}
static inline void gh_frontier_named_field(gh_frontier_json *out,const gh_title_player_view *view,
    const char *name,size_t offset,size_t width,int known)
{
    gh_frontier_append(out,",\"%s\":",name);
    gh_frontier_field(out,view,offset,width,known);
}
static inline void gh_frontier_actor(gh_frontier_json *out,const gh_title_player_view *view,
    uint32_t handle,int handle_known,int enemy_layout)
{
    gh_frontier_append(out,"{\"handle\":");
    if(handle_known)gh_frontier_append(out,"%u",(unsigned)handle);
    else gh_frontier_append(out,"null");
    gh_frontier_named_field(out,view,"kind",0x2fe,2,1);
    gh_frontier_named_field(out,view,"stamp",0x640,2,enemy_layout);
    gh_frontier_named_field(out,view,"dependency",0x564,4,enemy_layout);
    gh_frontier_named_field(out,view,"state",0x2f4,2,1);
    gh_frontier_named_field(out,view,"state_word",0x2f4,4,1);
    gh_frontier_named_field(out,view,"phase",0x2f6,1,1);
    gh_frontier_named_field(out,view,"variant",0x2f7,1,1);
    gh_frontier_named_field(out,view,"hp",0x54a,2,1);
    gh_frontier_append(out,",\"original_vtable\":");
    if(view&&view->original_vtable214)gh_frontier_append(out,"%u",(unsigned)view->original_vtable214);
    else gh_frontier_append(out,"null");
    gh_frontier_append(out,",\"position_bits\":");
    const uintptr_t base=view?(uintptr_t)view->bytes:0;
    const uintptr_t position=view?(uintptr_t)view->alias_f0:0;
    if(view&&view->bytes&&view->size>=0xc0&&position>=base&&
       position-base<=view->size&&view->size-(position-base)>=12){
        uint32_t xyz[3];memcpy(xyz,view->alias_f0,sizeof(xyz));
        gh_frontier_append(out,"[%u,%u,%u]",(unsigned)xyz[0],(unsigned)xyz[1],(unsigned)xyz[2]);
    }else gh_frontier_append(out,"null");
    gh_frontier_append(out,"}");
}
typedef struct {
    const char *guard,*function,*file;
    unsigned line,stage,rank,status;
    uint32_t frontier,receiver_handle,room,work_clock;
    int receiver_handle_known,work_known,heat_known,call_effect_known,manager_known;
    unsigned heat_active,call_effect,manager;
    const gh_title_player_view *receiver,*source,*player;
    const uint8_t *contact;
    size_t contact_size;
    /* Optional original decision evidence. A bounded four-word MT preview
     * requires a separate opt-in and advances a copy, never this owner. */
    int decision_known;unsigned held_weapon,room_weapon_stage;uint32_t room_weapon_handle;
    const gh_game_mt *random;
    int effect_call_known;
    uint32_t effect_bank,effect_index,effect_mode,effect_scale,effect_part,effect_flags,effect_record_words[3];
    int32_t effect_selector;
    size_t effect_resource_bytes,effect_motion_offset,effect_sequence_offset;
    unsigned effect_registered_model,effect_bound,effect_complete,effect_sequence_valid,effect_resource_same;
} gh_native_frontier_summary;
static inline void gh_native_frontier_emit(const gh_native_frontier_summary *record)
{
    /* Enemy observations in QA need the rejected guard without enabling
     * ordinary per-frame input, motion and audio tracing. */
    const int saved_errno=errno;
    const char *enabled=getenv("GODHAND_TRACE_NATIVE_INPUT");
#ifdef GH_NATIVE_STARTUP_QA
    if(!enabled||strcmp(enabled,"1"))enabled=getenv("GODHAND_QA_CPU_FRONTIER");
#endif
    if(!record||!record->frontier||!record->status||!enabled||strcmp(enabled,"1")){errno=saved_errno;return;}
    gh_frontier_json out={0};
    gh_frontier_append(&out,"NATIVE_FRONTIER {\"pc\":\"%08X\",\"guard\":",(unsigned)record->frontier);
    gh_frontier_string(&out,record->guard);
    gh_frontier_append(&out,",\"function\":");gh_frontier_string(&out,record->function);
    gh_frontier_append(&out,",\"file\":");gh_frontier_string(&out,record->file);
    gh_frontier_append(&out,",\"line\":%u,\"stage\":%u,\"rank\":%u,\"status\":%u,\"room\":",
        record->line,record->stage,record->rank,record->status);
    if(record->work_known)gh_frontier_append(&out,"%u,\"work_clock\":%u",(unsigned)record->room,(unsigned)record->work_clock);
    else gh_frontier_append(&out,"null,\"work_clock\":null");
    gh_frontier_append(&out,",\"heat_active\":");
    if(record->heat_known)gh_frontier_append(&out,"%u",record->heat_active);
    else gh_frontier_append(&out,"null");
    gh_frontier_append(&out,",\"call_effect\":");
    if(record->call_effect_known)gh_frontier_append(&out,"%u",record->call_effect);
    else gh_frontier_append(&out,"null");
    gh_frontier_append(&out,",\"manager\":");
    if(record->manager_known)gh_frontier_append(&out,"%u",record->manager);
    else gh_frontier_append(&out,"null");
    gh_frontier_append(&out,",\"source_is_player\":%s,\"receiver\":",
        !record->source||!record->player?"null":record->source==record->player?"true":"false");
    gh_frontier_actor(&out,record->receiver,record->receiver_handle,record->receiver_handle_known,1);
    gh_frontier_append(&out,",\"source\":");
    const int same=record->source&&record->source==record->receiver;
    uint16_t source_kind=0;
    if(record->source&&record->source->bytes&&record->source->size>=0x300)
        memcpy(&source_kind,record->source->bytes+0x2fe,sizeof(source_kind));
    const int enemy_source=record->source&&record->source->original_vtable214==0x4479c8&&
        source_kind>=0x200&&source_kind<0x300;
    gh_frontier_actor(&out,record->source,record->receiver_handle,same&&record->receiver_handle_known,same||enemy_source);
    gh_frontier_append(&out,",\"player\":");gh_frontier_actor(&out,record->player,0,0,0);
    gh_frontier_append(&out,",\"receiver_guard_fields\":{");
    const gh_title_player_view *view=record->receiver;
    gh_frontier_append(&out,"\"mode\":");gh_frontier_field(&out,view,0x17bd,1,1);
    gh_frontier_named_field(&out,view,"sequence_flags",0x3ac,2,1);
    gh_frontier_named_field(&out,view,"behavior",0x16d0,4,1);
    gh_frontier_named_field(&out,view,"status",0x16d4,4,1);
    gh_frontier_named_field(&out,view,"timer_bits",0x173c,4,1);
    gh_frontier_named_field(&out,view,"yaw_bits",0x104,4,1);
    gh_frontier_named_field(&out,view,"facing_bits",0x760,4,1);
    gh_frontier_named_field(&out,view,"counter_selector",0x17bc,1,1);
    gh_frontier_named_field(&out,view,"hit_selector",0x17b9,1,1);
    gh_frontier_named_field(&out,view,"dodge_selector",0x17ba,1,1);
    gh_frontier_named_field(&out,view,"threshold_selector",0x17bb,1,1);
    gh_frontier_named_field(&out,view,"saved_hp",0x17ac,4,1);
    gh_frontier_named_field(&out,view,"retained_power",0x17b4,4,1);
    gh_frontier_named_field(&out,view,"item560",0x560,4,1);
    gh_frontier_append(&out,"},\"player_guard_fields\":{");
    view=record->player;
    gh_frontier_append(&out,"\"skill\":");gh_frontier_field(&out,view,0x5e8,4,1);
    gh_frontier_named_field(&out,view,"boost",0x5fc,4,1);
    gh_frontier_named_field(&out,view,"input_action",0x15f4,4,1);
    gh_frontier_append(&out,"},\"decision_fields\":");
    if(record->decision_known){
        view=record->receiver;
        gh_frontier_append(&out,"{\"held_weapon\":%u,\"room_weapon_handle\":%u,\"room_weapon_stage\":%u,\"distance618_bits\":",
            record->held_weapon,(unsigned)record->room_weapon_handle,record->room_weapon_stage);
        gh_frontier_field(&out,view,0x618,4,1);
        gh_frontier_named_field(&out,view,"field_object6ec",0x6ec,4,1);
        gh_frontier_named_field(&out,view,"lock16dc",0x16dc,4,1);
        gh_frontier_named_field(&out,view,"lock16e0",0x16e0,4,1);
        gh_frontier_named_field(&out,view,"turn_remaining5f0",0x5f0,4,1);
        gh_frontier_named_field(&out,view,"mirror17c3",0x17c3,1,1);
        gh_frontier_append(&out,"}");
    }else gh_frontier_append(&out,"null");
    gh_frontier_append(&out,",\"random_snapshot\":");
    const char *mt_enabled=getenv("GODHAND_TRACE_NATIVE_MT");
    if(record->random&&mt_enabled&&!strcmp(mt_enabled,"1")){
        const gh_game_mt original=*record->random;gh_game_mt preview=original;
        gh_frontier_append(&out,"{\"index\":%u,\"block0\":%u,\"preview_words\":[",
            (unsigned)original.index,(unsigned)original.words[0]);
        for(unsigned i=0;i<4;++i){uint32_t draw;
            if(gh_game_mt_next_0030f348(&preview,&draw))break;
            gh_frontier_append(&out,"%s%u",i?",":"",(unsigned)draw);
        }
        gh_frontier_append(&out,"]}");
    }else gh_frontier_append(&out,"null");
    gh_frontier_append(&out,",\"effect_call\":");
    if(record->effect_call_known){
        gh_frontier_append(&out,"{\"bank\":%u,\"index\":%u,\"mode_bits\":%u,\"selector\":%d,\"scale114_bits\":%u,\"part\":%u,\"flags\":%u,\"record_words\":[%u,%u,%u],\"resource_bytes\":%zu,\"motion_offset\":%zu,\"sequence_offset\":%zu,\"registered_model\":%u,\"bound\":%u,\"complete\":%u,\"sequence_valid\":%u,\"resource_same\":%u}",
            (unsigned)record->effect_bank,(unsigned)record->effect_index,(unsigned)record->effect_mode,
            (int)record->effect_selector,(unsigned)record->effect_scale,(unsigned)record->effect_part,
            (unsigned)record->effect_flags,(unsigned)record->effect_record_words[0],
            (unsigned)record->effect_record_words[1],(unsigned)record->effect_record_words[2],
            record->effect_resource_bytes,record->effect_motion_offset,record->effect_sequence_offset,
            record->effect_registered_model,record->effect_bound,record->effect_complete,
            record->effect_sequence_valid,record->effect_resource_same);
    }else gh_frontier_append(&out,"null");
    gh_frontier_append(&out,",\"contact\":{");
    gh_title_player_view contact={0};contact.bytes=(uint8_t *)record->contact;contact.size=record->contact_size;
    view=&contact;
    gh_frontier_append(&out,"\"effect\":");gh_frontier_field(&out,view,0x46,2,1);
    gh_frontier_named_field(&out,view,"power",0x4c,4,1);
    gh_frontier_named_field(&out,view,"bank",0x40,4,1);
    gh_frontier_named_field(&out,view,"program",0x44,2,1);
    gh_frontier_named_field(&out,view,"flags",0x60,4,1);
    gh_frontier_append(&out,"}}\n");
    if(!out.failed)fwrite(out.bytes,1,out.used,stderr);
    errno=saved_errno;
}
#endif

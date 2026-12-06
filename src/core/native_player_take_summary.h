#ifndef GH_NATIVE_PLAYER_TAKE_SUMMARY_H
#define GH_NATIVE_PLAYER_TAKE_SUMMARY_H
#include "game_player_frame.h"
#include "game_hitarea_frame.h"
#include "native_frontier_summary.h"

/* One shared QA/ordinary failure record; no success-path actor inspection. */
static inline void gh_player_take_frontier_emit(const gh_game_player_frame *s,
    uint32_t pc,unsigned status,const char *caller,unsigned line)
{
    const int saved_errno=errno;
    if(!s||!pc||!status)return;
#ifndef GH_NATIVE_STARTUP_QA
    const char *enabled=getenv("GODHAND_TRACE_NATIVE_INPUT");
    if(!enabled||strcmp(enabled,"1")){errno=saved_errno;return;}
    const char *tag="NATIVE_PLAYER_TAKE_STOP";
#else
    const char *tag="QA_PLAYER_FRAME_STOP";
#endif
    const gh_title_player_view *player=s->b.player?&s->b.player->view:NULL;
    const gh_hitarea_object *take=s->b.take_object;
    gh_title_player_view hit={0};
    if(take){hit.bytes=take->bytes;hit.size=take->size;}
    const gh_title_player_view *source=NULL;
    gh_title_player_view *owner=NULL;
    const int readable=hit.bytes&&hit.size>=0x64;
    const unsigned source_status=readable?(unsigned)gh_hitarea_object_last_hit_actor(take,&source):UINT32_MAX;
    const unsigned owner_status=readable?(unsigned)gh_hitarea_object_actor(take,&owner):UINT32_MAX;
    if(source_status)source=NULL;
    if(owner_status)owner=NULL;
    const int enemy=source&&source!=player&&source->original_vtable214==0x4479c8;
    gh_frontier_json out={0};
    gh_frontier_append(&out,"%s {\"file\":\"game_player_frame.c\",\"line\":%u,\"function\":",tag,line);
    gh_frontier_string(&out,caller);
    gh_frontier_append(&out,",\"pc\":\"%08X\",\"status\":%u,\"stage\":%u,\"damage_stage\":%u,\"pending_known\":%s",
        (unsigned)pc,status,(unsigned)s->stage,(unsigned)s->damage_stage,
        s->damage_stage>=4?"true":"false");
    if(s->damage_stage>=4)gh_frontier_append(&out,
        ",\"damage\":%d,\"damage_kind\":%u,\"pending_damage\":%d,\"pending_give\":%u",
        s->pending_damage,(unsigned)s->pending_damage_kind,s->pending_damage,(unsigned)s->pending_damage_kind);
    else gh_frontier_append(&out,",\"damage\":null,\"damage_kind\":null,\"pending_damage\":null,\"pending_give\":null");
    gh_frontier_append(&out,",\"room\":");
    if(s->b.work)gh_frontier_append(&out,"%u",(unsigned)s->b.work->room);
    else gh_frontier_append(&out,"null");
    gh_title_player_view work={0};work.bytes=(uint8_t *)s->b.work;work.size=sizeof(gh_boot_work);
    gh_frontier_named_field(&out,&work,"work_clock",0x210,4,1);
    gh_frontier_named_field(&out,player,"hp",0x54a,2,1);
    gh_frontier_named_field(&out,player,"state",0x2f4,4,1);
    gh_frontier_named_field(&out,player,"residual",0x160c,4,1);
    gh_frontier_append(&out,",\"input\":{\"started\":%u,\"result\":%d,\"owner_present\":%s,\"bindings_present\":%s",
        (unsigned)s->input_started,s->input_result,s->b.idle_input?"true":"false",
        s->b.idle_input_bindings?"true":"false");
    gh_frontier_named_field(&out,&work,"held",0,4,1);
    gh_frontier_named_field(&out,&work,"pressed",8,4,1);
    gh_frontier_named_field(&out,&work,"work_flags",0x5d8,4,1);
    gh_frontier_named_field(&out,player,"sequence",0x3ac,2,1);
    gh_frontier_named_field(&out,player,"flags",0x15f4,4,1);
    gh_frontier_named_field(&out,player,"direction",0x61e,1,1);
    gh_frontier_named_field(&out,player,"stick",0x61f,1,1);
    gh_frontier_named_field(&out,player,"buffer621",0x621,1,1);
    gh_frontier_named_field(&out,player,"buffer622",0x622,1,1);
    gh_frontier_named_field(&out,player,"buffer623",0x623,1,1);
    gh_frontier_named_field(&out,player,"buffer624",0x624,1,1);
    gh_frontier_named_field(&out,player,"buffer627",0x627,1,1);
    gh_frontier_append(&out,"}");
    gh_frontier_named_field(&out,&hit,"take_give",0x46,2,1);
    gh_frontier_named_field(&out,&hit,"take_power",0x4c,4,1);
    gh_frontier_named_field(&out,&hit,"take_bank",0x40,4,1);
    gh_frontier_named_field(&out,&hit,"take_program",0x44,2,1);
    gh_frontier_named_field(&out,&hit,"take_flags",0x60,4,1);
    gh_frontier_append(&out,",\"take_binding_known\":%s,\"source_status\":",
        s->b.take_binding_known?"true":"false");
    if(readable)gh_frontier_append(&out,"%u",source_status);else gh_frontier_append(&out,"null");
    gh_frontier_named_field(&out,source,"source_kind",0x2fe,2,1);
    gh_frontier_named_field(&out,source,"source_dependency",0x564,4,enemy);
    gh_frontier_named_field(&out,source,"source_stamp",0x640,2,enemy);
    gh_frontier_named_field(&out,source,"source_state",0x2f4,4,1);
    gh_frontier_named_field(&out,source,"source_sequence",0x3ac,2,1);
    gh_frontier_append(&out,",\"owner_status\":");
    if(readable)gh_frontier_append(&out,"%u",owner_status);else gh_frontier_append(&out,"null");
    gh_frontier_append(&out,",\"take_owner_is_player\":%s,\"source_is_player\":%s,\"owner\":",
        !owner||!player?"null":owner==player?"true":"false",
        !source||!player?"null":source==player?"true":"false");
    gh_frontier_actor(&out,owner,0,0,0);
    gh_frontier_append(&out,",\"source\":");gh_frontier_actor(&out,source,0,0,enemy);
    gh_frontier_append(&out,",\"sequence_effect\":");
    if(s->stage==24&&player&&player->bytes&&player->size>=0x3b0){
        uint16_t count;memcpy(&count,player->bytes+0x3ae,sizeof(count));
        const unsigned index=s->sequence_effect_index;
        const size_t row=0x3b0u+12u*index;
        gh_frontier_append(&out,"{\"count\":%u,\"index\":%u",(unsigned)count,index);
        const int known=count<=8&&index<count&&row+12u<=player->size;
        gh_frontier_named_field(&out,player,"parameter",row,1,known);
        gh_frontier_named_field(&out,player,"kind",row+1,1,known);
        gh_frontier_named_field(&out,player,"mode",row+4,4,known);
        gh_frontier_named_field(&out,player,"selector",row+8,1,known);
        gh_frontier_named_field(&out,player,"flags",row+9,1,known);
        gh_frontier_append(&out,"}");
    }else gh_frontier_append(&out,"null");
    const gh_motion_sound_request *sound=&s->damage_sound_request;
    gh_frontier_append(&out,",\"sound\":{\"request_present\":%s,\"bank\":",sound->actor?"true":"false");
    if(sound->actor)gh_frontier_append(&out,"%d,\"program\":%d,\"argument7\":%u,\"argument8\":%u",
        (int)sound->bank,(int)sound->program,(unsigned)sound->argument7,(unsigned)sound->argument8);
    else gh_frontier_append(&out,"null,\"program\":null,\"argument7\":null,\"argument8\":null");
    gh_frontier_append(&out,",\"hurt_phase\":%u,\"hurt_sample_phase\":%u,\"stored_hurt_program\":%u}}\n",
        (unsigned)s->hurt_phase,(unsigned)s->hurt_sample_phase,(unsigned)s->hurt_sound_program);
    if(!out.failed)fwrite(out.bytes,1,out.used,stderr);
    errno=saved_errno;
}
#endif

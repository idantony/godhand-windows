#include "game_actor_motion_md1_recoil.h"
#include "game_actor_sequence.h"
#include "registered_em27_room363.h"
#include "game_enemy_home_rows.h"
#include "game_scene_at_geometry.h"
#include "game_scene_at_damage.h"
#include "game_scene_at_jump.h"
#include "id_layout_rotation.h"
#include "game_player_root_delta.h"
#include "game_enemy_route_graph.h"
#include "game_player_targets.h"
#include "game_enemy_move.h"
#include "game_enemy_ems.h"
#include "game_enemy_recovery_rows.h"
#include "game_effect_attack.h"
#include "game_actor_motion_arena_boss.h"
#include "game_actor_motion_card_air.h"
#include "game_actor_motion_arena_md2.h"
#include "game_enemy_md2_take.h"
#include "game_enemy_manager.h"
#include "game_enemy_resources.h"
#include "game_om_initialize.h"
#include "game_enemy_row2.h"
#include "game_enemy_request.h"
#include "game_model_texture_scroll.h"
#include "game_ray_query.h"
#include "game_actor_inverse.h"
#include "sdk_rotation_trig.h"
#include "frame_state.h"
#include "native_frontier_summary.h"
#include <fenv.h>
#include <math.h>
#include <string.h>
#ifdef GH_NATIVE_STARTUP_QA
#include <stdio.h>
#endif

enum {
    HEADINGS=1, HIT_CHECK, TIMERS, TEXTURES, SOLIDS, ATTACK_AREAS,
    PREDICT_TARGET, SELECT_AI, RANK_AI, AI_CONTINUATION, RETURNED
};

static uint32_t word(const uint8_t *p){uint32_t v;memcpy(&v,p,4);return v;}
static void put(uint8_t *p,uint32_t v){memcpy(p,&v,4);}
static uint16_t half(const uint8_t *p){return (uint16_t)(p[0]|((uint16_t)p[1]<<8));}
static void put_half(uint8_t *p,uint16_t v){memcpy(p,&v,2);}

/* Capture every failed Take at the common caller, including unlabelled leaf
 * guards. All fields are read-only and bounded; ordinary runs remain opt-in. */
static void emit_take_frontier(const gh_enemy202_move *s,const gh_title_player_view *player,
 unsigned rank,uint32_t pc,unsigned status,unsigned line)
{
    const int saved_errno=errno;
    const char *enabled=getenv("GODHAND_TRACE_NATIVE_INPUT");
    if(!s||!status||!enabled||strcmp(enabled,"1")){errno=saved_errno;return;}
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_hitarea_object *body=s->runtime.hitareas?&s->runtime.hitareas->units[0]:NULL;
    const gh_title_player_view *source=NULL;
    if(body&&body->bytes&&body->size>=0x64&&gh_hitarea_object_last_hit_actor(body,&source))source=NULL;
    const gh_boot_work *work=entry?entry->b.work:NULL;
    const gh_game_init_state *init=entry?entry->b.init:NULL;
    const gh_native_frontier_summary record={.guard="enemy_take.caller",
        .function=s->enemy?"gh_enemy202_hit_0020a178":"gh_enemy_devil_hit_0020a178",
        .file="game_enemy_move.c",.line=line,.stage=s->damage.phase,.rank=rank,.status=status,
        .frontier=pc?pc:0x20a178,.receiver_handle=entry?entry->handle:0,
        .receiver_handle_known=entry&&entry->handle,.work_known=work!=NULL,
        .room=work?(uint16_t)work->room:0,.work_clock=work?word((const uint8_t *)work+0x210):0,
        .heat_known=init!=NULL,.heat_active=init?init->heat[0x10]:0,
        .call_effect_known=s->damage.phase!=0,.call_effect=s->damage.effect,
        .receiver=entry?&entry->object.view:NULL,.source=source,.player=player,
        .contact=body?body->bytes:NULL,.contact_size=body?body->size:0};
    gh_native_frontier_emit(&record);
    errno=saved_errno;
}
gh_actor_motion_status gh_enemy_recovery_0026f120(gh_enemy_recovery_call *call,
    const gh_title_player_view *actor,gh_actor_model *model,gh_motion_sound_consumer sound,
    void *context,gh_game_mt *random,int *triggered,uint32_t *frontier)
{
    if(frontier)*frontier=0;
    if(!call||!actor||!actor->bytes||actor->size<0x17d0||!triggered||!frontier)
        return GH_ACTOR_MOTION_ARGUMENT;
    uint8_t *p=actor->bytes;
    *triggered=0;
    if(call->phase>2)return GH_ACTOR_MOTION_ARGUMENT;
    if(!call->phase){
        if((int32_t)word(p+0x5b4)<200)return GH_ACTOR_MOTION_OK;
        if(!model||!sound){*frontier=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
        put(p+0x5b4,0);
        put(p+0x17cc,0x43160000u);
        call->sound=(gh_motion_sound_request){.model=model,.actor=actor,.bank=0,.program=0x8c};
        call->phase=1;
    }
    if(call->sound.actor!=actor||call->sound.model!=model)return GH_ACTOR_MOTION_ARGUMENT;
    if(call->phase==1){
        if(!sound){*frontier=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
        uint32_t handle;
        const gh_actor_motion_status status=sound(context,&call->sound,&handle,frontier);
        if(status){if(!*frontier)*frontier=0x2cba48;return status;}
        p[0x621]=0;
        call->phase=2;
    }
    switch(word(p+0x564)){
    case 0x227:case 0x228:case 0x229:case 0x22a:case 0x22b:
    case 0x23a:case 0x243:case 0x24a:case 0x24b:{
        uint32_t draw;
        if(!random||gh_game_mt_next_0030f348(random,&draw)){
            *frontier=0x31cfe0;return GH_ACTOR_MOTION_UNSUPPORTED;
        }
        p[0x621]=(uint8_t)(draw&1u);
        break;
    }
    default:break;
    }
    *triggered=1;
    memset(call,0,sizeof(*call));
    return GH_ACTOR_MOTION_OK;
}

static float number(uint32_t bits){float v;memcpy(&v,&bits,4);return v;}
static uint32_t bits(float value){uint32_t v;memcpy(&v,&value,4);return v;}
static float sub(float a,float b){volatile float v=a-b;return v;}
static float add(float a,float b){volatile float v=a+b;return v;}
static float mul(float a,float b){volatile float v=a*b;return v;}
static float ordered_abs(float f){return f<0?-f:f;}
static int positive_hp(const uint8_t *p){unsigned hp=half(p+0x54a);return hp&&hp<0x8000;}
static gh_actor_motion_status stop(gh_enemy202_move *s,uint32_t pc,gh_actor_motion_status e)
{
#ifdef GH_NATIVE_STARTUP_QA
    if(pc==0x260b30&&s->runtime.entry){
        const gh_enemy_entry *entry=s->runtime.entry;
        const gh_title_player_view *view=&entry->object.view;
        if(view->bytes&&view->size>=0x1898){
            const uint8_t *p=view->bytes;
            const unsigned flags=half(p+0x3ac),offset=(flags&2u)?0x1884:0x1870;
            fprintf(stderr,"QA_ATTACK_AREA_FAILURE {\"pc\":\"%08X\",\"stamp\":%u,"
                "\"dependency\":%u,\"runtime_dependency\":%u,\"ai_pc\":\"%08X\",\"resource_row\":%u,"
                "\"hit_flags\":%u,\"params_offset\":%u,\"profile\":%u,\"power\":%u,"
                "\"give\":%u,\"target\":%u,\"cue\":%u}\n",pc,entry->request.entry_number,
                entry->request.dependency_kind,word(p+0x564),s->pending_ai_pc,s->reaction_resource_offset,
                flags,offset,word(p+offset),word(p+offset+4),word(p+offset+8),
                word(p+offset+12),half(p+offset+16));
        }
    }
    if(pc==0x14fb48&&s->runtime.entry){
        const gh_enemy_entry *entry=s->runtime.entry;
        const gh_title_player_view *view=&entry->object.view;
        if(view->bytes&&view->size>=0x568){
            const uint8_t *p=view->bytes;
            const unsigned count=half(p+0x3ae);
            fprintf(stderr,"QA_SEQUENCE_EFFECT_FAILURE {\"pc\":\"%08X\",\"room\":%u,"
                "\"stamp\":%u,\"dependency\":%u,\"runtime_dependency\":%u,\"ai_pc\":\"%08X\",\"resource_row\":%u,"
                "\"sequence_offset\":%zu,\"sequence_valid\":%u,\"sequence_resource_matches_owner\":%u,"
                "\"count\":%u,\"cursor\":%u,\"records\":[",pc,
                entry->b.work?entry->b.work->room:0,entry->request.entry_number,
                entry->request.dependency_kind,word(p+0x564),s->pending_ai_pc,s->reaction_resource_offset,
                s->runtime.motion?s->runtime.motion->sequence_offset:0,
                s->runtime.motion?s->runtime.motion->sequence_valid:0,
                s->runtime.motion&&s->runtime.motion->b.resource==entry->resource.bytes,
                count,s->death_effect_cursor);
            for(unsigned i=0;i<count&&i<8;++i){
                const uint8_t *record=p+0x3b0+12*i;
                fprintf(stderr,"%s{\"bank\":%u,\"index\":%u,\"mode\":%d,\"part\":%u,\"flags\":%u}",
                    i?",":"",record[0],record[1],(int32_t)word(record+4),record[8],record[9]);
            }
            fprintf(stderr,"]}\n");
        }
    }
#endif
    s->frontier=pc;
    return e;
}

#ifdef GH_NATIVE_STARTUP_QA
/* Several native guards intentionally name the same original callee. Keep
 * their source location in QA evidence so a replay identifies the actual
 * failed predicate without changing the original invocation or its cursor. */
static gh_actor_motion_status stop_at_source(gh_enemy202_move *s,uint32_t pc,
    gh_actor_motion_status e,const char *source_file,unsigned source_line)
{
    const char *file=source_file;
    for(const char *part=source_file;*part;part++)
        if(*part=='/'||*part=='\\')file=part+1;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_title_player_view *view=entry?&entry->object.view:NULL;
    const uint8_t *p=view&&view->bytes&&view->size>=0x568?view->bytes:NULL;
    if(pc==0x26ab20&&s&&s->pickup_weapon_handle&&s->targets.resolve){
        const uint32_t handle=s->pickup_weapon_handle;
        gh_title_player_view object={0};uint32_t target_pc=0;
        const int result=(int)s->targets.resolve(s->targets.context,handle,&object,&target_pc);
        const uint8_t *q=!result&&object.bytes&&object.size>=0x668?object.bytes:NULL;
        fprintf(stderr,"QA_PICKUP_STOP {\"handle\":%u,\"status\":%d,\"resolved\":%d,"
            "\"kind\":%u,\"vtable\":%u,\"state\":%u,\"ready\":%u,\"size\":%zu}\n",
            handle,result,q!=NULL,q?half(q+0x2fe):0,object.original_vtable214,
            q?word(q+0x2f4):0,q?q[0x664]:0,object.size);
    }
    if(pc==0x230f20&&p&&view->size>=0x186c){
        const gh_object_view *r=&entry->resource;
        const gh_actor_motion *motion=s->runtime.motion;
        const gh_actor_model *model=&entry->initialize.model.model;
        gh_title_player_view peer={0};uint32_t target_pc=0;
        const uint32_t handle=word(p+0x17a0);
        const int target_status=handle&&s->targets.resolve?
            (int)s->targets.resolve(s->targets.context,handle,&peer,&target_pc):-1;
        fprintf(stderr,"QA_LINKED_TURN_FAILURE {\"handle\":%u,\"object_kind\":%u,"
            "\"appearance\":%u,\"registered_model\":%d,\"resource_kind\":%u,"
            "\"resource_size\":%zu,\"resource_extent\":%zu,\"extent_known\":%u,"
            "\"model_owner\":%d,\"motion_owner\":%d,\"resource_owner\":%d,"
            "\"row1b8\":[%u,%u],\"linked_handle\":%u,\"target_status\":%d,"
            "\"target_pc\":%u,\"target_size\":%zu,\"target_vtable\":%u,"
            "\"target_dependency\":%u,\"target_state\":%u,\"pending_stage\":%u,"
            "\"seq_flags\":%u,\"timers\":[%u,%u,%u,%u]}\n",
            entry->handle,entry->request.object_kind,entry->request.appearance,
            gh_enemy_entry_model_is_registered(model),r->kind,r->size,r->file_extent,
            r->file_extent_known,model->root.bytes==p,motion&&motion->b.model==model,
            motion&&motion->b.resource==r->bytes,
            r->bytes&&r->size>=0x1c0?word(r->bytes+0x1b8):0,
            r->bytes&&r->size>=0x1c0?word(r->bytes+0x1bc):0,
            handle,target_status,target_pc,peer.size,peer.original_vtable214,
            peer.bytes&&peer.size>=0x568?word(peer.bytes+0x564):0,
            peer.bytes&&peer.size>=0x2f8?half(peer.bytes+0x2f4):0,s->substate67_stage,
            half(p+0x3ac),word(p+0x5f0),word(p+0x5f4),word(p+0x5f8),word(p+0x5fc));
    }
    if(p&&view->size>=0x17cc&&half(p+0x2f4)==0x701&&s->enemy){
        const gh_hitarea_object *body=&s->enemy->hitareas.units[0];
        const gh_title_player_view *source=NULL;
        const uint8_t *hit=s->enemy->hitareas.created[0]&&body->size>=0x64?body->bytes:NULL;
        fprintf(stderr,"QA_KNOCKDOWN_STOP {\"pc\":\"%08X\",\"stamp\":%u,\"mirror\":%u,"
            "\"timer16ec\":%u,\"timer17b0\":%u,\"timer17ca\":%u,\"selector17b8\":%u,"
            "\"source_is_player\":%d,\"flags\":%u,\"bank\":%u,\"program\":%u,\"effect\":%u,\"power\":%u}\n",
            pc,half(p+0x640),p[0x17c3],word(p+0x16ec),p[0x17b0],half(p+0x17ca),p[0x17b8],
            hit&&s->player&&!gh_hitarea_object_last_hit_actor(body,&source)&&source==s->player,
            hit?word(hit+0x60):0,hit?word(hit+0x40):0,hit?half(hit+0x44):0,
            hit?half(hit+0x46):0,hit?word(hit+0x4c):0);
    }
    const uint8_t *manager=entry&&entry->b.init?entry->b.init->enemies:NULL;
    const gh_actor_motion *death_motion=s->runtime.motion;
    const gh_actor_model *death_model=entry?&entry->initialize.model.model:NULL;
    const gh_actor_motion_invocation *death_call=death_motion?&death_motion->original_call:NULL;
    fprintf(stderr,"QA_ENEMY_STOP {\"file\":\"%s\",\"line\":%u,"
        "\"pc\":\"%08X\",\"status\":%u,\"stage\":%u,\"ai_pc\":\"%08X\","
        "\"room\":%u,\"stamp\":%u,\"dependency\":%u,\"runtime_dependency\":%u,"
        "\"state\":%u,\"phase\":%u,\"variant\":%u,\"resource_row\":%u,"
        "\"effect_cursor\":%u,\"death_phase\":%u,\"drop_kind\":%u,"
        "\"hp\":%u,\"flags16d0\":%u,\"flags16d4\":%u,"
        "\"move_context\":{\"stage\":%u,\"known\":%u,\"home_mode\":%u,\"timer_bits\":%u,\"distance_bits\":%u},"
        "\"decision_context\":{\"known\":%u,\"pair_request_5a5\":%u,\"pair_signal_5a2\":%u,"
        "\"inhibit_5b5\":%u,\"grab_53c\":%u,\"evade_53d\":%u},"
        "\"death_context\":{\"manager_known\":%u,\"manager53e\":%u,\"raw1644\":%u,\"sequence_flags\":%u,\"sample430\":%u,"
        "\"saved_hp\":%u,\"retained_power\":%u,\"last_sample_bits\":%u,\"end_count\":%u,"
        "\"registered\":%u,\"default_counter\":%u,\"parts_ready\":%u,\"part_count\":%u,\"resource_extent\":%zu,"
        "\"resource_same\":%u,\"bound\":%u,\"complete\":%u,\"sequence_valid\":%u,\"motion_offset\":%zu,\"sequence_offset\":%zu,"
        "\"call_complete\":%u,\"call_same_owner\":%u,\"call_motion\":%zu,\"call_candidate\":%zu,\"call_start\":%u,\"call_blend\":%u,\"call_flags\":%u,\"call_release\":%u}}\n",
        file,source_line,pc,(unsigned)e,s->stage,s->pending_ai_pc,
        entry&&entry->b.work?entry->b.work->room:0,entry?entry->request.entry_number:0,
        entry?entry->request.dependency_kind:0,p?word(p+0x564):0,
        p?half(p+0x2f4):0,p?p[0x2f6]:0,p?p[0x2f7]:0,
        s->reaction_resource_offset,s->death_effect_cursor,
        (unsigned)s->death_fade_phase,(unsigned)s->death_item,p?half(p+0x54a):0,
        p&&view->size>=0x16d8?word(p+0x16d0):0,p&&view->size>=0x16d8?word(p+0x16d4):0,
        (unsigned)s->substate67_stage,(unsigned)(p&&view->size>=0x16c8),
        p&&view->size>=0x16c8?word(p+0x16c4):0,p&&view->size>=0x16c8?word(p+0x16c0):0,
        p&&view->size>=0x16c8?word(p+0x618):0,
        (unsigned)!!manager,manager?manager[0x5a5]:0,manager?manager[0x5a2]:0,
        manager?manager[0x5b5]:0,manager?manager[0x53c]:0,manager?manager[0x53d]:0,
        !!(entry&&entry->b.init),entry&&entry->b.init?entry->b.init->enemies[0x53e]:0,
        p&&view->size>=0x1648?word(p+0x1644):0,p&&view->size>=0x3ae?half(p+0x3ac):0,
        p&&view->size>=0x434?word(p+0x430):0,
        p&&view->size>=0x17b0?word(p+0x17ac):0,p&&view->size>=0x17b8?word(p+0x17b4):0,
        p&&view->size>=0x420?word(p+0x41c):0,p&&view->size>=0x437?p[0x436]:0,
        gh_enemy_entry_model_is_registered(death_model),
        gh_enemy_entry_model_is_default_counter(death_model),death_model?death_model->parts_ready:0,
        death_model?death_model->part_count:0,entry?entry->resource.file_extent:0,
        !!(entry&&death_motion&&death_motion->b.model==death_model&&death_motion->b.resource==entry->resource.bytes&&
            death_motion->b.resource_bytes==entry->resource.file_extent),
        death_motion?death_motion->bound:0,death_motion?death_motion->complete:0,death_motion?death_motion->sequence_valid:0,
        death_motion?death_motion->motion.offset:0,death_motion?death_motion->sequence_offset:0,
        death_call?death_call->complete:0,!!(entry&&death_call&&death_call->model==death_model&&death_call->work==entry->b.work&&
            death_call->resource==entry->resource.bytes&&death_call->resource_bytes==entry->resource.file_extent),
        death_call?death_call->motion_offset:0,death_call?death_call->candidate_offset:0,
        death_call?death_call->start_frame_bits:0,death_call?death_call->blend_frames:0,
        death_call?death_call->flags:0,death_call?death_call->release_previous:0);
    if(pc==0x234d30&&entry&&p&&view->size>=0x186b&&
       entry->resource.bytes&&entry->resource.size>=0x7d8){
        const gh_actor_model *model=&entry->initialize.model.model;
        const gh_actor_motion *motion=s->runtime.motion;
        fprintf(stderr,"QA_R100_STAMP11_GRAB_ORIGIN {\"request_flags\":%u,\"dependency_flags\":%u,\"appearance\":%u,\"home\":%u,\"registered\":%u,\"default_counter\":%u,\"published\":%u,\"model_root_same\":%u,\"motion_model_same\":%u,\"resource_same\":%u,\"extent\":%zu,\"held\":[%u,%u,%u],\"room_weapon\":%u,\"selectors\":[%u,%u,%u,%u,%u],\"rows\":[%u,%u,%u]}\n",
            entry->request.flags,entry->request.dependency_flags,p[0x1650],word(p+0x16c4),
            gh_enemy_entry_model_is_registered(model),gh_enemy_entry_model_is_default_counter(model),entry->published,
            model->root.bytes==p,motion&&motion->b.model==model,motion&&motion->b.resource==entry->resource.bytes,
            entry->resource.file_extent,word(p+0x6e4),word(p+0x6e8),word(p+0x6ec),
            s->enemy?!!gh_enemy_timers_room_weapon(&s->enemy->timers):0,
            p[0x17b9],p[0x17ba],p[0x17bb],p[0x17bc],p[0x17bd],
            word(entry->resource.bytes+0x7cc),word(entry->resource.bytes+0x7d0),word(entry->resource.bytes+0x7d4));
    }
    return stop(s,pc,e);
}
#define stop(s,pc,e) stop_at_source((s),(pc),(e),__FILE__,__LINE__)
#endif

static int position(const gh_title_player_view *view,float xyz[3])
{
    if(!view||!view->bytes||!view->alias_f0)return 0;
    uintptr_t start=(uintptr_t)view->bytes,alias=(uintptr_t)view->alias_f0;
    if(alias<start||alias-start>view->size||view->size-(alias-start)<12)return 0;
    memcpy(xyz,view->alias_f0,12);
    return isfinite(xyz[0])&&isfinite(xyz[1])&&isfinite(xyz[2]);
}

static int set_round(fenv_t *env,int mode)
{
    if(feholdexcept(env))return 0;
    if(!fesetround(mode))return 1;
    (void)fesetenv(env);
    return 0;
}

static const uint8_t *elf_span(const void *image,size_t size,uint32_t address,size_t count_bytes)
{
    const uint8_t *elf=image;
    if(!elf||size<52||memcmp(elf,"\177ELF\1\1\1",7)||half(elf+18)!=8||half(elf+42)!=32)
        return NULL;
    uint32_t offset=word(elf+28);
    unsigned count=half(elf+44);
    if(offset>size||count>(size-offset)/32)return NULL;
    for(unsigned i=0;i<count;i++){
        const uint8_t *ph=elf+offset+(size_t)i*32;
        uint32_t base=word(ph+8),extent=word(ph+16),file=word(ph+4);
        if(word(ph)!=1||address<base||(uint64_t)address+count_bytes>(uint64_t)base+extent)continue;
        uint64_t start=(uint64_t)file+address-base;
        return start<=size&&size-start>=count_bytes?elf+(size_t)start:NULL;
    }
    return NULL;
}

static int body_allows_no_hit(gh_enemy_move_actor *actor)
{
    const gh_hitarea_object *body=&actor->hitareas->units[0];
    const uint8_t *p=actor->entry->object.view.bytes;
    if(actor->hitareas->created[0]){
        gh_title_player_view *owner;
        if(gh_hitarea_object_actor(body,&owner)||(!body->fallback&&owner!=&actor->entry->object.view)||
            body->size<0x64)return -1;
    }
    float drain=number(word(p+0x770)),cooldown=number(word(p+0x54c));
    if(!isfinite(drain)||!isfinite(cooldown)||(drain>0&&positive_hp(p)))return 0;
    if(!actor->hitareas->created[0]||!(word(body->bytes+0x60)&1u)||cooldown>0)return 1;
    return !(half(p+0x3ac)&8u)&&half(body->bytes+0x46)==0x2b;
}

static gh_actor_motion_status tick_timers(gh_enemy202_move *s,uint8_t *p)
{
    static const uint16_t counters[]={0x16dc,0x16e0,0x16ec};
    static const uint16_t timers[]={0x17cc,0x1714,0x16e4,0x1720,0x1724,0x1728,
        0x172c,0x1730,0x173c,0x1740,0x1744,0x1734,0x1748,0x174c,0x1750,
        0x1760,0x1764,0x1768,0x176c,0x1770,0x1754,0x16c0};
    const float rate=number(word(p+0x5a8));
    if(!isfinite(rate))return stop(s,0x2090c4,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t next[sizeof(timers)/sizeof(*timers)];
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2090c4,GH_ACTOR_MOTION_CALLEE);
    int valid=1;
    for(unsigned i=0;i<sizeof(timers)/sizeof(*timers);i++){
        float value=number(word(p+timers[i]));
        if(!isfinite(value)){valid=0;break;}
        if(timers[i]==0x1754&&(half(p+0x3ac)&8u))value=10;
        else if(value>0&&!(timers[i]==0x16c0&&value==999999.9f))value=sub(value,rate);
        if(!isfinite(value)){valid=0;break;}
        next[i]=bits(value);
    }
    if(fesetenv(&env)||!valid)return stop(s,0x2090c4,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t flags=word(p+0x16d4);
    put(p+0x16d0,word(p+0x16d0)&0x77288b82u);
    put(p+0x16d4,flags&0xffb1dbbbu);
    p[0x617]=(uint8_t)((flags>>21)&1u);
    for(unsigned i=0;i<3;i++){
        uint32_t value=word(p+counters[i]);
        if(value)put(p+counters[i],value-1);
    }
    if(!positive_hp(p))put(p+0x16ec,0);
    uint16_t react=half(p+0x17ca);
    if(react)put_half(p+0x17ca,(uint16_t)(react-1));
    if(number(word(p+0x17cc))>0&&number(next[0])<=0){
        put(p+0x5b4,0);
        put(p+0x16d4,word(p+0x16d4)&~0x10000000u);
    }
    for(unsigned i=0;i<sizeof(timers)/sizeof(*timers);i++)put(p+timers[i],next[i]);
    if(p[0x17b0])p[0x17b0]--;
    return GH_ACTOR_MOTION_OK;
}

static float distance_xz(const float a[3],const float b[3])
{
    float x=sub(a[0],b[0]),z=sub(a[2],b[2]);
    return add(mul(x,x),mul(z,z));
}

static int r101_scenery_enemy(const gh_boot_work *work,const uint8_t *actor)
{
    return work->room==0x101&&word(actor+0x564)==0x227&&half(actor+0x640)==9&&actor[0x1650]==4;
}

static int r101_gate_exchanged_enemy(const gh_boot_work *work,const uint8_t *actor)
{
    const unsigned stamp=half(actor+0x640);
    return work->room==0x101&&word(actor+0x564)==0x227&&actor[0x1650]==4&&
        (stamp==10||stamp==11);
}

static int r105_exchanged_enemy(const gh_boot_work *work,const uint8_t *actor)
{
    return work->room==0x105&&word(actor+0x564)==0x227&&half(actor+0x640)==2&&actor[0x1650]==0;
}

static int r105_opening_enemy(const gh_boot_work *work,const uint8_t *actor)
{
    if(work->room!=0x105||actor[0x1650])return 0;
    const uint32_t dependency=word(actor+0x564);
    const unsigned stamp=half(actor+0x640);
    return (dependency==0x200&&stamp==0)||(dependency==0x203&&stamp==1)||
        (dependency==0x227&&stamp==2);
}

static int r105_battle_enemy(const gh_boot_work *work,const uint8_t *actor)
{
    if(work->room!=0x105||actor[0x1650])return 0;
    const uint32_t dependency=word(actor+0x564);
    const unsigned stamp=half(actor+0x640);
    return (stamp==7&&dependency==0x200)||(stamp==8&&dependency==0x202);
}

static int r102_gate_actor(const gh_boot_work *work,const uint8_t *actor)
{
    const uint32_t dependency=word(actor+0x564);
    const uint16_t stamp=half(actor+0x640);
    return work->room==0x102&&!actor[0x1650]&&
        ((stamp==0x19&&dependency==0x202)||(stamp==0x1a&&dependency==0x203));
}

static int r102_gate_reinforcement(const gh_boot_work *work,const uint8_t *actor)
{
    return word(actor+0x16c4)==2&&r102_gate_actor(work,actor);
}

static int r102_em00_stamp11(const gh_boot_work *work,const uint8_t *p)
{
    return work->room==0x102&&word(p+0x564)==0x200&&half(p+0x640)==11&&p[0x1650]==5;
}

static int r102_em00_stamp3(const gh_boot_work *work,const uint8_t *p)
{
    return work->room==0x102&&word(p+0x564)==0x200&&half(p+0x640)==3&&p[0x1650]==1;
}

static int r102_em00_stamp7_grab(const gh_boot_work *work,const uint8_t *p)
{
    return work->room==0x102&&word(p+0x564)==0x200&&half(p+0x640)==7&&!p[0x1650]&&
        word(p+0x16c4)==2;
}

static int r102_grab_escape_counter(const gh_boot_work *work,const uint8_t *p)
{
    return (r102_em00_stamp11(work,p)||r102_em00_stamp3(work,p)||r102_em00_stamp7_grab(work,p))&&p[0x2f7]==1;
}

static int r102_gate_em0a(const gh_boot_work *work,const uint8_t *actor)
{
    return work->room==0x102&&word(actor+0x564)==0x20a&&half(actor+0x640)==2&&
        actor[0x1650]==5&&!word(actor+0x16c4);
}

/* 232500 already implements EM0A's fixed row8F0/Give42 wide kick.
 * Bind that service to the factory's actual model/resource, not a room/stamp. */
static int registered_em0a_wide_owner(const gh_enemy_move_actor *runtime,const uint8_t *p)
{
    const gh_enemy_entry *entry=runtime->entry;
    const gh_actor_motion *motion=runtime->motion;
    const gh_actor_model *model=&entry->initialize.model.model;
    const gh_object_view *resource=&entry->resource;
    return gh_enemy_entry_model_is_registered(model)&&model->root.bytes==p&&
        entry->request.object_kind==0x202&&entry->request.dependency_kind==0x20a&&
        !entry->request.dependency_flags&&word(p+0x564)==0x20a&&
        p[0x1650]==entry->request.appearance&&resource->kind==0x202&&resource->bytes&&
        resource->file_extent_known&&resource->file_extent<=resource->size&&resource->file_extent>=0x8fc&&
        motion&&motion->b.model==model&&motion->b.work==entry->b.work&&
        motion->b.resource==resource->bytes&&motion->b.resource_bytes==resource->file_extent&&
        half(p+0x2f4)==0x4500&&p[0x2f6]<=1&&!p[0x2f7]&&
        (!p[0x17c3]||(p[0x17c3]==1&&entry->b.work&&
         (entry->b.work->room==0x105||(entry->b.work->room==0x101&&entry->request.entry_number==20))&&
         gh_actor_motion_registered_em0a_resource(&motion->b)))&&
        !word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(runtime->timers);
}

static int charge_owner_00224090(const gh_enemy_entry *entry,const uint8_t *actor)
{
    if(gh_enemy203_is_r104_entry(&entry->request,entry->b.work->room))return 1;
    if(entry->object.view.bytes==actor&&!word(actor+0x6ec)&&!actor[0x17c3]&&
       gh_effect_registered_em0a_charge_owner(&entry->initialize.model.model,&entry->object.view))return 1;
    return r102_gate_em0a(entry->b.work,actor)&&entry->published&&
        entry->object.view.bytes==actor&&entry->object.view.original_vtable214==0x4479c8&&
        entry->request.object_kind==0x202&&entry->request.dependency_kind==0x20a&&
        entry->request.entry_number==2&&entry->request.appearance==5&&
        entry->request.flags==0x10000000u&&!entry->request.dependency_flags&&
        half(actor+0x2fe)==0x202&&entry->resource.kind==0x202;
}

/* The shared heat-selected EM02 sequences attach both charge effects on frame 1.
 * Use the sequence already bound by 224090; heat can change after selection. */
static const uint8_t *r102_charge_effect_records(const gh_enemy202_move *s,const uint8_t *actor)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    if(s->pending_ai_pc!=0x224090||word(actor+0x2f4)!=0x00031a00u||
       !charge_owner_00224090(entry,actor)||
       !s->enemy||entry!=&s->enemy->entry||motion!=&s->enemy->motion.motion)return NULL;
    const gh_object_view *resource=&entry->resource;
    const size_t length=resource->file_extent,seq=motion->sequence_offset;
    if(!resource->bytes||!resource->file_extent_known||length>resource->size||length<0x968||
       !motion->bound||!motion->complete||!motion->sequence_valid||
       motion->b.model!=&entry->initialize.model.model||motion->b.work!=entry->b.work||
       motion->b.resource!=resource->bytes||motion->b.resource_bytes!=length||
       motion->motion.bytes!=resource->bytes||motion->motion.size!=length||
       motion->motion.offset!=word(resource->bytes+0x95c)||
       (seq!=word(resource->bytes+0x960)&&seq!=word(resource->bytes+0x964))||
       seq>length||length-seq<0x20)return NULL;
    const uint8_t *header=resource->bytes+seq;
    const unsigned offset=half(header+0x14);
    if(memcmp(header,"SEQ\0",4)||header[0x1c]!=1||half(header+0x16)!=2||
       offset>length-seq||length-seq-offset<24)return NULL;
    return header+offset;
}

static int r102_em03_stamp8(const gh_boot_work *work,const uint8_t *actor)
{
    return work->room==0x102&&word(actor+0x564)==0x203&&half(actor+0x640)==8&&!actor[0x1650];
}

static int r102_east_em27(const gh_boot_work *work,const uint8_t *actor)
{
    return work->room==0x102&&word(actor+0x564)==0x227&&half(actor+0x640)==4&&!actor[0x1650];
}

static int r102_at0b_em02(const gh_boot_work *work,const uint8_t *actor)
{
    return work->room==0x102&&word(actor+0x564)==0x202&&half(actor+0x640)==0x17&&
        !actor[0x1650];
}

static int r102_area11_em02(const gh_boot_work *work,const uint8_t *actor)
{
    return r102_at0b_em02(work,actor)&&word(actor+0x16c4)==2;
}

static int r105_gate_approach(const gh_boot_work *work,const uint8_t *actor)
{
    return r105_battle_enemy(work,actor)&&word(actor+0x16c4)==2;
}

static gh_actor_motion_status rank(gh_enemy202_move *s,uint8_t *p,
    const float player[3],const float self[3])
{
    const gh_game_init_state *manager=s->runtime.entry->b.init;
    unsigned index=64;
    for(unsigned i=0;i<64;i++)if(manager->enemy_top==manager->enemies+i*20){index=i;break;}
    if(index==64)return stop(s,0x2917f8,GH_ACTOR_MOTION_BUSY);
    fenv_t env;
    if(!set_round(&env,FE_TONEAREST))return stop(s,0x2917f8,GH_ACTOR_MOTION_CALLEE);
    float distance=distance_xz(player,self),height=ordered_abs(sub(player[1],self[1]));
    unsigned result=0;
    uint64_t visited=0;
    int valid=isfinite(distance)&&isfinite(height);
    while(valid&&index!=255){
        if(index>=64||(visited&(UINT64_C(1)<<index))){valid=0;break;}
        visited|=UINT64_C(1)<<index;
        const gh_game_title_player *candidate=manager->enemy_actors[index];
        index=manager->enemy_next[index];
        if(!candidate||candidate==&s->runtime.entry->object)continue;
        const gh_title_player_view *view=&candidate->view;
        if(!view->bytes||view->size<=0x617){valid=0;break;}
        unsigned kind=half(view->bytes+0x2fe);
        if(kind<0x200||kind>=0x280||view->bytes[0x617])continue;
        float xyz[3];
        if(!position(view,xyz)){valid=0;break;}
        float d=distance_xz(player,xyz),h=ordered_abs(sub(player[1],xyz[1]));
        if(!isfinite(d)||!isfinite(h)){valid=0;break;}
        if(d<distance ? !(height<2&&h>2) : height>2&&h<2)result++;
    }
    if(fesetenv(&env)||!valid)return stop(s,0x2917f8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(manager->enemies[0x518])result+=3;
    put(p+0x16d8,result);
    return GH_ACTOR_MOTION_OK;
}

static unsigned heat_category(const gh_enemy202_move *s)
{
    const gh_core_save_view save=s->runtime.entry->b.save;
    const uint8_t *table=elf_span(s->elf,s->elf_bytes,0x3bf160,20);
    if(!table||!save.bytes||save.size<0x1e)return 0;
    unsigned raw=half(save.bytes+0x1c);
    int heat=raw<32768?(int)raw:(int)raw-65536;
    unsigned bracket=0;
    while(bracket<5&&(int32_t)word(table+bracket*4)<=heat)bracket++;
    return bracket<3?bracket+1:5;
}

static gh_actor_motion_status state0_schedule(gh_enemy202_move *s,uint8_t *p)
{
    unsigned category=heat_category(s);
    if(!category)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
    float timer=number(word(p+0x1760)),accumulated=number(word(p+0x175c));
    if(!isfinite(timer)||!isfinite(accumulated))
        return stop(s,0x20f51c,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t current_rank=word(p+0x16d8);
    if((category==1||category==2)&&timer>0)put(p+0x16d8,0);
    else if((category==1||category==2)&&current_rank==category){
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x20f51c,GH_ACTOR_MOTION_CALLEE);
        float next=add(accumulated,number(word(p+0x5a8)));
        if(fesetenv(&env)||!isfinite(next))
            return stop(s,0x20f51c,GH_ACTOR_MOTION_UNSUPPORTED);
        if(next>150){put(p+0x175c,0);put(p+0x1760,0x42b40000);}
        else put(p+0x175c,bits(next));
    }else put(p+0x175c,0);

    uint32_t flags=word(p+0x16d4);
    if(word(p+0x16d0)&0x8000u){
        put(p+0x16d0,word(p+0x16d0)&~0x200000u);
        const uint8_t *target=number(word(p+0x16c0))>0?p+0x16b0:s->player->alias_f0;
        memmove(p+0x16a0,target,12);
        s->pending_ai_pc=0x20fa64;
    }else{
        uint32_t frame=word((const uint8_t*)s->runtime.entry->b.work+0x210);
        put(p+0x16d4,flags&~1u);
        s->pending_ai_pc=((word(p+0x17d0)^frame)&7u)==0||(flags&1u)?0x26f328:0x20fa64;
    }
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status target_line_of_sight(gh_enemy202_move *s,uint8_t *p,
    const float actor[3],const float player[3])
{
    gh_scene_ray_request ray={.mask=1,.flags=0x10,.segmented=1};
    memcpy(ray.from,actor,12);memcpy(ray.to,player,12);
    ray.from[3]=ray.to[3]=1;
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x26f3ac,GH_ACTOR_MOTION_CALLEE);
    ray.from[1]=add(ray.from[1],1);ray.to[1]=add(ray.to[1],1);
    if(fesetenv(&env)||!isfinite(ray.from[1])||!isfinite(ray.to[1]))
        return stop(s,0x26f3ac,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->runtime.bindings->actors)return stop(s,0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    int hit;
    uint32_t pc;
    gh_scene_ray_status status=gh_scene_ray_query_00131e10(s->runtime.bindings->actors,&ray,&hit,&pc);
    if(status)return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t flags=word(p+0x16d0);
    put(p+0x16d0,hit?flags&~0x200000u:flags|0x200000u);
    s->visibility_hit=(uint8_t)hit;
    s->visibility_done=1;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status choose_path_target(gh_enemy202_move *s,uint8_t *p,
    const float actor[3],const float player[3])
{
    if(number(word(p+0x16c0))>0){
        memcpy(s->path_target,p+0x16b0,12);
        return GH_ACTOR_MOTION_OK;
    }
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x20f680,GH_ACTOR_MOTION_CALLEE);
    float height=ordered_abs(sub(player[1],actor[1]));
    if(fesetenv(&env)||!isfinite(height))
        return stop(s,0x20f680,GH_ACTOR_MOTION_UNSUPPORTED);
    if(number(word(p+0x618))<9&&height<1.5f){
        memcpy(s->path_target,player,12);
        return GH_ACTOR_MOTION_OK;
    }

    unsigned category=heat_category(s);
    if(!category)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
    unsigned divisor=category==5?7:category>=3?5:3;
    uint32_t serial=word(p+0x17d0);
    /* Original DIV signed. Native initialized serials are nonnegative here. */
    if(serial>INT32_MAX)return stop(s,0x20f730,GH_ACTOR_MOTION_UNSUPPORTED);
    unsigned variation=serial%divisor;
    static const float offsets[7][2]={{0,0},{1,1},{-1,1},{1.5f,1.5f},
        {-1.5f,1.5f},{2,2},{-2,2}};
    float matrix[16];
    memcpy(matrix,s->player->bytes+0x80,64);
    for(unsigned i=0;i<16;i++)if(!isfinite(matrix[i]))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!set_round(&env,FE_TONEAREST))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
    float target[3];
    for(unsigned i=0;i<3;i++)
        target[i]=add(add(add(mul(matrix[i],offsets[variation][0]),mul(matrix[4+i],0)),
            mul(matrix[8+i],offsets[variation][1])),matrix[12+i]);
    if(fesetenv(&env))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
    for(unsigned i=0;i<3;i++)if(!isfinite(target[i]))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);

    float intersection[4]={0};
    gh_scene_ray_request ray={.mask=7,.segmented=1,.hit_position=intersection};
    memcpy(ray.from,player,12);memcpy(ray.to,target,12);
    ray.from[3]=ray.to[3]=1;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x20f8a8,GH_ACTOR_MOTION_CALLEE);
    ray.from[1]=add(ray.from[1],0.5f);ray.to[1]=add(ray.to[1],0.5f);
    if(fesetenv(&env)||!isfinite(ray.from[1])||!isfinite(ray.to[1]))
        return stop(s,0x20f8a8,GH_ACTOR_MOTION_UNSUPPORTED);
    int hit;
    uint32_t pc;
    gh_scene_ray_status status=gh_scene_ray_query_00131e10(s->runtime.bindings->actors,&ray,&hit,&pc);
    if(status)return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    if(hit){
        /* 20F8F0: stop 0.3 units before the hit, then remove the ray's
         * half-unit height lift. The VU vector reference stays binary32. */
        if(!set_round(&env,FE_TONEAREST))return stop(s,0x101e28,GH_ACTOR_MOTION_CALLEE);
        float direction[3],backoff[3];
        for(unsigned i=0;i<3;i++)direction[i]=sub(ray.from[i],intersection[i]);
        const float size=sqrtf(add(add(mul(direction[0],direction[0]),
            mul(direction[1],direction[1])),mul(direction[2],direction[2])));
        if(fesetround(FE_TOWARDZERO)){
            (void)fesetenv(&env);
            return stop(s,0x20f968,GH_ACTOR_MOTION_CALLEE);
        }
        volatile float inverse=size>0?1.0f/size:0;
        for(unsigned i=0;i<3;i++)backoff[i]=mul(direction[i],inverse);
        if(fesetround(FE_TONEAREST)){
            (void)fesetenv(&env);
            return stop(s,0x20f9d0,GH_ACTOR_MOTION_CALLEE);
        }
        for(unsigned i=0;i<3;i++)
            target[i]=add(intersection[i],mul(backoff[i],number(0x3e99999a)));
        if(fesetround(FE_TOWARDZERO)){
            (void)fesetenv(&env);
            return stop(s,0x20fa18,GH_ACTOR_MOTION_CALLEE);
        }
        target[1]=sub(target[1],0.5f);
        if(fesetenv(&env)||!isfinite(size)||
           !isfinite(target[0])||!isfinite(target[1])||!isfinite(target[2]))
            return stop(s,0x101e28,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    memcpy(s->path_target,target,12);
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy204_move_bind_springs(gh_enemy202_move *move,
    const gh_cloth_step_bindings *bindings,gh_player_shared_vector *pivot)
{
    if(!move||!bindings||!pivot)return GH_ACTOR_MOTION_ARGUMENT;
    if(move->spring_pivot&&move->spring_pivot!=pivot)return GH_ACTOR_MOTION_BUSY;
    move->spring_bindings=*bindings;
    move->spring_pivot=pivot;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_move_bind_navigation(gh_enemy202_move *s,
    const gh_scene_nearcheck *navigation)
{
    if(!s||!navigation)return GH_ACTOR_MOTION_ARGUMENT;
    if(s->navigation&&s->navigation!=navigation)return GH_ACTOR_MOTION_BUSY;
    s->navigation=navigation;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status route_clear_002a74e0(gh_enemy202_move *s,uint8_t *p,
    const float actor[3])
{
    const gh_enemy_entry_bindings *b=&s->runtime.entry->b;
    const gh_actor_motion_status status=gh_enemy_route_clear_002a74e0(&s->route,p,
        actor,s->path_target,s->navigation,s->runtime.bindings->actors,b->init,b->work->room);
    if(status)return stop(s,s->route.frontier,status);
    if(gh_enemy_route_waypoint_002a7ca0(p,p+0x16a0))
        put(p+0x16d4,word(p+0x16d4)|0x08000000u);
    s->pending_ai_pc=0x20fa64;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_move_bind_opacity(gh_enemy202_move *s,
    const gh_object_opacity_environment *opacity)
{
    if(!s||!opacity)return GH_ACTOR_MOTION_ARGUMENT;
    if(s->opacity&&s->opacity!=opacity)return GH_ACTOR_MOTION_BUSY;
    s->opacity=opacity;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_move_bind_targets(gh_enemy202_move *s,
    const gh_player_target_bindings *targets)
{
    if(!s||!targets||!targets->pools||!targets->actors||!targets->player||!targets->resolve)
        return GH_ACTOR_MOTION_ARGUMENT;
    const gh_player_target_bindings *old=&s->targets;
    if(old->pools&&(old->pools!=targets->pools||old->actors!=targets->actors||
        old->player!=targets->player||old->resolve!=targets->resolve||old->context!=targets->context))
        return GH_ACTOR_MOTION_BUSY;
    s->targets=*targets;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status camera_update_gate(gh_enemy202_move *s,const uint8_t *p,int *update)
{
    const gh_object_opacity_environment *env=s->opacity;
    if(!env||!env->camera||!env->camera->constructed||
        env->init!=s->runtime.entry->b.init||env->init->active_camera!=env->camera->identity)
        return stop(s,0x26ef60,GH_ACTOR_MOTION_UNSUPPORTED);
    float target[3],eye[3],self[3],previous[3];
    memcpy(target,env->camera->fields+0x200,12);
    memcpy(eye,env->camera->fields+0x210,12);
    memcpy(previous,p+0x490,12);
    if(!position(&s->runtime.entry->object.view,self))
        return stop(s,0x26ef60,GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t fp;
    if(!set_round(&fp,FE_TONEAREST))return stop(s,0x26ef60,GH_ACTOR_MOTION_CALLEE);
    float dx=sub(target[0],eye[0]),dz=sub(target[2],eye[2]);
    float distance=distance_xz(self,eye),prior_distance=distance_xz(self,previous);
    if(fesetenv(&fp)||!isfinite(dx)||!isfinite(dz)||!isfinite(distance)||!isfinite(prior_distance))
        return stop(s,0x26ef60,GH_ACTOR_MOTION_UNSUPPORTED);
    float heading;
    uint32_t pc;
    if(gh_game_angle_001f8180(dx,dz,&heading,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
    *update=1;
    if(p[0x2f4]==1||p[0x2f4]==2||distance<100)return GH_ACTOR_MOTION_OK;
    float angle;
    if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,eye,self,heading,
        number(0x40490fdb),&angle,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    *update=ordered_abs(angle)<number(0x3fc90fdb)||prior_distance>0.0009f;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status adjust_ground_pose_00275668(gh_enemy202_move *s,uint8_t *p)
{
    const gh_actor_part *root_part;
    if(!p[0x2b4])return GH_ACTOR_MOTION_OK;
    if(gh_actor_model_part_at(&s->runtime.entry->initialize.model.model,0,&root_part)||
       !root_part->alias_d0)return stop(s,0x2756f8,GH_ACTOR_MOTION_UNSUPPORTED);
    float normal[3],scale=number(word(p+0x114)),rate=number(word(p+0x5a8));
    float previous=number(word(p+0x1758)),part_y=number(word(root_part->alias_d0+4));
    memcpy(normal,p+0x480,12);
    if(!isfinite(scale)||!isfinite(rate)||!isfinite(previous)||!isfinite(part_y)||
       !isfinite(normal[0])||!isfinite(normal[1])||!isfinite(normal[2]))
        return stop(s,0x27571c,GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x27571c,GH_ACTOR_MOTION_CALLEE);
    float square=add(add(mul(normal[0],normal[0]),mul(normal[1],normal[1])),mul(normal[2],normal[2]));
    float length=(float)sqrt((double)square);
    if(length>0){
        volatile float inverse=1.0f/length;
        for(unsigned i=0;i<3;i++)normal[i]=mul(normal[i],inverse);
    }else memset(normal,0,sizeof(normal));
    float goal=0;
    if(normal[1]!=0&&positive_hp(p)&&!(half(p+0x3ac)&0x42cu)&&p[0x2f4]!=2){
        goal=mul(sub(1,normal[1]),mul(0.5f,scale));
        float cap=mul(0.4f,scale);
        if(goal>cap)goal=cap;
    }
    float history=sub(1,mul(rate,0.15f));
    float current=add(mul(previous,history),mul(goal,sub(1,history)));
    if(current<0)current=0;
    float next_y=sub(part_y,current);
    if(fesetenv(&env)||!isfinite(length)||!isfinite(current)||!isfinite(next_y))
        return stop(s,0x275838,GH_ACTOR_MOTION_UNSUPPORTED);
    memcpy(p+0x480,normal,12);
    put(p+0x1758,bits(current));
    put(root_part->alias_d0+4,bits(next_y));
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status hide_cached_node(gh_enemy202_move *s,
    const gh_player_mesh_reference *node,int hidden,uint32_t pc)
{
    if(!node->bytes)return GH_ACTOR_MOTION_OK;
    gh_actor_model *model=&s->runtime.entry->initialize.model.model;
    const uint8_t *bytes;
    size_t mesh;
    if(node->owner!=model||gh_actor_model_node_at(model,(unsigned)node->mesh_index,&bytes,&mesh)||mesh!=node->mesh_index||
        bytes!=node->bytes||gh_actor_model_node_mask_flags(model,(unsigned)node->mesh_index,
        0x380,~1u,hidden?1u:0u))return stop(s,pc,GH_ACTOR_MOTION_UNSUPPORTED);
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status hide_named_node(gh_enemy202_move *s,uint32_t address)
{
    const uint8_t *name=elf_span(s->elf,s->elf_bytes,address,8);
    if(!name)return stop(s,0x14b730,GH_ACTOR_MOTION_BOUNDS);
    gh_player_mesh_reference node;
    int exists;
    if(gh_actor_model_find_mesh_0014b730(&s->runtime.entry->initialize.model.model,
        name,8,&node,&exists))return stop(s,0x14b730,GH_ACTOR_MOTION_UNSUPPORTED);
    return exists?hide_cached_node(s,&node,0,0x268dc8):GH_ACTOR_MOTION_OK;
}

/* Original 2688FC..268DB8. The public +178C array is nodes[6..8],
 * distinct from +1774/+1780, and +1798 is a separate optional pointer.
 * This host has no writer for 3BF8AC..B4; read its current ELF-backed
 * initialization rather than substituting a guessed tint or actor alpha. */
static gh_actor_motion_status apply_timer_node_tints_00268788(gh_enemy202_move *s,uint8_t *p)
{
    const uint32_t dependency=word(p+0x564);
    if((int32_t)dependency>=0x220&&(int32_t)dependency<0x224)return GH_ACTOR_MOTION_OK;
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_model *model=&runtime->entry->initialize.model.model;
    if(!runtime->nodes||runtime->nodes->stage<2||model->native_identity!=model||
       model->root.bytes!=p||!model->ready)
        return stop(s,0x268938,GH_ACTOR_MOTION_UNSUPPORTED);
    const uint8_t *source=elf_span(s->elf,s->elf_bytes,0x3bf8ac,12);
    if(!source)return stop(s,0x268940,GH_ACTOR_MOTION_BOUNDS);
    float fade=number(word(p+0x16f0));
    uint32_t rgb[3];
    if(!isfinite(fade))return stop(s,0x26894c,GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x268950,GH_ACTOR_MOTION_CALLEE);
    int valid=1;
    for(unsigned k=0;k<3;k++){
        const float base=number(word(source+k*4));
        if(!isfinite(base)){valid=0;break;}
        rgb[k]=bits(add(mul(sub(1.0f,base),fade),base));
        if(!isfinite(number(rgb[k]))){valid=0;break;}
    }
    if(fesetenv(&env)||!valid)return stop(s,0x268950,GH_ACTOR_MOTION_UNSUPPORTED);
    if(word(p+0x16d0)&0x40000u){rgb[0]=rgb[1]=0x3f19999a;rgb[2]=0x3f800000;}
    /* Each completed original mesh write precedes the next pointer read. */
    for(;s->timer_tint_node<3;++s->timer_tint_node){
        const unsigned k=6+s->timer_tint_node;
        const gh_player_mesh_reference *node=&runtime->nodes->nodes[k];
        if(word(p+0x1774+4*k))return stop(s,0x268938,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!node->bytes)continue;
        const uint8_t *bytes=NULL;size_t mesh=0;
        if(node->owner!=model||gh_actor_model_node_at(model,(unsigned)node->mesh_index,&bytes,&mesh)||
           mesh!=node->mesh_index||bytes!=node->bytes)
            return stop(s,0x268938,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_actor_model_node_set_rgb(model,(unsigned)node->mesh_index,rgb))
            return stop(s,0x26895c,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(dependency==0x250||dependency==0x251)return stop(s,0x2689f0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(dependency==0x20b&&word(p+0x1798))return stop(s,0x268afc,GH_ACTOR_MOTION_UNSUPPORTED);
    if(dependency==0x252)return stop(s,0x268b78,GH_ACTOR_MOTION_UNSUPPORTED);
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status turn_head_00269b50(gh_enemy202_move *s,uint8_t *p)
{
    gh_actor_model *model=&s->runtime.entry->initialize.model.model;
    const unsigned indices[]={3,4,26};
    const gh_actor_part *parts[3]={NULL,NULL,NULL};
    for(unsigned i=0;i<3;i++)
        if(p[0x2b4]>indices[i]&&gh_actor_model_part_at(model,indices[i],&parts[i]))
            return stop(s,0x269b50,GH_ACTOR_MOTION_UNSUPPORTED);
    float wanted=0,old=number(word(p+0x16f4)),rate=number(word(p+0x5a8));
    if(!isfinite(old)||!isfinite(rate)||rate<0)return stop(s,0x2da1f8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(word(p+0x16d0)&0x400u){
        float actor[3],player[3];
        uint32_t pc;
        if(!position(&s->runtime.entry->object.view,actor)||!position(s->player,player)||
            gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,player,
                number(word(p+0x104)),number(0x3f860a92),&wanted,&pc))
            return stop(s,0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    fenv_t fp;
    if(!set_round(&fp,FE_TOWARDZERO))return stop(s,0x2da1f8,GH_ACTOR_MOTION_CALLEE);
    float delta=sub(wanted,old),step=mul(0.19634955f,rate);
    const float pi=number(0x40490fdb),tau=number(0x40c90fdb);
    if(delta>pi)delta=sub(delta,tau);
    if(delta<-pi)delta=add(delta,tau);
    if(delta>step)delta=step;
    if(delta<-step)delta=-step;
    float angle=add(old,delta);
    if(fesetenv(&fp)||gh_id_angle_reference_001f7d48(angle,&angle))
        return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
    if(word(p+0x16d4)&0x80000000u)angle=0;
    put(p+0x16f4,bits(angle));
    for(unsigned i=0;i<3;i++)if(parts[i]){
        put(parts[i]->bytes+0x150,i==2?0:bits(angle*0.5f));
        put(parts[i]->bytes+0x154,word(parts[i]->bytes+0x154)|0x800u);
    }
    return GH_ACTOR_MOTION_OK;
}

/* 292F70 updates one of the EnemyM directional threat timers. */
static gh_actor_motion_status attack_direction_00292f70(gh_enemy202_move *s)
{
    float player[3],actor[3],angle;
    uint32_t pc=0;
    if(!position(s->player,player)||!position(&s->runtime.entry->object.view,actor))
        return stop(s,0x292f70,GH_ACTOR_MOTION_BOUNDS);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
    const float distance=distance_xz(player,actor);
    if(fesetenv(&env)||!isfinite(distance))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
    if(distance<number(0x404f5c28)||distance>25)return GH_ACTOR_MOTION_OK;
    if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,player,actor,
        number(word(s->player->bytes+0x104)),number(0x40490fdb),&angle,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    const float absolute=ordered_abs(angle);
    if(absolute>=number(0x3f490fdb)){
        const size_t offset=absolute>number(0x4016cbe4)?0x550:angle>0?0x554:0x558;
        put(s->runtime.entry->b.init->enemies+offset,2);
    }
    return GH_ACTOR_MOTION_OK;
}

static int r103_arena_em0a(const gh_enemy_entry *enemy);
static int r101_arena_em27(const gh_boot_work *,const uint8_t *);

/* Registered R102 EM03: shared contextual/stun service, same original owner. */
static int registered_r102_em03_context_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_move_actor *r=&s->runtime;
 const gh_enemy_entry *e=r->entry;
 const gh_actor_model *m=&e->initialize.model.model;
 return s->enemy&&r->motion&&r102_em03_stamp8(e->b.work,p)&&
    e->object.view.bytes==p&&e->request.object_kind==0x202&&e->request.dependency_kind==0x203&&
    e->request.entry_number==8&&!e->request.appearance&&!e->request.dependency_flags&&
    !word(p+0x16c4)&&!word(p+0x6ec)&&gh_enemy_entry_model_is_default_counter(m)&&
    r->motion->b.model==m&&m->root.bytes==p&&r->motion->b.work==e->b.work&&
    r->motion->b.resource==e->resource.bytes&&e->resource.kind==0x202&&
    e->resource.file_extent_known&&e->resource.file_extent<=e->resource.size&&
    r->motion->b.resource_bytes==e->resource.file_extent;
}

/* Actual AT0B EM02, same registered default motion/resource owner. */
static int registered_r102_area11_stun_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_move_actor *r=&s->runtime;const gh_enemy_entry *e=r->entry;
 const gh_actor_model *m=&e->initialize.model.model;
 return s->enemy&&e==&s->enemy->entry&&r->motion==&s->enemy->motion.motion&&r102_area11_em02(e->b.work,p)&&e->object.view.bytes==p&&
    e->request.object_kind==0x202&&e->request.dependency_kind==0x202&&
    e->request.entry_number==0x17&&!e->request.appearance&&!e->request.flags&&!e->request.dependency_flags&&word(p+0x16c4)==2&&
    !word(p+0x6ec)&&gh_enemy_entry_model_is_default_counter(m)&&r->motion->b.model==m&&
    m->root.bytes==p&&r->motion->b.work==e->b.work&&r->motion->b.resource==e->resource.bytes&&
    e->resource.kind==0x202&&e->resource.file_extent_known&&e->resource.file_extent<=e->resource.size&&
    r->motion->b.resource_bytes==e->resource.file_extent;
}

static int registered_md2_stun_context_owner(const gh_enemy202_move *s)
{
 const gh_enemy_move_actor *r=&s->runtime;
 return r->entry&&r->motion&&r->motion->b.model==&r->entry->initialize.model.model&&
    gh_enemy_entry_model_has_registered_resource(r->motion->b.model)&&
    gh_actor_motion_registered_em0a_resource(&r->motion->b);
}

static int r103_arena_boss(const gh_enemy_entry *enemy);

static int registered_arena_boss_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    return s->enemy&&entry==&s->enemy->entry&&r103_arena_boss(entry)&&
        motion==&s->enemy->motion.motion&&motion->b.model==&entry->initialize.model.model&&
        motion->b.work==entry->b.work&&entry->object.view.bytes==p&&
        motion->b.model->root.bytes==p&&gh_enemy_entry_model_has_registered_resource(motion->b.model)&&
        half(p+0x2fe)==0x204&&word(p+0x564)==entry->request.dependency_kind&&
        half(p+0x640)==entry->request.entry_number&&p[0x1650]==entry->request.appearance;
}

/* 2DCD50 checks the same manager, geometry and visibility gates for all
 * admitted recipients. The actor selects the prompt only after ChkLine. */
static int registered_em27_stun_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_balcony_unarmed(const gh_enemy202_move *,const uint8_t *);
static int registered_card_stun_owner(const gh_enemy202_move *,const uint8_t *);
static int getup_stun_interval(const gh_enemy202_move *,const uint8_t *);
static int registered_card_stun_motion(const gh_enemy202_move *,const uint8_t *);

static int registered_transform_stun_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_move_actor *r=&s->runtime;
 return !s->enemy&&r->entry&&r->entry->object.view.bytes==p&&r->motion&&
    r->motion->b.model==&r->entry->initialize.model.model&&word(p+0x564)==0x220&&
    half(p+0x2fe)==0x220&&half(p+0x640)==0xff&&gh_enemy_entry_has_registered_transform_resource(r->entry);
}

static gh_actor_motion_status stun_offer_002dcd50(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_move_actor *r=&s->runtime;
    const gh_enemy_entry *entry=r->entry;
    const gh_boot_work *work=entry->b.work;
    const int em0a=r103_arena_em0a(entry)||registered_md2_stun_context_owner(s);
    const int boss=registered_arena_boss_owner(s,p);
    const int gate=work->room==0x102&&word(p+0x564)==0x200&&half(p+0x640)==0x10&&!p[0x1650];
    const int side=work->room==0x101&&word(p+0x564)==0x200&&half(p+0x640)==0x16&&p[0x1650]==6;
    /* 44D4B8 -> 2DD17C tests 621 for both 227 placements. */
    const int em27=r101_arena_em27(work,p)||registered_em27_stun_owner(s,p);
    /* 44D49C -> 2DD168 always offers 2DD270, irrespective of side. */
    const int transformed=registered_transform_stun_owner(s,p);
    if(!em0a&&((word(p+0x16d0)&0x40000u)||(!gate&&!side&&!em27&&!boss&&!transformed&&
        !registered_r102_em03_context_owner(s,p)&&!registered_r102_area11_stun_owner(s,p))))
        return stop(s,0x2dcd50,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->player||!s->player->bytes||s->player->size<0x15f8)
        return stop(s,em0a?0x2db6b0:0x2dcd50,GH_ACTOR_MOTION_UNSUPPORTED);
    const uint8_t *player=s->player->bytes,*manager=entry->b.init->enemies;
    if(manager[0x53c]||(int16_t)half(player+0x54a)<=0||
       (word(player+0x15f4)&0x400000u)||(int32_t)word(manager+0x514)>0)
        return GH_ACTOR_MOTION_OK;

    gh_scene_ray_request ray={.mask=7,.segmented=1};
    uint32_t pc=0;
    if(entry->object.view.size<0x168c||!position(s->player,ray.from)||!position(&entry->object.view,ray.to))
        return stop(s,0x275978,GH_ACTOR_MOTION_UNSUPPORTED);
    /* vtable +6C calls 275978. Its ordinary arm caches XYZ before range testing. */
    memcpy(p+0x1680,ray.to,3*sizeof(float));
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2dce58,GH_ACTOR_MOTION_CALLEE);
    const float range=distance_xz(ray.from,ray.to);
    const float height=ordered_abs(sub(ray.from[1],ray.to[1]));
    if(fesetenv(&env)||!isfinite(range)||!isfinite(height))
        return stop(s,0x2dce58,GH_ACTOR_MOTION_UNSUPPORTED);
    if(range>(p[0x620]?9.0f:4.0f)||height>0.5f)return GH_ACTOR_MOTION_OK;
    float angle;
    if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,ray.from,ray.to,
       number(word(player+0x104)),number(0x40490fdb),&angle,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(ordered_abs(angle)>number(0x3f490fdb))return GH_ACTOR_MOTION_OK;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2dcfe0,GH_ACTOR_MOTION_CALLEE);
    ray.from[1]=add(ray.from[1],0.5f);
    ray.to[1]=add(ray.to[1],0.5f);
    ray.from[3]=ray.to[3]=1;
    if(fesetenv(&env))return stop(s,0x2dcfe0,GH_ACTOR_MOTION_CALLEE);
    int hit;
    if(gh_scene_ray_query_00131e10(r->bindings->actors,&ray,&hit,&pc))
        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    if(hit)return GH_ACTOR_MOTION_OK;
    if(!s->grab_buttons)return stop(s,0x1f7858,GH_ACTOR_MOTION_UNSUPPORTED);
    const int alternate=boss||transformed||(em27&&p[0x621]==1);
    const gh_action_set_request offer={.priority=10,.life=em0a?0x10:alternate?0x12:0x0d,
        .callback_id=em0a?0x2dd480:alternate?0x2dd270:0x2dd300,.argument=p};
    int emitted;
    unsigned index;
    p[0x620]=1;
    if(gh_action_button_set_001f7858(s->grab_buttons,&offer,&emitted,&index,&pc))
        return stop(s,pc?pc:0x1f7858,GH_ACTOR_MOTION_UNSUPPORTED);
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status advance_terrain_tail(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_title_player_view *actor=&runtime->entry->object.view;
    if(s->substate67_stage==24){
        gh_actor_motion_status status=turn_head_00269b50(s,p);
        if(status)return status;
        /* 26A018/274D18 and 273748 do not mutate these dependencies. */
        if(!position(actor,s->terrain_start))return stop(s,0x209c30,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x474,0);put(p+0x480,0);put(p+0x484,0x3f800000);put(p+0x488,0);
        s->substate67_stage=25;
    }
    uint32_t pc=0;
    int hit;
    if(s->substate67_stage==25){
        if(gh_collision_solid_step_resume_001348e8(runtime->bindings->solids,actor,
            GH_STATIC_BINARY32_REFERENCE,&s->post_solid,&hit,&pc))
            return stop(s,pc?pc:0x1348e8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=26;
    }
    gh_player_terrain_bindings binding={runtime->bindings->actors,actor,gh_terrain_sphere_query_001321d8,&s->sphere_call};
    if(s->substate67_stage==26){
        if(!(word(p+0x16d0)&0x20000u)){
            s->sphere_call.work=runtime->entry->b.work;
            if(gh_player_terrain_wall_00132da0(&s->wall_call,&binding,number(word(p+0x16cc)),
                (half(p+0x3ac)&4u)?0x124u:0u,s->terrain_point,NULL,0,NULL,&hit,&pc))
                return stop(s,pc?pc:0x132da0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit){
                put(actor->alias_f0,bits(s->terrain_point[0]));
                put(actor->alias_f0+8,bits(s->terrain_point[2]));
            }
        }
        s->substate67_stage=27;
    }
    if(s->substate67_stage==27){
        if(word(p+0x16d0)&0x10000u)s->substate67_stage=29;
        else{
            if(gh_player_terrain_floor_001329c0(&s->floor_call,&binding,10,s->terrain_point,
                s->terrain_normal,&s->floor_report,&hit,&pc))
                return stop(s,pc?pc:0x1329c0,GH_ACTOR_MOTION_UNSUPPORTED);
            s->floor_hit=(uint8_t)hit;
            s->substate67_stage=28;
        }
    }
    if(s->substate67_stage==28){
        uint32_t attribute=0;
        if(s->floor_hit){
            if(!s->floor_report.attributes||s->floor_report.attribute_bytes<2)
                return stop(s,0x209cf0,GH_ACTOR_MOTION_UNSUPPORTED);
            attribute=half(s->floor_report.attributes);
        }
        float current=number(word(actor->alias_f0+4));
        float velocity=number(word(p+0x1710)),acceleration=number(word(p+0x170c));
        float rate=number(word(p+0x5a8));
        if(!isfinite(current)||!isfinite(velocity)||!isfinite(acceleration)||!isfinite(rate))
            return stop(s,0x209d00,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t fp;
        if(!set_round(&fp,FE_TOWARDZERO))return stop(s,0x209d00,GH_ACTOR_MOTION_CALLEE);
        float limit=s->floor_hit?s->terrain_point[1]:sub(current,10);
        float next_velocity=sub(velocity,mul(acceleration,rate));
        if(next_velocity<-1)next_velocity=-1;
        float next_height=add(current,mul(next_velocity,rate));
        if(fesetenv(&fp)||!isfinite(next_height)||!isfinite(limit))
            return stop(s,0x209d00,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t flags=word(p+0x16d0)&~0x4000000u;
        if(next_height<limit){
            next_height=limit;next_velocity=0;flags|=0x4000000u;
        }
        if(s->floor_hit)memcpy(p+0x480,s->terrain_normal,12);
        put(p+0x474,attribute);
        put(p+0x1710,bits(next_velocity));put(actor->alias_f0+4,bits(next_height));put(p+0x16d0,flags);
        s->substate67_stage=29;
    }
    if(s->substate67_stage==29){
        float now[3],delta[3];
        if(!position(actor,now))return stop(s,0x209db4,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t fp;
        if(!set_round(&fp,FE_TONEAREST))return stop(s,0x209db4,GH_ACTOR_MOTION_CALLEE);
        for(unsigned i=0;i<3;i++)delta[i]=sub(now[i],s->terrain_start[i]);
        if(fesetenv(&fp))return stop(s,0x209db4,GH_ACTOR_MOTION_CALLEE);
        memcpy(p+0x550,delta,12);
        s->substate67_stage=30;
    }
    if(s->substate67_stage==30){
        float y=number(word(actor->alias_f0+4)),old_y=number(word(p+0x494));
        if(!p[0x17c2]&&y<old_y&&((half(p+0x3ac)&4u)||number(word(p+0x1710))<0)){
            gh_scene_ray_report report={0};
            float point[3];
            gh_scene_ray_request ray={.mask=7,.segmented=1,.native_reports=&report,.report_limit=1,.hit_position=point};
            memcpy(ray.from,p+0x490,16);memcpy(ray.to,actor->alias_f0,16);
            if(gh_scene_ray_query_00131e10(runtime->bindings->actors,&ray,&hit,&pc))
                return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit){
                if(!report.attributes||report.attribute_bytes<8)
                    return stop(s,0x2752a0,GH_ACTOR_MOTION_UNSUPPORTED);
                s->water_effect=!!(word(report.attributes+4)&0x400u);
            }
        }
        s->substate67_stage=31;
    }
    if(s->water_effect)return stop(s,0x306838,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->substate67_stage==31){
        memcpy(p+0x490,actor->alias_f0,12);
        if(p[0x2f4]!=2){
            float own=number(word(actor->alias_f0+4)),other=number(word(s->player->alias_f0+4));
            fenv_t fp;
            if(!set_round(&fp,FE_TOWARDZERO))return stop(s,0x209e10,GH_ACTOR_MOTION_CALLEE);
            float limit=sub(other,50);
            if(fesetenv(&fp))return stop(s,0x209e10,GH_ACTOR_MOTION_CALLEE);
            if(own<limit){
                p[0x2f4]=2;p[0x2f5]=2;p[0x2f6]=0;p[0x2f7]=1;put_half(p+0x54a,0);
            }
        }
        s->substate67_stage=32;
    }
    uint32_t flags=word(p+0x16d0);
    if(half(p+0x3ac)&0x800u){
        gh_actor_motion_status status=attack_direction_00292f70(s);
        if(status)return status;
    }
    if(flags&2u)runtime->entry->b.init->enemies[0x53a]=2;
    if((flags&0x40000u)||(number(word(p+0x17cc))>0&&positive_hp(p)&&!(half(p+0x3ac)&0xcu))){
        const gh_actor_motion_status status=stun_offer_002dcd50(s,p);
        if(status)return status;
    }else p[0x620]=0;
    if(word(p+0x16c4)==0x10&&number(word(p+0x16c0))>0)
        return stop(s,0x209f50,GH_ACTOR_MOTION_UNSUPPORTED);
    if((word(p+0x16d4)&0x20000000u)&&positive_hp(p))
        return stop(s,0x209fa0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(flags&0x1000000u)return stop(s,0x209fe4,GH_ACTOR_MOTION_UNSUPPORTED);
    s->stage=RETURNED;
    s->original_returned=1;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status boss_spring_frame_002714e8(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,enemy->b.entry.work->room);
    const gh_event_spring_profile *profile=&enemy->tail.spring_profile;
    gh_actor_model *model=&enemy->entry.initialize.model.model;
    if(!enemy->tail.spring_records.pointer||!enemy->tail.springs_ready||
        !profile->loaded||profile->original_scratch!=(r104?0x61a9a0:0x61aa00)||!s->spring_pivot)
        return stop(s,0x2714e8,GH_ACTOR_MOTION_UNSUPPORTED);
    /* Original 2DF950 writes these four 61AA00 sphere records. */
    static const gh_cloth_sphere spheres[]={
        {0,18,18,1.0f,0.11f,0,{0,0,0,1},{0,0,0,1}},
        {0,18,19,0.33f,0.11f,0,{0,0,0,1},{0,0,0,1}},
        {0,18,19,0.66f,0.11f,0,{0,0,0,1},{0,0,0,1}},
        {0,19,19,1.0f,0.11f,0,{0,0,0,1},{0,0,0,1}},
    };
    const size_t sphere_count=r104?2:sizeof(spheres)/sizeof(spheres[0]);
    if(word(p+0x17e0)!=profile->count||word(p+0x1818)!=sphere_count)
        return stop(s,0x2df860,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_cloth_operands operands={
        .model=model,.parent=model,.config=p+0x17e0,.records=enemy->tail.spring_records.pointer,
        .indices=profile->indices,.coefficients={profile->coefficients[0],profile->coefficients[1],profile->coefficients[2]},
        .spheres=r104?gh_cloth_250_spheres:spheres,.sphere_count=sphere_count,.count=profile->count,
        .tables=(1u<<0)|(1u<<5)|(1u<<6)|(1u<<7)|(1u<<8)|(1u<<9),
    };
    uint32_t frontier;
    const gh_cloth_status status=gh_cloth_frame_00104010(&s->spring_frame,&operands,
        &s->spring_bindings,s->spring_pivot,&frontier);
    return status?stop(s,frontier?frontier:0x2df860,GH_ACTOR_MOTION_UNSUPPORTED):GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_timer_effect_00268788(gh_enemy202_move *s)
{
    enum { ENTER, CREATE_07, CREATE_0F, RELEASE, DIM, BRIGHTEN, TINT, DONE };
    if(!s||!s->runtime.entry)return GH_ACTOR_MOTION_ARGUMENT;
    gh_enemy_entry *entry=s->runtime.entry;
    gh_title_player_view *actor=&entry->object.view;
    uint8_t *p=actor->bytes;
    if(!p||actor->size<0x179c||!entry->b.init||!entry->b.work||
       entry->initialize.model.model.root.bytes!=p)
        return GH_ACTOR_MOTION_ARGUMENT;
    if(s->timer_effect_stage==ENTER){
        const uint32_t flags=word(p+0x16d0);
        if((int32_t)word(p+0x16ec)>0){
            s->timer_effect_stage=DIM;
            if(!(flags&0x800u)){
                s->timer_effect_scale=word(p+0x114);
                put(p+0x16d0,flags|0x800u);
                s->timer_effect_stage=CREATE_07;
            }
        }else{
            s->timer_effect_stage=BRIGHTEN;
            if(flags&0x800u){
                put(p+0x16d0,flags&~0x800u);
                s->timer_effect_stage=RELEASE;
            }
        }
    }
    while(s->timer_effect_stage==CREATE_07||s->timer_effect_stage==CREATE_0F){
        gh_effect_create_bindings bindings=s->impact_bindings;
        bindings.model=&entry->initialize.model.model;
        if(!bindings.storage.effects||bindings.work!=entry->b.work||bindings.random!=&entry->b.init->random)
            return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_effect_create_call *call=&s->timer_effect_create;
        const int first=s->timer_effect_stage==CREATE_07;
        if(!call->active||call->complete){
            /* 306684 may OR bit 2 into the same configuration passed twice. */
            const uint32_t config_flags=first?0:call->config_flags;
            const gh_effect_create_request request={.bank=0x58,.index=first?7u:0x0fu,
                .actor=actor,.mode=first?5:-1,.selector=-1};
            if(gh_effect_create_begin(call,&request))return stop(s,0x306528,GH_ACTOR_MOTION_ARGUMENT);
            call->configuration_nested_flags=config_flags;
            call->configuration_nested_scale=s->timer_effect_scale;
            call->configuration_scale_explicit=1;
        }
        const gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
        if(status||!call->complete)return stop(s,call->frontier?call->frontier:0x306528,
            status==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
        /* Neither original call branches on the returned integer. */
        s->timer_effect_stage=first?CREATE_0F:DIM;
    }
    if(s->timer_effect_stage==RELEASE){
        uint32_t pc=0;
        unsigned slot=0;
        const gh_effect_status status=gh_game_effect_release_00306200(&s->impact_bindings.storage,
            actor,5,2,&pc,&slot);
        if(status)return stop(s,pc?pc:0x306200,GH_ACTOR_MOTION_UNSUPPORTED);
        s->timer_effect_stage=BRIGHTEN;
    }
    if(s->timer_effect_stage==DIM||s->timer_effect_stage==BRIGHTEN){
        const int dim=s->timer_effect_stage==DIM;
        const float old=number(word(p+0x16f0));
        if(!isfinite(old))return stop(s,dim?0x268878:0x2688d0,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x268788,GH_ACTOR_MOTION_CALLEE);
        float next=dim?sub(old,0.1f):add(old,0.1f);
        if(dim&&next<=0)next=0;
        if(!dim&&next>1)next=1;
        if(fesetenv(&env)||!isfinite(next))return stop(s,0x268788,GH_ACTOR_MOTION_CALLEE);
        put(p+0x16f0,bits(next));
        s->timer_effect_stage=TINT;
    }
    if(s->timer_effect_stage==TINT){
        const gh_actor_motion_status status=apply_timer_node_tints_00268788(s,p);
        if(status)return status;
        s->timer_effect_stage=DONE;
    }
    s->frontier=0;
    return GH_ACTOR_MOTION_OK;
}

static int registered_boss_stun_owner(const gh_enemy202_move *,const uint8_t *);

static gh_actor_motion_status advance_post_pose(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_move_actor *actor=&s->runtime;
    if(s->substate67_stage==17){
        /* 3130E0 zeroes the actor. The verified dependency paths, including
         * 227's table entry at 44621C, return from 271410 without using 1860. */
        uint32_t dependency=word(p+0x564);
        /* Original table 4461E8 selects 2714A0 without allocating +1860. */
        const int r200_021a=dependency==0x21a&&gh_enemy201_is_r200_entry(
            &actor->entry->request,actor->entry->b.work->room);
        /* 44621C/446220/446224 all select 2714A0: no spring allocation.
         * Keep the same canonical owner and original-zero +1860 checks. */
        const int r200_elite=dependency>=0x227&&dependency<=0x229&&
            gh_enemy_entry_model_is_r200(&actor->entry->initialize.model.model);
        /* 446200 and 446204 both jump to 2714A0. A registered 221
         * therefore runs 2714E8 with the factory-zero spring pointer. */
        const int street_child=!s->enemy&&dependency==0x221&&
            actor->entry->request.dependency_kind==dependency&&
            gh_enemy_entry_has_registered_transform_resource(actor->entry);
        if(s->enemy&&(((dependency==0x214||dependency==0x215)&&
            gh_enemy204_is_r103_entry(&actor->entry->request,actor->entry->b.work->room))||
            gh_enemy203_is_r104_entry(&actor->entry->request,actor->entry->b.work->room))){
            const gh_actor_motion_status status=boss_spring_frame_002714e8(s,p);
            if(status)return status;
        }else if(actor->entry->object.view.initial_memory!=GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO||
            (dependency>=0x214&&dependency!=0x220&&dependency!=0x227&&!r200_021a&&!r200_elite&&!street_child)||
            word(p+0x1860))return stop(s,0x2714e8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=18;
    }
    if(s->substate67_stage==18){
        float timer=number(word(p+0x17cc));
        if(!isfinite(timer))return stop(s,0x268508,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t flags=word(p+0x16d0);
        gh_effect_create_call *pending=&s->stun_effect_create;
        if((timer>0)!=!!(flags&0x80u)||(pending->active&&!pending->complete)){
            const gh_boot_work *work=actor->entry->b.work;
            const int arena=r103_arena_em0a(actor->entry);
            const int side=work->room==0x101&&word(p+0x564)==0x200&&half(p+0x640)==0x16&&p[0x1650]==6;
            const int registered_r102_em03=r102_em03_stamp8(work,p)&&actor->motion&&
                actor->motion->b.model==&actor->entry->initialize.model.model&&
                actor->motion->b.work==work&&actor->motion->b.resource==actor->entry->resource.bytes&&
                actor->entry->object.view.bytes==p&&actor->entry->request.object_kind==0x202&&
                !actor->entry->request.dependency_flags&&!word(p+0x16c4)&&
                gh_enemy_entry_model_is_default_counter(&actor->entry->initialize.model.model);
            const int md2=actor->motion&&actor->motion->b.model==&actor->entry->initialize.model.model&&
                gh_actor_motion_registered_em0a_resource(&actor->motion->b);
            const int boss=(word(p+0x564)==0x214||word(p+0x564)==0x215)&&registered_boss_stun_owner(s,p);
            /* 268508 releases the actor's marker even after 25ED00
             * has replaced its hit reaction and HP has reached zero. */
            const int card=registered_em27_stun_owner(s,p)||
                (timer<=0&&(flags&0x80u)&&(registered_balcony_unarmed(s,p)||
                 ((work->room==0x101||
                   (work->room==0x105&&!half(p+0x54a)&&word(p+0x564)==0x227&&(word(p+0x2f4)&0xff)==2))&&
                  gh_enemy_entry_model_is_placed_em27(&actor->entry->initialize.model.model)&&
                  gh_enemy_entry_has_exchange_item(actor->entry))));
            const int transformed=registered_transform_stun_owner(s,p);
            if(!transformed&&!md2&&!arena&&!boss&&!card&&!side&&!registered_r102_em03&&!registered_r102_area11_stun_owner(s,p)&&!r101_arena_em27(work,p)&&(work->room!=0x102||word(p+0x564)!=0x200||half(p+0x640)!=0x10||p[0x1650]))
                return stop(s,timer>0?0x306900:0x306200,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_effect_create_bindings bindings=s->impact_bindings;
            bindings.model=&actor->entry->initialize.model.model;
            if(!bindings.storage.effects||bindings.work!=work||
               bindings.random!=&actor->entry->b.init->random)
                return stop(s,0x268508,GH_ACTOR_MOTION_ARGUMENT);
            const gh_title_player_view *view=&actor->entry->object.view;
            if(timer>0){
                if(!pending->active||pending->complete){
                    if((transformed?gh_effect_create_registered_transform_stun_part4_00306900(pending,view,bindings.model):
                       card?gh_effect_create_registered_card_stun_part4_00306900(pending,view,bindings.model):
                       md2?gh_effect_create_registered_em0a_stun_part4_00306900(pending,view,bindings.model):
                       boss?gh_effect_create_registered_boss_stun_part4_00306900(pending,view,bindings.model):
                       arena?gh_effect_create_em0a_stun_part4_00306900(pending,view):
                       gh_effect_create_em00_stun_part4_00306900(pending,view)))
                        return stop(s,0x306900,GH_ACTOR_MOTION_ARGUMENT);
                    put(p+0x16d0,flags|0x80u);
                }
                const gh_effect_status status=gh_game_effect_create_00306528(pending,&bindings);
                if(status||!pending->complete)
                    return stop(s,pending->frontier?pending->frontier:0x306900,GH_ACTOR_MOTION_UNSUPPORTED);
            }else{
                uint32_t pc=0;
                unsigned slot=0;
                if(gh_game_effect_release_00306200(&bindings.storage,view,3,2,&pc,&slot))
                    return stop(s,pc?pc:0x306200,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x16d0,flags&~0x80u);
            }
        }
        s->substate67_stage=19;
    }
    if(s->substate67_stage==19){
        uint32_t flags=word(p+0x16d0);
        int ambient=actor->entry->b.init->enemies[0x518]!=0;
        gh_effect_create_call *pending=&s->ambient_light_effect;
        if(ambient!=!!(flags&0x100u)||(pending->active&&!pending->complete)){
            const unsigned dependency=word(p+0x564);
            const gh_boot_work *work=actor->entry->b.work;
            /* 445080 and 445084 both return at 268770 without an EST. */
            const int flag_only=dependency==0x220||(dependency==0x221&&!s->enemy&&
                actor->entry->request.dependency_kind==dependency&&
                gh_enemy_entry_has_registered_transform_resource(actor->entry));
            if(!ambient){
                gh_effect_create_bindings bindings=s->impact_bindings;
                bindings.model=&actor->entry->initialize.model.model;
                if(!(flag_only?gh_enemy_entry_model_is_registered(bindings.model):
                     gh_effect_enemy_ambient_member(bindings.model,&actor->entry->object.view)))
                    return stop(s,0x306200,GH_ACTOR_MOTION_UNSUPPORTED);
                uint32_t pc=0;unsigned slot=0;
                /* 268768: actor, kind4, mode2 (ESP before emitters). Keep
                 * the retained flag until this retryable provider succeeds. */
                if(gh_game_effect_release_00306200(&bindings.storage,&actor->entry->object.view,4,2,&pc,&slot))
                    return stop(s,pc?pc:0x306200,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x16d0,flags&~0x100u);
            }else if(flag_only){
                if(!gh_enemy_entry_model_is_registered(&actor->entry->initialize.model.model))
                    return stop(s,0x2685d0,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x16d0,flags|0x100u);
            }else{
                gh_effect_create_bindings bindings=s->impact_bindings;
                bindings.model=&actor->entry->initialize.model.model;
                const unsigned index=gh_effect_enemy_ambient_member(bindings.model,&actor->entry->object.view);
                if(!index)return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!bindings.storage.effects||bindings.work!=work||
                   bindings.random!=&actor->entry->b.init->random)
                    return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!pending->active||pending->complete){
                    uint32_t scale=word(p+0x114);
                    if(!isfinite(number(scale))||number(scale)<=0.0f)
                        return stop(s,0x2685d0,GH_ACTOR_MOTION_UNSUPPORTED);
                    put(p+0x16d0,flags|0x100u);
                    const gh_effect_create_request request={.bank=0x58,.index=index,
                        .actor=&actor->entry->object.view,.mode=4,.selector=-1};
                    if(gh_effect_create_begin(pending,&request))
                        return stop(s,0x306528,GH_ACTOR_MOTION_ARGUMENT);
                    pending->configuration_nested_scale=scale;
                }
                gh_effect_status status=gh_game_effect_create_00306528(pending,&bindings);
                if(status||!pending->complete)
                    return stop(s,pending->frontier?pending->frontier:0x306528,
                       status==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
            }
        }
        s->substate67_stage=20;
    }
    if(s->substate67_stage==20){
        /* 209B88 is present only on the 209B10 path. 209AD8 proceeds
         * directly to 268DC8 on the alternate, camera-prechecked path. */
        if(!s->pose_camera_prechecked){
            const gh_actor_motion_status status=gh_enemy_timer_effect_00268788(s);
            if(status)return status;
        }
        if(actor->nodes->stage<2)return stop(s,0x268dc8,GH_ACTOR_MOTION_UNSUPPORTED);
        for(;s->post_node_index<6;s->post_node_index++){
            gh_actor_motion_status status=hide_cached_node(s,&actor->nodes->nodes[s->post_node_index],1,0x268dc8);
            if(status)return status;
        }
        s->substate67_stage=21;
    }
    while(s->substate67_stage==21||s->substate67_stage==22){
        unsigned bank=s->substate67_stage-21;
        uint32_t flags=word(p+0x16d4);
        int suppress=bank?(flags&0x200u)!=0:(flags&0x10180u)!=0;
        if(!suppress){
            unsigned lower=(!!p[0x17c3]^bank)?0x80u:0x40u;
            uint16_t mode=half(p+0x3ac);
            unsigned index=(mode&lower?1u:0u)|(mode&(lower<<8)?2u:0u);
            gh_actor_motion_status status=index==3?hide_named_node(s,bank?0x4452d0:0x4452c8):
                hide_cached_node(s,&actor->nodes->nodes[bank*3+index],0,0x268dc8);
            if(status)return status;
        }
        ++s->substate67_stage;
    }
    if(s->substate67_stage==23){
        if(actor->nodes->nodes[9].bytes){
            int hidden=!(word(p+0x16d0)&0x400000u);
            for(;s->post_node_index<8;s->post_node_index++){
                gh_actor_motion_status status=hide_cached_node(s,&actor->nodes->nodes[s->post_node_index+3],
                    hidden,0x269ac0);
                if(status)return status;
            }
        }
        s->substate67_stage=24;
    }
    return advance_terrain_tail(s,p);
}

static int r102_route_runner(const gh_boot_work *,const uint8_t *);
static int r102_mount_passenger(const gh_enemy_actor *);
static int r101_arena_airborne(const gh_enemy_actor *);
static int r101_arena_em0f(const gh_enemy_actor *);
static int r101_grenade_knockdown(const gh_enemy_actor *,const uint8_t *);

static int r102_area11_obstacle(const gh_boot_work *work,const uint8_t *p)
{
    return work->room==0x102&&word(p+0x564)==0x200&&half(p+0x640)==7&&!p[0x1650];
}

static int r103_arena_em00(const gh_enemy_entry *enemy)
{
 return enemy->request.dependency_kind==0x200&&!enemy->request.dependency_flags&&
    gh_enemy204_is_r103_entry(&enemy->request,enemy->b.work->room);
}

static int r103_arena_em03(const gh_enemy_entry *enemy)
{
 return enemy->request.dependency_kind==0x203&&
    gh_enemy204_is_r103_entry(&enemy->request,enemy->b.work->room);
}

static int r103_arena_em0a(const gh_enemy_entry *enemy)
{
 return enemy->request.dependency_kind==0x20a&&
    gh_enemy204_is_r103_entry(&enemy->request,enemy->b.work->room);
}

/* These object202/dep20A actors keep EM02 MD2 through selector19.
 * The phase handler and its original queue/Give consumers share this owner. */
static int em0a_slide_motion_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_entry *entry=s->runtime.entry;
 const gh_actor_motion *motion=s->runtime.motion;
 if(!s->enemy||entry!=&s->enemy->entry||motion!=&s->enemy->motion.motion||
    s->pending_ai_pc!=0x2236e8||!entry->published||!entry->b.work||
    entry->request.object_kind!=0x202||entry->request.dependency_kind!=0x20a||
    entry->object.view.bytes!=p||
    entry->object.view.size<0x1944||entry->object.view.original_vtable214!=0x4479c8||
    word(p+0x214)!=0x4479c8||half(p+0x2fe)!=0x202||word(p+0x564)!=0x20a||
    half(p+0x640)!=entry->request.entry_number||p[0x1650]!=entry->request.appearance||!positive_hp(p))return 0;
 const gh_object_view *resource=&entry->resource;
 const gh_actor_model *model=&entry->initialize.model.model;
 const int west=entry->b.work->room==0x100&&!entry->request.entry_number&&p[0x1650]==3&&word(p+0x16c4)==9;
 const int north=gh_enemy_entry_model_is_r101_slide_owner(model)&&
    !word(p+0x6ec)&&!s->enemy->timers.held&&
    !s->enemy->timers.room_weapon_handle&&!s->enemy->timers.room_weapon_stage;
 if(!west&&!north&&!(r102_gate_em0a(entry->b.work,p)&&!entry->request.dependency_flags&&
     gh_enemy_entry_model_is_registered(model)))return 0;
 gh_bundle_entry md;
 return resource->kind==0x202&&resource->bytes&&resource->file_extent_known&&
    resource->file_extent<=resource->size&&resource->file_extent>=0x9b0&&
    motion->b.resource==resource->bytes&&motion->b.resource_bytes==resource->file_extent&&
    motion->b.model==model&&motion->b.work==entry->b.work&&model->work==entry->b.work&&
    model->native_identity==model&&model->root.bytes==p&&
    !gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",2,&md)&&
    model->script.bytes==md.bytes&&model->script.size==md.size;
}

static int em0a_slide_sequence(const gh_enemy202_move *s,const uint8_t *p,
 const uint8_t **effect_record)
{
 *effect_record=NULL;
 if(!em0a_slide_motion_owner(s,p))return 0;
 const gh_object_view *resource=&s->runtime.entry->resource;
 const gh_actor_motion *motion=s->runtime.motion;
 if(!motion->bound||!motion->complete||!motion->sequence_valid||motion->motion.bytes!=resource->bytes||
    motion->motion.size!=resource->file_extent)return 0;
 static const uint16_t rows[]={0x98c,0x98c,0x998,0x9a0,0x9a8};
 static const uint8_t deltas[]={4,8,4,4,4},indices[]={0x15,0x1f,0x16,0x17,0x18};
 for(unsigned i=0;i<5;++i){
  const size_t seq=word(resource->bytes+rows[i]+deltas[i]);
  if(motion->motion.offset!=word(resource->bytes+rows[i])||motion->sequence_offset!=seq)continue;
  if(seq>resource->file_extent||resource->file_extent-seq<0x20)return 0;
  const uint8_t *source=resource->bytes+seq;const size_t offset=half(source+0x14);
  if(memcmp(source,"SEQ\0",4)||source[0x1c]!=1||half(source+0x16)!=1||
     offset>resource->file_extent-seq||resource->file_extent-seq-offset<12)return 0;
  const uint8_t *record=source+offset;
  if(word(record)||half(record+4)!=1||record[7]!=0x58||record[8]!=indices[i]||
     record[9]!=0xff||record[10]!=5)return 0;
  *effect_record=record;return 1;
 }
 return 0;
}

/* The queued 58:1D packet is authored by EM02's shared EM0A attack row.
 * Bind it to its actual registered model and immutable SEQ producer, rather
 * than the room or the actor's current personal skill. */
static const uint8_t *registered_em0a_melee_record(const gh_enemy202_move *s,const uint8_t *p)
{
 if(s->pending_ai_pc!=0x21a538||word(p+0x2f4)!=0x00011500u||!s->runtime.motion||
    word(p+0x564)!=0x20a)return NULL;
 const gh_actor_motion *motion=s->runtime.motion;
 const gh_object_view *resource=&s->runtime.entry->resource;
 if(motion->b.model!=&s->runtime.entry->initialize.model.model||
    motion->b.model->motion_owner!=motion||motion->b.work!=s->runtime.entry->b.work||
    motion->b.resource!=resource->bytes||motion->b.resource_bytes!=resource->file_extent||
    !motion->bound||!motion->complete||!motion->sequence_valid||
    motion->motion.bytes!=resource->bytes||motion->motion.size!=resource->file_extent||
    !resource->bytes||!resource->file_extent_known||resource->file_extent>resource->size||
    resource->file_extent<0x8e0)return NULL;
 /* The same MD2 selector can publish 1E on sample zero or 1D on
  * sample one. Match the SEQ issued with this exact motion. */
 const int strike=motion->motion.offset==word(resource->bytes+0x8cc);
 const size_t row=strike?0x8cc:0x8d8;
 const unsigned member=strike?0x1e:0x1d;
 if(motion->motion.offset!=word(resource->bytes+row)||
    motion->sequence_offset!=word(resource->bytes+row+4)||
    !gh_effect_registered_em0a_melee_owner(motion->b.model,&s->runtime.entry->object.view,member))return NULL;
 const size_t seq=motion->sequence_offset;
 if(seq>resource->file_extent||resource->file_extent-seq<0x20)return NULL;
 const uint8_t *source=resource->bytes+seq;const size_t offset=half(source+0x14);
 if(memcmp(source,"SEQ\0",4)||source[0x1c]!=1||half(source+0x16)!=1||offset<0x20||
    offset>resource->file_extent-seq||resource->file_extent-seq-offset<12)return NULL;
 const uint8_t *record=source+offset;
 return !word(record)&&half(record+4)==(strike?0:1)&&!record[6]&&record[7]==0x58&&
    record[8]==member&&record[9]==0xff&&record[10]==(strike?7:3)&&!record[11]?record:NULL;
}

static int r103_arena_boss(const gh_enemy_entry *enemy)
{
 return enemy->request.entry_number<2&&
    gh_enemy204_is_r103_entry(&enemy->request,enemy->b.work->room);
}

static int r103_balcony_actor(const gh_enemy_entry *entry,const uint8_t *p)
{
    return entry&&entry->object.view.bytes==p&&
        gh_enemy_entry_model_is_r103_balcony(&entry->initialize.model.model);
}

/* After 241260 the exchanged MD0 uses the same 227 locomotion
 * selectors as other arena actors. Limit the extra caller to movement. */
static int r103_balcony_movement(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy||s->runtime.entry!=&s->enemy->entry||
       s->runtime.motion!=&s->enemy->motion.motion||!r103_balcony_actor(s->runtime.entry,p)||
       word(p+0x6ec)||s->enemy->timers.held||s->enemy->timers.room_weapon_handle||
       s->enemy->timers.room_weapon_factory||s->enemy->timers.room_weapon_stage)return 0;
    switch(half(p+0x2f4)){
    case 0: return s->pending_ai_pc==0x211c08;
    case 0x500: return s->pending_ai_pc==0x2130c8;
    case 0x600: return s->pending_ai_pc==0x213710;
    case 0x700: return s->pending_ai_pc==0x213ea8;
    case 0x800: return s->pending_ai_pc==0x214298;
    case 0x900: return s->pending_ai_pc==0x2147d0;
    default: return 0;
    }
}

static int r103_arena_jumper(const gh_enemy_entry *enemy)
{
 return r103_arena_em00(enemy)||r103_arena_em03(enemy);
}

static int r100_at2_formation(const gh_boot_work *work,const uint8_t *p)
{
    const uint32_t dependency=word(p+0x564);
    const unsigned stamp=half(p+0x640);
    return work->room==0x100&&word(p+0x16c4)==6&&p[0x1650]==2&&
        ((dependency==0x200&&stamp==3)||(dependency==0x202&&stamp==4)||(dependency==0x203&&stamp==5));
}

static int r100_at2_released_em02(const gh_enemy_entry *entry,const uint8_t *p)
{
    return entry&&entry->published&&entry->b.work&&entry->b.work->room==0x100&&
        entry->request.object_kind==0x202&&entry->request.dependency_kind==0x202&&
        entry->request.entry_number==4&&entry->request.appearance==2&&
        entry->object.view.bytes==p&&entry->object.view.size>=0x16c8&&
        entry->object.view.original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&
        half(p+0x2fe)==0x202&&word(p+0x564)==0x202&&half(p+0x640)==4&&
        p[0x1650]==2&&!word(p+0x16c4);
}

static int r100_at2_enemy(const gh_boot_work *work,const uint8_t *p)
{
    const unsigned stamp=half(p+0x640);
    const uint32_t dependency=word(p+0x564);
    return work->room==0x100&&!p[0x1650]&&
        ((stamp==29&&dependency==0x202)||(stamp==30&&dependency==0x203));
}

static int r100_at3_enemy(const gh_boot_work *work,const uint8_t *p)
{
    const unsigned stamp=half(p+0x640);
    const uint32_t dependency=word(p+0x564);
    return work->room==0x100&&!p[0x1650]&&
        ((stamp==31&&dependency==0x200)||(stamp==32&&dependency==0x202));
}

static int r100_west_em03_patrol(const gh_boot_work *work,const uint8_t *p)
{
    return work->room==0x100&&word(p+0x564)==0x203&&half(p+0x640)==11&&
        p[0x1650]==5&&word(p+0x16c4)==6;
}

static int r100_west_em00_patrol(const gh_boot_work *work,const uint8_t *p)
{
    return work->room==0x100&&word(p+0x564)==0x200&&half(p+0x640)==10&&
        p[0x1650]==5&&word(p+0x16c4)==6;
}

static int r100_west_short_grab(const gh_boot_work *work,const uint8_t *p)
{
    return work->room==0x100&&word(p+0x214)==0x4479c8&&half(p+0x2fe)==0x202&&
        word(p+0x564)==0x200&&half(p+0x640)==31&&!p[0x1650]&&!word(p+0x16c4);
}

static int r101_em00_stamp12(unsigned room,const uint8_t *p)
{
    return room==0x101&&word(p+0x564)==0x200&&half(p+0x640)==12&&p[0x1650]==4;
}

static int r101_em02_stamp5(unsigned room,const uint8_t *p)
{
    return room==0x101&&word(p+0x564)==0x202&&half(p+0x640)==5&&p[0x1650]==4;
}

static int r101_em00_stamp15(unsigned room,const uint8_t *p)
{
    return room==0x101&&word(p+0x564)==0x200&&half(p+0x640)==15&&!p[0x1650];
}

static int r101_em03_stamp0(unsigned room,const uint8_t *p)
{
    return room==0x101&&word(p+0x564)==0x203&&!half(p+0x640)&&p[0x1650]==1;
}

/* Authenticate the selected original EM01 or formation EM02 motion/SEQ pair. A zero
 * effect table is a valid original producer too. No live AI state, variant,
 * stamp list, or mutable Move row cursor substitutes for this resource input. */
static int registered_released_formation_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_em00_escape_counter_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_em00_escape_counter_motion(const gh_enemy202_move *);
static int exchanged_escape_motion(const gh_enemy202_move *);
static int registered_em00_escape_counter_sequence(const gh_enemy202_move *,const uint8_t *);
static int registered_em00_getup_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_em00_getup_motion(const gh_enemy202_move *);
static int registered_em00_getup_part0(const gh_enemy202_move *,const uint8_t *);
static int invalid_registered_motion_witness(const gh_enemy202_move *);
static int registered_devil_attack_motion(const gh_enemy202_move *);
static int registered_devil_combo_motion(const gh_enemy202_move *,const uint8_t *);
static unsigned registered_devil_ranged_index(const gh_enemy202_move *);
static int registered_devil_grab_motion(const gh_enemy202_move *);
static int registered_linked_turn_effect(const gh_enemy202_move *,const uint8_t *,const uint8_t **);
static int registered_attack_sequence(const gh_enemy202_move *s,const uint8_t **effect_record)
{
    *effect_record=NULL;
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *entry=runtime->entry;
    const gh_actor_motion *motion=runtime->motion;
    if(!entry||!motion||!motion->bound||!motion->complete||!motion->sequence_valid||
       !entry->object.view.bytes)return 0;
    const uint8_t *actor=entry->object.view.bytes;
    if(s->enemy&&entry==&s->enemy->entry&&motion==&s->enemy->motion.motion&&
       s->pending_ai_pc==0x21a538&&motion->b.model==&entry->initialize.model.model&&
       motion->b.model->motion_owner==motion&&(gh_enemy_entry_model_is_r105_em27(motion->b.model)||
       gh_enemy_entry_model_is_r103_balcony(motion->b.model)||r103_arena_boss(entry))){
        *effect_record=gh_effect_registered_em27_short_record(motion->b.model,&entry->object.view);
        if(!*effect_record)*effect_record=gh_effect_registered_em27_long_record(motion->b.model,&entry->object.view);
        return *effect_record!=NULL;
    }
    const int formation=s->enemy&&registered_released_formation_owner(s,actor)&&
        s->pending_ai_pc==0x21a538&&half(actor+0x2f4)==0x1500&&actor[0x2f6]==1&&!actor[0x2f7];
    /* 21A538 selects the same 69C..6F4 family for dependencies202/203.
     * A destination mode is not a different resource/SEQ producer. */
    const int unarmed=gh_enemy_entry_model_is_registered(&entry->initialize.model.model)&&
        entry->initialize.model.model.motion_owner==motion&&
        entry->request.object_kind==0x202&&!entry->request.dependency_flags&&
        (entry->request.dependency_kind==0x202||entry->request.dependency_kind==0x203)&&
        s->pending_ai_pc==0x21a538&&word(actor+0x2f4)==0x00011500u;
    const int default_em00=gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model)&&
        entry->initialize.model.model.motion_owner==motion&&entry->request.object_kind==0x202&&
        entry->request.dependency_kind==0x200&&!entry->request.dependency_flags&&
        s->pending_ai_pc==0x21a538&&word(actor+0x2f4)==0x00011500u;
    const int unarmed_rows=formation||unarmed;
    const int east27=s->enemy&&entry==&s->enemy->entry&&motion==&s->enemy->motion.motion&&
        r102_east_em27(entry->b.work,actor)&&s->pending_ai_pc==0x21a538&&
        half(actor+0x2f4)==0x1500&&actor[0x2f6]==1&&!actor[0x2f7]&&
        entry->request.object_kind==0x202&&entry->request.dependency_kind==0x200&&
        entry->request.dependency_flags==1&&!entry->request.flags&&!entry->request.appearance&&
        gh_enemy_entry_model_is_registered(&entry->initialize.model.model);
    const int r101_short=gh_effect_r101_em27_attack_owner(&entry->initialize.model.model,&entry->object.view)&&
        entry->initialize.model.model.motion_owner==motion&&s->pending_ai_pc==0x21a538&&
        word(actor+0x2f4)==0x00011500u;
    const gh_actor_motion_invocation *counter_call=&motion->original_call;
    const int canonical_counter=s->pending_ai_pc==0x25bcc0&&registered_em00_escape_counter_motion(s)&&
        /* registered_em00_escape_counter_motion verifies both paired rows.
         * Match the specific 528/27 or 530/59 record below. */
        counter_call->complete&&counter_call->model==&entry->initialize.model.model&&
        counter_call->work==entry->b.work&&counter_call->resource==entry->resource.bytes&&
        counter_call->resource_bytes==entry->resource.file_extent&&
        counter_call->motion_offset==motion->motion.offset&&counter_call->candidate_offset==motion->sequence_offset&&
        !counter_call->start_frame_bits&&!counter_call->blend_frames&&!counter_call->flags&&counter_call->release_previous;
    const int r101_counter=canonical_counter||
        (s->pending_ai_pc==0x25bcc0&&exchanged_escape_motion(s))||(gh_effect_registered_r101_em27_short_owner(&entry->initialize.model.model,&entry->object.view)&&
        entry->initialize.model.model.motion_owner==motion&&s->pending_ai_pc==0x25bcc0&&
        word(actor+0x2f4)==0x01011d01u);
    const int r101_flip=gh_effect_registered_r101_em27_short_owner(&entry->initialize.model.model,&entry->object.view)&&
        entry->initialize.model.model.motion_owner==motion&&s->pending_ai_pc==0x259a88&&
        word(actor+0x2f4)==0x00011401u;
    if(r101_flip){
        const gh_object_view *res=&entry->resource;
        if(!res->file_extent_known||res->file_extent>res->size||res->file_extent<0x628||
           motion->b.resource!=res->bytes||motion->motion.bytes!=res->bytes||
           motion->b.resource_bytes!=res->file_extent||motion->motion.size!=res->file_extent)return 0;
        for(unsigned row=0x618;row<=0x620;row+=8){
            const size_t seq=word(res->bytes+row+4);
            if(motion->motion.offset!=word(res->bytes+row)||motion->sequence_offset!=seq)continue;
            return seq<=res->file_extent&&res->file_extent-seq>=0x20&&
                !memcmp(res->bytes+seq,"SEQ\0",4)&&!half(res->bytes+seq+0x16);
        }
        return 0;
    }
    if(!unarmed_rows&&!default_em00&&!east27&&!r101_short&&!r101_counter&&!gh_enemy_entry_model_is_r200(&entry->initialize.model.model))return 0;
    const unsigned authored=entry->request.dependency_kind;
    const int em0c=authored==0x20c;
    if(!unarmed_rows&&!default_em00&&!r101_short&&!r101_counter&&!em0c&&((authored!=0x200&&authored!=0x201)||!(entry->request.dependency_flags&1u)))return 0;
    const uint32_t dependency=word(entry->object.view.bytes+0x564);
    const gh_object_view *resource=&entry->resource;
    if(((unarmed_rows||default_em00||canonical_counter)?dependency!=authored:em0c?dependency!=0x20c:(dependency!=0x227&&dependency!=0x228))||resource->kind!=((unarmed_rows||default_em00||east27||r101_short||r101_counter)?0x202u:0x201u)||
       !resource->file_extent_known||resource->file_extent>resource->size||resource->file_extent<0x6c4||
       motion->b.model!=&entry->initialize.model.model||motion->b.work!=entry->b.work||
       motion->b.resource!=resource->bytes||motion->b.resource_bytes!=resource->file_extent||
       motion->motion.bytes!=resource->bytes||motion->motion.size!=resource->file_extent)return 0;
    /* 21ADA0/21ADA8 replace the short pair with 6B8/6C0 for EM27. */
    /* The card carrier can issue either short attack sequence. Authenticate
     * 14C/1A4 at the sampled frame before handing off to the EST owner. */
    if(r101_short&&resource->file_extent>=0x1a8&&
       (motion->motion.offset==word(resource->bytes+0x144)||motion->motion.offset==word(resource->bytes+0x19c))){
        *effect_record=half(actor+0x3ae)?
            gh_effect_registered_em27_short_record(motion->b.model,&entry->object.view):
            gh_effect_registered_em27_short_source(motion->b.model,&entry->object.view);
        return *effect_record!=NULL;
    }
    if((r101_short||east27)&&motion->motion.offset==word(resource->bytes+0x6b8)){
        *effect_record=gh_effect_registered_em27_long_record(motion->b.model,&entry->object.view);
        return *effect_record!=NULL;
    }
    static const uint16_t rows[]={0x12c,0x150,0x1ac,0x21c,0x22c,0x1fc,0x144,0x18c,0x19c,0x6b8,0x1ef0,0x1f00,
        0x69c,0x6a4,0x6b0,0x6dc,0x6f4,0x528,0x530};
    for(unsigned i=0;i<sizeof(rows)/sizeof(*rows);i++){
        const unsigned row=rows[i];
        if(r101_counter!=(row==0x528||row==0x530))continue;
        if(r101_short&&row!=0x144&&row!=0x150&&row!=0x19c&&row!=0x1ac)continue;
        if(unarmed_rows!=(row==0x69c||row==0x6a4||row==0x6b0||row==0x6dc||row==0x6f4))continue;
        if(em0c!=(row==0x1ef0||row==0x1f00)||resource->file_extent<row+12u)continue;
        if(motion->motion.offset!=word(resource->bytes+row))continue;
        const unsigned last_delta=(r101_counter||(unarmed_rows&&(row==0x69c||row==0x6b0)))?4u:8u;
        for(unsigned delta=row==0x6b8?8u:4u;delta<=last_delta;delta+=4){
            if((east27||r101_short)&&delta!=4)continue;
            if(row==0x6b8&&dependency!=0x227)continue;
            const size_t sequence=word(resource->bytes+row+delta);
            if(motion->sequence_offset!=sequence)continue;
            if(sequence>resource->file_extent||resource->file_extent-sequence<0x20)return 0;
            const uint8_t *seq=resource->bytes+sequence;
            if(memcmp(seq,"SEQ\0",4))return 0;
            unsigned member;
            if(r101_counter)member=row==0x528?0x27:0x59;
            else member=unarmed_rows?(row==0x6b0?0x2d:0):row==0x144?(delta==4?0x2c:0x5a):
                row==0x19c?(delta==4?0x2b:0x46):row==0x6b8?0x31:
                row==0x1ef0?(delta==4?0x68:0x69):row==0x1f00?(delta==4?0x6a:0x6b):0;
            if(!member)return !half(seq+0x16);
            const size_t offset=half(seq+0x14);
            if(seq[0x1c]!=1||half(seq+0x16)!=1||offset>resource->file_extent-sequence||
               resource->file_extent-sequence-offset<12)return 0;
            const uint8_t *record=seq+offset;
            if(word(record)||half(record+4)!=((unarmed_rows||row==0x6b8)?1u:0u)||record[7]!=0x58||
               record[8]!=member||record[9]!=0xff||record[10]!=((em0c||r101_counter)?7u:3u))return 0;
            *effect_record=record;return 1;
        }
    }
    return 0;
}

static int r100_stamp19_om307_reaction(const gh_enemy_entry *,const uint8_t *);
static int registered_em0a_om307_fall(const gh_enemy202_move *,const uint8_t *);

static int registered_em27_resource_owner(const gh_enemy202_move *,const uint8_t *);
static int bound_recovery_row(const gh_enemy202_move *,size_t);
static int registered_rise_flip_owner(const gh_enemy202_move *,const uint8_t *);

static int registered_md2_getup_pending(const gh_enemy202_move *s)
{
 const gh_actor_motion_call *call=&s->substate67_motion;
 const gh_enemy_entry *entry=s->runtime.entry;
 if(!entry||!s->runtime.motion||s->dispatch_pc!=0x24c0f0||s->pending_ai_pc!=0x257948||
    !call->active||call->complete||call->current!=s->runtime.motion||
    call->next.model!=s->runtime.motion->b.model||call->next.work!=entry->b.work||
    call->next.resource!=entry->resource.bytes||call->next.resource_bytes!=entry->resource.file_extent||
    call->start_frame_bits||call->blend_frames!=10||!call->release_previous||
    call->flags!=(entry->object.view.bytes[0x17c3]?2u:0u))return 0;
 const gh_object_view *resource=&entry->resource;
 if(!resource->bytes||resource->file_extent<0xb1c)return 0;
 for(size_t row=0xb04;row<=0xb14;row+=8)
  if(call->motion_offset==word(resource->bytes+row)&&
     call->candidate_offset==word(resource->bytes+row+4))return 1;
 return 0;
}

static int registered_md2_fall_row(const gh_enemy202_move *s,const uint8_t *p)
{
 return bound_recovery_row(s,0xabc)||(p[0x17c3]==1&&s->runtime.entry->b.work->room==0x105&&
    bound_recovery_row(s,0xac4));
}

/* 274FE8 selects 257948 on the final 9A8 sample. */
static int registered_slide_getup(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_actor_motion *m=s->runtime.motion;
 return m&&m->bound&&m->complete&&m->sequence_valid&&
    word(p+0x2f4)==0x0d01&&!p[0x17c3]&&gh_enemy_entry_model_has_r101_md2_recovery(m->b.model)&&
    bound_recovery_row(s,0x9a8)&&m->original_call.complete&&m->original_call.release_previous&&
    m->blend_frames==2&&!m->flags&&!m->start_frame_bits&&m->motion.frames==38&&
    word(p+0x430)==bits(37.0f)&&p[0x436]==1&&half(p+0x3ac)==8;
}

static int registered_em0a_recovery_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!(s->enemy&&s->runtime.entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
    gh_actor_motion_registered_em0a_resource(&s->runtime.motion->b)&&
    gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model)&&
    !invalid_registered_motion_witness(s)&&s->runtime.motion->b.model->motion_owner==s->runtime.motion&&
    (positive_hp(p)||(!half(p+0x54a)&&word(p+0x17b4)==10&&
      (half(p+0x2f4)==0x0801||(s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x254450))))))return 0;
 const int heat_off=!s->enemy->entry.b.init->heat[0x10];
 const unsigned room=s->runtime.entry->b.work->room;
 if(!heat_off||heat_category(s)!=1){
    if(half(p+0x2f4)!=0x0d01&&s->pending_ai_pc!=0x257948)return 0;
    if(room==0x101){
       if(!heat_off||!gh_enemy_entry_model_has_r101_md2_recovery(s->runtime.motion->b.model))return 0;
    }else{
       const unsigned saved=word(p+0x17ac),hp=half(p+0x54a);
       if(room!=0x105||!positive_hp(p)||word(p+0x17b4)!=12||saved>half(p+0x548)||
          !(saved==hp+24u||(heat_off&&heat_category(s)==2&&saved==hp+12u)))return 0;
    }
 }
 if(word(p+0x17b4)==10||(word(p+0x17b4)==80&&
     (half(p+0x2f4)==0x0d01||(s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x257948&&
      (bound_recovery_row(s,0xb04)||bound_recovery_row(s,0xb0c)||
       bound_recovery_row(s,0xb14))))))return 1;
 if(registered_md2_getup_pending(s))return 1;
 const gh_actor_motion *motion=s->runtime.motion;
 if(!motion->complete||motion->b.model->motion_owner!=motion)return 0;
 /* 253DE8 finishes ABC, then274FE8 selects010D without replacing the
  * retained Take. Authenticate the original bound invocation, not that
  * mutable damage value. The get-up rows also own their post-choice tail. */
 const int entering=half(p+0x2f4)==0x0d01&&!p[0x2f7]&&p[0x2f6]<=1;
 const int returning=s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x257948;
 return (entering&&!p[0x2f6]&&(registered_md2_fall_row(s,p)||registered_slide_getup(s,p)))||
    ((entering||returning)&&(bound_recovery_row(s,0xb04)||
      bound_recovery_row(s,0xb0c)||bound_recovery_row(s,0xb14)));
}

static int bound_recovery_row(const gh_enemy202_move *s,size_t row)
{
 const gh_actor_motion *motion=s->runtime.motion;
 const gh_object_view *r=&s->runtime.entry->resource;
 return r->bytes&&row+8<=r->file_extent&&motion->bound&&motion->sequence_valid&&
    motion->motion.bytes==r->bytes&&motion->motion.offset==word(r->bytes+row)&&
    motion->sequence_offset==word(r->bytes+row+4);
}

static int completed_registered_motion_call(const gh_enemy202_move *,uint32_t,unsigned,uint16_t);

/* Read the completed sample at +41C, even when +430 has advanced to
 * the next clip. Fall and attack intervals can overlap. */
static int completed_interval_with_mask(const gh_actor_motion *motion,const uint8_t *actor,
 unsigned expected,unsigned cleared)
{
 uint16_t count,observed;
 const uint8_t *track=gh_twin_sample_intervals(motion,actor,1,&count,&observed);
 if(!track||count!=expected||!isfinite(motion->sequence_time))return 0;
 if(!isfinite(motion->sequence_window)||motion->sequence_window<0)return 0;
 const unsigned sampled=gh_actor_sequence_interval_mask(track,count,motion->sequence_time,motion->sequence_window);
 return sampled==(observed|cleared)&&!(observed&cleared);
}

static int completed_interval_sample(const gh_actor_motion *motion,const uint8_t *actor,unsigned expected)
{
 return completed_interval_with_mask(motion,actor,expected,0);
}

static int completed_fall_sample(const gh_actor_motion *motion,const uint8_t *actor)
{
 return completed_interval_sample(motion,actor,3);
}

/* A zero-HP fall continues on the actor's own row after the collision
 * ledger has expired. Its phase-zero entry still needs the PL00 Take. */
static int gate_md2_recovery(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_entry *e=s->runtime.entry;
 const gh_actor_motion *m=s->runtime.motion;
 return s->enemy&&e==&s->enemy->entry&&e->b.work&&r102_gate_em0a(e->b.work,p)&&
    charge_owner_00224090(e,p)&&e->request.entry_number==2&&e->request.appearance==5&&
    m==&s->enemy->motion.motion&&m->b.model==&e->initialize.model.model&&m->b.model->motion_owner==m&&
    m->b.work==e->b.work&&m->b.resource_bytes>=0xb3c&&!invalid_registered_motion_witness(s)&&
    gh_actor_motion_registered_em0a_resource(&m->b)&&gh_enemy_entry_model_has_registered_resource(m->b.model)&&
    p[0x17c3]<=1&&
    ((positive_hp(p)&&heat_category(s)==2)||(word(p+0x2f4)==0x10701&&!half(p+0x54a)&&word(p+0x17b4)==12&&
       word(p+0x17ac)<=12&&bound_recovery_row(s,p[0x17c3]?0xac4:0xabc)&&
       completed_registered_motion_call(s,0,5,2u*p[0x17c3])));
}

/* 20B630 and 20DA18 keep the bound ABC through dispatch. Only the
 * successful recovery branches restore the HP saved at 20A524. */
static int gate_md2_retake(const gh_enemy202_move *s,const uint8_t *p,unsigned flags,unsigned debit)
{
 const gh_title_player_view *source=NULL;
 return gate_md2_recovery(s,p)&&!p[0x17c3]&&word(p+0x17b4)==12&&
    word(p+0x17ac)==half(p+0x54a)+debit&&word(p+0x17ac)<=half(p+0x548)&&
    half(p+0x3ac)==flags&&bound_recovery_row(s,0xabc)&&completed_registered_motion_call(s,0,5,0)&&
    completed_fall_sample(s->runtime.motion,p)&&gh_enemy_em0a_triangle_take(s->enemy,p)&&
    !gh_hitarea_object_last_hit_actor(&s->enemy->hitareas.units[0],&source)&&source==s->player;
}

/* 254344 consumes the landing trigger before the rank/selector roll.
 * On success 254414 enters 01/14 with ABC or AC4 still bound.
 * 20B630 can also restore HP while the same fall is grounded. */
static int arena_md2_fall_flip(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_actor_motion *m=s->runtime.motion;
 const unsigned flags=half(p+0x3ac),hp=half(p+0x54a);
 const unsigned power=word(p+0x17b4),prior=word(p+0x17ac);
 /* 2740D8 may already have selected the next mirror. Use the
  * outgoing 253F14/254090 call to authenticate its own ABC/AC4. */
 const unsigned prior_flags=m->original_call.flags;
 const gh_enemy_entry *e=s->runtime.entry;
 const int north=e->b.work->room==0x101&&(e->request.entry_number==20||
    (e->request.appearance==6&&gh_enemy_entry_model_is_r101_slide_owner(&e->initialize.model.model)));
 if(p[0x17b8]!=1||(prior_flags&&(prior_flags!=2||(!north&&!gate_md2_recovery(s,p))))||
    !bound_recovery_row(s,prior_flags?0xac4:0xabc)||
    !completed_registered_motion_call(s,0,5,prior_flags)||
    m->b.borrowed_resource_owner||m->b.borrowed_resource_entry||m->b.borrowed_resource_handle||
    m->b.borrowed_resource_pools||m->b.borrowed_resource_snapshot_known)return 0;
 if(power==24){
    /* 20A4CC doubles the retained power. Only active Heat doubles
     * the HP debit again. ABC can outlive Heat, so use the recorded loss. */
    return ((s->runtime.entry->b.work->room==0x105&&(prior==hp+power||prior==hp+2*power))||
        (north&&!s->enemy->entry.b.init->heat[0x10]&&prior==hp+power))&&
        prior<=half(p+0x548)&&
        !word(p+0x5f0)&&heat_category(s)>=2&&(flags==0x20c||flags==0x208)&&completed_fall_sample(m,p);
 }
 if(power!=12)return 0;
 if(flags==0x218)return prior==hp;
 /* ABC/AC0's 4 and 208 windows overlap at sample 12. Bit 8 remains
  * set until the next window begins at 35, even after bit 4 clears. */
 return (flags==0x20c||flags==0x208)&&word(p+0x17ac)==hp+12&&
    !word(p+0x5f0)&&heat_category(s)>=2;
}

static int arena_md2_recovery_actor(const gh_enemy202_move *s,const uint8_t *p,size_t extent)
{
 const gh_enemy_entry *entry=s->runtime.entry;
 const gh_actor_motion *m=s->runtime.motion;
 if(!s->enemy||entry!=&s->enemy->entry||entry->object.view.bytes!=p||
    m!=&s->enemy->motion.motion||m->b.model!=&entry->initialize.model.model||
    !entry->b.work||entry->b.work->room!=0x103||!r103_arena_em0a(entry)||
    !gh_effect_registered_em0a_charge_owner(m->b.model,&entry->object.view)||
    m->b.model->motion_owner!=m||m->b.work!=entry->b.work||
    m->b.resource!=entry->resource.bytes||m->b.resource_bytes!=entry->resource.file_extent||
    m->b.resource_bytes<extent||p[0x17c3]>1||word(p+0x6ec)||word(p+0x6f0)||
    word(p+0x700)||word(p+0x704)||!positive_hp(p))return 0;
 return 1;
}

/* The ordinary 20A entry in 443170 selects 259C08. The 20B630
 * recovery keeps the prior get-up bound until the new 2A8578 call. */
static int arena_md2_flip(const gh_enemy202_move *s,const uint8_t *p,int tail)
{
 const gh_actor_motion *m=s->runtime.motion;
 const int carrier=s->enemy&&s->runtime.entry==&s->enemy->entry&&m==&s->enemy->motion.motion&&
    gh_enemy_entry_model_is_r101_md2_carrier(m->b.model);
 /* 443170 dispatches on 20A for EM04 and both EM02 placements.
  * The R101 kick can replace the ledger before ABC reaches frame 12. */
 const gh_enemy_entry *e=s->runtime.entry;
 const int placed=s->enemy&&e==&s->enemy->entry&&e->b.work&&
    (carrier||e->b.work->room==0x105||(e->b.work->room==0x101&&
     (e->request.entry_number==20||(e->request.appearance==6&&
      gh_enemy_entry_model_is_r101_slide_owner(&e->initialize.model.model)))))&&
    e->object.view.bytes==p&&m==&s->enemy->motion.motion&&m->b.model==&e->initialize.model.model&&
    m->b.model->motion_owner==m&&m->b.work==e->b.work&&m->b.resource_bytes>=0xb3c&&
    !invalid_registered_motion_witness(s)&&gh_actor_motion_registered_em0a_resource(&m->b)&&
    gh_enemy_entry_model_has_registered_resource(m->b.model)&&positive_hp(p)&&p[0x17c3]<=1;
 const int gate=!placed&&gate_md2_recovery(s,p);
 if(!placed&&!gate&&!arena_md2_recovery_actor(s,p,0xb3c))return 0;
 if(!tail){
  if(half(p+0x2f4)!=0x1401||p[0x2f6]>1||p[0x2f7])return 0;
  if(!p[0x2f6]&&gate){
     if(half(p+0x3ac)==0x218)return gate_md2_retake(s,p,0x218,0)&&arena_md2_fall_flip(s,p);
     return word(p+0x17ac)<=half(p+0x548)&&completed_fall_sample(m,p)&&arena_md2_fall_flip(s,p);
  }
  if(!p[0x2f6]&&carrier)
     return placed&&word(p+0x17ac)==half(p+0x54a)&&word(p+0x17b4)==12&&
        gh_enemy_md2_grounded_getup(s->enemy,heat_category(s));
  if(!p[0x2f6]&&placed&&e->b.work->room==0x101)
     return word(p+0x17ac)<=half(p+0x548)&&completed_fall_sample(m,p)&&arena_md2_fall_flip(s,p);
  if(!p[0x2f6])return arena_md2_fall_flip(s,p)||
     (!placed&&word(p+0x17b4)==20&&word(p+0x17ac)==half(p+0x54a)&&
      (bound_recovery_row(s,0xb04)||bound_recovery_row(s,0xb0c)||bound_recovery_row(s,0xb14)));
 }
 return m->complete&&m->motion.size==m->b.resource_bytes&&!m->start_frame_bits&&m->blend_frames==3&&
    m->flags==(p[0x17c3]?2u:0u)&&(bound_recovery_row(s,0xb2c)||bound_recovery_row(s,0xb34));
}

static int recovery_call_has_row(const gh_enemy202_move *s,size_t row)
{
 const gh_actor_motion_call *call=&s->substate67_motion;
 const uint8_t *r=s->runtime.entry->resource.bytes;
 return call->active&&call->current==s->runtime.motion&&call->next.resource==r&&
    call->motion_offset==word(r+row)&&call->candidate_offset==word(r+row+4);
}

static int registered_em0a_landing(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!registered_em0a_recovery_owner(s,p)||!gh_actor_motion_registered_em0a_recover(&s->runtime.motion->b)||
    half(p+0x2f4)!=0x0801)return 0;
 const uint8_t *dispatch=elf_span(s->elf,s->elf_bytes,0x440cf4,4);
 if(!dispatch||word(dispatch)!=0x254d58)return 0;
 return (p[0x2f6]==2&&s->runtime.motion->complete&&bound_recovery_row(s,0xb54))||
    bound_recovery_row(s,0xa70)||recovery_call_has_row(s,0xa70);
}

/* 274FE8 selects 010D while 2508D8's row 584 is still bound. Dispatch
 * 257948 on the same published receiver and retain its own default rows. */
static int registered_em00_wall_getup(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_actor_motion *motion=s->runtime.motion;
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.entry->object.view.bytes!=p||
    motion!=&s->enemy->motion.motion||motion->b.model!=&s->enemy->entry.initialize.model.model||
    !gh_actor_motion_registered_em00_wall_resource(&motion->b)||motion->b.model->motion_owner!=motion)return 0;
 const int entering=half(p+0x2f4)==0x0d01&&!p[0x2f7]&&p[0x2f6]<=1;
 const int returning=s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x257948;
 if(!entering&&!returning)return 0;
 if(entering&&!p[0x2f6]&&motion->complete&&bound_recovery_row(s,0x584))return 1;
 const gh_actor_motion_call *call=&s->substate67_motion;
 const gh_enemy_timers *t=&s->enemy->timers;
 if(t->room_weapon_stage||t->room_weapon_factory||t->room_weapon_handle)
    return gh_enemy_room363_attached(s->enemy)&&(bound_recovery_row(s,0x7a4)||bound_recovery_row(s,0x7ac));
 for(size_t row=0x358;row<=0x368;row+=8){
  if((returning||p[0x2f6]==1)&&motion->complete&&bound_recovery_row(s,row))return 1;
  if(returning&&!call->complete&&call->next.model==motion->b.model&&
     call->next.work==motion->b.work&&recovery_call_has_row(s,row))return 1;
 }
 return 0;
}

static int registered_em0a_getup(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!registered_em0a_recovery_owner(s,p)||
    half(p+0x2f4)!=0x0d01)return 0;
 const uint8_t *dispatch=elf_span(s->elf,s->elf_bytes,0x442450,4);
 if(!dispatch||word(dispatch)!=0x257ac4)return 0;
 /* 2A8578 clears the previous invocation receipt as soon as it opens.
  * Keep the pending native call's exact row/owner/parameters across a real
  * release or initialization refusal; it has not completed a new receipt. */
 if(s->substate67_motion.active&&!s->substate67_motion.complete&&
    s->pending_ai_pc==0x257948)return registered_md2_getup_pending(s);
 if(!gh_actor_motion_registered_em0a_recover(&s->runtime.motion->b))return 0;
 /* 2508D8's original wall recovery finishes584/5A8, then274FE8 selects
  * this same257948 get-up without replacing retained Take.power80. */
 if(!p[0x2f6]&&s->runtime.motion->complete&&
    (registered_md2_fall_row(s,p)||registered_slide_getup(s,p)||(word(p+0x17b4)==10&&bound_recovery_row(s,0xa70))||
     (word(p+0x17b4)==80&&(bound_recovery_row(s,0x584)||
                              bound_recovery_row(s,0x5a8)))))return 1;
 for(size_t row=0xb04;row<=0xb14;row+=8)
  if(bound_recovery_row(s,row)||recovery_call_has_row(s,row))return 1;
 return 0;
}

/* These original calls may choose the next AI state before their shared
 * effects/ground tail returns. Keep the still-bound row as the invocation
 * identity, without admitting a new action based on a previous placement. */
static int registered_em0a_recovery_tail(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!registered_em0a_recovery_owner(s,p)||s->dispatch_pc!=0x24c0f0)return 0;
 if(s->pending_ai_pc==0x254450)return bound_recovery_row(s,0xa70);
 if(s->pending_ai_pc==0x257948)for(size_t row=0xb04;row<=0xb14;row+=8)
  if(bound_recovery_row(s,row))return 1;
 return 0;
}

/* Actual Square Take on R100 stamp8 reaches the ordinary 24C3C8 front
 * reaction. Object202 retains EM02 with MD occurrence0 for dependency200. */
static int r100_stamp8_square_front(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    const uint32_t power=word(p+0x17b4);
    if(!s->enemy||entry!=&s->enemy->entry||motion!=&s->enemy->motion.motion||!entry->published||
       !entry->b.work||entry->b.work->room!=0x100||s->dispatch_pc!=0x24c0f0||
       entry->request.object_kind!=0x202||entry->request.dependency_kind!=0x200||
       entry->request.entry_number!=8||entry->request.appearance!=5||
       entry->object.view.bytes!=p||entry->object.view.size<0x1944||
       entry->object.view.original_vtable214!=0x4479c8||word(p+0x214)!=0x4479c8||
       half(p+0x2fe)!=0x202||word(p+0x564)!=0x200||half(p+0x640)!=8||
       p[0x1650]!=5||word(p+0x16c4)||!positive_hp(p)||(power!=3&&power!=4&&power!=6)||
       half(p+0x2f4)!=0x0001||p[0x2f6]>1||p[0x2f7])return 0;
    const gh_object_view *resource=&entry->resource;
    const gh_actor_model *model=&entry->initialize.model.model;
    gh_bundle_entry md;
    return resource->kind==0x202&&resource->bytes&&resource->file_extent_known&&
        resource->file_extent<=resource->size&&resource->file_extent>=0x784&&
        motion->b.resource==resource->bytes&&motion->b.resource_bytes==resource->file_extent&&
        motion->b.model==model&&motion->b.work==entry->b.work&&model->work==entry->b.work&&
        model->native_identity==model&&model->root.bytes==p&&
        !gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",0,&md)&&
        model->script.bytes==md.bytes&&model->script.size==md.size;
}

static int r100_om307_md1_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    if(!s->enemy||entry!=&s->enemy->entry||motion!=&s->enemy->motion.motion||
       !r100_stamp19_om307_reaction(entry,p)||half(p+0x54a)||!entry->published)
        return 0;
    const gh_object_view *resource=&entry->resource;
    const gh_actor_model *model=&entry->initialize.model.model;
    gh_bundle_entry md;
    return resource->kind==0x202&&resource->bytes&&resource->file_extent_known&&
        resource->file_extent<=resource->size&&resource->file_extent>=0x638&&
        motion->b.resource==resource->bytes&&motion->b.resource_bytes==resource->file_extent&&
        motion->b.model==model&&motion->b.work==entry->b.work&&model->work==entry->b.work&&
        model->native_identity==model&&model->root.bytes==p&&
        !gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",1,&md)&&
        model->script.bytes==md.bytes&&model->script.size==md.size;
}

static int r100_om307_landing_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x254450&&r100_om307_md1_owner(s,p);
}

static int r100_om307_knockdown_death_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->dispatch_pc==0x25e600&&s->pending_ai_pc==0x25ed00&&
        half(p+0x2f4)==0x0102&&p[0x2f6]<=1&&!p[0x2f7]&&r100_om307_md1_owner(s,p);
}

/* The original 254450 motion may still own its last part-zero effect
 * after 274FE8 has selected a new mode. Check that invocation directly. */
static int registered_twin_radial_landing(const gh_enemy202_move *s,const uint8_t *p)
{
 if(s->dispatch_pc!=0x24c0f0||s->pending_ai_pc!=0x254450||!registered_arena_boss_owner(s,p))return 0;
 if(half(p+0x2f4)==0x0801)return (p[0x2f6]==3||p[0x2f6]==5)&&
    gh_actor_motion_bound_twin_radial(s->runtime.motion);
 /* 274FE8 already selected the next action before the final ground sample. */
 return (word(p+0x2f4)==0x1401u||word(p+0x2f4)==0x0d01u)&&p[0x436]&&
    gh_twin_radial_damage(p)&&p[0x17c3]<=1&&bound_recovery_row(s,0x5c0)&&
    completed_registered_motion_call(s,0,3,p[0x17c3]?2:0);
}

static int registered_em27_landing_sequence(const gh_enemy202_move *s,const uint8_t *p)
{
 if(s->dispatch_pc!=0x24c0f0||s->pending_ai_pc!=0x254450||
    !registered_em27_resource_owner(s,p)||!s->runtime.motion)return 0;
 const unsigned flags=s->runtime.motion->original_call.flags;
 return (flags==0||flags==2)&&completed_registered_motion_call(s,0,3,flags)&&
    (bound_recovery_row(s,0x5c0)||bound_recovery_row(s,0x5c8));
}

static int r100_om307_landing_sequence(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!r100_om307_landing_owner(s,p))return 0;
    const gh_object_view *resource=&s->runtime.entry->resource;
    const gh_actor_motion *motion=s->runtime.motion;
    return motion->bound&&motion->complete&&motion->sequence_valid&&
        motion->motion.bytes==resource->bytes&&motion->motion.size==resource->file_extent&&
        motion->motion.offset==word(resource->bytes+0x5c0)&&
        motion->sequence_offset==word(resource->bytes+0x5c4);
}

static int r100_om307_fall_root_effect(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    const int registered=registered_em0a_om307_fall(s,p);
    const size_t row=registered?0xb54:0x630;
    if(!s->enemy||entry!=&s->enemy->entry||motion!=&s->enemy->motion.motion||
       s->pending_ai_pc!=0x255eb0||s->state1_phase!=18||s->substate67_stage!=9||
       (!registered&&!r100_stamp19_om307_reaction(entry,p))||word(p+0x2f4)!=0x00030a01u||
       !entry->published||!motion->bound||!motion->complete||!motion->sequence_valid)return 0;
    const gh_object_view *resource=&entry->resource;
    const gh_actor_model *model=&entry->initialize.model.model;
    if(resource->kind!=0x202||!resource->bytes||!resource->file_extent_known||
       resource->file_extent>resource->size||resource->file_extent<row+8||
       motion->b.resource!=resource->bytes||motion->b.resource_bytes!=resource->file_extent||
       motion->motion.bytes!=resource->bytes||motion->motion.size!=resource->file_extent||
       motion->b.model!=model||model->native_identity!=model||model->root.bytes!=p||
       motion->b.work!=entry->b.work||motion->motion.offset!=word(resource->bytes+row)||
       motion->sequence_offset!=word(resource->bytes+row+4))return 0;
    const size_t sequence=motion->sequence_offset;
    if(sequence>resource->file_extent||resource->file_extent-sequence<0x20)return 0;
    const uint8_t *seq=resource->bytes+sequence;
    const size_t offset=half(seq+0x14);
    if(memcmp(seq,"SEQ\0",4)||seq[0x1c]!=1||half(seq+0x16)!=1||
       offset>resource->file_extent-sequence||resource->file_extent-sequence-offset<12)return 0;
    const uint8_t *record=seq+offset,*queued=p+0x3b0;
    /* Original EM02 row630/634 frame0: 14FC50 flags1 -> 14FCCC ->
     * 306900, explicit root part0 with offset0 and unit scale. */
    return word(record)==UINT32_MAX&&!half(record+4)&&record[7]==0x58&&record[8]==2&&
        !record[9]&&record[10]==1&&half(p+0x3ae)==1&&queued[0]==0x58&&queued[1]==2&&
        word(queued+4)==UINT32_MAX&&!queued[8]&&queued[9]==1;
}

static int registered_devil_recoil_motion(const gh_enemy202_move *);
static int registered_transform_flip(const gh_enemy202_move *,const uint8_t *);
static int registered_north_wall_motion(const gh_enemy202_move *,const uint8_t *);
static int registered_arena_wall_motion(const gh_enemy202_move *,const uint8_t *);
static int street_md2_wall(const gh_enemy202_move *,const uint8_t *);
static int recoil_ground_sample(const gh_enemy202_move *);

/* The two 560 landing records are identical except for frame (1 or 20).
 * Match the submitted queue element against the actual issued SEQ. */
static const uint8_t *transform_root_record(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    if(s->dispatch_pc!=0x24c0f0||half(p+0x3ae)!=1||m->sequence_offset>m->b.resource_bytes||
       m->b.resource_bytes-m->sequence_offset<0x20)return NULL;
    if(s->enemy){
        if(s->pending_ai_pc!=0x2508d8||(p[0x2f6]!=3&&p[0x2f6]!=5))return NULL;
        /* 2508D8 releases its wait in the arena. Authenticate the live
         * wall clip and completed 2A8578 call on that path. */
        if(registered_arena_wall_motion(s,p)||street_md2_wall(s,p)||
           (registered_arena_boss_owner(s,p)&&gh_actor_motion_bound_twin_wall(m))){
            if(!recoil_ground_sample(s))return NULL;
        }else if(!s->wait_resource.owner||!registered_north_wall_motion(s,p))return NULL;
    }else if(!s->wait_resource.owner||!registered_devil_recoil_motion(s))return NULL;
    const uint8_t *seq=m->b.resource+m->sequence_offset;
    const size_t offset=half(seq+0x14),size=m->b.resource_bytes-m->sequence_offset;
    const unsigned n=half(seq+0x16);
    if(!n||n>2||offset<0x20||offset>size||size-offset<n*12||seq[0x1c]!=1)return NULL;
    const uint8_t *rec=seq+offset;
    const int fall=!s->enemy&&s->pending_ai_pc==0x253de8;
    if(fall&&(n!=1||rec[8]!=2))return NULL;
    if(s->enemy&&(n!=1||rec[8]!=(p[0x2f6]==3&&!p[0x2f7]?1:2)))return NULL;
    for(unsigned i=0;i<n;i++){
        const uint8_t *r=rec+12*i;
        if(word(r)!=UINT32_MAX||r[7]!=0x58||(r[8]!=1&&r[8]!=2)||r[9]||r[10]!=1||
           half(r+4)!=(fall?13u:i?20u:r[8]==1?0u:1u)||r[8]!=rec[8])return NULL;
    }
    return rec;
}

gh_actor_motion_status gh_enemy_sequence_effects_0014fb48(gh_enemy202_move *s)
{
    if(!s||!s->runtime.entry||!s->runtime.entry->object.view.bytes||
       s->runtime.entry->object.view.size<0x1898||!s->runtime.entry->b.work||
       !s->runtime.entry->b.init||!s->runtime.entry->b.pools||!s->runtime.motion)
        return GH_ACTOR_MOTION_ARGUMENT;
    s->frontier=0;
    uint8_t *p=s->runtime.entry->object.view.bytes;
    if(s->pending_ai_pc==0x25bcc0&&invalid_registered_motion_witness(s))
        return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    const uint32_t dependency=word(p+0x564);
    const int devil=s->pending_ai_pc==0x212c08&&dependency==0x220;
    const int devil_grab=!s->enemy&&s->pending_ai_pc==0x234d30&&dependency==0x220&&
        half(p+0x2fe)==0x220&&half(p+0x640)==0xff&&
        s->runtime.entry->b.work->room==0x100&&s->reaction_resource_offset==0x1d90&&
        ((half(p+0x2f4)==0x4b00&&p[0x2f6]==1)||
         (half(p+0x2f4)==0x5000&&!p[0x2f6]))&&!p[0x2f7];
    const int devil_hold=!s->enemy&&s->pending_ai_pc==0x236c60&&dependency==0x220&&
        half(p+0x2fe)==0x220&&half(p+0x640)==0xff&&!p[0x1650]&&!word(p+0x16c4)&&
        s->runtime.entry->b.work->room==0x100&&s->reaction_resource_offset==0x1d98&&
        ((half(p+0x2f4)==0x5000&&p[0x2f6]==1)||
         (half(p+0x2f4)==0x6c00&&!p[0x2f6]))&&!p[0x2f7];
    const int charge=s->pending_ai_pc==0x224090&&p[0x2f6]==1&&!p[0x2f7]&&
        charge_owner_00224090(s->runtime.entry,p);
    const uint8_t *charge_records=r102_charge_effect_records(s,p);
    const int em03_ranged=s->pending_ai_pc==0x2269f0&&p[0x2f6]==1&&!p[0x2f7]&&
        gh_enemy203_is_r104_entry(&s->runtime.entry->request,s->runtime.entry->b.work->room);
    const int em03_approach=s->pending_ai_pc==0x215d40&&p[0x2f6]==3&&p[0x2f7]<=1&&
        gh_enemy203_is_r104_entry(&s->runtime.entry->request,s->runtime.entry->b.work->room);
    const int r104_melee=((s->pending_ai_pc==0x21a538&&p[0x2f5]==0x15)||
        (s->pending_ai_pc==0x226450&&p[0x2f5]==0x21)||
        (s->pending_ai_pc==0x232500&&p[0x2f5]==0x45))&&p[0x2f6]==1&&!p[0x2f7]&&
        gh_enemy203_is_r104_entry(&s->runtime.entry->request,s->runtime.entry->b.work->room);
    const int em03_combo=s->pending_ai_pc==0x21fd50&&p[0x2f5]==0x16&&p[0x2f6]==1&&!p[0x2f7]&&
        gh_enemy203_is_r104_entry(&s->runtime.entry->request,s->runtime.entry->b.work->room);
    const int street_ranged=s->pending_ai_pc==0x2269f0&&dependency==0x221&&
        s->runtime.entry->request.dependency_kind==dependency&&s->runtime.entry->transform_owner;
    const int devil_ranged=s->pending_ai_pc==0x2269f0&&(dependency==0x220||street_ranged)&&p[0x2f7]==2;
    const int street_melee=s->pending_ai_pc==0x21a538&&dependency==0x221&&
        s->runtime.entry->request.dependency_kind==dependency&&registered_devil_attack_motion(s);
    const int devil_melee=s->pending_ai_pc==0x21a538&&dependency==0x220&&!p[0x2f7];
    const int street_combo=s->pending_ai_pc==0x21fd50&&dependency==0x221&&
        gh_enemy_entry_r101_devil_matches(s->runtime.entry,p);
    const int devil_combo=s->pending_ai_pc==0x21fd50&&(dependency==0x220||street_combo)&&
        half(p+0x2fe)==0x220&&half(p+0x640)==0xff;
    const gh_boot_work *work=s->runtime.entry->b.work;
    const int r102=s->pending_ai_pc==0x21a538&&work->room==0x102&&
        (dependency==0x200||r102_em03_stamp8(work,p)||r102_east_em27(work,p));
    const int r102_em02=s->pending_ai_pc==0x21a538&&
        (r102_area11_em02(work,p)||(dependency==0x202&&r102_gate_reinforcement(work,p)));
    const int west_em02=s->pending_ai_pc==0x21a538&&dependency==0x202&&r100_at3_enemy(work,p);
    const int r101_wave=s->enemy&&r101_arena_airborne(s->enemy)&&
        ((dependency==0x200&&(half(p+0x640)==0x16||half(p+0x640)==0x18))||
         (dependency==0x202&&half(p+0x640)==0x27)||
         (dependency==0x203&&(half(p+0x640)==0x20||half(p+0x640)==0x28)));
    const int r101=s->pending_ai_pc==0x21a538&&
        (r101_em00_stamp12(work->room,p)||r101_em00_stamp15(work->room,p)||
         r101_em02_stamp5(work->room,p)||r101_em03_stamp0(work->room,p)||r101_scenery_enemy(work,p)||r101_wave);
    const int r105=s->pending_ai_pc==0x21a538&&r105_opening_enemy(work,p);
    const int formation=s->pending_ai_pc==0x21a538&&
        (r100_at2_formation(work,p)||r100_at2_enemy(work,p)||r100_west_em03_patrol(work,p));
    const int arena=s->pending_ai_pc==0x21a538&&r103_arena_jumper(s->runtime.entry);
    const int arena_em03=arena&&dependency==0x203;
    const int arena_boss_attack=s->pending_ai_pc==0x21a538&&r103_arena_boss(s->runtime.entry);
    const int paired_boss=s->pending_ai_pc==0x22fae0&&r103_arena_boss(s->runtime.entry)&&
        p[0x2f6]==1&&p[0x2f7]==1&&word(p+0x1870)==2;
    const int flank_impact=s->pending_ai_pc==0x22cbc8&&
        r103_arena_boss(s->runtime.entry)&&p[0x2f6]==7&&!p[0x2f7];
    const int pincer_charge=(s->pending_ai_pc==0x22c3f8||s->pending_ai_pc==0x22cbc8)&&
        r103_arena_boss(s->runtime.entry)&&p[0x2f6]==11&&!p[0x2f7];
    const int flank_followup=s->pending_ai_pc==0x22cbc8&&r103_arena_boss(s->runtime.entry)&&!p[0x2f7];
    const int flank_lunge=flank_followup&&(p[0x2f6]==15||
        (p[0x2f6]==16&&registered_arena_boss_owner(s,p)&&gh_twin_blocked_lunge(s->runtime.motion,p)));
    const int flank_recover=flank_followup&&p[0x2f6]==17;
    const int arena_slide=s->pending_ai_pc==0x2236e8&&r103_arena_em0a(s->runtime.entry);
    const uint8_t *slide_record=NULL;
    const int bound_slide=em0a_slide_sequence(s,p,&slide_record);
    const int canonical_escape=s->pending_ai_pc==0x25bcc0&&registered_em00_escape_counter_sequence(s,p);
    const int arena_escape=s->pending_ai_pc==0x25bcc0&&r103_arena_em00(s->runtime.entry);
    const int story_escape=s->pending_ai_pc==0x25bcc0&&r102_grab_escape_counter(work,p);
    const int wave4_escape=s->pending_ai_pc==0x25bcc0&&r101_arena_em27(work,p)&&p[0x2f7]==1;
    const int west_escape=s->pending_ai_pc==0x25bcc0&&r100_west_short_grab(work,p)&&p[0x2f7]==1;
    const int escape=arena_escape||story_escape||wave4_escape||west_escape||
        (s->pending_ai_pc==0x25bcc0&&dependency==0x200&&half(p+0x640)==20);
    const int r102_em0a=s->pending_ai_pc==0x21a538&&r102_gate_em0a(work,p);
    const int arena_em0a=s->pending_ai_pc==0x21a538&&r103_arena_em0a(s->runtime.entry);
    const int west_em0a=s->pending_ai_pc==0x21a538&&work->room==0x100&&dependency==0x20a&&
        !half(p+0x640)&&p[0x1650]==3;
    const uint8_t *md2_record=registered_em0a_melee_record(s,p);
    /* 21A538 can resume the 8D8 sweep on the next tick after its
     * selector scratch was reset. The published MOT and SEQ still own it. */
    const int upper=s->pending_ai_pc==0x21a538&&dependency==0x20a&&work->room==0x101&&
        !md2_record&&gh_enemy_entry_model_is_r101_slide_owner(&s->runtime.entry->initialize.model.model);
    const int timed_strike=s->pending_ai_pc==0x21a538&&dependency==0x20a&&
        (s->reaction_resource_offset==0x8e4||(upper&&(s->reaction_resource_offset==0x8cc||
         gh_effect_registered_em0a_timed_record(&s->runtime.entry->initialize.model.model,
            &s->runtime.entry->object.view))));
    const int em0a=west_em0a||r102_em0a||arena_em0a||md2_record||timed_strike;
    const int route=((s->pending_ai_pc==0x218c48||s->pending_ai_pc==0x21a218)&&r102_route_runner(work,p))||
        (s->enemy&&r101_arena_em0f(s->enemy)&&(s->pending_ai_pc==0x213710||
         (s->pending_ai_pc==0x218c48&&word(p+0x16c4)==7&&
          ((p[0x2f6]==1&&p[0x2f7]<=1)||
           (half(p+0x2f4)==0x0800&&!p[0x2f6]&&p[0x2f7]==1)))));
    const int wave4_short=s->pending_ai_pc==0x21a538&&s->reaction_resource_offset==0x144&&
        r101_arena_em27(work,p)&&p[0x2f6]==1&&!p[0x2f7];
    const int em0f_strike=s->pending_ai_pc==0x21a538&&s->enemy&&r101_arena_em0f(s->enemy)&&
        p[0x2f6]==1&&!p[0x2f7];
    const int lunge=s->pending_ai_pc==0x239b88&&s->enemy&&r101_arena_em0f(s->enemy)&&
        p[0x2f6]==3&&!p[0x2f7];
    const int balcony_landing=s->pending_ai_pc==0x240fa0&&s->enemy&&
        r103_balcony_actor(s->runtime.entry,p)&&word(p+0x2f4)==0x37600&&
        bound_recovery_row(s,0x10c);
    const int landing=s->pending_ai_pc==0x240548&&s->enemy&&
        (r102_mount_passenger(s->enemy)||r101_arena_airborne(s->enemy)||r102_area11_obstacle(work,p)||
         r103_arena_jumper(s->runtime.entry)||r103_arena_em0a(s->runtime.entry)||
         r103_arena_boss(s->runtime.entry));
    const int opening_owner=work&&work->room==0x100&&s->pending_ai_pc==0x230f20&&
        dependency==0x200&&half(p+0x2fe)==0x202&&half(p+0x640)==20&&!p[0x1650]&&
        !word(p+0x16c4)&&word(p+0x2f4)==0x00014200u&&!word(p+0x17a0)&&word(p+0x5f4)==1;
    const uint8_t *opening_record=p+0x3b0;
    const int opening_pair=opening_owner&&half(p+0x3ae)==1&&opening_record[0]==0x58&&
        opening_record[1]==2&&word(opening_record+4)==UINT32_MAX&&!opening_record[8]&&opening_record[9]==1;
    const uint8_t *linked_record=NULL;
    const int linked_effect=registered_linked_turn_effect(s,p,&linked_record);
    const int formation_pair=s->pending_ai_pc==0x230f20&&(r100_at2_formation(work,p)||opening_pair||linked_effect);
    const int recoil_landing=s->pending_ai_pc==0x24f638&&p[0x2f6]==3&&!p[0x2f7]&&
        ((word(p+0x17b4)==80&&gh_enemy203_is_r104_entry(&s->runtime.entry->request,work->room))||
         (half(p+0x3ae)==1&&recoil_ground_sample(s)&&
          (word(p+0x17b4)==80||gh_actor_motion_bound_md2_exhaustion(s->runtime.motion)||
           (word(p+0x17b4)==5&&gh_actor_motion_bound_em00_recoil(s->runtime.motion)))));
    const int r200_melee=work->room==0x200&&dependency==0x21a&&!half(p+0x640)&&
        s->pending_ai_pc==0x21a538&&word(p+0x2f4)==0x00011500u&&s->reaction_resource_offset==0x114c;
    const int side_evade=s->pending_ai_pc==0x214de0&&s->enemy&&r101_arena_em0f(s->enemy)&&
        p[0x2f6]==1&&p[0x2f7]==1;
    const int em0f_grab_dust=s->pending_ai_pc==0x234d30&&s->enemy&&r101_arena_em0f(s->enemy)&&
        p[0x2f6]==1&&!p[0x2f7];
    const unsigned r200_stamp=half(p+0x640);
    const int r200_em00_trail=dependency==0x200&&r200_stamp==2&&!p[0x1650];
    const int r200_trail=work->room==0x200&&
        ((dependency==0x201&&(r200_stamp==6||r200_stamp==7))||r200_em00_trail)&&
        gh_enemy201_is_r200_entry(&s->runtime.entry->request,work->room)&&
        s->pending_ai_pc==0x21a538&&word(p+0x2f4)==0x00011500u&&s->reaction_resource_offset==0x144;
    /* Same original EM02 sequence consumer as R100/R102. The actual R200
     * queue carries CORE58:2D/mode0/partFF/flags3 on the published owner. */
    const int r200_em02=s->pending_ai_pc==0x21a538&&dependency==0x202&&
        word(p+0x2f4)==0x00011500u&&
        gh_enemy_entry_model_is_r200(&s->runtime.entry->initialize.model.model);
    const uint8_t *registered_sequence_record=NULL;
    const int registered_sequence=registered_attack_sequence(s,&registered_sequence_record);
    const int om307_fall_root=r100_om307_fall_root_effect(s,p);
#ifdef GH_NATIVE_STARTUP_QA
    if(!om307_fall_root&&s->pending_ai_pc==0x255eb0&&work->room==0x100&&half(p+0x640)==19){
        const gh_enemy_entry *owner=s->runtime.entry;
        const gh_object_view *resource=&owner->resource;
        const gh_actor_motion *motion=s->runtime.motion;
        const gh_actor_model *model=motion->b.model;
        const int row_known=resource->bytes&&resource->size>=0x638;
        const size_t sequence=motion->sequence_offset;
        const uint8_t *seq=resource->bytes&&sequence<=resource->size&&
            resource->size-sequence>=0x20?resource->bytes+sequence:NULL;
        const size_t offset=seq?half(seq+0x14):0;
        const uint8_t *record=seq&&offset<=resource->size-sequence&&
            resource->size-sequence-offset>=12?seq+offset:NULL;
        fprintf(stderr,"QA_R100_A01_ROOT_PREFLIGHT {\"state_cursor\":%u,\"body_cursor\":%u,"
            "\"pending_pc\":%u,\"move_stage\":%u,\"canonical_enemy\":%u,\"canonical_motion\":%u,"
            "\"published\":%u,\"request_kind\":%u,\"request_dependency\":%u,\"request_stamp\":%u,\"request_appearance\":%u,"
            "\"view_size\":%zu,\"raw_vtable\":%u,\"typed_vtable\":%u,\"kind\":%u,\"dependency\":%u,"
            "\"state\":%u,\"appearance\":%u,\"home\":%u,\"hp\":%u,\"last_damage\":%u,"
            "\"resource_kind\":%u,\"resource_file_kind\":%u,\"resource_state\":%u,\"resource_size\":%zu,"
            "\"file_extent\":%zu,\"file_extent_known\":%u,\"binding_bytes\":%zu,\"motion_size\":%zu,"
            "\"resource_matches_binding\":%u,\"resource_matches_motion\":%u,\"bound\":%u,\"complete\":%u,\"sequence_valid\":%u,"
            "\"active_motion_offset\":%zu,\"active_sequence_offset\":%zu,\"row_known\":%u,\"raw630\":%u,\"raw634\":%u,"
            "\"model_present\":%u,\"model_is_owner\":%u,\"native_model_same\":%u,\"root_same\":%u,"
            "\"root_size\":%zu,\"binding_work_same\":%u,\"model_work_same\":%u,"
            "\"seq_known\":%u,\"seq_magic\":%u,\"effect_format\":%u,\"source_count\":%u,\"source_offset\":%zu,"
            "\"record_known\":%u,\"record_mode\":%u,\"record_frame\":%u,\"record_bank\":%u,\"record_index\":%u,\"record_part\":%u,\"record_flags\":%u,"
            "\"queue_count\":%u,\"queue_bank\":%u,\"queue_index\":%u,\"queue_mode\":%u,\"queue_part\":%u,\"queue_flags\":%u}\n",
            s->state1_phase,s->substate67_stage,s->pending_ai_pc,s->stage,
            s->enemy&&owner==&s->enemy->entry,s->enemy&&motion==&s->enemy->motion.motion,
            owner->published,owner->request.object_kind,owner->request.dependency_kind,owner->request.entry_number,owner->request.appearance,
            owner->object.view.size,word(p+0x214),owner->object.view.original_vtable214,half(p+0x2fe),word(p+0x564),
            word(p+0x2f4),p[0x1650],word(p+0x16c4),half(p+0x54a),word(p+0x17b4),
            resource->kind,resource->file_kind,resource->state,resource->size,
            resource->file_extent,resource->file_extent_known,motion->b.resource_bytes,motion->motion.size,
            motion->b.resource==resource->bytes,motion->motion.bytes==resource->bytes,
            motion->bound,motion->complete,motion->sequence_valid,motion->motion.offset,motion->sequence_offset,
            row_known,row_known?word(resource->bytes+0x630):0,row_known?word(resource->bytes+0x634):0,
            model!=NULL,model==&owner->initialize.model.model,model&&model->native_identity==model,
            model&&model->root.bytes==p,model?model->root.size:0,motion->b.work==work,model&&model->work==work,
            seq!=NULL,seq?word(seq):0,seq?seq[0x1c]:0,seq?half(seq+0x16):0,offset,
            record!=NULL,record?word(record):0,record?half(record+4):0,record?record[7]:0,
            record?record[8]:0,record?record[9]:0,record?record[10]:0,
            half(p+0x3ae),p[0x3b0],p[0x3b1],word(p+0x3b4),p[0x3b8],p[0x3b9]);
    }
#endif
    const uint8_t *transform_root=transform_root_record(s,p);
    const int explicit_root=transform_root||landing||balcony_landing||formation_pair||flank_impact||flank_recover||recoil_landing||side_evade||em0f_grab_dust||om307_fall_root;
#ifdef GH_NATIVE_STARTUP_QA
    if(work->room==0x100&&dependency==0x203&&half(p+0x640)==11&&
       s->pending_ai_pc==0x21a538&&half(p+0x3ae)){
        const gh_enemy_entry *owner=s->runtime.entry;
        const gh_object_view *resource=&owner->resource;
        const gh_actor_motion *motion=s->runtime.motion;
        const gh_actor_model *model=&owner->initialize.model.model;
        const size_t extent=resource->file_extent_known&&resource->file_extent<=resource->size?
            resource->file_extent:0;
        const size_t seq=motion->sequence_offset;
        const uint8_t *header=resource->bytes&&seq<=extent&&extent-seq>=0x20?resource->bytes+seq:NULL;
        const size_t offset=header?half(header+0x14):0;
        const uint8_t *record=header&&offset<=extent-seq&&extent-seq-offset>=12?header+offset:NULL;
        fprintf(stderr,"QA_R100_STAMP11_EFFECT_ORIGIN {\"work_clock\":%u,\"canonical_enemy\":%u,"
            "\"canonical_motion\":%u,\"registered_model\":%u,\"published\":%u,\"handle\":%u,"
            "\"request\":[%u,%u,%u,%u,%u],\"state\":%u,\"home\":%u,\"resource_kind\":%u,"
            "\"extent\":%zu,\"binding_bytes\":%zu,\"resource_binding_same\":%u,\"resource_motion_same\":%u,"
            "\"model_binding_same\":%u,\"model_motion_owner_same\":%u,\"model_root_same\":%u,"
            "\"bound\":%u,\"complete\":%u,\"sequence_valid\":%u,\"motion_offset\":%zu,\"sequence_offset\":%zu,"
            "\"effect_format\":%u,\"effect_count\":%u,\"record_words\":[%u,%u,%u],\"queue_words\":[%u,%u,%u],\"row_matches\":[",
            word((const uint8_t *)work+0x210),s->enemy&&owner==&s->enemy->entry,
            s->enemy&&motion==&s->enemy->motion.motion,gh_enemy_entry_model_is_registered(model),owner->published,owner->handle,
            owner->request.object_kind,owner->request.dependency_kind,owner->request.dependency_flags,
            owner->request.entry_number,owner->request.appearance,word(p+0x2f4),word(p+0x16c4),resource->kind,
            extent,motion->b.resource_bytes,motion->b.resource==resource->bytes,motion->motion.bytes==resource->bytes,
            motion->b.model==model,model->motion_owner==motion,model->root.bytes==p,
            motion->bound,motion->complete,motion->sequence_valid,motion->motion.offset,seq,
            header?header[0x1c]:0,header?half(header+0x16):0,record?word(record):0,
            record?word(record+4):0,record?word(record+8):0,word(p+0x3b0),word(p+0x3b4),word(p+0x3b8));
        unsigned matches=0;
        for(size_t row=0;resource->bytes&&row<0x2000&&row<=extent&&extent-row>=12;row+=4){
            if(word(resource->bytes+row)!=motion->motion.offset)continue;
            for(unsigned delta=4;delta<=8;delta+=4)if(word(resource->bytes+row+delta)==seq)
                fprintf(stderr,"%s[%zu,%u]",matches++?",":"",row,delta);
        }
        fprintf(stderr,"]}\n");
    }
#endif
    const unsigned ranged_index=registered_devil_ranged_index(s);
    if(devil_ranged&&s->runtime.entry->transform_owner&&(!ranged_index||half(p+0x3ae)>1))
        return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    const int registered_devil_melee=registered_devil_attack_motion(s)||
        (devil_combo&&registered_devil_combo_motion(s,p));
    const int registered_devil_grab=s->pending_ai_pc==0x234d30&&registered_devil_grab_motion(s);
    if(s->pending_ai_pc==0x234d30&&!s->enemy&&(dependency==0x220||dependency==0x221)&&
       (s->runtime.entry->transform_owner||s->runtime.entry->request.flags==0x02000000u)&&
       !registered_devil_grab)return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    const int registered_devil_hold=s->pending_ai_pc==0x236c60&&registered_devil_grab_motion(s);
    if(s->pending_ai_pc==0x236c60&&!s->enemy&&(dependency==0x220||dependency==0x221)&&
       (s->runtime.entry->transform_owner||s->runtime.entry->request.flags==0x02000000u)&&!registered_devil_hold)
        return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!ranged_index&&!registered_devil_grab&&!registered_devil_hold&&!registered_devil_melee&&!canonical_escape&&!md2_record&&!timed_strike&&!charge&&!charge_records&&!em03_ranged&&!em03_approach&&!em03_combo&&!r104_melee&&!explicit_root&&!pincer_charge&&!flank_lunge&&
       !route&&!lunge&&!em0f_strike&&!wave4_short&&!wave4_escape&&!r101&&!r102&&!r102_em02&&!west_em02&&!r200_em02&&!registered_sequence&&!r102_em0a&&!story_escape&&!r200_melee&&!r200_trail&&
       !r105&&!arena&&!arena_boss_attack&&!paired_boss&&!arena_escape&&!formation&&!arena_slide&&!bound_slide&&!arena_em0a&&
       ((!devil&&!devil_grab&&!devil_hold&&!devil_ranged&&!devil_melee&&!devil_combo&&!escape&&!em0a&&(s->pending_ai_pc!=0x21a538||
       (dependency!=0x200&&(dependency!=0x203||half(p+0x640)!=19))))||work->room!=0x100))
        return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned count=half(p+0x3ae);
    const int default_sequence=s->pending_ai_pc==0x21a538&&
        s->runtime.entry->request.dependency_kind==0x200&&!s->runtime.entry->request.dependency_flags&&
        gh_enemy_entry_model_is_default_counter(&s->runtime.entry->initialize.model.model);
    /* A stale registration must not fall through to the room-only request. */
    if(count&&!registered_sequence&&(default_sequence||(s->pending_ai_pc==0x21a538&&r101_scenery_enemy(work,p))||
       (!linked_effect&&gh_effect_registered_r101_em27_short_owner(
           &s->runtime.entry->initialize.model.model,&s->runtime.entry->object.view))))
        return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    /* Actual EM20 SEQ127300 has no particle records. Its voice is consumed
     * separately; an unexpected nonempty queue remains unsupported. */
    if((registered_devil_grab||registered_devil_hold||devil_grab||devil_hold)&&count)return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    if(count>8)return stop(s,0x14fb48,GH_ACTOR_MOTION_BOUNDS);
    /* At 22D87C the phase can already be 16 while the two 1AE0
     * records are pending. Validate both before emitting the first. */
    if(flank_lunge&&p[0x2f6]==16){
        if(count!=2||s->death_effect_cursor>count)return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        for(unsigned i=0;i<2;i++){
            const uint8_t *entry=p+0x3b0+i*12;
            if(entry[0]!=0x58||entry[1]!=(i?0x4f:0x34)||word(entry+4)||
               entry[8]!=0xff||entry[9]!=(i?5u:7u))return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        }
    }
    if(charge_records&&(count>2||s->death_effect_cursor>count))
        return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    if((bound_slide||md2_record)&&count>1)return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    if(registered_sequence&&count&&(!registered_sequence_record||count!=1))
        return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_title_player_view *actor=&s->runtime.entry->object.view;
    gh_effect_create_call *call=&s->death_effect_create;
    gh_effect_create_bindings bindings=s->impact_bindings;
    bindings.model=&s->runtime.entry->initialize.model.model;
    const uint8_t *timed_record=NULL;
    if(count&&timed_strike){
        timed_record=gh_effect_registered_em0a_timed_record(bindings.model,actor);
        if(count!=1||!timed_record||s->runtime.motion!=bindings.model->motion_owner)
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    for(;s->death_effect_cursor<count;s->death_effect_cursor++){
        const uint8_t *entry=p+0x3b0+s->death_effect_cursor*12;
        const uint8_t flags=entry[9];
        const uint8_t *source=transform_root?transform_root:md2_record?md2_record:timed_record?timed_record:registered_sequence?
            registered_sequence_record:linked_effect?linked_record:slide_record;
        if(charge_records){
            const unsigned index=s->death_effect_cursor;
            source=charge_records+index*12;
            if(word(source)||half(source+4)!=1||source[7]!=0x58||
               source[8]!=(index?0x23:0x1b)||source[9]!=0xff||source[10]!=(index?7:5))
                return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(source&&(entry[0]!=source[7]||entry[1]!=source[8]||word(entry+4)!=word(source)||
           entry[8]!=source[9]||flags!=source[10]))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if((flags&4u)&&p[0x436])continue;
        const int32_t mode=(int32_t)word(entry+4);
        gh_effect_status status;
        uint32_t pc=0;
        if(flags&0x80u){
            unsigned slot=0;
            if(!bindings.storage.effects)return stop(s,0x306200,GH_ACTOR_MOTION_UNSUPPORTED);
            status=gh_game_effect_release_00306200(&bindings.storage,(flags&1u)?actor:NULL,mode,2,&pc,&slot);
            if(status)return stop(s,pc?pc:0x306200,status==GH_EFFECT_UNSUPPORTED?
                GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
            continue;
        }
        if(explicit_root){
            if(entry[0]!=0x58||entry[1]!=(transform_root?transform_root[8]:2)||mode!=-1||entry[8]||flags!=1u)
                return stop(s,0x306900,GH_ACTOR_MOTION_UNSUPPORTED);
        }else if(entry[8]!=0xff)return stop(s,0x306900,GH_ACTOR_MOTION_UNSUPPORTED);
        if(flags&8u){
            if(!r104_melee||s->pending_ai_pc!=0x232500||
               entry[0]!=0xa8||entry[1]!=3||mode!=-1||flags!=8u||
               !actor->alias_f0||!bindings.storage.effects)
                return stop(s,0x306838,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!call->active||call->complete){
                uint32_t location[3];
                memcpy(location,actor->alias_f0,sizeof(location));
                status=gh_effect_create_r104_em03_ground_00306838(call,location);
                if(status)return stop(s,0x306838,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            status=gh_game_effect_create_00306528(call,&bindings);
            if(status||!call->complete)return stop(s,call->frontier?call->frontier:0x306528,
                status==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
            continue;
        }
        if(r200_trail&&(entry[0]!=0x58||entry[1]!=0x2c||mode||flags!=3u))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(r200_melee&&(entry[0]!=0x58||entry[1]!=0x66||mode||flags!=7u))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(escape&&(entry[0]!=0x58||(entry[1]!=0x27&&entry[1]!=0x59)||mode||flags!=7u))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(arena_slide&&(entry[0]!=0x58||mode||flags!=5u||
           !((entry[1]==0x15&&p[0x2f6]==1)||(entry[1]==0x16&&p[0x2f6]==3)||
             (entry[1]==0x18&&p[0x2f6]==7))))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(pincer_charge&&(entry[0]!=0x58||entry[1]!=(s->pending_ai_pc==0x22c3f8?0x32:0x33)||
           mode||flags!=5u))return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(flank_lunge&&(entry[0]!=0x58||mode||
           !((entry[1]==0x34&&flags==7u)||(entry[1]==0x4f&&flags==5u))))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        const int em0a_strike=entry[1]==0x1e&&flags==7u;
        const int em0a_sweep=(r102_em0a||arena_em0a||md2_record)&&entry[1]==0x1d&&flags==3u;
        const int em0a_west_pair=west_em0a&&!p[0x2f4]&&p[0x2f5]==0x15&&p[0x2f6]==1&&
            !p[0x2f7]&&entry[1]==0x24&&flags==7u;
        if(em0a&&(entry[0]!=0x58||mode||(!em0a_strike&&!em0a_sweep&&!em0a_west_pair&&!timed_record)))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(charge&&(entry[0]!=0x58||entry[1]!=0x1a||mode||flags!=7u))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(em03_ranged&&(entry[0]!=0xa8||entry[1]!=0x14||mode||flags!=7u))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(em03_approach&&(entry[0]!=0xa8||entry[1]!=0xb||mode||flags!=5u))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(r104_melee){
            unsigned cue=0x1c;
            if(p[0x2f5]==0x21)cue=0x13;
            else if(s->reaction_resource_offset==0x1974){
                if(s->substate67_phase==4)cue=7;
                else if(s->substate67_phase==8)cue=9;
                else if(s->substate67_phase==12)cue=0xa;
            }
            else if(s->reaction_resource_offset==0x19d0&&s->substate67_phase==4)cue=0x1a;
            else if(s->reaction_resource_offset==0x19e0&&s->substate67_phase==4)cue=6;
            if(entry[0]!=0xa8||entry[1]!=cue||mode||flags!=7u)
                return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(em03_combo&&(entry[0]!=0xa8||(entry[1]!=2&&entry[1]!=8)||mode||flags!=7u))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(devil&&(entry[0]!=0x58||entry[1]!=0x3f||mode||flags!=7u))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(devil_combo){
            const unsigned phase=p[0x2f6];
            const unsigned row=phase==3?0:phase==5?1:2;
            if((phase!=3&&phase!=5&&phase!=7)||entry[0]!=0x58||
               (entry[1]!=0x35+row&&entry[1]!=0x49+row)||mode||flags!=(phase==5?3u:7u))
                return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if((wave4_short&&(entry[0]!=0x58||entry[1]!=0x2c||mode||flags!=3u))||
           (devil_ranged&&(entry[0]!=0x58||entry[1]<0x42||entry[1]>0x45||
             (ranged_index&&entry[1]!=ranged_index)||mode||flags!=5u))||
           (devil_melee&&(entry[0]!=0x58||entry[1]!=0x4e||mode||flags!=7u))||
           (route&&(entry[0]!=0x58||entry[1]!=0x5d||mode||flags!=5u))||
           (lunge&&(entry[0]!=0x58||entry[1]!=0x5f||mode||flags!=5u))||
           (em0f_strike&&(entry[0]!=0x58||entry[1]!=0x5c||mode||flags!=7u))||
           (arena_boss_attack&&(entry[0]!=0x58||
            (entry[1]!=0x2c&&entry[1]!=0x2b&&
             (!registered_sequence||(entry[1]!=0x5a&&entry[1]!=0x46)))||mode||flags!=3u))||
           (paired_boss&&(entry[0]!=0x58||mode||flags!=7u||
            (entry[1]!=0x50&&!(entry[1]==0x14&&count==1&&registered_arena_boss_owner(s,p)&&
              bound_recovery_row(s,0x1b30)&&completed_registered_motion_call(s,0,3,2u*p[0x17c3])&&
              s->runtime.motion->sequence_time==0.0f))))||
           ((r102_em02||arena_em03||west_em02||r200_em02)&&(entry[0]!=0x58||entry[1]!=0x2d||mode||flags!=3u)))
            return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!bindings.storage.effects)
            return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!call->active||call->complete){
            const gh_effect_create_request request={.bank=entry[0],.index=entry[1],
                .actor=(flags&1u)?actor:NULL,.mode=mode,.selector=-1};
            /* Original 14FB48 explicit part 0 takes 306900, with unit scale. */
            const gh_boot_work *sequence_work=charge||charge_records||(r105&&s->reaction_resource_offset==0x19c&&
                flags==3u&&request.bank==0x58&&request.index==0x46&&!mode)?work:NULL;
            status=transform_root?gh_effect_create_transform_part0_00306900(call,&request,bindings.model):
                explicit_root?gh_effect_create_enemy_death_part0_00306900(call,actor,mode):
                (street_ranged||street_combo||street_melee||registered_sequence||r200_em02||bound_slide||md2_record||timed_record||
                 ((charge||charge_records)&&gh_effect_registered_em0a_charge_owner(bindings.model,actor)))?gh_effect_create_actor_sequence_model_0014fb48(call,&request,
                    word(p+0x114),bindings.model):
                gh_effect_create_actor_sequence_in_room_0014fb48(call,&request,word(p+0x114),sequence_work);
            if(status){
                const gh_actor_motion *motion=s->runtime.motion;
                const gh_native_frontier_summary record={.guard="sequence_effect.begin",.function=__func__,
                    .file="game_enemy_move.c",.line=__LINE__,.stage=s->death_effect_cursor,.status=(unsigned)status,
                    .frontier=0x306528,.receiver=actor,.player=s->player,.receiver_handle=s->runtime.entry->handle,
                    .receiver_handle_known=s->runtime.entry->handle!=0,.work_known=1,.room=work->room,
                    .work_clock=word((const uint8_t *)work+0x210),.effect_call_known=1,
                    .effect_bank=request.bank,.effect_index=request.index,.effect_mode=(uint32_t)request.mode,
                    .effect_selector=request.selector,.effect_scale=word(p+0x114),.effect_part=entry[8],.effect_flags=flags,
                    .effect_record_words={word(entry),word(entry+4),word(entry+8)},
                    .effect_resource_bytes=motion->b.resource_bytes,.effect_motion_offset=motion->motion.offset,
                    .effect_sequence_offset=motion->sequence_offset,
                    .effect_registered_model=gh_enemy_entry_model_is_registered(bindings.model),
                    .effect_bound=motion->bound,.effect_complete=motion->complete,.effect_sequence_valid=motion->sequence_valid,
                    .effect_resource_same=motion->b.resource==s->runtime.entry->resource.bytes&&
                        motion->b.resource_bytes==s->runtime.entry->resource.file_extent};
                gh_native_frontier_emit(&record);
                return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
            }
        }
        status=gh_game_effect_create_00306528(call,&bindings);
        if(status||!call->complete)return stop(s,call->frontier?call->frontier:0x306528,
            status==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
    }
    return GH_ACTOR_MOTION_OK;
}

static int registered_twin_recovery(const gh_enemy202_move *,const uint8_t *);

static int r103_heavy_recoil_getup(const gh_enemy_actor *enemy,const uint8_t *p)
{
    const uint32_t power=word(p+0x17b4);
    return r103_arena_boss(&enemy->entry)&&positive_hp(p)&&
        (power==25||power==80)&&!p[0x2f7];
}

static int r104_heavy_recoil_getup(const gh_enemy_actor *enemy,const uint8_t *p)
{
    const uint32_t power=word(p+0x17b4);
    return enemy&&gh_enemy203_is_r104_entry(&enemy->entry.request,enemy->b.entry.work->room)&&
        /* 257948 uses the same selector even after a hit during the fall. */
        positive_hp(p)&&(power==80||power==24||power==12)&&!p[0x2f7]&&p[0x2f6]<=1;
}

static int r104_knockdown_motion(const uint8_t *p)
{
    /* A repeat Take can overwrite the last power while 253DE8's original
     * clip is already bound. Only power24 can start this recovered fall. */
    const uint32_t power = word(p+0x17b4);
    return (power==24 || (power==12 && p[0x2f6]==1)) && !p[0x2f7];
}

static int registered_em0a_charge_followup(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.entry->object.view.bytes!=p||
       s->runtime.motion!=&s->enemy->motion.motion||
       s->runtime.motion->b.model!=&s->enemy->entry.initialize.model.model)return 0;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *m=s->runtime.motion;
    if(entry->b.work->room==0x103){
        /* 23AA20 uses EM04's C20/C24 pair for the same variant-1
         * follow-up after either ordinary MD2 charge speed. */
        const gh_object_view *r=&entry->resource;
        if(!gh_effect_registered_em0a_charge_owner(m->b.model,&entry->object.view)||
           m->b.model->motion_owner!=m||m->b.work!=entry->b.work||
           m->b.resource!=r->bytes||m->b.resource_bytes!=r->file_extent||
           r->file_extent<0xc2c||m->motion.size!=r->file_extent||!m->complete||
           word(p+0x6ec)||p[0x17c3]||!positive_hp(p))return 0;
        if(word(p+0x2f4)==0x01006600u)return
            (m->motion.offset==word(r->bytes+0x95c)&&m->motion.bytes==r->bytes&&
             m->bound&&m->sequence_valid&&(m->sequence_offset==word(r->bytes+0x960)||
             m->sequence_offset==word(r->bytes+0x964)));
        return word(p+0x2f4)==0x01016600u&&bound_recovery_row(s,0xc20);
    }
    return entry->b.work->room==0x102&&half(p+0x640)==2&&p[0x1650]==5&&
        gh_actor_motion_registered_em0a_resource(&m->b);
}

static int bound_em0a_charge_followup(const gh_enemy202_move *s,const uint8_t *p)
{
    if(s->pending_ai_pc!=0x23a950||word(p+0x2f4)!=0x01016600u||
       !registered_em0a_charge_followup(s,p))return 0;
    const gh_actor_motion *motion=s->runtime.motion;
    return motion->b.model->motion_owner==motion&&motion->bound&&motion->complete&&motion->sequence_valid&&
        motion->motion.bytes==motion->b.resource&&motion->motion.size==motion->b.resource_bytes&&
        motion->b.resource_bytes>=0xc28&&motion->motion.offset==word(motion->b.resource+0xc20)&&
        motion->sequence_offset==word(motion->b.resource+0xc24);
}

static gh_actor_motion_status ground_sequence_0014fb48(gh_enemy202_move *s,const uint8_t *p)
{
    /* A transformed actor owns a registered entry but no ordinary enemy.
     * The fall can queue its root effect after switching to the flip. */
    if(!s->enemy)return gh_enemy_sequence_effects_0014fb48(s);
    const unsigned count=half(p+0x3ae);
    if(count>8)return stop(s,0x14fb48,GH_ACTOR_MOTION_BOUNDS);
    const int em0a_formation=s->pending_ai_pc==0x23a950&&word(p+0x564)==0x20a&&
        !half(p+0x640)&&p[0x1650]==3&&s->enemy->b.entry.work->room==0x100;
    const gh_boot_work *work=s->enemy->b.entry.work;
    const int opening_getup=work->room==0x100&&word(p+0x564)==0x200&&half(p+0x640)==20;
    /* Original EM02 row 368 has the part-zero CORE 58:02 at frame 28. */
    const int wave4_getup=r101_arena_em27(work,p)&&half(p+0x2f4)==0x0d01&&
        p[0x2f6]==1&&!p[0x2f7];
    const int getup=s->pending_ai_pc==0x257948&&
        (registered_em00_getup_part0(s,p)||opening_getup||wave4_getup||r102_em00_stamp11(work,p)||r102_em00_stamp7_grab(work,p)||r103_heavy_recoil_getup(s->enemy,p)||
         registered_twin_recovery(s,p)||registered_em0a_recovery_tail(s,p));
    const int r200_landing=work->room==0x200&&word(p+0x564)==0x21a&&!half(p+0x640)&&
        word(p+0x2f4)==0x02030801u;
    const int grenade=s->pending_ai_pc==0x254450&&r101_grenade_knockdown(s->enemy,p);
    const int blowaway=s->pending_ai_pc==0x254450&&
        (r102_gate_em0a(work,p)||r200_landing||grenade||r100_om307_landing_sequence(s,p)||
         registered_twin_radial_landing(s,p)||registered_em27_landing_sequence(s,p)||registered_em0a_recovery_tail(s,p));
    if(!(blowaway||em0a_formation||bound_em0a_charge_followup(s,p)||
         (s->dispatch_pc==0x25e600&&(s->pending_ai_pc==0x25e790||s->pending_ai_pc==0x25ed00))||
         (s->dispatch_pc==0x24c0f0&&(s->pending_ai_pc==0x253de8||getup||
           (s->pending_ai_pc==0x257948&&r103_arena_em00(&s->enemy->entry)))))||
       !s->impact_bindings.storage.effects)return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_effect_create_bindings bindings=s->impact_bindings;
    bindings.model=&s->enemy->entry.initialize.model.model;
    for(;s->death_effect_cursor<count;++s->death_effect_cursor){
        const uint8_t *record=p+0x3b0+s->death_effect_cursor*12;
        if((record[9]&4u)&&p[0x436])continue;
        const int trail=grenade&&record[0]==0x58&&record[1]==0x48&&record[8]==0xff&&
            record[9]==7&&!word(record+4);
        if(!trail&&(record[0]!=0x58||record[1]!=2||record[8]||record[9]!=1||
           word(record+4)!=UINT32_MAX))return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_effect_create_call *call=&s->death_effect_create;
        if(!call->active||call->complete){
            const gh_effect_create_request attached={.bank=0x58,.index=0x48,.mode=0,
                .selector=-1,.actor=&s->enemy->entry.object.view};
            gh_effect_status status=trail?gh_effect_create_actor_sequence_0014fb48(call,&attached,word(p+0x114)):
                gh_effect_create_enemy_death_part0_00306900(call,&s->enemy->entry.object.view,-1);
            if(status)return stop(s,0x306900,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
        if(status||!call->complete)return stop(s,call->frontier?call->frontier:0x306528,
            status==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
    }
    return GH_ACTOR_MOTION_OK;
}

static int registered_devil_wait(const gh_enemy202_move *,const uint8_t *);
static int registered_transform_fade(const gh_enemy202_move *,const uint8_t *);
static int registered_devil_front_motion(const gh_enemy202_move *);
static int registered_devil_counter_motion(const gh_enemy202_move *);

/* 24C378 resumes Move at 2097E0 after both 24F638 and 2508D8.
 * SEQ8 belongs to the clip just sampled. Landing or flipping can
 * already have changed the actor's destination and mirror. */
static int recoil_ground_sample(const gh_enemy202_move *s)
{
    if(s->dispatch_pc!=0x24c0f0||(s->pending_ai_pc!=0x24f638&&s->pending_ai_pc!=0x2508d8)||
       !s->enemy||(s->substate67_stage!=9&&s->substate67_stage!=11))return 0;
    const gh_actor_motion *m=s->runtime.motion;
    const gh_enemy_entry *e=s->runtime.entry;
    if(!m||!e||m->b.model!=&e->initialize.model.model||
       !gh_enemy_entry_model_has_registered_resource(m->b.model)||invalid_registered_motion_witness(s)||
       (m->flags!=0&&m->flags!=2))return 0;
    if(s->pending_ai_pc==0x2508d8)
        return completed_registered_motion_call(s,0,3,m->flags)&&
            (bound_recovery_row(s,0x584)||bound_recovery_row(s,0x5a8)||
             bound_recovery_row(s,0x578)||bound_recovery_row(s,0x59c));
    if(!completed_registered_motion_call(s,0,5,m->flags))return 0;
    return bound_recovery_row(s,0x560)||bound_recovery_row(s,0x568)||
        bound_recovery_row(s,0xa10)||bound_recovery_row(s,0xa18)||bound_recovery_row(s,0xa20);
}

static int ground_pitch_caller(const gh_enemy202_move *s,const uint8_t *p)
{
    /* Extra actors have their own published entry and scene bindings. Only
     * the ordinary actor path owns the gh_enemy_actor used by its profiles. */
    /* 209B28 also evaluates the released C1's retained flags after 25F1F0. */
    if(!s->enemy&&s->dispatch_pc==0x25e600&&s->pending_ai_pc==0x25f1f0)
        return s->wait_resource.owner&&registered_transform_fade(s,p);
    if(!s->enemy)
        return s->dispatch_pc==0x24c0f0&&s->wait_resource.owner&&
            ((s->pending_ai_pc==0x257e90&&registered_devil_wait(s,p)&&
              bound_recovery_row(s,s->reaction_resource_offset))||registered_devil_front_motion(s)||
             registered_devil_recoil_motion(s)||(s->pending_ai_pc==0x259a88&&registered_transform_flip(s,p)));
    const gh_boot_work *work=s->runtime.entry->b.work;
    const int counter_motion=s->pending_ai_pc==0x25bcc0||s->pending_ai_pc==0x257948;
    const int opening_counter=work&&counter_motion&&work->room==0x100&&
        word(p+0x564)==0x200&&half(p+0x640)==20;
    const int arena_counter=counter_motion&&r103_arena_em00(s->runtime.entry);
    /* The final counter sample commits the fall or getup before the terrain tail. */
    const unsigned state=half(p+0x2f4);
    const int counter_tail=s->pending_ai_pc==0x25bcc0&&
        (p[0x2f7]==1||(!p[0x2f7]&&(state==0x0d01||state==0x1401||(state==0x0202&&!positive_hp(p)))));
    /* Original shared26EB20 receives the completed25BCC0 caller even
     * after its sample changed the live AI state. Authenticate the acquired
     * own-resource528/530 C1, not a room/stamp or later mutable selector. */
    const gh_object_view *counter_resource=s->runtime.entry?&s->runtime.entry->resource:NULL;
    const int canonical_counter=counter_tail&&(registered_em00_escape_counter_motion(s)||exchanged_escape_motion(s))&&
        counter_resource->source.owner&&!gh_game_objects_validate_source(counter_resource->source.owner,
            &counter_resource->source,counter_resource->bytes,counter_resource->file_extent);
    const int story_counter=(r102_em00_stamp11(work,p)||r102_em00_stamp3(work,p)||r102_em00_stamp7_grab(work,p))&&
        (counter_tail||s->pending_ai_pc==0x257948);
    const int getup_pitch=s->enemy&&s->pending_ai_pc==0x257948&&
        (registered_em00_getup_motion(s)||r103_heavy_recoil_getup(s->enemy,p)||r104_heavy_recoil_getup(s->enemy,p)||
         registered_em0a_recovery_tail(s,p)||registered_em00_wall_getup(s,p));
    const int wave4_getup=((s->pending_ai_pc==0x257948&&state==0x0d01)||
        (s->pending_ai_pc==0x259a88&&state==0x1401))&&p[0x2f6]==1&&!p[0x2f7];
    const int wave4_counter=(counter_tail||wave4_getup)&&r101_arena_em27(work,p);
    const int west_counter=counter_tail&&r100_west_short_grab(work,p);
    const int card_counter=(counter_tail||wave4_getup)&&gh_effect_registered_r101_em27_short_owner(
        &s->runtime.entry->initialize.model.model,&s->runtime.entry->object.view);
    const int twin=(s->pending_ai_pc==0x259a88||s->pending_ai_pc==0x257948)&&registered_twin_recovery(s,p);
    const int arena_flip=s->pending_ai_pc==0x259a88&&(arena_md2_flip(s,p,1)||registered_rise_flip_owner(s,p));
    const int counter=s->dispatch_pc==0x24c0f0&&(opening_counter||arena_counter||story_counter||wave4_counter||west_counter||card_counter||getup_pitch||canonical_counter||arena_flip);
    const int em0a_formation=s->pending_ai_pc==0x23a950&&word(p+0x564)==0x20a&&
        !half(p+0x640)&&p[0x1650]==3&&work->room==0x100;
    const int em0f_grab_pitch=s->pending_ai_pc==0x234d30&&s->enemy&&r101_arena_em0f(s->enemy);
    const int blast_fall=s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x254450&&
        s->enemy&&(r101_grenade_knockdown(s->enemy,p)||
        (r101_arena_em0f(s->enemy)&&state==0x0102&&!p[0x2f6]&&!p[0x2f7]&&
         !positive_hp(p)&&word(p+0x17b4)==50));
    const int em0a_fall=s->dispatch_pc==0x24c0f0&&(r102_gate_em0a(work,p)||registered_em0a_recovery_tail(s,p))&&
        (s->pending_ai_pc==0x254450||s->pending_ai_pc==0x257948);
    const int arena_slide=(s->pending_ai_pc==0x2236e8||
        (s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x257948))&&
        r103_arena_em0a(s->runtime.entry);
    const uint8_t *slide_record=NULL;
    const int bound_slide=em0a_slide_sequence(s,p,&slide_record);
    const int catapult_landing=s->dispatch_pc==0x24c0f0&&work&&work->room==0x200&&
        word(p+0x564)==0x21a&&!half(p+0x640)&&
        ((s->pending_ai_pc==0x254450&&((state==0x0801&&p[0x2f6]==3&&p[0x2f7]==2)||
           (state==0x0d01&&!p[0x2f6]&&!p[0x2f7])))||
         (s->pending_ai_pc==0x257948&&state==0x0d01&&p[0x2f6]==1&&!p[0x2f7]));
    const int north_wall=s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x2508d8&&p[0x2f6]==5&&
        registered_north_wall_motion(s,p);
    const int landed_wave=s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x259548&&
        half(p+0x3ac)==0x208&&gh_actor_motion_bound_landed_wave(s->runtime.motion);
    return registered_twin_radial_landing(s,p)||landed_wave||north_wall||recoil_ground_sample(s)||r100_om307_landing_sequence(s,p)||registered_em27_landing_sequence(s,p)||catapult_landing||counter||twin||em0a_formation||
        bound_em0a_charge_followup(s,p)||em0a_fall||blast_fall||em0f_grab_pitch||arena_slide||bound_slide||
        (s->dispatch_pc==0x25e600&&(s->pending_ai_pc==0x25e790||s->pending_ai_pc==0x25ed00||
                                   s->pending_ai_pc==0x25f1f0))||
        (s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x253de8);
}

static gh_actor_motion_status death_ground_pitch_0026eb20(gh_enemy202_move *s,uint8_t *p)
{
    if(!ground_pitch_caller(s,p))return stop(s,0x26eb20,GH_ACTOR_MOTION_UNSUPPORTED);
    float matrix[16];
    memcpy(matrix,p+0x80,sizeof(matrix));
    for(;s->death_ground_cursor<2;++s->death_ground_cursor){
        const unsigned i=s->death_ground_cursor;
        const float local[3]={0,0,i?-.25f:.25f};
        float *point=s->death_ground[i];
        if(gh_scene_at_apply_world_001508d8(matrix,local,point))
            return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
        float hit_point[4]={0,0,0,1};
        /* Actual 2DB6D0 initializes both endpoints to VF0. It never copies
         * the input position into either endpoint; only a miss reads its Y. */
        gh_scene_ray_request ray={.from={0,-49,0,1},.to={0,0,0,1},
            .mask=2,.segmented=1,.hit_position=hit_point};
        int hit=0;
        uint32_t pc=0;
        if(gh_scene_ray_query_00131e10(s->runtime.bindings->actors,&ray,&hit,&pc))
            return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
        if(hit==1)point[1]=hit_point[1];
    }
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x26eb20,GH_ACTOR_MOTION_CALLEE);
    const float dx=sub(s->death_ground[0][0],s->death_ground[1][0]);
    const float dz=sub(s->death_ground[0][2],s->death_ground[1][2]);
    const float dy=sub(s->death_ground[0][1],s->death_ground[1][1]);
    volatile float distance=sqrtf(add(mul(dx,dx),mul(dz,dz)));
    if(fesetenv(&env)||!isfinite(distance)||!isfinite(dy))
        return stop(s,0x1f7e80,GH_ACTOR_MOTION_UNSUPPORTED);
    float angle;
    uint32_t pc=0;
    if(gh_game_angle_001f8180(dy,distance,&angle,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x26eb20,GH_ACTOR_MOTION_CALLEE);
    const float pitch=mul(mul(number(word(p+0x1708)),.9f),mul(-angle,.1f));
    if(fesetenv(&env)||!isfinite(pitch))return stop(s,0x26eb20,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x1708,ordered_abs(pitch)<.01f?0:bits(pitch));
    if(ordered_abs(pitch)>=.01f)put(p+0x100,bits(pitch));
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status advance_body_finish(gh_enemy202_move *s,uint8_t *p)
{
    if(s->substate67_stage==8){
        int update=0;
        uint32_t flags=word(p+0x16d0);
        if(!(half(p+0x3ac)&4u)&&!(flags&0x20u)){
            gh_actor_motion_status status=camera_update_gate(s,p,&update);
            if(status)return status;
        }
        if(!update||(flags&0x38000u))put(p+0x258,word(p+0x258)|0x80000000u);
        s->substate67_stage=9;
    }
    if(s->substate67_stage==9){
        int special=half(p+0x2f4)==0x0202;
        if(!special&&half(p+0x3ae)){
            gh_actor_motion_status status=(s->dispatch_pc==0x25e600||s->pending_ai_pc==0x253de8||
                s->pending_ai_pc==0x257948||s->pending_ai_pc==0x23a950||s->pending_ai_pc==0x254450)?
                ground_sequence_0014fb48(s,p):gh_enemy_sequence_effects_0014fb48(s);
            if(status)return status;
        }
        uint32_t flags=word(p+0x250)&~2u;
        if(!special&&!(word(p+0x16d0)&0x08000000u)){
            float alpha=number(word(p+0x24c));
            if(!isfinite(alpha))return stop(s,0x20999c,GH_ACTOR_MOTION_UNSUPPORTED);
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x20999c,GH_ACTOR_MOTION_CALLEE);
            int fade_out=p[0x1868]&&(word(p+0x16d0)&0x8000u)&&number(word(p+0x618))>900;
            float next=fade_out?sub(alpha>1?1:alpha,0.1f):add(alpha,0.1f);
            if(fesetenv(&env)||!isfinite(next))
                return stop(s,0x20999c,GH_ACTOR_MOTION_UNSUPPORTED);
            if(fade_out){
                if(next>0.15f)flags|=16u;
                else{flags=(flags|2u)&~16u;next=0;}
            }else if(next>=1){flags&=~16u;next=1;}
            else flags|=16u;
            put(p+0x24c,bits(next));
        }
        if(p[0x623])flags|=2u;
        put(p+0x250,flags);
        s->substate67_stage=10;
    }
    if(s->substate67_stage==10){
        if(p[0x1868]&&(word(p+0x16d0)&0x8000u)){
            int update;
            gh_actor_motion_status status=camera_update_gate(s,p,&update);
            if(status)return status;
            /* 209A78 tests the camera before the pose on this path. */
            s->pose_camera_prechecked=1;
            s->substate67_stage=(!update||number(word(p+0x24c))<=0)?18:12;
        }else{
            uint32_t dependency=word(p+0x564);
            gh_actor_model *model=&s->runtime.entry->initialize.model.model;
            const gh_actor_part *parts[2]={NULL,NULL};
            for(unsigned i=0;i<2;i++)
                if(p[0x2b4]>i+1&&gh_actor_model_part_at(model,i+1,&parts[i]))
                    return stop(s,0x26a3d8,GH_ACTOR_MOTION_UNSUPPORTED);
            float roll=number(word(p+0x16fc));
            if(!isfinite(roll))return stop(s,0x26a508,GH_ACTOR_MOTION_UNSUPPORTED);
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x26a508,GH_ACTOR_MOTION_CALLEE);
            const float decay=dependency==0x223||dependency==0x275||dependency==0x276?-0.6f:0.6f;
            float next=mul(roll,decay);
            if(fesetenv(&env)||!isfinite(next))
                return stop(s,0x26a508,GH_ACTOR_MOTION_UNSUPPORTED);
            for(unsigned i=0;i<2;i++)if(parts[i]){
                uint8_t *part=parts[i]->bytes;
                put(part+0x150,roll==0?0:bits(roll));
                uint32_t flags=word(part+0x154);
                put(part+0x154,roll==0?flags&~0x800u:flags|0x800u);
            }
            put(p+0x16fc,ordered_abs(next)<=0.017453292f?0:bits(next));
            s->substate67_stage=11;
        }
    }
    if(s->substate67_stage==11){
        /* These two original texture updates return for the other dependencies. */
        const uint32_t dependency=word(p+0x564);
        if(dependency==0x251)return stop(s,0x26a558,GH_ACTOR_MOTION_UNSUPPORTED);
        if(dependency==0x265)return stop(s,0x273f98,GH_ACTOR_MOTION_UNSUPPORTED);
        if(half(p+0x3ac)&8u){
            gh_actor_motion_status status=death_ground_pitch_0026eb20(s,p);
            if(status)return status;
        }else{
            float roll=number(word(p+0x1708));
            if(!isfinite(roll))return stop(s,0x26eb20,GH_ACTOR_MOTION_UNSUPPORTED);
            /* In the actual flag-clear branch the desired angle is zero. */
            put(p+0x1708,0);
        }
        s->substate67_stage=12;
    }
    const gh_enemy_move_actor *actor=&s->runtime;
    gh_actor_model *model=&actor->entry->initialize.model.model;
    if(s->substate67_stage==12){
        gh_actor_motion_status status=adjust_ground_pose_00275668(s,p);
        if(status)return status;
        s->substate67_stage=s->pose_camera_prechecked?14:13;
    }
    if(s->substate67_stage==13){
        /* 209B38 follows 275668. A paused camera must not repeat the pose. */
        int update;
        gh_actor_motion_status status=camera_update_gate(s,p,&update);
        if(status)return status;
        s->substate67_stage=(!update&&p[0x1868])?18:14;
    }
    if(s->substate67_stage==14){
        if(gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE))
            return stop(s,model->frontier?model->frontier:0x149eb8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=15;
    }
    if(s->substate67_stage==15){
        gh_motion_solve_bindings b={.model=model,.work=actor->entry->b.work,.actors=actor->bindings->actors,
            .ray=actor->bindings->ray,.context=actor->bindings->ray_context,.ik_globals=actor->bindings->ik,.atan_coeff=actor->bindings->atan_coeff};
        uint32_t pc=0;
        gh_actor_motion_status status=gh_actor_motion_solve_00152a20(&s->post_solve,&b,
            GH_STATIC_BINARY32_REFERENCE,&pc);
        if(status)return stop(s,pc?pc:0x152a20,status);
        s->substate67_stage=16;
    }
    if(s->substate67_stage==16){
        if(gh_actor_finish_model_resume_0014a038(&s->post_finish,model,GH_STATIC_BINARY32_REFERENCE))
            return stop(s,model->frontier?model->frontier:0x14a038,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=17;
    }
    return advance_post_pose(s,p);
}

static gh_actor_motion_status r200_enemy_hazard_00274150(gh_enemy202_move *s,uint8_t *p,float *duration)
{
    if(*duration>0)return GH_ACTOR_MOTION_OK;
    float origin[3];
    uint32_t values[3],frontier=0;
    int hit;
    if(!s->scene_jump_at||!position(&s->enemy->entry.object.view,origin)||
       gh_scene_at_damage_region_002c2490(s->scene_jump_at,origin,values,&hit,&frontier))
        return stop(s,frontier?frontier:0x2c2490,GH_ACTOR_MOTION_UNSUPPORTED);
    if(hit){
        memcpy(p+0x6c0,values,sizeof(values));
        *duration=300.0f;
        put(p+0x1734,bits(*duration));
    }
    return GH_ACTOR_MOTION_OK;
}

static int r101_arena_em27(const gh_boot_work *work,const uint8_t *actor)
{
    const unsigned stamp=half(actor+0x640);
    return work->room==0x101&&word(actor+0x564)==0x227&&
        half(actor+0x2fe)==0x202&&actor[0x1650]==6&&(stamp==0x1e||stamp==0x26);
}

static int registered_scenery_6b_recovery(const gh_enemy202_move *,const uint8_t *,
    const gh_enemy_weapon_init *,const gh_om_object *);

static int registered_motion(const gh_enemy_move_actor *);
static int registered_exchanged_pickup_owner(const gh_enemy202_move *,const uint8_t *);
static int same_wait_resource(const gh_enemy202_move *,const gh_enemy_entry *);
static int r102_armed_em27(const gh_enemy_actor *,const uint8_t *);
static int registered_em27_strong_front(const gh_enemy202_move *,const uint8_t *);
static int registered_unarmed_em00_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_unarmed16_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_em27_attack_sample(const gh_enemy202_move *,const uint8_t *);
static int registered_gate_unarmed(const gh_enemy202_move *,const uint8_t *);
static int registered_gate_actor(const gh_enemy202_move *,const uint8_t *);
static int registered_exchanged_grab_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_default_grab_motion(const gh_enemy202_move *);
static int registered_released_triangle_reaction(const gh_enemy202_move *,const uint8_t *);

static int runtime_motion_invocation(const gh_enemy202_move *s,uint32_t start,unsigned blend,
    uint16_t flags,int require_sequence,int release_previous)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    if(!entry||!motion||!registered_motion(&s->runtime))return 0;
    const gh_object_view *resource=&entry->resource;
    const gh_actor_motion_invocation *call=&motion->original_call;
    return motion->bound&&motion->complete&&motion->b.model->motion_owner==motion&&(!require_sequence||motion->sequence_valid)&&
        resource->file_extent_known&&resource->file_extent<=resource->size&&
        motion->motion.bytes==resource->bytes&&motion->motion.size==resource->file_extent&&
        motion->b.resource_bytes==resource->file_extent&&call->complete&&
        call->model==motion->b.model&&call->work==entry->b.work&&
        call->resource==resource->bytes&&call->resource_bytes==resource->file_extent&&
        call->motion_offset==motion->motion.offset&&call->candidate_offset==motion->sequence_offset&&
        call->start_frame_bits==start&&motion->start_frame_bits==start&&
        call->blend_frames==blend&&motion->blend_frames==blend&&
        call->flags==motion->flags&&call->flags==flags&&!!call->release_previous==release_previous;
}

static int registered_motion_invocation(const gh_enemy202_move *s,uint32_t start,unsigned blend,
    uint16_t flags,int require_sequence,int release_previous)
{
    return s->enemy&&s->runtime.entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
        runtime_motion_invocation(s,start,blend,flags,require_sequence,release_previous);
}

static int completed_registered_motion_call(const gh_enemy202_move *s,uint32_t start,unsigned blend,uint16_t flags)
{ return registered_motion_invocation(s,start,blend,flags,1,1); }

static int registered_md1_evade_exit(const gh_enemy202_move *,const uint8_t *);
/* 215924 or 262AA8 can already have changed the destination and mirror
 * when 215C60 calls the selector. Authenticate the issued EC/F0 instead. */
static int completed_default_evade(const gh_enemy202_move *s)
{
    const gh_actor_motion_invocation *call=&s->runtime.motion->original_call;
    return (!call->start_frame_bits||call->start_frame_bits==0x40a00000u)&&
        (call->flags==0x40||call->flags==0x42)&&
        completed_registered_motion_call(s,call->start_frame_bits,3,call->flags)&&bound_recovery_row(s,0xec);
}

/* 43DD80[27] selects 24D12C. 24D3FC starts at 0 or 10. The
 * countdown at +608 changes on the following steps. */
static int r105_rear_square_call(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!s->runtime.motion||!s->runtime.entry||!registered_motion(&s->runtime)||
    !gh_enemy_entry_model_is_r105_em27(s->runtime.motion->b.model)||
    !bound_recovery_row(s,0x540)||!gh_enemy_entry_has_exchange_item(s->runtime.entry)||word(p+0x6ec)||
    half(p+0x2f4)!=1||(p[0x2f6]!=2&&p[0x2f6]!=3)||p[0x2f7]||!positive_hp(p))return 0;
 const gh_actor_motion_invocation *call=&s->runtime.motion->original_call;
 const unsigned power=word(p+0x17b4);
 return (power==3||power==4||power==6)&&word(p+0x17ac)==half(p+0x54a)+power&&
    (!call->start_frame_bits||call->start_frame_bits==0x41200000u)&&
    (call->flags==0x40||call->flags==0x42)&&
    completed_registered_motion_call(s,call->start_frame_bits,2,call->flags);
}

/* Original24E72C selects540/544 for227, then24E980 calls2A8578.
 * A later selector can change mode/variant/mirror before this invocation
 * returns; authenticate its durable wrapper contract instead. */
static int registered_em27_triangle_rear_call(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!s->runtime.entry||!s->runtime.motion)return 0;
 const gh_actor_motion *motion=s->runtime.motion;
 const gh_object_view *resource=&s->runtime.entry->resource;
 return s->pending_ai_pc==0x24da80&&
    (registered_em27_resource_owner(s,p)||registered_balcony_unarmed(s,p))&&
    resource->file_extent>=0x548&&motion->motion.offset==word(resource->bytes+0x540)&&
    motion->sequence_offset==word(resource->bytes+0x544)&&
    (motion->original_call.flags==0x40u||motion->original_call.flags==0x42u)&&
    completed_registered_motion_call(s,0,2,motion->original_call.flags);
}

/* 21F878 and 23109C both clamp this non-looping motion before selecting.
 * +41C names the sample and +430 the (possibly fractional-step) endpoint. */
static int card_attack_ended(const gh_actor_motion *m,const uint8_t *p,unsigned frames,unsigned flags)
{
    const float last=(float)(frames-1);
    return p[0x436]==1&&!m->step_stage&&!m->sequence_stage&&!m->sequence_pending&&
        m->motion.frames==frames&&word(p+0x430)==bits(last)&&
        m->sequence_time<=last&&m->sequence_time>last-m->step_dt&&
        word(p+0x41c)==bits(m->sequence_time)&&half(p+0x3ac)==flags;
}

/* At entry 258D80 consumes the retained hit. The source can leave
 * before the response ends, so resume from the issued row. */
static int r101_slide_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    if(!s->enemy||entry!=&s->enemy->entry||!entry->b.work||
       entry->b.work->room!=0x101||p[0x17c3]>1)return 0;
    const int md2=gh_enemy_entry_model_is_r101_slide_owner(&entry->initialize.model.model);
    return half(p+0x2f4)==0x1101&&word(p+0x17b4)==10&&positive_hp(p)&&
        !p[0x2f7]&&word(p+0x17ac)==half(p+0x54a)+10u&&(md2||registered_gate_unarmed(s,p))&&
        (!p[0x2f6]?gh_enemy_registered_body_collateral_take(s->enemy):
         (p[0x2f6]==1&&completed_registered_motion_call(s,0,3,p[0x17c3]?2:0)&&
          (md2?(bound_recovery_row(s,0xaf4)||bound_recovery_row(s,0xafc)):
           (bound_recovery_row(s,0x5f8)||bound_recovery_row(s,0x600)))));
}

/* 2147AC rechecks the rank even if 2705D8 cleared the turn.
 * The model still holds the last sample issued by 214298. */
static int ended_em27_turn(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->pending_ai_pc==0x214298&&s->substate67_stage==59&&
        !word(p+0x2f4)&&p[0x17c3]<=1&&
        completed_registered_motion_call(s,0,5,2u*p[0x17c3])&&
        (bound_recovery_row(s,0xdc)||bound_recovery_row(s,0xe4))&&card_attack_ended(s->runtime.motion,p,11,0);
}

/* 157C18 wraps a looping clip to the excess beyond its last sample.
 * The sequence still reports the pre-wrap sample. */
static int stride_wrapped(const gh_actor_motion *m,const uint8_t *p,unsigned frames)
{
    const float last=(float)(frames-1),next=number(word(p+0x430));
    return (m->motion.flags&1)&&m->motion.frames==frames&&p[0x436]&&
        !m->step_stage&&!m->sequence_stage&&!m->sequence_pending&&
        m->sequence_time<=last&&m->sequence_time>last-m->step_dt&&
        next>0&&next<=m->step_dt&&word(p+0x41c)==bits(m->sequence_time)&&!half(p+0x3ac);
}

/* The movement functions can call 2705D8 and then 262AA8 in one
 * update. The first choice clears 2F4, but does not replace the C1.
 * Verify the same owner and row on both sides of that choice. */
enum { PARTNER_CHOOSE=242 };
static int registered_linked_partner(const gh_enemy202_move *,const uint8_t *,int);

/* TXE0 keeps the unarmed MD0 owner and initial appearance. Validate
 * the model and resource against the original registered placement. */
static int registered_em27_default_placement(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy||!s->runtime.entry||!s->runtime.motion||s->runtime.motion!=&s->enemy->motion.motion||
       !registered_em27_resource_owner(s,p)||word(p+0x6ec)||gh_enemy_timers_held_weapon(&s->enemy->timers)||
       gh_enemy_timers_room_weapon(&s->enemy->timers))return 0;
    const uint32_t pc=s->pending_ai_pc;
    const int north_variant=(pc==0x2147d0||(pc==0x214298&&s->substate67_stage==56&&word(p+0x16c4)==6))&&
        s->runtime.entry->b.work&&s->runtime.entry->b.work->room==0x101&&
        gh_enemy_entry_has_exchange_item(s->runtime.entry);
    if(p[0x2f7]>(unsigned)(pc==0x213ea8||pc==0x214de0||pc==0x23afd8||north_variant))return 0;
    return !word(p+0x6f0)&&!word(p+0x708)&&positive_hp(p)&&p[0x17c3]<=1&&
        gh_enemy_entry_model_is_placed_em27(s->runtime.motion->b.model);
}

/* The 24E498, 215C60 and 23B3D0 selectors retain the published
 * 207D90 item across the same northern placement's combat loop. */
static int registered_north_exchange(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->runtime.entry&&s->runtime.entry->b.work&&s->runtime.entry->b.work->room==0x101&&
        registered_em27_default_placement(s,p)&&gh_enemy_entry_has_exchange_item(s->runtime.entry);
}

static int exchanged_stride_return(const gh_enemy202_move *s,const uint8_t *p)
{
    const unsigned stage=s->substate67_stage;
    const uint32_t action=word(p+0x2f4);
    if((s->pending_ai_pc!=0x2130c8&&s->pending_ai_pc!=0x213710&&
        s->pending_ai_pc!=0x213ea8&&s->pending_ai_pc!=0x2147d0)||
       p[0x17c3]>1||p[0x1864]>1||
       !(registered_balcony_unarmed(s,p)||registered_em27_default_placement(s,p)||
         (s->pending_ai_pc==0x2130c8&&registered_gate_unarmed(s,p))||
         ((s->pending_ai_pc==0x213ea8||s->pending_ai_pc==0x2147d0)&&registered_gate_actor(s,p)))||
       !completed_registered_motion_call(s,0,10,2u*p[0x17c3]))return 0;
    switch(s->pending_ai_pc){
    case 0x2130c8:
        /* ATTACK calls 262AA8 at 188, CHOOSE calls 2705D8 at 190. */
        return (stage==190||(stage==188&&(registered_north_exchange(s,p)||registered_gate_unarmed(s,p))))&&
            action==0x10500&&bound_recovery_row(s,0xb0);
    case 0x213710:
        /* 213E48 still selects when 213C74 was skipped at long range.
         * If both execute, the earlier call can already have set idle. */
        return ((stage==78&&action==0x10600)||(stage==79&&(!action||action==0x10600)))&&
            bound_recovery_row(s,0xc0);
    case 0x213ea8:
        if(!bound_recovery_row(s,0xb8))return 0;
        if(!action)return (stage==207||stage==209)&&stride_wrapped(s->runtime.motion,p,70);
        return (action==0x10700||action==0x1010700)&&
            ((stage==209&&registered_em27_default_placement(s,p))||
             (stage==203&&stride_wrapped(s->runtime.motion,p,70))||
             (stage==207&&!p[0x2f7]&&number(word(p+0x618))>9.0f));
    case 0x2147d0:
        /* 214D10 asks 262AA8 on each eligible sample, before
         * the sidestep wraps and 2705D8 can clear the action. */
        if(stage==109&&half(p+0x2f4)==0x900&&p[0x2f6]==1&&p[0x2f7]<=1&&
           registered_north_exchange(s,p)&&s->runtime.motion->motion.frames==83)
            return bound_recovery_row(s,gh_enemy_sidestep_row(0x227,p[0x2f7]^p[0x17c3],0))&&
                completed_interval_sample(s->runtime.motion,p,0);
        if(!stride_wrapped(s->runtime.motion,p,83))return 0;
        if(!action)return stage==109&&(bound_recovery_row(s,0xcc)||bound_recovery_row(s,0xd4));
        return stage==106&&half(p+0x2f4)==0x900&&p[0x2f6]==1&&p[0x2f7]<=1&&
            bound_recovery_row(s,gh_enemy_sidestep_row(0x227,p[0x2f7]^p[0x17c3],0));
    default:return 0;
    }
}

/* 211C08 uses 98 at rest and B0 when turning. 20FBB8 uses the
 * same initial row, with a different blend. A stale entry call
 * cannot stand in for an idle update at 262AA8. */
static int registered_em27_default_idle(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->pending_ai_pc==0x211c08&&!half(p+0x2f4)&&registered_em27_default_placement(s,p)&&
        completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
        /* 211C08 writes the next phase before 262AA8. Phase two
         * still owns 98, and a completed turn returning to zero owns B0. */
        (((p[0x2f6]==1||p[0x2f6]==2)&&bound_recovery_row(s,0x98))||
         ((!p[0x2f6]||p[0x2f6]==3)&&bound_recovery_row(s,0xb0)));
}

/* 213794 starts C0/C4 with the selected mirror and a ten-frame
 * blend. The near path can change mode at stage 78 before calling
 * 262AA8 at 79. The running clip still owns the later decision. */
static int registered_em27_default_approach(const gh_enemy202_move *s,const uint8_t *p)
{
    if(s->pending_ai_pc!=0x213710||!registered_em27_default_placement(s,p))return 0;
    if(word(p+0x2f4)==0x600&&(!s->substate67_stage||s->substate67_stage==72))return 1;
    if(word(p+0x2f4)!=0x10600&&!(word(p+0x2f4)==0x600&&s->substate67_stage==73))return 0;
    return completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&bound_recovery_row(s,0xc0);
}

static int registered_home_002112f0(const gh_enemy202_move *,const uint8_t *);

static gh_actor_motion_status choose_after_substate_002705d8(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_boot_work *work=enemy->b.entry.work;
    if(word(p+0x738))return stop(s,0x1d0408,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t dependency=word(p+0x564);
    const int r200=gh_enemy201_is_r200_entry(&enemy->entry.request,work->room);
    const int r101_box=r101_scenery_enemy(work,p)&&
        ((p[0x2f4]==1&&(p[0x2f5]==0x11||(!p[0x2f5]&&p[0x2f6]==1)))||(p[0x2f4]==0&&
        ((p[0x2f5]==1&&p[0x2f6]==2)||(p[0x2f5]==9&&p[0x2f6]==1)||
         p[0x2f5]==5||p[0x2f5]==6)));
    const int r101_scenery_6b=registered_scenery_6b_recovery(s,p,
        gh_enemy_timers_held_weapon(&enemy->timers),gh_enemy_timers_room_weapon(&enemy->timers));
    const int r101_gate_guard=r101_gate_exchanged_enemy(work,p)&&
        !p[0x2f4]&&((p[0x2f5]==1&&p[0x2f6]==2)||
        ((p[0x2f5]==6||p[0x2f5]==0x6b)&&p[0x2f6]==1));
    const uint16_t mode=half(p+0x2f4);
    const int r101_em0f_return=r101_arena_em0f(enemy)&&
        ((!p[0x2f7]&&((mode==0x7500&&p[0x2f6]==3)||
          ((mode==0x0500||mode==0x0600||mode==0x0900||mode==0x1500||mode==0x4b00||mode==0x6c00||mode==0x0001)&&p[0x2f6]==1)||
          (mode==0x6300&&p[0x2f6]==7)))||
         (mode==0x0800&&!p[0x2f6]&&p[0x2f7]==1&&
          s->pending_ai_pc==0x218c48&&word(p+0x16c4)==7)||
         (mode==0x0800&&p[0x2f6]==1&&(!p[0x2f7]||
          (p[0x2f7]==1&&word(p+0x16c4)==7)))||
         ((mode==0x0900||mode==0x0a00)&&p[0x2f6]==1&&p[0x2f7]==1)||
         (mode==0x3400&&p[0x2f6]==1&&p[0x2f7]<=1)||
         (mode==0x1300&&p[0x2f6]==1&&p[0x2f7]<=1&&word(p+0x16c4)==7));
    const int r101_em27_return=r101_arena_em27(work,p)&&
        ((mode==0x7500&&p[0x2f6]==3)||
         ((mode==0x0500||mode==0x0600||mode==0x0700||mode==0x0800||mode==0x0900||
           mode==0x1500||mode==0x1600||mode==0x4b00||mode==0x4d00||mode==0x6c00||mode==0x0001||mode==0x0d01||mode==0x1401||
           (mode==0x0101&&word(p+0x17b4)==5))&&p[0x2f6]==1))&&
         (!p[0x2f7]||((mode==0x0700||mode==0x0800||mode==0x0900)&&p[0x2f7]==1));
    /* Original214298 calls this common selector for runtime227 as well.
     * Its zero-pending default branch is already implemented below; retain
     * unsupported pending reactions and auxiliary-object release boundaries. */
    const int registered_turn_return=dependency==0x227&&
        s->pending_ai_pc==0x214298&&mode==0x0800&&p[0x2f6]==1&&p[0x2f7]<=1&&
        registered_motion(&s->runtime)&&!p[0x1864];
    const gh_actor_motion *return_motion=s->runtime.motion;
    const int balcony_return=s->pending_ai_pc==0x240fa0&&word(p+0x2f4)==0x37600&&
        r103_balcony_actor(&enemy->entry,p)&&p[0x17c3]<=1&&
        registered_motion_invocation(s,0,3,2u*p[0x17c3],1,0)&&bound_recovery_row(s,0x10c)&&
        card_attack_ended(return_motion,p,16,0);
    const gh_object_view *return_resource=&enemy->entry.resource;
    int registered_short_return=0;
    if(s->pending_ai_pc==0x21a538&&word(p+0x2f4)==0x00011500u&&p[0x1864]<=1&&
       (gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view)||
        gh_enemy_entry_model_is_placed_em27(&enemy->entry.initialize.model.model)||
        registered_gate_unarmed(s,p)||r103_balcony_actor(&enemy->entry,p))){
        const uint8_t *record=NULL;
        /* 21F8B8 consumes the ended 6B8/6C0 call, independently of its frame-one EST. */
        if(return_motion&&return_resource->file_extent>=0x6c4&&
           return_motion->motion.offset==word(return_resource->bytes+0x6b8))
            registered_short_return=s->substate67_stage==166&&s->state71_exit&&
                return_motion==&enemy->motion.motion&&return_motion->b.model==&enemy->entry.initialize.model.model&&
                return_motion->b.model->motion_owner==return_motion&&card_attack_ended(return_motion,p,176,0xd0)&&
                gh_effect_registered_em27_long_source(return_motion->b.model,&enemy->entry.object.view);
        else if(return_motion&&(r103_balcony_actor(&enemy->entry,p)||registered_gate_unarmed(s,p)||
                gh_effect_r101_em27_attack_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view))){
            const gh_em27_short_attack *r=gh_em27_short_pair(return_motion->b.resource,
                return_motion->b.resource_bytes,return_motion->motion.offset,return_motion->sequence_offset,NULL);
            registered_short_return=r&&s->substate67_stage==166&&s->state71_exit&&
                registered_em27_attack_sample(s,p)&&card_attack_ended(return_motion,p,r->frames,r->end_flags);
        }
        else registered_short_return=registered_attack_sequence(s,&record);
    }
    /* 2310AC follows only a nonzero 157C18 return. Runtime 227 uses the
     * default 1B8/1BC pair and the 445E20 selector table's 2709E0 path. */
    const int linked_turn_return=s->pending_ai_pc==0x230f20&&s->substate67_stage==233&&
        word(p+0x2f4)==0x00014200u&&p[0x1864]<=1&&
        (gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view)||
         ((registered_gate_unarmed(s,p)||registered_balcony_unarmed(s,p))&&positive_hp(p)&&p[0x17c3]<=1&&
          return_motion->b.model->motion_owner==return_motion&&completed_interval_sample(return_motion,p,6)))&&
        completed_registered_motion_call(s,0,5,p[0x17c3]?2u:0u)&&bound_recovery_row(s,0x1b8)&&
        card_attack_ended(return_motion,p,61,0x10);
    /* Retain the actual completed original invocation across frame resets. */
    const int balcony_square_return=s->pending_ai_pc==0x24c3c8&&mode==1&&s->state1_phase==13&&
        registered_balcony_unarmed(s,p)&&(word(p+0x17b4)==3||word(p+0x17b4)==4||word(p+0x17b4)==6)&&
        word(p+0x17ac)==half(p+0x54a)+word(p+0x17b4)&&
        (bound_recovery_row(s,0x2d0)||bound_recovery_row(s,0x2d8))&&card_attack_ended(return_motion,p,11,0);
    const int registered_reaction_return=(balcony_square_return||
        (s->pending_ai_pc==0x24da80&&mode==0x0101&&s->state1_phase==13))&&
        p[0x2f6]==1&&!p[0x2f7]&&p[0x1864]<=1&&
        completed_registered_motion_call(s,0,2,p[0x17c3]?2u:0u);
    const int registered_counter_return=s->pending_ai_pc==0x23afd8&&s->substate67_stage==109&&
        mode==0x6900&&p[0x2f6]==3&&p[0x2f7]<=1&&p[0x1864]<=1&&
        completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u);
    const int registered_evade_return=s->pending_ai_pc==0x214de0&&s->substate67_stage==245&&
        p[0x1864]<=1&&(registered_md1_evade_exit(s,p)||(dependency==0x227&&
        ((enemy->entry.request.object_kind==0x202&&return_resource->kind==0x202)||
         registered_balcony_unarmed(s,p))&&completed_default_evade(s)));
    /* Original2357D4 returns the ended default4B call to this same selector. */
    const int registered_grab_attempt_return=s->pending_ai_pc==0x234d30&&s->substate67_stage==174&&
        mode==0x4b00&&p[0x2f6]==1&&!p[0x2f7]&&p[0x1864]<=1&&dependency==0x227&&
        ((enemy->entry.request.object_kind==0x202&&return_resource->kind==0x202&&
          completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u))||
         (r103_balcony_actor(&enemy->entry,p)&&registered_exchanged_grab_owner(s,p)&&
          registered_default_grab_motion(s)));
    const int registered_hold_return=s->pending_ai_pc==0x236190&&mode==0x4d00&&
        p[0x2f6]==1&&!p[0x2f7]&&p[0x1864]<=1&&registered_motion(&s->runtime)&&
        (gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view)||
         registered_exchanged_grab_owner(s,p))&&
        return_resource->file_extent>=0x520&&
        return_motion->motion.offset==word(return_resource->bytes+0x518)&&
        return_motion->sequence_valid&&return_motion->sequence_offset==word(return_resource->bytes+0x51c);
    const int registered_rear_return=s->pending_ai_pc==0x24c3c8&&mode==1&&
        p[0x2f6]==3&&!p[0x2f7]&&p[0x1864]<=1&&word(p+0x17b4)==3&&
        registered_motion(&s->runtime)&&gh_effect_registered_r101_em27_short_owner(
            &enemy->entry.initialize.model.model,&enemy->entry.object.view)&&
        return_resource->file_extent>=0x548&&
        return_motion->motion.offset==word(return_resource->bytes+0x540)&&
        return_motion->sequence_valid&&return_motion->sequence_offset==word(return_resource->bytes+0x544);
    const int registered_triangle_rear_return=s->state1_phase==34&&p[0x1864]<=1&&
        registered_em27_triangle_rear_call(s,p);
    const int registered_unarmed_return=s->pending_ai_pc==0x21fd50&&s->substate67_stage==205&&mode==0x1600&&
        p[0x2f6]==1&&registered_unarmed16_owner(s,p)&&p[0x1864]<=1&&
        return_motion->motion.offset==word(return_resource->bytes+0x138)&&
        (return_motion->sequence_offset==word(return_resource->bytes+0x13c)||
         return_motion->sequence_offset==word(return_resource->bytes+0x140))&&
        (return_motion->original_call.flags==0||return_motion->original_call.flags==2)&&
        completed_registered_motion_call(s,0,10,return_motion->original_call.flags);
    const int registered_armed_return=s->pending_ai_pc==0x21fd50&&s->substate67_stage==212&&
        mode==0x1600&&p[0x2f6]==7&&!p[0x2f7]&&r102_armed_em27(enemy,p)&&p[0x1864]<=1&&
        return_resource->file_extent>=0x4e8&&return_motion->motion.offset==word(return_resource->bytes+0x4e0)&&
        return_motion->sequence_offset==word(return_resource->bytes+0x4e4)&&
        gh_registered_em27_room363_attack_motion(&enemy->entry.initialize.model.model);
    /* 2141EC can choose after the same frame's ended-motion choice has
     * committed idle. Retain the original B8/BC owner across both calls. */
    const int registered_chase_return=s->pending_ai_pc==0x213ea8&&
        ((mode==0x0700&&p[0x2f6]==1&&p[0x1864]<=1&&
          (p[0x2f7]==1||(!p[0x2f7]&&
           (s->substate67_stage==203||(s->substate67_stage==207&&number(word(p+0x618))>9.0f))&&
           completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u))))||
         (!word(p+0x2f4)&&!p[0x1864]&&s->substate67_stage==207))&&registered_motion(&s->runtime)&&
        gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,&enemy->entry.object.view)&&
        return_resource->file_extent>=0xc0&&return_motion->sequence_valid&&
        return_motion->motion.offset==word(return_resource->bytes+0xb8)&&
        return_motion->sequence_offset==word(return_resource->bytes+0xbc);
    const int registered_getup_return=(dependency==0x227||dependency==0x203)&&s->pending_ai_pc==0x257948&&
        mode==0x0d01&&p[0x2f6]==1&&p[0x1864]<=1&&registered_em00_getup_owner(s,p);
    const int registered_flip_return=s->pending_ai_pc==0x259a88&&mode==0x1401&&
        p[0x2f6]==1&&!p[0x2f7]&&p[0x1864]<=1&&
        dependency==0x227&&((enemy->entry.request.object_kind==0x202&&return_resource->kind==0x202)||
         (registered_balcony_unarmed(s,p)&&registered_rise_flip_owner(s,p)))&&
        completed_registered_motion_call(s,0,3,p[0x17c3]?2u:0u);
    const int registered_pickup_return=registered_exchanged_pickup_owner(s,p)&&
        p[0x2f6]==1&&!p[0x2f7]&&p[0x1864]<=1&&return_resource->file_extent>=0x490&&
        ((s->pending_ai_pc==0x218c48&&mode==0x1300&&
          completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u)&&
          return_motion->motion.offset==word(return_resource->bytes+0xc0)&&
          return_motion->sequence_offset==word(return_resource->bytes+0xc8))||
         (s->pending_ai_pc==0x23f970&&mode==0x7300&&
          completed_registered_motion_call(s,0,3,p[0x17c3]?2u:0u)&&
          return_motion->motion.offset==word(return_resource->bytes+0x488)&&
          return_motion->sequence_offset==word(return_resource->bytes+0x48c)));
    /* 2141EC may choose again after 214184 already returned the actor to idle. */
    const int r101_em27_run_tail=r101_arena_em27(work,p)&&s->pending_ai_pc==0x213ea8&&
        !mode&&!p[0x2f6]&&!p[0x2f7]&&number(word(p+0x618))>9.0f;
    /* 20FBB8 resolves the appearance-zero draw before calling 2705D8.
     * At stage 93 the entry 98/9C still owns the actor. Retrying here
     * must not repeat the draw or substitute the later 414 exit. */
    const int exchanged_entry=dependency==0x227&&s->pending_ai_pc==0x20fbb8&&
        s->substate67_stage==93&&word(p+0x2f4)==0x20100u&&registered_em27_default_placement(s,p)&&
        completed_registered_motion_call(s,0,0,2u*p[0x17c3])&&bound_recovery_row(s,0x98);
    /* 2112F0 can reach 2705D8 after the periodic path check and
     * its single draw. The 98/9C home idle is still bound here. */
    const int street_home=dependency==0x227&&s->pending_ai_pc==0x2112f0&&
        s->substate67_stage==91&&word(p+0x2f4)==0x10300&&
        (registered_north_exchange(s,p)||registered_gate_unarmed(s,p))&&registered_home_002112f0(s,p);
    if(dependency!=0x200&&dependency!=0x202&&dependency!=0x203&&dependency!=0x20a&&!r101_em0f_return&&
        !r101_em27_run_tail&&!exchanged_entry&&!street_home&&!linked_turn_return&&
        !(dependency==0x227&&s->pending_ai_pc==0x2311a8&&s->substate67_stage==PARTNER_CHOOSE&&
          word(p+0x2f4)==0x16500&&registered_linked_partner(s,p,0))&&
        !(s->pending_ai_pc==0x2580b8&&p[0x2f6]==9&&registered_card_stun_motion(s,p))&&
        !(s->pending_ai_pc==0x2557f8&&p[0x2f6]==3&&p[0x436]==1&&p[0x1864]<=1&&
          gh_actor_motion_bound_card_air(return_motion)&&!return_motion->step_stage&&
          !return_motion->sequence_stage&&!return_motion->sequence_pending)&&
        !r101_em27_return&&!registered_armed_return&&!registered_turn_return&&!registered_unarmed_return&&!registered_short_return&&!registered_rear_return&&
        !(s->pending_ai_pc==0x24c3c8&&p[0x2f6]==3&&p[0x1864]<=1&&r105_rear_square_call(s,p))&&!registered_triangle_rear_return&&!registered_hold_return&&!registered_flip_return&&!registered_getup_return&&!registered_chase_return&&!registered_reaction_return&&!registered_counter_return&&!registered_evade_return&&!registered_grab_attempt_return&&!registered_pickup_return&&
        !(s->pending_ai_pc==0x23c620&&mode==0x6c00&&p[0x2f6]==1&&
          registered_unarmed16_owner(s,p)&&p[0x1864]<=1)&&
        !(r101_arena_em27(work,p)&&s->pending_ai_pc==0x214de0&&!p[0x2f4])&&
        !balcony_return&&!exchanged_stride_return(s,p)&&!r103_arena_boss(&enemy->entry)&&!r101_box&&!r101_scenery_6b&&!r101_gate_guard&&
        !(s->pending_ai_pc==0x258d80&&s->state1_phase==12&&p[0x2f6]==1&&r101_slide_reaction(s,p)&&
          return_motion->motion.frames&&card_attack_ended(return_motion,p,return_motion->motion.frames,0))&&!r102_route_runner(work,p)&&!r105_exchanged_enemy(work,p)&&
        !r102_east_em27(work,p)&&!gh_enemy203_is_r104_entry(&enemy->entry.request,work->room)&&!r200)
        return stop(s,0x2705d8,GH_ACTOR_MOTION_UNSUPPORTED);
    float escape=number(word(p+0x16c0)),override=number(word(p+0x1734));
    if(!isfinite(escape)||!isfinite(override))return stop(s,0x27069c,GH_ACTOR_MOTION_UNSUPPORTED);
    unsigned next;
    if(escape>0)next=0x13;
    else{
        if(r200){
            gh_actor_motion_status status=r200_enemy_hazard_00274150(s,p,&override);
            if(status)return status;
        }else if(work->room==0x200||work->room==0x204)
            return stop(s,0x274150,GH_ACTOR_MOTION_UNSUPPORTED);
        if(override>0)next=0x89;
        else{
            if(work->room==0x700)return stop(s,0x274e98,GH_ACTOR_MOTION_UNSUPPORTED);
            uint8_t pending=p[0x1864];
            if(pending){
                unsigned heat=heat_category(s);
                if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
                if(heat>=3){
                    uint32_t draw;
                    if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(draw&1u)pending=0;
                }
                if(word(p+0x16ec)||number(word(p+0x760))>number(0x3fc90fdb))pending=0;
            }
            uint16_t player_mode=half(s->player->bytes+0x2f4);
            p[0x1864]=0;
            if(pending&&player_mode!=0x501&&player_mode!=0x601)next=0x6c;
            else{
                float actor[3],target[3],turn;
                uint32_t pc=0;
                memcpy(target,p+0x16a0,12);
                if(!position(&enemy->entry.object.view,actor)||
                    gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                        number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                next=turn>number(0x3fc90fdb)?8:0;
                if(next==8)put(p+0x16d4,word(p+0x16d4)|1u);
            }
        }
    }
    p[0x2f4]=0;p[0x2f5]=(uint8_t)next;p[0x2f6]=0;p[0x2f7]=0;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status advance_fade_opacity(gh_enemy202_move *s,uint8_t *p,int state_zero)
{
    const gh_enemy_move_actor *actor=&s->runtime;
    const uint8_t next=state_zero?38:7;
    uint32_t pc=0;
    if(s->substate67_stage==5){
        if(state_zero&&(word(p+0x16d0)&0x08008000u)){
            s->substate67_stage=number(word(p+0x618))<400?37:next;
        }else{
            float duration=number(word(p+0x1704));
            if(!isfinite(duration))return stop(s,0x26ea50,GH_ACTOR_MOTION_UNSUPPORTED);
            if(duration>0){
                fenv_t env;
                if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x26ea50,GH_ACTOR_MOTION_CALLEE);
                float remaining=sub(duration,0.02f),alpha=sub(1,remaining);
                if(fesetenv(&env)||!isfinite(alpha))return stop(s,0x26ea50,GH_ACTOR_MOTION_UNSUPPORTED);
                if(gh_collision_solid_set_enabled_001351d8(actor->bindings->solids,&actor->entry->object.view,0,&pc))
                    return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x1704,bits(remaining));put(p+0x24c,bits(alpha>=1?1:alpha));
                uint32_t flags=word(p+0x250);
                put(p+0x250,alpha>=1?flags&~16u:flags|16u);
                s->substate67_stage=next;
            }else s->substate67_stage=37;
        }
    }
    if(s->substate67_stage==37){
        if(s->opacity&&(s->opacity->init!=actor->entry->b.init||
            s->opacity->current_player!=s->player))return GH_ACTOR_MOTION_ARGUMENT;
        if(gh_game_object_opacity_002a87e8(&actor->entry->object.view,NULL,actor->entry->b.work,
            s->opacity,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x2a87e8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=next;
    }
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status advance_after_mode_handler(gh_enemy202_move *,uint8_t *);

static gh_actor_motion_status advance_state0_tail(gh_enemy202_move *s,uint8_t *p)
{
    const gh_actor_motion_status status=advance_fade_opacity(s,p,1);
    if(status)return status;
    if(s->substate67_stage==38){
        p[0x1866]=0;
        p[0x1867]=0;
        s->substate67_stage=6;
    }
    if(s->substate67_stage==6){
        uint32_t counter=word(p+0x5b4);
        if(counter&&counter<=INT32_MAX){
            float timer=number(word(p+0x5b8)),rate=number(word(p+0x5a8));
            if(!isfinite(timer)||!isfinite(rate))return stop(s,0x28ed90,GH_ACTOR_MOTION_UNSUPPORTED);
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x28ed90,GH_ACTOR_MOTION_CALLEE);
            float remaining=sub(timer,rate);
            if(fesetenv(&env)||!isfinite(remaining))
                return stop(s,0x28ed90,GH_ACTOR_MOTION_UNSUPPORTED);
            if(remaining<=0){counter=counter>30?counter-30:0;remaining=90;}
            put(p+0x5b4,counter);
            put(p+0x5b8,bits(remaining));
        }
        s->substate67_stage=7;
    }
    return advance_after_mode_handler(s,p);
}

/* 2097E0 resumes the enclosing Move after its mode handler has returned. */
static gh_actor_motion_status advance_after_mode_handler(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_move_actor *actor=&s->runtime;
    uint32_t pc=0;
    if(s->substate67_stage==7){
        gh_hitarea_object *body=&actor->hitareas->units[0];
        gh_title_player_view *owner=NULL;
        const int retired_body=s->dispatch_pc==0x25e600&&s->pending_ai_pc==0x25f1f0&&
            p[0x2f6]==4&&(word(p+0x250)&0x80000000u)&&!actor->hitareas->created[0]&&!word(p+0x698);
        if(!retired_body&&(!actor->hitareas->created[0]||gh_hitarea_object_actor(body,&owner)||
           (!body->fallback&&owner!=&actor->entry->object.view)))
            return stop(s,0x1fd610,GH_ACTOR_MOTION_UNSUPPORTED);
        /* 312708 has cleared the original body pointer before Move resumes. */
        if(!retired_body&&!body->fallback){
            float body_timer=number(word(p+0x1770));
            if(!isfinite(body_timer))return stop(s,0x2097e0,GH_ACTOR_MOTION_UNSUPPORTED);
            for(;s->post_body_index<2;s->post_body_index++){
                int16_t index=(int16_t)half(p+0x69c+s->post_body_index*4);
                if(gh_hitarea_object_set_node_active_001fd610(body,index,body_timer==0,&pc))
                    return stop(s,pc?pc:0x1fd610,GH_ACTOR_MOTION_UNSUPPORTED);
            }
        }
        uint32_t timer=word(p+0x16f8);
        if(timer){
            put(p+0x16f8,timer-1);
            put(p+0x16d0,word(p+0x16d0)|0x1000u);
        }
        s->substate67_stage=8;
    }
    return advance_body_finish(s,p);
}

static gh_actor_motion_status advance_substate67(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    if(!s->substate67_stage){
        s->substate67_phase=p[0x2f6];
        switch(s->substate67_phase){
        case 0:
            p[0x1864]=0;
            s->substate67_stage=1;
            break;
        case 2:
        case 4:
            s->substate67_stage=1;
            break;
        case 1:
        case 5:
            s->substate67_stage=2;
            break;
        case 3:
            s->substate67_stage=33;
            break;
        default:
            s->substate67_stage=5;
            break;
        }
    }
    if(s->substate67_stage==1){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&enemy->entry.resource;
            size_t offset=s->substate67_phase==4?0xc10:0xc08;
            if(!resource->bytes||!resource->file_extent_known||
                resource->file_extent<offset+8||resource->file_extent>resource->size)
                return stop(s,0x23ab18,GH_ACTOR_MOTION_BOUNDS);
            uint16_t flags=p[0x17c3]?2:0;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+offset),word(resource->bytes+offset+4),
                0,10,flags,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(s->substate67_phase==0)put(p+0x16d0,(word(p+0x16d0)|0x8000u)&~2u);
        if(s->substate67_phase==2)put(p+0x5f0,1);
        ++p[0x2f6];
        s->substate67_phase=p[0x2f6];
        s->substate67_stage=s->substate67_phase==3?33:2;
    }
    if(s->substate67_stage==33){
        put(p+0x16d0,word(p+0x16d0)|0x400000u);
        int maximum=(int16_t)half(p+0x548),hp=(int16_t)half(p+0x54a)+1;
        put_half(p+0x54a,(uint16_t)(hp<maximum?hp:maximum));
        uint32_t frame=word((const uint8_t*)enemy->b.entry.work+0x210);
        if(((frame^word(p+0x17d0))&7u)==0){
            if(!position(s->player,s->path_target))return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x16d4,word(p+0x16d4)&~0x08000000u);
            s->route=(gh_enemy_route_call){0};
            s->substate67_stage=34;
        }else s->substate67_stage=35;
    }
    if(s->substate67_stage==34){
        float actor[3];
        if(!position(&enemy->entry.object.view,actor))return stop(s,0x2a74e0,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=route_clear_002a74e0(s,p,actor);
        if(status)return status;
        s->pending_ai_pc=0x23aad0;
        if(number(word(p+0x510))<8){
            put(p+0x5f0,0);
            put(p+0x16d0,(word(p+0x16d0)&~0x8000u)|2u);
        }
        s->substate67_stage=35;
    }
    if(s->substate67_stage==35){
        if(word(p+0x16ec))p[0x2f6]=4;
        s->substate67_stage=2;
    }
    uint32_t pc=0;
    if(s->substate67_stage==2){
        put(p+0x16d0,word(p+0x16d0)|0x400000u);
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(s->substate67_phase==3){
            if(ended&&!word(p+0x5f0))p[0x2f6]=4;
            s->substate67_stage=3;
        }else if(ended){
            if(s->substate67_phase==5)s->substate67_stage=36;
            else{++p[0x2f6];s->substate67_stage=5;}
        }else s->substate67_stage=3;
    }
    if(s->substate67_stage==36){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    if(s->substate67_stage==3){
        if(gh_player_root_rotation_0014f9f0(&enemy->entry.object.view,enemy->b.entry.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=4;
    }
    if(s->substate67_stage==4){
        if(gh_player_root_translation_0014f928(&enemy->entry.object.view,enemy->b.entry.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

gh_actor_motion_status gh_enemy202_move_bind_player_aux_698(gh_enemy202_move *s,
    const gh_title_player_view *aux)
{
    if(!s||s->stage||(aux&&(!aux->bytes||aux->size<0x300)))return GH_ACTOR_MOTION_ARGUMENT;
    s->player_aux_698=aux;
    s->player_aux_698_known=1;
    return GH_ACTOR_MOTION_OK;
}

static void enemy_decision(uint8_t *p,uint8_t state,uint8_t substate,uint8_t detail)
{
    p[0x2f4]=state;p[0x2f5]=substate;p[0x2f6]=0;p[0x2f7]=detail;
}

/* Original 26E588 default home radius for ordinary enemies. */
static gh_actor_motion_status enemy_home_range_0026e588(gh_enemy202_move *s,
    uint8_t *p,float distance,int *chosen)
{
    if(distance<16.0f||(word(p+0x1644)&0x40000000u)||(int32_t)word(p+0x16ec)>=1)
        return GH_ACTOR_MOTION_OK;
    float home[3],player[3];
    memcpy(home,p+0x1660,12);
    if(!position(s->player,player))return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
    const float radius=number(word(p+0x16c8));
    const float home_distance=distance_xz(home,player),range=mul(radius,radius);
    if(fesetenv(&env)||!isfinite(home_distance)||!isfinite(range))
        return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(home_distance<range)return GH_ACTOR_MOTION_OK;
    if(word(p+0x738))return stop(s,0x1d0408,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x16d0,word(p+0x16d0)&~2u);
    memcpy(p+0x16b0,home,12);
    put(p+0x16c0,0x43e10000);
    put(p+0x16c4,6);
    enemy_decision(p,0,0x13,0);
    *chosen=1;
    return GH_ACTOR_MOTION_OK;
}

/* Ordinary active dependencies beyond every 211C08 attack radius. */
static gh_actor_motion_status attack_choice_ordinary_far(gh_enemy202_move *s,
    uint8_t *p, float distance, float face, int *chosen)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_game_init_state *init=enemy->b.entry.init;
    const uint8_t *manager=init->enemies,*work=(const uint8_t *)enemy->b.entry.work;
    const uint32_t behavior=word(p+0x16d0),route=word(p+0x16d4);
    if(!isfinite(distance)||!isfinite(face)||distance<=144.0f)
        return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(number(word(p+0x16c0))>0)enemy_decision(p,0,0x13,0);
    else if(number(word(p+0x1734))>0)enemy_decision(p,0,0x89,0);
    else{
        if((int32_t)word(manager+0x530)>0)return stop(s,0x26e258,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=enemy_home_range_0026e588(s,p,distance,chosen);
        if(status||*chosen)return status;
        if(registered_unarmed_em00_choice_owner(s,p)&&enemy->b.entry.work->room==0x501&&
           word(p+0x16d8)&&(word(p+0x1644)&0x10000u))
            return stop(s,0x26e6b0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(number(word(p+0x770))>0)enemy_decision(p,0,0x36,0);
        else{
            if((int16_t)half(s->player->bytes+0x54a)<=0||(word(work+0x5e4)&0x01000000u)||manager[0x5b5])
                return GH_ACTOR_MOTION_OK;
            if(manager[0x53d])enemy_decision(p,0,0x6c,0);
            else{
                if(manager[0x53c])return GH_ACTOR_MOTION_OK;
                if(number(word(p+0x17cc))>0)return stop(s,0x270c78,GH_ACTOR_MOTION_UNSUPPORTED);
                if(p[0x1864]||word(p+0x16dc)||(int32_t)word(manager+0x514)>0||
                    (!word(p+0x16ec)&&(int32_t)word(manager+0x510)>0)||!(behavior&0x200000u))
                    return GH_ACTOR_MOTION_OK;
                float actor[3],player[3],target[3],turn,player_turn;
                uint32_t pc=0;
                if(!position(&enemy->entry.object.view,actor)||!position(s->player,player))
                    return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
                fenv_t env;
                if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);
                float height=fabsf(sub(actor[1],player[1]));
                float remaining=sub(number(word(p+0x171c)),number(word(p+0x5a8)));
                if(fesetenv(&env)||!isfinite(remaining))return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);
                if(height>1.5f)return GH_ACTOR_MOTION_OK;
                memcpy(target,p+0x1690,12);
                if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                    number(word(p+0x104)),number(0x40490fdb),&turn,&pc)||
                    gh_player_target_angle_002da038(s->elf,s->elf_bytes,player,actor,
                    number(word(s->player->bytes+0x104)),number(0x40490fdb),&player_turn,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                const unsigned heat=heat_category(s);
                if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
                if(heat<5&&face>1.3089969f&&(route&0x08000000u)){
                    uint32_t draw;
                    if(gh_game_mt_next_0030f348(&init->random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(draw&1u){
                        put(p+0x16d4,route|1u);
                        enemy_decision(p,0,8,1);
                        *chosen=1;
                        return GH_ACTOR_MOTION_OK;
                    }
                }
                static const float actor_limits[]={0,0.5235988f,1.0471976f,1.2217305f,1.5707964f,2.3561945f};
                static const float player_limits[]={0,1.0471976f,1.5707964f,2.3561945f,2.3561945f,3.1415927f};
                if(fabsf(turn)>actor_limits[heat])return GH_ACTOR_MOTION_OK;
                if(fabsf(player_turn)>player_limits[heat]){
                    if(!word(work+0x56c)&&heat<3)return GH_ACTOR_MOTION_OK;
                    put(p+0x171c,bits(remaining));
                }else put(p+0x171c,heat<3?0x44160000u:0x43960000u);
                /* Both the held and ordinary dep0200 attack selections
                 * return zero this far from the player (2663A8/268034). */
                return GH_ACTOR_MOTION_OK;
            }
        }
    }
    *chosen=1;
    return GH_ACTOR_MOTION_OK;
}

static int enemy_pickup_kind(unsigned kind)
{
    switch(kind){
    case 0x361:case 0x362:case 0x363:case 0x368:
    case 0x379:case 0x380:case 0x3af:case 0x3b7:return 1;
    default:return 0;
    }
}

/* Original 2DDAB0 uses the room weapon list in insertion order. The
 * approach search skips weapons already reserved by another enemy; pickup
 * mode skips that timer gate while retaining the eligibility and ray tests. */
static gh_actor_motion_status find_ground_weapon_002ddab0(gh_enemy202_move *s,
    float max_range_sq,int pickup,gh_player_target *found,float target[3])
{
    const gh_enemy_actor *enemy=s->enemy;
    const gh_player_target_bindings *b=&s->targets;
    const gh_room_vector *registry;
    if(b->pools!=enemy->b.entry.pools||b->actors!=enemy->b.actors||b->player!=s->player||
        !b->resolve||gh_room_registry_view(b->pools,0x754c58,&registry)||
        registry->count>registry->capacity||(registry->count&&!registry->allocation.pointer))
        return stop(s,0x2ddab0,GH_ACTOR_MOTION_UNSUPPORTED);

    float origin[3];
    if(!position(&enemy->entry.object.view,origin))
        return stop(s,0x2ddab0,GH_ACTOR_MOTION_BOUNDS);
    *found=(gh_player_target){0};
    for(uint32_t i=0;i<registry->count;i++){
        const uint32_t handle=word((const uint8_t *)registry->allocation.pointer+i*4);
        gh_title_player_view view={0};
        uint32_t pc=0;
        if(b->resolve(b->context,handle,&view,&pc))
            return stop(s,pc?pc:0x2ddab0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!view.bytes||view.size<0x300)return stop(s,0x2ddab0,GH_ACTOR_MOTION_BOUNDS);
        uint8_t *object=view.bytes;
        if((word(object+0x250)&0x80008000u)||!enemy_pickup_kind(half(object+0x2fe)))continue;
        if(view.size<0x670)return stop(s,0x1d07e0,GH_ACTOR_MOTION_BOUNDS);
        if(!object[0x664])continue;
        if(!pickup){
            const float timer=number(word(object+0x66c));
            if(!isfinite(timer))return stop(s,0x1d0ae0,GH_ACTOR_MOTION_BOUNDS);
            if(timer>0)continue;
        }

        if(!position(&view,target))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
        const float range=distance_xz(origin,target),height=sub(origin[1],target[1]);
        gh_scene_ray_request ray={.mask=7,.segmented=1,
            .from={origin[0],add(origin[1],0.5f),origin[2],1},
            .to={target[0],add(target[1],0.5f),target[2],1}};
        if(fesetenv(&env)||!isfinite(range)||!isfinite(height))
            return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
        if(range>max_range_sq||height<-.5f||height>1.7f)continue;
        int hit;
        if(gh_scene_ray_query_00131e10(b->actors,&ray,&hit,&pc))
            return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!hit){
            found->handle=handle;
            found->view=view;
            return GH_ACTOR_MOTION_OK;
        }
    }
    return GH_ACTOR_MOTION_OK;
}

/* Original 2DDAB0 mode zero, then 272588's player-distance gate and SetGoto. */
static gh_actor_motion_status enemy_periodic_pickup_00272588(gh_enemy202_move *s,uint8_t *p,int *chosen)
{
    float player[3],target[3];
    if(!position(s->player,player))return stop(s,0x2ddab0,GH_ACTOR_MOTION_BOUNDS);
    gh_player_target found;
    gh_actor_motion_status status=find_ground_weapon_002ddab0(s,100.0f,0,&found,target);
    if(status||!found.handle)return status;

    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
    const float player_range=distance_xz(player,target);
    if(fesetenv(&env)||!isfinite(player_range))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
    /* A found weapon close to the player rejects this invocation. */
    if(player_range<6.25f)return GH_ACTOR_MOTION_OK;
    if(word(p+0x738))return stop(s,0x1d0408,GH_ACTOR_MOTION_UNSUPPORTED);
    put(found.view.bytes+0x66c,0x43e10000);
    memcpy(p+0x16b0,target,12);
    put(p+0x16c0,0x43960000);
    put(p+0x16c4,8);
    enemy_decision(p,0,0x13,0);
    *chosen=1;
    return GH_ACTOR_MOTION_OK;
}

static void set_attack_timers_0026ee40(gh_game_init_state *init,uint8_t *p,
    unsigned heat,unsigned lock)
{
    uint8_t *manager=init->enemies;
    const unsigned divisor=heat==5?0:heat>=3?4:2;
    const unsigned shared=divisor?30/divisor:0;
    if(shared&&(int32_t)word(manager+0x510)<(int32_t)shared)put(manager+0x510,shared);
    put(p+0x16dc,divisor?lock/divisor:0);
}

static gh_actor_motion_status commit_attack_0026ee40(gh_enemy202_move *s,uint8_t *p,
    gh_game_mt random,unsigned heat,unsigned substate,unsigned lock,unsigned delay,int *chosen)
{
    gh_game_init_state *init=s->enemy->b.entry.init;
    set_attack_timers_0026ee40(init,p,heat,lock);
    if(delay)put(p+0x16e0,delay);
    init->random=random;
    enemy_decision(p,0,(uint8_t)substate,0);
    *chosen=1;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status enemy_peer_query(gh_enemy202_move *s,const float origin[3],
    float yaw,float cone,const gh_title_player_view *exclude,gh_player_target *peer)
{
    const gh_enemy_actor *enemy=s->enemy;
    const gh_player_target_bindings *b=&s->targets;
    if(b->pools!=enemy->b.entry.pools||b->actors!=enemy->b.actors||b->player!=s->player)
        return stop(s,0x291010,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    const gh_player_target_status status=gh_enemy_target_from_00291010(b,enemy->b.entry.init,
        origin,yaw,1.5f,cone,exclude,peer,&pc);
    return status?stop(s,pc?pc:0x291010,status==GH_PLAYER_TARGET_UNSUPPORTED?
        GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE):GH_ACTOR_MOTION_OK;
}

static int same_class_attack_peer(const uint8_t *actor,const gh_player_target *peer)
{
    if(!peer->handle||peer->view.size<0x568)return 0;
    const uint8_t *candidate=peer->view.bytes;
    if(candidate[0x2f4]||half(candidate+0x2fe)!=half(actor+0x2fe))return 0;
    const uint32_t dependency=word(candidate+0x564);
    if(dependency<0x220)
        return dependency!=0x21f&&(dependency<0x205||(dependency>0x209&&
            (dependency<0x20f||dependency>0x211)));
    if(dependency<0x242)return dependency!=0x224&&dependency!=0x226&&dependency!=0x241;
    return dependency<0x270||dependency>0x274;
}

/* The EMS +6EC attachment is native state, not an address in the actor
 * image. Keep room pickups and detached objects out of this owner. */
static int registered_em02_equipped_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy||word(p+0x564)!=0x202)return 0;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_enemy_timers *timers=s->runtime.timers;
    const gh_actor_motion *motion=s->runtime.motion;
    if(entry!=&s->enemy->entry||timers!=&s->enemy->timers||entry->object.view.bytes!=p||
       entry->request.dependency_flags||entry->initialize.model.occurrence!=4||
       timers->room_weapon_factory||timers->room_weapon_handle||timers->room_weapon_stage||
       !registered_motion(&s->runtime)||
       motion->b.model!=&entry->initialize.model.model||motion->b.model->motion_owner!=motion||
       motion->b.borrowed_resource_owner||
       motion->b.borrowed_resource_entry||motion->b.borrowed_resource_pools||
       motion->b.borrowed_resource_handle||motion->b.borrowed_resource_snapshot_known)return 0;
    return gh_registered_em02_attachment(entry,gh_enemy_timers_held_weapon(timers),
        gh_enemy_timers_weapon_kind(timers));
}

static int equipped_resource_matches(const gh_enemy202_move *s)
{
    return s->runtime.motion->b.resource_bytes==s->runtime.entry->resource.file_extent&&
        gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model);
}

static float substate6_limit_squared(uint32_t rank,unsigned heat)
{
    const unsigned near_rank=heat<3?heat:3;
    return rank>5?121.0f:rank>=3?49.0f:rank<near_rank?2.25f:16.0f;
}

/* The attached 227 selector consumes the same completed C1 as the
 * approach. Variant two rolls the side only at entry, never on retry. */
static int em27_equipped_approach_call(const gh_enemy202_move *s,const uint8_t *p)
{
    /* 213C74 can set idle before 213E58 runs the attack selector.
     * The attached walk C1 remains live until the next dispatch. */
    if(s->pending_ai_pc==0x213710&&s->substate67_stage==79&&!word(p+0x2f4)){
        const unsigned heat=heat_category(s);
        return heat&&number(word(p+0x618))<substate6_limit_squared(word(p+0x16d8),heat)&&
            bound_recovery_row(s,0x4b8);
    }
    if(p[0x2f6]!=1)return 0;
    const unsigned variant=p[0x2f7];
    switch(s->pending_ai_pc){
    case 0x213710:return half(p+0x2f4)==0x600&&!variant&&bound_recovery_row(s,0x4b8);
    case 0x213ea8:return half(p+0x2f4)==0x700&&variant<=1&&bound_recovery_row(s,0x45c);
    case 0x2147d0:
        if(half(p+0x2f4)!=0x900||variant>2)return 0;
        if(variant==2)return bound_recovery_row(s,0x464)||bound_recovery_row(s,0x46c);
        return bound_recovery_row(s,gh_enemy_sidestep_row(0x227,variant^(p[0x17c3]!=0),1));
    default:return 0;
    }
}

/* Original 211EF4/212528, 2133A8, 213A6C, 21411C, 21438C/538 and
 * 214BB0/B4. Authenticate the issued call, not a later choice's state
 * or mirror. 214298 keeps its dependency pair with +6EC present. */
static int em02_locomotion_call(const gh_enemy202_move *s,int attached)
{
    const unsigned flags=s->runtime.motion->original_call.flags;
    if((flags&~2u)||!completed_registered_motion_call(s,0,s->pending_ai_pc==0x214298?5:10,flags))
        return 0;
    switch(s->pending_ai_pc){
    case 0x211c08:return bound_recovery_row(s,attached?0x44c:0x648)||bound_recovery_row(s,attached?0x454:0x650);
    case 0x2130c8:return bound_recovery_row(s,attached?0x454:0x650);
    case 0x213710:return bound_recovery_row(s,attached?0x4b8:0x660);
    case 0x213ea8:return bound_recovery_row(s,attached?0x45c:0x658);
    case 0x214298:return bound_recovery_row(s,0x67c)||bound_recovery_row(s,0x684);
    case 0x2147d0:return bound_recovery_row(s,attached?0x464:0x66c)||bound_recovery_row(s,attached?0x46c:0x674);
    default:return 0;
    }
}
static int registered_em02_equipped_choice(const gh_enemy202_move *s,const uint8_t *p)
{
    return registered_em02_equipped_owner(s,p)&&equipped_resource_matches(s)&&em02_locomotion_call(s,1);
}

/* Original 2630F0 facing and flank gates for ordinary enemies. */
static int r100_armed_em02(const gh_enemy_actor *enemy,const uint8_t *p)
{
    return enemy->b.entry.work->room==0x100&&word(p+0x564)==0x202&&
        half(p+0x640)==18&&p[0x1650]==9;
}

static int r100_far_stamp18(const gh_enemy_actor *enemy,const uint8_t *p,float distance)
{
    return r100_armed_em02(enemy,p)&&distance>144.0f;
}

static int r100_stamp18_armed_approach(const gh_enemy_actor *enemy,const uint8_t *p)
{
    return r100_armed_em02(enemy,p)&&
        (!(word(p+0x16d0)&0x200000u)||(p[0x2f4]==0&&p[0x2f5]==9&&p[0x2f6]==1))&&
        gh_enemy_timers_weapon_kind(&enemy->timers);
}

static float boss_pair_inverse_length(const float p[3])
{
    const volatile float length=sqrtf(add(add(mul(p[0],p[0]),mul(p[1],p[1])),mul(p[2],p[2])));
    const volatile float reciprocal=length>0.0f?1.0f/length:0.0f;
    return reciprocal;
}

/* 293138 casts both original segmented rays before advancing the canonical RNG. */
static gh_actor_motion_status boss_pair_00293138(gh_enemy202_move *s,gh_game_mt *random,int *chosen)
{
    gh_game_init_state *init=s->enemy->b.entry.init;
    gh_game_title_player *first=init->enemy_r103_boss[0],*second=init->enemy_r103_boss[1];
    if(!first||!second||init->enemies[0x53c]||init->heat[0x10])return GH_ACTOR_MOTION_OK;
    gh_title_player_view *a=&first->view,*b=&second->view;
    if(first!=&s->enemy->entry.object||!a->bytes||!b->bytes||a->size<0x58c||
        b->size<0x58c||word(a->bytes+0x564)!=0x214||word(b->bytes+0x564)!=0x215)
        return stop(s,0x293138,GH_ACTOR_MOTION_BOUNDS);
    if(!positive_hp(a->bytes)||!positive_hp(b->bytes)||a->bytes[0x2f4]||b->bytes[0x2f4]||
        (half(a->bytes+0x3ac)&0x90c)||(half(b->bytes+0x3ac)&0x90c))return GH_ACTOR_MOTION_OK;

    float gene[3],matrix[16],center[3],side[3],delta[3],yaw;
    if(!position(s->player,gene))return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
    memcpy(matrix,s->player->bytes+0x80,sizeof(matrix));
    gh_scene_ray_request ray={.mask=7,.segmented=1};
    uint32_t pc=0;
    if(gh_scene_at_apply_world_001508d8(matrix,(const float[3]){-2.0f,0.5f,15.0f},ray.to))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x293254,GH_ACTOR_MOTION_CALLEE);
    const float raised=add(gene[1],0.5f);
    if(fesetenv(&env))return stop(s,0x293254,GH_ACTOR_MOTION_CALLEE);
    memcpy(ray.from,(const float[4]){gene[0],raised,gene[2],1.0f},sizeof(ray.from));
    int hit;
    if(gh_scene_ray_query_00131e10(s->enemy->b.actors,&ray,&hit,&pc))
        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    if(hit)return GH_ACTOR_MOTION_OK;

    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x293310,GH_ACTOR_MOTION_CALLEE);
    for(unsigned i=0;i<3;++i)delta[i]=sub(ray.to[i],ray.from[i]);
    const float inv=boss_pair_inverse_length(delta);
    for(unsigned i=0;i<3;++i)center[i]=add(ray.from[i],mul(mul(delta[i],inv),12.0f));
    center[1]=gene[1];
    const float dx=sub(center[0],gene[0]),dz=sub(center[2],gene[2]);
    if(fesetenv(&env))return stop(s,0x293310,GH_ACTOR_MOTION_CALLEE);
    if(gh_game_angle_001f8180(dx,dz,&yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x293424,GH_ACTOR_MOTION_CALLEE);
    const float side_angle=sub(yaw,number(0x3fc90fdb));
    const float side_radius=add(mul(number(word(a->bytes+0x118)),number(0x3fe66666)),2.0f);
    if(fesetenv(&env)||!isfinite(side_radius))return stop(s,0x293494,GH_ACTOR_MOTION_BOUNDS);
    if(gh_id_angle_reference_001f7d48(side_angle,&yaw))
        return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
    float sine,cosine;
    if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sine,&cosine,
        GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);

    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2934a4,GH_ACTOR_MOTION_CALLEE);
    const float side_height=add(center[1],0.5f);
    memcpy(ray.from,(const float[4]){center[0],side_height,center[2],1.0f},sizeof(ray.from));
    memcpy(ray.to,(const float[4]){add(center[0],mul(side_radius,sine)),
        side_height,add(center[2],mul(side_radius,cosine)),1.0f},sizeof(ray.to));
    if(fesetenv(&env))return stop(s,0x2934a4,GH_ACTOR_MOTION_CALLEE);
    if(gh_scene_ray_query_00131e10(s->enemy->b.actors,&ray,&hit,&pc))
        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    if(hit)return GH_ACTOR_MOTION_OK;

    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x29352c,GH_ACTOR_MOTION_CALLEE);
    /* The second 101E28 and normalization both read the central position
     * from SP+30, even though the ray delta has just been stored at SP+40. */
    const float side_inv=boss_pair_inverse_length(center);
    for(unsigned i=0;i<3;++i)side[i]=add(center[i],mul(mul(center[i],side_inv),number(0x3fe66666)));
    side[1]=gene[1];
    if(fesetenv(&env)||!isfinite(side[0])||!isfinite(side[2]))
        return stop(s,0x29352c,GH_ACTOR_MOTION_BOUNDS);
    uint32_t draw;
    if(gh_game_mt_next_0030f348(random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_title_player_view *front=(draw&1u)?a:b,*flank=(draw&1u)?b:a;
    memcpy(front->bytes+0x580,center,12);
    memcpy(flank->bytes+0x580,side,12);
    enemy_decision(front->bytes,0,0x3b,0);
    enemy_decision(flank->bytes,0,0x3c,0);
    memset(init->enemies+0x5a0,0,6);
    *chosen=1;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status boss_attack_range_00263ad0(gh_enemy202_move *s,uint8_t *p,
    float distance,float height,const float actor[3],const float gene[3],unsigned heat,
    gh_game_mt random,int *chosen)
{
    gh_game_init_state *init=s->enemy->b.entry.init;
    const int em15=word(p+0x564)==0x215;
    const float timer=number(word(p+0x16e4)),paired=number(word(init->enemies+0x544));
    if(!isfinite(timer)||!isfinite(paired))
        return stop(s,0x263ad0,GH_ACTOR_MOTION_BOUNDS);
    if(word(p+0x6ec)||gh_enemy_timers_weapon_kind(&s->enemy->timers))
        return stop(s,0x263560,GH_ACTOR_MOTION_UNSUPPORTED);
    if(em15&&timer<=0.0f){
        put(p+0x16e4,0x44610000);
        put(init->enemies+0x544,heat==5?0x43960000:0x43520000);
    }
    if(heat>=2&&number(word(init->enemies+0x544))>0.0f){
        init->random=random;
        if(distance<25.0f){
            enemy_decision(p,0,distance<9.0f?0x0a:0x17,1);
            *chosen=1;
        }
        return GH_ACTOR_MOTION_OK;
    }
    if(!em15&&timer<=0.0f){
        const gh_actor_motion_status status=boss_pair_00293138(s,&random,chosen);
        if(status)return status;
        if(*chosen){
            put(p+0x16e4,0x44610000);
            init->random=random;
            return GH_ACTOR_MOTION_OK;
        }
    }
    const uint16_t gene_state=half(s->player->bytes+0x2f4);
    const int level_height=height<=number(0x3dcccccdu);
    if(em15&&distance>6.25f&&level_height&&(gene_state==0x0501||gene_state==0x0601))
        return commit_attack_0026ee40(s,p,random,heat,0x4b,100,0,chosen);

    uint32_t draw;
    const unsigned delay=word(p+0x16e0);
    if(heat>=2&&distance>9.0f&&distance<25.0f&&!delay){
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x263bb8,GH_ACTOR_MOTION_CALLEE);
        const float dx=sub(gene[0],actor[0]),dz=sub(gene[2],actor[2]);
        if(fesetenv(&env))return stop(s,0x263bb8,GH_ACTOR_MOTION_CALLEE);
        float yaw;
        uint32_t pc=0;
        if(gh_game_angle_001f8180(dx,dz,&yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_player_target peer;
        const gh_title_player_view *view=&s->enemy->entry.object.view;
        const gh_actor_motion_status status=enemy_peer_query(s,actor,yaw,number(0x3f060a92),view,&peer);
        if(status)return status;
        put(p+0x17a0,peer.handle);
        if(same_class_attack_peer(p,&peer))
            return commit_attack_0026ee40(s,p,random,heat,0x42,0,300,chosen);
    }
    if(distance<(heat<2?4.0f:6.25f)){
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        unsigned selector=0x4b;
        if((draw&7u)||!level_height){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            selector=(draw&3u)||(em15&&!level_height)?0x15:em15?0x4b:0x16;
        }
        return commit_attack_0026ee40(s,p,random,heat,selector,100,0,chosen);
    }
    if(!delay&&heat>=2&&distance>9.0f&&distance<16.0f){
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16e0,(draw&1u)?30:300);
        if(!(draw&1u)){
            enemy_decision(p,0,0x17,0);
            *chosen=1;
        }
    }
    init->random=random;
    return GH_ACTOR_MOTION_OK;
}

/* dep0250's 264834 close choices and the 2663A8 long-range table. */
static gh_actor_motion_status r104_boss_attack(gh_enemy202_move *s,uint8_t *p,
 float distance,float player_turn,float height,unsigned heat,gh_game_mt random,int *chosen)
{
    gh_game_init_state *init=s->enemy->b.entry.init;
    uint32_t draw;
    if(distance<9.0f){
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(draw%3u==0&&!word(p+0x16e0)){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(draw&1u)return commit_attack_0026ee40(s,p,random,heat,0x21,100,300,chosen);
        }
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const uint16_t player_state=half(s->player->bytes+0x2f4);
        int try_throw=!(draw&7u)||player_state==0x0501||player_state==0x0601;
        if(!try_throw&&player_state==0x0700){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            try_throw=(draw&1u)!=0;
        }
        if(try_throw&&height<=number(0x3dcccccdu))
            return commit_attack_0026ee40(s,p,random,heat,0x4b,100,0,chosen);
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        return commit_attack_0026ee40(s,p,random,heat,draw%3u==1?0x16:0x15,100,0,chosen);
    }
    const uint32_t route=word(p+0x16d4);
    unsigned next=0;
    if(word(p+0x16e0)){
        init->random=random;
        return GH_ACTOR_MOTION_OK;
    }
    if(heat>1&&heat<6&&distance>12.25f&&distance<225.0f){
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(draw%3u==0||(route&0x800u)){ /* 26650C DIVU */
            if(distance<20.25f){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw%3u==0)next=0x1e; /* 266580 DIVU */
            }
            if(!next&&distance<=49.0f){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!(draw&1u))next=0x20;
            }
            if(!next)next=0x23;
        }else put(p+0x16e0,30);
    }
    if(!next&&ordered_abs(player_turn)<0.5235988f&&distance>36.0f&&distance<225.0f){
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(draw%3u==0||(route&0x800u)){ /* 266680 DIVU */
            if(heat!=5){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw&3u)next=0x1a;
            }
            if(!next){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                next=(draw&1u)?0x23:0x19;
            }
        }else put(p+0x16e0,30);
    }
    init->random=random;
    if(next){
        put(p+0x16d4,route&~0x800u);
        put(p+0x16e0,300);
        enemy_decision(p,0,next,0);
        *chosen=1;
    }
    return GH_ACTOR_MOTION_OK;
}

/* The original 262AA8 dependency 020F case has separate near and ranged choices. */
static gh_actor_motion_status em0f_attack_choice(gh_enemy202_move *s,uint8_t *p,
    float distance,float height,float facing,unsigned heat,gh_game_mt random,int *chosen)
{
    gh_game_init_state *init=s->enemy->b.entry.init;
    const float timer=number(word(p+0x1714));
    uint32_t draw;
    unsigned selector=0,variant=0;
    if(!isfinite(timer))return stop(s,0x2668a4,GH_ACTOR_MOTION_UNSUPPORTED);
    if(distance<20.25f){
        if(timer<=0){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!(draw&1u)){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                variant=draw&1u;
                selector=variant?0x0a:0x34;
            }
        }
        if(!selector&&(distance<=6.25f||height<=0.1f)){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(distance<=6.25f){
                variant=!(draw&1u);
                selector=variant?0x0a:0x15;
            }else selector=(draw&1u)?0x4b:0x63;
        }
    }
    if(selector){
        init->random=random;
        enemy_decision(p,0,selector,variant);
        *chosen=1;
        return GH_ACTOR_MOTION_OK;
    }

    if(word(p+0x16e0)||facing>=0.5235988f||timer>0||distance<=16.0f||distance>=36.0f){
        init->random=random;
        return GH_ACTOR_MOTION_OK;
    }
    if((int16_t)half(p+0x54a)<(int16_t)half(p+0x548)/2){
        init->random=random;
        enemy_decision(p,0,0x36,0);
        *chosen=1;
        return GH_ACTOR_MOTION_OK;
    }
    if(gh_game_mt_next_0030f348(&random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    const uint32_t route=word(p+0x16d4);
    if((draw&1u)&&!(route&0x800u)){
        init->random=random;
        put(p+0x16e0,30);
        *chosen=1;
        return GH_ACTOR_MOTION_OK;
    }
    if(gh_game_mt_next_0030f348(&random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x16d4,route&~0x800u);
    return commit_attack_0026ee40(s,p,random,heat,(draw&1u)?0x34:0x63,100,30,chosen);
}

/* Original dependency table 44414C -> 263214. This early rear reaction
 * precedes 268068 and consumes no random draw or attack cooldown. */
gh_actor_motion_status gh_enemy_em0c_near_choice_00263214(gh_enemy_entry *entry,
    float distance_squared,float target_angle,int *chosen)
{
    if(!entry||!chosen)return GH_ACTOR_MOTION_ARGUMENT;
    *chosen=0;
    if(!gh_enemy_entry_model_is_r200(&entry->initialize.model.model)||
       entry->request.dependency_kind!=0x20c||entry->request.entry_number!=0x0c||
       word(entry->object.view.bytes+0x564)!=0x20c)
        return GH_ACTOR_MOTION_UNSUPPORTED;
    if(!isfinite(distance_squared)||distance_squared<0||!isfinite(target_angle))
        return GH_ACTOR_MOTION_BOUNDS;
    if(ordered_abs(target_angle)>number(0x4016cbe4u)&&distance_squared<number(0x40c80000u)){
        enemy_decision(entry->object.view.bytes,0,0x44,0);
        *chosen=1;
    }
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status attack_in_range_002630f0(gh_enemy202_move *s,uint8_t *p,
    float distance,int *chosen)
{
    gh_enemy_actor *enemy=s->enemy;
    const uint8_t *work=(const uint8_t *)enemy->b.entry.work;
    float actor[3],player[3],target[3],turn;
    uint32_t pc=0,draw;
    if(!position(&enemy->entry.object.view,actor)||!position(s->player,player))
        return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);
    const float height=ordered_abs(sub(actor[1],player[1]));
    const float remaining=sub(number(word(p+0x171c)),number(word(p+0x5a8)));
    if(fesetenv(&env)||!isfinite(height)||!isfinite(remaining))
        return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);
    if(height>1.5f)return GH_ACTOR_MOTION_OK;
    memcpy(target,p+0x1690,12);
    if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
        number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(word(p+0x564)==0x20c&&
       gh_enemy201_is_r200_entry(&enemy->entry.request,enemy->b.entry.work->room)){
        const gh_actor_motion_status status=gh_enemy_em0c_near_choice_00263214(
            &enemy->entry,distance,turn,chosen);
        if(status||*chosen)return status;
    }
    const unsigned heat=heat_category(s);
    if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
    const uint32_t route=word(p+0x16d4);
    const float face=number(word(p+0x760));
    if(!isfinite(face))return stop(s,0x268068,GH_ACTOR_MOTION_BOUNDS);
    gh_game_mt random=enemy->b.entry.init->random;
    if(face>=number(0x3fa78d36)&&(route&0x08000000u)){
        if(heat<5&&face>number(0x3fa78d36)){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(draw&1u){
                enemy->b.entry.init->random=random;
                put(p+0x16d4,route|1u);
                enemy_decision(p,0,8,1);
                *chosen=1;
                return GH_ACTOR_MOTION_OK;
            }
        }
        if(p[0x17b9]>=2&&p[0x17b9]<4&&distance<6.25f){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if((draw&3u)==1){
                gh_scene_ray_request ray={.mask=1,.segmented=1};
                float matrix[16];
                memcpy(matrix,p+0x80,sizeof(matrix));
                if(gh_scene_at_apply_world_001508d8(matrix,(const float[3]){0,0.5f,0},ray.from)||
                   gh_scene_at_apply_world_001508d8(matrix,(const float[3]){0,0.5f,-6},ray.to))
                    return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
                int hit;
                if(gh_scene_ray_query_00131e10(enemy->b.actors,&ray,&hit,&pc))
                    return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!hit){
                    enemy->b.entry.init->random=random;
                    enemy_decision(p,0,10,1);
                    *chosen=1;
                    return GH_ACTOR_MOTION_OK;
                }
            }
        }
    }
    static const float actor_limit[]={0,0.5235988f,1.0471976f,1.2217305f,1.5707964f,2.3561945f};
    static const float player_limit[]={0,1.0471976f,1.5707964f,2.3561945f,2.3561945f,3.1415927f};
    if(ordered_abs(turn)>actor_limit[heat]){
        enemy->b.entry.init->random=random;
        return GH_ACTOR_MOTION_OK;
    }
    if(r103_arena_boss(&enemy->entry))
        return boss_attack_range_00263ad0(s,p,distance,height,actor,player,heat,random,chosen);
    if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,player,actor,
        number(word(s->player->bytes+0x104)),number(0x40490fdb),&turn,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_enemy203_is_r104_entry(&enemy->entry.request,enemy->b.entry.work->room))
        return r104_boss_attack(s,p,distance,turn,height,heat,random,chosen);
    if(ordered_abs(turn)>player_limit[heat]){
        enemy->b.entry.init->random=random;
        if(!word(work+0x56c)&&heat<3)return GH_ACTOR_MOTION_OK;
        put(p+0x171c,bits(remaining));
        if(remaining>0)return GH_ACTOR_MOTION_OK;
    }else put(p+0x171c,heat<3?0x44160000u:0x43960000u);

    const uint32_t dependency=word(p+0x564);
    const unsigned weapon_kind=gh_enemy_timers_weapon_kind(&enemy->timers);
    if(word(p+0x6ec)||weapon_kind){
        if(word(p+0x6ec))return stop(s,0x263560,GH_ACTOR_MOTION_UNSUPPORTED);
        const int stamp18=weapon_kind==0x363&&r100_armed_em02(enemy,p);
        const int r101=weapon_kind==0x361&&enemy->b.entry.work->room==0x101&&
            dependency==0x203&&half(p+0x640)==13&&!p[0x1650];
        /* Dependency 0200 underflows the armed table at 263698 and
         * selects the same default range at 2636FC. */
        const int r102=weapon_kind==0x363&&dependency==0x200&&
            gh_enemy_timers_room_weapon(&enemy->timers);
        const int exchanged=weapon_kind==0x363&&dependency==0x227&&
            registered_exchanged_pickup_owner(s,p)&&r102_armed_em27(enemy,p)&&
            ((completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u)&&
              (bound_recovery_row(s,0x44c)||bound_recovery_row(s,0x454)||
               em27_equipped_approach_call(s,p)))||
             /* Both the ended turn (2146F0) and the low-rank tail
              * (2147AC) re-enter the selector with the turn still bound. */
             (s->pending_ai_pc==0x214298&&half(p+0x2f4)==0x0800&&
              p[0x2f6]==1&&p[0x2f7]<=1&&
              completed_registered_motion_call(s,0,5,p[0x17c3]?2u:0u)&&
              (bound_recovery_row(s,0xdc)||bound_recovery_row(s,0xe4)))||
             ended_em27_turn(s,p)||
             /* 2557F8 lets the landing turn ten times before 262AA8.
              * 5D8 still owns the completed sample during selection. */
             (s->pending_ai_pc==0x2557f8&&word(p+0x2f4)==0x30901&&!word(p+0x5f0)&&
              same_wait_resource(s,&enemy->entry)&&gh_actor_motion_bound_card_air(s->runtime.motion)&&
              completed_registered_motion_call(s,0,0,2u*p[0x17c3]))||
             /* 24DA80 can reselect at recovery with the issued 2E0/2E8
              * stun still bound. The attack motion was already replaced. */
             (s->pending_ai_pc==0x24da80&&p[0x2f6]==1&&registered_em27_strong_front(s,p))||
             /* 214DE0 starts the 20CD00 evade at five. The forced
              * variant starts at zero and reaches the same SEQ10. */
             (s->pending_ai_pc==0x214de0&&half(p+0x2f4)==0xa00&&p[0x2f6]==1&&p[0x2f7]<=1&&
              p[0x17c3]<=1&&bound_recovery_row(s,0xec)&&
              completed_registered_motion_call(s,p[0x2f7]?0:0x40a00000u,3,0x40u|2u*p[0x17c3])&&
              half(p+0x3ac)==0x10&&(p[0x2f7]||(s->substate67_stage==244&&
                word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)&&completed_interval_sample(s->runtime.motion,p,1))))||
             (s->pending_ai_pc==0x23afd8&&s->substate67_stage==109&&
              half(p+0x2f4)==0x6900&&p[0x2f6]==1&&p[0x2f7]<=1&&
              bound_recovery_row(s,0x39c)&&completed_registered_motion_call(s,0,3,2u*p[0x17c3]))||
             gh_registered_em27_room363_attack_motion(&enemy->entry.initialize.model.model));
        if(!stamp18&&!r101&&!r102&&!exchanged&&!registered_em02_equipped_choice(s,p))
            return stop(s,0x263560,GH_ACTOR_MOTION_UNSUPPORTED);
        /* 263698 unsigned underflow and out-of-range both use 2636FC.
         * Keep ownership independent from the original 52-way selector. */
        const uint32_t index=dependency-0x227u;
        uint32_t branch=0x2636fc;
        if(index<0x34){
            const uint8_t *entry=elf_span(s->elf,s->elf_bytes,0x444530+index*4,4);
            if(!entry||(word(entry)!=0x2636c0&&word(entry)!=0x2636fc)||
               (exchanged&&word(entry)!=0x2636c0))
                return stop(s,0x263698,GH_ACTOR_MOTION_UNSUPPORTED);
            branch=word(entry);
        }
        /* 267C4C passes (100,30) to 26EE40. Unlike 267C78 it does
         * not additionally store a 30-tick timer at +16E0. */
        if(distance<20.25f){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(branch==0x2636c0?(draw&1u):!(draw&7u))
                return commit_attack_0026ee40(s,p,random,heat,0x16,100,0,chosen);
        }
        if(distance<9.0f)return commit_attack_0026ee40(s,p,random,heat,0x47,100,0,chosen);
        enemy->b.entry.init->random=random;
        return GH_ACTOR_MOTION_OK;
    }
    if(r101_arena_em0f(enemy))
        return em0f_attack_choice(s,p,distance,height,ordered_abs(turn),heat,random,chosen);
    const int em27=dependency==0x227;
    if(dependency==0x200||em27){
        if(heat>1&&distance>9.0f&&distance<25.0f&&!word(p+0x16e0)){
            fenv_t yaw_env;
            if(!set_round(&yaw_env,FE_TOWARDZERO))return stop(s,0x263b24,GH_ACTOR_MOTION_CALLEE);
            const float dx=sub(player[0],actor[0]),dz=sub(player[2],actor[2]);
            if(fesetenv(&yaw_env))return stop(s,0x263b24,GH_ACTOR_MOTION_CALLEE);
            float yaw;
            if(gh_game_angle_001f8180(dx,dz,&yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
                return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_player_target peer;
            gh_actor_motion_status status=enemy_peer_query(s,actor,yaw,number(0x3f060a92),
                &enemy->entry.object.view,&peer);
            if(status)return status;
            put(p+0x17a0,peer.handle);
            if(same_class_attack_peer(p,&peer))
                return commit_attack_0026ee40(s,p,random,heat,0x42,em27?0:100,300,chosen);
        }
        if(distance<(heat<2?4.0f:6.25f)){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            unsigned substate=0x15;
            if(!(draw&7u)&&height<=number(0x3dcccccdu))substate=0x4b;
            else if(em27){
                /* 263EC8's EM27 family draws again only after the 4B test fails. */
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw&1u)substate=0x16;
            }
            return commit_attack_0026ee40(s,p,random,heat,substate,100,0,chosen);
        }
        enemy->b.entry.init->random=random;
        return GH_ACTOR_MOTION_OK;
    }
    if(heat>1&&distance<4&&!word(p+0x16e0)){
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const uint32_t class_flags=word(p+0x474);
        if(!(draw&1u)&&(class_flags==1||class_flags==5||class_flags==8||class_flags==9))
            return commit_attack_0026ee40(s,p,random,heat,0x18,0,300,chosen);
    }
    if(distance<(heat<2?4.0f:9.0f)){
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned substate=!(draw&7u)&&height<=.1f?0x4b:0x15;
        return commit_attack_0026ee40(s,p,random,heat,substate,100,0,chosen);
    }
    enemy->b.entry.init->random=random;
    return GH_ACTOR_MOTION_OK;
}


static gh_actor_motion_status em0f_explosive_escape_0026e258(gh_enemy202_move *s,uint8_t *p,int *chosen)
{
    const uint8_t *manager=s->enemy->b.entry.init->enemies;
    float position_at[3],explosive[3];
    if(!position(&s->enemy->entry.object.view,position_at))
        return stop(s,0x26e258,GH_ACTOR_MOTION_ARGUMENT);
    memcpy(explosive,manager+0x520,12);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x26e258,GH_ACTOR_MOTION_CALLEE);
    float x=sub(position_at[0],explosive[0]),z=sub(position_at[2],explosive[2]);
    const float distance=add(mul(x,x),mul(z,z));
    if(!isfinite(distance)||distance>25.0f){
        if(fesetenv(&env))return stop(s,0x26e258,GH_ACTOR_MOTION_CALLEE);
        return isfinite(distance)?GH_ACTOR_MOTION_OK:stop(s,0x26e258,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(distance==0)z=1.0f;
    const float scale=distance==0?10.0f:10.0f/sqrtf(distance);
    position_at[0]=add(position_at[0],mul(x,scale));
    position_at[2]=add(position_at[2],mul(z,scale));
    if(fesetenv(&env))return stop(s,0x26e258,GH_ACTOR_MOTION_CALLEE);
    if(word(p+0x738))return stop(s,0x1d0408,GH_ACTOR_MOTION_UNSUPPORTED);
    memcpy(p+0x16b0,position_at,12);
    put(p+0x16c0,0x42700000);
    put(p+0x16c4,7);
    enemy_decision(p,0,0x13,1);
    *chosen=1;
    return GH_ACTOR_MOTION_OK;
}


static gh_actor_motion_status attack_choice_common(gh_enemy202_move *s,uint8_t *p,
    float distance,int *chosen)
{
    gh_enemy_actor *enemy=s->enemy;
    const uint8_t *work=(const uint8_t *)enemy->b.entry.work;
    const uint8_t *manager=enemy->b.entry.init->enemies;
    const uint32_t behavior=word(p+0x16d0),route=word(p+0x16d4);
    const float escape=number(word(p+0x16c0)),override=number(word(p+0x1734));
    const float drain=number(word(p+0x770)),special=number(word(p+0x17cc));
    if(!isfinite(escape)||!isfinite(override)||!isfinite(drain)||!isfinite(special))
        return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(escape>0)enemy_decision(p,0,0x13,0);
    else if(override>0)enemy_decision(p,0,0x89,0);
    else{
        if((int32_t)word(manager+0x530)>0){
            if(!r101_arena_em0f(enemy))return stop(s,0x26e258,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_actor_motion_status status=em0f_explosive_escape_0026e258(s,p,chosen);
            if(status||*chosen)return status;
        }
        gh_actor_motion_status status=enemy_home_range_0026e588(s,p,distance,chosen);
        if(status||*chosen)return status;
        /*Original26E6B0 follows the home return, before drain770. */
        if(registered_unarmed_em00_choice_owner(s,p)&&enemy->b.entry.work->room==0x501&&
           word(p+0x16d8)&&(word(p+0x1644)&0x10000u))
            return stop(s,0x26e6b0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(drain>0){
            enemy_decision(p,0,0x36,0);
            *chosen=1;
            return GH_ACTOR_MOTION_OK;
        }
        if((int16_t)half(s->player->bytes+0x54a)<=0||(word(work+0x5e4)&0x01000000u)||manager[0x5b5])
            return GH_ACTOR_MOTION_OK;
        if(manager[0x53d])enemy_decision(p,0,distance<2.25f?7:0x6c,distance<2.25f?1:0);
        else if(distance<16.0f&&!(route&0x40000000u)&&
            (s->player->size<0x69c||!s->player_aux_698_known||word(s->player->bytes+0x698)))
            return stop(s,0x262cdc,GH_ACTOR_MOTION_UNSUPPORTED);
        else if(distance<16.0f&&!(route&0x40000000u)&&s->player_aux_698&&
            half(s->player_aux_698->bytes+0x2fe)==0x380){
            put(p+0x16d4,route|0x40000000u);
            enemy_decision(p,0,0x6c,1);
        }else{
            if(manager[0x53c])return GH_ACTOR_MOTION_OK;
            if(special>0){
                /* 262CB4..262CD0 checks stun after 293100, before
                 * the periodic pickup or any further attack choice. */
                const int card=registered_card_stun_owner(s,p)&&registered_em00_getup_motion(s);
                const int twin=registered_boss_stun_owner(s,p)&&gh_twin_getup_damage(p);
                if((!card&&!twin)||half(p+0x2f4)!=0x0d01||!getup_stun_interval(s,p))
                    return stop(s,0x270c78,GH_ACTOR_MOTION_UNSUPPORTED);
                enemy_decision(p,1,0xf,0);
                *chosen=1;
                return GH_ACTOR_MOTION_OK;
            }
            if(distance<25.0f&&((word(work+0x210)^word(p+0x17d0))&7u)==0&&
                !word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(&enemy->timers)&&!word(p+0x6f0)){
                gh_actor_motion_status pickup_status=enemy_periodic_pickup_00272588(s,p,chosen);
                if(pickup_status||*chosen)return pickup_status;
            }
            if((behavior&2u)&&distance<49.0f&&manager[0x53b])enemy_decision(p,0,0x6c,0);
            else if(p[0x1864]||word(p+0x16dc)||(int32_t)word(manager+0x514)>0||
                (!word(p+0x16ec)&&(int32_t)word(manager+0x510)>0)||!(behavior&0x200000u))
                return GH_ACTOR_MOTION_OK;
            else return attack_in_range_002630f0(s,p,distance,chosen);
        }
    }
    *chosen=1;
    return GH_ACTOR_MOTION_OK;
}

static int registered_released_formation_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    /* Released EM02/EM03 formations keep their shared near/approach service.
     * Home mode is mutable; authenticate the canonical factory/resource and
     * authored formation appearance instead of requiring the former mode6. */
    const gh_enemy_entry *entry=&s->enemy->entry;
    const gh_object_view *resource=&entry->resource;
    return registered_motion(&s->runtime)&&entry==s->runtime.entry&&
        entry->object.view.bytes==p&&gh_enemy_entry_is_released_formation(entry)&&
        !gh_enemy_timers_held_weapon(&s->enemy->timers)&&
        !gh_enemy_timers_room_weapon(&s->enemy->timers)&&
        s->runtime.motion->b.resource_bytes==resource->file_extent;
}

/* 439DC0/439DC4 share234E24; the completed original bind remains the
 * caller when2705D8 or the paired player callback changes current state. */
static int registered_em00_motion_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_balcony_unarmed(const gh_enemy202_move *s,const uint8_t *p)
{
 return s->enemy&&s->runtime.entry==&s->enemy->entry&&
    s->runtime.motion==&s->enemy->motion.motion&&r103_balcony_actor(s->runtime.entry,p)&&
    registered_motion(&s->runtime)&&
    s->runtime.timers==&s->enemy->timers&&!word(p+0x6ec)&&!s->enemy->timers.held&&
    !s->enemy->timers.room_weapon_factory&&!s->enemy->timers.room_weapon_handle&&
    !s->enemy->timers.room_weapon_stage;
}

/* 28FCB0 leaves 12 in 17B4 while removing 24 HP. Check the
 * committed loss after the Give and even the Heat timer have expired.
 * Callers separately authenticate the current actor and motion. */
static int heated_kick_loss(const uint8_t *p)
{
 const unsigned hp=half(p+0x54a);
 return hp&&!p[0x622]&&word(p+0x17b4)==12&&word(p+0x17ac)==hp+24u&&
    word(p+0x17ac)<=half(p+0x548);
}

/* Raw227 retains its factory-selected MD0 after a real room-weapon
 * release. Original439E54 selects234DE0 and the default short catch. */
static int registered_exchanged_grab_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 /* 439DC0[227-202] selects 234DE0, the default 50C grab.
  * The two deferred EM04s arrive through TXE0, not MD1's 7CC. */
 const int balcony=(s->pending_ai_pc==0x234d30||s->pending_ai_pc==0x236190)&&
    registered_balcony_unarmed(s,p);
 if(!balcony&&!registered_em27_resource_owner(s,p))return 0;
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const gh_enemy_timers *t=s->runtime.timers;
 const int street=gh_effect_registered_r101_em27_short_owner(m->b.model,&e->object.view)||
    registered_gate_actor(s,p);
 return (balcony||street||e->b.work->room==0x102||registered_em27_default_placement(s,p))&&
    e->request.dependency_kind==0x200&&e->request.dependency_flags==1&&
    e->initialize.model.occurrence==0&&word(p+0x1648)==0x200&&word(p+0x164c)==1&&
    (word(p+0x16c4)==0||word(p+0x16c4)==2)&&!word(p+0x6e4)&&!word(p+0x6e8)&&!word(p+0x6ec)&&
    t&&!t->held&&!t->room_weapon_factory&&!t->room_weapon_handle&&!t->room_weapon_stage&&
    e->resource.file_extent>=0x520&&gh_enemy_entry_model_has_registered_resource(m->b.model)&&
    !m->b.borrowed_resource_owner&&!m->b.borrowed_resource_entry&&!m->b.borrowed_resource_pools&&
    !m->b.borrowed_resource_handle&&!m->b.borrowed_resource_snapshot_known;
}
static int registered_default_grab_motion(const gh_enemy202_move *s)
{
    const gh_actor_motion *motion=s->runtime.motion;
    const gh_actor_motion_call *call=&s->substate67_motion;
    const gh_object_view *resource=&s->runtime.entry->resource;
    const size_t row=s->runtime.entry->request.dependency_kind==0x200?0x50c:0x7cc;
    return resource->bytes&&resource->file_extent_known&&resource->file_extent>=row+12&&
        resource->file_extent<=resource->size&&motion&&motion->bound&&motion->complete&&motion->sequence_valid&&
        motion->b.resource==resource->bytes&&motion->b.resource_bytes==resource->file_extent&&
        motion->b.model&&motion->b.model->motion_owner==motion&&
        /* 235670 passes the mirror from +17C3 on either side of a
         * pursuit. The installed 50C must retain that same C1. */
        (row==0x50c?completed_registered_motion_call(s,0,10,
             s->runtime.entry->object.view.bytes[0x17c3]?2u:0u):
         registered_exchanged_grab_owner(s,s->runtime.entry->object.view.bytes)?
             motion->flags==(s->runtime.entry->object.view.bytes[0x17c3]?2u:0u):!motion->flags)&&
        !motion->start_frame_bits&&
        motion->blend_frames==10&&motion->motion.offset==word(resource->bytes+row)&&
        (motion->sequence_offset==word(resource->bytes+row+4)||motion->sequence_offset==word(resource->bytes+row+8))&&
        (!call->active||(call->complete&&call->current==motion&&call->release_previous&&
         call->next.model==motion->b.model&&call->next.resource==resource->bytes&&
         call->next.resource_bytes==resource->file_extent&&call->motion_offset==motion->motion.offset&&
         call->candidate_offset==motion->sequence_offset));
}
/* Registered unarmed EM03 owns the original 234E24 rows independently
 * of mutable home mode; authenticate the acquired model/resource owner. */
static int registered_r102_em03_grab_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy||!registered_motion(&s->runtime))return 0;
    const gh_enemy_entry *entry=&s->enemy->entry;
    const gh_object_view *resource=&entry->resource;
    return entry==s->runtime.entry&&entry->object.view.bytes==p&&word(p+0x214)==entry->object.view.original_vtable214&&
        !word(p+0x6e4)&&!word(p+0x6e8)&&!word(p+0x6ec)&&
        gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model)&&
        entry->request.object_kind==0x202&&entry->request.dependency_kind==0x203&&
        !entry->request.dependency_flags&&
        ((entry->request.flags==0x04000000u&&entry->request.appearance==5)||
         r102_em03_stamp8(entry->b.work,p))&&
        resource->kind==0x202&&resource->bytes&&resource->file_extent_known&&
        resource->file_extent>=0x7d8&&resource->file_extent<=resource->size&&
        s->runtime.motion->b.resource==resource->bytes&&
        s->runtime.motion->b.resource_bytes==resource->file_extent&&
        !gh_enemy_timers_held_weapon(&s->enemy->timers)&&
        !gh_enemy_timers_room_weapon(&s->enemy->timers);
}
/* Original234D30 selects the same7CC leaf for canonical202 and203.
 * Certify the acquired model occurrence and ordinary resource, not the room,
 * appearance or the AI state which changes after the paired callback. */
static int registered_canonical_em02_grab_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy||!registered_motion(&s->runtime))return 0;
    const gh_enemy_entry *entry=&s->enemy->entry;
    const gh_actor_motion *motion=s->runtime.motion;
    const gh_actor_model *model=motion->b.model;
    const gh_object_view *resource=&entry->resource;
    const uint32_t dependency=entry->request.dependency_kind;
    if(entry!=s->runtime.entry||entry->object.view.bytes!=p||
       !gh_enemy_entry_model_is_default_counter(model)||(dependency!=0x202&&dependency!=0x203)||word(p+0x564)!=dependency||
       entry->request.dependency_flags||resource->kind!=0x202||!resource->bytes||
       !resource->file_extent_known||resource->file_extent<0x7d8||resource->file_extent>resource->size||
       motion->b.resource_bytes!=resource->file_extent||model->motion_owner!=motion||
       motion->b.borrowed_resource_owner||motion->b.borrowed_resource_entry||
       motion->b.borrowed_resource_pools||motion->b.borrowed_resource_handle||
       word(p+0x6e4)||word(p+0x6e8)||word(p+0x6ec)||
       gh_enemy_timers_held_weapon(&s->enemy->timers)||gh_enemy_timers_room_weapon(&s->enemy->timers))return 0;
    gh_bundle_entry md;
    return !gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",entry->initialize.model.occurrence,&md)&&
        md.bytes==model->script.bytes&&md.size==model->script.size;
}
static int arena_em00_unarmed(const gh_enemy202_move *,const uint8_t *);
static int arena_unarmed_pair_owner(const gh_enemy202_move *,const uint8_t *,unsigned);

static int registered_default_grab_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    const int canonical_em02=registered_exchanged_grab_owner(s,p)||registered_canonical_em02_grab_owner(s,p)||
        ((registered_em00_motion_owner(s,p)||arena_em00_unarmed(s,p))&&
         !word(p+0x6e4)&&!word(p+0x6e8)&&!word(p+0x6ec)&&
         !s->runtime.motion->b.borrowed_resource_owner&&!s->runtime.motion->b.borrowed_resource_entry&&
         !gh_enemy_timers_held_weapon(&s->enemy->timers)&&!gh_enemy_timers_room_weapon(&s->enemy->timers));
    if(!s->enemy||s->pending_ai_pc!=0x234d30||
       (!registered_released_formation_owner(s,p)&&!registered_r102_em03_grab_owner(s,p)&&!canonical_em02))return 0;
    if(half(p+0x2f4)==0x4b00)return p[0x2f6]<=1&&!p[0x2f7]&&
        (!canonical_em02||!p[0x2f6]||registered_default_grab_motion(s));
    return ((s->substate67_stage>=175&&s->substate67_stage<=180)||
            (s->substate67_stage>=5&&s->substate67_stage<=32))&&registered_default_grab_motion(s);
}

static int registered_unarmed_destination_kind(const gh_enemy202_move *s,const uint8_t *p,uint32_t mode)
{
    const gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_entry *entry=&enemy->entry;
    const gh_actor_motion *motion=&enemy->motion.motion;
    const uint32_t dependency=word(p+0x564);
    return word(p+0x16c4)==mode&&registered_motion(&s->runtime)&&
        entry==s->runtime.entry&&entry->object.view.bytes==p&&
        entry->request.object_kind==0x202&&!entry->request.dependency_flags&&
        entry->request.dependency_kind==dependency&&
        (dependency==0x200||dependency==0x202||dependency==0x203)&&
        entry->resource.kind==0x202&&entry->resource.file_extent_known&&
        entry->resource.file_extent<=entry->resource.size&&
        motion->b.resource_bytes==entry->resource.file_extent&&!word(p+0x6ec)&&
        !gh_enemy_timers_held_weapon(&enemy->timers)&&!gh_enemy_timers_room_weapon(&enemy->timers);
}

static int registered_unarmed_destination_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return registered_unarmed_destination_kind(s,p,1);
}

/* Mode 0 and mode 1 share the EM03 idle and approach branches after
 * 218C48. Neither 21263C nor the 435500 row switch selects by home mode. */
static int registered_md1_destination(const gh_enemy202_move *s,const uint8_t *p,uint32_t mode)
{
    return s->enemy&&word(p+0x564)==0x203&&s->runtime.entry->initialize.model.occurrence==1&&
        registered_unarmed_destination_kind(s,p,mode)&&registered_canonical_em02_grab_owner(s,p);
}

static int registered_md1_unarmed_walk(const gh_enemy202_move *s,const uint8_t *p)
{
    const uint32_t mode=word(p+0x16c4);
    return mode<=1&&registered_md1_destination(s,p,mode);
}

static int registered_own_motion_resource(const gh_enemy202_move *);

/* 2130C8 and 21A538 share this unarmed MD1 owner. The incoming
 * sequence differs between the two transitions. */
static int registered_md1_walk_owner(const gh_enemy202_move *s,const uint8_t *p,uint32_t mode)
{
    const gh_enemy_timers *t=s->runtime.timers;
    return registered_md1_destination(s,p,mode)&&t==&s->enemy->timers&&
        !t->held&&!t->loose&&!t->room_weapon_handle&&!t->room_weapon_factory&&
        !t->room_weapon_stage&&!t->room_weapon_drop_stage&&
        registered_own_motion_resource(s);
}

/* 24D55C consumes +608 as a countdown. Only the issued call retains
 * the randomized frame across 262AA8 and the following 21A538. */
static int registered_md1_rear_square(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!positive_hp(p)||word(p+0x17b4)!=3||word(p+0x17ac)!=half(p+0x54a)+3u||
       word(p+0x17ac)>half(p+0x548)||!registered_md1_walk_owner(s,p,0))return 0;
    const gh_actor_motion_invocation *call=&s->runtime.motion->original_call;
    return (!call->start_frame_bits||call->start_frame_bits==0x41200000u)&&
        (call->flags==0x40||call->flags==0x42)&&bound_recovery_row(s,0x540)&&
        completed_registered_motion_call(s,call->start_frame_bits,2,call->flags);
}

/* 24DA80 hands the same issued pair to 262AA8 and then 21A538.
 * A stale C1 must be rejected before either consumer draws. */
static int bound_md1_front_pair(const gh_enemy202_move *s,const uint8_t *p)
{
    return positive_hp(p)&&(bound_recovery_row(s,0x784)||bound_recovery_row(s,0x78c))&&
        completed_registered_motion_call(s,0,2,0);
}

static int registered_md1_front_pair(const gh_enemy202_move *s,const uint8_t *p)
{
    return registered_md1_walk_owner(s,p,0)&&bound_md1_front_pair(s,p);
}

static int registered_md1_idle_walk(const gh_enemy202_move *s,const uint8_t *p,int binding,int choosing)
{
    if(s->pending_ai_pc!=0x2130c8)return 0;
    const int tail=s->substate67_stage>=5&&s->substate67_stage<=32;
    /* 26E588 can set mode 6 and 1300 before opacity suspends the old
     * walk. Only the remaining tail still owns its 650/654 pair. */
    const int returning=tail&&word(p+0x2f4)==0x1300&&word(p+0x16c0)==0x43e10000;
    if(!registered_md1_walk_owner(s,p,returning?6:0))return 0;
    if(tail||choosing)return em02_locomotion_call(s,0);
    if(half(p+0x2f4)!=0x500||p[0x2f6]>1||p[0x2f7])return 0;
    if(p[0x2f6])return em02_locomotion_call(s,0);
    if(binding&&s->substate67_motion.active)return 1;
    const unsigned flags=s->runtime.motion->original_call.flags;
    return !(flags&~2u)&&completed_registered_motion_call(s,0,10,flags)&&bound_recovery_row(s,0x648);
}

/* Original 211CD0/212260/2123B8, 2131AC, 2137A8, 213F80 and
 * 2148AC/BC. Mode 2 can expire or reach the destination before the
 * next choice. The clip and +6EC owner are still the caller's. */
static int registered_em02_pursuit(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy||word(p+0x16c4)!=2||!registered_canonical_em02_grab_owner(s,p))return 0;
    const gh_enemy_timers *t=&s->enemy->timers;
    return s->runtime.timers==t&&!t->held&&!t->loose&&!t->room_weapon_handle&&
        !t->room_weapon_factory&&!t->room_weapon_stage&&!t->room_weapon_drop_stage&&
        !s->runtime.motion->b.borrowed_resource_snapshot_known&&equipped_resource_matches(s);
}
/* 435500[0] selects 2137A4 for unarmed MD4, as for MD1. A mode-zero
 * approach can begin with the completed 648 idle. During release only
 * the pending 660 call is authoritative. After 213A6C the new pair
 * survives a selector change until the caller's tail finishes. */
static int registered_md4_approach(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_enemy_timers *t=s->runtime.timers;
    if(!s->enemy||entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
       s->pending_ai_pc!=0x213710||entry->request.dependency_kind!=0x202||
       entry->initialize.model.occurrence!=4||!registered_unarmed_destination_kind(s,p,0)||
       !registered_canonical_em02_grab_owner(s,p)||!registered_own_motion_resource(s)||
       t!=&s->enemy->timers||t->held||t->loose||t->room_weapon_handle||
       t->room_weapon_factory||t->room_weapon_stage||t->room_weapon_drop_stage)return 0;
    if(s->substate67_stage&&s->substate67_stage!=72)return em02_locomotion_call(s,0);
    if(half(p+0x2f4)!=0x600||p[0x2f6]>1||p[0x2f7]||p[0x17c3]>1)return 0;
    if(p[0x2f6])return em02_locomotion_call(s,0);
    const gh_actor_motion_call *call=&s->substate67_motion;
    if(call->active)
        return s->substate67_stage==72&&recovery_call_has_row(s,0x660)&&
            call->release_previous&&!call->start_frame_bits&&call->blend_frames==10&&
            call->flags==(p[0x17c3]?2:0)&&call->next.model==s->runtime.motion->b.model&&
            call->next.work==entry->b.work&&call->next.resource_bytes==entry->resource.file_extent;
    const unsigned flags=s->runtime.motion->original_call.flags;
    return !(flags&~2u)&&bound_recovery_row(s,0x648)&&completed_registered_motion_call(s,0,10,flags);
}

static int registered_em02_capture(const gh_enemy202_move *,const uint8_t *,int);

static int registered_em02_pursuit_choice(const gh_enemy202_move *s,const uint8_t *p)
{
    /* 223470 calls the same selector at clip end and on the optional
     * Heat recheck. The original 6E8 call remains bound through 2705D8. */
    if(s->pending_ai_pc==0x223470&&word(p+0x2f4)==0x11800&&
       (s->substate67_stage==248||s->substate67_stage==253)&&
       (s->substate67_stage==248?p[0x436]==1:(half(p+0x3ac)&0x10)!=0))
        return registered_em02_capture(s,p,1);
    return registered_md4_approach(s,p)||(registered_em02_pursuit(s,p)&&em02_locomotion_call(s,0));
}
static int registered_em02_pursuit_step(const gh_enemy202_move *s,const uint8_t *p,uint16_t mode)
{
    return half(p+0x2f4)==mode&&!p[0x2f7]&&p[0x2f6]<=1&&registered_em02_pursuit(s,p)&&
        (!p[0x2f6]||em02_locomotion_call(s,0));
}

/* The 213E58 call still owns the 2137A4 pair even if the intervening
 * 2705D8 changed the actor state. Authenticate that call on both paths. */
static int bound_md1_approach(const gh_enemy202_move *s)
{
    const unsigned flags=s->runtime.motion->original_call.flags;
    return !(flags&~2u)&&bound_recovery_row(s,0x660)&&completed_registered_motion_call(s,0,10,flags);
}

static int registered_md1_approach_call(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->pending_ai_pc==0x213710&&registered_md1_unarmed_walk(s,p)&&bound_md1_approach(s);
}

static int registered_em02_after_drop(const gh_enemy202_move *s,const uint8_t *p);
/* A new invocation owns no row until 2A8578 finishes. On later updates
 * and on a paused return, retain the original 276468 choice and both C1
 * offsets even if the selector has changed the current action. */
static int released_em02_action(const gh_enemy202_move *s,const uint8_t *p,
    uint16_t state,size_t row,uint32_t start,unsigned blend)
{
    if(word(p+0x564)!=0x202||s->runtime.entry->initialize.model.occurrence!=4||
       !registered_em02_after_drop(s,p))return 0;
    if(!p[0x2f6]&&half(p+0x2f4)==state&&!p[0x2f7])return 1;
    if(!s->substate67_stage&&(half(p+0x2f4)!=state||p[0x2f6]!=1||p[0x2f7]))return 0;
    const uint16_t mirror=s->runtime.motion->original_call.flags;
    return (mirror==0||mirror==2)&&completed_registered_motion_call(s,start,blend,mirror)&&
        bound_recovery_row(s,row);
}
/* An expired mode-six return reaches the same unarmed selector as
 * an approach. Preserve the issued idle until 21F658 releases it. */
static int md1_home_ready(const gh_enemy202_move *s,const uint8_t *p)
{
    return !word(p+0x16c0)&&p[0x17c3]<=1&&registered_md1_walk_owner(s,p,6);
}

static int bound_em02_idle_pair(const gh_enemy202_move *s,unsigned mirror)
{
    return completed_registered_motion_call(s,0,10,mirror)&&
        (bound_recovery_row(s,0x648)||bound_recovery_row(s,0x650));
}

static int own_motion_resource(const gh_actor_motion_bindings *);

/* After 21262C chooses approach with an expired home timer, authenticate
 * the old idle, the pending release, then the issued 660/664 pair. */
static int md1_home_approach(const gh_enemy202_move *s,const uint8_t *p)
{
    if(s->pending_ai_pc!=0x213710||!md1_home_ready(s,p)||s->runtime.entry->resource.file_extent<0x668)return 0;
    if(p[0x2f6]||s->substate67_stage>=73)return bound_md1_approach(s);
    const gh_actor_motion_call *call=&s->substate67_motion;
    if(!call->active)return bound_em02_idle_pair(s,2u*p[0x17c3]);
    return s->substate67_stage==72&&recovery_call_has_row(s,0x660)&&!call->complete&&
        call->release_previous&&!call->start_frame_bits&&call->flags==2u*p[0x17c3]&&
        call->blend_frames==10&&call->next.model==s->runtime.motion->b.model&&
        call->next.work==s->runtime.entry->b.work&&own_motion_resource(&call->next)&&
        call->next.resource_bytes==s->runtime.entry->resource.file_extent;
}

/* 212634..212648 branches to 212670 for either dependency after a zero
 * choice. Both own the 648/650 idle records, including MD4 after release. */
static int registered_em02_destination_idle(const gh_enemy202_move *s,const uint8_t *p)
{
    if(s->pending_ai_pc!=0x211c08||!s->enemy)return 0;
    const uint32_t dependency=word(p+0x564);
    const unsigned md=s->runtime.entry->initialize.model.occurrence;
    unsigned mirror=p[0x17c3]?2u:0u;
    if(dependency==0x202&&md==4){
        /* The zero return selects by +564, not the home mode. Use the
         * mirror of the issued 211C08 call before the chooser ran. */
        if(!registered_em02_after_drop(s,p))return 0;
        mirror=s->runtime.motion->original_call.flags;
        if(mirror!=0&&mirror!=2)return 0;
    }else if(!registered_md1_unarmed_walk(s,p)){
        /* After 2112F0 the home timer has expired. The issued
         * unarmed 648/650 pair still enters 262AA8 at 212634. */
        /* The idle hands off to phase two. 212560 enters phase three
         * and 2125F4 can reset the phase when
         * facing the player. 21262C still consumes the same issued pair. */
        if(s->substate67_stage!=46||half(p+0x2f4)||p[0x2f6]>3||p[0x2f7]||
           !md1_home_ready(s,p))return 0;
    }
    return bound_em02_idle_pair(s,mirror);
}

static int ordinary_approach_range(const gh_enemy202_move *s,const uint8_t *p,float distance)
{
    const unsigned room=s->enemy->b.entry.work->room,stamp=half(p+0x640);
    const unsigned state=half(p+0x2f4);
    const int walking=!p[0x2f7]&&((state==0&&p[0x2f6]<=3)||
        ((state==0x500||state==0x600)&&p[0x2f6]<=1));
    /* 214274 calls the same selector from both chase variants. */
    const int chasing=s->pending_ai_pc==0x213ea8&&state==0x700&&p[0x2f6]==1&&p[0x2f7]<=1;
    /* These original callers share 262AA8. Authenticate the actual incoming
     * motion even when their native chooser has already changed raw state. */
    const gh_actor_motion *motion=s->runtime.motion;
    const gh_actor_motion_call *call=&s->substate67_motion;
    const gh_object_view *resource=&s->runtime.entry->resource;
    const int turn=s->pending_ai_pc==0x214298&&
        (s->substate67_stage==52||s->substate67_stage==56||
         s->substate67_stage==59||s->substate67_stage==61);
    const int sidestep=s->pending_ai_pc==0x2147d0&&s->substate67_stage==109;
    const int counter=s->pending_ai_pc==0x23afd8&&s->substate67_stage==109;
    const size_t row=counter?0x7c4:turn?0x67c:0x66c;
    const int original_pair=(turn||sidestep||counter)&&resource->bytes&&resource->file_extent>=row+(counter?8u:16u)&&
        ((motion->motion.offset==word(resource->bytes+row)&&motion->sequence_offset==word(resource->bytes+row+4))||
         (!counter&&motion->motion.offset==word(resource->bytes+row+8)&&motion->sequence_offset==word(resource->bytes+row+12)));
    const int invocation=!call->active||(call->complete&&call->current==motion&&
        call->next.model==motion->b.model&&call->next.resource==resource->bytes&&
        call->next.resource_bytes==resource->file_extent&&call->motion_offset==motion->motion.offset&&
        call->candidate_offset==motion->sequence_offset);
    const int manoeuvre=original_pair&&invocation&&motion->bound&&motion->complete&&motion->sequence_valid&&
        motion->b.model&&motion->b.model->motion_owner==motion&&!motion->start_frame_bits&&
        !motion->flags&&motion->blend_frames==(counter?3u:turn?5u:10u)&&
        (turn&&state==0x800?p[0x2f6]==1&&p[0x2f7]<=1:
         sidestep&&state==0x900?p[0x2f6]==1&&p[0x2f7]<=2:
         counter&&state==0x6900?p[0x2f6]==1&&p[0x2f7]<=1:1);
    const int grab=s->pending_ai_pc==0x234d30&&s->substate67_stage==180&&
        registered_default_grab_motion(s);
    const int released=(walking||chasing||manoeuvre||grab)&&registered_released_formation_owner(s,p);
    /* 2146F0/2147AC and the sidestep's 214D10 share 262AA8. Keep
     * the incoming pair and original blend (2146C0 vs 214BD8) even
     * when 2705D8 has already chosen the next state. */
    const int md1_move=(turn||sidestep||(counter&&state==0x6900&&number(word(p+0x173c))<=0&&number(word(p+0x600))<=0))&&
        manoeuvre&&(registered_md1_unarmed_walk(s,p)||(turn&&md1_home_ready(s,p)))&&
        completed_registered_motion_call(s,0,counter?3:turn?5:10,0);
    return isfinite(distance)&&distance>=0&&distance<=144.0f&&
        (released||(grab&&registered_exchanged_grab_owner(s,p))||registered_unarmed_destination_owner(s,p)||registered_released_triangle_reaction(s,p)||
         registered_md1_approach_call(s,p)||md1_home_approach(s,p)||md1_move||
         (s->pending_ai_pc==0x2130c8&&registered_md1_walk_owner(s,p,0)&&em02_locomotion_call(s,0))||
         (word(p+0x564)==0x203&&registered_em02_destination_idle(s,p))||
         (word(p+0x564)==0x203&&((room==0x100&&(stamp==19||(stamp==11&&p[0x1650]==5&&word(p+0x16c4)==6)))||
         (room==0x101&&stamp==13&&p[0x1650]==0)||r103_arena_em03(&s->enemy->entry)||
         r102_em03_stamp8(s->enemy->b.entry.work,p))));
}

/* The six unarmed MD2 locomotion callers all reach 262AA8. Match
 * their issued 2A8578 pairs. 2705D8 may already have replaced the AI
 * bytes when 214274 or the second turn check at 2147AC executes. */
static int registered_em0a_locomotion_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(word(p+0x564)!=0x20a||!s->enemy||s->runtime.entry!=&s->enemy->entry||
       s->runtime.motion!=&s->enemy->motion.motion||s->runtime.entry->object.view.bytes!=p||
       !positive_hp(p)||word(p+0x708)||s->enemy->timers.held||s->enemy->timers.room_weapon_handle||
       s->enemy->timers.room_weapon_stage||!gh_actor_motion_registered_em0a_resource(&s->runtime.motion->b))return 0;
    /* Preserve the separate 274150 hazard dependency. */
    const unsigned room=s->runtime.entry->b.work->room;
    return room!=0x200&&room!=0x204;
}

static int registered_em0a_front_reaction(const gh_enemy202_move *,const uint8_t *);

static int registered_em0a_locomotion_choice(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!registered_em0a_locomotion_owner(s,p))return 0;
    const uint16_t flags=s->runtime.motion->original_call.flags;
    if((flags&~2u)||!completed_registered_motion_call(s,0,s->pending_ai_pc==0x214298?5:10,flags))return 0;
    switch(s->pending_ai_pc){
    case 0x211c08:return bound_recovery_row(s,0x828)||bound_recovery_row(s,0x830);
    case 0x2130c8:return bound_recovery_row(s,0x830);
    case 0x213710:return bound_recovery_row(s,0x840);
    case 0x213ea8:return bound_recovery_row(s,0x838);
    case 0x214298:return bound_recovery_row(s,0x85c)||bound_recovery_row(s,0x864);
    case 0x2147d0:return bound_recovery_row(s,0x84c)||bound_recovery_row(s,0x854);
    default:return 0;
    }
}

static int registered_em0a_approach(const gh_enemy202_move *s,const uint8_t *p,unsigned mode)
{
    if(half(p+0x2f4)!=mode||p[0x2f6]>1||p[0x2f7])return 0;
    return p[0x2f6]?registered_em0a_locomotion_choice(s,p):registered_em0a_locomotion_owner(s,p);
}

static gh_actor_motion_status em0a_attack_choice_002634d0(gh_enemy202_move *s,
    uint8_t *p,float distance,unsigned heat,int *chosen,int md2_owner)
{
    gh_enemy_actor *enemy=s->enemy;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    if(((half(p+0x640)||p[0x1650]!=3)&&!md2_owner&&!r102_gate_em0a(enemy->b.entry.work,p)&&!r103_arena_em0a(&enemy->entry))||
       word(p+0x6ec)||gh_enemy_timers_weapon_kind(&enemy->timers))
        return stop(s,0x2634d0,GH_ACTOR_MOTION_UNSUPPORTED);
    float from[3],target[3],angle;
    uint32_t pc=0;
    if(!position(s->player,from)||!position(actor,target)||
       gh_player_target_angle_002da038(s->elf,s->elf_bytes,from,target,
        number(word(s->player->bytes+0x104)),number(0x40490fdb),&angle,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    angle=ordered_abs(angle);
    const float tolerance=heat==1?number(0x3f860a92):heat==2?number(0x3fc90fdb):
        heat<5?number(0x4016cbe4):number(0x40490fdb);
    if(angle>tolerance){
        if(!enemy->entry.b.work->language&&heat<3)return GH_ACTOR_MOTION_OK;
        fenv_t env;
        const float timer=number(word(p+0x171c)),rate=number(word(p+0x5a8));
        if(!isfinite(timer)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x26356c,GH_ACTOR_MOTION_UNSUPPORTED);
        const float next=sub(timer,rate);
        if(fesetenv(&env)||!isfinite(next))return stop(s,0x26356c,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x171c,bits(next));
        if(next>0)return GH_ACTOR_MOTION_OK;
    }else put(p+0x171c,heat<3?0x44160000u:0x43960000u);
    if(distance<(heat<2?4.0f:6.25f)){
        float height;
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x270d00,GH_ACTOR_MOTION_UNSUPPORTED);
        height=ordered_abs(sub(from[1],target[1]));
        if(fesetenv(&env)||!isfinite(height))
            return stop(s,0x270d00,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_game_mt random=enemy->b.entry.init->random;
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned attack=(!(draw&7u)&&height<=number(0x3dcccccdu))?0x4b:0x15;
        return commit_attack_0026ee40(s,p,random,heat,attack,100,0,chosen);
    }
    if(word(p+0x16e0)||angle>=number(0x3f060a92)||distance<=36||distance>=225)
        return GH_ACTOR_MOTION_OK;
    uint32_t draw;
    if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    int32_t choice;
    memcpy(&choice,&draw,4);
    const uint32_t route=word(p+0x16d4);
    if(choice%3&&!(route&0x800u)){
        put(p+0x16e0,30);
        return GH_ACTOR_MOTION_OK;
    }
    if(heat<5){
        if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    }else draw=0;
    put(p+0x16d4,route&~0x800u);
    put(p+0x16e0,300);
    enemy_decision(p,0,(draw&3u)?0x1a:0x19,0);
    *chosen=1;
    return GH_ACTOR_MOTION_OK;
}

static int r101_em03_stamp13(unsigned room,const uint8_t *p)
{
    return room==0x101&&word(p+0x564)==0x203&&half(p+0x640)==13&&!p[0x1650];
}

/* A present native factory witness is authoritative. Reject its stale or
 * contradictory registry/model before any old profile can admit it again. */
static int invalid_registered_motion_witness(const gh_enemy202_move *s)
{
    if(!s->enemy||!s->runtime.entry)return 0;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_model *model=&entry->initialize.model.model;
    if(!entry->initialize.model.resource&&!model->enemy_entry&&!model->native_identity&&!entry->handle)return 0;
    void *registered=NULL;
    if(entry!=&s->enemy->entry||!entry->b.pools||!entry->handle||
       gh_room_object_lookup(entry->b.pools,entry->handle,GH_ROOM_OBJECT_ENEMY,entry,&registered)||
       registered!=&entry->object||!s->runtime.motion||s->runtime.motion!=&s->enemy->motion.motion||
       s->runtime.motion->b.model!=model||s->runtime.motion->b.borrowed_resource_owner||
       s->runtime.motion->b.borrowed_resource_entry||s->runtime.motion->b.borrowed_resource_pools||
       s->runtime.motion->b.borrowed_resource_handle||!registered_motion(&s->runtime))return 1;
    const gh_object_view *resource=&entry->resource;
    gh_bundle_entry md;
    return !resource->bytes||!resource->file_extent_known||resource->file_extent>resource->size||
        (s->runtime.motion->b.resource_bytes!=resource->file_extent&&
         s->runtime.motion->b.resource_bytes!=resource->size)||
        gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",entry->initialize.model.occurrence,&md)||
        model->script.bytes!=md.bytes||model->script.size!=md.size;
}

/*262AA8 is shared by canonical unarmed EM00, including plain/deferred
 * constructors. Ownership follows actual MD0, not an EMS stamp or room. */
static int registered_em00_motion_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy||!registered_motion(&s->runtime))return 0;
    const gh_enemy_entry *entry=&s->enemy->entry;
    const gh_object_view *resource=&entry->resource;
    const gh_actor_model *model=s->runtime.motion->b.model;
    gh_bundle_entry md;
    return entry==s->runtime.entry&&entry->object.view.bytes==p&&
        entry->request.object_kind==0x202&&entry->request.dependency_kind==0x200&&
        !entry->request.dependency_flags&&word(p+0x564)==0x200&&
        entry->initialize.model.occurrence==0&&resource->kind==0x202&&
        resource->file_extent_known&&resource->file_extent<=resource->size&&
        s->runtime.motion->b.resource_bytes==resource->file_extent&&
        !gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",0,&md)&&
        model->script.bytes==md.bytes&&model->script.size==md.size;
}
static int registered_unarmed_em00_choice_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return registered_em00_motion_owner(s,p)&&!word(p+0x6ec)&&
        !gh_enemy_timers_held_weapon(&s->enemy->timers)&&!gh_enemy_timers_room_weapon(&s->enemy->timers);
}

/* Original25BCC0 selects528/530 once. Authenticate its bound producer
 * independently of later AI/HP/home changes in the remaining continuation. */
static int registered_em00_escape_counter_motion(const gh_enemy202_move *s)
{
 if(!s->runtime.entry||!registered_em00_motion_owner(s,s->runtime.entry->object.view.bytes)||
    !completed_registered_motion_call(s,0,0,0))return 0;
 const gh_actor_motion *motion=s->runtime.motion;
 const uint8_t *resource=s->runtime.entry->resource.bytes;
 if(s->runtime.entry->resource.file_extent<0x538)return 0;
 for(size_t row=0x528;row<=0x530;row+=8)
  if(motion->motion.offset==word(resource+row)&&motion->sequence_offset==word(resource+row+4))return 1;
 return 0;
}
static int own_motion_resource(const gh_actor_motion_bindings *b)
{
 return !b->borrowed_resource_owner&&!b->borrowed_resource_entry&&!b->borrowed_resource_pools&&
    !b->borrowed_resource_handle&&!b->borrowed_resource_snapshot_known;
}


/* The +6EC test at 257D30 reads the same live relation as 253DE8.
 * Its raw word remains zero while the runtime owns the attachment. */
/* The same unarmed MD1 stays registered from 253DE8 through 257948.
 * Keep the current Take distinct from the equipped 361 recovery. */
/* 254264 / 254308 replace 0701 before the Move tail runs.
 * A retry at 26EF60 still owns the old fall and must not select twice. */
static int registered_landing_selected(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->pending_ai_pc==0x253de8&&s->state1_phase==14&&
        s->substate67_stage>=7&&s->substate67_stage<=18&&
        !s->pending_transform_resource&&s->wait_resource.owner&&!half(p+0x54a)&&word(p+0x2f4)==0x102;
}

/* 28FCD8 doubles the SEQ-amplified Take a second time. On entry
 * check the swing in registered_unarmed_fall. After 254028 the
 * issued fall owns the sample and the original HP delta remains. */
static int md0_heat_fall_debit(const gh_enemy_entry *entry,const uint8_t *p)
{
    return entry->request.dependency_kind==0x200&&!entry->request.dependency_flags&&
        entry->b.work&&(entry->b.work->room==0x105||
         (entry->b.work->room==0x101&&entry->request.appearance==6&&p[0x1650]==6))&&
        entry->b.init&&entry->b.init->heat[0x10]&&
        !p[0x622]&&p[0x17b8]==1&&word(p+0x17b4)==24&&positive_hp(p)&&
        word(p+0x17ac)==half(p+0x54a)+48u&&word(p+0x17ac)<=half(p+0x548);
}

static int registered_unarmed_recovery(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_enemy_timers *t=s->runtime.timers;
    if(!s->enemy||entry!=&s->enemy->entry||t!=&s->enemy->timers)return 0;
    const int md0=entry->request.dependency_kind==0x200;
    if(md0){
        if(s->runtime.motion!=&s->enemy->motion.motion||!registered_unarmed_em00_choice_owner(s,p))return 0;
    }else if(entry->request.dependency_kind!=0x203||entry->request.dependency_flags||
       entry->initialize.model.occurrence!=1||entry->object.view.bytes!=p||
       word(p+0x564)!=0x203||!gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model))return 0;
    /* A live 253DE8 can release OM361 before a later kick. 257D30
     * selects the unarmed row on get-up, even while the item is live. */
    const int released=!md0&&word(p+0x17b4)==12&&
        ((!half(p+0x54a)&&!word(p+0x17ac))||
         ((half(p+0x2f4)==0xd01||half(p+0x2f4)==0x701||half(p+0x2f4)==0x1401)&&
          positive_hp(p)&&p[0x17b8]==1&&s->runtime.motion==&s->enemy->motion.motion))&&
        entry->b.work&&entry->b.work->room==0x101&&
        gh_registered_em03_loose361(entry,gh_enemy_timers_loose_weapon_runtime(t));
    if(entry->resource.file_extent<0x5f0||invalid_registered_motion_witness(s)||
       !same_wait_resource(s,entry)||!registered_own_motion_resource(s)||
       word(p+0x6ec)||word(p+0x6f0)||word(p+0x708)||t->held||(t->loose&&!released)||
       t->room_weapon_handle||t->room_weapon_factory||t->room_weapon_stage||t->room_weapon_drop_stage||
       p[0x2f6]>1||p[0x2f7]||p[0x17c3]>1||
       word(p+0x17ac)>half(p+0x548))return 0;
    const unsigned power=word(p+0x17b4);
    /* A repeated hit on the landed MD0 or MD1 can snapshot zero. On entry
     * registered_unarmed_fall still verifies the outgoing Take, then
     * the exact issued knockdown call owns the remaining phases. */
    if(!positive_hp(p)){
        if(half(p+0x54a)||(half(p+0x2f4)!=0x701&&!registered_landing_selected(s,p))||p[0x17b8]!=1||
           !gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model))return 0;
        const unsigned saved=word(p+0x17ac);
        /* 28FB88 clamps the doubled Heat damage, but 20A524 keeps
         * the raw Give power at +17B4. The bound fall still owns
         * the subsequent frames after the hit area expires. */
        if(md0)return power==12&&(saved<=12||(saved<=24&&entry->b.init&&
            entry->b.init->heat[0x10]&&p[0x17b9]==1&&p[0x17ba]==1&&
            p[0x17bb]==1&&p[0x17bc]==1&&p[0x17bd]==1));
        return (power==24&&saved&&saved<=24)||
            (power==12&&!saved&&(released||entry->b.work->room==0x105));
    }
    if(md0&&entry->resource.file_extent>=0x620&&md0_heat_fall_debit(entry,p))return 1;
    /* 20B6BC restores HP on a grounded counter. A flip selected
     * directly at 254414 keeps the last airborne debit instead. */
    if(half(p+0x2f4)==0x1401&&(!md0||s->pending_ai_pc!=0x253de8)){
        if(entry->resource.file_extent<0x620)return 0;
        const unsigned saved=word(p+0x17ac),hp=half(p+0x54a);
        /* 254414 can select 259A88 on the first landing of an
         * amplified MD1 fall. No second Take or refund has occurred. */
        if(!md0&&power==24)return saved==hp+power&&p[0x17b8]==1;
        if(power!=12)return 0;
        if(saved==hp)return 1;
        if(!md0||!entry->b.work||saved!=hp+power)return 0;
        const unsigned behavior=word(p+0x16d0);
        if(entry->b.work->room==0x101&&p[0x17b8]==1){
            /* 254414 can select the same landing flip while the
             * airborne arena group retains the pursuit flag. */
            const int side=entry->request.appearance==6&&p[0x1650]==6&&
                gh_enemy202_is_room_supported_profile(&entry->request,0x101);
            const unsigned movement=side?behavior&~0x20000000u:behavior;
            return movement==0x04200002u||(p[0x2f6]==1&&movement==0x00200002u);
        }
        return entry->b.work->room==0x105&&
            (behavior==0x24200102u||(p[0x2f6]==1&&behavior==0x20200102u));
    }
    return (power==24||(power==12&&(!md0||p[0x17b8]==1)))&&word(p+0x17ac)==half(p+0x54a)+power;
}
static int registered_md1_recovery(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_actor *enemy=s->enemy;
 const gh_enemy_entry *entry=s->runtime.entry;
 return enemy&&entry==&enemy->entry&&s->runtime.motion==&enemy->motion.motion&&
    s->runtime.timers==&enemy->timers&&entry->object.view.bytes==p&&
    entry->b.work&&entry->b.work->room==0x101&&entry->request.flags==1&&
    !entry->request.appearance&&gh_registered_em03_owner361(entry)&&
    !invalid_registered_motion_witness(s)&&same_wait_resource(s,entry)&&
    p[0x2f6]<=1&&!p[0x2f7]&&p[0x17c3]<=1&&!word(p+0x6f0)&&!word(p+0x708);
}
static int registered_md1_attached(const gh_enemy_entry *entry,const gh_enemy_timers *t)
{
 return t->held&&!t->loose&&gh_registered_equipment_owner(entry,gh_enemy_timers_held_weapon(t),0x361);
}

/* 257994 maps 200 and linked 227 to the same 2579C0 MD0 rows. At entry
 * the old clip can be a fall, counter or landing. Later consumers must
 * authenticate the newly bound 257D80 invocation. */
static int registered_em00_getup_resource(const gh_enemy202_move *s)
{
 const gh_enemy_entry *entry=s->runtime.entry;
 if(!entry||!s->enemy||!s->runtime.motion||!own_motion_resource(&s->runtime.motion->b))return 0;
 const gh_actor_model *model=&entry->initialize.model.model;
 const uint8_t *p=entry->object.view.bytes;
 if(entry->request.dependency_kind==0x203){
    const gh_enemy_timers *t=&s->enemy->timers;
    if(!t->held)return registered_unarmed_recovery(s,p);
    return registered_md1_recovery(s,p)&&positive_hp(p)&&s->runtime.motion->b.model==model&&
       entry->resource.file_extent>=0x7b4&&!t->room_weapon_stage&&!t->room_weapon_drop_stage&&
       !t->room_weapon_handle&&!t->room_weapon_factory&&registered_md1_attached(entry,t);
 }
 if(entry->request.dependency_flags){
    const gh_enemy_timers *t=&s->enemy->timers;
    if(half(p+0x2f4)==0x1401&&positive_hp(p)&&p[0x17c3]<=1&&p[0x17b8]==2&&
       word(p+0x17ac)<=half(p+0x548)&&((word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a))||
       ((word(p+0x17b4)==12||word(p+0x17b4)==24)&&word(p+0x17ac)==half(p+0x54a)+word(p+0x17b4)))&&
       registered_exchanged_pickup_owner(s,p)&&r102_armed_em27(s->enemy,p))return 1;
    if(half(p+0x2f4)==0xd01&&positive_hp(p)&&p[0x17c3]<=1&&word(p+0x17ac)<=half(p+0x548)&&
       (word(p+0x17b4)==24||word(p+0x17b4)==12)&&word(p+0x17ac)==half(p+0x54a)+word(p+0x17b4)&&
       registered_exchanged_pickup_owner(s,p)&&
       (r102_armed_em27(s->enemy,p)||gh_enemy_em27_unarmed_exchange(s->enemy)))return 1;
    return entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
       (registered_em27_resource_owner(s,p)||registered_balcony_unarmed(s,p))&&
       s->runtime.motion->b.model==model&&
       (gh_effect_registered_r101_em27_short_owner(model,&entry->object.view)||
        (half(p+0x2f4)==0x1401&&registered_gate_unarmed(s,p))||
        (positive_hp(p)&&(gh_enemy_em27_knockdown_owner(model)||
         (gh_enemy_em27_unarmed_exchange(s->enemy)&&p[0x17c3]<=1&&word(p+0x17b4)==12&&
          word(p+0x17ac)<=half(p+0x548)&&(word(p+0x17ac)==half(p+0x54a)+12u||
           (half(p+0x2f4)==0x1401&&word(p+0x17ac)==half(p+0x54a)))))))&&
       !word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(t)&&
       !t->room_weapon_stage&&!t->room_weapon_handle&&!t->room_weapon_factory;
 }
 return registered_em00_motion_owner(s,p)&&gh_enemy_entry_model_has_registered_resource(model);
}
static int registered_em00_getup_motion(const gh_enemy202_move *s)
{
 if(!registered_em00_getup_resource(s))return 0;
 const gh_actor_motion *m=s->runtime.motion;const gh_object_view *r=&s->runtime.entry->resource;
 if((m->original_call.flags!=0&&m->original_call.flags!=2)||r->file_extent<0x370||
    !completed_registered_motion_call(s,0,10,m->original_call.flags))return 0;
 const gh_enemy_timers *t=&s->enemy->timers;
 if(s->runtime.entry->request.dependency_kind==0x203){
    if(m->original_call.flags!=2*s->runtime.entry->object.view.bytes[0x17c3])return 0;
    if(t->held)return bound_recovery_row(s,0x7a4)||bound_recovery_row(s,0x7ac);
 }
 if(t->room_weapon_stage||t->room_weapon_factory||t->room_weapon_handle)
    return (gh_enemy_room363_attached(s->enemy)||(r102_armed_em27(s->enemy,s->runtime.entry->object.view.bytes)&&
        m->original_call.flags==2*s->runtime.entry->object.view.bytes[0x17c3]))&&
        (bound_recovery_row(s,0x7a4)||bound_recovery_row(s,0x7ac));
 for(size_t row=0x358;row<=0x368;row+=8)
  if(m->motion.offset==word(r->bytes+row)&&m->sequence_offset==word(r->bytes+row+4))return 1;
 return 0;
}
/* Only368's authored frame28 record queues this root particle.358/360
 * have empty FX tables; a same-shaped synthetic queue is not that producer. */
static int registered_em00_getup_part0(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!registered_em00_getup_motion(s)||half(p+0x3ae)!=1)return 0;
 const gh_object_view *r=&s->runtime.entry->resource;const gh_actor_motion *m=s->runtime.motion;
 if(m->motion.offset!=word(r->bytes+0x368)||m->sequence_offset!=word(r->bytes+0x36c)||
    m->sequence_offset>r->file_extent||r->file_extent-m->sequence_offset<0x20)return 0;
 const uint8_t *seq=r->bytes+m->sequence_offset;const size_t off=half(seq+0x14);
 static const uint8_t original[12]={255,255,255,255,28,0,128,88,2,0,1,0};
 if(seq[0x1c]!=1||half(seq+0x16)!=1||off>r->file_extent-m->sequence_offset||
    r->file_extent-m->sequence_offset-off<12||memcmp(seq+off,original,12))return 0;
 const uint8_t *q=p+0x3b0;
 return q[0]==0x58&&q[1]==2&&word(q+4)==UINT32_MAX&&!q[8]&&q[9]==1;
}
/* 25BCC0 has already paid the direct 50 HP strike. 274FE8 selects
 * either 257948 or 259A88 from this same terminal 528 sample. The
 * Take ledger still records the earlier punch before the grab. */
static int exchanged_escape_end(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_actor_motion *m=s->runtime.motion;
 return exchanged_escape_motion(s)&&bound_recovery_row(s,0x528)&&
    !half(p+0x568)&&!word(p+0x5f4)&&half(p+0x3ac)==0x208&&p[0x436]&&
    m->sequence_valid&&m->motion.frames&&m->sequence_time==m->motion.frames-1&&
    !memcmp(p+0x41c,&m->sequence_time,4)&&!memcmp(p+0x430,&m->sequence_time,4);
}

static int registered_em00_getup_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 if(half(p+0x2f4)!=0x0d01||p[0x2f7]||p[0x2f6]>1||!registered_em00_getup_resource(s))return 0;
 if(p[0x2f6])return registered_em00_getup_motion(s);
 if(gh_enemy_entry_model_is_r105_em27(s->runtime.motion->b.model)&&bound_recovery_row(s,0x528)){
    const gh_actor_motion_call *call=&s->substate67_motion;
    if(p[0x17c3]>1)return 0;
    if(!s->substate67_stage)return exchanged_escape_end(s,p);
    /* 2A8578 cleared original_call before the release callback paused.
     * Only the pending 2579C0 pair can resume it. */
    const gh_enemy_entry *e=s->runtime.entry;
    return s->pending_ai_pc==0x257948&&s->state1_phase==6&&!call->complete&&
       s->wait_resource.owner&&same_wait_resource(s,e)&&
       recovery_call_has_row(s,number(word(p+0x17cc))>0?0x358:0x368)&&
       !call->start_frame_bits&&call->blend_frames==10&&call->flags==2u*p[0x17c3]&&
       call->release_previous&&call->next.model==s->runtime.motion->b.model&&
       call->next.work==e->b.work&&own_motion_resource(&call->next)&&
       call->next.resource_bytes==e->resource.file_extent;
 }
 /* Otherwise the exchanged 227 enters from a finished mirrored fall.
  * Preserve the other MD0 entry paths from counters and landings. */
 if(s->runtime.entry->request.dependency_kind!=0x203&&
    !gh_enemy_entry_model_is_r105_em27(s->runtime.motion->b.model)&&
    !gh_enemy_entry_model_is_r103_balcony(s->runtime.motion->b.model)&&
    !gh_enemy_em27_unarmed_exchange(s->enemy)&&!r102_armed_em27(s->enemy,p))return 1;
 return p[0x436]&&bound_recovery_row(s,p[0x17c3]?0x5e8:0x5e0)&&
    completed_registered_motion_call(s,0,5,2*p[0x17c3]);
}
/* 236190 leaves the original no-release 518 pair until 25BCC0
 * selects 528 or 530. The new C1 releases the old sequence exactly once. */
static int exchanged_escape_entry(const gh_enemy202_move *s)
{
 const gh_enemy_entry *entry=s->runtime.entry;
 return s->enemy&&entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
    gh_enemy_entry_model_is_r105_em27(&entry->initialize.model.model)&&
    word(entry->object.view.bytes+0x564)==0x227&&half(entry->object.view.bytes+0x640)==2&&
    !word(entry->object.view.bytes+0x6ec)&&!gh_enemy_timers_weapon_kind(&s->enemy->timers)&&
    registered_motion(&s->runtime)&&own_motion_resource(&s->runtime.motion->b);
}

static int exchanged_escape_motion(const gh_enemy202_move *s)
{
 return exchanged_escape_entry(s)&&completed_registered_motion_call(s,0,0,0)&&
    (bound_recovery_row(s,0x528)||bound_recovery_row(s,0x530));
}

static int registered_em00_escape_counter_sequence(const gh_enemy202_move *s,const uint8_t *p)
{
 /* No record means the original loop reads no old MTB/SEQ; a resumed C
  * continuation must not reauthenticate a sampler which already returned. */
 return exchanged_escape_motion(s)||(registered_em00_motion_owner(s,p)&&
    (!half(p+0x3ae)||registered_em00_escape_counter_motion(s)));
}
static int registered_em00_escape_counter_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 if(half(p+0x2f4)==0x1d01&&p[0x2f7]==1&&exchanged_escape_entry(s)){
    if(p[0x2f6])return p[0x2f6]==1&&exchanged_escape_motion(s);
    const gh_actor_motion_call *call=&s->substate67_motion;
    if(call->active){
       /* 25BCC0 has already previewed damage and replaced the hold timer
        * with the lethal selector. Resume only that same pending C1. */
       const gh_enemy_entry *entry=s->runtime.entry;
       const gh_object_view *r=&entry->resource;
       const size_t row=half(p+0x568)?0x530:0x528;
       return s->pending_ai_pc==0x25bcc0&&s->substate67_stage==231&&half(p+0x568)<=1&&
          !call->complete&&call->current==s->runtime.motion&&call->next.model==&entry->initialize.model.model&&
          call->next.work==entry->b.work&&call->next.resource==r->bytes&&call->next.resource_bytes==r->file_extent&&
          own_motion_resource(&call->next)&&r->file_extent>=row+8&&call->motion_offset==word(r->bytes+row)&&
          call->candidate_offset==word(r->bytes+row+4)&&!call->start_frame_bits&&
          !call->blend_frames&&!call->flags&&call->release_previous==1;
    }
    return (int16_t)half(p+0x568)<1&&registered_motion_invocation(s,0,0,0,1,0)&&
       bound_recovery_row(s,0x518)&&gh_em27_hold_sample(s->runtime.motion,p);
 }
 return registered_unarmed_em00_choice_owner(s,p)&&
    half(p+0x640)==s->runtime.entry->request.entry_number&&p[0x1650]==s->runtime.entry->request.appearance&&
    half(p+0x2f4)==0x1d01&&
    p[0x2f7]==1&&p[0x2f6]<=1&&(!p[0x2f6]||registered_em00_escape_counter_motion(s));
}

/* 21FC4C follows the sampled attack, well after the first-frame effect.
 * Check the original pair and the actual interval flags on both sides of
 * the call to 262AA8, without probing a second time or advancing RNG. */
static int registered_gate_unarmed(const gh_enemy202_move *s,const uint8_t *p)
{
    return !p[0x2f7]&&registered_gate_actor(s,p);
}

static int registered_gate_actor(const gh_enemy202_move *s,const uint8_t *p)
{
    return p[0x2f7]<=1&&p[0x17c3]<=1&&registered_em27_resource_owner(s,p)&&
        s->runtime.motion==&s->enemy->motion.motion&&
        gh_enemy_entry_model_is_r101_gate_guard(s->runtime.motion->b.model)&&
        positive_hp(p)&&!word(p+0x6ec)&&!word(p+0x6f0)&&!word(p+0x708)&&
        !gh_enemy_timers_held_weapon(&s->enemy->timers)&&!gh_enemy_timers_room_weapon(&s->enemy->timers);
}

static int registered_em27_attack_sample(const gh_enemy202_move *s,const uint8_t *p)
{
    if(s->pending_ai_pc!=0x21a538||word(p+0x2f4)!=0x11500||p[0x17c3]>1)return 0;
    const gh_enemy_entry *e=s->runtime.entry;
    const int street=registered_em27_resource_owner(s,p)&&
        gh_effect_r101_em27_attack_owner(s->runtime.motion->b.model,&e->object.view)&&
        !word(p+0x6ec)&&!word(p+0x6f0)&&!word(p+0x708)&&
        !s->enemy->timers.held&&!s->enemy->timers.room_weapon_handle&&!s->enemy->timers.room_weapon_stage;
    if(!street&&!registered_balcony_unarmed(s,p)&&!registered_gate_unarmed(s,p))return 0;
    const gh_actor_motion *m=s->runtime.motion;
    if(gh_effect_registered_em27_long_source(m->b.model,&s->runtime.entry->object.view))
        return completed_interval_sample(m,p,6);
    if(!completed_registered_motion_call(s,0,10,2u*p[0x17c3]))return 0;
    /* All ordinary MD0 choices come from 21A538. Validate the frame
     * count and the whole interval track selected by the actual C1. */
    const gh_em27_short_attack *r=gh_em27_short_pair(m->b.resource,m->b.resource_bytes,
        m->motion.offset,m->sequence_offset,NULL);
    return r&&m->motion.frames==r->frames&&completed_interval_sample(m,p,r->intervals);
}

enum { MELEE_FOLLOWUP_STAGE=169, GRAB_FOLLOWUP_STAGE=180 };
static int registered_md1_melee_followup(const gh_enemy202_move *,const uint8_t *);
static int registered_md2_followup_sample(const gh_enemy202_move *,const uint8_t *);

static gh_actor_motion_status attack_choice_00262aa8(gh_enemy202_move *s,uint8_t *p,int *chosen)
{
    if(invalid_registered_motion_witness(s))return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_enemy_actor *enemy=s->enemy;
    gh_game_init_state *init=enemy->b.entry.init;
    const uint8_t *work=(const uint8_t*)enemy->b.entry.work,*manager=init->enemies;
    const float distance=number(word(p+0x618)),face=number(word(p+0x760));
    const uint32_t route=word(p+0x16d4);
    *chosen=0;
    const unsigned room=enemy->b.entry.work->room;
    const int side_arena=r101_arena_airborne(enemy);
    const int canonical_em00=registered_unarmed_em00_choice_owner(s,p);
    const int em00=word(p+0x564)==0x200&&(canonical_em00||room==0x100||room==0x102||r101_em00_stamp12(room,p)||
        r101_em00_stamp15(room,p)||r103_arena_em00(&enemy->entry)||side_arena);
    const int ordinary=em00&&
        (distance<=144.0f||!(word(p+0x16d0)&0x200000u));
    const int r101_box=r101_scenery_enemy(enemy->b.entry.work,p);
    const int r101_gate=r101_gate_exchanged_enemy(enemy->b.entry.work,p);
    /* 2146F0 calls on the last sample. 2147AC also calls while
     * turning, or after 2705D8 has cleared the finished action. */
    const int north_turn=s->pending_ai_pc==0x214298&&registered_north_exchange(s,p)&&
        (ended_em27_turn(s,p)||
         ((word(p+0x2f4)==0x10800||
           (word(p+0x2f4)==0x1010800&&s->substate67_stage==56&&word(p+0x16c4)==6))&&
          completed_registered_motion_call(s,0,5,2u*p[0x17c3])&&
          (bound_recovery_row(s,0xdc)||bound_recovery_row(s,0xe4))&&
          s->runtime.motion->motion.frames==11&&completed_interval_sample(s->runtime.motion,p,0)&&
          (s->substate67_stage==59||(s->substate67_stage==56&&card_attack_ended(s->runtime.motion,p,11,0)))));
    const int balcony_tail=r103_balcony_actor(&enemy->entry,p)&&ended_em27_turn(s,p);
    /* DECIDE in 23AFD8 also calls 262AA8 after its looping 39C
     * sample. Keep the issued MD0 call, including variant-one impulse. */
    const int balcony_guard=s->pending_ai_pc==0x23afd8&&s->substate67_stage==109&&
        half(p+0x2f4)==0x6900&&p[0x2f6]==1&&p[0x2f7]<=1&&p[0x17c3]<=1&&
        (registered_balcony_unarmed(s,p)||registered_north_exchange(s,p))&&bound_recovery_row(s,0x39c)&&
        completed_registered_motion_call(s,0,3,2u*p[0x17c3]);
    const int balcony_retry=exchanged_stride_return(s,p)||
        (s->pending_ai_pc==0x214de0&&s->substate67_stage==244&&half(p+0x2f4)==0xa00&&
         p[0x2f6]==1&&p[0x2f7]<=1&&p[0x17c3]<=1&&
         (registered_balcony_unarmed(s,p)||registered_north_exchange(s,p))&&completed_default_evade(s));
    /* 24E498 may run during recoil, or after 2705D8 cleared the
     * action. In the latter case require the corresponding last frame. */
    const int ended_front=s->pending_ai_pc==0x24da80&&s->state1_phase==22&&
        !word(p+0x2f4)&&registered_balcony_unarmed(s,p)&&
        ((bound_recovery_row(s,0x2e0)&&card_attack_ended(s->runtime.motion,p,58,0x10))||
         (bound_recovery_row(s,0x2e8)&&card_attack_ended(s->runtime.motion,p,81,0x10)));
    const int exchanged_front=s->pending_ai_pc==0x24da80&&s->state1_phase==22&&
        (word(p+0x2f4)==0x10101||ended_front)&&p[0x17c3]<=1&&
        (registered_balcony_unarmed(s,p)||(registered_north_exchange(s,p)))&&
        (word(p+0x17b4)==5||word(p+0x17b4)==12||word(p+0x17b4)==24)&&positive_hp(p)&&
        (word(p+0x17ac)==half(p+0x54a)+word(p+0x17b4)||
         heated_kick_loss(p))&&
        (bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8))&&
        completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&completed_interval_sample(s->runtime.motion,p,1);
    const int balcony_rear=s->state1_phase==37&&(word(p+0x2f4)==0x30101||
        (!word(p+0x2f4)&&card_attack_ended(s->runtime.motion,p,39,0x10)))&&
        registered_balcony_unarmed(s,p)&&positive_hp(p)&&
        (word(p+0x17b4)==12||word(p+0x17b4)==24||
         (word(p+0x17b4)==5&&enemy->entry.b.init->heat[0x10]&&word(p+0x17ac)<=half(p+0x548)))&&
        word(p+0x17ac)==half(p+0x54a)+word(p+0x17b4)&&registered_em27_triangle_rear_call(s,p);
    /* 257E64 calls 262AA8 on SEQ bit 10 of the same issued get-up.
     * The exchanged MD0 still carries the Take that knocked it down. */
    const int balcony_rise=s->pending_ai_pc==0x257948&&s->substate67_stage==236&&
        registered_balcony_unarmed(s,p)&&registered_em00_getup_motion(s)&&
        p[0x17c3]<=1&&(half(p+0x3ac)&0x10u)&&
        (word(p+0x2f4)==0x10d01||(word(p+0x2f4)==0x800&&
         card_attack_ended(s->runtime.motion,p,s->runtime.motion->motion.frames,0x10)))&&
        positive_hp(p)&&word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)+12u&&
        s->runtime.motion->flags==2u*p[0x17c3];
    /* 257E64 also runs in the 360 window after the 2508D8 wall
     * recovery. +17AC still includes the pulse and 28FB88 losses. */
    const int north_wall_rise=s->pending_ai_pc==0x257948&&s->substate67_stage==236&&
        registered_north_exchange(s,p)&&same_wait_resource(s,s->runtime.entry)&&
        word(p+0x17b4)==5&&word(p+0x17ac)==half(p+0x54a)+15u&&word(p+0x17ac)<=half(p+0x548)&&
        ((const uint8_t *)enemy->entry.b.work)[0x5b1]<=1&&
        completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&bound_recovery_row(s,0x360)&&
        completed_interval_sample(s->runtime.motion,p,2)&&half(p+0x3ac)==0x10&&
        (word(p+0x2f4)==0x10d01||((!word(p+0x2f4)||word(p+0x2f4)==0x800)&&
         card_attack_ended(s->runtime.motion,p,59,0x10)));
    const int arena_em27=r101_arena_em27(enemy->b.entry.work,p)||r103_balcony_movement(s,p)||
        balcony_rise||north_wall_rise||
        (word(p+0x564)==0x227&&registered_em27_default_idle(s,p))||
        balcony_retry||exchanged_front||balcony_rear||
        balcony_guard||balcony_tail||north_turn||(s->substate67_stage==MELEE_FOLLOWUP_STAGE&&registered_em27_attack_sample(s,p));
    /* The gate actors keep their approach route after the override timer
     * expires. 262AA8 then proceeds to the ordinary attack checks. */
    const uint32_t home_mode=word(p+0x16c4);
    const int area11_em02=(home_mode==2||home_mode==6)&&r102_at0b_em02(enemy->b.entry.work,p);
    const int east_em27=r102_east_em27(enemy->b.entry.work,p);
    const int gate_reinforcement=(home_mode==2||home_mode==6)&&r102_gate_actor(enemy->b.entry.work,p);
    /* The free AT02/AT03 actors share the ordinary 264204 selector. */
    const uint32_t dependency=word(p+0x564);
    const int side_em02_em03=side_arena&&
        (dependency==0x203||(dependency==0x202&&half(p+0x640)==0x27));
    const gh_boot_work *room_work=enemy->b.entry.work;
    const int free_r100_enemy=r100_at2_enemy(room_work,p)||r100_at3_enemy(room_work,p);
    const int r100_formation=distance<=144.0f&&(r100_at2_formation(room_work,p)||free_r100_enemy);
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,room);
    const int r200=gh_enemy201_is_r200_entry(&enemy->entry.request,room);
    /* AT06 EMS 6 and 7 use the generic near checks before the
     * dependency switch at 2631E8, including the height test. */
    const unsigned stamp=half(p+0x640);
    const int r200_at06=dependency==0x201&&(stamp==6||stamp==7);
    /* 44414C -> 263214 tests the near rear-reaction before the shared
     * 268068/ordinary selector. Both outcomes belong to this same call. */
    const int r200_em0c=dependency==0x20c&&stamp==12;
    const int r200_em00=dependency==0x200&&stamp==2&&!p[0x1650];
    if(r200&&(distance>144.0f||r200_em00||dependency==0x202||dependency==0x21a||
       r200_at06||r200_em0c)){
        if(number(word(p+0x16c0))<=0){
            float duration=number(word(p+0x1734));
            if(!isfinite(duration))return stop(s,0x262b20,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_actor_motion_status status=r200_enemy_hazard_00274150(s,p,&duration);
            if(status)return status;
        }
        if(distance>144.0f)return attack_choice_ordinary_far(s,p,distance,face,chosen);
        return attack_choice_common(s,p,distance,chosen);
    }
    /* Beyond the last 264204 band, 262AA8 still runs the common timers,
     * home-range and facing checks. Validate the issued unarmed pair
     * before using this path, even if the chooser has changed +2F4. */
    const float home_timer=number(word(p+0x16c0));
    /* 262AF8 tests the pending return before the distance selector.
     * 26E588 may already have changed the mode during a turn. */
    /* 24E4A8 can decline recovery while the 784/78C front reaction
     * is still bound. 262AA8 then uses the ordinary distance checks. */
    const int md1_front=s->pending_ai_pc==0x24da80&&s->state1_phase==22&&
        word(p+0x2f4)==0x10101u&&registered_md1_front_pair(s,p);
    /* 213EA8 also calls 262AA8 as its 658 chase enters the near bands. */
    const int chase_choice=s->pending_ai_pc==0x213ea8&&(word(p+0x2f4)==0x10700u||
        (s->substate67_stage==209&&word(p+0x2f4)==0x1010700u&&
         s->runtime.motion->motion.frames==75&&completed_interval_sample(s->runtime.motion,p,0)));
    /* 24D604 reaches 262AA8 after the delay roll. The MD1 rear
     * Square keeps the 540/544 pair and its 40 playback flag. */
    const int rear_square=s->pending_ai_pc==0x24c3c8&&s->state1_phase==40&&
        word(p+0x2f4)==0x30001u&&registered_md1_rear_square(s,p);
    const int md1_evade=s->pending_ai_pc==0x214de0&&s->substate67_stage==244&&
        word(p+0x2f4)==0x01010a00u&&registered_md1_evade_exit(s,p);
    const int md1_choice=md1_evade||md1_front||rear_square||registered_md1_melee_followup(s,p)||((((distance>144.0f||chase_choice)&&registered_md1_walk_owner(s,p,0))||
        (home_mode==6&&isfinite(home_timer)&&home_timer>0&&registered_md1_walk_owner(s,p,6)))&&
        em02_locomotion_call(s,0));
    /* Once outside twelve units the same idle enters the far path. */
    const int home_idle_far=distance>144.0f&&dependency==0x203&&home_mode==6&&
        registered_em02_destination_idle(s,p);
    const int locomotion=md1_choice||home_idle_far||registered_em02_equipped_choice(s,p)||registered_em02_pursuit_choice(s,p);
    if((canonical_em00||locomotion)&&number(word(p+0x16c0))<=0){
        /*274150 is originally a no-op outside200/204. Reuse its existing
         * scene-region consumer there before reading override1734. */
        if(room==0x200||room==0x204){
            float duration=number(word(p+0x1734));
            gh_actor_motion_status status=r200_enemy_hazard_00274150(s,p,&duration);
            if(status)return status;
        }
    }
    if(r104||r103_arena_boss(&enemy->entry)||ordinary_approach_range(s,p,distance)||ordinary||r101_em02_stamp5(room,p)||r101_em03_stamp0(room,p)||r101_box||r101_arena_em0f(enemy)||r100_formation||
       ((area11_em02||gate_reinforcement||east_em27||r101_gate||side_em02_em03||arena_em27)&&distance<=144.0f)||
       ((locomotion||r100_armed_em02(enemy,p))&&distance<=144.0f)||
       r100_stamp18_armed_approach(enemy,p)||r105_opening_enemy(enemy->b.entry.work,p)||
       r105_gate_approach(enemy->b.entry.work,p)){
        if(!isfinite(distance)||distance<0||!isfinite(face))
            return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
        return attack_choice_common(s,p,distance,chosen);
    }
    /* The real R100 EM02 flank uses the common home-range path. Its
     * attack bit is clear at 26314C, before the dependency dispatch. */
    const int far_em02=dependency==0x202&&half(p+0x640)==4&&p[0x1650]==2&&
        distance>144.0f&&(!(word(p+0x16d0)&0x200000u)||
        r100_at2_released_em02(&enemy->entry,p));
    if((area11_em02||gate_reinforcement)&&number(word(p+0x16c0))>0.0f){
        /* The original 262AF8 timer decision returns before the dependency selector. */
        enemy_decision(p,0,0x13,0);
        *chosen=1;
        return GH_ACTOR_MOTION_OK;
    }
    /* Original EM02 and EM03 share the 264204 range selector, which
     * returns without an attack outside the highest measured range. */
    const int r102_far=(area11_em02||gate_reinforcement||east_em27||
        r102_route_runner(enemy->b.entry.work,p))&&distance>144.0f;
    const int arena_em03_far=distance>144.0f&&(r103_arena_em03(&enemy->entry)||side_em02_em03);
    if(locomotion||em00||r102_far||r100_far_stamp18(enemy,p,distance)||arena_em03_far||((r101_gate||arena_em27)&&distance>144.0f)||
       r101_em03_stamp13(room,p)||
       (room==0x100&&(dependency==0x203||far_em02||(free_r100_enemy&&distance>144.0f))))
        return attack_choice_ordinary_far(s,p,distance,face,chosen);
    const int gate_em0a=r102_gate_em0a(enemy->b.entry.work,p);
    const int arena_em0a=r103_arena_em0a(&enemy->entry);
    /* 24DA80 also calls 262AA8 before the two-frame front reaction ends.
     * Its 9D0/9D8 pair still owns the actor when the selector runs. */
    const int md2_square=s->pending_ai_pc==0x24c3c8&&word(p+0x2f4)==0x10001&&
        registered_em0a_locomotion_owner(s,p)&&completed_registered_motion_call(s,0,2,0)&&
        (bound_recovery_row(s,0x9b0)||bound_recovery_row(s,0x9b8)||bound_recovery_row(s,0x9c0));
    /* 23B39C..23B3D0 tests 173C, then decrements 600. B74 can
     * still be playing when the second timer expires. */
    const int md2_counter=s->pending_ai_pc==0x23afd8&&s->substate67_stage==109&&
        half(p+0x2f4)==0x6900&&p[0x2f6]==1&&p[0x2f7]<=1&&p[0x17c3]<=1&&
        registered_em0a_locomotion_owner(s,p)&&bound_recovery_row(s,0xb74)&&
        number(word(p+0x173c))<=0&&number(word(p+0x600))<=0&&
        completed_registered_motion_call(s,0,3,2u*p[0x17c3]);
    /* 257948 calls the same selector from the SEQ 10 window before
     * replacing its get-up. The prior Take and the issued C1 still own it. */
    const int md2_rise=s->pending_ai_pc==0x257948&&s->substate67_stage==236&&
        p[0x2f6]==1&&!p[0x2f7]&&(half(p+0x3ac)&0x10u)&&registered_em0a_getup(s,p)&&
        p[0x17c3]<=1&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
        completed_interval_sample(s->runtime.motion,p,2);
    /* 2705D8 can select 0800 or leave the upstairs slider idle before
     * 257948 runs 262AA8. The completed get-up still owns SEQ 10. */
    const int md2_after_rise=s->pending_ai_pc==0x257948&&s->substate67_stage==236&&
        (word(p+0x2f4)==0x800||(!word(p+0x2f4)&&bound_recovery_row(s,0xb0c)&&
         gh_enemy_entry_model_has_r101_md2_recovery(s->runtime.motion->b.model)))&&
        p[0x436]&&half(p+0x3ac)==0x10&&
        registered_em0a_recovery_tail(s,p)&&completed_interval_sample(s->runtime.motion,p,2)&&
        completed_registered_motion_call(s,0,10,s->runtime.motion->flags)&&
        (s->runtime.motion->flags&~2u)==0;
    const int md2_owner=md2_rise||md2_after_rise||md2_square||md2_counter||
        registered_md2_followup_sample(s,p)||registered_em0a_locomotion_choice(s,p)||
        (s->pending_ai_pc==0x24da80&&p[0x2f6]==1&&registered_em0a_locomotion_owner(s,p)&&
         registered_em0a_front_reaction(s,p)&&completed_registered_motion_call(s,0,2,2u*p[0x17c3]));
    if(dependency!=0x20a||(room!=0x100&&!gate_em0a&&!arena_em0a&&!md2_owner))
        return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->substate67_stage==52||s->substate67_stage==61)return stop(s,0x273c38,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!isfinite(distance)||!isfinite(face))return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(number(word(p+0x16c0))>0||number(word(p+0x1734))>0){
        enemy_decision(p,0,number(word(p+0x16c0))>0?0x13:0x89,0);
        *chosen=1;
        return GH_ACTOR_MOTION_OK;
    }
    if((int32_t)word(manager+0x530)>0)return stop(s,0x26e258,GH_ACTOR_MOTION_UNSUPPORTED);
    if(distance>=16&&!(word(p+0x1644)&0x40000000u)&&(int32_t)word(p+0x16ec)<1){
        if((half(p+0x640)||p[0x1650]!=3)&&!gate_em0a&&!arena_em0a&&!md2_owner)
            return stop(s,0x26e588,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=enemy_home_range_0026e588(s,p,distance,chosen);
        if(status||*chosen)return status;
    }
    if(number(word(p+0x770))>0)enemy_decision(p,0,0x36,0);
    else{
        if((int16_t)half(s->player->bytes+0x54a)<=0||(word(work+0x5e4)&0x01000000u)||manager[0x5b5])
            return GH_ACTOR_MOTION_OK;
        if(manager[0x53d])enemy_decision(p,0,distance<2.25f?7:0x6c,distance<2.25f?1:0);
        else{
            if(distance<16&&!(route&0x40000000u)){
                if(s->player->size<0x69c||!s->player_aux_698_known||word(s->player->bytes+0x698))
                    return stop(s,0x262cdc,GH_ACTOR_MOTION_UNSUPPORTED);
                if(s->player_aux_698&&half(s->player_aux_698->bytes+0x2fe)==0x380){
                    put(p+0x16d4,route|0x40000000u);
                    enemy_decision(p,0,0x6c,1);
                    *chosen=1;
                    return GH_ACTOR_MOTION_OK;
                }
            }
            if(manager[0x53c])return GH_ACTOR_MOTION_OK;
            if(number(word(p+0x17cc))>0)enemy_decision(p,1,0x0f,0);
            else if((word(p+0x16d0)&2u)&&distance<49&&manager[0x53b])enemy_decision(p,0,0x6c,0);
            else{
                if(p[0x1864]||word(p+0x16dc)||(int32_t)word(manager+0x514)>0||
                   (!word(p+0x16ec)&&(int32_t)word(manager+0x510)>0)||
                   !(word(p+0x16d0)&0x200000u))return GH_ACTOR_MOTION_OK;
                float actor[3],target[3],turn;
                uint32_t pc=0;
                if(!position(&enemy->entry.object.view,actor)||!position(s->player,target))
                    return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
                fenv_t env;
                if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);
                float height=fabsf(sub(actor[1],target[1]));
                if(fesetenv(&env))return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);
                if(height>1.5f)return GH_ACTOR_MOTION_OK;
                memcpy(target,p+0x1690,12);
                if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                    number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                const unsigned heat=heat_category(s);
                if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
                if(fabsf(turn)>2.3561945f&&distance<6.25f){
                    enemy_decision(p,0,0x44,0);
                    *chosen=1;
                    return GH_ACTOR_MOTION_OK;
                }
                if(face>=1.3089969f&&(route&0x08000000u)){
                    uint32_t draw=0;
                    if(heat<5&&face>1.3089969f){
                        if(gh_game_mt_next_0030f348(&init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                        if(draw&1u){
                            put(p+0x16d4,route|1u);
                            enemy_decision(p,0,8,1);
                            *chosen=1;
                            return GH_ACTOR_MOTION_OK;
                        }
                    }
                    if(p[0x17b9]>=2&&p[0x17b9]<4&&distance<6.25f){
                        if(gh_game_mt_next_0030f348(&init->random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                        if((draw&3u)==1){s->substate67_stage=52;return stop(s,0x273c38,GH_ACTOR_MOTION_UNSUPPORTED);}
                    }
                    if(distance<=4&&!(route&0x10380u)){
                        enemy_decision(p,0,0x45,0);
                        *chosen=1;
                        return GH_ACTOR_MOTION_OK;
                    }
                    /* EM0A's jump-table slot enters 263214. When 268068
                     * returns zero, the original continues at 263464. */
                }
                static const float angular_limits[]={0,0.5235988f,1.0471976f,1.2217305f,1.5707964f,2.3561945f};
                if(fabsf(turn)>angular_limits[heat])return GH_ACTOR_MOTION_OK;
                return em0a_attack_choice_002634d0(s,p,distance,heat,chosen,md2_owner);
            }
        }
    }
    *chosen=1;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status enemy_door_ray_0024bb68(gh_enemy202_move *s,uint8_t *p,int *selected);

static gh_actor_motion_status continue_ordinary_00212670(gh_enemy202_move *s,uint8_t *p,float distance)
{
    gh_enemy_actor *enemy=s->enemy;
    const uint32_t rank=word(p+0x16d8),route=word(p+0x16d4);
    const float heading=number(word(p+0x768));
    if(!isfinite(heading))return stop(s,0x212670,GH_ACTOR_MOTION_UNSUPPORTED);
    if((route&0x08000000u)&&rank<3&&distance<16.0f&&heading>=number(0x3f860a92)){
        const float signed_heading=number(word(p+0x764));
        if(!isfinite(signed_heading))return stop(s,0x2126d4,GH_ACTOR_MOTION_UNSUPPORTED);
        enemy_decision(p,0,9,signed_heading>0?1:0);
        return GH_ACTOR_MOTION_OK;
    }
    const unsigned heat=heat_category(s);
    if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned close_rank=heat==1?1:heat==2?2:3;
    float radius=rank>5?144.0f:rank>=3?64.0f:rank<close_rank?number(0x404f5c28):25.0f;
    if(rank<3){
        put(p+0x5f4,0);
        if(heading>=number(0x3f860a92))radius=0;
    }
    if(distance>radius&&!word(p+0x5f4)){
        float actor[3],target[3],turn;
        uint32_t pc=0;
        memcpy(target,p+0x16a0,12);
        if(!position(&enemy->entry.object.view,actor)||
            gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(ordered_abs(turn)>number(0x3fc90fdb)){
            put(p+0x16d4,route|1u);
            enemy_decision(p,0,8,0);
        }else{
            const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,enemy->b.entry.work->room);
            unsigned next=r104&&distance>64.0f?0xb:6;
            if(distance<=36.0f){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!(draw&1u)&&(int32_t)word(p+0x16ec)<1&&!(route&0x04000000u))next=5;
            }
            enemy_decision(p,0,next,0);
        }
        return GH_ACTOR_MOTION_OK;
    }
    if(distance>radius)put(p+0x5f4,word(p+0x5f4)-1);
    else{
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x5f4,60u+20u*(draw%10u));
    }
    if(distance<(rank<(heat==5?100u:close_rank)?0.0f:9.0f)){
        enemy_decision(p,0,7,0);
        return GH_ACTOR_MOTION_OK;
    }
    s->substate67_stage=101;
    return GH_ACTOR_MOTION_OK;
}

static int same_wait_resource(const gh_enemy202_move *s,const gh_enemy_entry *e)
{
 const gh_object_source_witness *a=&s->wait_resource,*b=&e->resource.source;
 return !a->owner||(a->owner==b->owner&&a->owner_identity==b->owner_identity&&a->generation==b->generation&&
    a->bytes==b->bytes&&a->size==b->size&&a->kind==b->kind);
}

/* Shared own-resource EM20 invocation, independent of placement. The
 * constructor owns MD0/TM3 and its captured issued source after the parent
 * retires. Each consumer checks its own original motion call. */
static int registered_devil_resource(const gh_enemy202_move *s)
{
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 return !s->enemy&&e&&m&&same_wait_resource(s,e)&&gh_enemy_entry_has_registered_transform_resource(e)&&
    registered_motion(&s->runtime)&&m->b.model->motion_owner==m&&
    m->b.resource_bytes==e->resource.file_extent&&!m->b.borrowed_resource_owner&&
    !m->b.borrowed_resource_entry&&!m->b.borrowed_resource_pools&&
    !m->b.borrowed_resource_handle&&!m->b.borrowed_resource_snapshot_known;
}
static int registered_devil_rear_pair(const gh_enemy202_move *s,const uint8_t *p)
{
    return registered_devil_resource(s)&&s->runtime.entry->object.view.bytes==p&&
        p[0x17c3]<=1&&runtime_motion_invocation(s,0,2,0x40u|2u*p[0x17c3],1,1)&&
        bound_recovery_row(s,0x540);
}

static int registered_devil_front_motion(const gh_enemy202_move *s)
{
 return (s->pending_ai_pc==0x24c3c8||s->pending_ai_pc==0x24da80)&&
    registered_devil_resource(s)&&
    gh_actor_motion_bound_transform_front(s->runtime.motion,s->pending_ai_pc==0x24da80);
}
/* Both real23AFD8 C1 invocations, retained through their sampler/chooser. */
static int registered_devil_counter_pair(const gh_enemy202_move *s)
{
 if(!registered_devil_resource(s))return 0;
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const gh_object_view *r=&e->resource;const gh_actor_motion_invocation *c=&m->original_call;
 if(r->file_extent<0x1d60||!m->bound||!m->complete||!m->sequence_valid||
    m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent||!c->complete||!c->release_previous||
    c->model!=m->b.model||c->work!=e->b.work||c->resource!=r->bytes||c->resource_bytes!=r->file_extent||
    c->motion_offset!=m->motion.offset||c->candidate_offset!=m->sequence_offset||
    c->start_frame_bits||m->start_frame_bits||c->blend_frames!=m->blend_frames||
    c->flags!=(e->object.view.bytes[0x17c3]?2u:0u)||m->flags!=c->flags)return 0;
 const size_t row=c->blend_frames==3?0x1d50:c->blend_frames==10?0x1d58:SIZE_MAX;
 const uint8_t *p=e->object.view.bytes;
 if(half(p+0x2f4)==0x6900&&((p[0x2f6]<=1&&row!=0x1d50)||(p[0x2f6]==3&&row!=0x1d58)))return 0;
 return row!=SIZE_MAX&&c->motion_offset==word(r->bytes+row)&&c->candidate_offset==word(r->bytes+row+4);
}
static int registered_devil_counter_motion(const gh_enemy202_move *s)
{
 return s->pending_ai_pc==0x23afd8&&registered_devil_counter_pair(s);
}
static unsigned registered_devil_ranged_index(const gh_enemy202_move *s)
{
    return s->pending_ai_pc==0x2269f0&&registered_devil_resource(s)?
        gh_actor_motion_transform_ranged_effect(s->runtime.motion):0;
}

/* 211C08 idle and 213EA8 chase have the same C1/start0/mix10 contract.
 * 2140D0 uses a single pair, unlike the two idle rows. */
static int registered_devil_locomotion(const gh_enemy202_move *s,uint32_t pc)
{
 if(s->pending_ai_pc!=pc||!registered_devil_resource(s))return 0;
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const gh_object_view *r=&e->resource;const gh_actor_motion_invocation *call=&m->original_call;
 if(r->file_extent<0x1bd0||!m->bound||!m->complete||!m->sequence_valid||
    m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent||!call->complete||!call->release_previous||
    call->model!=m->b.model||call->work!=e->b.work||call->resource!=r->bytes||call->resource_bytes!=r->file_extent||
    call->motion_offset!=m->motion.offset||call->candidate_offset!=m->sequence_offset||
    call->start_frame_bits||m->start_frame_bits||call->blend_frames!=10||m->blend_frames!=10||
    call->flags!=(m->b.model->root.bytes[0x17c3]?2u:0u)||m->flags!=call->flags)return 0;
 if(pc==0x213ea8)return bound_recovery_row(s,0x1c00);
 return pc==0x211c08&&(bound_recovery_row(s,0x1bc0)||bound_recovery_row(s,0x1bc8));
}

static int registered_devil_idle_motion(const gh_enemy202_move *s)
{
 return registered_devil_locomotion(s,0x211c08);
}

/* 218AF8 calls262AA8 after the selector12 holding motion (C1), not
 * the idle211C08 C1. Authenticate that actual completed invocation. */
static int registered_devil_retreat_motion(const gh_enemy202_move *s)
{
 if(s->pending_ai_pc!=0x217980||!registered_devil_resource(s))return 0;
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const uint8_t *p=e->object.view.bytes;const gh_object_view *r=&e->resource;
 const gh_actor_motion_invocation *call=&m->original_call;
 const unsigned mirror=p[0x17c3]?2u:0u;
 return half(p+0x2f4)==0x1200&&p[0x2f6]==7&&r->file_extent>=0x1bc8&&
    m->bound&&m->complete&&m->sequence_valid&&m->motion.bytes==r->bytes&&
    m->motion.size==r->file_extent&&call->complete&&call->release_previous&&
    call->model==m->b.model&&call->work==e->b.work&&call->resource==r->bytes&&
    call->resource_bytes==r->file_extent&&call->motion_offset==word(r->bytes+0x1bc0)&&
    call->candidate_offset==word(r->bytes+0x1bc4)&&call->motion_offset==m->motion.offset&&
    call->candidate_offset==m->sequence_offset&&!call->start_frame_bits&&!m->start_frame_bits&&
    call->blend_frames==10&&m->blend_frames==10&&call->flags==mirror&&m->flags==mirror;
}

/* 23566C opens EM20 1D90 with mix10. 236CE4 binds the paired hold
 * at 1D98 with zero blend and flags. Both use C1/start0.
 * This is a native owner certificate, never an enemy-wrapper cast. */
static int registered_devil_grab_motion(const gh_enemy202_move *s)
{
 const int hold=s->pending_ai_pc==0x236c60;
 if((!hold&&s->pending_ai_pc!=0x234d30)||!registered_devil_resource(s))return 0;
 const uint32_t row=hold?0x1d98:0x1d90,blend=hold?0:10;
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const gh_object_view *r=&e->resource;const gh_actor_motion_invocation *c=&m->original_call;
 return r->file_extent>=row+8&&m->bound&&m->complete&&m->sequence_valid&&
    m->motion.bytes==r->bytes&&m->motion.size==r->file_extent&&c->complete&&c->release_previous&&
    c->model==m->b.model&&c->work==e->b.work&&c->resource==r->bytes&&c->resource_bytes==r->file_extent&&
    c->motion_offset==word(r->bytes+row)&&c->candidate_offset==word(r->bytes+row+4)&&
    c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
    !c->start_frame_bits&&!m->start_frame_bits&&c->blend_frames==blend&&m->blend_frames==blend&&
    c->flags==m->flags&&(hold?!c->flags:!(c->flags&~2u));
}

/* 21F5A4 opens the authored EM20 attack row with start0/blend10/C1.
 * The original selector is shared across rooms; authenticate its actual own
 * resource and completed call rather than a placement or legacy wrapper. */
static int registered_devil_attack_motion(const gh_enemy202_move *s)
{
 if(s->pending_ai_pc!=0x21a538||!registered_devil_resource(s))return 0;
 const gh_enemy_entry *e=s->runtime.entry;const gh_actor_motion *m=s->runtime.motion;
 const gh_object_view *r=&e->resource;const gh_actor_motion_invocation *c=&m->original_call;
 if(r->file_extent<0x1c4c||!m->bound||!m->complete||!m->sequence_valid||
    m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent||!c->complete||!c->release_previous||
    c->model!=m->b.model||c->work!=e->b.work||c->resource!=r->bytes||c->resource_bytes!=r->file_extent||
    c->motion_offset!=m->motion.offset||c->candidate_offset!=m->sequence_offset||
    c->start_frame_bits||m->start_frame_bits||c->blend_frames!=10||m->blend_frames!=10||
    c->flags!=m->flags||(c->flags&~2u))return 0;
 if(e->request.dependency_kind==0x221){
    unsigned effect;
    return gh_actor_motion_street_melee(m,&effect);
 }
 return (c->motion_offset==word(r->bytes+0x1c30)&&
          (c->candidate_offset==word(r->bytes+0x1c34)||c->candidate_offset==word(r->bytes+0x1c38)))||
        (c->motion_offset==word(r->bytes+0x1c44)&&c->candidate_offset==word(r->bytes+0x1c48));
}

static size_t devil_combo_row(unsigned phase)
{
 return phase==2?0x1c7c:phase==4?0x1c90:0x1ca4;
}

/* 21FD50 retains the last issued call until 3/5/7 advances. Rank
 * five selects +8, so compare the actual pair even on the next tick. */
static int registered_devil_combo_motion(const gh_enemy202_move *s,const uint8_t *p)
{
 if(s->pending_ai_pc!=0x21fd50||!registered_devil_resource(s)||p[0x17c3]>1||
    half(p+0x2f4)!=0x1600||p[0x2f7]||p[0x2f6]<3||p[0x2f6]>7)return 0;
 const gh_actor_motion *m=s->runtime.motion;
 const unsigned phase=(p[0x2f6]-1u)&~1u;
 const size_t row=devil_combo_row(phase);
 const uint8_t *r=m->b.resource;
 return m->b.resource_bytes>=row+12&&m->motion.offset==word(r+row)&&
    (m->sequence_offset==word(r+row+4)||m->sequence_offset==word(r+row+8))&&
    runtime_motion_invocation(s,0,phase==2?5:2,2u*p[0x17c3],1,1);
}

static int devil_combo_admission(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!registered_devil_resource(s)||p[0x17c3]>1)return 0;
 const gh_enemy_entry *entry=s->runtime.entry;
 const int standing=gh_enemy_entry_standing_transform(entry);
 const int street=entry->request.dependency_kind==0x221;
 if(entry->b.work->room!=0x105&&!standing&&!street)return 0;
 if(s->substate67_stage)return 1;
 if(word(p+0x2f4)==0x1600u){
    if(street)return (bound_recovery_row(s,0x1bc0)||bound_recovery_row(s,0x1bc8))&&
        runtime_motion_invocation(s,0,10,2u*p[0x17c3],1,1);
    /* 23D7D0 can choose 16 on the deflect clip's first SEQ10.
     * Keep the exact 1D60 call until the opening 21FD50 bind. */
    if(standing&&gh_actor_motion_bound_deflect(s->runtime.motion,0x1d60))
        return (half(p+0x3ac)&0x10u)&&runtime_motion_invocation(s,0,1,2u*p[0x17c3],1,1);
    /* 262AA8 can replace 24DA80 without an intervening idle.
     * The original 1D08 call remains bound until the first combo C1. */
    if(gh_actor_motion_bound_transform_front(s->runtime.motion,1))
        return runtime_motion_invocation(s,0,2,2u*p[0x17c3],1,1);
    /* 23AFD8 can also choose 16 before replacing its counter clip.
     * Its dispatch PC has changed. The recorded call has not. */
    if(registered_devil_counter_pair(s))return 1;
    return (bound_recovery_row(s,0x1bc0)||bound_recovery_row(s,0x1bc8))&&
        runtime_motion_invocation(s,0,10,2u*p[0x17c3],1,1);
 }
 return registered_devil_combo_motion(s,p);
}

static int registered_devil_air_landing(const gh_enemy202_move *s)
{
    const uint8_t *p=s->runtime.entry->object.view.bytes;
    return s->pending_ai_pc==0x2557f8&&registered_devil_resource(s)&&p[0x17c3]<=1&&
        gh_actor_motion_bound_transform_air(s->runtime.motion,1);
}

/* Devil 0220 within the rank >= 3 idle radius. Attack choice at 262AA8
 * consumes the rear reaction and melee or ranged draws before 212670. */
static gh_actor_motion_status devil_near_choice_00262aa8(gh_enemy202_move *s,uint8_t *p,
    int idle_caller,int *chosen)
{
    *chosen=0;
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_boot_work *work=entry->b.work;
    gh_game_init_state *init=entry->b.init;
    const uint8_t *manager=init->enemies;
    const float distance=number(word(p+0x618));
    const uint32_t route=word(p+0x16d4),behavior=word(p+0x16d0);
    const float behind=number(word(p+0x760)),face=number(word(p+0x768));
    const float guard=number(word(p+0x17cc));
    const int registered=idle_caller?registered_devil_idle_motion(s):
        (registered_devil_locomotion(s,0x213ea8)||registered_devil_retreat_motion(s)||registered_devil_attack_motion(s)||
         registered_devil_front_motion(s)||registered_devil_counter_motion(s)||registered_devil_air_landing(s)||
         registered_devil_combo_motion(s,p));
    if((entry->transform_owner&&!registered)||
        /* Both 220 and 221 use 263450, 26368C and 272670. */
        (work->room!=0x100&&!registered)||
        word(p+0x564)!=(registered?entry->request.dependency_kind:0x220)||
        !isfinite(distance)||distance<0||!isfinite(behind)||!isfinite(face)||!isfinite(guard)||
        word(p+0x6ec)||word(p+0x16c0)||word(p+0x1734)||word(p+0x770)||
        /* 293750 latches the R103 pair's turn request at 5A5. 29050C
         * publishes 5A2 only while both bosses live. 262BD4 checks 5B5
         * independently, even after the pair leaves the room. */
        manager[0x53b]||manager[0x53d]||manager[0x5b5]||
        (int32_t)word(manager+0x530)>0||(word((const uint8_t*)work+0x5e4)&0x01000000u)||
        s->player->size<0x69c||!s->player_aux_698_known||s->player_aux_698||word(s->player->bytes+0x698))
        return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 262CA4 calls the signed 293100 grab-counter predicate before attack draws. */
    if((int8_t)manager[0x53c]>0)return GH_ACTOR_MOTION_OK;
    if(manager[0x53c])return stop(s,0x293100,GH_ACTOR_MOTION_UNSUPPORTED);
    if(guard>0)return stop(s,0x270c78,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 212670's rank >= 3 branch yields a 64 or 144 squared approach
     * radius. Its retreat threshold is at most 9 in this distance band. */
    const unsigned rank=word(p+0x16d8);
    if(idle_caller&&!registered&&rank<3&&distance<=144.0f)
        return stop(s,0x212670,GH_ACTOR_MOTION_UNSUPPORTED);

    const int melee_distance=distance<9.0f;
    /* 272588 returns zero for dependency 0220 before searching for a weapon. */

    gh_game_mt random=init->random;
    uint32_t draw,delay=0,next_route=route;
    if((behavior&0x200000u)&&!p[0x1864]&&!word(p+0x16dc)&&
        (int32_t)word(manager+0x514)<=0&&(word(p+0x16ec)||(int32_t)word(manager+0x510)<=0)){
        float actor[3],player[3],target[3],turn;
        if(!position(&entry->object.view,actor)||!position(s->player,player))
            return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);
        const float height=ordered_abs(sub(actor[1],player[1]));
        if(fesetenv(&env)||!isfinite(height))
            return stop(s,0x2630f0,GH_ACTOR_MOTION_CALLEE);

        if(height<=1.5f){
            const unsigned category=heat_category(s);
            if(!category)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(target,p+0x1690,12);
            uint32_t pc=0;
            if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
                return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);

            if((route&0x08000000u)&&behind>=1.3089969f){
                draw=0;
                if(category<5&&gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                /* 26826C can still consume the second draw. 273C38
                 * rejects EM20's backward evade before making a ray. */
                if(!(draw&1u)&&p[0x17b9]>=2&&p[0x17b9]<4&&distance<6.25f&&
                   gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            }

            static const float actor_limit[]={0,0.5235988f,1.0471976f,1.2217305f,1.5707964f,2.3561945f};
            if(melee_distance&&ordered_abs(turn)<=actor_limit[category]){
                unsigned selector=0x15;
                if(category>=2){
                    if(gh_game_mt_next_0030f348(&random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(draw%5u==3)selector=0x16; /* 265E2C DIVU */
                }
                init->random=random;
                enemy_decision(p,0,selector,0);
                set_attack_timers_0026ee40(init,p,category,100);
                *chosen=1;
                return GH_ACTOR_MOTION_OK;
            }
            if(distance>16&&distance<225&&!word(p+0x16e0)&&ordered_abs(turn)<=actor_limit[category]){
                if(gh_game_mt_next_0030f348(&random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!(draw&3u)||(route&0x800u)){
                    next_route=route&~0x800u;
                    if(category!=1){
                        init->random=random;
                        put(p+0x16d4,next_route);
                        enemy_decision(p,0,0x23,2);
                        set_attack_timers_0026ee40(init,p,category,100);
                        *chosen=1;
                        return GH_ACTOR_MOTION_OK;
                    }
                }
                delay=30;
            }
        }
    }
    float idle_radius=rank>5?144.0f:64.0f,retreat_radius=9.0f;
    if(registered){
        const unsigned category=heat_category(s);
        if(!category)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(rank<3){
            idle_radius=(!rank||(category==2&&rank<2)||category>=3)?number(0x404f5c28):25.0f;
            if(face>=number(0x3f860a92))idle_radius=0;
        }
        static const unsigned retreat_rank[]={0,1,2,3,3,100};
        if(rank<retreat_rank[category])retreat_radius=0;
    }
    if(idle_caller&&distance<=idle_radius&&gh_game_mt_next_0030f348(&random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    init->random=random;
    if(delay)put(p+0x16e0,delay);
    if(next_route!=route)put(p+0x16d4,next_route);
    if(!idle_caller)return GH_ACTOR_MOTION_OK;

    if(distance>idle_radius){
        /* 212864 decrements only a running clock. Without a clock, 212890
         * starts the Devil approach, variant zero. Neither path draws. */
        const uint32_t timer=word(p+0x5f4);
        if(rank>=3&&timer)put(p+0x5f4,timer-1);
        else{
            if(rank<3)put(p+0x5f4,0);
            enemy_decision(p,0,0x12,0);
            *chosen=1;
        }
        return GH_ACTOR_MOTION_OK;
    }
    put(p+0x5f4,60u+20u*(draw%10u)); /* 2129AC DIVU */
    if((registered?distance<retreat_radius:melee_distance&&(heat_category(s)<5||word(p+0x16d8)>=100))){
        /* Original 212A50 retreats with variant 1 inside the rank's
         * squared 9-unit threshold when the attack choice returned zero. */
        enemy_decision(p,0,0x12,1);
        *chosen=1;
    }
    return GH_ACTOR_MOTION_OK;
}

/* 262AA8's original early decisions for dependency 0220 on the R100
 * far path. 212670 chooses the Devil's approach selector after a zero return. */
static gh_actor_motion_status devil_far_idle_00262aa8(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_boot_work *work=entry->b.work;
    const uint8_t *manager=entry->b.init->enemies;
    const float distance=number(word(p+0x618));
    const float go=number(word(p+0x16c0)),avoid=number(word(p+0x1734));
    const float hold=number(word(p+0x770)),guard=number(word(p+0x17cc));
    const int registered=registered_devil_idle_motion(s);
    if((entry->transform_owner&&!registered)||(work->room!=0x100&&!registered)||
        word(p+0x564)!=(registered?entry->request.dependency_kind:0x220)||!isfinite(distance)||distance<=144.0f||
        !isfinite(go)||!isfinite(avoid)||!isfinite(hold)||!isfinite(guard))
        return stop(s,0x262aa8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(go>0)enemy_decision(p,0,0x13,0);
    else if(avoid>0)enemy_decision(p,0,0x89,0);
    else if(hold>0)enemy_decision(p,0,0x36,0);
    else if(!(word((const uint8_t *)work+0x5e4)&0x01000000u)){
        if(manager[0x53d])enemy_decision(p,0,0x6c,0);
        else{
            if(guard>0)return stop(s,0x270c78,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!p[0x1864]&&!word(p+0x16dc)&&(int32_t)word(manager+0x514)<=0&&
                (word(p+0x16ec)||(int32_t)word(manager+0x510)<=0)&&
                (word(p+0x16d0)&0x200000u)){
                int chosen;
                const gh_actor_motion_status status=devil_near_choice_00262aa8(s,p,1,&chosen);
                if(status)return status;
                if(!chosen)s->substate67_stage=54;
                return GH_ACTOR_MOTION_OK;
            }
            const unsigned rank=word(p+0x16d8);
            const uint32_t timer=word(p+0x5f4);
            if(rank>=3&&timer){
                put(p+0x5f4,timer-1);
                s->substate67_stage=54;
                return GH_ACTOR_MOTION_OK;
            }
            if(rank<3)put(p+0x5f4,0);
            enemy_decision(p,0,0x12,0);
        }
    }else{
        /* 262AA8 returns zero while Work inhibits attacks. The movement
         * decision still runs in the original caller. */
        return stop(s,0x212670,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_door_jump_0024bda0(gh_enemy202_move *s,const gh_enemy_entry *entry,
    const void *elf,size_t elf_bytes)
{
    if(!s||!entry||!entry->b.work||!entry->object.view.bytes||entry->object.view.size<0x17d4||
        !entry->object.view.alias_f0)return GH_ACTOR_MOTION_ARGUMENT;
    s->frontier=0;
    uint8_t *p=entry->object.view.bytes;const gh_boot_work *work=entry->b.work;
    const uint32_t dependency=word(p+0x564);
    /* Actual24BDA0 exempts220..222 from staggering, but still excludes100. */
    if(work->room==0x100||((dependency<0x220||dependency>0x222)&&
       ((word((const uint8_t *)work+0x210)^word(p+0x17d0))&7u)!=0))
        return GH_ACTOR_MOTION_OK;

    float origin[3],target[3],turn;
    memcpy(origin,p+0x490,12);
    memcpy(target,p+0x16a0,12);
    const float heading=number(word(p+0x104));
    uint32_t pc=0;
    if(gh_player_target_angle_002da038(elf,elf_bytes,origin,target,
        heading,number(0x40490fdb),&turn,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(ordered_abs(turn)>number(0x3f060a92))return GH_ACTOR_MOTION_OK;

    const gh_title_player_view *actor=&entry->object.view;
    if(!s->scene_jump_at||!s->scene_jump_room.bytes||!position(actor,origin))
        return stop(s,0x2c2b58,GH_ACTOR_MOTION_UNSUPPORTED);
    float yaw;
    int found;
    if(gh_scene_at_find_jump_002c2b58(s->scene_jump_at,&s->scene_jump_room,(uint16_t)work->room,
        origin,target,&yaw,&found,&pc))return stop(s,pc?pc:0x2c2b58,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!found)return GH_ACTOR_MOTION_OK;

    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2da1f8,GH_ACTOR_MOTION_CALLEE);
    float delta=sub(yaw,heading);
    const float pi=number(0x40490fdb),tau=number(0x40c90fdb);
    if(delta>pi)delta=sub(delta,tau);
    if(delta<-pi)delta=add(delta,tau);
    if(fesetenv(&env)||!isfinite(delta))return stop(s,0x2da1f8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(ordered_abs(delta)<=number(0x3f490fdb)){
        memcpy(p+0x6d0,target,12);
        put(p+0x6e0,bits(yaw));
        enemy_decision(p,0,0x74,0);
    }
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status advance_substate0_00211c08(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_move_actor *actor_state=&s->runtime;
    gh_actor_motion *motion=actor_state->motion;
    const uint32_t dependency=word(p+0x564);
    const gh_boot_work *room_work=actor_state->entry->b.work;
    /* 434C70, 434E70 and 435070 dispatch 220 and 221 to the
     * same idle and turn rows in the matching em20 resource. */
    const int devil=dependency==0x220||dependency==0x221;
    if((dependency==0x221&&!actor_state->entry->transform_owner)||
       (devil&&actor_state->entry->transform_owner&&
        (actor_state->entry->request.dependency_kind!=dependency||!registered_devil_resource(s))))
        return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
    /* Continuing idle/turn frames must retain the genuine C1 invocation,
     * including the side originally supplied by276468. A pending Bind owns
     * its old clip until the real release/begin operation completes. */
    if(devil&&actor_state->entry->transform_owner&&
       (p[0x2f6]==1||p[0x2f6]==3)&&
       (!s->substate67_motion.active||s->substate67_motion.complete)&&
       !registered_devil_idle_motion(s))return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r102_em00=room_work->room==0x102&&dependency==0x200;
    const int r104_boss=gh_enemy203_is_r104_entry(&actor_state->entry->request,room_work->room);
    const int player_alive=(int16_t)half(s->player->bytes+0x54a)>0;
    const int r200=gh_enemy201_is_r200_entry(&actor_state->entry->request,room_work->room);
    const unsigned weapon=gh_enemy_timers_weapon_kind(actor_state->timers);
    const unsigned held=r200&&weapon==0x366?0:weapon;
    uint32_t pc=0;
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        switch(p[0x2f6]){
        case 0:
            put(p+0x16d0,(word(p+0x16d0)&~0x8000u)|0x402u);
            s->substate67_stage=40;
            break;
        case 1:s->substate67_stage=41;break;
        case 2:s->substate67_stage=47;break;
        case 3:s->substate67_stage=48;break;
        default:s->substate67_stage=46;break;
        }
    }
    if(s->substate67_stage==40||s->substate67_stage==47){
        const int turning=s->substate67_stage==47;
        size_t offset;
        switch(dependency){
        case 0x227:
            if(!r105_exchanged_enemy(room_work,p)&&
               !r101_scenery_enemy(room_work,p)&&!r101_gate_exchanged_enemy(room_work,p)&&
               !r102_east_em27(room_work,p)&&!r101_arena_em27(room_work,p)&&!r103_balcony_movement(s,p)&&
               !registered_em27_default_placement(s,p))
                return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            /* EM27 uses the default original clip pair. */
            offset=0x98;
            break;
        case 0x201:
            if(!r200)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            /* 211CBC is the underflow path for the ordinary stage-two cEm01. */
            /* fall through */
        case 0x200:offset=0x98;break;
        case 0x202:case 0x203:offset=0x648;break;
        case 0x20a:offset=0x828;break;
        case 0x20c:
            if(!r200)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=0x1eac;
            break;
        case 0x21a:
            if(!r200||half(p+0x640)||p[0x2f7])return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=0x10a8;
            break;
        case 0x20f:
            if(!s->enemy||!r101_arena_em0f(s->enemy))
                return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=0xd18;
            break;
        case 0x214:case 0x215:
            if(!r103_arena_boss(actor_state->entry))return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=0x10a8;
            break;
        case 0x220:case 0x221:offset=0x1bc0;break;
        case 0x250:
            if(!r104_boss||held)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=0x18f0;
            break;
        default:return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(turning){
            const int em02_turn=dependency==0x202||dependency==0x203;
            const int em0f_turn=s->enemy&&r101_arena_em0f(s->enemy);
            const int boss_turn=r103_arena_boss(actor_state->entry);
            if(dependency!=0x20a&&dependency!=0x200&&!em02_turn&&!devil&&
               dependency!=0x227&&!boss_turn&&!r104_boss&&!em0f_turn&&!(r200&&(dependency==0x201||dependency==0x20c||dependency==0x21a)))
                return stop(s,0x2120e8,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!s->substate67_motion.active){
                float actor[3],target[3],turn;
                if(!position(&actor_state->entry->object.view,actor)||!position(s->player,target)||
                    gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                        number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            /* This dependency selects the same clip for either turn sign. */
            offset=dependency==0x200||dependency==0x201||dependency==0x227?0xb0:em02_turn?0x650:devil?0x1bc8:
                r104_boss?0x18f8:(boss_turn||dependency==0x21a)?0x10b0:dependency==0x20c?0x1eb4:em0f_turn?0xd20:0x830;
        }
        if(word(p+0x6ec))return stop(s,turning?0x21251c:0x211ee8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(held)offset=turning?0x454:0x44c;
        const gh_object_view *resource=&actor_state->entry->resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(!resource->bytes||!resource->file_extent_known||
                resource->file_extent<offset+8||resource->file_extent>resource->size)
                return stop(s,0x211ee8,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+offset),word(resource->bytes+offset+4),
                0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        ++p[0x2f6];
        s->substate67_stage=turning?48:41;
    }
    if(s->substate67_stage>=48&&s->substate67_stage<=50){
        float actor[3],target[3],turn;
        if(!position(&actor_state->entry->object.view,actor)||!position(s->player,target))
            return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(s->substate67_stage==48){
            fenv_t env;
            const float yaw=number(word(p+0x104)),actor_rate=number(word(p+0x5a8));
            const float turn_rate=number(word((const uint8_t*)actor_state->entry->b.work+0x55c));
            if(!isfinite(turn_rate)||turn_rate<0||!isfinite(actor_rate)||actor_rate<0||
                !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(actor_rate,0.09817477f),turn_rate);
            gh_player_target_status status=gh_player_target_angle_002da038(
                s->elf,s->elf_bytes,actor,target,yaw,cap,&turn,&pc);
            float next=0;
            if(!status)next=add(yaw,turn);
            if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(next));
            s->substate67_stage=49;
        }
        if(s->substate67_stage==49){
            if(!actor_state->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
            int ended;
            gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
                *actor_state->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
            if(status)return stop(s,pc?pc:0x157c18,status);
            s->substate67_stage=50;
        }
        if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
            number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(fabsf(turn)<0.08726646f)p[0x2f6]=0;
        s->substate67_stage=46;
    }

    if(s->substate67_stage==41){
        int ended=0;
        if(!actor_state->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *actor_state->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended&&player_alive&&dependency==0x20a?42:43;
    }
    if(s->substate67_stage==42){
        uint32_t draw;
        if(word(p+0x6ec))return stop(s,0x211fb0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_game_mt_next_0030f348(&actor_state->entry->b.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if((draw&1u)&&!held){
            p[0x2f4]=0;p[0x2f5]=0x67;p[0x2f6]=0;p[0x2f7]=0;
        }
        s->substate67_stage=43;
    }
    if(s->substate67_stage==43){
        if(gh_player_root_rotation_0014f9f0(&actor_state->entry->object.view,actor_state->entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=44;
    }
    if(s->substate67_stage==44){
        if(gh_player_root_translation_0014f928(&actor_state->entry->object.view,actor_state->entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=45;
    }
    if(s->substate67_stage==45){
        float actor[3],target[3],turn;
        if(!position(&actor_state->entry->object.view,actor)||!position(s->player,target)||
            gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(fabsf(turn)>0.34906584f)p[0x2f6]=2;
        else{
            const uint8_t *manager=actor_state->entry->b.init->enemies;
            const float distance=number(word(p+0x618));
            if(manager[0x53d]&&distance>9){
                p[0x2f7]=1;p[0x2f5]=0x6c;p[0x2f4]=0;p[0x2f6]=0;
                s->substate67_stage=5;
            }else if(manager[0x53c]&&distance<16){
                p[0x2f5]=7;p[0x2f7]=1;p[0x2f4]=0;p[0x2f6]=0;
            }
        }
        if(s->substate67_stage==45)s->substate67_stage=46;
    }
    if(s->substate67_stage==53)return stop(s,0x26341c,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->enemy&&(s->substate67_stage==46||s->substate67_stage==52)){
        const uint8_t *manager=actor_state->entry->b.init->enemies;
        if(player_alive&&!manager[0x5b5]&&!manager[0x53c]){
            const float distance=number(word(p+0x618));
            if(distance>=0&&distance<=144){
                int chosen;
                gh_actor_motion_status status=devil_near_choice_00262aa8(s,p,1,&chosen);
                if(status)return status;
                if(!chosen)s->substate67_stage=54;
            }else{
                gh_actor_motion_status status=devil_far_idle_00262aa8(s,p);
                if(status)return status;
            }
        }
        if(s->substate67_stage!=54)s->substate67_stage=5;
    }
    if(!s->enemy&&s->substate67_stage==54){
        int selected=0;
        gh_actor_motion_status status=enemy_door_ray_0024bb68(s,p,&selected);
        if(status)return status;
        s->substate67_stage=selected?5:55;
    }
    if(!s->enemy&&s->substate67_stage==55){
        /* Original212BE0 still calls24BDA0 after a zero door-ray return.
         * Its room100 exclusion lives in the callee; a later pause must not
         * repeat the completed ray, attack selection or idle-clock draw. */
        gh_actor_motion_status status=gh_enemy_door_jump_0024bda0(s,s->runtime.entry,s->elf,s->elf_bytes);
        if(status)return status;
        s->substate67_stage=5;
    }
    if(!s->enemy&&s->substate67_stage==5)return advance_state0_tail(s,p);
    if(s->substate67_stage==46||s->substate67_stage==52){
        const uint8_t *manager=actor_state->entry->b.init->enemies;
        if(player_alive&&!manager[0x5b5]&&!manager[0x53c]){
            int chosen;
            gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
            if(status)return status;
            if(!chosen){
                const float distance=number(word(p+0x618));
                const uint32_t rank=word(p+0x16d8);
                const int r100_em0a=dependency==0x20a&&!half(p+0x640)&&p[0x1650]==3&&
                    actor_state->entry->b.work->room==0x100;
                const unsigned stamp=half(p+0x640);
                const int r100_far_em03=room_work->room==0x100&&dependency==0x203&&
                    ((stamp==19&&!p[0x1650])||(stamp==11&&p[0x1650]==5&&word(p+0x16c4)==6))&&
                    isfinite(distance)&&distance>144.0f;
                if(registered_unarmed_em00_choice_owner(s,p)||registered_em02_destination_idle(s,p)||registered_em0a_locomotion_choice(s,p)||r104_boss||r101_em00_stamp12(room_work->room,p)||r101_em00_stamp15(room_work->room,p)||
                    r101_em02_stamp5(room_work->room,p)||r101_em03_stamp0(room_work->room,p)||r101_em03_stamp13(room_work->room,p)||r102_em00||r103_arena_jumper(actor_state->entry)||r103_arena_boss(actor_state->entry)||
                    r103_arena_em0a(actor_state->entry)||r100_em0a||r102_gate_em0a(room_work,p)||
                    registered_em02_equipped_choice(s,p)||registered_em02_pursuit_choice(s,p)||
                    r100_stamp18_armed_approach(s->enemy,p)||r100_far_stamp18(s->enemy,p,distance)||
                    r100_far_em03||(distance>144.0f&&r100_at2_released_em02(actor_state->entry,p))||
                    (r200&&(distance>144.0f||(dependency==0x200&&stamp==2&&!p[0x1650])||
                    dependency==0x202||dependency==0x21a||(dependency==0x201&&(stamp==6||stamp==7))||
                    (dependency==0x20c&&stamp==12)))||ordinary_approach_range(s,p,distance)||
                    (r101_arena_airborne(s->enemy)&&(dependency==0x200||dependency==0x203||(dependency==0x202&&stamp==0x27)))||
                    r101_arena_em0f(s->enemy)||
                    r100_at2_formation(room_work,p)||r100_at2_enemy(room_work,p)||r100_at3_enemy(room_work,p)||
                    r101_scenery_enemy(room_work,p)||r101_gate_exchanged_enemy(room_work,p)||r102_area11_em02(room_work,p)||
                    r102_gate_reinforcement(room_work,p)||
                    r105_opening_enemy(room_work,p)||r102_east_em27(room_work,p)||r101_arena_em27(room_work,p)||r103_balcony_movement(s,p)||
                    (dependency==0x227&&registered_em27_default_idle(s,p))||
                    r105_gate_approach(actor_state->entry->b.work,p)||
                    (dependency==0x200&&actor_state->entry->b.work->room==0x100&&distance<=144.0f)){
                    status=continue_ordinary_00212670(s,p,distance);
                    if(status)return status;
                    if(s->substate67_stage!=101)s->substate67_stage=5;
                    goto close_tail;
                }
#ifdef GH_NATIVE_STARTUP_QA
                if(dependency==0x202&&s->enemy&&registered_motion(actor_state)){
                    fprintf(stderr,"QA_IDLE_AFTER_CHOICE {\"dep\":%u,\"md\":%u,\"home\":%u,\"mirror\":%u,"
                        "\"canonical\":%d,\"loose\":%d,\"released_owner\":%d,\"call\":%d,\"row648\":%d,\"row650\":%d}\n",
                        dependency,actor_state->entry->initialize.model.occurrence,word(p+0x16c4),p[0x17c3],
                        registered_canonical_em02_grab_owner(s,p),s->enemy->timers.loose!=NULL,registered_em02_after_drop(s,p),
                        completed_registered_motion_call(s,0,10,motion->original_call.flags),
                        bound_recovery_row(s,0x648),bound_recovery_row(s,0x650));
                }
#endif
                if(dependency!=0x200||distance<=144.0f)
                    return stop(s,0x212670,GH_ACTOR_MOTION_UNSUPPORTED);
                const uint32_t wait=word(p+0x5f4);
                if(rank>=3&&wait){
                    /* 212864 decrements the active timer. At this distance
                     * the later zero/9 proximity gate cannot pick a reaction. */
                    put(p+0x5f4,wait-1);
                    s->substate67_stage=101;
                    goto close_tail;
                }
                float actor[3],target[3],turn;
                memcpy(target,p+0x16a0,12);
                if(!position(&actor_state->entry->object.view,actor)||
                    gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                        number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                if(rank<3)put(p+0x5f4,0);
                const unsigned next=fabsf(turn)>1.5707964f?8:6;
                if(next==8)put(p+0x16d4,word(p+0x16d4)|1u);
                enemy_decision(p,0,next,0);
            }
        }
        s->substate67_stage=5;
    }
close_tail:
    if(s->substate67_stage==101){
        const uint8_t *work=(const uint8_t *)actor_state->entry->b.work;
        if((word(p+0x16d4)&0x08000000u)&&((word(work+0x210)^word(p+0x17d0))&7u)==0){
            float matrix[16],origin[4];
            memcpy(matrix,p+0x80,sizeof(matrix));
            if(gh_scene_at_apply_world_001508d8(matrix,(const float[3]){0,0,0.1f},origin))
                return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
            const float yaw=number(word(p+0x104));
            gh_player_target peer;
            gh_actor_motion_status status=enemy_peer_query(s,origin,yaw,number(0x3f860a92),NULL,&peer);
            if(status)return status;
            if(peer.handle){
                float actor[3],candidate[3],angle;
                if(!position(&actor_state->entry->object.view,actor)||!position(&peer.view,candidate))
                    return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,candidate,yaw,
                    number(0x40490fdb),&angle,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                enemy_decision(p,0,9,angle<0);
                s->substate67_stage=5;
                return advance_state0_tail(s,p);
            }
        }
        int selected;
        gh_actor_motion_status status=enemy_door_ray_0024bb68(s,p,&selected);
        if(status)return status;
        s->substate67_stage=!selected&&(r102_em00||r105_opening_enemy(room_work,p))?102:5;
    }
    if(s->substate67_stage==102){
        gh_actor_motion_status status=gh_enemy_door_jump_0024bda0(s,s->runtime.entry,s->elf,s->elf_bytes);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static int registered_motion(const gh_enemy_move_actor *actor)
{
    const gh_enemy_entry *entry = actor->entry;
    const gh_actor_motion *motion = actor->motion;
    return motion && gh_enemy_entry_model_is_registered(motion->b.model) &&
        motion->b.model->enemy_entry == entry && motion->b.work == entry->b.work &&
        motion->b.resource == entry->resource.bytes;
}

static gh_actor_motion_status advance_substate8_00214298(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_boot_work *work=enemy->b.entry.work;
    const int boss=r103_arena_boss(&enemy->entry);
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room);
    const int r200_turn=gh_enemy201_is_r200_entry(&enemy->entry.request,work->room)&&
        motion->b.work==work&&registered_motion(&s->runtime);
    /* 214298 selects by runtime emNo; registration authenticates the original
     * request, model and resource, including dependency200 -> runtime227. */
    const int em27=word(p+0x564)==0x227;
    if(em27&&!registered_motion(&s->runtime))
        return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(!s->substate67_stage){
        if(p[0x2f6]==0)s->substate67_stage=54;
        else if(p[0x2f6]==1){
            put(p+0x16d4,word(p+0x16d4)|1u);
            s->substate67_stage=55;
        }else s->substate67_stage=59;
    }
    if(s->substate67_stage==54){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            float actor[3],target[3],turn;
            memcpy(target,p+0x16a0,12);
            if(!position(&enemy->entry.object.view,actor)||
                gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                    number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
                return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x214298,GH_ACTOR_MOTION_CALLEE);
            float scale=mul(fabsf(turn),0.63661975f);
            if(fesetenv(&env))return stop(s,0x214298,GH_ACTOR_MOTION_CALLEE);
            put(p+0x600,bits(scale));
            int positive=p[0x17c3]?turn<=0:turn>0;
            size_t offset;
            switch(word(p+0x564)){
            case 0x227:
                /* Original 4359DC/435BDC select the default turn rows. */
                offset=positive?0xe4:0xdc;
                break;
            case 0x201:
                if(work->room!=0x200||(half(p+0x640)!=6&&half(p+0x640)!=7)||p[0x1650]||p[0x2f7]>1)
                    return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                /* dep0201 underflows both authored turn tables. */
                /* fall through */
            case 0x200:offset=positive?0xe4:0xdc;break;
            case 0x202:case 0x203:offset=positive?0x684:0x67c;break;
            case 0x20b:case 0x20c:case 0x20d:case 0x20e:case 0x218:
            case 0x245:case 0x246:case 0x247:case 0x24f:
                if(!r200_turn)return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                /* Original214298 shares this resource-row family with20A. */
                offset=positive?0x864:0x85c;break;
            case 0x21a:
                if(work->room!=0x200||half(p+0x640)||p[0x2f7]>1)
                    return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                /* Original 4359A0/435BA0 share EM0A's turn motion rows. */
                /* fall through */
            case 0x20a:offset=positive?0x864:0x85c;break;
            case 0x214:case 0x215:
                if(!boss)return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                offset=positive?0x10d4:0x10cc;
                break;
            case 0x250:
                if(!r104)return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                offset=positive?0x192c:0x1924;
                break;
            case 0x20f:
                if(!r102_route_runner(work,p)&&!r101_arena_em0f(enemy))
                    return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                offset=p[0x2f7]?0xd40:0xd28;
                if(positive)offset+=8;
                break;
            default:return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            const gh_object_view *resource=&enemy->entry.resource;
            if(!resource->bytes||!resource->file_extent_known||
                resource->file_extent<offset+8||resource->file_extent>resource->size)
                return stop(s,0x2146a8,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+offset),word(resource->bytes+offset+4),
                /* 2146C4 clears t1 for both twin turns (10CC/10D4). */
                0,5,p[0x17c3]?2:0,!r104&&word(p+0x564)!=0x201);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        ++p[0x2f6];
        put(p+0x16d4,word(p+0x16d4)|1u);
        s->substate67_stage=55;
    }
    if(s->substate67_stage==55){
        int ended;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?56:57;
    }
    if(s->substate67_stage==56||s->substate67_stage==52){
        int chosen;
        gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
        if(status)return status;
        s->substate67_stage=chosen?5:60;
    }
    if(s->substate67_stage==60){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=57;
    }
    if(s->substate67_stage==57){
        if(gh_player_root_rotation_scaled_0014f9f0(&enemy->entry.object.view,work,
            number(word(p+0x600)),GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=58;
    }
    if(s->substate67_stage==58){
        if(gh_player_root_translation_0014f928(&enemy->entry.object.view,work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=59;
    }
    if(s->substate67_stage==59||s->substate67_stage==61){
        if(!p[0x2f7]){
            const unsigned heat=heat_category(s);
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            const uint32_t rank=word(p+0x16d8);
            const uint32_t threshold=heat==2?2:heat==3||heat==4?3:heat==5?100:1;
            if(rank<threshold){
                int chosen;
                gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
                if(status){if(s->substate67_stage==52)s->substate67_stage=61;return status;}
            }
        }
        s->substate67_stage=5;
    }
    if(s->substate67_stage==53)return stop(s,0x26341c,GH_ACTOR_MOTION_UNSUPPORTED);
    return advance_state0_tail(s,p);
}


static gh_actor_motion_status advance_substate9_002147d0(gh_enemy202_move *s,uint8_t *p)
{
    enum { SELECT=102, BIND, TURN, STEP, CHOOSE, ROTATE, TRANSLATE, ATTACK };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    gh_boot_work *work=enemy->b.entry.work;
    uint32_t pc=0;
    const uint32_t dependency=word(p+0x564);
    const int em27=r105_exchanged_enemy(work,p)||r101_scenery_enemy(work,p)||
        r101_gate_exchanged_enemy(work,p)||r102_east_em27(work,p)||r101_arena_em27(work,p)||r103_balcony_movement(s,p)||
        (half(p+0x2f4)==0x900&&p[0x2f6]<=1&&registered_north_exchange(s,p));
    const int boss=r103_arena_boss(&enemy->entry);
    const int em0f=r101_arena_em0f(enemy);
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room);
    const int r200=dependency==0x21a&&!half(p+0x640)&&
        gh_enemy201_is_r200_entry(&enemy->entry.request,work->room);
    /* Original dep0201 uses the CC/D4 default sidestep clips. */
    const unsigned wave_stamp=half(p+0x640);
    const int r200_wave=work->room==0x200&&dependency==0x201&&(wave_stamp==6||wave_stamp==7)&&!p[0x1650];
    const int em0c_sidestep=dependency==0x20c&&
        gh_enemy201_is_r200_entry(&enemy->entry.request,work->room);
    if(em0c_sidestep&&(motion->b.work!=work||!registered_motion(&s->runtime)))
        return stop(s,0x2147d0,GH_ACTOR_MOTION_UNSUPPORTED);
    if((boss||r200||r200_wave||em0c_sidestep)&&p[0x2f7]>2)return stop(s,0x21481c,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        const int em0a=(work->room==0x100&&dependency==0x20a&&!half(p+0x640)&&p[0x1650]==3)||
            r102_gate_em0a(work,p)||r103_arena_em0a(&enemy->entry)||
            (dependency==0x20a&&!word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(&enemy->timers)&&
             half(p+0x2f4)==0x900&&p[0x2f6]<=1&&p[0x2f7]<=2&&
             (p[0x2f6]?registered_em0a_locomotion_choice(s,p):registered_em0a_locomotion_owner(s,p)));
        if(!boss&&!em27&&!em0a&&!em0f&&!r104&&!r200&&!r200_wave&&!em0c_sidestep&&dependency!=0x200&&dependency!=0x202&&dependency!=0x203)
            return stop(s,0x2147d0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        s->substate67_stage=p[0x2f6]==0?SELECT:p[0x2f6]==1?TURN:ATTACK;
    }
    if(s->substate67_stage==SELECT){
        if(word(p+0x6ec))return stop(s,0x214ba0,GH_ACTOR_MOTION_UNSUPPORTED);
        unsigned variant=p[0x2f7];
        if(variant==2){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            variant=draw&1u;
        }
        if(p[0x17c3])variant^=1u;
        s->reaction_resource_offset=gh_enemy_sidestep_row(dependency,variant!=0,
            gh_enemy_timers_weapon_kind(&enemy->timers)!=0);
        s->substate67_stage=BIND;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&enemy->entry.resource;
            const size_t offset=s->reaction_resource_offset;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<offset+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x214bd8,GH_ACTOR_MOTION_BOUNDS);
            const uint8_t *row=resource->bytes+offset;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(row),word(row+4),0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x604,0x42b40000);
        ++p[0x2f6];
        put(p+0x600,0x42b40000);
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        float origin[3],target[3],turn;
        const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
        const float work_rate=number(word((const uint8_t *)work+0x55c));
        fenv_t env;
        if(!position(actor,origin)||!position(s->player,target)||!isfinite(rate)||!isfinite(work_rate)||
            !set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(rate,number(0x3dc90fdb)),work_rate);
        gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            origin,target,yaw,cap,&turn,&pc);
        float next=status?0:add(yaw,turn);
        if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(next,&next))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(next));
        s->substate67_stage=STEP;
    }
    if(s->substate67_stage==STEP){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended&&p[0x2f7]!=2?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ATTACK;
    }
    /* Both slots at 435F60 return from this move before the ordinary chooser. */
    if(s->substate67_stage==ATTACK&&boss)s->substate67_stage=5;
    if(s->substate67_stage==ATTACK){
        const unsigned heat=heat_category(s);
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        const uint32_t threshold=heat==2?2:heat==3||heat==4?3:heat==5?100:1;
        if(word(p+0x16d8)<threshold){
            int chosen;
            gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
            if(status)return status;
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status advance_em03_approach_00215d40(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=170, PICK_RUN_VARIANT, TURN, SAMPLE, SELECT_EXIT, ROTATE, TRANSLATE,
           MEASURE_FACING, CHECK_RUN_VARIANT, CHECK_DISTANCE, ATTACK };
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *entry=runtime->entry;
    const gh_boot_work *work=entry->b.work;
    const gh_title_player_view *actor=&entry->object.view;
    gh_actor_motion *motion=runtime->motion;
    const float rate=number(word(p+0x5a8));
    uint32_t pc=0;
    if(!gh_enemy203_is_r104_entry(&entry->request,work->room)||!runtime->bindings->canonical_rate)
        return stop(s,0x215d40,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        s->substate67_phase=p[0x2f6];
        if(!p[0x2f6]){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x17d0,draw%5u);
        }
        s->substate67_stage=p[0x2f6]>5?ATTACK:!(p[0x2f6]&1)?BIND:p[0x2f6]==5?SAMPLE:TURN;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        const gh_object_view *resource=&entry->resource;
        const size_t row=0x1934+4u*s->substate67_phase;
        if(!call->active){
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x215d40,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                /* 215DD4/215E78/21600C pass raw t1=0: release the old SEQ. */
                0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        const unsigned phase=++s->substate67_phase;
        if(phase!=3)++p[0x2f6];
        s->substate67_stage=phase==3?PICK_RUN_VARIANT:phase==5?SAMPLE:TURN;
    }
    if(s->substate67_stage==PICK_RUN_VARIANT){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        p[0x2f7]=(uint8_t)(draw&1u);
        ++p[0x2f6];
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        float origin[3],target[3],turn;
        memcpy(target,p+0x16a0,sizeof(target));
        const float yaw=number(word(p+0x104));
        const float work_rate=number(word((const uint8_t *)work+0x55c));
        const float turn_rate=number(s->substate67_phase==1?0x3dc90fdb:0x3e490fdb);
        fenv_t env;
        if(!position(actor,origin)||!isfinite(rate)||!isfinite(work_rate)||
           !set_round(&env,FE_TOWARDZERO))return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(rate,turn_rate),work_rate);
        const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            origin,target,yaw,cap,&turn,&pc);
        float forward=status?0:add(yaw,turn);
        if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(forward,&forward))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(forward));
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(s->substate67_phase==1&&ended)++p[0x2f6];
        if(s->substate67_phase==3){
            const unsigned heat=heat_category(s);
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x215f04,GH_ACTOR_MOTION_CALLEE);
            const float stride=mul(rate,heat==5?0.6f:0.3f);
            if(fesetenv(&env)||!isfinite(stride))return stop(s,0x215f04,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x338,bits(stride));
        }
        s->substate67_stage=s->substate67_phase==5&&ended?SELECT_EXIT:ROTATE;
    }
    if(s->substate67_stage==SELECT_EXIT){
        const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=s->substate67_phase==3?MEASURE_FACING:ATTACK;
    }
    if(s->substate67_stage==MEASURE_FACING){
        float origin[3],target[3],angle;
        memcpy(target,p+0x1690,sizeof(target));
        if(!position(actor,origin)||gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            origin,target,number(word(p+0x104)),number(0x40490fdb),&angle,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        /* The original keeps the pre-selection angle for both distance checks. */
        s->substate67_phase=ordered_abs(angle)>number(0x3fc90fdb);
        s->substate67_stage=CHECK_RUN_VARIANT;
    }
    if(s->substate67_stage==CHECK_RUN_VARIANT){
        if(p[0x2f7]&&number(word(p+0x618))<25.0f){
            const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
            if(status)return status;
        }
        s->substate67_stage=CHECK_DISTANCE;
    }
    if(s->substate67_stage==CHECK_DISTANCE){
        if(s->substate67_phase||number(word(p+0x618))<6.25f){
            const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
            if(status)return status;
        }
        s->substate67_stage=ATTACK;
    }
    if(s->substate67_stage==ATTACK){
        int chosen;
        const gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static int registered_own_motion_resource(const gh_enemy202_move *s)
{
    const gh_actor_motion *motion=s->runtime.motion;
    if(!equipped_resource_matches(s)||motion->b.model->motion_owner!=motion||
       motion->b.borrowed_resource_owner||motion->b.borrowed_resource_entry||
       motion->b.borrowed_resource_pools||motion->b.borrowed_resource_handle||
       motion->b.borrowed_resource_snapshot_known)return 0;
    return 1;
}

/* 2112F0 does not use the spawn point, home mode or appearance to
 * select its pair. Admit only registered own ordinary models here. */
static int registered_home_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy)return 0;
    const gh_enemy_timers *t=&s->enemy->timers;
    if(t->room_weapon_factory||t->room_weapon_stage||t->room_weapon_handle)return 0;
    if(t->held){
        if(!registered_em02_equipped_owner(s,p))return 0;
    }else if(word(p+0x564)==0x200){
        if(!registered_unarmed_em00_choice_owner(s,p))return 0;
    }else if(word(p+0x564)==0x20a){
        /* 219EE0 ends the mode 6 walk at 2112F0. Both home
         * calls still use the returning MD2's own resource. */
        if(word(p+0x16c4)!=6||word(p+0x6ec)||!registered_em0a_locomotion_owner(s,p))return 0;
    }else if(word(p+0x564)==0x227){
        if(word(p+0x16c4)!=6||word(p+0x6ec)||s->runtime.entry!=&s->enemy->entry||
           s->runtime.motion!=&s->enemy->motion.motion||!registered_motion(&s->runtime)||
           (!gh_enemy_entry_model_is_r105_em27(s->runtime.motion->b.model)&&
            !registered_north_exchange(s,p)&&!registered_gate_unarmed(s,p)))return 0;
    }else if(!registered_canonical_em02_grab_owner(s,p))return 0;
    return registered_own_motion_resource(s);
}
static int registered_home_002112f0(const gh_enemy202_move *s,const uint8_t *p)
{
    if(half(p+0x2f4)!=0x300||p[0x2f6]>3||p[0x2f7]||!registered_home_owner(s,p))return 0;
    if(!(p[0x2f6]&1u))return 1;
    const gh_actor_motion *motion=s->runtime.motion;
    const unsigned flags=motion->original_call.flags;
    return !(flags&~2u)&&completed_registered_motion_call(s,0,10,flags)&&
        bound_recovery_row(s,gh_enemy_home_row(word(p+0x564),p[0x2f6]==3,0,s->enemy->timers.held!=NULL));
}

static gh_actor_motion_status advance_substate3_002112f0(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    const gh_title_player_view *view=&enemy->entry.object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_boot_work *work=enemy->b.entry.work;
    const unsigned dependency=word(p+0x564);
    const int periodic=((word((const uint8_t *)work+0x210)^word(p+0x17d0))&7u)==0;
    const float distance=number(word(p+0x618));
    uint32_t pc=0;
    const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
    const int r101_armed=word(p+0x16c4)==6&&r101_em03_stamp13(work->room,p)&&
        held&&held->weapon&&held->weapon->kind==0x361;
    const int r101_home=word(p+0x16c4)==6&&
        (r101_em00_stamp12(work->room,p)||r101_em00_stamp15(work->room,p)||r101_em02_stamp5(work->room,p)||r101_armed);
    const int east_em27_home=word(p+0x16c4)==6&&r102_east_em27(work,p);
    const gh_om_object *home_object=east_em27_home&&!held?gh_enemy_timers_room_weapon(&enemy->timers):NULL;
    const int returning_attached=home_object&&gh_registered_em27_home363(
        &enemy->entry.initialize.model.model,&home_object->view)==home_object;
    const unsigned home_stamp=half(p+0x640);
    const int r200_em1a=dependency==0x21a&&!home_stamp;
    const int r200_em02=dependency==0x202&&home_stamp==1;
    const int r200_em00=dependency==0x200&&home_stamp==2&&!p[0x1650]&&
        half(p+0x2f4)==0x0300&&p[0x2f6]<=3&&!p[0x2f7];
    const int r200_home=word(p+0x16c4)==6&&
        gh_enemy201_is_r200_entry(&enemy->entry.request,work->room)&&
        ((dependency==0x201&&home_stamp==0x0d)||(dependency==0x20c&&home_stamp==0x0c)||r200_em1a||r200_em02||r200_em00);
    const int west_em0a_home=work->room==0x100&&dependency==0x20a&&
        !half(p+0x640)&&p[0x1650]==3&&word(p+0x16c4)==6&&!p[0x2f7];
    if(!s->substate67_stage){
        /* 2112F0 uses the default EM00 98/9C idle row after the opening
         * actor completes the original mode 6 return. */
        const unsigned stamp=half(p+0x640);
        const int r100_opening_home=work->room==0x100&&!p[0x1650]&&
            ((dependency==0x200&&stamp==20)||(dependency==0x203&&stamp==19));
        const int return_home=word(p+0x16c4)==6&&(r100_opening_home||west_em0a_home||
            r102_gate_actor(work,p)||r102_at0b_em02(work,p)||east_em27_home||(dependency==0x203&&work->room==0x100&&p[0x1650]==5));
        if(!r101_home&&!return_home&&!r200_home&&(p[0x1650]!=2||(dependency!=0x200&&dependency!=0x202&&dependency!=0x203))&&
           !registered_home_002112f0(s,p))
            return stop(s,0x2112f0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        switch(p[0x2f6]){
        case 0:
        case 2:s->substate67_stage=79;break;
        case 1:s->substate67_stage=80;break;
        case 3:s->substate67_stage=85;break;
        default:s->substate67_stage=88;
        }
    }
    if(s->substate67_stage==79){
        const int turning=p[0x2f6]==2;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const int equipped=held&&registered_em02_equipped_owner(s,p)&&equipped_resource_matches(s);
            if(word(p+0x6ec)||(east_em27_home&&enemy->timers.room_weapon_handle&&!returning_attached)||
               (!r200_home&&!r101_armed&&!returning_attached&&!equipped&&gh_enemy_timers_weapon_kind(&enemy->timers)))
                return stop(s,turning?0x211978:0x21151c,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_object_view *resource=&enemy->entry.resource;
            int negative=0;
            if(turning){
                float actor[3],target[3],angle;
                if(!position(view,actor)||!position(s->player,target)||
                    gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                        number(word(p+0x104)),number(0x40490fdb),&angle,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                negative=angle<0;
            }
            if(dependency==0x265&&word(p+0x744))return stop(s,0x27ea50,GH_ACTOR_MOTION_UNSUPPORTED);
            const unsigned offset=gh_enemy_home_row(dependency,turning,negative,
                equipped||r101_armed||returning_attached);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<offset+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+offset),word(resource->bytes+offset+4),
                0,10,p[0x17c3]?2:0,!r101_home&&!r200_home&&!returning_attached);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!turning)put(p+0x5f0,10);
        p[0x2f6]++;
        s->substate67_stage=turning?85:80;
    }
    if(s->substate67_stage==80){
        const uint32_t cooldown=word(p+0x5f0);
        if(cooldown){
            put(p+0x5f0,cooldown-1u);
            s->substate67_stage=81;
        }else{
            put(p+0x16d0,word(p+0x16d0)|0x8000u);
            s->substate67_stage=number(word(p+0x24c))>0?82:87;
        }
    }
    if(s->substate67_stage==85){
        float actor[3],target[3],turn;
        fenv_t env;
        const float yaw=number(word(p+0x104)),actor_rate=number(word(p+0x5a8));
        const float turn_rate=number(word((const uint8_t *)work+0x55c));
        if(!position(view,actor)||!position(s->player,target)||!isfinite(actor_rate)||actor_rate<0||
            !isfinite(turn_rate)||turn_rate<0||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(actor_rate,0.09817477f),turn_rate);
        const gh_player_target_status status=gh_player_target_angle_002da038(
            s->elf,s->elf_bytes,actor,target,yaw,cap,&turn,&pc);
        const float next=status?0:add(yaw,turn);
        if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        float wrapped;
        if(gh_id_angle_reference_001f7d48(next,&wrapped))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(wrapped));
        s->substate67_stage=distance>900&&!periodic?87:86;
    }
    if(s->substate67_stage==81||s->substate67_stage==82||s->substate67_stage==86){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=s->substate67_stage==82?83:87;
    }
    if(s->substate67_stage==83){
        if(gh_player_root_rotation_0014f9f0(view,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=84;
    }
    if(s->substate67_stage==84){
        if(gh_player_root_translation_0014f928(view,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=87;
    }
    if(s->substate67_stage==87){
        float actor[3],target[3],turn;
        if(!position(view,actor)||!position(s->player,target)||
            gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(p[0x2f6]==1&&fabsf(turn)>0.34906584f)p[0x2f6]=2;
        else if(p[0x2f6]==3&&fabsf(turn)<0.08726646f)p[0x2f6]=0;
        s->substate67_stage=88;
    }
    if(s->substate67_stage==88){
        if(periodic&&(distance<64||word(p+0x16ec))){
            if(!position(s->player,s->path_target))
                return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x16d4,word(p+0x16d4)&~0x08000000u);
            s->route=(gh_enemy_route_call){0};
            s->substate67_stage=89;
        }else s->substate67_stage=number(word(p+0x16c0))>0?91:5;
    }
    if(s->substate67_stage==89){
        float actor[3];
        if(!position(view,actor))return stop(s,0x2a74e0,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=route_clear_002a74e0(s,p,actor);
        if(status)return status;
        s->pending_ai_pc=0x2112f0;
        if(number(word(p+0x510))<8||word(p+0x16ec)){
            put(p+0x16d0,(word(p+0x16d0)&~0x8000u)|2u);
            s->substate67_stage=90;
        }else s->substate67_stage=number(word(p+0x16c0))>0?91:5;
    }
    if(s->substate67_stage==90){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if((draw&1u)&&number(word(p+0x16c0))<=0&&(int32_t)word(p+0x16ec)<1){
            p[0x2f4]=0;p[0x2f5]=0x6b;p[0x2f6]=p[0x2f7]=0;
            s->substate67_stage=5;
        }else s->substate67_stage=91;
    }
    if(s->substate67_stage==91){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* 433170[0] -> 20FC7C is overridden by the native +6EC owner at
 * 21058C. 433170[4] -> 21025C uses the unarmed EM00 pair instead.
 * A stale attachment or an unrelated room object cannot supply +6EC. */
static int registered_default_entry_0020fbb8(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    if(half(p+0x2f4)!=0x100||p[0x2f6]>1||!registered_motion(&s->runtime)||
       !gh_enemy_entry_model_is_default_counter(motion->b.model)||
       !gh_enemy_entry_model_has_registered_resource(motion->b.model)||
       motion->b.model->motion_owner!=motion||entry->object.view.bytes!=p||
       entry->request.dependency_flags||motion->b.resource_bytes!=entry->resource.file_extent||
       motion->b.borrowed_resource_owner||motion->b.borrowed_resource_entry||
       motion->b.borrowed_resource_pools||motion->b.borrowed_resource_handle||
       s->enemy->timers.room_weapon_handle)return 0;
    if(word(p+0x564)==0x202&&!p[0x1650]&&!p[0x2f7]){
        /* 20FCB8 uses 648/9C, unlike the later 2113A4 idle (648/64C).
         * 21058C only replaces that pair when an attachment is live. */
        const gh_enemy_timers *t=&s->enemy->timers;
        if(t->held)return gh_registered_em02_attachment(entry,gh_enemy_timers_held_weapon(t),0x362);
        return !entry->request.appearance&&!t->room_weapon_factory&&!t->room_weapon_stage&&
            !motion->b.borrowed_resource_snapshot_known&&registered_canonical_em02_grab_owner(s,p);
    }
    return word(p+0x564)==0x200&&p[0x1650]==4&&p[0x2f7]==1&&
        !s->enemy->timers.held&&registered_unarmed_em00_choice_owner(s,p);
}

static gh_actor_motion_status advance_substate1_0020fbb8(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_title_player_view *actor=&enemy->entry.object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_boot_work *work=enemy->b.entry.work;
    const unsigned dependency=word(p+0x564);
    const unsigned appearance=p[0x1650];
    const unsigned weapon=gh_enemy_timers_weapon_kind(&enemy->timers);
    const int r200=gh_enemy201_is_r200_entry(&enemy->entry.request,work->room);
    /* The original 21058C tests +6EC. OM366 is retained in +6F0. */
    const int held=weapon!=0&&!(r200&&weapon==0x366);
    const int periodic=((word((const uint8_t *)work+0x210)^word(p+0x17d0))&7u)==0;
    const float distance=number(word(p+0x618));
    uint32_t pc=0;
    const int r105_exchange=r105_exchanged_enemy(work,p);
    const unsigned stamp=half(p+0x640);
    /* Original 20FBB8 selects these unarmed MD2 rows by appearance and
     * dependency. Registration supplies the resource owner in every room. */
    const int em0a_entry=dependency==0x20a&&
        appearance==enemy->entry.request.appearance&&
        (appearance==0||appearance==1||appearance==5)&&
        registered_motion(&s->runtime)&&
        gh_actor_motion_registered_em0a_resource(&motion->b);
    const int em0a_appearance5=dependency==0x20a&&appearance==5;
    const int em0f_appearance0=dependency==0x20f&&appearance==0;
    const int em27_appearance0=dependency==0x227&&appearance==0;
    const int common_appearance1=appearance==1&&(dependency==0x200||dependency==0x203);
    const int appearance1_em03=dependency==0x203&&appearance==1&&
        ((work->room==0x105&&stamp==6)||(work->room==0x101&&stamp==0));
    const int r101_appearance4=work->room==0x101&&appearance==4&&
        ((stamp==5&&dependency==0x202)||((stamp==9||stamp==10||stamp==11)&&dependency==0x227)||
         (stamp==12&&dependency==0x200));
    const int registered_entry=((dependency==0x202&&!appearance)||(dependency==0x200&&appearance==4))&&
        registered_default_entry_0020fbb8(s,p);
    const int appearance4_entry=r101_appearance4||(registered_entry&&appearance==4);
    const int r105_entry=r105_exchange||appearance1_em03||appearance4_entry;
    const int r105_stamp8=work->room==0x105&&stamp==8&&dependency==0x202&&appearance==0;
    const int unarmed_em02=dependency==0x202&&appearance==0&&
        ((work->room==0x100&&(stamp==29||stamp==32))||
         (work->room==0x102&&(stamp==23||stamp==25)));
    const int r102_armed_em00=work->room==0x102&&stamp==0x0a&&dependency==0x200&&appearance==9;
    const int r104_boss=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room);
    const int r103_minion=appearance==24&&stamp>=2&&
        gh_enemy204_is_r103_entry(&enemy->entry.request,work->room);
    if(dependency==0x20a&&(appearance==0||appearance==1||appearance==5)&&!em0a_entry)
        return stop(s,0x20fbb8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        if((r105_stamp8||unarmed_em02||r103_minion||r104_boss)&&held)return stop(s,0x210590,GH_ACTOR_MOTION_UNSUPPORTED);
        if(r105_entry&&(p[0x2f6]>1||held))
            return stop(s,p[0x2f6]>1?0x210a58:0x210590,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!(((appearance==0||appearance==5)&&(dependency==0x200||dependency==0x203))||
            ((appearance==9&&dependency==0x202)||r102_armed_em00)||em0a_appearance5||em0f_appearance0||em27_appearance0||
            common_appearance1||em0a_entry||registered_entry||r105_entry||r105_stamp8||unarmed_em02||r103_minion||r104_boss||r200))
            return stop(s,0x20fbb8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        switch(p[0x2f6]){
        case 0:
            put(p+0x16d0,word(p+0x16d0)|0x8000u);
            s->substate67_stage=62;
            break;
        case 1:s->substate67_stage=63;break;
        case 2:{
            uint32_t flags=word(p+0x16d0)&~0x8000u;
            if(!(flags&0x20000000u)&&number(word(p+0x16c0))<=0)flags|=2u;
            put(p+0x16d0,flags);
            s->substate67_stage=72;
            break;
        }
        case 3:s->substate67_stage=73;break;
        default:s->substate67_stage=5;
        }
    }
    if(s->substate67_stage==62||s->substate67_stage==72){
        const int enter=s->substate67_stage==62;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(enter&&word(p+0x6ec)&&!(r102_armed_em00&&held))
                return stop(s,0x210590,GH_ACTOR_MOTION_UNSUPPORTED);
            if(enter&&!position(actor,s->path_target))
                return stop(s,0x2105e0,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_object_view *resource=&enemy->entry.resource;
            unsigned offset,sequence;
            uint32_t start=0;
            if(r104_boss){
                offset=0x18f0;
                sequence=0x18f4;
            }else if(r200){
                /* Appearance 0 uses 4331E0 on entry and 433E70 on phase 2. */
                if(enter){
                    offset=0x98;
                    switch(dependency){
                    case 0x202:offset=0x648;break;
                    case 0x21a:offset=0x10a8;break;
                    case 0x20c:offset=0x1eac;break;
                    }
                    sequence=dependency==0x202?0x9c:offset+4;
                }else{
                    offset=dependency==0x202?0x7b4:dependency==0x21a?0x1420:0x414;
                    sequence=offset+4;
                }
            }else if(!enter){
                if(em0a_entry)offset=appearance==0?0x414:0xbe0;
                else if(common_appearance1)offset=0x404;
                else if(em0a_appearance5)offset=0xbe0;
                else if(em0f_appearance0)offset=0xfcc;
                else if(appearance==5)offset=dependency==0x203?0x7bc:0x42c;
                else if(r103_minion)offset=dependency==0x203?0x7b4:0x414;
                else offset=dependency==0x200||em27_appearance0?0x414:0x7b4;
                sequence=offset+4;
            }else if(held){
                offset=appearance==9?0x490:0x44c;
                sequence=offset+4;
                p[0x2f7]=0;
            }else if(appearance==5){
                /* The 20A row selects its own pair in the appearance-5 table. */
                offset=em0a_appearance5?0xbd8:0x424;
                sequence=offset+4;
            }else if(em0f_appearance0){
                /* The initial 20F row uses the ordinary pair unless bit 21
                 * selects the shared-motion branch at 21000C. */
                if(word(p+0x1644)&0x200000u)
                    return stop(s,0x21000c,GH_ACTOR_MOTION_UNSUPPORTED);
                offset=0xcf8;
                sequence=0xcfc;
            }else if(em0a_entry){
                /* Appearance 0:20FD18; appearance 1:2103BC. */
                offset=appearance==0?0x828:0xbd8;
                sequence=offset+4;
            }else if(appearance4_entry){
                /* Original 20FBB8 appearance 4 entry rows. */
                offset=0x40c;
                sequence=0x410;
            }else if(common_appearance1){
                /* Dependencies 200 and 203 share the appearance-1 entry pair. */
                offset=0x3fc;
                sequence=0x400;
            }else if(r103_minion){
                offset=dependency==0x20a?0xbcc:0x3f4;
                sequence=offset+4;
                start=bits((float)(7u-(stamp&7u)));
            }else{
                /* Original 227 uses 20FCA8's ordinary entry pair as well. */
                offset=dependency==0x200||em27_appearance0?0x98:0x648;
                sequence=0x9c;
            }
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<offset+4||
                resource->file_extent<sequence+4||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+offset),word(resource->bytes+sequence),
                start,enter?0:10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(enter){
            memcpy(p+0x5c0,s->path_target,12);
            put(p+0x5f0,30);
        }
        p[0x2f6]++;
        s->substate67_stage=enter?63:73;
    }
    if(s->substate67_stage==63||s->substate67_stage==73){
        const int waiting=s->substate67_stage==63;
        uint32_t flags=word(p+0x16d0);
        if(appearance==5)flags|=0x20000u;
        if(waiting&&(word(p+0x1644)&0x100000u))flags|=0x10000u;
        put(p+0x16d0,flags);
        if(waiting&&number(word(p+0x24c))<=0)s->substate67_stage=67;
        else{
            if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
            int ended;
            gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
                *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
            if(status)return stop(s,pc?pc:0x157c18,status);
            s->substate67_stage=waiting?64:ended?74:75;
        }
    }
    if(s->substate67_stage==74){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!(draw&1u)||number(word(p+0x16c0))>0||(int32_t)word(p+0x16ec)>0)
            s->substate67_stage=77;
        else{
            p[0x2f4]=0;p[0x2f5]=0x6b;p[0x2f6]=p[0x2f7]=0;
            s->substate67_stage=75;
        }
    }
    if(s->substate67_stage==77){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=75;
    }
    if(s->substate67_stage==64||s->substate67_stage==75){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        ++s->substate67_stage;
    }
    if(s->substate67_stage==65||s->substate67_stage==76){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=s->substate67_stage==65?66:5;
    }
    if(s->substate67_stage==66){
        float current[3];
        if(!position(actor,current))return stop(s,0x2106d0,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2106d0,GH_ACTOR_MOTION_CALLEE);
        for(unsigned axis=0;axis<=2;axis+=2)
            current[axis]=add(mul(current[axis],0.995f),mul(number(word(p+0x5c0+axis*4)),0.005f));
        if(fesetenv(&env)||!isfinite(current[0])||!isfinite(current[2]))
            return stop(s,0x2106d0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(actor->alias_f0,bits(current[0]));
        put(actor->alias_f0+8,bits(current[2]));
        s->substate67_stage=67;
    }
    if(s->substate67_stage==67){
        if(periodic&&distance<64){
            float origin[3],target[3];
            if(!position(actor,origin)||!position(s->player,target))
                return stop(s,0x26f328,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_actor_motion_status status=target_line_of_sight(s,p,origin,target);
            if(status)return status;
        }
        s->substate67_stage=68;
    }
    if(s->substate67_stage==68){
        const uint32_t spawn_flags=word(p+0x1644);
        const uint32_t cooldown=word(p+0x5f0);
        if(spawn_flags&0x10008000u){
            if(spawn_flags&0x10000000u){
                if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
                    return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x16d0,word(p+0x16d0)|0x1000u);
            }
            if((appearance==9||(spawn_flags&0x8000u))&&word(p+0x16ec))p[0x2f6]=2;
            s->substate67_stage=71;
        }else if(cooldown){
            put(p+0x5f0,cooldown-1u);
            s->substate67_stage=70;
        }else if(word(p+0x16d0)&0x200000u){
            if(distance<64&&periodic){
                if(!position(s->player,s->path_target))
                    return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x16d4,word(p+0x16d4)&~0x08000000u);
                s->route=(gh_enemy_route_call){0};
                s->substate67_stage=69;
            }else{
                if(distance<9)p[0x2f6]=2;
                s->substate67_stage=70;
            }
        }else s->substate67_stage=70;
    }
    if(s->substate67_stage==69){
        float origin[3];
        if(!position(actor,origin))return stop(s,0x2a74e0,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=route_clear_002a74e0(s,p,origin);
        if(status)return status;
        s->pending_ai_pc=0x20fbb8;
        if(number(word(p+0x510))<8||distance<9)p[0x2f6]=2;
        s->substate67_stage=70;
    }
    if(s->substate67_stage==70){
        if(periodic&&(word(p+0x16d0)&0x200000u)){
            int near;
            gh_actor_motion_status status=gh_enemy_active_near_002919f8(enemy->b.entry.init,actor,4,&near,&pc);
            if(status)return stop(s,pc?pc:0x2919f8,status);
            if(near)p[0x2f6]=2;
            status=gh_enemy_other_near_00291ac8(enemy->b.entry.init,actor,actor,3,&near,&pc);
            if(status)return stop(s,pc?pc:0x291ac8,status);
            if(near)p[0x2f6]=2;
        }
        if(word(p+0x16ec))p[0x2f6]=2;
        s->substate67_stage=71;
    }
    if(s->substate67_stage==71){
        if((word(p+0x16d0)&0x20000000u)||number(word(p+0x16c0))>0)p[0x2f6]=2;
        if(p[0x2f6]==2){
            s->substate67_stage=78;
        }else s->substate67_stage=5;
    }
    if(s->substate67_stage==78){
        if(!s->room_state)return stop(s,0x295498,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_enemy_clear_set_flags_002736f8(actor,s->room_state,&pc);
        if(status)return stop(s,pc?pc:0x295498,status);
        s->substate67_stage=appearance==5?5:92;
    }
    if(s->substate67_stage==92){
        if(appearance==9){
            if(word(p+0x16d0)&0x20000000u){
                p[0x2f4]=0;p[0x2f5]=held?0x47:0x15;p[0x2f6]=0;p[0x2f7]=(uint8_t)held;
                s->substate67_stage=5;
            }else s->substate67_stage=93;
        }else{
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if((draw&1u)&&number(word(p+0x16c0))<=0&&(int32_t)word(p+0x16ec)<=0){
                p[0x2f4]=0;p[0x2f5]=0x6b;p[0x2f6]=p[0x2f7]=0;
                s->substate67_stage=5;
            }else s->substate67_stage=93;
        }
    }
    if(s->substate67_stage==93){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status advance_substate71_0023f028(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_game_init_state *init=enemy->b.entry.init;
    const gh_boot_work *work=enemy->b.entry.work;
    uint32_t pc=0;
    if(!s->state71_phase){
        init->enemies[0x540]=10;
        switch(p[0x2f6]){
        case 0:
            p[0x1864]=0;
            put_half(p+0x568,0);
            s->state71_phase=1;
            break;
        case 2:
            p[0x1864]=0;
            s->state71_phase=2;
            break;
        case 1:
        case 3:
            s->state71_phase=3;
            break;
        default:
            s->state71_phase=11;
        }
    }
    if(s->state71_phase==1||s->state71_phase==2){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&enemy->entry.resource;
            const unsigned offset=s->state71_phase==1?0x41c:0x1430;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<offset+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x23f028,GH_ACTOR_MOTION_BOUNDS);
            const uint32_t start=s->state71_phase==1?gh_state71_start_bits(word(p+0x17d0)):0;
            const uint16_t flags=s->state71_phase==1&&p[0x17c3]?2:0;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+offset),word(resource->bytes+offset+4),
                start,10,flags,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f0,1);
        put(p+0x16d0,word(p+0x16d0)&~0x8000u);
        p[0x2f6]++;
        s->state71_phase=3;
    }
    if(s->state71_phase==3){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state71_exit=(uint8_t)(p[0x2f6]==3);
        if(ended&&p[0x2f6]==1){
            put(p+0x5f0,1);
            s->state71_phase=4;
        }else if(ended&&p[0x2f6]==3)s->state71_phase=13;
        else s->state71_phase=5;
    }
    if(s->state71_phase==4){
        const gh_game_title_player *near=NULL;
        gh_actor_motion_status status=gh_enemy_find_ema2_near_00292dc8(init,
            &enemy->entry.object.view,4,s->elf,s->elf_bytes,&near,&pc);
        if(status)return stop(s,pc?pc:0x292dc8,status);
        s->state71_exit=near?0:2;
        s->state71_phase=5;
    }
    if(s->state71_phase==13){
        put(p+0x16d0,word(p+0x16d0)&~0x8000u);
        uint32_t random=1;
        if((int32_t)word(p+0x16ec)<1&&gh_game_mt_next_0030f348(&init->random,&random))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state71_phase=(random&1u)?14:5;
        if(!(random&1u)){
            p[0x2f4]=0;p[0x2f5]=0x6b;p[0x2f6]=p[0x2f7]=0;
        }
        s->state71_exit=1;
    }
    if(s->state71_phase==14){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->state71_phase=5;
    }
    if(s->state71_phase==5){
        if(gh_player_root_rotation_0014f9f0(&enemy->entry.object.view,work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->state71_phase=6;
    }
    if(s->state71_phase==6){
        if(gh_player_root_translation_0014f928(&enemy->entry.object.view,work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        if(s->state71_exit==2){
            p[0x2f4]=0;p[0x2f5]=3;p[0x2f6]=p[0x2f7]=0;
            s->state71_phase=12;
            s->substate67_stage=5;
        }else s->state71_phase=s->state71_exit?11:7;
    }
    const int periodic=((word((const uint8_t *)work+0x210)^word(p+0x17d0))&7u)==0;
    if(s->state71_phase==7){
        if(p[0x2f6]!=1||p[0x2f7])s->state71_phase=10;
        else{
            const float distance=number(word(p+0x618));
            if(!isfinite(distance))return stop(s,0x23f310,GH_ACTOR_MOTION_UNSUPPORTED);
            if(distance<64&&periodic){
                if(!position(s->player,s->path_target))return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x16d4,word(p+0x16d4)&~0x08000000u);
                s->route=(gh_enemy_route_call){0};
                s->state71_phase=8;
            }else s->state71_phase=9;
        }
    }
    if(s->state71_phase==8){
        float actor[3];
        if(!position(&enemy->entry.object.view,actor))return stop(s,0x2a74e0,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=route_clear_002a74e0(s,p,actor);
        if(status)return status;
        s->pending_ai_pc=0x23f028;
        s->state71_phase=number(word(p+0x510))<8?15:9;
    }
    if(s->state71_phase==9){
        if(number(word(p+0x618))<9){
            if(!half(p+0x568))s->state71_phase=15;
            else{
                put(p+0x16d0,word(p+0x16d0)&~0x8000u);
                p[0x2f6]=2;
                s->state71_phase=periodic?16:10;
            }
        }
        else s->state71_phase=periodic?16:10;
    }
    if(s->state71_phase==16){
        int found;
        gh_actor_motion_status status=gh_enemy_active_near_002919f8(init,
            &enemy->entry.object.view,4,&found,&pc);
        if(status)return stop(s,pc?pc:0x2919f8,status);
        s->state71_phase=18;
        if(found){
            put(p+0x16d0,word(p+0x16d0)&~0x8000u);
            if(half(p+0x568))p[0x2f6]=2;
            else s->state71_phase=15;
        }
    }
    if(s->state71_phase==18){
        int found;
        gh_actor_motion_status status=gh_enemy_other_near_00291ac8(init,
            &enemy->entry.object.view,&enemy->entry.object.view,3,&found,&pc);
        if(status)return stop(s,pc?pc:0x291ac8,status);
        s->state71_phase=10;
        if(found){
            put(p+0x16d0,word(p+0x16d0)&~0x8000u);
            if(half(p+0x568))p[0x2f6]=2;
            else s->state71_phase=15;
        }
    }
    if(s->state71_phase==15){
        put(p+0x16d0,word(p+0x16d0)&~0x8000u);
        uint32_t random;
        if(gh_game_mt_next_0030f348(&init->random,&random))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(random&1u){
            p[0x2f4]=0;p[0x2f5]=0x6b;p[0x2f6]=p[0x2f7]=0;
            s->state71_phase=11;
        }else s->state71_phase=19;
    }
    if(s->state71_phase==19){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->state71_phase=11;
    }
    if(s->state71_phase==10){
        if(number(word(p+0x16c0))>0||(int32_t)word(p+0x16ec)>0){
            put(p+0x16d0,word(p+0x16d0)&~0x8000u);
            if(!half(p+0x568)){
                gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
                if(status)return status;
            }else p[0x2f6]=2;
        }
        s->state71_phase=11;
    }
    if(s->state71_phase==11){
        if(!(half(p+0x3ac)&1u))put(p+0x5f0,1);
        else if(word(p+0x5f0)){
            put(p+0x5f0,0);
            s->state71_phase=17;
        }
        if(s->state71_phase==11){s->state71_phase=12;s->substate67_stage=5;}
    }
    if(s->state71_phase==17){
        const gh_enemy_ema2_damage_bindings bindings={.manager=init,.origin=&enemy->entry.object.view,
            .player=s->player,.work=work,.elf=s->elf,.elf_bytes=s->elf_bytes,
            .sound=s->near_sound,.sound_context=s->near_sound_context};
        gh_actor_motion_status status=gh_enemy_damage_ema2_near_00292d18(&s->near_damage,&bindings,&pc);
        if(status)return stop(s,pc?pc:0x292d18,status);
        s->state71_phase=12;s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status enemy_door_ray_0024bb68(gh_enemy202_move *s,uint8_t *p,int *selected)
{
    if(selected)*selected=0;
    const gh_enemy_move_actor *actor=&s->runtime;
    const gh_boot_work *work=actor->entry->b.work;
    const uint32_t dependency=word(p+0x564);
    /* 24BB68 excludes Devil variants from the staggered ray schedule. */
    if((dependency<0x220||dependency>0x222)&&
       ((word((const uint8_t *)work+0x210)^word(p+0x17d0))&7u)!=0)
        return GH_ACTOR_MOTION_OK;
    float origin[3],target[3],turn;
    memcpy(origin,p+0x490,12);
    memcpy(target,p+0x16a0,12);
    uint32_t pc=0;
    if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,target,
        number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(fabsf(turn)>0.5235988f)return GH_ACTOR_MOTION_OK;
    float matrix[16],point[4],normal[4];
    memcpy(matrix,p+0x80,sizeof(matrix));
    const float from[3]={0,0.5f,0},to[3]={0,0.5f,0.8f};
    gh_scene_ray_report report={0};
    gh_scene_ray_request ray={.mask=1,.segmented=1,.report_limit=1,
        .native_reports=&report,.hit_position=point,.hit_normal=normal};
    if(gh_scene_at_apply_world_001508d8(matrix,from,ray.from)||
        gh_scene_at_apply_world_001508d8(matrix,to,ray.to))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
    int hit;
    if(!actor->bindings->actors||gh_scene_ray_query_00131e10(actor->bindings->actors,&ray,&hit,&pc))
        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!hit)return GH_ACTOR_MOTION_OK;
    if(!report.attributes||report.attribute_bytes<8)
        return stop(s,0x24bcbc,GH_ACTOR_MOTION_BOUNDS);
    if(!(word(report.attributes+4)&0x20u))return GH_ACTOR_MOTION_OK;
    if(work->room!=0x102&&!r103_arena_jumper(actor->entry)&&!r103_arena_em0a(actor->entry)&&
       !r103_arena_boss(actor->entry))
        return stop(s,0x24bcd4,GH_ACTOR_MOTION_UNSUPPORTED);

    /* 24BCD4 takes the horizontal heading opposite the surface normal,
     * transforms (0,0,-0.5) and adds the original ray hit position. */
    float yaw,sine,cosine;
    if(gh_game_angle_001f8180(-normal[0],-normal[2],&yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!position(&actor->entry->object.view,origin))
        return stop(s,0x24bd38,GH_ACTOR_MOTION_ARGUMENT);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x24bd30,GH_ACTOR_MOTION_CALLEE);
    const float x=add(point[0],mul(sine,-0.5f)),z=add(point[2],mul(cosine,-0.5f));
    if(fesetenv(&env)||!isfinite(x)||!isfinite(z))
        return stop(s,0x24bd30,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x6d0,bits(x));put(p+0x6d4,bits(origin[1]));put(p+0x6d8,bits(z));
    put(p+0x6e0,bits(yaw));
    enemy_decision(p,0,0x75,0);
    if(selected)*selected=1;
    return GH_ACTOR_MOTION_OK;
}


/* 213398 substitutes the equipped pair after the dependency lookup.
 * The typed +6EC must still belong to this actor and its registered model. */
static int em02_equipped_approach(const gh_enemy202_move *s,const uint8_t *p,
    uint16_t mode,unsigned last_variant)
{
    if(half(p+0x2f4)!=mode||p[0x2f6]>1||p[0x2f7]>last_variant)return 0;
    /* 213390 checks the initial 454 pair's extent before any bind.
     * A paused bounds failure still owns its actor and the unbound row. */
    return p[0x2f6]?registered_em02_equipped_choice(s,p):
        registered_em02_equipped_owner(s,p)&&(mode==0x500||equipped_resource_matches(s));
}

static gh_actor_motion_status advance_substate5_002130c8(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=180, SET_TIMER, TURN, SAMPLE, ROTATE, TRANSLATE, CHECK_NEAR,
        CHECK_PLAYER, ATTACK, CHECK_DOOR, CHOOSE, CHECK_JUMP };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_game_init_state *init=enemy->b.entry.init;
    gh_boot_work *work=enemy->b.entry.work;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    const uint32_t dependency=word(p+0x564);
    const float distance=number(word(p+0x618));
    uint32_t pc=0;
    /* R102 stamp 11 uses EM00's original unarmed default motion. */
    const int r102=(work->room==0x102&&dependency==0x200&&half(p+0x640)==11&&p[0x1650]==5)||
        r102_east_em27(work,p);
    const unsigned stamp=half(p+0x640);
    const int r101_side=r101_arena_airborne(enemy)&&!p[0x2f7]&&
        ((dependency==0x200&&p[0x17c3]<=1&&p[0x1650]==6&&stamp==enemy->entry.request.entry_number&&
          registered_unarmed_em00_choice_owner(s,p))||(dependency==0x203&&stamp==0x28));
    const int em0f=r101_arena_em0f(enemy)&&!p[0x2f7];
    const int r101=r101_em00_stamp12(work->room,p)||r101_em00_stamp15(work->room,p)||
        r101_em02_stamp5(work->room,p)||r101_em03_stamp0(work->room,p)||r101_side||
        ((r101_arena_em27(work,p)||r103_balcony_movement(s,p))&&!p[0x2f7]);
    const int r105=r105_opening_enemy(work,p);
    const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
    const int r101_armed=work->room==0x101&&dependency==0x203&&half(p+0x640)==13&&
        !p[0x1650]&&!word(p+0x6ec)&&held&&held->weapon&&held->weapon->kind==0x361;
    /* A room pickup owns the native equivalent of actor+6EC. The original
     * 213398 selects the same 454/458 pair used by an equipped enemy. */
    const int equipped_em02=em02_equipped_approach(s,p,0x500,0);
    const int exchanged_armed=r102_armed_em27(enemy,p)&&registered_exchanged_pickup_owner(s,p)&&
        half(p+0x2f4)==0x0500&&p[0x2f6]<=1&&!p[0x2f7];
    const int armed=r101_armed||equipped_em02||exchanged_armed||(r102_em00_stamp3(work,p)&&word(p+0x16c4)==8&&
        !p[0x2f7]&&!held&&gh_enemy_timers_room_weapon(&enemy->timers)&&
        registered_motion(&s->runtime)&&gh_enemy_entry_model_is_registered(&enemy->entry.initialize.model.model));
    const int gate=r102_gate_reinforcement(work,p);
    const int r101_scenery=r101_scenery_enemy(work,p);
    const int area11=(r102_area11_obstacle(work,p)&&word(p+0x16c4)==2)||r102_area11_em02(work,p);
    /* 2131FC selects 830/834 for unarmed EM0A. */
    const int md1_walk=registered_md1_idle_walk(s,p,s->substate67_stage==BIND,s->substate67_stage==CHOOSE);
    const int md2_walk=dependency==0x20a&&registered_em0a_approach(s,p,0x500);
    const int em0a=md2_walk||(work->room==0x100&&dependency==0x20a&&!half(p+0x640)&&p[0x1650]==3)||
        r102_gate_em0a(work,p)||r103_arena_em0a(&enemy->entry);
    const int boss=r103_arena_boss(&enemy->entry);
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room);
    const int arena=r103_arena_jumper(&enemy->entry)||boss;
    const int r200_em1a=work->room==0x200&&dependency==0x21a&&!half(p+0x640);
    const unsigned r200_stamp=half(p+0x640);
    const int r200_wave=work->room==0x200&&dependency==0x201&&(r200_stamp==6||r200_stamp==7);
    const int r200=(r200_em1a||r200_wave||(work->room==0x200&&dependency==0x202&&r200_stamp==1))&&
        !p[0x1650]&&!p[0x2f7];
    /* 2130C8 treats released 202 and 203 alike at 650/654. The 454
     * override at 213398 requires a currently attached object. */
    const int north_walk=dependency==0x227&&(registered_north_exchange(s,p)||registered_gate_unarmed(s,p))&&
        ((half(p+0x2f4)==0x500&&p[0x2f6]<=1)||(s->substate67_stage>=5&&s->substate67_stage<=32));
    const int existing_profile = north_walk || r101 || em0f || r102 || r105 || r200 || area11 ||
        released_em02_action(s,p,0x500,0x650,0,10)||registered_em02_pursuit_step(s,p,0x500)||md1_walk||
        gate || em0a || armed || r101_scenery || arena || r104 ||
        r100_at2_enemy(work,p) || (work->room == 0x100 && (dependency == 0x200 || dependency == 0x203)) ||
        (registered_released_formation_owner(s,p)&&half(p+0x2f4)==0x500&&p[0x2f6]<=1&&!p[0x2f7]);
    /* At 213198 EM00 selects the default B0/B4 pair. 213398 substitutes
     * the held-weapon pair. The unarmed call at 2133D0 releases its old SEQ. */
    const int unarmed_default = !existing_profile && dependency == 0x200 &&
        enemy->entry.request.dependency_kind == dependency &&
        enemy->entry.request.object_kind == 0x202 && half(p+0x2f4) == 0x0500 &&
        p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] && !word(p+0x6ec) &&
        !held && !gh_enemy_timers_room_weapon(&enemy->timers) && registered_motion(&s->runtime);
    if((!existing_profile && !unarmed_default) || !isfinite(distance) || distance < 0)
        return stop(s,0x2130c8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        s->substate67_stage=p[0x2f6]==0?BIND:p[0x2f6]==1?TURN:CHECK_PLAYER;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&enemy->entry.resource;
            const size_t row=r104?0x18f8:armed?0x454:(boss||r200_em1a)?0x10b0:em0a?0x830:em0f?0xd00:
                (dependency==0x202||dependency==0x203)?0x650:0xb0;
            if(!armed&&(word(p+0x6ec)||gh_enemy_timers_weapon_kind(&enemy->timers)))
                return stop(s,0x2133a4,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes||
                (equipped_em02&&!equipped_resource_matches(s)))
                return stop(s,0x213390,GH_ACTOR_MOTION_BOUNDS);
            const uint32_t mtb=word(resource->bytes+row),seq=word(resource->bytes+row+4);
            if(r104&&(mtb!=0x2b6100||seq!=0x2b8800))
                return stop(s,0x213390,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,mtb,seq,0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        s->substate67_stage=SET_TIMER;
    }
    if(s->substate67_stage==SET_TIMER){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        ++p[0x2f6];
        put(p+0x5f4,120+draw%60u);
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        float origin[3],target[3],turn;
        memcpy(target,p+0x16a0,12);
        const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
        const float work_rate=number(word((const uint8_t *)work+0x55c));
        fenv_t env;
        if(!position(actor,origin)||!isfinite(rate)||!isfinite(work_rate)||
            !set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(rate,number(0x3dc90fdb)),work_rate);
        gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            origin,target,yaw,cap,&turn,&pc);
        float next=status?0:add(yaw,turn);
        if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(next,&next))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(next));
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_phase=(half(p+0x3ac)&0x20u)!=0;
        s->substate67_stage=CHECK_NEAR;
    }
    if(s->substate67_stage==CHECK_NEAR){
        if(!s->substate67_phase){
            const unsigned heat=heat_category(s);
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            const uint32_t rank=word(p+0x16d8),near_rank=heat<3?heat:3;
            const float limit=rank>=6?121.0f:rank>=3?49.0f:rank<near_rank?2.25f:16.0f;
            s->substate67_stage=distance<limit?CHOOSE:CHECK_PLAYER;
        }else s->substate67_stage=CHECK_PLAYER;
    }
    if(s->substate67_stage==CHECK_PLAYER){
        const uint8_t *manager=init->enemies;
        if((int16_t)half(s->player->bytes+0x54a)<=0||manager[0x5b5]||manager[0x53c])
            s->substate67_stage=CHOOSE;
        else s->substate67_stage=s->substate67_phase?CHECK_DOOR:ATTACK;
    }
    if(s->substate67_stage==CHOOSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    if(s->substate67_stage==ATTACK){
        int chosen;
        gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
        if(status)return status;
        s->substate67_stage=chosen?5:CHECK_DOOR;
    }
    if(s->substate67_stage==CHECK_DOOR){
        if((int32_t)word(p+0x16ec)>0){
            enemy_decision(p,0,r104&&distance>64.0f?0xb:6,0);
            s->substate67_stage=5;
        }else{
            int selected;
            gh_actor_motion_status status=enemy_door_ray_0024bb68(s,p,&selected);
            if(status)return status;
            s->substate67_stage=!selected&&(unarmed_default||equipped_em02||md1_walk||md2_walk||r101||r102||r105||r101_scenery||area11||arena||r104)?CHECK_JUMP:5;
        }
    }
    if(s->substate67_stage==CHECK_JUMP){
        gh_actor_motion_status status=gh_enemy_door_jump_0024bda0(s,s->runtime.entry,s->elf,s->elf_bytes);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status choose_devil_002705d8(gh_enemy202_move *,uint8_t *);

static gh_actor_motion_status advance_substate7_00213ea8(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=200, TURN, SAMPLE, CHOOSE_ENDED, ROTATE, TRANSLATE,
        CHECK_DISTANCE, CHOOSE_FAR, CHECK_LEVEL, ATTACK };
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_motion *motion=runtime->motion;
    gh_boot_work *work=runtime->entry->b.work;
    const gh_title_player_view *actor=&runtime->entry->object.view;
    const float distance=number(word(p+0x618));
    uint32_t pc=0;
    const uint32_t dependency=word(p+0x564);
    const unsigned stamp=half(p+0x640);
    const int child=!s->enemy&&(runtime->entry->transform_owner||s->wait_resource.owner||
        runtime->entry->request.flags!=0x00400000u);
    /* 435720 selects 2140D0 (1C00/1C04) for both EM20 variants. */
    const int street=child&&dependency==0x221&&gh_enemy_entry_r101_devil_matches(runtime->entry,p);
    const int devil=!s->enemy&&(dependency==0x220||street)&&half(p+0x2fe)==0x220&&stamp==0xff&&
        (child?registered_devil_resource(s):(work->room==0x100&&p[0x2f7]==1));
    if(!s->enemy&&!devil)return stop(s,0x213ea8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(child){
        /* After 2705D8 the packed state can already describe the next AI.
         * Only the issued chase pair survives the choice and tail. */
        const int initial=!s->substate67_stage||s->substate67_stage==BIND;
        const int bound=!initial||p[0x2f6]!=0;
        if((initial&&(half(p+0x2f4)!=0x700||p[0x2f6]>1||p[0x2f7]>1))||
           word(p+0x6ec)||runtime->timers->held||runtime->timers->room_weapon_handle||
           runtime->timers->room_weapon_stage||(bound&&!registered_devil_locomotion(s,0x213ea8)))
            return stop(s,0x213ea8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!s->wait_resource.owner)s->wait_resource=runtime->entry->resource.source;
    }
    const int gate_em0a=r102_gate_em0a(work,p);
    const int arena_em0a=r103_arena_em0a(runtime->entry);
    const int em0a=(dependency==0x20a&&!stamp&&p[0x1650]==3)||gate_em0a;
    const int west_sprint=r100_west_em03_patrol(work,p);
    const int at3_em00=dependency==0x200&&r100_at3_enemy(work,p);
    const int r104=gh_enemy203_is_r104_entry(&runtime->entry->request,work->room);
    const int release_previous_sequence=devil||west_sprint||r100_at2_formation(work,p)||
        r100_at2_enemy(work,p)||at3_em00;
    const int r100=release_previous_sequence||(work->room==0x100&&
        (em0a||(dependency==0x203&&stamp==19)||(dependency==0x200&&
         (stamp==20||stamp==8||(stamp==10&&p[0x1650]==5&&word(p+0x16c4)==6)))));
    const gh_om_object *room_weapon=gh_enemy_timers_room_weapon(runtime->timers);
    const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(runtime->timers);
    const int wave=(s->enemy&&r101_arena_airborne(s->enemy))&&
        (((stamp==0x16||stamp==0x18)&&dependency==0x200)||
         (stamp==0x27&&dependency==0x202)||(dependency==0x203&&(stamp==0x20||stamp==0x28)));
    const int wave_run_variant=(s->enemy&&r101_arena_airborne(s->enemy))&&p[0x2f7]==1&&
        ((dependency==0x200&&stamp==0x18)||(dependency==0x202&&stamp==0x27)||
         (dependency==0x203&&stamp==0x28)||r101_arena_em27(work,p));
    const int r101=wave_run_variant||((r101_em00_stamp12(work->room,p)||r101_em00_stamp15(work->room,p)||
        r101_em02_stamp5(work->room,p)||wave||r101_arena_em27(work,p)||r103_balcony_movement(s,p))&&!p[0x2f7]);
    /* 214110 overrides the dependency row when +6EC is populated. Only
     * 2141C0 reads the chase variant, after the common motion step. */
    const int equipped_em03=dependency==0x203&&runtime->timers->held;
    if(equipped_em03&&(!s->enemy||runtime->entry->request.dependency_kind!=dependency||
       runtime->entry->request.object_kind!=0x202||runtime->entry->request.dependency_flags||
       !registered_motion(runtime)||!gh_enemy_entry_model_has_registered_resource(motion->b.model)||
       !gh_registered_equipment_owner(runtime->entry,held,0x361)||runtime->timers->room_weapon_factory||
       runtime->timers->room_weapon_handle||runtime->timers->room_weapon_stage||
       (!s->substate67_stage&&(half(p+0x2f4)!=0x700||p[0x2f6]>1||p[0x2f7]>1))))
        return stop(s,0x213ea8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int registered_armed_em27=s->enemy&&registered_motion(runtime)&&r102_armed_em27(s->enemy,p);
    const int equipped_em02=em02_equipped_approach(s,p,0x700,1);
    /* Original214110's nonnull weapon uses45C/460. The runtime OM borrow
     * is represented by its registered owner, never a fabricated +6EC. */
    const int r102_armed=registered_armed_em27||(work->room==0x102&&dependency==0x200&&stamp==3&&p[0x1650]==1&&
        p[0x2f7]<=1&&word(p+0x16c4)==8&&room_weapon&&room_weapon->runtime_kind==0x363);
    if(work->room==0x102&&dependency==0x227&&
       (runtime->timers->held||runtime->timers->room_weapon_factory||runtime->timers->room_weapon_handle||runtime->timers->room_weapon_stage)&&
       !registered_armed_em27)return stop(s,0x2140e8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int east_unarmed=work->room==0x102&&dependency==0x200&&stamp==3&&p[0x1650]==1&&
        !p[0x2f7]&&!room_weapon;
    const int r102=r102_armed||east_unarmed||(r102_area11_obstacle(work,p)&&word(p+0x16c4)==2)||
        (work->room==0x102&&dependency==0x200&&stamp==11&&p[0x1650]==5)||
        r102_area11_em02(work,p)||gate_em0a||r102_east_em27(work,p);
    const int boss=r103_arena_boss(runtime->entry);
    const int r200_em1a=dependency==0x21a&&!stamp;
    /* The dep0201 wave uses the original short chase row B8/BC. */
    const int r200_wave=dependency==0x201&&(stamp==6||stamp==7);
    const int r200_em02=dependency==0x202&&stamp==1&&!p[0x1650];
    const int r200_em00=dependency==0x200&&stamp==2&&!p[0x1650];
    /* 213F68 selects B8/BC for EM00. EM02 uses 658/65C in both variants. */
    const int r200=work->room==0x200&&(r200_em1a||r200_wave||r200_em02||r200_em00)&&
        p[0x2f7]<=(unsigned)(r200_em1a||r200_em02)&&
        gh_enemy201_is_r200_entry(&runtime->entry->request,work->room);
    /* The supplied 213EA8 selects an unarmed motion from the dependency.
     * A published source supplies both the original actor and its resource. */
    const int registered_unarmed=s->enemy&&!word(p+0x6ec)&&!held&&!room_weapon&&
        !runtime->timers->room_weapon_stage&&registered_motion(runtime);
    const size_t chase_row=gh_enemy_chase_motion_row_00213ea8(dependency);
    if((!registered_unarmed&&!equipped_em02&&!r100&&!r101&&!equipped_em03&&!r102&&!r104&&!r200&&!r105_opening_enemy(work,p)&&
        !r103_arena_jumper(runtime->entry)&&!arena_em0a&&!boss)||
        !isfinite(distance)||distance<0)
        return stop(s,0x213ea8,GH_ACTOR_MOTION_UNSUPPORTED);
    if((registered_armed_em27||equipped_em03)&&p[0x2f6]&&
       (!completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u)||
        !bound_recovery_row(s,0x45c)))
        return stop(s,0x2140e8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        if(!registered_unarmed||chase_row!=0xd08)
            put(p+0x16d0,word(p+0x16d0)|0x400u);
        s->substate67_stage=p[0x2f6]==0?BIND:p[0x2f6]==1?TURN:CHECK_DISTANCE;
    }
    if(s->substate67_stage==BIND){
        const gh_object_view *resource=&runtime->entry->resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            /* Dependency 0250 uses 435858 -> 214058 for its unarmed chase. */
            const size_t row=(registered_unarmed||devil)?chase_row:(r102_armed||equipped_em03||equipped_em02)?0x45c:r104?0x1900:
                (boss||r200_em1a)?0x10b8:(em0a||arena_em0a)?0x838:
                (dependency==0x202||dependency==0x203)?0x658:0xb8;
            if(word(p+0x6ec)||(!r102_armed&&!equipped_em03&&!equipped_em02&&gh_enemy_timers_weapon_kind(runtime->timers)))
                return stop(s,0x2140e8,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x2140e8,GH_ACTOR_MOTION_BOUNDS);
            /* 21413C clears t1, selecting 2A85B8's old SEQ release. */
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                0,10,p[0x17c3]?2:0,equipped_em03||registered_armed_em27||equipped_em02||registered_unarmed||release_previous_sequence||r104);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        ++p[0x2f6];
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        float origin[3],target[3],turn;
        const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
        const float work_rate=number(word((const uint8_t *)work+0x55c));
        fenv_t env;
        if(!position(actor,origin)||!position(s->player,target)||!isfinite(rate)||!isfinite(work_rate)||
            !set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(rate,number(0x3dc90fdb)),work_rate);
        gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            origin,target,yaw,cap,&turn,&pc);
        float next=status?0:add(yaw,turn);
        if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(next,&next))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(next));
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?CHOOSE_ENDED:ROTATE;
    }
    if(s->substate67_stage==CHOOSE_ENDED){
        gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):
            choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=(half(p+0x3ac)&0x20u)?5:CHECK_DISTANCE;
    }
    if(s->substate67_stage==CHECK_DISTANCE)
        s->substate67_stage=!p[0x2f7]&&distance>9.0f?CHOOSE_FAR:CHECK_LEVEL;
    if(s->substate67_stage==CHOOSE_FAR){
        gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):
            choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    if(s->substate67_stage==CHECK_LEVEL){
        const unsigned level=heat_category(s);
        if(!level)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned limit=level==5?100:level>=3?3:level==2?2:1;
        s->substate67_stage=word(p+0x16d8)<limit?ATTACK:5;
    }
    if(s->substate67_stage==ATTACK){
        int chosen;
        gh_actor_motion_status status=devil?devil_near_choice_00262aa8(s,p,0,&chosen):
            attack_choice_00262aa8(s,p,&chosen);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/*213710 default EM00 leaf binds C0/C4 once. Phase1 retains the completed
 * original invocation, independently of mutable selector/mirror fields. */
static int registered_unarmed_em00_approach(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!registered_unarmed_em00_choice_owner(s,p)||half(p+0x2f4)!=0x600||
       p[0x2f6]>1||p[0x2f7])return 0;
    if(!p[0x2f6])return 1;
    const gh_actor_motion *motion=s->runtime.motion;
    const gh_object_view *resource=&s->runtime.entry->resource;
    return resource->file_extent>=0xc8&&!(motion->original_call.flags&~2u)&&
        motion->motion.offset==word(resource->bytes+0xc0)&&
        motion->sequence_offset==word(resource->bytes+0xc4)&&
        completed_registered_motion_call(s,0,10,motion->original_call.flags);
}

static gh_actor_motion_status advance_substate6_00213710(gh_enemy202_move *s,uint8_t *p)
{
    if(invalid_registered_motion_witness(s))return stop(s,0x213710,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_boot_work *work=enemy->b.entry.work;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    const float distance=number(word(p+0x618));
    uint32_t pc=0;
    const uint32_t dependency=word(p+0x564);
    const unsigned stamp=half(p+0x640);
    const int r100_em03=dependency==0x203&&
        ((stamp==19&&!p[0x1650])||(stamp==11&&p[0x1650]==5&&word(p+0x16c4)==6));
    const int gate_em0a=r102_gate_em0a(work,p);
    const int arena_em0a=r103_arena_em0a(&enemy->entry);
    const int md2_approach=dependency==0x20a&&registered_em0a_approach(s,p,0x600);
    const int em0a=md2_approach||arena_em0a||(dependency==0x20a&&!stamp&&p[0x1650]==3)||gate_em0a;
    const int r105=r105_opening_enemy(work,p)||r105_battle_enemy(work,p);
    const int r101=work->room==0x101&&dependency==0x203&&half(p+0x640)==13&&!p[0x1650];
    const int gate=r102_gate_reinforcement(work,p);
    const int r102_em03=r102_em03_stamp8(work,p);
    const int east_em27=r102_east_em27(work,p);
    /* 213A58 overrides the default C0 pair with 4B8/4BC for a
     * non-null +6EC. Native room objects retain the owner in timers. */
    const int equipped_em27=east_em27&&registered_motion(&s->runtime)&&r102_armed_em27(enemy,p);
    if(east_em27&&(enemy->timers.held||enemy->timers.room_weapon_factory||
       enemy->timers.room_weapon_handle||enemy->timers.room_weapon_stage)&&
       (!equipped_em27||word(p+0x6ec)||(p[0x2f6]==1&&
        (!completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u)||!bound_recovery_row(s,0x4b8)))))
        return stop(s,0x213a58,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r102=(work->room==0x102&&dependency==0x200)||r102_area11_em02(work,p)||gate||gate_em0a||r102_em03||east_em27;
    const int side_em0f=r101_arena_em0f(enemy)&&!p[0x2f7];
    const int r101_unarmed=r101_em00_stamp12(work->room,p)||r101_em00_stamp15(work->room,p)||
        r101_em02_stamp5(work->room,p)||r101_gate_exchanged_enemy(work,p)||side_em0f||
        ((r101_arena_em27(work,p)||r103_balcony_movement(s,p))&&!p[0x2f7])||
        (r101_arena_airborne(enemy)&&(dependency==0x200||dependency==0x203||
          (dependency==0x202&&stamp==0x27))&&!p[0x2f7]);
    /* Registered authored EM03 stamp0: original 213710 selects 660/664,
     * releases prior effects (2A85B8), and retains the common 24BDA0 tail. */
    const gh_enemy_request *registered=&enemy->entry.request;
    const int released_formation=registered_released_formation_owner(s,p)&&half(p+0x2f4)==0x600&&p[0x2f6]<=1&&!p[0x2f7];
    /* A resumed mode 0 MD1 approach needs its own 2137A4 pair, not just
     * a matching state left by an earlier destination walk. */
    const int registered_destination=half(p+0x2f4)==0x0600&&p[0x2f6]<=1&&!p[0x2f7]&&
        (registered_unarmed_destination_owner(s,p)||
         md1_home_approach(s,p)||(p[0x2f6]?registered_md1_approach_call(s,p):registered_md1_unarmed_walk(s,p)));
    const int equipped_em02=em02_equipped_approach(s,p,0x600,0);
    const int canonical_approach=md2_approach||registered_unarmed_em00_approach(s,p)||equipped_em02||
        (dependency==0x227&&registered_em27_default_approach(s,p))||
        registered_md4_approach(s,p)||registered_em02_pursuit_step(s,p,0x600);
    if(registered_unarmed_em00_choice_owner(s,p)&&!canonical_approach)
        return stop(s,0x213710,GH_ACTOR_MOTION_UNSUPPORTED);
    const int registered_em03=r101_em03_stamp0(work->room,p)&&
        registered->object_kind==0x202&&registered->dependency_kind==0x203&&
        !registered->entry_number&&registered->appearance==1&&
        !registered->flags&&!registered->dependency_flags;
    const int r101_scenery=r101_scenery_enemy(work,p);
    const int boss=r103_arena_boss(&enemy->entry);
    const int arena=r103_arena_jumper(&enemy->entry)||boss;
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room);
    const int r100=r100_armed_em02(enemy,p);
    const int r200_em1a=dependency==0x21a&&!stamp&&!p[0x2f7];
    /* R200 AT06 starts stamps 6 and 7. The dep0201 subtract underflows
     * and binds the original C0/C4 default at 213794. */
    const int r200_wave_em01=dependency==0x201&&(stamp==6||stamp==7)&&!p[0x2f7];
    const int r200_em0c=dependency==0x20c&&stamp==12&&!p[0x2f7];
    const int r200_em00=dependency==0x200&&stamp==2&&!p[0x1650]&&!p[0x2f7];
    const int r200=((dependency==0x202&&stamp==1)||r200_em1a||r200_wave_em01||r200_em0c||r200_em00)&&
        gh_enemy201_is_r200_entry(&enemy->entry.request,work->room);
    if((!canonical_approach&&!r200&&!r100&&!r101&&!r101_unarmed&&!registered_em03&&!released_formation&&!registered_destination&&!r101_scenery&&!r102&&!r105&&!arena&&!arena_em0a&&!r104&&!r100_at2_enemy(work,p)&&
        ((dependency!=0x200&&!r100_em03&&!r100_at2_formation(work,p)&&!em0a)||work->room!=0x100))||
       !isfinite(distance)||distance<0)
        return stop(s,0x213710,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        s->substate67_stage=p[0x2f6]==0?(side_em0f?82:72):p[0x2f6]==1?74:79;
    }
    if(s->substate67_stage==82){
        /* EM0F flanks with its original 1595F0-relative SES cue. */
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=actor,.bank=1,
            .program=(int16_t)(word(p+0x424)+6u)};
        uint32_t handle;
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&cue,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->substate67_stage=72;
    }
    if(s->substate67_stage==72){
        const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
        if(word(p+0x6ec)||(held&&!equipped_em02&&(!held->weapon||(!r101&&!r100&&!(r200&&r200_em0c))||
           held->weapon->kind!=(r100?0x363:r200_em0c?0x366:0x361))))
            return stop(s,0x213a5c,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_object_view *resource=&enemy->entry.resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            /* The original table selects 10C0/10C4 for both middle bosses. */
            const size_t row=(held||equipped_em27)?0x4b8:r104?0x1908:(boss||r200_em1a)?0x10c0:
                r200_em0c?0x1ec4:em0a?0x840:side_em0f?0xd10:
                (dependency==0x202||dependency==0x203)?0x660:0xc0;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x213a58,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f0,90);
        s->substate67_stage=73;
    }
    if(s->substate67_stage==73){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        ++p[0x2f6];
        put(p+0x5f4,120+draw%60u);
        s->substate67_stage=74;
    }
    if(s->substate67_stage==74){
        float origin[3],target[3],turn;
        memcpy(target,p+0x16a0,12);
        const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
        const float work_rate=number(word((const uint8_t *)work+0x55c));
        fenv_t env;
        if(!position(actor,origin)||!isfinite(rate)||!isfinite(work_rate)||
            !set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(rate,number(0x3e860a92)),work_rate);
        gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            origin,target,yaw,cap,&turn,&pc);
        float next=status?0:add(yaw,turn);
        if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(next,&next))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(next));
        s->substate67_stage=75;
    }
    if(s->substate67_stage==75){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=76;
    }
    if(s->substate67_stage==76){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=77;
    }
    if(s->substate67_stage==77){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=78;
    }
    if(s->substate67_stage==78){
        const unsigned heat=heat_category(s);
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(distance<substate6_limit_squared(word(p+0x16d8),heat)){
            gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
            if(status)return status;
        }
        const uint32_t remaining=word(p+0x5f0);
        if(remaining)put(p+0x5f0,remaining-1);
        else if(r104)enemy_decision(p,0,0x66,0);
        s->substate67_stage=79;
    }
    if(s->substate67_stage==79){
        const uint8_t *manager=enemy->entry.b.init->enemies;
        if((int16_t)half(s->player->bytes+0x54a)<=0||manager[0x5b5]||manager[0x53c]){
            gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
            if(status)return status;
            s->substate67_stage=5;
        }else{
            int chosen;
            gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
            if(status)return status;
            s->substate67_stage=chosen?5:80;
        }
    }
    if(s->substate67_stage==80){
        int selected;
        gh_actor_motion_status status=enemy_door_ray_0024bb68(s,p,&selected);
        if(status)return status;
        /* Positive 24BB68 skips the original 24BDA0 call. */
        s->substate67_stage=!selected&&(canonical_approach||r102||r105||r101_scenery||r101_unarmed||registered_em03||released_formation||arena||r104)?81:5;
    }
    if(s->substate67_stage==81){
        gh_actor_motion_status status=gh_enemy_door_jump_0024bda0(s,s->runtime.entry,s->elf,s->elf_bytes);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* Authored R102 EMS row16, stamp18. The last label in 218C48 makes its
 * input appearance4 after mode10; the first routes start in appearance0. */
static int r102_route_runner(const gh_boot_work *work,const uint8_t *p)
{
    return work->room==0x102&&word(p+0x564)==0x20f&&half(p+0x640)==0x12&&
        (p[0x1650]==0||p[0x1650]==4);
}

/* 21A218 and the 218C48 phase10/11 cooldown share the same EM0F clip
 * and turn toward the canonical player at the slower original angle. */
static int r102_mount_passenger(const gh_enemy_actor *actor)
{
    const gh_enemy_request *request=&actor->entry.request;
    return actor->b.entry.work->room==0x102&&request->appearance==6&&
        gh_enemy202_is_room_supported_profile(request,0x102);
}

static int r101_arena_airborne(const gh_enemy_actor *actor)
{
    if(!actor)return 0;
    const gh_enemy_request *request=&actor->entry.request;
    return actor->b.entry.work->room==0x101&&request->appearance==6&&
        gh_enemy202_is_room_supported_profile(request,0x101);
}

static int r101_arena_em0f(const gh_enemy_actor *actor)
{
    return r101_arena_airborne(actor)&&actor->entry.request.dependency_kind==0x20f;
}

static gh_actor_motion_status body_give_00262750(gh_enemy202_move *,uint8_t *,unsigned);

static gh_actor_motion_status advance_airborne_wait_00210ee8(gh_enemy202_move *s,uint8_t *p)
{
    enum {BIND=1,SAMPLE,ROTATE,TRANSLATE,FINISH=5,SET_START=6};
    gh_enemy_actor *enemy=s->enemy;
    gh_boot_work *work=enemy->b.entry.work;
    gh_title_player_view *view=&enemy->entry.object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_enemy_request *request=&enemy->entry.request;
    if(!r102_mount_passenger(enemy)&&!r101_arena_airborne(enemy))
        return stop(s,0x210ee8,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,view,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=!p[0x2f6]?BIND:p[0x2f6]==1?SAMPLE:FINISH;
    }
    if(s->substate67_stage==BIND){
        const int held=word(p+0x6ec)||gh_enemy_timers_held_weapon(&enemy->timers);
        size_t motion_row=0x648,sequence_row=0x9c;
        if(held){motion_row=0x44c;sequence_row=0x450;}
        else switch(request->dependency_kind){
        case 0x200: motion_row=0x98;break;
        case 0x20a: motion_row=0x828;sequence_row=0x82c;break;
        case 0x20f: motion_row=sequence_row=0xfbc;break;
        }
        const gh_object_view *source=&enemy->entry.resource;
        if(!source->bytes||!source->file_extent_known||source->file_extent>source->size||
           source->file_extent<motion_row+4||source->file_extent<sequence_row+4)
            return stop(s,0x21114c,GH_ACTOR_MOTION_BOUNDS);
        put(p+0x16d0,word(p+0x16d0)|0x8000u);
        if(held)p[0x2f7]=0;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(source->bytes+motion_row),word(source->bytes+sequence_row),
                0,0,p[0x17c3]?2:0,0);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!view->alias_f0)return stop(s,0x211160,GH_ACTOR_MOTION_ARGUMENT);
        memmove(p+0x5c0,view->alias_f0,12);
        ++p[0x2f6];
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(number(word(p+0x24c))>0.0f){
            if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
            int ended;
            gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
                *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
            if(status)return stop(s,pc?pc:0x157c18,status);
            s->substate67_stage=ROTATE;
        }else s->substate67_stage=SET_START;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(view,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(view,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!view->alias_f0||!set_round(&env,FE_TOWARDZERO))return stop(s,0x2111c8,GH_ACTOR_MOTION_CALLEE);
        const float x=add(mul(number(word(view->alias_f0)),0.99f),mul(number(word(p+0x5c0)),0.01f));
        const float z=add(mul(number(word(view->alias_f0+8)),0.99f),mul(number(word(p+0x5c8)),0.01f));
        if(fesetenv(&env)||!isfinite(x)||!isfinite(z))return stop(s,0x2111c8,GH_ACTOR_MOTION_CALLEE);
        put(view->alias_f0,bits(x));
        put(view->alias_f0+8,bits(z));
        s->substate67_stage=SET_START;
    }
    if(s->substate67_stage==SET_START){
        if((word(p+0x16d0)&0x20000000u)||number(word(p+0x16c0))>0.0f){
            if(!view->alias_f0)return stop(s,0x211218,GH_ACTOR_MOTION_ARGUMENT);
            memmove(p+0x6d0,view->alias_f0,12);
            put(p+0x6e0,word(p+0x104));
            enemy_decision(p,0,0x75,0);
        }
        s->substate67_stage=FINISH;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status advance_jump_00240548_00240fa0(gh_enemy202_move *s,uint8_t *p)
{
    enum {BIND_FALL=60,GIVE,ADVECT,SAMPLE_FALL,ROTATE_FALL,TRANSLATE_FALL,GROUND,
          BIND_LAND,SAMPLE_LAND,DELAY,CHOOSE,ROTATE_LAND,TRANSLATE_LAND};
    gh_enemy_actor *enemy=s->enemy;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    const int arena_em0a=r103_arena_em0a(&enemy->entry);
    const int balcony=s->pending_ai_pc==0x240fa0;
    if(balcony){
        const gh_enemy_entry *entry=&enemy->entry;
        if(!r103_balcony_actor(entry,p)||half(p+0x2f4)!=0x7600||p[0x2f7])
            return stop(s,0x240fa0,GH_ACTOR_MOTION_UNSUPPORTED);
    }else if(!r102_area11_obstacle(work,p)&&!r102_mount_passenger(enemy)&&!r101_arena_airborne(enemy)&&
        !r103_arena_jumper(&enemy->entry)&&!arena_em0a&&!r103_arena_boss(&enemy->entry))
        return stop(s,0x240548,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!actor->alias_f0||!enemy->b.canonical_rate)
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        static const unsigned phases[]={BIND_FALL,GIVE,BIND_LAND,SAMPLE_LAND};
        if(p[0x2f6]>3)return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=phases[p[0x2f6]];
    }
    if(s->substate67_stage==BIND_FALL||s->substate67_stage==BIND_LAND){
        const int landed=s->substate67_stage==BIND_LAND;
        /* Original 240548 selects the EM0A obstacle-jump pair at 884/88C. */
        const unsigned dependency=word(p+0x564);
        const size_t base=dependency==0x20a?0x884u:dependency==0x20f?0xd60u:0x104u;
        /* 241000 starts the authored drop directly. 241174 joins
         * the ordinary MD0 landing, without the 75 speed multiplier. */
        const size_t row=balcony&&!landed?0x434u:base+(landed?8u:0u);
        const gh_object_view *source=&enemy->entry.resource;
        if(!source->bytes||!source->file_extent_known||source->file_extent>source->size||source->file_extent<row+8)
            return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(landed)memmove(p+0x1660,actor->alias_f0,12);
            if(!balcony||landed){
                fenv_t env;
                if(!set_round(&env,FE_TOWARDZERO))return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_CALLEE);
                for(size_t i=0;i<3;++i)put(p+0x580+4*i,bits(sub(number(word(p+0x6d0+4*i)),
                    number(word(actor->alias_f0+4*i)))));
                if(fesetenv(&env))return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_CALLEE);
                put(p+0x104,word(p+0x6e0));
            }
            const gh_actor_motion_status opened=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(source->bytes+row),word(source->bytes+row+4),0,3,p[0x17c3]?2:0,0);
            if(opened)return stop(s,call->frontier?call->frontier:0x2a8578,opened);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!balcony&&!landed)put(p+0x600,0x41f00000u);
        ++p[0x2f6];
        s->substate67_stage=landed?SAMPLE_LAND:GIVE;
    }
    if(s->substate67_stage==GIVE){
        put(p+0x16d0,word(p+0x16d0)|0x1000u);
        const gh_actor_motion_status status=body_give_00262750(s,p,2);
        if(status)return status;
        if(balcony)put(p+0x16d0,word(p+0x16d0)|0x30000u);
        s->substate67_stage=balcony?SAMPLE_FALL:ADVECT;
    }
    if(s->substate67_stage==ADVECT){
        const float rate=number(word(p+0x5a8));
        const float time=number(word(p+0x600));
        fenv_t env;
        if(!isfinite(rate)||!isfinite(time)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x240878,GH_ACTOR_MOTION_UNSUPPORTED);
        float position[3],remaining[3];
        for(size_t i=0;i<3;++i){
            const float residual=number(word(p+0x580+4*i));
            const float delta=mul(mul(residual,0.1f),rate);
            position[i]=add(number(word(actor->alias_f0+4*i)),delta);
            remaining[i]=sub(residual,delta);
        }
        const float next_time=sub(time,rate);
        if(fesetenv(&env)||!isfinite(position[0])||!isfinite(position[1])||!isfinite(position[2]))
            return stop(s,0x240878,GH_ACTOR_MOTION_UNSUPPORTED);
        if(time>0.0f){p[0x617]=1;put(p+0x600,bits(next_time));}
        put(p+0x16d0,word(p+0x16d0)|0x30000u);
        memcpy(actor->alias_f0,position,sizeof(position));
        memcpy(p+0x580,remaining,sizeof(remaining));
        s->substate67_stage=SAMPLE_FALL;
    }
    if(s->substate67_stage==SAMPLE_FALL||s->substate67_stage==SAMPLE_LAND){
        const int landed=s->substate67_stage==SAMPLE_LAND;
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(!landed&&ended)p[0x2f6]=2;
        s->substate67_stage=landed?(ended?DELAY:ROTATE_LAND):ROTATE_FALL;
    }
    if(s->substate67_stage==DELAY){
        fenv_t env;
        uint32_t draw;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x31d000,GH_ACTOR_MOTION_CALLEE);
        const gh_init_status result=gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw);
        float delay=0;
        if(!result){
            const volatile float number31=(float)(draw>>1);
            const float fraction=mul(number31,0x1p-31f);
            delay=add(mul(mul(fraction,5.0f),30.0f),150.0f);
        }
        if(fesetenv(&env)||result)return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16e4,bits(delay));
        s->substate67_stage=CHOOSE;
    }
    if(s->substate67_stage==CHOOSE){
        const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE_LAND;
    }
    if(s->substate67_stage==ROTATE_FALL||s->substate67_stage==ROTATE_LAND){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        ++s->substate67_stage;
    }
    if(s->substate67_stage==TRANSLATE_FALL||s->substate67_stage==TRANSLATE_LAND){
        const int landed=s->substate67_stage==TRANSLATE_LAND;
        if(gh_player_root_translation_scaled_0014f928(actor,work,landed&&!balcony?1.5f:1.0f,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=landed?5:GROUND;
    }
    if(s->substate67_stage==GROUND){
        if(half(p+0x3ac)&0x10u){
            if(!enemy->b.actors)return stop(s,0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
            float surface[4]={0,0,0,1};
            gh_scene_ray_request ray={.mask=2,.hit_position=surface,.segmented=1};
            memcpy(ray.from,p+0x490,12);
            memcpy(ray.to,actor->alias_f0,12);
            ray.from[3]=ray.to[3]=1;
            ray.from[1]=add(ray.from[1],0.5f);
            int hit;
            if(gh_scene_ray_query_00131e10(enemy->b.actors,&ray,&hit,&pc))
                return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit){put(actor->alias_f0+4,bits(surface[1]));p[0x2f6]=2;}
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status advance_r102_route_wait(gh_enemy202_move *s,uint8_t *p,int cooldown)
{
    enum { BIND=110, FACE, SAMPLE, ROTATE, TRANSLATE, CHECK_TIMER, CHOOSE };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_boot_work *work=enemy->b.entry.work;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    const uint32_t old_flags=word(p+0x16d0);
    uint32_t pc=0;
    if(!s->substate67_stage){
        put(p+0x16d0,old_flags|0x400u);
        if(p[0x2f6]==(cooldown?10:0))s->substate67_stage=BIND;
        else s->substate67_stage=p[0x2f6]==(cooldown?11:1)?FACE:CHECK_TIMER;
    }
    if(s->substate67_stage==BIND){
        const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
        const gh_object_view *resource=&enemy->entry.resource;
        const size_t row=word(p+0x6ec)||held?0x44c:0xcf8;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
            resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,cooldown?0x219d4c:0x21a434,GH_ACTOR_MOTION_BOUNDS);
        put(p+0x16d0,(word(p+0x16d0)&~0x8000u)|2u);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(cooldown)put_half(p+0x568,150);
        ++p[0x2f6];
        s->substate67_stage=FACE;
    }
    if(s->substate67_stage==FACE){
        float target[3],origin[3],turn;
        const float rate=number(word(p+0x5a8));
        const float work_rate=number(word((const uint8_t *)work+0x55c));
        const float yaw=number(word(p+0x104));
        fenv_t env;
        if(!position(actor,origin)||!position(s->player,target)||!isfinite(rate)||!isfinite(work_rate)||
           !set_round(&env,FE_TOWARDZERO))return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(rate,number(0x3dc90fdb)),work_rate);
        const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            origin,target,yaw,cap,&turn,&pc);
        float result=status?yaw:add(yaw,turn);
        if(fesetenv(&env)||status||gh_id_angle_reference_001f7d48(result,&result))
            return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(result));
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=CHECK_TIMER;
    }
    if(s->substate67_stage==CHECK_TIMER){
        const float remaining=number(word(p+0x16c0));
        if(!isfinite(remaining))return stop(s,0x26ea28,GH_ACTOR_MOTION_UNSUPPORTED);
        if(cooldown){
            const uint16_t frames=(uint16_t)(half(p+0x568)-1u);
            put_half(p+0x568,frames);
            if(frames>INT16_MAX){
                put(p+0x16d4,word(p+0x16d4)|1u);
                s->substate67_stage=CHOOSE;
            }else if(remaining>0)p[0x2f6]=0;
        }else if(remaining>0)enemy_decision(p,0,0x13,0);
        else if(word(p+0x16d0)&0x20000000u)s->substate67_stage=CHOOSE;
        if(s->substate67_stage==CHECK_TIMER)s->substate67_stage=5;
    }
    if(s->substate67_stage==CHOOSE){
        const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* TXE0 changes runtime emNo to227, retaining the original MD0 resource.
 * 218C48 mode8 and23F970 dispatch by that runtime identity, not room/stamp. */
#include "registered_exchanged_pickup.h"
static int registered_exchanged_pickup_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_actor *enemy=s->enemy;
    if(!enemy||word(p+0x564)!=0x227||word(p+0x16c4)!=8||!registered_motion(&s->runtime))return 0;
    const gh_enemy_entry *entry=&enemy->entry;
    const gh_actor_motion *motion=&enemy->motion.motion;
    return s->runtime.entry==entry&&s->runtime.motion==motion&&entry->object.view.bytes==p&&
        gh_registered_exchanged_pickup_owner(entry,motion);
}

static gh_actor_motion_status advance_substate13_00218c48(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_boot_work *work=enemy->b.entry.work;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    uint32_t pc=0;
    const uint32_t dependency=word(p+0x564);
    const unsigned stamp=half(p+0x640);
    const uint32_t mode=word(p+0x16c4);
    /* A damaged exchanged identity must not fall back to the legacy200 gate. */
    if(mode==8&&enemy->entry.request.dependency_kind==0x200&&
       (enemy->entry.request.dependency_flags&1u)&&!registered_exchanged_pickup_owner(s,p))
        return stop(s,0x218c48,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 436690[0] -> 218D04: unarmed EM00 uses C0/C4, EM02 and EM03
     * variant zero use 4366E0 -> 218DA4 -> 660/664. Keep this pair
     * when checking a resumed call after 219434 changed the state. */
    /* 436690[6] -> 218D04. The 200 default uses C0/C4; 202/203
     * variant 0 use 660/664. 219364 then tests the native +6EC.
     * 436F00[6] -> 219EE0 clears bit 1 and returns to 2112F0. */
    /* 436690[2] shares the walk setup. Its 436F00[2] tail is 219F20
     * (choice) and the moving branch additionally tests the player ray. */
    /* 436690[2,6] -> 218D04, 4366E0[20A - 202] -> 218E68.
     * Only mode 14 takes the alternate SEQ at 848. */
    const int md2_walk=(mode==2||mode==6)&&registered_em0a_locomotion_owner(s,p)&&
        !enemy->timers.room_weapon_factory&&registered_own_motion_resource(s);
    /* The exchanged EM27 walker below uses C0/C8, never 660/664. */
    const int walk_owner=md2_walk||(dependency!=0x227&&(mode==6||mode==2)&&registered_home_owner(s,p));
    const size_t destination_row=md2_walk?0x840:walk_owner&&enemy->timers.held?0x4b8:
        (mode==0||walk_owner)?(dependency==0x200?0xc0:0x660):
        (dependency==0x200?0xb0:0x650);
    const gh_actor_motion_call *destination_call=&s->substate67_motion;
    const int destination_resume=s->substate67_stage>=95&&s->substate67_stage<=104&&
        destination_call->active&&destination_call->complete&&destination_call->current==motion&&
        destination_call->next.resource==enemy->entry.resource.bytes&&
        enemy->entry.resource.bytes&&enemy->entry.resource.file_extent_known&&
        enemy->entry.resource.file_extent<=enemy->entry.resource.size&&
        enemy->entry.resource.file_extent>=destination_row+8&&
        destination_call->motion_offset==word(enemy->entry.resource.bytes+destination_row)&&
        destination_call->candidate_offset==word(enemy->entry.resource.bytes+destination_row+4);
    /* Original mode1 (the deferred 295F80 destination) shares this handler
     * across registered unarmed defaults. 436690 selects 218FC4, whose
     * dependency table selects B0/B4 or 650/654, not the mode0 walk rows. */
    const int registered_destination=(mode<=1&&registered_unarmed_destination_kind(s,p,mode))&&
        ((half(p+0x2f4)==0x1300&&p[0x2f6]<=1&&!p[0x2f7])||destination_resume);
    const int registered_walk=walk_owner&&(destination_resume||
        (half(p+0x2f4)==0x1300&&!p[0x2f7]&&(!p[0x2f6]||
         (p[0x2f6]==1&&!(motion->original_call.flags&~2u)&&
          completed_registered_motion_call(s,0,10,motion->original_call.flags)&&
          bound_recovery_row(s,destination_row)))));
    /* Original436690 mode3 shares mode1's 218FC4 dependency row table.
     * Its tail additionally performs the original near-player ray/choice. */
    const int registered_pursuit=dependency==0x200&&
        registered_unarmed_destination_kind(s,p,3)&&
        ((half(p+0x2f4)==0x1300&&p[0x2f6]<=1&&!p[0x2f7])||destination_resume);
    const int explosive_escape=mode==7&&r101_arena_em0f(enemy)&&p[0x2f7]<=1;
    const int r105=mode==2&&r105_battle_enemy(work,p);
    const int area11=work->room==0x102&&mode==2&&
        ((stamp==0x17&&dependency==0x202)||(stamp==7&&dependency==0x200));
    const int gate=r102_gate_reinforcement(work,p);
    const int arena=gh_enemy204_is_r103_entry(&enemy->entry.request,work->room);
    const int arena_boss=arena&&stamp<2&&mode==3;
    const int arena_reinforcement=arena&&stamp>=2&&mode==2;
    /* AT02 uses its original approach and both west waves can walk to their camera destination. */
    const int at2=r100_at2_enemy(work,p);
    const int camera_walk=registered_destination||((at2||r100_at3_enemy(work,p))&&mode==0);
    const int approach=(registered_walk&&mode==2)||registered_pursuit||r105||area11||gate||arena_boss||arena_reinforcement||(at2&&mode==2);
    const int r102=r102_route_runner(work,p)&&(mode==0||mode==10||mode==11||mode==12);
    if(r102&&(s->substate67_stage>=110||(s->substate67_stage==0&&(p[0x2f6]==10||p[0x2f6]==11))))
        return advance_r102_route_wait(s,p,1);
    const int em00=dependency==0x200&&((stamp==10&&p[0x1650]==5)||
        (stamp==3&&p[0x1650]==2)||(stamp==20&&!p[0x1650]));
    const int em02_home=dependency==0x202&&((stamp==4&&p[0x1650]==2)||at2);
    const int em0a=dependency==0x20a&&stamp==0&&p[0x1650]==3;
    const int em0a_formation=em0a&&mode==9;
    const int r102_em00=work->room==0x102&&dependency==0x200;
    const int east_em27_home=mode==6&&r102_east_em27(work,p);
    const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
    const gh_om_object *return_object=east_em27_home&&!held?gh_enemy_timers_room_weapon(&enemy->timers):NULL;
    const int returning_attached=return_object&&gh_registered_em27_home363(
        &enemy->entry.initialize.model.model,&return_object->view)==return_object;
    const int r101_armed=mode==6&&r101_em03_stamp13(work->room,p)&&
        held&&held->weapon&&held->weapon->kind==0x361;
    const int r101_home=mode==6&&(r101_em00_stamp12(work->room,p)||r101_em00_stamp15(work->room,p)||r101_em02_stamp5(work->room,p)||r101_armed);
    const int r102_home=mode==6&&(r102_em00||east_em27_home||r102_gate_actor(work,p)||r102_at0b_em02(work,p));
    /* 436690 sends modes 6 and 8 through 218D04. The exchanged
     * dependency uses 436774 -> 218D5C for both, but only mode 8 picks up. */
    const int r105_return=mode==6&&work->room==0x105&&s->runtime.entry==&enemy->entry&&
        s->runtime.motion==motion&&registered_motion(&s->runtime)&&
        gh_enemy_entry_model_is_r105_em27(motion->b.model);
    /* The two unarmed gate guards also retain their own assigned
     * drop when 2705D8 sends them back through the EM27 walk. */
    const int street_return=mode==6&&(registered_north_exchange(s,p)||registered_gate_unarmed(s,p));
    const int exchanged_owner=(street_return||r105_return||registered_exchanged_pickup_owner(s,p))&&!word(p+0x6ec)&&
        !gh_enemy_timers_held_weapon(&enemy->timers)&&!gh_enemy_timers_room_weapon(&enemy->timers);
    const int exchanged_walk=exchanged_owner&&completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u)&&
        motion->motion.offset==word(enemy->entry.resource.bytes+0xc0)&&
        motion->sequence_offset==word(enemy->entry.resource.bytes+0xc8);
    const int exchanged_resume=exchanged_owner&&s->substate67_stage>=95&&s->substate67_stage<=104&&
        s->substate67_motion.complete&&s->substate67_motion.current==motion&&
        exchanged_walk;
    const int exchanged_route=exchanged_owner&&
        ((half(p+0x2f4)==0x1300&&!p[0x2f7]&&
          (!p[0x2f6]||(p[0x2f6]==1&&exchanged_walk)))||exchanged_resume);
    /* The placed MD0 retains its assigned drop while turning back.
     * 218C48 uses C0/C8 here, even when C0/C4 was active in pursuit. */
    const int placed_home=exchanged_route&&(street_return||r105_return);
    /* 436690[8] -> 218D04 -> 218D30. The ordinary MD0 walk
     * reads C0/C4. Its exchanged counterpart above takes C0/C8. */
    const int pickup_owner=mode==8&&registered_unarmed_em00_choice_owner(s,p)&&
        registered_own_motion_resource(s)&&!enemy->timers.held&&!enemy->timers.room_weapon_factory;
    const int pickup_walk=pickup_owner&&completed_registered_motion_call(s,0,10,p[0x17c3]?2u:0u)&&
        bound_recovery_row(s,0xc0);
    const int ordinary_pickup=pickup_owner&&
        ((half(p+0x2f4)==0x1300&&!p[0x2f7]&&(!p[0x2f6]||(p[0x2f6]==1&&pickup_walk)))||
         (s->substate67_stage>=95&&s->substate67_stage<=104&&s->substate67_motion.complete&&
          s->substate67_motion.current==motion&&pickup_walk));
    const int pickup_route=ordinary_pickup||((r102_em00||exchanged_route)&&mode==8);
    /* The R200 opening actors use mode 6 and their original home-walk clip pairs. */
    const int r200_em1a_home=dependency==0x21a&&!stamp&&!p[0x1650];
    const int r200_home=work->room==0x200&&mode==6&&
        ((dependency==0x201&&stamp==0x0d)||(dependency==0x20c&&stamp==0x0c)||
         (dependency==0x202&&stamp==1&&!p[0x1650])||r200_em1a_home||
         (dependency==0x200&&stamp==2&&!p[0x1650]&&half(p+0x2f4)==0x1300&&
          p[0x2f6]<=1&&!p[0x2f7]&&gh_enemy201_is_r200_entry(&enemy->entry.request,work->room)));
    if(!registered_walk&&!r102&&!approach&&!camera_walk&&!explosive_escape&&!r101_home&&!r102_home&&!placed_home&&!pickup_route&&!r200_home&&(work->room!=0x100||
       (!em0a_formation&&(mode!=6||(dependency!=0x203&&!em00&&!em02_home&&!em0a)))))
        return stop(s,0x218c48,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        put(p+0x16d0,(word(p+0x16d0)&~0x8000u)|0x400u);
        if(p[0x2f6]>1||(p[0x2f7]&&!explosive_escape))
            return stop(s,0x218ca8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=p[0x2f6]?95:94;
    }
    if(s->substate67_stage==94){
        if(!r102&&(word(p+0x6ec)||(!registered_walk&&!r200_home&&!r101_armed&&!returning_attached&&gh_enemy_timers_weapon_kind(&enemy->timers))))
            return stop(s,0x219364,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_object_view *resource=&enemy->entry.resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            /* Modes 0, 2, 6 and 8 use the same dependency table. Mode 3
             * uses 10B0/10B4 for the EM14 and EM15 walking animation. */
            size_t row=dependency==0x200?0xc0:(em0a||(arena_reinforcement&&dependency==0x20a))?0x840:0x660;
            if(registered_destination||registered_pursuit||registered_walk)row=destination_row;
            if(r200_home)row=dependency==0x20c?0x1ec4:r200_em1a_home?0x10c0:
                dependency==0x202?0x660:0xc0;
            if(explosive_escape)row=0xd10;
            if(arena_boss)row=0x10b0;
            if(r101_armed)row=0x4b8;
            if(r102)row=held?(held->weapon->kind==0x3b7?0x4f4:0x4b8):word(p+0x6ec)?0x4b8:0xd10;
            /* 436774 dispatches EM27 to 218D5C and its C0/C8 pair. */
            if(east_em27_home||exchanged_route)row=0xc0;
            /* 219360 overrides the dependency row after dispatch. A live
             * attached OM363 follows 21936C..219384, selecting 4B8/4BC. */
            if(returning_attached)row=0x4b8;
            const size_t candidate=row+(((east_em27_home&&!returning_attached)||exchanged_route)?8:4);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<candidate+4||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x219358,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+candidate),
                0,10,p[0x17c3]?2:0,!r101_home&&!r200_home&&!explosive_escape);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f0,90);
        p[0x2f6]=1;
        s->substate67_stage=95;
    }
    if(s->substate67_stage==95){
        float origin[3],target[3],angle;
        memcpy(target,p+(mode==12?0x16b0:0x16a0),12);
        const float yaw=number(word(p+0x104));
        if(!position(actor,origin)||
            gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,target,yaw,
                number(0x40490fdb),&angle,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(ordered_abs(angle)>number(0x3fc90fdb)){
            enemy_decision(p,0,8,1);
            put(p+0x16d4,word(p+0x16d4)|1u);
        }else{
            const float rate=number(word(p+0x5a8));
            const float work_rate=number(word((const uint8_t *)work+0x55c));
            fenv_t env;
            if(!isfinite(rate)||!isfinite(work_rate)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(rate,number(0x3ec90fdb)),work_rate);
            gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                origin,target,yaw,cap,&angle,&pc);
            float next=status?0:add(yaw,angle);
            if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(next));
        }
        s->substate67_stage=96;
    }
    if(s->substate67_stage==96){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=97;
    }
    if(s->substate67_stage==97){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=98;
    }
    if(s->substate67_stage==98){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=99;
    }
    if(s->substate67_stage==99){
        float origin[3],home[3];
        memcpy(home,p+0x16b0,12);
        const float timer=number(word(p+0x16c0));
        if(!position(actor,origin)||!isfinite(home[0])||!isfinite(home[1])||
            !isfinite(home[2])||!isfinite(timer))
            return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
        const int arrived=distance_xz(home,origin)<1.0f&&ordered_abs(sub(home[1],origin[1]))<1.0f;
        if(fesetenv(&env))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(timer<=0||arrived){
            put(p+0x16c0,0);
            if(pickup_route&&timer>0){
                enemy_decision(p,0,0x73,0);
                s->substate67_stage=5;
            }else if(approach||camera_walk||explosive_escape||pickup_route||(r102&&mode==0)){
                put(p+0x16d4,word(p+0x16d4)|1u);
                s->substate67_stage=104;
            }else if(r102){
                if(mode==12){
                    p[0x2f4]=0;
                    p[0x2f5]=0x13;
                    p[0x2f6]=10;
                }else{
                    put(p+0x16d0,word(p+0x16d0)&~0x20000000u);
                    if(mode==10)p[0x1650]=4;
                    enemy_decision(p,0,mode==10?1:0x14,0);
                }
                s->substate67_stage=5;
            }else{
                if(em0a_formation)enemy_decision(p,0,0x66,2);
                else{
                    enemy_decision(p,0,3,0);
                    put(p+0x16d0,word(p+0x16d0)&~2u);
                }
                s->substate67_stage=5;
            }
        }else s->substate67_stage=approach?101:100;
    }
    if(s->substate67_stage==101){
        const float distance=number(word(p+0x618));
        if(!isfinite(distance)||distance<0)return stop(s,0x219eac,GH_ACTOR_MOTION_UNSUPPORTED);
        if(distance<25){
            gh_scene_ray_request ray={.mask=7,.segmented=1};
            if(!position(actor,ray.from)||!position(s->player,ray.to))
                return stop(s,0x219ed0,GH_ACTOR_MOTION_UNSUPPORTED);
            ray.from[3]=ray.to[3]=1;
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x131e10,GH_ACTOR_MOTION_CALLEE);
            ray.from[1]=add(ray.from[1],0.5f);
            ray.to[1]=add(ray.to[1],0.5f);
            if(fesetenv(&env))return stop(s,0x131e10,GH_ACTOR_MOTION_CALLEE);
            int hit;
            if(!enemy->b.actors||gh_scene_ray_query_00131e10(enemy->b.actors,&ray,&hit,&pc))
                return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!hit){
                put(p+0x16c0,0);
                put(p+0x16d0,word(p+0x16d0)|2u);
                put(p+0x16d4,word(p+0x16d4)|1u);
                s->substate67_stage=102;
            }
        }
        if(s->substate67_stage==101)s->substate67_stage=100;
    }
    if(s->substate67_stage==102||s->substate67_stage==104){
        const int arrived=s->substate67_stage==104;
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=arrived?5:100;
    }
    if(s->substate67_stage==100){
        int selected;
        gh_actor_motion_status status=enemy_door_ray_0024bb68(s,p,&selected);
        if(status)return status;
        s->substate67_stage=!selected&&(registered_walk||r102_home||placed_home||pickup_route||approach||camera_walk||r102||r200_home||explosive_escape)?103:5;
    }
    if(s->substate67_stage==103){
        gh_actor_motion_status status=gh_enemy_door_jump_0024bda0(s,s->runtime.entry,s->elf,s->elf_bytes);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* Original 23F970, phase 0 selects the pickup motion then falls through
 * to its first sample. A completed clip still applies both root deltas. */
static gh_actor_motion_status advance_ground_pickup_0023f970(gh_enemy202_move *s,uint8_t *p)
{
    enum {OPEN=110,SAMPLE,DECIDE,ROTATE,TRANSLATE,PICKUP,ATTACH};
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_boot_work *work=enemy->b.entry.work;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    uint32_t pc=0;
    /* 23F9A8 has one 488/48C pair for both source types. 2705D8 can
     * change the decision before the last rotation and attachment. */
    const int ordinary=registered_em00_motion_owner(s,p)&&registered_own_motion_resource(s)&&
        (s->substate67_stage>=DECIDE||(word(p+0x16c4)==8&&
         (!p[0x2f6]?registered_unarmed_em00_choice_owner(s,p):1)));
    const int owner=ordinary||registered_exchanged_pickup_owner(s,p);
    const int clip=owner&&completed_registered_motion_call(s,0,3,p[0x17c3]?2u:0u)&&bound_recovery_row(s,0x488);
    const int pickup=owner&&
        ((half(p+0x2f4)==0x7300&&!p[0x2f7]&&
          (!p[0x2f6]||(p[0x2f6]==1&&clip)))||
         (s->substate67_stage>=DECIDE&&s->substate67_stage<=ATTACH&&clip));
    const int legacy=work->room==0x102&&word(p+0x564)==0x200&&
        !(enemy->entry.request.dependency_kind==0x200&&(enemy->entry.request.dependency_flags&1u));
    if(!legacy&&!pickup)
        return stop(s,0x23f970,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage)
        s->substate67_stage=p[0x2f6]==0?OPEN:p[0x2f6]==1?SAMPLE:PICKUP;
    if(s->substate67_stage==OPEN){
        const gh_object_view *resource=&enemy->entry.resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const size_t row=0x488;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x23f98c,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                0,3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        p[0x2f6]=1;
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?DECIDE:ROTATE;
    }
    if(s->substate67_stage==DECIDE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=PICKUP;
    }
    if(s->substate67_stage==PICKUP){
        if(!word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(&enemy->timers)&&(half(p+0x3ac)&1u)){
            float target[3];
            gh_player_target found;
            gh_actor_motion_status status=find_ground_weapon_002ddab0(s,2.25f,1,&found,target);
            if(status)return status;
            s->pickup_weapon_handle=found.handle;
        }
        s->substate67_stage=s->pickup_weapon_handle?ATTACH:5;
    }
    if(s->substate67_stage==ATTACH){
        gh_actor_motion_status status=work->room==0x101&&ordinary&&s->enemies?
            gh_enemy_ems_pickup_0026ab20(s->enemies,enemy,s->pickup_weapon_handle):
            gh_enemy_timers_pickup_room_weapon_0026ab20(&enemy->timers,
            &enemy->entry,s->projectile_factory,s->pickup_weapon_handle,enemy->b.actors,enemy->b.weapon_scroll);
        if(status)return stop(s,enemy->timers.frontier?enemy->timers.frontier:0x26ab20,status);
        s->pickup_weapon_handle=0;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* 24DC38 selects either EM00 front recoil. The completed sample, not
 * the next frame at +430, supplies the SEQ flags to either interrupt. */
static int em00_front_recoil_sample(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    uint16_t count,flags;
    const uint8_t *a=gh_twin_sample_intervals(m,p,1,&count,&flags);
    const int first=bound_recovery_row(s,0x2e0);
    return a&&!p[0x436]&&m->sequence_time>=0&&m->sequence_time<m->motion.frames-1&&
        m->step_dt>0&&isfinite(m->step_dt)&&number(word(p+0x430))==m->sequence_time+m->step_dt&&
        (first||bound_recovery_row(s,0x2e8))&&completed_registered_motion_call(s,0,2,p[0x17c3]?2:0)&&
        count==1&&m->motion.frames==(first?58:81)&&half(a)==(first?41:33)&&
        half(a+2)==m->motion.frames&&word(a+4)==0x10&&flags==(m->sequence_time>=half(a)?0x10:0);
}

static int wave_counter_entry(const gh_enemy202_move *,const uint8_t *,unsigned,int,int);

static int default_deflect_window(const gh_actor_motion *,const uint8_t *);

static int unarmed_evade_predecessor(const gh_enemy202_move *s,const uint8_t *p)
{
    const unsigned power=word(p+0x17b4);
    /* 43B330[0] -> 23DC58. A rank-two deflection may select 0A/1
     * at 23DCC0 without applying damage or sampling a front recoil. */
    if(p[0x2f7]&&gh_actor_motion_bound_deflect(s->runtime.motion,0x3bc))
        return heat_category(s)==2&&power&&power<=0x7fffu&&word(p+0x17ac)==half(p+0x54a)&&
            default_deflect_window(s->runtime.motion,p);
    /* 24E524 checks 17B9 before the rear ray and variant-one handoff.
     * MD1's 42E8C4 -> 20654C clears that selector. */
    if(p[0x2f7])return power&&power<=0x7fffu&&
        word(p+0x17ac)==half(p+0x54a)+power&&em00_front_recoil_sample(s,p);
    /* Give12 can miss 20D398 and take the secondary 20CD00 draw.
     * Both refund HP and retain the very same front recoil and Take.
     * Only the selected 0A00 seeks five frames into the rear evade. */
    if(power==12){
        const gh_enemy_entry *entry=s->runtime.entry;
        const unsigned room=entry->b.work->room;
        uint32_t behavior;
        if(gh_enemy_room363_attached(s->enemy))behavior=0x04200102u;
        else if(room==0x105&&entry->request.entry_number)behavior=0x24200102u;
        else if(room==0x101&&entry->request.appearance==6&&p[0x1650]==6&&
                registered_unarmed_em00_choice_owner(s,p))behavior=0x24200002u;
        else return 0;
        return word(p+0x16d0)==behavior&&word(p+0x16d4)==0x08000000u&&
            s->runtime.motion->blend_frames==2&&gh_actor_motion_registered_md0_wave_counter(&s->runtime.motion->b)&&
            wave_counter_entry(s,p,heat_category(s),1,0);
    }
    /* 20CEE8's ordinary Give07 counter restores HP and seeks frame five. */
    const gh_actor_motion *m=s->runtime.motion;
    uint16_t count,flags;
    if((power!=3&&power!=4&&power!=6)||p[0x17c3]||
       word(p+0x17ac)!=half(p+0x54a)||word(p+0x17c4)!=UINT32_MAX||
       half(p+0x17c8)||!completed_registered_motion_call(s,0,10,0)||
       !gh_twin_sample_intervals(m,p,1,&count,&flags)||!(m->sequence_time>=0))return 0;
    if((word(p+0x16d0)&~0x400u)==0x24200202u&&word(p+0x16d4)==0x08000000u)
        return gh_enemy_em00_approach_counter_sample(s->enemy,p);
    /* A successful 20CEE8 roll preserves the turning or swing
     * invocation after Move clears the transient behavior flags. */
    if(bound_recovery_row(s,0xb0)||bound_recovery_row(s,0x144))
        return word(p+0x16d0)==0x04200002u&&word(p+0x16d4)==0x08000000u&&
            m->sequence_time<m->motion.frames&&
            (bound_recovery_row(s,0xb0)?!count&&!flags:count==5&&flags==0x50);
    if(flags)return 0;
    return (!count&&bound_recovery_row(s,0x98)&&m->sequence_time<m->motion.frames)||
        (count==4&&bound_recovery_row(s,0x1ac)&&m->sequence_time<10);
}

static int registered_default_reaction_owner(const gh_enemy202_move *,const uint8_t *);
static int room_pickup_pending(const gh_enemy_timers *);
static int registered_unarmed_evade(const gh_enemy202_move *s,const uint8_t *p,int binding,int returning)
{
    const gh_actor_motion *m=s->runtime.motion;
    const gh_actor_motion_call *call=&s->substate67_motion;
    /* 214E80 subtracts 205. MD0 and MD1 both take EC/F0.
     * MD1 reaches variant one from deflection, not 24E524 recoil. */
    const int md1=word(p+0x564)==0x203;
    const int armed=gh_enemy_room363_attached(s->enemy)&&!s->enemy->timers.room_weapon_drop_stage;
    if(!s->enemy||m!=&s->enemy->motion.motion||s->runtime.entry!=&s->enemy->entry||
       s->runtime.timers!=&s->enemy->timers||s->enemy->timers.held||
       (room_pickup_pending(s->runtime.timers)&&!armed)||
       !positive_hp(p)||p[0x17c3]>1||!registered_default_reaction_owner(s,p)||
       m->b.model->motion_owner!=m||!own_motion_resource(&m->b)||m->b.resource_bytes<0xf4||
       m->b.resource_bytes!=s->runtime.entry->resource.file_extent||
       !gh_enemy_entry_model_has_registered_resource(m->b.model))return 0;
    if(md1&&(armed||!registered_md1_walk_owner(s,p,0)))return 0;
    if(returning)return completed_default_evade(s);
    if(md1&&p[0x2f7]!=1)return 0;
    if(half(p+0x2f4)!=0xa00||p[0x2f6]!=(binding?0:1)||p[0x2f7]>1)return 0;
    const uint32_t start=p[0x2f7]?0:0x40a00000u;
    const uint16_t flags=p[0x17c3]?0x42:0x40;
    if(!binding)return bound_recovery_row(s,0xec)&&completed_registered_motion_call(s,start,3,flags);
    if(!call->active)return (!armed||word(p+0x17b4)==12)&&
        (!md1||gh_actor_motion_bound_deflect(m,0x3bc))&&unarmed_evade_predecessor(s,p);
    /* Opening C1 clears the old receipt before releasing its effects. */
    return recovery_call_has_row(s,0xec)&&!call->complete&&call->release_previous&&
        call->next.model==m->b.model&&call->next.work==m->b.work&&own_motion_resource(&call->next)&&
        call->next.resource_bytes==m->b.resource_bytes&&call->start_frame_bits==start&&
        call->blend_frames==3&&call->flags==flags;
}

/* 436310[3] reaches 215330. Both outcomes keep the issued EC/F0
 * invocation through the attack choice and the 2705D8 return. */
static int registered_md1_evade_exit(const gh_enemy202_move *s,const uint8_t *p)
{
    return word(p+0x564)==0x203&&registered_md1_walk_owner(s,p,0)&&
        !s->runtime.motion->original_call.start_frame_bits&&completed_default_evade(s)&&
        (p[0x436]||((half(p+0x3ac)&0x10u)&&number(word(p+0x17cc))<=0));
}

/* Original 214DE0 rear evade. EM00 and EM03 use EC/F0. R104 uses 194C/1950. */
static gh_actor_motion_status advance_rear_evade_00214de0(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=240, TURN, SAMPLE, CHOOSE, ATTACK, RESET, ROTATE, TRANSLATE };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    const unsigned stamp=half(p+0x640);
    uint32_t pc=0;
    const int opening=work->room==0x100&&word(p+0x564)==0x200&&(stamp==8||stamp==20||r100_at2_formation(work,p)||r100_at3_enemy(work,p));
    const int arena=r103_arena_em00(&enemy->entry);
    const int boss=r103_arena_boss(&enemy->entry);
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room);
    const unsigned variant=p[0x2f7];
    const int side_em00=work->room==0x101&&word(p+0x564)==0x200&&stamp==0x18&&p[0x1650]==6;
    const int side_em0f=r101_arena_em0f(enemy);
    /* Dependency 0227 reaches 214EAC (row EC) and the ordinary 215374 exit. */
    const int side_em27=r101_arena_em27(work,p);
    const int registered_em27=word(p+0x564)==0x227&&registered_motion(&s->runtime)&&
        s->runtime.entry==&enemy->entry&&enemy->entry.object.view.bytes==p;
    /* 214DE0 default EC/F0, then 215374's ordinary 202 choice. */
    const int released_em02=variant==1&&word(p+0x564)==0x202&&
        enemy->entry.initialize.model.occurrence==4&&registered_em02_after_drop(s,p);
    const unsigned stage=s->substate67_stage;
    const int unarmed_evade=(word(p+0x564)==0x200||word(p+0x564)==0x203)&&registered_unarmed_evade(s,p,
        stage==BIND||(!stage&&!p[0x2f6]),stage==RESET||(stage>=5&&stage<=38));
    /* A 20CEE8 refund cannot become 24E524's variant-one recoil by
     * changing the variant byte. Keep the original registered binding. */
    const int restored_approach=opening&&stamp==8&&word(p+0x16c4)==3&&
        !p[0x2f6]&&word(p+0x17ac)==half(p+0x54a)&&(word(p+0x16d0)&~0x400u)==0x24200202u;
    if(!unarmed_evade&&(restored_approach||(!opening&&!arena&&!boss&&!r104&&!side_em00&&!side_em0f&&!side_em27&&!registered_em27&&!released_em02)||
       (variant!=1&&!(variant==0&&(r104||boss||registered_em27)))))
        return stop(s,0x214de0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        if(p[0x2f6]>1)return advance_state0_tail(s,p);
        s->substate67_stage=p[0x2f6]?TURN:BIND;
    }
    if(s->substate67_stage==BIND){
        if(word(p+0x6e4)||word(p+0x6e8))return stop(s,0x26a938,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x6f0))return stop(s,0x1d04d0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x708))return stop(s,0x1d05c0,GH_ACTOR_MOTION_UNSUPPORTED);
        /* Matched214DE0 also passes276468's boolean mirror bit for214/215.
         * Reuse the existing boss motion path only on its registered model;
         * the authored EC/F0 pair and binding bounds are checked below. */
        const int registered_boss=boss&&motion->b.model==&enemy->entry.initialize.model.model&&
            gh_enemy_entry_model_is_registered(motion->b.model);
        if(boss&&!variant&&!registered_boss)
            return stop(s,0x214de0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(p[0x17c3]&&!side_em0f&&!side_em27&&!r104&&!registered_boss&&!registered_em27&&!released_em02&&!unarmed_evade)
            return stop(s,0x276468,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&enemy->entry.resource;
            const size_t row=r104?0x194cu:side_em0f?0xd08u:0xecu;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x2151e4,GH_ACTOR_MOTION_BOUNDS);
            const uint32_t mtb=word(resource->bytes+row),seq=word(resource->bytes+row+4);
            if(r104&&(mtb!=0x2c8540||seq!=0x2c9900))
                return stop(s,0x2151e4,GH_ACTOR_MOTION_UNSUPPORTED);
            const uint32_t duration=r104?0x40e00000u:side_em0f?0x40c00000u:0x40a00000u;
            /* 2151E8 makes variant zero seek to duration with immediate
             * cooldown. Variant one starts at zero and counts down duration. */
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,mtb,seq,variant?0:duration,3,0x40u|(p[0x17c3]?2u:0u),1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
            put(p+0x604,(r104||side_em0f)?0x3f800000:0x3f19999a);
            put(p+0x600,variant?duration:0);
            if(!variant)put(p+0x54c,0x41700000);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x16e0,0);
        p[0x2f6]=1;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        float from[3],to[3],delta;
        const float rate=number(word(p+0x5a8)),yaw=number(word(p+0x104));
        const float frame_rate=number(word((const uint8_t *)work+0x55c)),timer=number(word(p+0x600));
        fenv_t env;
        if(!position(actor,from)||!position(s->player,to)||!isfinite(rate)||!isfinite(frame_rate)||
           !isfinite(timer)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(rate,number(0x3e490fdb)),frame_rate);
        gh_player_target_status status=gh_player_target_angle_002da038(
            s->elf,s->elf_bytes,from,to,yaw,cap,&delta,&pc);
        float next=status?yaw:add(yaw,delta);
        const float remaining=timer>0?sub(timer,rate):timer;
        if(fesetenv(&env)||status||!isfinite(remaining))
            return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(next,&next))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(next));
        if(timer>0){
            put(p+0x600,bits(remaining));
            if(remaining<=0)put(p+0x54c,0x41700000);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        const float resistance=number(word(p+0x17cc));
        int ended;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!isfinite(resistance))return stop(s,0x26f1d8,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended||(resistance<=0&&(half(p+0x3ac)&0x10u))?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE&&r104){
        /* The dep0250 tail at 215960 draws only beyond the original radius. */
        const float distance=number(word(p+0x618));
        if(!isfinite(distance))return stop(s,0x215960,GH_ACTOR_MOTION_BOUNDS);
        if(distance>9.0f){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            enemy_decision(p,0,(draw&1u)?0x20:0x19,0);
        }
        s->substate67_stage=RESET;
    }
    if(side_em0f&&s->substate67_stage==CHOOSE)s->substate67_stage=RESET;
    if(s->substate67_stage==CHOOSE){
        if(boss){
            /* 294970 reads the native enemy manager's original pairing timer. */
            const float paired=number(word(enemy->entry.b.init->enemies+0x544));
            const float distance=number(word(p+0x618));
            if(!isfinite(paired)||!isfinite(distance))
                return stop(s,0x294970,GH_ACTOR_MOTION_BOUNDS);
            if(paired>0&&distance<36.0f){
                enemy_decision(p,0,distance<9.0f?0xa:0x17,1);
                s->substate67_stage=5;
                return advance_state0_tail(s,p);
            }
        }
        uint32_t random;
        if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&random))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(random&1u){
            enemy_decision(p,0,0x16,0);
            s->substate67_stage=RESET;
        }else s->substate67_stage=ATTACK;
    }
    if(s->substate67_stage==ATTACK){
        int chosen;
        gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
        if(status)return status;
        s->substate67_stage=RESET;
    }
    if(s->substate67_stage==RESET){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(side_em0f&&number(word(p+0x1714))<=0&&(half(p+0x3ac)&1u)&&word(p+0x6e4))
            return stop(s,0x26a638,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_player_root_translation_scaled_0014f928(actor,work,number(word(p+0x604)),
              GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* 23AA20 and 23AA2C use the same motion and distinct authored sequences. */
static gh_actor_motion_status advance_em0a_substate66_0023a950(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=201, SAMPLE, DECIDE, ROTATE, TRANSLATE, GIVE };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    gh_boot_work *work=enemy->b.entry.work;
    uint32_t pc=0;
    const int formation=work->room==0x100&&word(p+0x564)==0x20a&&!half(p+0x640)&&p[0x1650]==3;
    const int charge=registered_em0a_charge_followup(s,p);
    if((!formation&&!charge)||(!s->substate67_stage&&
       (p[0x2f7]!=(charge?1u:2u)||p[0x2f6]>1)))
        return stop(s,0x23a950,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        s->substate67_stage=p[0x2f6]?SAMPLE:BIND;
    }
    if(s->substate67_stage==BIND){
        const gh_object_view *resource=&enemy->entry.resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0xc2c||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x23a950,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+0xc20),word(resource->bytes+(p[0x2f7]==1?0xc24:0xc28)),
                0,3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        p[0x2f6]=1;
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?DECIDE:ROTATE;
    }
    if(s->substate67_stage==DECIDE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=GIVE;
    }
    if(half(p+0x3ac)&1u){
        gh_actor_motion_status status=body_give_00262750(s,p,0);
        if(status)return status;
    }
    s->substate67_stage=5;
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status advance_substate69_0023afd8(gh_enemy202_move *s,uint8_t *p)
{
    enum { OPEN=101, OPEN_RANDOM, TURN, TICK, IMPULSE, ROTATE, TRANSLATE,
           TIMER, DECIDE, OVERRIDE, FINISH, TICK_EXIT, OPEN_VOICE };
    gh_enemy_actor *enemy=s->enemy;
    const int devil=!enemy;
    gh_enemy_entry *entry=s->runtime.entry;
    const gh_enemy_actor_bindings *bindings=s->runtime.bindings;
    gh_actor_motion *motion=s->runtime.motion;
    gh_title_player_view *actor=&entry->object.view;
    gh_boot_work *work=entry->b.work;
    uint32_t pc=0;
    const int registered_counter=!devil&&
        (gh_enemy_entry_model_is_default_counter(motion->b.model)||
         gh_actor_motion_registered_arena_counter(&motion->b))&&
        motion->b.model==&enemy->entry.initialize.model.model&&
        motion->b.resource==enemy->entry.resource.bytes&&
        motion->b.resource_bytes==enemy->entry.resource.file_extent;
    const unsigned dependency=word(p+0x564),stamp=half(p+0x640);
    const int r100=work->room==0x100&&
        ((dependency==0x203&&stamp==19)||(dependency==0x200&&(stamp==8||stamp==20)));
    /* 20D140/274238 publishes variant one for the observed opening EM02.
     * 43A644 selects the same 7C4 pair; 23B298 adds its original -0.3 impulse. */
    const int opening_counter=r100&&dependency==0x203&&stamp==19&&
        actor->original_vtable214==0x4479c8&&word(p+0x214)==0x4479c8&&
        (word(p+0x2fc)>>16)==0x202&&!p[0x1650]&&!word(p+0x16c4);
    const int r102=work->room==0x102&&dependency==0x200&&
        ((stamp==0x0b&&p[0x1650]==5)||(stamp==0x10&&!p[0x1650]));
    const int west_counter=r100_at2_enemy(work,p)||r100_at3_enemy(work,p)||
        ((dependency==0x202||dependency==0x203)&&r100_at2_formation(work,p));
    const int card_counter=!devil&&half(p+0x2f4)==0x6900&&p[0x2f6]<=3&&p[0x2f7]<=1&&
        gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,actor);
    /* 43A640[227 - 202] and 43A840[227 - 205] select 23B074 and
     * 23B454. 23B298 skips the impulse for variant zero. Both
     * variants keep the same exchanged MD0 clips and release rules. */
    const int exchanged_counter=!devil&&dependency==0x227&&half(p+0x2f4)==0x6900&&
        p[0x2f7]<=1&&p[0x2f6]<=3&&p[0x17c3]<=1&&
        registered_motion(&s->runtime)&&registered_own_motion_resource(s)&&
        (gh_enemy_entry_model_is_r105_em27(motion->b.model)||registered_balcony_unarmed(s,p)||
         registered_north_exchange(s,p)||
         (r102_armed_em27(enemy,p)&&registered_exchanged_pickup_owner(s,p)))&&
        !word(p+0x6ec)&&positive_hp(p)&&
        (!p[0x2f6]||(bound_recovery_row(s,p[0x2f6]==3?0x3a4:0x39c)&&
         completed_registered_motion_call(s,0,p[0x2f6]==3?10:3,p[0x17c3]?2:0)));
    const int arena_em27=r101_arena_em27(work,p)||card_counter;
    const int r101=card_counter||(work->room==0x101&&p[0x1650]==6&&
        ((dependency==0x200&&(stamp==0x16||stamp==0x18))||
         (dependency==0x202&&stamp==0x27)||(dependency==0x203&&stamp==0x20)||arena_em27));
    /* Original23AFD8 selects the same MD2 B74/B7C rows for both variants.
     * Variant0 keeps zero impulse; variant1 applies the authored -0.3.
     * Neither resource selection nor this Move reads retained Take power. */
    const int em0a=r102_gate_em0a(work,p)||(half(p+0x2f4)==0x6900&&p[0x2f6]<=3&&p[0x2f7]<=1&&
        gh_actor_motion_registered_em0a_resource(&motion->b));
    const int em03=r102_em03_stamp8(work,p);
    const int r104=!devil&&(gh_enemy203_is_r104_entry(&enemy->entry.request,work->room));
    const int arena_em0a=!devil&&(r103_arena_em0a(&enemy->entry));
    const int boss=!devil&&(r103_arena_boss(&enemy->entry));
    const int arena=!devil&&(r103_arena_em00(&enemy->entry)||r103_arena_em03(&enemy->entry)||arena_em0a||boss);
    const int east_em00=work->room==0x102&&dependency==0x200&&stamp==3&&p[0x1650]==1;
    const int at0b_em02=r102_area11_em02(work,p);
    const int r200_em02=dependency==0x202&&stamp==1&&!p[0x1650]&&
        gh_enemy201_is_r200_entry(&enemy->entry.request,work->room)&&
        (word(p+0x17b4)==12||word(p+0x17b4)==24);
    if(devil&&(!registered_devil_resource(s)||
       ((!s->substate67_stage||s->substate67_stage>=OPEN)&&
        (half(p+0x2f4)!=0x6900||p[0x2f6]>3||p[0x2f7]>1))||
       ((p[0x2f6]||(s->substate67_stage&&s->substate67_stage!=OPEN))&&!registered_devil_counter_motion(s))))return stop(s,0x23afd8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!devil&&((!r100&&!r101&&!r102&&!em0a&&!arena&&!em03&&!east_em00&&!at0b_em02&&!west_counter&&!r104&&!r200_em02&&!registered_counter&&!exchanged_counter)||
       p[0x2f7]>(unsigned)(r101||em0a||em03||arena_em0a||east_em00||at0b_em02||boss||west_counter||r104||opening_counter||registered_counter||exchanged_counter)))
        return stop(s,0x23afd8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        if(p[0x2f6]>3)return stop(s,0x23afd8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!p[0x2f6])p[0x1864]=0;
        s->substate67_stage=p[0x2f6]==1?TURN:p[0x2f6]==3?TICK_EXIT:OPEN;
        if(r104&&!p[0x2f6])s->substate67_stage=OPEN_VOICE;
    }
    if(s->substate67_stage==OPEN_VOICE){
        /* Authentic dep0250 table arm 23B14C plays local voice before binding. */
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=actor,
           .bank=1,.program=(int16_t)(word(p+0x424)+0x23)};
        uint32_t handle;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&cue,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->substate67_stage=OPEN;
    }
    if(s->substate67_stage==OPEN){
        /* 020A uses the original 43A660/43A854 opening and exit rows. */
        size_t offset=boss?(p[0x2f6]?0x1b88:0x1b80):
            (em0a||arena_em0a)?(p[0x2f6]?0xb7c:0xb74):
            (p[0x2f6]?0x3a4:((dependency==0x200||arena_em27||exchanged_counter)?0x39c:0x7c4));
        if(registered_counter)offset=p[0x2f6]?0x3a4:(dependency<=0x201?0x39c:0x7c4);
        if(devil)offset=p[0x2f6]?0x1d58:0x1d50;
        if(r104)offset=p[0x2f6]?0x1a20:0x1a18;
        const gh_object_view *resource=&entry->resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<offset+8||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x23afd8,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const uint8_t *row=resource->bytes+offset;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                /* Both matched23AFD8 invocation sites pass rawt1=0. */
                call,motion,&motion->b,word(row),word(row+4),0,p[0x2f6]?10:3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(p[0x2f6]){
            put(p+0x600,bits(10.0f));
            p[0x2f6]=3;
            s->substate67_stage=TICK_EXIT;
        }else s->substate67_stage=OPEN_RANDOM;
    }
    if(s->substate67_stage==OPEN_RANDOM){
        uint32_t first,second;
        gh_game_mt random=entry->b.init->random;
        if(gh_game_mt_next_0030f348(&random,&first)||gh_game_mt_next_0030f348(&random,&second))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        entry->b.init->random=random;
        put(p+0x5f0,(second&3u)?20u:r104?60u:first%30u+30u);
        put(p+0x604,p[0x2f7]?0xbe99999au:0);
        s->substate67_stage=FINISH;
    }
    if(s->substate67_stage==FINISH){
        if(word(p+0x6f0))return stop(s,0x1d04d0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x708))return stop(s,0x1d05c0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x5f0,5);
        put(p+0x600,bits(15.0f));
        p[0x2f6]=1;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        put(p+0x16d0,word(p+0x16d0)|0x2000u);
        const uint32_t turns=word(p+0x5f0);
        if(turns){
            float from[3],to[3],turn;
            const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
            const float frame_rate=number(word((const uint8_t *)work+0x55c));
            fenv_t env;
            if(!position(actor,from)||!position(s->player,to)||!isfinite(rate)||!isfinite(frame_rate)||
                !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(rate,number(0x3ec90fdb)),frame_rate);
            gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                from,to,yaw,cap,&turn,&pc);
            float next=status?0:add(yaw,turn);
            if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(next));
            put(p+0x5f0,turns-1);
        }
        s->substate67_stage=TICK;
    }
    if(s->substate67_stage==TICK_EXIT){
        const float timer=number(word(p+0x600)),rate=number(word(p+0x5a8));
        if(!isfinite(timer)||!isfinite(rate))return stop(s,0x23afd8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(timer>0){
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x23afd8,GH_ACTOR_MOTION_CALLEE);
            const float remaining=sub(timer,rate);
            if(fesetenv(&env)||!isfinite(remaining))
                return stop(s,0x23afd8,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x600,bits(remaining));
            put(p+0x16d0,word(p+0x16d0)|0x2000u);
        }
        s->substate67_stage=TICK;
    }
    if(s->substate67_stage==TICK){
        if(!bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=p[0x2f6]==1?IMPULSE:ended?DECIDE:ROTATE;
    }
    if(s->substate67_stage==IMPULSE){
        const float offset=number(word(p+0x338)),speed=number(word(p+0x604));
        const float rate=number(word(p+0x5a8));
        fenv_t env;
        if(!isfinite(offset)||!isfinite(speed)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x23b350,GH_ACTOR_MOTION_UNSUPPORTED);
        const float next=add(offset,mul(speed,rate));
        const float decay=mul(speed,sub(1.0f,mul(rate,0.3f)));
        if(fesetenv(&env)||!isfinite(next)||!isfinite(decay))
            return stop(s,0x23b350,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x338,bits(next));
        put(p+0x604,bits(decay));
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=p[0x2f6]==1?TIMER:5;
    }
    if(s->substate67_stage==TIMER){
        const float gate=number(word(p+0x173c)),timer=number(word(p+0x600));
        const float rate=number(word(p+0x5a8));
        if(!isfinite(gate)||!isfinite(timer)||!isfinite(rate))
            return stop(s,0x23b39c,GH_ACTOR_MOTION_UNSUPPORTED);
        unsigned next=OVERRIDE;
        if(gate<=0){
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x23b39c,GH_ACTOR_MOTION_CALLEE);
            const float remaining=sub(timer,rate);
            if(fesetenv(&env)||!isfinite(remaining))return stop(s,0x23b39c,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x600,bits(remaining));
            if(remaining<=0)next=DECIDE;
        }
        s->substate67_stage=next;
    }
    if(s->substate67_stage==DECIDE){
        if(p[0x2f6]==3){
            put(p+0x16dc,0);
            gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):choose_after_substate_002705d8(s,p);
            if(status)return status;
            s->substate67_stage=5;
        }else{
            int chosen;
            gh_actor_motion_status status=devil?devil_near_choice_00262aa8(s,p,0,&chosen):attack_choice_00262aa8(s,p,&chosen);
            if(status)return status;
            if(!chosen)p[0x2f6]=2;
            s->substate67_stage=chosen?5:OVERRIDE;
        }
    }
    if(s->substate67_stage==OVERRIDE){
        const float timer=number(word(p+0x1734));
        if(!isfinite(timer))return stop(s,0x274150,GH_ACTOR_MOTION_UNSUPPORTED);
        /* Original274150 only queries AT in0200/0204 with no positive
         * override timer. Keep that unresolved scene query explicit. */
        if(em0a&&(work->room==0x200||work->room==0x204)&&!(timer>0))
            return stop(s,0x274150,GH_ACTOR_MOTION_UNSUPPORTED);
        if(timer>0)enemy_decision(p,0,0x89,0);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status choose_devil_002705d8(gh_enemy202_move *,uint8_t *);

static gh_actor_motion_status triangle_rear_clear_00273c38(gh_enemy202_move *s,
    const uint8_t *p,int *clear);

/* Normal dependencies 0200..0204 use the default arm of matched 23D7D0.
 * Keep its original pack/typed owner, rather than selecting EM14/15 rows. */
static int registered_default_deflect_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=&s->enemy->entry;
    const gh_actor_model *model=s->enemy->motion.motion.b.model;
    return entry->b.work&&entry->resource.kind==0x202&&
        entry->request.object_kind==0x202&&entry->request.dependency_kind>=0x200&&
        entry->request.dependency_kind<=0x204&&
        half(p+0x2fe)==0x202&&
        gh_enemy_entry_model_is_registered(model)&&model->enemy_entry==entry&&
        s->enemy->motion.motion.b.resource==entry->resource.bytes;
}

/* Both EM04 default arms use 23D860, then 43B330 selects 23DC58.
 * The exchanged actor enters from the live 23AFD8 guard interval. */
static int registered_r103_default_deflect_owner(const gh_enemy202_move *s,const uint8_t *p,int opening)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    const int exchanged=word(p+0x564)==0x227;
    if(exchanged){
        if(!registered_balcony_unarmed(s,p))return 0;
        if(opening&&(!bound_recovery_row(s,0x39c)||!completed_registered_motion_call(s,0,3,2u*p[0x17c3])||
           half(p+0x3ac)!=0xc0||!completed_interval_sample(motion,p,1)))return 0;
    }
    const unsigned rank=heat_category(s);
    return s->enemy&&entry==&s->enemy->entry&&motion==&s->enemy->motion.motion&&
        entry->object.view.bytes==p&&positive_hp(p)&&
        motion->b.model==&entry->initialize.model.model&&motion->b.model->motion_owner==motion&&
        half(p+0x2fe)==0x204&&(exchanged||word(p+0x564)==0x203)&&same_wait_resource(s,entry)&&
        gh_actor_motion_arena_default_deflect(&motion->b)&&!word(p+0x6ec)&&
        !word(p+0x6f0)&&!word(p+0x708)&&!s->enemy->timers.held&&
        !s->enemy->timers.room_weapon_handle&&!s->enemy->timers.room_weapon_stage&&
        p[0x17c3]<=1&&rank>=1&&rank<=(exchanged?3u:1u);
}

static int registered_default_deflect(const gh_enemy202_move *s,const uint8_t *p)
{
    return registered_default_deflect_owner(s,p)&&half(p+0x2f4)==0x6f00&&
        p[0x2f6]<=1&&!p[0x2f7];
}

/* 232500's 439AF4 dependency slot selects 232648, not EM0A's Give42.
 * Reuse the registered normal owner and actual EM02 motion resource. Only
 * the measured heat1/unarmed variant0 profile is certified here. */
static int registered_em03_45_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *entry=runtime->entry;
    const gh_object_view *resource=&entry->resource;
    return s->enemy&&registered_default_deflect_owner(s,p)&&
        s->enemy->entry.request.dependency_kind==0x203&&word(p+0x564)==0x203&&
        !entry->request.dependency_flags&&resource->bytes&&resource->file_extent_known&&
        resource->file_extent<=resource->size&&resource->file_extent>=0x700&&
        runtime->motion->b.work==entry->b.work&&
        runtime->motion->b.resource_bytes==resource->file_extent&&
        heat_category(s)==1&&
        half(p+0x2f4)==0x4500&&p[0x2f6]<=1&&!p[0x2f7]&&!p[0x17c3]&&
        !word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(s->runtime.timers);
}

static gh_actor_motion_status forced_recovery_00268068(gh_enemy202_move *,uint8_t *,gh_game_mt *,int *);
/* A native attachment represents the original non-null +6EC. Validate
 * the sampled SEQ10 before consuming 23DC04, and again on a paused tail. */
static int attached_deflect_sample(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_actor *enemy=s->enemy;
    const gh_actor_motion *m=s->runtime.motion;
    if(!enemy||s->runtime.entry!=&enemy->entry||m!=&enemy->motion.motion||
       s->runtime.timers!=&enemy->timers||enemy->entry.object.view.bytes!=p||!positive_hp(p)||
       enemy->timers.loose||enemy->timers.room_weapon_factory||enemy->timers.room_weapon_handle||
       enemy->timers.room_weapon_stage||enemy->timers.room_weapon_drop_stage)return 0;
    const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
    if(!gh_registered_equipped_deflect(&enemy->entry,m,held)||m->b.model->motion_owner!=m)return 0;
    uint16_t count,flags;
    const uint8_t *track=gh_twin_sample_intervals(m,p,1,&count,&flags);
    return track&&count==1&&flags==0x10&&!p[0x436]&&half(track+4)==flags&&
        m->sequence_time>=half(track)&&m->sequence_time<=half(track+2)&&
        m->sequence_time<m->motion.frames&&m->step_dt>0&&isfinite(m->step_dt)&&
        number(word(p+0x430))==m->sequence_time+m->step_dt;
}
static int default_deflect_window(const gh_actor_motion *m,const uint8_t *p)
{
    uint16_t count,flags;
    const uint8_t *track=gh_twin_sample_intervals(m,p,1,&count,&flags);
    return track&&count==1&&flags==0x10&&half(track+4)==flags&&
        m->sequence_time>=half(track)&&m->sequence_time<=half(track+2)&&
        m->sequence_time<m->motion.frames;
}

/* The exchanged EM27 still binds MD0 at 23D860. Its selector 2 can
 * roll for a rear step at 2682A0. 444E20[227 - 209] then returns zero
 * and 43B330[227 - 200] selects the ordinary 23DC58 follow-up. */
static int exchanged_deflect_sample(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    if(p[0x17b9]!=2||!positive_hp(p)||!registered_motion(&s->runtime)||
       !gh_enemy_entry_model_is_placed_em27(m->b.model)||!registered_own_motion_resource(s)||
       !gh_actor_motion_bound_deflect(m,0x3bc))return 0;
    return default_deflect_window(m,p);
}

/* 43B330[0] reaches 23DC58 for a frontal rank-three deflection.
 * 268068 does not roll the selector-two rear step for unarmed EM00. */
static int east_md0_deflection(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    return s->runtime.entry->b.work->room==0x102&&word(p+0x564)==0x200&&
        half(p+0x640)==3&&p[0x1650]==1&&p[0x17b9]==1&&positive_hp(p)&&
        word(p+0x17b4)==12&&word(p+0x17ac)==half(p+0x54a)&&word(p+0x17ac)<=half(p+0x548)&&
        registered_unarmed_em00_choice_owner(s,p)&&gh_actor_motion_registered_md0_wave_counter(&m->b)&&
        gh_actor_motion_bound_deflect(m,0x3bc)&&default_deflect_window(m,p);
}

/* Rank1/2 normal200..204 uses original268068's default zero arm for
 * selectors0/1 and frontal facing. Distance does not turn these into45. */
static int default_deflect_fallback_fields(const gh_enemy202_move *s,const uint8_t *p,int attached)
{
    const float distance=number(word(p+0x618)),face=number(word(p+0x760));
    const unsigned level=heat_category(s);
    const int room_attached=r102_armed_em27(s->enemy,p)&&registered_exchanged_pickup_owner(s,p);
    const int exchanged=word(p+0x564)==0x227&&(s->runtime.entry->b.work->room==0x105||room_attached);
    const int balcony=word(p+0x564)==0x227&&registered_balcony_unarmed(s,p)&&
        gh_actor_motion_bound_deflect(s->runtime.motion,0x3bc)&&default_deflect_window(s->runtime.motion,p);
    const int selector=exchanged?exchanged_deflect_sample(s,p):
        (word(p+0x564)==0x227&&s->runtime.entry->b.work->room==0x103)?balcony&&p[0x17b9]==2:p[0x17b9]<=1;
    return (level==1||level==2||(level==3&&(balcony||east_md0_deflection(s,p))))&&
        p[0x2f6]==1&&!p[0x2f7]&&selector&&
        !word(p+0x6ec)&&(!s->enemy->timers.held||attached)&&
        (room_attached||(!s->enemy->timers.room_weapon_handle&&!s->enemy->timers.room_weapon_stage))&&
        isfinite(distance)&&distance>=0&&
        isfinite(face)&&face>=0&&face<=number(0x3fa78d36)&&
        (word(p+0x16d0)&0x200000u)&&(word(p+0x16d4)&0x08000000u)&&
        !(word(p+0x16d4)&0x10380u);
}
static gh_actor_motion_status default_deflect_frontier(gh_enemy202_move *s,uint32_t pc)
{
    const gh_enemy_entry *entry=&s->enemy->entry;
    const gh_native_frontier_summary record={.guard="default_deflect.decision",.function=__func__,
        .file="game_enemy_move.c",.line=__LINE__,.stage=s->substate67_stage,.rank=heat_category(s),
        .status=GH_ACTOR_MOTION_UNSUPPORTED,.frontier=pc,.receiver=&entry->object.view,.player=s->player,
        .receiver_handle=entry->handle,.receiver_handle_known=entry->handle!=0,
        .work_known=entry->b.work!=NULL,.room=entry->b.work?entry->b.work->room:0,
        .work_clock=entry->b.work?word((const uint8_t *)entry->b.work+0x210):0,
        .heat_known=entry->b.init!=NULL,.heat_active=entry->b.init?entry->b.init->heat[0x10]:0,
        .decision_known=1,.held_weapon=s->enemy->timers.held!=NULL,
        .room_weapon_handle=s->enemy->timers.room_weapon_handle,.room_weapon_stage=s->enemy->timers.room_weapon_stage,
        .random=entry->b.init?&entry->b.init->random:NULL};
    gh_native_frontier_emit(&record);
    return stop(s,pc,GH_ACTOR_MOTION_UNSUPPORTED);
}
/* 43B140[20A-205] -> 23D8A0. The same registered MD2 and the same
 * 2A8578 invocation must survive a pause and the subsequent AI choice. */
static int registered_em0a_deflect_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    const int arena=half(p+0x2fe)==0x204;
    const unsigned rank=heat_category(s);
    return s->enemy&&entry==&s->enemy->entry&&motion==&s->enemy->motion.motion&&
        entry->object.view.bytes==p&&word(p+0x564)==0x20a&&(arena||half(p+0x2fe)==0x202)&&
        motion->b.model==&entry->initialize.model.model&&motion->b.model->motion_owner==motion&&
        !motion->b.borrowed_resource_owner&&!motion->b.borrowed_resource_entry&&
        !motion->b.borrowed_resource_pools&&!motion->b.borrowed_resource_handle&&
        !motion->b.borrowed_resource_snapshot_known&&entry->resource.file_extent>=0xb6c&&
        (arena?(same_wait_resource(s,entry)&&!word(p+0x6ec)&&!word(p+0x6f0)&&
           gh_actor_motion_arena_md2_deflect(&motion->b)):gh_actor_motion_registered_em0a_resource(&motion->b))&&
        positive_hp(p)&&!word(p+0x708)&&!s->enemy->timers.held&&!s->enemy->timers.room_weapon_handle&&
        !s->enemy->timers.room_weapon_stage&&(rank==1||(arena&&(rank==2||rank==3)));
}

/* Original 23D7D0 after a frontal recovery guard. */
/* 23DC58 routes ranks 2/3 and 5 through different random tests.
 * Both can fall through to 23E5E4, which takes a fresh grab draw. */
static gh_actor_motion_status deflect_attack_0023dc58(gh_enemy202_move *s,
    unsigned rank,int attached,gh_game_mt *random,unsigned *selector,unsigned *variant)
{
    uint32_t draw;
    int height_known=0,level=0;
    /* 43B358 sends 20A directly to 23E5E4 on every rank. The
     * 23DC58 rank tests also serve default 200..204 and twins 214/215. */
    int ranked=rank>1&&s->runtime.entry->request.dependency_kind!=0x20a;
    if(ranked){
        if(gh_game_mt_next_0030f348(random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(draw%6u==0){
            *selector=10;
            *variant=1;
            return GH_ACTOR_MOTION_OK;
        }
        if(rank<5){
            if(gh_game_mt_next_0030f348(random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(draw&3u)ranked=0; /* 23DCD8 falls through to 23E5E8. */
        }
    }
    /* 23E5E8 takes 47 before the grab roll. In the ranked arm 23DCF4
     * rejects the grab after that roll and keeps 16 instead. */
    if(!ranked&&attached){*selector=0x47;return GH_ACTOR_MOTION_OK;}
    for(;;){
        if(gh_game_mt_next_0030f348(random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!(draw&7u)&&!attached){
            if(!height_known){
                float a[3],b[3];
                fenv_t env;
                if(!position(&s->runtime.entry->object.view,a)||!position(s->player,b)||
                   !set_round(&env,FE_TOWARDZERO))return stop(s,0x270d00,GH_ACTOR_MOTION_UNSUPPORTED);
                const float height=ordered_abs(sub(b[1],a[1]));
                if(fesetenv(&env)||!isfinite(height))return stop(s,0x270d00,GH_ACTOR_MOTION_CALLEE);
                height_known=1;
                level=height<=number(0x3dcccccdu);
            }
            if(level){*selector=0x4b;return GH_ACTOR_MOTION_OK;}
        }
        if(!ranked||rank!=5)break;
        if(gh_game_mt_next_0030f348(random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(draw%6u)break;
        ranked=0;
    }
    *selector=ranked?0x16:0x15;
    return GH_ACTOR_MOTION_OK;
}

static int registered_boss_deflect(const gh_enemy202_move *s,const uint8_t *p)
{
    return registered_arena_boss_owner(s,p)&&positive_hp(p)&&p[0x17c3]<=1&&
        !word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(&s->enemy->timers)&&
        !invalid_registered_motion_witness(s)&&bound_recovery_row(s,0x1b90)&&
        completed_registered_motion_call(s,0,1,p[0x17c3]?2:0);
}

static gh_actor_motion_status advance_boss_deflect_0023d7d0(gh_enemy202_move *s,uint8_t *p)
{
    enum { OPEN=101, IMPACT, SOUND, GIVE, TURN, SAMPLE, DECIDE, ROTATE, TRANSLATE };
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_entry *entry=s->runtime.entry;
    gh_actor_motion *motion=s->runtime.motion;
    gh_enemy_hitareas *areas=s->runtime.hitareas;
    gh_title_player_view *actor=&entry->object.view;
    const gh_boot_work *work=entry->b.work;
    uint32_t pc=0;
    const unsigned tail=s->substate67_stage;
    const int opening=word(p+0x2f4)==0x6f00&&(!tail||tail==OPEN);
    const int arena_default=registered_r103_default_deflect_owner(s,p,opening);
    const int balcony=arena_default&&word(p+0x564)==0x227;
    const int normal_default=enemy&&registered_default_deflect(s,p);
    const uint32_t retained_state=word(p+0x2f4);
    const int md2_owner=registered_em0a_deflect_owner(s,p);
    /* 23D9C4 selects own220 1D60/1D64. The actor is a runtime view,
     * with no ordinary gh_enemy_actor wrapper. Share impact and Give. */
    const int transform=!enemy&&registered_devil_resource(s)&&positive_hp(p)&&
        !word(p+0x6ec)&&!word(p+0x6f0)&&!word(p+0x708)&&heat_category(s)&&
        entry->resource.file_extent>=0x1d68;
    const size_t row=transform?0x1d60:md2_owner?0xb64:(normal_default||arena_default)?0x3bc:0x1b90;
    const int issued=arena_default||md2_owner||transform;
    const int issued_bound=issued&&gh_actor_motion_bound_deflect(motion,row);
    const int body_tail=(tail>=5&&tail<=32)||tail==37||tail==38;
    const int arena_md2=md2_owner&&half(p+0x2fe)==0x204;
    const int arena_stage_ok=(!arena_default&&!arena_md2)||!tail||(!p[0x2f6]?(tail>=OPEN&&tail<=GIVE):
        (tail>=TURN&&tail<=TRANSLATE)||body_tail);
    const int issued_deflect=issued&&arena_stage_ok&&half(p+0x2f4)==0x6f00&&p[0x2f6]<=1&&!p[0x2f7]&&
        ((!p[0x2f6]&&(!tail||tail==OPEN))||issued_bound);
    const int retained_boss=s->substate67_phase==0x6f&&registered_boss_deflect(s,p);
    const int retained_issued=s->substate67_phase==0x6f&&(issued_bound||retained_boss);
    const int retained_default=(enemy&&registered_default_deflect_owner(s,p)&&s->substate67_phase==0x6f)||retained_issued;
    if(retained_default&&body_tail&&(retained_state==0x4700u||(enemy&&enemy->timers.held))){
        if(!attached_deflect_sample(s,p)||(retained_state!=0x4700u&&
           !(heat_category(s)==2&&(retained_state==0x01000a00u||retained_state==0x1600u))))
            return stop(s,0x23d7d0,GH_ACTOR_MOTION_UNSUPPORTED);
        return advance_state0_tail(s,p);
    }
    const int resumed_default=retained_default&&body_tail&&
        ((!arena_default&&retained_state==0x4500u)||retained_state==0x1500u||retained_state==0x4b00u||
         (enemy&&!issued&&heat_category(s)==2&&(retained_state==0x01000a00u||retained_state==0x1600u))||
         (retained_issued&&(!arena_default||balcony)&&(retained_state==0x01000800u||retained_state==0x01000a00u||
            (transform&&(retained_state==0x01001200u||retained_state==0x1600u))||(balcony&&retained_state==0x1600u))));
    const int resumed_default_root=retained_default&&(tail==ROTATE||tail==TRANSLATE)&&retained_state==0x1500u;
    if(resumed_default||(retained_boss&&body_tail&&retained_state==0x1600u))
        return advance_state0_tail(s,p);
    if((!(enemy&&r103_arena_boss(entry))&&!normal_default&&!issued_deflect&&!resumed_default_root)||
       p[0x2f7]||!s->runtime.bindings->canonical_rate)
        return stop(s,0x23d7d0,GH_ACTOR_MOTION_UNSUPPORTED);
    if((arena_default||arena_md2||transform)&&!s->wait_resource.owner)s->wait_resource=entry->resource.source;
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        if(p[0x2f6]>1)s->substate67_stage=5;
        else if(p[0x2f6])s->substate67_stage=TURN;
        else{
            p[0x1864]=0;
            s->substate67_stage=OPEN;
        }
    }
    if(s->substate67_stage==OPEN){
        const gh_object_view *resource=&entry->resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x23da08,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                0,1,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        if(issued&&(!recovery_call_has_row(s,row)||!call->release_previous||call->start_frame_bits||
           call->blend_frames!=1||call->flags!=(p[0x17c3]?2:0)||call->next.model!=motion->b.model||
           call->next.work!=work||call->next.resource_bytes!=resource->file_extent||
           (arena_md2&&!gh_actor_motion_arena_md2_deflect(&call->next))||
           (arena_default&&!gh_actor_motion_arena_default_deflect(&call->next))))
            return stop(s,0x23da08,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(issued&&!gh_actor_motion_bound_deflect(motion,row))return stop(s,0x23da08,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=IMPACT;
    }
    if(s->substate67_stage==IMPACT){
        if(word(p+0x6f0))return stop(s,0x1d04d0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(p+0x708))return stop(s,0x1d05c0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(p[0x2b4]>=5){
            if(!s->impact_create.active){
                const gh_actor_part *part;
                uint32_t xyz[3];
                if(gh_actor_model_part_at(motion->b.model,4,&part)||!part->alias_f0)
                    return stop(s,0x14bfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                memcpy(xyz,part->alias_f0,12);
                if(gh_effect_create_enemy_deflect_begin_00306838(&s->impact_create,xyz))
                    return stop(s,0x306838,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            gh_effect_status effect=gh_game_effect_create_00306528(&s->impact_create,&s->impact_bindings);
            if(effect||!s->impact_create.complete)
                return stop(s,s->impact_create.frontier?s->impact_create.frontier:0x306838,
                    GH_ACTOR_MOTION_UNSUPPORTED);
            s->impact_create=(gh_effect_create_call){0};
        }
        s->substate67_stage=SOUND;
    }
    if(s->substate67_stage==SOUND){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=actor,.bank=0,.program=0xf6};
        uint32_t handle;
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&cue,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        gh_hitarea_object *give=&areas->units[3];
        const gh_game_math_globals *math=areas->b.math;
        if(!areas->created[3]||give->fallback||!math||!math->initialized)
            return stop(s,0x262980,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(give->bytes+0x46,0x49);
        if(gh_hitarea_object_set_node_scalar_001fd7b0(give,(int16_t)half(p+0x684),0x40000000u,&pc))
            return stop(s,pc?pc:0x1fd7b0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(give->bytes+0x4c,0);
        if(gh_hitarea_object_set_active_001fd668(give,1,&pc))
            return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(give->bytes+0x10,math->zero_vector,12);
        put(give->bytes+0x40,UINT32_MAX);
        put_half(give->bytes+0x44,0);
        const gh_title_player_view *source=NULL;
        float next[3];
        const gh_hitarea_object *body=&areas->units[0];
        gh_title_player_view *body_owner=NULL;
        /* Enemy +698 is the native body descriptor, whose +34 relation lives
         * in the generation-checked hit ledger. Never reinterpret raw EE pointers. */
        if(((normal_default||issued)&&(word(p+0x698)||!areas->created[0]||body->fallback||
              gh_hitarea_object_actor(body,&body_owner)||body_owner!=actor))||
           gh_hitarea_object_last_hit_actor(body,&source)||
           ((normal_default||issued)&&!source&&word(body->bytes+0x34)))
            return stop(s,0x23db24,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x5f0,0);
        if(source){
            if(!position(source,next))return stop(s,0x23db24,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(p+0x5d0,next,12);
            put(p+0x5f0,10);
        }
        p[0x2f6]=1;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const uint32_t remaining=word(p+0x5f0);
        if(remaining){
            float from[3],to[3],angle,next;
            const float yaw=number(word(p+0x104));
            const float limit=mul(number(word(p+0x5a8)),0.3926991f);
            memcpy(to,p+0x5d0,12);
            if(!position(actor,from)||gh_player_target_angle_002da038(
                s->elf,s->elf_bytes,from,to,yaw,limit,&angle,&pc))
                return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(add(yaw,angle),&next))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(next));
            put(p+0x5f0,remaining-1);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *s->runtime.bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended||(half(p+0x3ac)&0x10u)?DECIDE:ROTATE;
    }
    if(s->substate67_stage==DECIDE){
        /* Matched23D7D0 always commits the original timer/26EE40 prefix,
         * then irand&3. For normal200..204, frontal selector0/1 makes
         * forced268068 return0 without an internal draw or45 selection. */
        const int held=normal_default&&((enemy->timers.held&&attached_deflect_sample(s,p))||
            (r102_armed_em27(enemy,p)&&registered_exchanged_pickup_owner(s,p)));
        if((normal_default||arena_default)&&!default_deflect_fallback_fields(s,p,held))
            return default_deflect_frontier(s,0x26ee40);
        const unsigned rank=heat_category(s);
        const int boss=enemy&&r103_arena_boss(entry);
        if(!rank||word(p+0x6ec)||(rank>1&&!transform&&!(normal_default&&(rank==2||rank==3))&&(word(p+0x2f4)!=0x00016f00u||
           !(half(p+0x3ac)&0x10u)||!((arena_md2||balcony)?issued_bound:boss&&registered_boss_deflect(s,p)))))
            return stop(s,0x23e5e8,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(p+0x17ca,30);
        put(p+0x16dc,0);
        gh_game_mt random=entry->b.init->random;
        uint32_t dodge;
        if(gh_game_mt_next_0030f348(&random,&dodge))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        unsigned selector=0x15,variant=0;
        /* 23DC1C shares the forced recovery and its ordered draws with
         * 24CEC8/24E438. The dependency table excludes 214/215 from 45. */
        if(!(dodge&3u)){
            int chosen=0;
            const gh_actor_motion_status status=forced_recovery_00268068(s,p,&random,&chosen);
            if(status)return status;
            if(chosen){
                entry->b.init->random=random;
                s->substate67_phase=0x6f;
                s->substate67_stage=5;
                return advance_state0_tail(s,p);
            }
        }
        if(transform){
            /* 43B330[220-200] -> 23E524. Retreat exits before the rank
             * test. The two melee branches use different unsigned draws.
             * All three decisions skip the root update at 23E648. */
            uint32_t roll;
            if(gh_game_mt_next_0030f348(&random,&roll))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(roll%6u==0){
                selector=0x12;
                variant=1;
            }else if(rank>=2){
                if(gh_game_mt_next_0030f348(&random,&roll))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(rank==5?roll%6u!=0:!(roll&3u))selector=0x16;
            }
            entry->b.init->random=random;
            enemy_decision(p,0,selector,variant);
            s->substate67_phase=0x6f;
            s->substate67_stage=5;
            return advance_state0_tail(s,p);
        }
        const gh_actor_motion_status status=deflect_attack_0023dc58(s,rank,held,&random,&selector,&variant);
        if(status)return status;
        entry->b.init->random=random;
        if(normal_default||arena_default||md2_owner||boss)s->substate67_phase=0x6f;
        enemy_decision(p,0,selector,variant);
        s->substate67_stage=selector==0x15?ROTATE:5;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* enemy_move authenticates the published typed entry and continuation.
 * Resource bounds and motion/IK ownership remain checked by SELECT_MOTION and
 * the existing 2A8578 provider. The original EM00 default does not read room or
 * stamp; certify only its observed unarmed phase-0/1 prefix here. */
/* Actual R101 authored EM00 stamp9 exchanges to EM27 before this call.
 * 43ACE4 selects the original default 6B rows; 23C340 has t1=0. */
static int registered_scenery_6b_recovery(const gh_enemy202_move *s,const uint8_t *p,
    const gh_enemy_weapon_init *held,const gh_om_object *room_weapon)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const unsigned stage=s->substate67_stage;
    /* A paused cue/body tail belongs to the same certified invocation even
     * after 2705D8 changes the original state bytes. */
    const int resumed=s->substate67_phase==0x6b&&
        ((stage>=106&&stage<=109)||(stage>=5&&stage<=32));
    const int phase=half(p+0x2f4)==0x6b00&&p[0x2f6]<=1;
    return s->pending_ai_pc==0x23b968&&s->enemy&&registered_motion(&s->runtime)&&
        entry->object.view.size>=0x1869&&
        ((r101_scenery_enemy(entry->b.work,p)&&
          entry->request.object_kind==0x202&&entry->request.dependency_kind==0x200&&
          entry->request.dependency_flags==1&&!entry->request.flags&&
          entry->request.entry_number==9&&entry->request.appearance==4)||
         (entry->b.work->room==0x101&&registered_em27_default_placement(s,p)))&&
        half(p+0x2fe)==0x202&&(phase||resumed)&&
        !p[0x2f7]&&!p[0x17c3]&&!word(p+0x6ec)&&!held&&!room_weapon;
}

/* 43AC50 and 43AC54 select 23B9EC for ordinary EM02 and EM03. The follow-up
 * turns against the installed MOT/SEQ pair without another draw. */
static int registered_em02_em03_6b_recovery(const gh_enemy202_move *s,const uint8_t *p)
{
    if(s->pending_ai_pc!=0x23b968||!s->enemy||s->runtime.entry->object.view.size<0x1869)return 0;
    const uint32_t dependency=word(p+0x564);
    if((dependency!=0x202&&dependency!=0x203)||
       s->runtime.entry->initialize.model.occurrence!=(dependency==0x203?1:4)||
       half(p+0x2fe)!=0x202||p[0x17c3]||p[0x2f7]||
       !registered_canonical_em02_grab_owner(s,p)||!registered_own_motion_resource(s))return 0;
    const gh_enemy_timers *timers=s->runtime.timers;
    if(!timers||timers->held||timers->room_weapon_handle||timers->room_weapon_factory||
       timers->room_weapon_stage||timers->room_weapon_drop_stage)return 0;
    const unsigned stage=s->substate67_stage;
    if(s->substate67_phase==0x6b&&((stage>=106&&stage<=109)||(stage>=5&&stage<=32)))return 1;
    if(half(p+0x2f4)!=0x6b00)return 0;
    if(!p[0x2f6])return 1;
    if(p[0x2f6]!=1||!completed_registered_motion_call(s,0,10,0))return 0;
    for(unsigned i=0;i<DEFAULT_6C_COUNT-1;i++)
        if(bound_recovery_row(s,default_6b_row(i)))return 1;
    return 0;
}

static int is_unarmed_default_recovery(const gh_enemy202_move *s, const uint8_t *p,
    const gh_enemy_weapon_init *held, const gh_om_object *room_weapon)
{
    const gh_enemy_entry *entry = s->runtime.entry;
    const int six_c = s->pending_ai_pc == 0x23c620;
    const int owned = !six_c || registered_motion(&s->runtime);
    return (six_c || s->pending_ai_pc == 0x23b968) && s->enemy && owned &&
        entry->object.view.size >= 0x1869 &&
        ((entry->request.dependency_kind == 0x200 && word(p + 0x564) == 0x200 &&
          half(p + 0x2fe) == 0x202) ||
         /* 43AEE0/43AEE4 dispatch by dependency. R200 publishes EM02
          * under object kind 0201 as well. registered_motion checks its
          * model, entry and resource before selecting the six recovery rows. */
         (six_c && word(p + 0x564) == entry->request.dependency_kind &&
          (entry->request.dependency_kind == 0x202 ||
           (entry->request.dependency_kind == 0x203 && entry->request.object_kind == 0x202 &&
            half(p + 0x2fe) == 0x202))) ||
         (six_c && registered_unarmed16_owner(s,p))) &&
        half(p + 0x2f4) == (six_c ? 0x6c00 : 0x6b00) &&
        p[0x2f6] <= 1 && !p[0x2f7] &&
        (!p[0x17c3] || (six_c && registered_unarmed16_owner(s,p))) && !word(p + 0x6ec) &&
        !held && !room_weapon;
}

/* 23BC30 and 23C9F8 use DIVU with nine and six rows respectively.
 * Recheck the issued pair on the next Move, without drawing again. */
static int registered_em0a_wait(const gh_enemy202_move *s,const uint8_t *p)
{
    const int six_c=s->pending_ai_pc==0x23c620;
    if((!six_c&&s->pending_ai_pc!=0x23b968)||!registered_em0a_locomotion_owner(s,p)||
       !registered_own_motion_resource(s)||s->enemy->timers.room_weapon_factory||
       s->enemy->timers.room_weapon_drop_stage||word(p+0x6ec)||p[0x17c3]>1)return 0;
    const unsigned stage=s->substate67_stage;
    if(s->substate67_phase==(six_c?0x6c:0x6b)&&((stage>=106&&stage<=109)||(stage>=5&&stage<=32)))return 1;
    if(half(p+0x2f4)!=(six_c?0x6c00:0x6b00)||p[0x2f7]||p[0x2f6]>1)return 0;
    if(!p[0x2f6])return 1;
    if(!completed_registered_motion_call(s,0,10,2u*p[0x17c3]))return 0;
    for(size_t row=0xb84;row<(six_c?0xbb4u:0xbccu);row+=8)
        if(bound_recovery_row(s,row))return 1;
    return 0;
}

/* Shared 23B968/23C620 recovery dispatch, native phase 0/1. */
static gh_actor_motion_status advance_substate6b_or_6c(gh_enemy202_move *s,uint8_t *p)
{
    enum { SELECT_MOTION=101, START_MOTION, TURN_TO_PLAYER, STEP_MOTION,
           SELECT_AFTER, ROOT_ROTATION, ROOT_TRANSLATION, CUE, CUE_SOUND };
    const gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_motion *motion=runtime->motion;
    gh_boot_work *work=runtime->entry->b.work;
    gh_title_player_view *actor=&runtime->entry->object.view;
    uint32_t pc=0;
    const uint32_t dependency=word(p+0x564);
    const unsigned stamp=half(p+0x640);
    const int opening_actor=(dependency==0x203&&stamp==19)||(dependency==0x200&&stamp==20);
    const int substate6c=s->pending_ai_pc==0x23c620;
    /* Original 43AF40 selects 23C998 for EM1A. Its unarmed 6C
     * bind uses the same rows as 6B with the original t1 zero. */
    /* dep0201 underflows 23C678 and uses the default 6C rows. */
    const int r200_wave=dependency==0x201&&(stamp==6||stamp==7);
    /* 23C168 dispatches by dependency, including an issued transformation
     * after the originating enemy has retired. After 2705D8 the current
     * selector may already belong to the next frame. */
    /* Both dependency tables (43AC50 and 43AEE0) map 220 and 221
     * to the same one-draw 1D68/1D70 pair at 23C168 and 23CFF0. */
    const int street=dependency==0x221&&gh_enemy_entry_r101_devil_matches(runtime->entry,p)&&
        registered_devil_resource(s);
    const int devil=!enemy&&(s->pending_ai_pc==0x23b968||substate6c)&&
        (dependency==0x220||street)&&half(p+0x2fe)==0x220&&stamp==0xff;
    if(!enemy&&!devil)return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    const int registered_devil=street||(devil&&registered_devil_resource(s));
    if(registered_devil){
        const int post_choice=(s->substate67_stage>=ROOT_ROTATION&&s->substate67_stage<=CUE_SOUND)||
            (s->substate67_stage>=5&&s->substate67_stage<SELECT_MOTION);
        if((!post_choice&&(half(p+0x2f4)!=(substate6c?0x6c00:0x6b00)||p[0x2f6]>1||p[0x2f7]))||
           ((post_choice||p[0x2f6])&&!gh_actor_motion_bound_transform_recovery(motion)))
            return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!s->wait_resource.owner)s->wait_resource=runtime->entry->resource.source;
    }else if(devil&&(substate6c||runtime->entry->transform_owner||work->room!=0x100||p[0x2f7]))
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r101_em0f=substate6c&&r101_arena_em0f(enemy)&&!p[0x2f7];
    /* Patched SLUS 23C680 underflows dep0200 into the same default table.
     * The stamp8 unarmed bind reaches 23D134 with t1 zero. */
    const int stamp8_6c=substate6c&&dependency==0x200&&stamp==8&&p[0x1650]==5;
    /* The west EM00 follows the same 23C6A4 default and releases its
     * previous attack SEQ at the original 23D134 bind. */
    const int formation_em00_6c=substate6c&&dependency==0x200&&r100_at2_formation(work,p);
    const int r102_em00_6c=substate6c&&dependency==0x200&&work->room==0x102&&
        stamp==11&&p[0x1650]==5;
    const int common_6b=!substate6c&&p[0x1650]==2&&((dependency==0x200&&stamp==3)||(dependency==0x202&&stamp==4)||(dependency==0x203&&stamp==5));
    /* EM00 underflows the phase 0 dependency table at 23B9C0 and
     * takes the original unarmed default, including 23C340 with t1 zero. */
    const int r101_em00_recovery=!p[0x2f7]&&(r101_em00_stamp12(work->room,p)||
        (!substate6c&&r101_em00_stamp15(work->room,p)));
    const int r101_em02_6b=!substate6c&&r101_em02_stamp5(work->room,p)&&!p[0x2f7];
    const int r101_side_unarmed_6c=substate6c&&r101_arena_airborne(enemy)&&!p[0x2f7]&&
        ((dependency==0x202&&stamp==0x27)||
         /* 23C6A4 takes the same unarmed draw for both side waves. */
         (dependency==0x200&&p[0x1650]==6&&stamp==enemy->entry.request.entry_number&&
          enemy->entry.request.dependency_kind==0x200&&!enemy->entry.request.dependency_flags&&
          !word(p+0x6ec)&&registered_unarmed_em00_choice_owner(s,p)));
    const int r101_em03_recovery=!p[0x2f7]&&
        ((!substate6c&&(r101_em03_stamp0(work->room,p)||r101_gate_exchanged_enemy(work,p)))||
         (substate6c&&r101_arena_airborne(enemy)&&dependency==0x203&&stamp==0x20));
    const int r102_em00_6b=!substate6c&&work->room==0x102&&
        dependency==0x200&&stamp==3&&p[0x1650]==1;
    /* Original dependency0203 slot 43AC54 selects the same unarmed table. */
    const int r102_em03_6b=!substate6c&&r102_em03_stamp8(work,p)&&!p[0x2f7];
    const int r104_em03_recovery=!p[0x2f7]&&
        gh_enemy203_is_r104_entry(&runtime->entry->request,work->room);
    /* Original EM27 uses shared 6B/6C clips via 43ACE4 and 43AF74. */
    const int em27_recovery=(r102_east_em27(work,p)||(substate6c&&r101_arena_em27(work,p)))&&!p[0x2f7];
    /* The AT0F EM0A guard uses the 23BC30 and 23C9F8 motion tables. */
    const int gate_em0a=r102_gate_em0a(work,p)&&!p[0x2f7];
    const int west_em0a=substate6c&&work->room==0x100&&dependency==0x20a&&!stamp&&p[0x1650]==3&&!p[0x2f7];
    /* AT0B stamp 7 also underflows dependency 0200 to 23C6A4. */
    const int r102_area11_6c=substate6c&&
        (r102_area11_em02(work,p)||(r102_area11_obstacle(work,p)&&word(p+0x16c4)==2));
    /* Original 6C dispatch uses default 23C6A4 for the R105 trio:
     * EM00 unsigned underflow, EM03 entry 43AEE4, EM27 entry 43AF74. */
    const int r105=r105_opening_enemy(work,p);
    const int r101_held=work->room==0x101&&dependency==0x203&&stamp==13&&!p[0x1650];
    const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(runtime->timers);
    if(r101_held&&(!held||!held->weapon||held->weapon->kind!=0x361||word(p+0x6ec)))
        return stop(s,0x23c308,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_om_object *room_weapon=gh_enemy_timers_room_weapon(runtime->timers);
    const int r102_armed_6c=substate6c&&work->room==0x102&&dependency==0x200&&
        stamp==3&&p[0x1650]==1&&room_weapon&&room_weapon->runtime_kind==0x363;
    /* 43AEE0[227-200] reaches 23C6A4. 23D0F4 overrides the
     * random row with 3E4 after the exchanged actor's second swing. */
    const int exchanged_6c=substate6c&&em27_recovery&&room_weapon&&r102_armed_em27(enemy,p)&&
        registered_exchanged_pickup_owner(s,p)&&p[0x17c3]<=1;
    /* The original EM02 6C with OM363 starts resource row 3E4. */
    const int r100_armed_6c=substate6c&&enemy&&r100_armed_em02(enemy,p)&&held&&held->weapon&&
        held->weapon->kind==0x363;
    /* 43AC50 / 43AEE0 select 23B9EC / 23C6A4 for EM02. After the
     * ordinary draw 23C308 / 23D0F4 test +6EC and override with row 3E4. */
    const int attached_362=enemy&&held&&!room_weapon&&!p[0x2f7]&&!p[0x17c3]&&
        !p[0x1650]&&runtime->entry->initialize.model.occurrence==4&&
        registered_motion(runtime)&&registered_own_motion_resource(s)&&
        gh_registered_em02_attachment(runtime->entry,held,0x362);
    const int arena_em0a=substate6c&&r103_arena_em0a(runtime->entry)&&!p[0x2f7];
    const int boss=substate6c&&r103_arena_boss(runtime->entry)&&!p[0x2f7];
    const int arena=substate6c&&(r103_arena_jumper(runtime->entry)||arena_em0a||boss);
    const int west_patrol_em00=work->room==0x100&&dependency==0x200&&stamp==10&&
        p[0x1650]==5&&word(p+0x16c4)==6&&!p[0x2f7];
    const int west_step=substate6c&&(r100_at2_enemy(work,p)||r100_at3_enemy(work,p)||west_patrol_em00);
    const int scenery_recovery=registered_scenery_6b_recovery(s,p,held,room_weapon);
    const int unarmed_em00 = is_unarmed_default_recovery(s, p, held, room_weapon)||scenery_recovery;
    /* 23CC38 uses the existing EM0C two-row table and 23D134 has t1=0.
     * Keep the original phase-0/1 prefix and typed published owner contract. */
    const int em0c_6c = substate6c && enemy && dependency == 0x20c &&
        runtime->entry->request.dependency_kind == 0x20c &&
        actor->size >= 0x1869 && half(p + 0x2fe) == 0x201 &&
        half(p + 0x2f4) == 0x6c00 && p[0x2f6] <= 1 && !p[0x2f7] &&
        !p[0x17c3] && !word(p + 0x6ec) && !held && !room_weapon &&
        registered_motion(runtime);
    const int r200_recovery =
        (!substate6c || dependency == 0x21a || r200_wave || em0c_6c) &&
        !p[0x2f7] && gh_enemy201_is_r200_entry(&runtime->entry->request, work->room);
    const int known_recovery_variant =
        devil || r200_recovery || r101_held || r101_em0f ||
        r101_side_unarmed_6c || r101_em00_recovery || r101_em02_6b || r101_em03_recovery ||
        r105 || r102_em00_6b || r102_em03_6b || r104_em03_recovery ||
        em27_recovery || r102_em00_6c || r102_armed_6c || r102_area11_6c ||
        r100_armed_6c || attached_362 || gate_em0a || west_em0a || arena ||
        west_step || formation_em00_6c ||
        (work->room==0x100 && ((opening_actor&&!p[0x1650]) || common_6b || stamp8_6c));
    const int shared_recovery=!known_recovery_variant&&registered_em02_em03_6b_recovery(s,p);
    const int md2_wait=!known_recovery_variant&&dependency==0x20a&&registered_em0a_wait(s,p);
    if(!unarmed_em00 && !known_recovery_variant && !shared_recovery && !md2_wait)
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    if(scenery_recovery||shared_recovery)s->substate67_phase=0x6b;
    if(md2_wait)s->substate67_phase=substate6c?0x6c:0x6b;
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        if(p[0x2f6]>1)return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!p[0x2f6])p[0x1864]=0;
        s->substate67_stage=p[0x2f6]?TURN_TO_PLAYER:SELECT_MOTION;
    }
    if(s->substate67_stage==SELECT_MOTION){
        const gh_object_view *resource=&runtime->entry->resource;
        const size_t required=r200_recovery&&dependency==0x20c?0x1fa8:
            r200_recovery&&dependency==0x21a?0x13f8:devil?0x1d78:boss?0x1aa0:r104_em03_recovery?0x1a48:r101_em0f?0xf9c:
            (gate_em0a||arena_em0a||west_em0a||md2_wait)?(substate6c?0xbb4:0xbcc):0x3f4;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<required||
            resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,gate_em0a?(substate6c?0x23c9f8:0x23bc70):substate6c?0x23c6a4:0x23ba2c,
                        GH_ACTOR_MOTION_BOUNDS);
        if(exchanged_6c&&(!gh_registered_em27_room363_attack_motion(motion->b.model)||
           !bound_recovery_row(s,0x4e0)||!card_attack_ended(motion,p,65,0x10)))
            return stop(s,0x23d0f4,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t random=0;
        if(!boss&&!r101_em0f&&gh_game_mt_next_0030f348(&runtime->entry->b.init->random,&random))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(boss){
            /* EM14 and EM15 share the fixed unarmed 23C92C table entry. */
            s->reaction_resource_offset=0x1a98;
        }else if(r104_em03_recovery){
            /* Dependency 0250 uses the same unsigned three-way draw
             * at 23BF50 for 6B and 23CDB0 for 6C. */
            s->reaction_resource_offset=(uint16_t)(0x1a30+8*(random%3u));
        }else if(r200_recovery&&dependency==0x20c){
            /* 43AC78 -> 23BDD8 draws the low bit once. */
            s->reaction_resource_offset=(uint16_t)(0x1f98+8*(random&1u));
        }else if(r200_recovery&&dependency==0x21a){
            /* 23BBF4 and 23C998 both draw once and reverse the row order. */
            s->reaction_resource_offset=(uint16_t)((random&1u)?0x13e8:0x13f0);
        }else if(r101_em0f){
            /* Original dependency 020F uses the fixed F94/F98 pair. */
            s->reaction_resource_offset=0xf94;
        }else if(gate_em0a||arena_em0a||west_em0a||md2_wait){
            const unsigned count=substate6c?6u:9u;
            s->reaction_resource_offset=(uint16_t)(0xb84+8*(random%count));
        }else if(devil){
            /* 43AF58 -> 23CFF0 shares 23C168's low-bit pair. */
            s->reaction_resource_offset=(uint16_t)((random&1u)?0x1d68:0x1d70);
        }else if(substate6c){
            s->reaction_resource_offset=default_6c_rows[random%DEFAULT_6C_COUNT];
            /* 23D100 selects the weapon row after the default draw. */
            if(p[0x2f7]||r101_held||r102_armed_6c||exchanged_6c||r100_armed_6c||attached_362)s->reaction_resource_offset=0x3e4;
        }else{
            /* 23C308 overrides the default MT-selected resource when the
             * actor has a weapon. The default dispatch still draws once. */
            s->reaction_resource_offset=(r101_held||attached_362)?0x3e4:default_6b_row(random);
        }
        s->substate67_stage=START_MOTION;
    }
    if(s->substate67_stage==START_MOTION){
        if(registered_devil&&s->reaction_resource_offset!=0x1d68&&s->reaction_resource_offset!=0x1d70)
            return stop(s,0x23c168,GH_ACTOR_MOTION_UNSUPPORTED);
        if((!r101_held&&!r100_armed_6c&&!attached_362&&(word(p+0x6ec)||(held&&!(r200_recovery&&held->weapon&&held->weapon->kind==0x366))))||
           (room_weapon&&!r102_armed_6c&&!exchanged_6c))
            return stop(s,substate6c?0x23d0f4:0x23c308,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(exchanged_6c){
            const gh_object_view *r=&runtime->entry->resource;
            if(s->reaction_resource_offset!=0x3e4||r->file_extent<0x3ec||
               (call->active&&(call->current!=motion||call->complete||!call->release_previous||
                call->motion_offset!=word(r->bytes+0x3e4)||call->candidate_offset!=word(r->bytes+0x3e8)||
                call->start_frame_bits||call->blend_frames!=10||call->flags!=2u*p[0x17c3]||
                call->next.model!=motion->b.model||call->next.work!=work||call->next.resource!=r->bytes||
                call->next.resource_bytes!=r->file_extent||!own_motion_resource(&call->next))))
                return stop(s,0x23d0f4,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(md2_wait){
            const size_t row=s->reaction_resource_offset;
            const gh_object_view *r=&runtime->entry->resource;
            if(row<0xb84||row>=(substate6c?0xbb4u:0xbccu)||((row-0xb84)&7u)||row+8>r->file_extent||
               (call->active&&(!recovery_call_has_row(s,row)||call->complete||!call->release_previous||
                call->start_frame_bits||call->blend_frames!=10||call->flags!=2u*p[0x17c3]||
                call->next.model!=motion->b.model||call->next.work!=work||
                call->next.resource_bytes!=r->file_extent||!own_motion_resource(&call->next))))
                return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(!call->active){
            const uint8_t *row=runtime->entry->resource.bytes+s->reaction_resource_offset;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(row),word(row+4),0,10,p[0x17c3]?2:0,
                /* Arena EM03 and the twins (43AF28/2C -> 23C92C) reach
                 * 23D134 with t1=0. 2A85B8 releases the old SEQ. */
                boss||(arena&&r103_arena_em03(runtime->entry))||unarmed_em00||em0c_6c||devil||md2_wait||exchanged_6c||!(r200_recovery||common_6b||r101_em00_recovery||r101_em02_6b||r101_em0f||r101_side_unarmed_6c||r101_em03_recovery||r102_em00_6b||r102_em03_6b||r104_em03_recovery||em27_recovery||gate_em0a||r105||stamp8_6c||r102_em00_6c||
                  r102_armed_6c||r102_area11_6c||arena||west_step));
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f0,1);
        p[0x2f6]=1;
        s->substate67_stage=TURN_TO_PLAYER;
    }
    if(s->substate67_stage==TURN_TO_PLAYER){
        float from[3],to[3],turn;
        const float yaw=number(word(p+0x104)),actor_rate=number(word(p+0x5a8));
        const float frame_rate=number(word((const uint8_t *)work+0x55c));
        fenv_t env;
        if(!position(actor,from)||!position(s->player,to)||!isfinite(actor_rate)||
            !isfinite(frame_rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(mul(actor_rate,number(0x3e490fdb)),frame_rate);
        gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            from,to,yaw,cap,&turn,&pc);
        float next=status?0:add(yaw,turn);
        if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(next,&next))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(next));
        s->substate67_stage=STEP_MOTION;
    }
    if(s->substate67_stage==STEP_MOTION){
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?SELECT_AFTER:ROOT_ROTATION;
    }
    if(s->substate67_stage==SELECT_AFTER){
        gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):
            choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROOT_ROTATION;
    }
    if(s->substate67_stage==ROOT_ROTATION){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ROOT_TRANSLATION;
    }
    if(s->substate67_stage==ROOT_TRANSLATION){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=CUE;
    }
    if(s->substate67_stage==CUE){
        if((half(p+0x3ac)&3u)&&word(p+0x5f0)){
            put(p+0x5f0,0);
            s->substate67_stage=CUE_SOUND;
        }else s->substate67_stage=5;
    }
    if(s->substate67_stage==CUE_SOUND){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_motion_sound_request *request=&s->reaction_sound;
        if(!request->model){
            uint32_t random;
            if(gh_game_mt_next_0030f348(&runtime->entry->b.init->random,&random))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            /* 4474B8 -> 274750 draws once from the five original EM50 cues. */
            static const uint8_t em03_cues[]={0x0a,0x0b,0x0e,0x0f,0x10};
            unsigned cue=r104_em03_recovery?em03_cues[random%5u]:(random&1u?10u:11u);
            const uint16_t program=(uint16_t)(word(p+0x424)+cue);
            *request=(gh_motion_sound_request){.model=motion->b.model,.actor=actor,.bank=1};
            memcpy(&request->program,&program,sizeof(program));
        }
        uint32_t handle;
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status enemy_attack_record_contact_00262a10(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_hitareas *hitareas=s->runtime.hitareas;
    for(unsigned i=1;i<5;i++){
        const gh_hitarea_object *give=&hitareas->units[i];
        const gh_title_player_view *hit;
        if(!hitareas->created[i]||
           (!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
            return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!give->fallback&&hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
            p[0x1864]=1;
            break;
        }
    }
    return GH_ACTOR_MOTION_OK;
}

static void stamp19_attack_parameters(uint8_t *p,unsigned power,unsigned shape,unsigned kind)
{
    for(unsigned offset=0x1870;offset<=0x1884;offset+=0x14){
        put(p+offset,shape);
        put(p+offset+4,power);
        put(p+offset+8,kind);
        put(p+offset+12,UINT32_MAX);
        put_half(p+offset+16,0);
    }
}

static int r102_armed_em27(const gh_enemy_actor *enemy,const uint8_t *p)
{
 if(!enemy||enemy->entry.object.view.bytes!=p||word(p+0x6ec)||enemy->timers.held)return 0;
 const gh_om_object *weapon=gh_registered_em27_room363(&enemy->entry.initialize.model.model,NULL);
 return weapon&&gh_enemy_timers_room_weapon(&enemy->timers)==weapon;
}
static int r102_armed_em00(const gh_enemy_actor *enemy,const uint8_t *p)
{
    return enemy->b.entry.work->room==0x102&&word(p+0x564)==0x200&&
        half(p+0x640)==3&&p[0x1650]==1;
}

/* 260A10: the original part's world point is transformed by inverse
 * (single-Y147988, then147C40 actor translation). The original missing-part
 * path leaves the actor world position; never substitute another skeleton. */
static gh_actor_motion_status r200_attack_node_local_00260a10(gh_enemy202_move *s,
    unsigned index,float output[3])
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_model *model=&entry->initialize.model.model;
    const gh_title_player_view *actor=&entry->object.view;
    float own[3];
    if(!position(actor,own)||model->part_count!=actor->bytes[0x2b4]||
       model->parts_allocated!=model->part_count)
        return stop(s,0x260a10,GH_ACTOR_MOTION_UNSUPPORTED);
    if(index>=model->part_count){memcpy(output,own,12);return GH_ACTOR_MOTION_OK;}
    const gh_actor_part *part;
    const gh_room_block_pool *pool=&entry->b.pools->blocks[0];
    if(gh_actor_model_part_at(model,index,&part)||!pool->allocation.pointer||!pool->active||
       !part->handle||part->handle>pool->count||!pool->active[part->handle-1]||
       pool->payload_bytes<0x220||pool->stride<pool->payload_bytes||
       part->bytes!=(uint8_t *)pool->allocation.pointer+(size_t)(part->handle-1)*pool->stride||
       part->alias_f0!=part->bytes+0xb0||part->alias_d0!=part->bytes+0x30)
        return stop(s,0x260a10,GH_ACTOR_MOTION_UNSUPPORTED);
    float sine,cosine;uint32_t pc=0;
    if(gh_sdk_rotation_sincos_reference_0030a5d0(number(word(actor->bytes+0x104)),
        &sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
    float world[16]={cosine,0,-sine,0,0,1,0,0,sine,0,cosine,0,own[0],own[1],own[2],1};
    float inverse[16],point[3],local[4];memcpy(point,part->alias_f0,12);
    if(gh_actor_matrix_inverse_00147568(world,inverse,GH_STATIC_BINARY32_REFERENCE,&pc)||
       gh_scene_at_apply_world_001508d8(inverse,point,local))
        return stop(s,pc?pc:0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
    memcpy(output,local,12);return GH_ACTOR_MOTION_OK;
}

static int registered_em02_after_drop(const gh_enemy202_move *s,const uint8_t *p)
{
    if(!s->enemy||s->runtime.timers!=&s->enemy->timers||s->runtime.motion!=&s->enemy->motion.motion||
       !s->runtime.timers->loose||s->runtime.timers->held||s->runtime.timers->room_weapon_handle||
       s->runtime.timers->room_weapon_factory||s->runtime.timers->room_weapon_stage||s->runtime.timers->room_weapon_drop_stage||
       !registered_canonical_em02_grab_owner(s,p)||
       !gh_registered_em02_loose363(s->runtime.entry,gh_enemy_timers_loose_weapon_runtime(s->runtime.timers))||
       !gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model))return 0;
    const gh_enemy_weapon_init *child=gh_enemy_timers_loose_weapon_runtime(s->runtime.timers);
    return child&&gh_ems363_live(child->model.pools,child->weapon,child->weapon->handle,&child->model);
}

/* The pursuit selectors choose the same 21A538 and 223470 rows for
 * published EM02/EM03 actors with no equipment. Keep the incoming C1 pair
 * distinct from a resumed attack and from the dropped-equipment path. */
static int registered_pursuit_owner(const gh_enemy202_move *s,const uint8_t *p,uint32_t mode)
{
    if(!s->enemy||!registered_unarmed_destination_kind(s,p,mode)||
       !registered_canonical_em02_grab_owner(s,p)||!registered_own_motion_resource(s))return 0;
    const gh_enemy_timers *t=s->runtime.timers;
    const unsigned md=s->runtime.entry->initialize.model.occurrence;
    return ((word(p+0x564)==0x202&&md==4)||(word(p+0x564)==0x203&&md==1))&&
        t==&s->enemy->timers&&!t->held&&!t->loose&&!t->room_weapon_handle&&
        !t->room_weapon_factory&&!t->room_weapon_stage&&!t->room_weapon_drop_stage;
}

/* 223470 uses the receiver's own 6E8 and the original level-dependent
 * 6EC/6F0 SEQ. The former attachment is now a separate EMS object. */
static int bound_unarmed_melee_pair(const gh_enemy202_move *);

/* 2147D0 leaves the completed unarmed sidestep bound while 262AA8
 * selects a melee attack or capture. The new C1 replaces it on entry. */
static int bound_pursuit_sidestep(const gh_enemy202_move *s)
{
    return completed_registered_motion_call(s,0,10,0)&&
        (bound_recovery_row(s,0x66c)||bound_recovery_row(s,0x674));
}

static int registered_unarmed_guard_exit(const gh_enemy202_move *,const uint8_t *);

static int registered_em02_capture(const gh_enemy202_move *s,const uint8_t *p,int bound)
{
    const int arena=arena_unarmed_pair_owner(s,p,1);
    if(arena||!registered_em02_after_drop(s,p)){
        const uint32_t mode=word(p+0x16c4);
        if(arena){
            if(s->runtime.entry->resource.file_extent<0x6f4)return 0;
        }else if((mode!=2&&(mode>1||word(p+0x564)!=0x203))||!registered_pursuit_owner(s,p,mode))return 0;
        /* 21FCAC, approach and front recoil can all reach 18.
         * Once 223470 starts releasing the old SEQ its C1 is gone. */
        if(!bound&&!s->substate67_motion.active){
            /* 223470 reads the rank and side, not the patrol mode. 262AA8
             * can dispatch it directly from either sidestep or the end of
             * the empty-handed 7C4 guard before the new C1 is issued. */
            const int md1=!arena&&word(p+0x564)==0x203&&positive_hp(p);
            /* 211C08 and 2130C8 leave 648/650 bound on a mode-zero
             * 262AA8 selection. The chooser can change +17C3 first. */
            /* 213710 can also hand its 660 walk directly to 262AA8.
             * The chooser may have changed the side before 223470. */
            const int approach=(md1&&mode<=2&&bound_md1_approach(s))||
                (md1&&!mode&&bound_em02_idle_pair(s,0))||
                ((mode==0||mode==2)&&completed_registered_motion_call(s,0,10,0)&&
                 bound_recovery_row(s,mode?0x648:0x674));
            const int sidestep=!arena&&(mode==2||md1)&&bound_pursuit_sidestep(s);
            const int guard=md1&&registered_unarmed_guard_exit(s,p);
            /* 214298 can also finish the unarmed turn before 262AA8
             * selects 18. Its 11-frame clip uses a five-frame blend. */
            const int turn=!arena&&mode==2&&word(p+0x564)==0x202&&
                completed_registered_motion_call(s,0,5,0)&&
                (bound_recovery_row(s,0x67c)||bound_recovery_row(s,0x684))&&
                card_attack_ended(s->runtime.motion,p,11,0);
            /* The same 24DA80 -> 262AA8 handoff as 21A538, this
             * time with 18 selected while the front clip still has SEQ10. */
            const int front=!arena&&mode==2&&word(p+0x564)==0x202&&
                half(p+0x3ac)==0x10&&bound_md1_front_pair(s,p)&&
                completed_interval_sample(s->runtime.motion,p,1);
            if(!approach&&!sidestep&&!turn&&!guard&&!front&&
               !(arena&&(bound_unarmed_melee_pair(s)||bound_md1_front_pair(s,p))))return 0;
        }
    }
    const gh_actor_motion *motion=s->runtime.motion;
    const gh_object_view *resource=&s->runtime.entry->resource;
    if(!bound)return half(p+0x2f4)==0x1800&&!p[0x2f6]&&!p[0x2f7];
    return completed_registered_motion_call(s,0,3,p[0x17c3]?2:0)&&
        motion->motion.offset==word(resource->bytes+0x6e8)&&
        (motion->sequence_offset==word(resource->bytes+0x6ec)||motion->sequence_offset==word(resource->bytes+0x6f0));
}

/* The 202/203 arm of 21A538 consumes one %3 roll. Keep the already
 * selected normal/level5 SEQ when stepping it or resuming a sampled call. */
/* 23EE04 can select either 15 or 16. Authenticate the same completed
 * 3AC seek at both consumers before they release the interrupted clip. */
static int unarmed_md4_counter_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return word(p+0x564)==0x202&&s->enemy&&s->runtime.motion==&s->enemy->motion.motion&&
        registered_pursuit_owner(s,p,word(p+0x16c4));
}

static int registered_em02_counter_exit(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    return positive_hp(p)&&(registered_md1_walk_owner(s,p,0)||arena_unarmed_pair_owner(s,p,1)||
        unarmed_md4_counter_owner(s,p))&&p[0x17c3]<=1&&
        completed_registered_motion_call(s,0x40000000u,2,2u*p[0x17c3])&&bound_recovery_row(s,0x3ac)&&
        ((half(p+0x3ac)==0x10&&m->sequence_time>=10&&m->sequence_time<=18)||
         (p[0x436]&&m->sequence_time>=m->motion.frames-1))&&
        !memcmp(p+0x41c,&m->sequence_time,4);
}

/* Unarmed MD1 and MD4 can leave 23AFD8 directly for 21A538.
 * Keep the completed guard C1 through the new attack's release. */
static int registered_unarmed_guard_exit(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    /* 23B39C counts down 600 independently of the looping 7C4. */
    const unsigned mode=word(p+0x16c4);
    return !half(p+0x3ac)&&number(word(p+0x173c))<=0&&number(word(p+0x600))<=0&&
        positive_hp(p)&&((mode<=1&&registered_md1_walk_owner(s,p,mode))||unarmed_md4_counter_owner(s,p))&&
        completed_registered_motion_call(s,0,3,0)&&bound_recovery_row(s,0x7c4)&&
        m->sequence_time>=0&&m->sequence_time<m->motion.frames&&!memcmp(p+0x41c,&m->sequence_time,4);
}

static int bound_unarmed_melee_pair(const gh_enemy202_move *s)
{
    if(!completed_registered_motion_call(s,0,10,0))return 0;
    const gh_actor_motion *motion=s->runtime.motion;
    const uint8_t *data=s->runtime.entry->resource.bytes;
    static const uint16_t rows[]={0x6f4,0x6a4,0x6b0,0x69c,0x6dc};
    for(unsigned i=0;i<sizeof(rows)/sizeof(rows[0]);i++){
        const unsigned row=rows[i];
        if(s->runtime.entry->resource.file_extent<row+12)return 0;
        if(motion->motion.offset==word(data+row)&&(motion->sequence_offset==word(data+row+4)||
           ((row==0x6f4||row==0x6a4||row==0x6dc)&&motion->sequence_offset==word(data+row+8))))return 1;
    }
    return 0;
}

/* 21FC4C reads the completed Give interval before 262AA8.
 * The strike retains the 21F658 call. Use the sequence that was
 * actually bound, including alternate tracks and overlapping flags. */
static int registered_md1_melee_window(const gh_enemy202_move *s,const uint8_t *p)
{
    if(s->pending_ai_pc!=0x21a538||!(half(p+0x3ac)&0x10u)||p[0x1864]||p[0x17c3]||
       (!registered_md1_walk_owner(s,p,0)&&!md1_home_ready(s,p))||!bound_unarmed_melee_pair(s))return 0;
    const gh_actor_motion *m=s->runtime.motion;
    uint16_t count,observed;
    const uint8_t *track=gh_twin_sample_intervals(m,p,1,&count,&observed);
    return track&&m->sequence_time>=0&&m->sequence_time<m->motion.frames&&
        isfinite(m->sequence_window)&&m->sequence_window>=0&&
        gh_actor_sequence_interval_mask(track,count,m->sequence_time,m->sequence_window)==observed;
}

static int registered_md1_melee_followup(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->substate67_stage==MELEE_FOLLOWUP_STAGE&&word(p+0x2f4)==0x11500&&
        registered_md1_melee_window(s,p);
}

static int registered_em02_unarmed_melee(const gh_enemy202_move *s,const uint8_t *p,int post_sample)
{
    if(s->pending_ai_pc!=0x21a538||!s->enemy)return 0;
    /* An MD1 leaving mode-zero approach and a disarmed MD1 use the
     * same 21A538 selector and 21F658 release. Neither consumes a draw
     * on the continuation of an already installed attack. */
    if(!registered_em02_after_drop(s,p)){
        const int home=md1_home_ready(s,p);
        if(!home&&!registered_md1_walk_owner(s,p,0)&&!registered_pursuit_owner(s,p,2)&&
           !unarmed_md4_counter_owner(s,p))return 0;
        /* 211C08, 213EA8 and 2147D0 can also select 1500 through
         * 262AA8. Validate the preceding pair before releasing it. */
        if(home&&!s->substate67_stage&&!p[0x2f6]&&!bound_em02_idle_pair(s,2u*p[0x17c3])&&
           !registered_md1_melee_window(s,p))return 0;
        if(!home&&!s->substate67_stage&&!p[0x2f6]&&!bound_md1_approach(s)&&
           !registered_md1_front_pair(s,p)&&!registered_md1_rear_square(s,p)&&
           !(unarmed_md4_counter_owner(s,p)&&bound_md1_front_pair(s,p))&&
           !registered_em02_counter_exit(s,p)&&!registered_unarmed_guard_exit(s,p)&&
           /* 262AA8 can select another 1500 while the old C1 remains bound. */
           !(word(p+0x2f4)==0x1500&&registered_md1_melee_window(s,p))&&
           !(positive_hp(p)&&registered_md1_walk_owner(s,p,0)&&
             gh_actor_motion_bound_deflect(s->runtime.motion,0x3bc)&&default_deflect_window(s->runtime.motion,p))){
            /* 2147D0 can hand either sidestep to 262AA8. The issued
             * 66C/674 pair is retained across a denied 21F658 release. */
            const int sidestep=bound_pursuit_sidestep(s);
            if(!sidestep&&!completed_registered_motion_call(s,0,10,0))return 0;
            /* 211C08, 2130C8 and 213EA8 retain the issued walk until
             * 21F658. 213710's 660 was checked by bound_md1_approach. */
            const int approach=(bound_recovery_row(s,0x648)||bound_recovery_row(s,0x650)||
                bound_recovery_row(s,0x658))&&registered_pursuit_owner(s,p,2);
            if(!sidestep&&!approach&&(!registered_md1_walk_owner(s,p,0)||
               !(bound_recovery_row(s,0x648)||bound_recovery_row(s,0x650)||
                 bound_recovery_row(s,0x658))))return 0;
        }
    }
    if(post_sample)return 1;
    if(half(p+0x2f4)!=0x1500||p[0x2f6]>1||p[0x2f7]||p[0x17c3])return 0;
    return !p[0x2f6]||bound_unarmed_melee_pair(s);
}

static int bound_attack_pair(const gh_enemy202_move *,const uint16_t *,size_t);

/* 21D0A0's far choice 3 publishes profile 12 for MD2 row 930.
 * +430 has advanced. Give belongs to the completed sample at +41C.
 * R101 MD2s can retain 934 or 938 after the rank changes. */
static int registered_md2_long_kick(const gh_enemy202_move *s,const uint8_t *p)
{
    if(s->pending_ai_pc!=0x21a538||word(p+0x2f4)!=0x11500||p[0x17c3]>1||
       !registered_em0a_locomotion_owner(s,p)||
       !completed_registered_motion_call(s,0,10,2u*p[0x17c3]))return 0;
    const unsigned room=s->runtime.entry->b.work->room;
    if(room==0x101){
        if((!gh_enemy_entry_model_is_md2_grab_lender(s->runtime.motion->b.model)&&
            !(s->runtime.entry->request.appearance==6&&
              gh_enemy_entry_model_is_r101_slide_owner(s->runtime.motion->b.model)))||
           !s->runtime.motion->sequence_valid||
           !bound_attack_pair(s,(const uint16_t[]){0x930},1))return 0;
    }else if(room!=0x105||!bound_recovery_row(s,0x930))return 0;
    const gh_actor_motion *m=s->runtime.motion;
    static const uint16_t intervals[][4]={{37,44,1,0},{32,45,0x100,0},{88,105,0x10,0},{17,44,0x800,0}};
    uint16_t count,flags;
    const uint8_t *a=gh_twin_sample_intervals(m,p,1,&count,&flags);
    return a&&count==4&&flags==0x901&&m->motion.frames==105&&
        !memcmp(a,intervals,sizeof(intervals))&&m->sequence_time>=37&&m->sequence_time<=44;
}

gh_actor_motion_status gh_enemy_attack_area_00260b30(gh_enemy202_move *s)
{
    if(!s||!s->runtime.entry||!s->runtime.entry->object.view.bytes||
       s->runtime.entry->object.view.size<0x1898||!s->runtime.entry->b.work||
       !s->runtime.entry->b.pools||!s->runtime.entry->b.init||
       !s->runtime.hitareas||!s->runtime.motion||
       !s->runtime.hitareas->b.pairs||!s->runtime.hitareas->b.math)
        return GH_ACTOR_MOTION_ARGUMENT;
    s->frontier=0;
    uint8_t *p=s->runtime.entry->object.view.bytes;
    const unsigned hit_flags=half(p+0x3ac)&3u;
    if(!hit_flags)return GH_ACTOR_MOTION_OK;
    const unsigned params=hit_flags&2u?0x1884:0x1870;
    const unsigned profile=word(p+params);
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_move_actor *runtime=&s->runtime;
    const int r101_weapon_swing=(profile==0x12||profile==0x13)&&
        (s->pending_ai_pc==0x233738||s->pending_ai_pc==0x21fd50)&&
        runtime->entry->b.work->room==0x101&&word(p+0x564)==0x203&&half(p+0x640)==13;
    const int r102_weapon_swing=enemy&&(r102_armed_em00(enemy,p)||
        (r102_armed_em27(enemy,p)&&(s->pending_ai_pc==0x21fd50||
         (s->pending_ai_pc==0x233738&&gh_om363_sweep_give_matches(
             &enemy->entry.initialize.model.model,word(p+params+8))))))&&
        ((profile==0x12&&s->pending_ai_pc==0x233738)||
         ((profile==0x12||profile==0x13)&&s->pending_ai_pc==0x21fd50));
    const uint16_t cue=half(p+params+16);
    const unsigned equipped=enemy&&registered_em02_equipped_owner(s,p)&&equipped_resource_matches(s)?
        gh_enemy_timers_weapon_kind(&enemy->timers):0;
    const int r100_weapon_swing=equipped&&
        (((profile==0x12||profile==0x13)&&s->pending_ai_pc==0x21fd50&&cue==(equipped==0x362?0x112:0x11d))||
         (profile==0x12&&s->pending_ai_pc==0x233738&&cue==(equipped==0x362?0x141:0x142)));
    const int weapon_swing=r100_weapon_swing||r101_weapon_swing||r102_weapon_swing;
    const int opening_em0a=runtime->entry->b.work->room==0x100&&word(p+0x564)==0x20a&&
        !half(p+0x640)&&p[0x1650]==3;
    const int em0a_long_kick=(opening_em0a||r102_gate_em0a(runtime->entry->b.work,p)||
        r103_arena_em0a(runtime->entry)||(profile==12&&!cue&&registered_md2_long_kick(s,p)))&&
        p[0x2f5]==0x15&&word(p+params+4)==15&&word(p+params+8)==0x37;
    const int boss_long_kick=s->pending_ai_pc==0x22fae0&&r103_arena_boss(runtime->entry)&&
        p[0x2f5]==0x17&&p[0x2f7]<=1&&word(p+params+4)==20&&word(p+params+8)==0x3e&&!cue;
    const int long_kick=profile==12&&!p[0x2f4]&&p[0x2f6]==1&&
        word(p+params+12)==UINT32_MAX&&(em0a_long_kick||boss_long_kick);
    const int arena_slide=profile==10&&s->pending_ai_pc==0x2236e8&&
        (r103_arena_em0a(runtime->entry)||em0a_slide_motion_owner(s,p))&&word(p+params+4)==40&&word(p+params+8)==0x41&&
        !word(p+params+12)&&half(p+params+16)==0xf5;
    const int charge=profile==10&&s->pending_ai_pc==0x224090&&
        charge_owner_00224090(runtime->entry,p)&&
        word(p+params+4)==40&&word(p+params+8)==0x42&&
        !word(p+params+12)&&cue==0xf5;
    const int randomized_charge=arena_slide||charge;
    if(randomized_charge&&!enemy)return GH_ACTOR_MOTION_ARGUMENT;
    const int r104_wide=profile==0x1b&&s->pending_ai_pc==0x232500&&
        gh_enemy203_is_r104_entry(&runtime->entry->request,runtime->entry->b.work->room)&&
        word(p+params+4)==50&&word(p+params+8)==0x45&&word(p+params+12)==UINT32_MAX&&!cue;
    const int wide_kick=profile==0x29&&s->pending_ai_pc==0x232500&&
        (registered_em0a_wide_owner(runtime,p)||r102_gate_em0a(runtime->entry->b.work,p)||r103_arena_em0a(runtime->entry))&&word(p+params+4)==20&&
        word(p+params+8)==0x42&&!word(p+params+12)&&half(p+params+16)==0xf6;
    const int boss_attack=s->pending_ai_pc==0x21a538&&r103_arena_boss(runtime->entry);
    const int em14_special=profile==0x11&&boss_attack&&word(p+0x564)==0x214&&
        word(p+params+4)==20&&word(p+params+8)==0x4e&&word(p+params+12)==UINT32_MAX&&!cue;
    const int formation_capture=profile==0xf&&s->pending_ai_pc==0x223470&&
        (registered_em02_capture(s,p,1)||(word(p+0x564)==0x202&&
          (r100_at2_formation(runtime->entry->b.work,p)||r100_at2_enemy(runtime->entry->b.work,p)||
           r100_at3_enemy(runtime->entry->b.work,p)))||
         (runtime->entry->b.work->room==0x100&&word(p+0x564)==0x203&&half(p+0x640)==19&&!p[0x1650]))&&
        !word(p+params+4)&&
        word(p+params+8)==0x4a&&word(p+params+12)==UINT32_MAX&&!cue;
    const int devil_melee=profile==0xd&&s->pending_ai_pc==0x21a538&&
        (runtime->entry->b.work->room==0x100||registered_devil_attack_motion(s))&&word(p+0x564)==0x220&&half(p+0x2fe)==0x220&&
        half(p+0x640)==0xff&&word(p+params+4)==40&&word(p+params+8)==0x3e&&
        word(p+params+12)==UINT32_MAX&&!cue;
    const int r104_brace=profile==0x10&&s->pending_ai_pc==0x226450&&
        gh_enemy203_is_r104_entry(&runtime->entry->request,runtime->entry->b.work->room)&&
        !word(p+params+4)&&word(p+params+8)==0x4b&&word(p+params+12)==UINT32_MAX&&!cue;
    /* Original row 144 raises phase-1 Give37 with the shared profile 1. */
    const int wave4_short=profile==1&&s->pending_ai_pc==0x21a538&&
        r101_arena_em27(runtime->entry->b.work,p)&&half(p+0x2f4)==0x1500&&
        p[0x2f6]==1&&!p[0x2f7]&&word(p+params+4)==20&&word(p+params+8)==0x37;
    const int r200_wave_far=profile==1&&s->pending_ai_pc==0x21a538&&
        word(p+0x564)==0x201&&(half(p+0x640)==6||half(p+0x640)==7)&&
        gh_enemy201_is_r200_entry(&runtime->entry->request,runtime->entry->b.work->room)&&
        word(p+0x2f4)==0x00011500u&&
        word(p+params+4)==20&&word(p+params+8)==0x37&&word(p+params+12)==UINT32_MAX&&!cue;
    const uint32_t dependency=word(p+0x564);
    const gh_actor_model *owned_model=&runtime->entry->initialize.model.model;
    const int alias_attack=(dependency==0x227||dependency==0x228)&&
        s->pending_ai_pc==0x21a538&&half(p+0x2f4)==0x1500&&p[0x2f6]==1&&
        runtime->motion->b.model==owned_model&&runtime->motion->b.resource==runtime->entry->resource.bytes&&
        gh_enemy_entry_model_is_r200(owned_model)&&word(p+params+4)==20&&
        word(p+params+8)==0x37&&word(p+params+12)==UINT32_MAX&&!cue;
    const uint8_t *r101_short_record=NULL;
    /* The entered R101 exchanged factory uses the same original row144
     * profile1 Give as its authenticated four-row short trail. */
    const int r101_card_short=profile==1&&
        gh_effect_r101_em27_attack_owner(owned_model,&runtime->entry->object.view)&&
        s->pending_ai_pc==0x21a538&&runtime->motion==owned_model->motion_owner&&
        (r101_short_record=gh_effect_registered_em27_short_source(owned_model,&runtime->entry->object.view))&&
        (r101_short_record[8]==0x2c||r101_short_record[8]==0x5a)&&
        word(p+params+4)==20&&word(p+params+8)==0x37&&
        word(p+params+12)==UINT32_MAX&&!cue;
    const int balcony_short=profile==1&&s->pending_ai_pc==0x21a538&&
        registered_em27_attack_sample(s,p)&&runtime->motion->motion.offset==word(runtime->entry->resource.bytes+0x144)&&
        word(p+params+4)==20&&word(p+params+8)==0x37&&
        word(p+params+12)==UINT32_MAX&&!cue;
    const int alias_short=alias_attack&&profile==1&&s->reaction_resource_offset==0x144;
    const int alias_node_kick=alias_attack&&dependency==0x228&&profile==7&&
        s->reaction_resource_offset==0x1fc;
    if((profile>2&&!weapon_swing&&!long_kick&&!wide_kick&&!randomized_charge&&!em14_special&&!formation_capture&&!devil_melee&&!r104_brace&&!r104_wide&&!alias_node_kick)||
       (profile==1&&word(p+0x564)!=0x200&&!r105_exchanged_enemy(runtime->entry->b.work,p)&&
        !r102_east_em27(runtime->entry->b.work,p)&&!boss_attack&&!wave4_short&&!r200_wave_far&&!alias_short&&!r101_card_short&&!balcony_short))
        return stop(s,0x260b30,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_hitarea_object *give=&runtime->hitareas->units[1];
    const uint8_t *node;
    gh_collision_pair_shape shapes[4];
    for(unsigned i=0;i<4;i++){
        gh_title_player_view *actor;
        if(!runtime->hitareas->created[i+1]||give[i].fallback||
           gh_hitarea_object_actor(&give[i],&actor)||actor!=&runtime->entry->object.view||
           gh_hitarea_node_at(&give[i],0,&node,&shapes[i]))
            return stop(s,0x260b30,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(word(shapes[3].record+0xe0)!=4||word(shapes[3].record+0x1e0)!=0x44bb20)
        return stop(s,0x1fd820,GH_ACTOR_MOTION_UNSUPPORTED);
    float node_local[2][3];
    if(alias_node_kick){
        if(!p[0x17c3]){
            gh_actor_motion_status status=r200_attack_node_local_00260a10(s,0x14,node_local[0]);
            if(status)return status;
        }
        gh_actor_motion_status status=r200_attack_node_local_00260a10(s,0x18,node_local[1]);
        if(status)return status;
        node_local[0][1]=node_local[1][1]=0;
    }
    float euler[3],rotation[16];
    uint32_t pc=0;
    if(profile!=1&&!long_kick&&!wide_kick){
        memcpy(euler,p+0x100,sizeof(euler));
        if(randomized_charge){
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            const float angle=number(0x3e860a92);
            const float yaw=draw&1u?add(euler[1],angle):sub(euler[1],angle);
            if(gh_id_angle_reference_001f7d48(yaw,euler+1))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(gh_actor_matrix_rotation_00147728(euler,0,rotation,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x1fd338,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    fenv_t env;
    const float scale=number(word(p+0x114)),power_rate=number(word(p+0x76c));
    if((profile!=1&&!alias_node_kick&&(!isfinite(scale)||scale==0))||!isfinite(power_rate)||!set_round(&env,FE_TOWARDZERO))
        return stop(s,0x260b30,GH_ACTOR_MOTION_UNSUPPORTED);
    int32_t power=(int32_t)word(p+params+4);
    if(charge&&word(p+0x564)==0x250&&(word(p+0x16d4)&0x10u))power+=power/2;
    if(word(p+0x16ec))power+=power/2;
    const float scaled_power=mul((float)power,power_rate);
    volatile float reciprocal=profile==1||alias_node_kick?1.0f:1.0f/scale;
    const float height_scale=profile==0x12?0.5f:long_kick?0.6f:
        profile==2?0.7f:1.0f;
    const float height=mul(reciprocal,height_scale);
    const uint8_t *work=(const uint8_t *)runtime->entry->b.work;
    if(!isfinite(scaled_power)||scaled_power < -2147483648.0f||scaled_power >= 2147483648.0f){
        (void)fesetenv(&env);
        return stop(s,0x260b30,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    power=(int32_t)scaled_power;
    if(word(work+0x594)&0x800u)power=(int32_t)mul((float)power,0.8f);
    if(fesetenv(&env)||!isfinite(height))return stop(s,0x260b30,GH_ACTOR_MOTION_UNSUPPORTED);
    const float front[]={0,1.3f,0.75f},side[]={0.75f,1.3f,0},base[]={0,1.3f,0};
    const float box[]={0,randomized_charge?0.0f:height,
        devil_melee?2.0f:(long_kick||wide_kick)?0.0f:0.75f};
    if(gh_collision_pair_shape_offset_002bb258(&shapes[3],base,&pc)||
       gh_collision_pair_shape_offset_002bb258(&shapes[0],front,&pc)||
       gh_collision_pair_shape_offset_002bb258(&shapes[1],wide_kick?side:front,&pc)||
       (profile!=1&&!formation_capture&&!alias_node_kick&&gh_collision_pair_shape_offset_002bb258(&shapes[3],box,&pc)))
        return stop(s,pc?pc:0x1fd888,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x16d0,word(p+0x16d0)|0x100000u);
    for(unsigned i=0;i<4;i++){
        put(give[i].bytes+0x40,word(p+params+12));
        put_half(give[i].bytes+0x44,half(p+params+16));
    }
    if(alias_node_kick){
        /* 443FDC/260D80 mirrors7->6. Otherwise26118C first writes node14,
         * then falls through2611FC to node18 on the SAME688 Give box. */
        const float size[]={1.5f,1.0f,1.5f};
        for(unsigned index=p[0x17c3]?1u:0u;index<2;index++){
            if(gh_collision_pair_shape_offset_002bb258(&shapes[3],node_local[index],&pc))
                return stop(s,pc?pc:0x1fd888,GH_ACTOR_MOTION_UNSUPPORTED);
            put_half(give[3].bytes+0x46,(uint16_t)word(p+params+8));
            put(give[3].bytes+0x4c,(uint32_t)power);
            if(gh_hitarea_object_set_active_001fd668(&give[3],1,&pc))
                return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(give[3].bytes+0x10,rotation+8,12);
            if(gh_collision_pair_box_size_002baaa8(&shapes[3],size,&pc))
                return stop(s,pc?pc:0x1fd820,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        return GH_ACTOR_MOTION_OK;
    }
    if(r104_wide){
        /* Profile 1B activates the 680 sphere using its existing local offset. */
        const gh_game_math_globals *math=runtime->hitareas->b.math;
        if(!math||!math->initialized)return stop(s,0x1fd308,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(give[2].bytes+0x46,0x45);
        if(gh_hitarea_object_set_node_scalar_001fd7b0(&give[2],(int16_t)half(p+0x684),0x40000000u,&pc))
            return stop(s,pc?pc:0x1fd7b0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(give[2].bytes+0x4c,(uint32_t)power);
        if(gh_hitarea_object_set_active_001fd668(&give[2],1,&pc))
            return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(give[2].bytes+0x10,math->zero_vector,12);
        return GH_ACTOR_MOTION_OK;
    }
    if(formation_capture){
        const float capture[]={0,0.3f,0.75f};
        gh_hitarea_object *cylinder=&give[1];
        if(gh_collision_pair_shape_offset_002bb258(&shapes[1],capture,&pc))
            return stop(s,pc?pc:0x1fd888,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(cylinder->bytes+0x46,0x4a);
        if(gh_hitarea_object_set_node_scalar_001fd7b0(cylinder,
            (int16_t)half(p+0x67c),0x3f333333u,&pc))
            return stop(s,pc?pc:0x1fd7b0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(cylinder->bytes+0x4c,0);
        if(gh_hitarea_object_set_active_001fd668(cylinder,1,&pc))
            return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(cylinder->bytes+0x10,rotation+8,12);
        return GH_ACTOR_MOTION_OK;
    }
    if(em14_special||r104_brace){
        /* Original profiles 11 and 10 use the 670 and 678 spheres respectively. */
        const unsigned slot=r104_brace?1u:0u;
        const float offset[]={0,0.3f,0.75f};
        if(gh_collision_pair_shape_offset_002bb258(&shapes[slot],offset,&pc))
            return stop(s,pc?pc:0x1fd888,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(give[slot].bytes+0x46,(uint16_t)word(p+params+8));
        if(gh_hitarea_object_set_node_scalar_001fd7b0(&give[slot],(int16_t)half(p+0x674+8*slot),
            r104_brace?0x3f800000u:0x3f000000u,&pc))
            return stop(s,pc?pc:0x1fd7b0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(give[slot].bytes+0x4c,(uint32_t)power);
        if(gh_hitarea_object_set_active_001fd668(&give[slot],1,&pc))
            return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(give[slot].bytes+0x10,rotation+8,12);
        return GH_ACTOR_MOTION_OK;
    }
    if(gh_hitarea_object_set_active_001fd668(&give[3],1,&pc))
        return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
    put_half(give[3].bytes+0x46,(uint16_t)word(p+params+8));
    put(give[3].bytes+0x4c,(uint32_t)power);
    if(profile==1||long_kick||wide_kick){
        const gh_game_math_globals *math=runtime->hitareas->b.math;
        if(!math||!math->initialized)return stop(s,0x1fd308,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(give[3].bytes+0x10,math->zero_vector,12);
    }else memcpy(give[3].bytes+0x10,rotation+8,12);
    const int short_box=profile==1||long_kick;
    const float size[]={
        wide_kick?2.2f:profile==0x13?2.0f:weapon_swing?0.3f:devil_melee?0.5f:short_box?1.0f:0.7f,
        profile==0x13?0.3f:randomized_charge?2.0f:short_box?0.5f:1.0f,
        wide_kick?2.2f:(weapon_swing||devil_melee)?2.0f:1.0f
    };
    if(gh_collision_pair_box_size_002baaa8(&shapes[3],size,&pc))
        return stop(s,pc?pc:0x1fd820,GH_ACTOR_MOTION_UNSUPPORTED);
    return GH_ACTOR_MOTION_OK;
}

/* Original EM00 selector 16 with an attached OM363, phases 2 through 7. */
static gh_actor_motion_status advance_r102_armed16_0021fd50(gh_enemy202_move *s,uint8_t *p)
{
    enum { MOTION=206, EFFECT, TRACK, STEP, ROTATE, TRANSLATE, FINISH };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->entry.b.work;
    const gh_om_object *weapon=gh_enemy_timers_room_weapon(&enemy->timers);
    if((!r102_armed_em00(enemy,p)&&!r102_armed_em27(enemy,p))||!weapon||weapon->runtime_kind!=0x363||word(p+0x6ec))
        return stop(s,0x21fd50,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        if(!p[0x2f6])p[0x2f6]=2;
        for(unsigned i=1;i<5;++i){
            const gh_hitarea_object *give=&enemy->hitareas.units[i];
            const gh_title_player_view *hit=NULL;
            if(!enemy->hitareas.created[i]||
               (!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
                return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
                p[0x1864]=1;
                break;
            }
        }
        s->substate67_phase=p[0x2f6];
        if(s->substate67_phase==2){
            p[0x1864]=0;
            put(p+0x604,0);
            put(p+0x5f4,1);
            /* 221E10 replaces both Give rows after the generic setup. */
            put(p+0x1870,0x13);
            put(p+0x1874,20);
            put(p+0x1878,0x3a);
            put(p+0x187c,0);
            put_half(p+0x1880,0x11d);
            put(p+0x1884,0x12);
            put(p+0x1888,40);
            put(p+0x188c,0x3b);
            put(p+0x1890,0);
            put_half(p+0x1894,0x11d);
            put(p+0x5fc,0);
            s->substate67_stage=MOTION;
        }else if(s->substate67_phase==4||s->substate67_phase==6)s->substate67_stage=MOTION;
        else if(s->substate67_phase>=3&&s->substate67_phase<=7)s->substate67_stage=TRACK;
        else return stop(s,0x21fed0,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    uint32_t pc=0;
    const unsigned phase=s->substate67_phase;
    if(s->substate67_stage==MOTION){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const unsigned heat=heat_category(s);
            const gh_object_view *resource=&enemy->entry.resource;
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            const size_t row=phase==2?0x4c0:phase==4?0x4cc:0x4e0;
            const size_t sequence=row+(phase==2&&heat==5?8:4);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<sequence+4||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+sequence),
                0,phase==2?5:2,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(phase==2){
            put(p+0x600,word(p+0x104));
            p[0x2f6]=3;
            s->substate67_stage=TRACK;
        }else s->substate67_stage=EFFECT;
    }
    if(s->substate67_stage==EFFECT){
        gh_effect_create_bindings bindings=s->impact_bindings;
        if(!bindings.storage.effects||bindings.work!=work||
           bindings.random!=&enemy->entry.b.init->random)
            return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
        bindings.model=&weapon->initialization->model;
        gh_effect_create_call *effect=&s->death_effect_create;
        const unsigned heat=heat_category(s);
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!effect->active){
            const unsigned index=heat==5?0x81+(phase==6):0x7c+(phase==6);
            put(p+0x574,2);
            put_half(p+0x570,0);
            if(gh_effect_create_r101_weapon_002a8608(effect,&weapon->view,actor,
                index,word(p+0x114)))return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(gh_game_effect_create_00306528(effect,&bindings)||!effect->complete)
            return stop(s,effect->frontier?effect->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        if(phase==4){
            unsigned swings=1;
            if(heat>=3){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                swings+=draw&1u;
            }
            /* 2224F8's runtime227 case adds an independent draw after
             * the rank>=3 draw; it applies even at rank1. */
            if(r102_armed_em27(enemy,p)){
                uint32_t draw;if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                swings+=draw&1u;
            }
            put_half(p+0x568,(uint16_t)swings);
        }else{
            put(p+0x5f0,10);
            p[0x1864]=0;
        }
        ++p[0x2f6];
        s->substate67_stage=TRACK;
    }
    if(s->substate67_stage==TRACK&&p[0x2f6]==7&&!word(p+0x5f0))
        s->substate67_stage=STEP;
    if(s->substate67_stage==TRACK){
        float from[3],to[3],turn;
        const float tracking_yaw=number(word(p+0x600)),actor_yaw=number(word(p+0x104));
        const float delay=number(word(p+0x604)),rate=number(word(p+0x5a8));
        fenv_t env;
        if(!position(actor,from)||!position(s->player,to)||!isfinite(delay)||!isfinite(rate)||
           !set_round(&env,FE_TOWARDZERO))
            return stop(s,0x221f38,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            from,to,tracking_yaw,mul(rate,number(0x3dc90fdb)),&turn,&pc);
        float next_tracking=status?0:add(tracking_yaw,turn);
        float next_actor=status?0:add(actor_yaw,turn);
        const float remaining=delay>0?sub(delay,rate):delay;
        if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(next_tracking,&next_tracking)||
           gh_id_angle_reference_001f7d48(next_actor,&next_actor))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x600,bits(next_tracking));
        put(p+0x104,bits(next_actor));
        if(p[0x2f6]==3&&delay>0){
            put(p+0x16d0,word(p+0x16d0)|0x800000u);
            put(p+0x604,bits(remaining));
        }
        if(p[0x2f6]==7)put(p+0x5f0,word(p+0x5f0)-1);
        s->substate67_stage=STEP;
    }
    if(s->substate67_stage==STEP){
        int ended;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        motion->sequence_held_weapon=&weapon->view;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        motion->sequence_held_weapon=NULL;
        if(status)return stop(s,pc?pc:0x157c18,status);
        const uint8_t *manager=enemy->entry.b.init->enemies;
        const int interrupted=manager[0x53d]||manager[0x53c];
        s->state71_exit=(uint8_t)(ended&&p[0x2f6]==7);
        s->substate67_stage=ROTATE;
        if(ended&&p[0x2f6]==3){
            p[0x2f6]=interrupted?6:4;
            if(interrupted)s->substate67_stage=FINISH;
        }else if(ended&&p[0x2f6]==5){
            const uint16_t swings=(uint16_t)(half(p+0x568)-1u);
            put_half(p+0x568,swings);
            const float distance=number(word(p+0x618));
            if((int16_t)swings<=0||distance>16.0f||p[0x1864]||interrupted)
                p[0x2f6]=6;
        }
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=FINISH;
    }
    if(s->substate67_stage==FINISH&&s->state71_exit){
        const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    if(s->substate67_stage==FINISH){
        if(p[0x2f6]==7&&p[0x1864])put(p+0x5f4,0);
        if(word(p+0x5f4)){
            const gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
        }
        if(heat_category(s)>=3){
            if(!r102_armed_em27(enemy,p))return stop(s,0x26f1d8,GH_ACTOR_MOTION_UNSUPPORTED);
            const float resistance=number(word(p+0x17cc));
            if(!isfinite(resistance))return stop(s,0x26f1d8,GH_ACTOR_MOTION_UNSUPPORTED);
            if(resistance<=0&&!p[0x1864]&&(half(p+0x3ac)&0x10u)){
                int chosen=0;const gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
                if(status)return status;
                if(chosen){s->substate67_stage=5;return advance_state0_tail(s,p);}
            }
        }
        if(half(p+0x3ac)&3u)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* The unarmed EM20 selector 16 runs the authored opening, follow-up,
 * and finishing kick rows, then returns directly to selector 12. */
static gh_actor_motion_status advance_devil_combo_0021fd50(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=235, TRACK, SAMPLE, ROTATE, TRANSLATE, GIVE };
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *entry=runtime->entry;
    const gh_title_player_view *actor=&entry->object.view;
    gh_actor_motion *motion=runtime->motion;
    const uint8_t *manager=entry->b.init->enemies;
    const int street=entry->request.dependency_kind==0x221;
    if((entry->b.work->room!=0x100&&!devil_combo_admission(s,p))||
       (street?(!gh_enemy_entry_r101_devil_matches(entry,p)):
        word(p+0x564)!=0x220)||half(p+0x2fe)!=0x220||
       half(p+0x640)!=0xff||word(p+0x6ec)||gh_enemy_timers_weapon_kind(runtime->timers)||
       !runtime->bindings->canonical_rate)
        return stop(s,0x21fd50,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(!s->substate67_stage){
        if(p[0x2f6]==1||p[0x2f6]>7)return stop(s,0x21fd50,GH_ACTOR_MOTION_UNSUPPORTED);
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        if(!p[0x2f6])p[0x2f6]=2;
        put(p+0x250,word(p+0x250)&~0x40000u);
        gh_actor_motion_status status=enemy_attack_record_contact_00262a10(s,p);
        if(status)return status;
        if(p[0x2f6]==2){
            p[0x1864]=0;
            put(p+0x604,0);
            put(p+0x5f4,1);
            put(p+0x5fc,0);
            stamp19_attack_parameters(p,5,0,0x3d);
            put(p+0x1888,10);
            put(p+0x188c,0x3e);
            /* 221928 selects the same row as 221898, but 221BD4
             * supplies (0,F0) to both attack records instead of (-1,0). */
            if(street){
                put(p+0x187c,0);put_half(p+0x1880,0xf0);
                put(p+0x1890,0);put_half(p+0x1894,0xf0);
            }
        }
        s->substate67_stage=(p[0x2f6]&1u)?TRACK:BIND;
    }
    if(s->substate67_stage==BIND){
        const unsigned phase=p[0x2f6];
        const unsigned heat=heat_category(s);
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&entry->resource;
            const size_t row=devil_combo_row(phase);
            const size_t sequence=row+(heat==5?8:4);
            if(!resource->bytes||!resource->file_extent_known||
               resource->file_extent>resource->size||resource->file_extent<sequence+4)
                return stop(s,0x21fd50,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+sequence),
                0,phase==2?5:2,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(phase==2)put(p+0x600,word(p+0x104));
        if(phase==4){
            uint32_t random=0;
            if(heat>=3&&gh_game_mt_next_0030f348(&entry->b.init->random,&random))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            put_half(p+0x568,(uint16_t)(1u+(random&1u)));
        }
        if(phase==6){
            put(p+0x5f0,10);
            p[0x1864]=0;
        }
        ++p[0x2f6];
        s->substate67_stage=TRACK;
    }
    if(s->substate67_stage==TRACK){
        const unsigned phase=p[0x2f6];
        const uint32_t remaining=word(p+0x5f0);
        if(phase!=7||remaining){
            const float rate=number(word(p+0x5a8)),delay=number(word(p+0x604));
            const float shadow=number(word(p+0x600)),yaw=number(word(p+0x104));
            float from[3],to[3],turn;
            fenv_t env;
            if(!position(actor,from)||!position(s->player,to)||!isfinite(rate)||!isfinite(delay)||
               !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x221f38,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                from,to,shadow,mul(rate,number(0x3dc90fdb)),&turn,&pc);
            float next_shadow=status?0:add(shadow,turn),next_yaw=status?0:add(yaw,turn);
            const float next_delay=delay>0?sub(delay,rate):delay;
            if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next_shadow,&next_shadow)||
               gh_id_angle_reference_001f7d48(next_yaw,&next_yaw))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x600,bits(next_shadow));
            put(p+0x104,bits(next_yaw));
            if(phase==3&&delay>0){
                put(p+0x16d0,word(p+0x16d0)|0x800000u);
                put(p+0x604,bits(next_delay));
            }
            if(phase==7)put(p+0x5f0,remaining-1);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        const unsigned phase=p[0x2f6];
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        const int interrupted=manager[0x53c]||manager[0x53d];
        s->substate67_stage=ROTATE;
        if(ended&&phase==3){
            p[0x2f6]=(uint8_t)(interrupted?6:4);
            if(interrupted)s->substate67_stage=GIVE;
        }else if(ended&&phase==5){
            const uint16_t swings=(uint16_t)(half(p+0x568)-1u);
            put_half(p+0x568,swings);
            if((int16_t)swings<=0||number(word(p+0x618))>16.0f||p[0x1864]||interrupted)
                p[0x2f6]=6;
        }else if(ended&&phase==7){
            enemy_decision(p,0,0x12,1);
            s->substate67_stage=5;
        }
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        if(p[0x2f6]==7&&p[0x1864])put(p+0x5f4,0);
        if(word(p+0x5f4)){
            gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
        }
        const unsigned flags=half(p+0x3ac);
        /* 2233F8 can chain directly on SEQ10. A chosen attack
         * returns at 223440 before the old hit latch is cleared. */
        int chosen=0;
        if(heat_category(s)>=3&&number(word(p+0x17cc))<=0&&!p[0x1864]&&(flags&0x10u)){
            const gh_actor_motion_status status=devil_near_choice_00262aa8(s,p,0,&chosen);
            if(status)return status;
        }
        if(!chosen){
            if(flags&3u)put(p+0x5fc,1);
            if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* Share the already implemented default rows on the registered resource owner.
 * Registration also establishes the root span before the extended fields. */
static int registered_em27_resource_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!s->enemy||!registered_motion(&s->runtime))return 0;
 const gh_enemy_entry *entry=s->runtime.entry;
 const gh_object_view *resource=&entry->resource;
 return entry==&s->enemy->entry&&entry->object.view.bytes==p&&
    entry->request.object_kind==0x202&&resource->kind==0x202&&word(p+0x564)==0x227&&
    resource->bytes&&resource->file_extent_known&&resource->file_extent>=0x144&&
    resource->file_extent<=resource->size&&s->runtime.motion->b.resource_bytes==resource->file_extent;
}

static int registered_unarmed16_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 /* Runtime 227 uses MD0 row 138 at 21FF40 and the shared
  * recovery at 23C620. Both retain the same unarmed owner. */
 const int balcony=(s->pending_ai_pc==0x21fd50||s->pending_ai_pc==0x23c620)&&
    registered_balcony_unarmed(s,p)&&
    s->runtime.entry->resource.file_extent>=0x144&&p[0x17c3]<=1;
 return (registered_em27_resource_owner(s,p)||balcony)&&!p[0x2f7]&&!word(p+0x6ec)&&
    !gh_enemy_timers_held_weapon(&s->enemy->timers)&&
    !gh_enemy_timers_room_weapon(&s->enemy->timers);
}

/* 23DC58 can publish 1600 while 3BC still owns the last sample.
 * 437980[0] selects 21FF40. Below rank five the unarmed MD0 pair
 * is 138/13C. Rank five uses 138/140 after 23EE04. Retain the
 * issued pair through retries even if the rank subsequently changes. */
static int registered_em00_deflect_combo(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    const gh_actor_motion_call *call=&s->substate67_motion;
    const unsigned stage=s->substate67_stage;
    if(!positive_hp(p)||p[0x17c3]>1||!registered_unarmed_em00_choice_owner(s,p)||
       !registered_default_reaction_owner(s,p)||room_pickup_pending(&s->enemy->timers)||
       !gh_enemy_entry_model_has_registered_resource(m->b.model)||m->b.resource_bytes<0x3c4||
       invalid_registered_motion_witness(s))return 0;
    const unsigned flags=p[0x17c3]?2:0;
    const unsigned room=s->runtime.entry->b.work->room;
    const int street=room==0x101&&gh_actor_motion_registered_md0_wave_counter(&m->b);
    const uint8_t *r=s->runtime.entry->resource.bytes;
    if((stage>=5&&stage<=32)||stage==37||stage==38||word(p+0x2f4)==0x11600u)
        return (bound_recovery_row(s,0x138)||(street&&m->bound&&m->sequence_valid&&m->motion.bytes==r&&
            m->motion.offset==word(r+0x138)&&m->sequence_offset==word(r+0x140)))&&
            completed_registered_motion_call(s,0,10,flags);
    if(word(p+0x2f4)!=0x1600u||(stage&&stage!=200))return 0;
    if(call->active)return stage==200&&call->current==m&&call->next.resource==r&&
        call->motion_offset==word(r+0x138)&&(call->candidate_offset==word(r+0x13c)||
        (street&&call->candidate_offset==word(r+0x140)))&&!call->complete&&
        call->release_previous&&!call->start_frame_bits&&call->blend_frames==10&&call->flags==flags&&
        call->next.model==m->b.model&&call->next.work==m->b.work&&own_motion_resource(&call->next)&&
        call->next.resource_bytes==m->b.resource_bytes;
    const unsigned rank=heat_category(s);
    if(stage||!rank||(rank>2&&!(street&&rank==5)))return 0;
    if(rank<=2&&gh_actor_motion_bound_deflect(m,0x3bc)&&default_deflect_window(m,p))return 1;
    /* The alternate 3B4 dodge carries two earlier trigger intervals.
     * 23EE04 enters this leaf at its third interval, SEQ10. */
    uint16_t count,observed;
    const uint8_t *track=gh_twin_sample_intervals(m,p,1,&count,&observed);
    if(!track||observed!=0x10||!completed_registered_motion_call(s,0x40000000u,2,flags))return 0;
    if(count==3)return street&&bound_recovery_row(s,0x3b4)&&completed_interval_sample(m,p,3);
    return count==1&&(street||((room==0x105||(room==0x102&&rank==2&&word(p+0x17b4)==12&&
        word(p+0x17ac)==half(p+0x54a)))&&gh_actor_motion_registered_md0_wave_counter(&m->b)))&&
        bound_recovery_row(s,0x3ac)&&word(track+4)==0x10&&
        m->sequence_time>=half(track)&&m->sequence_time<=half(track+2);
}

/* 2233D0 and 233D38 use the same 26F1D8 stun predicate, followed
 * by the sampled SEQ bit and the latched player contact. Keep the
 * selection after the Give publication so retry cannot publish it twice. */
static gh_actor_motion_status finish_attack_followup(gh_enemy202_move *s,uint8_t *p,int supported)
{
    const unsigned flags=half(p+0x3ac);
    int chosen=0;
    if(heat_category(s)>=3){
        if(!supported)return stop(s,0x26f1d8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!(number(word(p+0x17cc))>0)&&(flags&0x10u)&&!p[0x1864]){
            const gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
            if(status)return status;
        }
    }
    if(!chosen){
        if(flags&3u)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
    }
    s->substate67_stage=5;
    return GH_ACTOR_MOTION_OK;
}

/* 21FD50's original unarmed phase0 and phase1 use the bound dependency
 * resource, two Give rows, and the yaw shadow at actor+600. */
static gh_actor_motion_status advance_unarmed16_0021fd50(gh_enemy202_move *s,uint8_t *p)
{
    enum { MOTION=200, TRACK, STEP, ROTATE, TRANSLATE, FINISH, FOLLOWUP };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->entry.b.work;
    const uint32_t dependency=word(p+0x564);
    const int west_em03=dependency==0x203&&work->room==0x100&&
        half(p+0x640)==19&&!p[0x1650];
    /* 437988 and 43798C -> 220408 both bind 6C4. At level five the
     * alternate SEQ is 6CC. Resume the issued pair even if Heat changed. */
    const int counter_combo=positive_hp(p)&&!p[0x2f7]&&p[0x17c3]<=1&&
        ((dependency==0x203&&(registered_md1_walk_owner(s,p,0)||arena_unarmed_pair_owner(s,p,1)))||
         unarmed_md4_counter_owner(s,p))&&
        (half(p+0x2f4)==0x1600||(s->substate67_stage>=ROTATE&&s->substate67_stage<=FOLLOWUP)||
         (s->substate67_stage>=5&&s->substate67_stage<=38));
    if(counter_combo&&!west_em03&&!(dependency==0x202&&r100_at3_enemy(work,p))){
        const gh_object_view *res=&enemy->entry.resource;
        const int binding=s->substate67_stage==MOTION&&s->substate67_motion.active;
        const int entering=word(p+0x2f4)==0x1600&&!s->substate67_stage;
        if(res->file_extent<0x6d0||(!binding&&(entering?!registered_em02_counter_exit(s,p):
           (!completed_registered_motion_call(s,0,10,2u*p[0x17c3])||
            motion->motion.offset!=word(res->bytes+0x6c4)||
            (motion->sequence_offset!=word(res->bytes+0x6c8)&&motion->sequence_offset!=word(res->bytes+0x6cc))))))
            return stop(s,0x21fd50,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    const int west_6c4=(dependency==0x202&&r100_at3_enemy(work,p))||west_em03||counter_combo;
    /* 21FF10: dep214 takes 220388 (1B24, second hit F6). Its partner
     * dep215 falls through 21FF40 (138, default second hit at 220FF8). */
    const int twin=registered_arena_boss_owner(s,p)&&!p[0x2f7]&&p[0x17c3]<=1&&
        !gh_enemy_timers_held_weapon(&enemy->timers)&&!gh_enemy_timers_room_weapon(&enemy->timers);
    const int boss=twin&&dependency==0x214;
    const int north=r100_west_em00_patrol(work,p)&&!p[0x2f7];
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room)&&!p[0x2f7];
    const int registered_default=(registered_unarmed16_owner(s,p)&&
        (half(p+0x2f4)==0x1600||(s->substate67_stage>=5&&s->substate67_stage<=32)))||
        (dependency==0x200&&registered_em00_deflect_combo(s,p));
    if((!registered_default&&!r104&&!twin&&!r101_gate_exchanged_enemy(work,p)&&!r105_exchanged_enemy(work,p)&&
        !r102_east_em27(work,p)&&!west_6c4&&!north&&!r101_arena_em27(work,p))||word(p+0x6ec)||
       gh_enemy_timers_weapon_kind(&enemy->timers)||p[0x2f6]>1)
        return stop(s,0x21fd50,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        for(unsigned i=1;i<5;++i){
            const gh_hitarea_object *give=&enemy->hitareas.units[i];
            const gh_title_player_view *hit=NULL;
            if(!enemy->hitareas.created[i]||
               (!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
                return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
                p[0x1864]=1;
                break;
            }
        }
        if(p[0x2f6])s->substate67_stage=TRACK;
        else{
            p[0x1864]=0;
            put(p+0x604,0);
            put(p+0x5f4,1);
            put(p+0x5f0,r104?70:50);
            stamp19_attack_parameters(p,r104?30:5,0,0x3d);
            put(p+0x1888,r104?40:10);
            put(p+0x188c,(r104||west_6c4)?0x3e:0x37);
            if(r104){
                const unsigned heat=heat_category(s);
                uint32_t draw=0;
                if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
                if(heat>1&&gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                /* Original dep0250 selects 19C0 on bit one, otherwise 19C4. */
                s->substate67_phase=(draw&1u)?4:8;
                put(p+0x187c,1);
                put_half(p+0x1880,0x28);
                put(p+0x1890,1);
                put_half(p+0x1894,0x28);
            }
            if(boss){
                put(p+0x1890,0);
                put_half(p+0x1894,0xf6);
            }
            put(p+0x5fc,0);
            s->substate67_stage=MOTION;
        }
    }
    if(s->substate67_stage==MOTION){
        const gh_object_view *resource=&enemy->entry.resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const unsigned heat=heat_category(s);
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            const size_t row=r104?0x19bc:boss?0x1b24:west_6c4?0x6c4:0x138;
            const size_t sequence=row+(r104?s->substate67_phase:heat==5?8:4);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+12||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x21ff40,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+sequence),
                /* The shared221718 call's raw t1=0 requires C1. */
                0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x600,word(p+0x104));
        p[0x2f6]=1;
        s->substate67_stage=TRACK;
    }
    if(s->substate67_stage==TRACK){
        const uint32_t remaining=word(p+0x5f0);
        const float turn_delay=number(word(p+0x604));
        const float rate=number(word(p+0x5a8));
        if(!isfinite(turn_delay)||!isfinite(rate))
            return stop(s,0x221758,GH_ACTOR_MOTION_UNSUPPORTED);
        if(remaining||turn_delay>0){
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x221758,GH_ACTOR_MOTION_CALLEE);
            if(turn_delay>0){
                put(p+0x16d0,word(p+0x16d0)|0x800000u);
                put(p+0x604,bits(sub(turn_delay,rate)));
            }
            if(remaining){
                float from[3],to[3],turn;
                const float tracking_yaw=number(word(p+0x600)),actor_yaw=number(word(p+0x104));
                put(p+0x5f0,remaining-1);
                if(!position(actor,from)||!position(s->player,to)||
                   gh_player_target_angle_002da038(s->elf,s->elf_bytes,from,to,
                    tracking_yaw,mul(rate,number(0x3dc90fdb)),&turn,&pc)){
                    (void)fesetenv(&env);
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                }
                float next_tracking=add(tracking_yaw,turn),next_actor=add(actor_yaw,turn);
                if(gh_id_angle_reference_001f7d48(next_tracking,&next_tracking)||
                   gh_id_angle_reference_001f7d48(next_actor,&next_actor)){
                    (void)fesetenv(&env);
                    return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
                }
                put(p+0x600,bits(next_tracking));
                put(p+0x104,bits(next_actor));
            }
            if(fesetenv(&env))return stop(s,0x221758,GH_ACTOR_MOTION_CALLEE);
        }
        s->substate67_stage=STEP;
    }
    if(s->substate67_stage==STEP){
        int ended=0;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state71_exit=(uint8_t)ended;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=FINISH;
    }
    if(s->substate67_stage==FINISH){
        if(s->state71_exit){
            gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
            if(status)return status;
        }else{
            if(word(p+0x5f4)){
                gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
                if(status)return status;
            }
            s->substate67_stage=FOLLOWUP;
        }
        if(s->state71_exit)s->substate67_stage=5;
    }
    if(s->substate67_stage==FOLLOWUP){
        const gh_actor_motion_status status=finish_attack_followup(s,p,
            west_em03||counter_combo||r104||north||twin||registered_default);
        if(status)return status;
    }
    return advance_state0_tail(s,p);
}

gh_actor_motion_status gh_enemy_boss_pair_thrust_0022fae0(gh_game_mt *mt,unsigned variant,int *thrust)
{
    if(!thrust||variant>1||(variant&&!mt))return GH_ACTOR_MOTION_ARGUMENT;
    int selected=1;
    if(variant){
        uint32_t draw;
        if(gh_game_mt_next_0030f348(mt,&draw))return GH_ACTOR_MOTION_ARGUMENT;
        selected=number(gh_frame_unit_bits_0030f518_word(draw))>=0.75f;
    }
    *thrust=selected;
    return GH_ACTOR_MOTION_OK;
}

/* Original EM14/EM15 paired lunge, selected by rear evade at range. */
static gh_actor_motion_status advance_boss_paired_attack_0022fae0(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=201, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, GIVE };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->entry.b.work;
    gh_game_init_state *init=enemy->entry.b.init;
    uint32_t pc=0;
    if(!r103_arena_boss(&enemy->entry)||p[0x2f7]>1||p[0x2f6]>1||word(p+0x6ec))
        return stop(s,0x22fae0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        for(unsigned i=1;i<5;++i){
            const gh_hitarea_object *give=&enemy->hitareas.units[i];
            const gh_title_player_view *hit=NULL;
            if(!enemy->hitareas.created[i]||(!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
                return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
                p[0x1864]=1;
                break;
            }
        }
        if(p[0x2f6])s->substate67_stage=TURN;
        else{
            const unsigned rank=heat_category(s);
            const gh_object_view *resource=&enemy->entry.resource;
            if(!rank||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0x1b4c||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x230ce0,GH_ACTOR_MOTION_BOUNDS);
            int thrust;
            if(gh_enemy_boss_pair_thrust_0022fae0(&init->random,p[0x2f7],&thrust))
                return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
            const unsigned row=thrust?0x1b40:rank==5?0x1b30:0x1b38;
            s->reaction_resource_offset=(uint16_t)row;
            s->substate67_phase=(uint8_t)(thrust&&rank==5?8:4);
            const unsigned wait=thrust?20:25;
            static const unsigned percent[]={0,75,80,90,90,100};
            put(p+0x5f0,wait*percent[rank]/100);
            stamp19_attack_parameters(p,20,thrust?12:2,0x3e);
            put(p+0x604,0);
            p[0x1864]=0;
            s->substate67_stage=BIND;
        }
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const uint8_t *row=enemy->entry.resource.bytes+s->reaction_resource_offset;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(row),word(row+s->substate67_phase),0,3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5fc,0);
        put(p+0x600,word(p+0x104));
        p[0x2f6]=1;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const uint32_t remaining=word(p+0x5f0);
        const float delay=number(word(p+0x604)),rate=number(word(p+0x5a8));
        fenv_t env;
        if(!isfinite(delay)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x230dcc,GH_ACTOR_MOTION_UNSUPPORTED);
        if(delay>0){
            put(p+0x16d0,word(p+0x16d0)|0x800000u);
            put(p+0x604,bits(sub(delay,rate)));
        }
        if(remaining){
            float a[3],b[3],turn;
            const float tracking=number(word(p+0x600)),yaw=number(word(p+0x104));
            if(!position(actor,a)||!position(s->player,b)||gh_player_target_angle_002da038(
               s->elf,s->elf_bytes,a,b,tracking,mul(rate,0.19634955f),&turn,&pc)){
                (void)fesetenv(&env);
                return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            float next_tracking,next_yaw;
            if(gh_id_angle_reference_001f7d48(add(tracking,turn),&next_tracking)||
               gh_id_angle_reference_001f7d48(add(yaw,turn),&next_yaw)){
                (void)fesetenv(&env);
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            put(p+0x600,bits(next_tracking));put(p+0x104,bits(next_yaw));
            put(p+0x5f0,remaining-1);
        }
        if(fesetenv(&env))return stop(s,0x230dcc,GH_ACTOR_MOTION_CALLEE);
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        if(!p[0x1864]){
            gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
        }
        if(half(p+0x3ac)&3u)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status advance_armed_attack(gh_enemy202_move *s,uint8_t *p)
{
    enum { ARMED_MOTION=180, ARMED_EFFECT, ARMED_TRACK, ARMED_STEP,
        ARMED_ROTATION, ARMED_TRANSLATION, ARMED_FINISH, ARMED_FOLLOWUP };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    const int combination=s->pending_ai_pc==0x21fd50;
    const unsigned phase=p[0x2f6];
    /* 2337CC tests the attached object's kind. Both MD0 placements
     * reach 23387C for 363. Keep the completed, mirrored pair on resume. */
    const int exchanged=!combination&&s->pending_ai_pc==0x233738&&
        half(p+0x2f4)==0x4700&&r102_armed_em27(enemy,p)&&registered_motion(&s->runtime);
    if(exchanged&&phase==1&&(!completed_registered_motion_call(s,0,3,p[0x17c3]?2:0)||
       (!bound_recovery_row(s,0x474)&&!bound_recovery_row(s,0x4a4))))
        return stop(s,0x233c90,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r102=!combination&&(r102_armed_em00(enemy,p)||exchanged);
    const int r101=enemy->b.entry.work->room==0x101&&word(p+0x564)==0x203&&
        half(p+0x640)==13&&!p[0x1650];
    const unsigned equipped=registered_em02_equipped_owner(s,p)&&equipped_resource_matches(s)?
        gh_enemy_timers_weapon_kind(&enemy->timers):0;
    const gh_title_player_view *weapon=NULL;
    const gh_actor_model *weapon_model=NULL;
    if(r102){
        const gh_om_object *held=gh_enemy_timers_room_weapon(&enemy->timers);
        if(held&&held->runtime_kind==0x363){
            weapon=&held->view;
            weapon_model=&held->initialization->model;
        }
    }else if(r101||equipped){
        const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
        if(held&&held->weapon&&held->weapon->kind==(r101?0x361:equipped)){
            weapon=&held->weapon->object.view;
            weapon_model=&held->model;
        }
    }
    if(!weapon||word(p+0x6ec)||p[0x2f7]||(combination?(phase==1||phase>7):phase>1))
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        if(combination&&!phase)p[0x2f6]=2;
        for(unsigned i=1;i<5;i++){
            const gh_hitarea_object *give=&enemy->hitareas.units[i];
            const gh_title_player_view *hit=NULL;
            if(!enemy->hitareas.created[i]||
               (!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
                return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
                p[0x1864]=1;
                break;
            }
        }
        if(combination&&p[0x2f6]==2){
            p[0x1864]=0;
            put(p+0x604,0);
            put(p+0x5f4,1);
            /* 221D7C, 221E10, 221E94 select by the attached object's kind. */
            const uint16_t cue=equipped==0x362?0x112:equipped==0x363?0x11d:0x111;
            put(p+0x1870,0x13);put(p+0x1874,20);put(p+0x1878,0x3a);
            put(p+0x187c,0);put_half(p+0x1880,cue);
            put(p+0x1884,0x12);put(p+0x1888,40);put(p+0x188c,0x3b);
            put(p+0x1890,0);put_half(p+0x1894,cue);
            put(p+0x5fc,0);
            s->reaction_resource_offset=0x4c0;
            s->substate67_stage=ARMED_MOTION;
        }else if(combination&&p[0x2f6]==4){
            s->reaction_resource_offset=0x4cc;
            s->substate67_stage=ARMED_MOTION;
        }else if(combination&&p[0x2f6]==6){
            s->reaction_resource_offset=0x4e0;
            s->substate67_stage=ARMED_MOTION;
        }else if(p[0x2f6])s->substate67_stage=ARMED_TRACK;
        else{
            p[0x1864]=0;
            put(p+0x5f0,20);
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            s->reaction_resource_offset=(draw&1u)?0x4a4:0x474;
            s->substate67_stage=ARMED_MOTION;
        }
    }
    if(s->substate67_stage==ARMED_MOTION){
        const gh_object_view *resource=&enemy->entry.resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        const size_t row=s->reaction_resource_offset;
        if(!call->active){
            const unsigned heat=heat_category(s);
            if(combination&&!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            /* 22276C/222814/22284C use 4E8 for 362 at both levels. */
            const size_t seq=row+((row==0x4c0&&heat==5)||(row==0x4e0&&equipped==0x362)?8:4);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<seq+4||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,combination?0x221f04:0x23380c,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+seq),
                /* 233824, 2338DC and 233A80 also pass t1=0. */
                0,(row==0x4cc||row==0x4e0)?2:combination?5:3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(row==0x4c0){
            put(p+0x600,word(p+0x104));
            p[0x2f6]=3;
            s->substate67_stage=ARMED_TRACK;
        }else if(row==0x4cc||row==0x4e0)s->substate67_stage=ARMED_EFFECT;
        else{
            put(p+0x5f0,20);
            for(unsigned offset=0x1870;offset<=0x1884;offset+=0x14){
                put(p+offset,0x12);
                put(p+offset+4,row==0x474?60:40);
                put(p+offset+8,row==0x474?0x3b:0x3a);
                put(p+offset+12,0);
                put_half(p+offset+16,equipped==0x362?0x141:(equipped||r102)?0x142:0x140);
            }
            s->substate67_stage=ARMED_EFFECT;
        }
    }
    if(s->substate67_stage==ARMED_EFFECT){
        gh_effect_create_bindings bindings=s->impact_bindings;
        if(!bindings.storage.effects||bindings.work!=enemy->entry.b.work||
           bindings.random!=&enemy->entry.b.init->random)
            return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
        bindings.model=weapon_model;
        gh_effect_create_call *effect=&s->death_effect_create;
        const unsigned heat=heat_category(s);
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!effect->active){
            const int sweep=s->reaction_resource_offset==0x474;
            const uint32_t index=combination?
                (s->reaction_resource_offset==0x4e0?(heat==5?0x82:0x7d):(heat==5?0x81:0x7c)):
                heat==5?(sweep?0x80:0x7f):(sweep?0x7b:0x7a);
            put(p+0x574,2);
            put_half(p+0x570,0);
            if(gh_effect_create_r101_weapon_002a8608(effect,weapon,
                &enemy->entry.object.view,index,word(p+0x114)))
                return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(gh_game_effect_create_00306528(effect,&bindings)||!effect->complete)
            return stop(s,effect->frontier?effect->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        if(combination&&s->reaction_resource_offset==0x4e0){
            put(p+0x5f0,10);
            p[0x1864]=0;
        }else if(combination){
            unsigned repetitions=1;
            if(heat>=3){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                repetitions+=draw&1u;
            }
            put_half(p+0x568,(uint16_t)repetitions);
        }else{
            static const uint8_t tracking_ticks[]={0,15,16,18,18,20};
            put(p+0x5f0,tracking_ticks[heat]);
            put(p+0x5fc,0);
        }
        ++p[0x2f6];
        s->substate67_stage=ARMED_TRACK;
    }
    if(s->substate67_stage==ARMED_TRACK){
        const uint32_t tracking=word(p+0x5f0);
        const int final_combination=combination&&p[0x2f6]==7;
        if(combination&&!final_combination&&word(p+0x604))
            return stop(s,0x221f9c,GH_ACTOR_MOTION_UNSUPPORTED);
        if((combination&&!final_combination)||tracking){
            float from[3],to[3],turn;
            const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
            const float frame_rate=number(word((const uint8_t *)enemy->entry.b.work+0x55c));
            fenv_t env;
            if(!position(&enemy->entry.object.view,from)||!position(s->player,to)||
               !isfinite(rate)||!isfinite(frame_rate)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float previous=combination?number(word(p+0x600)):yaw;
            const float cap=combination?mul(rate,number(0x3dc90fdb)):
                mul(mul(rate,number(0x3e490fdb)),frame_rate);
            const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                from,to,previous,cap,&turn,&pc);
            float next=status?0:add(yaw,turn),track=status?0:add(previous,turn);
            if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next,&next)||
               (combination&&gh_id_angle_reference_001f7d48(track,&track)))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            if(combination)put(p+0x600,bits(track));
            if(!combination||final_combination)put(p+0x5f0,tracking-1);
            put(p+0x104,bits(next));
        }
        s->substate67_stage=ARMED_STEP;
    }
    if(s->substate67_stage==ARMED_STEP){
        int ended;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        motion->sequence_held_weapon=weapon;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        motion->sequence_held_weapon=NULL;
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state71_exit=(uint8_t)ended;
        s->substate67_stage=ARMED_ROTATION;
    }
    if(s->substate67_stage==ARMED_ROTATION){
        if(combination&&p[0x2f6]!=7&&s->state71_exit){
            const uint8_t *manager=enemy->entry.b.init->enemies;
            const int no_followup=manager[0x53d]||manager[0x53c];
            if(p[0x2f6]==3)p[0x2f6]=(uint8_t)(no_followup?6:4);
            else{
                const uint16_t repetitions=(uint16_t)(half(p+0x568)-1u);
                put_half(p+0x568,repetitions);
                if((int16_t)repetitions<1||number(word(p+0x618))>16.0f||p[0x1864]||no_followup)
                    p[0x2f6]=6;
            }
            if(p[0x2f6]==6&&phase==3&&no_followup)s->substate67_stage=ARMED_FINISH;
        }
        if(s->substate67_stage==ARMED_ROTATION&&gh_player_root_rotation_0014f9f0(&enemy->entry.object.view,enemy->entry.b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(s->substate67_stage==ARMED_ROTATION)s->substate67_stage=ARMED_TRANSLATION;
    }
    if(s->substate67_stage==ARMED_TRANSLATION){
        if(gh_player_root_translation_0014f928(&enemy->entry.object.view,enemy->entry.b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ARMED_FINISH;
    }
    if(s->substate67_stage==ARMED_FINISH){
        if(s->state71_exit&&(!combination||p[0x2f6]==7)){
            gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
            if(status)return status;
            s->substate67_stage=5;
        }else{
            if(combination&&p[0x2f6]==7&&p[0x1864])put(p+0x5f4,0);
            if(!combination||word(p+0x5f4)){
                gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
                if(status)return status;
            }
            s->substate67_stage=ARMED_FOLLOWUP;
        }
    }
    if(s->substate67_stage==ARMED_FOLLOWUP){
        const gh_actor_motion_status status=finish_attack_followup(s,p,1);
        if(status)return status;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status choose_after_knockdown_00274fe8(gh_enemy202_move *,uint8_t *);

static gh_actor_motion_status advance_em0a_slide_002236e8(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=201, TURN, SAMPLE, RECOVER, ROTATE, TRANSLATE, CHECK_WALL, BODY, GIVE, TURN_APPLY };
    gh_enemy_actor *enemy=s->enemy;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_boot_work *work=enemy->entry.b.work;
    gh_game_init_state *init=enemy->b.entry.init;
    uint32_t pc=0;
    const int bound_owner=em0a_slide_motion_owner(s,p);
    const unsigned cursor=s->substate67_stage;
    const unsigned tail_row=s->substate67_phase==5?0x9a0u:0x9a8u;
    const int recovery_tail=bound_owner&&(s->substate67_phase==5||s->substate67_phase==7)&&
        ((cursor>=5&&cursor<=38)||cursor==ROTATE||cursor==TRANSLATE||cursor==GIVE)&&
        (half(p+0x2f4)==0x0d01||half(p+0x2f4)==0x1401)&&!p[0x2f6]&&!p[0x2f7]&&
        motion->bound&&motion->complete&&motion->sequence_valid&&
        motion->motion.offset==word(enemy->entry.resource.bytes+tail_row)&&
        motion->sequence_offset==word(enemy->entry.resource.bytes+tail_row+4);
    if((!r103_arena_em0a(&enemy->entry)&&!bound_owner)||
       (bound_owner&&half(p+0x2f4)!=0x1900&&!recovery_tail)||p[0x2f6]>7||p[0x2f7]||p[0x17c3])
        return stop(s,0x2236e8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        for(unsigned i=1;i<5;++i){
            const gh_hitarea_object *give=&enemy->hitareas.units[i];
            const gh_title_player_view *hit=NULL;
            if(!enemy->hitareas.created[i]||
               (!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
                return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
                p[0x1864]=1;
                break;
            }
        }
        s->substate67_phase=p[0x2f6];
        s->substate67_stage=(p[0x2f6]&1u)?(p[0x2f6]==1?TURN:SAMPLE):BIND;
    }
    if(s->substate67_stage==BIND){
        const unsigned phase=p[0x2f6];
        const unsigned rank=heat_category(s);
        if(!rank||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_object_view *res=&enemy->entry.resource;
        static const uint16_t rows[]={0x98c,0x998,0x9a0,0x9a8};
        const unsigned row=rows[phase/2],sequence=row+(!phase&&rank>1?8:4);
        if(!res->bytes||!res->file_extent_known||res->file_extent>res->size||
           res->file_extent<sequence+4)
            return stop(s,0x2236e8,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(!phase){
                p[0x1864]=0;
                stamp19_attack_parameters(p,40,10,0x41);
                for(unsigned offset=0x1870;offset<=0x1884;offset+=0x14){
                    put(p+offset+12,0);
                    put_half(p+offset+16,0xf5);
                }
                put(p+0x5c0,0);put(p+0x5c4,0);
                put(p+0x5c8,rank==5?0x3f800000u:rank==1?0x3f000000u:0x3f400000u);
                put(p+0x5cc,0x3f800000u);
                static const uint16_t turns[]={30,35,40,40,999};
                put(p+0x5f0,turns[rank-1]);
            }
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(res->bytes+row),word(res->bytes+sequence),
                0,phase?2:10,0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!phase)put(p+0x5fc,0);
        else if(phase==2){
            put(p+0x5f0,4);put(p+0x5f4,0);
            for(unsigned offset=0x5d0;offset<=0x5d8;offset+=4)put(p+offset,0x47c34ff3u);
        }else put(p+0x5f0,5);
        s->substate67_phase=++p[0x2f6];
        s->substate67_stage=phase?SAMPLE:TURN;
    }
    if(s->substate67_stage==TURN||s->substate67_stage==TURN_APPLY){
        const int already_counted=s->substate67_stage==TURN_APPLY;
        const uint32_t turns=word(p+0x5f0);
        if(turns||already_counted){
            /* 223A7C stores the countdown before SetTgtTurn. Keep that
             * prefix if the target-angle service pauses. */
            if(bound_owner&&!already_counted){put(p+0x5f0,turns-1);s->substate67_stage=TURN_APPLY;}
            float from[3],to[3],delta;
            const float rate=number(word(p+0x5a8)),yaw=number(word(p+0x104));
            if(!position(actor,from)||!position(s->player,to)||!isfinite(rate)||
               gh_player_target_angle_002da038(s->elf,s->elf_bytes,from,to,yaw,
                  mul(rate,number(0x3e490fdb)),&delta,&pc))
                return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            float next=add(yaw,delta);
            if(gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(next));if(!bound_owner)put(p+0x5f0,turns-1);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        const unsigned phase=s->substate67_phase;
        s->substate67_stage=ROTATE;
        if(phase==1&&ended)p[0x2f6]=2;
        if(phase==3){
            if(ended){
                const uint32_t remaining=word(p+0x5f0)-1u;
                put(p+0x5f0,remaining);
                if((int32_t)remaining<1)p[0x2f6]=4;
            }
            const float rate=number(word(p+0x5a8));
            if(!isfinite(rate))return stop(s,0x223be8,GH_ACTOR_MOTION_UNSUPPORTED);
            for(unsigned i=0;i<3;++i)put(p+0x330+4*i,bits(mul(number(word(p+0x5c0+4*i)),rate)));
        }
        if(phase==5){
            if(ended)s->substate67_stage=RECOVER;
            else {
                const gh_title_player_view *hit=NULL;
                if(gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[1],&hit))
                    return stop(s,0x223d4c,GH_ACTOR_MOTION_UNSUPPORTED);
                if(hit)p[0x2f6]=6;
                put(p+0x5c8,bits(mul(number(word(p+0x5c8)),0.95f)));
                memcpy(p+0x330,p+0x5c0,12);
            }
        }
        if(phase==7&&(ended||((half(p+0x3ac)&0x10u)&&heat_category(s)>1)))
            s->substate67_stage=RECOVER;
    }
    if(s->substate67_stage==RECOVER){
        gh_actor_motion_status status=choose_after_knockdown_00274fe8(s,p);
        if(status)return status;
        if(s->substate67_phase==5){
            s->substate67_stage=5;
            return advance_state0_tail(s,p);
        }
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=s->substate67_phase==3?CHECK_WALL:GIVE;
    }
    if(s->substate67_stage==CHECK_WALL){
        const gh_title_player_view *hit_actor=NULL;
        if(gh_hitarea_object_last_hit_actor(&enemy->hitareas.units[1],&hit_actor))
            return stop(s,0x223c38,GH_ACTOR_MOTION_UNSUPPORTED);
        float from[3],sine,cosine;
        if(!position(actor,from)||gh_sdk_rotation_sincos_reference_0030a5d0(
            number(word(p+0x104)),&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x275888,GH_ACTOR_MOTION_UNSUPPORTED);
        const float height=add(from[1],0.5f);
        gh_scene_ray_request ray={.mask=1,.flags=0x124,.segmented=1,
          .from={from[0],height,from[2],1},
          .to={add(from[0],mul(2,sine)),height,add(from[2],mul(2,cosine)),1}};
        int wall;
        if(!enemy->b.actors||gh_scene_ray_query_00131e10(enemy->b.actors,&ray,&wall,&pc))
            return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
        if(hit_actor||p[0x1864]||init->enemies[0x53d]||init->enemies[0x53c]||wall)
            p[0x2f6]=6;
        s->substate67_stage=BODY;
    }
    if(s->substate67_stage==BODY){
        const gh_actor_motion_status status=body_give_00262750(s,p,1);
        if(status)return status;
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        const gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
        if(status)return status;
        if(half(p+0x3ac)&3u){
            put(p+0x16f8,10);put(p+0x5fc,1);
            put(p+0x16d0,word(p+0x16d0)|0x1000u);
        }
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* 2705D8 handles recorded EM20 contact before the ordinary distance gate. */
static gh_actor_motion_status choose_devil_002705d8(gh_enemy202_move *s,uint8_t *p)
{
    gh_game_init_state *init=s->runtime.entry->b.init;
    const float escape=number(word(p+0x16c0)),override=number(word(p+0x1734));
    const float distance=number(word(p+0x618)),rate=number(word(p+0x5a8));
    const float angle=number(word(p+0x760));
    if(word(p+0x738))return stop(s,0x1d0408,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!isfinite(escape)||!isfinite(override)||!isfinite(distance)||!isfinite(rate)||!isfinite(angle))
        return stop(s,0x2705d8,GH_ACTOR_MOTION_UNSUPPORTED);
    unsigned next=0,variant=0;
    if(escape>0)next=0x13;
    else if(override>0)next=0x89;
    else{
        const unsigned heat=heat_category(s);
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(p[0x1864]){
            if(heat>=3){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw&1u)p[0x1864]=0;
            }
            if(word(p+0x16ec)||angle>1.5707964f)p[0x1864]=0;
        }
        if(p[0x1864]){next=0x6b;p[0x1864]=0;}
        else if(distance<9.0f){
            if(init->heat[0x10]||rate<1.0f)next=0x6b;
            else if(heat>=3){next=0x12;variant=1;}
        }
    }
    enemy_decision(p,0,(uint8_t)next,(uint8_t)variant);
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_devil_wake_00212c08(gh_enemy202_move *s)
{
    enum { ENTER, BIND, SAMPLE, CHOOSE, ROTATE, TRANSLATE, DONE };
    if(!s)return GH_ACTOR_MOTION_ARGUMENT;
    gh_enemy_entry *entry=s->runtime.entry;
    const gh_enemy_actor_bindings *bindings=s->runtime.bindings;
    gh_actor_motion *motion=s->runtime.motion;
    if(s->enemy||!bindings||!bindings->canonical_rate||
       !gh_enemy_entry_has_registered_transform_resource(entry)||!registered_motion(&s->runtime))
        return stop(s,0x212c08,GH_ACTOR_MOTION_UNSUPPORTED);
    uint8_t *p=entry->object.view.bytes;
    const gh_object_view *resource=&entry->resource;
    if(entry->request.flags||word(p+0x1644)||entry->request.appearance||p[0x1650]||
       entry->request.entry_number!=0xff||entry->request.dependency_flags||
       motion->b.borrowed_resource_owner||motion->b.borrowed_resource_entry||
       motion->b.borrowed_resource_pools||motion->b.borrowed_resource_handle||
       motion->b.resource_bytes!=resource->file_extent||motion->b.model->motion_owner!=motion||
       resource->file_extent<0x1d10)
        return stop(s,0x212c08,GH_ACTOR_MOTION_UNSUPPORTED);
    const uint32_t mtb=word(resource->bytes+0x1d08),seq=word(resource->bytes+0x1d0c);
    if(s->devil_wake_stage>DONE||
       (s->devil_wake_stage<=SAMPLE&&(half(p+0x2f4)!=0x0400||p[0x2f6]>1)))
        return stop(s,0x212c08,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->devil_wake_stage==ENTER){
        if(!p[0x2f6])s->substate67_motion.flags=p[0x17c3]?2:0; /* 276468 precedes 2A8578. */
        s->devil_wake_stage=p[0x2f6]?SAMPLE:BIND;
    }
    if(s->devil_wake_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(p[0x2f6])return stop(s,0x212c08,GH_ACTOR_MOTION_BUSY);
        if(!call->active){
            gh_actor_motion_bindings b=motion->b;
            b.effect=bindings->effect;
            b.context=bindings->effect_context;
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&b,mtb,seq,0,3,call->flags,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        ++p[0x2f6];
        s->devil_wake_stage=SAMPLE;
    }
    uint32_t pc=0;
    if(s->devil_wake_stage==SAMPLE){
        const gh_actor_motion_invocation *call=&motion->original_call;
        if(p[0x2f6]!=1||!call->complete||!call->release_previous||call->model!=motion->b.model||
           call->work!=entry->b.work||call->flags!=motion->flags||
           call->resource!=resource->bytes||call->resource_bytes!=resource->file_extent||
           call->motion_offset!=mtb||call->candidate_offset!=seq||call->start_frame_bits||
           call->blend_frames!=3||motion->motion.offset!=mtb||motion->sequence_offset!=seq)
            return stop(s,0x212c08,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended=0;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->devil_wake_stage=ended?CHOOSE:ROTATE;
    }
    if(s->devil_wake_stage==CHOOSE){
        /* 274F50 only handles 21C; startHitUnitAim excludes 220. The
         * 274150 scene probe has a separate contract in rooms 200/204. */
        const unsigned room=entry->b.work->room;
        if((room==0x200||room==0x204)&&!word(p+0x738)&&!(number(word(p+0x16c0))>0))
            return stop(s,0x274150,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=choose_devil_002705d8(s,p);
        if(status)return status;
        s->devil_wake_stage=ROTATE;
    }
    if(s->devil_wake_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(&entry->object.view,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->devil_wake_stage=TRANSLATE;
    }
    if(s->devil_wake_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(&entry->object.view,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->devil_wake_stage=DONE;
    }
    s->frontier=0;
    return GH_ACTOR_MOTION_OK;
}

/* 4371E4/E8 ->21A654; 437350 alternate table distinguishes 227/228.
 * Work on borrowed stream snapshots: a missing 31CEF8 binding leaves both
 * streams and the caller result unchanged, so repairing it cannot redraw MT. */
gh_actor_motion_status gh_enemy_attack_select_0021a654(gh_game_mt *mt,gh_frame_random *frame,
    uint32_t dependency,unsigned heat,unsigned rank,uint32_t distance_bits,
    gh_enemy_attack_selection *out,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(!mt||!out||mt->index>625||(dependency!=0x227&&dependency!=0x228)||
       heat<1||heat>5||!isfinite(number(distance_bits))){
        *frontier=0x21a654;return GH_ACTOR_MOTION_ARGUMENT;
    }
    gh_game_mt next=*mt;
    gh_frame_random byte_stream=frame?*frame:(gh_frame_random){0};
    gh_enemy_attack_selection result={.power=20,.kind=0x37,.tracking=15,.speed_bits=0x3f800000};
    uint32_t draw;
    if(gh_game_mt_next_0030f348(&next,&draw))return GH_ACTOR_MOTION_ARGUMENT;
    if(heat==1)result.row=draw&1u?0x1ac:0x150;
    else if(draw%3u==0){result.row=0x12c;result.power=15;}
    else result.row=draw%3u==1?0x150:0x1ac;
    if(gh_game_mt_next_0030f348(&next,&draw))return GH_ACTOR_MOTION_ARGUMENT;
    int used_byte_stream=0;
    if(draw&1u){
        result.tracking=30;
        if(dependency==0x227){
            if(rank>=5){result.row=0x21c;result.power=20;}
        }else{
            /* 21A908 selects 22C even below rank5. */
            result.row=0x22c;result.power=20;
            if(rank>=5){
                uint8_t byte;
                if(!frame||gh_frame_random_byte_0031cef8(&byte_stream,&byte)){
                    *frontier=0x31cef8;return GH_ACTOR_MOTION_ARGUMENT;
                }
                used_byte_stream=1;
                if(byte&1u){
                    if(gh_game_mt_next_0030f348(&next,&draw))return GH_ACTOR_MOTION_ARGUMENT;
                    result.row=draw&1u?0x21c:0x1fc;
                    result.shape=draw&1u?0:7;
                }
            }
        }
    }
    const float distance=number(distance_bits);
    if(distance>number(0x4038f5c3)){
        result.row=0x144;result.power=20;result.shape=1;
    }
    if(distance>4.0f){
        if(gh_game_mt_next_0030f348(&next,&draw))return GH_ACTOR_MOTION_ARGUMENT;
        result.row=draw&1u?0x18c:0x19c;
        result.timed=!(draw&1u);result.power=result.timed?15:20;result.shape=0;
        /* 21AC98 skips both long-range draws at distances <= 4. */
        if(dependency==0x227){
            if(gh_game_mt_next_0030f348(&next,&draw))return GH_ACTOR_MOTION_ARGUMENT;
            if(draw&1u){
                result.row=0x6b8;result.power=40;result.shape=0;
                result.kind=0x3f;result.tracking=50;result.speed_bits=0x40000000;
            }
        }
    }
    *mt=next;if(used_byte_stream)*frame=byte_stream;
    *out=result;return GH_ACTOR_MOTION_OK;
}

/* Original dependency 020C dispatch 437178 -> 21DA24. Unlike the
 * default family, exactly one draw selects the two EM0C rows. */
gh_actor_motion_status gh_enemy_em0c_attack_select_0021da24(gh_game_mt *mt,
    gh_enemy_attack_selection *out,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(!mt||!out||mt->index>625){*frontier=0x21da24;return GH_ACTOR_MOTION_ARGUMENT;}
    gh_game_mt next=*mt;uint32_t draw;
    if(gh_game_mt_next_0030f348(&next,&draw)){*frontier=0x31cfe0;return GH_ACTOR_MOTION_CALLEE;}
    const int alternate=draw&1u;
    *out=(gh_enemy_attack_selection){.row=alternate?0x1f00:0x1ef0,
        .power=alternate?10:20,.shape=0,.kind=alternate?0x3d:0x37,
        .tracking=alternate?50:20,.timed=(uint8_t)alternate,.speed_bits=0x3f800000u};
    *mt=next;return GH_ACTOR_MOTION_OK;
}
/* Original 437584 -> 21FA24 timed Give rewrite, before 260B30. */
gh_actor_motion_status gh_enemy_em0c_attack_parameters_0021fa24(gh_enemy_entry *entry,
    unsigned hit_flags)
{
    if(!entry)return GH_ACTOR_MOTION_ARGUMENT;
    if(!gh_enemy_entry_model_is_r200(&entry->initialize.model.model)||
       entry->request.dependency_kind!=0x20c||entry->request.entry_number!=12||
       word(entry->object.view.bytes+0x564)!=0x20c)return GH_ACTOR_MOTION_UNSUPPORTED;
    uint8_t *p=entry->object.view.bytes;
    const int second=hit_flags&2u;
    stamp19_attack_parameters(p,second?20:10,0,second?0x3e:0x3d);
    for(unsigned offset=0x1870;offset<=0x1884;offset+=0x14){
        put(p+offset+12,second?0:UINT32_MAX);put_half(p+offset+16,second?0xf0:0);
    }
    return GH_ACTOR_MOTION_OK;
}

/* 21A654 captures either the normal or high-heat sequence. 26EC60 can
 * replace the action without changing that pair or its 21F658 receipt. */
static int bound_attack_pair(const gh_enemy202_move *s,const uint16_t *rows,size_t count)
{
    const gh_actor_motion *motion=s->runtime.motion;
    const gh_object_view *resource=&s->runtime.entry->resource;
    const size_t candidate=motion->sequence_offset;
    if(candidate!=SIZE_MAX&&(candidate>resource->file_extent||resource->file_extent-candidate<4))return 0;
    const int sequence=candidate!=SIZE_MAX&&!memcmp(resource->bytes+candidate,"SEQ\0",4);
    if(sequence!=motion->sequence_valid)return 0;
    for(size_t i=0;i<count;i++){
        const size_t row=rows[i];
        if(resource->file_extent>=row+12&&motion->motion.offset==word(resource->bytes+row)&&
           (candidate==word(resource->bytes+row+4)||candidate==word(resource->bytes+row+8)))return 1;
    }
    return 0;
}

static int bound_em00_attack_pair(const gh_enemy202_move *s)
{
    static const uint16_t rows[]={0x12c,0x144,0x150,0x18c,0x19c,0x1ac,0x21c};
    return bound_attack_pair(s,rows,sizeof(rows)/sizeof(rows[0]));
}

/* 437170 dispatches 20A to 21CD78. Its distance, angle and Heat
 * tests select from these eight MD2 pairs. A resumed attack keeps
 * the SEQ originally issued at 21F658 even if Heat changed. */
static int registered_unarmed_em0a_grab(const gh_enemy202_move *s,const uint8_t *p)
{
    static const uint16_t rows[]={0xc5c};
    /* 235D04 is shared by EM02 and the arena's own EM04 MD2.
     * Require the C5C receipt when 234D30 resumes after selection. */
    const gh_enemy_entry *entry=s->runtime.entry;
    const int arena=s->enemy&&entry==&s->enemy->entry&&entry->object.view.bytes==p&&
        entry->b.work&&entry->b.work->room==0x103&&entry->request.object_kind==0x204&&
        !s->enemy->timers.room_weapon_handle&&!s->enemy->timers.room_weapon_stage&&
        s->runtime.motion==&s->enemy->motion.motion&&positive_hp(p)&&!word(p+0x6ec)&&
        !gh_enemy_timers_held_weapon(&s->enemy->timers)&&!gh_enemy_timers_room_weapon(&s->enemy->timers)&&
        gh_effect_registered_em0a_charge_owner(&entry->initialize.model.model,&entry->object.view);
    if(s->pending_ai_pc!=0x234d30||(!arena&&!registered_em0a_locomotion_owner(s,p))||
       s->enemy->timers.room_weapon_factory||!registered_own_motion_resource(s))return 0;
    const int followup=(s->substate67_stage>=175&&s->substate67_stage<=180)||
        (s->substate67_stage>=5&&s->substate67_stage<=32);
    if(!followup){
        if(half(p+0x2f4)!=0x4b00||p[0x2f6]>1||p[0x2f7])return 0;
        if(!p[0x2f6])return 1;
    }
    const unsigned flags=s->runtime.motion->original_call.flags;
    return !(flags&~2u)&&completed_registered_motion_call(s,0,10,flags)&&bound_attack_pair(s,rows,1);
}

static const gh_md2_attack_track *bound_em0a_melee_track(const gh_enemy202_move *s)
{
    for(size_t i=0;i<sizeof(gh_md2_attacks)/sizeof(*gh_md2_attacks);i++)
        if(bound_attack_pair(s,&gh_md2_attacks[i].row,1))return &gh_md2_attacks[i];
    return NULL;
}

static int completed_md2_melee_sample(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    const gh_md2_attack_track *track=bound_em0a_melee_track(s);
    return track&&m->motion.frames==track->frames&&m->sequence_time>=0&&
        m->sequence_time<track->frames&&completed_interval_sample(m,p,track->intervals);
}

static int bound_em0a_melee_pair(const gh_enemy202_move *s)
{
    return bound_em0a_melee_track(s)!=NULL;
}

static int registered_unarmed_em0a_attack(const gh_enemy202_move *s,const uint8_t *p)
{
    if(p[0x2f6]>1||p[0x2f7]||!registered_em0a_locomotion_owner(s,p)||
       s->enemy->timers.room_weapon_factory||!registered_own_motion_resource(s))return 0;
    if(s->pending_ai_pc==0x231ac0||s->pending_ai_pc==0x232500){
        const int reverse=s->pending_ai_pc==0x231ac0;
        const uint16_t row=reverse?0x8fc:0x8f0;
        if(half(p+0x2f4)!=(reverse?0x4400:0x4500)||p[0x17c3]>1)return 0;
        if(!p[0x2f6])return 1;
        return registered_motion_invocation(s,0,reverse?3:10,2u*p[0x17c3],0,1)&&
            bound_attack_pair(s,&row,1);
    }
    if(s->pending_ai_pc!=0x21a538||half(p+0x2f4)!=0x1500)return 0;
    if(!p[0x2f6])return 1;
    const uint16_t flags=s->runtime.motion->original_call.flags;
    return !(flags&~2u)&&registered_motion_invocation(s,0,10,flags,0,1)&&
        bound_em0a_melee_pair(s);
}

/* 21FC4C checks the bit from the completed sample before calling
 * 262AA8 again. Use the sequence bound at 21F658, even if rank has
 * changed. Each pair retains its own interval track. */
static int registered_md2_followup_sample(const gh_enemy202_move *s,const uint8_t *p)
{
    /* 235D04 takes the same selector after a missed C5C grab.
     * Its timer check precedes the SEQ 10 window at frame 85. */
    if(s->pending_ai_pc==0x234d30&&s->substate67_stage==GRAB_FOLLOWUP_STAGE){
        const float timer=number(word(p+0x17cc));
        if(half(p+0x3ac)!=0x10||!isfinite(timer)||timer>0||p[0x17c3]>1||
           !registered_unarmed_em0a_grab(s,p)||!registered_em0a_locomotion_owner(s,p)||
           !completed_registered_motion_call(s,0,10,2u*p[0x17c3]))return 0;
        /* 2705D8 can clear the action before 235D04 reads the last SEQ sample. */
        const gh_actor_motion *m=s->runtime.motion;
        const unsigned action=word(p+0x2f4);
        if(action!=0x14b00&&(action||!s->state71_exit||!card_attack_ended(m,p,108,0x10)))return 0;
        return m->motion.frames==108&&m->sequence_time>=85&&m->sequence_time<108&&
            completed_interval_sample(m,p,4);
    }
    const int wide=s->pending_ai_pc==0x232500&&word(p+0x2f4)==0x14500;
    if((!wide&&(s->pending_ai_pc!=0x21a538||word(p+0x2f4)!=0x11500))||
       s->substate67_stage!=MELEE_FOLLOWUP_STAGE||!(half(p+0x3ac)&0x10u)||p[0x1864]||
       p[0x17c3]>1||!registered_unarmed_em0a_attack(s,p)||
       !completed_registered_motion_call(s,0,10,2u*p[0x17c3]))return 0;
    return completed_md2_melee_sample(s,p);
}

/* Original21A654 default selector for registered unarmed MD0. The phase1
 * caller only advances its captured bind; it does not reselect by live heat. */
static int registered_unarmed_em00_attack(const gh_enemy202_move *s,const uint8_t *p)
{
    if(s->pending_ai_pc!=0x21a538||!registered_unarmed_em00_choice_owner(s,p)||
       half(p+0x2f4)!=0x1500||p[0x2f6]>1||p[0x2f7])return 0;
    if(!p[0x2f6])return 1;
    const uint16_t flags=s->runtime.motion->original_call.flags;
    return !(flags&~2u)&&registered_motion_invocation(s,0,10,flags,0,1)&&bound_em00_attack_pair(s);
}

static int arena_unarmed_pair_owner(const gh_enemy202_move *s,const uint8_t *p,unsigned md)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    return s->enemy&&entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
        (md==0?r103_arena_em00(entry):md==1&&r103_arena_em03(entry))&&
        entry->object.view.bytes==p&&word(p+0x564)==entry->request.dependency_kind&&
        entry->resource.kind==0x204&&entry->initialize.model.occurrence==md&&!word(p+0x6ec)&&
        (!md||gh_actor_motion_registered_arena_deflect(&s->runtime.motion->b))&&
        !gh_enemy_timers_held_weapon(&s->enemy->timers)&&!gh_enemy_timers_room_weapon(&s->enemy->timers)&&
        registered_motion(&s->runtime)&&registered_own_motion_resource(s);
}

static int arena_em00_unarmed(const gh_enemy202_move *s,const uint8_t *p)
{
    return arena_unarmed_pair_owner(s,p,0);
}

/* 21FC4C tests Heat and the sampled SEQ bit after Give. The 204
 * factory's MD0 and MD1 use their respective 21F658 attack pairs.
 * Only share this continuation, not their opening or movement selectors. */
static int arena_melee_followup(const gh_enemy202_move *s,const uint8_t *p)
{
    const int wide=s->pending_ai_pc==0x232500&&word(p+0x564)==0x20a&&half(p+0x2f4)==0x4500;
    if((!wide&&(s->pending_ai_pc!=0x21a538||half(p+0x2f4)!=0x1500))||p[0x2f6]!=1||p[0x2f7])return 0;
    if(word(p+0x564)==0x203)return arena_unarmed_pair_owner(s,p,1)&&bound_unarmed_melee_pair(s);
    /* 21D0A0..21D194 selects the MD2 pair. Reuse the original
     * post-Give gate at 21FC4C even after the charge has ended. */
    if(word(p+0x564)==0x20a){
        const gh_enemy_entry *entry=s->runtime.entry;
        const uint16_t flags=s->runtime.motion->original_call.flags;
        return entry->object.view.bytes==p&&positive_hp(p)&&!word(p+0x6ec)&&
            gh_effect_registered_em0a_charge_owner(&entry->initialize.model.model,&entry->object.view)&&
            !(flags&~2u)&&completed_registered_motion_call(s,0,10,flags)&&
            registered_own_motion_resource(s)&&
            (wide?bound_attack_pair(s,(const uint16_t[]){0x8f0},1):bound_em0a_melee_pair(s));
    }
    if(registered_arena_boss_owner(s,p)){
        const gh_actor_motion *m=s->runtime.motion;
        const gh_em27_short_attack *r=gh_twin_short_pair(m,NULL);
        return r&&positive_hp(p)&&p[0x17c3]<=1&&!word(p+0x6ec)&&
            completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
            completed_interval_sample(m,p,r->intervals);
    }
    if(!arena_em00_unarmed(s,p))return 0;
    const uint16_t flags=s->runtime.motion->original_call.flags;
    return !(flags&~2u)&&completed_registered_motion_call(s,0,10,flags)&&
        bound_em00_attack_pair(s);
}

static gh_actor_motion_status advance_attack_0021a538(gh_enemy202_move *s,uint8_t *p)
{
    if(invalid_registered_motion_witness(s))return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    enum { SELECT_ATTACK=160, OPEN_ATTACK, TRACK_ATTACK, STEP_ATTACK,
        ATTACK_ROTATION, ATTACK_TRANSLATION, FINISH_ATTACK, CHOOSE_REVERSE, ATTACK_EFFECT,
        ATTACK_FOLLOWUP=MELEE_FOLLOWUP_STAGE };
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_motion *motion=runtime->motion;
    gh_game_init_state *init=runtime->entry->b.init;
    const gh_boot_work *work=runtime->entry->b.work;
    const uint32_t dependency=word(p+0x564);
    const int gate_em0a=r102_gate_em0a(work,p);
    const int east_em27=r102_east_em27(work,p);
    const int r102=(work->room==0x102&&dependency==0x200)||r102_area11_em02(work,p)||
        r102_gate_reinforcement(work,p)||gate_em0a||r102_em03_stamp8(work,p)||east_em27;
    const int r101_wave=s->enemy&&r101_arena_airborne(s->enemy)&&
        ((dependency==0x200&&(half(p+0x640)==0x16||half(p+0x640)==0x18))||
         (dependency==0x202&&half(p+0x640)==0x27)||
         (dependency==0x203&&(half(p+0x640)==0x20||half(p+0x640)==0x28)));
    const int r101=s->pending_ai_pc==0x21a538&&
        (r101_em00_stamp12(work->room,p)||r101_em00_stamp15(work->room,p)||
         r101_em02_stamp5(work->room,p)||r101_em03_stamp0(work->room,p)||r101_scenery_enemy(work,p)||r101_wave);
    const int r200_em1a=work->room==0x200&&dependency==0x21a&&!half(p+0x640)&&
        s->pending_ai_pc==0x21a538&&p[0x2f5]==0x15&&!p[0x2f7];
    /* dep0201 underflows 21A628 to the original default attack at 21A654. */
    const unsigned stamp=half(p+0x640);
    const int r200_wave=dependency==0x201&&(stamp==6||stamp==7)&&
        gh_enemy201_is_r200_entry(&runtime->entry->request,work->room)&&
        s->pending_ai_pc==0x21a538&&p[0x2f5]==0x15&&!p[0x2f7];
    /* 21A628 underflows dep0200 into the existing 21A654 default attack. */
    const int r200_em00=dependency==0x200&&stamp==2&&!p[0x1650]&&
        gh_enemy201_is_r200_entry(&runtime->entry->request,work->room)&&
        s->pending_ai_pc==0x21a538&&half(p+0x2f4)==0x1500&&p[0x2f6]<=1&&!p[0x2f7];
    const int r200_em0c=dependency==0x20c&&stamp==12&&
        gh_enemy_entry_model_is_r200(&runtime->entry->initialize.model.model)&&
        s->pending_ai_pc==0x21a538&&half(p+0x2f4)==0x1500&&p[0x2f6]<=1&&!p[0x2f7];
    const int r200_alias=(dependency==0x227||dependency==0x228)&&
        gh_enemy_entry_model_is_r200(&runtime->entry->initialize.model.model)&&
        s->pending_ai_pc==0x21a538&&half(p+0x2f4)==0x1500&&p[0x2f6]<=1;
    const int r200=r200_em0c||r200_alias||r200_em1a||r200_wave||r200_em00||(work->room==0x200&&dependency==0x202&&stamp==1&&
        s->pending_ai_pc==0x21a538&&p[0x2f5]==0x15&&!p[0x2f7]);
    const int r105=r105_opening_enemy(work,p);
    const int arena=r103_arena_jumper(runtime->entry);
    const int arena_em27=s->pending_ai_pc==0x21a538&&!p[0x2f7]&&
        (r101_arena_em27(work,p)||(half(p+0x2f4)==0x1500&&p[0x2f6]<=1&&p[0x17c3]<=1&&
         (registered_gate_unarmed(s,p)||registered_balcony_unarmed(s,p)||registered_em27_default_placement(s,p))));
    const int em27=dependency==0x227&&(r200_alias||r105||east_em27||r101_scenery_enemy(work,p)||arena_em27);
    const int em00_family=dependency==0x200||em27;
    const int boss=r103_arena_boss(runtime->entry);
    const int em14=boss&&dependency==0x214;
    const int em0f=(s->enemy&&r101_arena_em0f(s->enemy))&&s->pending_ai_pc==0x21a538&&!p[0x2f7];
    const int r104=s->pending_ai_pc==0x21a538&&p[0x2f5]==0x15&&!p[0x2f7]&&
        gh_enemy203_is_r104_entry(&runtime->entry->request,work->room);
    const int default_attack=em00_family||boss||r200_wave||r200_alias;
    const int recovered_selector=r200_em0c||r200_alias||em27;
    const int arena_em0a=r103_arena_em0a(runtime->entry);
    const int legacy_em0a=(dependency==0x20a&&!half(p+0x640)&&p[0x1650]==3)||gate_em0a||arena_em0a;
    const int md2_attack=!legacy_em0a&&dependency==0x20a&&registered_unarmed_em0a_attack(s,p);
    const int em0a=legacy_em0a||md2_attack;
    const int reverse=em0a&&s->pending_ai_pc==0x231ac0;
    const int r104_wide=s->pending_ai_pc==0x232500&&dependency==0x250&&p[0x2f5]==0x45&&
        !p[0x2f7]&&gh_enemy203_is_r104_entry(&runtime->entry->request,work->room);
    const int wide_kick=(registered_em0a_wide_owner(runtime,p)||gate_em0a||arena_em0a)&&s->pending_ai_pc==0x232500;
    const int em03_45=s->pending_ai_pc==0x232500&&registered_em03_45_owner(s,p);
    const int west_patrol=r100_west_em03_patrol(work,p);
    /* 21A538 groups the registered unarmed 202/203 resource selector.
     * Mode1 uses the same original call as mode6, including old-SEQ release.
     * Keep unverified mirror/weapon/variant inputs at their real boundary. */
    /*After STEP_ATTACK has returned, the original C continuation reads
     * collision/actor fields and the model tail, never the old clip bind.
     * ATTACK_EFFECT is pre-sample despite its higher enum value. */
    const int post_sample=s->substate67_stage==ATTACK_ROTATION||
        s->substate67_stage==ATTACK_TRANSLATION||s->substate67_stage==FINISH_ATTACK||
        s->substate67_stage==ATTACK_FOLLOWUP||
        (s->substate67_stage>=5&&s->substate67_stage<=17)||
        s->substate67_stage==37||s->substate67_stage==38;
    const int canonical_post_sample=s->pending_ai_pc==0x21a538&&post_sample&&
        registered_em00_motion_owner(s,p);
    const int canonical_attack=canonical_post_sample||registered_unarmed_em00_attack(s,p);
    if(s->pending_ai_pc==0x21a538&&registered_unarmed_em00_choice_owner(s,p)&&!canonical_attack)
        return stop(s,0x21a538,GH_ACTOR_MOTION_UNSUPPORTED);
    const int registered_melee=registered_em02_unarmed_melee(s,p,post_sample);
    /* A mode-one destination alone cannot authorize a stale 3AC. */
    if(!registered_melee&&s->pending_ai_pc==0x21a538&&!s->substate67_stage&&
       word(p+0x2f4)==0x1500&&unarmed_md4_counter_owner(s,p)&&bound_recovery_row(s,0x3ac))
        return stop(s,0x21a538,GH_ACTOR_MOTION_UNSUPPORTED);
    const int unarmed_attack=registered_melee||(s->pending_ai_pc==0x21a538&&
        (dependency==0x202||dependency==0x203)&&half(p+0x2f4)==0x1500&&
        p[0x2f6]<=1&&!p[0x2f7]&&!p[0x17c3]&&registered_unarmed_destination_owner(s,p));
    const int released_attack=s->enemy&&registered_released_formation_owner(s,p)&&
        s->pending_ai_pc==0x21a538&&half(p+0x2f4)==0x1500&&p[0x2f6]<=1&&!p[0x2f7];
    const int registered_devil=registered_devil_resource(s);
    const int street_melee=dependency==0x221&&registered_devil&&gh_enemy_entry_r101_devil_matches(runtime->entry,p);
    const int devil=((dependency==0x220&&(work->room==0x100||registered_devil))||street_melee)&&half(p+0x2fe)==0x220&&
        half(p+0x640)==0xff&&s->pending_ai_pc==0x21a538&&(!p[0x2f7]||post_sample);
    /* A typed transform witness is authoritative even in an old admitted room.
     * Before the bind use its issued resource; thereafter retain the actual
     * 21F5A4 C1, including across a chooser which rewrites the AI state. */
    if((runtime->entry->transform_owner||gh_enemy_entry_model_is_registered(&runtime->entry->initialize.model.model))&&(dependency==0x220||street_melee)&&
       (!registered_devil||(!post_sample&&(half(p+0x2f4)!=0x1500||p[0x2f6]>1||p[0x2f7]))||
        ((p[0x2f6]||post_sample||s->substate67_stage==ATTACK_EFFECT)&&!registered_devil_attack_motion(s))))
        return stop(s,0x21a538,GH_ACTOR_MOTION_UNSUPPORTED);
    if(registered_devil&&!s->wait_resource.owner)s->wait_resource=runtime->entry->resource.source;
    uint32_t pc=0;
    if((s->pending_ai_pc==0x231ac0&&!reverse)||(s->pending_ai_pc==0x232500&&!wide_kick&&!r104_wide&&!em03_45)||
       (!canonical_attack&&!md2_attack&&!unarmed_attack&&!released_attack&&!r101&&!r102&&!r105&&!r200&&!arena&&!arena_em0a&&!arena_em27&&!em0f&&!boss&&!devil&&!r104&&!r104_wide&&!em03_45&&!west_patrol&&!r100_at2_formation(work,p)&&
        !r100_at2_enemy(work,p)&&!r100_at3_enemy(work,p)&&
        (work->room!=0x100||(!em00_family&&!em0a&&(dependency!=0x203||half(p+0x640)!=19))))||
        (!canonical_post_sample&&(word(p+0x6ec)||gh_enemy_timers_weapon_kind(runtime->timers))))
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        if(p[0x2f6]>1||(em0a&&p[0x2f7]))
            return stop(s,0x21f8f8,GH_ACTOR_MOTION_UNSUPPORTED);
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        gh_actor_motion_status status=enemy_attack_record_contact_00262a10(s,p);
        if(status)return status;
        s->substate67_stage=p[0x2f6]?TRACK_ATTACK:SELECT_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK&&(wide_kick||r104_wide||em03_45)){
        /* 232500 selects the dependency-specific Give without drawing RNG. */
        const unsigned heat=heat_category(s);
        static const float factors[]={0,.75f,.8f,.9f,.9f,1.0f};
        fenv_t env;
        if(!heat||!set_round(&env,FE_TOWARDZERO))return stop(s,0x232ef0,GH_ACTOR_MOTION_UNSUPPORTED);
        const uint32_t tracking=(uint32_t)mul(15.0f,factors[heat]);
        if(fesetenv(&env))return stop(s,0x232f80,GH_ACTOR_MOTION_CALLEE);
        put(p+0x5f0,tracking);
        put(p+0x5f4,0);
        put(p+0x5f8,1);
        put(p+0x5fc,0);
        put(p+0x604,r104_wide?0x420c0000u:0);
        put(p+0x608,0x3f800000u);
        put(p+0x60c,0);
        p[0x1864]=0;
        if(r104_wide){
            /* Dependency 0250 uses Give45 and a 35-frame brace timer. */
            stamp19_attack_parameters(p,50,0x1b,0x45);
            s->reaction_resource_offset=0x19e8;
            s->substate67_phase=heat==5?8:4;
        }else if(em03_45){
            stamp19_attack_parameters(p,20,2,0x37);
            s->reaction_resource_offset=0x6f4;
        }else{
            stamp19_attack_parameters(p,20,0x29,0x42);
            for(unsigned offset=0x1870;offset<=0x1884;offset+=0x14){
                put(p+offset+12,0);
                put_half(p+offset+16,0xf6);
            }
            s->reaction_resource_offset=0x8f0;
        }
        s->substate67_stage=OPEN_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK&&devil){
        const unsigned heat=heat_category(s);
        const float distance=number(word(p+0x618));
        static const uint8_t tracking[]={0,11,12,13,13,15};
        if(!heat||heat>=sizeof(tracking)||!isfinite(distance))
            return stop(s,0x21f648,GH_ACTOR_MOTION_UNSUPPORTED);
        const int close=distance<=4.0f;
        /* Both authored 0220 branches select a fixed motion without an MT draw. */
        p[0x1864]=0;
        put(p+0x5f0,tracking[heat]);put(p+0x5f4,0);put(p+0x5fc,0);
        put(p+0x604,0);put(p+0x608,0x3f800000u);put(p+0x60c,0);
        if(street_melee){
            /* 4371CC -> 21E760. One draw per attack, after fixing
             * the side from the actor's behavior word. */
            p[0x17c3]=(uint8_t)((word(p+0x16d0)>>28)&1u);
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            stamp19_attack_parameters(p,50,0,0x3e);
            put(p+0x187c,0);put_half(p+0x1880,0xf0);
            put(p+0x1890,0);put_half(p+0x1894,0xf0);
            s->reaction_resource_offset=close?((draw&1u)?0x1cb8:0x1c30):((draw&1u)?0x1c28:0x1cc4);
        }else{
            stamp19_attack_parameters(p,40,close?0:0xd,0x3e);
            s->reaction_resource_offset=close?0x1c30:0x1c44;
        }
        s->substate67_stage=OPEN_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK&&reverse){
        float facing;
        if(gh_id_angle_reference_001f7d48(add(number(word(p+0x104)),3.1415927f),&facing))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x600,bits(facing));
        put(p+0x604,0);
        put(p+0x608,0);
        put(p+0x5fc,0);
        p[0x1864]=0;
        /* 4398E4 selects 231BB0 for dependency 20A. 2609A8 writes
         * a1 to power and a2 to the shape in both attack records. */
        stamp19_attack_parameters(p,20,0,0x3e);
        s->reaction_resource_offset=0x8fc;
        s->substate67_stage=OPEN_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK&&em0f){
        /* The dependency 020F case uses DB0/DB4 and fixed power 2. */
        const unsigned heat=heat_category(s);
        static const uint8_t tracking[]={0,11,12,13,13,15};
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x5f0,tracking[heat]);
        put(p+0x5f4,0);
        put(p+0x5fc,0);
        put(p+0x604,0);
        put(p+0x608,0x3f800000u);
        put(p+0x60c,0);
        p[0x1864]=0;
        stamp19_attack_parameters(p,2,2,0x37);
        s->reaction_resource_offset=0xdb0;
        s->substate67_stage=OPEN_ATTACK;
    }
    if(s->substate67_stage==SELECT_ATTACK){
        const unsigned heat=heat_category(s);
        const float distance=number(word(p+0x618));
        if(!heat||!isfinite(distance))return stop(s,0x21b1c8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(r104&&heat!=1)return stop(s,0x21def4,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_enemy_attack_selection alias_choice={0};
        if(recovered_selector){
            gh_actor_motion_status status=r200_em0c?
                gh_enemy_em0c_attack_select_0021da24(&init->random,&alias_choice,&pc):
                gh_enemy_attack_select_0021a654(&init->random,
                    motion->b.sequence_random,dependency,heat,p[0x186b],word(p+0x618),&alias_choice,&pc);
            if(status)return stop(s,pc?pc:0x21a654,status);
        }
        uint32_t random=0;
        if(!recovered_selector&&gh_game_mt_next_0030f348(&init->random,&random))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned choice=random%3;
        unsigned row,power=20,shape=0,kind=0x37,tracking=15,timed=0;
        uint32_t target=UINT32_MAX;
        uint16_t cue=0;
        uint32_t speed=0x3f800000u;
        if(recovered_selector){
            row=alias_choice.row;power=alias_choice.power;shape=alias_choice.shape;
            kind=alias_choice.kind;tracking=alias_choice.tracking;timed=alias_choice.timed;
            speed=alias_choice.speed_bits;
            if(r200_em0c){target=0;cue=0xf0;}
        }else if(r104){
            static const uint16_t rows[]={0x1974,0x19d0,0x19e0,0x924};
            const unsigned variant=random&3u;
            unsigned sequence_delta=4;
            row=rows[variant];
            power=60;
            kind=variant==3?0x3c:0x3e;
            target=1;
            cue=0x28;
            if(variant<2){
                if(gh_game_mt_next_0030f348(&init->random,&random))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                sequence_delta=random&1u?(variant?4u:8u):12u;
            }
            s->substate67_phase=(uint8_t)sequence_delta;
        }else if(em0a){
            const float face=number(word(p+0x760));
            if(!isfinite(face))return stop(s,0x21d0a0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(distance<2.89f){
                static const uint16_t rows[]={0x93c,0x8d8,0x918,0x8cc};
                const unsigned variant=random&3u;
                row=rows[variant];
                power=(variant==0||variant==2)?15:20;
                shape=(variant==0||variant==2)?2:0;
                kind=variant==0?0x3e:variant==1?0x3c:0x37;
                if(variant&1u){target=0;cue=0xf6;}
            }else{
                static const uint16_t rows[]={0x8cc,0x8cc,0x924,0x930};
                const unsigned variant=random&3u;
                row=rows[variant];
                if(variant<2){target=0;cue=0xf6;}
                if(variant==3){power=15;shape=12;}
            }
            if(face>number(0x3f060a92)){
                if(gh_game_mt_next_0030f348(&init->random,&random))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!(random%3u)){ /* 21D194 DIVU */
                    row=0x8f0;power=20;shape=0;kind=0x3e;target=0;cue=0xf6;
                }
            }
            if(heat>1){
                if(gh_game_mt_next_0030f348(&init->random,&random))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(random&1u){
                    row=0x8e4;power=20;shape=0;kind=0x37;target=0;cue=0xf6;timed=1;
                }
            }
        }else if(r200_em1a){
            /* 4371B0 selects 21BA1C. A second draw is used for its normal group. */
            if(!(random&3u)&&!word(p+0x6f0))row=0x1134;
            else{
                if(gh_game_mt_next_0030f348(&init->random,&random))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                row=0x114c+12*(random%3u);
                timed=1;
                tracking=50;
            }
        }else if(default_attack){
            /* 21A654 uses the shared resource rows, then applies
             * the independent alternate and distance decisions at 21A860. */
            if(heat==1)row=(random&1u)?0x1ac:0x150;
            else if(choice==0){row=0x12c;power=15;}
            else row=choice==1?0x150:0x1ac;
            if(em14){
                uint32_t special;
                if(gh_game_mt_next_0030f348(&init->random,&special))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(special&1u){row=0x1b18;shape=0x11;kind=0x4e;power=20;}
            }
            uint32_t alternate;
            if(gh_game_mt_next_0030f348(&init->random,&alternate))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(alternate&1u){
                tracking=30;
                if(!boss&&p[0x186b]>=5){row=0x21c;power=20;}
            }
            if(distance>number(0x4038f5c3u)){row=0x144;shape=1;kind=0x37;power=20;}
            if(distance>4.0f){
                uint32_t far_draw;
                if(gh_game_mt_next_0030f348(&init->random,&far_draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                row=(far_draw&1u)?0x18c:0x19c;
                timed=!(far_draw&1u);
                shape=0;power=timed?15:20;
            }
        }else if(distance<2.89f){
            shape=2;
            if(choice==2){row=0x6b0;power=60;kind=0x3e;tracking=50;}
            else{row=heat>1&&choice!=1?0x6f4:0x6a4;power=20;kind=0x37;}
        }else{
            shape=0;
            if(heat>1&&choice==2){row=0x6dc;power=20;kind=0x37;}
            else{row=0x69c;power=30;kind=0x3e;tracking=50;}
        }
        static const float factors[]={0,.75f,.8f,.9f,.9f,1};
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x21f648,GH_ACTOR_MOTION_CALLEE);
        const uint32_t track_frames=(uint32_t)mul((float)tracking,factors[heat]);
        if(fesetenv(&env))return stop(s,0x21f648,GH_ACTOR_MOTION_CALLEE);
        put(p+0x5f0,track_frames);
        put(p+0x5f4,timed);put(p+0x5fc,0);put(p+0x604,0);put(p+0x608,speed);put(p+0x60c,0);
        p[0x1864]=0;
        stamp19_attack_parameters(p,power,shape,kind);
        if(r200_em0c||em0a||r104){
            put(p+0x187c,target);put_half(p+0x1880,cue);
            put(p+0x1890,target);put_half(p+0x1894,cue);
        }
        s->reaction_resource_offset=(uint16_t)row;
        s->substate67_stage=OPEN_ATTACK;
    }
    if(s->substate67_stage==OPEN_ATTACK){
        const gh_object_view *resource=&runtime->entry->resource;
        const size_t row=s->reaction_resource_offset;
        if(!s->substate67_motion.active){
            const unsigned heat=heat_category(s);
            if(reverse&&!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            const int long_sequence=(em27&&row==0x6b8)||
                (heat==5&&(r200_em0c||r200_em1a||default_attack||em0a||em0f||row==0x6a4||row==0x6dc||row==0x6f4||row==0x1c30||
                 (street_melee&&(row==0x1cb8||row==0x1cc4))));
            const size_t seq=row+((r104||r104_wide)?s->substate67_phase:long_sequence?8:4);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent>resource->size||
               resource->file_extent<seq+4)
                return stop(s,0x21f5a4,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                &s->substate67_motion,motion,&motion->b,word(resource->bytes+row),
                word(resource->bytes+seq),0,reverse?3:10,p[0x17c3]?2:0,
                /* Both 21F658 (blend 10) and 232090 (reverse, blend 3)
                 * clear raw t1, so 2A85B8 releases the previous SEQ. */
                s->pending_ai_pc==0x21a538||reverse||wide_kick||west_patrol||
                recovered_selector||(em00_family&&!r105&&!arena&&!r101&&!arena_em27));
            if(status)return stop(s,s->substate67_motion.frontier?s->substate67_motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->substate67_motion);
        if(status)return stop(s,s->substate67_motion.frontier?s->substate67_motion.frontier:0x2a8578,status);
        s->substate67_stage=ATTACK_EFFECT;
    }
    if(s->substate67_stage==ATTACK_EFFECT){
        if(devil&&s->reaction_resource_offset==0x1c30){
            gh_effect_create_call *effect=&s->death_effect_create;
            const gh_title_player_view *actor=&runtime->entry->object.view;
            gh_effect_create_bindings bindings=s->impact_bindings;
            if(!bindings.storage.effects||bindings.work!=work||bindings.random!=&init->random)
                return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
            bindings.model=motion->b.model;
            if(!effect->active){
                const unsigned heat=heat_category(s);
                if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
                const gh_effect_create_request request={
                    .bank=0x58,.index=street_melee?(heat==5?0xaf:0xae):(heat==5?0x4d:0x4c),.actor=actor,.mode=0,.selector=-1};
                const uint32_t scale=(half(p+0x434)&2u)?word(p+0x114):0x3f800000u;
                put(p+0x574,0);
                put_half(p+0x570,0);
                if(street_melee?gh_effect_create_actor_sequence_model_0014fb48(effect,&request,scale,bindings.model):
                   gh_effect_create_actor_sequence_0014fb48(effect,&request,scale))
                    return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            if(gh_game_effect_create_00306528(effect,&bindings)||!effect->complete)
                return stop(s,effect->frontier?effect->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(reverse){
            const unsigned heat=heat_category(s);
            static const uint8_t tracking[]={0,22,24,27,27,30};
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,tracking[heat]);
        }else put(p+0x600,word(p+0x104));
        ++p[0x2f6];
        s->substate67_stage=TRACK_ATTACK;
    }
    if(s->substate67_stage==TRACK_ATTACK){
        const float rate=number(word(p+0x5a8));
        if((!r104_wide&&word(p+0x604))||!isfinite(rate))
            return stop(s,0x21f7d8,GH_ACTOR_MOTION_UNSUPPORTED);
        const float brace=number(word(p+0x604));
        if(r104_wide&&brace>0.0f){
            put(p+0x16d0,word(p+0x16d0)|0x00800000u);
            put(p+0x604,bits(sub(brace,rate)));
        }
        const uint32_t tracking=word(p+0x5f0);
        if(tracking){
            float origin[3],player[3],delta;
            if(!position(&runtime->entry->object.view,origin)||!position(s->player,player))
                return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
            const float previous=number(word(p+0x600)),yaw=number(word(p+0x104));
            if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,player,previous,
                mul(rate,0.19634955f),&delta,&pc))
                return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            float track_angle,actor_angle;
            if(gh_id_angle_reference_001f7d48(add(previous,delta),&track_angle)||
               gh_id_angle_reference_001f7d48(add(yaw,delta),&actor_angle))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,tracking-1);
            put(p+0x600,bits(track_angle));
            put(p+0x104,bits(actor_angle));
        }
        s->substate67_stage=STEP_ATTACK;
    }
    if(s->substate67_stage==STEP_ATTACK){
        int ended;
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*runtime->bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state71_exit=(uint8_t)ended;
        if(em27&&!ended&&word(p+0x608)==0x40000000u)
            put(p+0x338,bits(mul(number(word(p+0x338)),2.0f)));
        s->substate67_stage=reverse&&ended?CHOOSE_REVERSE:ATTACK_ROTATION;
    }
    if(s->substate67_stage==CHOOSE_REVERSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ATTACK_ROTATION;
    }
    if(s->substate67_stage==ATTACK_ROTATION){
        if(!reverse&&word(p+0x608)!=0x3f800000u&&(!em27||word(p+0x608)!=0x40000000u))
            return stop(s,0x21f8d0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_player_root_rotation_0014f9f0(&runtime->entry->object.view,runtime->entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ATTACK_TRANSLATION;
    }
    if(s->substate67_stage==ATTACK_TRANSLATION){
        if(gh_player_root_translation_0014f928(&runtime->entry->object.view,runtime->entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=FINISH_ATTACK;
    }
    if(s->substate67_stage==FINISH_ATTACK){
        if(reverse){
            if(!p[0x1864]){
                gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
                if(status)return status;
            }
            if(half(p+0x3ac)&3u)put(p+0x5fc,1);
            if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        }else if(s->state71_exit){
            const int check_activation=!wide_kick&&!r104_wide&&!em03_45;
            if(check_activation&&(!s->player||!s->player->bytes||s->player->size<0x15f8))
                return stop(s,0x12c530,GH_ACTOR_MOTION_BOUNDS);
            if(check_activation&&(word(s->player->bytes+0x15f4)&0x1000u))enemy_decision(p,0,0x6c,0);
            else{
                gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):
                    choose_after_substate_002705d8(s,p);
                if(status)return status;
            }
        }else if(devil){
            const unsigned flags=half(p+0x3ac);
            if(word(p+0x5f4))stamp19_attack_parameters(p,flags&2u?20:5,0,flags&2u?0x3f:0x3d);
            gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
            s->substate67_stage=ATTACK_FOLLOWUP;
        }else{
            const unsigned hit_flags=half(p+0x3ac);
            const uint32_t timed=word(p+0x5f4);
            const unsigned tail_stamp=half(p+0x640);
            const int opening=work->room==0x100&&!p[0x1650]&&
                ((dependency==0x203&&tail_stamp==19)||(dependency==0x200&&tail_stamp==20));
            const int west_em0a=work->room==0x100&&em0a&&dependency==0x20a&&tail_stamp==0&&
                p[0x1650]==3&&!p[0x2f7];
            const int west_patrol_em00=work->room==0x100&&dependency==0x200&&tail_stamp==10&&
                p[0x1650]==5&&word(p+0x16c4)==6&&!p[0x2f7];
            /* 21FC4C also follows the late 6B8/6C0 window. The frame-one
             * 58:31 effect is over by then, but its original call is live. */
            const int long_em27=em27&&s->pending_ai_pc==0x21a538&&
                motion&&motion->b.model&&motion==motion->b.model->motion_owner&&
                gh_effect_registered_em27_long_source(motion->b.model,&runtime->entry->object.view)&&
                completed_interval_sample(motion,p,6);
            const int arena_melee=arena_melee_followup(s,p);
            const int followup=canonical_attack||registered_melee||long_em27||arena_melee||
                registered_em27_attack_sample(s,p)||
                r100_at3_enemy(work,p)||opening||west_em0a||west_patrol_em00;
            if((timed&&((!default_attack&&!em0a&&!r200_em1a&&!r200_em0c)||timed!=1))||(!default_attack&&!west_em0a&&!registered_melee&&!arena_melee&&word(p+0x5fc))||
               (heat_category(s)>=3&&(hit_flags&0x10u)&&!followup))
                return stop(s,0x21f8f8,GH_ACTOR_MOTION_UNSUPPORTED);
            if(timed&&r200_em0c){
                const gh_actor_motion_status status=gh_enemy_em0c_attack_parameters_0021fa24(runtime->entry,hit_flags);
                if(status)return stop(s,0x21fa24,status);
            }else if(timed){
                /* 21FB34 default timed row19C rewrites both Give parameter
                 * sets each nonterminal frame before the hit-area test. */
                stamp19_attack_parameters(p,hit_flags&2u?20:15,0,hit_flags&2u?0x37:0x3d);
            }
            gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
            if(followup)s->substate67_stage=ATTACK_FOLLOWUP;
            else if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        }
        if(s->substate67_stage!=ATTACK_FOLLOWUP)s->substate67_stage=5;
    }
    if(s->substate67_stage==ATTACK_FOLLOWUP){
        /* 21FC4C queries the authored post-Give gate. 12C530 reads Gene's
         * Devil activation flag before 262AA8 can choose a follow-up. */
        int left_attack=0;
        if(heat_category(s)>=3&&(half(p+0x3ac)&0x10u)){
            /* 233184 uses 26F1D8's timer before the selector. The
             * activation interrupt belongs to the 21FC4C attack. */
            if(wide_kick&&arena_em0a){
                if(!arena_melee_followup(s,p))return stop(s,0x233184,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!(number(word(p+0x17cc))>0.0f)&&!p[0x1864]){
                    gh_actor_motion_status status=attack_choice_00262aa8(s,p,&left_attack);
                    if(status)return status;
                }
            }else if(!s->player||!s->player->bytes||s->player->size<0x15f8)
                return stop(s,0x12c530,GH_ACTOR_MOTION_BOUNDS);
            else if(word(s->player->bytes+0x15f4)&0x1000u){
                enemy_decision(p,0,0x6c,0);
                left_attack=1;
            }else if(!p[0x1864]){
                const gh_actor_motion_status status=devil?devil_near_choice_00262aa8(s,p,0,&left_attack):
                    attack_choice_00262aa8(s,p,&left_attack);
                if(status)return status;
            }
        }
        if(!left_attack&&word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* 20D45C tests the completed +41C sample for SEQ100. The 22FC4C
 * thrust can counter before contact or in its clear recovery. The
 * 21F658 jab retains SEQ40 when SEQ10 starts during recovery. */
static int boss_counter_strike_sample(const gh_actor_motion *m,const uint8_t *p,unsigned rank,int paired)
{
    /* 22FAE0 selects either a thrust or the shorter paired strike.
     * 230CE0 binds the adjacent SEQ on both short variants. */
    const uint8_t *r=m->b.resource;
    if(!r||m->b.resource_bytes<0x1b4c)return 0;
    if(paired&&m->motion.offset!=word(r+0x1b40))return gh_twin_sweep_row(m,p)!=0;
    const size_t row=paired?0x1b40:0x144;
    uint16_t count,flags;
    const uint8_t *interval=gh_twin_sample_intervals(m,p,1,&count,&flags);
    const unsigned frames=paired?61:43;
    /* 22FC4C can finish at 60 or cross it from a fractional SEQ10
     * sample. The counter still needs the motion that produced it. */
    const int ended=interval&&paired&&gh_twin_terminal_sample(m,p,rank==5);
    if(!interval||m->motion.offset!=word(r+row)||
       m->sequence_offset!=word(r+row+(rank==5?8:4))||
       m->motion.frames!=frames||(!ended&&(p[0x436]||m->sequence_time>=frames-1)))return 0;
    static const uint16_t lunge[][3]={{23,29,1},{18,29,0x100},{8,29,0x800},{58,61,0x10}};
    static const uint16_t jab[][3]={{22,23,1},{0,43,0x40},{18,23,0x100},{33,43,0x10},{0,22,0x800}};
    const uint16_t (*gates)[3]=paired?lunge:jab;
    if(count!=(paired?4:5))return 0;
    unsigned active=0;
    for(unsigned i=0;i<count;i++,interval+=8){
        if(half(interval)!=gates[i][0]||half(interval+2)!=gates[i][1]||word(interval+4)!=gates[i][2])return 0;
        if(m->sequence_time>=gates[i][0]&&m->sequence_time<=gates[i][1])active|=gates[i][2];
    }
    return flags==active&&(ended?flags==0x10:(paired?(flags==0||flags==0x800):flags==0x50));
}

/* Take has changed the pending action to 7000. Authenticate the last
 * completed sample of the interrupted C1, before the counter binds. */
static int boss_counter_interrupted_motion(const gh_enemy202_move *s,const uint8_t *p,unsigned rank)
{
    const gh_actor_motion *m=s->runtime.motion;
    const gh_object_view *r=&s->runtime.entry->resource;
    /* Both 438EBC/C0 enter 22FBA0. The thrust at 22FC4C uses 1B44
     * (1B48 at rank five), with the original blend of three at 230CF8. */
    const int thrust=m->blend_frames==3,turn=m->blend_frames==5;
    if(!completed_registered_motion_call(s,0,thrust?3:turn?5:10,p[0x17c3]?2:0)||p[0x17c3]>1||
       m->step_stage||m->sequence_stage||m->sequence_pending||
       memcmp(p+0x41c,&m->sequence_time,4)||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
    if(turn){
        /* 214298 can be interrupted mid-turn or after 2146E8 has
         * chosen a successor. Only the latter clamps the next cursor. */
        if((!bound_recovery_row(s,0x10cc)&&!bound_recovery_row(s,0x10d4))||
           m->motion.frames!=16||(m->motion.flags&1u)||m->sequence_time>15||
           !isfinite(m->step_dt)||m->step_dt<=0||!completed_interval_sample(m,p,0))return 0;
        const float next=m->sequence_time+m->step_dt;
        return next>15?p[0x436]==1&&word(p+0x430)==0x41700000u:
            !p[0x436]&&word(p+0x430)==bits(next);
    }
    /* 213A58 uses the adjacent SEQ on approach. 439090[214-20A]
     * and [215-20A] both lead to 231214. If 20D398 interrupts the
     * formation recipient, 231254's 1C0/1C4 still owns the sample. */
    const int partner=!thrust&&bound_recovery_row(s,0x1c0);
    if(partner||(!thrust&&bound_recovery_row(s,0x10c0))){
        const unsigned frames=partner?51u:36u;
        return m->motion.frames==frames&&!p[0x436]&&m->sequence_time<frames-1&&
            isfinite(m->step_dt)&&m->step_dt>0&&m->sequence_time+m->step_dt<=frames-1&&
            word(p+0x430)==bits(m->sequence_time+m->step_dt)&&completed_interval_sample(m,p,0);
    }
    if(thrust||half(p+0x3ac)==0x50)return boss_counter_strike_sample(m,p,rank,thrust);
    /* Between Take and this selector 2090C4 clears bit 400. */
    if(p[0x436]&&!s->damage.cleared_amplification&&word(p+0x16d4)==0x08001000u&&
       gh_twin_combo_end(m,p,half(p+0x640)))return 1;
    /* 20D45C tests SEQ100 on the completed sample. After contact,
     * 21F658 may retain SEQ40/80 even though 800 and 100 have ended. */
    /* A repeat Take can clear only bit 100. Reconstruct the sampled
     * mask without changing the flags actually consumed by 20D45C. */
    const unsigned cleared=s->damage.cleared_amplification?0x100u:0;
    if(cleared&&(word(p+0x2f4)!=0x7000||s->damage.effect!=0x12||
       s->damage.phase!=5||s->damage.reacted||!half(p+0x17ca)||half(p+0x17ca)>10))return 0;
    unsigned variant;
    const gh_em27_short_attack *short_attack=gh_twin_interrupted_strike(m,p,&variant);
    if(short_attack)return variant==(rank==5)&&!p[0x436]&&m->sequence_time<m->motion.frames-1&&
        !(half(p+0x3ac)&0x12cu)&&!(cleared&&short_attack->row==0x1b18)&&
        completed_interval_with_mask(m,p,short_attack->intervals,cleared);
    /* 2148F4 selects 10E4/10EC by direction XOR mirror. 214BD8 binds
     * the adjacent SEQ at every rank. Neither clip has flag intervals. */
    const int sidestep=bound_recovery_row(s,0x10e4)||bound_recovery_row(s,0x10ec);
    const int recovery=bound_recovery_row(s,0x1a98);
    /* Both 439E08/0C enter 235338. The 23566C grab C1 uses 1B50 except
     * at rank five (1B54). The 23C92C recovery has a fixed SEQ. */
    /* 4379D0/D4 select 220388 (EM14) and 21FF40 (EM15).
     * Both retain their rank-specific pair through 221718. */
    const unsigned stamp=half(p+0x640);
    const size_t pair=stamp?0x138:0x1b24;
    const int combo=stamp<2&&r->file_extent>=pair+12&&m->motion.offset==word(r->bytes+pair);
    const int grab_active=!combo&&!sidestep&&!recovery&&word(p+0x2f4)==0x7000&&
        half(p+0x3ac)==1&&m->sequence_time>=26&&m->sequence_time<=30;
    if(!combo&&half(p+0x3ac)&&!grab_active)return 0;
    if(!recovery&&!sidestep){
        const size_t row=combo?pair:0x1b4c;
        if(r->file_extent<row+12||m->motion.offset!=word(r->bytes+row))return 0;
        /* 23566C chose the SEQ before the player's rank dropped.
         * The old 1B54 sample keeps its fast step until 23E6B0. */
        if(m->sequence_offset!=word(r->bytes+row+(rank==5?8:4))&&
           (combo||rank!=3||m->sequence_offset!=word(r->bytes+0x1b54)||
            m->motion.frames!=66||p[0x436]||!gh_twin_fast_sample(m)||
            !completed_interval_sample(m,p,2)))return 0;
    }
    const size_t o=m->sequence_offset,n=r->file_extent;
    const unsigned count=combo?(stamp?8:6):sidestep?0:recovery?1:2;
    if(o>n||n-o<0x20||memcmp(r->bytes+o,"SEQ\0",4)||r->bytes[o+0x1b]!=1||
       half(r->bytes+o+0x12)!=count)return 0;
    const size_t table=half(r->bytes+o+0x10);
    if(table<0x20||table>n-o||n-o-table<count*8u)return 0;
    if(sidestep)return !p[0x436]&&m->motion.frames==26&&m->sequence_time<25;
    const uint8_t *interval=r->bytes+o+table;
    if(combo){
        /* 20D45C reads the completed sample at +41C. Before SEQ100
         * starts at 13, 1B24 carries 800 and 138 additionally carries
         * C0. At rank five the cursor may already have crossed 13. */
        float next;
        if(p[0x436]||m->motion.frames!=(stamp?96:78)||m->sequence_time>=m->motion.frames-1||
           (stamp&&rank==5&&(!gh_twin_next_cursor(m,&next)||next>95)))return 0;
        if(half(p+0x3ac))
            return !(half(p+0x3ac)&0x12cu)&&completed_interval_with_mask(m,p,count,cleared);
        /* Recovery begins after all overlapping flags have cleared. */
        int recovered=0;
        for(unsigned i=0;i<count;i++,interval+=8){
            const unsigned first=half(interval),last=half(interval+2);
            if(first>last||(m->sequence_time>=first&&m->sequence_time<=last))return 0;
            if(word(interval+4)==0x100&&m->sequence_time>last)recovered=1;
        }
        return recovered;
    }
    /* 20D398 may also select the counter after 23566C enters its
     * active grab interval. Test the completed sample, not +430. */
    if(!recovery&&word(p+0x2f4)==0x7000&&(grab_active||m->sequence_time>30))
        return !p[0x436]&&m->motion.frames==66&&m->sequence_time<55&&
            half(interval)==26&&half(interval+2)==30&&word(interval+4)==1&&
            half(interval+8)==55&&half(interval+10)==66&&word(interval+12)==0x10;
    return half(interval)<=half(interval+2)&&half(interval+4)==1&&
        (recovery?m->sequence_time>half(interval+2):m->sequence_time<half(interval));
}

static int registered_boss_front_stun_motion(const gh_enemy202_move *,const uint8_t *);

/* 24DD10 selects either hurt clip. During 0101 the completed SEQ
 * switches on 0x10 at sample 41 or 34. Take can preempt either side. */
static int boss_counter_front_recoil(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    if(m->blend_frames!=2||!registered_boss_front_stun_motion(s,p))return 0;
    uint16_t count,flags;
    const uint8_t *interval=gh_twin_sample_intervals(m,p,1,&count,&flags);
    const unsigned start=bound_recovery_row(s,0x1248)?41:34;
    return interval&&count==1&&!p[0x436]&&m->sequence_time>=0&&m->sequence_time<m->motion.frames-1&&
           half(interval)==start&&half(interval+2)==m->motion.frames&&word(interval+4)==0x10&&
           flags==(m->sequence_time>=start?0x10:0);
}

/* A 235338 grab retains 50C and its rank-specific SEQ. The early 800 interval is
 * clear of the 100 gate at 20D45C until sample 20. Use the recorded
 * Step delta: at sample 12 the rank-five 514 advances by 1.5. */
static int em00_wave_counter_sample(const gh_enemy202_move *s,const uint8_t *p,unsigned rank)
{
    const gh_actor_motion *m=s->runtime.motion;
    if(m->blend_frames==2)return em00_front_recoil_sample(s,p);
    if(s->runtime.entry->b.work->room==0x105||s->runtime.entry->b.work->room==0x102||
       s->runtime.entry->b.work->room==0x103)
        return gh_enemy_em00_attack_counter_sample(s->enemy,p);
    if(s->runtime.entry->b.work->room!=0x101)return 0;
    if(s->runtime.entry->request.appearance==6&&gh_enemy_em00_attack_counter_sample(s->enemy,p))return 1;
    /* 20D398 can replace the unarmed 23C340 6B motion with 7000.
     * Its five rows have no SEQ intervals and exclude weapon row 3E4. */
    if(word(p+0x16d0)==0x04008000u&&word(p+0x16d4)==0x08000000u&&
       p[0x17c3]<=1&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
       !p[0x436]&&m->sequence_time>=0&&m->sequence_time<m->motion.frames-1&&
       m->step_dt>0&&isfinite(m->step_dt)&&number(word(p+0x430))==m->sequence_time+m->step_dt&&
       completed_interval_sample(m,p,0)&&!half(p+0x3ac)){
        for(unsigned i=0;i<DEFAULT_6C_COUNT-1;++i)
            if(bound_recovery_row(s,default_6b_row(i)))return 1;
    }
    const gh_object_view *r=&s->runtime.entry->resource;
    uint16_t count,flags;
    const uint8_t *a=gh_twin_sample_intervals(m,p,1,&count,&flags);
    if(!a||p[0x436]||!(m->sequence_time>=0&&m->sequence_time<m->motion.frames-1)||
       !(m->step_dt>0&&isfinite(m->step_dt))||number(word(p+0x430))!=m->sequence_time+m->step_dt)return 0;
    static const uint16_t grab[][4]={{25,27,1,0},{44,61,0x10,0},{20,25,0x100,0},{10,25,0x800,0}};
    return count==4&&r->file_extent>=0x518&&m->motion.offset==word(r->bytes+0x50c)&&
        m->sequence_offset==word(r->bytes+(rank==5?0x514:0x510))&&m->motion.frames==61&&
        completed_registered_motion_call(s,0,10,p[0x17c3]?2:0)&&!memcmp(a,grab,sizeof(grab))&&
        m->sequence_time<20&&flags==(m->sequence_time>=10?0x800:0);
}

/* 20D398 restores HP and returns false to Take. 23E6B0 must consume
 * that invocation once, then follow the issued C1 across later ticks. */
static int wave_counter_entry(const gh_enemy202_move *s,const uint8_t *p,unsigned rank,int em00,int card)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_hitarea_object *body=&s->enemy->hitareas.units[0];
    const gh_title_player_view *source=NULL;gh_title_player_view *owner=NULL;
    if(rank<2||(!card&&word(p+0x564)!=entry->request.dependency_kind)||half(p+0x640)!=entry->request.entry_number||
       s->damage.phase!=5||s->damage.reacted||s->damage.effect!=0x12||
       word(p+0x17ac)!=half(p+0x54a)||word(p+0x17b4)!=12||
       word(p+0x17c4)!=UINT32_MAX||half(p+0x17c8)||(half(p+0x3ac)&0x12c)||
       !s->enemy->hitareas.created[0]||body->fallback||body->group!=2||
       body->state!=entry->b.init||!body->bytes||body->size<0x64||
       gh_hitarea_object_actor(body,&owner)||owner!=&entry->object.view||
       gh_hitarea_object_last_hit_actor(body,&source)||!source||source!=s->player||!source->bytes||source->size<0x300||
       source->original_vtable214!=0x41d220||word(source->bytes+0x214)!=0x41d220||
       half(source->bytes+0x2fe)!=0x100||
       word(body->bytes+0x40)||half(body->bytes+0x44)!=10||half(body->bytes+0x46)!=0x12||
       word(body->bytes+0x4c)!=12||word(body->bytes+0x60)!=3)return 0;
    /* Opening a C1 clears the previous original_call before its effects
     * are released. The BIND retry validates the outstanding call instead. */
    if(card){
        if(r102_armed_em27(s->enemy,p)&&registered_exchanged_pickup_owner(s,p)){
            if((rank!=2&&rank!=3)||entry->b.init->heat[0x10])return 0;
            if(s->substate67_motion.active)return 1;
            if(word(p+0x16d4)!=0x08000000u||p[0x17c3]>1)return 0;
            const gh_actor_motion *m=s->runtime.motion;
            if(!(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
            if(m->blend_frames==3)return !(half(p+0x3ac)&~0x810u)&&
                completed_registered_motion_call(s,0,3,2u*p[0x17c3])&&
                ((bound_recovery_row(s,0x474)&&completed_interval_sample(m,p,3))||
                 (bound_recovery_row(s,0x4a4)&&completed_interval_sample(m,p,4)));
            if(half(p+0x3ac)&~0x10u)return 0;
            if(m->blend_frames==5)return gh_om363_combo_motion_matches(&entry->initialize.model.model)&&
                completed_interval_sample(m,p,0);
            if(bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8))
                return completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&completed_interval_sample(m,p,1);
            if(half(p+0x3ac))return 0;
            if(bound_recovery_row(s,0x454)||(rank==2&&bound_recovery_row(s,0x3e4)))return
                completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&completed_interval_sample(m,p,0);
            return bound_recovery_row(s,0x4e0)&&completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&
                completed_interval_sample(m,p,3);
        }
        /* 20D398 can interrupt the newly bound 24DA80 recoil. The
         * refund restores the saved HP but leaves the same Give12. */
        if(registered_balcony_unarmed(s,p)){
            if((rank!=2&&rank!=3&&rank!=5)||entry->b.init->heat[0x10]||!gh_enemy_em27_triangle_take(s->enemy,p))return 0;
            return s->substate67_motion.active||gh_enemy_em27_counter_sample(s->enemy,p)||
                ((bound_recovery_row(s,0x2e0)||bound_recovery_row(s,0x2e8))&&
                completed_registered_motion_call(s,0,2,2u*p[0x17c3])&&completed_interval_sample(s->runtime.motion,p,1));
        }
        const int street=(rank==3||rank==5)&&entry->b.work->room==0x101&&
            gh_enemy_em27_wave_counter_owner(&entry->initialize.model.model);
        if((rank!=2&&!street)||entry->b.init->heat[0x10])return 0;
        return s->substate67_motion.active?gh_enemy_em27_triangle_take(s->enemy,p):
            gh_enemy_em27_counter_sample(s->enemy,p);
    }
    if(s->substate67_motion.active)return 1;
    if(em00)return em00_wave_counter_sample(s,p,rank);
    /* A rear evade can start before the previous 26ECD0 timer
     * expires. A new counter still uses the interrupted EC sample. */
    if(s->runtime.motion->flags&0x40u)
        return gh_twin_recovery_flags(s->runtime.motion,p,word(p+0x16d0),0x04200002u)&&
            word(p+0x16d4)==0x08001000u&&
            completed_registered_motion_call(s,0,3,0x40u|2u*p[0x17c3])&&
            gh_twin_rear_evade_sample(s->runtime.motion,p);
    /* The previous C1 can also be 10A8 idle or the 24DD10 front recoil. */
    return (p[0x17c3]<=1&&bound_recovery_row(s,0x10a8)&&
            completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
            s->runtime.motion->motion.frames==121&&!p[0x436]&&
            s->runtime.motion->sequence_time>=0&&s->runtime.motion->sequence_time<120&&
            !half(p+0x3ac)&&completed_interval_sample(s->runtime.motion,p,0))||
           boss_counter_front_recoil(s,p)||
           boss_counter_interrupted_motion(s,p,rank);
}

/* The two 235670 SEQ choices stay bound after a rank change. Check
 * the motion and the published sample before 235D04 or a counter. */
static int arena_rank_grab_sample(const gh_enemy202_move *s,const uint8_t *p,size_t row,unsigned frames)
{
 const gh_actor_motion *m=s->runtime.motion;
 return p[0x17c3]<=1&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
    m->b.resource_bytes>=row+12&&m->motion.frames==frames&&
    m->motion.offset==word(m->b.resource+row)&&
    (m->sequence_offset==word(m->b.resource+row+4)||m->sequence_offset==word(m->b.resource+row+8))&&
    completed_interval_sample(m,p,2);
}

/* 20D398 can refund Give12 during the 23D134 recovery. 23E7F0
 * still consumes the completed 6C row before replacing the motion. */
static int md1_recovery_counter(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_actor_motion *m=s->runtime.motion;
 /* Arena EM03 takes the same 6C recovery on the shared EM04 model. */
 const int arena=arena_unarmed_pair_owner(s,p,1);
 if((!registered_md1_walk_owner(s,p,0)&&!arena)||
    word(p+0x2f4)!=0x7000||p[0x17c3]>1||
    word(p+0x17b4)!=12||word(p+0x17ac)!=half(p+0x54a)||word(p+0x17ac)>half(p+0x548)||
    word(p+0x16d0)!=0x04200002u||word(p+0x16d4)!=0x08000000u||half(p+0x3ac)||
    !(m->sequence_time>=0&&m->sequence_time<m->motion.frames))return 0;
 if(arena&&arena_rank_grab_sample(s,p,0x7cc,61))return 1;
 if(!completed_registered_motion_call(s,0,10,2u*p[0x17c3])||!completed_interval_sample(m,p,0))return 0;
 for(unsigned i=0;i<DEFAULT_6C_COUNT;i++)if(bound_recovery_row(s,default_6c_rows[i]))return 1;
 return 0;
}

/* The original Take counter opens the dodge clip at sample two,
 * then chooses a fresh attack at its SEQ gate. */
static gh_actor_motion_status advance_wave_counter_0023e6b0(gh_enemy202_move *s,uint8_t *p)
{
    enum { OPEN=110, RETARGET, TURN, SAMPLE, ROTATE, TRANSLATE, GIVE, FINISH, BIND };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_boot_work *work=enemy->b.entry.work;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    uint32_t pc=0;
    const int opening_em03=work->room==0x100&&word(p+0x564)==0x203&&
        half(p+0x640)==19&&!p[0x1650];
    const int north=r100_west_em00_patrol(work,p);
    const int boss=r103_arena_boss(&enemy->entry);
    /* Match the unarmed MD0 seek constraints before 23E790 draws. */
    const int em00=actor->size>=0x1898&&!room_pickup_pending(&enemy->timers)&&
        ((gh_actor_motion_registered_md0_wave_counter(&motion->b)&&registered_unarmed_em00_choice_owner(s,p))||
         (arena_em00_unarmed(s,p)&&gh_actor_motion_registered_arena_md0_counter(&motion->b)));
    /* The TXE changes 200 to 227. 43B5C4 and 43B7CC select the same
     * 23E784 draw and 23EE04 exit as unarmed EM00. */
    const int room_exchange=actor->size>=0x1898&&r102_armed_em27(enemy,p)&&registered_exchanged_pickup_owner(s,p);
    const int card=room_exchange||(actor->size>=0x1898&&(registered_unarmed16_owner(s,p)||registered_balcony_unarmed(s,p))&&
        (work->room==0x102?gh_enemy_em27_unarmed_exchange(enemy):gh_enemy_em27_wave_counter_owner(motion->b.model)));
    /* 23E784 reads +6EC. The typed room attachment leaves the raw
     * guest slot clear and still takes the armed 3AC branch. */
    const int armed=room_exchange||(actor->size>=0x1898&&gh_enemy_room363_attached(enemy)&&
        gh_enemy_timers_weapon_kind(&enemy->timers)==0x363&&
        gh_actor_motion_registered_md0_wave_counter(&motion->b));
    const int registered_counter=boss||em00||card||armed;
    /* 43B530[202] and [203] both select 23E7F0, start 2, blend 2.
     * 43B730[202-200] selects the same 23EE04 level-dependent exit. */
    const int released=released_em02_action(s,p,0x7000,0x3ac,0x40000000u,2);
    /* 43B530 and 43B534 share the fixed 23E7F0 C1. Neither draws
     * at 23E790. MD4 can counter a second kick during either front row. */
    const int md4=!released&&unarmed_md4_counter_owner(s,p);
    /* 43B534 selects the fixed 3AC row even with the OM361 attached.
     * The held object still changes the exit at 23EFA0. */
    const int attached=actor->size>=0x1898&&enemy->timers.held&&registered_md1_recovery(s,p)&&registered_md1_attached(&enemy->entry,&enemy->timers)&&
        registered_own_motion_resource(s)&&word(p+0x17ac)==half(p+0x54a)&&word(p+0x17b4)==12;
    const int fixed=(md4||attached||registered_md1_walk_owner(s,p,0)||arena_unarmed_pair_owner(s,p,1))&&
        positive_hp(p)&&p[0x17c3]<=1&&
        ((half(p+0x2f4)==0x7000&&p[0x2f6]<=1)||
         (s->substate67_stage&&(word(p+0x2f4)==0x1500||word(p+0x2f4)==0x1600)));
    if(fixed){
        const int binding=s->substate67_stage==BIND&&s->substate67_motion.active;
        const int entering=word(p+0x2f4)==0x7000&&(!s->substate67_stage||s->substate67_stage==OPEN);
        /* Only validate the previous C1 until the new bind starts. */
        if(!binding&&(entering?(attached?!gh_enemy_em03_opening_counter(enemy):md4?!gh_enemy_md4_interrupted_sample(enemy):
            (!bound_unarmed_melee_pair(s)&&!bound_md1_front_pair(s,p)&&!md1_recovery_counter(s,p))):
            (!completed_registered_motion_call(s,0x40000000u,2,2u*p[0x17c3])||!bound_recovery_row(s,0x3ac))))
            return stop(s,0x23e6b0,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if((!r100_at2_enemy(work,p)&&!r100_at3_enemy(work,p)&&!opening_em03&&!north&&!registered_counter&&!released&&!fixed)||p[0x2f7]||
       word(p+0x6ec)||(!armed&&!(attached&&fixed)&&gh_enemy_timers_weapon_kind(&enemy->timers)))
        return stop(s,0x23e6b0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(registered_counter){
        const gh_actor_motion_bindings *b=&motion->b;
        const unsigned stage=s->substate67_stage;
        const int opening=!p[0x2f6]&&(!stage||stage==OPEN||stage==BIND);
        const int tail=(stage==ROTATE||stage==TRANSLATE||stage==GIVE||(stage>=5&&stage<=38))&&
            (word(p+0x2f4)==0x1600||word(p+0x2f4)==(armed?0x4700u:0x1500u));
        if(actor->size<0x1898||(boss&&p[0x1650]!=15)||!positive_hp(p)||p[0x2f6]>1||
           (!tail&&half(p+0x2f4)!=0x7000)||b->model!=&enemy->entry.initialize.model.model||
           !gh_enemy_entry_model_has_registered_resource(b->model)||b->model->motion_owner!=motion||
           b->work!=work||b->resource!=enemy->entry.resource.bytes||
           b->resource_bytes!=enemy->entry.resource.file_extent||b->resource_bytes<0x3bc||
           b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
           b->borrowed_resource_handle||b->borrowed_resource_snapshot_known||
           (opening&&((stage!=BIND&&s->substate67_motion.active)||!wave_counter_entry(s,p,heat_category(s),em00||armed,card)||
             (armed&&!room_exchange&&stage!=BIND&&motion->blend_frames!=2&&motion->blend_frames!=3)))||
           (!opening&&(!completed_registered_motion_call(s,0x40000000u,2,p[0x17c3]?2:0)||
              (!bound_recovery_row(s,0x3ac)&&(armed||!bound_recovery_row(s,0x3b4))))))
            return stop(s,0x23e6b0,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        put(p+0x16d4,word(p+0x16d4)|0x40000u);
        s->substate67_stage=p[0x2f6]==0?OPEN:p[0x2f6]==1?TURN:GIVE;
    }
    if(s->substate67_stage==OPEN){
        p[0x1864]=0;
        put(p+0x54c,0x40a00000u);
        stamp19_attack_parameters(p,20,0,0x37);
        s->reaction_resource_offset=0x3ac;
        if(!armed&&((r100_at3_enemy(work,p)&&word(p+0x564)==0x200)||north||registered_counter)){
            /* 43B578/57C send both bosses to EM00's 23E784 draw. At heat category three
             * or higher the even draw selects the alternate and cooldown ten. */
            uint32_t draw;
            if(gh_game_mt_next_0030f348(&enemy->entry.b.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!(draw&1u)&&heat_category(s)>=3){
                s->reaction_resource_offset=0x3b4;
                put(p+0x54c,0x41200000u);
            }
        }
        s->substate67_stage=BIND;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        const gh_object_view *resource=&enemy->entry.resource;
        if((registered_counter||fixed)&&call->active){
            const size_t row=s->reaction_resource_offset;
            if((row!=0x3ac&&(fixed||armed||row!=0x3b4))||call->current!=motion||call->complete||!call->release_previous||
               call->next.model!=motion->b.model||call->next.work!=work||
               call->motion_offset!=word(resource->bytes+row)||call->candidate_offset!=word(resource->bytes+row+4)||
               !gh_actor_motion_seek_start_for_motion(&call->next,call->motion_offset,call->candidate_offset,
                  call->start_frame_bits,call->blend_frames,call->flags))
                return stop(s,0x23eca4,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(!call->active){
            const size_t row=s->reaction_resource_offset;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x23eca4,GH_ACTOR_MOTION_BOUNDS);
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                0x40000000u,2,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        s->substate67_stage=RETARGET;
    }
    if(s->substate67_stage==RETARGET){
        if(word(p+0x6f0)||word(p+0x708))
            return stop(s,word(p+0x6f0)?0x1d04d0:0x1d05c0,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_hitarea_object *body=&enemy->hitareas.units[0];
        const gh_title_player_view *source=NULL;
        if(!enemy->hitareas.created[0]||word(p+0x698)||
            (!body->fallback&&(gh_hitarea_object_last_hit_actor(body,&source)||
              (!source&&word(body->bytes+0x34)))))
            return stop(s,0x23ed28,GH_ACTOR_MOTION_UNSUPPORTED);
        if(source){
            float target[3];
            if(!position(source,target))return stop(s,0x23ed40,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(p+0x5d0,target,12);
        }
        put(p+0x5f0,source?10:0);
        p[0x2f6]=1;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const uint32_t remaining=word(p+0x5f0);
        if(remaining){
            float origin[3],target[3],delta;
            memcpy(target,p+0x5d0,12);
            const float rate=number(word(p+0x5a8));
            const float work_rate=number(word((const uint8_t *)work+0x55c));
            const float yaw=number(word(p+0x104));
            fenv_t env;
            if(!position(actor,origin)||!isfinite(rate)||!isfinite(work_rate)||
                !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(rate,number(0x3ec90fdb)),work_rate);
            const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                origin,target,yaw,cap,&delta,&pc);
            float next=status?yaw:add(yaw,delta);
            if(fesetenv(&env)||status||gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,remaining-1u);
            put(p+0x104,bits(next));
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended||(half(p+0x3ac)&0x10u)?FINISH:ROTATE;
    }
    if(s->substate67_stage==FINISH){
        /* 43B780/784 both dispatch to the 23EE04 rank test. */
        const unsigned rank=heat_category(s);
        if(!rank||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t draw=1;
        if(rank>=2&&rank<5&&gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(p+0x17ca,30);
        put(p+0x16dc,0);
        const int follow_up=rank==5||!(draw&3u);
        /* 23EFA0 sends armed actors directly to 47. Both 16 and
         * 47 return at 23EFF8, skipping this tick's root/Give tail. */
        const int weapon_exit=armed||attached;
        enemy_decision(p,0,follow_up?0x16:weapon_exit?0x47:0x15,0);
        s->substate67_stage=follow_up||weapon_exit?5:ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        const gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status formation_attack_peer(gh_enemy202_move *s,uint32_t handle,
    gh_title_player_view *peer,uint32_t pc)
{
    if(!s->targets.resolve)return stop(s,pc,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t frontier=0;
    const gh_player_target_status status=s->targets.resolve(s->targets.context,handle,peer,&frontier);
    if(status)return stop(s,frontier?frontier:pc,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!peer->bytes||peer->size<0x550)return stop(s,pc,GH_ACTOR_MOTION_BOUNDS);
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status turn_formation_target_002a7498(gh_enemy202_move *s,
    uint8_t *p,const gh_title_player_view *target_actor)
{
    const gh_title_player_view *actor=&s->runtime.entry->object.view;
    const gh_boot_work *work=s->runtime.entry->b.work;
    uint32_t pc=0;
    float origin[3],target[3],turn;
    const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
    const float work_rate=number(word((const uint8_t *)work+0x55c));
    fenv_t env;
    if(!position(actor,origin)||!position(target_actor,target)||!isfinite(rate)||
        !isfinite(work_rate)||!set_round(&env,FE_TOWARDZERO))
        return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
    const float cap=mul(mul(rate,0.19634955f),work_rate);
    gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
        origin,target,yaw,cap,&turn,&pc);
    float next=status?0:add(yaw,turn);
    if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_id_angle_reference_001f7d48(next,&next))
        return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x104,bits(next));
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status grab_reach_00270db0(gh_enemy202_move *s,uint8_t *p,int *reached);

static gh_actor_motion_status em0f_create_throw_0026a638(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_actor *enemy=s->enemy;
    gh_om_factory *factory=s->projectile_factory;
    const unsigned hand=p[0x17c3]!=0;
    const size_t slot=0x6e4+hand*4;
    if(word(p+slot))return GH_ACTOR_MOTION_OK;
    const unsigned part_index=hand?16:10;
    const gh_actor_model *parent=enemy->motion.motion.b.model;
    if(!parent||!factory)return stop(s,0x26a638,GH_ACTOR_MOTION_UNSUPPORTED);
    if(part_index>=parent->part_count)return GH_ACTOR_MOTION_OK;
    const gh_actor_part *part;
    if(gh_actor_model_part_at(parent,part_index,&part)||!part->alias_f0)
        return stop(s,0x26a638,GH_ACTOR_MOTION_BOUNDS);
    gh_om_object *object=NULL;
    gh_scene_placement_status status=gh_om_factory_create_0030fa98(factory,
        &s->projectile_create[hand],0x364,0xffff,&object);
    if(status)return stop(s,factory->frontier?factory->frontier:0x30fa98,
        status==GH_PLACE_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
    if(!object)return GH_ACTOR_MOTION_OK;
    status=gh_om_factory_initialize_runtime_364(factory,object);
    if(status)return stop(s,factory->frontier?factory->frontier:0x1b0de8,
        status==GH_PLACE_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
    gh_om364_state *throw_state=(gh_om364_state *)object->initialization;
    uint8_t *item=object->view.bytes;
    if(!item||!object->view.alias_f0||enemy->entry.handle==0)
        return stop(s,0x1b15c8,GH_ACTOR_MOTION_ARGUMENT);

    memcpy(object->view.alias_f0,part->alias_f0,12);
    memcpy(item+0x490,part->alias_f0,12);
    memset(item+0x100,0,12);
    put(item+0x660,1);
    put_half(item+0x664,(uint16_t)(half(p+0x424)+0x11u));
    item[0x666]=0;
    put(item+0x600,enemy->entry.handle);
    put(item+0x604,part_index);
    put(item+0x610,hand?0x3dcccccdu:0xbdcccccdu);
    put(item+0x614,0xbe4ccccdu);
    put(item+0x618,0xbd4ccccdu);
    memset(item+0x620,0,12);
    throw_state->parent=parent;
    throw_state->parent_handle=enemy->entry.handle;
    put(p+slot,object->handle);
    put(p+0x1714,0x43160000);
    return GH_ACTOR_MOTION_OK;
}


static gh_actor_motion_status em0f_release_throw(gh_enemy202_move *s,uint8_t *p,unsigned hand,int close)
{
    const size_t slot=0x6e4+hand*4;
    const uint32_t handle=word(p+slot);
    if(!handle)return GH_ACTOR_MOTION_OK;
    gh_om_factory *factory=s->projectile_factory;
    const uint32_t original=close?0x26a938u:0x26a838u;
    void *registered=NULL;
    if(!factory||gh_room_object_lookup(factory->bindings.pools,handle,GH_ROOM_OBJECT_OM,factory,&registered))
        return stop(s,original,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_om_object *object=registered;
    if(!object||!object->registered||!object->runtime_created||object->runtime_kind!=0x364||
       object->view.original_vtable214!=0x4282f0||!object->initialization||
       object->view.size!=0x680||!object->view.bytes)
        return stop(s,original,GH_ACTOR_MOTION_ARGUMENT);
    gh_om364_state *throw_state=(gh_om364_state *)object->initialization;
    uint8_t *item=object->view.bytes;
    if(throw_state->parent_handle!=s->enemy->entry.handle||word(item+0x600)!=s->enemy->entry.handle||
       !throw_state->fuse_sound_submitted||!item[0x667])
        return stop(s,0x1b1760,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_game_mt *random=&s->enemy->b.entry.init->random;
    gh_game_mt next=*random;
    uint32_t draw[3]={0};
    const unsigned count=close?3:2;
    for(unsigned i=0;i<count;++i){
        if(gh_game_mt_next_0030f348(&next,&draw[i]))
            return stop(s,0x31d020,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    const float distance=number(word(p+0x618));
    if(!isfinite(distance)||distance<0)return stop(s,original,GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,original,GH_ACTOR_MOTION_CALLEE);
    float speed=mul(sub(sqrtf(distance),3.0f),0.02f);
    if(speed<0.05f)speed=0.05f;
    const float local[3]={mul(number(gh_frame_jitter_bits_0031d020_word(draw[0])),0.02f),
        add(mul(number(gh_frame_jitter_bits_0031d020_word(draw[1])),0.01f),close?0.2f:0.3f),
        close?mul(number(gh_frame_jitter_bits_0031d020_word(draw[2])),0.02f):speed};
    float velocity[3];
    for(unsigned k=0;k<3;++k){
        velocity[k]=add(add(mul(number(word(p+0x80+k*4)),local[0]),
            mul(number(word(p+0x90+k*4)),local[1])),mul(number(word(p+0xa0+k*4)),local[2]));
    }
    if(fesetenv(&env)||!isfinite(velocity[0])||!isfinite(velocity[1])||!isfinite(velocity[2]))
        return stop(s,0x1f8350,GH_ACTOR_MOTION_CALLEE);
    float yaw;
    uint32_t pc=0;
    if(gh_game_angle_001f8180(velocity[0],velocity[2],&yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
    *random=next;
    put(p+slot,0);
    put(item+0x600,0);
    memcpy(item+0x640,velocity,12);
    put(item+0x630,0x43160000);
    put(item+0x104,bits(yaw));
    put(item+0x650,0x3f060a92);
    put(item+0x24c,0x3f800000);
    put(item+0x250,word(item+0x250)&~0x10u);
    item[0x666]=0;
    throw_state->parent=NULL;
    throw_state->parent_handle=0;
    return GH_ACTOR_MOTION_OK;
}


/* Original EM0F 22ACE0 selects long or close launch and tracks the target. */
static gh_actor_motion_status advance_em0f_substate34_0022ace0(gh_enemy202_move *s,uint8_t *p)
{
    enum { SELECT=201, BIND, TRACK, SAMPLE, CHOOSE, ROTATE, TRANSLATE, THROW };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    uint32_t pc=0;
    if(!r101_arena_em0f(enemy)||p[0x2f7]>1)
        return stop(s,0x22ace0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        s->substate67_stage=p[0x2f6]==0?SELECT:p[0x2f6]==1?TRACK:THROW;
    }
    if(s->substate67_stage==SELECT){
        const float distance=number(word(p+0x618));
        const unsigned heat=heat_category(s);
        if(!heat||!isfinite(distance))return stop(s,0x22ad10,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned close=distance<16.0f||(distance<=64.0f&&(draw&1u));
        p[0x2f7]=(uint8_t)close;
        s->reaction_resource_offset=close?0xdd0:0xdc4;
        s->substate67_stage=BIND;
    }
    if(s->substate67_stage==BIND){
        const gh_object_view *resource=&enemy->entry.resource;
        const size_t motion_row=s->reaction_resource_offset;
        const size_t sequence=motion_row+(motion_row==0xdc4&&heat_category(s)==5?8:4);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<sequence+4||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x22ae20,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+motion_row),word(resource->bytes+sequence),
                0,3,p[0x17c3]?2:0,0);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f0,100);
        put(p+0x5fc,0);
        ++p[0x2f6];
        s->substate67_stage=TRACK;
    }
    if(s->substate67_stage==TRACK){
        put(p+0x16dc,100);
        put(p+0x16e0,150);
        const uint32_t tracking=word(p+0x5f0);
        if(tracking){
            float from[3],to[3],delta,yaw=number(word(p+0x104));
            const float rate=number(word(p+0x5a8));
            const float work_rate=number(word((const uint8_t *)work+0x55c));
            fenv_t env;
            if(!position(actor,from)||!position(s->player,to)||!isfinite(rate)||!isfinite(work_rate)||
               !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(rate,number(0x3e490fdb)),work_rate);
            const gh_player_target_status steer=gh_player_target_angle_002da038(
                s->elf,s->elf_bytes,from,to,yaw,cap,&delta,&pc);
            if(!steer)yaw=add(yaw,delta);
            if(fesetenv(&env)||steer)return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(yaw,&yaw))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(yaw));
            put(p+0x5f0,tracking-1);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=THROW;
    }
    if(s->substate67_stage==THROW){
        const unsigned flags=half(p+0x3ac);
        if(flags&1u){
            const gh_actor_motion_status status=em0f_create_throw_0026a638(s,p);
            if(status)return status;
        }
        if((flags&2u)&&p[0x2f6]<=1){
            for(unsigned hand=0;hand<2;++hand){
                const gh_actor_motion_status status=em0f_release_throw(s,p,hand,p[0x2f7]!=0);
                if(status)return status;
            }
        }
        if(flags&3u)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}


/* 271148 uses 2DC5E0 for EM0F and 2DC260 for the ordinary Devil offer. */
static gh_actor_motion_status em0f_lunge_offer_00271148(gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_title_player_view *actor=&entry->object.view;
    const gh_title_player_view *player=s->player;
    const gh_game_init_state *init=entry->b.init;
    if(!player||!player->bytes||player->size<0x15f8)
        return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
    const float cooldown=number(word(player->bytes+0x54c));
    const float distance=number(word(p+0x618));
    if(!isfinite(cooldown)||!isfinite(distance))
        return stop(s,0x271148,GH_ACTOR_MOTION_UNSUPPORTED);
    if(cooldown>0||word(player->bytes+0x6a0)||distance>=4)
        return GH_ACTOR_MOTION_OK;
    float from[3],to[3],angle;
    uint32_t pc=0;
    if(!position(player,from)||!position(actor,to))
        return stop(s,0x271148,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,from,to,
         number(word(player->bytes+0x104)),number(0x40490fdb),&angle,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(ordered_abs(angle)<1.7453293f||ordered_abs(sub(from[1],to[1]))>0.5f||
       !positive_hp(player->bytes)||(word(player->bytes+0x15f4)&0x400000u)||
       (int32_t)word(init->enemies+0x514)>0||init->enemies[0x53c])
        return GH_ACTOR_MOTION_OK;
    if(!s->grab_buttons)return stop(s,0x1f7858,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_action_set_request request={.priority=11,.life=12,
        .callback_id=word(p+0x564)==0x20f?0x2dc670:0x2dc2f0,.argument=entry->object.view.bytes};
    int emitted;
    unsigned slot;
    if(gh_action_button_set_001f7858(s->grab_buttons,&request,&emitted,&slot,&pc))
        return stop(s,pc?pc:0x1f7858,GH_ACTOR_MOTION_UNSUPPORTED);
    return GH_ACTOR_MOTION_OK;
}


/* Original EM0F approach attack, 239B88. */
static gh_actor_motion_status advance_em0f_substate63_00239b88(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=201, SET_LUNGE, STEER, DISABLE_SOLID, SAMPLE, MOVE, ROTATE, TRANSLATE, OFFER, REACH, GRAB };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    uint32_t pc=0;
    if(!r101_arena_em0f(enemy)||p[0x2f7]||p[0x2f6]>7)
        return stop(s,0x239b88,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        static const unsigned phase_stage[]={BIND,STEER,BIND,DISABLE_SOLID,BIND,DISABLE_SOLID,BIND,DISABLE_SOLID};
        s->substate67_stage=phase_stage[p[0x2f6]];
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        const gh_object_view *resource=&enemy->entry.resource;
        const size_t row=0x1034u+(p[0x2f6]>>1)*8u;
        if(!call->active){
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x239bd4,GH_ACTOR_MOTION_BOUNDS);
            p[0x1864]=0;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                0,p[0x2f6]?3:5,p[0x17c3]?2:0,0);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(p[0x2f6]==2)s->substate67_stage=SET_LUNGE;
        else{
            ++p[0x2f6];
            s->substate67_stage=p[0x2f6]>=5?DISABLE_SOLID:STEER;
        }
    }
    if(s->substate67_stage==SET_LUNGE){
        const float behind_player[3]={0,0,-0.6f};
        float transform[16],target[4],origin[3];
        memcpy(transform,s->player->bytes+0x80,sizeof(transform));
        if(!position(actor,origin)||gh_scene_at_apply_world_001508d8(transform,behind_player,target))
            return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x239cdc,GH_ACTOR_MOTION_CALLEE);
        const float velocity_x=mul(sub(target[0],origin[0]),number(0x3e4ccccc));
        const float velocity_z=mul(sub(target[2],origin[2]),number(0x3e4ccccc));
        if(fesetenv(&env))return stop(s,0x239cdc,GH_ACTOR_MOTION_CALLEE);
        memcpy(p+0x580,target,12);
        put(p+0x590,bits(velocity_x));
        put(p+0x594,0);
        put(p+0x598,bits(velocity_z));
        put(p+0x600,0x40a00000);
        s->substate67_stage=STEER;
    }
    if(s->substate67_stage==DISABLE_SOLID&&p[0x2f6]==7){
        /* 239B88 phase 7 disables its solid before turning and sampling. */
        if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=STEER;
    }
    if(s->substate67_stage==STEER){
        float origin[3],target[3],delta,yaw=number(word(p+0x104));
        const float rate=number(word(p+0x5a8));
        fenv_t env;
        if(!position(actor,origin)||!position(s->player,target)||!isfinite(rate)||
           !set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=mul(p[0x2f6]==2?number(0x40490fdb):mul(rate,number(0x3e490fdb)),
            number(word((const uint8_t *)work+0x55c)));
        const gh_player_target_status steer=gh_player_target_angle_002da038(
            s->elf,s->elf_bytes,origin,target,yaw,cap,&delta,&pc);
        if(!steer)yaw=add(yaw,delta);
        if(fesetenv(&env)||steer)return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(yaw,&yaw))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(yaw));
        if(p[0x2f6]==2){
            ++p[0x2f6];
            s->substate67_stage=DISABLE_SOLID;
        }else s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==DISABLE_SOLID){
        if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        const int lunging=p[0x2f6]==3;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(p[0x2f6]==7&&ended)s->substate67_stage=REACH;
        else{
            if(ended&&!lunging)++p[0x2f6];
            s->substate67_stage=lunging?MOVE:ROTATE;
        }
    }
    if(s->substate67_stage==MOVE){
        float origin[3];
        const float rate=number(word(p+0x5a8));
        fenv_t env;
        if(!position(actor,origin)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x239dd4,GH_ACTOR_MOTION_UNSUPPORTED);
        origin[0]=add(origin[0],mul(number(word(p+0x590)),rate));
        origin[2]=add(origin[2],mul(number(word(p+0x598)),rate));
        const float remaining=sub(number(word(p+0x600)),rate);
        if(fesetenv(&env))return stop(s,0x239dd4,GH_ACTOR_MOTION_CALLEE);
        put(actor->alias_f0,bits(origin[0]));
        put(actor->alias_f0+8,bits(origin[2]));
        put(p+0x600,bits(remaining));
        if(remaining<=0)++p[0x2f6];
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=p[0x2f6]>=5?OFFER:5;
    }
    if(s->substate67_stage==OFFER){
        const gh_actor_motion_status status=em0f_lunge_offer_00271148(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    if(s->substate67_stage==REACH){
        int reached;
        gh_actor_motion_status status=grab_reach_00270db0(s,p,&reached);
        if(status)return status;
        if(reached){
            enemy_decision(p,0,0x64,0);
            s->substate67_stage=GRAB;
        }else{
            status=choose_after_substate_002705d8(s,p);
            if(status)return status;
            s->substate67_stage=5;
        }
    }
    if(s->substate67_stage==GRAB){
        if(!s->player_grab)return stop(s,0x129718,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=s->player_grab(s->player_grab_context,enemy,9,&pc);
        if(status)return stop(s,pc?pc:0x129718,status);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* EM02 selector18 binds its own kick/capture clip and original Give 4A. */
static gh_actor_motion_status advance_formation_em02_00223470(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=245, TRACK, STEP, CHOOSE, ROTATE, TRANSLATE, EFFECT, GIVE, RECHECK, FINISH };
    gh_enemy_actor *enemy=s->enemy;
    const gh_boot_work *work=enemy->entry.b.work;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    const uint32_t dependency=word(p+0x564);
    const int west_em02=dependency==0x202&&
        (r100_at2_formation(work,p)||r100_at2_enemy(work,p)||r100_at3_enemy(work,p));
    const int capture=(dependency==0x202||dependency==0x203)&&
        registered_em02_capture(s,p,p[0x2f6]!=0||s->substate67_stage>BIND);
    const int opening_em03=work->room==0x100&&dependency==0x203&&half(p+0x640)==19&&!p[0x1650];
    if((!west_em02&&!opening_em03&&!capture)||p[0x2f7])
        return stop(s,0x223470,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        s->substate67_stage=p[0x2f6]==0?BIND:p[0x2f6]==1?TRACK:GIVE;
    }
    if(s->substate67_stage==BIND){
        const gh_object_view *resource=&enemy->entry.resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const unsigned heat=heat_category(s);
            const size_t sequence=heat==5?0x6f0:0x6ec;
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<sequence+4||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x2234e0,GH_ACTOR_MOTION_BOUNDS);
            p[0x1864]=0;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+0x6e8),word(resource->bytes+sequence),
                0,3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f4,0);put(p+0x5fc,0);put(p+0x5f0,15);put(p+0x16dc,0);
        ++p[0x2f6];
        s->substate67_stage=TRACK;
    }
    if(s->substate67_stage==TRACK){
        const uint32_t tracking=word(p+0x5f0);
        if(tracking){
            gh_actor_motion_status status=turn_formation_target_002a7498(s,p,s->player);
            if(status)return status;
            put(p+0x5f0,tracking-1);
        }
        s->substate67_stage=STEP;
    }
    if(s->substate67_stage==STEP){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(ended)put(p+0x16dc,0);
        s->substate67_stage=ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        int chosen;
        gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
        if(status)return status;
        if(chosen){s->substate67_stage=5;return advance_state0_tail(s,p);}
        status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=EFFECT;
    }
    if(s->substate67_stage==EFFECT){
        if(!word(p+0x5f4)&&(half(p+0x3ac)&2u)){
            gh_effect_create_bindings bindings=s->impact_bindings;
            if(!bindings.storage.effects||bindings.work!=work)
                return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
            bindings.model=motion->b.model;
            gh_effect_create_call *effect=&s->death_effect_create;
            if(!effect->active||effect->complete){
                const gh_effect_create_request request={.bank=0x58,.index=0x29,
                    .actor=actor,.mode=0,.selector=-1};
                if(gh_effect_create_begin(effect,&request))
                    return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            if(gh_game_effect_create_00306528(effect,&bindings)||!effect->complete)
                return stop(s,effect->frontier?effect->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f4,1);
        }
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        stamp19_attack_parameters(p,0,0xf,0x4a);
        if(half(p+0x3ac)&1u){
            gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
        }
        s->substate67_stage=RECHECK;
    }
    if(s->substate67_stage==RECHECK){
        const unsigned heat=heat_category(s);
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(heat>=3&&(half(p+0x3ac)&0x10u)&&!(number(word(p+0x17cc))>0)){
            int chosen;
            gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
            if(status)return status;
            if(chosen){s->substate67_stage=5;return advance_state0_tail(s,p);}
        }
        s->substate67_stage=FINISH;
    }
    if(s->substate67_stage==FINISH){
        if(half(p+0x3ac)&3u)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static int registered_linked_motion_owner(const gh_enemy202_move *s,const uint8_t *p,size_t row_end)
{
    const gh_enemy_entry *entry=&s->enemy->entry;
    const gh_actor_motion *motion=&s->enemy->motion.motion;
    const gh_object_view *resource=&entry->resource;
    return s->runtime.entry==entry&&s->runtime.motion==motion&&
        entry->object.view.bytes==p&&registered_motion(&s->runtime)&&
        motion->b.model==&entry->initialize.model.model&&
        resource->kind==entry->request.object_kind&&resource->file_extent_known&&
        resource->file_extent>=row_end&&resource->file_extent<=resource->size&&
        motion->b.resource_bytes==resource->file_extent;
}

static int registered_linked_turn_effect(const gh_enemy202_move *s,const uint8_t *p,const uint8_t **record)
{
    *record=NULL;
    if(!s->enemy||s->pending_ai_pc!=0x230f20||!registered_linked_motion_owner(s,p,0x1c0))return 0;
    const gh_object_view *resource=&s->enemy->entry.resource;
    const gh_actor_motion *motion=&s->enemy->motion.motion;
    const size_t sequence=word(resource->bytes+0x1bc);
    if(!motion->bound||!motion->complete||!motion->sequence_valid||
       motion->motion.offset!=word(resource->bytes+0x1b8)||motion->sequence_offset!=sequence||
       sequence>resource->file_extent||resource->file_extent-sequence<0x20)return 0;
    const uint8_t *seq=resource->bytes+sequence;
    const size_t offset=half(seq+0x14);
    if(memcmp(seq,"SEQ\0",4)||seq[0x1c]!=1||half(seq+0x16)!=1||
       offset>resource->file_extent-sequence||resource->file_extent-sequence-offset<12)return 0;
    const uint8_t *source=seq+offset;
    if(word(source)!=UINT32_MAX||source[7]!=0x58||source[8]!=2||source[9]||source[10]!=1)return 0;
    /* 230F9C selects 1B8/1BC for the card carrier too. The 2C8978 queue
     * retains frame 32 in +41C even after +430 has advanced. Only this
     * issued 2A8578 invocation may reach the common part-zero 306900 call. */
    if(half(p+0x3ae)&&gh_effect_registered_r101_em27_short_owner(motion->b.model,&s->runtime.entry->object.view)){
        const unsigned flags=motion->original_call.flags;
        if(word(p+0x2f4)!=0x00014200u||half(p+0x3ae)!=1||s->death_effect_cursor>1||
           (flags!=0&&flags!=2)||!completed_registered_motion_call(s,0,5,flags)||
           half(source+4)!=32||source[6]!=0x80||source[11]||motion->sequence_stage||
           !motion->sequence_effect_gate||!(p[0x410]&0x80)||word(p+0x41c)!=bits(motion->sequence_time)||
           !isfinite(motion->sequence_window)||!(motion->sequence_time>=32.0f&&
           motion->sequence_time<32.0f+motion->sequence_window))return 0;
    }
    *record=source;return 1;
}

/* Matched cEm00_stepTurnToLinkedObject: ordinary dependencies use 1B8/1BC.
 * 213/217's separate 2F6C/2F70 and fx6 path remains unsupported here. */
static gh_actor_motion_status advance_formation_00230f20(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=230, TRACK, STEP, CHOOSE, ROTATE, TRANSLATE, MARKERS, SOLID, GIVE };
    gh_enemy_actor *enemy=s->enemy;
    const gh_boot_work *work=enemy->entry.b.work;
    gh_title_player_view *actor=&enemy->entry.object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    const int opening_actor=work&&work->room==0x100&&half(p+0x2fe)==0x202&&
        word(p+0x564)==0x200&&half(p+0x640)==20&&!p[0x1650]&&!word(p+0x16c4)&&
        half(p+0x2f4)==0x4200&&p[0x2f6]<=1&&!p[0x2f7];
    int opening_pair=0;
    if(opening_actor){
        const uint32_t partner=word(p+0x17a0);
        gh_title_player_view peer={0};
        uint32_t target_pc=0;
        const int resolved=partner&&s->targets.resolve&&
            !s->targets.resolve(s->targets.context,partner,&peer,&target_pc);
        const int peer_match=resolved&&peer.bytes&&peer.size>=0x642&&
            peer.original_vtable214==0x4479c8&&half(peer.bytes+0x2fe)==0x202&&
            word(peer.bytes+0x564)==0x203&&half(peer.bytes+0x640)==19;
        /* This marker clears the partner after it starts the paired response. */
        opening_pair=peer_match||(!partner&&p[0x2f6]==1&&word(p+0x5f4)==1);
    }
    const uint32_t dependency=word(p+0x564);
    const int registered_ordinary=dependency!=0x213&&dependency!=0x217&&
        registered_linked_motion_owner(s,p,0x1c0);
    if((!registered_ordinary&&(dependency!=0x200||
        (!r100_at2_formation(work,p)&&!opening_pair)))||p[0x2f7])
        return stop(s,0x230f20,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        gh_actor_motion_status status=enemy_attack_record_contact_00262a10(s,p);
        if(status)return status;
        s->substate67_stage=p[0x2f6]==0?BIND:p[0x2f6]==1?TRACK:MARKERS;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        const gh_object_view *resource=&enemy->entry.resource;
        if(!call->active){
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0x1c0||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x230fb8,GH_ACTOR_MOTION_BOUNDS);
            p[0x1864]=0;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+0x1b8),word(resource->bytes+0x1bc),
                0,5,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f0,22);put(p+0x5f8,15);put(p+0x5f4,0);put(p+0x5fc,0);
        ++p[0x2f6];
        s->substate67_stage=TRACK;
    }
    if(s->substate67_stage==TRACK){
        const uint32_t delay=word(p+0x5f8),tracking=word(p+0x5f0);
        const uint32_t handle=word(p+0x17a0);
        if(tracking&&(handle||delay<=1)){
            const gh_title_player_view *target_actor=s->player;
            gh_title_player_view peer;
            if(handle){
                gh_actor_motion_status status=formation_attack_peer(s,handle,&peer,0x231060);
                if(status)return status;
                target_actor=&peer;
            }
            gh_actor_motion_status status=turn_formation_target_002a7498(s,p,target_actor);
            if(status)return status;
        }
        if(delay)put(p+0x5f8,delay-1);
        if(tracking)put(p+0x5f0,tracking-1);
        s->substate67_stage=STEP;
    }
    if(s->substate67_stage==STEP){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=MARKERS;
    }
    if(s->substate67_stage==MARKERS){
        if((half(p+0x3ac)&2u)&&!word(p+0x5f4)){
            const uint32_t handle=word(p+0x17a0);
            if(handle){
                gh_title_player_view peer;
                gh_actor_motion_status status=formation_attack_peer(s,handle,&peer,0x26ec60);
                if(status)return status;
                uint8_t *chosen=peer.bytes;
                if(half(chosen+0x2fe)==half(p+0x2fe)&&!chosen[0x2f4]&&
                   number(word(chosen+0x54c))<=0){
                    chosen[0x2f4]=chosen[0x2f6]=chosen[0x2f7]=0;
                    chosen[0x2f5]=0x65;
                }
            }
            put(p+0x5f4,1);
            put(p+0x17a0,0);
        }
        s->substate67_stage=SOLID;
    }
    if(s->substate67_stage==SOLID){
        if((half(p+0x3ac)&0x20u)&&
           (!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc)))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        const unsigned flags=half(p+0x3ac);
        if(flags&1u){
            stamp19_attack_parameters(p,30,2,0x3e);
            const gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
        }
        if(flags&3u)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* 26EC60 replaces only the action bytes. Authenticate the interrupted
 * call before 231254 clears its receipt. 221F1C, 222090/C8 and both
 * final combo calls at 2227C0/22285C pass T1=0, so 2A85B8 releases. */
static int linked_partner_predecessor(const gh_enemy202_move *s,const uint8_t *p,uint16_t flags)
{
    if(s->runtime.entry->request.dependency_kind==0x203){
        /* 26EC60 can also take this partner during phase 5. Its phase 4
         * bind uses 4CC/4D0 with the same two-frame release as phase 6. */
        if(bound_recovery_row(s,0x4cc)||bound_recovery_row(s,0x4e0))
            return !word(p+0x6ec)&&completed_registered_motion_call(s,0,2,flags);
        /* Both ordinary 233738 choices (2338DC/233A80) issue a releasing
         * blend 3. Neither 26EC60 nor 2311A8 tests the outgoing SEQ mask. */
        if(bound_recovery_row(s,0x474)||bound_recovery_row(s,0x4a4))
            return !word(p+0x6ec)&&completed_registered_motion_call(s,0,3,flags);
        /* 26EC60 may interrupt a live 21F658 attack. Its alternate
         * SEQ is still bound when 231254 releases the outgoing call. */
        if(!flags&&!word(p+0x6ec)&&bound_unarmed_melee_pair(s))return 1;
        return bound_recovery_row(s,0x4b8)&&completed_registered_motion_call(s,0,10,flags);
    }
    if(!completed_registered_motion_call(s,0,10,flags))return 0;
    /* 26EC60 can interrupt an arena chase before 231254 releases C0/C4.
     * The previous sequence sample belongs to this actor's own MD0. */
    if(s->runtime.entry->request.appearance==6){
        const gh_actor_motion *m=s->runtime.motion;
        const int chase=bound_recovery_row(s,0xb0);
        const int grab=bound_attack_pair(s,(const uint16_t[]){0x50c},1);
        if(chase||grab)return registered_unarmed_em00_choice_owner(s,p)&&
            m->sequence_time>=0&&m->sequence_time<m->motion.frames&&(!grab||m->motion.frames==61)&&
            completed_interval_sample(m,p,grab?4:0);
    }
    if(s->runtime.entry->request.appearance==6&&
       bound_attack_pair(s,(const uint16_t[]){0x138},1)){
        /* 26EC60 can also select this actor during the 138 swing.
         * Its two SEQs retain the eight intervals until 231254. */
        const gh_actor_motion *m=s->runtime.motion;
        return registered_unarmed_em00_choice_owner(s,p)&&m->motion.frames==96&&
            m->sequence_time>=0&&m->sequence_time<96&&completed_interval_sample(m,p,8);
    }
    if(bound_recovery_row(s,0xc0)){
        const gh_actor_motion *m=s->runtime.motion;
        return s->runtime.entry->request.appearance==6&&registered_unarmed_em00_choice_owner(s,p)&&
            m->motion.frames==36&&m->sequence_time>=0&&m->sequence_time<36&&completed_interval_sample(m,p,0);
    }
    for(unsigned i=0;i<DEFAULT_6C_COUNT;i++)
        if(bound_recovery_row(s,default_6c_rows[i]))return 1;
    return registered_unarmed_em00_choice_owner(s,p)&&bound_em00_attack_pair(s);
}

static int registered_linked_partner(const gh_enemy202_move *s,const uint8_t *p,int binding)
{
    const gh_enemy_entry *entry=&s->enemy->entry;
    const gh_actor_motion *motion=&s->enemy->motion.motion;
    const gh_actor_motion_call *call=&s->substate67_motion;
    const gh_enemy_request *request=&entry->request;
    const int em03=request->dependency_kind==0x203;
    const int balcony=word(p+0x564)==0x227;
    const int opening_partner=em03&&entry->b.work&&r101_em03_stamp0(entry->b.work->room,p);
    const int arena=request->dependency_kind==0x200&&request->appearance==6;
    if(balcony){
        if(!registered_balcony_unarmed(s,p)||p[0x1864]>1)return 0;
    }else if(!entry->b.work||entry->b.work->room!=0x101||request->dependency_flags||
       request->flags!=(em03&&!opening_partner?1u:0u)||(!arena&&request->appearance!=(opening_partner?1:em03?0:4))||
       half(p+0x640)!=request->entry_number||p[0x1650]!=request->appearance||
       !gh_enemy202_is_room_supported_profile(request,entry->b.work->room))return 0;
    if(!registered_linked_motion_owner(s,p,0x1c8)||
       !own_motion_resource(&motion->b)||!gh_enemy_entry_model_has_registered_resource(motion->b.model))
        return 0;
    const uint16_t flags=p[0x17c3]?2:0;
    if(!binding)return bound_recovery_row(s,0x1c0)&&completed_registered_motion_call(s,0,10,flags);
    if(!call->active){
        if(!balcony)return linked_partner_predecessor(s,p,flags);
        /* 439090[227-20A] targets 231214. The leader has already
         * written 6500. Authenticate the interrupted C1 until 231254
         * releases it, including chase and the exit from 23AFD8. */
        const uint8_t *r=entry->resource.bytes;
        if(p[0x17c3]>1||!completed_registered_motion_call(s,0,10,flags))return 0;
        const int chase=bound_recovery_row(s,0xc0);
        if(chase||bound_recovery_row(s,0x3a4))
            return motion->motion.frames==(chase?36u:16u)&&
                motion->sequence_time>=0&&motion->sequence_time<motion->motion.frames&&
                completed_interval_sample(motion,p,0);
        for(unsigned i=0;i<DEFAULT_6C_COUNT;i++)
            if(bound_recovery_row(s,default_6c_rows[i]))return completed_interval_sample(motion,p,0);
        const gh_em27_short_attack *short_pair=gh_em27_short_pair(r,entry->resource.file_extent,
            motion->motion.offset,motion->sequence_offset,NULL);
        if(short_pair)return motion->motion.frames==short_pair->frames&&
            completed_interval_sample(motion,p,short_pair->intervals);
        if(entry->resource.file_extent>=0x144&&motion->motion.offset==word(r+0x138))
            return (motion->sequence_offset==word(r+0x13c)||motion->sequence_offset==word(r+0x140))&&
                motion->motion.frames==96&&completed_interval_sample(motion,p,8);
        return entry->resource.file_extent>=0x6c4&&
            motion->motion.offset==word(r+0x6b8)&&motion->sequence_offset==word(r+0x6c0)&&
            motion->motion.frames==176&&completed_interval_sample(motion,p,6);
    }
    return recovery_call_has_row(s,0x1c0)&&!call->complete&&call->release_previous&&
        call->next.model==motion->b.model&&call->next.work==entry->b.work&&own_motion_resource(&call->next)&&
        call->next.resource_bytes==entry->resource.file_extent&&!call->start_frame_bits&&
        call->blend_frames==10&&call->flags==flags;
}

/* 26EC60's selected cEm00 partner uses the original 1C0/1C4 response. */
/* The partner executes from its own 6500 state. 230F20 can already have
 * released the link. Check the recipient's model and C1, not the sender's. */
static int registered_formation_recipient(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion_bindings *b=&s->runtime.motion->b;
    if(!gh_enemy_entry_model_has_registered_resource(b->model)||b->model->motion_owner!=s->runtime.motion||
       b->borrowed_resource_owner||b->borrowed_resource_entry||b->borrowed_resource_pools||
       b->borrowed_resource_handle||b->borrowed_resource_snapshot_known||word(p+0x6ec))return 0;
    const unsigned md=s->runtime.entry->initialize.model.occurrence;
    switch(word(p+0x564)){
    case 0x200:return registered_unarmed_em00_choice_owner(s,p)||arena_em00_unarmed(s,p);
    case 0x202:return md==4&&registered_canonical_em02_grab_owner(s,p);
    case 0x203:return md==1&&registered_canonical_em02_grab_owner(s,p);
    case 0x20a:return md==2&&registered_em0a_locomotion_owner(s,p);
    default:return 0;
    }
}

static gh_actor_motion_status advance_formation_partner_002311a8(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=239, VOICE, STEP, CHOOSE=PARTNER_CHOOSE, ROTATE, TRANSLATE };
    gh_enemy_actor *enemy=s->enemy;
    const gh_boot_work *work=enemy->entry.b.work;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    const int opening_partner=work&&work->room==0x100&&actor->original_vtable214==0x4479c8&&
        half(p+0x2fe)==0x202&&word(p+0x564)==0x203&&half(p+0x640)==19&&
        !p[0x1650]&&!word(p+0x16c4)&&half(p+0x2f4)==0x6500&&p[0x2f6]<=1&&!p[0x2f7];
    /* 2705D8 may have committed a new state before a paused root update. */
    const uint32_t dependency=word(p+0x564);
    const unsigned row=gh_enemy_partner_row(dependency);
    const int registered=registered_linked_motion_owner(s,p,row+8);
    const int recipient=registered&&registered_formation_recipient(s,p);
    const int response=recipient&&bound_recovery_row(s,row)&&!(motion->original_call.flags&~2u)&&
        completed_registered_motion_call(s,0,10,motion->original_call.flags);
    const int resumed=response&&s->substate67_stage>=CHOOSE&&s->substate67_stage<=TRANSLATE;
    const unsigned stage=s->substate67_stage?s->substate67_stage:(p[0x2f6]?STEP:BIND);
    const int linked=(work&&work->room==0x101&&(dependency==0x200||dependency==0x203))||
        dependency==0x227;
    const int registered_partner=linked?
        (stage<BIND||stage>CHOOSE||word(p+0x2f4)==(stage<=VOICE?0x6500u:0x16500u))&&
        registered_linked_partner(s,p,stage==BIND):
        (registered&&(dependency==0x214||dependency==0x215))||
        (recipient&&half(p+0x2f4)==0x6500&&
         ((!p[0x2f6]&&(s->substate67_stage!=VOICE||response))||(p[0x2f6]==1&&response)));
    if(!resumed&&((!registered_partner&&!r100_at2_formation(work,p)&&!opening_partner)||p[0x2f7]))
        return stop(s,0x2311a8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage)
        s->substate67_stage=p[0x2f6]==0?BIND:p[0x2f6]==1?STEP:5;
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        const gh_object_view *resource=&enemy->entry.resource;
        if(!call->active){
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x231268,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        s->substate67_stage=VOICE;
    }
    if(s->substate67_stage==VOICE){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=actor,
            .bank=1,.program=(int16_t)half(p+0x424)};
        uint32_t handle;
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&cue,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        put(p+0x54c,0x40000000u);
        ++p[0x2f6];
        s->substate67_stage=STEP;
    }
    if(s->substate67_stage==STEP){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* Original 270DB0 reach test, including the registered EM20 size. The
 * short ray consults the canonical scene owner with the original mask. */
static gh_actor_motion_status grab_reach_00270db0(gh_enemy202_move *s,uint8_t *p,int *reached)
{
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_title_player_view *actor=&runtime->entry->object.view;
    const gh_title_player_view *player=s->player;
    const gh_boot_work *work=runtime->entry->b.work;
    *reached=0;
    if(!player||!player->bytes||player->size<0x15f8)
        return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
    const float cooldown=number(word(player->bytes+0x54c));
    if(!isfinite(cooldown))return stop(s,0x270db0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(cooldown>0||(work->system_flags&8u)||!positive_hp(player->bytes)||
       (word(player->bytes+0x15f4)&0x1000u))
        return GH_ACTOR_MOTION_OK;

    float origin[3],target[3],sn,cs,inverse[16],local[4];
    uint32_t pc=0;
    if(!position(actor,origin)||!position(player,target))
        return stop(s,0x147c40,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_sdk_rotation_sincos_reference_0030a5d0(number(word(p+0x104)),&sn,&cs,
         GH_STATIC_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
    const float basis[16]={cs,0,-sn,0, 0,1,0,0, sn,0,cs,0,
         origin[0],origin[1],origin[2],1};
    if(gh_actor_matrix_inverse_00147568(basis,inverse,GH_STATIC_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x147568,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_scene_at_apply_world_001508d8(inverse,target,local))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
    const int own220=registered_devil_grab_motion(s);
    const float half_width=own220?1.0f:number(0x3f333333);
    const float depth=own220?2.0f:word(p+0x564)==0x20a?number(0x3fe66666):1.5f;
    if(local[0]<-half_width||local[0]>half_width||local[1]<-0.5f||local[1]>0.5f||
       local[2]<0||local[2]>depth)
        return GH_ACTOR_MOTION_OK;

    gh_scene_ray_request ray={.mask=1,.flags=0x10,.segmented=1};
    memcpy(ray.from,origin,12);
    memcpy(ray.to,target,12);
    ray.from[3]=ray.to[3]=1;
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x2710b8,GH_ACTOR_MOTION_CALLEE);
    ray.from[1]=add(ray.from[1],0.5f);
    ray.to[1]=add(ray.to[1],0.5f);
    if(fesetenv(&env))return stop(s,0x2710b8,GH_ACTOR_MOTION_CALLEE);
    int hit;
    if(!runtime->bindings->actors||gh_scene_ray_query_00131e10(runtime->bindings->actors,&ray,&hit,&pc))
        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    *reached=!hit;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_move_bind_player_grab(gh_enemy202_move *s,
    gh_enemy202_player_grab grab,void *context,gh_game_action_buttons *buttons)
{
    if(!s||!grab||!buttons)return GH_ACTOR_MOTION_ARGUMENT;
    if(s->stage&&(s->player_grab!=grab||s->player_grab_context!=context||s->grab_buttons!=buttons))
        return GH_ACTOR_MOTION_ARGUMENT;
    s->player_grab=grab;
    s->player_grab_context=context;
    s->grab_buttons=buttons;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status advance_substate4b_00234d30(gh_enemy202_move *s,uint8_t *p)
{
    enum { OPEN_MOTION=170, ADVANCE_OFFSET, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, FINISH, GRAB_SOLID, GRAB_PLAYER, TAIL=GRAB_FOLLOWUP_STAGE };
    gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_actor_motion *motion=runtime->motion;
    gh_boot_work *work=runtime->entry->b.work;
    gh_title_player_view *actor=&runtime->entry->object.view;
    uint32_t pc=0;
    const uint32_t dependency=word(p+0x564);
    const int own=registered_devil_resource(s);
    /* A missing owner on a registered child must not select the R100
     * opening path. The latter is the separate 00400000 request. */
    const int declared=runtime->entry->transform_owner||runtime->entry->request.flags==0x02000000u||
        (!enemy&&runtime->entry->request.flags!=0x00400000u&&
         gh_enemy_entry_model_is_registered(&runtime->entry->initialize.model.model));
    if(declared&&!own)return stop(s,0x234d30,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 439DC0, 446010 and 43A058 route both registered EM20 variants
     * to 235160, the same 1 x 2 reach test and 235A18 respectively. */
    const int street=own&&dependency==0x221&&gh_enemy_entry_devil_hold_source(runtime->entry);
    const int devil=!enemy&&((dependency==0x220&&(work->room==0x100||own))||street)&&
        half(p+0x2fe)==0x220&&half(p+0x640)==0xff&&!p[0x1650]&&!word(p+0x16c4)&&!p[0x2f7];
    if(!enemy&&!devil)return stop(s,0x234d30,GH_ACTOR_MOTION_UNSUPPORTED);
    if(own){
        if(!positive_hp(p)||!runtime->timers||word(p+0x6ec)||runtime->timers->held||runtime->timers->room_weapon_handle||
           runtime->timers->room_weapon_stage||
           ((!s->substate67_stage||s->substate67_stage<CHOOSE)&&
            (half(p+0x2f4)!=0x4b00||p[0x2f6]>1||
             (p[0x2f6]&&!registered_devil_grab_motion(s)))))
            return stop(s,0x234d30,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!s->wait_resource.owner)s->wait_resource=runtime->entry->resource.source;
    }
    if(invalid_registered_motion_witness(s))return stop(s,0x234d30,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r105=r105_opening_enemy(work,p);
    const int r101_key_carrier=(r101_scenery_enemy(work,p)||r101_arena_em27(work,p))&&!p[0x2f7];
    const unsigned stamp=half(p+0x640);
    /* 234DBC takes the original unarmed underflow row for dep0201. */
    const int r200_wave=dependency==0x201&&(stamp==6||stamp==7)&&!p[0x2f7]&&
        gh_enemy201_is_r200_entry(&runtime->entry->request,work->room);
    const int em00=dependency==0x200||r105_exchanged_enemy(work,p)||r101_key_carrier||r200_wave||
        registered_exchanged_grab_owner(s,p);
    const int east_unarmed=stamp==3&&p[0x1650]==1&&
        !gh_enemy_timers_room_weapon(runtime->timers)&&!word(p+0x6ec);
    const int r102_em00=work->room==0x102&&dependency==0x200&&!p[0x2f7]&&
        ((stamp==11&&p[0x1650]==5)||east_unarmed);
    /* The AT0B EM00 dispatches to the unarmed 234DE0 resource rows. */
    const int area11_em00=r102_area11_obstacle(work,p)&&word(p+0x16c4)==2&&!p[0x2f7];
    /* The AT0F gate guard also takes the original 234DE0 unarmed rows. */
    const int gate_guard=work->room==0x102&&dependency==0x200&&half(p+0x640)==0x10&&
        !p[0x1650]&&!word(p+0x16c4)&&!p[0x2f7];
    const int md2_grab=registered_unarmed_em0a_grab(s,p);
    const int registered_grab=md2_grab||registered_default_grab_owner(s,p);
    const int wave_em02=dependency==0x202&&(r100_at2_enemy(work,p)||r100_at3_enemy(work,p))&&!p[0x2f7];
    const int gate_em0a=r102_gate_em0a(work,p)&&!p[0x2f7];
    const int arena_em0a=r103_arena_em0a(runtime->entry)&&!p[0x2f7];
    const int em0a=md2_grab||arena_em0a||(dependency==0x20a&&!half(p+0x640)&&p[0x1650]==3)||gate_em0a;
    const int arena=r103_arena_jumper(runtime->entry)&&!p[0x2f7];
    /* Both original table rows take 235338; only EM15's success goes to 235A9C. */
    const int boss_grab=r103_arena_boss(runtime->entry)&&!p[0x2f7];
    const int boss_em15=boss_grab&&dependency==0x215;
    const int em0f=r101_arena_em0f(enemy)&&!p[0x2f7];
    const int side_em00=r101_arena_airborne(enemy)&&
        ((dependency==0x200&&(stamp==0x16||stamp==0x18))||
         (dependency==0x202&&stamp==0x27)||(dependency==0x203&&(stamp==0x20||stamp==0x28)));
    const int r101=(r101_em00_stamp12(work->room,p)||r101_key_carrier||side_em00)&&!p[0x2f7];
    const int r104=gh_enemy203_is_r104_entry(&runtime->entry->request,work->room)&&!p[0x2f7];
    if(!registered_grab&&!devil&&!r101&&!em0f&&!r104&&!r102_em00&&!area11_em00&&!gate_guard&&!gate_em0a&&!r102_area11_em02(work,p)&&
       !r102_gate_reinforcement(work,p)&&!r105&&!arena&&!arena_em0a&&!boss_grab&&!wave_em02&&!r200_wave&&
       (work->room!=0x100||(!em00&&!em0a&&(dependency!=0x203||half(p+0x640)!=19))))
        return stop(s,0x234d30,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        if(p[0x2f6]>1)return stop(s,0x235850,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=p[0x2f6]?ADVANCE_OFFSET:OPEN_MOTION;
    }
    if(s->substate67_stage==OPEN_MOTION){
        const gh_object_view *resource=&runtime->entry->resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const unsigned rank=heat_category(s);
            /* 439E08/0C dispatch the two bosses to the same rank-dependent motion. */
            const size_t row=devil?0x1d90:r104?0x1a58:boss_grab?0x1b4c:em0a?0xc5c:em0f?0xfec:em00?0x50c:0x7cc;
            const size_t sequence=row+(rank==5&&!em0f&&!devil?8:4);
            if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<sequence+4||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x234e24,GH_ACTOR_MOTION_BOUNDS);
            static const float factor[]={0,.75f,.8f,.9f,.9f,1};
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x235648,GH_ACTOR_MOTION_CALLEE);
            const uint32_t tracking=(uint32_t)mul(devil?25.0f:(r104||em0a)?40.0f:boss_grab?30.0f:em0f?50.0f:20.0f,factor[rank]);
            if(fesetenv(&env))return stop(s,0x235648,GH_ACTOR_MOTION_CALLEE);
            p[0x1864]=0;
            put(p+0x5f8,0);
            put(p+0x5f0,tracking);
            put(p+0x5f4,r104||em0a?30:0);
            memset(p+0x580,0,12);
            if(devil){
                /* 235160 transforms PL00's local (0,0,-1), then retains the
                 * horizontal delta only inside the original 1.5 distance. */
                float origin[3],target[4],offset[3];const float local[3]={0,0,-1};
                if(!s->player||!s->player->bytes||s->player->size<0xc0||!position(actor,origin)||
                   gh_scene_at_apply_world_001508d8((const float *)(const void *)(s->player->bytes+0x80),local,target))
                    return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x235160,GH_ACTOR_MOTION_CALLEE);
                for(unsigned i=0;i<3;++i)offset[i]=sub(target[i],origin[i]);
                offset[1]=0;
                const float distance=sqrtf(add(mul(offset[0],offset[0]),mul(offset[2],offset[2])));
                if(fesetenv(&env)||!isfinite(distance))return stop(s,0x1f7e28,GH_ACTOR_MOTION_UNSUPPORTED);
                if(distance<1.5f)memcpy(p+0x580,offset,12);
                s->reaction_resource_offset=(uint16_t)row;
            }
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+sequence),
                /* 235670 raw t1=0 executes 2A84A8: C release_previous=1. */
                0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(own&&!registered_devil_grab_motion(s))return stop(s,0x23566c,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x60c,0);
        put(p+0x5fc,0);
        p[0x2f6]=1;
        s->substate67_stage=ADVANCE_OFFSET;
    }
    if(s->substate67_stage==ADVANCE_OFFSET){
        float origin[3],offset[3];
        const float rate=number(word(p+0x5a8));
        fenv_t env;
        if(!position(actor,origin)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x23568c,GH_ACTOR_MOTION_UNSUPPORTED);
        for(unsigned i=0;i<3;++i){
            const float old=number(word(p+0x580+4*i));
            const float delta=mul(mul(old,rate),0.1f);
            origin[i]=add(origin[i],delta);
            offset[i]=sub(old,delta);
        }
        if(fesetenv(&env)||!isfinite(origin[0])||!isfinite(origin[1])||!isfinite(origin[2])||
           !isfinite(offset[0])||!isfinite(offset[1])||!isfinite(offset[2]))
            return stop(s,0x235718,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(actor->alias_f0,origin,12);
        memcpy(p+0x580,offset,12);
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const uint32_t tracking=word(p+0x5f0);
        if(tracking){
            float origin[3],target[3],angle;
            const float rate=number(word(p+0x5a8));
            const float game_rate=number(word((const uint8_t *)work+0x55c));
            const float yaw=number(word(p+0x104));
            fenv_t env;
            if(!position(actor,origin)||!position(s->player,target)||!isfinite(rate)||
                !isfinite(game_rate)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(rate,number(0x3e860a92)),game_rate);
            const gh_player_target_status status=gh_player_target_angle_002da038(
                s->elf,s->elf_bytes,origin,target,yaw,cap,&angle,&pc);
            const float turned=status?yaw:add(yaw,angle);
            if(fesetenv(&env)||status||gh_id_angle_reference_001f7d48(turned,&angle))
                return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(angle));
            put(p+0x5f0,tracking-1);
        }
        const uint32_t timed=word(p+0x5f4);
        if(timed){
            put(p+0x5f4,timed-1);
            put(p+0x16d0,word(p+0x16d0)|0x800000u);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state71_exit=(uint8_t)ended;
        s->substate67_stage=CHOOSE;
    }
    if(s->substate67_stage==CHOOSE){
        if(s->state71_exit){
            const gh_actor_motion_status status=devil?choose_devil_002705d8(s,p):choose_after_substate_002705d8(s,p);
            if(status)return status;
        }
        const float distance=number(word(p+0x618));
        if(!isfinite(distance))return stop(s,0x2357f0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(distance<number(0x3fd851ea)){
            const float speed=number(word(p+0x338));
            fenv_t env;
            if(!isfinite(speed)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x235824,GH_ACTOR_MOTION_UNSUPPORTED);
            const float slowed=mul(speed,0.2f);
            if(fesetenv(&env))return stop(s,0x235824,GH_ACTOR_MOTION_CALLEE);
            put(p+0x338,bits(slowed));
        }
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=FINISH;
    }
    if(s->substate67_stage==FINISH){
        const unsigned flags=half(p+0x3ac);
        if(flags&3u){
            put(p+0x5f4,0);
            int reached;
            gh_actor_motion_status status=grab_reach_00270db0(s,p,&reached);
            if(status)return status;
            if(reached&&devil){
                /* 43A058 -> 235A18 keeps the real EM20 owner and arg5. */
                if(own){
                    /* 271110/271114 precede the EM20 dispatch too. */
                    put(p+0x54c,0x41f00000);
                    s->substate67_stage=GRAB_SOLID;
                }else{
                    enemy_decision(p,0,0x50,0);
                    s->substate67_stage=GRAB_PLAYER;
                }
            }else if(reached&&boss_em15){
                /* 43A02C selects 235A9C, which starts the original paired throw. */
                enemy_decision(p,0,0x52,0);
                s->substate67_stage=GRAB_PLAYER;
            }else if(reached&&boss_grab){
                /* EM14's 43A028 dispatches to 2358D4 and the standard player hold. */
                enemy_decision(p,0,0x4e,0);
                s->substate67_stage=GRAB_PLAYER;
            }else if(reached&&em0f){
                enemy_decision(p,0,0x4f,0);
                s->substate67_stage=GRAB_PLAYER;
            }else if(reached&&(em0a||r104)){
                enemy_decision(p,0,0x4c,0);
                s->substate67_stage=GRAB_PLAYER;
            }else if(reached){
                put(p+0x54c,0x41f00000);
                s->substate67_stage=GRAB_SOLID;
            }
        }
        if(s->substate67_stage==FINISH)s->substate67_stage=TAIL;
    }
    if(s->substate67_stage==GRAB_SOLID){
        gh_game_collision_solids *solids=own?runtime->bindings->solids:enemy->b.solids;
        if(!solids||gh_collision_solid_set_enabled_001351d8(solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        enemy_decision(p,0,own?0x50:em00?0x4d:0x4e,0);
        s->substate67_stage=GRAB_PLAYER;
    }
    if(s->substate67_stage==GRAB_PLAYER){
        if(devil?!s->devil_player_grab:!s->player_grab)return stop(s,0x129718,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=devil?s->devil_player_grab(s->devil_grab_context,runtime->entry,5,&pc):
            s->player_grab(s->player_grab_context,enemy,boss_em15?7u:r104?1u:em0a?0u:em0f?4u:em00?2u:3u,&pc);
        if(status)return stop(s,pc?pc:0x129718,status);
        s->substate67_stage=(devil||boss_em15)?TAIL:5;
    }
    if(s->substate67_stage==TAIL){
        const unsigned flags=half(p+0x3ac);
        const int at3_em00=dependency==0x200&&r100_at3_enemy(work,p);
        const unsigned tail_stamp=half(p+0x640);
        const int opening=work->room==0x100&&!p[0x1650]&&
            ((dependency==0x203&&tail_stamp==19)||(dependency==0x200&&tail_stamp==20));
        const int west_em0a=work->room==0x100&&dependency==0x20a&&tail_stamp==0&&
            p[0x1650]==3&&!p[0x2f7];
        /* 235338 binds one of the two 1B4C sequences. Keep the
         * actual invocation through 235D04 even after a rank change. */
        const int twin_grab=boss_grab&&registered_arena_boss_owner(s,p)&&
            (word(p+0x2f4)==0x14b00||(boss_em15&&word(p+0x2f4)==0x5200&&(flags&1))||
             (!word(p+0x2f4)&&p[0x436]&&(flags&0x10)))&&
            arena_rank_grab_sample(s,p,0x1b4c,66);
        const int arena_grab=arena&&arena_unarmed_pair_owner(s,p,1)&&positive_hp(p)&&
            (word(p+0x2f4)==0x14b00||(word(p+0x2f4)==0x4e00&&(flags&1))||
             (!word(p+0x2f4)&&p[0x436]&&(flags&0x10)))&&
            arena_rank_grab_sample(s,p,0x7cc,61);
        const int side_grab=em0f&&p[0x17c3]<=1&&word(p+0x2f4)==0x14b00&&positive_hp(p)&&
            gh_enemy_entry_model_has_registered_resource(motion->b.model)&&!invalid_registered_motion_witness(s)&&
            bound_recovery_row(s,0xfec)&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
            motion->motion.frames==102&&completed_interval_sample(motion,p,5);
        const int followup=side_grab||registered_grab||twin_grab||arena_grab||at3_em00||opening||west_em0a;
        const unsigned heat=heat_category(s);
        const int choose=heat>=3&&!(number(word(p+0x17cc))>0)&&(flags&0x10u);
        if(!devil&&heat>=3&&!followup&&(!wave_em02||choose))
            return stop(s,0x26f1d8,GH_ACTOR_MOTION_UNSUPPORTED);
        int chosen=0;
        if(devil){
            const gh_actor_motion_status status=em0f_lunge_offer_00271148(s,p);
            if(status)return status;
        }else if(followup&&choose){
            /* Original 235D04 compares the guard timer before the
             * authored SEQ bit gates 262AA8's follow-up selection. */
            const gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
            if(status)return status;
        }
        if(!chosen){
            if(flags&3u)put(p+0x5fc,1);
            if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* Original EM20 paired hold, 3BF448 -> 236C60. PL00's own selectorD
 * owns its damage/escape behavior; this owner only follows its +550 delta. */
static gh_actor_motion_status advance_devil_hold_00236c60(gh_enemy202_move *s,uint8_t *p)
{
    enum { ENTER=190, OPEN, FOLLOW, SAMPLE, ROTATE, TRANSLATE };
    const gh_enemy_move_actor *runtime=&s->runtime;
    gh_title_player_view *actor=&runtime->entry->object.view;
    gh_actor_motion *motion=runtime->motion;
    const gh_boot_work *work=runtime->entry->b.work;
    uint32_t pc=0;
    const int own=runtime->entry->transform_owner||runtime->entry->request.flags==0x02000000u;
    if(s->enemy||(own?(!registered_devil_resource(s)||!gh_enemy_entry_devil_hold_source(runtime->entry)||
       p[0x2f6]>1||(p[0x2f6]&&!registered_devil_grab_motion(s))):work->room!=0x100)||
       word(p+0x564)!=(own?runtime->entry->request.dependency_kind:0x220u)||half(p+0x2fe)!=0x220||
       half(p+0x640)!=0xff||p[0x1650]||word(p+0x16c4)||p[0x2f7]||
       !s->player||!s->player->bytes||s->player->size<0x55c)
        return stop(s,0x236c60,GH_ACTOR_MOTION_UNSUPPORTED);
    if(own&&!s->wait_resource.owner)s->wait_resource=runtime->entry->resource.source;
    if(!s->substate67_stage)s->substate67_stage=ENTER;
    if(s->substate67_stage==ENTER){
        if(!runtime->bindings->solids||gh_collision_solid_set_enabled_001351d8(runtime->bindings->solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x54c,0x40400000);
        s->substate67_stage=!p[0x2f6]?OPEN:p[0x2f6]==1?FOLLOW:5;
    }
    if(s->substate67_stage==OPEN){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&runtime->entry->resource;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0x1da0||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x236cd4,GH_ACTOR_MOTION_BOUNDS);
            p[0x1864]=0;
            s->reaction_resource_offset=0x1d98;
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                /* 236CD8 raw t1=0 executes the previous sequence release. */
                motion,&motion->b,word(resource->bytes+0x1d98),word(resource->bytes+0x1d9c),0,0,0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put_half(p+0x56e,15);
        ++p[0x2f6];
        s->substate67_stage=FOLLOW;
    }
    if(s->substate67_stage==FOLLOW){
        put(p+0x250,word(p+0x250)|0x40000u);
        const unsigned remaining=half(p+0x56e);
        if(remaining){
            float next[3],delta[3];fenv_t env;
            if(!position(actor,next)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x236d28,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(delta,s->player->bytes+0x550,12);
            for(unsigned i=0;i<3;++i)next[i]=add(next[i],delta[i]);
            if(fesetenv(&env)||!isfinite(next[0])||!isfinite(next[1])||!isfinite(next[2]))
                return stop(s,0x236d38,GH_ACTOR_MOTION_UNSUPPORTED);
            put_half(p+0x56e,(uint16_t)(remaining-1));
            memcpy(actor->alias_f0,next,12);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        if(!runtime->bindings->canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*runtime->bindings->canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(ended)enemy_decision(p,0,0x6c,0);
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* Original R104 EM03's non-damaging Give4B attack at 226450. */
static gh_actor_motion_status advance_r104_selector21_00226450(gh_enemy202_move *s,uint8_t *p)
{
    enum { OPEN=230, TRACK, SAMPLE, CHOOSE, ROTATE, TRANSLATE, GIVE, DECIDE, FINISH };
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_entry *entry=&enemy->entry;
    gh_title_player_view *actor=&entry->object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_boot_work *work=entry->b.work;
    uint32_t pc=0;
    if(!gh_enemy203_is_r104_entry(&entry->request,work->room)||p[0x2f7]||word(p+0x6ec)||
       gh_enemy_timers_weapon_kind(&enemy->timers))
        return stop(s,0x226450,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        s->substate67_stage=p[0x2f6]>1?GIVE:p[0x2f6]?TRACK:OPEN;
    }
    if(s->substate67_stage==OPEN){
        gh_actor_motion_call *call=&s->substate67_motion;
        const gh_object_view *resource=&entry->resource;
        const unsigned rank=heat_category(s);
        static const unsigned tracking[]={0,11,12,13,13,15};
        if(!rank||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!call->active){
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0x19bc||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes||
               word(resource->bytes+0x19b4)!=0x2d9b40||word(resource->bytes+0x19b8)!=0x2dbbc0)
                return stop(s,0x2264d4,GH_ACTOR_MOTION_UNSUPPORTED);
            p[0x1864]=0;
            stamp19_attack_parameters(p,0,0x10,0x4b);
            put(p+0x5f0,15);
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,0x2d9b40,0x2dbbc0,0,10,p[0x17c3]?2:0,0);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f0,tracking[rank]);
        put(p+0x5fc,0);
        put(p+0x5f4,100);
        put(p+0x16dc,0);
        p[0x2f6]=1;
        s->substate67_stage=TRACK;
    }
    if(s->substate67_stage==TRACK){
        const unsigned track=word(p+0x5f0);
        if(track){
            float origin[3],target[3],delta,angle;
            const float rate=number(word(p+0x5a8));
            const float frame_rate=number(word((const uint8_t *)work+0x55c));
            const float yaw=number(word(p+0x104));
            fenv_t env;
            if(!position(actor,origin)||!position(s->player,target)||!isfinite(rate)||
               !isfinite(frame_rate)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(rate,number(0x3e490fdb)),frame_rate);
            const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                origin,target,yaw,cap,&delta,&pc);
            const float next=status?yaw:add(yaw,delta);
            if(fesetenv(&env)||status||gh_id_angle_reference_001f7d48(next,&angle))
                return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,track-1);
            put(p+0x104,bits(angle));
        }
        unsigned timer=word(p+0x5f4);
        if((half(p+0x3ac)&1u)&&timer>10)timer=10;
        if(timer){
            put(p+0x5f4,timer-1);
            put(p+0x16d0,word(p+0x16d0)|0x800000u);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        stamp19_attack_parameters(p,0,0x10,0x4b);
        const gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
        if(status)return status;
        s->substate67_stage=(half(p+0x3ac)&0x10u)?DECIDE:FINISH;
    }
    if(s->substate67_stage==DECIDE){
        int chosen;
        const gh_actor_motion_status status=attack_choice_00262aa8(s,p,&chosen);
        if(status)return status;
        s->substate67_stage=chosen?5:FINISH;
    }
    if(s->substate67_stage==FINISH){
        if(half(p+0x3ac)&3u)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

int gh_enemy_charge_sequence_00224090(unsigned dependency,unsigned phase,unsigned heat,
    size_t *motion_word,size_t *sequence_word)
{
    if(!motion_word||!sequence_word||(dependency!=0x20a&&dependency!=0x250))return -1;
    size_t motion,sequence;
    switch(phase){
    case 0:
        motion=0x950;
        sequence=dependency==0x250?0x958:0x954;
        break;
    case 2:
        motion=0x95c;
        sequence=0x968;
        if(dependency==0x20a){
            /* 438440 maps the five heat categories to three SEQ words. */
            if(heat<1||heat>5)return -1;
            static const size_t sequences[]={0x960,0x960,0x964,0x964,0x968};
            sequence=sequences[heat-1];
        }
        break;
    case 4:
        motion=0x96c;
        sequence=0x970;
        break;
    default:
        return -1;
    }
    *motion_word=motion;
    *sequence_word=sequence;
    return 0;
}

static gh_actor_motion_status bind_charge_motion_00224090(gh_enemy202_move *s,uint8_t *p)
{
    gh_enemy_entry *entry=&s->enemy->entry;
    gh_actor_motion *motion=&s->enemy->motion.motion;
    gh_actor_motion_call *call=&s->substate67_motion;
    if(!call->active){
        const unsigned dependency=word(p+0x564),phase=p[0x2f6];
        const unsigned heat=phase==2&&dependency==0x20a?heat_category(s):0;
        size_t motion_word,sequence_word;
        if(gh_enemy_charge_sequence_00224090(dependency,phase,heat,&motion_word,&sequence_word))
            return stop(s,phase==2&&dependency==0x20a?0x1fa010:0x224090,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_object_view *resource=&entry->resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<sequence_word+4||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
        const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
            motion,&motion->b,word(resource->bytes+motion_word),word(resource->bytes+sequence_word),
            0,phase?3:10,p[0x17c3]?2:0,0);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
    }
    const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
    return status?stop(s,call->frontier?call->frontier:0x2a8578,status):status;
}

/* Shared charge and recovery for the registered EM0A and EM03 owners. */
static gh_actor_motion_status advance_charge_00224090(gh_enemy202_move *s,uint8_t *p)
{
    enum {
        OPEN=230, EFFECT, TRACK, SAMPLE, ROTATE, TRANSLATE,
        CHARGE_OPEN, CHARGE_TRACK, CHARGE_SAMPLE, CHARGE_ROTATE, CHARGE_TRANSLATE,
        CHECK_WALL, BODY, GIVE, RECOVERY_EFFECT, RECOVERY_OPEN, RECOVERY_SAMPLE, RECOVERY_CHOOSE
    };
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_entry *entry=&enemy->entry;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_title_player_view *actor=&entry->object.view;
    const gh_boot_work *work=entry->b.work;
    const gh_game_init_state *init=entry->b.init;
    uint32_t pc=0;
    if(!charge_owner_00224090(entry,p)||p[0x2f7]||p[0x2f6]>5||
       (gh_effect_registered_em0a_charge_owner(&entry->initialize.model.model,actor)&&
        (s->runtime.timers->held||s->runtime.timers->room_weapon_handle||s->runtime.timers->room_weapon_stage)))
        return stop(s,0x224090,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        for(unsigned i=1;i<5;++i){
            const gh_hitarea_object *give=&enemy->hitareas.units[i];
            const gh_title_player_view *hit=NULL;
            if(!enemy->hitareas.created[i]||
               (!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
                return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
                p[0x1864]=1;
                break;
            }
        }
        if(p[0x2f6]==5)s->substate67_stage=RECOVERY_SAMPLE;
        else if(p[0x2f6]==4)s->substate67_stage=RECOVERY_EFFECT;
        else if(p[0x2f6]==3)s->substate67_stage=CHARGE_TRACK;
        else if(p[0x2f6]==2)s->substate67_stage=CHARGE_OPEN;
        else if(p[0x2f6]==1)s->substate67_stage=TRACK;
        else{
            p[0x1864]=0;
            /* 2609A8 sets the same charge Give row in both banks. */
            for(unsigned offset=0x1870;offset<=0x1884;offset+=0x14){
                put(p+offset,10);
                put(p+offset+4,40);
                put(p+offset+8,0x42);
                put(p+offset+12,0);
                put_half(p+offset+16,0xf5);
            }
            s->substate67_stage=OPEN;
        }
    }
    if(s->substate67_stage==CHARGE_OPEN){
        const gh_actor_motion_status status=bind_charge_motion_00224090(s,p);
        if(status)return status;
        put(p+0x5f0,8);
        put(p+0x5f4,0);
        for(unsigned offset=0x5d0;offset<=0x5d8;offset+=4)
            put(p+offset,0x47c34ff3);
        p[0x2f6]=3;
        s->substate67_stage=CHARGE_TRACK;
    }
    if(s->substate67_stage==OPEN){
        const gh_actor_motion_status status=bind_charge_motion_00224090(s,p);
        if(status)return status;
        s->substate67_stage=EFFECT;
    }
    if(s->substate67_stage==EFFECT){
        gh_effect_create_call *call=&s->death_effect_create;
        gh_effect_create_bindings bindings=s->impact_bindings;
        bindings.model=&entry->initialize.model.model;
        if(!call->active){
            const gh_effect_create_request request={.bank=0x58,.index=0x1a,
                .actor=actor,.mode=-1,.selector=-1};
            if((gh_effect_registered_em0a_charge_owner(bindings.model,actor)?
                gh_effect_create_actor_sequence_model_0014fb48(call,&request,word(p+0x114),bindings.model):
                gh_effect_create_actor_sequence_in_room_0014fb48(call,&request,word(p+0x114),work)))
                return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(gh_game_effect_create_00306528(call,&bindings)||!call->complete)
            return stop(s,call->frontier?call->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x5fc,0);
        p[0x2f6]=1;
        s->substate67_stage=TRACK;
    }
    if(s->substate67_stage==CHARGE_TRACK){
        float origin[3],target[3],angle;
        if(!init||!position(actor,origin)||!position(s->player,target))
            return stop(s,0x2244d0,GH_ACTOR_MOTION_UNSUPPORTED);
        const float yaw=number(word(p+0x104));
        const float range_sq=number(word(p+0x618));
        if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,target,
                yaw,number(0x40490fdb),&angle,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(fabsf(angle)<number(0x3f060a92)&&range_sq>16.0f){
            const unsigned rank=heat_category(s);
            static const uint32_t caps[]={0x3c490fdb,0x3cc90fdb,0x3d490fdb,0x3dc90fdb,0x3dc90fdb};
            if(rank<1||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(number(caps[rank-1]),number(word(p+0x5a8))),
                number(word((const uint8_t *)work+0x55c)));
            float turn;
            const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                origin,target,yaw,cap,&turn,&pc);
            float next=status?0:add(yaw,turn);
            if(fesetenv(&env)||status||gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(next));
        }
        if(range_sq<16.0f&&(int32_t)word(p+0x5f0)>=3)put(p+0x5f0,2);
        const gh_hitarea_object *give=&enemy->hitareas.units[1];
        if(!enemy->hitareas.created[1]||give->fallback||!give->bytes||give->size<0x38)
            return stop(s,0x224700,GH_ACTOR_MOTION_UNSUPPORTED);
        if(word(give->bytes+0x34)||init->enemies[0x53d]||init->enemies[0x53c])p[0x2f6]=4;
        s->substate67_stage=CHARGE_SAMPLE;
    }
    if(s->substate67_stage==CHARGE_SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_ARGUMENT);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(ended){
            const uint32_t remaining=word(p+0x5f0)-1u;
            put(p+0x5f0,remaining);
            if((int32_t)remaining<1)p[0x2f6]=4;
            if(word(p+0x564)==0x20a&&(int32_t)remaining<4){
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if(draw%3u==0){
                    enemy_decision(p,0,0x66,1);
                    s->substate67_stage=5;
                    return advance_state0_tail(s,p);
                }
            }
        }
        s->substate67_stage=CHARGE_ROTATE;
    }
    if(s->substate67_stage==TRACK){
        float origin[3],target[3],turn;
        fenv_t env;
        if(!position(actor,origin)||!position(s->player,target)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float yaw=number(word(p+0x104));
        const float cap=mul(mul(number(word(p+0x5a8)),0.09817477f),number(word((const uint8_t *)work+0x55c)));
        const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            origin,target,yaw,cap,&turn,&pc);
        float next=status?0:add(yaw,turn);
        if(fesetenv(&env)||status||gh_id_angle_reference_001f7d48(next,&next))
            return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(next));
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_ARGUMENT);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(ended)++p[0x2f6];
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==RECOVERY_EFFECT){
        gh_effect_create_call *call=&s->death_effect_create;
        gh_effect_create_bindings bindings=s->impact_bindings;
        bindings.model=&entry->initialize.model.model;
        if(!call->active){
            const gh_effect_create_request request={.bank=0x58,.index=0x1c,
                .actor=actor,.mode=-1,.selector=-1};
            if((gh_effect_registered_em0a_charge_owner(bindings.model,actor)?
                gh_effect_create_actor_sequence_model_0014fb48(call,&request,word(p+0x114),bindings.model):
                gh_effect_create_actor_sequence_in_room_0014fb48(call,&request,word(p+0x114),work)))
                return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(gh_game_effect_create_00306528(call,&bindings)||!call->complete)
            return stop(s,call->frontier?call->frontier:0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=RECOVERY_OPEN;
    }
    if(s->substate67_stage==RECOVERY_OPEN){
        const gh_actor_motion_status status=bind_charge_motion_00224090(s,p);
        if(status)return status;
        put(p+0x5f0,5);
        p[0x2f6]=5;
        s->substate67_stage=RECOVERY_SAMPLE;
    }
    if(s->substate67_stage==RECOVERY_SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_ARGUMENT);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?RECOVERY_CHOOSE:ROTATE;
    }
    if(s->substate67_stage==RECOVERY_CHOOSE){
        const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE||s->substate67_stage==CHARGE_ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=s->substate67_stage==CHARGE_ROTATE?CHARGE_TRANSLATE:TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE||s->substate67_stage==CHARGE_TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=s->substate67_stage==CHARGE_TRANSLATE?CHECK_WALL:GIVE;
    }
    if(s->substate67_stage==CHECK_WALL){
        float from[3],sine,cosine;
        if(!position(actor,from)||gh_sdk_rotation_sincos_reference_0030a5d0(
            number(word(p+0x104)),&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x275888,GH_ACTOR_MOTION_UNSUPPORTED);
        const float height=add(from[1],0.5f);
        gh_scene_ray_request ray={.mask=1,.flags=0x124,.segmented=1,
          .from={from[0],height,from[2],1},
          .to={add(from[0],mul(2,sine)),height,add(from[2],mul(2,cosine)),1}};
        int wall;
        if(!enemy->b.actors||gh_scene_ray_query_00131e10(enemy->b.actors,&ray,&wall,&pc))
            return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
        if(wall)p[0x2f6]=4;
        s->substate67_stage=BODY;
    }
    if(s->substate67_stage==BODY){
        const gh_actor_motion_status status=body_give_00262750(s,p,1);
        if(status)return status;
        s->substate67_stage=GIVE;
    }
    if(s->substate67_stage==GIVE){
        const gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
        if(status)return status;
        if(half(p+0x3ac)&3u){
            put(p+0x16f8,10);put(p+0x5fc,1);
            put(p+0x16d0,word(p+0x16d0)|0x1000u);
        }
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* EM15 throws from phase 0 while EM14 joins through phase 2. */
static gh_actor_motion_status advance_boss_throw_00236ed0(gh_enemy202_move *s,uint8_t *p)
{
    enum { PREPARE=230, BIND, SAMPLE, ROTATE, TRANSLATE };
    gh_enemy_actor *enemy=s->enemy;
    gh_title_player_view *actor=&enemy->entry.object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_boot_work *work=enemy->entry.b.work;
    uint32_t pc=0;
    if(!r103_arena_boss(&enemy->entry)||p[0x2f6]>3||p[0x2f7])
        return stop(s,0x236ed0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage)s->substate67_stage=PREPARE;
    if(s->substate67_stage==PREPARE){
        if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x20000u);
        put(p+0x250,word(p+0x250)|0x10000u);
        put(p+0x54c,0x40400000u);
        s->substate67_stage=(p[0x2f6]&1u)?SAMPLE:BIND;
    }
    if(s->substate67_stage==BIND){
        const size_t row=p[0x2f6]==2?0x1ba8:0x1ba0;
        const gh_object_view *resource=&enemy->entry.resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            p[0x1864]=0;
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),0,0,0,0);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        ++p[0x2f6];
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_ARGUMENT);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(ended)enemy_decision(p,0,0x6c,0);
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status advance_grab_substate4c_00235db8(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=230, SOLID, FOLLOW, SAMPLE, ROTATE, ROTATE_HOLD, MOVE, MOVE_HOLD, MASH, DECIDE };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    uint32_t pc=0;
    const int md2=word(p+0x564)==0x20a&&
        ((work->room==0x100&&!half(p+0x640)&&p[0x1650]==3)||
         (!p[0x2f7]&&registered_em0a_locomotion_owner(s,p)&&
          gh_enemy_entry_model_is_md2_grab_lender(&enemy->entry.initialize.model.model)));
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room)&&!p[0x2f7];
    if((!md2&&!r102_gate_em0a(work,p)&&!r103_arena_em0a(&enemy->entry)&&!r104)||
        !s->player||!s->player->bytes||s->player->size<0x55c)
        return stop(s,0x235db8,GH_ACTOR_MOTION_UNSUPPORTED);
    uint8_t *player=s->player->bytes;
    if(!s->substate67_stage){
        if(p[0x2f6]>5)return stop(s,0x235db8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=(p[0x2f6]&1u)?SOLID:BIND;
    }
    if(s->substate67_stage==BIND){
        const size_t row=(r104?0x1a64u:0xc68u)+4u*p[0x2f6];
        const gh_object_view *resource=&enemy->entry.resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            p[0x1864]=0;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                0,p[0x2f6]?3:0,0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!p[0x2f6]){
            const unsigned heat=heat_category(s);
            if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            const unsigned resistance=(int16_t)half(player+0x54a)<2?60:heat==5?30:heat>=3?25:heat==2?20:15;
            put_half(p+0x568,(uint16_t)resistance);
            put_half(p+0x56a,30);
            put_half(p+0x56e,15);
        }else if(p[0x2f6]==4)put_half(p+0x568,30);
        ++p[0x2f6];
        s->substate67_stage=SOLID;
    }
    if(s->substate67_stage==SOLID){
        const unsigned remaining=half(p+0x568);
        if(p[0x2f6]!=5||remaining){
            if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
                return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
            if(p[0x2f6]==5)put_half(p+0x568,(uint16_t)(remaining-1));
            if(p[0x2f6]!=1)put(p+0x54c,0x40400000);
        }
        s->substate67_stage=p[0x2f6]==1?FOLLOW:SAMPLE;
    }
    if(s->substate67_stage==FOLLOW){
        const unsigned frames=half(p+0x56e);
        if(frames){
            float xyz[3],delta[3];
            if(!position(actor,xyz))return stop(s,0x235f00,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(delta,player+0x550,12);
            for(unsigned i=0;i<3;i++){
                xyz[i]=add(xyz[i],delta[i]);
                if(!isfinite(xyz[i]))return stop(s,0x235f00,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            put_half(p+0x56e,(uint16_t)(frames-1));
            memcpy(actor->alias_f0,xyz,12);
        }
        put(p+0x54c,0x40400000);
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        const unsigned phase=p[0x2f6];
        if(ended&&phase==1)p[0x2f6]=2;
        if(ended&&phase==3)enemy_decision(p,0,0x6c,0);
        s->substate67_stage=phase==1?ROTATE_HOLD:(ended&&phase==5)?DECIDE:ROTATE;
    }
    if(s->substate67_stage==DECIDE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    if(s->substate67_stage==ROTATE||s->substate67_stage==ROTATE_HOLD){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=s->substate67_stage==ROTATE_HOLD?MOVE_HOLD:MOVE;
    }
    if(s->substate67_stage==MOVE||s->substate67_stage==MOVE_HOLD){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=s->substate67_stage==MOVE_HOLD?MASH:5;
    }
    if(s->substate67_stage==MASH){
        const unsigned frames=half(p+0x56a);
        if((int16_t)frames>0){
            const gh_action_set_request request={.priority=11,.life=19,.unknown20=16};
            int original;
            unsigned slot;
            if(!s->grab_buttons)return stop(s,0x2db770,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_action_button_set_001f7858(s->grab_buttons,&request,&original,&slot,&pc))
                return stop(s,pc?pc:0x1f7858,GH_ACTOR_MOTION_UNSUPPORTED);
            put_half(p+0x56a,(uint16_t)(frames-1));
            const uint32_t pressed=word((const uint8_t *)work+8);
            const int16_t resistance=(int16_t)(half(p+0x568)-
                ((pressed&0xf0u)?1:0)-((pressed&0xf00000u)?4:0));
            put_half(p+0x568,(uint16_t)resistance);
            if(resistance<1)p[0x2f6]=player[0x2f6]=4;
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* Original 236190 short catch and escape counters. */
#ifdef GH_NATIVE_STARTUP_QA
static void qa_r100_grab_hold(const gh_enemy202_move *s,const uint8_t *p,const char *where,
 unsigned before,unsigned after)
{
 const gh_enemy_actor *enemy=s->enemy;
 if(!enemy||!enemy->entry.published||!enemy->entry.b.work||enemy->entry.b.work->room!=0x100||
    enemy->entry.request.object_kind!=0x202||enemy->entry.request.dependency_kind!=0x200||
    (enemy->entry.request.entry_number!=20&&enemy->entry.request.entry_number!=31)||
    enemy->entry.object.view.bytes!=p||enemy->entry.object.view.size<0x16c8||
    word(p+0x214)!=0x4479c8||half(p+0x2fe)!=0x202||word(p+0x564)!=0x200||
    half(p+0x640)!=enemy->entry.request.entry_number)return;
 const uint8_t *work=(const uint8_t *)enemy->entry.b.work;
 uint32_t canonical_rate=0;if(enemy->b.canonical_rate)memcpy(&canonical_rate,enemy->b.canonical_rate,4);
 const uint8_t *player=s->player&&s->player->bytes&&s->player->size>=0x54c?s->player->bytes:NULL;
 fprintf(stderr,"QA_R100_GRAB_HOLD {\"where\":\"%s\",\"tick\":%u,\"stamp\":%u,\"state\":%u,"
   "\"sample_bits\":%u,\"sequence_flags\":%u,\"timer_before\":%u,\"timer_after\":%u,"
   "\"pressed\":%u,\"actor_rate_bits\":%u,\"canonical_rate_bits\":%u,\"player_state\":%u,\"player_hp\":%u}\n",
   where,word(work+0x210),half(p+0x640),word(p+0x2f4),word(p+0x430),half(p+0x3ac),before,after,
   word(work+8),word(p+0x5a8),canonical_rate,player?word(player+0x2f4):0,player?half(player+0x54a):0);
}
#endif

static gh_actor_motion_status advance_em00_substate4d_00236190(gh_enemy202_move *s,uint8_t *p)
{
    enum { ENTER=230, BIND, INPUT, SAMPLE, ROTATE, TRANSLATE, PROMPT, FINISH, RESET, ESCAPE_SOLID, ESCAPE_PLAYER, ESCAPE_PROMPT };
    gh_enemy_actor *enemy=s->enemy;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    if(invalid_registered_motion_witness(s))return stop(s,0x236190,GH_ACTOR_MOTION_UNSUPPORTED);
    const int em27=r105_exchanged_enemy(work,p)||r101_arena_em27(work,p)||
        gh_effect_registered_r101_em27_short_owner(&enemy->entry.initialize.model.model,actor);
    const int r102_em00=r102_em00_stamp11(work,p)||r102_em00_stamp3(work,p)||r102_em00_stamp7_grab(work,p);
    const int arena=r103_arena_em00(&enemy->entry);
    /* Same live unarmed EM00 owner; original2361E0 binds its own518/51C.
     * Broader room membership never substitutes for the registered model. */
    const int owned_short=!r102_em00&&work->room==0x102&&enemy->entry.request.object_kind==0x202&&
        enemy->entry.request.dependency_kind==0x200&&word(p+0x564)==0x200&&
        gh_enemy202_is_room_supported_profile(&enemy->entry.request,work->room)&&
        !word(p+0x6ec)&&!enemy->timers.held&&!enemy->timers.room_weapon_handle&&
        !enemy->timers.room_weapon_stage&&registered_motion(&s->runtime);
    const int west31=r100_west_short_grab(work,p);
    /* Same mode1 owner proof as213710, but this original short-catch
     * method is EM00-only and binds518/51C without mirror or blend. */
    const int destination_short=registered_unarmed_destination_owner(s,p)&&word(p+0x564)==0x200&&
        half(p+0x2f4)==0x4d00&&p[0x2f6]<=1&&!p[0x2f7];
    const int short_continuation=(s->substate67_stage>=238&&s->substate67_stage<=241)||
        (s->substate67_stage>=5&&s->substate67_stage<=32);
    const int canonical_short=(registered_em00_motion_owner(s,p)||registered_exchanged_grab_owner(s,p))&&
        (short_continuation||((registered_unarmed_em00_choice_owner(s,p)||registered_exchanged_grab_owner(s,p))&&
         half(p+0x2f4)==0x4d00&&p[0x2f6]<=1&&!p[0x2f7]));
    if((!canonical_short&&!em27&&!r102_em00&&!arena&&!owned_short&&!west31&&!destination_short&&(work->room!=0x100||word(p+0x564)!=0x200||half(p+0x640)!=20))||
       !s->player||!s->player->bytes||s->player->size<0x55c)
        return stop(s,0x236190,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage)s->substate67_stage=ENTER;
    if(s->substate67_stage==ENTER){
        if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=p[0x2f6]==0?BIND:p[0x2f6]==1?INPUT:FINISH;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&enemy->entry.resource;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0x520||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x2361e0,GH_ACTOR_MOTION_BOUNDS);
            p[0x1864]=0;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                /* Both registered owner paths use original236208 t1=0. */
                call,motion,&motion->b,word(resource->bytes+0x518),word(resource->bytes+0x51c),0,0,0,
                owned_short||west31||(!em27&&!r102_em00&&!arena));
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        const unsigned rank=heat_category(s);
        put_half(p+0x568,rank==5?20:rank>=3?15:rank==2?10:5);
        put_half(p+0x56a,4);
        put_half(p+0x56e,15);
        put_half(p+0x56c,1);
        p[0x2f6]=1;
        s->substate67_stage=INPUT;
    }
    if(s->substate67_stage==INPUT){
        const unsigned remaining=half(p+0x56e);
        if(remaining){
            float next[3],delta[3];
            if(!position(actor,next))return stop(s,0x236280,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(delta,s->player->bytes+0x550,12);
            for(unsigned i=0;i<3;i++){
                next[i]=add(next[i],delta[i]);
                if(!isfinite(next[i]))return stop(s,0x236280,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            put_half(p+0x56e,(uint16_t)(remaining-1));
            memcpy(actor->alias_f0,next,12);
        }
        const uint32_t pressed=word((const uint8_t *)work+8);
        const unsigned timer=half(p+0x568);
        put_half(p+0x568,(uint16_t)(timer-((pressed&0xf0u)?1u:0u)-((pressed&0xf00000u)?4u:0u)));
#ifdef GH_NATIVE_STARTUP_QA
        qa_r100_grab_hold(s,p,"input",timer,half(p+0x568));
#endif
        put(p+0x54c,0x40400000);
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?RESET:ROTATE;
    }
    if(s->substate67_stage==RESET){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=FINISH;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=PROMPT;
    }
    if(s->substate67_stage==PROMPT){
#ifdef GH_NATIVE_STARTUP_QA
        qa_r100_grab_hold(s,p,"prompt",half(p+0x568),half(p+0x568));
#endif
        const int escape=(half(p+0x3ac)&0x10u)!=0;
        if(escape&&(int16_t)half(p+0x568)<1){
            enemy_decision(p,1,0x1d,(uint8_t)(p[0x2f7]+1));
            s->substate67_stage=ESCAPE_SOLID;
        }else if(escape||half(p+0x56c)){
            const gh_action_set_request request={.priority=11,.life=19,.unknown20=16};
            int original;
            unsigned slot;
            if(!s->grab_buttons)return stop(s,0x2db770,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_action_button_set_001f7858(s->grab_buttons,&request,&original,&slot,&pc))
                return stop(s,pc?pc:0x1f7858,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(s->substate67_stage==PROMPT){
            if(escape)put_half(p+0x56c,0);
            s->substate67_stage=FINISH;
        }
    }
    if(s->substate67_stage==ESCAPE_SOLID){
        if(gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ESCAPE_PLAYER;
    }
    if(s->substate67_stage==ESCAPE_PLAYER){
        if(!s->player_grab)return stop(s,0x129718,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=s->player_grab(s->player_grab_context,enemy,0x1d,&pc);
        if(status)return stop(s,pc?pc:0x129718,status);
        s->substate67_stage=ESCAPE_PROMPT;
    }
    if(s->substate67_stage==ESCAPE_PROMPT){
        const gh_action_set_request request={.priority=11,.life=19,.unknown20=16};
        int original;
        unsigned slot;
        if(!s->grab_buttons)return stop(s,0x2db770,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_action_button_set_001f7858(s->grab_buttons,&request,&original,&slot,&pc))
            return stop(s,pc?pc:0x1f7858,GH_ACTOR_MOTION_UNSUPPORTED);
        put_half(p+0x56c,0);
        s->substate67_stage=FINISH;
    }
    if(s->substate67_stage==FINISH)s->substate67_stage=5;
    return advance_state0_tail(s,p);
}

/* Original paired catch shared by EM02, EM03 and the first arena boss. */
static gh_actor_motion_status advance_substate4e_002363e8(gh_enemy202_move *s,uint8_t *p)
{
    enum { ENTER=210, BIND, PROMPT, INPUT, SAMPLE, CHOOSE, ROTATE, TRANSLATE };
    gh_enemy_actor *enemy=s->enemy;
    gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    const int wave_em02=word(p+0x564)==0x202&&
        (r100_at2_enemy(work,p)||r100_at3_enemy(work,p));
    const int registered_em03=registered_r102_em03_grab_owner(s,p)||registered_canonical_em02_grab_owner(s,p);
    const int opening=work->room==0x100&&word(p+0x564)==0x203&&half(p+0x640)==19;
    const int arena_boss=word(p+0x564)==0x214&&r103_arena_boss(&enemy->entry);
    const int side=r101_arena_airborne(enemy)&&
        ((word(p+0x564)==0x202&&half(p+0x640)==0x27)||
         (word(p+0x564)==0x203&&half(p+0x640)==0x28));
    if((!registered_em03&&!wave_em02&&!r102_area11_em02(work,p)&&!side&&!opening&&!r103_arena_em03(&enemy->entry)&&!arena_boss)||
       !s->player||s->player->size<0x55c||s->player->bytes[0x2f4]!=1||
       s->player->bytes[0x2f5]!=0xb)
        return stop(s,0x2363e8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage)s->substate67_stage=ENTER;
    if(s->substate67_stage==ENTER){
        if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned phase=p[0x2f6];
        /* 236680 uses the player's signed HP to select the finisher.
         * The player can advance its half of 0B01 before the captor. */
        const int arena_end=(phase==4||phase==5)&&!positive_hp(s->player->bytes)&&
            r103_arena_em03(&enemy->entry)&&s->runtime.entry==&enemy->entry&&
            s->runtime.motion==motion&&motion->b.model==&enemy->entry.initialize.model.model&&
            gh_enemy_entry_model_has_registered_resource(motion->b.model)&&
            !invalid_registered_motion_witness(s)&&registered_own_motion_resource(s)&&
            (phase==4?(bound_recovery_row(s,0x7d8)&&completed_registered_motion_call(s,0,0,0)):
             gh_actor_motion_bound_arena_throw(motion));
        if((!arena_end&&!arena_boss&&!wave_em02&&!registered_em03&&(phase==4||phase==5))||phase>7)
            return stop(s,0x2363e8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=phase==5||phase==7?INPUT:(phase&1u)?PROMPT:BIND;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&enemy->entry.resource;
            const unsigned phase=p[0x2f6];
            const unsigned row=phase==4&&!positive_hp(s->player->bytes)?0x7f0:
                phase>=4?0x7e0:phase==2?0x7d8:0x7e8;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x236420,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),0,phase>=4?3:0,0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
            p[0x1864]=0;
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!p[0x2f6]){
            const unsigned rank=heat_category(s);
            if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            put_half(p+0x568,rank==1?20:rank==2?30:rank==5?50:40);
            put_half(p+0x56a,4);
            put_half(p+0x56e,15);
        }
        p[0x2f6]++;
        s->substate67_stage=p[0x2f6]>=5?INPUT:PROMPT;
    }
    if(s->substate67_stage==PROMPT){
        const gh_action_set_request request={.priority=11,.life=19,.unknown20=16};
        int original;
        unsigned slot;
        if(!s->grab_buttons)return stop(s,0x2db770,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_action_button_set_001f7858(s->grab_buttons,&request,&original,&slot,&pc))
            return stop(s,pc?pc:0x1f7858,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=INPUT;
    }
    if(s->substate67_stage==INPUT){
        unsigned remaining=half(p+0x56e);
        if(p[0x2f6]==1&&remaining){
            float next[3],delta[3];
            if(!position(actor,next))return stop(s,0x2364b4,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(delta,s->player->bytes+0x550,12);
            for(unsigned i=0;i<3;i++){
                next[i]=add(next[i],delta[i]);
                if(!isfinite(next[i]))return stop(s,0x2364b4,GH_ACTOR_MOTION_UNSUPPORTED);
            }
            put_half(p+0x56e,(uint16_t)(remaining-1));
            memcpy(actor->alias_f0,next,12);
        }
        if(p[0x2f6]<5){
            const uint32_t pressed=word((const uint8_t *)work+8);
            const unsigned timer=half(p+0x568);
            put_half(p+0x568,(uint16_t)(timer-((pressed&0xf0u)?1u:0u)-((pressed&0xf00000u)?4u:0u)));
        }
        put(p+0x54c,0x40400000);
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->state71_exit=(uint8_t)ended;
        s->substate67_stage=CHOOSE;
    }
    if(s->substate67_stage==CHOOSE){
        if(s->state71_exit){
            if(p[0x2f6]==1)p[0x2f6]=2;
            else if(p[0x2f6]==5)enemy_decision(p,0,0x6c,0);
            else if(p[0x2f6]==7){
                gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
                if(status)return status;
                s->substate67_stage=5;
                return advance_state0_tail(s,p);
            }else{
                const uint16_t loops=(uint16_t)(half(p+0x56a)-1u);
                if((int16_t)half(p+0x568)<1||(int16_t)loops<=0)
                    p[0x2f6]=s->player->bytes[0x2f6]=6;
                put_half(p+0x56a,loops);
                if(!positive_hp(s->player->bytes))
                    p[0x2f6]=s->player->bytes[0x2f6]=4;
            }
        }
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* Original launch selectors 2 and 3 choose the mirrored hand and aim
 * within 45 degrees of the actor. Heat 5 adds the original lateral speed. */
static gh_actor_motion_status launch_devil_projectile_0026bef0(gh_enemy202_move *s,
    const uint8_t *actor_bytes,unsigned side,gh_om_object *projectile)
{
    gh_actor_model *model=&s->runtime.entry->initialize.model.model;
    const gh_title_player_view *actor=&s->runtime.entry->object.view;
    const unsigned hand=(side^(actor_bytes[0x17c3]!=0))?16:10;
    const unsigned heat=heat_category(s);
    float origin[3],target[3];
    if(!heat||!position(s->player,target))return stop(s,0x26bef0,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_actor_part *part=NULL;
    if(hand<model->part_count&&gh_actor_model_part_at(model,hand,&part))
        return stop(s,0x26c060,GH_ACTOR_MOTION_BOUNDS);
    if(part&&part->alias_f0)memcpy(origin,part->alias_f0,12);
    else{
        float matrix[16],world[4];
        const float local[3]={0,1.3f,1.2f};
        memcpy(matrix,actor_bytes+0x80,sizeof(matrix));
        if(gh_scene_at_apply_world_001508d8(matrix,local,world))
            return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(origin,world,12);
    }
    for(unsigned i=0;i<3;i++)if(!isfinite(origin[i]))return stop(s,0x26bef0,GH_ACTOR_MOTION_UNSUPPORTED);
    const float base=number(word(actor_bytes+0x104));
    const float pi=number(0x40490fdb),limit=number(0x3f490fdb);
    uint32_t pc=0;
    float aim;
    if(gh_game_angle_001f8180(sub(target[0],origin[0]),sub(target[2],origin[2]),
        &aim,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
    float delta=sub(aim,base);
    if(delta>pi)delta=sub(delta,2*pi);
    if(delta<-pi)delta=add(delta,2*pi);
    if(delta>limit)delta=limit;
    if(delta<-limit)delta=-limit;
    float yaw;
    if(gh_id_angle_reference_001f7d48(add(base,delta),&yaw))
        return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
    float sine,cosine;
    if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
    const float lateral=heat==5?.8f:0;
    const float velocity[3]={add(mul(cosine,lateral),mul(sine,.5f)),
        0,sub(mul(cosine,.5f),mul(sine,lateral))};
    gh_om3be_state *state=(gh_om3be_state *)projectile->initialization;
    const gh_scene_placement_status status=gh_om3be_launch_001bb548(state,actor,origin,velocity,heat,3,&s->impact_bindings);
    return status?stop(s,state->common.frontier?state->common.frontier:0x1bb548,GH_ACTOR_MOTION_UNSUPPORTED):GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status launch_em03_projectile_0026bef0(gh_enemy202_move *s,uint8_t *p)
{
    gh_om_factory *factory=s->projectile_factory;
    if(!factory||p[0x2f7])return stop(s,0x26bef0,GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned heat=heat_category(s);
    if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x5f8,0);
    gh_om_object *object=NULL;
    gh_scene_placement_status placement=gh_om_factory_create_0030fa98(factory,
        &s->projectile_create[0],0x3be,0xffff,&object);
    if(placement)return stop(s,factory->frontier?factory->frontier:0x30fa98,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!object)return GH_ACTOR_MOTION_OK;

    float matrix[16],origin[4],sine,cosine;
    const float local[3]={0,1.3f,.3f};
    memcpy(matrix,p+0x80,sizeof(matrix));
    if(gh_scene_at_apply_world_001508d8(matrix,local,origin))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(gh_sdk_rotation_sincos_reference_0030a5d0(number(word(p+0x104)),&sine,&cosine,
        GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
    const float speed=heat==5?1.2f:.8f;
    const float velocity[3]={mul(sine,speed),0,mul(cosine,speed)};
    placement=gh_om_factory_initialize_runtime_3be(factory,object);
    if(placement)return stop(s,factory->frontier?factory->frontier:0x1b90d0,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_title_player_view *shooter=&s->runtime.entry->object.view;
    gh_om3be_state *state=(gh_om3be_state *)object->initialization;
    placement=gh_om3be_launch_001bb548(state,shooter,origin,velocity,heat,0,&s->impact_bindings);
    return placement?stop(s,state->common.frontier?state->common.frontier:0x1bb548,
        GH_ACTOR_MOTION_UNSUPPORTED):GH_ACTOR_MOTION_OK;
}

/* 2705D8 rank-independent far decision for EM20 in R100.
 * The three room-specific selectors preceding the range check return zero. */
/* 212E78 restores the camera once, then 212F38 calls the same selector
 * as 212D98. The rise retains 1D78/1D7C until the next Move. 212F40
 * clears the camera flag only after the choice succeeds. */
gh_actor_motion_status gh_enemy_devil_choose_rise_002705d8(gh_enemy202_move *s)
{
    if(!s)return GH_ACTOR_MOTION_ARGUMENT;
    const gh_enemy_entry *e=s->runtime.entry;
    const gh_actor_motion *m=s->runtime.motion;
    if(s->enemy||!gh_enemy_entry_has_registered_transform_resource(e)||
       !registered_motion(&s->runtime)||e->b.work->room!=0x100||
       e->request.flags!=0x400000u||e->request.entry_number!=0xff||
       e->request.appearance||e->request.dependency_flags||e->resource.file_extent<0x1d80)
        return stop(s,0x2705d8,GH_ACTOR_MOTION_UNSUPPORTED);
    uint8_t *p=e->object.view.bytes;
    const gh_actor_motion_invocation *call=&m->original_call;
    if(word(p+0x2f4)!=0x30400u||!p[0x616]||!p[0x436]||
       !m->complete||m->step_stage||m->sequence_pending||m->sequence_stage||
       !own_motion_resource(&m->b)||m->b.model->motion_owner!=m||
       m->b.resource_bytes!=e->resource.file_extent||!bound_recovery_row(s,0x1d78)||
       !call->complete||!call->release_previous||call->model!=m->b.model||
       call->work!=e->b.work||call->resource!=e->resource.bytes||
       call->resource_bytes!=e->resource.file_extent||call->motion_offset!=m->motion.offset||
       call->candidate_offset!=m->sequence_offset||call->start_frame_bits||m->start_frame_bits||
       call->blend_frames||m->blend_frames||call->flags!=m->flags||(m->flags&~2u))
        return stop(s,0x2705d8,GH_ACTOR_MOTION_UNSUPPORTED);
    return choose_devil_002705d8(s,p);
}

/* 217D90 selects a six-unit forward leap, with original player-side
 * jitter and the optional authored/player-relative destination. */
static gh_actor_motion_status devil_forward_leap_00217d90(gh_enemy202_move *s,
    const uint8_t *p,const float origin[3],const float target[3],float sine,float cosine,
    gh_game_mt *random,float destination[3],uint16_t *tracking)
{
    uint32_t pc=0,draw;
    const float distance=number(word(p+0x618));
    if(!s->player->bytes||s->player->size<0x108||!isfinite(distance)||distance<0)
        return stop(s,0x217d90,GH_ACTOR_MOTION_UNSUPPORTED);
    float angle;
    if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,target,origin,
        number(word(s->player->bytes+0x104)),number(0x40490fdb),&angle,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_game_mt_next_0030f348(random,&draw))
        return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
    fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
    const volatile float number31=(float)(draw>>1);
    const float fraction=mul(number31,0x1p-31f);
    const float side=distance<100.0f?add(mul(fraction,0.5f),1.0f):add(fraction,1.5f);
    const float x=angle<0?-side:side;
    destination[0]=add(origin[0],add(mul(cosine,x),mul(sine,6.0f)));
    destination[1]=origin[1];
    destination[2]=add(origin[2],add(mul(-sine,x),mul(cosine,6.0f)));
    if(fesetenv(&env))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
    *tracking=0;
    if(distance>=49.0f){
        if(gh_game_mt_next_0030f348(random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!(draw&1u))return GH_ACTOR_MOTION_OK;
    }
    memcpy(destination,p+0x16a0,12);
    if(gh_game_mt_next_0030f348(random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!(draw&3u)){
        const float local[3]={0,0,-2};
        float matrix[16],world[4];
        memcpy(matrix,s->player->bytes+0x80,sizeof(matrix));
        if(gh_scene_at_apply_world_001508d8(matrix,local,world))
            return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(destination,world,12);
        *tracking=1;
    }
    return GH_ACTOR_MOTION_OK;
}

/* EM20 selector 12 plans the original approach or the retreat through
 * three clearance rays, then binds and samples the take-off sequence. */
static gh_actor_motion_status advance_devil_retreat_00217980(gh_enemy202_move *s,uint8_t *p)
{
    enum { PLAN=210, BIND, ANNOUNCE, LEAP_SOUND, LEAP_INIT, LEAP_MOVE,
        LAND_BIND, HOLD_BIND, HOLD_TIMER, TURN, SAMPLE, LEAP_TIMER, LAND_END,
        ROTATE, TRANSLATE, HOLD_END, CHOOSE_ATTACK, CHOOSE_RETREAT, CHOOSE_IDLE,
        LAND_GRAB_ROTATE, LAND_GRAB_TRANSLATE, LAND_JUMP, LAND_CHECK, HOLD_JUMP, HOLD_CLOCK };
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *entry=runtime->entry;
    const gh_boot_work *work=entry->b.work;
    const gh_title_player_view *actor=&entry->object.view;
    gh_actor_motion *motion=runtime->motion;
    uint32_t pc=0;
    const int street=entry->request.dependency_kind==0x221;
    if(((street||entry->transform_owner||work->room!=0x100)&&!registered_devil_resource(s))||
       (street?(!gh_enemy_entry_r101_devil_matches(entry,p)||p[0x17c3]>1):
        word(p+0x564)!=0x220)||half(p+0x640)!=0xff||
       !runtime->bindings->canonical_rate)
        return stop(s,0x217980,GH_ACTOR_MOTION_UNSUPPORTED);
    if(entry->transform_owner&&!s->wait_resource.owner)s->wait_resource=entry->resource.source;
    if(!s->substate67_stage){
        if(p[0x2f6]>7)return stop(s,0x217980,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!p[0x2f6]&&p[0x2f7]>1)
            return stop(s,0x217aa4,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x08000400u);
        if(p[0x2f6]==6)s->substate67_stage=HOLD_BIND;
        else if(p[0x2f6]==4){
            unsigned variant=p[0x2f7];
            unsigned previous_mirror=p[0x17c3]?2u:0u;
            /* 218588 and 2185E8 skip the draw for 221. Only the forward
             * landing replaces its side, using +16D0 bit 28. The other
             * variant clears S2 in the JAL delay slot before drawing. */
            if(street&&variant<2){
                if(!variant)p[0x17c3]=(uint8_t)((word(p+0x16d0)>>28)&1u);
            }else if(variant<2){
                previous_mirror=0;
                uint32_t random;
                if(gh_game_mt_next_0030f348(&entry->b.init->random,&random))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                p[0x17c3]=(uint8_t)((random&1u)==0);
            }else if(variant>3)return stop(s,0x218548,GH_ACTOR_MOTION_UNSUPPORTED);
            s->reaction_resource_offset=gh_actor_motion_transform_retreat_row(variant,p[0x17c3],4);
            s->substate67_phase=(uint8_t)(previous_mirror|(p[0x17c3]?2u:0u));
            s->substate67_stage=LAND_BIND;
        }else if(p[0x2f6]==2){
            put(p+0x24c,0);
            put(p+0x250,word(p+0x250)|0x10u);
            s->substate67_stage=LEAP_SOUND;
        }else s->substate67_stage=p[0x2f6]==3?LEAP_MOVE:p[0x2f6]?TURN:PLAN;
    }
    if(s->substate67_stage==PLAN){
        float origin[3],player[3],target[3],yaw,turn,sine,cosine;
        if(!position(actor,origin)||!position(s->player,player))
            return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2179e4,GH_ACTOR_MOTION_CALLEE);
        const float height=ordered_abs(sub(player[1],origin[1]));
        if(fesetenv(&env)||!isfinite(height))return stop(s,0x2180b0,GH_ACTOR_MOTION_UNSUPPORTED);
        const int guided=height<1.0f&&(word(p+0x16d0)&0x200000u);
        const int approaching=p[0x2f7]==0;
        gh_game_mt random=entry->b.init->random;
        float destination[3];
        uint16_t tracking=0;
        if(!guided){
            /* 2179C4 uses the original route's current target without searching rays. */
            memcpy(target,p+0x16a0,sizeof(target));
            memcpy(destination,target,sizeof(destination));
        }else{
            memcpy(target,p+0x1690,sizeof(target));
            yaw=number(word(p+0x104));
            if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,target,yaw,
                number(0x40490fdb),&turn,&pc))
                return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x217a88,GH_ACTOR_MOTION_CALLEE);
            yaw=add(yaw,turn);
            if(fesetenv(&env)||gh_id_angle_reference_001f7d48(yaw,&yaw))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sine,&cosine,
                GH_STATIC_BINARY32_REFERENCE,&pc))
                return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);

            if(approaching){
                gh_actor_motion_status status=devil_forward_leap_00217d90(s,p,origin,target,
                    sine,cosine,&random,destination,&tracking);
                if(status)return status;
            }else{
                static const float rays[3][2]={{0,-4},{-4,-2},{4,-2}};
                unsigned index=0;
                for(;index<3;++index){
                    const float x=rays[index][0],z=rays[index][1];
                    if(!set_round(&env,FE_TOWARDZERO))
                        return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
                    const float y=add(origin[1],0.5f);
                    const gh_scene_ray_request ray={.mask=7,.segmented=1,
                        .from={origin[0],y,origin[2],1},
                        .to={add(origin[0],add(mul(cosine,x),mul(sine,z))),y,
                            add(origin[2],add(mul(-sine,x),mul(cosine,z))),1}};
                    if(fesetenv(&env))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
                    int hit;
                    if(gh_scene_ray_query_00131e10(runtime->bindings->actors,&ray,&hit,&pc))
                        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(!hit)break;
                }

                float x=0,z=index==3?7.0f:-7.0f;
                if(index==0){
                    uint32_t draw;
                    if(gh_game_mt_next_0030f348(&random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    x=number(gh_frame_jitter_bits_0031d020_word(draw))*2.0f;
                }else if(index<3)x=index==1?-5.0f:5.0f;
                if(!set_round(&env,FE_TOWARDZERO))
                    return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
                const float delta[3]={add(mul(cosine,x),mul(sine,z)),0,
                    add(mul(-sine,x),mul(cosine,z))};
                destination[0]=add(origin[0],delta[0]);
                destination[1]=origin[1];
                destination[2]=add(origin[2],delta[2]);
                if(fesetenv(&env))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
            }
        }
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
        const float difference[3]={sub(destination[0],origin[0]),sub(destination[1],origin[1]),
            sub(destination[2],origin[2])};
        const float player_x=sub(player[0],origin[0]),player_z=sub(player[2],origin[2]);
        if(fesetenv(&env))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
        float heading,heading_player;
        if(gh_game_angle_001f8180(difference[0],difference[2],&heading,
            GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc)||
           gh_game_angle_001f8180(player_x,player_z,&heading_player,
            GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2da1f8,GH_ACTOR_MOTION_CALLEE);
        turn=sub(heading,heading_player);
        if(turn>number(0x40490fdb))turn=sub(turn,number(0x40c90fdb));
        if(turn<-number(0x40490fdb))turn=add(turn,number(0x40c90fdb));
        if(fesetenv(&env))return stop(s,0x2da1f8,GH_ACTOR_MOTION_CALLEE);
        const float angle=ordered_abs(turn);
        p[0x2f7]=angle<0.7853982f?0:angle>2.3561945f?1:turn<0?2:3;
        memcpy(p+0x5d0,destination,12);
        memcpy(p+0x5e0,target,12);
        memcpy(p+0x5c0,difference,12);
        const int retreat=guided&&!approaching;
        if(retreat)put(p+0x54c,0x41200000);
        put_half(p+0x568,tracking);
        s->substate67_phase=retreat?2:0;
        put(p+0x250,word(p+0x250)&~0x10u);
        put(p+0x24c,0x3f800000);
        entry->b.init->random=random;
        s->substate67_stage=BIND;
    }
    if(s->substate67_stage==BIND||s->substate67_stage==LAND_BIND||s->substate67_stage==HOLD_BIND){
        const int landing=s->substate67_stage==LAND_BIND;
        const int holding=s->substate67_stage==HOLD_BIND;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const gh_object_view *resource=&entry->resource;
            const unsigned variant=p[0x2f7];
            const size_t row=landing?s->reaction_resource_offset:
                gh_actor_motion_transform_retreat_row(variant,p[0x17c3],holding?6:0);
            if(row==SIZE_MAX||!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x2181b4,GH_ACTOR_MOTION_BOUNDS);
            /* 21821C, 21867C and 2188D8 all supply t1=0. Only the
             * launch seeks, but all three release their previous SEQ. */
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                !landing&&!holding&&s->substate67_phase?0x40000000u:0u,holding?10u:2u,
                landing?s->substate67_phase:p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(landing){
            p[0x2f6]=5;
            s->substate67_stage=TURN;
        }else s->substate67_stage=holding?HOLD_TIMER:ANNOUNCE;
    }
    if(s->substate67_stage==HOLD_TIMER){
        const unsigned heat=heat_category(s);
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        static const uint8_t idle_wait[]={0,45,35,10,10,5};
        static const uint8_t close_wait[]={0,15,10,5,5,0};
        uint32_t draw;
        if(gh_game_mt_next_0030f348(&entry->b.init->random,&draw))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        const float distance=number(word(p+0x618));
        put_half(p+0x568,distance<4.0f?close_wait[heat]:(draw&1u)?30u:idle_wait[heat]);
        put_half(p+0x56a,0);
        p[0x2f6]=7;
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==ANNOUNCE||s->substate67_stage==LEAP_SOUND){
        const int takeoff=s->substate67_stage==LEAP_SOUND;
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=actor,.bank=1,
            .program=(int16_t)(half(p+0x424)+(takeoff?0x21u:10u))};
        uint32_t handle;
        const gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&cue,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        if(takeoff)s->substate67_stage=LEAP_INIT;
        else{
            p[0x2f6]=1;
            s->substate67_stage=TURN;
        }
    }
    if(s->substate67_stage==LEAP_INIT){
        float origin[3];
        if(!position(actor,origin))return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x1f7e28,GH_ACTOR_MOTION_CALLEE);
        const float x=sub(number(word(p+0x5d0)),origin[0]);
        const float z=sub(number(word(p+0x5d8)),origin[2]);
        const float length=sqrtf(add(mul(x,x),mul(z,z)));
        const float distance=half(p+0x568)?fmaxf(sub(length,1.0f),0.0f):fminf(length,10.0f);
        volatile float reciprocal=length>0?1.0f/length:0.0f;
        const float one_third=number(0x3eaaaaabu);
        const float delta_x=mul(mul(mul(x,reciprocal),distance),one_third);
        const float delta_z=mul(mul(mul(z,reciprocal),distance),one_third);
        const float delta_w=mul(mul(length>0?number(word(p+0x5cc)):1.0f,distance),one_third);
        if(fesetenv(&env)||!isfinite(length)||!isfinite(delta_x)||!isfinite(delta_z)||!isfinite(delta_w))
            return stop(s,0x1f7e28,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x5c0,bits(delta_x));
        put(p+0x5c4,0);
        put(p+0x5c8,bits(delta_z));
        put(p+0x5cc,bits(delta_w));
        put(p+0x600,0x40400000u);
        p[0x2f6]=3;
        s->substate67_stage=LEAP_MOVE;
    }
    if(s->substate67_stage==LEAP_MOVE){
        float origin[3],next[4];
        const float rate=number(word(p+0x5a8));
        if(!position(actor,origin)||!isfinite(rate))
            return stop(s,0x2184a8,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2184a8,GH_ACTOR_MOTION_CALLEE);
        for(unsigned i=0;i<4;++i)
            next[i]=add(number(word(actor->alias_f0+4*i)),mul(number(word(p+0x5c0+4*i)),rate));
        if(fesetenv(&env))return stop(s,0x2184a8,GH_ACTOR_MOTION_CALLEE);
        for(unsigned i=0;i<4;++i)
            if(!isfinite(next[i]))return stop(s,0x2184a8,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(actor->alias_f0,next,sizeof(next));
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        float origin[3],player[3],turn;
        const float yaw=number(word(p+0x104));
        const float rate=number(word(p+0x5a8)),work_rate=number(word((const uint8_t *)work+0x55c));
        fenv_t env;
        if(!position(actor,origin)||!position(s->player,player)||!isfinite(yaw)||
           !isfinite(rate)||!isfinite(work_rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        const float cap=p[0x2f6]==3?number(0x40490fdb):mul(rate,p[0x2f6]==7?0.19634955f:0.3926991f);
        if((p[0x2f6]==5||p[0x2f6]==7)&&(!(word(p+0x16d0)&0x200000u)||
           ordered_abs(sub(player[1],origin[1]))>=1.0f))
            memcpy(player,p+0x16a0,12);
        const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
            origin,player,yaw,mul(cap,work_rate),&turn,&pc);
        const float next=status?yaw:add(yaw,turn);
        const float alpha=p[0x2f6]==5?add(number(word(p+0x24c)),mul(rate,0.2f)):0.0f;
        if(fesetenv(&env)||status||!isfinite(alpha))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        float adjusted;
        if(gh_id_angle_reference_001f7d48(next,&adjusted))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x104,bits(adjusted));
        if(p[0x2f6]==5){
            put(p+0x24c,bits(fminf(alpha,1.0f)));
            const uint32_t flags=word(p+0x250);
            put(p+0x250,alpha>1.0f?flags&~0x10u:flags|0x10u);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(p[0x2f6]==3)s->substate67_stage=LEAP_TIMER;
        else if(p[0x2f6]==5&&ended)s->substate67_stage=LAND_END;
        else{
            if(ended&&p[0x2f6]==1)p[0x2f6]=2;
            s->substate67_stage=ROTATE;
        }
    }
    if(s->substate67_stage==LAND_END){
        int selected;
        const gh_actor_motion_status status=enemy_door_ray_0024bb68(s,p,&selected);
        if(status)return status;
        if(selected)s->substate67_stage=5;
        else s->substate67_stage=LAND_JUMP;
    }
    if(s->substate67_stage==LAND_JUMP){
        const gh_actor_motion_status status=gh_enemy_door_jump_0024bda0(s,entry,s->elf,s->elf_bytes);
        if(status)return status;
        s->substate67_stage=p[0x2f5]==0x74?5:LAND_CHECK;
    }
    if(s->substate67_stage==LAND_CHECK){
        /* The original callee retains its R100 exclusion. */
        float origin[3],player[3];
        if(!position(actor,origin)||!position(s->player,player))
            return stop(s,0x2db6b0,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x2187e0,GH_ACTOR_MOTION_CALLEE);
        const float height=ordered_abs(sub(player[1],origin[1]));
        if(fesetenv(&env)||!isfinite(height))
            return stop(s,0x2187e0,GH_ACTOR_MOTION_UNSUPPORTED);
        float angle=0;
        /* 270D00's EM20 branch tests the same height using the live positions.
         * The following angle is measured from the player's facing. */
        if(number(word(p+0x618))<6.25f&&height<0.1f&&
           gh_player_target_angle_002da038(s->elf,s->elf_bytes,player,origin,
                number(word(s->player->bytes+0x104)),number(0x40490fdb),&angle,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(ordered_abs(angle)>2.3561945f){
            enemy_decision(p,0,0x4b,0);
            s->substate67_stage=LAND_GRAB_ROTATE;
        }else{
            p[0x2f6]=6;
            s->substate67_stage=ROTATE;
        }
    }
    if(s->substate67_stage==LAND_GRAB_ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=LAND_GRAB_TRANSLATE;
    }
    if(s->substate67_stage==LAND_GRAB_TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
    }
    if(s->substate67_stage==LEAP_TIMER){
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x21851c,GH_ACTOR_MOTION_CALLEE);
        const float remaining=sub(number(word(p+0x600)),number(word(p+0x5a8)));
        if(fesetenv(&env)||!isfinite(remaining))
            return stop(s,0x21851c,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x600,bits(remaining));
        if(remaining<=0)p[0x2f6]=4;
        s->substate67_stage=5;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_scaled_0014f928(actor,work,p[0x2f6]==7?1.0f:0.75f,
            GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=p[0x2f6]==7?HOLD_END:5;
    }
    if(s->substate67_stage==HOLD_END){
        int selected;
        const gh_actor_motion_status status=enemy_door_ray_0024bb68(s,p,&selected);
        if(status)return status;
        s->substate67_stage=selected?5:HOLD_JUMP;
    }
    if(s->substate67_stage==HOLD_JUMP){
        const gh_actor_motion_status status=gh_enemy_door_jump_0024bda0(s,entry,s->elf,s->elf_bytes);
        if(status)return status;
        s->substate67_stage=p[0x2f5]==0x74?5:HOLD_CLOCK;
    }
    if(s->substate67_stage==HOLD_CLOCK){
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x218a7c,GH_ACTOR_MOTION_CALLEE);
        const float alpha=add(number(word(p+0x24c)),mul(number(word(p+0x5a8)),0.2f));
        if(fesetenv(&env)||!isfinite(alpha))
            return stop(s,0x218a7c,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x24c,bits(fminf(alpha,1.0f)));
        const uint32_t flags=word(p+0x250);
        put(p+0x250,alpha>1.0f?flags&~0x10u:flags|0x10u);
        const uint16_t remaining=(uint16_t)(half(p+0x568)-1);
        put_half(p+0x568,remaining);
        s->substate67_stage=(int16_t)remaining<=0?CHOOSE_ATTACK:5;
    }
    if(s->substate67_stage==CHOOSE_ATTACK){
        /* The scheduled 272588 weapon probe returns zero for dependency 0220. */
        int chosen;
        const gh_actor_motion_status status=devil_near_choice_00262aa8(s,p,0,&chosen);
        if(status)return status;
        s->substate67_stage=chosen?5:CHOOSE_RETREAT;
    }
    if(s->substate67_stage==CHOOSE_RETREAT){
        const float distance=number(word(p+0x618));
        const float rate=number(word(p+0x5a8));
        if(distance<25.0f&&half(p+0x56a)){
            put_half(p+0x56a,half(p+0x56a)-1);
            s->substate67_stage=5;
        }else{
            gh_game_mt random=entry->b.init->random;
            uint32_t draw;
            unsigned selector=0;
            if(!isfinite(rate)||!isfinite(distance))
                return stop(s,0x218b18,GH_ACTOR_MOTION_UNSUPPORTED);
            if(p[0x2f7]==1){
                if(distance<100.0f){
                    if(gh_game_mt_next_0030f348(&random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    if((draw&1u)&&!entry->b.init->heat[0x10]&&rate>=1.0f)selector=0x12;
                }
                if(!selector&&distance>49.0f){
                    if(gh_game_mt_next_0030f348(&random,&draw))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(draw&1u)selector=0x6b;
                }
            }
            entry->b.init->random=random;
            if(selector){
                enemy_decision(p,0,selector,selector==0x12);
                s->substate67_stage=5;
            }else s->substate67_stage=CHOOSE_IDLE;
        }
    }
    if(s->substate67_stage==CHOOSE_IDLE){
        const gh_actor_motion_status status=choose_devil_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* Selector 23 shares its turning and motion update between EM20 and EM03. */
static gh_actor_motion_status advance_ranged_002269f0(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=200, TURN, SAMPLE, CHOOSE, ROTATE, TRANSLATE, MARKERS };
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *entry=runtime->entry;
    const gh_boot_work *work=entry->b.work;
    const gh_title_player_view *actor=&entry->object.view;
    gh_actor_motion *motion=runtime->motion;
    uint32_t pc=0;

    const int owned=!s->enemy&&entry->transform_owner;
    /* 226A74..80 dispatches 220 through 222 to the shared HP selector. */
    const int devil=!s->enemy&&(work->room==0x100||owned)&&
        word(p+0x564)==(owned?entry->request.dependency_kind:0x220)&&
        (p[0x2f7]==2||(owned&&s->substate67_stage>=ROTATE));
    if(owned){
        const int opening=!s->substate67_stage&&word(p+0x2f4)==0x02002300u;
        const int binding=s->substate67_stage==BIND&&s->substate67_motion.active;
        if(!registered_devil_resource(s)||p[0x17c3]>1||
           (opening?(!runtime_motion_invocation(s,0,10,2u*p[0x17c3],1,1)||
             (!bound_recovery_row(s,0x1bc0)&&!bound_recovery_row(s,0x1bc8))):
             (!binding&&!registered_devil_ranged_index(s))))
            return stop(s,0x2269f0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!s->wait_resource.owner)s->wait_resource=entry->resource.source;
    }
    const int em03=s->enemy&&p[0x2f7]<=1&&gh_enemy203_is_r104_entry(&entry->request,work->room);
    if((!devil&&!em03)||!runtime->bindings->canonical_rate)
        return stop(s,0x2269f0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        s->substate67_stage=p[0x2f6]==0?BIND:p[0x2f6]==1?TURN:MARKERS;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        const gh_object_view *resource=&entry->resource;
        const unsigned heat=heat_category(s);
        if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!call->active){
            const int maximum=(int16_t)half(p+0x548);
            const int current=(int16_t)half(p+0x54a);
            const size_t row=em03?(p[0x2f7]?0x19a4:0x19c8):
                (current>maximum/2?0x1cd0:0x1cdc);
            const size_t sequence=row+(devil&&heat==5?8u:4u);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<sequence+4||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x226b10,GH_ACTOR_MOTION_BOUNDS);

            p[0x1864]=0;
            put(p+0x5f4,em03?60u:0u);
            put(p+0x5f0,em03?50u:25u);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+sequence),
                0,10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        static const uint32_t devil_turns[]={0,18,20,22,22,25};
        if(em03){
            /* The original rank table scales the 50-tick turning period. */
            static const uint32_t multiplier[]={0,0x3f400000,0x3f4ccccd,0x3f666666,
                                               0x3f666666,0x3f800000};
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x226f84,GH_ACTOR_MOTION_UNSUPPORTED);
            const float turns=mul(50.0f,number(multiplier[heat]));
            if(fesetenv(&env))return stop(s,0x226f84,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,(uint32_t)turns);
        }else put(p+0x5f0,devil_turns[heat]);
        put(p+0x5f8,1);
        put(p+0x600,word(p+0x104));
        p[0x2f6]=1;
        put(p+0x5fc,0);
        put(p+0x604,0);
        put_half(p+0x568,0);
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const uint32_t remaining=word(p+0x5f0);
        if(remaining){
            float origin[3],target[3],turn;
            const float rate=number(word(p+0x5a8)),base=number(word(p+0x600));
            const float yaw=number(word(p+0x104));
            fenv_t env;
            if(!position(actor,origin)||!position(s->player,target)||
               !isfinite(rate)||!isfinite(base)||!isfinite(yaw)||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x227014,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_player_target_status status=gh_player_target_angle_002da038(
                s->elf,s->elf_bytes,origin,target,base,mul(rate,number(0x3e490fdb)),&turn,&pc);
            float next_base=status?base:add(base,turn);
            float next_yaw=status?yaw:add(yaw,turn);
            if(fesetenv(&env)||status)
                return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next_base,&next_base)||
               gh_id_angle_reference_001f7d48(next_yaw,&next_yaw))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,remaining-1);
            put(p+0x600,bits(next_base));
            put(p+0x104,bits(next_yaw));
        }
        uint32_t counter=word(p+0x5f4);
        if((half(p+0x3ac)&1u)&&(int32_t)counter>=11)counter=10;
        if(counter){
            put(p+0x5f4,counter-1);
            put(p+0x16d0,word(p+0x16d0)|0x800000u);
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *runtime->bindings->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ended?CHOOSE:ROTATE;
    }
    if(s->substate67_stage==CHOOSE){
        const gh_actor_motion_status status=em03?choose_after_substate_002705d8(s,p):
            choose_devil_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=em03?ROTATE:5;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=MARKERS;
    }
    if(s->substate67_stage==MARKERS){
        const unsigned marks=half(p+0x3ac)&3u;
        if(em03){
            /* 227130/227158 consume the shared arming bit before 26BEF0. */
            if(((marks&1u)&&word(p+0x5f8))||s->projectile_create[0].bound){
                gh_actor_motion_status launch=launch_em03_projectile_0026bef0(s,p);
                if(launch)return launch;
            }
        }else if(marks&&word(p+0x5f8)){
            gh_om_factory *factory=s->projectile_factory;
            if(!factory)return stop(s,0x26bef0,GH_ACTOR_MOTION_UNSUPPORTED);
            for(unsigned side=0;side<2;side++){
                if(!(marks&(1u<<side)))continue;
                gh_om_object *projectile=NULL;
                gh_om_runtime_create *create=&s->projectile_create[side];
                gh_scene_placement_status status=owned?
                    gh_om_factory_create_transform_3be(factory,create,entry,&projectile):
                    gh_om_factory_create_0030fa98(factory,create,0x3be,0xffff,&projectile);
                if(status)return stop(s,factory->frontier?factory->frontier:0x30fa98,GH_ACTOR_MOTION_UNSUPPORTED);
                if(projectile){
                    status=gh_om_factory_initialize_runtime_3be(factory,projectile);
                    if(status)return stop(s,factory->frontier?factory->frontier:0x1b90d0,GH_ACTOR_MOTION_UNSUPPORTED);
                    gh_actor_motion_status launch=launch_devil_projectile_0026bef0(s,p,side,projectile);
                    if(launch)return launch;
                }
            }
            put(p+0x5f8,0);
        }else put(p+0x5f8,1);
        if(marks)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* 2426A0 preserves the script-controlled 7D phase, including the original
 * standby clip and the bit29-triggered alternate clip. */
static gh_actor_motion_status advance_r103_boss_idle_002426a0(gh_enemy202_move *s,uint8_t *p)
{
    enum {BIND_CLIP=40,STEP_CLIP,ROOT_ROTATION,ROOT_TRANSLATION,FINISH};
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_entry *entry=&enemy->entry;
    if(!gh_enemy204_is_r103_entry(&entry->request,entry->b.work->room)||entry->request.entry_number>=2)
        return stop(s,0x2426a0,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    if(!s->substate67_stage){
        if(gh_collision_solid_set_enabled_001351d8(enemy->b.solids,&entry->object.view,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16d0,word(p+0x16d0)|0x31000u);
        s->substate67_phase=p[0x2f6];
        switch(s->substate67_phase){
        case 0: case 2: s->substate67_stage=BIND_CLIP;break;
        case 1: case 3: s->substate67_stage=STEP_CLIP;break;
        default: s->substate67_stage=5;break;
        }
    }
    if(s->substate67_stage==BIND_CLIP){
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const int alternate=s->substate67_phase==2;
            const size_t directory=alternate?0x1b58:0x3f4;
            const gh_object_view *resource=&entry->resource;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent>resource->size||
               resource->file_extent<directory+8||motion->b.resource!=resource->bytes)
                return stop(s,alternate?0x242814:0x242740,GH_ACTOR_MOTION_BOUNDS);
            const uint32_t start=!alternate&&entry->request.dependency_kind==0x215?0x41c80000:0;
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+directory),word(resource->bytes+directory+4),
                start,alternate?3:10,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!s->substate67_phase)put(p+0x16d0,word(p+0x16d0)&~0x20000000u);
        ++p[0x2f6];
        s->substate67_stage=STEP_CLIP;
    }
    if(s->substate67_stage==STEP_CLIP){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(s->substate67_phase>=2&&ended)p[0x2f6]=0;
        s->substate67_stage=ROOT_ROTATION;
    }
    if(s->substate67_stage==ROOT_ROTATION){
        if(gh_player_root_rotation_0014f9f0(&entry->object.view,entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ROOT_TRANSLATION;
    }
    if(s->substate67_stage==ROOT_TRANSLATION){
        if(gh_player_root_translation_0014f928(&entry->object.view,entry->b.work,
            GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=FINISH;
    }
    if(s->substate67_stage==FINISH){
        if(s->substate67_phase<2){
            if(number(word(p+0x16c0))>0){
                const gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
                if(status)return status;
            }
            if(word(p+0x16d0)&0x20000000u)p[0x2f6]=2;
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* 22D618 and 22D784 apply the flank's saved steering and displacement. */
static gh_actor_motion_status pincer_flank_step(gh_enemy202_move *s,uint8_t *p,
    gh_title_player_view *actor)
{
    float origin[3],next[3];
    const float turn=number(word(p+0x600)),rate=number(word(p+0x5a8));
    const float yaw=number(word(p+0x104));
    fenv_t env;
    if(!position(actor,origin)||!isfinite(turn)||!isfinite(rate)||!isfinite(yaw)||
       !set_round(&env,FE_TOWARDZERO))
        return stop(s,0x22d628,GH_ACTOR_MOTION_UNSUPPORTED);
    const float step=mul(mul(turn,number(0x3e99999au)),rate);
    const float remaining=sub(turn,step),next_yaw=add(yaw,step);
    for(unsigned i=0;i<3;++i)next[i]=add(origin[i],mul(number(word(p+0x590+4*i)),rate));
    if(fesetenv(&env)||!isfinite(remaining)||!isfinite(next_yaw)||
       !isfinite(next[0])||!isfinite(next[1])||!isfinite(next[2]))
        return stop(s,0x22d654,GH_ACTOR_MOTION_CALLEE);
    put(p+0x600,bits(remaining));put(p+0x104,bits(next_yaw));
    memcpy(actor->alias_f0,next,sizeof(next));
    return GH_ACTOR_MOTION_OK;
}

/* 22C3F8 and 22CBC8 share the approach and wait phases of the paired attack. */
static gh_actor_motion_status advance_boss_pincer(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=190, CUE, TURN, SAMPLE, ROTATE, TRANSLATE, HOLD_TIMERS, CANCEL, CHOOSE, COLLISION,
           ATTACK_BIND, ATTACK_OFFSET_START, ATTACK_OFFSET_STEP, ATTACK_SAMPLE,
           ATTACK_CHOOSE, ATTACK_ROTATE, ATTACK_TRANSLATE, ATTACK_SIGNAL,
           IMPACT_ALIGN, IMPACT_GIVE, IMPACT_PEER, CHARGE_RATE, CHARGE_UPDATE, CHARGE_EFFECT,
           RECOVERY_HEADING, RECOVERY_TARGET, RECOVERY_STEP, FLANK_ADVANCE, FLANK_WALL };
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_entry *entry=&enemy->entry;
    const int flank=s->pending_ai_pc==0x22cbc8;
    if(!r103_arena_boss(entry))
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_game_init_state *init=entry->b.init;
    const unsigned stamp=entry->request.entry_number;
    const gh_game_title_player *peer_owner=init->enemy_r103_boss[stamp^1u];
    const gh_title_player_view *peer=peer_owner?&peer_owner->view:NULL;
    gh_title_player_view *actor=&entry->object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    if(!s->substate67_stage){
        put(p+0x16d4,word(p+0x16d4)|4u);
        if(flank){
            /* 262A10 checks whether any of the four Give objects hit Gene. */
            for(unsigned i=1;i<5;++i){
                const gh_hitarea_object *give=&enemy->hitareas.units[i];
                const gh_title_player_view *hit=NULL;
                if(!enemy->hitareas.created[i]||
                   (!give->fallback&&gh_hitarea_object_last_hit_actor(give,&hit)))
                    return stop(s,0x262a10,GH_ACTOR_MOTION_UNSUPPORTED);
                if(hit&&hit->bytes&&hit->size>=0x300&&half(hit->bytes+0x2fe)==0x100){
                    p[0x1864]=1;
                    break;
                }
            }
        }
        if(p[0x2f6]==11&&init->enemies[0x5a2])++p[0x2f6];
        const unsigned phase=p[0x2f6];
        if(phase>(unsigned)(flank?17:13))return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_phase=phase;
        if(phase==12)s->substate67_stage=RECOVERY_HEADING;
        else if(phase==13)s->substate67_stage=flank?RECOVERY_STEP:ATTACK_SAMPLE;
        else if(phase==14||phase==16)s->substate67_stage=ATTACK_BIND;
        else if(phase==15||phase==17)s->substate67_stage=ATTACK_SAMPLE;
        else if(phase==6||phase==8||phase==10){
            if(phase==6&&!flank)init->enemies[0x5a4]|=(uint8_t)(1u<<stamp);
            s->substate67_stage=ATTACK_BIND;
        }else if(phase==11){
            s->substate67_stage=CHARGE_RATE;
        }else if(phase==7||phase==9){
            s->substate67_stage=phase==7&&flank?ATTACK_OFFSET_STEP:ATTACK_SAMPLE;
        }else if(phase==0||phase==2){
            if(!phase)p[0x1864]=0;
            s->substate67_stage=BIND;
        }else{
            if(phase==4){
                const unsigned rank=heat_category(s);
                if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
                put(p+0x600,rank==5?0x41800000u:0x42340000u);
                ++p[0x2f6];
            }
            s->substate67_stage=TURN;
        }
    }
    const int impact=s->substate67_phase>=8;
    const int recovery=s->substate67_phase>=12;
    const int charging=s->substate67_phase>=10&&!recovery;
    const int ending=s->substate67_phase>=16;
    const int flank_advance=s->substate67_phase>=14&&!ending;
    if(s->substate67_stage==RECOVERY_HEADING){
        const float shared_yaw=number(word(init->enemies+0x59c));
        float yaw=shared_yaw;
        if(!isfinite(yaw))return stop(s,flank?0x22d4b0:0x22cab4,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!flank){
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x22cab4,GH_ACTOR_MOTION_CALLEE);
            const float reversed=add(shared_yaw,number(0x40490fdbu));
            if(fesetenv(&env)||gh_id_angle_reference_001f7d48(reversed,&yaw))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        put(p+0x104,bits(yaw));
        s->substate67_stage=ATTACK_BIND;
    }
    if(s->substate67_stage==ATTACK_BIND){
        const size_t row=ending?0x1ae8:flank_advance?0x1ae0:
            (recovery?0x1ad0:charging?0x1ac0:impact?0x1ab0:0x1aa0)+(flank?8:0);
        const gh_object_view *resource=&entry->resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            if(flank_advance)p[0x1864]=0;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                /* 22D4E4 clears raw t1 for the phase-12 flank recovery. */
                0,ending||!impact?3:0,0,flank&&s->substate67_phase==12);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(ending||flank_advance){
            if(flank_advance)put(p+0x604,0x41c80000u);
            ++p[0x2f6];
            s->substate67_stage=ATTACK_SAMPLE;
        }else if(charging){
            put(p+0x604,0x3f800000u);
            if(flank)put(p+0x608,0x41f00000u);
            ++p[0x2f6];
            s->substate67_stage=CHARGE_RATE;
        }else if(flank)s->substate67_stage=recovery?RECOVERY_TARGET:impact?IMPACT_ALIGN:ATTACK_OFFSET_START;
        else{
            ++p[0x2f6];
            s->substate67_stage=ATTACK_SAMPLE;
        }
    }
    if(s->substate67_stage==RECOVERY_TARGET){
        /* 22D4EC steers the flank follow-up toward Gene, up to pi/4. */
        float origin[3],target[3],turn,heading,sine,cosine;
        const float yaw=number(word(p+0x104));
        if(!position(actor,origin)||!position(s->player,target)||
           gh_player_target_angle_002da038(s->elf,s->elf_bytes,origin,target,yaw,
                number(0x3f490fdbu),&turn,&pc))
            return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        fenv_t env;
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x22d51c,GH_ACTOR_MOTION_CALLEE);
        const float total=add(yaw,turn);
        if(fesetenv(&env)||gh_id_angle_reference_001f7d48(total,&heading)||
           gh_sdk_rotation_sincos_reference_0030a5d0(heading,&sine,&cosine,
                GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
        const unsigned rank=heat_category(s);
        if(!rank)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
        const float distance=rank==5?2.0f:1.0f;
        const float x=mul(distance,sine),z=mul(distance,cosine);
        if(fesetenv(&env)||!isfinite(x)||!isfinite(z))
            return stop(s,0x30a2b0,GH_ACTOR_MOTION_CALLEE);
        put(p+0x600,bits(turn));
        put(p+0x590,bits(x));put(p+0x594,0);put(p+0x598,bits(z));
        ++p[0x2f6];
        s->substate67_stage=RECOVERY_STEP;
    }
    if(s->substate67_stage==RECOVERY_STEP){
        if(half(p+0x3ac)&0x10u){
            const gh_actor_motion_status status=pincer_flank_step(s,p,actor);
            if(status)return status;
        }
        s->substate67_stage=ATTACK_SAMPLE;
    }
    if(s->substate67_stage==CHARGE_RATE){
        if(!peer||peer->size<0x5ac)
            return stop(s,0x158288,GH_ACTOR_MOTION_UNSUPPORTED);
        const float own_rate=number(word(p+0x5a8)),peer_rate=number(word(peer->bytes+0x5a8));
        const float current=number(word(p+0x604));
        fenv_t env;
        if(!isfinite(own_rate)||!isfinite(peer_rate)||!isfinite(current)||
           !set_round(&env,FE_TOWARDZERO))return stop(s,0x158288,GH_ACTOR_MOTION_UNSUPPORTED);
        const float next=add(current,mul(own_rate,number(0x3ca3d70au)));
        const float factor=next>2.0f?2.0f:next;
        const float speed=mul(peer_rate,factor);
        if(fesetenv(&env)||!isfinite(speed))return stop(s,0x158288,GH_ACTOR_MOTION_CALLEE);
        put(p+0x604,bits(factor));
        put(p+0x444,bits((half(p+0x434)&4u)?-speed:speed));
        s->substate67_stage=ATTACK_SAMPLE;
    }
    if(s->substate67_stage==IMPACT_ALIGN){
        /* The flank's 22D21C bind uses the peer's origin and a zero offset. */
        if(peer){
            float origin[3],previous[3],yaw;
            if(!position(peer,origin)||!position(actor,previous)||
               gh_id_angle_reference_001f7d48(number(word(p+0x104)),&yaw))
                return stop(s,0x22d24c,GH_ACTOR_MOTION_UNSUPPORTED);
            memcpy(actor->alias_f0,origin,sizeof(origin));
            put(p+0x104,bits(yaw));
        }
        ++p[0x2f6];
        s->substate67_stage=ATTACK_SAMPLE;
    }
    if(s->substate67_stage==ATTACK_OFFSET_START){
        /* 22CFA4 stores the horizontal displacement to an authored slot
         * in the front actor's space. 22D0DC consumes a fraction per tick. */
        float displacement[3]={0};
        if(peer){
            float from[3],to[3],sine,cosine,yaw;
            if(!position(actor,from)||!position(peer,to)||peer->size<0x108)
                return stop(s,0x22cfe4,GH_ACTOR_MOTION_BOUNDS);
            if(gh_sdk_rotation_sincos_reference_0030a5d0(number(word(peer->bytes+0x104)),
                &sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
                return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(number(word(p+0x104)),&yaw))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x22d020,GH_ACTOR_MOTION_CALLEE);
            const float x=mul(number(word(p+0x110)),number(0x3db8bac7u));
            const float z=mul(number(word(p+0x118)),number(0x3fe9ff2eu));
            displacement[0]=sub(add(to[0],add(mul(x,cosine),mul(z,sine))),from[0]);
            displacement[2]=sub(add(to[2],sub(mul(z,cosine),mul(x,sine))),from[2]);
            if(fesetenv(&env)||!isfinite(displacement[0])||!isfinite(displacement[2]))
                return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(yaw));
        }
        memcpy(p+0x590,displacement,sizeof(displacement));
        ++p[0x2f6];
        s->substate67_stage=ATTACK_OFFSET_STEP;
    }
    if(s->substate67_stage==ATTACK_OFFSET_STEP){
        float from[3],displacement[3],next[3];
        const float rate=number(word(p+0x5a8));
        fenv_t env;
        if(!position(actor,from)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x22d0dc,GH_ACTOR_MOTION_UNSUPPORTED);
        int valid=1;
        for(unsigned i=0;i<3;++i){
            const float remaining=number(word(p+0x590+4*i));
            const float step=mul(mul(remaining,number(0x3dcccccdu)),rate);
            next[i]=add(from[i],step);
            displacement[i]=sub(remaining,step);
            valid=valid&&isfinite(next[i])&&isfinite(displacement[i]);
        }
        if(fesetenv(&env)||!valid)return stop(s,0x22d0dc,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(actor->alias_f0,next,sizeof(next));
        memcpy(p+0x590,displacement,sizeof(displacement));
        s->substate67_stage=ATTACK_SAMPLE;
    }
    if(s->substate67_stage==ATTACK_SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(ended&&impact&&!charging&&(!recovery||(flank&&!flank_advance&&!ending)))++p[0x2f6];
        s->substate67_stage=ended&&(!impact||(recovery&&!flank)||ending)?ATTACK_CHOOSE:ATTACK_ROTATE;
    }
    if(s->substate67_stage==ATTACK_CHOOSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=ATTACK_ROTATE;
    }
    if(s->substate67_stage==ATTACK_ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ATTACK_TRANSLATE;
    }
    if(s->substate67_stage==ATTACK_TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=ending?COLLISION:flank_advance?FLANK_ADVANCE:
            charging?CHARGE_UPDATE:impact?IMPACT_GIVE:ATTACK_SIGNAL;
    }
    if(s->substate67_stage==FLANK_ADVANCE){
        const float timer=number(word(p+0x604)),rate=number(word(p+0x5a8));
        fenv_t env;
        if(!isfinite(timer)||!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))
            return stop(s,0x22d7f8,GH_ACTOR_MOTION_UNSUPPORTED);
        const float remaining=sub(timer,rate);
        if(fesetenv(&env)||!isfinite(remaining))return stop(s,0x22d804,GH_ACTOR_MOTION_CALLEE);
        const gh_actor_motion_status status=pincer_flank_step(s,p,actor);
        if(status)return status;
        put(p+0x604,bits(remaining));
        if(remaining<=0||p[0x1864])p[0x2f6]=16;
        s->substate67_stage=IMPACT_GIVE;
    }
    if(s->substate67_stage==CHARGE_UPDATE){
        if(flank){
            const float budget=number(word(p+0x608));
            const float rate=number(word(p+0x5a8));
            if(!isfinite(budget)||!isfinite(rate))return stop(s,0x22d424,GH_ACTOR_MOTION_UNSUPPORTED);
            if(budget>0){
                fenv_t env;
                if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x22d424,GH_ACTOR_MOTION_CALLEE);
                const float remaining=sub(budget,rate);
                if(fesetenv(&env)||!isfinite(remaining))return stop(s,0x22d424,GH_ACTOR_MOTION_CALLEE);
                put(p+0x608,bits(remaining));
                s->substate67_stage=remaining<=0?CHARGE_EFFECT:IMPACT_GIVE;
            }else s->substate67_stage=IMPACT_GIVE;
        }else{
            if(number(word(p+0x604))>=2.0f){
                float self[3],player[3],reverse,angle;
                const float yaw=number(word(p+0x104));
                fenv_t env;
                if(!position(actor,self)||!position(s->player,player)||!isfinite(yaw)||
                   !set_round(&env,FE_TOWARDZERO))return stop(s,0x22c9c0,GH_ACTOR_MOTION_UNSUPPORTED);
                reverse=add(yaw,number(0x40490fdbu));
                if(fesetenv(&env)||gh_id_angle_reference_001f7d48(reverse,&reverse))
                    return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
                if(gh_player_target_angle_002da038(s->elf,s->elf_bytes,self,player,reverse,
                    number(0x40490fdbu),&angle,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                uint32_t draw;
                if(gh_game_mt_next_0030f348(&init->random,&draw))
                    return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                if((draw&1u)&&angle>number(0xbf490fdbu)&&angle<number(0xbe860a92u)){
                    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x22ca54,GH_ACTOR_MOTION_CALLEE);
                    const float turn=add(reverse,angle);
                    if(fesetenv(&env)||gh_id_angle_reference_001f7d48(turn,&reverse))
                        return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
                    init->enemies[0x5a5]|=1u;
                    put(init->enemies+0x59c,bits(reverse));
                }
            }
            s->substate67_stage=IMPACT_GIVE;
        }
    }
    if(s->substate67_stage==CHARGE_EFFECT){
        gh_effect_create_call *call=&s->death_effect_create;
        gh_effect_create_bindings bindings=s->impact_bindings;
        bindings.model=&entry->initialize.model.model;
        if(!call->active||call->complete){
            const gh_effect_create_request request={.bank=0x58,.index=0x28,.actor=actor,.mode=0,.selector=-1};
            const int scaled=(half(p+0x434)&2u)!=0;
            put_half(p+0x570,0);
            put(p+0x574,0);
            gh_effect_status status=gh_effect_create_actor_sequence_0014fb48(call,&request,
                scaled?word(p+0x114):0x3f800000u);
            if(status)return stop(s,0x2a8608,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
        if(status||!call->complete)return stop(s,call->frontier?call->frontier:0x306528,
            status==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
        s->substate67_stage=IMPACT_GIVE;
    }
    if(s->substate67_stage==IMPACT_GIVE){
        if(half(p+0x3ac)&1u){
            /* 22D338 uses power30 for the opening flank. 22D464 uses 40
             * once the charge begins, as do the original recovery rows. */
            const unsigned power=flank&&!charging&&!recovery?30:40;
            stamp19_attack_parameters(p,power,0,flank?0x3e:0x3f);
            const gh_actor_motion_status status=gh_enemy_attack_area_00260b30(s);
            if(status)return status;
            if(flank&&recovery&&p[0x1864])p[0x2f6]=16;
        }else if(flank&&recovery&&!flank_advance)p[0x1864]=0;
        s->substate67_stage=flank_advance?FLANK_WALL:recovery?COLLISION:IMPACT_PEER;
    }
    if(s->substate67_stage==FLANK_WALL){
        float origin[3],sine,cosine;
        if(!position(actor,origin)||gh_sdk_rotation_sincos_reference_0030a5d0(
            number(word(p+0x104)),&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x275888,GH_ACTOR_MOTION_UNSUPPORTED);
        const float height=add(origin[1],0.5f);
        const gh_scene_ray_request ray={.mask=1,.flags=0x124,.segmented=1,
            .from={origin[0],height,origin[2],1},
            .to={add(origin[0],mul(2.5f,sine)),height,add(origin[2],mul(2.5f,cosine)),1}};
        int blocked;
        if(!enemy->b.actors||gh_scene_ray_query_00131e10(enemy->b.actors,&ray,&blocked,&pc))
            return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
        if(blocked)p[0x2f6]=16;
        s->substate67_stage=COLLISION;
    }
    if(s->substate67_stage==IMPACT_PEER){
        if(flank)p[0x617]=1;
        const unsigned peer_state=flank?0x3b00:0x3c00;
        const int matched=peer&&peer->size>=0x2f6&&half(peer->bytes+0x2f4)==peer_state;
        if(!matched)enemy_decision(p,1,flank?3:0x11,flank?1:0);
        s->substate67_stage=matched||flank?COLLISION:5;
    }
    if(s->substate67_stage==ATTACK_SIGNAL){
        if(init->enemies[0x5a1]){
            if(flank)p[0x617]=1;
            ++p[0x2f6];
        }else if(flank&&(half(p+0x3ac)&1u))init->enemies[0x5a4]|=(uint8_t)(1u<<stamp);
        s->substate67_stage=COLLISION;
    }
    if(s->substate67_stage==BIND){
        const int approach=p[0x2f6]==0;
        const size_t row=approach?0x10c0:0x1a98;
        /* The flank wait passes the motion itself as the optional SEQ candidate. */
        const size_t sequence=approach?0x10c8:row+4;
        const gh_object_view *resource=&entry->resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<sequence+4||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            const uint32_t offset=word(resource->bytes+row);
            const uint32_t seq=!approach&&flank?offset:word(resource->bytes+sequence);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,offset,seq,0,10,0,0);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(approach)s->substate67_stage=CUE;
        else{
            /* 293718 ORs actor identity, independent of the front/flank role. */
            init->enemies[0x5a3]|=(uint8_t)(1u<<stamp);
            put(p+0x600,0x42b40000u);
            ++p[0x2f6];
            s->substate67_stage=TURN;
        }
    }
    if(s->substate67_stage==CUE){
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const uint16_t program=(uint16_t)(word(p+0x424)+10u);
        gh_motion_sound_request request={.model=motion->b.model,.actor=actor,.bank=1};
        memcpy(&request.program,&program,sizeof(program));
        uint32_t handle=0;
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        put(p+0x600,0x43160000u);
        ++p[0x2f6];
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        const int approach=p[0x2f6]==1;
        if(approach||peer){
            float from[3],to[3],turn;
            if(!position(actor,from)||(!approach&&!position(peer,to)))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_BOUNDS);
            if(approach)memcpy(to,p+0x580,sizeof(to));
            const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
            const float work_rate=number(word((const uint8_t *)entry->b.work+0x55c));
            fenv_t env;
            if(!isfinite(yaw)||!isfinite(rate)||!isfinite(work_rate)||
               !isfinite(to[0])||!isfinite(to[2])||!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(rate,number(0x3e490fdb)),work_rate);
            const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
                from,to,yaw,cap,&turn,&pc);
            float next=status?0:add(yaw,turn);
            if(fesetenv(&env)||status)return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            if(gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x104,bits(next));
        }
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->substate67_stage=ROTATE;
    }
    if(s->substate67_stage==ROTATE){
        if(gh_player_root_rotation_0014f9f0(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=TRANSLATE;
    }
    if(s->substate67_stage==TRANSLATE){
        if(gh_player_root_translation_0014f928(actor,entry->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=HOLD_TIMERS;
    }
    if(s->substate67_stage==HOLD_TIMERS){
        const unsigned phase=p[0x2f6];
        if(!peer&&phase==5)s->substate67_stage=CANCEL;
        else{
            const float remaining=number(word(p+0x600)),rate=number(word(p+0x5a8));
            float self[3];
            fenv_t env;
            if(!position(actor,self)||!isfinite(remaining)||!isfinite(rate)||
               !set_round(&env,FE_TOWARDZERO))
                return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
            const float dx=sub(number(word(p+0x580)),self[0]),dz=sub(number(word(p+0x588)),self[2]);
            const float distance=add(mul(dx,dx),mul(dz,dz)),next=sub(remaining,rate);
            if(fesetenv(&env)||!isfinite(next)||(phase==1&&!isfinite(distance)))
                return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x600,bits(next));
            if(phase==1&&distance<1.0f)++p[0x2f6];
            if(!peer||(phase!=5&&next<=0.0f))s->substate67_stage=CANCEL;
            else{
                if((phase==3&&init->enemies[0x5a0])||(phase==5&&next<=0.0f))++p[0x2f6];
                s->substate67_stage=COLLISION;
            }
        }
    }
    if(s->substate67_stage==CANCEL){
        init->enemies[0x5a0]=0;
        init->enemies[0x5a3]=0;
        s->substate67_stage=CHOOSE;
    }
    if(s->substate67_stage==CHOOSE){
        gh_actor_motion_status status=choose_after_substate_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=COLLISION;
    }
    if(s->substate67_stage==COLLISION){
        if((half(p+0x3ac)&0x20u)&&
           gh_collision_solid_set_enabled_001351d8(enemy->b.solids,actor,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

static gh_actor_motion_status advance_target(gh_enemy202_move *s,uint8_t *p,
    const float actor[3],const float player[3])
{
    if(s->pending_ai_pc==0x26f328){
        if(!s->visibility_done){
            gh_actor_motion_status status=target_line_of_sight(s,p,actor,player);
            if(status)return status;
        }
        gh_actor_motion_status status=choose_path_target(s,p,actor,player);
        if(status)return status;
        put(p+0x16d4,word(p+0x16d4)&~0x08000000u);
        s->path_target_ready=1;
        s->pending_ai_pc=0x2a74e0;
    }
    if(s->pending_ai_pc==0x2a74e0){
        gh_actor_motion_status status=route_clear_002a74e0(s,p,actor);
        if(status)return status;
    }
    if(s->pending_ai_pc==0x20fa64){
        if(p[0x2f5]>0xad)p[0x2f5]=0;
        const uint8_t *descriptor=elf_span(s->elf,s->elf_bytes,0x3bf1c8+8u*p[0x2f5],8);
        if(descriptor&&half(descriptor)==0&&half(descriptor+2)==0xffff&&word(descriptor+4))
            s->pending_ai_pc=word(descriptor+4);
        else s->pending_ai_pc=0x20fa68;
    }
    if(!s->enemy){
        if(s->pending_ai_pc==0x23d7d0)
            return advance_boss_deflect_0023d7d0(s,p);
        if(s->pending_ai_pc==0x23afd8)
            return advance_substate69_0023afd8(s,p);
        if(s->pending_ai_pc==0x211c08)
            return advance_substate0_00211c08(s,p);
        if(s->pending_ai_pc==0x213ea8)
            return advance_substate7_00213ea8(s,p);
        if(s->pending_ai_pc==0x217980)
            return advance_devil_retreat_00217980(s,p);
        if(s->pending_ai_pc==0x2269f0)
            return advance_ranged_002269f0(s,p);
        if(s->pending_ai_pc==0x21a538)
            return advance_attack_0021a538(s,p);
        if(s->pending_ai_pc==0x21fd50)
            return advance_devil_combo_0021fd50(s,p);
        if(s->pending_ai_pc==0x23b968||s->pending_ai_pc==0x23c620)
            return advance_substate6b_or_6c(s,p);
        if(s->pending_ai_pc==0x234d30)
            return advance_substate4b_00234d30(s,p);
        if(s->pending_ai_pc==0x236c60)
            return advance_devil_hold_00236c60(s,p);
        if(s->pending_ai_pc!=0x212c08)return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!s->substate67_stage){
            uint32_t frontier=0;
            const gh_actor_motion_status status=s->devil_selector(s->devil_selector_context,&frontier);
            if(status)return stop(s,frontier?frontier:0x212c08,status);
            s->substate67_stage=5;
        }
        return advance_state0_tail(s,p);
    }
    if(s->pending_ai_pc==0x22c3f8||s->pending_ai_pc==0x22cbc8)return advance_boss_pincer(s,p);
    if(s->pending_ai_pc==0x2426a0)return advance_r103_boss_idle_002426a0(s,p);
    if(s->pending_ai_pc==0x23f028)return advance_substate71_0023f028(s,p);
    if(s->pending_ai_pc==0x20fbb8)return advance_substate1_0020fbb8(s,p);
    if(s->pending_ai_pc==0x210ee8)return advance_airborne_wait_00210ee8(s,p);
    if(s->pending_ai_pc==0x240548||s->pending_ai_pc==0x240fa0)
        return advance_jump_00240548_00240fa0(s,p);
    if(s->pending_ai_pc==0x2112f0)return advance_substate3_002112f0(s,p);
    if(s->pending_ai_pc==0x23aad0)return advance_substate67(s,p);
    if(s->pending_ai_pc==0x211c08)return advance_substate0_00211c08(s,p);
    if(s->pending_ai_pc==0x2130c8)return advance_substate5_002130c8(s,p);
    if(s->pending_ai_pc==0x213ea8)return advance_substate7_00213ea8(s,p);
    if(s->pending_ai_pc==0x213710)return advance_substate6_00213710(s,p);
    if(s->pending_ai_pc==0x218c48)return advance_substate13_00218c48(s,p);
    if(s->pending_ai_pc==0x23f970)return advance_ground_pickup_0023f970(s,p);
    if(s->pending_ai_pc==0x21a218&&r102_route_runner(s->enemy->b.entry.work,p))
        return advance_r102_route_wait(s,p,0);
    if(s->pending_ai_pc==0x214298)return advance_substate8_00214298(s,p);
    if(s->pending_ai_pc==0x2147d0)return advance_substate9_002147d0(s,p);
    if(s->pending_ai_pc==0x215d40)return advance_em03_approach_00215d40(s,p);
    if(s->pending_ai_pc==0x214de0)return advance_rear_evade_00214de0(s,p);
    if(s->pending_ai_pc==0x23a950)return advance_em0a_substate66_0023a950(s,p);
    if(s->pending_ai_pc==0x23afd8)return advance_substate69_0023afd8(s,p);
    if(s->pending_ai_pc==0x23d7d0)return advance_boss_deflect_0023d7d0(s,p);
    if(s->pending_ai_pc==0x23b968||s->pending_ai_pc==0x23c620)
        return advance_substate6b_or_6c(s,p);
    if(s->pending_ai_pc==0x23e6b0)return advance_wave_counter_0023e6b0(s,p);
    if(s->pending_ai_pc==0x233738||(s->pending_ai_pc==0x21fd50&&
       r101_em03_stamp13(s->enemy->b.entry.work->room,p)))
        return advance_armed_attack(s,p);
    if(s->pending_ai_pc==0x22fae0)return advance_boss_paired_attack_0022fae0(s,p);
    if(s->pending_ai_pc==0x21fd50){
        if(r100_armed_em02(s->enemy,p)||(word(p+0x564)==0x202&&s->enemy->timers.held))
            return advance_armed_attack(s,p);
        if((r102_armed_em00(s->enemy,p)||r102_armed_em27(s->enemy,p))&&gh_enemy_timers_room_weapon(&s->enemy->timers))
            return advance_r102_armed16_0021fd50(s,p);
        if(word(p+0x564)==0x227&&(s->enemy->timers.room_weapon_factory||
           s->enemy->timers.room_weapon_handle||s->enemy->timers.room_weapon_stage))
            return stop(s,0x21fd50,GH_ACTOR_MOTION_UNSUPPORTED);
        return advance_unarmed16_0021fd50(s,p);
    }
    if(s->pending_ai_pc==0x223470)return advance_formation_em02_00223470(s,p);
    if(s->pending_ai_pc==0x230f20)return advance_formation_00230f20(s,p);
    if(s->pending_ai_pc==0x2311a8)return advance_formation_partner_002311a8(s,p);
    if(s->pending_ai_pc==0x22ace0)return advance_em0f_substate34_0022ace0(s,p);
    if(s->pending_ai_pc==0x239b88)return advance_em0f_substate63_00239b88(s,p);
    if(s->pending_ai_pc==0x234d30)return advance_substate4b_00234d30(s,p);
    if(s->pending_ai_pc==0x235db8)return advance_grab_substate4c_00235db8(s,p);
    if(s->pending_ai_pc==0x236190)return advance_em00_substate4d_00236190(s,p);
    if(s->pending_ai_pc==0x2363e8)return advance_substate4e_002363e8(s,p);
    if(s->pending_ai_pc==0x224090)return advance_charge_00224090(s,p);
    if(s->pending_ai_pc==0x2269f0)return advance_ranged_002269f0(s,p);
    if(s->pending_ai_pc==0x226450)return advance_r104_selector21_00226450(s,p);
    if(s->pending_ai_pc==0x236ed0)return advance_boss_throw_00236ed0(s,p);
    if(s->pending_ai_pc==0x2236e8)return advance_em0a_slide_002236e8(s,p);
    if(s->pending_ai_pc==0x21a538||s->pending_ai_pc==0x231ac0||s->pending_ai_pc==0x232500)
        return advance_attack_0021a538(s,p);
    return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
}


#include "game_enemy_move_reaction.inc"

#include "game_enemy_move_knockdown.inc"

#include "game_enemy_move_recoil.inc"

#include "game_enemy_move_death.inc"

gh_actor_motion_status gh_enemy202_move_bind_impact(gh_enemy202_move *move,
    const gh_effect_create_bindings *bindings)
{
    if(!move||!bindings||!bindings->storage.effects||!bindings->work||
        !bindings->random||!bindings->atan_coeff)return GH_ACTOR_MOTION_ARGUMENT;
    if(move->impact_bindings.storage.effects&&
        (move->impact_bindings.storage.effects!=bindings->storage.effects||
         move->impact_bindings.work!=bindings->work||move->impact_bindings.random!=bindings->random||
         move->impact_bindings.atan_coeff!=bindings->atan_coeff))return GH_ACTOR_MOTION_BUSY;
    move->impact_bindings=*bindings;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_move_bind_near_sound(gh_enemy202_move *s,
    gh_enemy_ema2_hit_sound sound,void *context)
{
    if(!s||!sound)return GH_ACTOR_MOTION_ARGUMENT;
    if(s->near_sound&&(s->near_sound!=sound||s->near_sound_context!=context))
        return GH_ACTOR_MOTION_BUSY;
    s->near_sound=sound;
    s->near_sound_context=context;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_move_bind_scene_jump(gh_enemy202_move *s,
    gh_scene_at_manager *at,const gh_bundle *room)
{
    if(!s||!at||!at->ready||!room||!room->bytes||!room->count)return GH_ACTOR_MOTION_ARGUMENT;
    if(s->scene_jump_at&&(s->scene_jump_at!=at||s->scene_jump_room.bytes!=room->bytes||
        s->scene_jump_room.size!=room->size||s->scene_jump_room.count!=room->count))
        return GH_ACTOR_MOTION_BUSY;
    s->scene_jump_at=at;
    s->scene_jump_room=*room;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy202_move_bind_room_state(gh_enemy202_move *s,
    const gh_room_state *room)
{
    if(!s||!room)return GH_ACTOR_MOTION_ARGUMENT;
    if(s->room_state&&s->room_state!=room)return GH_ACTOR_MOTION_BUSY;
    s->room_state=room;
    return GH_ACTOR_MOTION_OK;
}

/* Original 208F84 chooses the audible hit from the canonical Take ledger.
 * An extra descriptor sound replaces ledger programs 10/100 when both are
 * on the core-bank branch. Dual-sound profiles remain at this boundary. */
static gh_actor_motion_status create_hit_impact(gh_enemy202_move *s,const gh_enemy_move_actor *rt)
{
    if(!s->damage.impact.index)return GH_ACTOR_MOTION_OK;
    if(!s->impact_bindings.storage.effects)return stop(s,0x306838,GH_ACTOR_MOTION_UNSUPPORTED);
    if(s->impact_bindings.work!=rt->entry->b.work||
       s->impact_bindings.random!=&rt->entry->b.init->random)
        return stop(s,0x306838,GH_ACTOR_MOTION_ARGUMENT);
    if(!s->impact_create.active){
        uint32_t position[3];
        memcpy(position,s->damage.impact.position,sizeof(position));
        gh_effect_status begin;
        if(s->damage.impact.bank==0&&s->damage.impact.index==0x40)
            begin=gh_effect_create_enemy_boosted_impact_begin_00306838(&s->impact_create,position);
        else if(s->damage.impact.bank==0)
            begin=gh_effect_create_enemy_counter_impact_begin_00306838(&s->impact_create,position);
        else if(s->damage.impact.index==0x12)
            begin=gh_effect_create_enemy_amplified_impact_begin_00306838(&s->impact_create,position);
        else
            begin=gh_effect_create_enemy_impact_begin_00306838(&s->impact_create,position);
        if(begin)return stop(s,0x306838,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    gh_effect_status status=gh_game_effect_create_00306528(&s->impact_create,&s->impact_bindings);
    if(status||!s->impact_create.complete)
        return stop(s,s->impact_create.frontier?s->impact_create.frontier:0x306528,
            status==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status submit_hit_sound(gh_enemy202_move *s,const gh_motion_sound_request *request)
{
    const gh_actor_motion *motion=s->runtime.motion;
    if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t handle,pc=0;
    gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,request,&handle,&pc);
    return status?stop(s,pc?pc:0x2cba48,status):GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status play_hit_sound(gh_enemy202_move *s, gh_actor_model *model)
{
    const gh_hitarea_object *body=&s->runtime.hitareas->units[0];
    gh_title_player_view *view=&s->runtime.entry->object.view;
    if(!s->hit_sound.model){
        if(!body->bytes||body->size<0x46)return stop(s,0x208f84,GH_ACTOR_MOTION_ARGUMENT);
        uint32_t bank=word(body->bytes+0x40);
        unsigned program=half(body->bytes+0x44);
        const uint32_t extra=word(view->bytes+0x17c4);
        if(bank==0&&extra!=UINT32_MAX){
            if(program!=10&&program!=100)return stop(s,0x208f84,GH_ACTOR_MOTION_UNSUPPORTED);
            bank=extra;
            program=half(view->bytes+0x17c8);
        }else if(bank==UINT32_MAX){
            bank=0;
            program=10;
        }
        if(bank>=52||program>INT16_MAX)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        s->hit_sound=(gh_motion_sound_request){.model=model,.actor=view,
            .bank=(int16_t)bank,.program=(int16_t)program};
    }
    return submit_hit_sound(s,&s->hit_sound);
}

static gh_actor_motion_status enemy_move(gh_enemy202_move *s,gh_enemy_actor *enemy,
    const gh_enemy_move_actor *rt,const gh_title_player_view *player,const void *elf,size_t elf_bytes)
{
    if(!s||!rt->entry||!rt->entry->published||!rt->entry->b.init||!rt->entry->b.work||
        !rt->entry->object.view.bytes)return GH_ACTOR_MOTION_ARGUMENT;
    gh_title_player_view *view=&rt->entry->object.view;
    uint8_t *p=view->bytes;
    if(view->size<0x1774||view->original_vtable214!=0x4479c8)return GH_ACTOR_MOTION_ARGUMENT;
    if(s->runtime.entry&&(s->runtime.entry!=rt->entry||s->enemy!=enemy||s->player!=player||
        s->elf!=elf||s->elf_bytes!=elf_bytes))return GH_ACTOR_MOTION_BUSY;
    s->runtime=*rt;s->enemy=enemy;s->player=player;s->elf=elf;s->elf_bytes=elf_bytes;
    s->frontier=0;
    if(!s->stage){
        if((word((const uint8_t*)rt->entry->b.work+0x5d8)&0x40000000u)||
            word(rt->entry->b.init->object_pool+0xacd0)){
            s->stage=RETURNED;s->original_returned=1;
            return GH_ACTOR_MOTION_OK;
        }
        s->stage=HEADINGS;
    }
    if(s->stage==RETURNED)return GH_ACTOR_MOTION_OK;
    float actor_xyz[3],player_xyz[3];
    if(!position(view,actor_xyz)||!position(player,player_xyz)||player->size<0x63c)
        return stop(s,0x2db6b0,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_model *model=&rt->entry->initialize.model.model;
    if(s->stage==HEADINGS){
        /* 208C38 distinguishes only dependency 23B before the shared headings. */
        if(word(p+0x564)==0x23b)put_half(p+0x54a,half(p+0x548));
        uint32_t pc=0;
        float angle;
        gh_player_target_status status=gh_player_target_angle_002da038(elf,elf_bytes,
            actor_xyz,player_xyz,number(word(p+0x104)),number(0x40490fdb),&angle,&pc);
        if(status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x75c,bits(angle));put(p+0x760,bits(ordered_abs(angle)));
        status=gh_player_target_angle_002da038(elf,elf_bytes,player_xyz,actor_xyz,
            number(word(player->bytes+0x104)),number(0x40490fdb),&angle,&pc);
        if(status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x764,bits(angle));put(p+0x768,bits(ordered_abs(angle)));
        put_half(p+0x17c8,0);
        put(p+0x17c4,UINT32_MAX);
        put(p+0x16d4,word(p+0x16d4)&~0x4000u);
        s->stage=HIT_CHECK;
    }
    if(s->stage==HIT_CHECK){
        int no_hit=s->damage.phase?0:body_allows_no_hit(&s->runtime);
        if(no_hit<0)return stop(s,0x20a178,GH_ACTOR_MOTION_BUSY);
        if(!no_hit){
            uint32_t pc=0;
            const unsigned rank=heat_category(s);
            gh_actor_motion_status status=enemy?
                gh_enemy202_hit_0020a178(&s->damage,enemy,player,rank,&pc):
                gh_enemy_devil_hit_0020a178(&s->damage,rt->entry,rt->hitareas,rt->bindings->actors,player,rank,&pc);
            if(status){
                emit_take_frontier(s,player,rank,pc,status,__LINE__);
                return stop(s,pc?pc:0x20a178,status);
            }
            if(s->damage.reacted){
                if(!enemy&&s->damage.phase<10){
                    const uint8_t *thresholds=elf_span(elf,elf_bytes,0x3bf160,20);
                    if(!thresholds)return stop(s,0x1fa280,GH_ACTOR_MOTION_UNSUPPORTED);
                    status=gh_enemy_devil_take_post_00208be0(&s->damage,rt->entry,rt->hitareas,player,thresholds,&pc);
                    if(status)return stop(s,pc?pc:0x208f34,status);
                }
                if(s->damage.phase==5){
                    p[0x17b0]=15;
                    if(word(p+0x16c4)==6)put(p+0x16c0,0);
                    if(half(p+0x3ac)&0x100u){
                        const uint8_t *thresholds=elf_span(elf,elf_bytes,0x3bf160,20);
                        if(!thresholds)return stop(s,0x1fa280,GH_ACTOR_MOTION_UNSUPPORTED);
                        status=gh_enemy202_hit_rank_points_001fa280(enemy,thresholds,15,&pc);
                        if(status)return stop(s,pc?pc:0x1fa280,status);
                    }
                    s->damage.phase=7;
                }
                if(s->damage.phase==7){
                    const uint8_t *thresholds=elf_span(elf,elf_bytes,0x3bf160,20);
                    if(!thresholds)return stop(s,0x1fa280,GH_ACTOR_MOTION_UNSUPPORTED);
                    const uint16_t effect=s->damage.effect;
                    /* 208DC0 awards 24 on Give0F; Give32/53 exceed 208D60's
                     * table bound and takes the 208DAC default 16. */
                    const unsigned points=effect==0x0f?24u:
                        (effect==0x2e||effect==0x2f||effect==0x12||effect==0x18||effect==0x19||effect==0x22||effect==0x2a||effect==0x27||effect==0x32||effect==0x36||effect==0x52||effect==0x53)?16u:4u;
                    status=gh_enemy202_hit_rank_points_001fa280(enemy,thresholds,points,&pc);
                    if(status)return stop(s,pc?pc:0x1fa280,status);
                    s->damage.phase=8;
                }
                if(s->damage.phase==8){
                    if(s->damage.effect!=0x36&&(s->damage.effect!=0x2e||gh_enemy_registered_body_collateral_take(enemy))){
                        status=gh_enemy202_hit_stun_0028ed28(enemy,&pc);
                        if(status)return stop(s,pc?pc:0x28ed28,status);
                    }
                    s->damage.phase=9;
                }
                if(s->damage.phase<=10){
                    if(enemy){
                        status=gh_enemy202_impact_00271810(&s->damage,enemy,player,&pc);
                        if(status)return stop(s,pc?pc:0x271810,status);
                    }
                    status=create_hit_impact(s,rt);
                    if(status)return status;
                    if(s->damage.impact.bank==0&&(s->damage.impact.index==0x40||
                       (s->damage.impact.index==0xc&&s->damage.effect==0x2a&&rt->entry->b.init->heat[0x10])))s->damage.phase=61;
                    /* Positive-manager271CC8 creates CORE0:C, then returns
                     * at271CE8 without visiting271D5C's critical CORE01. */
                    else if(s->damage.impact.bank==0&&s->damage.impact.index==0xc)s->damage.phase=11;
                    else s->damage.phase=(half(p+0x3ac)&0x100u)?17:11;
                }
                if(s->damage.phase==61){
                    /* 271DF4 follows the boosted world impact and precedes the Take's own sound. */
                    const gh_motion_sound_request cue={.model=model,.actor=view,.bank=0,.program=0x121};
                    status=submit_hit_sound(s,&cue);
                    if(status)return status;
                    s->damage.phase=11;
                }
                if(s->damage.phase==17){
                    /* 271D5C is a separate original cue before the ledger hit sound. */
                    const gh_motion_sound_request cue={.model=model,.actor=view,.bank=0,.program=1};
                    status=submit_hit_sound(s,&cue);
                    if(status)return status;
                    if(s->damage.impact.heat_after_critical){
                        s->impact_create=(gh_effect_create_call){0};
                        s->damage.impact.bank=0;
                        s->damage.impact.index=0x40;
                        s->damage.phase=62;
                    }else s->damage.phase=11;
                }
                if(s->damage.phase==62){
                    status=create_hit_impact(s,rt);
                    if(status)return status;
                    const gh_motion_sound_request cue={.model=model,.actor=view,.bank=0,.program=0x121};
                    status=submit_hit_sound(s,&cue);
                    if(status)return status;
                    s->damage.phase=11;
                }
                if(s->damage.phase==11){
                    status=play_hit_sound(s,model);
                    if(status)return status;
                    s->damage.phase=12;
                }
            }
        }
        s->stage=TIMERS;
    }
    if(s->stage==TIMERS){
        gh_actor_motion_status status=tick_timers(s,p);
        if(status)return status;
        s->stage=TEXTURES;
    }
    if(s->stage==TEXTURES){
        uint32_t pc;
        gh_actor_model_status status=gh_game_model_texture_scroll_0014e4d0(model,
            positive_hp(p)?number(word(p+0x5a8)):0,&s->texture_node,&pc);
        if(status)return stop(s,pc?pc:0x14e4d0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=SOLIDS;
    }
    if(s->stage==SOLIDS){
        uint32_t pc;
        if(!rt->bindings->solids||gh_collision_solid_set_enabled_001351d8(rt->bindings->solids,view,1,&pc))
            return stop(s,rt->bindings->solids&&pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x250,word(p+0x250)&~0x10000u);
        s->stage=ATTACK_AREAS;
    }
    if(s->stage==ATTACK_AREAS){
        for(;s->hit_index<5;s->hit_index++){
            unsigned i=s->hit_index+1;
            gh_hitarea_object *hit=&rt->hitareas->units[i];
            gh_title_player_view *owner;
            uint32_t pc=0;
            if(!rt->hitareas->created[i]||gh_hitarea_object_actor(hit,&owner)||
                (!hit->fallback&&owner!=view))return stop(s,0x20f310,GH_ACTOR_MOTION_UNSUPPORTED);
            put_half(hit->bytes+0x46,0);put(hit->bytes+0x4c,0);
            if(gh_hitarea_object_set_active_001fd668(hit,0,&pc))
                return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        put_half(p+0x434,half(p+0x434)&0xfff7);
        s->stage=PREDICT_TARGET;
    }
    if(s->stage==PREDICT_TARGET){
        put_half(p+0x434,half(p+0x434)&~8u);
        float old[3],target[3];
        memcpy(old,player->bytes+0x630,12);
        fenv_t env;
        if(!set_round(&env,FE_TONEAREST))return stop(s,0x12a578,GH_ACTOR_MOTION_CALLEE);
        int valid=1;
        for(unsigned i=0;i<3;i++){target[i]=add(mul(sub(player_xyz[i],old[i]),3),player_xyz[i]);valid&=isfinite(target[i]);}
        float distance=distance_xz(target,actor_xyz);
        if(fesetenv(&env)||!valid||!isfinite(distance))return stop(s,0x12a578,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(p+0x1690,target,12);
        put(p+0x618,bits(distance));
        put(p+0x258,(word(p+0x258)&0x7fffffffu)|((half(p+0x3ac)&0x424)?0x80000000u:0));
        put(p+0x250,word(p+0x250)&~0x40000u);
        s->stage=SELECT_AI;
    }
    if(s->stage==SELECT_AI){
        /* 3BF1A0 contains member-function descriptors, never native pointers. */
        if(!s->dispatch_pc){
            if(p[0x2f4]>=4)return stop(s,0x209654,GH_ACTOR_MOTION_UNSUPPORTED);
            const uint8_t *descriptor=elf_span(elf,elf_bytes,0x3bf1a0+8u*p[0x2f4],8);
            if(!descriptor||half(descriptor)||half(descriptor+2)!=0xffff)
                return stop(s,0x209654,GH_ACTOR_MOTION_UNSUPPORTED);
            s->dispatch_pc=word(descriptor+4);
        }
        if(s->dispatch_pc==0x24c0f0)return advance_state1_0024c0f0(s,p);
        if(s->dispatch_pc==0x25e600)return advance_death_0025e600(s,p);
        if(s->dispatch_pc!=0x20f3c0)return stop(s,s->dispatch_pc?s->dispatch_pc:0x209654,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=RANK_AI;
    }
    if(s->stage==RANK_AI){
        gh_actor_motion_status status=rank(s,p,player_xyz,actor_xyz);
        if(status)return status;
        s->stage=AI_CONTINUATION;
    }
    if(!s->pending_ai_pc){
        gh_actor_motion_status status=state0_schedule(s,p);
        if(status)return status;
    }
    return advance_target(s,p,actor_xyz,player_xyz);
}

gh_actor_motion_status gh_enemy202_move_00208be0(gh_enemy202_move *s,
    gh_enemy_actor *enemy,const gh_title_player_view *player,const void *elf,size_t elf_bytes)
{
    if(!enemy||enemy->stage!=13)return GH_ACTOR_MOTION_ARGUMENT;
    const gh_enemy_move_actor rt={&enemy->entry,&enemy->b,&enemy->nodes,&enemy->hitareas,
        &enemy->motion.motion,&enemy->timers};
    return enemy_move(s,enemy,&rt,player,elf,elf_bytes);
}

gh_actor_motion_status gh_enemy_devil_move_00208be0(gh_enemy202_move *s,
    const gh_enemy_move_actor *rt,const gh_title_player_view *player,const void *elf,size_t elf_bytes)
{
    if(!s||!rt||!rt->entry||!rt->bindings||!rt->nodes||!rt->hitareas||!rt->motion||!rt->timers||
        !rt->entry->object.view.bytes||rt->entry->object.view.size<0x1869||
        !s->devil_selector)
        return GH_ACTOR_MOTION_ARGUMENT;
    const uint32_t dependency=word(rt->entry->object.view.bytes+0x564);
    if(rt->entry->request.dependency_kind==0x221?
       (dependency!=0x221||!gh_enemy_entry_has_registered_transform_resource(rt->entry)):
       dependency!=0x220)
        return GH_ACTOR_MOTION_ARGUMENT;
    return enemy_move(s,NULL,rt,player,elf,elf_bytes);
}

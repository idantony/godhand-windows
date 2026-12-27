#include "game_actor_motion_r200_em29_368.h"
#include "game_actor_motion_r200_creep05.h"
#include "game_actor_motion_r200_em00_grab.h"
#include "game_actor_motion_r200_em28_death.h"
#include "game_actor_motion_r200_em1a_square.h"
#include "game_actor_motion_r200_em1a_stun.h"
#include "game_actor_motion_r303_em78_wait.h"
#include "game_actor_motion_r602_em64_attack.h"
#include "game_actor_motion_r602_em64_grab.h"
#include "game_actor_motion_md1_recoil.h"
#include "game_enemy_placement_flags.h"
#include "game_effect_r103_stun.h"
#include "game_actor_motion_r103_md1_stun.h"
#include "game_enemy_r204_3b7_movement.h"
#include "game_actor_motion_r607_3b7.h"
#include "game_actor_motion_r204_unarmed.h"
#include "game_actor_motion_r201_wave456.h"
#include "game_actor_motion_r201_solo_locomotion.h"
#include "game_actor_motion_r300_at2.h"
#include "game_actor_motion_r300_carrier_attack.h"
#include "game_actor_motion_r300_wave245.h"
#include "game_actor_motion_r300_street_walk.h"
#include "game_actor_motion_r301_devil222_attack.h"
#include "game_actor_motion_r300_md4_sidestep.h"
#include "game_actor_motion_r300_md3_attack.h"
#include "game_actor_motion_r201_solo_turn.h"
#include "game_actor_motion_r205_em1a.h"
#include "game_actor_motion_r205_em1a_melee.h"
#include "game_actor_motion_r205_em01_wait.h"
#include "game_enemy_r205_em01_wait.h"
#include "game_actor_motion_r205_carriers.h"
#include "game_actor_motion_r205_carrier_combat_sample.h"
#include "game_actor_motion_r205_carrier_attack.h"
#include "game_actor_motion_r204_far_exchange.h"
#include "game_actor_motion_r204_md2_locomotion.h"
#include "game_actor_motion_r204_unarmed_death.h"
#include "game_actor_motion_r201_wave_death.h"
#include "game_actor_motion_r201_guard_attack.h"
#include "game_actor_motion_r204_3b7_death.h"
#include "game_actor_motion_em60_heavy22.h"
#include "game_actor_motion_em60_ranged23.h"
#include "game_actor_motion_em60_charge1a.h"
#include "game_actor_motion_r506_grab.h"
#include "sdk_rotation_trig.h"
#include "game_actor_motion_r302_square.h"
#include "game_actor_motion_r302_signal8f.h"
#include "game_actor_motion_r302_reinforcement.h"
#include "game_actor_motion_r302_reinforcement_attack.h"
#include "game_actor_motion_r403_em06.h"
#include "game_actor_motion_r401_wait.h"
#include "game_actor_motion_r804_entry.h"
#include "game_actor_motion_late_take.h"
#include "game_actor_motion_r806_counter70.h"
#include "game_effect_r806_counter70.h"
#include "game_actor_motion_r700_em24_getup.h"
#include "game_actor_motion_r700_em0f_grenade_air.h"
#include "game_actor_motion_r700_em0f_reverse44.h"
#include "game_actor_motion_r704_ranged23.h"
#include "game_actor_motion_r506_entry.h"
#include "game_om382.h"
#include "game_actor_motion_r704_hold5e.h"
#include "game_actor_motion_r702_em25.h"
#include "game_actor_motion_r805_attack.h"
#include "game_actor_motion_r702_em09.h"
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r301_em0c_jump.h"
#include "game_actor_motion_r301_armed16.h"
#include "game_actor_motion_r301_em0c_attack.h"
#include "game_actor_motion_r702_md0_transition.h"
#include "game_actor_motion_r701_em26.h"
#include "game_actor_motion_em26_stun.h"
#include "game_actor_motion_em26_32.h"
#include "game_actor_motion_r701_long.h"
#include "game_actor_motion_r701_melee.h"
#include "game_actor_motion_r702_lethal19.h"
#include "game_actor_motion_r702_take19_wall.h"
#include "game_actor_motion_r104_wall.h"
#include "game_actor_motion_r200_grab.h"
#include "game_actor_motion_r200_square.h"
#include "game_actor_motion_r200_counter.h"
#include "game_actor_motion_r202_entry.h"
#include "game_actor_motion_r202_charge.h"
#include "game_actor_motion_r202_escort.h"
#include "game_actor_motion_r202_escort11.h"
#include "game_actor_motion_r202_escort29.h"
#include "game_actor_motion_r201_throw7c.h"
#include "game_actor_motion_r202_escort_death.h"
#include "game_actor_motion_r202_native_guard_square.h"
#include "game_actor_motion_r302_death.h"
#include "game_actor_motion_r202_melee.h"
#include "game_actor_model_material.h"
#include "game_actor_sequence.h"
#include "registered_em27_room363.h"
#include "game_enemy_home_rows.h"
#include "game_actor_motion_r408_bridge_home.h"
#include "game_enemy_r402_short_grab.h"
#include "game_actor_motion_r701_walk.h"
#include "game_actor_motion_r600_initial.h"
#include "game_actor_motion_r600_mount.h"
#include "game_scene_at_geometry.h"
#include "game_scene_at_damage.h"
#include "game_scene_at_jump.h"
#include "id_layout_rotation.h"
#include "game_player_root_delta.h"
#include "game_enemy_route_graph.h"
#include "game_player_targets.h"
#include "game_enemy_move.h"
#include "game_actor_motion_r101_md3_square_air.h"
#include "game_actor_motion_r301_em70_square_air.h"
#include "game_enemy_r101_md3_square_death.h"
#include "game_actor_motion_r101_em0f_getup.h"
#include "game_om382.h"
#include "game_actor_motion_r806_melee.h"
#include "game_enemy_late_death.h"
#include "game_enemy_ems.h"
#include "game_enemy_recovery_rows.h"
#include "game_effect_attack.h"
#include "game_actor_motion_arena_boss.h"
#include "game_actor_motion_card_air.h"
#include "game_actor_motion_arena_md2.h"
#include "game_enemy_md2_take.h"
#include "game_actor_motion_r103_md2_jump_air.h"
#include "game_enemy_manager.h"
#include "game_enemy_resources.h"
#include "game_om_initialize.h"
#include "game_enemy_row2.h"
#include "game_actor_motion_r500_em0e.h"
#include "game_actor_motion_r500_em0e_wait.h"
#include "game_actor_motion_r500_em0e_attack.h"
static int registered_md1_melee_window(const gh_enemy202_move *,const uint8_t *);
#include "game_enemy_r400_dead_retire.h"
#include "game_enemy_r704.h"
#include "game_actor_motion_r303_em78_wait.h"
#include "game_actor_motion_r703_sidestep.h"
#include "game_enemy_late_boss.h"
#include "game_effect_late_boss_part.h"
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

#include "game_actor_motion_r603_attack.h"
#include "game_actor_motion_r603_pair3e.h"
#include "game_actor_motion_r603_pair3d.h"
#include "game_actor_motion_r603_pair_getup.h"
#include "game_actor_motion_r603_chase.h"
static uint32_t word(const uint8_t *p){uint32_t v;memcpy(&v,p,4);return v;}
static void put(uint8_t *p,uint32_t v){memcpy(p,&v,4);}
static uint16_t half(const uint8_t *p){return (uint16_t)(p[0]|((uint16_t)p[1]<<8));}
static gh_actor_motion_status r202_texture_0026a558(gh_enemy202_move *,uint8_t *);
static gh_actor_motion_status r704_texture_00273f98(gh_enemy202_move *,uint8_t *);
static int r704_return9f_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int r704_throw31_return_owner(const gh_enemy202_move *,const uint8_t *);
static int r704_retreat9e_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int r704_retreat9e_return_owner(const gh_enemy202_move *,const uint8_t *);
static int r704_turn_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int r704_sidestep_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int r704_approach_choice_owner(const gh_enemy202_move *,const uint8_t *);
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
static int r600_reinforcement_owner(const gh_enemy202_move *s,const uint8_t *p);
static int r302_reinforcement_jump_equipment(const gh_enemy202_move *, const uint8_t *);
static int r302_reinforcement_home_choice(const gh_enemy202_move *, const uint8_t *);
static int r403_em06_home_owner(const gh_enemy202_move *,const uint8_t *);
static int r403_em06_home_choice(const gh_enemy202_move *,const uint8_t *);
static int r403_em06_follow_owner(const gh_enemy202_move *, const uint8_t *);
static unsigned r302_reinforcement_attack_owner(const gh_enemy202_move *, const uint8_t *);
static int r302_reinforcement_approach_owner(const gh_enemy202_move *, const uint8_t *, int);
static int r302_reinforcement_approach_choice(const gh_enemy202_move *, const uint8_t *);
static int r408_bridge_approach_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r408_bridge_approach_choice(const gh_enemy202_move *,const uint8_t *);
static int r302_reinforcement_creep_owner(const gh_enemy202_move *, const uint8_t *, int);
static int r302_reinforcement_creep_choice(const gh_enemy202_move *,const uint8_t *);
static int r302_reinforcement_step_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r302_reinforcement_step_choice(const gh_enemy202_move *,const uint8_t *);
static int same_wait_resource(const gh_enemy202_move *,const gh_enemy_entry *);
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
        "\"effect_cursor\":%u,\"death_phase\":%u,\"death_fade_phase\":%u,\"drop_kind\":%u,"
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
        (unsigned)s->death_phase,(unsigned)s->death_fade_phase,(unsigned)s->death_item,p?half(p+0x54a):0,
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
    if(entry&&entry->object.view.bytes==actor&&entry->initialize.model.model.motion_owner&&
       gh_em60_charge1a_resource(&entry->initialize.model.model.motion_owner->b)&&
       actor[0x17c3]<=1&&!word(actor+0x6ec)&&!word(actor+0x6f0)&&!word(actor+0x700))return 1;
    if(gh_r202_charge_model(&entry->initialize.model.model,&entry->object.view)&&entry->object.view.bytes==actor)return 1;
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

#include "game_enemy_move_r704_periodic.inc"

static gh_actor_motion_status camera_update_gate(gh_enemy202_move *s,const uint8_t *p,int *update)
{
    const gh_object_opacity_environment *env=s->opacity;
    const gh_game_pl_camera *camera = env ? env->camera : NULL;
    if (env && env->init && s->r704_split_camera && s->runtime.motion &&
        ((gh_enemy_r704_model(s->runtime.motion->b.model) && s->pending_ai_pc == 0x247b18) ||
         (s->pending_ai_pc==0x247588&&gh_r506_native_resource(&s->runtime.motion->b))) &&
        s->r704_split_camera->target == s->runtime.motion->b.model &&
        env->init->active_camera == &s->r704_split_camera->identity)
      camera = &s->r704_split_camera->camera;
    /*124F60 can restore the active camera in this SAME actor update.
     * The borrowed opacity snapshot still names the preceding camera. */
    if (env && env->init && s->runtime.motion &&
        ((gh_enemy_r704_model(s->runtime.motion->b.model) && s->pending_ai_pc == 0x247b18) ||
         (s->pending_ai_pc == 0x247588 && gh_r506_native_resource(&s->runtime.motion->b))) &&
        s->r704_split_follow && s->r704_split_follow->camera &&
        env->init->active_camera == s->r704_split_follow->camera->identity)
      camera = s->r704_split_follow->camera;
    if (!env || !camera || !camera->constructed || env->init != s->runtime.entry->b.init ||
        env->init->active_camera != camera->identity)
      return stop(s, 0x26ef60, GH_ACTOR_MOTION_UNSUPPORTED);
    float target[3],eye[3],self[3],previous[3];
    memcpy(target,camera->fields+0x200,12);
    memcpy(eye,camera->fields+0x210,12);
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

#include "game_enemy_ground_pose_scalar.h"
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
    /* 27581C..27585C: retain the original scalar underflow boundary at
     * its producer, before either1758 or the part0 translation is stored. */
    float history=gh_ground_pose_scalar_sub(1,gh_ground_pose_scalar_mul(rate,0.15f));
    float current=gh_ground_pose_scalar_add(gh_ground_pose_scalar_mul(previous,history),
        gh_ground_pose_scalar_mul(goal,gh_ground_pose_scalar_sub(1,history)));
    if(current<0)current=0;
    float next_y=gh_ground_pose_scalar_sub(part_y,current);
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
    /* 268938 tints +178C first. 250/251 additionally visit +1774 and
     * +1780, using the unmodified fade even during the blue override.
     * Keep the cursor in original write order for a failed node lookup. */
    const int extra=dependency==0x250||dependency==0x251;
    static const uint32_t blue[3]={0x3f19999a,0x3f19999a,0x3f800000};
    static const uint32_t lookup[3]={0x268938,0x2689f0,0x268a70};
    static const uint32_t write_pc[3]={0x26895c,0x268a0c,0x268a8c};
    for(;s->timer_tint_node<(extra?9:3);++s->timer_tint_node){
        const unsigned index=s->timer_tint_node,group=index/3,k=index<3?index+6:index-3;
        const gh_player_mesh_reference *node=&runtime->nodes->nodes[k];
        if(word(p+0x1774+4*k))return stop(s,lookup[group],GH_ACTOR_MOTION_UNSUPPORTED);
        if(!node->bytes)continue;
        const uint8_t *bytes=NULL;size_t mesh=0;
        if(node->owner!=model||gh_actor_model_node_at(model,(unsigned)node->mesh_index,&bytes,&mesh)||
           mesh!=node->mesh_index||bytes!=node->bytes)
            return stop(s,lookup[group],GH_ACTOR_MOTION_UNSUPPORTED);
        const uint32_t *color=!group&&(word(p+0x16d0)&0x40000u)?blue:rgb;
        if(gh_actor_model_node_set_rgb(model,(unsigned)node->mesh_index,color))
            return stop(s,write_pc[group],GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if((dependency==0x20b||extra)&&word(p+0x1798))return stop(s,0x268afc,GH_ACTOR_MOTION_UNSUPPORTED);
    /* 268B78..268DB4 visit BY_00 and the four RH/LH a-suffix nodes.
     * Each 14B730 miss skips its stores. The blue override is not used. */
    if(dependency==0x252){
        for(;s->timer_tint_node<8;++s->timer_tint_node){
            unsigned i=s->timer_tint_node-3;
            uint32_t pc=0x268b78+i*0x74;
            const uint8_t *name=elf_span(s->elf,s->elf_bytes,0x445200+8*i,8);
            gh_player_mesh_reference node={0};int found=0;
            if(!name)return stop(s,pc,GH_ACTOR_MOTION_BOUNDS);
            if(gh_actor_model_find_mesh_0014b730(model,name,8,&node,&found))
                return stop(s,pc,GH_ACTOR_MOTION_UNSUPPORTED);
            if(found&&gh_actor_model_node_set_rgb(model,(unsigned)node.mesh_index,rgb))
                return stop(s,pc+0x38,GH_ACTOR_MOTION_UNSUPPORTED);
        }
    }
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
static int r203_shield_guard_stun(const gh_enemy202_move *,const uint8_t *);
static int registered_balcony_unarmed(const gh_enemy202_move *,const uint8_t *);
static int registered_card_stun_owner(const gh_enemy202_move *,const uint8_t *);
static int getup_stun_interval(const gh_enemy202_move *,const uint8_t *);
static int registered_card_stun_motion(const gh_enemy202_move *,const uint8_t *);

static int r101_arena_md0_square_owner(const gh_enemy202_move *, const uint8_t *);

/* 268508 attaches a part-4 marker. 2DCD50 offers the ordinary stun action
 * on both EM00s. At marker expiry a later hit may have replaced the ledger. */
static int r101_side_em00_stun(const gh_enemy202_move *s, const uint8_t *p, int release)
{
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  if (e->b.work->room != 0x101 || word(p + 0x564) != 0x200 || p[0x1650] != 6)
    return 0;
  if (half(p + 0x640) == 0x16)
    return 1;
  return half(p + 0x640) == 0x18 && s->enemy && e == &s->enemy->entry && e->request.entry_number == 0x18 &&
         e->request.dependency_kind == 0x200 && e->request.appearance == 6 && e->object.view.bytes == p &&
         m == &s->enemy->motion.motion && m->b.model == &e->initialize.model.model &&
         gh_enemy_entry_model_has_registered_resource(m->b.model) &&
         (release ? !!(word(p + 0x16d0) & 0x80u) : r101_arena_md0_square_owner(s, p));
}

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
    /* 2DD028 subtracts 205 before the unsigned table check. The arena's
     * 203 therefore reaches 2DD050 (life 13, callback 2DD300) just like
     * the street placement, while retaining its own EM04 resource. */
    const int arena_md1 =
        s->enemy && entry == &s->enemy->entry && r->motion == &s->enemy->motion.motion &&
        entry->object.view.bytes == p && positive_hp(p) && number(word(p + 0x17cc)) > 0 &&
        !word(p + 0x6ec) &&
        gh_effect_r103_md1_stun_owner(&entry->initialize.model.model, &entry->object.view);
    /* 44D430[276-205] selects 2DD168. Offer the same 2DD270 action
     * as the arena bosses while EM76's paid stun timer is live. */
    const int native276 =
        s->enemy && entry == &s->enemy->entry && r->motion == &s->enemy->motion.motion &&
        entry->object.view.bytes == p && positive_hp(p) && number(word(p + 0x17cc)) > 0 &&
        gh_r700_native19_paid(p) && gh_late_take_profile(r->motion->b.model) &&
        gh_effect_registered_native276_stun_owner(r->motion->b.model, &entry->object.view);
    const int boss = native276 || registered_arena_boss_owner(s, p);
    const int gate=work->room==0x102&&word(p+0x564)==0x200&&half(p+0x640)==0x10&&!p[0x1650];
    const int side=r101_side_em00_stun(s,p,0);
/* 44D4B8 -> 2DD17C tests 621 for both 227 placements. */
    const int em27=r101_arena_em27(work,p)||registered_em27_stun_owner(s,p);
    /* 44D49C -> 2DD168 always offers 2DD270, irrespective of side. */
    const int transformed=registered_transform_stun_owner(s,p);
    const int shield_guard=r203_shield_guard_stun(s,p);
    const int em26=s->enemy&&r->entry==&s->enemy->entry&&r->motion==&s->enemy->motion.motion&&
      gh_em26_stun_resource(&r->motion->b)&&positive_hp(p);
    if(!em26&&!em0a&&!shield_guard&&((word(p+0x16d0)&0x40000u)||(!gate&&!side&&!em27&&!boss&&!transformed&&
        !arena_md1&&!registered_r102_em03_context_owner(s,p)&&!registered_r102_area11_stun_owner(s,p))))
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
    /*44D430[226-205] ->2DD070: original life0F/callback2DD3C0,
     * independent of621. Never substitute the ordinary2DD300 offer. */
    const gh_action_set_request offer = {.priority = 10,
                                         .life = em26           ? 0x0f
                                                 : shield_guard ? 0x1a
                                                 : em0a         ? 0x10
                                                 : alternate    ? 0x12
                                                                : 0x0d,
                                         .callback_id = em26           ? 0x2dd3c0
                                                        : shield_guard ? 0x2dd6c0
                                                        : em0a         ? 0x2dd480
                                                        : alternate    ? 0x2dd270
                                                                       : 0x2dd300,
                                         .argument = p};
    int emitted;
    unsigned index;
    p[0x620]=1;
    if(gh_action_button_set_001f7858(s->grab_buttons,&offer,&emitted,&index,&pc))
        return stop(s,pc?pc:0x1f7858,GH_ACTOR_MOTION_UNSUPPORTED);
    return GH_ACTOR_MOTION_OK;
}

#include "game_enemy_move_r801_a45_common.inc"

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
        /* Original209C34..209C3C: EM6A skips wall, floor and gravity
         * after the real solid pass, joining209D9C's displacement record. */
        if (word(p + 0x564) == 0x26au) {
          if (!s->enemy || runtime->entry != &s->enemy->entry ||
              runtime->motion != &s->enemy->motion.motion || !gh_r801_wait_binding(&runtime->motion->b))
            return stop(s, 0x209c3c, GH_ACTOR_MOTION_UNSUPPORTED);
          s->substate67_stage = 29;
        } else
          s->substate67_stage = 26;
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
              if (s->enemy && (gh_r600_reinforcement_resource(&s->runtime.motion->b) ||
                               gh_r600_initial_resource_state(&s->runtime.motion->b,0))) {
                const gh_actor_motion *m = s->runtime.motion;
                s->enemy->r600_void_death.resource = runtime->entry->resource.source;
                s->enemy->r600_void_death.motion = m->motion.offset;
                s->enemy->r600_void_death.sequence = m->sequence_offset;
                s->enemy->r600_void_death.start = m->start_frame_bits;
                s->enemy->r600_void_death.blend = m->blend_frames;
                s->enemy->r600_void_death.flags = m->flags;
                s->enemy->r600_void_death.from_state = word(p + 0x2f4);
                s->enemy->r600_void_death.own_y = bits(own);
                s->enemy->r600_void_death.limit = bits(limit);
                s->enemy->r600_void_death.valid = 1;
              }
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
    if ((word(p + 0x16d4) & 0x20000000u) && positive_hp(p)) {
      if (!gh_enemy_r704_model(runtime->motion->b.model))
        return stop(s, 0x209fa0, GH_ACTOR_MOTION_UNSUPPORTED);
      gh_actor_motion_status status = advance_r704_periodic_00209fa0(s, p);
      if (status)
        return status;
    }
    if (flags & 0x1000000u) {
      gh_actor_motion_status status = r801_a45_common_target_0020a024(s, p);
      if (status)
        return status;
    }
    s->stage=RETURNED;
    s->original_returned=1;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status boss_spring_frame_002714e8(gh_enemy202_move *s,uint8_t *p)
{
    if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
       s->runtime.entry->object.view.bytes!=p)return stop(s,0x2714e8,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t frontier=0;
    const gh_cloth_status status=gh_enemy_spring_frame_002714e8(&s->enemy->tail,&s->spring_frame,
        &s->spring_bindings,s->spring_pivot,&frontier);
    return status?stop(s,frontier?frontier:0x2714e8,GH_ACTOR_MOTION_UNSUPPORTED):GH_ACTOR_MOTION_OK;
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

static int registered_r303_em78_owner(const gh_enemy_move_actor *);
static int r303_em78_approach_owner(const gh_enemy202_move *, const uint8_t *, int);
static int r301_em0c_approach_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r301_em0c_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int r301_em0c_creep_turn_owner(const gh_enemy202_move *,const uint8_t *,unsigned,int);
static int r301_em0c_attack_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r301_em0c_step_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r303_em78_attack_owner(const gh_enemy202_move *, const uint8_t *, int);
static int r602_em64_attack_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r602_reverse44_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r302_recovery_owner(const gh_enemy202_move *,const uint8_t *);
static int r302_recovery_return(const gh_enemy202_move *,const uint8_t *);
static int r303_em78_wait_owner(const gh_enemy202_move *, const uint8_t *);
static int r303_em78_wait_return(const gh_enemy202_move *, const uint8_t *);
static int r303_em78_idle_choice(const gh_enemy202_move *, const uint8_t *);
static int registered_r303_partner_owner(const gh_enemy_move_actor *);
static int registered_motion(const gh_enemy_move_actor *);
static int registered_r302_em52_owner(const gh_enemy_move_actor *);
static int registered_r400_wake_owner(const gh_enemy202_move *,const uint8_t *);
static int r400_death_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_r400_wait(const gh_enemy202_move *,const uint8_t *);
static int r400_square_reaction(const gh_enemy202_move *,const uint8_t *);
static int registered_r400_approach(const gh_enemy202_move *,const uint8_t *);
static int registered_r400_choice(const gh_enemy202_move *,const uint8_t *);
static int registered_r400_return(const gh_enemy202_move *,const uint8_t *);
static gh_actor_motion_status r400_wake_attack_choice(gh_enemy202_move *,uint8_t *,float,unsigned,int *);
static int r302_walk05_return(const gh_enemy202_move*,const uint8_t*);
static int registered_r302_em52_attack_pair(const gh_enemy202_move *,const uint8_t *);
static int r400_strike_pair(const gh_enemy202_move *,const uint8_t *);
static int r302_square_reaction(const gh_enemy202_move *,const uint8_t *);
static int em56_front_reaction(const gh_enemy202_move *,const uint8_t *);
static int registered_boss_stun_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_boss_reaction_owner(const gh_enemy202_move *,const uint8_t *);

/* After290770/312708, this same Move still reaches2714E8. Original
 * 4461FC selects2714A0 for21F, so its genuine zero-spring tail is valid
 * with the marked/unlinked resource, until physical mode3 destruction. */
static int r700_marked_no_spring(const gh_enemy202_move *,const uint8_t *);
static int r703_lethal19_marked_no_spring(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  const uint8_t *selector = s ? elf_span(s->elf, s->elf_bytes, 0x4461fc, 4) : NULL;
  if (!e || s->runtime.entry != e || m != &a->motion.motion || !e->b.work || e->b.work->room != 0x703 ||
      s->stage != 8 || s->dispatch_pc != 0x25e600 || s->pending_ai_pc != 0x25f1f0 || s->death_phase != 1 ||
      s->death_fade_phase != 11 || s->substate67_stage != 17 || !selector || word(selector) != 0x2714a0 ||
      e->request.object_kind != 0x21f || e->request.dependency_kind != 0x21f ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x703) || e->object.view.bytes != p ||
      !(gh_enemy_entry_model_has_marked_resource(&e->initialize.model.model) ||
        gh_enemy_entry_model_has_r703_death_tail_resource(&e->initialize.model.model)) ||
      word(p + 0x2f4) != 0x40202u || !(word(p + 0x250) & 0x80000000u) || half(p + 0x54a) ||
      (word(p + 0x16d4) & 0x101002u) != 2u || p[0x531] != 0xff || !(half(p + 0x62c) & 4u) ||
      a->hitareas.created[0] || word(p + 0x698) || a->solids.unit || a->tail.springs_ready ||
      a->tail.spring_records.pointer || !a->late19.valid || a->late19.source != s->player || !s->player ||
      a->late19.source_bytes != s->player->bytes || a->late19.before != word(p + 0x17ac) ||
      a->late19.power != word(p + 0x17b4) || !a->late19.before || a->late19.before > a->late19.power ||
      (a->late19.power != 10 && a->late19.power != 20) || m->original_call.complete || !m->bound ||
      !m->complete || !m->sequence_valid || m->start_frame_bits || m->blend_frames != 5 ||
      m->flags != 2u * p[0x17c3] || half(p + 0x434) != m->flags || !p[0x436] || !m->motion.frames ||
      number(word(p + 0x430)) != (float)(m->motion.frames - 1) || m->motion.bytes != e->resource.bytes ||
      m->motion.size != e->resource.file_extent || e->resource.file_extent != 1312256u)
    return 0;
  const gh_object_source_witness *x = &a->late19.resource, *y = &e->resource.source;
  if (!x->owner || x->owner != y->owner || x->owner_identity != y->owner_identity ||
      x->generation != y->generation || x->bytes != y->bytes || x->size != y->size || x->kind != y->kind ||
      gh_game_objects_validate_source(x->owner, x, e->resource.bytes, e->resource.file_extent))
    return 0;
  return (m->motion.offset == word(e->resource.bytes + 0x17b0) &&
          m->sequence_offset == word(e->resource.bytes + 0x17b4)) ||
         (m->motion.offset == word(e->resource.bytes + 0x17b8) &&
          m->sequence_offset == word(e->resource.bytes + 0x17bc));
}
#include "game_enemy_move_r702_marked_tail.inc"
#include "game_enemy_move_r205_carrier_marked_tail.inc"
#include "game_enemy_move_r300_marked_tail.inc"
static gh_actor_motion_status advance_post_pose(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_move_actor *actor=&s->runtime;
    if(s->substate67_stage==17){
        /* 3130E0 zeroes the actor. The verified dependency paths, including
         * 227's table entry at 44621C, return from 271410 without using 1860. */
        uint32_t dependency=word(p+0x564);
        /* Original table 4461E8 selects 2714A0 without allocating +1860. */
        const int stage2=gh_enemy_stage2_is_cem00_entry(&actor->entry->request,actor->entry->b.work->room);
        const int stage2_021a=dependency==0x21a&&stage2;
        /* For every EM0B runtime dependency >=214 the 4461D0 table
         * selects 2714A0. 2714E8 then returns at its +1860 null check. */
        const int em0b_no_spring=(dependency==0x21e||dependency==0x22b||
            dependency==0x22f||dependency==0x245)&&
            gh_enemy_stage3_is_cem00_entry(&actor->entry->request,actor->entry->b.work->room)&&
            gh_enemy_entry_model_has_registered_resource(&actor->entry->initialize.model.model);
        /* 44621C/446220/446224 all select 2714A0: no spring allocation.
         * Keep the same canonical owner and original-zero +1860 checks. */
        const int stage2_elite=dependency>=0x227&&dependency<=0x229&&stage2&&
            gh_enemy_entry_model_has_registered_resource(&actor->entry->initialize.model.model);
        /* 446200 and 446204 both jump to 2714A0. A registered 221
         * therefore runs 2714E8 with the factory-zero spring pointer. */
        /* Original4461D0 selects2714A0 for all four EM0A variants.
         * Keep the global factory-zero/1860 checks below and own resource. */
        const int em0a_no_spring =
            (dependency == 0x240 || dependency == 0x24a || dependency == 0x249 || dependency == 0x24e ||
             dependency == 0x248 || dependency == 0x24c || dependency == 0x21a || dependency == 0x21d ||
             dependency == 0x22c || dependency == 0x22e) &&
            gh_enemy_stage4_is_cem00_entry(&actor->entry->request, actor->entry->b.work->room) &&
            (gh_enemy_entry_model_has_registered_resource(&actor->entry->initialize.model.model) ||
             (s->enemy && actor->entry == &s->enemy->entry && actor->motion == &s->enemy->motion.motion &&
              !s->enemy->tail.springs_ready && !s->enemy->tail.spring_records.pointer &&
              gh_r400_dead_marked_owner(s->enemy)));
        const int em0e_no_spring=gh_enemy_stage5_is_cem00_entry(&actor->entry->request,actor->entry->b.work->room)&&
            (dependency==0x203||dependency==0x216||dependency==0x245||dependency==0x20a||dependency==0x22a||dependency==0x24b)&&
            gh_enemy_entry_model_has_registered_resource(&actor->entry->initialize.model.model);
        const int em78_no_spring=dependency==0x278&&registered_r303_em78_owner(actor);
        /*4461FC[22B/22F-202] ->2714A0; factory-zero1860 remains checked below. */
        const int r302_no_spring=registered_motion(actor)&&
            gh_r302_reinforcement_resource(&actor->motion->b);
        const int street_child=!s->enemy&&(dependency==0x221||dependency==0x222)&&
            actor->entry->request.dependency_kind==dependency&&
            gh_enemy_entry_has_registered_transform_resource(actor->entry);
        const int native_spring_caller=s->enemy&&actor->entry==&s->enemy->entry&&
            actor->motion==&s->enemy->motion.motion&&
            (gh_late_boss_placement(&actor->entry->request,actor->entry->b.work->room)||
             (actor->entry->b.work->room!=0x500&&gh_enemy_stage5_is_cem00_entry(&actor->entry->request,actor->entry->b.work->room))||
             gh_enemy_stage6_is_cem00_entry(&actor->entry->request,actor->entry->b.work->room)||
             gh_enemy_stage7_is_cem00_entry(&actor->entry->request,actor->entry->b.work->room)||
             (dependency==0x21f && gh_enemy_entry_model_is_em1f_clone(&actor->entry->initialize.model.model))||
             gh_enemy_stage8_is_cem00_entry(&actor->entry->request,actor->entry->b.work->room)||
             gh_enemy_mixed_matches_runtime(&actor->entry->request,actor->entry->b.work->room,dependency))&&
            gh_enemy_entry_model_has_registered_resource(&actor->entry->initialize.model.model);
        if(s->enemy&&(native_spring_caller||((dependency==0x214||dependency==0x215)&&
            gh_enemy204_is_r103_entry(&actor->entry->request,actor->entry->b.work->room))||
            gh_enemy203_is_boss_entry(&actor->entry->request,actor->entry->b.work->room)||
            gh_enemy252_is_r302_entry(&actor->entry->request,actor->entry->b.work->room)||
            (actor->entry->b.work->room==0x203&&dependency==0x21c&&gh_enemy_stage2_is_cem00_entry(&actor->entry->request,0x203)))){
            const gh_actor_motion_status status=boss_spring_frame_002714e8(s,p);
            if(status)return status;
        } else if (actor->entry->object.view.initial_memory != GH_TITLE_MEMORY_ORIGINAL_FACTORY_ZERO ||
                   (dependency >= 0x214 && dependency != 0x220 && dependency != 0x227 && !stage2_021a &&
                    !stage2_elite && !street_child && !em0b_no_spring && !em0a_no_spring &&
                    !em0e_no_spring && !em78_no_spring && !r302_no_spring &&
                    !(actor->motion&&gh_r403_em06_resource(&actor->motion->b,0x21c)) && !r205_carrier_marked_no_spring(s,p) &&
                    !r300_marked_no_spring(s,p) &&
                    !r703_lethal19_marked_no_spring(s, p) &&
                    !r702_take19_marked_no_spring(s,p)&&!r700_marked_no_spring(s,p)) ||
                   word(p + 0x1860))
          return stop(s, 0x2714e8, GH_ACTOR_MOTION_UNSUPPORTED);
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
            const int side=r101_side_em00_stun(s,p,timer<=0);
const int registered_r102_em03=r102_em03_stamp8(work,p)&&actor->motion&&
                actor->motion->b.model==&actor->entry->initialize.model.model&&
                actor->motion->b.work==work&&actor->motion->b.resource==actor->entry->resource.bytes&&
                actor->entry->object.view.bytes==p&&actor->entry->request.object_kind==0x202&&
                !actor->entry->request.dependency_flags&&!word(p+0x16c4)&&
                gh_enemy_entry_model_is_default_counter(&actor->entry->initialize.model.model);
            const int md2=actor->motion&&actor->motion->b.model==&actor->entry->initialize.model.model&&
                gh_actor_motion_registered_em0a_resource(&actor->motion->b);
            /* The effect can outlive the last death pose. 268508
             * releases the same actor-owned marker when +17CC expires.
             * Keep creation restricted to living bosses. */
            const int boss=(word(p+0x564)==0x214||word(p+0x564)==0x215)&&
                (registered_boss_stun_owner(s,p)||
                 (timer<=0&&(flags&0x80u)&&!half(p+0x54a)&&p[0x2f4]==2&&
                  registered_boss_reaction_owner(s,p)));
            /* 268508 releases the actor's marker even after 25ED00
             * has replaced its hit reaction and HP has reached zero. */
            const int card=registered_em27_stun_owner(s,p)||
                (timer<=0&&(flags&0x80u)&&(registered_balcony_unarmed(s,p)||
                 ((work->room==0x101||
                   (work->room==0x105&&!half(p+0x54a)&&word(p+0x564)==0x227&&(word(p+0x2f4)&0xff)==2))&&
                  gh_enemy_entry_model_is_placed_em27(&actor->entry->initialize.model.model)&&
                  gh_enemy_entry_has_exchange_item(actor->entry))));
            const int transformed=registered_transform_stun_owner(s,p);
            const int em26 = actor->motion && actor->motion == s->runtime.motion &&
                             gh_effect_registered_em26_stun_owner(&actor->entry->initialize.model.model,
                                                                  &actor->entry->object.view);
            const int native276 = actor->motion && actor->motion == s->runtime.motion &&
                                  gh_effect_registered_native276_stun_owner(
                                      &actor->entry->initialize.model.model, &actor->entry->object.view);
            const int md1_stun = actor->motion && actor->motion == s->runtime.motion &&
                                 gh_effect_r103_md1_stun_owner(&actor->entry->initialize.model.model,
                                                               &actor->entry->object.view);
            if (!md1_stun && !native276 && !em26 && !transformed && !md2 && !arena && !boss && !card &&
                !side && !registered_r102_em03 && !registered_r102_area11_stun_owner(s, p) &&
                !r101_arena_em27(work, p) &&
                (work->room != 0x102 || word(p + 0x564) != 0x200 || half(p + 0x640) != 0x10 || p[0x1650]))
              return stop(s, timer > 0 ? 0x306900 : 0x306200, GH_ACTOR_MOTION_UNSUPPORTED);
            gh_effect_create_bindings bindings=s->impact_bindings;
            bindings.model=&actor->entry->initialize.model.model;
            if(!bindings.storage.effects||bindings.work!=work||
               bindings.random!=&actor->entry->b.init->random)
                return stop(s,0x268508,GH_ACTOR_MOTION_ARGUMENT);
            const gh_title_player_view *view=&actor->entry->object.view;
            if(timer>0){
                if(!pending->active||pending->complete){
                    if((transformed?gh_effect_create_registered_transform_stun_part4_00306900(pending,view,bindings.model):
                       native276?gh_effect_create_registered_native276_stun_part4_00306900(pending,view,bindings.model):
                       md1_stun?gh_effect_create_r103_md1_stun_part4(pending,view,bindings.model):
                       em26?gh_effect_create_registered_em26_stun_part4_00306900(pending,view,bindings.model):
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
            /* 445180 and 445190 dispatch straight to 268770. The
             * scripted EM50 sharing EM60's model still uses its own key. */
            /*4451E4 =445000[279-200] also returns268770 directly.
             * 2686A4 still writes100 before dispatch, including the retained
             * EM79 body after250770; no CORE58 emitter is created. */
            const int late_no_light = (dependency == 0x260 || dependency == 0x264 || dependency == 0x279) &&
                                      actor->entry->request.dependency_kind == dependency &&
                                      gh_late_boss_placement(&actor->entry->request, work->room);
            /* The R702 final EM09 uses 445000[209-200] ->268770,
             * with no attached ambient effect. */
            const int r702_no_light = work->room == 0x702 && dependency == 0x209 &&
                                      gh_enemy_stage7_is_cem00_entry(&actor->entry->request, work->room) &&
                                      actor->entry->request.object_kind == 0x209;
            /* Original445000[270..274-200] all dispatch268770: the
             * R301 parent updates its ambient flag after successful devil
             * birth but issues no EST. Keep the real release4/mode2 path. */
            const gh_enemy_entry *ambient_parent = actor->entry;
            const gh_enemy_request *ambient_request = &ambient_parent->request;
            const gh_actor_model *ambient_model = &ambient_parent->initialize.model.model;
            const unsigned ambient_stamp = ambient_request->entry_number;
            const int r301_em70_no_light =
                work->room == 0x301 && ambient_parent->b.work == work &&
                ambient_request->object_kind == 0x270 && !ambient_request->flags &&
                !ambient_request->appearance &&
                ((ambient_stamp == 0 && ambient_request->dependency_kind == 0x274 &&
                  !ambient_request->dependency_flags) ||
                 (ambient_stamp >= 1 && ambient_stamp <= 4 && ambient_request->dependency_kind == 0x270 &&
                  ambient_request->dependency_flags ==
                      (ambient_stamp == 1 ? 0u : 1u << (ambient_stamp - 2)))) &&
                ambient_model->work == work && ambient_model->root.bytes == p &&
                ambient_model->part_count == 37 && ambient_parent->resource.file_extent_known &&
                ambient_parent->resource.file_extent == 5085312u &&
                ambient_parent->resource.file_extent <= ambient_parent->resource.size &&
                gh_enemy_entry_model_has_registered_resource(ambient_model) && dependency >= 0x270 &&
                dependency <= 0x274;
            const int flag_only =
                late_no_light || r702_no_light || r301_em70_no_light || dependency == 0x220 ||
                ((dependency == 0x221 || dependency == 0x222) && !s->enemy && actor->entry->request.dependency_kind == dependency &&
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
static int r600_mount_passenger(const gh_enemy_actor *);
static int r101_arena_airborne(const gh_enemy_actor *);
static int r101_arena_em0f(const gh_enemy_actor *);
static int r806_turn_choice(const gh_enemy202_move *,const uint8_t *);
static int r602_turn_choice(const gh_enemy202_move *,const uint8_t *);
static int r602_turn_owner(const gh_enemy202_move *,const uint8_t *);
static int r806_guard_choice(const gh_enemy202_move *,const uint8_t *);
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
    (word(p+0x564)!=0x20a&&!gh_r300_245_attack_bound(s->runtime.motion)&&!gh_r702_md2_binding(&s->runtime.motion->b)&&
     !gh_enemy_r303_em78_wait_model(s->runtime.motion->b.model)))return NULL;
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
#include "game_actor_motion_mixed_app35.h"
#include "game_actor_motion_r805_arrival.h"

static int r203_held_shield(const gh_enemy202_move *,const uint8_t *);
#include "game_actor_motion_r700_em0d25.h"
#include "game_actor_motion_r100_om307_getup.h"
static int registered_stage6_owner(const gh_enemy202_move *, const uint8_t *);
#include "game_actor_motion_r600_md0_attack_effect.h"
static int registered_attack_sequence(const gh_enemy202_move *s,const uint8_t **effect_record)
{
    *effect_record=NULL;
    const gh_enemy_move_actor *runtime=&s->runtime;
    const gh_enemy_entry *entry=runtime->entry;
    const gh_actor_motion *motion=runtime->motion;
    if(!entry||!motion||!motion->bound||!motion->complete||!motion->sequence_valid||
       !entry->object.view.bytes)return 0;
    const uint8_t *actor=entry->object.view.bytes;
    if (s->pending_ai_pc == 0x257948 && s->enemy && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion &&
        (gh_r603_pair_getup_row(motion) == 0xf34 || gh_r603_pair_getup_row(motion) == 0xf3c)) {
      if (!half(actor + 0x3ae))
        return 1;
      const unsigned row = gh_r603_pair_getup_row(motion), frame = row == 0xf34 ? 30u : 13u;
      const size_t at = motion->sequence_offset, n = motion->b.resource_bytes;
      if (at > n || n - at < 32 || memcmp(motion->b.resource + at, "SEQ\0", 4))
        return 0;
      const uint8_t *seq = motion->b.resource + at;
      const unsigned off = half(seq + 0x14);
      if (half(seq + 0x16) != 1 || off < 32 || off > n - at || n - at - off < 12 ||
          half(actor + 0x3ae) != 1)
        return 0;
      const uint8_t *r = seq + off;
      if (word(r) != UINT32_MAX || half(r + 4) != frame || r[6] != 0x80 || r[7] != 0x58 || r[8] != 2 ||
          r[9] || r[10] != 1 || r[11] || word(actor + 0x3b0) != 0x258u ||
          word(actor + 0x3b4) != UINT32_MAX || word(actor + 0x3b8) != 0x100u)
        return 0;
      *effect_record = r;
      return 1;
    }
    if (s->pending_ai_pc == 0x213ea8 && s->enemy && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && gh_r603_chase_row(motion)) {
      if (!half(actor + 0x3ae))
        return 1;
      *effect_record = gh_effect_r701_native_sequence_record(motion->b.model, &entry->object.view, 0);
      return *effect_record != NULL;
    }
    if (s->pending_ai_pc == 0x234d30 && s->enemy && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && gh_r602_em64_grab_row(motion)) {
      if (!half(actor + 0x3ae))
        return 1;
      *effect_record = gh_r602_em64_grab_effect_record(motion);
      return *effect_record != NULL;
    }
    if (s->pending_ai_pc == 0x214298 && s->enemy && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && gh_r602_em64_turn_row(motion)) {
      if (!half(actor + 0x3ae))
        return 1;
      *effect_record = gh_r602_em64_turn_effect_record(motion);
      return *effect_record != NULL;
    }
    if (s->pending_ai_pc == 0x231ac0 && s->enemy && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && gh_r602_em64_reverse_row(motion)) {
      if (!half(actor + 0x3ae))
        return 1;
      *effect_record = gh_r602_em64_reverse_effect_record(motion);
      return *effect_record != NULL;
    }
    if (s->pending_ai_pc == 0x22d938 && s->enemy && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && gh_r603_pair3d_row(motion)) {
      const size_t at = motion->sequence_offset, n = motion->b.resource_bytes;
      return at <= n && n - at >= 32 && !memcmp(motion->b.resource + at, "SEQ\0", 4) &&
             !half(motion->b.resource + at + 0x16) && !half(actor + 0x3ae);
    }
    if (s->pending_ai_pc == 0x21a538 && s->enemy && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && gh_r600_md0_attack_effect_row(motion)) {
      const unsigned row = gh_r600_md0_attack_effect_row(motion);
      if (row != 0x144 && row != 0x19c) {
        const size_t at = motion->sequence_offset, n = motion->b.resource_bytes;
        return at <= n && n - at >= 32 && !memcmp(motion->b.resource + at, "SEQ\0", 4) &&
               !half(motion->b.resource + at + 0x16) && !half(actor + 0x3ae);
      }
      *effect_record = half(actor + 0x3ae)
                           ? gh_effect_registered_em27_short_record(motion->b.model, &entry->object.view)
                           : gh_effect_registered_em27_short_source(motion->b.model, &entry->object.view);
      return *effect_record != NULL;
    }
    if (s->pending_ai_pc == 0x22dff0 && s->enemy && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && gh_r603_pair3e_row(motion)) {
      const unsigned row = gh_r603_pair3e_row(motion);
      const size_t at = motion->sequence_offset, n = motion->b.resource_bytes;
      if (at > n || n - at < 32)
        return 0;
      const uint8_t *seq = motion->b.resource + at;
      if (memcmp(seq, "SEQ\0", 4))
        return 0;
      if (row != 0x217c)
        return !half(seq + 0x16) && !half(actor + 0x3ae);
      const unsigned off = half(seq + 0x14);
      if (seq[0x1c] != 1 || half(seq + 0x16) != 1 || off < 32 || off > n - at || n - at - off < 12)
        return 0;
      const uint8_t *fx = seq + off;
      if (word(fx) || half(fx + 4) || fx[6] || fx[7] != 0xc8 || fx[8] != 9 || fx[9] != 0xff ||
          fx[10] != 7 || fx[11])
        return 0;
      *effect_record = fx;
      return 1;
    }
    if (s->enemy && entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
        s->pending_ai_pc == 0x21a538 && gh_r602_em64_attack_row(motion)) {
      if (!half(actor + 0x3ae))
        return 1;
      const size_t at = motion->sequence_offset, n = motion->b.resource_bytes;
      if (at > n || n - at < 32 || memcmp(motion->b.resource + at, "SEQ\0", 4))
        return 0;
      const uint8_t *seq = motion->b.resource + at;
      const unsigned off = half(seq + 0x14), count = half(seq + 0x16);
      const unsigned row = gh_r602_em64_attack_row(motion);
      const unsigned expected = row == 0x328c ? 1u : 2u;
      if (count != expected || off < 32 || off > n - at || 12u * count > n - at - off ||
          half(actor + 0x3ae) != 1)
        return 0;
      const unsigned hot = motion->sequence_offset == word(motion->b.resource + row + 8);
      for (unsigned i = 0; i < count; i++) {
        const uint8_t *r = seq + off + 12 * i;
        const unsigned index = i ? 0x21u : row == 0x328c ? 8u + hot : 10u + hot;
        if (word(r) != (i ? UINT32_MAX : 0) || half(r + 4) != (i ? 23u : 0u) || r[6] || r[7] != 0xbc ||
            r[8] != index || r[9] != 0xff || r[10] != (i ? 5 : 7) || r[11])
          return 0;
        if (half(actor + 0x3b0) == half(r + 7) && word(actor + 0x3b4) == word(r) &&
            half(actor + 0x3b8) == half(r + 9)) {
          *effect_record = r;
          return 1;
        }
      }
      return 0;
    }
    if (s->enemy && entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
        s->pending_ai_pc == 0x21a538 && gh_r500_em0e_attack_row(motion)) {
      const unsigned row = gh_r500_em0e_attack_row(motion);
      const size_t at = motion->sequence_offset, n = motion->b.resource_bytes;
      if (at > n || n - at < 32)
        return 0;
      const uint8_t *seq = motion->b.resource + at;
      if (memcmp(seq, "SEQ\0", 4))
        return 0;
      if (row != 0x6b0)
        return !half(seq + 0x16) && !half(actor + 0x3ae);
      const size_t off = half(seq + 0x14);
      if (seq[0x1c] != 1 || half(seq + 0x16) != 1 || off < 32 || off > n - at || n - at - off < 12)
        return 0;
      const uint8_t *r = seq + off;
      if (word(r) || half(r + 4) != 1 || r[6] || r[7] != 0x58 || r[8] != 0x2d || r[9] != 0xff ||
          r[10] != 3 || r[11])
        return 0;
      *effect_record = r;
      return 1;
    }
    if (s->enemy && entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
        s->pending_ai_pc == 0x2269f0 && gh_em60_ranged23_bound(motion)) {
      if (!half(actor + 0x3ae))
        return 1;
      const size_t seq = motion->sequence_offset;
      const uint8_t *r = entry->resource.bytes;
      if (entry->resource.file_extent - seq < 0x20 || half(actor + 0x3ae) != 1 ||
          half(actor + 0x3b0) != 0x03b8 || word(actor + 0x3b4) || half(actor + 0x3b8) != 0x07ff)
        return 0;
      const unsigned off = half(r + seq + 0x14), count = half(r + seq + 0x16);
      if (count != 1 || off > entry->resource.file_extent - seq ||
          12 > entry->resource.file_extent - seq - off)
        return 0;
      const uint8_t *literal = r + seq + off;
      static const uint8_t expected[12] = {0, 0, 0, 0, 0, 0, 0, 0xb8, 3, 0xff, 7, 0};
      if (memcmp(literal, expected, 12))
        return 0;
      *effect_record = literal;
      return 1;
    }
    if (s->enemy && entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
        s->pending_ai_pc == 0x21a538 && gh_r300_carrier_attack_bound(motion)) {
      const unsigned row = gh_r300_carrier_attack_row(motion);
      if (row != 0x144 && row != 0x19c)
        return !half(actor + 0x3ae);
      *effect_record = half(actor + 0x3ae)
                           ? gh_effect_registered_em27_short_record(motion->b.model, &entry->object.view)
                           : gh_effect_registered_em27_short_source(motion->b.model, &entry->object.view);
      return *effect_record != NULL;
    }

    if (s->enemy && entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
        s->pending_ai_pc == 0x21a538 && gh_r205_em1a_melee_row(motion)) {
      if (gh_r205_em1a_melee_row(motion) != 0x114c)
        return !half(actor + 0x3ae);
      const uint8_t *r = gh_r205_em1a_melee_effect_record(motion);
      if (!r || half(actor + 0x3ae) != 1 || half(actor + 0x3b0) != 0x6658 || word(actor + 0x3b4) ||
          half(actor + 0x3b8) != 0x7ff)
        return 0;
      *effect_record = r;
      return 1;
    }
    if (s->pending_ai_pc == 0x218c48 && s->substate67_stage == 9 &&
        gh_enemy_entry_model_is_r101_wave4(motion->b.model)) {
      const uint8_t *r = gh_effect_r701_native_sequence_record(motion->b.model, &entry->object.view, 0);
      if (r && !r[7] && r[8] == 1 && (r[9] == 21 || r[9] == 25)) {
        *effect_record = r;
        return 1;
      }
    }
    if (s->enemy && entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
        s->pending_ai_pc == 0x258d80 && s->substate67_stage == 9 &&
        gh_enemy_r700_wave_body_retained(s->enemy)) {
      const uint8_t *r = gh_effect_r701_native_sequence_record(motion->b.model, &entry->object.view, 0);
      if (r && !r[7] && r[8] == 1 && (r[9] == 21 || r[9] == 25)) {
        *effect_record = r;
        return 1;
      }
    }
    if (s->enemy && entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
        s->pending_ai_pc == 0x2276b0 && s->substate67_stage == 9 && gh_r700_em0d25_owner(&motion->b)) {
      const uint8_t *r = gh_effect_r701_native_sequence_record(motion->b.model, &entry->object.view, 0);
      if (r && r[7] == 0x58 && r[8] == 0x97) {
        *effect_record = r;
        return 1;
      }
    }
    if (s->enemy && entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
        (s->pending_ai_pc == 0x21a538 || s->pending_ai_pc == 0x213ea8 ||
         (s->pending_ai_pc == 0x22a3f8 && s->substate67_stage == 9 &&
          (entry->b.work->room == 0x700 || entry->b.work->room == 0x701) &&
          entry->request.dependency_kind == 0x226 && half(actor + 0x2f4) == 0x3200 &&
          (actor[0x2f6] == 3 || actor[0x2f6] == 4)) ||
         (s->pending_ai_pc == 0x234d30 && s->substate67_stage == 9 &&
          gh_r700_wave_walk_binding(&motion->b)) ||
         (s->pending_ai_pc == 0x2367c0 && gh_em0f_hold4f_binding(&motion->b)) ||
         (s->pending_ai_pc == 0x214de0 && s->substate67_stage == 9 &&
          ((entry->b.work->room == 0x803 && r203_held_shield(s, entry->object.view.bytes)) ||
           ((entry->b.work->room == 0x702 &&
             (gh_r702_em25_binding(&motion->b) || gh_r702_em24_binding(&motion->b))) ||
            gh_r605_em11_binding(&motion->b) ||
            gh_r201_solo_unarmed_resource(&motion->b) ||
            (gh_r700_wave_walk_binding(&motion->b) &&
             (entry->request.dependency_kind == 0x20f || entry->request.dependency_kind == 0x226))))))) {
      const uint8_t *r = gh_effect_r701_native_sequence_record(motion->b.model, &entry->object.view, 0);
      if (r) {
        *effect_record = r;
        return 1;
      }
    }
    /*R701 EM16 uses its original MD4 melee SEQs. Most rows have no
     * particle records;6D0 has exactly one BA (normal) or BB (rank5).
     * Validate the actual native C1 and authored record, then let the
     * ordinary14FB48 queue and EST factory execute it. */
    if (s->enemy && s->pending_ai_pc == 0x21a538 && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && gh_r701_melee_resource(&motion->b, 0x216) &&
        gh_r701_melee_parameters(&motion->b, motion->motion.offset, motion->sequence_offset,
                                 motion->start_frame_bits, motion->blend_frames, motion->flags) &&
        gh_actor_motion_matches_enemy_call(entry, motion, 2, 1, 0) && !s->enemy->timers.held &&
        !s->enemy->timers.loose && !s->enemy->timers.room_weapon_handle &&
        !s->enemy->timers.room_weapon_stage && !word(actor + 0x6ec) && !word(actor + 0x6f0)) {
      const size_t seq = motion->sequence_offset, extent = entry->resource.file_extent;
      const uint8_t *r = entry->resource.bytes;
      if (seq > extent || extent - seq < 0x20 || memcmp(r + seq, "SEQ\0", 4) || r[seq + 0x1c] != 1)
        return 0;
      const uint8_t *header = r + seq;
      if (!half(header + 0x16))
        return !half(actor + 0x3ae);
      const unsigned hot = seq == word(r + 0x6d8);
      const size_t off = half(header + 0x14);
      if (motion->motion.offset != word(r + 0x6d0) || (seq != word(r + 0x6d4) && !hot) ||
          half(header + 0x16) != 1 || off > extent - seq || extent - seq - off < 12 ||
          half(actor + 0x3ae) > 1)
        return 0;
      const uint8_t *record = header + off;
      if (word(record) || half(record + 4) != hot || record[6] || record[7] != 0x58 ||
          record[8] != (hot ? 0xbb : 0xba) || record[9] != 0xff || record[10] != 7 || record[11])
        return 0;
      *effect_record = record;
      return 1;
    }
    /*244CF8 appearance17 phase3 issues EM26 D78/D7C with mix0.
     *Its own SEQ2E57C0 frame0 record is CORE58:9A,mode0,partFF,flags7.
     *Only authenticate the real queued call; the EST/ESP factory still
     *has to validate and create all five original CORE particle rows. */
    if (s->enemy && s->pending_ai_pc == 0x244cf8 && s->substate67_stage == 9 && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && actor == entry->object.view.bytes &&
        gh_wave_244cf8_issued(motion, entry) && half(actor + 0x3ae) == 1) {
      const uint8_t *r = entry->resource.bytes + motion->sequence_offset;
      static const uint8_t expected[12] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0x9a, 0xff, 7, 0};
      if (!memcmp(r, "SEQ\0", 4) && half(r + 0x14) == 0x4c && half(r + 0x16) == 1 &&
          !memcmp(r + 0x4c, expected, 12) && actor[0x3b0] == 0x58 && actor[0x3b1] == 0x9a &&
          !word(actor + 0x3b4) && actor[0x3b8] == 0xff && actor[0x3b9] == 7) {
        *effect_record = r + 0x4c;
        return 1;
      }
      return 0;
    }
    if (s->enemy && s->pending_ai_pc == 0x21a538 && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && gh_r205_carrier_attack_row(motion)) {
      *effect_record = gh_effect_registered_em27_short_record(motion->b.model, &entry->object.view);
      return *effect_record != NULL || !half(actor + 0x3ae);
    }
    if (s->enemy && s->pending_ai_pc == 0x21a538 && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && gh_stage2_md0_attack_bound(motion)) {
      *effect_record = gh_effect_registered_em27_short_record(motion->b.model, &entry->object.view);
      return *effect_record != NULL || !half(actor + 0x3ae);
    }
    if (s->enemy && s->pending_ai_pc == 0x21a538 && gh_r702_plain_binding(&motion->b) &&
        entry == &s->enemy->entry && motion == &s->enemy->motion.motion && word(actor + 0x2f4) == 0x11500 &&
        gh_actor_motion_matches_enemy_call(entry, motion, 2, 1, 0) && motion->blend_frames == 10 &&
        gh_r702_native_parameters(&motion->b, motion->motion.offset, motion->sequence_offset, 0, 10,
                                  motion->flags)) {
      *effect_record = gh_effect_registered_em27_short_record(motion->b.model, &entry->object.view);
      return *effect_record != NULL || !half(actor + 0x3ae);
    }
    if (s->enemy && s->pending_ai_pc == 0x247588 && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion) {
      *effect_record = gh_r506_entry_fx_record(motion);
      return *effect_record != NULL;
    }
    if (s->enemy && s->pending_ai_pc == 0x247708 && entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && gh_actor_motion_bound_r804_entry(motion)) {
      *effect_record = gh_r804_entry_fx_record(motion);
      return *effect_record != NULL;
    }
    if(s->pending_ai_pc==0x22fae0&&s->enemy&&entry==&s->enemy->entry&&motion==&s->enemy->motion.motion&&
       gh_r804_paired_fx(motion,effect_record))return 1;
    unsigned mixed_row = 0;
    if (s->enemy && entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
        s->pending_ai_pc == 0x247320 && gh_mixed_app35_binding(&motion->b, &mixed_row) &&
        motion->b.model->motion_owner == motion &&
        motion->motion.offset == word(motion->b.resource + mixed_row) &&
        motion->sequence_offset == word(motion->b.resource + mixed_row + 4)) {
      const size_t seq = motion->sequence_offset, extent = entry->resource.file_extent;
      if (seq > extent || extent - seq < 0x20 || memcmp(entry->resource.bytes + seq, "SEQ", 4))
        return 0;
      const uint8_t *header = entry->resource.bytes + seq;
      if (mixed_row != 0x36f0)
        return !half(header + 0x16) && !half(actor + 0x3ae);
      const size_t at = half(header + 0x14);
      static const uint8_t expected[12] = {0, 0, 0, 0, 0, 0, 0, 0x9a, 2, 0xff, 7, 0};
      if (header[0x1c] != 1 || half(header + 0x16) != 1 || at > extent - seq || extent - seq - at < 12 ||
          memcmp(header + at, expected, 12))
        return 0;
      *effect_record = header + at;
      return 1;
    }

    if (s->enemy && entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
        s->pending_ai_pc == 0x21a538 && entry->b.work && entry->b.work->room == 0x607 &&
        entry->request.object_kind == 0x242 && entry->request.dependency_kind == 0x242) {
      *effect_record = gh_effect_r607_attack_record(&entry->initialize.model.model, &entry->object.view);
      return *effect_record != NULL;
    }
    if(s->enemy&&entry==&s->enemy->entry&&motion==&s->enemy->motion.motion&&
       s->pending_ai_pc==0x21a538&&motion->b.model==&entry->initialize.model.model&&
       motion->b.model->motion_owner==motion&&(gh_enemy_entry_model_is_r105_em27(motion->b.model)||
       gh_enemy_entry_model_is_r103_balcony(motion->b.model)||r103_arena_boss(entry)||
       gh_r204_far_exchange_attack_bound(motion))){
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
    /* The completed25BCC0 C1 keeps the registered EM04 MD0 bundle.
     * Preserve its kind204 when choosing the typed SEQ effect path. */
    const int balcony_counter=r101_counter&&gh_enemy_entry_model_is_r103_balcony(&entry->initialize.model.model);
    if(((unarmed_rows||default_em00||canonical_counter)?dependency!=authored:em0c?dependency!=0x20c:(dependency!=0x227&&dependency!=0x228))||resource->kind!=(balcony_counter?0x204u:(unarmed_rows||default_em00||east27||r101_short||r101_counter)?0x202u:0x201u)||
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
#include "game_actor_motion_r700_throw.h"
#include "game_actor_motion_r700_warning.h"
static int r700_warning_owner(const gh_enemy202_move *,const uint8_t *);
static int r700_warning_issued_sample(const gh_enemy202_move *,const uint8_t *);
static int registered_em0a_om307_fall(const gh_enemy202_move *,const uint8_t *);
static int r100_stamp20_om307_owner(const gh_enemy202_move *,const uint8_t *);
static int r100_stamp20_om307_reaction(const gh_enemy202_move *,const uint8_t *);

static int registered_em27_resource_owner(const gh_enemy202_move *,const uint8_t *);
static int bound_attack_pair(const gh_enemy202_move *, const uint16_t *, size_t);
static int r804_hold_flip(const gh_enemy202_move *,const uint8_t *);
static int r804_hold54_owner(const gh_enemy202_move *,const uint8_t *);
static int r804_hold56_owner(const gh_enemy202_move *,const uint8_t *);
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

/* 2147D0 mirrors the selected direction after the optional random bit.
 * A random selector is retained as 2 while its chosen pair stays bound. */
/* The same sidestep owner must survive both 2147D0 and its return
 * to 2705D8. Placement and texture exchange are checked by the caller. */
/* 439DC0[217-202] selects 234E24 for both EM17 and the first
 * EM13 placement. Keep the EM13 pool and resource identity distinct. */
static int em17_grab_binding(const gh_actor_motion_bindings *b)
{
  if (gh_r501_em17_binding(b))
    return 1;
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x506 || m->work != b->work || e->b.work != b->work ||
      !gh_enemy_mixed_matches_runtime(&e->request, 0x506, 0x217) || m != &e->initialize.model.model ||
      m->root.bytes != e->object.view.bytes || !m->root.bytes || m->root.size < 0x1978 ||
      m->part_count != 30 || !gh_enemy_entry_model_has_registered_resource(m) ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->resource_bytes != 4078464u || !e->resource.file_extent_known || e->resource.kind != 0x213 ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_handle ||
      b->borrowed_resource_pools || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return word(p + 0x564) == 0x217 && !half(p + 0x640) && !p[0x17c3] && !p[0x2f7] && positive_hp(p);
}
static int mixed_step_family(const gh_enemy202_move *s, unsigned room, unsigned dep)
{
  /*435D60[216/217-202]=2148A4, the same own66C/674 pair as
   *202/203. The rewritten R501 four retain pack217/MD0..3 ownership. */
  if(room==0x301&&dep==0x229)return gh_r301_cannon_attack_resource(&s->runtime.motion->b);
  if(room==0x501)return gh_r501_em17_binding(&s->runtime.motion->b);
  if (room==0x805 && (dep==0x20c||dep==0x24f))return gh_r805_em4f_attack_binding(&s->runtime.motion->b);
  if (room==0x701 && dep==0x226)return gh_r701_em26_resource(&s->runtime.motion->b);
  if (room == 0x701 && (dep == 0x22a || dep == 0x216 || dep == 0x224 || dep == 0x225 || dep == 0x24d))
    return gh_enemy_stage7_is_cem00_entry(&s->enemy->entry.request, room);
  if (room == 0x702)
    return (dep == 0x224 || dep == 0x225 || dep == 0x24d) && gh_r702_native_binding(&s->runtime.motion->b);
  /* 435D60 dispatches the EM13 placement by its active dependency:
   * EM17/EM13 use 66C/674, EM0E uses 84C/854. The caller verifies the
   * registered stage actor and the exact selected call at each return. */
  return ((room == 0x506 && (dep == 0x217 || dep == 0x213 || dep == 0x20e)) ||
          ((room == 0x603 || room == 0x301) && dep >= 0x270 && dep <= 0x274) || (room == 0x803 && dep == 0x22c)) &&
         gh_enemy_mixed_matches_runtime(&s->enemy->entry.request, room, dep);
}

static int mixed_sidestep_bound(const gh_enemy202_move *s, const uint8_t *p, unsigned dep)
{
  const unsigned selector = p[0x2f7], mirror = p[0x17c3] != 0;
  return ((selector == 0 || selector == 2) &&
          bound_recovery_row(s, gh_enemy_sidestep_row(dep, mirror, 0))) ||
         ((selector == 1 || selector == 2) &&
          bound_recovery_row(s, gh_enemy_sidestep_row(dep, !mirror, 0)));
}

static int bound_recovery_row(const gh_enemy202_move *s,size_t row)
{
 const gh_actor_motion *motion=s->runtime.motion;
 const gh_object_view *r=&s->runtime.entry->resource;
 return r->bytes&&row+8<=r->file_extent&&motion->bound&&motion->sequence_valid&&
    motion->motion.bytes==r->bytes&&motion->motion.offset==word(r->bytes+row)&&
    motion->sequence_offset==word(r->bytes+row+4);
}

/* The unarmed EM10 types share 235B88 with EM52, but 235444
 * checks rank before selecting the long grab. 22C uses 235BC0. */
static int r400_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return registered_r400_wake_owner(s, p) && word(p + 0x564) != 0x22c && !p[0x17c3] &&
         !gh_enemy_timers_weapon_kind(s->runtime.timers);
}
/* R803's published CEM00 MD1, original runtime22C (request21A),
 * takes235444 and the distinct235BC0 success dispatch. */
static int registered_own_motion_resource(const gh_enemy202_move *);
static int r803_em2c_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.entry || s->pending_ai_pc != 0x234d30)
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  return e == &s->enemy->entry && s->runtime.timers == &s->enemy->timers && e->b.work &&
         e->b.work->room == 0x803 && e->object.view.bytes == p && e->request.appearance == 35 &&
         p[0x1650] == 35 && p[0x17c3] == 1 && word(p + 0x564) == 0x22c &&
         gh_enemy_mixed_matches_runtime(&e->request, 0x803, 0x22c) &&
         gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) &&
         registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
         half(p + 0x640) == e->request.entry_number && !word(p + 0x6e4) && !word(p + 0x6e8) &&
         !word(p + 0x6ec) && !word(p + 0x6f0) && !gh_enemy_timers_weapon_kind(s->runtime.timers);
}
/*439E4C/439EEC ->2354E4: original225/24D always takes1494,
 * sets variant1, then43A06C/43A10C ->235B88 gives59/arg17. */
static int r702_em25_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x234d30 || !s->runtime.motion)
    return 0;
  const gh_enemy_actor *e = s->enemy;
  return s->runtime.entry == &e->entry && s->runtime.motion == &e->motion.motion &&
         s->runtime.timers == &e->timers && e->entry.object.view.bytes == p &&
         gh_stage7_em25_paired_binding(&s->runtime.motion->b) && !p[0x17c3] && positive_hp(p) &&
         registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) && !e->timers.held &&
         !e->timers.loose && !e->timers.room_weapon_handle && !e->timers.room_weapon_stage;
}
/*23547C permits the normal and rank5 SEQ for each same MOT. */
static int r200_em1a_independent_shield(const gh_enemy202_move *,const uint8_t *);
static int r200_em1a_combat_owner(const gh_enemy202_move *,const uint8_t *);
static int bound_paired_grab_row(const gh_enemy202_move *s, size_t row)
{
  const gh_actor_motion *m = s->runtime.motion;
  const gh_object_view *r = &s->runtime.entry->resource;
  return (row == 0x1460 || row == 0x1494) &&
         (registered_r302_em52_owner(&s->runtime) ||
          r400_grab_owner(s, s->runtime.entry->object.view.bytes)||
          r200_em1a_combat_owner(s,s->runtime.entry->object.view.bytes)||
          r803_em2c_grab_owner(s,s->runtime.entry->object.view.bytes)||
          (row==0x1494&&r702_em25_grab_owner(s,s->runtime.entry->object.view.bytes))) &&
         r->bytes && r->file_extent_known && r->file_extent <= r->size && row + 12 <= r->file_extent &&
         m->bound && m->sequence_valid && m->motion.bytes == r->bytes &&
         m->motion.offset == word(r->bytes + row) &&
         (m->sequence_offset == word(r->bytes + row + 4) || m->sequence_offset == word(r->bytes + row + 8));
}

static int completed_registered_motion_call(const gh_enemy202_move *,uint32_t,unsigned,uint16_t);
static int registered_motion_invocation(const gh_enemy202_move *,uint32_t,unsigned,uint16_t,int,int);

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
static int gate_md2_recovery_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_enemy_entry *e=s->runtime.entry;
 const gh_actor_motion *m=s->runtime.motion;
 return s->enemy&&e==&s->enemy->entry&&e->b.work&&r102_gate_em0a(e->b.work,p)&&
    charge_owner_00224090(e,p)&&e->request.entry_number==2&&e->request.appearance==5&&
    m==&s->enemy->motion.motion&&m->b.model==&e->initialize.model.model&&m->b.model->motion_owner==m&&
    m->b.work==e->b.work&&m->b.resource_bytes>=0xb3c&&!invalid_registered_motion_witness(s)&&
    gh_actor_motion_registered_em0a_resource(&m->b)&&gh_enemy_entry_model_has_registered_resource(m->b.model)&&
    p[0x17c3]<=1;
}

static int gate_md2_recovery(const gh_enemy202_move *s,const uint8_t *p)
{
 return gate_md2_recovery_owner(s,p)&&
    ((positive_hp(p)&&heat_category(s)==2)||(word(p+0x2f4)==0x10701&&!half(p+0x54a)&&word(p+0x17b4)==12&&
       word(p+0x17ac)<=12&&bound_recovery_row(s,p[0x17c3]?0xac4:0xabc)&&
       completed_registered_motion_call(s,0,5,2u*p[0x17c3])));
}

/* 254344 checks the trigger again while bit8 remains set. Once 17CC
 * expires this can enter 1401 late in ABC's 218 window. There was no
 * second Take: 17AC still holds the HP before the prior Give12. */
static int gate_md2_landing_flip(const gh_enemy202_move *s,const uint8_t *p)
{
 if(half(p+0x2f4)!=0x1401||!positive_hp(p)||!gate_md2_recovery_owner(s,p)||heat_category(s)<2||
    word(p+0x17b4)!=12||word(p+0x17ac)!=half(p+0x54a)+12u||
    word(p+0x17ac)>half(p+0x548)||p[0x17b8]!=1)return 0;
 if(p[0x2f6])return p[0x2f6]==1&&!p[0x2f7]; /* caller verifies the issued flip */
 const float cooldown=number(word(p+0x54c)),timer=number(word(p+0x17cc));
 return half(p+0x3ac)==0x218&&!word(p+0x5f0)&&cooldown>0&&cooldown<=5&&
    isfinite(timer)&&timer<=0;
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
static int arena_md2_fall_flip(const gh_enemy202_move *s,const uint8_t *p,int gate_landing)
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
 const int street=e->b.work->room==0x105&&heat_category(s)==2&&completed_fall_sample(m,p);
 if(p[0x17b8]!=1||(prior_flags&&(prior_flags!=2||(!street&&!north&&!gate_landing&&!gate_md2_recovery(s,p))))||
    !bound_recovery_row(s,prior_flags?0xac4:0xabc)||
    !completed_registered_motion_call(s,0,5,prior_flags)||
    m->b.borrowed_resource_owner||m->b.borrowed_resource_entry||m->b.borrowed_resource_handle||
    m->b.borrowed_resource_pools||m->b.borrowed_resource_snapshot_known)return 0;
 if(power==24){
    /* 20A4CC doubles the retained power. Only active Heat doubles
     * the HP debit again. ABC can outlive Heat, so use the recorded loss. */
    return (((e->b.work->room==0x105||e->b.work->room==0x103)&&
         (prior==hp+power||prior==hp+2*power))||
        (north&&!e->b.init->heat[0x10]&&prior==hp+power))&&
        prior<=half(p+0x548)&&
        !word(p+0x5f0)&&heat_category(s)>=2&&(flags==0x20c||flags==0x208)&&completed_fall_sample(m,p);
 }
 if(power!=12)return 0;
 if(flags==0x218)return prior==hp||gate_landing;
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
 const int landing=!placed&&gate_md2_landing_flip(s,p);
 const int gate=landing||(!placed&&gate_md2_recovery(s,p));
 if(!placed&&!gate&&!arena_md2_recovery_actor(s,p,0xb3c))return 0;
 if(!tail){
  if(half(p+0x2f4)!=0x1401||p[0x2f6]>1||p[0x2f7])return 0;
  if(!p[0x2f6]&&gate){
     if(half(p+0x3ac)==0x218&&!landing)
        return gate_md2_retake(s,p,0x218,0)&&arena_md2_fall_flip(s,p,0);
     return word(p+0x17ac)<=half(p+0x548)&&completed_fall_sample(m,p)&&arena_md2_fall_flip(s,p,landing);
  }
  if(!p[0x2f6]&&carrier)
     return placed&&word(p+0x17ac)==half(p+0x54a)&&word(p+0x17b4)==12&&
        gh_enemy_md2_grounded_getup(s->enemy,heat_category(s));
  if(!p[0x2f6]&&placed&&e->b.work->room==0x101)
     return word(p+0x17ac)<=half(p+0x548)&&completed_fall_sample(m,p)&&arena_md2_fall_flip(s,p,0);
  if(!p[0x2f6])return arena_md2_fall_flip(s,p,0)||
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
  /* Original254450 A70/A78 feeds terrain pitch and its literal FX queue
  * through the last sample, even after274FE8/2705D8 selects a successor. */
  if (s->enemy && s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      s->runtime.entry->object.view.bytes == p && s->dispatch_pc == 0x24c0f0 &&
      s->pending_ai_pc == 0x254450 && gh_r103_jump_air_landing_tail(s->runtime.motion))
    return 1;
  if (!registered_em0a_recovery_owner(s, p) || s->dispatch_pc != 0x24c0f0)
    return 0;
  if (s->pending_ai_pc == 0x254450)
    return bound_recovery_row(s, 0xa70);
  if (s->pending_ai_pc == 0x257948)
    for (size_t row = 0xb04; row <= 0xb14; row += 8)
      if (bound_recovery_row(s, row))
        return 1;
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
    if (!s->enemy || entry != &s->enemy->entry || motion != &s->enemy->motion.motion ||
        !r100_stamp19_om307_reaction(entry, p) || !entry->published)
      return 0;
    /* 255EB0 also passes the living actor into 254450. Require its
     * actual Give53 debit and keep the zero-HP death branch separate. */
    if (half(p + 0x54a) &&
        (s->dispatch_pc != 0x24c0f0 || s->pending_ai_pc != 0x254450 ||
         !gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model) ||
         word(p + 0x17ac) != half(p + 0x54a) + 10u || word(p + 0x17ac) > half(p + 0x548)))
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

/* The terminal5C0 landing hands the same paid Give53 receipt to0D/14.
 * Keep the completed own C1 across the chooser's same-frame state change. */
static int r100_om307_getup_resource(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r100_om307_getup_binding(&s->runtime.motion->b) ||
      invalid_registered_motion_witness(s) || !registered_own_motion_resource(s))
    return 0;
  const gh_enemy_timers *t = s->runtime.timers;
  return !t->held && !t->loose && !t->room_weapon_handle && !t->room_weapon_factory &&
         !t->room_weapon_stage && !t->room_weapon_drop_stage;
}
static int r100_om307_getup_call(const gh_enemy202_move *s, const uint8_t *p, int flip)
{
  if (!r100_om307_getup_resource(s, p) || s->dispatch_pc != 0x24c0f0 ||
      !completed_registered_motion_call(s, 0, flip ? 3 : 10, 2u * p[0x17c3]))
    return 0;
  const uint32_t pending = flip ? 0x259a88u : 0x257948u;
  if (s->pending_ai_pc != pending) {
    /* A new Move reconstructs 24C0F0 from the packed state. Its native
   * phase-one C1 survives, while this frame's pending_ai_pc starts at zero.
   * Keep same-call tails after the chooser under the explicit pending PC. */
    if (s->pending_ai_pc || half(p + 0x2f4) != (flip ? 0x1401u : 0x0d01u) || p[0x2f6] != 1 || p[0x2f7])
      return 0;
  }
  if (flip)
    return bound_recovery_row(s, 0x618) || bound_recovery_row(s, 0x620);
  if (word(p + 0x564) == 0x203)
    return bound_recovery_row(s, 0x7a4) || bound_recovery_row(s, 0x7ac);
  return bound_recovery_row(s, 0x358) || bound_recovery_row(s, 0x360) || bound_recovery_row(s, 0x368);
}
static int r100_om307_getup_owner(const gh_enemy202_move *s, const uint8_t *p, int flip)
{
  if (!r100_om307_getup_resource(s, p) || s->dispatch_pc != 0x24c0f0)
    return 0;
  const unsigned pending = flip ? 0x259a88u : 0x257948u;
  if (s->pending_ai_pc && s->pending_ai_pc != pending)
    return 0;
  if (r100_om307_getup_call(s, p, flip))
    return 1;
  if (half(p + 0x2f4) != (flip ? 0x1401u : 0xd01u) || p[0x2f6] || p[0x2f7])
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    if (s->pending_ai_pc != pending || s->state1_phase != 6)
      return 0;
    const unsigned row = gh_r100_om307_getup_row(&s->runtime.motion->b);
    return row && gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row,
                                                             row + 4, 0, flip ? 3 : 10, 2u * p[0x17c3], 1);
  }
  const gh_actor_motion *m = s->runtime.motion;
  return p[0x436] && m->motion.frames == 29 && m->sequence_time == 28.0f &&
         word(p + 0x430) == bits(28.0f) && completed_interval_sample(m, p, 2) &&
         completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) && bound_recovery_row(s, 0x5c0);
}

static int r100_om307_landing_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->dispatch_pc==0x24c0f0&&s->pending_ai_pc==0x254450&&r100_om307_md1_owner(s,p);
}

static int r100_om307_knockdown_death_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->dispatch_pc==0x25e600&&s->pending_ai_pc==0x25ed00&&
        half(p+0x2f4)==0x0102&&p[0x2f6]<=1&&!p[0x2f7]&&!half(p+0x54a)&&r100_om307_md1_owner(s,p);
}

/* The original 254450 motion may still own its last part-zero effect
 * after 274FE8 has selected a new mode. Check that invocation directly. */
/* 254EC8 changes MD before the terminal 5C0 sample reaches 26EB20. */
static int r200_em02_catapult_landing(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (s->dispatch_pc != 0x24c0f0 || !s->enemy || m != &s->enemy->motion.motion ||
      s->runtime.entry != &s->enemy->entry || !gh_r200_square_resource(&m->b) || word(p + 0x17b4) != 20 ||
      word(p + 0x17ac) != (uint32_t)half(p + 0x54a) + 20u)
    return 0;
  if (s->pending_ai_pc == 0x257948)
    return (word(p + 0x2f4) == 0x10d01u || p[0x436]) && positive_hp(p) &&
           completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
           (bound_recovery_row(s, 0x360) || bound_recovery_row(s, 0x358) || bound_recovery_row(s, 0x368));
  if (s->pending_ai_pc != 0x254450 || !completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]))
    return 0;
  const uint32_t mode = word(p + 0x2f4);
  if (mode == 0x02050801u)
    return bound_recovery_row(s, 0x5c8);
  return (mode == 0x02030801u || (p[0x436] && positive_hp(p) && (mode == 0xd01u || mode == 0x1401u))) &&
         bound_recovery_row(s, 0x5c0);
}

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
  /* The MD0 and MD1 counters share 5C0. After 274FE8 selects a
     * new mode, 26EB20 still sees the final sample in this Move. */
  const int md0 =
      s->dispatch_pc == 0x24c0f0 && s->pending_ai_pc == 0x254450 && r100_stamp20_om307_owner(s, p) &&
      (word(p + 0x2f4) == 0x30801u ||
       (p[0x436] && positive_hp(p) && (word(p + 0x2f4) == 0x1401u || word(p + 0x2f4) == 0xd01u))) &&
      completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]);
  if (!md0 && !r100_om307_landing_owner(s, p))
    return 0;
  const gh_object_view *resource = &s->runtime.entry->resource;
  const gh_actor_motion *motion = s->runtime.motion;
  return motion->bound && motion->complete && motion->sequence_valid &&
         motion->motion.bytes == resource->bytes && motion->motion.size == resource->file_extent &&
         motion->motion.offset == word(resource->bytes + 0x5c0) &&
         motion->sequence_offset == word(resource->bytes + 0x5c4);
}

static int r100_om307_fall_root_effect(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_actor_motion *motion=s->runtime.motion;
    const int registered=registered_em0a_om307_fall(s,p);
    const size_t row=registered?0xb54:0x630;
    if(!s->enemy||entry!=&s->enemy->entry||motion!=&s->enemy->motion.motion||
       s->pending_ai_pc!=0x255eb0||s->state1_phase!=18||s->substate67_stage!=9||
       (!registered&&!r100_stamp19_om307_reaction(entry,p)&&!r100_stamp20_om307_reaction(s,p))||word(p+0x2f4)!=0x00030a01u||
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
static int registered_late19_wall(const gh_enemy202_move *,const uint8_t *);
static int registered_r102_wall_motion(const gh_enemy202_move *,const uint8_t *);
static int registered_r702_take19_wall(const gh_enemy202_move *,const uint8_t *);
static int registered_r104_wall_motion(const gh_enemy202_move *,const uint8_t *);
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
        if (registered_r102_wall_motion(s, p) || registered_r702_take19_wall(s, p) ||
            registered_late19_wall(s, p) || registered_arena_wall_motion(s, p) || street_md2_wall(s, p) ||
            registered_r104_wall_motion(s, p) ||
            (registered_arena_boss_owner(s, p) && gh_actor_motion_bound_twin_wall(m))) {
          if (!recoil_ground_sample(s))
            return NULL;
        } else if (!s->wait_resource.owner || !registered_north_wall_motion(s, p))
          return NULL;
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

/* Actual D68's only EST record is 58:02, explicit part0, mode-1. */
static int registered_r303_partner_landing(const gh_enemy202_move *s,const uint8_t *p)
{
 if(s->pending_ai_pc!=0x241eb0||!registered_r303_partner_owner(&s->runtime)||
    half(p+0x2f4)!=0x7b00||(p[0x2f6]!=3&&p[0x2f6]!=4)||p[0x2f7]||
    !bound_recovery_row(s,0xd68)||!registered_motion_invocation(s,0,3,2u*p[0x17c3],1,0))return 0;
 const gh_actor_motion *m=s->runtime.motion;const uint8_t *r=m->b.resource;
 const size_t seq=m->sequence_offset,extent=m->b.resource_bytes;
 if(seq>extent||extent-seq<0x20||memcmp(r+seq,"SEQ",4)||r[seq+0x1c]!=1||half(r+seq+0x16)!=1)return 0;
 const size_t offset=half(r+seq+0x14);
 if(offset>extent-seq||extent-seq-offset<12)return 0;
 const uint8_t *record=r+seq+offset;
 return word(record)==UINT32_MAX&&!half(record+4)&&!record[6]&&record[7]==0x58&&
   record[8]==2&&!record[9]&&record[10]==1&&!record[11];
}

static int jump_landing_root(const gh_enemy202_move *,const uint8_t *);

#include "game_effect_r406_attack.h"
#include "game_enemy_move_r704_attack.inc"
#include "game_enemy_move_r406_attack.inc"
#include "game_enemy_move_late_part.inc"
#include "game_effect_r801_a9.h"
#include "game_enemy_move_r801_a9fx.inc"
#include "game_enemy_move_r801_a45_effect.inc"
#include "game_enemy_move_em60_charge1a_effect.inc"
#include "game_enemy_move_r801_projectile.inc"
#include "game_enemy_move_r801_a6_projectile.inc"

#include "game_actor_motion_late19_recoil.h"
#include "game_actor_motion_late19_death.h"
static gh_actor_motion_status ground_sequence_0014fb48(gh_enemy202_move *,const uint8_t *);
#include "game_enemy_em60_sequence_fx.h"
gh_actor_motion_status gh_enemy_sequence_effects_0014fb48(gh_enemy202_move *s)
{
    if(!s||!s->runtime.entry||!s->runtime.entry->object.view.bytes||
       s->runtime.entry->object.view.size<0x1898||!s->runtime.entry->b.work||
       !s->runtime.entry->b.init||!s->runtime.entry->b.pools||!s->runtime.motion)
        return GH_ACTOR_MOTION_ARGUMENT;
    s->frontier=0;
    uint8_t *p=s->runtime.entry->object.view.bytes;
    if (s->pending_ai_pc==0x2508d8&&half(p+0x3ae)&&gh_late19_bound_wall_tail(s->runtime.motion)&&
        gh_enemy_late_boss_19_retained(s->enemy,s->player))return ground_sequence_0014fb48(s,p);
    if (s->pending_ai_pc == 0x24f638 && half(p + 0x3ae) &&
        ((p[0x2f6] == 3 && gh_late19_bound_recoil(s->runtime.motion)) ||
         gh_late19_bound_landing_tail(s->runtime.motion)) &&
        gh_enemy_late_boss_19_retained(s->enemy, s->player))
      return ground_sequence_0014fb48(s, p);
    if(s->pending_ai_pc==0x2508d8&&half(p+0x3ae)&&p[0x3b1]==2&&(gh_r702_19_bound_wall(s->runtime.motion)||gh_r702_19_wall_tail(s->runtime.motion))&&
       gh_enemy_late_boss_19_retained(s->enemy,s->player))return ground_sequence_0014fb48(s,p);
    if(s->pending_ai_pc==0x24f638&&half(p+0x3ae)&&
       ((p[0x2f6]==3&&gh_r702_19_bound_recoil(s->runtime.motion))||gh_r702_19_landing_tail(s->runtime.motion))&&
       gh_enemy_late_boss_19_retained(s->enemy,s->player))return ground_sequence_0014fb48(s,p);
    if(em60_charge1a_effect_record(s->runtime.motion->b.model))return advance_em60_charge1a_effect(s);
    if(r801_a45_effect_record(s->runtime.motion->b.model))return advance_r801_a45_effect(s);
    if(gh_r801_a9_record(s->runtime.motion->b.model))return advance_r801_a9_effect(s);
    if(gh_r704_effect_record(s->runtime.motion->b.model))return advance_r704_attack_effect(s);
    if(gh_r406_attack_record(s->runtime.motion->b.model))return advance_r406_attack_effect(s);
    if(s->dispatch_pc==0x25e600&&gh_late_bound_death(s->runtime.motion)&&!half(p+0x3ae))return GH_ACTOR_MOTION_OK;
    if(gh_late_boss_part_motion(s->runtime.motion->b.model)&&half(p+0x3ae))
        return advance_late_boss_part_effect(s);
    if(s->pending_ai_pc==0x25bcc0&&invalid_registered_motion_witness(s))
        return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    const uint32_t dependency=word(p+0x564);
    const int devil =
        s->pending_ai_pc == 0x212c08 &&
        (dependency == 0x220 || (!s->enemy && (dependency == 0x221 || dependency == 0x222) &&
                                 s->runtime.entry->b.work && s->runtime.entry->b.work->room == 0x200 &&
                                 gh_enemy_entry_has_registered_transform_resource(s->runtime.entry)));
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
    const uint8_t *r202_melee_record=(s->pending_ai_pc==0x21a538||s->pending_ai_pc==0x21fd50||
        s->pending_ai_pc==0x226450||s->pending_ai_pc==0x2266f0||s->pending_ai_pc==0x2269f0)?
        gh_effect_registered_r202_melee_record(s->runtime.motion->b.model,&s->runtime.entry->object.view):NULL;
    const uint8_t *r202_run_record=s->pending_ai_pc==0x215d40?
        gh_effect_registered_r202_run_record(s->runtime.motion->b.model,&s->runtime.entry->object.view):NULL;
    const int em03_approach=r202_run_record||(s->pending_ai_pc==0x215d40&&p[0x2f6]==3&&p[0x2f7]<=1&&
        gh_enemy203_is_r104_entry(&s->runtime.entry->request,s->runtime.entry->b.work->room));
    const int r104_melee=((s->pending_ai_pc==0x21a538&&p[0x2f5]==0x15)||
        (s->pending_ai_pc==0x226450&&p[0x2f5]==0x21)||
        (s->pending_ai_pc==0x232500&&p[0x2f5]==0x45))&&p[0x2f6]==1&&!p[0x2f7]&&
        gh_enemy203_is_r104_entry(&s->runtime.entry->request,s->runtime.entry->b.work->room);
    const int em03_combo=s->pending_ai_pc==0x21fd50&&p[0x2f5]==0x16&&p[0x2f6]==1&&!p[0x2f7]&&
        gh_enemy203_is_r104_entry(&s->runtime.entry->request,s->runtime.entry->b.work->room);
    const int street_ranged=s->pending_ai_pc==0x2269f0&&dependency==0x221&&
        s->runtime.entry->request.dependency_kind==dependency&&s->runtime.entry->transform_owner;
    const int devil_ranged=s->pending_ai_pc==0x2269f0&&(dependency==0x220||street_ranged)&&p[0x2f7]==2;
    const uint8_t *r302_signal_fx=s->pending_ai_pc==0x2464e0?gh_r302_signal8f_effect_record(s->runtime.motion):NULL;
    const int street_melee=s->pending_ai_pc==0x21a538&&dependency==0x221&&
        s->runtime.entry->request.dependency_kind==dependency&&registered_devil_attack_motion(s);
    const int devil222_far=s->pending_ai_pc==0x21a538&&dependency==0x222&&
        gh_r301_devil222_attack_row(s->runtime.motion)==0x1c44;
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
    /*EM1E MD4/EM76 MD1 retain the original20D MD2 directory.
     *Reuse its registered owner plus exact issued MOT/SEQ record, not
     *20A's species tag or a per-Move selector scratch which can reset.
     *The same model-aware path owns normal20 and Heat22/24/26 below. */
    const int native_md2_timed =
        s->pending_ai_pc == 0x21a538 && (gh_r702_md2_binding(&s->runtime.motion->b)||
          gh_r300_245_attack_bound(s->runtime.motion)) &&
        gh_effect_registered_em0a_timed_record(&s->runtime.entry->initialize.model.model,
                                               &s->runtime.entry->object.view);
    const int timed_strike =
        native_md2_timed ||
        (s->pending_ai_pc == 0x21a538 && dependency == 0x20a &&
         (s->reaction_resource_offset == 0x8e4 ||
          (upper && (s->reaction_resource_offset == 0x8cc ||
                     gh_effect_registered_em0a_timed_record(&s->runtime.entry->initialize.model.model,
                                                            &s->runtime.entry->object.view)))));
    const int em0a=west_em0a||r102_em0a||arena_em0a||md2_record||timed_strike;
    /* EM76/20F's D10 approach SEQ starts with the same 58:5D record
     * as the early EM0F route. Its exact owner and D10 pair are distinct. */
    const int r700_trail =
        s->pending_ai_pc == 0x213710 && dependency == 0x20f && work->room == 0x700 &&
        (word(p + 0x2f4) == 0x10600 ||
         /* The original post-sample choice can also commit idle
          * before the D10 frame-zero attachment is consumed. */
         ((word(p + 0x2f4) == 0x1500 || !word(p+0x2f4) ||
           /* 262AA8 may select the evasive turn after the D10 sample. */
           word(p + 0x2f4) == 0x6c00) && s->substate67_stage == 9)) &&
        p[0x17c3] <= 1 && s->enemy &&
        s->runtime.motion == &s->enemy->motion.motion && gh_r700_wave_walk_binding(&s->runtime.motion->b) &&
        registered_motion_invocation(s, 0, 10, 2u * p[0x17c3], 1, 1) && bound_recovery_row(s, 0xd10) &&
        half(p + 0x3ae) == 1 && half(p + 0x3b0) == 0x5d58 && !word(p + 0x3b4) && half(p + 0x3b8) == 0x5ff;
    /*436AE0[20F-202] owns D10's single frame-zero58:5D.
     * Both 2193B4 and 213710 release the earlier SEQ before binding D10.
     * Its final turn/idle store can precede this same Move's SEQ tail. */
    const int r700_warning_trail =
        s->pending_ai_pc == 0x218c48 && dependency == 0x20f && work->room == 0x700 &&
        word(p + 0x16c4) == 7 && s->enemy && s->runtime.entry == &s->enemy->entry &&
        s->runtime.motion == &s->enemy->motion.motion &&
        gh_r700_em0f_throw_binding(&s->runtime.motion->b) &&
        completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0xd10) &&
        half(p + 0x3ae) == 1 && half(p + 0x3b0) == 0x5d58 && !word(p + 0x3b4) && half(p + 0x3b8) == 0x5ff &&
        /*Mode7 resumes with variant0 after its alignment turn.
       *Looping D10 samples its frame-zero record again normally.*/
        (((half(p + 0x2f4) == 0x1300u && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
          word(p + 0x2f4) == 0x1000800u) ||
         (!word(p + 0x2f4) && !word(p + 0x16c0) && (word(p + 0x16d4) & 1u)));
    const int r201_solo_trail =
        (s->pending_ai_pc == 0x218c48 || s->pending_ai_pc == 0x213710) && dependency == 0x20f && s->enemy &&
        s->runtime.motion == &s->enemy->motion.motion && gh_r201_solo_resource(&s->runtime.motion->b) &&
        registered_stage6_owner(s, p) && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
        bound_recovery_row(s, 0xd10) && half(p + 0x3ae) == 1 && half(p + 0x3b0) == 0x5d58 &&
        !word(p + 0x3b4) && half(p + 0x3b8) == 0x5ff;
    const int route =
        r201_solo_trail || r700_warning_trail || r700_trail ||
        ((s->pending_ai_pc == 0x218c48 || s->pending_ai_pc == 0x21a218) && r102_route_runner(work, p)) ||
        (s->enemy && r101_arena_em0f(s->enemy) &&
         (s->pending_ai_pc == 0x213710 ||
          (s->pending_ai_pc == 0x218c48 && word(p + 0x16c4) == 7 &&
           ((p[0x2f6] == 1 && p[0x2f7] <= 1) || (half(p + 0x2f4) == 0x0800 && !p[0x2f6] && p[0x2f7] == 1) ||
            (!word(p + 0x2f4) && !word(p + 0x16c0) && (word(p + 0x16d4) & 1u) && half(p + 0x3ae) == 1 &&
             half(p + 0x3b0) == 0x5d58 && !word(p + 0x3b4) && half(p + 0x3b8) == 0x5ff && p[0x17c3] <= 1 &&
             !invalid_registered_motion_witness(s) && bound_recovery_row(s, 0xd10) &&
 registered_motion_invocation(s, 0, 10, 2u * p[0x17c3], 1, work->room==0x101))))));
    const int wave4_short=s->pending_ai_pc==0x21a538&&s->reaction_resource_offset==0x144&&
        r101_arena_em27(work,p)&&p[0x2f6]==1&&!p[0x2f7];
    const int em0f_strike=s->pending_ai_pc==0x21a538&&s->enemy&&r101_arena_em0f(s->enemy)&&
        p[0x2f6]==1&&!p[0x2f7];
    const int lunge=s->pending_ai_pc==0x239b88&&s->enemy&&r101_arena_em0f(s->enemy)&&
        p[0x2f6]==3&&!p[0x2f7];
    const int balcony_landing=s->pending_ai_pc==0x240fa0&&s->enemy&&
        r103_balcony_actor(s->runtime.entry,p)&&word(p+0x2f4)==0x37600&&
        bound_recovery_row(s,0x10c);
    const int landing = s->pending_ai_pc == 0x240548 && s->enemy &&
                        ((r600_mount_passenger(s->enemy) && word(p + 0x2f4) == 0x37500u &&
                          completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) &&
                          bound_recovery_row(s, word(p + 0x564) == 0x21a ? 0x1114 : 0x10c)) ||
                         r102_mount_passenger(s->enemy) || r101_arena_airborne(s->enemy) ||
                         r102_area11_obstacle(work, p) || r103_arena_jumper(s->runtime.entry) ||
                         r103_arena_em0a(s->runtime.entry) || r103_arena_boss(s->runtime.entry));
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
    /* The native MD4 row114C owns this same CORE58:66 trail.
     * Authenticate its actual normal/high C1 before consuming the queue. */
    const uint8_t *r600_md4_fx = NULL;
    if (s->pending_ai_pc == 0x21a538 && word(p + 0x2f4) == 0x11500u &&
        (word(p + 0x564) == 0x22c || word(p + 0x564) == 0x21a) &&
        s->reaction_resource_offset == 0x114c && r600_reinforcement_owner(s, p) &&
        gh_r600_reinforcement_binding(&s->runtime.motion->b) && bound_recovery_row(s, 0x114c) &&
        gh_actor_motion_matches_enemy_call(s->runtime.entry, s->runtime.motion, 2, 1, 0) &&
        s->runtime.motion->blend_frames == 10 && !s->runtime.motion->flags) {
      const gh_actor_motion *clip = s->runtime.motion;
      const size_t seq = clip->sequence_offset, size = clip->b.resource_bytes;
      if (seq > size || size - seq < 0x20 || memcmp(clip->b.resource + seq, "SEQ\0", 4))
        return stop(s, 0x14fb48, GH_ACTOR_MOTION_BOUNDS);
      const uint8_t *header = clip->b.resource + seq;
      const unsigned offset = half(header + 0x14);
      static const uint8_t original[12] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0x66, 0xff, 7, 0};
      if (header[0x1c] != 1 || half(header + 0x16) != 1 || offset < 0x20 || offset > size - seq ||
          size - seq - offset < 12 || memcmp(header + offset, original, 12))
        return stop(s, 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
      r600_md4_fx = header + offset;
    }
    const uint8_t *r300_md3_fx=s->pending_ai_pc==0x21a538?
      gh_r300_md3_attack_effect_record(s->runtime.motion):NULL;
    const int em1a_trail =
        r300_md3_fx || r600_md4_fx ||
        (s->pending_ai_pc == 0x21a538 && word(p + 0x2f4) == 0x00011500u &&
         ((work->room == 0x200 && dependency == 0x21a &&
           gh_r200_em1a_group_resource(&s->runtime.motion->b) && s->runtime.entry == &s->enemy->entry &&
           s->runtime.motion == &s->enemy->motion.motion && s->reaction_resource_offset == 0x114c &&
           bound_recovery_row(s, 0x114c) && s->runtime.motion->motion.frames == 51 &&
           completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3])) ||
          (work->room == 0x400 && r400_strike_pair(s, p) && bound_recovery_row(s, 0x114c)) ||
          (work->room == 0x803 && word(p + 0x564) == 0x22c && s->reaction_resource_offset == 0x114c &&
           s->runtime.entry && gh_enemy_mixed_matches_runtime(&s->runtime.entry->request, 0x803, 0x22c) &&
           bound_recovery_row(s, 0x114c) && s->runtime.motion->original_call.flags == 2)));
    const int side_evade=s->pending_ai_pc==0x214de0&&s->enemy&&r101_arena_em0f(s->enemy)&&
        p[0x2f6]==1&&p[0x2f7]==1;
    /* 213EA8 runs EM0F on D08/D0C. The chase SEQ emits the same
 * 58:02 root dust as the dodge, with selector 0 and flags 1. */
    const int em0f_chase_dust =
        s->pending_ai_pc == 0x213ea8 && work->room == 0x101 && s->enemy &&
        s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
        r101_arena_em0f(s->enemy) && dependency == 0x20f && half(p + 0x2f4) == 0x700 &&
 p[0x2f6] == 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 &&
        !word(p + 0x6ec) && positive_hp(p) && half(p + 0x3ae) == 1 && registered_own_motion_resource(s) &&
        !invalid_registered_motion_witness(s) &&
        completed_registered_motion_call(s, 0, 10, p[0x17c3] ? 2u : 0u) &&
        bound_recovery_row(s, gh_enemy_chase_motion_row_00213ea8(dependency));
    const int em0f_grab_dust =
        s->pending_ai_pc == 0x234d30 && s->enemy && r101_arena_em0f(s->enemy) && p[0x2f6] == 1 && !p[0x2f7];
    const unsigned r200_stamp=half(p+0x640);
    const int r200_em00_trail =
        dependency == 0x200 && !p[0x1650] &&
        (r200_stamp == 2 || (gh_r200_creep05_resource(&s->runtime.motion->b) &&
                             completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
                             bound_recovery_row(s, 0x144) && s->runtime.motion->motion.frames == 43));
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
    const int r701_sequence=registered_sequence&&gh_effect_r701_native_sequence_record(s->runtime.motion->b.model,&s->runtime.entry->object.view,0)!=NULL;
    const int r602_turn_foot = registered_sequence &&
                               ((s->pending_ai_pc == 0x214298 && gh_r602_em64_turn_effect_record(s->runtime.motion)) ||
                                (s->pending_ai_pc == 0x234d30 && gh_r602_em64_grab_effect_record(s->runtime.motion))) &&
                               registered_sequence_record && registered_sequence_record[7] == 0xbc &&
                               registered_sequence_record[8] == 1 &&
                               (registered_sequence_record[9] == 25 || registered_sequence_record[9] == 35);
    const int wave_body_foot =
        r602_turn_foot || (registered_sequence &&
                           ((s->pending_ai_pc == 0x258d80 && gh_enemy_r700_wave_body_retained(s->enemy)) ||
                            (s->pending_ai_pc == 0x218c48 &&
                             gh_enemy_entry_model_is_r101_wave4(s->runtime.motion->b.model))) &&
                           registered_sequence_record && !registered_sequence_record[7] &&
                           registered_sequence_record[8] == 1 &&
                           (registered_sequence_record[9] == 21 || registered_sequence_record[9] == 25));
    const int om307_fall_root=r100_om307_fall_root_effect(s,p);
    const uint8_t *r203_evade_record =
        (s->pending_ai_pc == 0x23b968 || s->pending_ai_pc == 0x23c620 || s->pending_ai_pc == 0x225e30 ||
         s->pending_ai_pc == 0x224a28 || s->pending_ai_pc == 0x216760 || s->pending_ai_pc == 0x2289b8 ||
         s->pending_ai_pc == 0x2284c8 || s->pending_ai_pc == 0x229268 ||
         s->pending_ai_pc == 0x2282b8 || s->pending_ai_pc == 0x217560 || s->pending_ai_pc == 0x21a538 ||
         s->pending_ai_pc == 0x233dd8 || s->pending_ai_pc == 0x214de0 ||
         s->pending_ai_pc == 0x232500)
            ? gh_effect_registered_r203_evade_record(s->runtime.motion->b.model,
                                                     &s->runtime.entry->object.view)
            : NULL;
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
    const int partner_landing=registered_r303_partner_landing(s,p);
    const int explicit_root =
        ((gh_r205_carrier_resource(&s->runtime.motion->b) ||
          gh_r301_guard_death_resource(&s->runtime.motion->b)) &&
         gh_r200_em28_death_bound(s->runtime.motion)) ||
        gh_r201_wave_death_root(s->runtime.motion->b.model, &s->runtime.entry->object.view) ||
        gh_r302_death_root(s->runtime.motion->b.model, &s->runtime.entry->object.view) ||
        gh_r202_escort_death_root(s->runtime.motion->b.model, &s->runtime.entry->object.view) ||
        (((s->pending_ai_pc == 0x213ea8 && work->room == 0x301) || s->pending_ai_pc == 0x214de0 ||
          s->pending_ai_pc == 0x216760 || s->pending_ai_pc == 0x216078 || s->pending_ai_pc == 0x2289b8) &&
         gh_r202_escort_evade_root(s->runtime.motion->b.model, &s->runtime.entry->object.view)) ||
        jump_landing_root(s, p) || partner_landing || transform_root || landing || balcony_landing ||
        formation_pair || flank_impact || flank_recover || recoil_landing || side_evade ||
        em0f_chase_dust || em0f_grab_dust || om307_fall_root;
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
    /* EM4F entry queues one frame-zero root attachment for each participant. */
    const unsigned arrival_row = s->pending_ai_pc == 0x247218 && word(p + 0x2f4) == 0x19400 &&
                                         completed_registered_motion_call(s, 0, 10, p[0x17c3] ? 2 : 0)
                                     ? gh_r805_arrival_row(&s->runtime.motion->b)
                                     : 0;
    if (arrival_row && (!bound_recovery_row(s, arrival_row) || half(p + 0x3ae) != 1 || p[0x3b0] != 0x64 ||
                        p[0x3b1] != (arrival_row == 0x1f70 ? 1 : 2) || word(p + 0x3b4) ||
                        p[0x3b8] != 0xff || p[0x3b9] != 7))
      return stop(s, 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
    /* The six rank-selected EM4F attacks each have one frame-zero
     * attachment. Match the live SEQ before the shared factory consumes it. */
    const uint8_t *melee_fx=(s->pending_ai_pc==0x22b790||s->pending_ai_pc==0x22b9e0)?
      gh_r603_attack_effect_record(&s->runtime.entry->initialize.model.model,&s->runtime.entry->object.view):NULL;
    if(s->pending_ai_pc==0x21a538)
      melee_fx = gh_r603_short_strike_record(&s->runtime.entry->initialize.model.model,
                                             &s->runtime.entry->object.view);
    if (s->pending_ai_pc == 0x239b88 && s->enemy && s->runtime.entry == &s->enemy->entry &&
        s->runtime.motion == &s->enemy->motion.motion)
      melee_fx = gh_effect_r700_em0f_combo5f_record(&s->runtime.entry->initialize.model.model,
                                                    &s->runtime.entry->object.view);
    const uint8_t *em4f_fx = s->pending_ai_pc==0x23e6b0 ?
        gh_em56_counter70_effect_record(&s->runtime.entry->initialize.model.model,
                                       &s->runtime.entry->object.view) : NULL;
    const uint8_t *em60_fx =
        (s->pending_ai_pc == 0x25b158 || s->pending_ai_pc == 0x2457d0 || s->pending_ai_pc == 0x214de0 ||
         s->pending_ai_pc == 0x22bd10 || s->pending_ai_pc == 0x22c1a8 ||
         ((s->pending_ai_pc == 0x21a538 || s->pending_ai_pc == 0x21fd50 || s->pending_ai_pc == 0x22fae0) &&
          gh_em76_sequence_attach_record(&s->runtime.entry->initialize.model.model,
                                         &s->runtime.entry->object.view)))
            ? gh_em76_sequence_attach_record(&s->runtime.entry->initialize.model.model,
                                             &s->runtime.entry->object.view)
        : (s->pending_ai_pc == 0x21a538 ||
           (s->pending_ai_pc == 0x2266f0 && gh_em60_heavy22_bound(s->runtime.motion)))
            ? gh_em60_melee_sequence_attach_record(&s->runtime.entry->initialize.model.model,
                                                   &s->runtime.entry->object.view)
            : NULL;

    if(s->pending_ai_pc==0x21a538&&word(p+0x2f4)==0x11500u&&
       ((work->room==0x805&&gh_r805_em4f_attack_pair(s->runtime.motion))||
        gh_r301_em0c_attack_row(s->runtime.motion))){
      const gh_actor_motion *clip = s->runtime.motion;
      const size_t offset = clip->sequence_offset, limit = clip->b.resource_bytes;
      if (offset > limit || limit - offset < 0x20)
        return stop(s, 0x14fb48, GH_ACTOR_MOTION_BOUNDS);
      const uint8_t *seq = clip->b.resource + offset;
      const unsigned pos = half(seq + 0x14);
      if (pos > limit - offset || limit - offset - pos < 12 || half(seq + 0x16) != 1 || seq[0x1c] != 1 ||
          half(p + 0x3ae) != 1)
        return stop(s, 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
      em4f_fx = seq + pos;
      if (word(em4f_fx) || half(em4f_fx + 4) || em4f_fx[9] != 255 || em4f_fx[10] != 7 ||
          !((em4f_fx[7] == 0x58 && em4f_fx[8] >= 0x68 && em4f_fx[8] <= 0x6b) ||
            (em4f_fx[7] == 0x64 && (em4f_fx[8] == 4 || em4f_fx[8] == 5))))
        return stop(s, 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if (!r302_signal_fx && !melee_fx && !em60_fx && !em4f_fx && !arrival_row && !r202_melee_record && !r203_evade_record && !ranged_index &&
        !registered_devil_grab && !registered_devil_hold && !registered_devil_melee && !canonical_escape &&
        !md2_record && !timed_strike && !charge && !charge_records && !em03_ranged && !em03_approach &&
        !em03_combo && !r104_melee && !explicit_root && !pincer_charge && !flank_lunge && !route &&
        !lunge && !em0f_strike && !wave4_short && !wave4_escape && !r101 && !r102 && !r102_em02 &&
        !west_em02 && !r200_em02 && !registered_sequence && !r102_em0a && !story_escape && !em1a_trail &&
        !r200_trail && !r105 && !arena && !arena_boss_attack && !paired_boss && !arena_escape &&
        !formation && !arena_slide && !bound_slide && !arena_em0a &&
        ((!devil && !devil_grab && !devil_hold && !devil_ranged && !devil_melee && !devil_combo &&
          !escape && !em0a &&
          (s->pending_ai_pc != 0x21a538 ||
           (dependency != 0x200 && (dependency != 0x203 || half(p + 0x640) != 19)))) ||
         work->room != 0x100))
      return stop(s, 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned count=half(p+0x3ae);
    if((melee_fx||em60_fx||r600_md4_fx)&&count>1)return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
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
    if(partner_landing&&count>1)return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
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
    if((bound_slide||md2_record||r300_md3_fx)&&count>1)return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
    if(registered_sequence&&count&&(!registered_sequence_record||(count!=1&&!r701_sequence)))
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
        const uint8_t *source = melee_fx               ? melee_fx
                                : r600_md4_fx           ? r600_md4_fx
                                : em60_fx               ? em60_fx
                                : em4f_fx             ? em4f_fx
                                : transform_root      ? transform_root
                                : r300_md3_fx          ? r300_md3_fx
                                : md2_record          ? md2_record
                                : timed_record        ? timed_record
                                : registered_sequence ? registered_sequence_record
                                : linked_effect       ? linked_record
                                                      : slide_record;
        if (r701_sequence) {
          source = gh_effect_r701_native_sequence_record(bindings.model, actor, s->death_effect_cursor);
          if (!source)
            return stop(s, 0x14fb48, GH_ACTOR_MOTION_UNSUPPORTED);
        }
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
        const int r701_root=r701_sequence&&source&&word(source)==UINT32_MAX&&!source[9];
        if(explicit_root||r701_root){
            if(entry[0]!=0x58||entry[1]!=(transform_root?transform_root[8]:2)||mode!=-1||entry[8]||flags!=1u)
                return stop(s,0x306900,GH_ACTOR_MOTION_UNSUPPORTED);
        }else if(entry[8]!=0xff&&!wave_body_foot)return stop(s,0x306900,GH_ACTOR_MOTION_UNSUPPORTED);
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
        if(em1a_trail&&(entry[0]!=0x58||entry[1]!=0x66||mode||flags!=7u))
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
        if(r302_signal_fx&&(count!=1||entry[0]!=0xaa||entry[1]!=4||word(entry+4)||
           entry[8]!=0xff||mode||flags!=7u))return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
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
        /* For a registered fourth-wave 144/14C, the retained
         * sequence was matched to the emitted record above. */
        if((wave4_short&&(entry[0]!=0x58||(entry[1]!=0x2c&&
             !(entry[1]==0x5a&&registered_sequence&&gh_enemy_entry_model_is_r101_wave4(s->runtime.motion->b.model)))||
             mode||flags!=3u))||
           (devil_ranged&&(entry[0]!=0x58||entry[1]<0x42||entry[1]>0x45||
             (ranged_index&&entry[1]!=ranged_index)||mode||flags!=5u))||
           (devil_melee&&(entry[0]!=0x58||entry[1]!=0x4e||mode||flags!=7u))||
           (devil222_far&&(count!=1||entry[0]!=0x58||
             entry[1]!=0xb0||entry[8]!=0xff||mode||flags!=7u))||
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
        if(r203_evade_record){
            const unsigned expected=r203_evade_record[8]==12?2:1;
            if(count!=expected||s->death_effect_cursor>=expected)
                return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
            const uint8_t *record=r203_evade_record+12*s->death_effect_cursor;
            if(entry[0]!=record[7]||entry[1]!=record[8]||mode||entry[8]!=record[9]||flags!=record[10])
                return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(!bindings.storage.effects)
            return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!call->active||call->complete){
            const gh_effect_create_request request={.bank=entry[0],.index=entry[1],
                .actor=(flags&1u)?actor:NULL,.mode=mode,.selector=-1};
            /* Original 14FB48 explicit part 0 takes 306900, with unit scale. */
            const gh_boot_work *sequence_work=charge||charge_records||em1a_trail||(r105&&s->reaction_resource_offset==0x19c&&
                flags==3u&&request.bank==0x58&&request.index==0x46&&!mode)?work:NULL;
            status =
                wave_body_foot
                    ? gh_effect_create_late_boss_part_00306900(call, &request, bindings.model, entry[8])
                : r202_melee_record
                    ? gh_effect_create_r202_melee_0014fb48(call, &request, word(p + 0x114), bindings.model)
                : r202_run_record
                    ? gh_effect_create_r202_run_0014fb48(call, &request, word(p + 0x114), bindings.model)
                : r203_evade_record
                    ? gh_effect_create_r203_evade_0014fb48(call, &request, word(p + 0x114), bindings.model)
                : transform_root ? gh_effect_create_transform_part0_00306900(call, &request, bindings.model)
                : (explicit_root || r701_root)
                    ? gh_effect_create_enemy_death_part0_00306900(call, actor, mode)
                : (r302_signal_fx || r300_md3_fx || melee_fx || em60_fx || em4f_fx || arrival_row ||
                   street_ranged || street_combo || street_melee || devil222_far || registered_sequence ||
                   r200_em02 || bound_slide || md2_record || timed_record ||
                   ((charge || charge_records) &&
                    (gh_effect_registered_em0a_charge_owner(bindings.model, actor) ||
                     gh_r202_charge_model(bindings.model, actor))))
                    ? gh_effect_create_actor_sequence_model_0014fb48(call, &request, word(p + 0x114),
                                                                     bindings.model)
                    : gh_effect_create_actor_sequence_in_room_0014fb48(call, &request, word(p + 0x114),
                                                                       sequence_work);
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
        const gh_enemy202_move *previous_signal_owner=s->runtime.entry->reaction_move;
        if(r302_signal_fx)s->runtime.entry->reaction_move=s;
        status=gh_game_effect_create_00306528(call,&bindings);
        if(r302_signal_fx)s->runtime.entry->reaction_move=previous_signal_owner;
        if(status||!call->complete)return stop(s,call->frontier?call->frontier:0x306528,
            status==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
    }
    return GH_ACTOR_MOTION_OK;
}

static int card_attack_ended(const gh_actor_motion *,const uint8_t *,unsigned,unsigned);
#include "game_enemy_move_r603_pair_getup.inc"
#include "game_enemy_move_ground_recovery.inc"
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
        if(dependency==0x251){const gh_actor_motion_status status=r202_texture_0026a558(s,p);if(status)return status;}
        if(dependency==0x265){const gh_actor_motion_status status=r704_texture_00273f98(s,p);if(status)return status;}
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
        half(actor+0x2fe)==0x202&&actor[0x1650]==6&&gh_enemy202_is_r101_wave4_stamp(stamp);
}

static int registered_scenery_6b_recovery(const gh_enemy202_move *,const uint8_t *,
    const gh_enemy_weapon_init *,const gh_om_object *);


static int registered_exchanged_pickup_owner(const gh_enemy202_move *,const uint8_t *);
static int r102_armed_em27(const gh_enemy_actor *,const uint8_t *);
static int registered_em27_strong_front(const gh_enemy202_move *,const uint8_t *);
static int registered_r803_surviving19_front(const gh_enemy202_move *,const uint8_t *);
static int registered_unarmed_em00_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_r206_6b_recovery(const gh_enemy202_move *,const uint8_t *);
static int registered_r206_entry_return(const gh_enemy202_move *,const uint8_t *);
static int registered_creep_owner(const gh_enemy202_move *, const uint8_t *);
static int r206_initial_approach(const gh_enemy202_move *, const uint8_t *);
static int r206_approach_sample(const gh_enemy202_move *, const uint8_t *);
static int r206_jump74_return(const gh_enemy202_move *,const uint8_t *);
static unsigned registered_creep_row(const gh_enemy202_move *, const uint8_t *);
static unsigned em42_walk_row(const gh_enemy202_move *,const uint8_t *);
static int registered_creep_return(const gh_enemy202_move *, const uint8_t *);
static int registered_creep_attack(const gh_enemy202_move *, const uint8_t *);
static int r204_3b7_approach_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r204_3b7_idle_choice(const gh_enemy202_move *s,const uint8_t *p);
static int r204_rest_choice(const gh_enemy202_move *,const uint8_t *);
static int r206_initial_idle(const gh_enemy202_move *, const uint8_t *);
static int r206_initial_step(const gh_enemy202_move *, const uint8_t *);
static int registered_r206_walk_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_r206_turn_owner(const gh_enemy202_move *,const uint8_t *);
static int r206_shield_owner(const gh_enemy202_move *,const uint8_t *);
static int r206_landed_em05(const gh_enemy202_move *,const uint8_t *);
static int registered_unarmed16_owner(const gh_enemy202_move *,const uint8_t *);
static int r702_plain_combo16_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_em27_attack_sample(const gh_enemy202_move *,const uint8_t *);
static int registered_gate_unarmed(const gh_enemy202_move *,const uint8_t *);
static int registered_gate_actor(const gh_enemy202_move *,const uint8_t *);
static int registered_exchanged_grab_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_default_grab_motion(const gh_enemy202_move *);
static int r804_em79_grab_owner(const gh_enemy202_move *,const uint8_t *);
static int r402_md0_default_grab_owner(const gh_enemy202_move *,const uint8_t *);
static int r402_md0_chase_return(const gh_enemy202_move *,const uint8_t *);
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
static int r702_armed_owner(const gh_enemy202_move *, const uint8_t *);
static int em02_locomotion_call(const gh_enemy202_move *, int);
/*21C2A4's same native224 identity serves entry, every issued attack
 *pair, and the post-sample chooser.276468 may retain either mirror.
 *The row/start/blend/release/interval receipts remain in their callers. */
static int r702_em24_attack_identity(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || !p)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  return s->pending_ai_pc == 0x21a538 && m == &s->enemy->motion.motion &&
         s->runtime.entry == &s->enemy->entry && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p && p[0x17c3] <= 1 &&
         (gh_r702_em24_binding(&m->b) || gh_r701_melee_resource(&m->b, 0x224)) &&
         registered_stage6_owner_mirror(s, p, p[0x17c3]) && registered_own_motion_resource(s) &&
         positive_hp(p) && !s->enemy->timers.held && !s->enemy->timers.loose &&
         !s->enemy->timers.room_weapon_handle;
}
static int r702_em24_attack_pair(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return r702_em24_attack_identity(s,p)&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
         ((m->motion.offset == word(m->b.resource + 0x1610) &&
           (m->sequence_offset == word(m->b.resource + 0x1614) ||
            m->sequence_offset == word(m->b.resource + 0x1618))) ||
          (m->motion.offset == word(m->b.resource + 0x18c4) &&
           (m->sequence_offset == word(m->b.resource + 0x18c8) ||
            m->sequence_offset == word(m->b.resource + 0x18cc))) ||
          (m->motion.offset == word(m->b.resource + 0x18d0) &&
           (m->sequence_offset == word(m->b.resource + 0x18d4) ||
            m->sequence_offset == word(m->b.resource + 0x18d8))));
}

static int room_pickup_pending(const gh_enemy_timers *);
/* Original20D uses2150A0 then436310[0D] ->215780: no chooser RNG. */
static int r702_md2_evade_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return s->enemy && s->pending_ai_pc == 0x214de0 && m == &s->enemy->motion.motion &&
         s->runtime.entry == &s->enemy->entry && s->runtime.timers == &s->enemy->timers &&
         m->b.model->root.bytes == p && registered_motion(&s->runtime) && gh_r702_md2_binding(&m->b) &&
         !s->enemy->timers.held && !s->enemy->timers.room_weapon_drop_stage &&
         !room_pickup_pending(s->runtime.timers) && positive_hp(p) && p[0x17c3] <= 1;
}
static int r702_md2_evade_return(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return r702_md2_evade_owner(s, p) && half(p + 0x2f4) == 0xa00 && p[0x2f6] == 1 && p[0x2f7] <= 1 &&
         bound_recovery_row(s, 0x86c) &&
         completed_registered_motion_call(s, 0, 3, (uint16_t)(0x40u | 2u * p[0x17c3])) &&
         (!m->step_stage && !m->sequence_stage && !m->sequence_pending) &&
         (m->sequence_time >= m->motion.frames ||
          ((half(p + 0x3ac) & 0x10u) && number(word(p + 0x17cc)) <= 0));
}

/* 215924 or 262AA8 can already have changed the destination and mirror
 * when 215C60 calls the selector. Authenticate the issued EC/F0 instead. */
static int completed_default_evade(const gh_enemy202_move *s)
{
    const gh_actor_motion_invocation *call=&s->runtime.motion->original_call;
    return (!call->start_frame_bits||call->start_frame_bits==0x40a00000u)&&
        (call->flags==0x40||call->flags==0x42)&&
        completed_registered_motion_call(s,call->start_frame_bits,3,call->flags)&&bound_recovery_row(s,0xec);
}

/* R701 TXE 22A takes 214EAC's EC/F0 pair and 215330 -> 215374.
 * The launch follows 67C. Both selectors consume the completed call. */
/* 436120 and 436310 send EM25 and its 24D TXE to the same 10DC
 * step and 215800 choice as the shield rear step. Here +6F0 is empty. */
static int r702_em25_rear_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return s->pending_ai_pc == 0x214de0 && s->enemy && m == &s->enemy->motion.motion &&
         s->runtime.entry == &s->enemy->entry && s->runtime.timers == &s->enemy->timers &&
         gh_r702_em25_binding(&m->b) && m->b.model->root.bytes == p && p[0x17c3] <= 1 &&
         registered_motion(&s->runtime) && positive_hp(p) && !s->runtime.timers->held &&
         !s->runtime.timers->loose && !room_pickup_pending(s->runtime.timers) && !word(p + 0x6e4) &&
         !word(p + 0x6e8) && !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x700) && !word(p + 0x704) &&
         !word(p + 0x708);
}
static int r702_em25_rear_end(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned mode = half(p + 0x2f4);
  return (mode == 0xa00 || mode == 0x1600 || mode == 0x1500) &&
         (s->substate67_stage == 244 || s->substate67_stage == 245) && r702_em25_rear_owner(s, p) &&
         p[0x1864] <= 1 && bound_recovery_row(s, 0x10dc) && !m->step_stage && !m->sequence_stage &&
         !m->sequence_pending && m->motion.frames &&
         (m->original_call.start_frame_bits == 0 || m->original_call.start_frame_bits == 0x40400000u) &&
         completed_registered_motion_call(s, m->original_call.start_frame_bits, 3,
                                          0x40u | 2u * p[0x17c3]) &&
         (card_attack_ended(m, p, m->motion.frames, 0x20) || m->sequence_time >= m->motion.frames ||
          ((half(p + 0x3ac) & 0x10u) && number(word(p + 0x17cc)) <= 0));
}
static int r701_em2a_evade_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return s->pending_ai_pc == 0x214de0 && s->enemy && m == &s->enemy->motion.motion &&
         s->runtime.entry == &s->enemy->entry && s->runtime.timers == &s->enemy->timers &&
         gh_r701_melee_resource(&m->b, 0x22a) && m->b.model->root.bytes == p &&
         registered_motion(&s->runtime) && positive_hp(p) && p[0x17c3] <= 1 && !s->runtime.timers->held &&
         !s->runtime.timers->loose && !room_pickup_pending(s->runtime.timers) && !word(p + 0x6e4) &&
         !word(p + 0x6e8) && !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x700) && !word(p + 0x704) &&
         !word(p + 0x708);
}
static int r701_em2a_evade_call(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return s->substate67_stage >= 243 && s->substate67_stage <= 245 && r701_em2a_evade_owner(s, p) &&
         completed_default_evade(s) && !m->start_frame_bits && completed_interval_sample(m, p, 1) &&
         (m->sequence_time >= m->motion.frames ||
          ((half(p + 0x3ac) & 0x10u) && number(word(p + 0x17cc)) <= 0));
}

/*436120[228-205] ->214EAC: own EC/F0, not MD2's86C.
 *215374/215984 and215C60 retain this invocation across selection. */
static int r702_armed_evade_call(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return s->pending_ai_pc == 0x214de0 && s->substate67_stage >= 243 && s->substate67_stage <= 245 &&
         r702_armed_owner(s, p) && completed_default_evade(s) && !m->start_frame_bits &&
         completed_interval_sample(m, p, 1) &&
         (m->sequence_time >= m->motion.frames ||
          ((half(p + 0x3ac) & 0x10u) && number(word(p + 0x17cc)) <= 0));
}

/* 43DD80[27] selects 24D12C. 24D3FC starts at 0 or 10. The
 * countdown at +608 changes on the following steps. */
/*436120 maps201/228 to default214EAC EC/F0; retain the same
 * native call through215374 choice and215C60 selector return. */
static int r702_plain_evade_call(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  return s->enemy && s->runtime.entry == &s->enemy->entry && m == &s->enemy->motion.motion &&
         s->runtime.entry->object.view.bytes == p && s->pending_ai_pc == 0x214de0 &&
         s->substate67_stage >= 243 && s->substate67_stage <= 245 && positive_hp(p) &&
         !s->enemy->timers.held && !s->enemy->timers.loose && !s->enemy->timers.room_weapon_handle &&
         gh_r702_md0_evade_pair(m) && completed_interval_sample(m, p, 1) &&
         (m->sequence_time >= m->motion.frames ||
          ((half(p + 0x3ac) & 0x10u) && number(word(p + 0x17cc)) <= 0));
}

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

static int r702_issued_attack_ended_sample(const gh_actor_motion *m, const uint8_t *p)
{
  uint16_t count = 0, observed = 0;
  if (!m || !m->motion.frames || !gh_twin_sample_intervals(m, p, 1, &count, &observed))
    return 0;
  return card_attack_ended(m, p, m->motion.frames, observed) && completed_interval_sample(m, p, count);
}

/* Original21F878 tests the ended C1, not a fixed final interval flag.
 * EM24's 18C4 clears Give before the end; its final sampled mask is zero. */
static int r702_em24_attack_ended_sample(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  uint16_t count = 0, observed = 0;
  if (!r702_em24_attack_pair(s, p) || !m->motion.frames ||
      !gh_twin_sample_intervals(m, p, 1, &count, &observed))
    return 0;
  return card_attack_ended(m, p, m->motion.frames, observed) && completed_interval_sample(m, p, count);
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
    return (m->motion.flags & 1) && m->motion.frames == frames && p[0x436] && !m->step_stage &&
           !m->sequence_stage && !m->sequence_pending && m->sequence_time <= last &&
           m->sequence_time > last - m->step_dt && next > 0 && next <= m->step_dt &&
           word(p + 0x41c) == bits(m->sequence_time) &&
           (!half(p + 0x3ac) ||
            (frames == 31 && half(p + 0x3ac) == 0x10 && gh_r301_em0c_jump_resource(&m->b) &&
             m->motion.offset == word(m->b.resource + 0x1ebc) &&
             m->sequence_offset == word(m->b.resource + 0x1ec0) && completed_interval_sample(m, p, 1)));
}

/* The movement functions can call 2705D8 and then 262AA8 in one
 * update. The first choice clears 2F4, but does not replace the C1.
 * Verify the same owner and row on both sides of that choice. */
enum { PARTNER_CHOOSE=242 };
static int registered_em27_airborne(const gh_enemy202_move *,const uint8_t *);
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

/* The two MD0 guards by the same exit keep dispatch 200. */
static int r204_far_md0(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers)
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_object_view *r = &e->resource;
  return e->b.work && gh_enemy205_is_r204_entry(&e->request, e->b.work->room) &&
         (e->request.entry_number == 10 || e->request.entry_number == 11) && e->object.view.bytes == p &&
         e->object.view.size >= 0x1869 && half(p + 0x2fe) == 0x205 && word(p + 0x564) == 0x200 &&
         half(p + 0x640) == e->request.entry_number && !p[0x1650] && p[0x1651] == e->request.entry_number &&
         gh_enemy_placement_flags_match(e->request.flags, word(p + 0x1644)) && word(p + 0x1648) == 0x200 &&
         !word(p + 0x164c) && !e->initialize.model.occurrence && r->kind == 0x205 && r->file_extent_known &&
         r->file_extent == 5064320u && r->file_extent <= r->size && registered_motion(&s->runtime) &&
         registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) && positive_hp(p) &&
         p[0x17c3] <= 1 && !p[0x2f7] && !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x708) &&
         !gh_enemy_timers_held_weapon(s->runtime.timers) && !gh_enemy_timers_room_weapon(s->runtime.timers);
}

/* R204's last EM05 keeps the authored MD0 dependency, but the
 * flag-one placement has been exchanged for the 227 dispatch row. */
static int r204_far_exchange(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers)
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_object_view *r = &e->resource;
  return e->b.work && gh_enemy205_is_r204_entry(&e->request, e->b.work->room) &&
         e->request.entry_number == 12 && e->object.view.bytes == p && e->object.view.size >= 0x1869 &&
         half(p + 0x2fe) == 0x205 && word(p + 0x564) == 0x227 && half(p + 0x640) == 12 && !p[0x1650] &&
         p[0x1651] == 12 && gh_enemy_placement_flags_match(e->request.flags, word(p + 0x1644)) &&
         word(p + 0x1648) == 0x200 && word(p + 0x164c) == 1 && !e->initialize.model.occurrence &&
         r->kind == 0x205 && r->file_extent_known && r->file_extent == 5064320u &&
         r->file_extent <= r->size && registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
         !invalid_registered_motion_witness(s) && gh_enemy_entry_has_exchange_item(e) && positive_hp(p) &&
         !p[0x17c3] && p[0x2f7] <= (unsigned)(s->pending_ai_pc == 0x2147d0) && !word(p + 0x6ec) &&
         !word(p + 0x6f0) && !word(p + 0x708) && !gh_enemy_timers_held_weapon(s->runtime.timers) &&
         !gh_enemy_timers_room_weapon(s->runtime.timers);
}

/* Only the shared unarmed hit reactions accept both sets of MD0
 * placements. Northern movement and pickup checks stay separate. */
static int registered_r101_reaction_exchange(const gh_enemy202_move *s,const uint8_t *p)
{
    return registered_north_exchange(s,p)||(s->enemy&&s->runtime.motion&&
        s->runtime.motion==&s->enemy->motion.motion&&gh_enemy_entry_model_is_r101_wave4(s->runtime.motion->b.model)&&
        registered_unarmed16_owner(s,p)&&gh_enemy_entry_has_exchange_item(s->runtime.entry)&&
        positive_hp(p)&&!word(p+0x6f0)&&!word(p+0x708)&&p[0x17c3]<=1&&!invalid_registered_motion_witness(s));
}

static int exchanged_stride_return(const gh_enemy202_move *s,const uint8_t *p)
{
    const unsigned stage=s->substate67_stage;
    const uint32_t action=word(p+0x2f4);
    if((s->pending_ai_pc!=0x2130c8&&s->pending_ai_pc!=0x213710&&
        s->pending_ai_pc!=0x213ea8&&s->pending_ai_pc!=0x2147d0)||
       p[0x17c3]>1||p[0x1864]>1||
       !(registered_balcony_unarmed(s,p)||registered_em27_default_placement(s,p)||r204_far_exchange(s,p)||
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
           (registered_north_exchange(s,p)||r204_far_exchange(s,p))&&s->runtime.motion->motion.frames==83)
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
    return s->pending_ai_pc==0x211c08&&!half(p+0x2f4)&&(registered_em27_default_placement(s,p)||r204_far_exchange(s,p))&&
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
    if(s->pending_ai_pc!=0x213710||(!r204_far_exchange(s,p)&&!registered_em27_default_placement(s,p)))return 0;
    if(word(p+0x2f4)==0x600&&(!s->substate67_stage||s->substate67_stage==72))return 1;
    if(word(p+0x2f4)!=0x10600&&!(word(p+0x2f4)==0x600&&s->substate67_stage==73))return 0;
    return completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&bound_recovery_row(s,0xc0);
}

static int registered_home_002112f0(const gh_enemy202_move *,const uint8_t *);
static int stage4_md0_step(const gh_enemy202_move *,const uint8_t *);
static int em42_attack_owner(const gh_enemy202_move *,const uint8_t *);
static int mixed_attack_owner(const gh_enemy202_move *,const uint8_t *);
static int original_em65_attack_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r704_em65_grab_owner(const gh_enemy202_move *,const uint8_t *);
static int r203_em08_rush_clip(const gh_enemy202_move *,const uint8_t *);
static int r203_em08_guard_clip(const gh_enemy202_move *,const uint8_t *);
static int r605_em11_attack_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r501_em16_attack_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r600_em01_attack_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_wide_002326a0(const gh_enemy202_move *,const uint8_t *);
static int r700_em24_wide_owner(const gh_enemy202_move *,const uint8_t *);
static int r702_md2_wide_owner(const gh_enemy202_move *,const uint8_t *);
static int r402_md0_attack_owner(const gh_enemy202_move *,const uint8_t *);
static int r402_md0_chase_choice(const gh_enemy202_move *,const uint8_t *);
static int r703_em1f_give_is_bound(const gh_enemy202_move *,const uint8_t *,unsigned);
static int stage7_sidestep_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int r703_em1f_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int r703_phase4_choice(const gh_enemy202_move *,const uint8_t *);
static int r703_split_recovery(const gh_enemy202_move *,const uint8_t *);
static int r703_em1f_split_owner(const gh_enemy202_move *,const uint8_t *);
static int r703_em1f_combo_owner(const gh_enemy202_move *,const uint8_t *);
static unsigned r703_em1f_combo_group(const gh_enemy202_move *,const uint8_t *);
static int r402_md0_recovery_owner(const gh_enemy202_move *,const uint8_t *);
static int r600_idle_wall_motion(const gh_enemy202_move *,const uint8_t *);
static unsigned r600_reinforcement_walk_row(const gh_enemy202_move *,const uint8_t *);
static int r701_walk_return_owner(const gh_enemy202_move *,const uint8_t *);
static int r700_em0f_reverse44_return(const gh_enemy202_move *,const uint8_t *);
static int r700_em0f_reverse44_handoff(const gh_enemy202_move *,const uint8_t *);
static int r700_wave_terminal_predecessor(const gh_enemy202_move *,const uint8_t *);
static int r601_shield93_choose_return(const gh_enemy202_move *,const uint8_t *);
static int r805_arrival_choose_return(const gh_enemy202_move *,const uint8_t *);
static int mixed_app35_choose_return(const gh_enemy202_move *,const uint8_t *);

static int registered_r203_far_pair(const gh_enemy202_move *,const uint8_t *);
static int r203_melee_pair(const gh_enemy202_move *,const uint8_t *);
static int r203_arrival_owner(const gh_enemy202_move *,const uint8_t *);
static int r203_held_shield(const gh_enemy202_move *,const uint8_t *);
static int r203_shield_grab_owner(const gh_enemy202_move *,const uint8_t *);
static int r203_shield_grab_return(const gh_enemy202_move *,const uint8_t *);
static int r203_shield_approach_return(const gh_enemy202_move *,const uint8_t *);
static int r203_shield_guard_return(const gh_enemy202_move *,const uint8_t *);
static int r302_shield48_owner(const gh_enemy202_move *,const uint8_t *);
static int r203_shield48_return(const gh_enemy202_move *,const uint8_t *);
static int r203_shield48_give(const gh_enemy202_move *,const uint8_t *,size_t,unsigned);
#include "game_actor_motion_r203_shield48.h"
#include "game_actor_motion_r206_body.h"
#include "game_actor_motion_r203_shield_step.h"
static int r203_shield_step(const gh_enemy202_move *,const uint8_t *);
static int r203_shield_combo_return(const gh_enemy202_move *,const uint8_t *);
#include "game_actor_motion_r203_shield_combo.h"
static int registered_r203_shield_wait(const gh_enemy202_move *,const uint8_t *);
static int r202_jump75_owner(const gh_enemy202_move *,const uint8_t *);
static int r202_melee_owner(const gh_enemy202_move *,const uint8_t *,unsigned);
static int r202_melee_return(const gh_enemy202_move *,const uint8_t *);
static int r202_square_reaction(const gh_enemy202_move *,const uint8_t *);
static gh_actor_motion_status r202_square_sound(gh_enemy202_move *,const gh_motion_sound_request *,uint32_t *,uint32_t *);
static int r203_jump75_owner(const gh_enemy202_move *,const uint8_t *);
static int r203_em0b_square_response(const gh_enemy202_move *,const uint8_t *);
static gh_actor_motion_status r203_select_melee_0021d8d0(gh_enemy202_move *,uint8_t *);
static void r203_give_parameters(uint8_t *,unsigned,unsigned);
static int registered_own_motion_resource(const gh_enemy202_move *);
static int r206_initial_owner(const gh_enemy202_move *, const uint8_t *);
/* 435940 and 435B40 use the live dependency after texture exchange.
 * 209 reverses row order. 21C keeps its own pair with the left shield. */
/* The two original R408 MD3 actors share physical EM0A, not R400's
 * EM10/MD1 resource. Keep their authored EMS and acquired MD identity. */
static int r408_em1d_movement_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  if (!e || !s->runtime.motion || s->runtime.entry != e || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || !e->b.work || e->b.work->room != 0x408 ||
      e->object.view.bytes != p || e->request.object_kind != 0x20a || e->request.dependency_kind != 0x21d ||
      e->request.entry_number < 5 || e->request.entry_number > 6 || e->request.appearance ||
      e->request.flags || e->request.dependency_flags ||
      !gh_enemy_stage4_is_cem00_entry(&e->request, 0x408) || e->initialize.model.occurrence != 3 ||
      e->initialize.model.model.part_count != 30 || !e->resource.file_extent_known ||
      e->resource.file_extent != 4351616u || !registered_motion(&s->runtime) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
      !gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model) || !positive_hp(p) ||
      word(p + 0x564) != 0x21d || word(p + 0x1648) != 0x21d || word(p + 0x1644) || word(p + 0x164c) ||
      p[0x1650] || p[0x1651] != e->request.entry_number || half(p + 0x640) != e->request.entry_number ||
      p[0x17c3] || word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec) || word(p + 0x6f0) ||
      s->enemy->timers.held || s->enemy->timers.loose || s->enemy->timers.room_weapon_factory ||
      s->enemy->timers.room_weapon_handle || s->enemy->timers.room_weapon_stage)
    return 0;
  return 1;
}
/* R408 REL0388/0AA8 uses the four actual EM0A/MD0 wrappers, not
 * the MD3 bridge guards or a generic stage-four destination capability. */
static int r408_bridge_follower_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  if (!e || !p || !s->runtime.motion || !e->b.work || e->b.work->room != 0x408 || s->runtime.entry != e ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      e->object.view.bytes != p || !gh_enemy_stage4_is_cem00_entry(&e->request, 0x408) ||
      e->request.object_kind != 0x20a || e->request.dependency_kind != 0x240 ||
      e->request.dependency_flags || e->request.appearance || e->request.flags != 0x54000000u ||
      e->request.entry_number < 1 || e->request.entry_number > 4 || e->initialize.model.occurrence ||
      e->initialize.model.model.part_count != 30 || !e->resource.file_extent_known ||
      e->resource.file_extent != 4351616u || !registered_motion(&s->runtime) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
      !gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model) || !positive_hp(p))
    return 0;
  return half(p + 0x2fe) == 0x20a && word(p + 0x564) == 0x240 && word(p + 0x1648) == 0x240 &&
         !word(p + 0x164c) && (word(p + 0x1644) == 0x54000000u || word(p + 0x1644) == 0x44000000u) &&
         !p[0x1650] && p[0x1651] == e->request.entry_number && half(p + 0x640) == e->request.entry_number &&
         !p[0x17c3] && !word(p + 0x6e4) && !word(p + 0x6e8) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
         !s->enemy->timers.held && !s->enemy->timers.loose && !s->enemy->timers.room_weapon_factory &&
         !s->enemy->timers.room_weapon_handle && !s->enemy->timers.room_weapon_stage;
}
static unsigned stage_turn_row(const gh_enemy202_move *s, const uint8_t *p, int positive)
{
  /*The same dependency turn selector authenticates the issued C1
   *after262AA8 hands it to21A538, before21F658 replaces it. */
  const int melee_handoff = s->pending_ai_pc == 0x21a538 && word(p + 0x2f4) == 0x1500u &&
                            (!s->substate67_stage || s->substate67_stage == 160);
  if (!s->enemy || (s->pending_ai_pc != 0x214298 && !melee_handoff) || !positive_hp(p) || p[0x17c3] > 1)
    return 0;
  const gh_enemy_entry *e = &s->enemy->entry;
  const uint32_t dep = word(p + 0x564);
  if (gh_r500_em0e_resource(&s->runtime.motion->b) && p[0x2f7] <= 1) {
    const unsigned base = (dep == 0x20a || dep == 0x245) ? 0x85c : 0x67c;
    return base + (positive ? 8u : 0u);
  }
  /* 435940[40] and 435B40[40] select 214378 and 214524.
   * The R402 home turn keeps its C1 through the common 2705D8 tail. */
  if (dep == 0x240 && r402_md0_default_grab_owner(s, p) &&
      ((half(p + 0x2f4) == 0x800 && p[0x2f6] <= 1 && p[0x2f7] <= 1) ||
       (!word(p + 0x2f4) && (s->substate67_stage == 59 || s->substate67_stage == 61))))
    return positive ? 0xe4u : 0xdcu;
  /* 435A40/435C40 dispatch240 to the original DC/E4 pair. */
  if(r408_bridge_follower_owner(s,p)&&p[0x2f7]<=1)
    return positive?0xe4u:0xdcu;
  /*435940/435B40[21D-200] select the actual MD3 10CC/10D4 pair. */
  if (r408_em1d_movement_owner(s, p) && p[0x2f7] <= 1)
    return positive ? 0x10d4 : 0x10cc;
  if (e->b.work && e->b.work->room == 0x700 && (dep == 0x224 || dep == 0x20f || dep == 0x226)) {
    unsigned row = gh_r700_turn_pair(&s->runtime.motion->b);
    /* 214728 calls the selector once more after 2705D8 restored idle.
     * The C1 still identifies the exact pair, including EM0F variant 1. */
    if (!row && !word(p + 0x2f4) && s->pending_ai_pc == 0x214298 &&
        (s->substate67_stage == 59 || s->substate67_stage == 61) && !word(p + 0x6ec)) {
      const gh_actor_motion_bindings *b = &s->runtime.motion->b;
      if (gh_r700_wave_resource(b))
        row =
            dep == 0x20f && (bound_recovery_row(s, 0xd28) || bound_recovery_row(s, 0xd30)) ? 0xd28 : 0xd40;
      else if (gh_r700_em24_recovery_binding(b))
        row = 0x1594;
    }
    if (!row || !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
        s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry != e ||
        s->runtime.timers != &s->enemy->timers || s->runtime.timers->held || s->runtime.timers->loose)
      return 0;
    return row + (positive ? 8 : 0);
  }
  if (gh_r201_solo_unarmed_resource(&s->runtime.motion->b) &&
      registered_stage6_owner_mirror(s, p, p[0x17c3]) && registered_motion(&s->runtime) &&
      registered_own_motion_resource(s)) {
    unsigned row = 0;
    if (half(p + 0x2f4) == 0x800 && p[0x2f6] <= 1 && p[0x2f7] <= 1)
      row = p[0x2f7] ? 0xd40u : 0xd28u;
    else if (melee_handoff || (!word(p + 0x2f4) && s->pending_ai_pc == 0x214298 &&
                               (s->substate67_stage == 59 || s->substate67_stage == 61))) {
      const unsigned issued = gh_r201_solo_turn_pair(s->runtime.motion);
      if (issued)
        row = issued == 0xd28 || issued == 0xd30 ? 0xd28u : 0xd40u;
    }
    return row ? row + (positive ? 8u : 0u) : 0;
  }
  if(gh_r205_em1a_resource(&s->runtime.motion->b)&&p[0x2f7]<=1&&
     registered_stage6_owner_mirror(s,p,p[0x17c3])&&(!s->runtime.timers->held||r200_em1a_independent_shield(s,p)))
    return positive?0x10d4:0x10cc;
  /* 435940/435B40 dispatch by the runtime dependency, including the
   * two guards and the operator sharing physical EM08 in R201. */
  if (gh_r201_wave456_resource(&s->runtime.motion->b) && registered_stage6_owner(s, p) && p[0x2f7] <= 1 &&
      !word(p + 0x6ec) && !word(p + 0x6f0) && !s->enemy->timers.held && !s->enemy->timers.loose) {
    if (dep == 0x206)
      return positive ? 0x159c : 0x1594;
    if (dep == 0x202)
      return positive ? 0x684 : 0x67c;
    if (dep == 0x200)
      return positive ? 0xe4 : 0xdc;
  }
  if(gh_r301_cannon_attack_resource(&s->runtime.motion->b)&&registered_stage6_owner(s,p)&&
     registered_own_motion_resource(s)&&registered_motion(&s->runtime)&&p[0x2f7]<=1)
    return positive?0x684:0x67c;
  if(gh_r501_em17_binding(&s->runtime.motion->b)&&registered_stage6_owner(s,p)&&
     p[0x2f7]<=1&&!word(p+0x6ec)&&!word(p+0x6f0)&&!s->runtime.timers->held&&
     !s->runtime.timers->loose)return positive?0x684:0x67c;
  if(gh_r600_reinforcement_binding(&s->runtime.motion->b)&&registered_stage6_owner(s,p)&&
     p[0x2f7]<=1&&!word(p+0x6ec)&&!word(p+0x6f0)&&!s->runtime.timers->held&&
     !s->runtime.timers->loose)return gh_r600_turn_row(dep,positive);
  if (dep == 0x21c && r203_held_shield(s, p) && !word(p + 0x6ec) && registered_motion(&s->runtime) &&
      registered_own_motion_resource(s))
    return positive ? 0x10d4 : 0x10cc;
  /*435940[1F]->214418,435B40[1F]->2145C4. Dynamic
   * clones use the same own MD0; their typed parent must still resolve. */
  if (dep == 0x21f && p[0x2f7] <= 1 && gh_r703_sidestep_resource(&s->runtime.motion->b) &&
      registered_stage6_owner(s, p) && registered_own_motion_resource(s) && !s->runtime.timers->held &&
      !s->runtime.timers->loose && !s->runtime.timers->room_weapon_factory &&
      !s->runtime.timers->room_weapon_handle && !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x708))
    return positive ? 0x344c : 0x3454;
  if (dep == 0x260 && e->b.work && e->b.work->room == 0x504 && p[0x2f7] <= 1 && half(p + 0x2f4) == 0x800 &&
      p[0x2f6] == 1 && p[0x17c3] <= 1 && positive_hp(p) &&
      gh_em60_ranged23_resource(&s->runtime.motion->b) && registered_own_motion_resource(s) &&
      !word(p + 0x6ec) && !word(p + 0x6f0) && !s->runtime.timers->held && !s->runtime.timers->loose)
    return positive ? 0x3070 : 0x3068;
  if (dep == 0x201 && p[0x2f7] <= 1 && r206_initial_owner(s, p))
    return positive ? 0xe4 : 0xdc;
  if (!e->b.work ||
      (e->b.work->room != 0x607 && !gh_enemy_stage7_is_cem00_entry(&e->request, e->b.work->room) &&
       !gh_enemy_stage8_is_cem00_entry(&e->request, e->b.work->room) &&
       !gh_enemy_mixed_is_cem00_entry(&e->request,e->b.work->room)) ||
      !registered_stage6_owner(s, p))
    return 0;
  switch (dep) {
  case 0x201:
  case 0x23a:case 0x204:case 0x22b:
  case 0x242:case 0x243:
  case 0x228:
    return positive ? 0xe4 : 0xdc;
  case 0x209:
    return positive ? 0x344c : 0x3454;
  /* Original435940/435B40 mixed dependency selectors. */
  /* 435940 and 435B40 share 214388/214534 for the live EM03 family. */
  case 0x216:
  case 0x22a:
  case 0x24b:
    if (e->b.work->room != 0x701)
      return 0;
    /* fall through */
  case 0x213:
  case 0x217:
    return positive ? 0x684 : 0x67c;
  /* 435940/435B40[emNo - 200] dispatch both R805 roles to 2143D8/214584. */
  case 0x20c:
  case 0x24f:
    if (p[0x2f7] > 1 || !gh_r805_em4f_attack_binding(&s->runtime.motion->b) ||
        !registered_own_motion_resource(s) || word(p + 0x6ec))
      return 0;
    /* fall through */
  case 0x20d:
  case 0x20e:
    return positive ? 0x864 : 0x85c;
  case 0x21d:
  case 0x22e:
  case 0x21c:
    return positive ? 0x10d4 : 0x10cc;
  case 0x207:
    return positive ? 0x159c : 0x1594;
  case 0x244:
    return positive ? 0xe4 : 0xdc;
  case 0x211:
  case 0x270:
  case 0x271:
  case 0x272:
  case 0x273:
  case 0x274:
    return positive ? 0xd48 : 0xd40;
  case 0x21a:case 0x22c:return positive?0x10d4:0x10cc;
  case 0x206:
  case 0x224:
    return positive ? 0x159c : 0x1594;
  case 0x225:
  case 0x24d:
    return positive ? 0x3cc0 : 0x3cb8;
  default:
    return 0;
  }
}
static int stage_turn_sample(const gh_enemy202_move *s, const uint8_t *p)
{
  if(gh_r500_em0e_resource(&s->runtime.motion->b))return gh_r500_em0e_turn_row(s->runtime.motion)&&
    !s->runtime.motion->step_stage&&!s->runtime.motion->sequence_stage&&!s->runtime.motion->sequence_pending;
  unsigned row = stage_turn_row(s, p, 0);
  return row && registered_motion_invocation(s, 0, 5, 2u * p[0x17c3], 1,
                  gh_r600_reinforcement_binding(&s->runtime.motion->b)||gh_r702_plain_binding(&s->runtime.motion->b)||word(p + 0x564) != 0x201) &&
         (bound_recovery_row(s, row) || bound_recovery_row(s, stage_turn_row(s, p, 1)));
}
static int stage_turn_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  return s->pending_ai_pc == 0x214298 &&
         (s->substate67_stage == 56 || s->substate67_stage == 59 || s->substate67_stage == 61) &&
         stage_turn_sample(s, p);
}
#include "game_enemy_move_r604.inc"

#include "game_enemy_move_r202_charge.inc"
static int escort29_pair(const gh_enemy202_move*,const uint8_t*);
static int escort29_return(const gh_enemy202_move*,const uint8_t*);
static int escort11_return(const gh_enemy202_move*,const uint8_t*);
#include "game_enemy_move_r202_escort.inc"
#include "game_enemy_move_r202_escort_motion.inc"
#include "game_enemy_move_r202_escort_evade.inc"
#include "game_enemy_move_r202_escort_attack.inc"

static int r202_ai_return(const gh_enemy202_move *,const uint8_t *);

static int late_boss_wait_return(const gh_enemy202_move *,const uint8_t *);
static gh_actor_motion_status r801_choose_002705d8(gh_enemy202_move *,uint8_t *);
static int late_boss_approach_return(const gh_enemy202_move *,const uint8_t *);
static int late_boss_sidestep_return(const gh_enemy202_move *,const uint8_t *);
static int r704_ranged_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int late_boss_ranged_return(const gh_enemy202_move *,const uint8_t *);
static int r806_phase8d_return(const gh_enemy202_move *,const uint8_t *);
static unsigned em08_em60_attack_owner(const gh_enemy202_move *,const uint8_t *,int);
static int r701_em26_appearance_end(const gh_enemy202_move *,const uint8_t *);
static int r700_em76_rear_owner(const gh_enemy202_move *, const uint8_t *);
static int r700_native15_owner(const gh_enemy202_move *, const uint8_t *, int);
static int r700_native16_owner(const gh_enemy202_move *, const uint8_t *);
static int r700_native17_owner(const gh_enemy202_move *, const uint8_t *);
static int r700_native17_return(const gh_enemy202_move *, const uint8_t *);
static int r700_native08_owner(const gh_enemy202_move *, const uint8_t *);
static int r700_native39_return(const gh_enemy202_move *,const uint8_t *);
static int r700_native3a_return(const gh_enemy202_move *,const uint8_t *);
static int r700_native08_return(const gh_enemy202_move *, const uint8_t *);
static int r700_native_buff_return(const gh_enemy202_move *,const uint8_t *);
static int r700_native_front_take_return(const gh_enemy202_move *,const uint8_t *);
static int r700_native_rear_take_return(const gh_enemy202_move *,const uint8_t *);
static inline int gh_r607_lighter_resource(const gh_actor_motion_bindings *);
#include "game_enemy_move_r701_wait.inc"

/* 43AC50/43AEE0 are keyed by the live dependency. A fixed EM42 or
 * EM06 pair consumes no random draw. Both 6B and 6C retain their call
 * through the original root-motion and sound tail after 2705D8. */
static unsigned later_recovery_row(unsigned dep, int six_c, unsigned draw)
{
  /* 43AC50/43AEE0 selects 23BDD8/23CC38 for EM0C and EM4F. */
  if(dep==0x20c||dep==0x24f)return 0x1f98+8*(draw&1u);
  /* Original23BB2C/C838 and23BE10/CC70, one genuine MT per call. */
  if (dep == 0x213 || dep == 0x217)
    return (draw & 1u) ? 0x2fa4 : 0x2fac;
  if (dep == 0x20e)
    return 0x2fbc + 8u * (draw % 3u);
  /* 43AC50/43AEE0[21F-202]:23BF24/23CD84, exactly one low-bit draw. */
  if (dep == 0x21f)
    return (draw & 1u) ? 0x35c0 : 0x34fc;
  /*43AC6C/43AEFC ->23BEF8/23CD58, one MT low bit. */
  if (dep == 0x209)
    return (draw & 1u) ? 0x34f4 : 0x34fc;
  /*23BE80/23CCE0: one low-bit MT choice, no fixed-pair shortcut. */
  if (dep == 0x224)
    return (draw & 1u) ? 0x18dc : 0x18e4;
  /* 23BD38 and 23CB98 use the low two bits of one draw. */
  if (dep == 0x279)
    return 0x2084 + 8u * (draw & 3u);
  if (dep == 0x207)
    return 0x17f8;
  /*23C090/23CF90: fixed row, no MT.*/
  if(dep==0x211||dep==0x226||dep==0x20f)return 0xf94;
  if (dep == 0x21d || dep == 0x22e)
    return (draw & 1u) ? 0x13e8 : 0x13f0;

  /* Actual23C0A0..23C164/23CFA0..23CFEC: fixed, zero MT. */
  if (dep >= 0x270 && dep <= 0x274) {
    static const unsigned rows[] = {0x2224, 0x2248, 0x2230, 0x2254, 0x223c};
    return rows[dep - 0x270];
  }

  switch (dep) {
  /* Actual ELF43AC50/43AEE0[23A-202] equal EM02 defaults. */
  case 0x23a:
    return six_c ? default_6c_rows[draw % DEFAULT_6C_COUNT] : default_6b_row(draw);
  case 0x242:
  case 0x243:
    return 0x36b8;
  case 0x206:
    return 0x1890;
  case 0x21a:
  case 0x21b:
  case 0x22c:
  case 0x22d:
  case 0x225:
  case 0x24d:
  case 0x248:
  case 0x24c:
    return draw & 1u ? 0x13e8 : 0x13f0;
  case 0x200:
  case 0x201:
  case 0x228:
  case 0x202:
  case 0x216:
  case 0x203:
  case 0x229:
  case 0x22a:
  case 0x24b:
    return six_c ? default_6c_rows[draw % DEFAULT_6C_COUNT] : default_6b_row(draw);
  default:
    return 0;
  }
}
static int r700_registered_walk_mirror(const gh_enemy202_move *,const uint8_t *);
static int later_recovery_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s->runtime.entry;
  const int six_c = s->pending_ai_pc == 0x23c620;
  /* The EM0F paired hold clears C1 flags at 23A094. 23D13C
   * reads 276468 again for F94, so retain the actor's own side. */
  /* The same 276468 mirror survives an EM24 combo into 6B/6C.
   * Use the walker's actual registered occurrence on both transitions. */
  const int wave = e && r700_registered_walk_mirror(s,p);
  const int mirrored = wave ? p[0x17c3]
                            : e && e->b.work && e->b.work->room == 0x803 && word(p + 0x564) == 0x22c &&
                                  gh_enemy_mixed_matches_runtime(&e->request, 0x803, 0x22c);
  if (!e || !e->b.work || !s->enemy || (!six_c && s->pending_ai_pc != 0x23b968) || p[0x2f7] ||
      (p[0x17c3]!=mirrored&&!(e&&e->b.work&&e->b.work->room==0x804&&
        gh_r804_entry_binding(&s->runtime.motion->b)&&p[0x17c3]<=1)&&
       !(gh_r802_take19_binding(&s->runtime.motion->b)&&p[0x17c3]<=1) &&
       !(gh_r600_reinforcement_resource(&s->runtime.motion->b) && p[0x17c3] <= 1) &&
       !(gh_r605_em11_resource(&s->runtime.motion->b)&&p[0x17c3]<=1) &&
       !(gh_r301_em0c_jump_resource(&s->runtime.motion->b)&&p[0x17c3]<=1) &&
       !r700_em26_heavy_recovery_source(s,p)&&!r700_wave_wall_getup_source(s,p)) ||
      word(p + 0x6ec) || word(p + 0x6f0) || s->enemy->timers.held || s->enemy->timers.room_weapon_handle ||
      s->enemy->timers.room_weapon_factory || s->enemy->timers.room_weapon_stage)
    return 0;
  const unsigned dep = word(p + 0x564);
  if ((dep == 0x200 && !gh_r201_wave456_resource(&s->runtime.motion->b)) ||
      !later_recovery_row(dep, six_c, 0))
    return 0;
  if(dep==0x209&&!gh_r702_em09_binding(&s->runtime.motion->b))return 0;
  if(dep==0x226&&!gh_r701_em26_resource(&s->runtime.motion->b)&&
     !gh_r700_em26_attack_resource(&s->runtime.motion->b))return 0;
  if(dep==0x20f&&!gh_r700_wave_walk_binding(&s->runtime.motion->b)&&
     !gh_r201_solo_resource(&s->runtime.motion->b))return 0;
  if (e->b.work->room == 0x600) {
    if (!r600_reinforcement_owner(s, p) || !gh_r600_reinforcement_resource(&s->runtime.motion->b) ||
        !positive_hp(p) || s->runtime.motion != &s->enemy->motion.motion ||
        s->runtime.entry != &s->enemy->entry || e->object.view.bytes != p)
      return 0;
  } else if (dep == 0x211) {
    if (!gh_r605_em11_resource(&s->runtime.motion->b) || !registered_stage6_owner(s, p) ||
        !registered_own_motion_resource(s) || !positive_hp(p) || (word(p + 0x16d4) & 0x20u) ||
        s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
        e->object.view.bytes != p)
      return 0;
  } else if (dep == 0x20c || dep == 0x24f) {
    if ((!gh_r805_em4f_attack_binding(&s->runtime.motion->b) &&
         !(dep == 0x20c && gh_r301_em0c_jump_resource(&s->runtime.motion->b))) ||
        !registered_stage6_owner(s, p) || !positive_hp(p) || !registered_own_motion_resource(s) ||
        (gh_r301_em0c_jump_resource(&s->runtime.motion->b) &&
         (e != &s->enemy->entry || e->object.view.bytes != p ||
          s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
          !registered_motion(&s->runtime) || invalid_registered_motion_witness(s))))
      return 0;
  } else if (dep == 0x279) {
    if (e->b.work->room != 0x804 || s->runtime.motion != &s->enemy->motion.motion ||
        e != &s->enemy->entry || e->object.view.bytes != p ||
        !gh_r804_entry_binding(&s->runtime.motion->b) || !registered_own_motion_resource(s) ||
        !registered_motion(&s->runtime) || !positive_hp(p))
      return 0;
  } else if (gh_r802_take19_binding(&s->runtime.motion->b)) {
    if (e != &s->enemy->entry || e->object.view.bytes != p ||
        s->runtime.motion != &s->enemy->motion.motion || !registered_motion(&s->runtime) ||
        !registered_own_motion_resource(s) || !positive_hp(p))
      return 0;
  } else if ((e->b.work->room == 0x703 && dep == 0x21f && gh_enemy_entry_is_em1f_combatant(e)) ||
             /* EM3A contains the EM42/43 wait at 36B8. The runtime
              * dependency is selected after texture exchange (23BB68/23C874). */
             (e->b.work->room == 0x802 && (dep == 0x242 || dep == 0x243) &&
              gh_enemy_stage8_is_cem00_entry(&e->request, 0x802) && e->resource.kind == 0x23a &&
              e->resource.file_extent_known && e->resource.file_extent == 5620864u &&
              e->initialize.model.model.part_count == 40) ||
             gh_r700_wave_walk_binding(&s->runtime.motion->b) ||
             gh_r700_em24_recovery_binding(&s->runtime.motion->b) ||
             gh_r201_wave456_resource(&s->runtime.motion->b) ||
             gh_r205_carrier_resource(&s->runtime.motion->b) ||
             gh_r201_solo_resource(&s->runtime.motion->b) ||
             e->b.work->room == 0x702 || e->b.work->room == 0x607 || e->b.work->room == 0x701 ||
             gh_enemy_mixed_is_cem00_entry(&e->request, e->b.work->room)) {
    if (!wave && !registered_stage6_owner(s,p))
      return 0;
  } else {
    if (e->b.work->room == 0x500 || !gh_enemy_stage5_is_cem00_entry(&e->request, e->b.work->room) ||
        e != &s->enemy->entry || e->object.view.bytes != p || half(p + 0x640) != e->request.entry_number ||
        !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
        !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model))
      return 0;
    unsigned occurrence = 0;
    uint32_t expected = e->request.dependency_kind;
    gh_enemy_texture_exchange_selection_002082c0(expected, e->request.dependency_flags, &occurrence,
                                                 &expected);
    if (dep != expected)
      return 0;
  }
  const unsigned stage = s->substate67_stage, phase = six_c ? 0x6c : 0x6b;
  const int resumed =
      s->substate67_phase == phase && ((stage >= 106 && stage <= 109) || (stage >= 5 && stage <= 32));
  if (!resumed && half(p + 0x2f4) != (phase << 8))
    return 0;
  if (!resumed && !p[0x2f6])
    return 1;
  if ((!resumed && p[0x2f6] != 1) || !registered_motion_invocation(s,0,10,2u*p[0x17c3],1,
      dep!=0x211&&!gh_r506_native_resource(&s->runtime.motion->b)&&!gh_r301_em0c_jump_resource(&s->runtime.motion->b)&&
      gh_enemy_mixed_is_cem00_entry(&e->request,e->b.work->room)?0:1))
    return 0;
  for (unsigned i = 0; i < DEFAULT_6C_COUNT; ++i)
    if (bound_recovery_row(s, later_recovery_row(dep, six_c, i)))
      return 1;
  return 0;
}

enum { MELEE_FOLLOWUP_STAGE=169, GRAB_FOLLOWUP_STAGE=180 };
static int r703_em1f_attack_owner(const gh_enemy202_move *,const uint8_t *,int);
static int em42_attack_owner(const gh_enemy202_move *, const uint8_t *);
#include "game_enemy_r703_recovery_sound.h"
#include "game_enemy_r804_recovery_sound.h"
#include "game_enemy_r204_recovery_sound.h"
/*447380[265-202]->2748E4: one MT&3 chooses10/11/14/15. */
int gh_enemy_r704_recovery_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!m || !q || !gh_enemy_r704_model(m) || !m->motion_owner || !m->enemy_entry->reaction_move)
    return 0;
  const gh_enemy202_move *s = m->enemy_entry->reaction_move;
  const uint8_t *p = m->root.bytes;
  if (s->runtime.entry != m->enemy_entry || s->runtime.motion != m->motion_owner ||
      (s->pending_ai_pc != 0x23b968 && s->pending_ai_pc != 0x23c620) || s->substate67_stage != 109 ||
      s->substate67_phase != (s->pending_ai_pc == 0x23c620 ? 0x6c : 0x6b) || q != &s->reaction_sound ||
      q->model != m || q->actor != &m->enemy_entry->object.view || q->bank != 1 || q->other_actor ||
      q->part || q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || memcmp(q->sequence_record, (const uint8_t[12]){0}, 12) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
      !completed_registered_motion_call(s, 0, 10, 0) || p[0x17c3] || p[0x2f7] || !(half(p + 0x3ac) & 3u) ||
      word(p + 0x5f0) || half(p + 0x424))
    return 0;
  if (!(bound_recovery_row(s, 0x3770) || bound_recovery_row(s, 0x372c) ||
        (s->pending_ai_pc == 0x23c620 && bound_recovery_row(s, 0x3768))))
    return 0;
  return q->program == 10 || q->program == 11 || q->program == 14 || q->program == 15;
}
/*23C5F4/23D3E4: real direct2744E0 recovery tail on EM79. */
int gh_enemy_r201_operator_recovery_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!m || !q || !m->enemy_entry || !m->motion_owner || !gh_r201_operator206_resource(&m->motion_owner->b))
    return 0;
  const gh_enemy202_move *s = m->enemy_entry->reaction_move;
  if (!s || !s->enemy || s->runtime.entry != m->enemy_entry || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != m->motion_owner || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || !later_recovery_owner(s, m->root.bytes) ||
      (s->pending_ai_pc != 0x23b968 && s->pending_ai_pc != 0x23c620) || s->substate67_stage != 109 ||
      !bound_recovery_row(s, 0x1890) || !completed_registered_motion_call(s, 0, 10, 0) ||
      q != &s->reaction_sound || q->model != m || q->actor != &m->enemy_entry->object.view ||
      q->bank != 1 || q->other_actor || q->part || q->argument7 || q->argument8 || q->sequence_owner ||
      q->sequence_record_index || q->sequence_surface ||
      memcmp(q->sequence_record, (const uint8_t[12]){0}, 12) || half(m->root.bytes + 0x424))
    return 0;
  return q->program == 10 || q->program == 11;
}
/* Original23C5F4/23D3E4: synchronous local10/11 after a real carrier wait. */
int gh_enemy_r205_carrier_recovery_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!m || !q || !m->enemy_entry || !m->motion_owner || !gh_r205_carrier_resource(&m->motion_owner->b))
    return 0;
  const gh_enemy202_move *s = m->enemy_entry->reaction_move;
  const uint8_t *p = m->root.bytes;
  if (!s || !s->enemy || s->runtime.entry != m->enemy_entry || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != m->motion_owner || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || s->substate67_stage != 109 ||
      (s->pending_ai_pc != 0x23b968 && s->pending_ai_pc != 0x23c620) ||
      (!m->enemy_entry->request.entry_number && !gh_r205_carrier_368(&s->runtime.motion->b)) ||
      !gh_r205_carrier_parameters(&s->runtime.motion->b, s->runtime.motion->motion.offset,
                                  s->runtime.motion->sequence_offset, s->runtime.motion->start_frame_bits,
                                  s->runtime.motion->blend_frames, s->runtime.motion->flags) ||
      !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) || q != &s->reaction_sound ||
      q->model != m || q->actor != &m->enemy_entry->object.view || q->bank != 1 || q->other_actor ||
      q->part || q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || memcmp(q->sequence_record, (const uint8_t[12]){0}, 12) || half(p + 0x424))
    return 0;
  return q->program == 10 || q->program == 11;
}
int gh_enemy_r201_guard_recovery_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!m || !q || !m->enemy_entry || !m->motion_owner || !gh_r201_wave456_resource(&m->motion_owner->b) ||
      m->enemy_entry->request.entry_number > 5)
    return 0;
  const gh_enemy202_move *s = m->enemy_entry->reaction_move;
  if (!s || !s->enemy || s->runtime.entry != m->enemy_entry || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != m->motion_owner || s->runtime.motion != &s->enemy->motion.motion ||
      !later_recovery_owner(s, m->root.bytes) || s->substate67_stage != 109 ||
      !completed_registered_motion_call(s, 0, 10, 2u * m->root.bytes[0x17c3]) || q != &s->reaction_sound ||
      q->model != m || q->actor != &m->enemy_entry->object.view || q->bank != 1 || q->other_actor ||
      q->part || q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || memcmp(q->sequence_record, (const uint8_t[12]){0}, 12) ||
      half(m->root.bytes + 0x424))
    return 0;
  return q->program == 10 || q->program == 11;
}
int gh_enemy_r804_recovery_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!m || !q || !m->enemy_entry || !m->motion_owner || !gh_r804_entry_binding(&m->motion_owner->b))
    return 0;
  const gh_enemy202_move *s = m->enemy_entry->reaction_move;
  if (!s || s->runtime.entry != m->enemy_entry || s->runtime.motion != m->motion_owner ||
      !later_recovery_owner(s, m->root.bytes) || s->substate67_stage != 109 || q != &s->reaction_sound ||
      q->model != m || q->actor != &m->enemy_entry->object.view || q->bank != 1 || q->other_actor ||
      q->part || q->argument7 || q->argument8 || q->sequence_owner || q->sequence_record_index ||
      q->sequence_surface || memcmp(q->sequence_record, (const uint8_t[12]){0}, 12))
    return 0;
  return !half(m->root.bytes + 0x424) && (q->program == 10 || q->program == 11);
}
/* Original23C5F4/23D3E4 ->2744E0, actual direct reaction call. */
int gh_enemy_r703_em1f_recovery_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  if (!m || !q || !m->enemy_entry || !m->enemy_entry->reaction_move || !m->work || m->work->room != 0x703)
    return 0;
  const gh_enemy202_move *s = m->enemy_entry->reaction_move;
  const uint8_t *p = m->root.bytes;
  return s->runtime.entry == m->enemy_entry && s->runtime.motion == m->motion_owner &&
         word(p + 0x564) == 0x21f && later_recovery_owner(s, p) &&
         (bound_recovery_row(s, 0x34fc) || bound_recovery_row(s, 0x35c0)) && s->substate67_stage == 109 &&
         q == &s->reaction_sound && q->model == m && q->actor == &m->enemy_entry->object.view &&
         q->bank == 1 && !q->other_actor && !q->part && !q->argument7 && !q->argument8 &&
         !q->sequence_owner && !q->sequence_record_index && !q->sequence_surface &&
         !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12) && !word(p + 0x424) &&
         (q->program == 10 || q->program == 11);
}

static int r700_em0f_attack_owner(const gh_enemy202_move *,const uint8_t *);
static int r700_em0f63_owner(const gh_enemy202_move *,const uint8_t *);
static int r701_em2a_attack_owner(const gh_enemy202_move *, const uint8_t *, int);
static int r701_em03_family_grab_owner(const gh_enemy202_move *, const uint8_t *);
static int r700_native_grab_owner(const gh_enemy202_move *,const uint8_t *);
static int r700_native05_owner(const gh_enemy202_move *,const uint8_t *);
static int registered_r700_em0d_hurt_call(const gh_enemy202_move *);
static int registered_r700_em0d_counter_call(const gh_enemy202_move *);
static int r700_native_chase_sample(const gh_enemy202_move *,const uint8_t *);
static int registered_r103_md1_stun_motion(const gh_enemy202_move *,const uint8_t *);
#include "game_enemy_move_r201_guard_attack.inc"
#include "game_enemy_move_r205_carrier_attack.inc"
#include "game_enemy_move_r205_carrier_combo.inc"
#include "game_enemy_move_r205_em1a.inc"
static int r205_carrier_step_end(const gh_enemy202_move *, const uint8_t *);
#include "game_actor_motion_r205_carrier_small_hurt.h"
#include "game_enemy_move_r201_solo_turn.inc"
#include "game_enemy_r302_signal8f.h"
#include "game_actor_motion_r507_em42.h"
static int r507_em42_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->enemy->entry.object.view.bytes == p && gh_r507_em42_resource(&s->runtime.motion->b) &&
         registered_motion(&s->runtime) && registered_own_motion_resource(s) && positive_hp(p) &&
         !invalid_registered_motion_witness(s) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
         !s->enemy->timers.held && !s->enemy->timers.loose && !s->enemy->timers.room_weapon_handle &&
         !s->enemy->timers.room_weapon_factory && !s->enemy->timers.room_weapon_stage;
}
#include "game_enemy_move_choose_after_substate_002705d8.inc"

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

#include "game_enemy_r704_move.inc"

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

static int r202_escort_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int r700_wave_attack_owner(const gh_enemy202_move *, const uint8_t *);
static gh_actor_motion_status r700_wave_attack_choice(gh_enemy202_move *, uint8_t *, float, float, unsigned,
                                                      int *);
static int r700_em24_native_range_c1(const gh_enemy202_move *, const uint8_t *);
static gh_actor_motion_status em05_attack_choice_00265808(gh_enemy202_move *, uint8_t *, float, float,
                                                          unsigned, int *);
static int r700_native_handoff_call(const gh_enemy202_move *,const uint8_t *);
static int em75_76_walk_handoff(const gh_enemy202_move *, const uint8_t *);
static gh_actor_motion_status arena_explosive_escape_0026e258(gh_enemy202_move *,uint8_t *,int *);

/* Registered R200201/MD1 uses213794 independently of its EMS stamp.
 * Reject typed equipment even when its guest pointer is represented by0.
 * A resumed phase1 owns the completed C0 C1 and its original side. */
#include "game_actor_motion_r200_em1a_group.h"
#include "game_actor_motion_r200_at07_goto.h"
static int registered_r200_em01_approach(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
    s->runtime.timers!=&s->enemy->timers||s->runtime.entry->object.view.bytes!=p||
    !gh_actor_motion_r200_em01_approach_owner(&s->runtime.motion->b)||invalid_registered_motion_witness(s))return 0;
 const gh_enemy_timers *t=s->runtime.timers;
 if(t->held||t->room_weapon_factory||t->room_weapon_handle||t->room_weapon_stage||t->room_weapon_drop_stage)return 0;
 const gh_actor_motion_call *c=&s->substate67_motion;
 if(half(p+0x2f4)==0x0600&&!p[0x2f6]&&!p[0x2f7]){
    if(c->active&&!c->complete)return s->pending_ai_pc==0x213710&&s->substate67_stage==72&&
       s->substate67_phase<=1&&c->current==s->runtime.motion&&
       gh_actor_motion_r200_em01_approach_owner(&c->next)&&c->next.model==s->runtime.motion->b.model&&
       !c->start_frame_bits&&c->blend_frames==10&&c->flags==2u*s->substate67_phase&&c->release_previous&&
       recovery_call_has_row(s,0xc0);
    return 1;
 }
 if(!((half(p+0x2f4)==0x0600&&p[0x2f6]==1&&!p[0x2f7])||
      (s->pending_ai_pc==0x213710&&s->substate67_stage>=74&&s->substate67_stage<=81)))return 0;
 const gh_actor_motion *m=s->runtime.motion;
 return !(m->original_call.flags&~2u)&&completed_registered_motion_call(s,0,10,m->original_call.flags)&&
    bound_recovery_row(s,0xc0);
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
        if((int32_t)word(manager+0x530)>0){
            const gh_actor_motion_status status=arena_explosive_escape_0026e258(s,p,chosen);
            if(status||*chosen)return status;
        }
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

/* Original 2DDAB0 uses the room weapon list in insertion order. The
 * approach search skips weapons already reserved by another enemy; pickup
 * mode skips that timer gate while retaining the eligibility and ray tests. */
static gh_actor_motion_status find_ground_weapon_002ddab0(gh_enemy202_move *s,
    float max_range_sq,int pickup,gh_player_target *found,float target[3])
{
  const gh_enemy_actor *enemy = s->enemy;
  const gh_player_target_bindings *b = &s->targets;
  if (b->pools != enemy->b.entry.pools || b->actors != enemy->b.actors || b->player != s->player ||
      !b->resolve)
    return stop(s, 0x2ddab0, GH_ACTOR_MOTION_UNSUPPORTED);
  float origin[3];
  if (!position(&enemy->entry.object.view, origin))
    return stop(s, 0x2ddab0, GH_ACTOR_MOTION_BOUNDS);
  uint32_t pc = 0;
  const gh_player_target_status status =
      gh_ground_weapon_from_002ddab0(b, origin, max_range_sq, pickup, found, target, &pc);
  return !status ? GH_ACTOR_MOTION_OK
                 : stop(s, pc ? pc : 0x2ddab0,
                        status == GH_PLAYER_TARGET_NUMERIC  ? GH_ACTOR_MOTION_BOUNDS
                        : status == GH_PLAYER_TARGET_CALLEE ? GH_ACTOR_MOTION_CALLEE
                                                            : GH_ACTOR_MOTION_UNSUPPORTED);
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
#include "game_enemy_move_r702_native.inc"
static int registered_em02_equipped_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    if(r702_armed_owner(s,p))return 1;
    if (s && s->enemy && s->runtime.entry == &s->enemy->entry &&
        s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
        s->runtime.entry->object.view.bytes == p && gh_r607_3b7_resource(&s->runtime.motion->b) &&
        registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
        !invalid_registered_motion_witness(s))
      return 1;
    if (s && s->enemy && s->runtime.entry == &s->enemy->entry &&
        s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
        s->runtime.entry->object.view.bytes == p && gh_r301_cannon_armed_resource(&s->runtime.motion->b) &&
        registered_own_motion_resource(s) && registered_motion(&s->runtime) &&
        !invalid_registered_motion_witness(s))
      return 1;
    if (s && s->enemy && s->runtime.entry == &s->enemy->entry &&
        s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
        s->runtime.entry->object.view.bytes == p && registered_motion(&s->runtime) &&
        registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
        gh_enemy_r204_3b7_group_model(s->runtime.motion->b.model))
      return 1;
    if(s && s->enemy && gh_r501_deck_native_binding(&s->runtime.motion->b) &&
       gh_enemy_timers_weapon_kind(s->runtime.timers)==0x368 && registered_stage6_owner(s,p) &&
       !invalid_registered_motion_witness(s) && registered_own_motion_resource(s))return 1;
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
    case 0x213710:return bound_recovery_row(s,attached?
        ((gh_enemy_r204_3b7_group_model(s->runtime.motion->b.model)||
          gh_r607_3b7_resource(&s->runtime.motion->b))?0x4f4:0x4b8):0x660);
    case 0x213ea8:return bound_recovery_row(s,attached?0x45c:0x658);
    case 0x214298:
        if((attached&&s->runtime.entry->request.dependency_kind==0x200&&
            gh_enemy_r204_3b7_group_model(s->runtime.motion->b.model))||
           r702_armed_owner(s,s->runtime.entry->object.view.bytes))return bound_recovery_row(s,0xdc)||bound_recovery_row(s,0xe4);
        return bound_recovery_row(s,0x67c)||bound_recovery_row(s,0x684);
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

/*26368C tests +6EC only. Item8's registered OM366 is an independent
 * attachment and must not enter the right-hand armed-choice table, even
 * when 211C08/2130C8/213710 has already selected the next state. */
static int r200_em1a_independent_shield(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p ||
      (!gh_r200_em1a_group_resource(&s->runtime.motion->b)&&!gh_r205_em1a_resource(&s->runtime.motion->b)))
    return 0;
  const gh_actor_model *m = s->runtime.motion->b.model;
  const gh_enemy_weapon_init *h = gh_enemy_timers_held_weapon(s->runtime.timers);
  return h && h->weapon && h->weapon->kind == 0x366 && gh_enemy_entry_model_requests_weapon(m, 0x366) &&
         h->parent == &s->runtime.entry->object.view && h->parent_model == m && h->attach_stage == 5 &&
         h->weapon->bindings.work == m->work && h->weapon->bindings.pools == m->pools &&
         h->model.external_owner == h && h->model.external_parent == m &&
         h->model.external_parent_index == (p[0x17c3] ? 10u : 16u);
}

#include "game_actor_motion_r200_em1a_combat.h"
/* Both native21A controllers inspect the right-hand slot, while the
 * independently registered item8 shield remains attached to its own hand. */
static int r200_em1a_combat_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p ||
      (!gh_r200_em1a_group_resource(&s->runtime.motion->b)&&!gh_r205_em1a_resource(&s->runtime.motion->b)) ||
      !positive_hp(p) || invalid_registered_motion_witness(s) || s->runtime.timers->loose ||
      s->runtime.timers->room_weapon_factory || s->runtime.timers->room_weapon_handle ||
      s->runtime.timers->room_weapon_stage || s->runtime.timers->room_weapon_drop_stage)
    return 0;
  return !s->runtime.timers->held || r200_em1a_independent_shield(s, p);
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
#include "game_enemy_move_r202_ai.inc"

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
    const gh_actor_motion *motion = entry->initialize.model.model.motion_owner;
    const int r301 = motion && motion->b.model == &entry->initialize.model.model &&
                     gh_r301_em0c_jump_resource(&motion->b);
    if ((!r301 && (!gh_enemy_entry_model_is_r200(&entry->initialize.model.model) ||
                   entry->request.dependency_kind != 0x20c || entry->request.entry_number != 0x0c)) ||
        word(entry->object.view.bytes + 0x564) != 0x20c)
      return GH_ACTOR_MOTION_UNSUPPORTED;
    if(!isfinite(distance_squared)||distance_squared<0||!isfinite(target_angle))
        return GH_ACTOR_MOTION_BOUNDS;
    if(ordered_abs(target_angle)>number(0x4016cbe4u)&&distance_squared<number(0x40c80000u)){
        enemy_decision(entry->object.view.bytes,0,0x44,0);
        *chosen=1;
    }
    return GH_ACTOR_MOTION_OK;
}

static int em08_em60_attack_choice(const gh_enemy202_move *,const uint8_t *);
static int late_boss_choice_owner(const gh_enemy202_move *,const uint8_t *);
static int late_boss_approach_choice(const gh_enemy202_move *,const uint8_t *);
static int late_boss_sidestep_choice(const gh_enemy202_move *,const uint8_t *);
static gh_actor_motion_status late_boss_rear_choice(gh_enemy202_move *,uint8_t *,float,float,int *);
static gh_actor_motion_status late_boss_unarmed_choice(gh_enemy202_move *,uint8_t *,float,float,unsigned,gh_game_mt,int *);

/* Real211C08 can retain3420 after2705D8 clears C1. Authenticate
 * the issued own call before the common262AA8 timers and range selector. */
/* Same original214A34 resource family; retain each existing factory proof.*/
static int r802_sidestep_owner(const gh_enemy202_move *s, const uint8_t *p, int tail)
{
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      (!gh_r802_take19_binding(&s->runtime.motion->b) &&
       !gh_r700_em24_recovery_binding(&s->runtime.motion->b) &&
       !gh_r700_wave_walk_binding(&s->runtime.motion->b) &&
       !gh_r600_reinforcement_binding(&s->runtime.motion->b)) || !registered_motion(&s->runtime) ||
      !registered_own_motion_resource(s) || !positive_hp(p) || p[0x17c3] > 1 || word(p + 0x6ec) ||
      word(p + 0x6f0) || s->enemy->timers.held || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle || s->enemy->timers.room_weapon_factory ||
      s->enemy->timers.room_weapon_stage ||
      (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
       !(!tail && !p[0x2f6] && completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3]) &&
         bound_recovery_row(s, gh_enemy_home_row(word(p + 0x564), 0, 0, 0)))))
    return 0;
  const unsigned dep = word(p + 0x564), side = (p[0x2f7] == 1) ^ p[0x17c3];
  /* 2147D0 calls 2705D8 before the final attack selection. On
   * that path the new idle/turn selector no longer says which side
   * was sampled. The completed own motion/sequence still does. */
  const int ended = tail && s->pending_ai_pc == 0x2147d0 && s->substate67_stage == 109 && p[0x436] &&
                    (!word(p + 0x2f4) || word(p + 0x2f4) == 0x800);
  const int pair = bound_recovery_row(s, gh_enemy_sidestep_row(dep, side, 0)) ||
                   ((p[0x2f7] == 2 || ended) && bound_recovery_row(s, gh_enemy_sidestep_row(dep, !side, 0)));
  if (tail)
    return s->pending_ai_pc == 0x2147d0 && (s->substate67_stage == 106 || s->substate67_stage == 109) &&
           (half(p + 0x2f4) == 0x900 || !word(p + 0x2f4) || word(p + 0x2f4) == 0x800) && pair;
  if (half(p + 0x2f4) != 0x900 || p[0x2f6] > 1 || p[0x2f7] > 2)
    return 0;
  return p[0x2f6] ? pair
                  : (((gh_r700_wave_walk_binding(&s->runtime.motion->b) ||
                       gh_r700_em24_recovery_binding(&s->runtime.motion->b)) &&
                      (bound_recovery_row(s, gh_r701_walk_row(dep, 0x500)) ||
                       bound_recovery_row(s, gh_r701_walk_row(dep, 0x600)) ||
                       /*The signed native home branch also retains D18;
                        *the positive D20 predecessor was already accepted. */
                       bound_recovery_row(s, gh_enemy_home_row(dep, 1, 1, 0)))) ||
                     gh_r802_take19_pair(s->runtime.motion, NULL) ||
                     bound_recovery_row(s, gh_enemy_home_row(dep, 0, 0, 0)) ||
                     bound_recovery_row(s, gh_enemy_home_row(dep, 1, 0, 0)) ||
                     bound_recovery_row(s, (unsigned)gh_enemy_chase_motion_row_00213ea8(dep)));
}
static int stage7_sidestep_owner(const gh_enemy202_move*s,const uint8_t*p)
{
  if(r802_sidestep_owner(s,p,0))return 1;
  if(r501_deck_sidestep_owner(s,p))return 1;
  if (!s || !s->enemy ||
      (!gh_r703_sidestep_resource(&s->runtime.motion->b) && !gh_r702_em09_binding(&s->runtime.motion->b)) ||
      !registered_stage6_owner(s, p) || half(p + 0x2f4) != 0x900 || p[0x2f6] > 1 || p[0x2f7] > 2 ||
      p[0x17c3] || word(p + 0x6ec) || word(p + 0x6f0) || gh_enemy_timers_weapon_kind(&s->enemy->timers) ||
      !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  if (p[0x2f6])
    return bound_recovery_row(s, gh_enemy_sidestep_row(word(p + 0x564), p[0x2f7] == 1, 0)) ||
           (p[0x2f7] == 2 && bound_recovery_row(s, 0x343c));
  return bound_recovery_row(s, 0x3418) || bound_recovery_row(s, 0x3420) || bound_recovery_row(s, 0x3430);
}
/* Original2149E4/214A00 unarmed EM0D MD0/MD4 pair. */
static int r600_sidestep_owner(const gh_enemy202_move *s, const uint8_t *p, int issued)
{
  if (!s || !s->runtime.motion || !p || !r600_reinforcement_owner(s, p) || !positive_hp(p) ||
      invalid_registered_motion_witness(s) || s->runtime.motion != &s->enemy->motion.motion ||
      p != s->enemy->entry.object.view.bytes || half(p + 0x2f4) != 0x900 || p[0x2f6] > 1 || p[0x2f7] > 2)
    return 0;
  if (!issued)
    return !p[0x2f6] || r600_sidestep_owner(s, p, 1);
  return p[0x2f6] == 1 && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, gh_enemy_sidestep_row(word(p + 0x564), (p[0x2f7] == 1) ^ p[0x17c3], 0)) ||
          (p[0x2f7] == 2 &&
           bound_recovery_row(s,
                              gh_enemy_sidestep_row(word(p + 0x564), !((p[0x2f7] == 1) ^ p[0x17c3]), 0))));
}
static int stage7_sidestep_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s && s->pending_ai_pc == 0x2147d0 && (s->substate67_stage == 106 || s->substate67_stage == 109) &&
      r600_sidestep_owner(s, p, 1) && !s->runtime.motion->step_stage &&
      !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending &&
      (s->substate67_stage == 109 || p[0x436] == 1))
    return 1;
  if(r802_sidestep_owner(s,p,1))return 1;
  if(s && (s->substate67_stage==106 || s->substate67_stage==109) && r501_deck_sidestep_owner(s,p))return 1;
  if (!s || !s->enemy || s->pending_ai_pc != 0x2147d0 ||
      (s->substate67_stage != 106 && s->substate67_stage != 109))
    return 0;
  if (stage7_sidestep_owner(s, p) && p[0x2f6] == 1)
    return 1;
  return (!word(p + 0x2f4) || word(p + 0x2f4) == 0x800) &&
         (gh_r703_sidestep_resource(&s->runtime.motion->b) ||
          gh_r702_em09_binding(&s->runtime.motion->b)) &&
         registered_stage6_owner(s, p) && !p[0x17c3] && !word(p + 0x6ec) && !word(p + 0x6f0) &&
         !gh_enemy_timers_weapon_kind(&s->enemy->timers) && completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, 0x343c) || bound_recovery_row(s, 0x3444));
}

static int r703_em1f_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (r703_phase4_choice(s, p))
    return 1;
  /*245B24, distinct from phase3's245E14 and phase5's245FEC.
   * Only the genuine primary's completed3538/353C phase1 may choose here. */
  if (s && s->pending_ai_pc == 0x245a18 && s->substate67_stage == 234 && word(p + 0x2f4) == 0x00018b00u &&
      r703_em1f_split_owner(s, p) && completed_registered_motion_call(s, 0, 3, 0) &&
      bound_recovery_row(s, 0x3538))
    return 1;
  if (s && s->pending_ai_pc == 0x245a18 && s->substate67_stage == 244 && p[0x2f6] == 3 &&
      r703_split_recovery(s, p))
    return 1;
  if (!s || !s->enemy || !s->runtime.entry || s->runtime.entry->b.work->room != 0x703 ||
      word(p + 0x564) != 0x21f || !gh_enemy_entry_is_em1f_combatant(s->runtime.entry) ||
      !registered_stage6_owner(s, p) || p[0x17c3] > 1 || word(p + 0x6ec) || word(p + 0x6f0) ||
      s->runtime.timers->held || s->runtime.timers->room_weapon_handle)
    return 0;
  /*2146F4's ended turn and214758's variant-zero opportunity retain
   * the exact344C/3454 invocation through the existing stage selector. */
  if (stage_turn_choice(s, p))
    return 1;
  if (s->pending_ai_pc == 0x2147d0 && (s->substate67_stage == 106 || s->substate67_stage == 109) &&
      completed_registered_motion_call(s, 0, 10, 0) && !p[0x17c3] &&
      (bound_recovery_row(s, 0x343c) || bound_recovery_row(s, 0x3444)) &&
      ((half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 2) || !word(p + 0x2f4) ||
       word(p + 0x2f4) == 0x800))
    return 1;
  /*214184 chooses after a wrapped chase sample;2141EC also chooses
   * while the same live clip is running when variant0 distance squared>9.
   * Both EM1F owners use435858's3428/342C, including260890 children.
   * Keep this receipt when the first choice already wrote idle. */
  if (s->pending_ai_pc == 0x213ea8 && !s->runtime.timers->loose &&
      !s->runtime.timers->room_weapon_factory && !s->runtime.timers->room_weapon_stage &&
      !s->runtime.timers->room_weapon_drop_stage && p[0x1864] <= 1) {
    const gh_actor_motion *m = s->runtime.motion;
    const unsigned state = half(p + 0x2f4);
    const int wrapped = m->motion.frames && stride_wrapped(m, p, m->motion.frames);
    if (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x3428) &&
        !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
        completed_interval_sample(m, p, 0) &&
        ((state == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1 &&
          ((s->substate67_stage == 203 && wrapped) ||
           (s->substate67_stage == 207 && !p[0x2f7] && isfinite(number(word(p + 0x618))) &&
            number(word(p + 0x618)) > 9.0f))) ||
         (!word(p + 0x2f4) && s->substate67_stage == 207 && wrapped)))
      return 1;
  }
  /*213C74 and212670 can reach the same selector before idle. Their
  * existing certificates retain the issued3430/3420 pair and SEQ sample. */
  if (registered_creep_attack(s, p) || (s->substate67_stage == 79 && r206_approach_sample(s, p)))
    return 1;
  if (s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && half(p + 0x2f4) == 0 && p[0x2f6] <= 3 &&
      !p[0x2f7])
    return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
           (bound_recovery_row(s, 0x3418) || bound_recovery_row(s, 0x3420)) &&
           completed_interval_sample(s->runtime.motion, p, 0);
  if (s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 206 && r703_em1f_combo_owner(s, p) &&
      (half(p + 0x3ac) & 0x10u))
    return 1;
  return s->pending_ai_pc == 0x21a538 && s->substate67_stage == MELEE_FOLLOWUP_STAGE &&
         r703_em1f_attack_owner(s, p, 1) && (half(p + 0x3ac) & 0x10u);
}
#include "game_enemy_move_r603_team_choice.inc"

/* 212B30's real attached44C/454 C1 reaches262AA8 before selector writes.
 * The existing native range code keeps all timers, MT and weapon thresholds. */
/* R205 REL1A0 keeps the authored201/1 ->228 and202/1 ->229
 * exchanges. Their native range chooser is the same original call as R200,
 * but the room registry and real368 equipment must remain the R205 ones. */
static int r205_carrier_step(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x2147d0 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.timers != &s->enemy->timers || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.entry->object.view.bytes != p || half(p + 0x2f4) != 0x900 || p[0x2f6] > 1 ||
      p[0x2f7] > 2 || (!gh_r205_carrier_resource(&s->runtime.motion->b)&&!gh_r301_cannon_armed_resource(&s->runtime.motion->b)) || !positive_hp(p) ||
      p[0x17c3] > 1 || !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) || word(p + 0x6ec) || word(p + 0x6f0) ||
      s->enemy->timers.loose || s->enemy->timers.room_weapon_handle)
    return 0;
  const int armed = word(p + 0x564) == 0x229;
  if (armed ? (!gh_r205_carrier_368(&s->runtime.motion->b)&&!gh_r301_cannon_armed_resource(&s->runtime.motion->b)) : s->enemy->timers.held != NULL)
    return 0;
  if (!p[0x2f6])
    return bound_recovery_row(s, armed ? 0x44c : 0x98) || bound_recovery_row(s, armed ? 0x454 : 0xb0);
  return gh_r301_armed_move_parameters(&s->runtime.motion->b,s->runtime.motion->motion.offset,
                                      s->runtime.motion->sequence_offset,0,10,0)||
gh_r205_carrier_parameters(&s->runtime.motion->b, s->runtime.motion->motion.offset,
                                    s->runtime.motion->sequence_offset, 0, 10, 2u * p[0x17c3]);
}
static int r205_carrier_step_end(const gh_enemy202_move *s, const uint8_t *p)
{
  return s->substate67_stage == 106 && p[0x2f6] == 1 && p[0x2f7] < 2 && r205_carrier_step(s, p) &&
         r702_issued_attack_ended_sample(s->runtime.motion, p);
}
static unsigned r205_carrier_choice_source(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s && s->substate67_stage == 109 && p[0x2f6] == 1 && r205_carrier_step(s, p) &&
      completed_interval_sample(s->runtime.motion, p, 0))
    return word(p + 0x564) == 0x229 ? 2 : 1;
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p ||
      (!gh_r205_carrier_resource(&s->runtime.motion->b)&&!gh_r301_cannon_armed_resource(&s->runtime.motion->b)) ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || p[0x17c3] > 1 || p[0x2f7] ||
      word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x708) || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle || s->enemy->timers.room_weapon_factory ||
      s->enemy->timers.room_weapon_stage || s->runtime.motion->step_stage ||
      s->runtime.motion->sequence_stage || s->runtime.motion->sequence_pending ||
      !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) ||
      !completed_interval_sample(s->runtime.motion, p, 0))
    return 0;
  const unsigned armed = word(p + 0x564) == 0x229;
  if (armed) {
    if (!gh_r205_carrier_368(&s->runtime.motion->b)&&!gh_r301_cannon_armed_resource(&s->runtime.motion->b))
      return 0;
  } else if (s->enemy->timers.held || word(p + 0x6e4) || word(p + 0x6e8))
    return 0;
  unsigned row = 0;
  if (s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !half(p + 0x2f4) && p[0x2f6] <= 3) {
    row = p[0x2f6] >= 2 ? (armed ? 0x454 : 0xb0) : (armed ? 0x44c : 0x98);
    /* 212634 clears phase before entering the same range selector. */
    if (!p[0x2f6] && (bound_recovery_row(s, armed ? 0x454 : 0xb0)))
      return armed ? 2u : 1u;
  } else if (s->pending_ai_pc == 0x213710 && s->substate67_stage == 79 && half(p + 0x2f4) == 0x600 &&
             p[0x2f6] == 1)
    row = armed ? 0x4b8 : 0xc0;
  else if (s->pending_ai_pc == 0x2130c8 && s->substate67_stage == 188 && half(p + 0x2f4) == 0x500 &&
           p[0x2f6] == 1)
    row = armed ? 0x454 : 0xb0;
  return row && bound_recovery_row(s, row) ? (armed ? 2u : 1u) : 0;
}

static int r200_em29_368_idle_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !half(p + 0x2f4) &&
         (p[0x2f6] == 1 || p[0x2f6] == 3) && !p[0x2f7] && positive_hp(p) &&
         !invalid_registered_motion_witness(s) && gh_r200_em29_368_wait_bound(s->runtime.motion) &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
         !s->runtime.motion->sequence_pending;
}
#include "game_enemy_move_r301_em0c_choice.inc"

/* R408 REL388 releases the real leader from its authored bridge goto.
 * Keep the original request54000000/live44000000 identity separate from
 * zero-flag R402 placements. Both dispatch TXE240 through263584/2638B4;
 *444BD0[240-205] is268034 (no far attack), not the generic18/9-distance leaf. */
static int r408_bridge_combat_idle(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->runtime.motion && r408_bridge_follower_owner(s, p) &&
         !word(p + 0x16c4) && !half(p + 0x2f4) &&
         !p[0x2f7] && p[0x2f6] <= 3 && s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 &&
         completed_registered_motion_call(s,0,10,0) &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending &&
         bound_recovery_row(s, p[0x2f6] == 1 || p[0x2f6] == 2 ? 0x98 : 0xb0) &&
         completed_interval_sample(s->runtime.motion, p, 0);
}
static int r702_idle_choice_owner(const gh_enemy202_move *, const uint8_t *);
#include "game_enemy_move_attack_in_range_002630f0.inc"


static int wave4_explosive_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return s->enemy&&s->runtime.motion==&s->enemy->motion.motion&&
        registered_em27_resource_owner(s,p)&&gh_enemy_entry_model_is_r101_wave4(s->runtime.motion->b.model)&&
        !word(p+0x6ec)&&!gh_enemy_timers_held_weapon(&s->enemy->timers)&&
        !gh_enemy_timers_room_weapon(&s->enemy->timers)&&p[0x17c3]<=1;
}

/* The manager's two-frame warning can outlast the enemy that threw
 * the grenade. 4457B0 selects 26E318 for both 20F and runtime 227. */
static int r700_warning_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !positive_hp(p) ||
      !gh_r700_warning_row(&s->runtime.motion->b) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || s->enemy->timers.held || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle || s->enemy->timers.room_weapon_factory || word(p + 0x6ec) ||
      word(p + 0x6f0))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_actor_motion_invocation *c = &m->original_call;
  if (s->substate67_motion.active && !s->substate67_motion.complete) {
    const unsigned row = gh_r700_warning_row(&m->b);
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + 4, 0, 10, 2u * p[0x17c3], 1);
  }
  return registered_motion_invocation(s, c->start_frame_bits, c->blend_frames, c->flags, 1,
                                      c->release_previous);
}
/*218C48 publishes its alignment turn before the arrival chooser. The
 *same 2193B4 warning C1 is authoritative until turn/idle actually binds. */
static int r700_warning_issued_sample(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !p || word(p + 0x16c4) != 7 || word(p + 0x16c0) || p[0x17c3] > 1 || !r700_warning_owner(s, p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned row = gh_r700_warning_row(&m->b);
  return row && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         bound_recovery_row(s, row) && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
         completed_interval_sample(m, p, 0);
}
static gh_actor_motion_status arena_explosive_escape_0026e258(gh_enemy202_move *s,uint8_t *p,int *chosen)
{
  /* 26E2C4 rejects a distant warning before indexing the
     * dependency table. A projectile may warn every live enemy at once. */
  if (!s->enemy || !s->enemy->b.entry.init || s->runtime.entry != &s->enemy->entry ||
      s->runtime.entry->object.view.bytes != p)
    return stop(s, 0x26e258, GH_ACTOR_MOTION_ARGUMENT);
  const uint8_t *manager = s->enemy->b.entry.init->enemies;
  float position_at[3], explosive[3];
  if (!position(&s->enemy->entry.object.view, position_at))
    return stop(s, 0x26e258, GH_ACTOR_MOTION_ARGUMENT);
  memcpy(explosive, manager + 0x520, 12);
  fenv_t env;
  if (!set_round(&env, FE_TOWARDZERO))
    return stop(s, 0x26e258, GH_ACTOR_MOTION_CALLEE);
  float x = sub(position_at[0], explosive[0]), z = sub(position_at[2], explosive[2]);
  const float distance = add(mul(x, x), mul(z, z));
  if (!isfinite(distance) || distance > 25.0f) {
    if (fesetenv(&env))
      return stop(s, 0x26e258, GH_ACTOR_MOTION_CALLEE);
    return isfinite(distance) ? GH_ACTOR_MOTION_OK : stop(s, 0x26e258, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  /* 4457B0[265-20A] selects the same 26E318 escape as 20F and
     * 227. The warning can come from the actor's own thrown OM37E. */
  const int em65 =
      s->enemy && s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
      s->runtime.entry->object.view.bytes == p && word(p + 0x564) == 0x265 &&
      gh_enemy_r704_model(s->runtime.motion->b.model) && registered_own_motion_resource(s) &&
      !invalid_registered_motion_witness(s) &&
      ((s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && word(p + 0x2f4) == 0x10000 &&
        bound_recovery_row(s, 0x3724) && registered_motion_invocation(s, 0, 10, 0, 1, 1)) ||
       r704_approach_choice_owner(s, p) || r704_sidestep_choice_owner(s, p) ||
       r704_float_choice_owner(s, p) || r704_turn_choice_owner(s, p));
  /* 26E2D4 reads the runtime kind after the distance test. The
     * two EM0C placements share the warning but choose different exits. */
  const int em0c = s->enemy && s->runtime.entry == &s->enemy->entry &&
                   s->runtime.motion == &s->enemy->motion.motion &&
                   s->runtime.entry->object.view.bytes == p && s->enemy->entry.b.work &&
                   s->enemy->entry.b.work->room == 0x206 &&
                   (r206_initial_idle(s, p) || (s->substate67_stage == 109 && r206_initial_step(s, p)) ||
                    (s->substate67_stage == 79 && r206_approach_sample(s, p))) &&
                   (word(p + 0x564) == 0x201 || word(p + 0x564) == 0x20c);
  if (!em0c && !em65 && !em75_76_walk_handoff(s,p) && !r700_warning_owner(s,p) && !r101_arena_em0f(s->enemy) && !wave4_explosive_owner(s, p) &&
      !r202_escort_choice_owner(s, p)) {
    if (fesetenv(&env))
      return stop(s, 0x26e258, GH_ACTOR_MOTION_CALLEE);
    return stop(s, 0x26e258, GH_ACTOR_MOTION_UNSUPPORTED);
  }
  /* 4457B0[20C-20A] jumps to 26E300. 201 is below the
     * table and follows 26E318 without altering the dispatch index. */
  if (em0c && word(p + 0x564) == 0x20c) {
    if (fesetenv(&env))
      return stop(s, 0x26e258, GH_ACTOR_MOTION_CALLEE);
    enemy_decision(p, 0, 0x6d, 0);
    *chosen = 1;
    return GH_ACTOR_MOTION_OK;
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
            const gh_actor_motion_status status=arena_explosive_escape_0026e258(s,p,chosen);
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
    /* 26AB20's pickup mode8 survives the completed 26B1E8 release.
     * Keep the registered handoff and all typed/raw weapon slots clear. */
    (word(p+0x16c4)==0||word(p+0x16c4)==2||
     (word(p+0x16c4)==8&&gh_enemy_em27_unarmed_exchange(s->enemy)))&&
    !word(p+0x6e4)&&!word(p+0x6e8)&&!word(p+0x6ec)&&
    t&&!t->held&&!t->room_weapon_factory&&!t->room_weapon_handle&&!t->room_weapon_stage&&
    e->resource.file_extent>=0x520&&gh_enemy_entry_model_has_registered_resource(m->b.model)&&
    !m->b.borrowed_resource_owner&&!m->b.borrowed_resource_entry&&!m->b.borrowed_resource_pools&&
    !m->b.borrowed_resource_handle&&!m->b.borrowed_resource_snapshot_known;
}
static int stage4_md0_registered(const gh_enemy202_move *, const uint8_t *);
/* 439DC0[240-202] ->234DE0 and43A058[240-202] ->2358A8.
 * Actual R402 EMS0/EM0A MD0 takes50C, state4D and PL selector2. */
static int r402_md0_default_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if(s&&s->runtime.motion&&r408_bridge_follower_owner(s,p)&&!word(p+0x16c4)&&
     gh_r408_bridge_short_lender(s->runtime.motion->b.model))return 1;
  if (s && s->enemy && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
      gh_r802_take19_binding(&s->runtime.motion->b) && word(p + 0x564) == 0x23a &&
      !s->runtime.entry->initialize.model.occurrence && s->runtime.motion->b.model->part_count == 30 &&
      registered_motion(&s->runtime) && registered_own_motion_resource(s) && positive_hp(p) &&
      p[0x17c3] <= 1 && !word(p + 0x6e4) && !word(p + 0x6e8) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
      !s->enemy->timers.held && !s->enemy->timers.loose && !s->enemy->timers.room_weapon_handle &&
      !s->enemy->timers.room_weapon_factory && !s->enemy->timers.room_weapon_stage)
    return 1;
  return s && s->runtime.entry && stage4_md0_registered(s, p) && s->runtime.entry->b.work->room == 0x402 &&
         s->runtime.entry->request.dependency_kind == 0x240 && !s->runtime.entry->request.entry_number &&
         word(p + 0x564) == 0x240 && !half(p + 0x640) && !p[0x17c3] &&
         s->runtime.entry->resource.file_extent == 4351616u && !word(p + 0x6e4) && !word(p + 0x6e8) &&
         !s->runtime.motion->b.borrowed_resource_owner && !s->runtime.motion->b.borrowed_resource_handle;
}
static int r600_em01_grab_source(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         r600_reinforcement_owner(s, p) && gh_r600_reinforcement_binding(&s->runtime.motion->b) &&
         gh_r600_md0_dependency(word(p + 0x564)) && positive_hp(p) && !p[0x17c3] && !p[0x2f7] &&
         !word(p + 0x6e4) && !word(p + 0x6e8) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
         !s->enemy->timers.held && !s->enemy->timers.loose && !s->enemy->timers.room_weapon_handle;
}
static int registered_default_grab_motion(const gh_enemy202_move *s)
{
    const gh_actor_motion *motion=s->runtime.motion;
    const gh_actor_motion_call *call=&s->substate67_motion;
    const gh_object_view *resource=&s->runtime.entry->resource;
    const size_t row=(r600_em01_grab_source(s,s->runtime.entry->object.view.bytes)||s->runtime.entry->request.dependency_kind==0x200||
        gh_r201_wave_grab_resource(&s->runtime.motion->b)==1u||
        r402_md0_default_grab_owner(s,s->runtime.entry->object.view.bytes)||gh_r702_em24_binding(&s->runtime.motion->b)||
        gh_r701_melee_resource(&s->runtime.motion->b,0x224))?0x50c:0x7cc;
    return resource->bytes&&resource->file_extent_known&&resource->file_extent>=row+12&&
        resource->file_extent<=resource->size&&motion&&motion->bound&&motion->complete&&motion->sequence_valid&&
        motion->b.resource==resource->bytes&&motion->b.resource_bytes==resource->file_extent&&
        motion->b.model&&motion->b.model->motion_owner==motion&&
        /* 235670 passes the mirror from +17C3 on either side of a
         * pursuit. The installed 50C must retain that same C1. */
        (row==0x50c||gh_r200_grab_resource(&motion->b)||gh_r506_em13_grab_resource(&motion->b)?completed_registered_motion_call(s,0,10,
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
  if (s && s->enemy && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
      s->runtime.entry->object.view.bytes == p && gh_r200_grab_resource(&s->runtime.motion->b) &&
      registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
      !s->enemy->timers.held && !s->enemy->timers.loose && !s->enemy->timers.room_weapon_handle &&
      !s->enemy->timers.room_weapon_stage)
    return 1;
  if (!s->enemy || !registered_motion(&s->runtime))
    return 0;
  const gh_enemy_entry *entry = &s->enemy->entry;
  const gh_actor_motion *motion = s->runtime.motion;
  const gh_actor_model *model = motion->b.model;
  const gh_object_view *resource = &entry->resource;
  const uint32_t dependency = entry->request.dependency_kind;
  if (entry != s->runtime.entry || entry->object.view.bytes != p ||
      !gh_enemy_entry_model_is_default_counter(model) || (dependency != 0x202 && dependency != 0x203) ||
      word(p + 0x564) != dependency || entry->request.dependency_flags || resource->kind != 0x202 ||
      !resource->bytes || !resource->file_extent_known || resource->file_extent < 0x7d8 ||
      resource->file_extent > resource->size || motion->b.resource_bytes != resource->file_extent ||
      model->motion_owner != motion || motion->b.borrowed_resource_owner ||
      motion->b.borrowed_resource_entry || motion->b.borrowed_resource_pools ||
      motion->b.borrowed_resource_handle || word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec) ||
      gh_enemy_timers_held_weapon(&s->enemy->timers) || gh_enemy_timers_room_weapon(&s->enemy->timers))
    return 0;
  gh_bundle_entry md;
  return !gh_enemy_bundle_find(resource->bytes, resource->file_extent, "MD",
                               entry->initialize.model.occurrence, &md) &&
         md.bytes == model->script.bytes && md.size == model->script.size;
}
static int arena_em00_unarmed(const gh_enemy202_move *,const uint8_t *);
static int arena_unarmed_pair_owner(const gh_enemy202_move *,const uint8_t *,unsigned);

/*439DC0:216 and22A both select234E24,7CC with heat5 SEQ7D4.
 *Keep one real stage7 own-resource certificate across approach/capture/tail. */
static int r701_em03_family_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s ? s->runtime.entry : NULL;
  if (!e || !e->b.work || e->b.work->room != 0x701 || e->request.object_kind != 0x21d ||
      (e->request.dependency_kind != 0x203 && e->request.dependency_kind != 0x216) ||
      !registered_stage6_owner(s, p) || !s->runtime.timers || s->runtime.timers->held ||
      !e->resource.file_extent_known || e->resource.file_extent != 5155392u ||
      e->initialize.model.occurrence != (e->request.dependency_kind == 0x203 ? 0u : 4u) || p[0x17c3] ||
      word(p + 0x6e4) || word(p + 0x6e8) || word(p + 0x6ec))
    return 0;
  return registered_own_motion_resource(s) && !invalid_registered_motion_witness(s);
}
static int r506_em13_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || s->pending_ai_pc != 0x234d30 ||
      s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || s->runtime.entry->object.view.bytes != p ||
      !gh_r506_em13_grab_resource(&s->runtime.motion->b) || !positive_hp(p) || p[0x2f7] ||
      s->enemy->timers.held || s->enemy->timers.loose || s->enemy->timers.room_weapon_handle ||
      s->enemy->timers.room_weapon_stage || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s))
    return 0;
  if (s->substate67_stage == 170 && s->substate67_motion.active && !s->substate67_motion.complete)
    return gh_actor_motion_matches_pending_enemy_call(
        s->runtime.entry, &s->substate67_motion, s->runtime.motion, 0x7cc,
        heat_category(s) == 5 ? 0x7d4 : 0x7d0, 0, 10, 2u * p[0x17c3], 1);
  if (gh_r506_em13_grab_bound(s->runtime.motion))
    return 1;
  return word(p + 0x2f4) == 0x4b00 && (!s->substate67_stage || s->substate67_stage == 170) &&
         gh_r506_combat_pair(s->runtime.motion, NULL);
}
static int r200_em00_short_grab_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p &&
         gh_r200_em00_short_grab_resource(&s->runtime.motion->b) && !invalid_registered_motion_witness(s);
}
static int registered_default_grab_owner(const gh_enemy202_move *s,const uint8_t *p)
{
  /*439DC0 sends all four registered R501 EM17 dependencies to
     *234E24 (7CC/7D0/7D4), not the underflow EM00 50C path. */
  const int r501 = em17_grab_binding(&s->runtime.motion->b) && registered_stage6_owner(s, p) &&
                   s->enemy && s->runtime.entry == &s->enemy->entry &&
                   s->runtime.motion == &s->enemy->motion.motion && !word(p + 0x6e4) && !word(p + 0x6e8) &&
                   !word(p + 0x6ec) && !word(p + 0x6f0) && !s->runtime.timers->held &&
                   !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle;
  const int canonical_em02 =
      (gh_r301_cannon_grab_resource(&s->runtime.motion->b)&&registered_stage6_owner(s,p)&&
       registered_own_motion_resource(s)&&!invalid_registered_motion_witness(s)) ||
      (s->enemy&&s->runtime.entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
       s->runtime.timers==&s->enemy->timers&&gh_r201_wave_grab_resource(&s->runtime.motion->b)&&positive_hp(p)) ||
      r200_em00_short_grab_owner(s,p) || r600_em01_grab_source(s,p) || r501 || r506_em13_grab_owner(s,p) || r701_em03_family_grab_owner(s, p) ||
      ((gh_r702_em24_binding(&s->runtime.motion->b) ||
        gh_r701_melee_resource(&s->runtime.motion->b, 0x224)) &&
       registered_stage6_owner(s, p) && positive_hp(p) && !s->runtime.timers->held &&
       !s->runtime.timers->loose && !s->runtime.timers->room_weapon_handle) ||
      r402_md0_default_grab_owner(s, p) || registered_exchanged_grab_owner(s, p) ||
      registered_canonical_em02_grab_owner(s, p) ||
      ((registered_em00_motion_owner(s, p) || arena_em00_unarmed(s, p)) && !word(p + 0x6e4) &&
       !word(p + 0x6e8) && !word(p + 0x6ec) && !s->runtime.motion->b.borrowed_resource_owner &&
       !s->runtime.motion->b.borrowed_resource_entry && !gh_enemy_timers_held_weapon(&s->enemy->timers) &&
       !gh_enemy_timers_room_weapon(&s->enemy->timers));
  if (!s->enemy || s->pending_ai_pc != 0x234d30 ||
      (!registered_released_formation_owner(s, p) && !registered_r102_em03_grab_owner(s, p) &&
       !canonical_em02))
    return 0;
  if (half(p + 0x2f4) == 0x4b00)
    return p[0x2f6] <= 1 && !p[0x2f7] &&
           (!canonical_em02 || !p[0x2f6] || registered_default_grab_motion(s));
  return ((s->substate67_stage >= 175 && s->substate67_stage <= 180) ||
          (s->substate67_stage >= 5 && s->substate67_stage <= 32)) &&
         registered_default_grab_motion(s);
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
  /* 24E028 retained276468's side on the genuine EM04/MD1 recoil.
     * 43B534 then selects23E7F0's fixed3AC C1 without the MD0 draw.
     * Keep the same registered owner and completed front pair. */
  const int arena = arena_unarmed_pair_owner(s, p, 1);
  return (!arena || p[0x17c3] <= 1) && positive_hp(p) &&
         (bound_recovery_row(s, 0x784) || bound_recovery_row(s, 0x78c)) &&
         completed_registered_motion_call(s, 0, 2, arena ? 2u * p[0x17c3] : 0u);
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
  if (s && s->enemy && s->runtime.motion && gh_r500_em0e_resource(&s->runtime.motion->b) &&
      (word(p + 0x564) == 0x20a || word(p + 0x564) == 0x245) && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
      s->runtime.entry->object.view.bytes == p && positive_hp(p) && !s->runtime.timers->held &&
      !s->runtime.timers->loose && !gh_enemy_timers_room_weapon(s->runtime.timers) && !word(p + 0x6ec) &&
      !word(p + 0x6f0) && !word(p + 0x738) && registered_own_motion_resource(s) &&
      !invalid_registered_motion_witness(s))
    return 1;
  /*R204's physical205 is the original EM05 MD2, not EM02/MD2.
   *Keep its issued EMS request and empty typed equipment as the owner. */
  if (s && s->enemy && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
      s->runtime.entry->object.view.bytes == p && positive_hp(p) && registered_motion(&s->runtime) &&
      registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
      gh_r204_md2_locomotion_resource(&s->runtime.motion->b))
    return 1;
  if (s->enemy && gh_r702_md2_binding(&s->runtime.motion->b) && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry->object.view.bytes == p &&
      s->runtime.timers == &s->enemy->timers && registered_stage6_owner(s, p) && positive_hp(p) &&
      !s->enemy->timers.held && !s->enemy->timers.loose && !s->enemy->timers.room_weapon_factory &&
      !s->enemy->timers.room_weapon_handle && !s->enemy->timers.room_weapon_stage &&
      registered_own_motion_resource(s))
    return 1;

  if (word(p + 0x564) != 0x20a || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !positive_hp(p) || word(p + 0x708) || s->enemy->timers.held || s->enemy->timers.room_weapon_handle ||
      s->enemy->timers.room_weapon_stage ||
      !gh_actor_motion_registered_em0a_resource(&s->runtime.motion->b))
    return 0;
  /* Preserve the separate 274150 hazard dependency. */
  const unsigned room = s->runtime.entry->b.work->room;
  return room != 0x200 && room != 0x204;
}

static int registered_em0a_front_reaction(const gh_enemy202_move *,const uint8_t *);
static int registered_r700_em0d_hurt(const gh_enemy202_move *,const uint8_t *);

/* A Take can replace the selector before Move. The completed invocation
 * still owns the same pair, blend and mirror as at the choice site. */
static int registered_em0a_locomotion_call(const gh_enemy202_move *s,uint32_t pc,uint16_t flags)
{
    if((flags&~2u)||!completed_registered_motion_call(s,0,pc==0x214298?5:10,flags))return 0;
    switch(pc){
    case 0x211c08:return bound_recovery_row(s,0x828)||bound_recovery_row(s,0x830);
    case 0x2130c8:return bound_recovery_row(s,0x830);
    case 0x213710:return bound_recovery_row(s,0x840);
    case 0x213ea8:return bound_recovery_row(s,0x838);
    case 0x214298:return bound_recovery_row(s,0x85c)||bound_recovery_row(s,0x864);
    case 0x2147d0:return bound_recovery_row(s,0x84c)||bound_recovery_row(s,0x854);
    default:return 0;
    }
}

static int registered_em0a_locomotion_choice(const gh_enemy202_move *s,const uint8_t *p)
{
    return registered_em0a_locomotion_owner(s,p)&&
        registered_em0a_locomotion_call(s,s->pending_ai_pc,s->runtime.motion->original_call.flags);
}

static int registered_em0a_approach(const gh_enemy202_move *s,const uint8_t *p,unsigned mode)
{
    if(half(p+0x2f4)!=mode||p[0x2f6]>1||p[0x2f7])return 0;
    return p[0x2f6]?registered_em0a_locomotion_choice(s,p):registered_em0a_locomotion_owner(s,p);
}

/* EM0B skips the player-facing countdown (444330[3] -> 26368C).
 * The short strike uses the shared attack lock. At range the 266F70
 * branch writes its own cooldown, without changing the manager timer. */
static gh_actor_motion_status em0b_attack_choice_00265380(gh_enemy202_move *s,
    uint8_t *p,float distance,float angle,unsigned heat,int *chosen)
{
    gh_game_mt random=s->enemy->b.entry.init->random;
    uint32_t draw;
    if(distance<6.25f){
        unsigned strike=0x15;
        if(heat>=2){
            if(gh_game_mt_next_0030f348(&random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!(draw&3u))strike=0x16;
        }
        return commit_attack_0026ee40(s,p,random,heat,strike,100,0,chosen);
    }
    if(word(p+0x16e0)||angle>=number(0x3f060a92))return GH_ACTOR_MOTION_OK;
    if(distance<=16||distance>=225){
        put(p+0x16e0,30);
        return GH_ACTOR_MOTION_OK;
    }
    if(gh_game_mt_next_0030f348(&random,&draw))
        return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
    s->enemy->b.entry.init->random=random;
    enemy_decision(p,0,(draw&1u)?0x1f:0x1b,0);
    put(p+0x16e0,300);
    *chosen=1;
    return GH_ACTOR_MOTION_OK;
}

#include "game_enemy_move_r202_escort_choice.inc"

static gh_actor_motion_status r203_shield_choice(gh_enemy202_move *,uint8_t *,float,unsigned,int *);
static gh_actor_motion_status r203_em08_choice(gh_enemy202_move *,uint8_t *,float,unsigned,int *);

#include "game_enemy_move_r700_em0f_choice.inc"
#include "game_enemy_move_r700_em0d_getup_choice.inc"

static gh_actor_motion_status unarmed_attack_choice_00263514(gh_enemy202_move *s,
    uint8_t *p,float distance,unsigned heat,int *chosen,int md2_owner,int em0b)
{
    gh_enemy_actor *enemy=s->enemy;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    if(((half(p+0x640)||p[0x1650]!=3)&&!md2_owner&&!em0b&&!r102_gate_em0a(enemy->b.entry.work,p)&&!r103_arena_em0a(&enemy->entry))||
       word(p+0x6ec)||(gh_enemy_timers_weapon_kind(&enemy->timers)&&!(em0b&&(r203_held_shield(s,p)||registered_r400_wake_owner(s,p)))))
        return stop(s,0x2634d0,GH_ACTOR_MOTION_UNSUPPORTED);
    float from[3],target[3],angle;
    uint32_t pc=0;
    if(!position(s->player,from)||!position(actor,target)||
       gh_player_target_angle_002da038(s->elf,s->elf_bytes,from,target,
        number(word(s->player->bytes+0x104)),number(0x40490fdb),&angle,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    angle=ordered_abs(angle);
    if(r700_wave_attack_owner(s,p))return r700_wave_attack_choice(s,p,distance,angle,heat,chosen);
    if(registered_r400_choice(s,p))return r400_wake_attack_choice(s,p,distance,heat,chosen);
    if(em0b&&word(p+0x564)==0x208)return r203_em08_choice(s,p,distance,heat,chosen);
    if(em0b&&word(p+0x564)==0x21c)return r203_shield_choice(s,p,distance,heat,chosen);
    if(em0b&&gh_r700_em0d25_owner(&s->runtime.motion->b))
        return r700_em0d_original_attack_choice(s,p,distance,angle,heat,chosen);
    /* Both 2630F0 and 263514 reach the same dependency table. */
    const int escort_leaf=em0b&&(word(p+0x564)==0x205||r700_em24_native_range_c1(s,p));
    if(em0b&&!escort_leaf)return em0b_attack_choice_00265380(s,p,distance,angle,heat,chosen);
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
    if(escort_leaf)return em05_attack_choice_00265808(s,p,distance,angle,heat,chosen);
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
  if(s&&s->enemy&&s->runtime.entry==&s->enemy->entry&&
     s->runtime.entry->object.view.bytes==p&&registered_motion(&s->runtime)&&
     (gh_r300_at2_attack_bound(s->runtime.motion)||gh_r300_carrier_attack_bound(s->runtime.motion)))return 1;
  if (s->enemy && s->runtime.motion && s->runtime.entry == &s->enemy->entry &&
      s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
      s->runtime.entry->object.view.bytes == p && registered_motion(&s->runtime) &&
      ((s->runtime.entry->b.work->room==0x304&&gh_r300_md0_effect_resource(&s->runtime.motion->b))||
       gh_r204_unarmed_md0_resource(&s->runtime.motion->b)||
       (gh_r201_wave456_resource(&s->runtime.motion->b)&&word(p+0x564)==0x200)))
    return 1;
  if (s->enemy && gh_r702_plain_binding(&s->runtime.motion->b) && registered_stage6_owner(s, p) &&
      s->runtime.entry == &s->enemy->entry && s->runtime.entry->object.view.bytes == p)
    return 1;
  if (!s->enemy || !registered_motion(&s->runtime))
    return 0;
  const gh_enemy_entry *entry = &s->enemy->entry;
  const gh_object_view *resource = &entry->resource;
  const gh_actor_model *model = s->runtime.motion->b.model;
  gh_bundle_entry md;
  return entry == s->runtime.entry && entry->object.view.bytes == p &&
         entry->request.object_kind == 0x202 && entry->request.dependency_kind == 0x200 &&
         !entry->request.dependency_flags && word(p + 0x564) == 0x200 &&
         entry->initialize.model.occurrence == 0 && resource->kind == 0x202 &&
         resource->file_extent_known && resource->file_extent <= resource->size &&
         s->runtime.motion->b.resource_bytes == resource->file_extent &&
         !gh_enemy_bundle_find(resource->bytes, resource->file_extent, "MD", 0, &md) &&
         model->script.bytes == md.bytes && model->script.size == md.size;
}
static int registered_unarmed_em00_choice_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return (registered_em00_motion_owner(s,p)||r204_far_md0(s,p))&&!word(p+0x6ec)&&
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
        /* 254414 can select 259A88 on the first landing of either
         * canonical MD0 or MD1 with retained power24 and debit24.
         * No second Take or refund has occurred. */
        if(power==24)return saved==hp+power&&p[0x17b8]==1;
        if(power!=12)return 0;
        if(saved==hp)return 1;
        if(!md0||!entry->b.work||saved!=hp+power)return 0;
        const unsigned behavior=word(p+0x16d0);
        if((entry->b.work->room==0x101||(entry->b.work->room==0x102&&heat_category(s)>=2))&&
           p[0x17b8]==1){
            /* 254414 can select the same landing flip while the
             * airborne arena group retains the pursuit flag. */
            const int side=entry->b.work->room==0x101&&entry->request.appearance==6&&p[0x1650]==6&&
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
 if(r100_om307_getup_resource(s,p))return 1;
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
       registered_exchanged_pickup_owner(s,p)&&
       (r102_armed_em27(s->enemy,p)||gh_enemy_em27_unarmed_exchange(s->enemy)))return 1;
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
    if(t->held||r100_om307_getup_resource(s,s->runtime.entry->object.view.bytes))
   return bound_recovery_row(s,0x7a4)||bound_recovery_row(s,0x7ac);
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
 if(r100_om307_getup_resource(s,p))return r100_om307_getup_owner(s,p,0);
 if(half(p+0x2f4)!=0x0d01||p[0x2f7]||p[0x2f6]>1||!registered_em00_getup_resource(s))return 0;
 if(p[0x2f6])return registered_em00_getup_motion(s);
 if((gh_enemy_entry_model_is_r105_em27(s->runtime.motion->b.model)||
     gh_enemy_entry_model_is_r103_balcony(s->runtime.motion->b.model))&&bound_recovery_row(s,0x528)){
    const gh_actor_motion_call *call=&s->substate67_motion;
    if(p[0x17c3]>1)return 0;
    if(!s->substate67_stage)return exchanged_escape_end(s,p);
    /* 2A8578 cleared original_call before the release callback paused.
     * Only the pending 2579C0 pair can resume it. */
    const gh_enemy_entry *e=s->runtime.entry;
    const size_t row=number(word(p+0x17cc))>0?0x358:0x368;
    return s->pending_ai_pc==0x257948&&s->state1_phase==6&&
       s->wait_resource.owner&&same_wait_resource(s,e)&&
       gh_actor_motion_matches_pending_enemy_call(e,call,s->runtime.motion,row,row+4,0,10,2u*p[0x17c3],1);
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
    (gh_enemy_entry_model_is_r103_balcony(&entry->initialize.model.model)||
     (gh_enemy_entry_model_is_r105_em27(&entry->initialize.model.model)&&
      half(entry->object.view.bytes+0x640)==2))&&
    word(entry->object.view.bytes+0x564)==0x227&&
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
       const size_t row=half(p+0x568)?0x530:0x528;
       return s->pending_ai_pc==0x25bcc0&&s->substate67_stage==231&&half(p+0x568)<=1&&
          gh_actor_motion_matches_pending_enemy_call(entry,call,s->runtime.motion,row,row+4,0,0,0,1);
    }
    /* The registered EM04 exchange issued C1 at 236190. The existing
     * R105 no-release hold is C0. Both retain their actual sampled 518. */
    const int release=gh_enemy_entry_model_is_r103_balcony(s->runtime.motion->b.model);
    return (int16_t)half(p+0x568)<1&&registered_motion_invocation(s,0,0,0,1,release)&&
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
    /* 21FC4C checks the sampled follow-up bit after 260B30 even when
     * the room weapon has already been released. The MD0 attack still
     * belongs to the actor's own 21A538 call. */
    const int released=registered_em27_default_placement(s,p)&&gh_enemy_em27_unarmed_exchange(s->enemy);
    if(!street&&!released&&!registered_balcony_unarmed(s,p)&&!registered_gate_unarmed(s,p))return 0;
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

static int registered_md1_melee_followup(const gh_enemy202_move *,const uint8_t *);
static int registered_md2_followup_sample(const gh_enemy202_move *,const uint8_t *);

/* After 2705D8 returns to idle, 212670 can ask for a new attack on
 * the first 828/830 sample. The previous 1F cooldown still applies. */
static int registered_r203_attack_choice(const gh_enemy202_move *s,const uint8_t *p)
{
  /*213C74 can first publish idle through2705D8, then213E58 asks
   *262AA8 again without replacing the approach C1. Retain that sample. */
  if (s && s->runtime.motion && s->pending_ai_pc == 0x213710 && s->substate67_stage == 79 &&
      r403_em06_home_owner(s, p) && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3])) {
    const gh_actor_motion *m = s->runtime.motion;
    const unsigned dep = s->runtime.entry->request.dependency_kind;
    const unsigned row = dep == 0x20b ? 0x840 : dep == 0x208 ? 0x1578 : 0x10c0;
    if (bound_recovery_row(s, row) && completed_interval_sample(m, p, 0) &&
        ((half(p + 0x2f4) == 0x600 && p[0x2f6] == 1 && !p[0x2f7]) ||
         (!word(p + 0x2f4) && heat_category(s) && isfinite(number(word(p + 0x618))) &&
          number(word(p + 0x618)) < substate6_limit_squared(word(p + 0x16d8), heat_category(s)))))
      return 1;
  }
  if(r203_em08_shared_owner(s,p)&&r202_escort_turn_choice(s,p))return 1;

  if (s->pending_ai_pc == 0x21a538 && s->substate67_stage == MELEE_FOLLOWUP_STAGE &&
      word(p + 0x2f4) == 0x11500u && r203_held_shield(s, p) && positive_hp(p) &&
      registered_own_motion_resource(s) && gh_r203_shield15_pair(s->runtime.motion) &&
      (half(p + 0x3ac) & 0x10u) && completed_interval_sample(s->runtime.motion, p, 5))
    return 1;

  if (s->pending_ai_pc == 0x233dd8 && s->substate67_stage == 220 && word(p + 0x2f4) == 0x14800u &&
      (r203_held_shield(s, p)||r302_shield48_owner(s,p)) && positive_hp(p) && registered_own_motion_resource(s) &&
      gh_r203_shield48_pair(s->runtime.motion) && (half(p + 0x3ac) & 0x10u) &&
      completed_interval_sample(s->runtime.motion, p, 4))
    return 1;

  /* 434C70/434E70: the balcony pair reuse the landing rows. 211C08
     * publishes the next phase before querying 262AA8. */
  if (s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !half(p + 0x2f4) && p[0x2f6] <= 3 &&
      !p[0x2f7] && r203_arrival_owner(s, p) && positive_hp(p) && registered_own_motion_resource(s) &&
      !word(p + 0x6ec) && !word(p + 0x6f0) && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3])) {
    const int idle = p[0x2f6] == 1 || p[0x2f6] == 2;
    if (word(p + 0x564) == 0x21c)
      return r203_held_shield(s, p) && bound_recovery_row(s, idle ? 0x10a8 : 0x10b0);
    const gh_enemy_timers *t = &s->enemy->timers;
    return !t->held && !t->loose && !t->room_weapon_handle && !t->room_weapon_factory &&
           !t->room_weapon_stage && !t->room_weapon_drop_stage &&
           bound_recovery_row(s, idle ? 0x1560 : 0x1568);
  }
    if(!s->enemy||!s->runtime.motion||word(p+0x564)!=0x20b||s->enemy->timers.held||
       s->enemy->timers.room_weapon_handle||!gh_actor_motion_r203_em0b_owner(&s->runtime.motion->b)||
       !registered_own_motion_resource(s))return 0;
    /* 24CF90 resumes the same near-choice routine after the hit timer. */
    if(s->pending_ai_pc==0x24c3c8)
        return s->state1_phase==26&&word(p+0x2f4)==0x10001&&!word(p+0x5f4)&&
            r203_em0b_square_response(s,p);
    if(s->pending_ai_pc==0x211c08){
        /* Stage 45 may request a turn on the last idle sample. Stage
         * 50 may return to idle before 212670. Both retain the issued C1. */
        if(s->substate67_stage!=46||half(p+0x2f4)||p[0x2f7]||p[0x2f6]>3)return 0;
        if(!bound_recovery_row(s,p[0x2f6]==1||p[0x2f6]==2?0x828:0x830))return 0;
    } else if (s->pending_ai_pc == 0x214298) {
      /*2146F0 and2147AC both call262AA8. The latter can run on
         * a live turn sample; only2705D8 below requires the ended turn. */
      if (s->substate67_stage != 56 && s->substate67_stage != 52 && s->substate67_stage != 59 &&
          s->substate67_stage != 61)
        return 0;
      const int current_turn = half(p + 0x2f4) == 0x800 && p[0x2f6] == 1 && p[0x2f7] <= 1;
      /*214700 may publish idle through2705D8 before2147AC calls
         *262AA8 again in the SAME Move. Preserve the genuine ended
         *31-frame turn receipt; idle alone cannot authorize this path. */
      const int returned_idle = (s->substate67_stage == 59 || s->substate67_stage == 61) &&
                                !word(p + 0x2f4) && card_attack_ended(s->runtime.motion, p, 31, 0);
      if (!current_turn && !returned_idle)
        return 0;
    } else if (s->pending_ai_pc == 0x2147d0) {
      if (s->substate67_stage != 109)
        return 0;
    } else if (s->pending_ai_pc == 0x2130c8) {
      if (s->substate67_stage != 188 || word(p + 0x2f4) != 0x10500)
        return 0;
    } else if (s->pending_ai_pc == 0x213ea8) {
      if (s->substate67_stage != 209 || half(p + 0x2f4) != 0x700 || p[0x2f6] != 1 || p[0x2f7] > 1)
        return 0;
    } else if (s->pending_ai_pc != 0x213710 || s->substate67_stage != 79 || word(p + 0x2f4) != 0x10600)
      return 0;
    return registered_em0a_locomotion_call(s,s->pending_ai_pc,p[0x17c3]?2:0);
}

#include "game_enemy_move_late_choice.inc"
#include "game_enemy_move_late_walk.inc"
#include "game_enemy_move_r700_native39.inc"
#include "game_enemy_move_r700_native3a.inc"
#include "game_enemy_move_r400_wake.inc"
#include "game_enemy_move_late_sidestep.inc"
#include "game_actor_motion_em08_em60_melee.h"
static int em60_heavy22_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x2266f0 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      p != s->enemy->entry.object.view.bytes || gh_em08_em60_melee_family(&s->runtime.motion->b) != 0x260 ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || p[0x17c3] > 1 ||
      word(p + 0x700) || word(p + 0x6ec) || word(p + 0x6f0) || s->runtime.timers->held ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_factory ||
      s->runtime.timers->room_weapon_handle || s->runtime.timers->room_weapon_stage ||
      s->runtime.timers->room_weapon_drop_stage)
    return 0;
  if (post)
    return gh_em60_heavy22_bound(s->runtime.motion);
  if (half(p + 0x2f4) != 0x2200 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0x30bc,
                                                      0x30c0, 0, 10, 2u * p[0x17c3], 1);
  if (p[0x2f6])
    return gh_em60_heavy22_bound(s->runtime.motion);
  return gh_em60_heavy22_bound(s->runtime.motion) ||
         ((bound_recovery_row(s, 0x3050) ||
           gh_em08_em60_melee_row(&s->runtime.motion->b, s->runtime.motion->motion.offset,
                                  s->runtime.motion->sequence_offset)) &&
          completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]));
}
static unsigned em08_em60_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s->enemy || s->pending_ai_pc != 0x21a538 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      p != s->enemy->entry.object.view.bytes || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s))
    return 0;
  const gh_enemy_timers *t = s->runtime.timers;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned family = gh_em08_em60_melee_family(&m->b);
  if (!family || word(p + 0x700) || word(p + 0x6ec) || word(p + 0x6f0) || t->held || t->loose ||
      t->room_weapon_factory || t->room_weapon_handle || t->room_weapon_stage ||
      t->room_weapon_drop_stage || p[0x17c3] > 1)
    return 0;
  if (!post && (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7]))
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    const size_t row = s->reaction_resource_offset, delta = s->substate67_phase & 15u;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, row, row + delta, 0, 10,
                                                      2u * p[0x17c3], 1)
               ? family
               : 0;
  }
  if (!post && !p[0x2f6] && (m->blend_frames == 3 || m->blend_frames == 10) &&
      completed_registered_motion_call(s, 0, m->blend_frames, 2u * p[0x17c3]))
    return family;
  if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  return ((!post && !p[0x2f6]) || gh_em08_em60_melee_row(&m->b, m->motion.offset, m->sequence_offset))
             ? family
             : 0;
}
static int em08_em60_attack_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->substate67_stage == 237 && em60_heavy22_owner(s, p, 1)) {
    uint16_t count = 0, mask = 0;
    const uint8_t *a = gh_twin_sample_intervals(s->runtime.motion, p, 1, &count, &mask);
    return a && (mask & 0x10u) && completed_interval_sample(s->runtime.motion, p, count);
  }
  uint16_t count = 0, mask = 0;
  if (s->substate67_stage != MELEE_FOLLOWUP_STAGE || !em08_em60_attack_owner(s, p, 1))
    return 0;
  const uint8_t *track = gh_twin_sample_intervals(s->runtime.motion, p, 1, &count, &mask);
  return track && (mask & 0x10u) && completed_interval_sample(s->runtime.motion, p, count);
}

static int r702_idle_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if(s&&s->pending_ai_pc==0x211c08&&r201_solo_attack_source(s,p))return 1;
  /*212634 can clear the phase before262AA8, retaining the genuine idle C1. */
  if (s && s->enemy && s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !word(p + 0x2f4) &&
      (gh_r201_wave456_resource(&s->runtime.motion->b) || gh_r201_solo_resource(&s->runtime.motion->b) ||
       gh_r501_em17_binding(&s->runtime.motion->b) || r600_reinforcement_owner(s, p) ||
       gh_r702_native_binding(&s->runtime.motion->b) || gh_r701_em1d_binding(&s->runtime.motion->b) ||
       gh_r700_em24_recovery_binding(&s->runtime.motion->b) ||
       /* The same post-sample phase reset occurs for every registered
        * mixed placement admitted by the ordinary idle arm below. Keep
        * its issued home MOT/SEQ and sample, rather than treating phase0
        * as a fresh unauthenticated actor or routing around262AA8. */
       gh_enemy_mixed_matches_runtime(&s->enemy->entry.request, s->enemy->entry.b.work->room,
                                      word(p + 0x564))) &&
      (registered_stage6_owner(s, p) || (gh_r700_em24_recovery_binding(&s->runtime.motion->b) &&
                                         registered_stage6_owner_mirror(s, p, p[0x17c3]))) &&
      p[0x17c3] <= 1 && (!s->runtime.timers->held || r702_armed_owner(s, p)) &&
      completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
      (bound_recovery_row(s, gh_enemy_home_row(word(p + 0x564), 0, 1, s->runtime.timers->held != NULL)) ||
       bound_recovery_row(s, gh_enemy_home_row(word(p + 0x564), 1, 1, s->runtime.timers->held != NULL))) &&
      completed_interval_sample(s->runtime.motion, p, 0))
    return 1;

  if (s && s->enemy && s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !word(p + 0x2f4) &&
      s->enemy->entry.b.work->room == 0x803 && word(p + 0x564) == 0x22c && p[0x17c3] == 1 &&
      gh_enemy_mixed_matches_runtime(&s->enemy->entry.request, 0x803, 0x22c) &&
      registered_stage6_owner(s, p) && completed_registered_motion_call(s, 0, 10, 2) &&
      (bound_recovery_row(s, 0x10a8) || bound_recovery_row(s, 0x10b0)) &&
      completed_interval_sample(s->runtime.motion, p, 0))
    return 1;
  if (s && s->enemy && s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 && !word(p + 0x2f4) &&
      s->enemy->entry.b.work->room == 0x803 && word(p + 0x564) == 0x244 && !p[0x17c3] &&
      gh_enemy_mixed_matches_runtime(&s->enemy->entry.request, 0x803, 0x244) &&
      registered_stage6_owner(s, p) && completed_registered_motion_call(s, 0, 10, 0) &&
      (bound_recovery_row(s, 0x35cc) || bound_recovery_row(s, 0x35d4)) &&
      completed_interval_sample(s->runtime.motion, p, 0))
    return 1;
  if(s&&s->pending_ai_pc==0x211c08&&s->substate67_stage==46&&!word(p+0x2f4)&&
     em42_walk_row(s,p)==0x10b0&&completed_registered_motion_call(s,0,10,0)&&
     bound_recovery_row(s,0x10b0)&&completed_interval_sample(s->runtime.motion,p,0))return 1;
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  if (!a || s->pending_ai_pc != 0x211c08 || s->substate67_stage != 46 || half(p + 0x2f4) || p[0x2f6] < 1 ||
      p[0x2f6] > 3 || p[0x2f7] ||
      (!gh_r201_wave456_resource(&s->runtime.motion->b) && !gh_r201_solo_resource(&s->runtime.motion->b) && !gh_r501_em17_binding(&s->runtime.motion->b) &&
       !r600_reinforcement_owner(s, p) && a->entry.b.work->room != 0x607 &&
       !gh_enemy_stage7_is_cem00_entry(&a->entry.request, a->entry.b.work->room) &&
       !gh_enemy_stage8_is_cem00_entry(&a->entry.request, a->entry.b.work->room) &&
       !gh_enemy_mixed_is_cem00_entry(&a->entry.request, a->entry.b.work->room)) ||
      !registered_stage6_owner(s, p) || !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  const int attached = gh_enemy_timers_weapon_kind(&a->timers) != 0;
  return bound_recovery_row(s, gh_enemy_home_row(word(p + 0x564), 0, 1, attached)) ||
         bound_recovery_row(s, gh_enemy_home_row(word(p + 0x564), 1, 1, attached));
}

/* Original444770 sends240/24A to2638B4, the same ordinary200
 * selector. Admit only the observed native idle/turn source C1 here. */
static int stage4_md0_registered(const gh_enemy202_move *s, const uint8_t *p)
{
  /* Same original240 MD0 action tables after REL388 releases leader1.
   *Preserve its original54000000 request and consumed44000000 live word;
   *never remove the zero-flag requirement for other stage4 placements. */
  if (s && s->runtime.motion && r408_bridge_follower_owner(s, p) &&
      gh_r408_bridge_em0a_resource(&s->runtime.motion->b)&&!word(p+0x16c4))return 1;
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      !registered_motion(&s->runtime) || invalid_registered_motion_witness(s) ||
      !registered_own_motion_resource(s))
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_model *model = &e->initialize.model.model;
  const uint32_t dep = word(p + 0x564);
  if (e->request.object_kind != 0x20a || e->request.appearance || e->request.flags ||
      (dep != 0x240 && dep != 0x24a) || !gh_enemy_stage4_is_cem00_entry(&e->request, e->b.work->room) ||
      e->initialize.model.occurrence || !gh_enemy_entry_model_has_registered_resource(model) || p[0x1650] ||
      p[0x1651] != e->request.entry_number || half(p + 0x640) != e->request.entry_number ||
      word(p + 0x1644) != e->request.flags || word(p + 0x1648) != e->request.dependency_kind ||
      word(p + 0x164c) != e->request.dependency_flags || !positive_hp(p) || s->enemy->timers.held ||
      s->enemy->timers.loose || s->enemy->timers.room_weapon_handle || word(p + 0x6ec) || word(p + 0x6f0) ||
      p[0x17c3] > 1)
    return 0;
  return 1;
}

/* 435D60[dependency-202] selects 21487C for both 240 and its TXE alias.
 * Both return through 435F60[dependency-214] -> 214C94 after the root step. */
static int stage4_md0_step(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x2147d0 || (!stage4_md0_registered(s, p) &&
      !(em42_walk_row(s,p)==0xb0)) || half(p + 0x2f4) != 0x900 ||
      p[0x2f6] > 1 || p[0x2f7] > 2 || !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  if (!p[0x2f6])
    return bound_recovery_row(s, 0x98) || bound_recovery_row(s, 0xb0);
  return bound_recovery_row(s, 0xcc) || bound_recovery_row(s, 0xd4);
}

static int stage4_md0_idle_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if ((!stage4_md0_registered(s, p) && !(em42_walk_row(s,p)==0xb0)) || half(p + 0x2f4) || p[0x2f6] > 3 || p[0x2f7] ||
      s->pending_ai_pc != 0x211c08 || s->substate67_stage != 46 ||
      !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) ||
      !completed_interval_sample(s->runtime.motion, p, 0))
    return 0;
  return bound_recovery_row(s, p[0x2f6] == 1 || p[0x2f6] == 2 ? 0x98 : 0xb0);
}

/*435720[240-202] ->213F68: own R402 MD0 chaseB8/BC.
 *214274 calls262AA8 after the real sample/root/rank gate. */
/* Original214184 chooses on a wrapped own B8 sample. The same
 * invocation can reach2141EC after the first choice has already written
 * idle; do not rebind it or consume another selector draw to certify it. */
static int r402_md0_chase_return(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !r402_md0_default_grab_owner(s, p) || s->pending_ai_pc != 0x213ea8 || !s->runtime.motion ||
      s->runtime.timers != &s->enemy->timers || s->enemy->entry.object.view.bytes != p || p[0x1864] > 1 ||
      !completed_registered_motion_call(s, 0, 10, 0) || !bound_recovery_row(s, 0xb8))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (!m->motion.frames || m->step_stage || m->sequence_stage || m->sequence_pending ||
      !completed_interval_sample(m, p, 0))
    return 0;
  const int wrapped = stride_wrapped(m, p, m->motion.frames);
  if (half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1)
    return (s->substate67_stage == 203 && wrapped) ||
           (s->substate67_stage == 207 && !p[0x2f7] && isfinite(number(word(p + 0x618))) &&
            number(word(p + 0x618)) > 9.0f);
  return !word(p + 0x2f4) && s->substate67_stage == 207 && wrapped;
}

static int r402_md0_chase_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s)
    return 0;
  const int r408 = s->runtime.motion && r408_bridge_follower_owner(s, p) &&
                   gh_r408_bridge_em0a_resource(&s->runtime.motion->b)&&!word(p+0x16c4)&&
      r402_md0_default_grab_owner(s,p);
  if ((!r408 &&
       (!stage4_md0_registered(s, p) || s->runtime.entry->b.work->room != 0x402 ||
        s->runtime.entry->request.dependency_kind != 0x240 || s->runtime.entry->request.entry_number ||
        s->runtime.entry->resource.file_extent != 4351616u || word(p + 0x564) != 0x240 ||
        half(p + 0x640))) ||
      p[0x17c3] || s->pending_ai_pc != 0x213ea8 || s->substate67_stage != 209 ||
      !((half(p + 0x2f4) == 0x700 && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
        (r408 && !word(p + 0x2f4) && s->runtime.motion->motion.frames &&
         stride_wrapped(s->runtime.motion, p, s->runtime.motion->motion.frames))) ||
      !completed_registered_motion_call(s, 0, 10, 0) || !bound_recovery_row(s, 0xb8))
    return 0;
  return completed_interval_sample(s->runtime.motion, p, 0);
}

static gh_actor_motion_status triangle_rear_clear_00273c38(gh_enemy202_move *s,
    const uint8_t *p,int *clear);
static int registered_unarmed_em00_attack(const gh_enemy202_move *, const uint8_t *);
static int completed_md2_melee_sample(const gh_enemy202_move *,const uint8_t *);
/* Only the actual mode2 walk/turn callbacks take this common near
 *chooser; an arbitrary C1 on the same EMS actor is not a capability. */
static int r200_at07_goto_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (!m || !gh_r200_at07_goto_binding(&m->b) || !registered_motion(&s->runtime) ||
      !registered_own_motion_resource(s) || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->enemy->timers.held || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle || s->enemy->timers.room_weapon_factory)
    return 0;
  if (s->pending_ai_pc == 0x218c48 && (s->substate67_stage == 102 || s->substate67_stage == 104))
    return gh_r200_at07_walk_bound(m);
  if (s->pending_ai_pc == 0x214298 && (s->substate67_stage == 56 || s->substate67_stage == 52))
    return half(p + 0x2f4) == 0x800 && completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
           gh_r200_at07_goto_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                        m->blend_frames, m->flags);
  if (s->pending_ai_pc == 0x211c08 && (s->substate67_stage == 46 || s->substate67_stage == 52))
    return gh_r200_at07_idle_bound(m);
  return 0;
}
#include "game_enemy_move_attack_choice_00262aa8.inc"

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
    /*212804: EM64 holds four units, or sixteen within20deg. */
    if(late_boss_choice_owner(s,p)&&word(p+0x564)==0x264){
        const float facing=number(word(p+0x75c));
        if(!isfinite(facing))return stop(s,0x212804,GH_ACTOR_MOTION_UNSUPPORTED);
        radius=facing<number(0x3eb2b8c2u)?16.0f:4.0f;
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
            unsigned next=(r104||r202_ai_owner(s,p))&&distance>64.0f?0xb:6;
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

#include "game_enemy_move_devil_choice.inc"

/*434C70/434E70/435070[20F/226-202] bind CF8/D18/D20.
 *The completed recovery is the first handoff witness; subsequent native
 *idle/turn calls own their own C1, independent of an expired Take packet. */
static int r700_wave_idle_identity(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->enemy && s->pending_ai_pc == 0x211c08 && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p && gh_r700_wave_walk_binding(&s->runtime.motion->b) &&
         !half(p + 0x2f4) && p[0x2f6] <= 3 && !p[0x2f7] && p[0x17c3] <= 1 &&
         registered_stage6_owner_mirror(s, p, p[0x17c3]) && registered_own_motion_resource(s) &&
         !invalid_registered_motion_witness(s) && !s->runtime.timers->held && !s->runtime.timers->loose;
}
/*A chooser changes the action before the next Move. Retain the exact
 *CF8/D18/D20 invocation independently of the now-current selector. */
static int r700_wave_idle_predecessor(const gh_enemy202_move *s,const uint8_t *p)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         s->runtime.entry->object.view.bytes == p &&
         (gh_r700_wave_walk_binding(&s->runtime.motion->b) ||
          gh_r201_solo_unarmed_resource(&s->runtime.motion->b)) &&
         p[0x17c3] <= 1 && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0xcf8) || bound_recovery_row(s, 0xd18) || bound_recovery_row(s, 0xd20)) &&
         !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
         !s->runtime.motion->sequence_pending && completed_interval_sample(s->runtime.motion, p, 0);
}
/* 2705D8/262AA8 replace the destination, not the released C1.
 * Describe the original source invocation once for all fresh successors.
 * D08 loops: 157C18 wraps +430 but retains the pre-wrap SEQ sample. */
static int r700_wave_terminal_predecessor(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || !s->runtime.timers || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p ||
      (!gh_r700_wave_walk_binding(&s->runtime.motion->b)&&
       !gh_r201_solo_unarmed_resource(&s->runtime.motion->b)) ||
      p[0x17c3] > 1 || !registered_stage6_owner_mirror(s, p, p[0x17c3]) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p))
    return 0;
  if (r700_em0f_reverse44_handoff(s, p))
    return 1;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned mirror = 2u * p[0x17c3], dep = word(p + 0x564);
  if (dep != 0x20f && dep != 0x226)
    return 0;
  const uint32_t start = m->start_frame_bits;
  int issued =
      gh_r700_em0f_throw_issued_call(m) ||
      ((!start || start == 0x40c00000u) && completed_registered_motion_call(s, start, 3, 0x40u | mirror) &&
       bound_recovery_row(s, 0xd08));
  /* 214298's four own turn rows retain blend5; 21A538's real20F
   * DB0 pair retains blend10, including its original hot SEQ. */
  issued |= completed_registered_motion_call(s, 0, 5, mirror) &&
            (bound_recovery_row(s, 0xd28) || bound_recovery_row(s, 0xd30) || bound_recovery_row(s, 0xd40) ||
             bound_recovery_row(s, 0xd48) || bound_recovery_row(s, 0xd50));
  issued |= dep == 0x20f && completed_registered_motion_call(s, 0, 10, mirror) &&
            m->motion.offset == word(m->b.resource + 0xdb0) &&
            (m->sequence_offset == word(m->b.resource + 0xdb4) ||
             m->sequence_offset == word(m->b.resource + 0xdb8));
  if (!issued || !m->motion.frames)
    return 0;
  if (r702_issued_attack_ended_sample(m, p))
    return 1;
  uint16_t count = 0, observed = 0;
  return p[0x436] == 1 && stride_wrapped(m, p, m->motion.frames) &&
         gh_twin_sample_intervals(m, p, 1, &count, &observed) && completed_interval_sample(m, p, count);
}
static int r700_wave_idle_call(const gh_enemy202_move *s, const uint8_t *p)
{
  return r700_wave_idle_identity(s, p) && r700_wave_idle_predecessor(s, p);
}
static int r700_wave_idle_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r700_wave_idle_identity(s, p))
    return 0;
  if (r700_wave_idle_call(s, p))
    return 1;
  /*The actual mode7 chooser may return idle with D10/D38 still issued. */
  if(!p[0x2f6]&&!s->substate67_stage&&r700_warning_issued_sample(s,p))return 1;
  if(!p[0x2f6]&&!s->substate67_stage&&r700_wave_terminal_predecessor(s,p))return 1;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    const unsigned rows[3] = {0xcf8, 0xd18, 0xd20};
    for (unsigned i = 0; i < 3; i++) {
      if ((p[0x2f6] < 2) != (i == 0))
        continue;
      if (gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, rows[i], rows[i] + 4, 0, 10,
                                                     2u * p[0x17c3], 1))
        return 1;
    }
    return 0;
  }
  /*Both player Take19 and the separately captured native Give2E ledger
  *can reach the same authored F34/F3C terminal getup before idle. */
  if (word(p + 0x2f4) || (!r700_em26_heavy_recovery_source(s, p) && !r700_wave_body_getup_source(s, p)) ||
      !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  const unsigned row = bound_recovery_row(s, 0xf34) ? 0xf34 : bound_recovery_row(s, 0xf3c) ? 0xf3c : 0;
  return row && card_attack_ended(m, p, row == 0xf34 ? 46u : 33u, 0) &&
         completed_interval_sample(m, p, row == 0xf34 ? 2u : 1u);
}
static int r302_reinforcement_approach_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || !r302_reinforcement_jump_equipment(s, p) || s->pending_ai_pc != 0x213710 ||
      half(p + 0x2f4) != 0x600 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_actor_motion_call *c = &s->substate67_motion;
  const unsigned row = s->runtime.entry->request.entry_number == 2 ? 0x10c0 : 0xc0;
  if (c->active && !c->complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, row, row + 4, 0, 10,
                                                      2u * p[0x17c3], 1);
  if (gh_r302_reinforcement_approach_row(m))
    return 1;
  return !post && !p[0x2f6] && gh_r302_reinforcement_home_row(m);
}
static int r302_reinforcement_creep_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || !r302_reinforcement_jump_equipment(s, p) || s->pending_ai_pc != 0x2130c8 ||
      half(p + 0x2f4) != 0x500 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_actor_motion_call *c = &s->substate67_motion;
  const unsigned row = s->runtime.entry->request.entry_number == 2 ? 0x10b0 : 0xb0;
  if (c->active && !c->complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, row, row + 4, 0, 10,
                                                      2u * p[0x17c3], 1);
  if (gh_r302_reinforcement_creep_row(m))
    return 1;
  return !post && !p[0x2f6] && (gh_r302_reinforcement_home_row(m) || gh_r302_reinforcement_approach_row(m));
}
static int r302_reinforcement_step_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || !r302_reinforcement_jump_equipment(s, p) || s->pending_ai_pc != 0x2147d0)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (gh_r302_reinforcement_step_row(m) && ((half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] <= 2) ||
                                            (s->substate67_stage >= 106 && s->substate67_stage <= 109)))
    return 1;
  if (post || half(p + 0x2f4) != 0x900 || p[0x2f6] || p[0x2f7] > 2)
    return 0;
  const unsigned base = s->runtime.entry->request.entry_number == 2 ? 0x10e4 : 0xcc;
  if (c->active && !c->complete)
    return s->substate67_stage == 103 &&
           (s->reaction_resource_offset == base || s->reaction_resource_offset == base + 8) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, s->reaction_resource_offset,
                                                      s->reaction_resource_offset + 4, 0, 10,
                                                      2u * p[0x17c3], 1);
  if (s->substate67_stage && s->substate67_stage != 102)
    return 0;
  return gh_r302_reinforcement_home_row(m) || gh_r302_reinforcement_creep_row(m) ||
         gh_r302_reinforcement_approach_row(m) || gh_r302_reinforcement_attack_row(m);
}
static int r302_reinforcement_step_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r302_reinforcement_step_owner(s, p, 1) || s->substate67_stage != 109)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  return !m->step_stage && !m->sequence_stage && !m->sequence_pending && completed_interval_sample(m, p, 0);
}
static int r302_reinforcement_creep_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r302_reinforcement_creep_owner(s, p, 1) || s->substate67_stage != 188)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  return !m->step_stage && !m->sequence_stage && !m->sequence_pending && completed_interval_sample(m, p, 0);
}
static int r302_reinforcement_approach_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r302_reinforcement_approach_owner(s, p, 1) || s->substate67_stage != 79)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  return !m->step_stage && !m->sequence_stage && !m->sequence_pending && completed_interval_sample(m, p, 0);
}
static int r403_em06_home_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r403_em06_resource(&s->runtime.motion->b, 0) ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || word(p + 0x6ec) ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_factory ||
      s->runtime.timers->room_weapon_handle)
    return 0;
  return word(p + 0x564) == 0x21c ? r203_held_shield(s, p)
                                  : (!s->runtime.timers->held &&
                                     !gh_enemy_timers_weapon_kind(s->runtime.timers) && !word(p + 0x6f0));
}
static int r403_em06_home_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r403_em06_home_owner(s, p) || s->pending_ai_pc != 0x211c08 || s->substate67_stage != 46 ||
      half(p + 0x2f4) || p[0x2f6] > 3 || p[0x2f7] ||
      !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned base = gh_r403_em06_home_base(&m->b);
  return (bound_recovery_row(s, base) || bound_recovery_row(s, base + 8)) && !m->step_stage &&
         !m->sequence_stage && !m->sequence_pending;
}
static int r302_reinforcement_home_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  return s && r302_reinforcement_jump_equipment(s, p) && s->pending_ai_pc == 0x211c08 &&
         s->substate67_stage == 46 && !half(p + 0x2f4) && p[0x2f6] <= 3 && !p[0x2f7] &&
         gh_r302_reinforcement_home_row(m) && !m->step_stage && !m->sequence_stage && !m->sequence_pending;
}

static gh_actor_motion_status advance_substate0_00211c08(gh_enemy202_move *s,uint8_t *p)
{
    const gh_enemy_move_actor *actor_state=&s->runtime;
    gh_actor_motion *motion=actor_state->motion;
    const uint32_t dependency=word(p+0x564);
    const gh_boot_work *room_work=actor_state->entry->b.work;
    /* All three EM20 entries at indices 1E..20 in 434C70, 434E70
     * and 435070 select the same idle and turn rows. */
    const int devil = dependency >= 0x220 && dependency <= 0x222;
    if ((devil && dependency != 0x220 && !actor_state->entry->transform_owner) ||
        (devil && actor_state->entry->transform_owner &&
         (actor_state->entry->request.dependency_kind != dependency || !registered_devil_resource(s))))
      return stop(s, 0x211c08, GH_ACTOR_MOTION_UNSUPPORTED);
    /* Continuing idle/turn frames must retain the genuine C1 invocation,
     * including the side originally supplied by276468. A pending Bind owns
     * its old clip until the real release/begin operation completes. */
    if(devil&&actor_state->entry->transform_owner&&
       (p[0x2f6]==1||p[0x2f6]==3)&&
       (!s->substate67_motion.active||s->substate67_motion.complete)&&
       !registered_devil_idle_motion(s))return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r102_em00=room_work->room==0x102&&dependency==0x200;
    const int r104_boss=gh_enemy203_is_r104_entry(&actor_state->entry->request,room_work->room);
    /* 434C70/434E70 select the same MD1 idle/turn rows for 250 and 251. */
    const int r202_boss=dependency==0x251&&gh_actor_motion_r202_entry_owner(&motion->b);
    const gh_late_boss *late=gh_late_boss_placement(&actor_state->entry->request,room_work->room);
    const int late_idle=late&&(late->state==1||
        (room_work->room==0x401&&late->dependency==0x275&&!late->stamp&&!late->appearance&&late->state==0))&&
        late->dependency==dependency&&s->enemy&&
        actor_state->entry==&s->enemy->entry&&motion==&s->enemy->motion.motion&&
        half(p+0x640)==late->stamp&&gh_enemy_entry_model_has_registered_resource(&actor_state->entry->initialize.model.model);
    const int em78_idle = dependency == 0x278 && s->enemy && actor_state->entry == &s->enemy->entry &&
                          motion == &s->enemy->motion.motion && registered_r303_em78_owner(actor_state) &&
                          gh_enemy_r303_em78_wait_model(motion->b.model) &&
                          !gh_enemy_timers_held_weapon(actor_state->timers) &&
                          !gh_enemy_timers_room_weapon(actor_state->timers) && !half(p + 0x2f4) &&
                          p[0x2f6] <= 3;
    const int em79_idle=dependency==0x279&&s->enemy&&actor_state->entry==&s->enemy->entry&&
        motion==&s->enemy->motion.motion&&gh_r804_entry_binding(&motion->b);
    const int em50_idle=r104_boss||r202_boss||(late_idle&&dependency==0x250);
    const int r604_idle=r604_idle_owner(s,p);
    const int r600_initial = room_work->room == 0x600 && s->enemy &&
                             actor_state->entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
                             !actor_state->timers->held &&
                             !gh_enemy_timers_room_weapon(actor_state->timers) && !p[0x2f7] &&
                             gh_r600_initial_resource_state(&motion->b, 0);
    if(dependency==0x204&&!r604_idle)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
    const int player_alive=(int16_t)half(s->player->bytes+0x54a)>0;
    const int r200=gh_enemy_stage2_is_cem00_entry(&actor_state->entry->request,room_work->room);
    /* 2082C0 exchanges the EM01 texture. 434C70/434E70/435070
     * still select the same idle and both turns for runtime EM28. */
    const int lever_carrier =
        r200 && room_work->room == 0x205 && s->enemy && actor_state->entry == &s->enemy->entry &&
        motion == &s->enemy->motion.motion && actor_state->timers == &s->enemy->timers &&
        gh_r205_carrier_resource(&motion->b);
    const int carrier29 = gh_r200_em29_368_resource(&motion->b) ||
                          (lever_carrier && dependency == 0x229 && gh_r205_carrier_368(&motion->b));
    const int carrier28 =
        (lever_carrier && dependency==0x228 && !actor_state->timers->held) ||
        (r200 && dependency == 0x228 && room_work->room == 0x200 &&
        actor_state->entry->request.dependency_kind == 0x201 &&
        actor_state->entry->request.dependency_flags == 1 && half(p + 0x640) == 0xb &&
        actor_state->entry->request.entry_number == 0xb &&
        gh_enemy_entry_model_has_registered_resource(&actor_state->entry->initialize.model.model));
    const unsigned weapon=gh_enemy_timers_weapon_kind(actor_state->timers);
    const int r400_idle=registered_r400_wake_owner(s,p);
    const int stage4_md3 =
        s->enemy && actor_state->entry == &s->enemy->entry && dependency == 0x21d &&
        actor_state->entry->request.object_kind == 0x20a && room_work->room == 0x408 &&
        gh_enemy_stage4_is_cem00_entry(&actor_state->entry->request, room_work->room) &&
        gh_enemy_entry_model_has_registered_resource(&actor_state->entry->initialize.model.model) &&
        actor_state->entry->initialize.model.occurrence == 3;
    const int stage4_379 =
        s->enemy && actor_state->entry == &s->enemy->entry &&
        gh_enemy_entry_model_requests_weapon(&actor_state->entry->initialize.model.model, 0x379) &&
        gh_registered_equipment_owner(actor_state->entry, gh_enemy_timers_held_weapon(actor_state->timers),
                                      0x379);

    const int r700_idle=r700_wave_idle_owner(s,p);
    const int em24_idle=gh_r700_em24_recovery_binding(&motion->b) && !half(p+0x2f4) &&
        p[0x2f6]<=3 && !p[0x2f7] && p[0x17c3]<=1 && !weapon &&
        registered_stage6_owner_mirror(s,p,p[0x17c3]) && !invalid_registered_motion_witness(s);
    const int r702_idle =
        (gh_r205_em1a_resource(&motion->b) || gh_r201_wave456_resource(&motion->b) ||
         gh_r201_solo_resource(&motion->b) || gh_r501_deck_native_binding(&motion->b) ||
         gh_r501_em17_binding(&s->runtime.motion->b) || r600_reinforcement_owner(s, p) ||
         room_work->room == 0x607 ||
         gh_enemy_stage7_is_cem00_entry(&actor_state->entry->request, room_work->room) ||
         gh_enemy_entry_model_is_em1f_clone(&actor_state->entry->initialize.model.model) ||
         gh_enemy_stage8_is_cem00_entry(&actor_state->entry->request, room_work->room) ||
         gh_enemy_mixed_is_cem00_entry(&actor_state->entry->request, room_work->room)) &&
        (registered_stage6_owner(s, p) || r700_idle || em24_idle || r205_em1a_move_owner(s, p));
    const int street_idle =
        (room_work->room == 0x300 || r304_em05_owner(s,p)) && r300_street_owner(s, p) &&
        r300_home_equipment(s) && !word(p + 0x6ec);
    const int r302_home = r302_reinforcement_jump_equipment(s,p);
    const int r403_home = r403_em06_home_owner(s,p);
    /* Left-hand shields use +6F0, independent of the +6EC attack pair. */
    unsigned held = (r403_home || street_idle || r302_home || r200 || r400_idle || gh_r501_deck_native_binding(&motion->b) ||
                     (gh_r205_em1a_resource(&motion->b) && r200_em1a_independent_shield(s, p))) &&
                            weapon == 0x366
                        ? 0
                        : weapon;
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
        /* 434C70/434E70/435070 select the same MD1 and MD2 pairs as
         * the home path for all five resolved R500 dependencies. */
        const int idle500 =
            s->enemy && gh_r500_em0e_resource(&motion->b) && actor_state->entry == &s->enemy->entry &&
            actor_state->timers == &s->enemy->timers && motion == &s->enemy->motion.motion && !held &&
            !word(p + 0x6f0) && !word(p + 0x738) && !s->enemy->timers.held && !s->enemy->timers.loose &&
            !gh_enemy_timers_room_weapon(&s->enemy->timers) && registered_own_motion_resource(s) &&
            !invalid_registered_motion_witness(s);
        if (idle500 || r403_home || street_idle || r702_idle || r302_home)
          offset = gh_enemy_home_row(dependency, 0, 1, 0);
        else switch(dependency){
        case 0x227:
            if(!r105_exchanged_enemy(room_work,p)&&
               !r101_scenery_enemy(room_work,p)&&!r101_gate_exchanged_enemy(room_work,p)&&
               !r102_east_em27(room_work,p)&&!r101_arena_em27(room_work,p)&&!r103_balcony_movement(s,p)&&
               !r204_far_exchange(s,p)&&!registered_em27_default_placement(s,p)&&!gh_r200_at07_goto_binding(&motion->b))
                return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            /* EM27 uses the default original clip pair. */
            offset=0x98;
            break;
        case 0x228:
            if(!carrier28)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            /* fall through */
        case 0x201:
            if(!r200&&!r600_initial)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            /* 211CBC is the underflow path for the ordinary stage-two cEm01. */
            offset=0x98;break;
        case 0x204:if(!r604_idle||held)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);offset=0x98;break;
        case 0x200:offset=0x98;break;
        case 0x229:
            if(!carrier29)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=0x648;break;
        case 0x202:case 0x203:offset=0x648;break;
        case 0x205:
            /* 434C70[3] / 434E70[3] / 435070[3] share 208's idle and turn. */
            if(held||(!r202_escort_owner(s,p)&&!r206_landed_em05(s,p)))return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=0x1560;
            break;
        case 0x208:case 0x21c:
            /* 434C70[6,26] reuse the app12 waiting clips after landing. */
            if(held||!r203_arrival_owner(s,p))return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=dependency==0x208?0x1560:0x10a8;
            break;
        case 0x20b:
            /* 434C70[9] and 434E70[9] share EM0A's idle and turn clips. */
            if(!room_work||room_work->room!=0x203||!s->enemy||held||
               !gh_enemy_stage2_is_cem00_entry(&s->enemy->entry.request,room_work->room)||
               s->enemy->entry.request.dependency_kind!=dependency||
               !gh_enemy_entry_model_has_registered_resource(&actor_state->entry->initialize.model.model))
                return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            /* fall through */
        case 0x20a:offset=0x828;break;
        case 0x20c:
            if(!r200)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=0x1eac;
            break;
        case 0x248:case 0x24c:case 0x21d:case 0x22c:
            if((!r400_idle&&!stage4_md3)||held)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=0x10a8;break;
        case 0x21a:
          if(r600_initial){offset=0x10a8;break;}
          /* The other native EM1A placements use the same 211CFC idle.
             * Exclude the TXE variants whose runtime dependency differs. */
          if (p[0x2f7] || (!(r200 && (!half(p + 0x640) ||
                                      (room_work->room == 0x200 &&
                                       actor_state->entry->request.dependency_kind == 0x21a &&
                                       actor_state->entry->request.entry_number == half(p + 0x640) &&
                                       !actor_state->entry->request.dependency_flags &&
                                       gh_enemy_entry_model_has_registered_resource(
                                           &actor_state->entry->initialize.model.model)))) &&
                           !r206_shield_owner(s, p)))
            return stop(s, 0x211c08, GH_ACTOR_MOTION_UNSUPPORTED);
          offset = 0x10a8;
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
        case 0x240:case 0x24a:case 0x249:case 0x24e:
            /* 434C70 dispatches on the live post-exchange dependency. */
            if((held&&!stage4_379)||!s->enemy||actor_state->entry->request.object_kind!=0x20a||
               !gh_enemy_stage4_is_cem00_entry(&actor_state->entry->request,room_work->room)||
               !gh_enemy_entry_model_has_registered_resource(&actor_state->entry->initialize.model.model))
                return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=dependency==0x240||dependency==0x24a?0x98:0x10a8;
            break;
        /* 434C70[220..222 - 202] shares the original 211EB0 idle pair. */
        case 0x220:case 0x221:case 0x222:offset=0x1bc0;break;
        /*434C70[275-202] is the same211ED0 native2274/2278 leaf.
         * The exact placement above excludes the still-waiting stamp2. */
        case 0x275:
        case 0x276: /*434C70 ->211ED0: native2274/2278, same strict late owner.*/
        case 0x256:case 0x260:case 0x264:
            /* 434C70 selects the entry rows. EM60 goes to 211DF4. */
            if(!late_idle||held)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=late->first;
            break;
        case 0x252:
            if(held||!registered_r302_em52_owner(actor_state))return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=0x24ec; /* 434C70 -> 211D1C */
            break;
        case 0x278:
          if (!em78_idle)
            return stop(s, 0x211c08, GH_ACTOR_MOTION_UNSUPPORTED);
          offset = 0x1fb0;
          break;
        case 0x279:
          if (!em79_idle)
            return stop(s, 0x211c08, GH_ACTOR_MOTION_UNSUPPORTED);
          if (!turning && (word(p + 0x6ec) || held)) {
            gh_actor_motion_status z = gh_enemy_timers_break_r804_362_001d0818(
                actor_state->timers, actor_state->entry, motion->b.sound, motion->b.sound_context, &pc);
            if (z)
              return stop(s, pc ? pc : 0x1d0818, z);
            held = 0; /*26B21C ended the native attachment. */
          }
          offset = 0x1fb0;
          break;
        case 0x250:case 0x251:
            if(!em50_idle||held)return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
            offset=0x18f0;
            break;
        default:return stop(s,0x211c08,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        if(turning){
            int idle_negative=1;
            const int em02_turn=dependency==0x202||dependency==0x203||carrier29;
            const int em0f_turn=s->enemy&&r101_arena_em0f(s->enemy);
            const int r408_home=s->runtime.motion&&r408_bridge_follower_owner(s,p)&&
                gh_r408_bridge_em0a_resource(&s->runtime.motion->b)&&!word(p+0x16c4);
            const int boss_turn = r400_idle || stage4_md3 || stage4_379 ||
                                  r103_arena_boss(actor_state->entry) || dependency == 0x252 ||
                                  dependency == 0x21c; /* 434E70 -> 21228C */
            if (!idle500 && !street_idle && !r702_idle && !r302_home && dependency != 0x205 && dependency != 0x208 && dependency != 0x20a &&
                dependency != 0x20b && dependency != 0x200 && !em02_turn && !devil && dependency != 0x227 &&
                !boss_turn && !em50_idle && !em79_idle && !em78_idle && !late_idle && !r604_idle && !em0f_turn &&
                !carrier28 && !r408_home && !(r600_initial && (dependency == 0x201 || dependency == 0x21a)) &&
                !(r200 && (dependency == 0x201 || dependency == 0x20c || dependency == 0x21a)))
              return stop(s, 0x2120e8, GH_ACTOR_MOTION_UNSUPPORTED);
            if(!s->substate67_motion.active){
                float actor[3],target[3],turn;
                if(!position(&actor_state->entry->object.view,actor)||!position(s->player,target)||
                    gh_player_target_angle_002da038(s->elf,s->elf_bytes,actor,target,
                        number(word(p+0x104)),number(0x40490fdb),&turn,&pc))
                    return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
                if (r700_idle || gh_r201_solo_resource(&motion->b))
                  idle_negative = turn < 0;
            } else if (r700_idle || gh_r201_solo_resource(&motion->b)) {
              const gh_actor_motion_call *c = &s->substate67_motion;
              const uint8_t *r = actor_state->entry->resource.bytes;
              if (c->motion_offset == word(r + 0xd18) && c->candidate_offset == word(r + 0xd1c))
                idle_negative = 1;
              else if (c->motion_offset == word(r + 0xd20) && c->candidate_offset == word(r + 0xd24))
                idle_negative = 0;
              else
                return stop(s, 0x212510, GH_ACTOR_MOTION_UNSUPPORTED);
            }
            /*434E70 is negative;435070 is nonnegative for this native wave. */
            offset = (em78_idle || em79_idle) ? 0x1fb8
                     : (idle500 || r403_home || r702_idle || street_idle || r302_home)
                         ? gh_enemy_home_row(
                               dependency, 1,
                               (r700_idle || gh_r201_solo_resource(&motion->b)) ? idle_negative : 1, 0)
                     : dependency == 0x256 ? 0x25dc
                     : dependency == 0x260 ? 0x3040
                     : dependency == 0x264 ? 0x3274
                     : (dependency == 0x275 || dependency == 0x276) ? 0x227c /*434E70/435070 ->212504*/
                     : dependency == 0x200 || dependency == 0x201 || dependency == 0x227 || carrier28 ||
                             r604_idle || r408_home
                         ? 0xb0
                     : em02_turn                                    ? 0x650
                     : devil                                        ? 0x1bc8
                     : (dependency == 0x205 || dependency == 0x208) ? 0x1568
                     : em50_idle                                    ? 0x18f8
                     : (boss_turn || dependency == 0x21a)           ? 0x10b0
                     : dependency == 0x20c                          ? 0x1eb4
                     : em0f_turn                                    ? 0xd20
                                                                    : 0x830;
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
                if ((s->substate67_stage == MELEE_FOLLOWUP_STAGE &&
                     (mixed_attack_owner(s, p) || em42_attack_owner(s, p) ||
                      r402_md0_attack_owner(s, p))) ||
                    stage4_md0_idle_choice(s, p) || (s->substate67_stage == 109 && stage4_md0_step(s, p)) ||
                    r702_idle || r204_3b7_idle_choice(s, p) || r204_rest_choice(s, p) ||
                    registered_r400_choice(s, p) || late_boss_choice_owner(s, p) ||
                    r202_escort_choice_owner(s, p) || r604_idle_owner(s, p) ||
                    (r600_initial && (dependency == 0x201 || dependency == 0x21a) &&
                     s->substate67_stage == 46 && !half(p + 0x2f4)) ||
                    registered_r203_attack_choice(s, p) || registered_unarmed_em00_choice_owner(s, p) ||
                    registered_em02_destination_idle(s, p) || registered_em0a_locomotion_choice(s, p) ||
                    r205_em1a_choice_owner(s, p) || em50_idle || r302_reinforcement_home_choice(s, p) ||
                    r500_em0e_idle_choice(s,p) || r408_bridge_combat_idle(s,p) || r403_em06_home_choice(s,p) ||
                    r300_wave_choice(s, p) || r300_area2_choice(s, p) || r303_em78_idle_choice(s, p) ||
                    registered_r302_em52_owner(actor_state) || r101_em00_stamp12(room_work->room, p) ||
                    r101_em00_stamp15(room_work->room, p) || r101_em02_stamp5(room_work->room, p) ||
                    r101_em03_stamp0(room_work->room, p) || r101_em03_stamp13(room_work->room, p) ||
                    r102_em00 || r103_arena_jumper(actor_state->entry) ||
                    r103_arena_boss(actor_state->entry) || r103_arena_em0a(actor_state->entry) ||
                    r100_em0a || r102_gate_em0a(room_work, p) || registered_em02_equipped_choice(s, p) ||
                    registered_em02_pursuit_choice(s, p) || r100_stamp18_armed_approach(s->enemy, p) ||
                    r100_far_stamp18(s->enemy, p, distance) || r100_far_em03 ||
                    (distance > 144.0f && r100_at2_released_em02(actor_state->entry, p)) ||
                    (r200 &&
                     (distance > 144.0f || (dependency == 0x200 && gh_r200_creep05_resource(&motion->b)) ||
                      dependency == 0x202 || dependency == 0x21a || r200_em29_368_idle_choice(s, p) ||
                      r205_carrier_choice_source(s, p) || r200_at07_goto_choice(s, p) || carrier28 ||
                      (dependency == 0x201 && (stamp == 6 || stamp == 7)) ||
                      (dependency == 0x20c && stamp == 12))) ||
                    ordinary_approach_range(s, p, distance) ||
                    (r101_arena_airborne(s->enemy) && (dependency == 0x200 || dependency == 0x203 ||
                                                       (dependency == 0x202 && stamp == 0x27))) ||
                    r101_arena_em0f(s->enemy) || r100_at2_formation(room_work, p) ||
                    r100_at2_enemy(room_work, p) || r100_at3_enemy(room_work, p) ||
                    r101_scenery_enemy(room_work, p) || r101_gate_exchanged_enemy(room_work, p) ||
                    r102_area11_em02(room_work, p) || r102_gate_reinforcement(room_work, p) ||
                    r105_opening_enemy(room_work, p) || r102_east_em27(room_work, p) ||
                    r101_arena_em27(room_work, p) || r103_balcony_movement(s, p) ||
                    r206_initial_idle(s, p) ||
                    (dependency == 0x227 && registered_em27_default_idle(s, p)) ||
                    r105_gate_approach(actor_state->entry->b.work, p) ||
                    (dependency == 0x200 && actor_state->entry->b.work->room == 0x100 &&
                     distance <= 144.0f)) {
                  status = continue_ordinary_00212670(s, p, distance);
                  if (status)
                    return status;
                  if (s->substate67_stage != 101)
                    s->substate67_stage = 5;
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

/* These two cEm00 MD0 owners use different species-specific entry rows. */
static int registered_r302_em52_owner(const gh_enemy_move_actor *rt)
{
 const gh_enemy_entry *e=rt?rt->entry:NULL;const gh_actor_motion *m=rt?rt->motion:NULL;
 if(!e||!e->b.work||!m||!gh_enemy252_is_r302_entry(&e->request,e->b.work->room)||
    !registered_motion(rt)||!gh_enemy_entry_model_has_registered_resource(m->b.model)||
    m->b.model!=&e->initialize.model.model||e->initialize.model.occurrence||
    m->b.resource_bytes!=e->resource.file_extent||e->object.view.size<0x186c)return 0;
 const uint8_t *p=e->object.view.bytes;
 return word(p+0x1644)==e->request.flags&&word(p+0x1648)==0x252&&!word(p+0x164c)&&
  !p[0x1650]&&!p[0x1651]&&!p[0x17c3]&&word(p+0x564)==0x252&&!half(p+0x640);
}

static int registered_r303_em78_owner(const gh_enemy_move_actor *rt)
{
 const gh_enemy_entry *e=rt?rt->entry:NULL;const gh_actor_motion *m=rt?rt->motion:NULL;
 if(!e||!e->b.work||!m||!gh_enemy278_is_r303_entry(&e->request,e->b.work->room)||
    !registered_motion(rt)||!gh_enemy_entry_model_has_registered_resource(m->b.model)||
    m->b.model!=&e->initialize.model.model||e->initialize.model.occurrence||
    m->b.resource_bytes!=e->resource.file_extent)return 0;
 const uint8_t *p=e->object.view.bytes;
 return word(p+0x1644)==e->request.flags&&word(p+0x1648)==0x278&&!word(p+0x164c)&&
  !p[0x1650]&&!p[0x1651]&&p[0x17c3]<=1;
}

static int registered_r303_partner_owner(const gh_enemy_move_actor *rt)
{
 const gh_enemy_entry *e=rt?rt->entry:NULL;const gh_actor_motion *m=rt?rt->motion:NULL;
 if(!e||!e->b.work||!m||!gh_enemy278_is_r303_partner(&e->request,e->b.work->room)||
    !registered_motion(rt)||!gh_enemy_entry_model_has_registered_resource(m->b.model)||
    m->b.model!=&e->initialize.model.model||e->initialize.model.occurrence!=1||
    m->b.resource_bytes!=e->resource.file_extent||e->object.view.size<0x186c)return 0;
 const uint8_t *p=e->object.view.bytes;
 return word(p+0x1644)==e->request.flags&&word(p+0x1648)==0x20f&&!word(p+0x164c)&&
  p[0x1650]==13&&p[0x1651]==1&&word(p+0x564)==0x20f&&p[0x17c3]<=1;
}

static gh_actor_motion_status body_give_00262750(gh_enemy202_move *,uint8_t *,unsigned);

/* Original20FA7C uses3BF1C8: state7B selects241EB0.
 * All recovered phases retain their original C1/root/body order. */
static gh_actor_motion_status advance_partner_00241eb0(gh_enemy202_move *s,uint8_t *p)
{
 enum { ENTER=190, BIND, PREFIX, BODY, STEP, ROTATE, TRANSLATE, LAND };
 if(!registered_r303_partner_owner(&s->runtime))return stop(s,0x241eb0,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_enemy_actor *enemy=s->enemy;gh_actor_motion *motion=s->runtime.motion;
 const gh_title_player_view *actor=&enemy->entry.object.view;gh_boot_work *work=enemy->b.entry.work;uint32_t pc=0;
 /* Original70C is an optional OM3D1 reference. Do not reinterpret a guest
  * pointer as a native object or discard its original retirement check. */
 if(word(p+0x70c))return stop(s,0x241edc,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!s->substate67_stage){s->substate67_phase=p[0x2f6];s->substate67_stage=ENTER;}
 const unsigned phase=s->substate67_phase;
 if(phase>3)return stop(s,0x241eb0,GH_ACTOR_MOTION_UNSUPPORTED);
 if(s->substate67_stage==ENTER){
  if(!(phase&1u)){
   if(phase==2){float xyz[3];if(!position(actor,xyz))return stop(s,0x26e7a8,GH_ACTOR_MOTION_BOUNDS);memcpy(p+0x1660,xyz,12);}
   s->substate67_stage=BIND;
  }else s->substate67_stage=PREFIX;
 }
 if(s->substate67_stage==BIND){
  gh_actor_motion_call *call=&s->substate67_motion;
  if(!call->active){
   const gh_object_view *r=&enemy->entry.resource;
   const size_t row=phase?0xd68:0xd60;
   if(!r->file_extent_known||r->file_extent>r->size||r->file_extent<row+8)return stop(s,0x2a8578,GH_ACTOR_MOTION_BOUNDS);
   gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,motion,&motion->b,
    word(r->bytes+row),word(r->bytes+row+4),0,phase?3:0,p[0x17c3]?2:0,0);
   if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
  }
  gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
  if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
  ++p[0x2f6];if(!phase)put(p+0x548,0x00010001);s->substate67_stage=PREFIX;
 }
 if(s->substate67_stage==PREFIX){
  if(phase<=1){put(p+0x16d0,word(p+0x16d0)|0x1000u);s->substate67_stage=BODY;}
  else s->substate67_stage=STEP;
 }
 if(s->substate67_stage==BODY){
  gh_actor_motion_status status=body_give_00262750(s,p,2);if(status)return status;
  put(p+0x16d0,word(p+0x16d0)|0x30000u);s->substate67_stage=STEP;
 }
 if(s->substate67_stage==STEP){
  int ended;if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
  gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(status)return stop(s,pc?pc:0x157c18,status);
  if(ended){if(phase<=1)p[0x2f6]=2;else ++p[0x2f6];}
  s->substate67_stage=ROTATE;
 }
 if(s->substate67_stage==ROTATE){
  if(gh_player_root_rotation_scaled_0014f9f0(actor,work,1,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=TRANSLATE;
 }
 if(s->substate67_stage==TRANSLATE){
  if(gh_player_root_translation_0014f928(actor,work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=LAND;
 }
 if(s->substate67_stage==LAND){
  if(phase<=1&&(half(p+0x3ac)&0x10)){
   float point[4]={0};gh_scene_ray_request ray={.mask=2,.segmented=1,.hit_position=point};
   memcpy(ray.from,p+0x490,12);if(!position(actor,ray.to))return stop(s,0x242000,GH_ACTOR_MOTION_BOUNDS);
   ray.from[3]=ray.to[3]=1;fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x242048,GH_ACTOR_MOTION_CALLEE);
   ray.from[1]=add(ray.from[1],0.5f);if(fesetenv(&env))return stop(s,0x242048,GH_ACTOR_MOTION_CALLEE);
   int hit;if(!enemy->b.actors||gh_scene_ray_query_00131e10(enemy->b.actors,&ray,&hit,&pc))return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
   if(hit==1){memcpy(actor->alias_f0+4,point+1,4);p[0x2f6]=2;}
  }
  s->substate67_stage=5;
 }
 return advance_state0_tail(s,p);
}

#include "game_enemy_move_r701_em26_17.inc"

static int r301_em0c_creep_turn_owner(const gh_enemy202_move *s, const uint8_t *p, unsigned mode, int post)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      !gh_r301_em0c_jump_resource(&s->runtime.motion->b) || !registered_stage6_owner(s, p) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) ||
      s->pending_ai_pc != (mode == 0x500 ? 0x2130c8u : 0x214298u))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned row = gh_r301_em0c_creep_turn_row(m);
  if (post)
    return mode == 0x500 ? row == 0x1eb4 : row == 0x85c || row == 0x864;
  if (half(p + 0x2f4) != mode || p[0x2f6] > 1 || p[0x2f7] > (mode == 0x500 ? 0u : 1u))
    return 0;
  if (p[0x2f6])
    return mode == 0x500 ? row == 0x1eb4 : row == 0x85c || row == 0x864;
  return registered_own_motion_resource(s) && registered_motion(&s->runtime);
}

static gh_actor_motion_status advance_substate8_00214298(gh_enemy202_move *s,uint8_t *p)
{
    if((word(p+0x564)==0x275||word(p+0x564)==0x276)&&!r700_native08_owner(s,p))return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
    if(word(p+0x564)==0x264&&!r602_turn_owner(s,p))return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_boot_work *work=enemy->b.entry.work;
    const int boss=r103_arena_boss(&enemy->entry);
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room);
    /*435940/435B40 select EM0B's own EM06 864/85C turn pair too.
     * Authenticate the existing exact R203 MD3 occurrence2 owner; this
     * is not a new generic room/dependency admission. */
    const int r203_em0b_turn = gh_actor_motion_r203_em0b_owner(&motion->b) &&
                               s->runtime.entry == &enemy->entry && s->runtime.motion == motion &&
                               s->runtime.timers == &enemy->timers && enemy->entry.object.view.bytes == p &&
                               registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
                               positive_hp(p) && p[0x17c3] <= 1 && p[0x2f7] <= 1 && !word(p + 0x6ec) &&
                               !enemy->timers.held && !enemy->timers.loose &&
                               !enemy->timers.room_weapon_handle;
    const int r200_turn = (gh_enemy201_is_r200_entry(&enemy->entry.request, work->room) &&
                           motion->b.work == work && registered_motion(&s->runtime)) ||
                          r203_em0b_turn || r301_em0c_creep_turn_owner(s,p,0x800,0) ||
                          r301_em0c_creep_turn_owner(s,p,0x800,1);
    /* 214298 selects by runtime emNo; registration authenticates the original
     * request, model and resource, including dependency200 -> runtime227. */
    const int em27=word(p+0x564)==0x227;
    const int r604_turn=r604_turn_owner(s,p);
    const int r202_escort=r202_escort_turn_owner(s,p,0x800);
    if(word(p+0x564)==0x205&&!r202_escort&&!r300_street_owner(s,p))return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
#include "game_enemy_move_r206_turn_gate.inc"
    if(word(p+0x564)==0x204&&!r604_turn)return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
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
            const unsigned stage_turn=stage_turn_row(s,p,positive);
            if (r300_street_owner(s, p) && r300_home_equipment(s) && p[0x2f7] <= 1 && !word(p + 0x6ec) &&
                r300_turn_pair(word(p + 0x564)))
              offset = r300_turn_pair(word(p + 0x564)) + (positive ? 8u : 0u);
            else if (stage_turn)
              offset = stage_turn;
            else switch(word(p+0x564)){
            case 0x227:
                /* Original 4359DC/435BDC select the default turn rows. */
                offset=positive?0xe4:0xdc;
                break;
            case 0x201:
                if(work->room!=0x200||(half(p+0x640)!=6&&half(p+0x640)!=7)||p[0x1650]||p[0x2f7]>1)
                    return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                /* dep0201 underflows both authored turn tables. */
                offset=positive?0xe4:0xdc;break;
            case 0x204:if(!r604_turn)return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);offset=positive?0xe4:0xdc;break;
            case 0x205:if(!r202_escort)return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);offset=positive?0x159c:0x1594;break;
            case 0x208:
              if (!r203_em08_shared_owner(s, p) || p[0x2f7] > 1)
                return stop(s, 0x214298, GH_ACTOR_MOTION_UNSUPPORTED);
              /*435960->2143F8;435B60->2145A4.*/
              offset = positive ? 0x159c : 0x1594;
              break;
            case 0x200:offset=positive?0xe4:0xdc;break;
            case 0x202:case 0x203:offset=positive?0x684:0x67c;break;
            case 0x20b:case 0x20c:case 0x20d:case 0x20e:case 0x218:
            case 0x245:case 0x246:case 0x247:case 0x24f:
                if(!r200_turn)return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                /* Original214298 shares this resource-row family with20A. */
                offset=positive?0x864:0x85c;break;
            case 0x21a:
                if(!r206_turn&&((!gh_r200_em1a_group_resource(&motion->b)&&!gh_r205_em1a_resource(&motion->b))||p[0x2f7]>1))
                    return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                /* 435940/435B40 are indexed by (emNo - 200). Both
                 * 21A and 248 use 2143B8/214564, even with a left shield. */
                offset=positive?0x10d4:0x10cc;break;
            case 0x20a:offset=positive?0x864:0x85c;break;
            case 0x248:case 0x24c:case 0x21d:case 0x22c:
                if(!registered_r400_wake_owner(s,p))return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                offset=positive?0x10d4:0x10cc;break;
            case 0x252:
                /* 435940/435B40 both select the same pair as the twins. */
                if(!registered_r302_em52_owner(&s->runtime))return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                offset=positive?0x10d4:0x10cc;
                break;
            case 0x214:case 0x215:
                if(!boss)return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                offset=positive?0x10d4:0x10cc;
                break;
            case 0x251:
                if(!r202_ai_owner(s,p))return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                /* Original4359D0/435BD0 share21444C/2145F8 with250. */
                /* fall through */
            case 0x250:
                if(!r104&&!r202_ai_owner(s,p))return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
                offset=positive?0x192c:0x1924;
                break;
            case 0x265:
              if (!gh_enemy_r704_model(motion->b.model) || invalid_registered_motion_witness(s) ||
                  !positive_hp(p) || p[0x2f7] > 1 || p[0x17c3] || word(p + 0x6ec) || word(p + 0x744))
                return stop(s, word(p + 0x744) ? 0x27e7f0 : 0x214298, GH_ACTOR_MOTION_UNSUPPORTED);
              /*435940[65h]->21448C,435B40[65h]->214638.*/
              offset = (word(p + 0x16d4) & 0x20000000u) ? (positive ? 0x38d8 : 0x38d0)
                                                        : (positive ? 0x3750 : 0x3748);
              break;
            case 0x275:
            case 0x276:
              if (!r700_native08_owner(s, p))
                return stop(s, 0x214298, GH_ACTOR_MOTION_UNSUPPORTED);
              offset = positive ? 0x22ac : 0x22a4;
              break;
            case 0x260:
              if (work->room != 0x504 || !gh_em60_ranged23_resource(&motion->b) || !positive_hp(p) ||
                  p[0x17c3] > 1 || p[0x2f7] > 1 || invalid_registered_motion_witness(s))
                return stop(s, 0x214298, GH_ACTOR_MOTION_UNSUPPORTED);
              /* 435940[60] and 435B40[60] reach 21446C and 214618. */
              offset = positive ? 0x3070 : 0x3068;
              break;
            case 0x264:
              if(!r602_turn_owner(s,p))return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);
              offset=positive?0x3284:0x327c;break;
            case 0x256:
              if (work->room != 0x806 || !late_boss_choice_family(s, p) || p[0x2f7] > 1)
                return stop(s, 0x214298, GH_ACTOR_MOTION_UNSUPPORTED);
              /*435940[56h] ->214398,435B40[56h] ->214544. */
              offset = positive ? 0x25a4 : 0x259c;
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
                /*2146C4 raw t1=0 also releases the R702 unarmed201 turn. */
                0,5,p[0x17c3]?2:0,gh_r600_reinforcement_binding(&motion->b)||gh_r702_plain_binding(&motion->b)||
                    (!r104&&word(p+0x564)!=0x201&&word(p+0x564)!=0x252&&!gh_r500_em0e_resource(&motion->b)));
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

/* Retain only the actual left366 owner and issued C1 through the 2705D8 choice. */
static int r203_shield_step(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x2147d0 || !r203_held_shield(s, p) || !positive_hp(p) || p[0x17c3] > 1 ||
      word(p + 0x6ec) || !registered_motion(&s->runtime) || !registered_own_motion_resource(s))
    return 0;
  if (!s->substate67_stage && half(p + 0x2f4) == 0x900 && p[0x2f6] <= 1 && p[0x2f7] <= 2)
    return !p[0x2f6] || gh_r203_shield_step_pair(s->runtime.motion) != 0;
  if (!gh_r203_shield_step_pair(s->runtime.motion))
    return 0;
  if (s->substate67_stage == 106)
    return half(p + 0x2f4) == 0x900 && p[0x2f6] == 1 && p[0x2f7] < 2 &&
           completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && p[0x436] == 1 &&
           completed_interval_sample(s->runtime.motion, p, 0);
  return 0;
}
static int r301_em0c_step_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x2147d0 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r301_em0c_jump_resource(&s->runtime.motion->b) ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || half(p + 0x2f4) != 0x900 || p[0x2f6] > 1 ||
      p[0x2f7] > 2 || p[0x17c3] > 1 || word(p + 0x6ec) || word(p + 0x6f0) || s->enemy->timers.held ||
      gh_enemy_timers_weapon_kind(&s->enemy->timers))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (post)
    return gh_r301_em0c_step_row(m) && s->substate67_stage >= 104 && s->substate67_stage <= 109;
  if (p[0x2f6])
    return gh_r301_em0c_step_row(m) != 0;
  return !s->substate67_stage && !m->step_stage && !m->sequence_stage && !m->sequence_pending &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0x1eac) || gh_r301_em0c_walk_row(m)) && completed_interval_sample(m, p, 0);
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
    const int em27=r702_armed_owner(s,p)||r105_exchanged_enemy(work,p)||r101_scenery_enemy(work,p)||
        r101_gate_exchanged_enemy(work,p)||r102_east_em27(work,p)||r101_arena_em27(work,p)||r103_balcony_movement(s,p)||
        (half(p+0x2f4)==0x900&&p[0x2f6]<=1&&(registered_north_exchange(s,p)||r204_far_exchange(s,p)));
    const int boss=r103_arena_boss(&enemy->entry);
    const int em0f=r101_arena_em0f(enemy);
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room);
    const int r200 = (gh_r200_em1a_group_resource(&motion->b)||gh_r205_em1a_resource(&motion->b)) && registered_motion(&s->runtime) &&
                     registered_own_motion_resource(s) && positive_hp(p) &&
                     (!gh_enemy_timers_weapon_kind(&enemy->timers)||r200_em1a_independent_shield(s,p)) && half(p + 0x2f4) == 0x900 &&
                     p[0x2f6] <= 1 && p[0x2f7] <= 2;
    /* Original dep0201 uses the CC/D4 default sidestep clips. */
    const unsigned wave_stamp=half(p+0x640);
    const int r200_wave=work->room==0x200&&dependency==0x201&&(wave_stamp==6||wave_stamp==7)&&!p[0x1650];
    const int r202_escort=r202_escort_turn_owner(s,p,0x900);
    const int late_sidestep=late_boss_sidestep_owner(s,p);
    const int em10_step=r400_sidestep(s,p);
    const int r300_md4_step =
        r300_street_owner(s, p) && r300_home_equipment(s) && gh_r300_md4_sidestep_resource(&motion->b) &&
        half(p + 0x2f4) == 0x900 && p[0x2f6] <= 1 && p[0x2f7] <= 2 &&
        (!p[0x2f6] ||
         (gh_r300_md4_sidestep_bound(motion) &&
          gh_r300_md4_sidestep_parameters(&motion->b, motion->motion.offset, motion->sequence_offset,
                                          motion->start_frame_bits, motion->blend_frames, motion->flags)));
    const int em65_step=r704_sidestep_owner(s,p);
    const int stage7_step=stage7_sidestep_owner(s,p);
    const int r302_step=r302_reinforcement_step_owner(s,p,0)||r302_reinforcement_step_owner(s,p,1);
    const int r607_armed_step =
        gh_r607_3b7_resource(&motion->b) && registered_em02_equipped_owner(s, p) && positive_hp(p) &&
        registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
        half(p + 0x2f4) == 0x900 && p[0x2f6] <= 1 && p[0x2f7] <= 2 &&
        (!p[0x2f6] || (gh_r607_3b7_row(motion) == 0x464 || gh_r607_3b7_row(motion) == 0x46c));
    const int em0c_sidestep=(dependency==0x20c&&
        gh_enemy201_is_r200_entry(&enemy->entry.request,work->room))||
        r301_em0c_step_owner(s,p,0)||r301_em0c_step_owner(s,p,1);
    if(em0c_sidestep&&(motion->b.work!=work||!registered_motion(&s->runtime)))
        return stop(s,0x2147d0,GH_ACTOR_MOTION_UNSUPPORTED);
    if((em65_step||boss||r200||r200_wave||em0c_sidestep)&&p[0x2f7]>2)return stop(s,0x21481c,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        const int em0a=(work->room==0x100&&dependency==0x20a&&!half(p+0x640)&&p[0x1650]==3)||
            r102_gate_em0a(work,p)||r103_arena_em0a(&enemy->entry)||
            ((dependency==0x20a||gh_r702_md2_binding(&s->runtime.motion->b))&&!word(p+0x6ec)&&!gh_enemy_timers_weapon_kind(&enemy->timers)&&
             half(p+0x2f4)==0x900&&p[0x2f6]<=1&&p[0x2f7]<=2&&
             (p[0x2f6]?registered_em0a_locomotion_choice(s,p):registered_em0a_locomotion_owner(s,p)));
        /* The 435D60 slot for EM0B selects the same 84C/854 pair as EM0A. */
        const int em0b=dependency==0x20b&&half(p+0x2f4)==0x900&&p[0x2f6]<=1&&p[0x2f7]<=2&&
            gh_actor_motion_r203_em0b_owner(&motion->b)&&registered_motion(&s->runtime)&&
            registered_own_motion_resource(s)&&!enemy->timers.held&&!gh_enemy_timers_weapon_kind(&enemy->timers)&&
            (!p[0x2f6]||registered_em0a_locomotion_call(s,0x2147d0,p[0x17c3]?2:0));
        const int r202=r202_ai_owner(s,p)&&half(p+0x2f4)==0x900&&p[0x2f6]<=1&&p[0x2f7]<=2&&
            (!p[0x2f6]||r202_ai_choice_owner(s,p));
        const int mixed_step =
            mixed_step_family(s,work->room,dependency) &&
            half(p + 0x2f4) == 0x900 && p[0x2f6] <= 1 && p[0x2f7] <= 2 &&
            p[0x17c3] == (dependency == 0x22c) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
            !gh_enemy_timers_weapon_kind(&enemy->timers) &&

            registered_stage6_owner(s, p) &&
            (!p[0x2f6] || (completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
                           mixed_sidestep_bound(s, p, dependency)));
        if (!r600_sidestep_owner(s, p, 0) && !r607_armed_step && !r302_step && !r300_md4_step &&
            !r205_carrier_step(s, p) && !stage7_step && !em65_step && !mixed_step &&
            !stage4_md0_step(s, p) && !r206_initial_step(s, p) && !em10_step && !r203_shield_step(s, p) &&
            !late_sidestep && !r202 && !r202_escort && !boss && !em27 && !em0a && !em0b && !em0f && !r104 &&
            !r200 && !r200_wave && !em0c_sidestep && dependency != 0x200 && dependency != 0x202 &&
            dependency != 0x203)
          return stop(s, 0x2147d0, GH_ACTOR_MOTION_UNSUPPORTED);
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
            /* 214BA0 inspects the right hand. The two EM10 shields
             * occupy the left hand only. */
            !r302_step&&!em10_step&&!r203_held_shield(s,p)&&!r200_em1a_independent_shield(s,p)&&
            !(gh_r501_deck_native_binding(&motion->b)&&gh_enemy_timers_weapon_kind(&enemy->timers)==0x366)&&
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
    if(s->substate67_stage==ATTACK&&(boss||dependency==0x21c||em10_step))s->substate67_stage=5;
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
    if((!gh_enemy203_is_r104_entry(&entry->request,work->room)&&!r202_ai_owner(s,p))||!runtime->bindings->canonical_rate)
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

#include "game_enemy_move_stage6_owner.inc"

#include "game_enemy_move_home_002112f0.inc"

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

#include "game_enemy_move_20fbb8.inc"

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

/* A real211C08 idle frame can meet the same20 wall attribute mid-C1.
 * Keep the completed invocation and original own MD home pair; animation
 * end is not a precondition for the original24BB68 ray interruption. */
static int r600_idle_wall_motion(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->runtime.motion || !gh_r600_reinforcement_binding(&s->runtime.motion->b) ||
      !r600_reinforcement_owner(s, p) || !completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  unsigned dep = word(p + 0x564);
  return bound_recovery_row(s, gh_enemy_home_row(dep, 0, 1, 0)) ||
         bound_recovery_row(s, gh_enemy_home_row(dep, 1, 1, 0));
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
       !r103_arena_boss(actor->entry)&&!r204_3b7_approach_owner(s,p,1)&&!registered_creep_owner(s,p)&&!r206_initial_approach(s,p)&&
       !(s->substate67_stage==80&&r206_landed_em05(s,p)&&r202_escort_locomotion_owner(s,p,0x600))&&
       !(s->pending_ai_pc==0x211c08&&s->substate67_stage==101&&word(p+0x2f4)==0x30000&&
         em42_walk_row(s,p)==0x10b0&&completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0x10b0))&&
       !((gh_r600_reinforcement_binding(&s->runtime.motion->b)||gh_r201_solo_resource(&s->runtime.motion->b))&&
         r701_walk_return_owner(s,p))&&
       !(s->pending_ai_pc==0x211c08&&s->substate67_stage==101&&!half(p+0x2f4)&&
         p[0x2f6]>=1&&p[0x2f6]<=3&&!p[0x2f7]&&r600_idle_wall_motion(s,p))&&
       !r604_walk_wall_jump(s,p)&&!shield_walk_wall_jump(s,p)&&
       !r607_lighter_walk_wall_jump(s,p)&&
       !(s->substate67_stage==80&&r303_em78_approach_owner(s,p,1))&&
       !(s->substate67_stage==80&&r301_em0c_approach_owner(s,p,1))&&
       !(s->substate67_stage==80&&r408_bridge_approach_owner(s,p,1))&&
       !(s->substate67_stage==80&&r500_em0e_approach_owner(s,p))&&
       !(s->substate67_stage==100&&r500_em0e_follow_sample(s,p))&&
       !(s->substate67_stage==191&&r301_em0c_creep_turn_owner(s,p,0x500,1))&&
       !(s->substate67_stage==189&&r302_reinforcement_creep_owner(s,p,1))&&
       !(s->pending_ai_pc==0x218c48&&s->substate67_stage==100&&word(p+0x2f4)==0x11300u&&
         (r501_deck_walk_bound(s,p) || (r300_street_owner(s,p) && r300_home_equipment(s) &&
          r300_destination_bound(s,word(p+0x564))))))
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

#include "game_enemy_move_r302_walk05.inc"

/*213228/213840 retain276468's actual mirror for native224 just as
 *the existing20F/226 walk family does. This authenticates identity only;
 *each walk/return below still checks its own complete issued C1 and phase. */
static int r700_registered_walk_mirror(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->runtime.motion && p && p[0x17c3] <= 1 &&
         (gh_r201_solo_resource(&s->runtime.motion->b) || gh_r700_wave_walk_binding(&s->runtime.motion->b) ||
          gh_r700_em24_recovery_binding(&s->runtime.motion->b) || gh_r205_em1a_resource(&s->runtime.motion->b)) &&
         registered_stage6_owner_mirror(s, p, p[0x17c3]);
}
static int r700_wave_idle_predecessor(const gh_enemy202_move *,const uint8_t *);
static int r701_walk_owner(const gh_enemy202_move *s, const uint8_t *p, unsigned state)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      (!registered_stage6_owner(s, p) && !gh_r802_take19_binding(&s->runtime.motion->b) &&
       !r700_registered_walk_mirror(s, p) && !gh_r301_cannon_wait_resource(&s->runtime.motion->b)) ||
      (!gh_r701_walk_binding(&s->runtime.motion->b) && !gh_r201_wave456_resource(&s->runtime.motion->b)) ||
      !registered_own_motion_resource(s) || !positive_hp(p) || p[0x2f7] || p[0x17c3] > 1 ||
      word(p + 0x6ec) || word(p + 0x6f0) ||
      (s->enemy->timers.held && !gh_r301_cannon_armed_resource(&s->runtime.motion->b) &&
       !(gh_r205_em1a_resource(&s->runtime.motion->b) && r200_em1a_independent_shield(s, p))) ||
      s->enemy->timers.loose || s->enemy->timers.room_weapon_handle ||
      s->enemy->timers.room_weapon_factory || s->enemy->timers.room_weapon_stage)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned dep = word(p + 0x564);
  unsigned idle = 0, idle_seq = 0;
  const int has_idle = !r701_wait_rows(dep, s->runtime.entry->request.appearance, 0, &idle, &idle_seq);
  const unsigned recover = (dep == 0x21a && gh_r205_em1a_resource(&m->b)) ? 0x13e8u
                           : (dep == 0x242 || dep == 0x243)   ? 0x36b8u
                           : (dep == 0x211 || dep == 0x226 || (dep==0x20f&&gh_r201_solo_resource(&m->b))) ? 0xf94u
                           : dep == 0x224                   ? 0x18dcu
                           : (dep == 0x225 || dep == 0x24d) ? 0x13e8u
                                                            : 0x7b4u;
  if (half(p + 0x2f4) != state || p[0x2f6] > 1)
    return 0;
  const unsigned row = gh_r301_cannon_armed_resource(&m->b)?(state==0x500?0x454:0x4b8):gh_r701_walk_row(dep, state);
  const gh_actor_motion_call *call = &s->substate67_motion;
  if (!p[0x2f6] && call->active && !call->complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, call, m, row, row + 4, 0, 10,
                                                      2u * p[0x17c3], 1);
  /* A completed214298 may select walking while its own turn C1 is
   * still retained. Do not demand the next walk's blend10 before Bind. */
  if (!p[0x2f6] && gh_r600_reinforcement_binding(&m->b) && completed_registered_motion_call(s, 0, 5, 0) &&
      (bound_recovery_row(s, gh_r600_turn_row(dep, 0)) || bound_recovery_row(s, gh_r600_turn_row(dep, 1))))
    return 1;
  if(gh_r605_em11_resource(&m->b) && state==0x500 && !p[0x2f6] &&
     completed_registered_motion_call(s,0,0,2u*p[0x17c3]) && bound_recovery_row(s,0xecc))return 1;
  if(!p[0x2f6]&&gh_r501_em17_binding(&m->b)&&completed_registered_motion_call(s,0,5,0)&&
     (bound_recovery_row(s,0x67c)||bound_recovery_row(s,0x684)))return 1;
  /* 244CF8 returns with its actual arrival C1 retained until walking binds. */
  if (!p[0x2f6] && gh_r700_wave_walk_binding(&m->b) &&
      completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3]) && bound_recovery_row(s, 0xd78))
    return 1;
  if(!p[0x2f6]&&gh_r205_em1a_resource(&m->b)&&
     (gh_r205_em1a_motion_row(m)==0x10a8||gh_r205_em1a_motion_row(m)==0x1418)&&
     completed_registered_motion_call(s,0,0,2u*p[0x17c3]))return 1;
  if(!p[0x2f6]&&gh_r301_cannon_turn_row(m)&&r702_issued_attack_ended_sample(m,p))return 1;
  if(!p[0x2f6]&&r700_wave_terminal_predecessor(s,p))return 1;
  if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  if (p[0x2f6])
    return bound_recovery_row(s, row);
  if(gh_r301_armed_move_row(m))return 1;
  /* Original chooser retains its sampled idle/turn C1 until213710
   * runs276468 and binds435500[dependency-202]. No phase1 bypass. */
  if(gh_r700_wave_walk_binding(&m->b)&&r700_wave_idle_predecessor(s,p))return 1;
  const int common = bound_recovery_row(s, gh_enemy_home_row(dep, 0, 0, 0)) ||
                     bound_recovery_row(s, gh_enemy_home_row(dep, 1, 0, 0)) ||
                     bound_recovery_row(s, gh_enemy_sidestep_row(dep, 0, 0)) ||
                     bound_recovery_row(s, gh_enemy_sidestep_row(dep, 1, 0));
  if(gh_r600_reinforcement_binding(&m->b)&&bound_recovery_row(s,dep==0x201?0xc0:0x10c0))return 1;
  if (common || dep == 0x20c || dep == 0x24f)
    return common;
  return (has_idle && gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, idle)) ||
         bound_recovery_row(s, recover) || (dep != 0x226 && bound_recovery_row(s, recover + 8));
}
static int r701_walk_return_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->runtime.motion || (!gh_r701_walk_binding(&s->runtime.motion->b) && !gh_r201_wave456_resource(&s->runtime.motion->b)) ||
      (!registered_stage6_owner(s, p) && !gh_r802_take19_binding(&s->runtime.motion->b) &&
       !r700_registered_walk_mirror(s,p) && !gh_r301_cannon_wait_resource(&s->runtime.motion->b)) || !registered_own_motion_resource(s) ||
      !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  const unsigned state = s->pending_ai_pc == 0x2130c8 ? 0x500 : s->pending_ai_pc == 0x213710 ? 0x600 : 0;
  if (!state || !positive_hp(p) || p[0x2f7] || p[0x17c3] > 1 || word(p + 0x6ec) || word(p + 0x6f0) ||
      (s->runtime.timers->held && !gh_r301_cannon_armed_resource(&s->runtime.motion->b) &&
       !(gh_r205_em1a_resource(&s->runtime.motion->b) && r200_em1a_independent_shield(s, p))) ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_handle)
    return 0;
  const int tail = state == 0x500 ? (s->substate67_stage >= 187 && s->substate67_stage <= 191)
                                  : (s->substate67_stage >= 78 && s->substate67_stage <= 81);
  return tail && (half(p + 0x2f4) == state || !word(p + 0x2f4) ||
                  (state==0x600 && gh_r501_em17_binding(&s->runtime.motion->b) &&
                   s->substate67_stage==79 && word(p+0x2f4)==0x800u)) &&
         bound_recovery_row(s, gh_r301_cannon_armed_resource(&s->runtime.motion->b)?
                              (state==0x500?0x454:0x4b8):gh_r701_walk_row(word(p + 0x564), state));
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
    const int r101_side =
        r101_arena_airborne(enemy) && !p[0x2f7] &&
        ((dependency == 0x200 && p[0x17c3] <= 1 && p[0x1650] == 6 &&
          stamp == enemy->entry.request.entry_number && registered_unarmed_em00_choice_owner(s, p)) ||
         (dependency == 0x203 && stamp == 0x28) ||
         /* The unarmed arena MD4 reaches 4352E0 -> 2131A8 (650/654)
          * without requiring the street pursuit's home mode. */
         (dependency == 0x202 && stamp == 0x27 && enemy->entry.request.entry_number == stamp &&
          p[0x1650] == 6 && p[0x17c3] <= 1 && enemy->entry.initialize.model.occurrence == 4 &&
          s->runtime.timers == &enemy->timers && !enemy->timers.held && !enemy->timers.loose &&
          !enemy->timers.room_weapon_handle && !enemy->timers.room_weapon_factory &&
          !s->runtime.motion->b.borrowed_resource_snapshot_known && registered_own_motion_resource(s) &&
          registered_canonical_em02_grab_owner(s, p) &&
          ((half(p + 0x2f4) == 0x500 && p[0x2f6] <= 1) || s->substate67_stage) &&
          (!p[0x2f6] ||
           (bound_recovery_row(s, 0x650) && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3])))));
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
    const int md2_walk=(dependency==0x20a||gh_r702_md2_binding(&s->runtime.motion->b))&&registered_em0a_approach(s,p,0x500);
    const int em0a=md2_walk||(work->room==0x100&&dependency==0x20a&&!half(p+0x640)&&p[0x1650]==3)||
        r102_gate_em0a(work,p)||r103_arena_em0a(&enemy->entry);
    const int boss=r103_arena_boss(&enemy->entry);
    /* 435418 and 43541C both select 213258 and the 18F8/18FC pair. */
    const int em50=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room)||
        (r202_ai_owner(s,p)&&!p[0x2f7]&&p[0x2f6]<=1&&half(p+0x2f4)==0x500&&
         (!p[0x2f6]||(bound_recovery_row(s,0x18f8)&&completed_registered_motion_call(s,0,10,2u*p[0x17c3]))));
    const int arena=r103_arena_jumper(&enemy->entry)||boss;
    const int r200_registered05 = gh_r200_creep05_resource(&motion->b) &&
                                  s->runtime.entry == &enemy->entry && s->runtime.motion == motion &&
                                  s->runtime.timers == &enemy->timers && actor->bytes == p &&
                                  p[0x2f6] <= 1 && !p[0x2f7];
    const int r200_shield05 =
        r200_registered05 && dependency == 0x21a && held && held->weapon && held->weapon->kind == 0x366 &&
        gh_enemy_entry_model_requests_weapon(motion->b.model, 0x366) && held->parent == actor &&
        held->parent_model == motion->b.model && held->attach_stage == 5 &&
        held->weapon->bindings.work == work && held->weapon->bindings.pools == held->parent_model->pools &&
        held->model.external_owner == held && held->model.external_parent == motion->b.model &&
        held->model.external_parent_index == (p[0x17c3] ? 10u : 16u);
    const int r200_em1a =
        work->room == 0x200 && dependency == 0x21a && (!half(p + 0x640) || r200_registered05);
    const unsigned r200_stamp=half(p+0x640);
    const int r200_wave=work->room==0x200&&dependency==0x201&&(r200_stamp==6||r200_stamp==7);
    const int r200=(r200_registered05||r200_em1a||r200_wave||gh_r200_square_resource(&motion->b))&&
        !p[0x1650]&&!p[0x2f7];
    /* 2130C8 treats released 202 and 203 alike at 650/654. The 454
     * override at 213398 requires a currently attached object. */
    const int north_walk=dependency==0x227&&(registered_north_exchange(s,p)||registered_gate_unarmed(s,p))&&
        ((half(p+0x2f4)==0x500&&p[0x2f6]<=1)||(s->substate67_stage>=5&&s->substate67_stage<=32));
    /* 435304 -> 2131F8 selects the same 830 pair for the unarmed leader. */
    const int leader=dependency==0x20b&&!held&&!enemy->timers.room_weapon_handle&&
        !enemy->timers.room_weapon_stage&&!word(p+0x6ec)&&registered_motion(&s->runtime)&&
        gh_actor_motion_r203_em0b_owner(&motion->b)&&registered_own_motion_resource(s)&&
        (s->substate67_stage||(half(p+0x2f4)==0x500&&p[0x2f6]<=1&&!p[0x2f7]));
    const int r604_creep=r604_creep_owner(s,p);
    if(dependency==0x204&&!r604_creep)return stop(s,0x2130c8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r202_escort=r202_escort_locomotion_owner(s,p,0x500);
    const int registered_creep=registered_creep_owner(s,p);
    const int em52_creep=r302_walk05_owner(s,p);
    const int r302_creep=r302_reinforcement_creep_owner(s,p,0)||r302_reinforcement_creep_owner(s,p,1);
    const int r701_walk=r701_walk_owner(s,p,0x500)||
      (s->pending_ai_pc==0x2130c8&&r701_walk_return_owner(s,p));
    const int r704_walk = r704_walk05_owner(s,p);
    const int r501_deck_creep=r501_deck_approach_owner(s,p);
    const int native05 = r700_native05_owner(s, p);
    const int em56_creep = r806_original05_owner(s,p);
    const int r201_solo_creep=r201_solo_creep_owner(s,p);
    const int r301_creep=r301_em0c_creep_turn_owner(s,p,0x500,0)||r301_em0c_creep_turn_owner(s,p,0x500,1);
    const int existing_profile = r302_creep || r301_creep || r201_solo_creep || em56_creep || native05 || r501_deck_creep || r704_walk || r701_walk ||
                                 registered_creep || em52_creep || r202_escort || r604_creep || leader ||
                                 north_walk || r101 || em0f || r102 || r105 || r200 || area11 ||
                                 released_em02_action(s, p, 0x500, 0x650, 0, 10) ||
                                 registered_em02_pursuit_step(s, p, 0x500) || md1_walk || gate || em0a ||
                                 armed || r101_scenery || arena || em50 || r100_at2_enemy(work, p) ||
                                 (work->room == 0x100 && (dependency == 0x200 || dependency == 0x203)) ||
                                 (registered_released_formation_owner(s, p) && half(p + 0x2f4) == 0x500 &&
                                  p[0x2f6] <= 1 && !p[0x2f7]);
    /* At 213198 EM00 selects the default B0/B4 pair. 213398 substitutes
     * the held-weapon pair. The unarmed call at 2133D0 releases its old SEQ. */
    const int unarmed_default = !existing_profile && dependency == 0x200 &&
        enemy->entry.request.dependency_kind == dependency &&
        (enemy->entry.request.object_kind == 0x202 || r204_far_md0(s,p)) && half(p+0x2f4) == 0x0500 &&
        /* 213160/276468 retains either canonical mirror into 2133D0. */
        p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 && !word(p+0x6ec) &&
        !held && !gh_enemy_timers_room_weapon(&enemy->timers) && registered_motion(&s->runtime)&&
        half(p+0x640)==enemy->entry.request.entry_number&&registered_own_motion_resource(s);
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
            const size_t row =
                r302_creep        ? (enemy->entry.request.entry_number == 2 ? 0x10b0 : 0xb0)
                : r301_creep      ? 0x1eb4
                : r201_solo_creep ? 0xd00
                : native05        ? 0x227c
                : em56_creep      ? 0x25dc
                : r501_deck_creep ? gh_enemy_home_row(dependency, 1, 0,
                                                      gh_enemy_timers_weapon_kind(&enemy->timers) == 0x368)
                : r704_walk       ? 0x3734
                : r701_walk
                    ? (gh_r301_cannon_armed_resource(&motion->b) ? 0x454
                                                                 : gh_r701_walk_row(dependency, 0x500))
                : registered_creep                             ? registered_creep_row(s, p)
                : r202_escort                                  ? 0x1568
                : em50                                         ? 0x18f8
                : armed                                        ? 0x454
                : (boss || em52_creep || r200_em1a)            ? 0x10b0
                : (leader || em0a)                             ? 0x830
                : em0f                                         ? 0xd00
                : (dependency == 0x202 || dependency == 0x203) ? 0x650
                                                               : 0xb0;
            if (!armed && !r501_deck_creep &&
                (word(p + 0x6ec) ||
                 (gh_enemy_timers_weapon_kind(&enemy->timers) && !r302_creep && !r200_shield05 &&
                  !r200_em1a_independent_shield(s, p) &&
                  !(registered_creep && (dependency == 0x21a || registered_r400_wake_owner(s, p))))))
              return stop(s, 0x2133a4, GH_ACTOR_MOTION_UNSUPPORTED);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes||
                (equipped_em02&&!equipped_resource_matches(s)))
                return stop(s,0x213390,GH_ACTOR_MOTION_BOUNDS);
            const uint32_t mtb = word(resource->bytes + row);
            uint32_t seq = word(resource->bytes + row + 4);
            /*2132AC consumes the selector draw only for distance>64.
             * Both choices keep3734;2133D8 draws the timer separately. */
            if (r704_walk && distance > 64.0f) {
              uint32_t draw;
              if (gh_game_mt_next_0030f348(&init->random, &draw))
                return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
              if (draw & 1u)
                seq = word(resource->bytes + 0x373c);
            }
            if(em50&&work->room==0x104&&(mtb!=0x2b6100||seq!=0x2b8800))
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
        /*213410..2C uses actor rate*pi/32 without55C. */
        const float cap=em56_creep?mul(rate,number(0x3dc90fdb)):
            mul(mul(rate,number(0x3dc90fdb)),work_rate);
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
            const float limit=rank>=6?121.0f:rank>=3?49.0f:rank<near_rank?2.25f:r704_walk?1.0f:16.0f;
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
            enemy_decision(p,0,em50&&distance>64.0f?0xb:6,0);
            s->substate67_stage=5;
        }else{
            int selected;
            gh_actor_motion_status status=enemy_door_ray_0024bb68(s,p,&selected);
            if(status)return status;
            s->substate67_stage =
                !selected && (r302_creep || r201_solo_creep || em56_creep || native05 || r501_deck_creep || r704_walk || registered_creep ||
                              em52_creep || r202_escort || r604_creep || unarmed_default || equipped_em02 ||
                              md1_walk || md2_walk || r101 || r102 || r105 || r101_scenery || area11 ||
                              arena || em50)
                    ? CHECK_JUMP
                    : 5;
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
    const int child_variant=child&&(dependency==0x221||dependency==0x222)&&
        gh_enemy_entry_em20_variant_matches(runtime->entry,p);
    const int devil=!s->enemy&&(dependency==0x220||child_variant)&&half(p+0x2fe)==0x220&&stamp==0xff&&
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
    const int equipped_em02=em02_equipped_approach(s,p,0x700,1)||
        (gh_enemy_r204_3b7_group_model(motion->b.model)&&half(p+0x2f4)==0x700&&
         p[0x2f6]<=1&&p[0x2f7]<=1);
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
    const int r200_em1a=dependency==0x21a&&(!stamp||gh_r200_em1a_group_resource(&motion->b));
    const int r200_shield_chase=r200_em1a&&r200_em1a_independent_shield(s,p);
    /* The dep0201 wave uses the original short chase row B8/BC. */
    const int r200_wave=dependency==0x201&&(stamp==6||stamp==7);
    const int r200_em02=gh_r200_square_resource(&motion->b);
    const int r200_em00=dependency==0x200&&gh_r200_creep05_resource(&s->runtime.motion->b);
    /* 213F68 selects B8/BC for EM00. EM02 uses 658/65C in both variants. */
    const int r200=work->room==0x200&&(r200_em1a||r200_wave||r200_em02||r200_em00)&&
        p[0x2f7]<=(unsigned)(r200_em1a||r200_em02)&&
        gh_enemy201_is_r200_entry(&runtime->entry->request,work->room);
    /* The supplied 213EA8 selects an unarmed motion from the dependency.
     * A published source supplies both the original actor and its resource. */
    const int shield_chase = work->room == 0x803 && dependency == 0x21c && r203_held_shield(s, p) &&
                             registered_own_motion_resource(s) && positive_hp(p) &&
                             half(p + 0x2f4) == 0x700 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 &&
                             !room_pickup_pending(runtime->timers);
    const int registered_unarmed = s->enemy && !word(p + 0x6ec) && (!held || shield_chase || r200_shield_chase || r200_em1a_independent_shield(s,p)) &&
                                   !room_weapon && !runtime->timers->room_weapon_stage &&
                                   registered_motion(runtime);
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
            if (word(p + 0x6ec) || (!shield_chase && !r200_shield_chase &&
                                    !r200_em1a_independent_shield(s, p) && !r102_armed && !equipped_em03 &&
                                    !equipped_em02 && gh_enemy_timers_weapon_kind(runtime->timers)))
              return stop(s, 0x2140e8, GH_ACTOR_MOTION_UNSUPPORTED);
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

/* 435500[278-202] is213820, not the MD0 default. The native
 * EM78 has its own DAT1FC8 pair and retains that invocation in all tails. */
static int r301_em0c_approach_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x213710 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      !gh_r301_em0c_jump_resource(&s->runtime.motion->b) || !registered_stage6_owner(s, p) ||
      invalid_registered_motion_witness(s) || !positive_hp(p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (post)
    return gh_r301_em0c_walk_row(m) && s->substate67_stage >= 73 && s->substate67_stage <= 81;
  if (half(p + 0x2f4) != 0x600 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (p[0x2f6])
    return gh_r301_em0c_walk_row(m) != 0;
  if (s->substate67_stage == 72 && s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0x1ec4,
                                                      0x1ec8, 0, 10, 0, 1);
  return gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 0, 1, 0);
}

static int r303_em78_approach_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x213710 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !registered_r303_em78_owner(&s->runtime) ||
      !gh_enemy_r303_em78_wait_model(s->runtime.motion->b.model) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const int issued =
      bound_recovery_row(s, 0x1fc8) && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]);
  if (post)
    return issued && ((s->substate67_stage >= 73 && s->substate67_stage <= 81) ||
                      (s->substate67_stage >= 5 && s->substate67_stage <= 38));
  if (half(p + 0x2f4) != 0x600 || p[0x2f6] > 1)
    return 0;
  if (p[0x2f6])
    return issued;
  if (s->substate67_stage == 72 && s->substate67_motion.active)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0x1fc8,
                                                      0x1fcc, 0, 10, 2u * p[0x17c3], 1);
  if (!gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 2, 1, 0) || m->flags != 2u * p[0x17c3])
    return 0;
  if(bound_recovery_row(s,0x1fb8))return m->blend_frames==10;
  if (bound_recovery_row(s, 0x1fb0))
    return m->blend_frames == 0 || m->blend_frames == 10;
  for (size_t row = 0x2084; row <= 0x209c; row += 8)
    if (bound_recovery_row(s, row))
      return m->blend_frames == 10;
  return 0;
}

static int r408_bridge_approach_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || !r408_bridge_follower_owner(s, p) || s->pending_ai_pc != 0x213710 || p[0x2f7])
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_actor_motion_call *c = &s->substate67_motion;
  const int bound = completed_registered_motion_call(s, 0, 10, 0) && bound_recovery_row(s, 0xc0) &&
                    m->motion.frames == 36;
  if (bound && ((half(p + 0x2f4) == 0x600 && p[0x2f6] == 1) ||
                (s->substate67_stage >= 78 && s->substate67_stage <= 81)))
    return 1;
  if (post || half(p + 0x2f4) != 0x600 || p[0x2f6])
    return 0;
  if (c->active && !c->complete)
    return s->substate67_stage == 72 &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, 0xc0, 0xc4, 0, 10, 0, 1);
  return (!s->substate67_stage || s->substate67_stage == 72) &&
         ((completed_registered_motion_call(s, 0, 10, 0) &&
           (bound_recovery_row(s, 0x98) || bound_recovery_row(s, 0xb0) ||
            bound_attack_pair(s, (const uint16_t[]){0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac}, 6))) ||
          (completed_registered_motion_call(s, 0, 5, 0) &&
           (bound_recovery_row(s, 0xdc) || bound_recovery_row(s, 0xe4))));
}
static int r408_bridge_approach_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  return s && s->substate67_stage == 79 && r408_bridge_approach_owner(s, p, 1) && !m->step_stage &&
         !m->sequence_stage && !m->sequence_pending && completed_interval_sample(m, p, 0);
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
    const int md2_approach=(dependency==0x20a||gh_r702_md2_binding(&s->runtime.motion->b))&&registered_em0a_approach(s,p,0x600);
    /* 435500[9] -> 213810. R203 stamp zero shares 840/844. */
    /* 205C08 attaches 366 on the left (+6F0). 213A58 tests only
     * the right hand (+6EC), so the shield keeps 435500[26]'s 10C0. */
    const int r203_shield=r203_held_shield(s,p);
    const int r203_partner=(work->room==0x203||gh_r403_em06_resource(&motion->b,0))&&r203_arrival_owner(s,p)&&!p[0x2f7]&&
        (!enemy->timers.held||r203_shield)&&!enemy->timers.room_weapon_handle&&p[0x2f6]<=1&&
        (!p[0x2f6]||(bound_recovery_row(s,dependency==0x208?0x1578:0x10c0)&&
          completed_registered_motion_call(s,0,10,p[0x17c3]?2:0)));
    const int r203_entry = dependency == 0x20b && !p[0x2f7] && registered_motion(&s->runtime) &&
                           !enemy->timers.held && !enemy->timers.room_weapon_handle &&
                           ((work->room == 0x203 && !stamp && !p[0x1650] &&
                             gh_enemy_stage2_is_cem00_entry(&enemy->entry.request, work->room) &&
                             enemy->entry.request.dependency_kind == dependency) ||
                            gh_r403_em06_resource(&motion->b, 0x20b));
    const int em0a=r203_entry||md2_approach||arena_em0a||(dependency==0x20a&&!stamp&&p[0x1650]==3)||gate_em0a;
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
    const int r200_em01=registered_r200_em01_approach(s,p);
    if(work->room==0x200&&registered->object_kind==0x201&&registered->dependency_kind==0x201&&
       !registered->dependency_flags&&!r200_em01)return stop(s,0x213710,GH_ACTOR_MOTION_UNSUPPORTED);
    const int r202_escort=r202_escort_locomotion_owner(s,p,0x600);
    const int late_walk=late_boss_approach_owner(s,p);
    const int r206_approach = r206_initial_approach(s, p);
    const int r704_approach = gh_enemy_r704_model(motion->b.model) && registered_motion(&s->runtime) &&
                              registered_own_motion_resource(s) && half(p + 0x2f4) == 0x600 &&
                              p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] && !word(p + 0x6ec) &&
                              !word(p + 0x744) && !enemy->timers.held && !enemy->timers.room_weapon_handle;
    const int r501_deck_approach=r501_deck_approach_owner(s,p);
    const int r500_approach=r500_em0e_approach_owner(s,p);
    const int r701_approach=r701_walk_owner(s,p,0x600)||
      (s->pending_ai_pc==0x213710&&r701_walk_return_owner(s,p));
    const int r303_em78_approach=r303_em78_approach_owner(s,p,0)||r303_em78_approach_owner(s,p,1);
    const int r301_em0c_approach=r301_em0c_approach_owner(s,p,0)||r301_em0c_approach_owner(s,p,1);
    const int r408_approach=r408_bridge_approach_owner(s,p,0)||r408_bridge_approach_owner(s,p,1);
    const int r607_lighter = work->room == 0x607 && dependency == 0x201 && s->pending_ai_pc == 0x213710 &&
                             positive_hp(p) && !p[0x17c3] && !p[0x2f7] && half(p + 0x2f4) == 0x600 &&
                             gh_r607_lighter_resource(&motion->b) && registered_stage6_owner(s, p) &&
                             (!enemy->timers.held || gh_enemy_timers_weapon_kind(&enemy->timers) == 0x3b7);
    const int canonical_approach =
        r607_lighter || r500_approach || r408_approach || r301_em0c_approach || r303_em78_approach || r701_approach || r704_approach ||
        registered_r400_approach(s, p) || r206_approach || late_walk || r202_escort || r200_em01 ||
        md2_approach || registered_unarmed_em00_approach(s, p) || equipped_em02 ||
        (dependency == 0x227 && registered_em27_default_approach(s, p)) || registered_md4_approach(s, p) ||
        registered_em02_pursuit_step(s, p, 0x600) || r501_deck_approach;
    if(registered_unarmed_em00_choice_owner(s,p)&&!canonical_approach)
        return stop(s,0x213710,GH_ACTOR_MOTION_UNSUPPORTED);
    const int registered_em03=r101_em03_stamp0(work->room,p)&&
        registered->object_kind==0x202&&registered->dependency_kind==0x203&&
        !registered->entry_number&&registered->appearance==1&&
        !registered->flags&&!registered->dependency_flags;
    const int r101_scenery=r101_scenery_enemy(work,p);
    const int boss=r103_arena_boss(&enemy->entry);
    const int r202=r202_ai_owner(s,p)&&half(p+0x2f4)==0x600&&p[0x2f6]<=1&&!p[0x2f7];
    const int r302_reinforcement_approach =
        r302_reinforcement_approach_owner(s, p, 0) || r302_reinforcement_approach_owner(s, p, 1);
    const int em52 = (dependency == 0x252 && registered_r302_em52_owner(&s->runtime) && !p[0x2f7]) ||
                     r302_reinforcement_approach;
    const int arena=r103_arena_jumper(&enemy->entry)||boss;
    const int r104=gh_enemy203_is_r104_entry(&enemy->entry.request,work->room);
    const int r100=r100_armed_em02(enemy,p);
    const int r200_em1a=dependency==0x21a&&!p[0x2f7]&&
        (!stamp||gh_r200_em1a_group_resource(&motion->b));
    /* 213794 also owns deferred201, including the witnessed EMS0D.
     * Runtime228 and typed/equipped201 cannot use this default pair. */
    const int r200_wave_em01=r200_em01;
    const int r200_em0c=dependency==0x20c&&stamp==12&&!p[0x2f7];
    const int r200_em00=dependency==0x200&&gh_r200_creep05_resource(&s->runtime.motion->b)&&!p[0x2f7];
    const int r204_3b7 =
        (r607_lighter&&gh_enemy_timers_weapon_kind(&enemy->timers)==0x3b7) ||
        r204_3b7_approach_owner(s, p, 0) ||
        (s->substate67_stage >= 73 && s->substate67_stage <= 81 && r204_3b7_approach_owner(s, p, 1));
    const int carrier =
        r204_3b7 || (dependency == 0x202 && work->room == 0x204 &&
                     gh_enemy_entry_model_requests_weapon(&enemy->entry.initialize.model.model, 0x3b7));
    const int r200=carrier||((gh_r200_square_resource(&motion->b)||r200_em1a||r200_wave_em01||r200_em0c||r200_em00)&&
        gh_enemy201_is_r200_entry(&enemy->entry.request,work->room));
    if((!canonical_approach&&!r203_entry&&!r203_partner&&!r200&&!r100&&!r101&&!r101_unarmed&&!registered_em03&&!released_formation&&!registered_destination&&!r101_scenery&&!r102&&!r105&&!arena&&!arena_em0a&&!r104&&!r202&&!em52&&!r100_at2_enemy(work,p)&&
        ((dependency!=0x200&&!r100_em03&&!r100_at2_formation(work,p)&&!em0a)||work->room!=0x100))||
       !isfinite(distance)||distance<0)
        return stop(s,0x213710,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        if(r704_approach)s->substate67_phase=0;
        s->substate67_stage =
            p[0x2f6] == 0
                ? (r204_3b7
                       ? 83
                       : ((side_em0f || (r701_approach && (gh_r701_em26_resource(&motion->b) ||
                          gh_r700_wave_walk_binding(&motion->b) || gh_r201_solo_resource(&motion->b)))) ? 82 : 72))
            : p[0x2f6] == 1 ? 74
                            : 79;
    }
    if (s->substate67_stage == 83) {
      if (!motion->b.sound)
        return stop(s, 0x2cba48, GH_ACTOR_MOTION_UNSUPPORTED);
      s->reaction_sound =
          (gh_motion_sound_request){.model = motion->b.model, .actor = actor, .bank = 2, .program = 0x64};
      const gh_enemy202_move *previous = enemy->entry.reaction_move;
      if (previous && previous != s)
        return stop(s, 0x2cba48, GH_ACTOR_MOTION_BUSY);
      enemy->entry.reaction_move = s;
      uint32_t handle;
      gh_actor_motion_status status =
          motion->b.sound(motion->b.sound_context, &s->reaction_sound, &handle, &pc);
      enemy->entry.reaction_move = previous;
      if (status)
        return stop(s, pc ? pc : 0x2cba48, status);
      s->substate67_stage = 72;
    }
    if(s->substate67_stage==82){
        /*213974's EM26 and EM0F use1595F0+6 before their own C1. */
        if(!motion->b.sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_motion_sound_request cue={.model=motion->b.model,.actor=actor,.bank=1,
            .program=(int16_t)(word(p+0x424)+6u)};
        uint32_t handle;
        /*Publish the actual synchronous approach caller while audio captures
         *the source epoch, just as the shared recovery cue does. */
        const gh_enemy202_move *previous = enemy->entry.reaction_move;
        if (r701_approach && previous && previous != s)
          return stop(s, 0x2cba48, GH_ACTOR_MOTION_BUSY);
        if (r701_approach)
          enemy->entry.reaction_move = s;
        gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,&cue,&handle,&pc);
        if(r701_approach)enemy->entry.reaction_move=previous;
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->substate67_stage=72;
    }
    if(s->substate67_stage==72){
        const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
        const int held_b7=carrier&&held&&held->weapon&&held->weapon->kind==0x3b7&&
            held->parent_model==&enemy->entry.initialize.model.model;
        /* 213A58 tests the right-hand +6EC, not every registered attachment.
         * The authored EM1A item8 is the already initialized OM366 shield;
         * preserve its native 10C0 pair when that independent slot is empty. */
        const int r200_em1a_shield =
            r200 && r200_em1a && gh_r200_em1a_group_resource(&motion->b) && held && held->weapon &&
            held->weapon->kind == 0x366 &&
            gh_enemy_entry_model_requests_weapon(&enemy->entry.initialize.model.model, 0x366) &&
            held->parent == &enemy->entry.object.view &&
            held->parent_model == &enemy->entry.initialize.model.model && held->attach_stage == 5 &&
            held->weapon->bindings.work == motion->b.work &&
            held->weapon->bindings.pools == held->parent_model->pools &&
            held->model.external_owner == held && held->model.external_parent == held->parent_model &&
            held->model.external_parent_index == (p[0x17c3] ? 10u : 16u);
        if (word(p + 0x6ec) ||
            (held && !r302_reinforcement_approach && !gh_r301_cannon_armed_resource(&motion->b) &&
             !r501_deck_approach && !registered_r400_wake_owner(s, p) && !r203_shield &&
             !(r206_approach && dependency == 0x21a) && !r200_em1a_shield &&
             !r200_em1a_independent_shield(s, p) && !equipped_em02 && !held_b7 &&
             (!held->weapon || (!r101 && !r100 && !(r200 && r200_em0c)) ||
              held->weapon->kind != (r100        ? 0x363
                                     : r200_em0c ? 0x366
                                                 : 0x361))))
          return stop(s, 0x213a5c, GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_object_view *resource=&enemy->entry.resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            /* The original table selects 10C0/10C4 for both middle bosses. */
            const unsigned em42 = em42_walk_row(s, p);
            const size_t row =
                r500_approach   ? ((dependency == 0x20a || dependency == 0x245) ? 0x840 : 0x660)
                : r408_approach ? 0xc0
                : r302_reinforcement_approach ? (enemy->entry.request.entry_number == 2 ? 0x10c0 : 0xc0)
                : gh_r300_street_walk_resource(&motion->b) ? gh_r300_street_walk_row(&motion->b, 0x600)
                : r301_em0c_approach                       ? 0x1ec4
                : r303_em78_approach                       ? 0x1fc8
                : r204_3b7                                 ? 0x4f4
                : r701_approach
                    ? (gh_r301_cannon_armed_resource(&motion->b) ? 0x4b8
                                                                 : gh_r701_walk_row(dependency, 0x600))
                : r704_approach      ? 0x3734
                : r501_deck_approach ? gh_r501_deck_walk_row(&motion->b, &(unsigned){0})
                : em42               ? (dependency >= 0x270 && dependency <= 0x274 ? 0x2154 : em42 + 16)
                : (registered_r400_approach(s, p) || (r206_approach && (dependency == 0x21a ||
                    (dependency == 0x22c && gh_r600_initial_approach_row(&motion->b)==0x10c0)))) ? 0x10c0
                : late_walk   ? late_boss_approach_row(s, p)
                : r202_escort ? 0x1578
                : ((held && !r203_shield && !r200_em1a_shield) || equipped_em27) ? 0x4b8
                : (r104 || r202)                                                 ? 0x1908
                : r203_partner                ? (dependency == 0x208 ? 0x1578 : 0x10c0)
                : (boss || em52 || r200_em1a) ? 0x10c0
                : (r200_em0c || ((dependency == 0x20c || dependency == 0x24f) && r206_approach)) ? 0x1ec4
                : em0a                                                                           ? 0x840
                : side_em0f                                                                      ? 0xd10
                : (dependency == 0x202 || dependency == 0x203)                                   ? 0x660
                                                                                                 : 0xc0;
            size_t sequence_word = row + 4;
            if (r704_approach) {
              /*435500[265-202]->2138A0: one MT draw only beyond64.
               * Same MOT3734, alternative SEQ373C on an odd draw. */
              if (!s->substate67_phase) {
                uint32_t draw = 0;
                if (distance > 64 && gh_game_mt_next_0030f348(&enemy->entry.b.init->random, &draw))
                  return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
                s->substate67_phase = (uint8_t)(1 + (draw & 1u));
              }
              sequence_word = s->substate67_phase == 2 ? 0x373c : 0x3738;
            }
            if(r200_em01)s->substate67_phase=p[0x17c3];
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<row+8||
                resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x213a58,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+sequence_word),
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
        s->substate67_stage =
            !selected && (r204_3b7 || canonical_approach || r102 || r105 || r101_scenery || r101_unarmed ||
                          registered_em03 || released_formation || arena || r104 || r202 || em52)
                ? 81
                : 5;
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
static int r600_mount_passenger(const gh_enemy_actor *actor)
{
  return actor && gh_r600_mount_resource(&actor->motion.motion.b);
}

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
  if (r101_arena_airborne(actor) && actor->entry.request.dependency_kind == 0x20f)
    return 1;
  /* R102 EMS18 is the same original MD0 occurrence3 EM0F dependency.
     * The recovered262AA8/2668A4 selector and its ordinary action paths
     * dispatch by live emNo, not by R101 placement. Keep the actual
     * registered R102 request/resource proof instead of a room-only gate. */
  if (!actor || !actor->entry.b.work || actor->entry.b.work->room != 0x102)
    return 0;
  const gh_enemy_entry *e = &actor->entry;
  const gh_enemy_request *q = &e->request;
  const gh_actor_model *m = &e->initialize.model.model;
  const uint8_t *p = e->object.view.bytes;
  if (q->object_kind != 0x202 || q->dependency_kind != 0x20f || q->entry_number != 18 || q->appearance ||
      q->dependency_flags || (q->flags && q->flags != 0x10000000u) || !p || e->object.view.size < 0x186c ||
      e->object.view.original_vtable214 != 0x4479c8u || m->root.bytes != p ||
      e->initialize.model.occurrence != 3 || !gh_enemy_entry_model_has_registered_resource(m) ||
      actor->motion.motion.b.model != m || actor->motion.motion.b.work != e->b.work ||
      actor->motion.motion.b.resource != e->resource.bytes || !e->resource.file_extent_known ||
      actor->motion.motion.b.resource_bytes != e->resource.file_extent)
    return 0;
  return word(p + 0x214) == 0x4479c8u && word(p + 0x564) == 0x20fu && word(p + 0x1644) == q->flags &&
         word(p + 0x1648) == 0x20fu && !word(p + 0x164c) && half(p + 0x640) == 18 && !p[0x1650] &&
         p[0x1651] == 18 && p[0x17c3] <= 1 && !word(p + 0x6ec) && !actor->timers.held &&
         !actor->timers.room_weapon_factory && !actor->timers.room_weapon_handle;
}

static gh_actor_motion_status body_give_00262750(gh_enemy202_move *,uint8_t *,unsigned);

/* The three appearance-6 EM0A rows above the R402 floor keep the
 * same MD0 wait clips across the 240 -> 24A texture exchange. */
/* The native held chain contains the left shield too. 210EE8's
 * 44C override tests the actual right-hand6EC, not chain presence. */
static int r302_reinforcement_jump_equipment(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_actor *a = s ? s->enemy : NULL;
  if (!a || !registered_motion(&s->runtime) || s->runtime.entry != &a->entry ||
      s->runtime.motion != &a->motion.motion || p != a->entry.object.view.bytes ||
      !gh_r302_reinforcement_resource(&a->motion.motion.b) || word(p + 0x6ec) || a->timers.loose ||
      a->timers.room_weapon_factory || a->timers.room_weapon_handle)
    return 0;
  const gh_enemy_weapon_init *shield = gh_enemy_timers_held_weapon(&a->timers);
  if (a->entry.request.entry_number == 1)
    return !shield && !a->timers.held && !word(p + 0x6f0);
  if (!shield || !shield->weapon || shield->weapon->kind != 0x366 ||
      shield != gh_enemy_timers_held_weapon_runtime_at(&a->timers, shield->weapon->handle) ||
      shield->parent != &a->entry.object.view || shield->parent_model != &a->entry.initialize.model.model ||
      shield->weapon->bindings.work != a->entry.b.work ||
      shield->weapon->bindings.pools != a->entry.b.pools ||
      !gh_enemy_entry_model_requests_weapon(&a->entry.initialize.model.model, 0x366))
    return 0;
  return 1;
}

static size_t airborne_wait_row(const gh_enemy202_move *s, const uint8_t *p)
{
    const gh_enemy_actor *enemy=s->enemy;
    if(!enemy||!p)return 0;
    const gh_enemy_entry *entry=&enemy->entry;
    const gh_enemy_request *r=&entry->request;
    if (!entry->b.work || r->appearance != 6)
      return 0;
    const uint32_t room = entry->b.work->room;
    if(gh_r403_em06_resource(&enemy->motion.motion.b,0)&&registered_stage6_owner(s,p)&&
       !p[0x2f7]&&!word(p+0x6ec))return r->dependency_kind==0x20b?0x828:0x1560;
    if (r302_reinforcement_jump_equipment(s,p) && !p[0x2f7])
      return r->entry_number == 2 ? 0x10a8 : 0x98;
    /* R301 REL11C8 deposits the two real appearance6 EM0C/MD2
     * guards.434470[20C-202]->211088 uses their own1EAC/1EB0. */
    if (room == 0x301 && r->object_kind == 0x270 && r->dependency_kind == 0x20c &&
        (r->entry_number == 5 || r->entry_number == 6) && gh_enemy_mixed_is_cem00_entry(r, room) &&
        entry->initialize.model.occurrence == 2 && entry->initialize.model.model.part_count == 33 &&
        entry->resource.kind == 0x270 && entry->resource.file_extent_known &&
        entry->resource.file_extent == 5085312u && !p[0x2f7] && !p[0x17c3] && registered_stage6_owner(s, p))
      return 0x1eac;
    if (gh_enemy_stage8_is_cem00_entry(r, room) && registered_stage6_owner(s, p) && !p[0x2f7] &&
        !p[0x17c3]) {
      const unsigned runtime = word(p + 0x564);
      if (gh_enemy_timers_weapon_kind(&enemy->timers) == 0x379)
        return 0x44c;
      if (runtime == 0x23a)
        return 0x98;
      if (runtime == 0x225 || runtime == 0x24d)
        return 0x3c88;
      return 0;
    }
    const int wall =
        room == 0x206 && gh_enemy_stage2_is_cem00_entry(r, room) && r->dependency_kind == 0x205;
    const int street =
        room == 0x402 && gh_enemy_stage4_is_cem00_entry(r, room) && r->dependency_kind == 0x240;
    if ((!wall && !street) || s->runtime.entry != entry || s->runtime.motion != &enemy->motion.motion ||
        p != entry->object.view.bytes || half(p + 0x640) != r->entry_number || p[0x1650] != 6 ||
        word(p + 0x564) != (wall                  ? 0x205u
                            : r->dependency_flags ? 0x24au
                                                  : 0x240u) ||
        (p[0x2f7] && !(wall && (half(p+0x2f4)==0x800 || half(p+0x2f4)==0x900))) ||
        p[0x17c3] > 1 || word(p + 0x6ec) || word(p + 0x6f0) || enemy->timers.held ||
        enemy->timers.loose || enemy->timers.room_weapon_handle || !registered_motion(&s->runtime) ||
        !registered_own_motion_resource(s))
      return 0;
    return wall ? 0x1560 : 0x98;
}

/* R206's wall entrant retains appearance 6 after landing. The 205
 * dispatch uses the same 1560 and 1568 clips as the R202 escorts. */
static int r206_landed_em05(const gh_enemy202_move *s, const uint8_t *p)
{
  return airborne_wait_row(s, p) == 0x1560 && s->runtime.timers == &s->enemy->timers &&
         word(p + 0x16c4) == 2 && !p[0x17c3] && positive_hp(p) && !s->runtime.timers->room_weapon_factory &&
         !s->runtime.timers->room_weapon_stage && !s->runtime.timers->room_weapon_drop_stage;
}

static int registered_airborne_wait(const gh_enemy202_move *s, const uint8_t *p)
{
  const size_t row = airborne_wait_row(s, p);
  if (!row || half(p + 0x2f4) != 0x200 || p[0x2f6] > 1)
    return 0;
  if (!p[0x2f6])
    return 1;
  return registered_motion_invocation(s, 0, 0, p[0x17c3] ? 2 : 0, 1, 1) && bound_recovery_row(s, row);
}

static gh_actor_motion_status advance_airborne_wait_00210ee8(gh_enemy202_move *s,uint8_t *p)
{
    enum {BIND=1,SAMPLE,ROTATE,TRANSLATE,FINISH=5,SET_START=6};
    gh_enemy_actor *enemy=s->enemy;
    gh_boot_work *work=enemy->b.entry.work;
    gh_title_player_view *view=&enemy->entry.object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_enemy_request *request=&enemy->entry.request;
    if(!r600_mount_passenger(enemy)&&!r102_mount_passenger(enemy)&&!r101_arena_airborne(enemy)&&!registered_airborne_wait(s,p))
        return stop(s,0x210ee8,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        if(!enemy->b.solids||gh_collision_solid_set_enabled_001351d8(enemy->b.solids,view,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=!p[0x2f6]?BIND:p[0x2f6]==1?SAMPLE:FINISH;
    }
    if(s->substate67_stage==BIND){
        const int held=word(p+0x6ec)||
            (!gh_r403_em06_resource(&motion->b,0)&&!gh_r302_reinforcement_resource(&motion->b)&&gh_enemy_timers_held_weapon(&enemy->timers));
        size_t motion_row=0x648,sequence_row=0x9c;
        if(held){motion_row=0x44c;sequence_row=0x450;
        } else if (gh_r403_em06_resource(&motion->b, 0)) {
          /*434470[20B/208/21C-202] uses828/1560/10A8. */
          motion_row = word(p + 0x564) == 0x20b ? 0x828 : word(p + 0x564) == 0x208 ? 0x1560 : 0x10a8;
          sequence_row = motion_row + 4;
        } else if (gh_r302_reinforcement_resource(&motion->b)) {
          /*434470[22B/22F-202] ->210F88/210FC8. */
          motion_row = request->entry_number == 2 ? 0x10a8 : 0x98;
          sequence_row = motion_row + 4;
        } else if (r600_mount_passenger(enemy)) {
          /*434470 indexes the live TXE emNo, not request dependency. */
          motion_row = word(p + 0x564) == 0x21a ? 0x10a8 : 0x98;
          sequence_row = motion_row + 4;
        } else
          switch (request->dependency_kind) {
          /* 434470[240-202] and [24A-202] both point to 210F88. */
          case 0x23a: /*434470[23A-202] ->210F88.*/
          case 0x240:
          case 0x200:
            motion_row = 0x98;
            break;
          case 0x225:
          case 0x24d:
            motion_row = 0x3c88;
            sequence_row = 0x3c8c;
            break; /*210FD8.*/
          case 0x20c:
            motion_row = 0x1eac;
            sequence_row = 0x1eb0;
            break; /*434470 ->211088. */
          case 0x205:
            motion_row = 0x1560;
            sequence_row = 0x1564;
            break; /* 211098 */
          case 0x20a:
            motion_row = 0x828;
            sequence_row = 0x82c;
            break;
          case 0x20f:
            motion_row = sequence_row = 0xfbc;
            break;
          }
        const gh_object_view *source=&enemy->entry.resource;
        if(!source->bytes||!source->file_extent_known||source->file_extent>source->size||
           source->file_extent<motion_row+4||source->file_extent<sequence_row+4)
            return stop(s,0x21114c,GH_ACTOR_MOTION_BOUNDS);
        put(p+0x16d0,word(p+0x16d0)|0x8000u);
        if(held)p[0x2f7]=0;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(!call->active){
            /* 211150 passes t1=0. This calls 2A84A8 before binding. */
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(source->bytes+motion_row),word(source->bytes+sequence_row),
                0,0,p[0x17c3]?2:0,1);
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

#include "game_enemy_move_jump.inc"
#include "game_enemy_move_r403_em06_entry.inc"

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

#include "game_enemy_move_follow_00218c48.inc"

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
    /*23F970's original pickup uses488/48C for every runtime dependency. */
    const int em25 = gh_r702_em25_binding(&motion->b) && registered_stage6_owner(s, p) &&
                     registered_own_motion_resource(s) && positive_hp(p) && word(p + 0x16c4) == 8 &&
                     s->runtime.entry == &enemy->entry && s->runtime.motion == motion && actor->bytes == p;
    const int owner = em25 || ordinary || registered_exchanged_pickup_owner(s, p);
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

#include "game_enemy_move_r102_refunded_attack_evade.inc"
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
        if(r102_refunded_attack_evade_predecessor(s,p))return 1;
        /* Give12 also reaches 432010[6] -> 20CE78 after 20D398
         * declines. 20CEE8's successful roll restores HP and selects
         * 0A00 while the long 21A538 step still owns 19C/1A0.
         * Keep this first uninterrupted 800 interval separate from
         * the grab and from the later 100 damage-amplifying window. */
        const gh_actor_motion *m=s->runtime.motion;
        uint16_t count,flags;
        const uint8_t *a=gh_twin_sample_intervals(m,p,1,&count,&flags);
        static const uint16_t step[][4]={{21,22,1,0},{17,22,0x100,0},
            {31,36,0x10,0},{16,17,2,0},{0,22,0x800,0}};
        if(registered_unarmed_em00_choice_owner(s,p)&&
           gh_actor_motion_registered_md0_wave_counter(&m->b)&&
           heat_category(s)>=2&&word(p+0x16d0)==0x04200002u&&
           word(p+0x16d4)==0x08000000u&&word(p+0x17ac)==half(p+0x54a)&&
           word(p+0x17ac)<=half(p+0x548)&&word(p+0x17c4)==UINT32_MAX&&!half(p+0x17c8)&&
           bound_recovery_row(s,0x19c)&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
           a&&count==5&&flags==0x800&&!memcmp(a,step,sizeof(step))&&m->motion.frames==34&&
           !p[0x436]&&m->sequence_time>=0&&m->sequence_time<16&&
           m->step_dt>0&&isfinite(m->step_dt)&&number(word(p+0x430))==m->sequence_time+m->step_dt)
            return 1;
        const gh_enemy_entry *entry=s->runtime.entry;
        const unsigned room=entry->b.work->room;
        uint32_t behavior;
        if(gh_enemy_room363_attached(s->enemy))behavior=0x04200102u;
        else if(room==0x102&&registered_unarmed_em00_choice_owner(s,p))behavior=0x04200002u;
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
#include "game_enemy_move_evade.inc"

/* Original 23A9C0 consumes one MT draw for variant0, before releasing
 * the old C1. Variants1/2 use C20/C24 and C20/C28 without a draw. */
static gh_actor_motion_status advance_em0a_substate66_0023a950(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=201, SAMPLE, DECIDE, ROTATE, TRANSLATE, GIVE, PICK };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    gh_boot_work *work=enemy->b.entry.work;
    uint32_t pc=0;
    const int formation=work->room==0x100&&word(p+0x564)==0x20a&&!half(p+0x640)&&p[0x1650]==3;
    const int charge=registered_em0a_charge_followup(s,p);
    const int r104=registered_r104_substate66(s,p);
    if((!formation&&!charge&&!r104)||(!s->substate67_stage&&
       (p[0x2f6]>1||(r104?(half(p+0x2f4)!=0x6600||p[0x2f7]>2||
         (p[0x2f6]&&!bound_r104_substate66(s,p))):p[0x2f7]!=(charge?1u:2u)))))
        return stop(s,0x23a950,GH_ACTOR_MOTION_UNSUPPORTED);
    if(r104&&s->substate67_stage&&s->substate67_stage!=PICK&&s->substate67_stage!=BIND&&
       !bound_r104_substate66(s,p))return stop(s,0x23a950,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!s->substate67_stage){
        put(p+0x16d0,word(p+0x16d0)|0x400u);
        s->substate67_stage=p[0x2f6]?SAMPLE:PICK;
    }
    if(s->substate67_stage==PICK){
        unsigned row=0xc20;
        if(!p[0x2f7]){
            uint32_t draw;
            if(!enemy->b.entry.init||gh_game_mt_next_0030f348(&enemy->b.entry.init->random,&draw))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
            static const unsigned rows[]={0xc00,0xc18,0xc20};
            row=rows[draw%3u];
        }
        s->reaction_resource_offset=(uint16_t)row;
        s->substate67_phase=p[0x2f7]==2?8:4;
        s->substate67_stage=BIND;
    }
    if(s->substate67_stage==BIND){
        const gh_object_view *resource=&enemy->entry.resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0xc2c||
           resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
            return stop(s,0x23a950,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_call *call=&s->substate67_motion;
        const unsigned row=s->reaction_resource_offset,delta=s->substate67_phase;
        if((row!=0xc00&&row!=0xc18&&row!=0xc20)||(delta!=4&&delta!=8)||
           (delta==8&&(row!=0xc20||p[0x2f7]!=2))||
           (p[0x2f7]&&row!=0xc20)||(p[0x2f7]==2&&delta!=8))
            return stop(s,0x23a950,GH_ACTOR_MOTION_UNSUPPORTED);
        if(r104&&call->active&&!gh_actor_motion_matches_pending_enemy_call(&enemy->entry,call,motion,
           row,row+delta,0,3,2u*p[0x17c3],1))
            return stop(s,0x23a950,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!call->active){
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+delta),
                0,3,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        p[0x2f6]=1;
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(r104&&!bound_r104_substate66(s,p))
            return stop(s,0x23a950,GH_ACTOR_MOTION_UNSUPPORTED);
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

#include "game_actor_motion_r700_em0d_counter69.h"
static int registered_r700_em0d_counter_call(const gh_enemy202_move *s)
{
  return s && s->enemy && s->runtime.entry == &s->enemy->entry &&
         s->runtime.motion == &s->enemy->motion.motion && s->runtime.timers == &s->enemy->timers &&
         gh_r700_em0d_counter_row(s->runtime.motion) && !invalid_registered_motion_witness(s) &&
         !s->enemy->timers.held && !s->enemy->timers.loose && !s->enemy->timers.room_weapon_handle &&
         !s->enemy->timers.room_weapon_factory && !s->enemy->timers.room_weapon_stage &&
         !s->enemy->timers.room_weapon_drop_stage;
}
static int registered_r700_em0d_counter69(const gh_enemy202_move *s, const uint8_t *p)
{
  /* The native chooser can replace the packed selector before returning
  * to23AFD8's final root/tail. Keep only its exact issued-call continuation. */
  if (s && s->pending_ai_pc == 0x23afd8 && s->substate67_stage == 109 &&
      registered_r700_em0d_counter_call(s))
    return 1;
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.entry->object.view.bytes != p ||
      !gh_r700_em0d_counter_receipt(&s->runtime.motion->b) || half(p + 0x2f4) != 0x6900u || p[0x2f6] > 3 ||
      p[0x2f7] > 1 || s->enemy->timers.held || s->enemy->timers.loose ||
      s->enemy->timers.room_weapon_handle || s->enemy->timers.room_weapon_factory ||
      s->enemy->timers.room_weapon_stage || s->enemy->timers.room_weapon_drop_stage)
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete) {
    const int em24=gh_r700_em24_recovery_binding(&s->runtime.motion->b);
    const unsigned row=p[0x2f6]>=2?(em24?0x17e8u:0xb7cu):(em24?0x17d8u:0xb74u);
    return s->substate67_stage == 101 &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, row, row + 4,
                                                      0, p[0x2f6] >= 2 ? 10 : 3, 2u * p[0x17c3], 1);
  }
  if (invalid_registered_motion_witness(s))
    return 0;
  if (!p[0x2f6] && !s->substate67_stage)
    return gh_actor_motion_matches_enemy_call(s->runtime.entry, s->runtime.motion, 0x42, 1, 0);
  return registered_r700_em0d_counter_call(s);
}
static int r806_guard_clip(const gh_enemy202_move *s, const uint8_t *p, unsigned row)
{
  const gh_late_boss *b = late_boss_choice_family(s, p);
  return b && b->dependency == 0x256 && gh_em56_counter70_resource(&s->runtime.motion->b) &&
         !s->runtime.timers->loose && !room_pickup_pending(s->runtime.timers) &&
         bound_recovery_row(s, row) && completed_registered_motion_call(s, 0, row == 0x2ba8 ? 3 : 10, 2u*p[0x17c3]);
}

static int r806_guard_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  return s && s->pending_ai_pc == 0x23afd8 && s->substate67_stage == 109 &&
         (r806_guard_clip(s, p, 0x2ba8) || r806_guard_clip(s, p, 0x2bb8));
}

/* D140 transfers the current C1 after a real HP refund and completed
 *274238 cue. It does not replace an attack with an idle receipt. */
static int r806_refunded_counter_entry(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_late_boss *b = late_boss_choice_family(s, p);
  if (!b || b->dependency != 0x256 || !gh_em56_counter70_resource(&s->runtime.motion->b) ||
      s->runtime.entry->b.work->room != 0x806 || s->runtime.timers->loose ||
      room_pickup_pending(s->runtime.timers))
    return 0;
  const gh_enemy_default_counter_call *c = &s->damage.counter;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_object_view *r = &e->resource, *saved = &c->resource;
  const gh_actor_motion *m = s->runtime.motion;
  if (c->phase != 2 || c->owner != e || c->motion != m || c->work != e->b.work || c->rank < 1 ||
      c->rank > 5 || c->handle != e->handle || c->actor_bytes != p ||
      c->actor_size != e->object.view.size || saved->bytes != r->bytes || saved->size != r->size ||
      saved->kind != r->kind || saved->file_extent != r->file_extent ||
      saved->file_extent_known != r->file_extent_known || saved->source.owner != r->source.owner ||
      saved->source.owner_identity != r->source.owner_identity ||
      saved->source.generation != r->source.generation || !r->source.owner ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent) ||
      word(p + 0x17ac) != half(p + 0x54a) || !word(p + 0x17ac) || word(p + 0x17ac) > half(p + 0x548) ||
      (word(p + 0x17b4) != 3 && word(p + 0x17b4) != 4) || invalid_registered_motion_witness(s))
    return 0;
  if (gh_late_square_call(m))
    return 1;
  /* The same completed counter can originate in a front-hurt C1.
  * Keep the immutable original invocation after6900 changed2F4. */
  if (!completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3]))
    return 0;
  for (unsigned heavy = 0; heavy < 2; heavy++)
    for (unsigned i = 0; i < (heavy ? 4u : 3u); i++)
      if (bound_recovery_row(s, gh_em56_front_row(heavy, i)))
        return 1;
  return 0;
}
static int r806_guard_move(const gh_enemy202_move *s, const uint8_t *p)
{
  if (s->pending_ai_pc != 0x23afd8 || half(p + 0x2f4) != 0x6900 || p[0x2f6] > 3 || p[0x2f7] > 1)
    return 0;
  if (p[0x2f6])
    return r806_guard_clip(s, p, p[0x2f6] == 3 ? 0x2bb8 : 0x2ba8);
  if (r806_refunded_counter_entry(s, p))
    return 1;
  /* The recovery chooser may select 69 without refunding the hit.
   * The previous heavy front C1 still belongs to this same enemy. */
  const gh_actor_motion *m = s->runtime.motion;
  if (!p[0x2f7] && m && word(p + 0x17ac) == half(p + 0x54a) + word(p + 0x17b4) &&
      word(p + 0x17ac) <= half(p + 0x548) &&
      (word(p + 0x17b4) == 3 || word(p + 0x17b4) == 6 || word(p + 0x17b4) == 10) &&
      late_boss_choice_family(s, p) && gh_em56_counter70_resource(&m->b) &&
      completed_registered_motion_call(s, 0, 2, 2u * p[0x17c3])) {
    for (unsigned i = 0; i < 4; i++)
      if (bound_recovery_row(s, gh_em56_front_row(1, i)))
        return 1;
  }
  /* 20D140 restores HP before transferring the idle C1 to the guard. */
  return r806_guard_clip(s, p, 0x25ac) && word(p + 0x17ac) == half(p + 0x54a) && word(p + 0x17b4) == 3 &&
         gh_late_square_call(s->runtime.motion);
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
         (r102_armed_em27(enemy,p)&&registered_exchanged_pickup_owner(s,p))||
         /* 20D348 can enter the same guard after the weapon has
          * been dropped. Verify the restored Take through 39C/3A4. */
         (p[0x2f7]==1&&p[0x17bc]==2&&p[0x17bd]==2&&word(p+0x17b4)==12&&
          word(p+0x17ac)==half(p+0x54a)&&word(p+0x17ac)<=half(p+0x548)&&
          gh_enemy_em27_unarmed_exchange(enemy)&&registered_exchanged_pickup_owner(s,p)))&&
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
    const int em0a=registered_r700_em0d_counter69(s,p)||r102_gate_em0a(work,p)||(half(p+0x2f4)==0x6900&&p[0x2f6]<=3&&p[0x2f7]<=1&&
        gh_actor_motion_registered_em0a_resource(&motion->b));
    const int em03=r102_em03_stamp8(work,p);
    const int r104=!devil&&(gh_enemy203_is_r104_entry(&enemy->entry.request,work->room));
    const int arena_em0a=!devil&&(r103_arena_em0a(&enemy->entry));
    const int boss=!devil&&(r103_arena_boss(&enemy->entry));
    const int arena=!devil&&(r103_arena_em00(&enemy->entry)||r103_arena_em03(&enemy->entry)||arena_em0a||boss);
    const int east_em00=work->room==0x102&&dependency==0x200&&stamp==3&&p[0x1650]==1;
    const int at0b_em02=r102_area11_em02(work,p);
    const int r200_square_counter=!devil && gh_r200_counter_refund(&motion->b) &&
        ((!p[0x2f6] && gh_r200_counter_source(motion)) || gh_r200_counter_bound(motion));
    const int r200_em02=r200_square_counter || (gh_r200_square_resource(&motion->b)&&
        gh_enemy201_is_r200_entry(&enemy->entry.request,work->room)&&
        (word(p+0x17b4)==12||word(p+0x17b4)==24));
    if(devil&&(!registered_devil_resource(s)||
       ((!s->substate67_stage||s->substate67_stage>=OPEN)&&
        (half(p+0x2f4)!=0x6900||p[0x2f6]>3||p[0x2f7]>1))||
       ((p[0x2f6]||(s->substate67_stage&&s->substate67_stage!=OPEN))&&!registered_devil_counter_motion(s))))return stop(s,0x23afd8,GH_ACTOR_MOTION_UNSUPPORTED);
    const int em56_guard = !devil && dependency == 0x256 && r806_guard_move(s, p);
    if (!devil && !em56_guard &&
        ((!r100 && !r101 && !r102 && !em0a && !arena && !em03 && !east_em00 && !at0b_em02 &&
          !west_counter && !r104 && !r200_em02 && !registered_counter && !exchanged_counter) ||
         p[0x2f7] > (unsigned)(r101 || em0a || em03 || arena_em0a || east_em00 || at0b_em02 || boss ||
                               west_counter || r104 || opening_counter || registered_counter ||
                               exchanged_counter || r200_square_counter)))
      return stop(s, 0x23afd8, GH_ACTOR_MOTION_UNSUPPORTED);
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
        /*43A640[224-202]->23B11C;43A840[224-205]->23B524.
         * The original EM24 owns17D8/17E8, not MD2'sB74/B7C. */
        if(gh_r700_em24_recovery_binding(&motion->b))offset=p[0x2f6]?0x17e8u:0x17d8u;
        if(registered_counter)offset=p[0x2f6]?0x3a4:(dependency<=0x201?0x39c:0x7c4);
        if(devil)offset=p[0x2f6]?0x1d58:0x1d50;
        if(em56_guard)offset=p[0x2f6]?0x2bb8:0x2ba8;
        if(r104)offset=p[0x2f6]?0x1a20:0x1a18;
        /*43A640[21A-202]=23B204;43A840[21A-205]=23B584.*/
        if(gh_r200_em1a_counter_refund(&motion->b))offset=p[0x2f6]?0x13c0u:0x13b8u;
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
        if(word(p+0x708)){uint32_t at=0;if(gh_enemy_r506_37a_idle_001d05c0(s->enemy,&at))return stop(s,at?at:0x1d05c0,GH_ACTOR_MOTION_UNSUPPORTED);}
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
    const int native_md0 = gh_actor_motion_registered_arena_md0_counter(&motion->b);
    if (native_md0 && opening) {
      const unsigned saved = word(p + 0x17ac), power = word(p + 0x17b4);
      if (!bound_recovery_row(s, 0x39c) || !completed_registered_motion_call(s, 0, 3, 2u * p[0x17c3]) ||
          half(p + 0x3ac) != 0xc0 || !completed_interval_sample(motion, p, 1) || !saved ||
          saved != half(p + 0x54a) || saved > half(p + 0x548) ||
          (power != 3 && power != 4 && power != 6 && power != 12) || p[0x17b9] != 1 || p[0x17ba] != 1 ||
          p[0x17bb] != 1 || p[0x17bc] != 1 || p[0x17bd] != 1)
        return 0;
    }
    if(exchanged){
        if(!registered_balcony_unarmed(s,p))return 0;
        if(opening&&(!bound_recovery_row(s,0x39c)||!completed_registered_motion_call(s,0,3,2u*p[0x17c3])||
           half(p+0x3ac)!=0xc0||!completed_interval_sample(motion,p,1)))return 0;
    }
    const unsigned rank=heat_category(s);
    return s->enemy && entry == &s->enemy->entry && motion == &s->enemy->motion.motion &&
           entry->object.view.bytes == p && positive_hp(p) &&
           motion->b.model == &entry->initialize.model.model && motion->b.model->motion_owner == motion &&
           half(p + 0x2fe) == 0x204 && (native_md0 || exchanged || word(p + 0x564) == 0x203) &&
           /* A fresh Move has no suspended wait witness. Its phase1
         * own3BC C1 is checked by issued_bound below; an actual paused
         * invocation still must match every saved resource-epoch field. */
           same_wait_resource(s, entry) && gh_actor_motion_arena_default_deflect(&motion->b) &&
           !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x708) && !s->enemy->timers.held &&
           !s->enemy->timers.room_weapon_handle && !s->enemy->timers.room_weapon_stage &&
           /* 43B3CC ->23DC58 has an explicit rank5 arm at23DD18. */
           p[0x17c3] <= 1 &&
           (rank == 1 || (native_md0 && rank == 2) || (exchanged && (rank == 2 || rank == 3 || rank == 5)));
}

static int registered_default_deflect(const gh_enemy202_move *s,const uint8_t *p)
{
    return registered_default_deflect_owner(s,p)&&half(p+0x2f4)==0x6f00&&
        p[0x2f6]<=1&&!p[0x2f7];
}

/*439AF0[20D-202] ->232A3C, same Give29/42/F6 and own8F0
 * as232A00 for20A. Keep canonical EM1E MD4 registration and C1. */
static int r700_em24_wide_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x232500 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      !gh_r700_em24_recovery_binding(&s->runtime.motion->b) || !r700_registered_walk_mirror(s, p) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || s->runtime.timers->held ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_handle ||
      s->runtime.timers->room_weapon_factory || s->runtime.timers->room_weapon_stage)
    return 0;
  if (word(p + 0x2f4) == 0x4500u) {
    const gh_actor_motion_call *c = &s->substate67_motion;
    if (c->active && !c->complete)
      return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0x15dc,
                                                        0x15e0, 0, 10, 2u * p[0x17c3], 1);
    if (s->substate67_stage <= 161)
      return 1;
  } else if (word(p + 0x2f4) != 0x14500u && !(s->substate67_stage >= 164 && s->substate67_stage <= 169) &&
             !(s->substate67_stage >= 5 && s->substate67_stage <= 38))
    return 0;
  return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0x15dc);
}
static int r702_md2_wide_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x232500 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r702_md2_binding(&s->runtime.motion->b) ||
      !registered_stage6_owner(s, p) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || p[0x17c3] > 1 || word(p + 0x6ec) ||
      word(p + 0x6f0) || s->runtime.timers->held || s->runtime.timers->loose ||
      s->runtime.timers->room_weapon_factory || s->runtime.timers->room_weapon_handle ||
      s->runtime.timers->room_weapon_stage)
    return 0;
  if (half(p + 0x2f4) == 0x4500 && p[0x2f6] <= 1 && !p[0x2f7]) {
    if (!p[0x2f6])
      return 1;
  } else if (!((s->substate67_stage >= 164 && s->substate67_stage <= 167) ||
               s->substate67_stage == MELEE_FOLLOWUP_STAGE ||
               (s->substate67_stage >= 5 && s->substate67_stage <= 38)))
    return 0;
  return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         bound_attack_pair(s, (const uint16_t[]){0x8f0}, 1);
}
/* 439AF0 selects 2326A0 for 21C and for both R400 MD1 dependencies,
 * including runtime 24C after texture exchange. All draw once before
 * choosing 1134 or 1158. Keep the owner checks separate. */
static int registered_wide_002326a0(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.entry || s->pending_ai_pc != 0x232500)
    return 0;
  if (s->runtime.entry->b.work && s->runtime.entry->b.work->room == 0x400) {
    if (!registered_r400_wake_owner(s, p) || s->runtime.entry->request.dependency_kind != 0x248 ||
        (word(p + 0x564) != 0x248 && word(p + 0x564) != 0x24c) ||
        gh_enemy_timers_weapon_kind(s->runtime.timers) || p[0x2f7] || p[0x2f6] > 1)
      return 0;
    if (!p[0x2f6])
      return half(p + 0x2f4) == 0x4500;
    return r400_strike_pair(s, p) && bound_attack_pair(s, (const uint16_t[]){0x1134, 0x1158}, 2);
  }
  const gh_enemy_entry *e = s->runtime.entry;
  if (e != &s->enemy->entry || s->runtime.timers != &s->enemy->timers || e->object.view.bytes != p ||
      !e->b.work || e->b.work->room != 0x803 || e->request.appearance != 35 || p[0x1650] != 35 ||
      p[0x17c3] || word(p + 0x564) != 0x21c || !gh_enemy_mixed_matches_runtime(&e->request, 0x803, 0x21c) ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      half(p + 0x640) != e->request.entry_number || word(p + 0x6ec) ||
      /*2326A0 tests right-hand6F0, not the left OM366 shield.
       *Reuse its actual EMS/attachment/source-generation certificate;
       *other held weapons remain outside this wide-attack owner. */
      (gh_enemy_timers_weapon_kind(s->runtime.timers) && !r203_held_shield(s, p)) || p[0x2f7] ||
      p[0x2f6] > 1)
    return 0;
  if (!p[0x2f6])
    return half(p + 0x2f4) == 0x4500;
  return completed_registered_motion_call(s, 0, 10, 0) &&
         bound_attack_pair(s, (const uint16_t[]){0x1134, 0x1158}, 2);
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
    return (level==1||level==2||((level==3||level==5)&&balcony)||
        (level==3&&east_md0_deflection(s,p)))&&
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

static int r806_native_deflect_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_late_boss *b = late_boss_choice_family(s, p);
  if (!b || b->dependency != 0x256 || s->runtime.entry->b.work->room != 0x806 ||
      !gh_em56_counter70_resource(&s->runtime.motion->b) || s->runtime.timers->loose ||
      room_pickup_pending(s->runtime.timers))
    return 0;
  if (gh_em56_deflect_clip(s->runtime.motion))
    return 1;
  if (word(p + 0x2f4) != 0x6f00u || !word(p + 0x17ac) || word(p + 0x17ac) != half(p + 0x54a) ||
      word(p + 0x17ac) > half(p + 0x548) || (word(p + 0x17b4) != 3 && word(p + 0x17b4) != 4))
    return 0;
  const gh_actor_motion_call *c = &s->substate67_motion;
  if (c->active && !c->complete)
    return s->substate67_stage == 101 &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, s->runtime.motion, 0x2bb0,
                                                      0x2bb4, 0, 1, 2u * p[0x17c3], 1);
  return gh_em56_guard_take_row(s->runtime.motion) != 0;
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
    const int arena_md0=arena_default&&word(p+0x564)==0x200&&
        gh_actor_motion_registered_arena_md0_counter(&motion->b);
    const int normal_default=enemy&&registered_default_deflect(s,p);
    const int em56=enemy&&r806_native_deflect_owner(s,p);
    const uint32_t retained_state=word(p+0x2f4);
    const int md2_owner=registered_em0a_deflect_owner(s,p);
    /* 23D9C4 selects own220 1D60/1D64. The actor is a runtime view,
     * with no ordinary gh_enemy_actor wrapper. Share impact and Give. */
    const int transform=!enemy&&registered_devil_resource(s)&&positive_hp(p)&&
        !word(p+0x6ec)&&!word(p+0x6f0)&&!word(p+0x708)&&heat_category(s)&&
        entry->resource.file_extent>=0x1d68;
    const size_t row=em56?0x2bb0:transform?0x1d60:md2_owner?0xb64:(normal_default||arena_default)?0x3bc:0x1b90;
    const int issued=em56||arena_default||md2_owner||transform;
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
         (retained_issued&&(!arena_default||balcony||arena_md0)&&(retained_state==0x01000800u||retained_state==0x01000a00u||
            (transform&&(retained_state==0x01001200u||retained_state==0x1600u))||
            ((balcony||arena_md0||em56)&&retained_state==0x1600u))));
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
        if(word(p+0x708)){uint32_t at=0;if(gh_enemy_r506_37a_idle_001d05c0(s->enemy,&at))return stop(s,at?at:0x1d05c0,GH_ACTOR_MOTION_UNSUPPORTED);}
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
        if(!rank||word(p+0x6ec)||(rank>1&&!transform&&!((normal_default||arena_md0)&&(rank==2||rank==3))&&(word(p+0x2f4)!=0x00016f00u||
           !(half(p+0x3ac)&0x10u)||!((arena_md2||balcony||em56)?issued_bound:boss&&registered_boss_deflect(s,p)))))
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
        if(normal_default||arena_default||md2_owner||boss||em56)s->substate67_phase=0x6f;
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

/*43AEE0[240-202] ->23C6A4 reuses the six MD0 recovery rows.
 * The first entry owns its actual completed21A654 C1, then the issued
 * recovery receipt survives the original2705D8/public tail. */
static int r402_md0_recovery_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const int six_b = s->pending_ai_pc==0x23b968;
  const int bridge = s && s->runtime.motion && r408_bridge_follower_owner(s, p) &&
                     gh_r408_bridge_em0a_resource(&s->runtime.motion->b) && !word(p + 0x16c4);
  if ((!six_b && s->pending_ai_pc != 0x23c620) ||
      (!bridge && (!stage4_md0_registered(s, p) || s->runtime.entry->b.work->room != 0x402 ||
                   s->runtime.entry->request.dependency_kind != 0x240 ||
                   s->runtime.entry->request.entry_number || word(p + 0x564) != 0x240 || half(p + 0x640) ||
                   p[0x17c3] || s->runtime.entry->resource.file_extent != 4351616u)))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  unsigned wait_pair = 0;
  for (unsigned i = 0; i < DEFAULT_6C_COUNT; i++)
    wait_pair |= bound_recovery_row(s, six_b?default_6b_row(i):default_6c_rows[i]);
  const int call = completed_registered_motion_call(s, 0, 10, 0);
  if (half(p + 0x2f4) == (six_b?0x6b00:0x6c00) && p[0x2f6] <= 1 && !p[0x2f7] && p[0x1864] <= 1) {
    if (p[0x2f6])
      return call && wait_pair;
    if (s->substate67_stage == 102 && s->substate67_motion.active) {
      const size_t row = s->reaction_resource_offset;
      unsigned valid = 0;
      for (unsigned i = 0; i < DEFAULT_6C_COUNT; i++)
        valid |= row == (six_b?default_6b_row(i):default_6c_rows[i]);
      return valid && gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m,
                                                                 row, row + 4, 0, 10, 0, 1);
    }
    /* 20FBB8 can enter 6B from the authored MD0 waiting pair. */
    if(six_b&&!s->substate67_stage && completed_registered_motion_call(s,0,0,0) &&
       bound_recovery_row(s,0x98))return 1;
    if (!call)
      return 0;
    if (wait_pair)
      return m->motion.frames && card_attack_ended(m, p, m->motion.frames, 0);
    const gh_em27_short_attack *prior =
        gh_em27_short_pair(m->b.resource, m->b.resource_bytes, m->motion.offset, m->sequence_offset, NULL);
    return prior && prior->row != 0x21c && card_attack_ended(m, p, prior->frames, prior->end_flags) &&
           completed_interval_sample(m, p, prior->intervals);
  }
  return call && wait_pair &&
         ((s->substate67_stage >= 105 && s->substate67_stage <= 109) ||
          (s->substate67_stage >= 5 && s->substate67_stage <= 38));
}

/*23B9C0/23C678 dispatch on dependency, not the allocated EM05 class.
 * Original2736F8 consumes10008000 in1644; immutable SetEm inputs stay intact. */
/* Native EM05/MD0 and the actual26AB20 registered3B7 attachment.
 * The raw+6EC token remains null in the native representation. */
int gh_enemy_r204_3b7_group_model(const gh_actor_model *m)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || m != &e->initialize.model.model || m->native_identity != m || !m->motion_owner || !e->b.work ||
      !gh_enemy205_is_r204_entry(&e->request, e->b.work->room) ||
      (e->request.dependency_kind != 0x200 && e->request.dependency_kind != 0x202) ||
      e->request.dependency_flags ||
      e->initialize.model.occurrence != (e->request.dependency_kind == 0x202 ? 4u : 0u) ||
      e->resource.kind != 0x205 || !e->resource.file_extent_known || e->resource.file_extent != 5064320u ||
      e->resource.file_extent > e->resource.size || !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_entry_model_requests_weapon(m, 0x3b7))
    return 0;
  /* Entry is the first member of the native actor. Authenticate the
  * actual embedded motion's address BEFORE reading that actor's timers.
  * reaction_move is only a temporary synchronous callback publication. */
  const gh_enemy_actor *a = (const gh_enemy_actor *)(const void *)e;
  if (m->motion_owner != &a->motion.motion || a->stage != 13 || m->motion_owner->b.model != m ||
      m->motion_owner->b.work != e->b.work || m->motion_owner->b.resource != e->resource.bytes ||
      m->motion_owner->b.resource_bytes != e->resource.file_extent ||
      m->motion_owner->b.borrowed_resource_owner || m->motion_owner->b.borrowed_resource_entry ||
      m->motion_owner->b.borrowed_resource_pools || m->motion_owner->b.borrowed_resource_handle ||
      m->motion_owner->b.borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = e->object.view.bytes;
  const gh_enemy_timers *t = &a->timers;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(t);
  gh_object_view weapon;
  return m->root.bytes == p && m->root.size >= 0x1978 && half(p + 0x2fe) == 0x205 &&
         word(p + 0x564) == e->request.dependency_kind && half(p + 0x640) == e->request.entry_number && !p[0x1650] &&
         p[0x1651] == e->request.entry_number &&
         gh_enemy_placement_flags_match(e->request.flags, word(p + 0x1644)) &&
         word(p + 0x1648) == e->request.dependency_kind && !word(p + 0x164c) && p[0x17c3]<=1 && !word(p + 0x6e4) &&
         !word(p + 0x6e8) && !word(p + 0x6ec) && !word(p + 0x6f0) && !word(p + 0x740) && !word(p + 0x744) &&
         !word(p + 0x74c) && !word(p + 0x750) && !t->loose && !t->room_weapon_handle &&
         !t->room_weapon_factory && !t->room_weapon_stage && !t->room_weapon_drop_stage &&
         gh_registered_equipment_owner(e, held, 0x3b7) &&
         gh_registered_equipment_resource(held->weapon, &weapon);
}
/*Preserve the existing MD0-only75 FX/voice API. The armed walk
 *family has a separate native202/MD4 certificate above. */
int gh_enemy_r204_3b7_movement_model(const gh_actor_model *m)
{
  return gh_enemy_r204_3b7_group_model(m) && m->enemy_entry->request.dependency_kind == 0x200 &&
         !m->root.bytes[0x17c3];
}
/* A close target can return from 213710 to 211C08. The held 3B7
 * selects EM05's armed idle 44C even for a native MD4 recipient. */
static int r204_rest_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s->runtime.entry;
  if (!s->enemy || e != &s->enemy->entry || !e->b.work || e->b.work->room != 0x204 ||
      !gh_enemy205_is_r204_entry(&e->request, 0x204) || e->object.view.bytes != p ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->enemy->timers.held || s->enemy->timers.loose || word(p + 0x6ec) ||
      gh_enemy_timers_room_weapon(&s->enemy->timers) || !registered_own_motion_resource(s) ||
      (e->request.entry_number != 5 && e->request.entry_number != 6))
    return 0;
  const int chase = e->request.entry_number == 6 && s->pending_ai_pc == 0x213ea8 &&
                    s->substate67_stage == 209 && word(p + 0x2f4) == 0x10700u;
  if (!chase && (s->pending_ai_pc != 0x211c08 || s->substate67_stage != 46 || word(p + 0x2f4) != 0x10000))
    return 0;
  return word(p + 0x564) == e->request.dependency_kind &&
         bound_recovery_row(s, chase                          ? 0xb8
                               : e->request.entry_number == 5 ? 0x828
                                                              : 0x98) &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         completed_interval_sample(s->runtime.motion, p, 0);
}
static int r204_3b7_idle_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.entry->object.view.bytes != p ||
      s->runtime.motion != &s->enemy->motion.motion ||
      !gh_enemy_r204_3b7_group_model(s->runtime.motion->b.model))
    return 0;
  if (s->pending_ai_pc == 0x2147d0 && s->substate67_stage == 109)
    return word(p + 0x2f4) == 0x10900u && (bound_recovery_row(s, 0x464) || bound_recovery_row(s, 0x46c)) &&
           completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
           completed_interval_sample(s->runtime.motion, p, 0);
  if (s->pending_ai_pc == 0x214298 && (s->substate67_stage == 56 || s->substate67_stage == 52 ||
                                       s->substate67_stage == 59 || s->substate67_stage == 61)) {
    const unsigned row = word(p + 0x564) == 0x202 ? 0x67c : 0xdc;
    return word(p + 0x2f4) == 0x10800 && (bound_recovery_row(s, row) || bound_recovery_row(s, row + 8)) &&
           s->runtime.motion->motion.frames == 11 &&
           completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
           completed_interval_sample(s->runtime.motion, p, 0);
  }
  return s->pending_ai_pc == 0x211c08 && s->substate67_stage == 46 &&
         (((word(p + 0x2f4) == 0x10000 || word(p + 0x2f4) == 0x20000) && bound_recovery_row(s, 0x44c) &&
           s->runtime.motion->motion.frames == 101) ||
          ((word(p + 0x2f4) == 0x30000 || !word(p + 0x2f4)) && bound_recovery_row(s, 0x454) &&
           s->runtime.motion->motion.frames == 77 && completed_interval_sample(s->runtime.motion, p, 0) &&
           !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
           !s->runtime.motion->sequence_pending)) &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]);
}
static int r204_3b7_approach_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || s->pending_ai_pc != 0x213710 || s->runtime.entry->object.view.bytes != p ||
      !gh_enemy_r204_3b7_group_model(s->runtime.motion->b.model))
    return 0;
  if (post)
    return bound_recovery_row(s, 0x4f4) && completed_registered_motion_call(s, 0, 10, 2u*p[0x17c3]);
  if (half(p + 0x2f4) != 0x600 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (s->substate67_stage == 72 && s->substate67_motion.active && !s->substate67_motion.complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, 0x4f4, 0x4f8, 0, 10, 2u*p[0x17c3], 1);
  if (p[0x2f6])
    return bound_recovery_row(s, 0x4f4) && completed_registered_motion_call(s, 0, 10, 2u*p[0x17c3]);
  return completed_registered_motion_call(s, 0, 10, 2u*p[0x17c3]) &&
         (bound_recovery_row(s, 0x3e4) || bound_recovery_row(s, 0x44c) || bound_recovery_row(s, 0x4f4));
}
int gh_enemy_r204_3b7_approach_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  return s && q && s->substate67_stage == 83 && r204_3b7_approach_owner(s, m->root.bytes, 0) &&
         q == &s->reaction_sound && q->model == m && q->actor == &e->object.view && q->bank == 2 &&
         q->program == 0x64 && !q->other_actor && !q->part && !q->argument7 && !q->argument8 &&
         !q->sequence_owner && !q->sequence_record_index && !q->sequence_surface &&
         !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12);
}
/* Native EM78 is not the R303 partner wrapper: validate the live container
 * before accessing its timers. The resource is the registered em78.dat. */
static int r303_em78_idle_choice(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || p != s->runtime.entry->object.view.bytes ||
      !registered_r303_em78_owner(&s->runtime) ||
      !gh_enemy_r303_em78_wait_model(s->runtime.motion->b.model))
    return 0;
  if (s->pending_ai_pc == 0x20fbb8)
    return s->substate67_stage == 93 && word(p + 0x2f4) == 0x20100u &&
           completed_registered_motion_call(s, 0, 0, 2u * p[0x17c3]) && bound_recovery_row(s, 0x1fb0);
  return s->pending_ai_pc == 0x211c08 && (s->substate67_stage == 46 || s->substate67_stage == 52) &&
         !half(p + 0x2f4) && p[0x2f6] <= 3 && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         /*211C08 keeps the turning1FB8 C1 in phase3 while its ordinary
          * step46 calls262AA8 again. Stage46 alone does not imply idle1FB0. */
         bound_recovery_row(s, s->substate67_stage == 46 && p[0x2f6] != 3 ? 0x1fb0 : 0x1fb8);
}
int gh_enemy_r303_em78_wait_model(const gh_actor_model *m)
{
  if (!m || !m->enemy_entry || !m->root.bytes || m->root.size < 0x186c ||
      !gh_enemy_entry_model_is_registered(m) || !gh_enemy_entry_model_has_registered_resource(m))
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  const gh_enemy_actor *a = (const gh_enemy_actor *)(const void *)e;
  if (m != &e->initialize.model.model || m->motion_owner != &a->motion.motion || a->stage != 13 ||
      !e->b.work || m->work != e->b.work || !gh_enemy278_is_r303_entry(&e->request, e->b.work->room) ||
      e->initialize.model.occurrence || e->object.view.bytes != m->root.bytes ||
      e->resource.kind != 0x278 || !e->resource.bytes || !e->resource.file_extent_known ||
      e->resource.file_extent != 2935232u || e->resource.file_extent > e->resource.size ||
      m->part_count != 30)
    return 0;
  const uint8_t *p = m->root.bytes;
  return half(p + 0x2fe) == 0x278 && word(p + 0x564) == 0x278 &&
         half(p + 0x640) == e->request.entry_number && word(p + 0x1644) == e->request.flags &&
         word(p + 0x1648) == 0x278 && !word(p + 0x164c) && !p[0x1650] && !p[0x1651] && p[0x17c3] <= 1 &&
         !p[0x2f7] && !word(p + 0x6e4) && !word(p + 0x6e8) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
         !word(p + 0x744) && !a->timers.held && !a->timers.loose && !a->timers.room_weapon_handle &&
         !a->timers.room_weapon_factory && !a->timers.room_weapon_stage &&
         !a->timers.room_weapon_drop_stage;
}
static int r303_em78_wait_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || !s->runtime.entry ||
      (s->pending_ai_pc != 0x23b968 && s->pending_ai_pc != 0x23c620) ||
      s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || s->runtime.entry->object.view.bytes != p ||
      !registered_r303_em78_owner(&s->runtime) ||
      !gh_enemy_r303_em78_wait_model(s->runtime.motion->b.model) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s))
    return 0;
  const unsigned phase = s->pending_ai_pc == 0x23c620 ? 0x6c : 0x6b, stage = s->substate67_stage;
  int pair = 0;
  for (size_t row = 0x2084; row <= 0x209c; row += 8)
    pair |= bound_recovery_row(s, row);
  const int issued = pair && completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]);
  if (s->substate67_phase == phase && ((stage >= 106 && stage <= 109) || (stage >= 5 && stage <= 38)))
    return issued;
  if (half(p + 0x2f4) != (phase << 8) || p[0x2f6] > 1)
    return 0;
  if (p[0x2f6])
    return issued;
  if (stage == 102 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset;
    return row >= 0x2084 && row <= 0x209c && !((row - 0x2084) & 7u) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, row, row + 4, 0, 10,
                                                      2u * p[0x17c3], 1);
  }
  const gh_actor_motion *m = s->runtime.motion;
  return m->flags == 2u * p[0x17c3] && gh_actor_motion_matches_enemy_call(s->runtime.entry, m, 2, 1, 0) &&
         ((m->blend_frames == 0 && bound_recovery_row(s, 0x1fb0)) || m->blend_frames == 10);
}
static int r303_em78_wait_return(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!r303_em78_wait_owner(s, p) || s->substate67_stage != 105 || p[0x2f6] != 1)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (!m->motion.frames || m->step_stage || m->sequence_stage || m->sequence_pending)
    return 0;
  /* 157C18 returns ended at the sampled last frame even for a wrapped MOT. */
  return (m->motion.flags & 1u)
             ? p[0x436] == 1 && !half(p + 0x3ac) && m->step_dt == 1 && m->sequence_window == 1 &&
                   m->sequence_time == (float)(m->motion.frames - 1) &&
                   word(p + 0x41c) == bits(m->sequence_time) && word(p + 0x430) == 0x3f800000u
             : card_attack_ended(m, p, m->motion.frames, 0);
}

/*23C308/23D100 retain the real right-hand3B7 row3E4 after the
 *ordinary one-draw table selection, for both native200 and202. */
static int registered_r204_3b7_wait_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || !s->runtime.motion || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      p != s->enemy->entry.object.view.bytes ||
      !gh_enemy_r204_3b7_group_model(s->runtime.motion->b.model) || !registered_motion(&s->runtime) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s))
    return 0;
  const int six_c = s->pending_ai_pc == 0x23c620;
  if (!six_c && s->pending_ai_pc != 0x23b968)
    return 0;
  const unsigned stage = s->substate67_stage, flags = 2u * p[0x17c3];
  const int issued = bound_recovery_row(s, 0x3e4) && completed_registered_motion_call(s, 0, 10, flags);
  if (s->substate67_phase == (six_c ? 0x6c : 0x6b) &&
      ((stage >= 106 && stage <= 109) || (stage >= 5 && stage <= 38)))
    return issued;
  if (half(p + 0x2f4) != (six_c ? 0x6c00 : 0x6b00) || p[0x2f7] || p[0x2f6] > 1)
    return 0;
  if (p[0x2f6])
    return issued;
  if (stage == 102 && s->substate67_motion.active)
    return s->reaction_resource_offset == 0x3e4 &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion,
                                                      s->runtime.motion, 0x3e4, 0x3e8, 0, 10, flags, 1);
  /*The selector has already changed2F4; authenticate the retained original
  *call rather than asking the previous attack to own the new6C state. */
  static const uint16_t rows[][2] = {{0x98, 0},   {0x3e4, 10}, {0x44c, 10}, {0x45c, 10},
                                     {0x4f4, 10}, {0x4c0, 5},  {0x4cc, 2},  {0x4e0, 2},
                                     {0x474, 3},  {0x4a4, 3},  {0x104, 3},  {0x10c, 3}};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (bound_recovery_row(s, rows[i][0]) && completed_registered_motion_call(s, 0, rows[i][1], flags))
      return 1;
  return 0;
}
static int registered_r204_md0_wait_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if(registered_r204_3b7_wait_owner(s,p))return 1;
  if (!s || !s->enemy || !s->runtime.entry || !s->runtime.motion)
    return 0;
  const gh_enemy_entry *e = s->runtime.entry;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_enemy_timers *timers = s->runtime.timers;
  const gh_object_view *r = &e->resource;
  const int six_c = s->pending_ai_pc == 0x23c620;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(timers);
  gh_object_view weapon;
  if ((!six_c && s->pending_ai_pc != 0x23b968) || e != &s->enemy->entry || m != &s->enemy->motion.motion ||
      timers != &s->enemy->timers || !e->b.work ||
      !gh_enemy205_is_r204_entry(&e->request, e->b.work->room) || e->request.dependency_kind != 0x200 ||
      e->object.view.bytes != p || e->object.view.size < 0x1869 || half(p + 0x2fe) != 0x205 ||
      (e->request.dependency_flags ? !r204_far_exchange(s, p) : word(p + 0x564) != 0x200) ||
      half(p + 0x640) != e->request.entry_number || p[0x1650] || p[0x1651] != e->request.entry_number ||
      !gh_enemy_placement_flags_match(e->request.flags, word(p + 0x1644)) || word(p + 0x1648) != 0x200 ||
      word(p + 0x164c) != e->request.dependency_flags || e->initialize.model.occurrence ||
      r->kind != 0x205 || !r->file_extent_known || r->file_extent != 5064320u || r->file_extent > r->size ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || p[0x17c3] || word(p + 0x6e4) || word(p + 0x6e8) ||
      word(p + 0x6ec) || word(p + 0x6f0) || word(p + 0x740) || word(p + 0x744) || word(p + 0x74c) ||
      word(p + 0x750) ||
      (held && (!gh_enemy_entry_model_requests_weapon(m->b.model, 0x3b7) ||
                !gh_registered_equipment_owner(e, held, 0x3b7) ||
                !gh_registered_equipment_resource(held->weapon, &weapon))) ||
      timers->loose || timers->room_weapon_handle || timers->room_weapon_factory ||
      timers->room_weapon_stage || timers->room_weapon_drop_stage)
    return 0;
  /* The factory container can survive an original NULL CreateObj. Only
  * the typed registered attachment is native+6EC; a real3B7 uses3E4. */
  const unsigned stage = s->substate67_stage;
  unsigned pair = held && bound_recovery_row(s, 0x3e4);
  for (unsigned i = 0; !held && i < (six_c ? DEFAULT_6C_COUNT : DEFAULT_6C_COUNT - 1); i++)
    pair |= bound_recovery_row(s, six_c ? default_6c_rows[i] : default_6b_row(i));
  const int issued = pair && completed_registered_motion_call(s, 0, 10, 0);
  if (s->substate67_phase == (six_c ? 0x6c : 0x6b) &&
      ((stage >= 106 && stage <= 109) || (stage >= 5 && stage <= 38)))
    return issued;
  if (half(p + 0x2f4) != (six_c ? 0x6c00 : 0x6b00) || p[0x2f7] || p[0x2f6] > 1)
    return 0;
  if (p[0x2f6])
    return issued;
  if (stage == 102 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset;
    unsigned known = held && row == 0x3e4;
    for (unsigned i = 0; !held && i < (six_c ? DEFAULT_6C_COUNT : DEFAULT_6C_COUNT - 1); i++)
      known |= row == (six_c ? default_6c_rows[i] : default_6b_row(i));
    return known && gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, m, row, row + 4, 0,
                                                               10, 0, 1);
  }
  return gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) &&
         ((m->blend_frames == 0 && bound_recovery_row(s, 0x98)) || m->blend_frames == 10);
}
int gh_enemy_r204_md0_recovery_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !q || s->runtime.motion != m->motion_owner || s->substate67_stage != 109 ||
      (!registered_r204_md0_wait_owner(s, m->root.bytes) &&
       !(r300_street_owner(s, m->root.bytes) && word(m->root.bytes + 0x564) == 0x200 &&
         (s->pending_ai_pc == 0x23b968 || s->pending_ai_pc == 0x23c620) && m->root.bytes[0x2f6] == 1 &&
         !m->root.bytes[0x2f7] && s->reaction_resource_offset >= 0x3c4 &&
         s->reaction_resource_offset <= 0x3ec && !((s->reaction_resource_offset - 0x3c4) & 7u) &&
         bound_recovery_row(s, s->reaction_resource_offset))) ||
      q != &s->reaction_sound || q->model != m || q->actor != &e->object.view || q->bank != 1 ||
      q->other_actor || q->part || q->argument7 || q->argument8 || q->sequence_owner ||
      q->sequence_record_index || q->sequence_surface ||
      memcmp(q->sequence_record, (const uint8_t[12]){0}, 12) ||
      !completed_registered_motion_call(s, 0, 10, 0) || !(half(m->root.bytes + 0x3ac) & 3u) ||
      word(m->root.bytes + 0x5f0) || word(m->root.bytes + 0x424))
    return 0;
  return q->program == 10 || q->program == 11;
}

static int is_unarmed_default_recovery(const gh_enemy202_move *s, const uint8_t *p,
    const gh_enemy_weapon_init *held, const gh_om_object *room_weapon)
{
    const gh_enemy_entry *entry = s->runtime.entry;
    const int six_c = s->pending_ai_pc == 0x23c620;
    const int owned = !six_c || registered_motion(&s->runtime);
    if(!held&&!room_weapon&&r402_md0_recovery_owner(s,p))return 1;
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
    if((!six_c&&s->pending_ai_pc!=0x23b968)||
       !(registered_em0a_locomotion_owner(s,p)||((gh_r702_md2_binding(&s->runtime.motion->b)||gh_r700_em0d25_owner(&s->runtime.motion->b))&&
         registered_stage6_owner(s,p)&&!s->runtime.timers->held&&!s->runtime.timers->loose))||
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

#include "game_enemy_move_r206_recovery.inc"
#include "game_enemy_move_r206_entry.inc"

#include "game_enemy_r700_em0d_wait.h"
int gh_enemy_r700_em0d_wait_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !q || s->runtime.entry != e || s->runtime.motion != model->motion_owner ||
      s->substate67_stage != 109 || !registered_em0a_wait(s, model->root.bytes) ||
      !gh_r700_em0d_wait_row(model->motion_owner) || q != &s->reaction_sound || q->model != model ||
      q->actor != &e->object.view || q->bank != 1 || q->other_actor || q->part || q->argument7 ||
      q->argument8 || q->sequence_owner || q->sequence_record_index || q->sequence_surface ||
      memcmp(q->sequence_record, (uint8_t[12]){0}, 12))
    return 0;
  const unsigned cue = (uint16_t)q->program - word(model->root.bytes + 0x424);
  return cue == 10 || cue == 11;
}

#include "game_actor_motion_r302_recovery.h"
#include "game_enemy_move_r302_recovery.inc"
#include "game_enemy_move_wait.inc"
#include "game_enemy_move_r801_wait.inc"
#include "game_enemy_move_r801_a1.inc"
#include "game_enemy_move_r801_a29.inc"
#include "game_enemy_move_r801_ac.inc"
#include "game_enemy_move_r801_a6.inc"
#include "game_enemy_move_r801_a8.inc"
#include "game_enemy_move_r801_a3.inc"
#include "game_enemy_move_r801_a45.inc"
#include "game_enemy_move_r801_aaab.inc"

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

/* Original 21E3A0, in MT draw order. 2609A8 writes both lanes.
 * Only 37DC uses 2609E0/2609F8 to issue two distinct boxes. */
typedef struct em65_melee_row {
  uint16_t motion;
  uint8_t power, profile, effect;
} em65_melee_row;

static const em65_melee_row em65_melee[6] = {
    {0x37a0, 80, 0x38, 0x37}, {0x37d0, 80, 0x39, 0x3e}, {0x37dc, 80, 0x38, 0x37},
    {0x38f0, 80, 0x39, 0x3e}, {0x38fc, 40, 0x39, 0x37}, {0x391c, 80, 0x39, 0x37},
};
static const em65_melee_row em65_second_37dc = {0x37dc, 120, 0x39, 0x3e};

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

static int registered_unarmed_guard_exit(const gh_enemy202_move *,const uint8_t *,int);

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
            /* 23B3D0 can choose capture before releasing the looping
             * guard, including the unarmed R103 pair in pursuit mode. */
            const int guard=(md1||arena)&&registered_unarmed_guard_exit(s,p,arena);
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
/* 23EE04 and 23DC58 can select either 15 or 16. Both consumers
 * release the counter seek (3AC) or the MD1 deflection (3BC).
 * Their start frame, blend and exit interval differ. */
static int unarmed_md4_counter_owner(const gh_enemy202_move *s,const uint8_t *p)
{
    return word(p+0x564)==0x202&&s->enemy&&s->runtime.motion==&s->enemy->motion.motion&&
        registered_pursuit_owner(s,p,word(p+0x16c4));
}

static int registered_em02_counter_exit(const gh_enemy202_move *s,const uint8_t *p)
{
    const gh_actor_motion *m=s->runtime.motion;
    if(!positive_hp(p)||p[0x17c3]>1)return 0;
    const int md1=registered_md1_walk_owner(s,p,0);
    if(md1&&gh_actor_motion_bound_deflect(m,0x3bc))return default_deflect_window(m,p);
    return (md1||arena_unarmed_pair_owner(s,p,1)||unarmed_md4_counter_owner(s,p))&&
        completed_registered_motion_call(s,0x40000000u,2,2u*p[0x17c3])&&bound_recovery_row(s,0x3ac)&&
        ((half(p+0x3ac)==0x10&&m->sequence_time>=10&&m->sequence_time<=18)||
         (p[0x436]&&m->sequence_time>=m->motion.frames-1))&&
        !memcmp(p+0x41c,&m->sequence_time,4);
}

/* Unarmed MD1 and MD4 can leave 23AFD8 directly for 21A538.
 * Keep the completed guard C1 through the new attack's release. */
static int registered_unarmed_guard_exit(const gh_enemy202_move *s,const uint8_t *p,int arena_capture)
{
    const gh_actor_motion *m=s->runtime.motion;
    /* 23B39C counts down 600 independently of the looping 7C4. */
    const unsigned mode=word(p+0x16c4);
    return !half(p+0x3ac)&&number(word(p+0x173c))<=0&&number(word(p+0x600))<=0&&
        positive_hp(p)&&(arena_capture?mode==2&&p[0x17c3]<=1&&arena_unarmed_pair_owner(s,p,1):
           (mode<=1&&registered_md1_walk_owner(s,p,mode))||unarmed_md4_counter_owner(s,p))&&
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
  const int r500 = gh_r500_em0e_attack_row(s->runtime.motion) != 0;
  if (s->pending_ai_pc != 0x21a538 || !(half(p + 0x3ac) & 0x10u) || p[0x1864] ||
      (r500 ? p[0x17c3] > 1 : p[0x17c3] != 0) ||
      (!r500 && !registered_md1_walk_owner(s, p, 0) && !md1_home_ready(s, p)) ||
      (!r500 && !bound_unarmed_melee_pair(s)))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  uint16_t count, observed;
  const uint8_t *track = gh_twin_sample_intervals(m, p, 1, &count, &observed);
  return track && m->sequence_time >= 0 && m->sequence_time < m->motion.frames &&
         isfinite(m->sequence_window) && m->sequence_window >= 0 &&
         gh_actor_sequence_interval_mask(track, count, m->sequence_time, m->sequence_window) == observed;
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
           !registered_em02_counter_exit(s,p)&&!registered_unarmed_guard_exit(s,p,0)&&
           /* 262AA8 can select another 1500 while the old C1 remains bound. */
           !(word(p+0x2f4)==0x1500&&registered_md1_melee_window(s,p))){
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
       (!registered_em0a_locomotion_owner(s,p)&&!r702_md2_owner(s,p))||
       !completed_registered_motion_call(s,0,10,2u*p[0x17c3]))return 0;
    const unsigned room=s->runtime.entry->b.work->room;
    if(room==0x101){
        if((!gh_enemy_entry_model_is_md2_grab_lender(s->runtime.motion->b.model)&&
            !(s->runtime.entry->request.appearance==6&&
              gh_enemy_entry_model_is_r101_slide_owner(s->runtime.motion->b.model)))||
           !s->runtime.motion->sequence_valid||
           !bound_attack_pair(s,(const uint16_t[]){0x930},1))return 0;
    } else if (r702_md2_owner(s, p)) {
      /*21D04C is shared by the independently registered EM1E MD4
         *and EM76 MD1 deployments.21D080/21D098 retain the issued
         *normal934 or Heat938 sequence, even if rank changes later. */
      if (!bound_attack_pair(s, (const uint16_t[]){0x930}, 1))
        return 0;
    } else if (room == 0x102) {
      /* The unarmed return patrol uses 21D04C's normal 930/934.
         * Keep the issued motion, all four intervals and the actual
         * SEQ901 kick window below. No gate placement is required. */
      if (!registered_own_motion_resource(s) || !bound_recovery_row(s, 0x930) ||
          s->runtime.entry->request.object_kind != 0x202 ||
          s->runtime.entry->request.dependency_kind != 0x20a ||
          s->runtime.entry->request.dependency_flags || word(p + 0x6ec) || s->enemy->timers.loose ||
          s->enemy->timers.room_weapon_factory)
        return 0;
    } else if (room != 0x105 || !bound_recovery_row(s, 0x930))
      return 0;
    const gh_actor_motion *m=s->runtime.motion;
    static const uint16_t intervals[][4]={{37,44,1,0},{32,45,0x100,0},{88,105,0x10,0},{17,44,0x800,0}};
    uint16_t count,flags;
    const uint8_t *a=gh_twin_sample_intervals(m,p,1,&count,&flags);
    return a&&count==4&&flags==0x901&&m->motion.frames==105&&
        !memcmp(a,intervals,sizeof(intervals))&&m->sequence_time>=37&&m->sequence_time<=44;
}

#include "game_enemy_move_r700_native15_give.inc"

#include "game_enemy_move_attack_area_00260b30.inc"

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

/* Original201 underflows437750 and437980 into21FF40. Keep the
 * actual MD0 chase receipt until138 is bound, then retain that C1. */
static int r702_plain_combo16_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r702_plain_binding(&s->runtime.motion->b) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      p[0x17c3] > 1 || p[0x2f7] || word(p + 0x6ec) || word(p + 0x6f0) || s->runtime.timers->held ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_handle ||
      s->runtime.timers->room_weapon_factory)
    return 0;
  if (s->pending_ai_pc != 0x21fd50)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned stage = s->substate67_stage;
  if ((stage >= 5 && stage <= 38) || p[0x2f6])
    return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
           m->motion.offset == word(m->b.resource + 0x138) &&
           (m->sequence_offset == word(m->b.resource + 0x13c) ||
            m->sequence_offset == word(m->b.resource + 0x140));
  if (half(p + 0x2f4) != 0x1600 || (stage && stage != 200))
    return 0;
  if (stage == 200 && s->substate67_motion.active && !s->substate67_motion.complete)
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, 0x138,
                                                      heat_category(s) == 5 ? 0x140 : 0x13c, 0, 10,
                                                      2u * p[0x17c3], 1);
  return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0xb8) || bound_recovery_row(s, 0xc0)) && !m->step_stage &&
         !m->sequence_stage && !m->sequence_pending && completed_interval_sample(m, p, 0);
}
static int registered_unarmed16_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 /* Runtime 227 uses MD0 row 138 at 21FF40 and the shared
  * recovery at 23C620. Both retain the same unarmed owner. */
 const int balcony=(s->pending_ai_pc==0x21fd50||s->pending_ai_pc==0x23c620)&&
    registered_balcony_unarmed(s,p)&&
    s->runtime.entry->resource.file_extent>=0x144&&p[0x17c3]<=1;
 return (r702_plain_combo16_owner(s,p)||registered_em27_resource_owner(s,p)||balcony)&&!p[0x2f7]&&!word(p+0x6ec)&&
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
#include "game_enemy_move_r806_combo16.inc"
/* 4379F0 ->2206D8, retained typed366 instead of the EE6F0 token. */
static int r203_shield_combo_return(const gh_enemy202_move *s, const uint8_t *p)
{
  return s->pending_ai_pc == 0x21fd50 && s->substate67_stage == 205 && half(p + 0x2f4) == 0x1600 &&
         p[0x2f6] == 1 && !p[0x2f7] && r203_held_shield(s, p) &&
         gh_r203_shield_combo_pair(s->runtime.motion) &&
         card_attack_ended(s->runtime.motion, p, s->runtime.motion->motion.frames, 0x10);
}
#include "game_enemy_move_r703_combo.inc"
#include "game_enemy_move_attack_followup.inc"
static gh_actor_motion_status choose_after_knockdown_00274fe8(gh_enemy202_move *,uint8_t *);

/* 275888 casts a horizontal segment half a unit above the actor. */
static gh_actor_motion_status enemy_wall_00275888(gh_enemy202_move *s,const uint8_t *p,
    float distance,int *blocked)
{
    const gh_enemy_actor *enemy=s->enemy;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    uint32_t pc=0;
    float from[3],sine,cosine;
    if(!position(actor,from)||gh_sdk_rotation_sincos_reference_0030a5d0(
        number(word(p+0x104)),&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x275888,GH_ACTOR_MOTION_UNSUPPORTED);
    const float height=add(from[1],0.5f);
    gh_scene_ray_request ray={.mask=1,.flags=0x124,.segmented=1,
      .from={from[0],height,from[2],1},
      .to={add(from[0],mul(distance,sine)),height,add(from[2],mul(distance,cosine)),1}};
    if(!enemy->b.actors||gh_scene_ray_query_00131e10(enemy->b.actors,&ray,blocked,&pc))
        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
    return GH_ACTOR_MOTION_OK;
}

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
        int wall;
        gh_actor_motion_status checked=enemy_wall_00275888(s,p,2.0f,&wall);
        if(checked)return checked;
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
      /* 2741C0..2741CC returns zero for 220..223 before the room
         * damage-region query, including the two R200 wake variants. */
      if (word(p + 0x564) < 0x220 || word(p + 0x564) > 0x222 ||
          word(p + 0x564) != entry->request.dependency_kind)
        return stop(s, 0x274150, GH_ACTOR_MOTION_UNSUPPORTED);
      const gh_actor_motion_status status = choose_devil_002705d8(s, p);
      if (status)
        return status;
      s->devil_wake_stage = ROTATE;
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
    if(!mt||!out||mt->index>625||(dependency!=0x201&&dependency!=0x227&&dependency!=0x228)||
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
    const gh_actor_motion *own = entry->initialize.model.model.motion_owner;
    if ((!gh_enemy_entry_model_is_r200(&entry->initialize.model.model) ||
         entry->request.dependency_kind != 0x20c || entry->request.entry_number != 12) &&
        !(own && gh_r301_em0c_attack_row(own)))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    if (word(entry->object.view.bytes + 0x564) != 0x20c)
      return GH_ACTOR_MOTION_UNSUPPORTED;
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
    if(gh_r702_plain_binding(&s->runtime.motion->b))return bound_attack_pair(s,(const uint16_t[]){0x12c,0x144,0x150,0x18c,0x19c,0x1ac,0x21c,0x22c,0x1fc},9);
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
    if(p[0x2f6]>1||p[0x2f7]||(!registered_em0a_locomotion_owner(s,p)&&!r702_md2_owner(s,p))||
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

/* 437290 -> 21BE0C: EM52 keeps the actual normal/Heat SEQ selected
 * at 21F658. The activation replacements have only their single +4 SEQ. */
static int r400_strike_pair(const gh_enemy202_move *s, const uint8_t *p)
{
  static const uint16_t rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
  return (registered_r400_wake_owner(s, p) || r408_em1d_movement_owner(s,p)) && !gh_enemy_timers_weapon_kind(s->runtime.timers) &&
         completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && s->runtime.motion->sequence_valid &&
         bound_attack_pair(s, rows, sizeof(rows) / sizeof(rows[0]));
}

static int registered_r302_em52_attack_pair(const gh_enemy202_move *s,const uint8_t *p)
{
 if(!registered_r302_em52_owner(&s->runtime)||p[0x17c3]>1||
    !completed_registered_motion_call(s,0,10,2u*p[0x17c3]))return 0;
 const gh_actor_motion *m=s->runtime.motion;const gh_object_view *r=&s->runtime.entry->resource;
 static const uint16_t rows[]={0x2534,0x2540,0x2570,0x2564,0x257c,0x2584};
 if(!m->sequence_valid||r->file_extent<0x258c)return 0;
 for(unsigned i=0;i<6;i++)if(m->motion.offset==word(r->bytes+rows[i])&&
   (m->sequence_offset==word(r->bytes+rows[i]+4)||
    (i<4&&m->sequence_offset==word(r->bytes+rows[i]+8))))return 1;
 return 0;
}

/* 21F7B8 ->2A8608: only the synchronous original AA producer may
 * enter. Its effects retain their resource after this callback returns. */
int gh_enemy_r302_attack_effect_request(const gh_actor_model *model,const gh_effect_create_call *call)
{
 if(!model||!gh_enemy_entry_model_is_registered(model)||!model->enemy_entry)return 0;
 const gh_enemy_entry *entry=model->enemy_entry;const gh_enemy202_move *s=entry->reaction_move;
 if(!s||&s->death_effect_create!=call||s->runtime.entry!=entry||s->runtime.motion!=model->motion_owner||
    s->pending_ai_pc!=0x21a538||s->substate67_stage!=168||!call->active||call->identity!=call)return 0;
 const uint8_t *p=entry->object.view.bytes;const unsigned group=(s->substate67_phase>>4)&3u;
 const unsigned delta=s->substate67_phase&15u;
 if((group!=1&&group!=2)||(delta!=4&&delta!=8)||word(p+0x2f4)!=0x1500||
    !registered_r302_em52_attack_pair(s,p)||word(p+0x734)||!s->player||!s->player->bytes||
    model!=&entry->initialize.model.model||model->work!=entry->b.work||!positive_hp(p))return 0;
 const size_t row=s->reaction_resource_offset;const gh_actor_motion *m=s->runtime.motion;
 if((row!=0x2534&&row!=0x2540&&row!=0x257c&&row!=0x2584)||
    (row==0x2534&&group!=1)||(row==0x2540&&group!=2)||
    m->motion.offset!=word(entry->resource.bytes+row)||m->sequence_offset!=word(entry->resource.bytes+row+delta))return 0;
 return call->request.actor==&entry->object.view&&call->request.bank==0xaa&&
    call->request.index==0xdu+2u*(group-1u)+((s->substate67_phase&0x40u)?1u:0u)&&
    !call->request.mode&&call->request.selector==-1&&call->configuration_model==model&&
    call->configuration_nested_scale==((half(p+0x434)&2u)?word(p+0x114):0x3f800000u)&&
    call->configuration_nested_flags==((half(p+0x434)&2u)?0x80u:0u)&&
    !call->configuration_nested_group&&!call->attachment_selector&&word(p+0x574)==2&&!half(p+0x570);
}

#include "game_actor_motion_r806_melee.h"
/* The two original 437150 entries have different draw counts and
 * both retain the issued SEQ until the chooser has consumed its hit. */
/* Entries 21B6F8, 21CCA4, 21DC30 and 21BA1C in the 437150 dependency switch. */
static int mixed_attack_owner(const gh_enemy202_move*s,const uint8_t*p)
{
  const gh_enemy_entry *e = s->runtime.entry;
  if (!e || s->pending_ai_pc != 0x21a538 || !s->enemy || e != &s->enemy->entry ||
      e->object.view.bytes != p || !e->b.work || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      half(p + 0x640) != e->request.entry_number || word(p + 0x6ec))
    return 0;
  const unsigned dep = word(p + 0x564), room = e->b.work->room;
  const int r501=dep==0x217&&gh_r501_em17_binding(&s->runtime.motion->b)&&registered_stage6_owner(s,p);
  /* REL13C8 MD4 retains EM0D and TXE22C, but has original mirror0. */
  const int r600_mount_md4 =
      dep == 0x21a && gh_r600_mount_resource(&s->runtime.motion->b) && registered_stage6_owner(s, p);
  const int r600_md4 =
      r600_mount_md4 || ((dep == 0x22c || dep == 0x21a) &&
                         gh_r600_reinforcement_binding(&s->runtime.motion->b) &&
                         r600_reinforcement_owner(s, p));
  if (!r501 && !r600_md4 && !gh_enemy_mixed_matches_runtime(&e->request, room, dep))
    return 0;
  const int stage_six = (room == 0x603 || room == 0x301) && dep >= 0x270 && dep <= 0x274;
  const int kick = room == 0x506 && dep == 0x20e;
  const int high = (room == 0x803 && dep == 0x22c) || r600_md4;
  const int strike = (r501||(room == 0x506 && (dep == 0x213 || dep == 0x217))) &&
      (!word(p + 0x708) || (room==0x506&&dep==0x213&&gh_enemy_r506_37a_object(s->enemy)));
  if (!(stage_six || strike || kick || high) || p[0x17c3] != (high && !r600_md4))
    return 0;
  const unsigned flags = 2u * p[0x17c3];
  static const uint16_t rows[] = {0xdb0,  0x2218, 0x2f60, 0x2fd4, 0x2fe0,
                                  0x3000, 0x1134, 0x114c, 0x1158, 0x1164};
  const unsigned first = stage_six ? 0
                         : strike  ? 2
                         : kick    ? 3
                                   : 6,
                 count = stage_six ? 2
                         : strike  ? 1
                         : kick    ? 3
                                   : 4;
  /* 213EA8 can publish 15 directly from the EM44 partner's chase.
   * Retain its registered 10B8 until 21A538 starts the melee call. */
  if (high && word(p + 0x2f4) == 0x1500u && (!s->substate67_stage || s->substate67_stage == 160) &&
      completed_registered_motion_call(s, 0, 10, flags) && bound_recovery_row(s, 0x10b8) &&
      !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
      !s->runtime.motion->sequence_pending)
    return 1;
  /*2147AC can publish15 while the outgoing mirrored10CC/10D4
   * turn still owns its original blend5 C1. Authenticate it before release. */
  if (high && word(p + 0x2f4) == 0x1500u && (!s->substate67_stage || s->substate67_stage == 160) &&
      completed_registered_motion_call(s, 0, 5, flags) &&
      (bound_recovery_row(s, 0x10cc) || bound_recovery_row(s, 0x10d4)) && !s->runtime.motion->step_stage &&
      !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending)
    return 1;
  /*437150[217-202]=21B6F8 reads own2F60/64/68, no MT. The
   * unarmed R501/R506 handoff retains its completed step until21F658. */
  if (strike && word(p + 0x2f4) == 0x1500 && !p[0x2f6] && !p[0x2f7] &&
      (!s->substate67_stage || s->substate67_stage == 160) &&
      completed_registered_motion_call(s, 0, 10, 0) &&
      (bound_recovery_row(s, 0x648) || bound_recovery_row(s, 0x650) ||
       bound_recovery_row(s, 0x658) || bound_recovery_row(s, 0x660) ||
       bound_recovery_row(s, 0x66c) || bound_recovery_row(s, 0x674)))
    return 1;
  /* 435D60[20E-202] dispatches 214944. The R506 kicker keeps
   * that sidestep C1 until 21DC30 selects a replacement attack. */
  if (kick && word(p + 0x2f4) == 0x1500u && (!s->substate67_stage || s->substate67_stage == 160) &&
      completed_registered_motion_call(s, 0, 10, flags) &&
      (bound_recovery_row(s, 0x84c) || bound_recovery_row(s, 0x854)) && !s->runtime.motion->step_stage &&
      !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending)
    return 1;
  /*2147AC publishes15 before21F658 replaces the issued turn. Use
   *the dependency's original turn selector, for every certified mixed
   *family, rather than requiring a room-specific navigation predecessor. */
  if (word(p + 0x2f4) == 0x1500u && (!s->substate67_stage || s->substate67_stage == 160) &&
      stage_turn_sample(s, p) && !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
      !s->runtime.motion->sequence_pending)
    return 1;
  /*211C08 can publish15 directly while its own dependency-selected
   *idle C1 remains bound. Authenticate that exact issued sample for all
   *certified mixed families before releasing it through21F658. */
  if (word(p + 0x2f4) == 0x1500u && (!s->substate67_stage || s->substate67_stage == 160) &&
      completed_registered_motion_call(s, 0, 10, flags) &&
      bound_recovery_row(s, gh_enemy_home_row(dep, 0, 0, 0)) && !s->runtime.motion->step_stage &&
      !s->runtime.motion->sequence_stage && !s->runtime.motion->sequence_pending &&
      s->runtime.motion->motion.frames && isfinite(s->runtime.motion->sequence_time) &&
      s->runtime.motion->sequence_time >= 0 &&
      s->runtime.motion->sequence_time < s->runtime.motion->motion.frames &&
      !memcmp(p + 0x41c, &s->runtime.motion->sequence_time, 4))
    return 1;
  const int complete = completed_registered_motion_call(s, 0, 10, flags);
  const int pair = complete && bound_attack_pair(s, rows + first, count);
  if (half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7]) {
    if (p[0x2f6])
      return pair;
    if (pair)
      return !!(half(p + 0x3ac) & 0x10u);
    if (high && !s->substate67_stage && complete &&
        (bound_recovery_row(s, 0x10a8) ||
         (r600_mount_md4 && (bound_recovery_row(s, 0x10b0) || bound_recovery_row(s, 0x10c0)))))
      return 1;
    if (s->substate67_stage == 161 && s->substate67_motion.active) {
      const size_t row = s->reaction_resource_offset;
      for (unsigned i = first; i < first + count; i++)
        if (row == rows[i])
          return gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, s->runtime.motion,
                                                            row, row + (heat_category(s) == 5 ? 8 : 4), 0,
                                                            10, flags, 1);
      return 0;
    }
    /*435D60[270..274-202] all dispatch214AFC: D18/D20, blend10.
     *214D10/214D84 call262AA8 before the new21CCA4 melee C1 exists.
     *Its published15 has reset phase/variant but retains that exact own call. */
    if (stage_six && !p[0x2f6] && !p[0x2f7] && (!s->substate67_stage || s->substate67_stage == 160) &&
        complete && !s->runtime.motion->step_stage && !s->runtime.motion->sequence_stage &&
        !s->runtime.motion->sequence_pending &&
        (bound_recovery_row(s, 0xd18) || bound_recovery_row(s, 0xd20)))
      return 1;
    /*214D10's original262AA8 publishes15 before replacing the outgoing
     *10E4/10EC sidestep. Variant has already reset, but the same registered
     *release1/mirrored C1 still owns this actor; preserve its authored pair. */
    if (high && (!s->substate67_stage || s->substate67_stage == 160) && complete &&
        (bound_recovery_row(s, 0x10e4) || bound_recovery_row(s, 0x10ec)))
      return 1;
    return (!s->substate67_stage || s->substate67_stage == 160 || s->substate67_stage == 161) && complete &&
           (bound_recovery_row(s, stage_six ? 0x2154
                                  : high    ? 0x10c0
                                  : kick    ? 0x840
                                            : 0x660) ||
            bound_recovery_row(s, stage_six ? 0xd00
                                  : high    ? 0x10b0
                                  : kick    ? 0x830
                                            : 0x650));
  }
  return pair && ((s->substate67_stage >= 164 && s->substate67_stage <= 166) ||
                  s->substate67_stage == MELEE_FOLLOWUP_STAGE ||
                  (s->substate67_stage >= 5 && s->substate67_stage <= 38));
}

static int em42_attack_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *entry = s->runtime.entry;
  const gh_actor_model *model = s->runtime.motion ? s->runtime.motion->b.model : NULL;
  const int em44 =
      s->enemy && entry == &s->enemy->entry && s->runtime.timers == &s->enemy->timers && entry->b.work &&
      entry->b.work->room == 0x803 && entry->object.view.bytes == p && entry->request.appearance == 35 &&
      p[0x1650] == 35 && !p[0x1651] && !p[0x17c3] && word(p + 0x564) == 0x244 &&
      gh_enemy_mixed_matches_runtime(&entry->request, 0x803, 0x244) &&
      model == &entry->initialize.model.model && gh_enemy_entry_model_has_registered_resource(model) &&
      registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) && positive_hp(p) &&
      !word(p + 0x6ec) && !gh_enemy_timers_weapon_kind(s->runtime.timers);
  if (s->pending_ai_pc != 0x21a538 || (!em44 && !em42_walk_row(s, p)))
    return 0;
  const unsigned dep = word(p + 0x564);
  const int em79 = dep == 0x279;
  if (dep != 0x242 && dep != 0x243 && !em44 && !em79)
    return 0;
  static const uint16_t em42_rows[] = {0x3604, 0x365c, 0x3678};
  static const uint16_t em44_rows[] = {0x3684, 0x366c, 0x365c};
  static const uint16_t em79_rows[] = {0x2018, 0xcc8, 0x908};
  const uint16_t *rows = em79 ? em79_rows : em44 ? em44_rows : em42_rows;
  const unsigned count = em79 || em44 || dep == 0x243 ? 3 : 2;
  const gh_actor_motion *motion = s->runtime.motion;
  const int pair = completed_registered_motion_call(s, 0, 10, 0) &&
                   (em79 ? (motion->sequence_valid &&
                            gh_em79_attack_pair(&motion->b, motion->motion.offset, motion->sequence_offset))
                         : bound_attack_pair(s, rows, count));
  if (half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7]) {
    if (p[0x2f6])
      return pair;
    if (pair)
      return (half(p + 0x3ac) & 0x10u) != 0;
    if (s->substate67_stage == 161 && s->substate67_motion.active) {
      const size_t row = s->reaction_resource_offset;
      for (unsigned i = 0; i < count; i++)
        if (row == rows[i])
          return gh_actor_motion_matches_pending_enemy_call(
              s->runtime.entry, &s->substate67_motion, s->runtime.motion, row,
              (em79?gh_em79_attack_seq((unsigned)row):row+4) + (heat_category(s) == 5 ? 4 : 0), 0, 10, 0, 1);
      return 0;
    }
    /* R803 214298 returns from the original DC/E4 mirrored turn
     * through262AA8, which publishes1500 before replacing the C1.
     * Keep that exact registered release1/blend5 receipt until21B8B0
     * selects3684/366C/365C using the existing original MT branches. */
    if (em44 && (!s->substate67_stage || s->substate67_stage == 160) &&
        completed_registered_motion_call(s, 0, 5, 0) &&
        (bound_recovery_row(s, 0xdc) || bound_recovery_row(s, 0xe4)))
      return 1;
    if (em79)
      return (!s->substate67_stage || s->substate67_stage == 160 || s->substate67_stage == 161) &&
             completed_registered_motion_call(s, 0, 10, 0) &&
             (bound_recovery_row(s, 0x1fb0) || bound_recovery_row(s, 0x1fb8) ||
              bound_recovery_row(s, 0x1fc8));
    return (!s->substate67_stage || s->substate67_stage == 160 || s->substate67_stage == 161) &&
           completed_registered_motion_call(s, 0, 10, 0) &&
           (bound_recovery_row(s, 0x35cc) || bound_recovery_row(s, 0x35d4) ||
            bound_recovery_row(s, 0x35e4));
  }
  return pair && ((s->substate67_stage >= 164 && s->substate67_stage <= 166) ||
                  s->substate67_stage == MELEE_FOLLOWUP_STAGE ||
                  (s->substate67_stage >= 5 && s->substate67_stage <= 38));
}

/*437150[240-202] ->21A654, genuine R402 EMS0/EM0A MD0 only.
 * Authenticate prior idle/step C1 or this selector's exact issued pair;
 * preserve an in-flight release and the post-sample continuation. */
static int r402_md0_attack_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const int r802 = s->runtime.motion && gh_r802_take19_binding(&s->runtime.motion->b) &&
                   word(p + 0x564) == 0x23a && r402_md0_default_grab_owner(s, p);
  const int r408 = s->runtime.motion && r408_bridge_follower_owner(s,p) &&
                   gh_r408_bridge_em0a_resource(&s->runtime.motion->b) && !word(p+0x16c4);
  if (r802 && s->pending_ai_pc == 0x21a538 && word(p + 0x2f4) == 0x1500u &&
      (!s->substate67_stage || s->substate67_stage == 160) &&
      completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
      (bound_recovery_row(s, 0xdc) || bound_recovery_row(s, 0xe4)))
    return 1;
  if (s->pending_ai_pc != 0x21a538 ||
      (!r802 && !r408 && (!stage4_md0_registered(s, p) || s->runtime.entry->b.work->room != 0x402 ||
                 s->runtime.entry->request.dependency_kind != 0x240 ||
                 s->runtime.entry->request.entry_number || word(p + 0x564) != 0x240 || half(p + 0x640) ||
                 s->runtime.entry->resource.file_extent != 4351616u)) ||
      p[0x17c3] || !registered_own_motion_resource(s) || invalid_registered_motion_witness(s))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac};
  const int pair = completed_registered_motion_call(s, 0, 10, 0) && bound_attack_pair(s, rows, 6);
  if (half(p + 0x2f4) == 0x1500 && p[0x2f6] <= 1 && !p[0x2f7]) {
    if (p[0x2f6])
      return pair;
    if (pair)
      return (half(p + 0x3ac) & 0x10u) != 0;
    if (s->substate67_motion.active && s->substate67_stage == 161) {
      const size_t row = s->reaction_resource_offset;
      unsigned valid = 0;
      for (unsigned i = 0; i < 6; i++)
        valid |= row == rows[i];
      return valid && gh_actor_motion_matches_pending_enemy_call(
                          s->runtime.entry, &s->substate67_motion, m, row,
                          row + (heat_category(s) == 5 ? 8u : 4u), 0, 10, 0, 1);
    }
    return (s->substate67_stage == 0 || s->substate67_stage == 160 || s->substate67_stage == 161) &&
           completed_registered_motion_call(s, 0, 10, 0) &&
           (bound_recovery_row(s, 0x98) || bound_recovery_row(s, 0xb0) || bound_recovery_row(s, 0xcc) ||
            bound_recovery_row(s, 0xd4) ||
            (r408 && completed_interval_sample(m, p, 0) &&
             (bound_recovery_row(s, 0xb8) || bound_recovery_row(s, 0xc0) || bound_recovery_row(s, 0xdc) ||
              bound_recovery_row(s, 0xe4))));
  }
  return pair && ((s->substate67_stage >= 164 && s->substate67_stage <= 166) ||
                  s->substate67_stage == MELEE_FOLLOWUP_STAGE ||
                  (s->substate67_stage >= 5 && s->substate67_stage <= 38));
}

static int r703_em1f_split_effect_request(const gh_actor_model *,const gh_effect_create_call *);
#include "game_enemy_move_r703_phase4.inc"
#include "game_enemy_move_r703_em1f_attack.inc"
#include "game_enemy_move_r703_split8b.inc"
#include "game_enemy_move_r702_em25.inc"

#include "game_enemy_move_r701_melee.inc"

static int r702_em24_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if(!r702_em24_attack_identity(s,p))return 0;
  const gh_actor_motion *m=s->runtime.motion;
  if (post)
    return r702_em24_attack_pair(s, p);
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7] > 1)
    return 0;
  if (p[0x2f6] || s->substate67_stage == 168)
    return r702_em24_attack_pair(s, p);
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset, delta = s->substate67_phase;
    if ((p[0x2f7] ? row != 0x18d0 : (row != 0x1610 && row != 0x18c4)) || (delta != 4 && delta != 8))
      return 0;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + delta, 0, 10, 2u * p[0x17c3], 1);
  }
  if (r702_em24_attack_pair(s, p))
    return (half(p + 0x3ac) & 0x10u) != 0;
  return (!s->substate67_stage || s->substate67_stage == 160) &&
         ((completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
           /* Retained wait/turn/walk pairs use blend ten. */
           (bound_recovery_row(s, 0x1560) || bound_recovery_row(s, 0x1568) ||
            bound_recovery_row(s, 0x1578) ||
            /* Both registered EM24 resources retain their chase or sidestep pair. */
            (bound_recovery_row(s, gh_enemy_chase_motion_row_00213ea8(0x224)) ||
             bound_recovery_row(s, gh_enemy_sidestep_row(0x224, 0, 0)) ||
             bound_recovery_row(s, gh_enemy_sidestep_row(0x224, 1, 0))))) ||
          /*435940/435B40 select both authored159C/15A0 and1594/1598
           *turns for224.2146C0 binds the same start0/blend5/release1
           *invocation on either side before2146F0/2147AC chooses15. */
          (completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]) &&
           (bound_recovery_row(s, 0x1594) || bound_recovery_row(s, 0x159c))));
}

/*437150[20F-202] ->21CAB8: fixed2/2/Give37, ownDB0 and hotDB8. */
#include "game_enemy_move_em0f15.inc"
/*437150[226-202] ->21CAD4; preserve real own MD3/31-part actor. */
static int r701_em26_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || s->pending_ai_pc != 0x21a538 ||
      (!gh_r701_em26_resource(&m->b) && !gh_r700_em26_attack_resource(&m->b)) ||
      !registered_stage6_owner(s, p) || !registered_own_motion_resource(s) || !positive_hp(p) ||
      p[0x17c3] > 1 || s->runtime.timers->held || s->runtime.timers->loose ||
      s->runtime.timers->room_weapon_handle || s->runtime.timers->room_weapon_factory || word(p + 0x6e4) ||
      word(p + 0x6e8) || word(p + 0x6ec))
    return 0;
  if (post)
    return gh_r701_em26_attack_pair(m);
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (p[0x2f6] || s->substate67_stage == 168)
    return gh_r701_em26_attack_pair(m);
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset, delta = s->substate67_phase;
    if ((row != 0xe24 && row != 0xe30 && row != 0xe00 && row != 0xdf4) || (delta != 4 && delta != 8))
      return 0;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + delta, 0, 10, 2u * p[0x17c3], 1);
  }
  if (gh_r701_em26_attack_pair(m))
    return (half(p + 0x3ac) & 0x10u) != 0;
  if ((s->substate67_stage && s->substate67_stage != 160) ||
      !completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  const unsigned prior[] = {0xcf8, 0xd00, 0xd08, 0xd18, 0xd20, 0xd30, 0xd38, 0xf94};
  for (unsigned i = 0; i < sizeof(prior) / sizeof(*prior); i++)
    if (bound_recovery_row(s, prior[i]))
      return 1;
  return 0;
}
/*43715020C/24F retain their own EM4F C1 across262AA8 selection. */
/*437150[20C-202] is21DA24 for these actual EM70/MD2 owners too.*/
static int r301_em0c_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x21a538 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r301_em0c_jump_resource(&s->runtime.motion->b) ||
      !registered_motion(&s->runtime) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || !positive_hp(p) || p[0x17c3] > 1 || s->runtime.timers->held ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_handle ||
      s->runtime.timers->room_weapon_factory || word(p + 0x6ec) || word(p + 0x6f0))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  if (post)
    return gh_r301_em0c_attack_row(m) != 0;
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (p[0x2f6])
    return gh_r301_em0c_attack_row(m) != 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset, delta = s->substate67_phase;
    return (row == 0x1ef0 || row == 0x1f00) && (delta == 4 || delta == 8) &&
           gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + delta, 0, 10, 2u * p[0x17c3], 1);
  }
  if (gh_r301_em0c_attack_row(m))
    return (half(p + 0x3ac) & 0x10u) != 0;
  if (s->substate67_stage && s->substate67_stage != 160)
    return 0;
  if (completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]))
    return (bound_recovery_row(s, 0x85c) || bound_recovery_row(s, 0x864)) &&
           completed_interval_sample(m, p, 0);
  if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  const unsigned prior[] = {0x1eac, 0x1eb4, 0x1ec4, 0x1ed0, 0x1ed8};
  for (unsigned i = 0; i < sizeof(prior) / sizeof(*prior); i++)
    if (bound_recovery_row(s, prior[i]) && completed_interval_sample(m, p, 0))
      return 1;
  return 0;
}
static int r805_em4f_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || s->pending_ai_pc != 0x21a538 || !gh_r805_em4f_attack_binding(&m->b) ||
      !registered_stage6_owner(s, p) || !registered_own_motion_resource(s) || !positive_hp(p) ||
      p[0x17c3] > 1 || s->runtime.timers->held || s->runtime.timers->loose ||
      s->runtime.timers->room_weapon_handle || s->runtime.timers->room_weapon_factory || word(p + 0x6ec))
    return 0;
  if (post)
    return gh_r805_em4f_attack_pair(m);
  if (half(p + 0x2f4) != 0x1500 || p[0x2f6] > 1 || p[0x2f7])
    return 0;
  if (p[0x2f6] || s->substate67_stage == 168)
    return gh_r805_em4f_attack_pair(m);
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset, delta = s->substate67_phase;
    if ((row != 0x1ef0 && row != 0x1f00 && !(word(p + 0x564) == 0x24f && row == 0x1f4c)) ||
        (delta != 4 && delta != 8))
      return 0;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + delta, 0, 10, 2u * p[0x17c3], 1);
  }
  if (gh_r805_em4f_attack_pair(m))
    return (half(p + 0x3ac) & 0x10u) != 0;
  if (s->substate67_stage && s->substate67_stage != 160)
    return 0;
  if (completed_registered_motion_call(s, 0, 5, 2u * p[0x17c3]))
    return bound_recovery_row(s, 0x85c) || bound_recovery_row(s, 0x864);
  if (!completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]))
    return 0;
  const unsigned prior[] = {0x1eac, 0x1eb4, 0x1ebc, 0x1ec4, 0x1ed0, 0x1ed8, 0x1ee0, 0x1ee8, 0x1f70, 0x1f78};
  for (unsigned i = 0; i < sizeof(prior) / sizeof(*prior); i++)
    if (bound_recovery_row(s, prior[i]))
      return 1;
  return 0;
}
/*437584[20C/24F-202] ->21FB34, not the21FA24 handler. */
static void r805_em4f_timed_0021fb34(uint8_t *p, unsigned hit)
{
  stamp19_attack_parameters(p, (hit & 2u) ? 20 : 15, 0, (hit & 2u) ? 0x37 : 0x3d);
}
#include "game_actor_motion_r605_em11.h"
static int r605_em11_attack_owner(const gh_enemy202_move *s, const uint8_t *p, int post)
{
  const gh_actor_motion *m = s->runtime.motion;
  if (!s->enemy || s->pending_ai_pc != 0x21a538 || !gh_r605_em11_binding(&m->b) ||
      !registered_stage6_owner(s, p) || !registered_own_motion_resource(s) || !positive_hp(p) ||
      s->runtime.timers->held || s->runtime.timers->loose || word(p + 0x6ec) || word(p + 0x6f0))
    return 0;
  if (post || p[0x2f6])
    return gh_r605_em11_attack_pair(m);
  if (word(p + 0x2f4) != 0x1500)
    return 0;
  if (s->substate67_stage == 161 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset;
    if (row != 0xdf4 && row != 0xe00 && row != 0xe24 && row != 0xe30)
      return 0;
    return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                      row + s->substate67_phase, 0, 10, 0, 1);
  }
  if (gh_r605_em11_attack_pair(m))
    return 1;
  /*2557F8's landing can choose15 before its ECC C1 is replaced. */
  if(completed_registered_motion_call(s,0,0,2u*p[0x17c3]) && bound_recovery_row(s,0xecc))return 1;
  if (s->substate67_stage && s->substate67_stage != 160)
    return 0;
  /*214298's signed native turns finish before211C08 chooses attack.
   * Their blend-five call remains owned until the attack replaces C1. */
  if (completed_registered_motion_call(s, 0, 5, 0) && p[0x436] &&
      (bound_recovery_row(s, 0xd40) || bound_recovery_row(s, 0xd48)))
    return 1;
  if (!completed_registered_motion_call(s, 0, 10, 0))
    return 0;
  const unsigned prior[] = {0xcf8, 0xd00, 0xd08, 0xd18, 0xd20, 0xd38, 0xf94};
  for (unsigned i = 0; i < sizeof(prior)/sizeof(prior[0]); i++)
    if (bound_recovery_row(s, prior[i]))
      return 1;
  return 0;
}
#include "game_enemy_move_r700_em0f_reverse44.inc"
#include "game_enemy_move_advance_attack_0021a538.inc"

#include "game_enemy_move_counter.inc"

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

static gh_actor_motion_status turn_toward_point_002a7498(gh_enemy202_move *s,
    uint8_t *p,const float target[3],float radians)
{
    const gh_title_player_view *actor=&s->runtime.entry->object.view;
    const gh_boot_work *work=s->runtime.entry->b.work;
    uint32_t pc=0;
    float origin[3],turn;
    const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
    const float work_rate=number(word((const uint8_t *)work+0x55c));
    fenv_t env;
    if(!position(actor,origin)||!isfinite(rate)||
        !isfinite(work_rate)||!set_round(&env,FE_TOWARDZERO))
        return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
    const float cap=mul(mul(rate,radians),work_rate);
    gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
        origin,target,yaw,cap,&turn,&pc);
    float next=status?0:add(yaw,turn);
    if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_id_angle_reference_001f7d48(next,&next))
        return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x104,bits(next));
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status turn_formation_target_002a7498(gh_enemy202_move *s,
    uint8_t *p,const gh_title_player_view *target_actor)
{
    float target[3];
    if(!position(target_actor,target))return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
    return turn_toward_point_002a7498(s,p,target,0.19634955f);
}

static gh_actor_motion_status grab_reach_00270db0(gh_enemy202_move *s,uint8_t *p,int *reached);

#include "game_enemy_move_em0f_throw.inc"
#include "game_enemy_move_r700_em0f64.inc"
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

#include "game_enemy_move_linked_formation.inc"

#include "game_enemy_move_grab.inc"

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

/* Original EM50 zero-power 226450 and heavy 2266F0 branches share
 * the tracking, movement, collision, decision and finish sequence. */
static gh_actor_motion_status advance_em50_21_22(gh_enemy202_move *s,uint8_t *p)
{
    enum { OPEN=230, TRACK, SAMPLE, CHOOSE, ROTATE, TRANSLATE, GIVE, DECIDE, FINISH };
    gh_enemy_actor *enemy=s->enemy;
    gh_enemy_entry *entry=&enemy->entry;
    gh_title_player_view *actor=&entry->object.view;
    gh_actor_motion *motion=&enemy->motion.motion;
    gh_boot_work *work=entry->b.work;
    uint32_t pc=0;
    const int heavy=s->pending_ai_pc==0x2266f0;
    const int em60=heavy&&(em60_heavy22_owner(s,p,0)||
     (s->substate67_stage>=232&&s->substate67_stage<=238&&em60_heavy22_owner(s,p,1)));
    const size_t row=em60?0x30bc:heavy?0x19ac:0x19b4;
    const int r202=r202_ai_owner(s,p)&&half(p+0x2f4)==(heavy?0x2200:0x2100)&&
        (!p[0x2f6]||(p[0x2f6]==1&&gh_r202_em50_row(motion,row)));
    if((!r202&&!em60&&(heavy||!gh_enemy203_is_r104_entry(&entry->request,work->room)))||p[0x2f7]||word(p+0x6ec)||
       gh_enemy_timers_weapon_kind(&enemy->timers))
        return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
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
        static const unsigned heavy_tracking[]={0,70,80,90,90,100}; /* 4385D0 */
        if(!rank||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!call->active){
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0x19bc||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes||
               (!r202&&!em60&&(word(resource->bytes+0x19b4)!=0x2d9b40||word(resource->bytes+0x19b8)!=0x2dbbc0)))
                return stop(s,0x2264d4,GH_ACTOR_MOTION_UNSUPPORTED);
            p[0x1864]=0;
            if (em60) {
              stamp19_attack_parameters(p, 70, 0x1f, 0x3e);
              put(p + 0x1884, 0x20); /*2267C4 and2267E0 write distinct banks.*/
            } else if (heavy)
              stamp19_attack_parameters(p, 80, 0x1e, 0x3e);
            else stamp19_attack_parameters(p,0,0x10,0x4b);
            put(p+0x5f0,heavy?100:15);
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),0,10,p[0x17c3]?2:0,r202||em60);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        put(p+0x5f0,heavy?heavy_tracking[rank]:tracking[rank]);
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
        if(!heavy)stamp19_attack_parameters(p,0,0x10,0x4b);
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
  if (!motion_word || !sequence_word)
    return -1;
  if (dependency == 0x260) {
    if (phase != 0 && phase != 2 && phase != 4)
      return -1;
    *motion_word = 0x3104 + 4 * phase;
    *sequence_word = *motion_word + 4;
    return 0;
  }
  if (dependency != 0x20a && dependency != 0x250 && dependency != 0x251)
    return -1;
  size_t motion, sequence;
  switch (phase) {
  case 0:
    motion = 0x950;
    sequence = (dependency == 0x250 || dependency == 0x251) ? 0x958 : 0x954;
    break;
  case 2:
    motion = 0x95c;
    sequence = 0x968;
    if (dependency == 0x20a) {
      /* 438440 maps the five heat categories to three SEQ words. */
      if (heat < 1 || heat > 5)
        return -1;
      static const size_t sequences[] = {0x960, 0x960, 0x964, 0x964, 0x968};
      sequence = sequences[heat - 1];
    }
    break;
  case 4:
    motion = 0x96c;
    sequence = 0x970;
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
            0,phase?3:10,p[0x17c3]?2:0,word(p+0x564)==0x251);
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
    const int r202=word(p+0x564)==0x251;
    const int em60 = gh_em60_charge1a_resource(&motion->b);
    if (em60 && (!registered_own_motion_resource(s) || invalid_registered_motion_witness(s) ||
                 !late_boss_choice_family(s, p) || !positive_hp(p) || s->runtime.timers->held ||
                 s->runtime.timers->loose))
      return stop(s, 0x224090, GH_ACTOR_MOTION_UNSUPPORTED);
    if((r202&&!r202_charge_owner(s,p))||!charge_owner_00224090(entry,p)||p[0x2f7]||p[0x2f6]>5||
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
                put(p+offset,em60?50:10);
                put(p+offset+4,em60?60:40);
                put(p+offset+8,em60?0x43:0x42);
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
        if(em60){put(p+0x5fc,0);p[0x2f6]=1;s->substate67_stage=TRACK;}
        else s->substate67_stage=EFFECT;
    }
    if(s->substate67_stage==EFFECT){
        gh_effect_create_call *call=&s->death_effect_create;
        gh_effect_create_bindings bindings=s->impact_bindings;
        bindings.model=&entry->initialize.model.model;
        if(!call->active){
            const gh_effect_create_request request={.bank=0x58,.index=0x1a,
                .actor=actor,.mode=-1,.selector=-1};
            if(((r202||gh_effect_registered_em0a_charge_owner(bindings.model,actor))?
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
            static const uint32_t em60_caps[]={0x3cc90fdb,0x3d490fdb,0x3dc90fdb,0x3e490fdb,0x3e490fdb};
            if(rank<1||rank>5)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
            fenv_t env;
            if(!set_round(&env,FE_TOWARDZERO))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(number((em60?em60_caps:caps)[rank-1]),number(word(p+0x5a8))),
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
        if (em60) {
          const unsigned rank = heat_category(s);
          if (rank < 1 || rank > 5)
            return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
          fenv_t env;
          if (!set_round(&env, FE_TOWARDZERO))
            return stop(s, 0x2247f4, GH_ACTOR_MOTION_CALLEE);
          const float speed = mul(number(word(p + 0x5a8)), number(rank == 5 ? 0x3f000000 : 0x3e99999a));
          if (fesetenv(&env))
            return stop(s, 0x22481c, GH_ACTOR_MOTION_CALLEE);
          put(p + 0x338, bits(speed));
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
    if(s->substate67_stage==RECOVERY_EFFECT&&em60)s->substate67_stage=RECOVERY_OPEN;
    if(s->substate67_stage==RECOVERY_EFFECT){
        gh_effect_create_call *call=&s->death_effect_create;
        gh_effect_create_bindings bindings=s->impact_bindings;
        bindings.model=&entry->initialize.model.model;
        if(!call->active){
            const gh_effect_create_request request={.bank=0x58,.index=0x1c,
                .actor=actor,.mode=-1,.selector=-1};
            if(((r202||gh_effect_registered_em0a_charge_owner(bindings.model,actor))?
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
        int wall;
        gh_actor_motion_status checked=enemy_wall_00275888(s,p,em60?3.0f:2.0f,&wall);
        if(checked)return checked;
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

#include "game_enemy_move_r203_shield_catch.inc"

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
    const unsigned hold_phase=p[0x2f6];
    const int own_md2 = gh_r702_md2_binding(&motion->b) && registered_stage6_owner(s, p) &&
                        registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
                        s->runtime.motion == motion && s->runtime.entry == &enemy->entry &&
                        s->runtime.timers == &enemy->timers && !p[0x2f7] && !p[0x17c3] &&
                        !enemy->timers.held && !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
                        !enemy->timers.room_weapon_factory && !word(p + 0x6e4) && !word(p + 0x6e8) &&
                        !word(p + 0x6ec) && !word(p + 0x6f0);
    int own_hold = 0;
    if (own_md2 && half(p + 0x2f4) == 0x4c00 && hold_phase <= 5) {
      const int first = gh_r702_md2_bound_hold(motion, 1), failed = gh_r702_md2_bound_hold(motion, 3),
                escaped = gh_r702_md2_bound_hold(motion, 5);
      if (s->substate67_stage == BIND && s->substate67_motion.active) {
        const unsigned row = 0xc68u + 4u * hold_phase;
        own_hold = (hold_phase == 0 || hold_phase == 2 || hold_phase == 4) &&
                   gh_actor_motion_matches_pending_enemy_call(&enemy->entry, &s->substate67_motion, motion,
                                                              row, row + 4, 0, hold_phase ? 3 : 0, 0, 1);
      } else if (!hold_phase) {
        own_hold = (!s->substate67_stage || s->substate67_stage == BIND) &&
                   completed_registered_motion_call(s, 0, 10, 0) &&
                   bound_attack_pair(s, (const uint16_t[]){0xc5c}, 1);
      } else
        own_hold = hold_phase <= 2   ? first
                   : hold_phase == 3 ? failed
                   : hold_phase == 4 ? (first || failed)
                                     : escaped;
    } else if (own_md2 && s->substate67_stage && word(p + 0x2f4) == 0x6c00u)
      own_hold = gh_r702_md2_bound_hold(motion, 3);

    const int r202=r202_ai_owner(s,p)&&!p[0x2f7]&&
        ((half(p+0x2f4)==0x4c00&&hold_phase<=5&&
          ((s->substate67_stage==BIND&&s->substate67_motion.active)||
           (!hold_phase?gh_actor_motion_bound_r202_grab(motion):
           gh_actor_motion_bound_r202_hold(motion,hold_phase&1u?hold_phase:1))))||
         (s->substate67_stage&&s->substate67_stage!=BIND&&
          (gh_actor_motion_bound_r202_hold(motion,3)||gh_actor_motion_bound_r202_hold(motion,5))));
    /*235E18/236014/23606C keep the same ownC68/C70/C78
     *controller for both original EM4F models. Borrowed PL00 C80/C88/C90
     *is authenticated independently by the player/resource adapters. */
    const int em4f = (gh_r805_em4f_attack_binding(&motion->b) || gh_r301_em0c_grab_resource(&motion->b) ||
                     gh_r506_md2_grab_resource(&motion->b)) &&
                     (registered_stage6_owner(s, p) || gh_r506_md2_grab_resource(&motion->b)) &&
                     registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
                     s->runtime.motion == motion && s->runtime.entry == &enemy->entry &&
                     s->runtime.timers == &enemy->timers && !p[0x2f7] && !p[0x17c3] &&
                     !enemy->timers.held && !enemy->timers.loose && !word(p + 0x6e4) && !word(p + 0x6e8) &&
                     !word(p + 0x6ec) && !word(p + 0x6f0) &&
                     ((half(p + 0x2f4) == 0x4c00 && hold_phase <= 5) ||
                      (s->substate67_stage && half(p + 0x2f4) == 0x6c00 && !hold_phase));
    if ((!own_hold && !em4f && !md2 && !r102_gate_em0a(work, p) && !r103_arena_em0a(&enemy->entry) && !r104 && !r202) ||
        !s->player || !s->player->bytes || s->player->size < 0x55c)
      return stop(s, 0x235db8, GH_ACTOR_MOTION_UNSUPPORTED);
    uint8_t *player=s->player->bytes;
    if(!s->substate67_stage){
        if(p[0x2f6]>5)return stop(s,0x235db8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->substate67_stage=(p[0x2f6]&1u)?SOLID:BIND;
    }
    if(s->substate67_stage==BIND){
        const size_t row=((r104||r202)?0x1a64u:0xc68u)+4u*p[0x2f6];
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
    const int r702_short = gh_stage7_em24_short_binding(&motion->b) && registered_stage6_owner(s, p) &&
                           !enemy->timers.held && !enemy->timers.loose;
    const int canonical_short =
        (r200_em00_short_grab_owner(s, p) || r600_em01_grab_source(s, p) || r702_short ||
         registered_em00_motion_owner(s, p) || registered_exchanged_grab_owner(s, p) ||
         r402_md0_default_grab_owner(s, p)) &&
        (short_continuation ||
         ((r200_em00_short_grab_owner(s, p) || r600_em01_grab_source(s, p) || r702_short ||
           registered_unarmed_em00_choice_owner(s, p) || registered_exchanged_grab_owner(s, p) ||
           r402_md0_default_grab_owner(s, p)) &&
          half(p + 0x2f4) == 0x4d00 && p[0x2f6] <= 1 && !p[0x2f7]));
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
    const int r702_long = gh_r702_plain_binding(&motion->b) && registered_stage6_owner(s, p) &&
                          !enemy->timers.held && !enemy->timers.loose &&
                          !enemy->timers.room_weapon_handle &&
                          gh_enemy_entry_model_is_long_grab_lender(motion->b.model);
    const int r701_long = gh_r701_em16_long_binding(&motion->b) && registered_stage6_owner(s, p) &&
                          registered_own_motion_resource(s) && !enemy->timers.held &&
                          !enemy->timers.loose && !enemy->timers.room_weapon_handle &&
                          !enemy->timers.room_weapon_stage && !word(p + 0x6e4) && !word(p + 0x6e8) &&
                          !word(p + 0x6ec);
    const int registered_em03 =
        (gh_r501_em17_binding(&motion->b) && registered_stage6_owner(s, p) &&
         registered_own_motion_resource(s) && !invalid_registered_motion_witness(s) &&
         gh_enemy_entry_model_is_long_grab_lender(motion->b.model) && !enemy->timers.held &&
         !enemy->timers.loose && !enemy->timers.room_weapon_handle && !enemy->timers.room_weapon_factory &&
         !enemy->timers.room_weapon_stage) ||
        (gh_r506_em13_grab_resource(&motion->b) && registered_own_motion_resource(s) &&
         !invalid_registered_motion_witness(s) && !enemy->timers.held && !enemy->timers.loose &&
         !enemy->timers.room_weapon_handle && !enemy->timers.room_weapon_stage) ||
        r701_long || r702_long || registered_r102_em03_grab_owner(s, p) ||
        registered_canonical_em02_grab_owner(s, p);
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

#include "game_enemy_move_em0f_pair4f.inc"
#include "game_enemy_move_projectiles.inc"

#include "game_enemy_move_devil_retreat.inc"

#include "game_enemy_move_ranged.inc"

/* Both the pincer approach and 242388 turn at pi/16 per local tick.
 * 2A7498 multiplies by the work rate before 2DA038 clamps the turn. */
static gh_actor_motion_status turn_limited_002a7498(gh_enemy202_move *s,uint8_t *p,
    const float from[3],const float to[3],uint32_t limit)
{
    const gh_enemy_entry *entry=&s->enemy->entry;
    float turn;
    uint32_t pc=0;
    const float yaw=number(word(p+0x104)),rate=number(word(p+0x5a8));
    const float work_rate=number(word((const uint8_t *)entry->b.work+0x55c));
    fenv_t env;
    if(!isfinite(yaw)||!isfinite(rate)||!isfinite(work_rate)||
       !isfinite(to[0])||!isfinite(to[2])||!set_round(&env,FE_TOWARDZERO))
        return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
    const float cap=mul(mul(rate,number(limit)),work_rate);
    const gh_player_target_status status=gh_player_target_angle_002da038(s->elf,s->elf_bytes,
        from,to,yaw,cap,&turn,&pc);
    float next=status?0:add(yaw,turn);
    if(fesetenv(&env)||status)return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_id_angle_reference_001f7d48(next,&next))
        return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x104,bits(next));
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status turn_pi16_002a7498(gh_enemy202_move *s,uint8_t *p,
    const float from[3],const float to[3])
{
    return turn_limited_002a7498(s,p,from,to,0x3e490fdbu);
}

int gh_enemy_r201_7c_dagger_sound_request(const gh_actor_model *model, const gh_motion_sound_request *q)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_enemy202_move *s = e ? e->reaction_move : NULL;
  if (!s || !q || s->runtime.entry != e || s->runtime.motion != model->motion_owner ||
      s->pending_ai_pc != 0x242388 || s->substate67_stage != 44 || !s->projectile_factory)
    return 0;
  for (unsigned i = 0; i < 2; i++) {
    const gh_om_r202_dagger_call *shot = &s->dagger[i];
    if (q == &shot->sound)
      return shot->stage == 3 && !shot->complete && shot->source == e &&
             shot->factory == s->projectile_factory && shot->source_handle == e->handle &&
             shot->part == (i ? 16u : 10u) && gh_r201_em08_7c_dagger_source(e, shot->part) &&
             q->model == model && q->actor == &e->object.view && q->bank == 1 && q->program == 0x1e &&
             !q->part && !q->other_actor && !q->argument7 && !q->argument8 && !q->sequence_owner &&
             !q->sequence_record_index && !q->sequence_surface &&
             !memcmp(q->sequence_record, (uint8_t[12]){0}, 12);
  }
  return 0;
}

/* R201 EM08 appearance 14 uses the 7C wait/throw sequence. The timer
 * advances in actor time and the two motion marks have independent latches. */
static gh_actor_motion_status advance_throw_wait_00242388(gh_enemy202_move *s,uint8_t *p)
{
    enum {BIND=40,TURN,SAMPLE,CHECK,MARKS};
    gh_enemy_actor *enemy=s->enemy;
    const gh_enemy_entry *entry=&enemy->entry;
    const int r507_throw = entry->b.work && entry->b.work->room == 0x507 &&
                           entry->request.object_kind == 0x21a && entry->request.dependency_kind == 0x205 &&
                           gh_enemy_stage5_is_cem00_entry(&entry->request, entry->b.work->room) &&
                           half(p + 0x2f4) == 0x7c00 && p[0x2f6] <= 3 && !p[0x2f7] && !p[0x17c3] &&
                           !word(p + 0x6ec) && !word(p + 0x6f0) && half(p + 0x2fe) == 0x21a &&
                           word(p + 0x564) == 0x205 && half(p + 0x640) == entry->request.entry_number &&
                           p[0x1650] == 14 && word(p + 0x1644) == entry->request.flags &&
                           word(p + 0x164c) == entry->request.dependency_flags &&
                           registered_motion(&s->runtime) && registered_own_motion_resource(s) &&
                           gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model);
    if (!r507_throw && (entry->request.object_kind != 0x208 || entry->request.appearance != 14 ||
                        !gh_enemy_stage2_is_cem00_entry(&entry->request, entry->b.work->room)))
      return stop(s, 0x242388, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion *motion=&enemy->motion.motion;
    uint32_t pc=0;
    if(!s->substate67_stage){
        s->substate67_phase=p[0x2f6];
        s->substate67_stage=p[0x2f6]>3?MARKS:(p[0x2f6]&1)?TURN:BIND;
    }
    if(s->substate67_stage==BIND){
        gh_actor_motion_call *call=&s->substate67_motion;
        const int attack=s->substate67_phase==2;
        if(!call->active){
            const size_t row=attack?0x1678:0x1560;
            const gh_object_view *resource=&entry->resource;
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent>resource->size||
               resource->file_extent<row+8||motion->b.resource!=resource->bytes)
                return stop(s,attack?0x242570:0x2423f4,GH_ACTOR_MOTION_BOUNDS);
            if(attack){put(p+0x5f8,1);put(p+0x5fc,1);}
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+row+4),
                0,0,p[0x17c3]?2:0,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(!attack)put(p+0x600,0x43160000u);
        ++p[0x2f6];
        s->substate67_stage=TURN;
    }
    if(s->substate67_stage==TURN){
        float self[3],target[3];
        if(!position(&entry->object.view,self)||!position(s->player,target))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_status status=turn_pi16_002a7498(s,p,self,target);
        if(status)return status;
        put(p+0x16d0,word(p+0x16d0)|0x30000u);
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(p[0x2f6]==3){
            if(ended)p[0x2f6]=0;
            s->substate67_stage=MARKS;
        }else{
            const float timer=number(word(p+0x600)),rate=number(word(p+0x5a8));
            if(timer>0){
                fenv_t env;
                if(!isfinite(rate)||!set_round(&env,FE_TOWARDZERO))return stop(s,0x242490,GH_ACTOR_MOTION_UNSUPPORTED);
                const float next=sub(timer,rate);
                if(fesetenv(&env))return stop(s,0x242490,GH_ACTOR_MOTION_CALLEE);
                put(p+0x600,bits(next));
            }else if(number(word(p+0x618))<400)++p[0x2f6];
            s->substate67_stage=CHECK;
        }
    }
    if(s->substate67_stage==CHECK){
        if(((const uint8_t *)entry->b.work)[0x5b1]==5&&number(word(p+0x618))<400){
            float self[3],target[3];
            if(!position(&entry->object.view,self)||!position(s->player,target))
                return stop(s,0x242508,GH_ACTOR_MOTION_BOUNDS);
            if(fabs((double)target[1]-self[1])<1.5)return stop(s,0x2705d8,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        s->substate67_stage=MARKS;
    }
    if(s->substate67_stage==MARKS){
        const unsigned marks=half(p+0x3ac);
        for(unsigned i=0;i<2;i++){
            uint8_t *latch=p+0x5f8+4*i;
            if (!(marks & (1u << i))) {
              put(latch, 1);
              continue;
            }
            if (!s->projectile_factory && word(latch))
              return stop(s, 0x26aa30, GH_ACTOR_MOTION_UNSUPPORTED);
            gh_om_r202_dagger_call *shot = &s->dagger[i];
            if (word(latch)) {
              if (!gh_r201_em08_7c_dagger_source(entry, i ? 16 : 10))
                return stop(s, 0x26aa30, GH_ACTOR_MOTION_UNSUPPORTED);
              put(latch, 0);
              *shot = (gh_om_r202_dagger_call){.part = i ? 16u : 10u};
            } else if (!shot->part || shot->complete)
              continue;
            if (!s->projectile_factory)
              return stop(s, 0x26aa30, GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_enemy202_move *previous = entry->reaction_move;
            if (previous && previous != s)
              return stop(s, 0x26b240, GH_ACTOR_MOTION_BUSY);
            enemy->entry.reaction_move = s;
            const gh_actor_motion_status rc = gh_om_r202_escort_dagger_0026aa30(
                shot, s->projectile_factory, &enemy->entry, s->player, i ? 16 : 10, motion->b.sound,
                motion->b.sound_context, &pc);
            enemy->entry.reaction_move = previous;
            if (rc)
              return stop(s, pc ? pc : 0x26aa30, rc);
        }
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

#include "game_enemy_move_r103_pincer.inc"
#include "game_enemy_move_r700_em0d.inc"
#include "game_enemy_move_r700_em0d25.inc"

/* Actual23ADB8. R608's authored appearance23 enters68/0;2761B0
 * selects68/4 on a genuine existing actor during fixed-open reentry. */
static gh_actor_motion_status advance_r608_event_0023adb8(gh_enemy202_move*s,uint8_t*p)
{
 enum{BIND=100,SAMPLE,ROTATE,TRANSLATE};gh_enemy_actor*enemy=s->enemy;
 if(!enemy||!gh_enemy214_is_r608_entry(&enemy->entry.request,enemy->b.entry.work->room)||
    half(p+0x2f4)!=0x6800||p[0x2f6]>5||p[0x2f7]||p[0x17c3]>1||
    !registered_motion(&s->runtime)||!gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model))
  return stop(s,0x23adb8,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_actor_motion*m=&enemy->motion.motion;const gh_object_view*r=&enemy->entry.resource;uint32_t pc=0;
 if(r->file_extent<0xbf8||!enemy->b.solids||!enemy->b.canonical_rate)return stop(s,0x23adb8,GH_ACTOR_MOTION_ARGUMENT);
 if(!s->substate67_stage){
  put(p+0x54c,0x40a00000);
  if(gh_collision_solid_set_enabled_001351d8(enemy->b.solids,&enemy->entry.object.view,0,&pc))return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
  p[0x617]=1;put(p+0x16d0,word(p+0x16d0)|0x20000u);
  s->substate67_stage=(p[0x2f6]&1)?SAMPLE:BIND;
 }
 if(s->substate67_stage==BIND){const unsigned phase=p[0x2f6];const size_t row=phase?0xbf0:0xbe8;
  if(phase!=0&&phase!=2&&phase!=4)return stop(s,0x23adb8,GH_ACTOR_MOTION_BUSY);
  if(!phase)p[0x1864]=0;
  gh_actor_motion_call*call=&s->substate67_motion;
  if(!call->active){gh_actor_motion_bindings b=m->b;b.effect=enemy->b.effect;b.context=enemy->b.effect_context;
   gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,m,&b,word(r->bytes+row),word(r->bytes+row+4),phase==4?0x42800000u:0,phase==0?10:phase==2?3:0,p[0x17c3]?2:0,1);
   if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
  }
  gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
  p[0x2f6]++;
  if(!phase){put(p+0x16d0,word(p+0x16d0)&~0x8002u);put_half(p+0x54a,0);}
  s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){const unsigned phase=p[0x2f6];const size_t row=phase==1?0xbe8:0xbf0;
  const gh_actor_motion_invocation*call=&m->original_call;
  if((phase!=1&&phase!=3&&phase!=5)||!call->complete||!call->release_previous||call->model!=m->b.model||
     call->resource!=r->bytes||call->resource_bytes!=r->file_extent||call->motion_offset!=word(r->bytes+row)||
     call->candidate_offset!=word(r->bytes+row+4)||call->flags!=(p[0x17c3]?2u:0u)||call->flags!=m->flags||call->work!=enemy->entry.b.work||
     call->start_frame_bits!=(phase==5?0x42800000u:0)||call->blend_frames!=(phase==1?10u:phase==3?3u:0u)||m->motion.offset!=word(r->bytes+row)||m->sequence_offset!=word(r->bytes+row+4))
   return stop(s,0x23adb8,GH_ACTOR_MOTION_UNSUPPORTED);
  if(phase==1)put(p+0x16d0,word(p+0x16d0)|0x400000u);
  int ended;gh_actor_motion_status status=gh_actor_motion_step_00157c18(m,*enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(status)return stop(s,pc?pc:0x157c18,status);s->substate67_stage=ROTATE;
 }
 if(s->substate67_stage==ROTATE){if(gh_player_root_rotation_0014f9f0(&enemy->entry.object.view,enemy->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);s->substate67_stage=TRANSLATE;}
 if(s->substate67_stage==TRANSLATE){if(gh_player_root_translation_0014f928(&enemy->entry.object.view,enemy->entry.b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
  if(p[0x2f6]==1&&(word(p+0x16d0)&0x20000000u))p[0x2f6]=2;s->substate67_stage=5;
 }
 return advance_state0_tail(s,p);
}

/* R500 native appearance1A/0090: actual246698 phase0/1, including the
 * independent StartAction bit. The alive registered cEm00 is itself a valid
 * 292DC8(radius10) result; that original scan does not exclude its caller. */
static gh_actor_motion_status advance_r500_appearance1a_00246698(gh_enemy202_move *s,uint8_t *p)
{
 enum{BIND=100,DRAW,SAMPLE,ROTATE,TRANSLATE,WAIT,CUE,TAIL,ACTIVE_BIND=120,ACTIVE_SAMPLE,ACTIVE_ROTATE,ACTIVE_TRANSLATE,ACTIVE_BITS};
 gh_enemy_actor *enemy=s->enemy;const gh_enemy_entry *e=enemy?&enemy->entry:NULL;
 gh_actor_motion *m=enemy?&enemy->motion.motion:NULL;uint32_t pc=0;
 if(!e||!gh_enemy_stage5_is_cem00_entry(&e->request,e->b.work->room)||e->request.appearance!=0x1a||
    half(p+0x2f4)!=0x9000||p[0x2f6]>3||p[0x2f7]||p[0x17c3]>1||
    (int16_t)half(p+0x54a)<=0||word(p+0x6ec)||gh_enemy_timers_weapon_kind(&enemy->timers)||
    !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model)||
    m->b.model!=&e->initialize.model.model||m->b.resource!=e->resource.bytes||m->b.resource_bytes!=e->resource.file_extent)
  return stop(s,p[0x2f6]>1?0x246a5c:0x246698,GH_ACTOR_MOTION_UNSUPPORTED);
 if(s->substate67_stage==CUE)return stop(s,0x2744e0,GH_ACTOR_MOTION_UNSUPPORTED);
 /* 246A5C/246B10: the second authored action retains the previous C1
  * (t1=0), then samples it to completion before returning to phase0. */
 if (p[0x2f6] >= 2) {
   if (s->substate67_stage < ACTIVE_BIND || s->substate67_stage > ACTIVE_BITS) {
     s->substate67_stage = p[0x2f6] == 2 ? ACTIVE_BIND : ACTIVE_SAMPLE;
     if (p[0x2f6] == 2)
       s->substate67_motion = (gh_actor_motion_call){0};
   }
   if (s->substate67_stage == ACTIVE_BIND) {
     const size_t row = word(p + 0x564) == 0x20a ? 0xc54 : 0x504;
     p[0x1864] = 0;
     if (e->resource.file_extent < row + 8)
       return stop(s, 0x246acc, GH_ACTOR_MOTION_BOUNDS);
     gh_actor_motion_call *call = &s->substate67_motion;
     if (!call->active) {
       gh_actor_motion_status x = gh_actor_motion_call_open_parameters_002a8578(
           call, m, &m->b, word(e->resource.bytes + row), word(e->resource.bytes + row + 4), 0, 10,
           p[0x17c3] ? 2 : 0, 0);
       if (x)
         return stop(s, call->frontier ? call->frontier : 0x2a8578, x);
     }
     gh_actor_motion_status x = gh_actor_motion_call_step_002a8578(call);
     if (x)
       return stop(s, call->frontier ? call->frontier : 0x2a8578, x);
     put(p + 0x5f0, 1);
     p[0x2f6]++;
     s->substate67_stage = ACTIVE_SAMPLE;
   }
   if (s->substate67_stage == ACTIVE_SAMPLE) {
     e->b.init->enemies[0x540] = 10;
     if (!enemy->b.canonical_rate)
       return stop(s, 0x157c18, GH_ACTOR_MOTION_ARGUMENT);
     int ended = 0;
     gh_actor_motion_status x = gh_actor_motion_step_00157c18(m, *enemy->b.canonical_rate,
                                                              GH_STATIC_BINARY32_REFERENCE, &ended, &pc);
     if (x)
       return stop(s, pc ? pc : 0x157c18, x);
     if (ended)
       p[0x2f6] = 0;
     s->substate67_stage = ACTIVE_ROTATE;
   }
   if (s->substate67_stage == ACTIVE_ROTATE) {
     if (gh_player_root_rotation_0014f9f0(&e->object.view, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
       return stop(s, pc ? pc : 0x14f9f0, GH_ACTOR_MOTION_UNSUPPORTED);
     s->substate67_stage = ACTIVE_TRANSLATE;
   }
   if (s->substate67_stage == ACTIVE_TRANSLATE) {
     if (gh_player_root_translation_0014f928(&e->object.view, e->b.work, GH_STATIC_BINARY32_REFERENCE, &pc))
       return stop(s, pc ? pc : 0x14f928, GH_ACTOR_MOTION_UNSUPPORTED);
     s->substate67_stage = ACTIVE_BITS;
   }
 }
 if (s->substate67_stage == ACTIVE_BITS) {
   /* Keep the original object dependencies honest: bit1 creates/initializes
   * 3B1 and calls1CF160(part10); bit2 invokes its1D0340 release. */
   if ((half(p + 0x3ac) & 1u) && (!word(p + 0x738) || s->projectile_create[0].bound)) {
     gh_om_factory *f = s->projectile_factory;
     gh_om_object *o = NULL;
     if (!f || f->bindings.work != e->b.work)
       return stop(s, 0x30fa98, GH_ACTOR_MOTION_ARGUMENT);
     gh_scene_placement_status x =
         gh_om_factory_create_0030fa98(f, &s->projectile_create[0], 0x3b1, 0xffff, &o);
     if (x)
       return stop(s, f->frontier ? f->frontier : 0x30fa98, GH_ACTOR_MOTION_UNSUPPORTED);
     if (o) {
       put(p + 0x738, o->handle);
       x = gh_om_factory_initialize_runtime_weapon_001c9268(f, o);
       if (x)
         return stop(s, f->frontier ? f->frontier : 0x1c9268, GH_ACTOR_MOTION_UNSUPPORTED);
       x = gh_om_r500_1a_3b1_attach(f, o, &enemy->entry.initialize.model.model, enemy->b.actors,
                                    enemy->b.weapon_scroll, &pc);
       if (x)
         return stop(s, pc ? pc : 0x1cf160, GH_ACTOR_MOTION_UNSUPPORTED);
     }
     s->projectile_create[0] = (gh_om_runtime_create){0};
   }
   if ((half(p + 0x3ac) & 2u) && word(p + 0x738)) {
     void *raw = NULL;
     gh_om_factory *f = s->projectile_factory;
     if (!f || gh_room_object_lookup(f->bindings.pools, word(p + 0x738), GH_ROOM_OBJECT_OM, f, &raw) ||
         !raw)
       return stop(s, 0x1d0340, GH_ACTOR_MOTION_ARGUMENT);
     if (gh_om_r500_1a_3b1_release(raw, 0, &pc))
       return stop(s, pc ? pc : 0x1d0340, GH_ACTOR_MOTION_UNSUPPORTED);
     put(p + 0x738, 0);
   }
   const gh_game_title_player *near = NULL;
   gh_actor_motion_status scan =
       gh_enemy_find_ema2_near_00292dc8(e->b.init, &e->object.view, 10, s->elf, s->elf_bytes, &near, &pc);
   if (scan)
     return stop(s, pc ? pc : 0x292dc8, scan);
   if (!near) {
     if (word(p + 0x738)) {
       void *raw = NULL;
       gh_om_factory *f = s->projectile_factory;
       if (!f || gh_room_object_lookup(f->bindings.pools, word(p + 0x738), GH_ROOM_OBJECT_OM, f, &raw) ||
           !raw || gh_om_r500_1a_3b1_release(raw, 1, &pc))
         return stop(s, pc ? pc : 0x1d0408, GH_ACTOR_MOTION_UNSUPPORTED);
       put(p + 0x738, 0);
     }
     gh_actor_motion_status selected = choose_after_substate_002705d8(s, p);
     if (selected)
       return selected;
   } else if (number(word(p + 0x16c0)) > 0 || (int32_t)word(p + 0x16ec) > 0) {
     gh_actor_motion_status selected = choose_after_substate_002705d8(s, p);
     if (selected)
       return selected;
   }
   s->substate67_stage = 5;
   return advance_state0_tail(s, p);
 }
 if(!s->substate67_stage)s->substate67_stage=p[0x2f6]?SAMPLE:BIND;
 if(s->substate67_stage==BIND){
  const size_t row=word(p+0x564)==0x20a?0xbf8:0x43c;
  static const uint32_t samples[]={0,0x41f00000,0x41700000,0x42340000,0x41200000,0x42200000,0x40a00000,0x41c80000};
  if(!s->substate67_motion.active){
   p[0x1864]=0;
   if(e->resource.file_extent<row+8)return stop(s,0x246724,GH_ACTOR_MOTION_BOUNDS);
   gh_actor_motion_status x=gh_actor_motion_call_open_parameters_002a8578(&s->substate67_motion,m,&m->b,
    word(e->resource.bytes+row),word(e->resource.bytes+row+4),samples[e->request.entry_number&7u],10,p[0x17c3]?2:0,1);
   if(x)return stop(s,s->substate67_motion.frontier?s->substate67_motion.frontier:0x2a8578,x);
  }
  gh_actor_motion_status x=gh_actor_motion_call_step_002a8578(&s->substate67_motion);
  if(x)return stop(s,s->substate67_motion.frontier?s->substate67_motion.frontier:0x2a8578,x);
  put(p+0x5f0,1);s->substate67_stage=DRAW;
 }
 if(s->substate67_stage==DRAW){
  uint32_t raw;if(gh_game_mt_next_0030f348(&e->b.init->random,&raw))return stop(s,0x31d020,GH_ACTOR_MOTION_ARGUMENT);
  const float jitter=number(gh_frame_jitter_bits_0031d020_word(raw));fenv_t env;
  if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x246968,GH_ACTOR_MOTION_CALLEE);
  const float timer=add(mul(jitter,300.0f),150.0f);
  if(fesetenv(&env)||!isfinite(timer))return stop(s,0x246968,GH_ACTOR_MOTION_CALLEE);
  put(p+0x600,bits(timer));p[0x2f6]++;s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){
  if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
  int ended;gh_actor_motion_status x=gh_actor_motion_step_00157c18(m,*enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(x)return stop(s,pc?pc:0x157c18,x);s->substate67_stage=ROTATE;
 }
 if(s->substate67_stage==ROTATE){
  if(gh_player_root_rotation_0014f9f0(&e->object.view,e->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=TRANSLATE;
 }
 if(s->substate67_stage==TRANSLATE){
  if(gh_player_root_translation_0014f928(&e->object.view,e->b.work,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=WAIT;
 }
 if(s->substate67_stage==WAIT){
  if(word(p+0x16d0)&0x20000000u){
   /* The first actual speech remains its original2744E0 frontier. */
   if((half(p+0x3ac)&3u)&&word(p+0x5f0)){
    put(p+0x5f0,0);s->substate67_stage=CUE;
    return stop(s,0x2744e0,GH_ACTOR_MOTION_UNSUPPORTED);
   }
   if(e->b.init->enemies[0x540]){
    uint32_t raw;if(gh_game_mt_next_0030f348(&e->b.init->random,&raw))return stop(s,0x31d020,GH_ACTOR_MOTION_ARGUMENT);
    const float jitter=number(gh_frame_jitter_bits_0031d020_word(raw));fenv_t env;
    if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x246a1c,GH_ACTOR_MOTION_CALLEE);
    const float timer=add(mul(jitter,300.0f),150.0f);if(fesetenv(&env)||!isfinite(timer))return stop(s,0x246a1c,GH_ACTOR_MOTION_CALLEE);
    put(p+0x600,bits(timer));
   }else{
    fenv_t env;if(!set_round(&env,FE_TOWARDZERO))return stop(s,0x246a34,GH_ACTOR_MOTION_CALLEE);
    const float timer=sub(number(word(p+0x600)),number(word(p+0x5a8)));
    if(fesetenv(&env)||!isfinite(timer))return stop(s,0x246a34,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x600,bits(timer));if(timer<=0){e->b.init->enemies[0x540]=10;p[0x2f6]=2;}
   }
  }
  s->substate67_stage=TAIL;
 }
 if(s->substate67_stage==TAIL){
   const gh_game_title_player *near = NULL;
   gh_actor_motion_status scan =
       gh_enemy_find_ema2_near_00292dc8(e->b.init, &e->object.view, 10, s->elf, s->elf_bytes, &near, &pc);
   if (scan)
     return stop(s, pc ? pc : 0x292dc8, scan);
   if (!near && word(p + 0x738)) {
     void *raw = NULL;
     gh_om_factory *f = s->projectile_factory;
     if (!f || gh_room_object_lookup(f->bindings.pools, word(p + 0x738), GH_ROOM_OBJECT_OM, f, &raw) ||
         !raw || gh_om_r500_1a_3b1_release(raw, 1, &pc))
       return stop(s, pc ? pc : 0x1d0408, GH_ACTOR_MOTION_UNSUPPORTED);
     put(p + 0x738, 0);
   }
   if (!near || number(word(p + 0x16c0)) > 0 || (int32_t)word(p + 0x16ec) > 0) {
     gh_actor_motion_status selected = choose_after_substate_002705d8(s, p);
     if (selected)
       return selected;
   }
  s->substate67_stage=5;
 }
 return advance_state0_tail(s,p);
}

#include "game_enemy_move_em56_hold.inc"
#include "game_actor_motion_em42_hold.h"
#include "game_enemy_move_r702_far59.inc"
#include "game_enemy_move_r200_em1a_hold58.inc"
#include "game_enemy_move_em42_hold.inc"
#include "game_enemy_move_r704_hold5e.inc"
#include "game_enemy_move_r203.inc"
#include "game_enemy_move_r603_attack.inc"
#include "game_enemy_move_r203_shield_guard.inc"
#include "game_enemy_move_r203_shield48.inc"
#include "game_enemy_move_r202.inc"
#include "game_enemy_move_r401_wait.inc"
#include "game_enemy_move_r804_side4a.inc"
#include "game_enemy_move_r804_entry.inc"
#include "game_enemy_move_r506_entry.inc"
#include "game_enemy_move_r601_shield93.inc"
#include "game_enemy_move_r805_arrival.inc"
#include "game_enemy_move_mixed_app35.inc"

#include "game_enemy_move_r202_escort_0c.inc"
#include "game_enemy_move_r202_escort_2b.inc"
#include "game_enemy_move_r202_escort_0d.inc"
#include "game_enemy_move_r202_escort_11.inc"
#include "game_enemy_move_r202_escort_29.inc"

#include "game_enemy_move_em26_32.inc"
#include "game_enemy_move_r704_30.inc"
#include "game_enemy_move_r704_split.inc"
#include "game_enemy_move_r704_float.inc"
#include "game_enemy_move_r704_return9f.inc"

static gh_actor_motion_status direct_damage_0028fb88(gh_enemy202_move *,uint8_t *,unsigned,int);
#include "game_enemy_move_r804_hold54.inc"
#include "game_enemy_move_r700_hold53.inc"
#include "game_enemy_move_r804_hold56.inc"

#include "game_enemy_move_r302_signal8f.inc"

#include "game_enemy_move_r603_pair3e.inc"
#include "game_enemy_move_r603_pair3d.inc"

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
    if(s->pending_ai_pc==0x241eb0)return advance_partner_00241eb0(s,p);
    if(s->pending_ai_pc==0x242388)return advance_throw_wait_00242388(s,p);
    if(s->pending_ai_pc==0x244cf8)return advance_r701_em26_17(s,p);
    if(s->pending_ai_pc==0x2426a0)return advance_r103_boss_idle_002426a0(s,p);
    if(s->pending_ai_pc==0x246698)return advance_r500_appearance1a_00246698(s,p);
    if(s->pending_ai_pc==0x2276b0)return advance_r700_em0d25_002276b0(s,p);
    if(s->pending_ai_pc==0x227bb0)return advance_r700_em0d_wait_00227bb0(s,p);
    if(s->pending_ai_pc==0x247050)return advance_r601_shield93_00247050(s,p);
    if(s->pending_ai_pc==0x247218)return advance_r805_arrival_00247218(s,p);
    if(s->pending_ai_pc==0x247320)return advance_mixed_app35_00247320(s,p);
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
    if(s->pending_ai_pc==0x229268)return advance_em08_guard_00229268(s,p);
    if(s->pending_ai_pc==0x2284c8)return advance_em08_rush_002284c8(s,p);
    if(s->pending_ai_pc==0x2289b8)return advance_escort_002289b8(s,p);
    if(s->pending_ai_pc==0x216078)return advance_escort_00216078(s,p);
    if(s->pending_ai_pc==0x216760)return advance_escort_00216760(s,p);
    if(s->pending_ai_pc==0x2282b8)return advance_escort_002282b8(s,p);
    if(s->pending_ai_pc==0x217560)return advance_escort_00217560(s,p);
    if(s->pending_ai_pc==0x218c48)return advance_substate13_00218c48(s,p);
    if(s->pending_ai_pc==0x23f970)return advance_ground_pickup_0023f970(s,p);
    if(s->pending_ai_pc==0x21a218&&r102_route_runner(s->enemy->b.entry.work,p))
        return advance_r102_route_wait(s,p,0);
    if(s->pending_ai_pc==0x214298)return advance_substate8_00214298(s,p);
    if(s->pending_ai_pc==0x2147d0)return advance_substate9_002147d0(s,p);
    if(s->pending_ai_pc==0x215d40)return advance_em03_approach_00215d40(s,p);
    if(s->pending_ai_pc==0x224a28)return advance_r203_windup_00224a28(s,p);
    if(s->pending_ai_pc==0x214de0)return advance_rear_evade_00214de0(s,p);
    if(s->pending_ai_pc==0x23a950)return advance_em0a_substate66_0023a950(s,p);
    if(s->pending_ai_pc==0x23adb8)return advance_r608_event_0023adb8(s,p);
    if(s->pending_ai_pc==0x23fa88)return advance_jump74_0023fa88(s,p);
    if(s->pending_ai_pc==0x2412a8)return advance_r202_entry_002412a8(s,p);
    if(s->pending_ai_pc==0x2461f0)return advance_r806_phase8d_002461f0(s,p);
    if(s->pending_ai_pc==0x2477f0)return advance_r401_wait_002477f0(s,p);
    if(s->pending_ai_pc==0x247588)return advance_r506_entry_00247588(s,p);
    if(s->pending_ai_pc==0x247708)return advance_r804_entry_00247708(s,p);
    if(s->pending_ai_pc==0x241908)return advance_r403_shield_wait_00241908(s,p);
    if(s->pending_ai_pc==0x241500)return advance_r203_arrival_wait_00241500(s,p);
    if(s->pending_ai_pc==0x23afd8)return advance_substate69_0023afd8(s,p);
    if(s->pending_ai_pc==0x23d7d0)return advance_boss_deflect_0023d7d0(s,p);
    if(s->enemy&&s->runtime.entry->b.work->room==0x801&&s->runtime.entry->request.object_kind==0x26a){
        if(s->pending_ai_pc==0x249ab0)return advance_r801_a2_00249ab0(s,p);
        if(s->pending_ai_pc==0x24ae50)return advance_r801_a9_0024ae50(s,p);
        if(s->pending_ai_pc==0x24b660)return advance_r801_ac_0024b660(s,p);
        if(s->pending_ai_pc==0x24a768)return advance_r801_a6_0024a768(s,p);
        if(s->pending_ai_pc==0x24abc0)return advance_r801_a8_0024abc0(s,p);
        if(s->pending_ai_pc==0x249ef8)return advance_r801_a3_00249ef8(s,p);
        if(s->pending_ai_pc==0x24a0b0)return advance_r801_a4_0024a0b0(s,p);
        if(s->pending_ai_pc==0x24a518)return advance_r801_a5_0024a518(s,p);
        if(s->pending_ai_pc==0x24b218||s->pending_ai_pc==0x24b3d0)return advance_r801_aaab(s,p);
    }
    if(s->pending_ai_pc==0x249960&&s->enemy&&s->runtime.entry->b.work->room==0x801&&s->runtime.entry->request.object_kind==0x26a)
        return advance_r801_a1_00249960(s,p);
    if((s->pending_ai_pc==0x23b968||s->pending_ai_pc==0x23c620)&&s->enemy&&s->runtime.entry->b.work->room==0x801&&s->runtime.entry->request.object_kind==0x26a)
        return advance_r801_wait_0023b968(s,p);
    if(s->pending_ai_pc==0x23b968||s->pending_ai_pc==0x23c620)
        return advance_substate6b_or_6c(s,p);
    if(s->pending_ai_pc==0x23e6b0)return advance_wave_counter_0023e6b0(s,p);
    if(s->pending_ai_pc==0x233738||(s->pending_ai_pc==0x21fd50&&
       r101_em03_stamp13(s->enemy->b.entry.work->room,p)))
        return advance_armed_attack(s,p);
    if(s->pending_ai_pc==0x22b790||s->pending_ai_pc==0x22b9e0)return advance_r603_attack(s,p);
    if(s->pending_ai_pc==0x225e30)return advance_r203_far_attack_00225e30(s,p);
    if(s->pending_ai_pc==0x22fae0)return advance_boss_paired_attack_0022fae0(s,p);
    if(s->pending_ai_pc==0x21fd50){
      /* 21FE5C reads the right-hand attachment even on native MD0.
         * Native 26AB20 ownership lives in timers, not a raw EE pointer. */
      if (gh_r607_3b7_resource(&s->runtime.motion->b))return advance_armed_attack(s,p);
      if (gh_r301_cannon_armed_resource(&s->runtime.motion->b))
        return advance_armed_attack(s,p);
      if (gh_enemy_r204_3b7_group_model(s->runtime.motion->b.model))
        return advance_armed_attack(s, p);
      if (r702_armed_owner(s, p))
        return advance_armed_attack(s, p);
      if (gh_r501_deck_native_binding(&s->runtime.motion->b) &&
          gh_enemy_timers_weapon_kind(s->runtime.timers) == 0x368 && registered_em02_equipped_owner(s, p))
        return advance_armed_attack(s, p);
      if (r100_armed_em02(s->enemy, p) || (word(p + 0x564) == 0x202 && s->enemy->timers.held))
        return advance_armed_attack(s, p);
      if ((r102_armed_em00(s->enemy, p) || r102_armed_em27(s->enemy, p)) &&
          gh_enemy_timers_room_weapon(&s->enemy->timers))
        return advance_r102_armed16_0021fd50(s, p);
      if (word(p + 0x564) == 0x227 &&
          (s->enemy->timers.room_weapon_factory || s->enemy->timers.room_weapon_handle ||
           s->enemy->timers.room_weapon_stage))
        return stop(s, 0x21fd50, GH_ACTOR_MOTION_UNSUPPORTED);
      return advance_unarmed16_0021fd50(s, p);
    }
    if(s->pending_ai_pc==0x22bd10)return advance_r700_native39_0022bd10(s,p);
    if(s->pending_ai_pc==0x22c1a8)return advance_r700_native3a_0022c1a8(s,p);
    if(s->pending_ai_pc==0x2457d0)return advance_r700_native_buff_002457d0(s,p);
    if(s->pending_ai_pc==0x245a18)return advance_r703_split_00245a18(s,p);
    if(s->pending_ai_pc==0x229d08)return advance_r704_30_00229d08(s,p);
    if(s->pending_ai_pc==0x247b18)return advance_r704_split_00247b18(s,p);
    if(s->pending_ai_pc==0x248d00)return advance_r704_retreat9e_00248d00(s,p);
    if(s->pending_ai_pc==0x22a3f8)return advance_em26_32_0022a3f8(s,p);
    if(s->pending_ai_pc==0x22a258)return advance_r704_throw31_0022a258(s,p);
    if(s->pending_ai_pc==0x248fe0)return advance_r704_return9f_00248fe0(s,p);
    if(s->pending_ai_pc==0x248058)return advance_r704_float_00248058(s,p);
    if(s->pending_ai_pc==0x223470)return advance_formation_em02_00223470(s,p);
    if(s->pending_ai_pc==0x230f20)return advance_formation_00230f20(s,p);
    if(s->pending_ai_pc==0x2311a8)return advance_formation_partner_002311a8(s,p);
    if(s->pending_ai_pc==0x231300)return advance_r203_shield_guard_00231300(s,p);
    if(s->pending_ai_pc==0x233dd8)return advance_r203_shield48_00233dd8(s,p);
    if(s->pending_ai_pc==0x22ace0)return advance_em0f_substate34_0022ace0(s,p);
    if(s->pending_ai_pc==0x22b358)return advance_em0f_substate36_0022b358(s,p);
    if(s->pending_ai_pc==0x239b88)return advance_em0f_substate63_00239b88(s,p);
    if(s->pending_ai_pc==0x2349f8)return advance_r804_side4a_002349f8(s,p);
    if(s->pending_ai_pc==0x234d30)return advance_substate4b_00234d30(s,p);
    if(s->pending_ai_pc==0x235db8)return advance_grab_substate4c_00235db8(s,p);
    if(s->pending_ai_pc==0x236190)return advance_em00_substate4d_00236190(s,p);
    if(s->pending_ai_pc==0x2373b0)return advance_r804_hold54_002373b0(s,p);
    if(s->pending_ai_pc==0x237078)return advance_r700_hold53_00237078(s,p);
    if(s->pending_ai_pc==0x237ab0)return advance_r804_hold56_00237ab0(s,p);
    if(s->pending_ai_pc==0x23a010)return advance_r700_em0f64_0023a010(s,p);
    if(s->pending_ai_pc==0x2367c0)return advance_em0f_hold_002367c0(s,p);
    if(s->pending_ai_pc==0x2363e8)return advance_substate4e_002363e8(s,p);
    if(s->pending_ai_pc==0x224090)return advance_charge_00224090(s,p);
    if(s->pending_ai_pc==0x22d938)return advance_r603_pair3d_0022d938(s,p);
    if(s->pending_ai_pc==0x22dff0)return advance_r603_pair3e_0022dff0(s,p);
    if(s->pending_ai_pc==0x2269f0)return advance_ranged_002269f0(s,p);
    if(s->pending_ai_pc==0x226450||s->pending_ai_pc==0x2266f0)return advance_em50_21_22(s,p);
    if(s->pending_ai_pc==0x2383d0)return advance_em56_hold_002383d0(s,p);
    if(s->pending_ai_pc==0x237f98)return advance_r200_em1a_hold58_00237f98(s,p);
    if(s->pending_ai_pc==0x2380d0)return advance_r702_far59_002380d0(s,p);
    if(s->pending_ai_pc==0x238f10)return advance_r704_hold5e_00238f10(s,p);
    if(s->pending_ai_pc==0x2387b8)return advance_em42_hold_002387b8(s,p);
    if(s->pending_ai_pc==0x236ed0)return advance_boss_throw_00236ed0(s,p);
    if(s->pending_ai_pc==0x237e90)return advance_r203_shield_catch_00237e90(s,p);
    if(s->pending_ai_pc==0x2236e8)return advance_em0a_slide_002236e8(s,p);
    if(s->pending_ai_pc==0x2464e0)return advance_r302_signal8f_002464e0(s,p);
    if(s->pending_ai_pc==0x21a538||s->pending_ai_pc==0x231ac0||s->pending_ai_pc==0x232500)
        return advance_attack_0021a538(s,p);
    return stop(s,s->pending_ai_pc,GH_ACTOR_MOTION_UNSUPPORTED);
}


#include "game_enemy_move_r302_square.inc"
#include "game_enemy_move_reaction.inc"

#include "game_actor_motion_r203_partner_air.h"
#include "game_enemy_move_knockdown.inc"

static int r700_native19_owner(const gh_enemy202_move *,const uint8_t *);
static gh_actor_motion_status advance_r700_native19_0025b158(gh_enemy202_move *,uint8_t *);
#include "game_enemy_move_recoil.inc"

#include "game_enemy_move_r205_em1a_shield_square.inc"
#include "game_enemy_move_death.inc"
#include "game_enemy_move_r700_native19.inc"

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
    /* 271D5C is synchronous. Publish its exact Take19 producer only for
     * this invocation; a prepared voice captures its own resource epoch. */
    gh_enemy_entry *entry = s->runtime.entry;
    const int later_critical =
        request && !request->bank && entry &&
        ((request->program == 1 && s->damage.phase == 17) ||
         (request->program == 0x121 && s->damage.phase == 62 && gh_late_take_profile(motion->b.model) &&
          gh_late_take_profile(motion->b.model)->dependency == 0x276)) &&
        s->damage.reacted &&
        (s->damage.effect == 0x19 ||
         (s->damage.effect == 0x2a && entry->b.work && entry->b.work->room == 0x702 &&
          gh_r702_plain_binding(&motion->b) && gh_enemy_late_boss_19_retained(s->enemy, s->player))) &&
        entry->b.work &&
        (entry->b.work->room == 0x702 || entry->b.work->room == 0x703 ||
         (entry->b.work->room == 0x700 &&
          (gh_r700_em0d25_owner(&motion->b) || gh_r700_em26_take19_resource(&motion->b) ||
           gh_r700_em24_recovery_binding(&motion->b) ||
           (gh_late_take_profile(motion->b.model) &&
            gh_late_take_profile(motion->b.model)->dependency == 0x276))));
    /* R102 reaches the same original271D5C/271DF4 calls after its paid
     * rank-amplified Take19. Publish only this synchronous producer; the
     * voice captures the registered resource epoch before the pointer resets. */
    const int r102_critical = request && !request->bank && entry && entry->b.work &&
                              entry->b.work->room == 0x102 && s->stage == 2 && s->damage.reacted &&
                              (s->damage.effect == 0x19 || !s->damage.effect) &&
                              ((request->program == 1 && s->damage.phase == 17) ||
                               (request->program == 0x121 && s->damage.phase == 62)) &&
                              s->enemy && &s->enemy->entry == entry && s->runtime.motion == motion &&
                              request->model == motion->b.model && request->actor == &entry->object.view &&
                              ((s->damage.effect == 0x19 && gh_enemy_r102_em00_combo19_recoil(s->enemy, s->player)) ||
                               (!s->damage.effect && gh_enemy_r102_md4_square_critical(s->enemy, s->player)));
    const int r103_forward45_critical =
        request && !request->bank && entry && s->enemy && s->runtime.entry == &s->enemy->entry &&
        s->runtime.motion == motion && s->stage == 2 && s->damage.reacted && !s->damage.effect &&
        ((request->program == 1 && s->damage.phase == 17) ||
         (request->program == 0x121 && s->damage.phase == 62)) &&
        request->model == motion->b.model && request->actor == &entry->object.view &&
        gh_enemy_r103_md2_forward45_square_critical(s->enemy, s->player);
    const int r200_critical = request && !request->bank && entry && s->enemy && s->stage == 2 &&
                              s->runtime.entry == &s->enemy->entry &&
                              s->runtime.motion == &s->enemy->motion.motion && s->damage.reacted &&
                              !s->damage.effect && s->player == s->enemy->r200_square.source &&
                              ((request->program == 1 && s->damage.phase == 17) ||
                               (request->program == 0x121 && s->damage.phase == 62)) &&
                              request->model == motion->b.model && request->actor == &entry->object.view &&
                              (gh_r200_em1a_amplified_square_receipt(&motion->b)||gh_r205_carrier_amplified_receipt(&motion->b));
    const int r204_critical = request && !request->bank && entry && s->enemy && s->stage == 2 &&
                              s->runtime.entry == &s->enemy->entry &&
                              s->runtime.motion == &s->enemy->motion.motion && s->damage.reacted &&
                              !s->damage.effect &&
                              ((request->program == 1 && s->damage.phase == 17) ||
                               (request->program == 0x121 && s->damage.phase == 62)) &&
                              request->model == motion->b.model && request->actor == &entry->object.view &&
                              gh_enemy_r204_3b7_square_critical(s->enemy, s->player);
    const int r204_rest_sound =
        request && entry && s->enemy && s->stage == 2 && request == &s->hit_sound &&
        s->runtime.entry == &s->enemy->entry && s->runtime.motion == &s->enemy->motion.motion &&
        request->model == motion->b.model && request->actor == &entry->object.view && request->bank > 0 &&
        request->program == 0x2a && word(entry->object.view.bytes + 0x17c4) == (uint16_t)request->bank &&
        half(entry->object.view.bytes + 0x17c8) == 0x2a &&
        (entry->request.dependency_kind == 0x20a || entry->request.dependency_kind == 0x20c) &&
        gh_enemy_r204_rest_square_death_take(s->enemy, s->player);
    const int street_hit = request && entry && entry->b.work && entry->b.work->room == 0x300 && s->enemy &&
                           s->stage == 2 && s->damage.phase == 11 && request == &s->hit_sound &&
                           entry == &s->enemy->entry && request->bank == 1 && request->program == 0x2a &&
                           entry->request.entry_number == 1 && entry->request.dependency_kind == 0x245;
    const int critical = street_hit || later_critical || r102_critical || r103_forward45_critical ||
                         r200_critical || r204_critical || r204_rest_sound;
    const gh_enemy202_move *previous = entry ? entry->reaction_move : NULL;
    if (critical && previous && previous != s)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_BUSY);
    if (critical)
      entry->reaction_move = s;
    gh_actor_motion_status status=motion->b.sound(motion->b.sound_context,request,&handle,&pc);
    if(critical)entry->reaction_move=previous;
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
    if(half(p+0x2fe)==0x252&&!registered_r302_em52_owner(rt)&&
       !(registered_motion(rt)&&gh_r302_reinforcement_resource(&rt->motion->b)))
        return stop(s,0x208be0,GH_ACTOR_MOTION_UNSUPPORTED);
    if(half(p+0x2fe)==0x278&&!registered_r303_em78_owner(rt)&&!registered_r303_partner_owner(rt))
        return stop(s,0x208be0,GH_ACTOR_MOTION_UNSUPPORTED);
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
            /* The original pressure sounds can start synchronously inside Take.
             * Publish this invocation for the callbacks, including a retry. */
            const int boss = enemy && enemy->entry.request.dependency_kind == 0x276 &&
                             enemy->entry.b.work && enemy->entry.b.work->room == 0x700;
            const gh_enemy202_move *previous = boss ? enemy->entry.reaction_move : NULL;
            if (previous && previous != s)
              return stop(s, 0x20a178, GH_ACTOR_MOTION_BUSY);
            if (boss)
              enemy->entry.reaction_move = s;
            gh_actor_motion_status status=enemy?
                gh_enemy202_hit_0020a178(&s->damage,enemy,player,rank,&pc):
                gh_enemy_devil_hit_0020a178(&s->damage,rt->entry,rt->hitareas,rt->bindings->actors,player,rank,&pc);
            if (boss)
              enemy->entry.reaction_move = previous;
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
    /* 260054 can select any of the three EM20 models. The registered
     * transform verifies both the chosen MD/TM3 pair and its source. */
    const unsigned requested = rt->entry->request.dependency_kind;
    if ((requested == 0x221 || requested == 0x222)
            ? (dependency != requested || !gh_enemy_entry_has_registered_transform_resource(rt->entry))
            : dependency != 0x220)
      return GH_ACTOR_MOTION_ARGUMENT;
    return enemy_move(s,NULL,rt,player,elf,elf_bytes);
}

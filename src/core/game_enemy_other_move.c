#include "game_enemy_other_move.h"
#include "game_effect_shield_wait.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_actor_motion_r203_shield48.h"
#include "game_om382.h"
#include "registered_em27_room363.h"
#include "game_model_texture_scroll.h"
#include "game_event_player_reset.h"
#include "game_actor_matrix.h"
#include "game_actor_inverse.h"
#include "game_scene_at_geometry.h"
#include "game_enemy_timers.h"
#include "game_hitarea_frame.h"
#include "game_player_root_delta.h"
#include "frame_state.h"
#include "id_layout_rotation.h"
#include <fenv.h>
#include <math.h>
#include <string.h>

static uint32_t word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static uint16_t half(const void *p){uint16_t n;memcpy(&n,p,2);return n;}
static float scalar(const void *p){float n;memcpy(&n,p,4);return n;}
static void put(void *p,uint32_t n){memcpy(p,&n,4);}
static void put_float(void *p,float n){memcpy(p,&n,4);}
static void put_half(void *p,uint16_t n){memcpy(p,&n,2);}
static float add(float a,float b){volatile float n=a+b;return n;}
static float sub(float a,float b){volatile float n=a-b;return n;}
static float mul(float a,float b){volatile float n=a*b;return n;}

static int begin(fenv_t *env)
{
    if(feholdexcept(env))return 0;
    if(!fesetround(FE_TOWARDZERO))return 1;
    (void)fesetenv(env);
    return 0;
}

static gh_actor_motion_status stop(gh_enemy_other_move *s,uint32_t frontier,
    gh_actor_motion_status status)
{
    s->frontier=frontier;
    return status;
}

static gh_actor_motion_status finished(gh_enemy_other_move *s)
{
    s->original_returned=1;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_other_move_bind_death(gh_enemy_other_move *s,
    const gh_room_state *room,gh_core_save_view save,gh_enemy2a2_release release,void *context)
{
    if(!s||!room||!release||(s->death_room&&(s->death_room!=room||
       s->death_save.bytes!=save.bytes||s->death_save.size!=save.size||
       s->death_release!=release||s->death_context!=context)))return GH_ACTOR_MOTION_ARGUMENT;
    s->death_room=room;s->death_save=save;s->death_release=release;s->death_context=context;
    return GH_ACTOR_MOTION_OK;
}

/* 28FB08 -> 2BEFE8. A missing placement returns zero without changing a row. */
static gh_actor_motion_status heavy_mark_room(gh_enemy_other_move *s,const gh_enemy2a2_init *prefix)
{
    const unsigned stamp=half(prefix->root->bytes+0x640);
    if(stamp==0xff)return GH_ACTOR_MOTION_OK;
    const gh_room_state *room=s->death_room;
    if(!room||!room->record||room->record->room!=prefix->bindings.work->room||
       !room->active||room->size<12||room->active[8]>64||
       room->active[8]>(room->size-12)/24)return stop(s,0x2befe8,GH_ACTOR_MOTION_UNSUPPORTED);
    for(unsigned i=0;i<room->active[8];i++){
        uint8_t *row=room->active+12+24*i;
        if(row[0x13]==stamp){row[0x14]=1;break;}
    }
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_other_move_bind_targets(gh_enemy_other_move *s,
    const gh_player_target_bindings *bindings)
{
    if(!s||!bindings||!bindings->pools||!bindings->elf||
       !bindings->resolve||(s->target_bindings&&s->target_bindings!=bindings))
        return GH_ACTOR_MOTION_ARGUMENT;
    s->target_bindings=bindings;
    return GH_ACTOR_MOTION_OK;
}

static int point(const gh_title_player_view *view,float xyz[3])
{
    if(!view->bytes||!view->alias_f0||(uintptr_t)view->alias_f0<(uintptr_t)view->bytes)return 0;
    uintptr_t off=(uintptr_t)view->alias_f0-(uintptr_t)view->bytes;
    if(off>view->size||12>view->size-off)return 0;
    memcpy(xyz,view->alias_f0,12);
    return isfinite(xyz[0])&&isfinite(xyz[1])&&isfinite(xyz[2]);
}

static gh_actor_motion_status mode1_candidate(gh_enemy_other_move *s,
    const gh_title_player_view *root,const float origin[3],const float target[3],
    float maximum_range,float maximum_height,float factor,float *angle,int *accepted)
{
    *accepted=0;
    fenv_t env;
    if(!begin(&env))return stop(s,0x291010,GH_ACTOR_MOTION_CALLEE);
    const float x=sub(origin[0],target[0]),z=sub(origin[2],target[2]);
    const float distance=add(mul(x,x),mul(z,z));
    const float height=fabsf(sub(origin[1],target[1]));
    const float limit=mul(*angle,factor);
    if(fesetenv(&env)||!isfinite(distance)||!isfinite(height))
        return stop(s,0x291010,GH_ACTOR_MOTION_UNSUPPORTED);
    if(distance>maximum_range||height>maximum_height)return GH_ACTOR_MOTION_OK;
    float turn;
    uint32_t pc=0;
    const gh_player_target_bindings *b=s->target_bindings;
    if(gh_player_target_angle_002da038(b->elf,b->elf_bytes,origin,target,
        scalar(root->bytes+0x104),3.14159274f,&turn,&pc))
        return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
    if(fabsf(turn)>limit)return GH_ACTOR_MOTION_OK;
    *angle=fabsf(turn);
    *accepted=1;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status mode1_lookup_00291010(gh_enemy_other_move *s,
    const gh_enemy2a2_virtual_init *owner,int *found)
{
    const gh_player_target_bindings *b=s->target_bindings;
    const gh_title_player_view *root=owner->prefix.root;
    const gh_game_init_state *manager=owner->pose.bindings.init;
    if(!b||b->pools!=owner->prefix.bindings.pools||b->player!=s->player||!manager)
        return stop(s,0x291010,GH_ACTOR_MOTION_UNSUPPORTED);
    *found=0;
    float origin[3],angle=3.14159274f;
    if(!point(root,origin))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_BOUNDS);
    unsigned cursor=UINT8_MAX;
    if(manager->enemy_top){
        for(unsigned i=0;i<64;i++)if(manager->enemy_top==manager->enemies+i*20){cursor=i;break;}
        if(cursor==UINT8_MAX)return stop(s,0x291010,GH_ACTOR_MOTION_BUSY);
    }
    uint64_t visited=0;
    while(cursor!=UINT8_MAX){
        if(cursor>=64||(visited&(UINT64_C(1)<<cursor)))return stop(s,0x291010,GH_ACTOR_MOTION_BUSY);
        visited|=UINT64_C(1)<<cursor;
        const gh_game_title_player *object=manager->enemy_actors[cursor];
        if(!object||!object->view.bytes||object->view.size<0x618||manager->enemies[cursor*20+16]!=1)
            return stop(s,0x291010,GH_ACTOR_MOTION_BUSY);
        cursor=manager->enemy_next[cursor];
        const gh_title_player_view *view=&object->view;
        uint8_t *p=view->bytes;
        const unsigned kind=half(p+0x2fe);
        if(kind<0x200||kind>=0x280||p[0x617])continue;
        const int root_only=gh_enemy_target_is_3031(view);
        if(!root_only && (view->original_vtable214!=0x4479c8||view->size<0x168c))
            return stop(s,0x29117c,GH_ACTOR_MOTION_UNSUPPORTED);
        if((int16_t)half(p+0x54a)<1&&(root_only||!(half(p+0x3ac)&4u)))continue;
        unsigned dep=word(p+0x564);
        float target[3];
        gh_player_target_status point_status=gh_enemy_target_position_bound(NULL,view,target);
        if(point_status)return stop(s,0x275978,point_status==GH_PLAYER_TARGET_UNSUPPORTED?
            GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_BOUNDS);
        int accepted;
        int special_height=p[0x2f4]==1||(p[0x2f4]==2&&p[0x2f5]!=2);
        float range=dep==0x260?196:100;
        gh_actor_motion_status status=mode1_candidate(s,root,origin,target,range,
            special_height?INFINITY:1.5f,1,&angle,&accepted);
        if(status)return status;
        if(accepted)*found=1;
    }
    const gh_room_vector *registry;
    if(gh_room_registry_view(b->pools,0x754c58,&registry)||registry->count>registry->capacity||
       (registry->count&&!registry->allocation.pointer))return stop(s,0x291510,GH_ACTOR_MOTION_BUSY);
    for(unsigned i=0;i<registry->count;i++){
        uint32_t handle=word((const uint8_t*)registry->allocation.pointer+i*4),pc=0;
        gh_title_player_view view={0};
        if(b->resolve(b->context,handle,&view,&pc))
            return stop(s,pc?pc:0x291510,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!view.bytes||view.size<0x300)return stop(s,0x291510,GH_ACTOR_MOTION_BOUNDS);
        const uint8_t *p=view.bytes;
        unsigned id=half(p+0x2fe);
        if((word(p+0x250)&0x80008000u)||id<0x300||id>=0x500)continue;
        if(view.size<0x5bc)return stop(s,0x1b79e0,GH_ACTOR_MOTION_BOUNDS);
        uint32_t object_flags=word(p+0x5b0),target_flags=word(p+0x5b8);
        if((object_flags&4u)||!(target_flags&0x1000u)||!gh_player_target_object_eligible_001b79e0(&view))continue;
        /* Original2915AC calls the object's position virtual, shared by
         * registered scroll meshes and OMS objects. The existing getter
         * validates both2A93A8 and2A9458 from the original ELF. */
        float target[3];const gh_player_target object_target={.handle=handle,.view=view};
        const gh_player_target_status position_status=gh_player_throw_target_position(b,&object_target,target,&pc);
        if(position_status)return stop(s,pc?pc:0x2915ac,
            position_status==GH_PLAYER_TARGET_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_BOUNDS);
        const int wide=(target_flags&0x400u)!=0;
        int accepted;
        gh_actor_motion_status status=mode1_candidate(s,root,origin,target,wide?400:100,
            wide?1.5f:1,wide?1.25f:1,&angle,&accepted);
        if(status)return status;
        if(accepted)*found=1;
    }
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_other_move_bind_2a2_services(gh_enemy_other_move *s,
    const gh_object_opacity_environment *opacity,gh_motion_effect_consumer effect,void *effect_context,
    gh_motion_sound_consumer sound,void *sound_context)
{
    if(!s||!opacity||!opacity->init||
       (s->opacity&&(s->opacity!=opacity||s->effect!=effect||s->effect_context!=effect_context||
                    s->sound!=sound||s->sound_context!=sound_context)))return GH_ACTOR_MOTION_ARGUMENT;
    s->opacity=opacity;
    s->effect=effect;s->effect_context=effect_context;
    s->sound=sound;s->sound_context=sound_context;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_other_move_bind_2a2_offer(gh_enemy_other_move *s,
    gh_enemy2a2_offer_item offer_item,const gh_om_factory *factory,uint32_t handle)
{
    if(!s||!offer_item||!factory||!handle||
       (s->offer_item&&(s->offer_item!=offer_item||s->offer_factory!=factory||s->actor_handle!=handle)))
        return GH_ACTOR_MOTION_ARGUMENT;
    s->offer_item=offer_item;
    s->offer_factory=factory;
    s->actor_handle=handle;
    return GH_ACTOR_MOTION_OK;
}

enum { HEAVY_TIMER_CONVERT=28, HEAVY_TIMER_SOUND, HEAVY_TIMER_DRAW };
enum { HEAVY_LEAVE_BIND=46, HEAVY_LEAVE_STEP, HEAVY_LEAVE_HOME, HEAVY_LEAVE_ROOT };
enum { HEAVY_HOME_ROUTE=51, HEAVY_HOME_SELECT, HEAVY_HOME_BIND, HEAVY_HOME_CUE,
       HEAVY_HOME_TURN, HEAVY_HOME_STEP, HEAVY_HOME_DRAW, HEAVY_HOME_WORLD,
       HEAVY_HOME_SPECIAL_WORLD, HEAVY_HOME_ARRIVAL };

enum { HEAVY_REACTION_SOLID=32, HEAVY_REACTION_SELECT, HEAVY_REACTION_BEGIN,
       HEAVY_REACTION_SOUND, HEAVY_REACTION_STEP, HEAVY_REACTION_WORLD };

enum { HEAVY_POISON_SOLID=38, HEAVY_POISON_BEGIN, HEAVY_POISON_STEP,
       HEAVY_POISON_ROOT, HEAVY_POISON_COUNTDOWN, HEAVY_POISON_VOICE, HEAVY_POISON_RELOAD };
enum { HEAVY_POISON_DEATH_BIND=120, HEAVY_POISON_DEATH_MARK, HEAVY_POISON_DEATH_COUNT,
       HEAVY_POISON_DEATH_VOICE };

static gh_actor_motion_status heavy_root_matrix_0014a2b0(gh_enemy_other_move *s,
    const gh_enemy2a2_init *prefix)
{
    const gh_title_player_view *root=prefix->root;
    uint8_t *p=root->bytes;
    if(!(word(p+0x250)&0x800u)){
        float origin[3],euler[3],scale[3],matrix[16];
        uint32_t pc=0;
        memcpy(origin,root->alias_f0,sizeof(origin));
        memcpy(euler,p+0x100,sizeof(euler));
        memcpy(scale,p+0x110,sizeof(scale));
        if(gh_actor_matrix_compose_00147a48(origin,euler,scale,p[0x140],matrix,
            prefix->bindings.policy,&pc))
            return stop(s,pc?pc:0x14a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(p+0x80,matrix,sizeof(matrix));
        memcpy(p+0x120,scale,sizeof(scale));
    }
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status heavy_root_motion_002da9b8(gh_enemy_other_move *s,
    const gh_enemy2a2_init *prefix)
{
    gh_actor_motion_status status=heavy_root_matrix_0014a2b0(s,prefix);
    if(status)return status;
    const gh_title_player_view *root=prefix->root;
    const uint8_t *p=root->bytes;
    float matrix[16],delta[3],world[4];
    memcpy(matrix,p+0x80,sizeof(matrix));
    memcpy(delta,p+0x330,sizeof(delta));
    if(word(p+0x33c)!=0x3f800000u)return stop(s,0x2da9b8,GH_ACTOR_MOTION_UNSUPPORTED);
    if(gh_scene_at_apply_world_001508d8(matrix,delta,world))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
    memcpy(root->alias_f0,world,sizeof(world));
    return GH_ACTOR_MOTION_OK;
}

/* 287090 and 287268 share the disabled solid, horizontal root motion
 * and timed room-bank voice. Only 287268 samples the two bomb slots. */
static gh_actor_motion_status heavy_poison_or_fire_wait(gh_enemy_other_move *s,
    gh_enemy2a2_virtual_init *actor)
{
    gh_enemy2a2_init *prefix=&actor->prefix;
    gh_title_player_view *root=prefix->root;
    uint8_t *p=root->bytes;
    uint32_t pc=0;
    const int fire=p[0x2f5]==6;
    if(s->stage==5){
        if(fire){
            if(!gh_enemy2a2_is_r204_entry(&prefix->request,prefix->bindings.work->room)||
               half(p+0x640)!=13||word(p+0x564)!=0x2a2||!actor->pose.bindings.init)
                return stop(s,0x287268,GH_ACTOR_MOTION_UNSUPPORTED);
        }else if(prefix->bindings.work->room!=0x102||half(p+0x640)!=0x11||
           word(p+0x564)!=0x2a2||p[0x2f6]>3)
            return stop(s,0x287090,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=HEAVY_POISON_SOLID;
    }
    if(s->stage==HEAVY_POISON_SOLID){
        if(gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids,root,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!p[0x2f6])put(p+0x15b0,word(p+0x15b0)|(fire?0x10u:1u));
        s->stage=fire&&p[0x2f6]>1?HEAVY_POISON_COUNTDOWN:p[0x2f6]==2?HEAVY_POISON_DEATH_BIND:
            p[0x2f6]?HEAVY_POISON_STEP:HEAVY_POISON_BEGIN;
    }
    /* 2871C8: binding precedes 28FB08 and 1FBEE8; a paused cue must
     * resume after both accounting operations rather than repeat them. */
    if(s->stage==HEAVY_POISON_DEATH_BIND){
        const gh_object_view *r=&prefix->resource;
        if(!r->bytes||!r->file_extent_known||r->file_extent<0x120||
           r->file_extent>r->size||prefix->motion.b.resource!=r->bytes)
            return stop(s,0x2871c8,GH_ACTOR_MOTION_BOUNDS);
        put_half(p+0x54a,0);
        if(!s->motion.active){
            gh_actor_motion_bindings b=prefix->motion.b;
            b.effect=s->effect;b.context=s->effect_context;b.sound=s->sound;b.sound_context=s->sound_context;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                /* 2871DC clears t1, so 2A84A8 releases the previous SEQ. */
                &s->motion,&prefix->motion,&b,word(r->bytes+0x118),word(r->bytes+0x11c),0,0,0,1);
            if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->motion);
        if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        s->stage=HEAVY_POISON_DEATH_MARK;
    }
    if(s->stage==HEAVY_POISON_DEATH_MARK){
        gh_actor_motion_status status=heavy_mark_room(s,prefix);
        if(status)return status;
        s->stage=HEAVY_POISON_DEATH_COUNT;
    }
    if(s->stage==HEAVY_POISON_DEATH_COUNT){
        if(s->death_save.bytes){
            if(s->death_save.size<GH_CORE_SAVE_BYTES)return stop(s,0x1fbee8,GH_ACTOR_MOTION_BOUNDS);
            put_half(s->death_save.bytes+0x96,(uint16_t)(half(s->death_save.bytes+0x96)+1));
            put_half(s->death_save.bytes+0xbb6,(uint16_t)(half(s->death_save.bytes+0xbb6)+1));
        }
        s->sound_request=(gh_motion_sound_request){.model=&prefix->model.model,.actor=root,.bank=1,.program=0x5f};
        s->stage=HEAVY_POISON_DEATH_VOICE;
    }
    if(s->stage==HEAVY_POISON_DEATH_VOICE){
        if(!s->sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t handle;
        gh_actor_motion_status status=s->sound(s->sound_context,&s->sound_request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        ++p[0x2f6];s->stage=HEAVY_POISON_STEP;
    }
    if(s->stage==HEAVY_POISON_BEGIN){
        const gh_object_view *resource=&prefix->resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<(fire?0x128u:0x118u)||
           resource->file_extent>resource->size||prefix->motion.b.resource!=resource->bytes)
            return stop(s,0x287090,GH_ACTOR_MOTION_BOUNDS);
        if(!s->motion.active){
            gh_actor_motion_bindings b=prefix->motion.b;
            b.effect=s->effect;b.context=s->effect_context;
            b.sound=s->sound;b.sound_context=s->sound_context;
            const uint8_t *row=resource->bytes+(fire?0x120:0x110);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                &s->motion,&prefix->motion,&b,word(row),word(row+4),0,fire?10:0,0,1);
            if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->motion);
        if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        put_float(p+0x600,10.0f);
        ++p[0x2f6];
        s->stage=HEAVY_POISON_STEP;
    }
    if(s->stage==HEAVY_POISON_STEP){
        if(fire)put_float(p+0x54c,3.0f);
        if(!actor->pose.bindings.rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(&prefix->motion,
            *actor->pose.bindings.rate,prefix->bindings.policy,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->stage=HEAVY_POISON_ROOT;
    }
    if(s->stage==HEAVY_POISON_ROOT){
        gh_actor_motion_status status=heavy_root_motion_002da9b8(s,prefix);
        if(status)return status;
        s->stage=p[0x2f6]==3?12:HEAVY_POISON_COUNTDOWN;
    }
    if(s->stage==HEAVY_POISON_COUNTDOWN&&fire){
        /* 289418 calls 2948C8, then 1B8640. A quiet pair resets the
         * delay without drawing a random number or queuing a voice. */
        int lit=0;
        for(unsigned i=0;i<2&&!lit;i++){
            const gh_title_player_view *bomb=actor->pose.bindings.init->enemy_rate_receivers[i];
            if(!bomb)continue;
            if(!bomb->bytes||bomb->size<0x610||bomb->original_vtable214!=0x428b58||
               half(bomb->bytes+0x2fe)!=0x3bb)return stop(s,0x1b8640,GH_ACTOR_MOTION_UNSUPPORTED);
            lit=bomb->bytes[0x600]!=0;
        }
        if(!lit){put_float(p+0x600,10.0f);s->stage=12;}
    }
    if(s->stage==HEAVY_POISON_COUNTDOWN){
        fenv_t env;
        const float previous=scalar(p+0x600),rate=scalar(p+0x5a8);
        if(!isfinite(previous)||!isfinite(rate)||!begin(&env))
            return stop(s,0x287090,GH_ACTOR_MOTION_UNSUPPORTED);
        const float time=sub(previous,rate);
        if(fesetenv(&env)||!isfinite(time))return stop(s,0x287090,GH_ACTOR_MOTION_UNSUPPORTED);
        put_float(p+0x600,time);
        if(time<=0){
            s->sound_request=(gh_motion_sound_request){.model=&prefix->model.model,
                .actor=root,.bank=2,.program=0x60};
            s->stage=HEAVY_POISON_VOICE;
        }else s->stage=12;
    }
    if(s->stage==HEAVY_POISON_VOICE){
        if(!s->sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t handle;
        gh_actor_motion_status status=s->sound(s->sound_context,&s->sound_request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->stage=HEAVY_POISON_RELOAD;
    }
    if(s->stage==HEAVY_POISON_RELOAD){
        fenv_t env;
        if(!prefix->bindings.random||!begin(&env))
            return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t raw;
        if(gh_game_mt_next_0030f348(prefix->bindings.random,&raw)){
            (void)fesetenv(&env);
            return stop(s,0x31d000,GH_ACTOR_MOTION_ARGUMENT);
        }
        const uint32_t bits=gh_frame_unit_bits_0030f518_word(raw);
        const float timer=add(mul(scalar(&bits),fire?30.0f:60.0f),fire?60.0f:90.0f);
        if(fesetenv(&env))return stop(s,0x31d000,GH_ACTOR_MOTION_CALLEE);
        put_float(p+0x600,timer);
        s->stage=12;
    }
    return GH_ACTOR_MOTION_OK;
}

/* The A8 placements use the same448C68 reaction table, with their own MD0/1/2. */
static int heavy_registered_reaction_owner(const gh_enemy2a2_init *pfx)
{
  const gh_actor_motion_bindings *b = &pfx->motion.b;
  if (!pfx->bindings.work || !pfx->root || !pfx->root->bytes)
    return 0;
  const uint16_t room = pfx->bindings.work->room;
  const int ema8 = pfx->request.object_kind == 0x2a8 && gh_enemy2a2_is_later_entry(&pfx->request, room);
  const int ema3 =
      (gh_enemy2a2_is_r205_entry(&pfx->request, room) || gh_enemy2a2_is_r408_entry(&pfx->request, room)) &&
      pfx->root->size >= 0x1610 && half(pfx->root->bytes + 0x2fe) == 0x2a3 &&
      pfx->root->bytes[0x1560] == pfx->request.appearance &&
      pfx->root->bytes[0x1561] == pfx->request.entry_number && pfx->root->original_vtable214 == 0x448ca0 &&
      pfx->resource.kind == 0x2a3 && pfx->resource.file_extent_known &&
      pfx->resource.file_extent <= pfx->resource.size && b->model == &pfx->model.model &&
      b->resource == pfx->resource.bytes && b->resource_bytes == pfx->resource.file_extent &&
      b->work == pfx->bindings.work;
  return (ema8 || ema3) && pfx->root->size >= 0x1610 &&
         half(pfx->root->bytes + 0x640) == pfx->request.entry_number &&
         word(pfx->root->bytes + 0x564) == pfx->request.dependency_kind &&
         gh_enemy_entry_model_is_registered_heavy(&pfx->model.model) && !b->borrowed_resource_owner &&
         !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
         !gh_game_objects_validate_source(pfx->resource.source.owner, &pfx->resource.source,
                                          pfx->resource.bytes, pfx->resource.file_extent);
}
static gh_actor_motion_status heavy_reaction_opacity(gh_enemy_other_move *s, gh_enemy2a2_init *pfx)
{
  uint32_t pc = 0;
  if (gh_game_object_opacity_002a87e8(pfx->root, NULL, pfx->bindings.work, s->opacity,
                                      GH_CAMERA_NATIVE_BINARY32_REFERENCE, &pc))
    return stop(s, pc ? pc : 0x2a87e8, GH_ACTOR_MOTION_UNSUPPORTED);
  s->stage = 12;
  return GH_ACTOR_MOTION_OK;
}
enum {
  HEAVY_REACTION_OPACITY = 190,
  HEAVY_LIGHT_SELECT = 200,
  HEAVY_LIGHT_SOUND,
  HEAVY_LIGHT_BIND,
  HEAVY_LIGHT_TURN,
  HEAVY_LIGHT_STEP,
  HEAVY_LIGHT_WORLD,
  HEAVY_LIGHT_OPACITY
};
static int heavy_later_pose_call(const gh_enemy2a2_init *, size_t, unsigned);
/* Original288660: the cue precedes C1, then the ten-update attacker turn.
 * No solid disable or15B0|2 belongs to this substate. */
static gh_actor_motion_status heavy_light_reaction_00288660(gh_enemy_other_move *s,
                                                            gh_enemy2a2_virtual_init *actor)
{
  gh_enemy2a2_init *pfx = &actor->prefix;
  uint8_t *p = pfx->root->bytes;
  uint32_t pc = 0;
  if (!heavy_registered_reaction_owner(pfx))
    return stop(s, 0x288570, GH_ACTOR_MOTION_UNSUPPORTED);
  if (s->stage == 5) {
    if (p[0x2f4] != 1 || p[0x2f5] || p[0x2f6] > 1)
      return stop(s, 0x288660, GH_ACTOR_MOTION_UNSUPPORTED);
    if (p[0x2f6] && !heavy_later_pose_call(pfx, 0x50, 5) && !heavy_later_pose_call(pfx, 0x58, 5))
      return stop(s, 0x288660, GH_ACTOR_MOTION_UNSUPPORTED);
    s->stage = p[0x2f6] ? HEAVY_LIGHT_TURN : HEAVY_LIGHT_SELECT;
  }
  if (s->stage == HEAVY_LIGHT_SELECT) {
    uint32_t random;
    if (pfx->resource.file_extent < 0x60 || gh_game_mt_next_0030f348(pfx->bindings.random, &random))
      return stop(s, 0x31cfe0, GH_ACTOR_MOTION_UNSUPPORTED);
    s->reaction_resource_offset = (random & 1u) ? 0x50 : 0x58;
    s->sound_request = (gh_motion_sound_request){
        .model = &pfx->model.model, .actor = pfx->root, .bank = 1, .program = 0x5c};
    s->stage = HEAVY_LIGHT_SOUND;
  }
  if (s->stage == HEAVY_LIGHT_SOUND) {
    uint32_t handle;
    if (!s->sound)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status status = s->sound(s->sound_context, &s->sound_request, &handle, &pc);
    if (status)
      return stop(s, pc ? pc : 0x2cba48, status);
    s->stage = HEAVY_LIGHT_BIND;
  }
  if (s->stage == HEAVY_LIGHT_BIND) {
    if (!s->motion.active) {
      gh_actor_motion_bindings b = pfx->motion.b;
      b.effect = s->effect;
      b.context = s->effect_context;
      b.sound = s->sound;
      b.sound_context = s->sound_context;
      const uint8_t *row = pfx->resource.bytes + s->reaction_resource_offset;
      gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
          &s->motion, &pfx->motion, &b, word(row), word(row + 4), 0, 5, 0, 1);
      if (status)
        return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, status);
    }
    gh_actor_motion_status status = gh_actor_motion_call_step_002a8578(&s->motion);
    if (status)
      return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, status);
    put(p + 0x5f0, 10);
    ++p[0x2f6];
    s->stage = HEAVY_LIGHT_TURN;
  }
  if (s->stage == HEAVY_LIGHT_TURN) {
    if (word(p + 0x5f0)) {
      const gh_title_player_view *attacker = NULL;
      if (!actor->pose.hitarea_created || gh_hitarea_object_last_hit_actor(&actor->pose.hitarea, &attacker))
        return stop(s, 0x288730, GH_ACTOR_MOTION_UNSUPPORTED);
      if (attacker) {
        const gh_player_target_bindings *b = s->target_bindings;
        float origin[3], target[3], turn, next;
        fenv_t env;
        const float rate = scalar(p + 0x5a8), yaw = scalar(p + 0x104);
        if (!b || !point(pfx->root, origin) || !point(attacker, target) || !isfinite(rate) ||
            !isfinite(yaw) || !begin(&env))
          return stop(s, 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_player_target_status status = gh_player_target_angle_002da038(
            b->elf, b->elf_bytes, origin, target, yaw, mul(0.392699093f, rate), &turn, &pc);
        next = status ? 0 : add(yaw, turn);
        if (fesetenv(&env) || status || gh_id_angle_reference_001f7d48(next, &next))
          return stop(s, pc ? pc : 0x2a7498, GH_ACTOR_MOTION_UNSUPPORTED);
        put_float(p + 0x104, next);
      }
      put(p + 0x5f0, word(p + 0x5f0) - 1u);
    }
    s->stage = HEAVY_LIGHT_STEP;
  }
  if (s->stage == HEAVY_LIGHT_STEP) {
    int ended;
    if (!actor->pose.bindings.rate)
      return stop(s, 0x157c18, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status status = gh_actor_motion_step_00157c18(&pfx->motion, *actor->pose.bindings.rate,
                                                                  pfx->bindings.policy, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    s->stage = HEAVY_LIGHT_WORLD;
    if (ended) {
      const int action = (word(p + 0x15b0) & 0x80u) != 0;
      p[0x2f4] = 0;
      p[0x2f5] = action ? 7 : 4;
      p[0x2f6] = action ? 0x10 : 0;
      p[0x2f7] = 0;
      if (action)
        s->stage = HEAVY_LIGHT_OPACITY;
    }
  }
  if (s->stage == HEAVY_LIGHT_WORLD) {
    gh_actor_motion_status status = heavy_root_motion_002da9b8(s, pfx);
    if (status)
      return status;
    s->stage = HEAVY_LIGHT_OPACITY;
  }
  if (s->stage == HEAVY_LIGHT_OPACITY)
    return heavy_reaction_opacity(s, pfx);
  return GH_ACTOR_MOTION_OK;
}

/* State 1 descriptor 3C03E8 -> 288570, substate 1 descriptor
 * 448C70 -> 2887D0. The 288F00 hit enters variant 1 for the
 * R100 stamp 6 and R102 stamp 14 EMA2 placements. */
static gh_actor_motion_status heavy_reaction_002887d0(gh_enemy_other_move *s,
    gh_enemy2a2_virtual_init *actor)
{
    gh_enemy2a2_init *prefix=&actor->prefix;
    gh_title_player_view *root=prefix->root;
    uint8_t *p=root->bytes;
    uint32_t pc=0;
    if(s->stage==5){
        const uint16_t room=prefix->bindings.work->room,stamp=half(p+0x640);
        const int opening_reaction=room==0x100&&stamp==6;
        const int r102_reaction=room==0x102&&stamp==14&&
            gh_enemy2a2_is_r102_entry(&prefix->request);
        const int street_reaction=room==0x304&&stamp==prefix->request.entry_number&&
            gh_enemy2a2_is_stage3_entry(&prefix->request,room);
        const int later_reaction =
            (room == 0x606 || room == 0x701) && prefix->request.object_kind == 0x2a2 &&
            stamp == prefix->request.entry_number && gh_enemy2a2_is_later_entry(&prefix->request, room) &&
            gh_enemy_entry_model_is_registered_heavy(&prefix->model.model) &&
            !gh_game_objects_validate_source(prefix->resource.source.owner, &prefix->resource.source,
                                             prefix->resource.bytes, prefix->resource.file_extent);
        const int registered_reaction=heavy_registered_reaction_owner(prefix);
        if ((!registered_reaction&&word(p + 0x564) != 0x2a2) || p[0x2f5] != 1 ||
            (!opening_reaction && !r102_reaction && !street_reaction && !later_reaction&&!registered_reaction))
          return stop(s, 0x288570, GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=HEAVY_REACTION_SOLID;
    }
    if(s->stage==HEAVY_REACTION_SOLID){
        if(gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids,root,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x15b0,word(p+0x15b0)|2u);
        s->stage=p[0x2f6]==0?HEAVY_REACTION_SELECT:
            p[0x2f6]==1?HEAVY_REACTION_STEP:12;
    }
    if(s->stage==HEAVY_REACTION_SELECT){
        const gh_object_view *resource=&prefix->resource;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0xb8||
            resource->file_extent>resource->size||prefix->motion.b.resource!=resource->bytes)
            return stop(s,0x288820,GH_ACTOR_MOTION_BOUNDS);
        uint32_t random;
        if(gh_game_mt_next_0030f348(prefix->bindings.random,&random))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->reaction_resource_offset=(random&1u)?0xa8:0xb0;
        s->stage=HEAVY_REACTION_BEGIN;
    }
    if(s->stage==HEAVY_REACTION_BEGIN){
        if(!s->motion.active){
            gh_actor_motion_bindings b=prefix->motion.b;
            b.effect=s->effect;b.context=s->effect_context;
            b.sound=s->sound;b.sound_context=s->sound_context;
            const uint8_t *row=prefix->resource.bytes+s->reaction_resource_offset;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                &s->motion,&prefix->motion,&b,word(row),word(row+4),0,10,0,1);
            if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->motion);
        if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        s->stage=HEAVY_REACTION_SOUND;
    }
    if(s->stage==HEAVY_REACTION_SOUND){
        if(!p[0x2f7]){
            if(!s->sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
            if(!s->sound_request.model)s->sound_request=(gh_motion_sound_request){
                .model=&prefix->model.model,.actor=root,.bank=1,.program=0x5c};
            uint32_t handle;
            gh_actor_motion_status status=s->sound(s->sound_context,&s->sound_request,&handle,&pc);
            if(status)return stop(s,pc?pc:0x2cba48,status);
        }
        p[0x2f6]++;
        s->stage=HEAVY_REACTION_STEP;
    }
    if(s->stage==HEAVY_REACTION_STEP){
        if(!actor->pose.bindings.rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(&prefix->motion,
            *actor->pose.bindings.rate,prefix->bindings.policy,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->stage=HEAVY_REACTION_WORLD;
        if(ended){
            const int action=(word(p+0x15b0)&0x80u)!=0;
            p[0x2f4]=0;p[0x2f5]=action?7:2;p[0x2f6]=action?0x12:0;p[0x2f7]=0;
            if(action)s->stage=12;
        }
    }
    if(s->stage==HEAVY_REACTION_WORLD){
        gh_actor_motion_status status=heavy_root_matrix_0014a2b0(s,prefix);
        if(status)return status;
        s->stage=12;
    }
    if(s->stage==12&&heavy_registered_reaction_owner(prefix))s->stage=HEAVY_REACTION_OPACITY;
    if(s->stage==HEAVY_REACTION_OPACITY)return heavy_reaction_opacity(s,prefix);
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_other_move_bind_navigation(gh_enemy_other_move *s,
    const gh_scene_nearcheck *navigation)
{
    if(!s||!navigation)return GH_ACTOR_MOTION_ARGUMENT;
    if(s->navigation&&s->navigation!=navigation)return GH_ACTOR_MOTION_BUSY;
    s->navigation=navigation;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status heavy_home_route(gh_enemy_other_move *s,
    gh_enemy2a2_virtual_init *actor,const float origin[3])
{
    uint8_t *p=actor->prefix.root->bytes;
    float target[3];
    memcpy(target,p+0x1590,sizeof(target));
    const gh_actor_motion_status status=gh_enemy_route_clear_002a74e0(&s->route,p,origin,
        target,s->navigation,actor->pose.bindings.actors,actor->pose.bindings.init,
        actor->prefix.bindings.work->room);
    if(status)return stop(s,s->route.frontier,status);
    gh_enemy_route_waypoint_002a7ca0(p,p+0x1570);
    return GH_ACTOR_MOTION_OK;
}

/* 286D10 periodically refreshes a real shared PFD route while the heavy
 * enemy follows the selected home clip. Keep the per-call RNG and cue at
 * their original points so resuming a lower routine cannot duplicate them. */
static gh_actor_motion_status heavy_walk_home_00286d10(gh_enemy_other_move *s,
    gh_enemy2a2_virtual_init *actor)
{
    gh_enemy2a2_init *prefix=&actor->prefix;
    gh_title_player_view *root=prefix->root;
    uint8_t *p=root->bytes;
    const gh_boot_work *work=prefix->bindings.work;
    uint32_t pc=0;
    if(s->stage==5){
        float origin[3];
        fenv_t env;
        if(!point(root,origin)||!begin(&env))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
        const float x=sub(scalar(p+0x1590),origin[0]),z=sub(scalar(p+0x1598),origin[2]);
        s->home_distance=add(mul(x,x),mul(z,z));
        if(fesetenv(&env)||!isfinite(s->home_distance))
            return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x15b0,word(p+0x15b0)&~1u);
        s->stage=((word((const uint8_t *)work+0x210)^p[0x2fc])&7u)?
            HEAVY_HOME_SELECT:HEAVY_HOME_ROUTE;
    }
    if(s->stage==HEAVY_HOME_ROUTE){
        float origin[3];
        if(!point(root,origin))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_BOUNDS);
        gh_actor_motion_status status=heavy_home_route(s,actor,origin);
        if(status)return status;
        s->stage=HEAVY_HOME_SELECT;
    }
    if(s->stage==HEAVY_HOME_SELECT){
        if(p[0x2f6]>3){s->stage=12;return GH_ACTOR_MOTION_OK;}
        if(p[0x2f6]==1||p[0x2f6]==3)s->stage=HEAVY_HOME_TURN;
        else{
            const uint32_t dependency=word(p+0x564);
            const int special=dependency==0x2a7||dependency==0x2ab;
            const int wounded=(int16_t)half(p+0x54a)<(int16_t)half(p+0x548);
            size_t row=0x178;
            if(p[0x2f6]==0){
                if(wounded)row=special?0x40:0xb8;
                else if(special)row=0x38;
                else{
                    uint32_t choice;
                    if(!prefix->bindings.random||
                        gh_game_mt_next_0030f348(prefix->bindings.random,&choice))
                        return stop(s,0x31cfe0,GH_ACTOR_MOTION_ARGUMENT);
                    row=(choice&1u)?0x38:0x40;
                }
            }
            s->reaction_resource_offset=(uint16_t)row;
            s->stage=HEAVY_HOME_BIND;
        }
    }
    if(s->stage==HEAVY_HOME_BIND){
        if(!s->motion.active){
            const size_t row=s->reaction_resource_offset;
            if(!prefix->resource.bytes||prefix->resource.file_extent<row+8)
                return stop(s,0x286d10,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_bindings b=prefix->motion.b;
            b.effect=s->effect;b.context=s->effect_context;
            b.sound=s->sound;b.sound_context=s->sound_context;
            const uint8_t *clip=prefix->resource.bytes+row;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                &s->motion,&prefix->motion,&b,word(clip),word(clip+4),0,10,0,1);
            if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->motion);
        if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        s->sound_request=(gh_motion_sound_request){.model=&prefix->model.model,
            .actor=root,.bank=1,.program=p[0x2f6]?0x5c:0x5a};
        s->stage=HEAVY_HOME_CUE;
    }
    if(s->stage==HEAVY_HOME_CUE){
        if(!s->sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t handle;
        gh_actor_motion_status status=s->sound(s->sound_context,&s->sound_request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        ++p[0x2f6];
        s->stage=HEAVY_HOME_TURN;
    }
    if(s->stage==HEAVY_HOME_TURN){
        const float work_rate=scalar((const uint8_t *)work+0x55c);
        const float yaw=scalar(p+0x104);
        const gh_player_target_bindings *bindings=s->target_bindings;
        float origin[3],target[3],turn;
        fenv_t env;
        if(!bindings||!point(root,origin)||!isfinite(work_rate)||!begin(&env))
            return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(target,p+0x1570,sizeof(target));
        const float cap=mul(0.09817477f,work_rate);
        const gh_player_target_status status=gh_player_target_angle_002da038(bindings->elf,
            bindings->elf_bytes,origin,target,yaw,cap,&turn,&pc);
        float next=status?0:add(yaw,turn);
        if(fesetenv(&env)||status)return stop(s,pc?pc:0x2da038,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_id_angle_reference_001f7d48(next,&next))
            return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
        put_float(p+0x104,next);
        s->stage=HEAVY_HOME_STEP;
    }
    if(s->stage==HEAVY_HOME_STEP){
        if(!actor->pose.bindings.rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(&prefix->motion,
            *actor->pose.bindings.rate,prefix->bindings.policy,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->stage=p[0x2f6]==3?HEAVY_HOME_SPECIAL_WORLD:HEAVY_HOME_WORLD;
        if(ended&&p[0x2f6]==3)p[0x2f6]=0;
        else if(ended&&!(word(p+0x15b0)&0x200u)&&s->home_distance>100.0f){
            const uint32_t dependency=word(p+0x564);
            if(dependency!=0x2a7&&dependency!=0x2ab)s->stage=HEAVY_HOME_DRAW;
        }
    }
    if(s->stage==HEAVY_HOME_DRAW){
        uint32_t choice;
        if(!prefix->bindings.random||gh_game_mt_next_0030f348(prefix->bindings.random,&choice))
            return stop(s,0x31cfe0,GH_ACTOR_MOTION_ARGUMENT);
        if(!(choice&7u)){
            p[0x2f6]=2;
            put(p+0x15b0,word(p+0x15b0)|0x200u);
        }
        s->stage=HEAVY_HOME_WORLD;
    }
    if(s->stage==HEAVY_HOME_WORLD||s->stage==HEAVY_HOME_SPECIAL_WORLD){
        gh_actor_motion_status status=heavy_root_motion_002da9b8(s,prefix);
        if(status)return status;
        if(s->stage==HEAVY_HOME_WORLD&&s->home_distance<1.0f)s->stage=HEAVY_HOME_ARRIVAL;
        else s->stage=12;
    }
    if(s->stage==HEAVY_HOME_ARRIVAL){
        fenv_t env;
        if(!begin(&env))return stop(s,0x286fa4,GH_ACTOR_MOTION_CALLEE);
        const float height=fabsf(sub(scalar(p+0x1594),scalar(root->alias_f0+4)));
        if(fesetenv(&env)||!isfinite(height))return stop(s,0x286fa4,GH_ACTOR_MOTION_UNSUPPORTED);
        if(height<1.0f)memset(p+0x2f4,0,4);
        s->stage=12;
    }
    return GH_ACTOR_MOTION_OK;
}

enum {
    HEAVY_IDLE_BIND=61, HEAVY_IDLE_STEP, HEAVY_IDLE_WORLD, HEAVY_IDLE_PROXIMITY,
    HEAVY_IDLE_RISE_TURN, HEAVY_IDLE_RISE_STEP, HEAVY_IDLE_OFFER_WORLD, HEAVY_IDLE_OFFER_ITEM, HEAVY_IDLE_HOLD_WORLD,
    HEAVY_IDLE_RECOVER_CUE
};

/* 285F78 settles cEmA2 or cEmA3 after the original walk home, then holds
 * the second clip until the timed mode-1 proximity query permits a rise. */
static gh_actor_motion_status heavy_idle_00285f78(gh_enemy_other_move *s,
    gh_enemy2a2_virtual_init *actor)
{
    gh_enemy2a2_init *prefix=&actor->prefix;
    const gh_boot_work *work=prefix->bindings.work;
    uint8_t *p=prefix->root->bytes;
    uint32_t pc=0;
    /* 3C03F8[0] dispatches both returning EMA3 placements to 285F78.
     * Recheck the live asset on a paused cue before consuming it. */
    if(work->room==0x101){
        const gh_actor_model *model=&prefix->model.model;
        const gh_object_view *r=&prefix->resource;
        if(!gh_enemy2a2_is_r101_entry(&prefix->request)||!gh_enemy_entry_model_is_r101_ema3(model)||
           p[0x1561]!=prefix->request.entry_number||prefix->root->bytes!=model->root.bytes||
           model->work!=work||!r->file_extent_known||r->file_extent>r->size||
           r->bytes!=model->enemy_entry->resource.bytes||
           r->file_extent!=model->enemy_entry->resource.file_extent||
           r->source.generation!=model->enemy_entry->resource.source.generation)
            return stop(s,0x285eb8,GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(s->stage==5){
        const uint32_t held=word(p+0x15c4);
        if(held){
            void *object=NULL;
            if(!s->target_bindings||!s->offer_factory||gh_room_object_lookup(s->target_bindings->pools,held,
               GH_ROOM_OBJECT_OM,s->offer_factory,&object)||!object)
                return stop(s,0x1c2490,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_om_object *item=object;
            const int later=gh_enemy_entry_later_offer_attached(&prefix->model.model,s->actor_handle,held)&&
                item->runtime_kind==word(p+0x560)&&gh_om_runtime_item_resource(item);
            if(!item->runtime_created||(!later&&(prefix->request.object_kind==0x2a4||item->runtime_kind!=0x3c8))||!item->view.bytes||
               item->view.size<0x690)
                return stop(s,0x286044,GH_ACTOR_MOTION_UNSUPPORTED);
            /* 1C2490 tests the item collection flag. 28FB08 re-marks the
             * same placement that the original direct spawn already set. */
            if(item->view.bytes[0x660])put(p+0x15c4,0);
        }
        if(!p[0x2f6]&&!(word(p+0x15b0)&0x40u)&&scalar(p+0x618)<100.0f){
            int found;
            gh_actor_motion_status status=mode1_lookup_00291010(s,actor,&found);
            if(status)return status;
            if(!found)p[0x2f6]=(word(p+0x15b0)&4u)?6:8;
        }
        if(p[0x2f6]>=14){
            s->stage=12;
            return GH_ACTOR_MOTION_OK;
        }
        if(p[0x2f6]==6){
            /* 28626C selects one original clip before the 5D actor cue. */
            uint32_t draw=0;
            /* 286274 and 28627C select E0 directly for 2A7/2AB. */
            const unsigned dependency=word(p+0x564);
            if(dependency!=0x2a7&&dependency!=0x2ab&&
               (!prefix->bindings.random||gh_game_mt_next_0030f348(prefix->bindings.random,&draw)))
                return stop(s,0x31cfe0,GH_ACTOR_MOTION_ARGUMENT);
            const unsigned choice=draw%3u; /* 286294 DIVU */
            s->reaction_resource_offset=choice==1?0xe8:choice==2?0xf0:0xe0;
            s->sound_request=(gh_motion_sound_request){.model=&prefix->model.model,
                .actor=prefix->root,.bank=1,.program=0x5d};
            s->stage=HEAVY_IDLE_RECOVER_CUE;
        }else if(p[0x2f6]>=5&&(p[0x2f6]&1u))s->stage=HEAVY_IDLE_RISE_TURN;
        else s->stage=(p[0x2f6]&1u)?HEAVY_IDLE_STEP:HEAVY_IDLE_BIND;
    }
    if(s->stage==HEAVY_IDLE_RECOVER_CUE){
        if(!s->sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t handle;
        gh_actor_motion_status status=s->sound(s->sound_context,&s->sound_request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->stage=HEAVY_IDLE_BIND;
    }
    if(s->stage==HEAVY_IDLE_BIND){
        if(!s->motion.active){
            gh_actor_motion_bindings b=prefix->motion.b;
            b.effect=s->effect;b.context=s->effect_context;
            b.sound=s->sound;b.sound_context=s->sound_context;
            const unsigned phase=p[0x2f6];
            const size_t row=phase>=8?0xf8u+4u*(phase-8u):phase==6?s->reaction_resource_offset:
                phase==4?0x30:(phase?0x28:0x48);
            const uint32_t pc=phase>=8?phase==8?0x2863a4:phase==10?0x2864c0:0x286554:
                phase==6?0x28626c:phase==4?0x2861d0:phase?0x2860d0:0x286078;
            if(!prefix->resource.bytes||prefix->resource.file_extent<row+8)
                return stop(s,pc,GH_ACTOR_MOTION_BOUNDS);
            const size_t motion=word(prefix->resource.bytes+row);
            /* 286314 passes the motion pointer as the candidate too. */
            const size_t candidate=phase==6?motion:word(prefix->resource.bytes+row+4);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                &s->motion,&prefix->motion,&b,motion,candidate,0,10,0,1);
            if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->motion);
        if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        ++p[0x2f6];
        s->stage=p[0x2f6]>=5?HEAVY_IDLE_RISE_TURN:HEAVY_IDLE_STEP;
    }
    if(s->stage==HEAVY_IDLE_RISE_TURN){
        /* 286208 turns towards Gene until the original SEQ bit 1. */
        if(p[0x2f6]==7)put(p+0x15b0,word(p+0x15b0)|1u);
        if(p[0x2f6]>=7||!(half(p+0x3ac)&2u)){
            const gh_player_target_bindings *bindings=s->target_bindings;
            const float rate=scalar(p+0x5a8);
            const float work_rate=scalar((const uint8_t *)work+0x55c);
            const float yaw=scalar(p+0x104);
            float origin[3],target[3],delta;
            fenv_t env;
            if(!bindings||!point(prefix->root,origin)||!point(s->player,target)||
               !isfinite(rate)||!isfinite(work_rate)||!begin(&env))
                return stop(s,0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            const float cap=mul(mul(rate,0x1.921fb6p-5f),work_rate);
            const gh_player_target_status status=gh_player_target_angle_002da038(
                bindings->elf,bindings->elf_bytes,origin,target,yaw,cap,&delta,&pc);
            float next=status?yaw:add(yaw,delta);
            if(fesetenv(&env)||status||gh_id_angle_reference_001f7d48(next,&next))
                return stop(s,pc?pc:0x2a7498,GH_ACTOR_MOTION_UNSUPPORTED);
            put_float(p+0x104,next);
        }
        s->stage=p[0x2f6]==7&&scalar(p+0x618)>400.0f?12:HEAVY_IDLE_RISE_STEP;
    }
    if(s->stage==HEAVY_IDLE_RISE_STEP){
        if(!actor->pose.bindings.rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(&prefix->motion,
            *actor->pose.bindings.rate,prefix->bindings.policy,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        const unsigned phase=p[0x2f6];
        if(ended&&phase!=7&&phase!=11)p[0x2f6]=phase==9?10:phase==13?6:(word(p+0x15b0)&4u)?6:8;
        s->stage=phase==9?HEAVY_IDLE_OFFER_WORLD:phase==11?HEAVY_IDLE_HOLD_WORLD:HEAVY_IDLE_WORLD;
    }
    if(s->stage==HEAVY_IDLE_HOLD_WORLD){
        const gh_actor_motion_status status=heavy_root_motion_002da9b8(s,prefix);
        if(status)return status;
        if(!word(p+0x15c4))p[0x2f6]=12;
        s->stage=12;
    }
    if(s->stage==HEAVY_IDLE_OFFER_WORLD){
        /* 286420 commits the throwing clip's root before its authored item cue. */
        const gh_actor_motion_status status=heavy_root_motion_002da9b8(s,prefix);
        if(status)return status;
        s->stage=(half(p+0x3ac)&1u)&&!word(p+0x15c4)?HEAVY_IDLE_OFFER_ITEM:12;
    }
    if(s->stage==HEAVY_IDLE_OFFER_ITEM){
        if(!s->offer_item)return stop(s,0x2923e8,GH_ACTOR_MOTION_UNSUPPORTED);
        const gh_actor_motion_status status=s->offer_item(s->effect_context,&s->offer,
            &prefix->model.model,s->actor_handle,&pc);
        if(status)return stop(s,pc?pc:0x2923e8,status);
        put(p+0x15c4,s->offer.create.object?s->offer.create.object->handle:0);
        put(p+0x15b0,word(p+0x15b0)|4u);
        s->stage=12;
    }
    if(s->stage==HEAVY_IDLE_STEP){
        if(p[0x2f6]==3){
            put(p+0x15b0,word(p+0x15b0)|1u);
            const float opacity=scalar(p+0x24c);
            if(!isfinite(opacity))return stop(s,0x286108,GH_ACTOR_MOTION_UNSUPPORTED);
            if(opacity<=0)s->stage=HEAVY_IDLE_PROXIMITY;
        }
        if(s->stage==HEAVY_IDLE_STEP){
            if(!actor->pose.bindings.rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
            int ended;
            gh_actor_motion_status status=gh_actor_motion_step_00157c18(&prefix->motion,
                *actor->pose.bindings.rate,prefix->bindings.policy,&ended,&pc);
            if(status)return stop(s,pc?pc:0x157c18,status);
            if(ended&&p[0x2f6]==1)++p[0x2f6];
            s->stage=HEAVY_IDLE_WORLD;
        }
    }
    if(s->stage==HEAVY_IDLE_WORLD){
        gh_actor_motion_status status=heavy_root_motion_002da9b8(s,prefix);
        if(status)return status;
        s->stage=p[0x2f6]==3?HEAVY_IDLE_PROXIMITY:12;
    }
    if(s->stage==HEAVY_IDLE_PROXIMITY){
        if(!(word(p+0x15b0)&0x40u)&&!((word((const uint8_t *)work+0x210)^p[0x2fc])&7u)&&
           scalar(p+0x618)<100.0f){
            int found;
            gh_actor_motion_status status=mode1_lookup_00291010(s,actor,&found);
            if(status)return status;
            if(!found)++p[0x2f6];
        }
        s->stage=12;
    }
    return GH_ACTOR_MOTION_OK;
}

enum { R200_EMA3_BIND=90,R200_EMA3_POSITION,R200_EMA3_STEP,R200_EMA3_ROOT,R200_EMA3_TEST,
       R200_EMA3_ROUTE };

static gh_actor_motion_status r200_ema3_wait_00286aa8(gh_enemy_other_move *s,
    gh_enemy2a2_virtual_init *actor)
{
    gh_enemy2a2_init *prefix=&actor->prefix;
    gh_title_player_view *root=prefix->root;
    uint8_t *p=root->bytes;
    if(s->stage==5){
        const int variant4=prefix->bindings.work->room==0x304&&
            prefix->request.appearance==10&&gh_enemy2a2_is_stage3_entry(&prefix->request,0x304);
        if(p[0x2f6]>1||p[0x2f7]!=(variant4?4:3))
            return stop(s,0x286aa8,GH_ACTOR_MOTION_UNSUPPORTED);
        int found;
        gh_actor_motion_status status=mode1_lookup_00291010(s,actor,&found);
        if(status)return status;
        s->nearby=found!=0;
        s->stage=p[0x2f6]?R200_EMA3_POSITION:R200_EMA3_BIND;
    }
    if(s->stage==R200_EMA3_BIND){
        put(p+0x15b0,word(p+0x15b0)|1u);
        if(!s->motion.active){
            gh_actor_motion_bindings bindings=prefix->motion.b;
            bindings.effect=s->effect;
            bindings.context=s->effect_context;
            bindings.sound=s->sound;
            bindings.sound_context=s->sound_context;
            /* 448BF0[3,4] -> 286B84/286B94. Both calls start at
             * sample zero and blend for ten frames, even after a frozen Init. */
            const size_t pair=p[0x2f7]==4?0x148:0xd8;
            if(!prefix->resource.file_extent_known||prefix->resource.file_extent<pair+8||
               prefix->resource.file_extent>prefix->resource.size||bindings.resource!=prefix->resource.bytes)
                return stop(s,0x286ba0,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                &s->motion,&prefix->motion,&bindings,word(prefix->resource.bytes+pair),
                word(prefix->resource.bytes+pair+4),0,10,0,0);
            if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->motion);
        if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        memmove(p+0x5c0,root->alias_f0,12);
        p[0x2f6]=1;
        s->stage=R200_EMA3_POSITION;
    }
    if(s->stage==R200_EMA3_POSITION){
        fenv_t env;
        if(!begin(&env))return stop(s,0x286bf8,GH_ACTOR_MOTION_CALLEE);
        const float x=add(mul(scalar(root->alias_f0),.99f),mul(scalar(p+0x5c0),.01f));
        const float z=add(mul(scalar(root->alias_f0+8),.99f),mul(scalar(p+0x5c8),.01f));
        if(fesetenv(&env)||!isfinite(x)||!isfinite(z))
            return stop(s,0x286bf8,GH_ACTOR_MOTION_UNSUPPORTED);
        put_float(root->alias_f0,x);
        put_float(root->alias_f0+8,z);
        s->stage=scalar(p+0x24c)>0?R200_EMA3_STEP:R200_EMA3_TEST;
    }
    if(s->stage==R200_EMA3_STEP){
        uint32_t frontier;
        int ended;
        if(!actor->pose.bindings.rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(&prefix->motion,
            *actor->pose.bindings.rate,prefix->bindings.policy,&ended,&frontier);
        if(status)return stop(s,frontier?frontier:0x157c18,status);
        s->stage=R200_EMA3_ROOT;
    }
    if(s->stage==R200_EMA3_ROOT){
        gh_actor_motion_status status=heavy_root_motion_002da9b8(s,prefix);
        if(status)return status;
        s->stage=R200_EMA3_TEST;
    }
    if(s->stage==R200_EMA3_TEST){
      int approach = 0;
      /* 286C78..286CC8: mode5 bypasses the player ray but still observes
         * the original nearby/bit8 request. 289328 returns hit != 1. */
      if (p[0x1560] != 5 && scalar(p + 0x618) < 16) {
        gh_scene_ray_request ray = {.mask = 1, .flags = 0x18};
        if (!point(root, ray.from) || !point(s->player, ray.to))
          return stop(s, 0x289328, GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if (!begin(&env))
          return stop(s, 0x289328, GH_ACTOR_MOTION_CALLEE);
        ray.from[1] = add(ray.from[1], 1);
        ray.to[1] = add(ray.to[1], 1);
        const int finite = isfinite(ray.from[1]) && isfinite(ray.to[1]);
        if (fesetenv(&env) || !finite)
          return stop(s, 0x289328, GH_ACTOR_MOTION_CALLEE);
        ray.from[3] = ray.to[3] = 1;
        int hit;
        uint32_t pc = 0;
        if (gh_scene_ray_query_00131e10(actor->pose.bindings.actors, &ray, &hit, &pc))
          return stop(s, pc ? pc : 0x131e10, GH_ACTOR_MOTION_UNSUPPORTED);
        approach = hit != 1;
      }
      if ((p[0x1560] == 5 || s->nearby) && (word(p + 0x15b0) & 8u))
        approach = 1;
      if (approach) {
        memset(&s->route, 0, sizeof(s->route));
        s->stage = R200_EMA3_ROUTE;
      } else
        s->stage = 12;
    }
    if (s->stage == R200_EMA3_ROUTE) {
      float origin[3];
      if (!point(root, origin))
        return stop(s, 0x2a74e0, GH_ACTOR_MOTION_BOUNDS);
      /* 286CCC: retain the native route cursor on failure. The shared
         * helper also performs the following 2A7CA0 waypoint copy. */
      const gh_actor_motion_status status = heavy_home_route(s, actor, origin);
      if (status)
        return status;
      p[0x2f7] = 0;
      p[0x2f5] = 4;
      p[0x2f4] = 0;
      p[0x2f6] = 0;
      s->stage = 12;
    }
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status heavy_move_substate_002866f8(gh_enemy_other_move *s,
    gh_enemy2a2_virtual_init *actor)
{
    gh_enemy2a2_init *prefix=&actor->prefix;
    gh_title_player_view *root=prefix->root;
    uint8_t *p=root->bytes;
    const gh_static_transform_policy policy=prefix->bindings.policy;
    uint32_t pc=0;
    if(s->stage==5){
        if(p[0x2f4]!=0)return stop(s,0x2856c0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(p[0x2f5]>12)p[0x2f5]=0;
        if(p[0x2f5]!=2||p[0x2f6]>3)return stop(s,p[0x2f5]==2?0x2866f8:0x285eb8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!s->opacity)return stop(s,0x2866f8,GH_ACTOR_MOTION_UNSUPPORTED);
        int found;
        gh_actor_motion_status status=mode1_lookup_00291010(s,actor,&found);
        if(status)return status;
        s->nearby=found!=0;
        s->stage=6;
    }
    if(s->stage==6){
        if(gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids,root,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!p[0x2f6])put(p+0x15b0,word(p+0x15b0)&~1u);
        switch(p[0x2f6]){
        case 0:s->stage=7;break;
        case 1:s->stage=8;break;
        case 2:s->stage=HEAVY_LEAVE_BIND;break;
        default:s->stage=HEAVY_LEAVE_STEP;break;
        }
    }
    if(s->stage==7||s->stage==HEAVY_LEAVE_BIND){
        const int leaving=s->stage==HEAVY_LEAVE_BIND;
        if(!s->motion.active){
            gh_actor_motion_bindings b=prefix->motion.b;
            b.effect=s->effect;b.context=s->effect_context;
            b.sound=s->sound;b.sound_context=s->sound_context;
            const size_t row=leaving?0x30:0x28;
            if(!prefix->resource.bytes||prefix->resource.file_extent<row+8)
                return stop(s,leaving?0x28697c:0x2867ac,GH_ACTOR_MOTION_BOUNDS);
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                &s->motion,&prefix->motion,&b,word(prefix->resource.bytes+row),
                word(prefix->resource.bytes+row+4),0,10,0,1);
            if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->motion);
        if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        if(leaving){
            put(p+0x15b0,word(p+0x15b0)&~1u);
            p[0x1560]=0;
            s->stage=HEAVY_LEAVE_STEP;
        }else{
            memmove(p+0x5c0,root->alias_f0,12);
            s->stage=8;
        }
        ++p[0x2f6];
    }
    if(s->stage==8){
        fenv_t env;
        if(!begin(&env))return stop(s,0x2868b0,GH_ACTOR_MOTION_CALLEE);
        float x=add(mul(scalar(root->alias_f0),.99f),mul(scalar(p+0x5c0),.01f));
        float z=add(mul(scalar(root->alias_f0+8),.99f),mul(scalar(p+0x5c8),.01f));
        if(fesetenv(&env)||!isfinite(x)||!isfinite(z))return stop(s,0x2868b0,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x15b0,word(p+0x15b0)|2u);
        put_float(root->alias_f0,x);put_float(root->alias_f0+8,z);
        s->stage=9;
    }
    if(s->stage==9){
        int ended;
        if(!actor->pose.bindings.rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(&prefix->motion,
            *actor->pose.bindings.rate,policy,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->stage=10;
    }
    if(s->stage==10){
        gh_actor_motion_status status=heavy_root_motion_002da9b8(s,prefix);
        if(status)return status;
        s->stage=11;
    }
    if(s->stage==11){
        if(!(word(p+0x15b0)&0x40u)){
            if(p[0x1560]!=5){
                if(scalar(p+0x618)<16){
                    gh_scene_ray_request ray={.mask=1,.flags=0x18};
                    if(!point(root,ray.from)||!point(s->player,ray.to))return stop(s,0x289328,GH_ACTOR_MOTION_BOUNDS);
                    fenv_t env;
                    if(!begin(&env))return stop(s,0x289328,GH_ACTOR_MOTION_CALLEE);
                    ray.from[1]=add(ray.from[1],1);ray.to[1]=add(ray.to[1],1);
                    if(fesetenv(&env))return stop(s,0x289328,GH_ACTOR_MOTION_CALLEE);
                    ray.from[3]=ray.to[3]=1;
                    int hit;
                    if(gh_scene_ray_query_00131e10(actor->pose.bindings.actors,&ray,&hit,&pc))
                        return stop(s,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(hit!=1)p[0x2f6]=2;
                }
                if(!s->nearby)p[0x2f6]=2;
            }
            if(word(p+0x15b0)&8u)p[0x2f6]=2;
            if(scalar(p+0x15bc)<=0)s->stage=HEAVY_TIMER_DRAW;
        }
        if(s->stage==11)s->stage=12;
    }
    if(s->stage==HEAVY_LEAVE_STEP){
        int ended;
        if(!actor->pose.bindings.rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(&prefix->motion,
            *actor->pose.bindings.rate,policy,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        s->stage=ended?HEAVY_LEAVE_HOME:HEAVY_LEAVE_ROOT;
    }
    if(s->stage==HEAVY_LEAVE_HOME){
        float origin[4];
        if(!point(root,origin))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_BOUNDS);
        fenv_t env;
        if(!begin(&env))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
        const float x=sub(scalar(p+0x1590),origin[0]);
        const float y=sub(scalar(p+0x1594),origin[1]);
        const float z=sub(scalar(p+0x1598),origin[2]);
        const float range=add(mul(x,x),mul(z,z));
        if(fesetenv(&env)||!isfinite(range)||!isfinite(y))
            return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
        if(range>=1.0f||fabsf(y)>=1.0f){
            gh_actor_motion_status status=heavy_home_route(s,actor,origin);
            if(status)return status;
            memset(p+0x2f4,0,4);
            p[0x2f5]=4;
            s->stage=HEAVY_LEAVE_ROOT;
        }else{
            memset(p+0x2f4,0,4);
            s->stage=12;
        }
    }
    if(s->stage==HEAVY_LEAVE_ROOT){
        gh_actor_motion_status status=heavy_root_motion_002da9b8(s,prefix);
        if(status)return status;
        s->stage=12;
    }
    /* Original 286928 reloads the timer before the optional 28696C voice. */
    if(s->stage==HEAVY_TIMER_DRAW){
        if(!prefix->bindings.random||gh_game_mt_next_0030f348(prefix->bindings.random,&s->timer_word))
            return stop(s,0x31d000,GH_ACTOR_MOTION_ARGUMENT);
        s->stage=HEAVY_TIMER_CONVERT;
    }
    if(s->stage==HEAVY_TIMER_CONVERT){
        uint32_t timer;
        gh_actor_motion_status status=gh_enemy2a2_mt_timer_reference(s->timer_word,
            GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&timer);
        if(status)return stop(s,0x31d000,status);
        put(p+0x15bc,timer);
        if(s->nearby){
            s->sound_request=(gh_motion_sound_request){.model=&prefix->model.model,
                .actor=root,.bank=1,.program=0x5a};
            s->stage=HEAVY_TIMER_SOUND;
        }else s->stage=12;
    }
    if(s->stage==HEAVY_TIMER_SOUND){
        if(!s->sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        uint32_t handle;
        gh_actor_motion_status status=s->sound(s->sound_context,&s->sound_request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        s->stage=12;
    }
    return GH_ACTOR_MOTION_OK;
}

/* 2890A0 damps the selected model part against the previous root
 * translation, using ema3's native world transform and joint fields. */
static uint32_t heavy_part_spring_002890a0(gh_enemy2a2_init *prefix)
{
    gh_actor_model *model=&prefix->model.model;
    if(model->part_count<=29)return 0;
    gh_actor_part *part=model->parts+29;
    if(!part->bytes)return 0;
    uint8_t *p=prefix->root->bytes;
    float matrix[16],inverse[16],local[4];
    memcpy(matrix,part->bytes+0x80,sizeof(matrix));
    uint32_t pc=0;
    if(gh_actor_matrix_inverse_00147568(matrix,inverse,prefix->bindings.policy,&pc))
        return pc?pc:0x147568;

    fenv_t env;
    if(!begin(&env))return 0x2890a0;
    float carried[3];
    memcpy(carried,p+0x15f0,sizeof(carried));
    const uint8_t *position=prefix->root->alias_f0;
    carried[0]=add(carried[0],sub(scalar(position),scalar(p+0x490)));
    carried[2]=add(carried[2],sub(scalar(position+8),scalar(p+0x498)));
    if(gh_scene_at_apply_world_001508d8(inverse,carried,local)){
        (void)fesetenv(&env);
        return 0x30a2b0;
    }
    const float horizontal=sqrtf(add(mul(local[0],local[0]),mul(local[2],local[2])));
    float angle;
    if(gh_game_angle_001f8180(local[1],horizontal,&angle,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc)){
        (void)fesetenv(&env);
        return pc?pc:0x1f8180;
    }
    const float limit=scalar(&(const uint32_t){0x3f060a92});
    const float speed=scalar(p+0x5a8);
    angle=fminf(limit,fmaxf(-limit,-angle));
    float pitch=add(scalar(part->bytes+0x100),mul(mul(angle,0.5f),speed));
    float impulse=scalar(p+0x1600);
    pitch=add(pitch,mul(impulse,speed));
    if(pitch>limit||pitch< -limit){
        pitch=fminf(limit,fmaxf(-limit,pitch));
        impulse=0;
    }
    impulse=add(mul(impulse,sub(1.0f,mul(speed,0.2f))),mul(mul(-pitch,0.5f),speed));
    const float follow[3]={0,0,0.015f};
    const gh_scene_at_status transform=gh_scene_at_apply_world_001508d8(matrix,follow,local);
    if(fesetenv(&env)||!isfinite(pitch)||!isfinite(impulse))return 0x2890a0;
    if(transform)return 0x30a2b0;
    put_float(part->bytes+0x100,pitch);
    put_float(p+0x1600,impulse);
    memcpy(p+0x15f0,local,12);
    return 0;
}

/* 3C0438 ->287E50. The R500 app9 retains its own cup while the
 * original drinking idle alternates168/16C and170/174. Each external
 * call has a separate continuation: no repeated bind, HP debit or timer
 * decrement when an authored SEQ/voice consumer suspends. */
enum { HEAVY_LOOK_BIND = 160, HEAVY_LOOK_STEP, HEAVY_LOOK_WORLD, HEAVY_LOOK_QUERY };
static gh_actor_motion_status heavy_lookout_00288350(gh_enemy_other_move *s,
                                                     gh_enemy2a2_virtual_init *actor)
{
  gh_enemy2a2_init *prefix = &actor->prefix;
  uint8_t *p = prefix->root->bytes;
  uint32_t pc = 0;
  if (s->stage == 5) {
    if (p[0x2f4] || p[0x2f5] != 11 || p[0x2f6] > 3 || p[0x2f7] || prefix->request.object_kind != 0x2a4 ||
        !gh_enemy2a2_is_later_entry(&prefix->request, prefix->bindings.work->room) ||
        !gh_enemy_entry_model_is_registered_heavy(&prefix->model.model) ||
        gh_game_objects_validate_source(prefix->resource.source.owner, &prefix->resource.source,
                                        prefix->resource.bytes, prefix->resource.file_extent))
      return stop(s, 0x288350, GH_ACTOR_MOTION_UNSUPPORTED);
    if (p[0x2f6] == 1 || p[0x2f6] == 3) {
      const gh_actor_motion *m = &prefix->motion;
      const gh_actor_motion_invocation *c = &m->original_call;
      const size_t row = p[0x2f6] == 1 ? 0x140 : 0x48;
      const gh_object_view *r = &prefix->resource;
      if (r->file_extent < row + 8 || !c->complete || !c->release_previous ||
          c->model != &prefix->model.model || c->resource != r->bytes ||
          c->resource_bytes != r->file_extent || c->start_frame_bits || c->blend_frames != 10 || c->flags ||
          c->motion_offset != word(r->bytes + row) || c->candidate_offset != word(r->bytes + row + 4) ||
          m->motion.offset != c->motion_offset || m->sequence_offset != c->candidate_offset)
        return stop(s, 0x288350, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    s->stage = (p[0x2f6] == 0 || p[0x2f6] == 2) ? HEAVY_LOOK_BIND : HEAVY_LOOK_STEP;
  }
  if (s->stage == HEAVY_LOOK_BIND) {
    const size_t row = p[0x2f6] == 2 ? 0x48 : 0x140;
    const gh_object_view *r = &prefix->resource;
    if (r->file_extent < row + 8)
      return stop(s, 0x2883a0, GH_ACTOR_MOTION_BOUNDS);
    if (!p[0x2f6])
      p[0x1560] = 5;
    if (!s->motion.active) {
      gh_actor_motion_bindings b = prefix->motion.b;
      b.effect = s->effect;
      b.context = s->effect_context;
      b.sound = s->sound;
      b.sound_context = s->sound_context;
      gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
          &s->motion, &prefix->motion, &b, word(r->bytes + row), word(r->bytes + row + 4), 0, 10, 0, 1);
      if (status)
        return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, status);
    }
    gh_actor_motion_status status = gh_actor_motion_call_step_002a8578(&s->motion);
    if (status)
      return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, status);
    if (p[0x2f6] == 2)
      put(p + 0x15b0, word(p + 0x15b0) | 2u);
    ++p[0x2f6];
    s->stage = HEAVY_LOOK_STEP;
  }
  if (s->stage == HEAVY_LOOK_STEP) {
    const unsigned phase = p[0x2f6];
    if (phase == 3)
      put(p + 0x15b0, word(p + 0x15b0) | 1u);
    int ended;
    gh_actor_motion_status status = gh_actor_motion_step_00157c18(
        &prefix->motion, *actor->pose.bindings.rate, prefix->bindings.policy, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    if (phase == 3 && ended) {
      p[0x2f4] = 0;
      p[0x2f5] = 2;
      p[0x2f6] = p[0x2f7] = 0;
    }
    s->nearby = (uint8_t)(phase == 1);
    s->stage = HEAVY_LOOK_WORLD;
  }
  if (s->stage == HEAVY_LOOK_WORLD) {
    gh_actor_motion_status status = heavy_root_motion_002da9b8(s, prefix);
    if (status)
      return status;
    s->stage = s->nearby ? HEAVY_LOOK_QUERY : 12;
  }
  if (s->stage == HEAVY_LOOK_QUERY) {
    int found;
    gh_actor_motion_status status = mode1_lookup_00291010(s, actor, &found);
    if (status)
      return status;
    if (found)
      ++p[0x2f6];
    s->stage = 12;
  }
  return GH_ACTOR_MOTION_OK;
}

enum {
  HEAVY_SCRIPT_BIND = 170,
  HEAVY_SCRIPT_STEP,
  HEAVY_SCRIPT_WORLD,
  HEAVY_SCRIPT_KILL_BIND,
  HEAVY_SCRIPT_MARK,
  HEAVY_SCRIPT_COUNT,
  HEAVY_SCRIPT_FINAL_BIND,
  HEAVY_SCRIPT_SOUND,
  HEAVY_SCRIPT_FINAL_STEP,
  HEAVY_SCRIPT_FINAL_WORLD,
  HEAVY_POSE_BIND,
  HEAVY_POSE_STEP,
  HEAVY_POSE_WORLD
};
static int heavy_later_pose_call(const gh_enemy2a2_init *p, size_t row, unsigned blend)
{
  const gh_object_view *r = &p->resource;
  const gh_actor_motion *m = &p->motion;
  const gh_actor_motion_invocation *c = &m->original_call;
  return r->file_extent >= row + 8 && m->bound && m->complete && m->sequence_valid &&
         m->b.model == &p->model.model && m->b.resource == r->bytes &&
         m->b.resource_bytes == r->file_extent && c->complete && c->release_previous &&
         c->model == &p->model.model && c->resource == r->bytes && c->resource_bytes == r->file_extent &&
         !c->start_frame_bits && c->blend_frames == blend && !c->flags &&
         c->motion_offset == word(r->bytes + row) && c->candidate_offset == word(r->bytes + row + 4) &&
         m->motion.offset == c->motion_offset && m->sequence_offset == c->candidate_offset;
}
/* Original285EB8 table entries0A ->288178 and0C ->2884E0. */
static gh_actor_motion_status heavy_later_pose(gh_enemy_other_move *s, gh_enemy2a2_virtual_init *actor)
{
  gh_enemy2a2_init *pfx = &actor->prefix;
  uint8_t *p = pfx->root->bytes;
  uint32_t pc = 0;
  if (s->stage == 5) {
    const int scripted = p[0x2f5] == 10;
    if (p[0x2f4] || (!scripted && p[0x2f5] != 12) || p[0x2f6] > (scripted ? 3u : 1u) || p[0x2f7] ||
        pfx->request.object_kind != 0x2a8 ||
        !gh_enemy2a2_is_later_entry(&pfx->request, pfx->bindings.work->room) ||
        !gh_enemy_entry_model_is_registered_heavy(&pfx->model.model) ||
        gh_game_objects_validate_source(pfx->resource.source.owner, &pfx->resource.source,
                                        pfx->resource.bytes, pfx->resource.file_extent))
      return stop(s, scripted ? 0x288178 : 0x2884e0, GH_ACTOR_MOTION_UNSUPPORTED);
    if (scripted) {
      if (p[0x2f6] && !heavy_later_pose_call(pfx, p[0x2f6] == 3 ? 0x90 : 0x180, p[0x2f6] == 3 ? 5 : 3))
        return stop(s, 0x288178, GH_ACTOR_MOTION_UNSUPPORTED);
      put_float(p + 0x54c, 3);
      put(p + 0x15b0, word(p + 0x15b0) | 0x10020u);
      if (gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids, pfx->root, 0, &pc))
        return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
      s->stage = p[0x2f6] == 0   ? HEAVY_SCRIPT_BIND
                 : p[0x2f6] == 1 ? HEAVY_SCRIPT_STEP
                 : p[0x2f6] == 2 ? HEAVY_SCRIPT_KILL_BIND
                                 : HEAVY_SCRIPT_FINAL_STEP;
    } else {
      if (p[0x2f6] && !heavy_later_pose_call(pfx, 0xd8, 10))
        return stop(s, 0x2884e0, GH_ACTOR_MOTION_UNSUPPORTED);
      s->stage = p[0x2f6] ? HEAVY_POSE_STEP : HEAVY_POSE_BIND;
    }
  }
  if (s->stage == HEAVY_SCRIPT_BIND || s->stage == HEAVY_SCRIPT_KILL_BIND ||
      s->stage == HEAVY_SCRIPT_FINAL_BIND || s->stage == HEAVY_POSE_BIND) {
    const unsigned incoming = s->stage;
    const size_t row = incoming == HEAVY_SCRIPT_BIND         ? 0x180
                       : incoming == HEAVY_SCRIPT_KILL_BIND  ? 0x188
                       : incoming == HEAVY_SCRIPT_FINAL_BIND ? 0x90
                                                             : 0xd8;
    const unsigned blend = incoming == HEAVY_SCRIPT_BIND || incoming == HEAVY_SCRIPT_KILL_BIND ? 3
                           : incoming == HEAVY_SCRIPT_FINAL_BIND                               ? 5
                                                                                               : 10;
    const gh_object_view *r = &pfx->resource;
    if (r->file_extent < row + 8)
      return stop(s, 0x288178, GH_ACTOR_MOTION_BOUNDS);
    if (!s->motion.active) {
      gh_actor_motion_bindings b = pfx->motion.b;
      b.effect = s->effect;
      b.context = s->effect_context;
      b.sound = s->sound;
      b.sound_context = s->sound_context;
      gh_actor_motion_status status = gh_actor_motion_call_open_parameters_002a8578(
          &s->motion, &pfx->motion, &b, word(r->bytes + row), word(r->bytes + row + 4), 0, blend, 0, 1);
      if (status)
        return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, status);
    }
    gh_actor_motion_status status = gh_actor_motion_call_step_002a8578(&s->motion);
    if (status)
      return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, status);
    if (incoming == HEAVY_SCRIPT_KILL_BIND) {
      s->motion = (gh_actor_motion_call){0};
      s->stage = HEAVY_SCRIPT_MARK;
    } else if (incoming == HEAVY_SCRIPT_FINAL_BIND)
      s->stage = HEAVY_SCRIPT_SOUND;
    else {
      ++p[0x2f6];
      s->stage = incoming == HEAVY_SCRIPT_BIND ? HEAVY_SCRIPT_STEP : HEAVY_POSE_STEP;
    }
  }
  if (s->stage == HEAVY_SCRIPT_MARK) {
    gh_actor_motion_status status = heavy_mark_room(s, pfx);
    if (status)
      return status;
    s->stage = HEAVY_SCRIPT_COUNT;
  }
  if (s->stage == HEAVY_SCRIPT_COUNT) {
    if (s->death_save.bytes) {
      if (s->death_save.size < GH_CORE_SAVE_BYTES)
        return stop(s, 0x1fbee8, GH_ACTOR_MOTION_BOUNDS);
      put_half(s->death_save.bytes + 0x96, (uint16_t)(half(s->death_save.bytes + 0x96) + 1));
      put_half(s->death_save.bytes + 0xbb6, (uint16_t)(half(s->death_save.bytes + 0xbb6) + 1));
    }
    s->stage = HEAVY_SCRIPT_FINAL_BIND;
    return heavy_later_pose(s, actor);
  }
  if (s->stage == HEAVY_SCRIPT_SOUND) {
    if (!s->sound)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_UNSUPPORTED);
    if (!s->sound_request.model)
      s->sound_request = (gh_motion_sound_request){
          .model = &pfx->model.model, .actor = pfx->root, .bank = 1, .program = 0x5f};
    uint32_t handle;
    gh_actor_motion_status status = s->sound(s->sound_context, &s->sound_request, &handle, &pc);
    if (status)
      return stop(s, pc ? pc : 0x2cba48, status);
    ++p[0x2f6];
    s->stage = HEAVY_SCRIPT_FINAL_STEP;
  }
  if (s->stage == HEAVY_SCRIPT_STEP || s->stage == HEAVY_SCRIPT_FINAL_STEP || s->stage == HEAVY_POSE_STEP) {
    const unsigned incoming = s->stage;
    int ended;
    gh_actor_motion_status status = gh_actor_motion_step_00157c18(&pfx->motion, *actor->pose.bindings.rate,
                                                                  pfx->bindings.policy, &ended, &pc);
    if (status)
      return stop(s, pc ? pc : 0x157c18, status);
    if (incoming == HEAVY_SCRIPT_FINAL_STEP && ended) {
      p[0x2f4] = 2;
      p[0x2f5] = 2;
      p[0x2f6] = p[0x2f7] = 0;
    }
    s->stage = incoming == HEAVY_SCRIPT_STEP         ? HEAVY_SCRIPT_WORLD
               : incoming == HEAVY_SCRIPT_FINAL_STEP ? HEAVY_SCRIPT_FINAL_WORLD
                                                     : HEAVY_POSE_WORLD;
  }
  if (s->stage == HEAVY_SCRIPT_WORLD || s->stage == HEAVY_SCRIPT_FINAL_WORLD ||
      s->stage == HEAVY_POSE_WORLD) {
    const unsigned incoming = s->stage;
    gh_actor_motion_status status = heavy_root_motion_002da9b8(s, pfx);
    if (status)
      return status;
    if (incoming == HEAVY_SCRIPT_WORLD && (word(p + 0x15b0) & 8u)) {
      put_half(p + 0x54a, 0);
      p[0x2f6] = 2;
    }
    s->stage = 12;
  }
  return GH_ACTOR_MOTION_OK;
}

enum { HEAVY_CHEER_BIND = 150, HEAVY_CHEER_STEP };
static gh_actor_motion_status heavy_cheer_002880c8(gh_enemy_other_move *s, gh_enemy2a2_virtual_init *actor)
{
  gh_enemy2a2_init *pfx = &actor->prefix;
  gh_title_player_view *root = pfx->root;
  uint8_t *p = root->bytes;
  uint32_t pc = 0;
  if (s->stage == 5) {
    const gh_object_view *r = &pfx->resource;
    if (p[0x2f4] || p[0x2f5] != 9 || p[0x2f6] > 1 || p[0x2f7] || pfx->request.object_kind != 0x2a7 ||
        !gh_enemy2a2_is_later_entry(&pfx->request, pfx->bindings.work->room) ||
        !gh_enemy_entry_model_is_registered_heavy(&pfx->model.model) || !r->source.owner ||
        gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
      return stop(s, 0x2880c8, GH_ACTOR_MOTION_UNSUPPORTED);
    if (p[0x2f6]) {
      const gh_actor_motion *m = &pfx->motion;
      const gh_actor_motion_invocation *c = &m->original_call;
      if (!c->complete || c->release_previous || c->model != &pfx->model.model || c->resource != r->bytes ||
          c->resource_bytes != r->file_extent || c->start_frame_bits || c->blend_frames != 3 || c->flags ||
          c->motion_offset != word(r->bytes + 0x168) || c->candidate_offset != word(r->bytes + 0x16c))
        return stop(s, 0x2880c8, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    put(p + 0x15b0, word(p + 0x15b0) | 0x10020u);
    put_float(p + 0x54c, 3.0f);
    if (gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids, root, 0, &pc))
      return stop(s, pc ? pc : 0x1351d8, GH_ACTOR_MOTION_UNSUPPORTED);
    s->stage = p[0x2f6] ? HEAVY_CHEER_STEP : HEAVY_CHEER_BIND;
  }
  if (s->stage == HEAVY_CHEER_BIND) {
    if (!s->motion.active) {
      gh_actor_motion_bindings b = pfx->motion.b;
      b.effect = s->effect;
      b.context = s->effect_context;
      b.sound = s->sound;
      b.sound_context = s->sound_context;
      const gh_object_view *r = &pfx->resource;
      if (r->file_extent < 0x170)
        return stop(s, 0x288128, GH_ACTOR_MOTION_BOUNDS);
      gh_actor_motion_status e = gh_actor_motion_call_open_parameters_002a8578(
          &s->motion, &pfx->motion, &b, word(r->bytes + 0x168), word(r->bytes + 0x16c), 0, 3, 0, 0);
      if (e)
        return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, e);
    }
    gh_actor_motion_status e = gh_actor_motion_call_step_002a8578(&s->motion);
    if (e)
      return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, e);
    p[0x2f6]++;
    s->stage = HEAVY_CHEER_STEP;
  }
  if (s->stage == HEAVY_CHEER_STEP) {
    int ended;
    gh_actor_motion_status e = gh_actor_motion_step_00157c18(&pfx->motion, *actor->pose.bindings.rate,
                                                             pfx->bindings.policy, &ended, &pc);
    if (e)
      return stop(s, pc ? pc : 0x157c18, e);
    s->stage = 12;
  }
  return GH_ACTOR_MOTION_OK;
}

enum { HEAVY_DRINK_SOLID=130,HEAVY_DRINK_BIND,HEAVY_DRINK_STEP,
       HEAVY_DRINK_SINK,HEAVY_DRINK_TIMER_A,HEAVY_DRINK_VOICE_A,
       HEAVY_DRINK_RANDOM_A,HEAVY_DRINK_TIMER_B,HEAVY_DRINK_VOICE_B,
       HEAVY_DRINK_RANDOM_B };
static gh_actor_motion_status heavy_drinking_00287e50(gh_enemy_other_move *s,
 gh_enemy2a2_virtual_init *actor)
{
 gh_enemy2a2_init *prefix=&actor->prefix;gh_title_player_view *root=prefix->root;
 uint8_t *p=root->bytes;uint32_t pc=0;
 if(s->stage==5){
  if(!gh_enemy2a2_is_r500_entry(&prefix->request,prefix->bindings.work->room)||
     !gh_enemy_entry_model_is_registered_heavy(&prefix->model.model)||
     half(p+0x640)!=10||word(p+0x564)!=0x2a2||p[0x2f6]>3)
   return stop(s,0x287e50,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x15b0,word(p+0x15b0)|0x10000u);put_float(p+0x54c,3.0f);
  s->stage=HEAVY_DRINK_SOLID;
 }
 if(s->stage==HEAVY_DRINK_SOLID){
  if(gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids,root,0,&pc))
   return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x258,word(p+0x258)|0x80000000u);
  s->stage=(p[0x2f6]&1u)?HEAVY_DRINK_STEP:HEAVY_DRINK_BIND;
 }
 if(s->stage==HEAVY_DRINK_BIND){
  const gh_object_view *r=&prefix->resource;const size_t pair=p[0x2f6]==2?0x170:0x168;
  if(!r->bytes||!r->file_extent_known||r->file_extent>r->size||r->file_extent<pair+8||
     prefix->motion.b.resource!=r->bytes)return stop(s,0x287e50,GH_ACTOR_MOTION_BOUNDS);
  if(!s->motion.active){gh_actor_motion_bindings b=prefix->motion.b;
   b.effect=s->effect;b.context=s->effect_context;b.sound=s->sound;b.sound_context=s->sound_context;
   gh_actor_motion_status x=gh_actor_motion_call_open_parameters_002a8578(&s->motion,
    &prefix->motion,&b,word(r->bytes+pair),word(r->bytes+pair+4),0,3,0,1);
   if(x)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,x);
  }
  gh_actor_motion_status x=gh_actor_motion_call_step_002a8578(&s->motion);
  if(x)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,x);
  if(p[0x2f6]==2)put_half(p+0x54a,(uint16_t)(half(p+0x54a)-50u));
  ++p[0x2f6];s->stage=HEAVY_DRINK_STEP;
 }
 if(s->stage==HEAVY_DRINK_STEP){
  if(!actor->pose.bindings.rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
  int ended;gh_actor_motion_status x=gh_actor_motion_step_00157c18(&prefix->motion,
   *actor->pose.bindings.rate,prefix->bindings.policy,&ended,&pc);
  if(x)return stop(s,pc?pc:0x157c18,x);
  if(p[0x2f6]==3&&ended)p[0x2f6]=0;
  s->stage=HEAVY_DRINK_SINK;
 }
 if(s->stage==HEAVY_DRINK_SINK){
  if((int16_t)half(p+0x54a)<=0){
   fenv_t env;if(!begin(&env))return stop(s,0x287f88,GH_ACTOR_MOTION_CALLEE);
   const float y=sub(scalar(root->alias_f0+4),mul(scalar(p+0x5a8),.1f));
   if(fesetenv(&env)||!isfinite(y))return stop(s,0x287f88,GH_ACTOR_MOTION_UNSUPPORTED);
   put_float(root->alias_f0+4,y);
   if(y < -5.0f){p[0x2f4]=2;p[0x2f5]=2;p[0x2f6]=p[0x2f7]=0;}
  }
  s->stage=HEAVY_DRINK_TIMER_A;
 }
 for(unsigned which=0;which<2;which++){
  const unsigned timer_stage=which?HEAVY_DRINK_TIMER_B:HEAVY_DRINK_TIMER_A;
  const unsigned voice_stage=which?HEAVY_DRINK_VOICE_B:HEAVY_DRINK_VOICE_A;
  const unsigned random_stage=which?HEAVY_DRINK_RANDOM_B:HEAVY_DRINK_RANDOM_A;
  const size_t offset=which?0x604:0x600;
  if(s->stage==timer_stage){
   fenv_t env;const float previous=scalar(p+offset),rate=scalar(p+0x5a8);
   if(!isfinite(previous)||!isfinite(rate)||!begin(&env))return stop(s,0x287fe0,GH_ACTOR_MOTION_UNSUPPORTED);
   const float timer=sub(previous,rate);
   if(fesetenv(&env)||!isfinite(timer))return stop(s,0x287fe0,GH_ACTOR_MOTION_CALLEE);
   put_float(p+offset,timer);
   if(timer<=0){s->sound_request=(gh_motion_sound_request){.model=&prefix->model.model,
     .actor=root,.bank=2,.program=which?0x51:0x60};s->stage=(uint8_t)voice_stage;}
   else s->stage=which?12:HEAVY_DRINK_TIMER_B;
  }
  if(s->stage==voice_stage){
   if(!s->sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
   uint32_t handle;gh_actor_motion_status x=s->sound(s->sound_context,&s->sound_request,&handle,&pc);
   if(x)return stop(s,pc?pc:0x2cba48,x);
   s->stage=(uint8_t)random_stage;
  }
  if(s->stage==random_stage){
   fenv_t env;if(!prefix->bindings.random||!begin(&env))return stop(s,0x31d000,GH_ACTOR_MOTION_UNSUPPORTED);
   uint32_t raw;if(gh_game_mt_next_0030f348(prefix->bindings.random,&raw)){
    (void)fesetenv(&env);return stop(s,0x31d000,GH_ACTOR_MOTION_ARGUMENT);}
   const uint32_t bits=gh_frame_unit_bits_0030f518_word(raw);
   const float timer=add(mul(scalar(&bits),which?4.0f:60.0f),which?8.0f:90.0f);
   if(fesetenv(&env))return stop(s,0x31d000,GH_ACTOR_MOTION_CALLEE);
   put_float(p+offset,timer);s->stage=which?12:HEAVY_DRINK_TIMER_B;
  }
 }
 return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status heavy_move_tail(gh_enemy_other_move *s,gh_enemy2a2_virtual_init *actor)
{
    gh_enemy2a2_init *prefix=&actor->prefix;
    gh_title_player_view *root=prefix->root;
    gh_actor_model *model=&prefix->model.model;
    uint8_t *p=root->bytes;
    const gh_static_transform_policy policy=prefix->bindings.policy;
    uint32_t pc=0;
    if(s->stage==12){
        /* 2856C0 owns its opacity below. It does not call 2A87E8: that
         * unrelated camera helper would overwrite 288C98's death fade. */
        s->stage=13;
    }
    if(s->stage==13){
        const uint32_t move_flags=word(p+0x15b0);
        uint32_t flags=word(p+0x250)&~2u;
        const int faded=scalar(p+0x618)>900&&(move_flags&1u)&&p[0x1604]&&!(move_flags&16u);
        if(half(p+0x2f4)!=0x0202){
            float alpha=scalar(p+0x24c);
            fenv_t env;
            if(!isfinite(alpha)||!begin(&env))return stop(s,0x2859a0,GH_ACTOR_MOTION_CALLEE);
            alpha=faded?sub(alpha>1?1:alpha,.1f):add(alpha,.1f);
            if(fesetenv(&env)||!isfinite(alpha))return stop(s,0x2859a0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(faded){if(alpha<=.15f){flags=(flags|2u)&~16u;alpha=0;}else flags|=16u;}
            else if(alpha>=1){alpha=1;flags&=~16u;}else flags|=16u;
            if(move_flags&16u){alpha=1;flags&=~16u;}
            put_float(p+0x24c,alpha);
        }
        if(p[0x623])flags|=2u;
        put(p+0x250,flags);
        if(!point(root,s->old))return stop(s,0x285a40,GH_ACTOR_MOTION_BOUNDS);
        s->stage=faded?31:14;
    }
    if(s->stage==31){
        if(gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids,root,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=20;
    }
    if(s->stage==14){
        if(half(p+0x3ae))return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(gh_actor_model_update_hierarchy_00149eb8(model,policy))
            return stop(s,model->frontier?model->frontier:0x149eb8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=15;
    }
    if(s->stage==15){
        gh_motion_solve_bindings b={.model=model,.work=prefix->bindings.work,.actors=actor->pose.bindings.actors,
            .ik_globals=prefix->bindings.ik,.atan_coeff=actor->pose.bindings.atan_coeff};
        gh_actor_motion_status status=gh_actor_motion_solve_00152a20(&s->solve,&b,policy,&pc);
        if(status)return stop(s,pc?pc:0x152a20,status);
        s->stage=16;
    }
    if(s->stage==16){
        if(gh_actor_finish_model_resume_0014a038(&s->finish,model,policy))
            return stop(s,model->frontier?model->frontier:0x14a038,GH_ACTOR_MOTION_UNSUPPORTED);
        /* 2890CC selects the same joint for the EMA3 escape actors. */
        if ((prefix->bindings.work->room == 0x101 && gh_enemy2a2_is_r101_entry(&prefix->request)) ||
            (((prefix->bindings.work->room == 0x200 && gh_enemy2a2_is_r200_entry(&prefix->request)) ||
              gh_enemy2a2_is_r205_entry(&prefix->request,prefix->bindings.work->room) ||
              gh_enemy2a2_is_r408_entry(&prefix->request,prefix->bindings.work->room)) &&
             word(p + 0x564) == 0x2a7)) {
          pc = heavy_part_spring_002890a0(prefix);
          if (pc)
            return stop(s, pc, GH_ACTOR_MOTION_UNSUPPORTED);
        } else if (word(p + 0x564) == 0x2a7 || word(p + 0x564) == 0x2ab) {
          return stop(s, 0x2890a0, GH_ACTOR_MOTION_UNSUPPORTED);
        }
        s->stage=17;
    }
    if(s->stage==17){
        int hit;
        if(gh_collision_solid_step_resume_001348e8(actor->pose.bindings.solids,root,policy,&s->solid,&hit,&pc))
            return stop(s,pc?pc:0x1348e8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=18;
    }
    s->sphere.work=prefix->bindings.work;
    gh_player_terrain_bindings terrain={actor->pose.bindings.actors,root,gh_terrain_sphere_query_001321d8,&s->sphere};
    if(s->stage==18){
        if(!(word(p+0x15b0)&0x30u)){
            float position[3];int hit;
            if(gh_player_terrain_wall_00132da0(&s->wall,&terrain,.4f,0,position,NULL,0,NULL,&hit,&pc))
                return stop(s,pc?pc:0x132da0,GH_ACTOR_MOTION_UNSUPPORTED);
            if(hit){put_float(root->alias_f0,position[0]);put_float(root->alias_f0+8,position[2]);}
        }
        s->stage=19;
    }
    if(s->stage==19){
        if(!(word(p+0x15b0)&0x10000u)){
            float position[3],normal[3];int hit;
            if(gh_player_terrain_floor_001329c0(&s->floor,&terrain,10,position,normal,&s->report,&hit,&pc))
                return stop(s,pc?pc:0x1329c0,GH_ACTOR_MOTION_UNSUPPORTED);
            fenv_t env;
            if(!begin(&env))return stop(s,0x285b60,GH_ACTOR_MOTION_CALLEE);
            const float velocity=sub(scalar(p+0x15b8),scalar(p+0x15b4));
            const float y=scalar(root->alias_f0+4),next=add(y,velocity),floor=hit?position[1]:y;
            if(fesetenv(&env)||!isfinite(velocity)||!isfinite(next)||!isfinite(floor))
                return stop(s,0x285b60,GH_ACTOR_MOTION_UNSUPPORTED);
            put_float(p+0x15b8,next<floor?0:velocity);
            put_float(root->alias_f0+4,next<floor?floor:next);
        }
        s->stage=20;
    }
    float now[3],delta[3];fenv_t env;
    if(!point(root,now)||!begin(&env))return stop(s,0x285bd0,GH_ACTOR_MOTION_UNSUPPORTED);
    for(unsigned i=0;i<3;i++)delta[i]=sub(now[i],s->old[i]);
    if(fesetenv(&env))return stop(s,0x285bd0,GH_ACTOR_MOTION_CALLEE);
    memcpy(p+0x550,delta,12);
    memcpy(p+0x490,now,12);
    return finished(s);
}

enum { HEAVY_DEATH_DISPATCH=100,HEAVY_DEATH_SOLID,HEAVY_DEATH_MARK,HEAVY_DEATH_COUNT,
       HEAVY_DEATH_BIND,HEAVY_DEATH_SOUND,HEAVY_DEATH_STEP,HEAVY_DEATH_ROTATE,
       HEAVY_DEATH_TRANSLATE,HEAVY_DEATH_FADE,HEAVY_DEATH_RELEASE };

/* Original 288930 dispatch, 288B78 death motion, and 288C98 fade/release. */
static gh_actor_motion_status heavy_death(gh_enemy_other_move *s,gh_enemy2a2_virtual_init *actor)
{
    gh_enemy2a2_init *prefix=&actor->prefix;
    gh_title_player_view *root=prefix->root;
    uint8_t *p=root->bytes;
    uint32_t pc=0;
    if(s->stage==5)s->stage=HEAVY_DEATH_DISPATCH;
    if(s->stage==HEAVY_DEATH_DISPATCH){
        const uint32_t held=word(p+0x15c4);
        if(held){
            void *object=NULL;
            if(!s->target_bindings||!s->offer_factory||gh_room_object_lookup(s->target_bindings->pools,
               held,GH_ROOM_OBJECT_OM,s->offer_factory,&object)||!object)
                return stop(s,0x1c2490,GH_ACTOR_MOTION_UNSUPPORTED);
            gh_om_object *item=object;
            if(!item->view.bytes||item->view.size<0x664)return stop(s,0x1c2490,GH_ACTOR_MOTION_BOUNDS);
            if(!item->view.bytes[0x660])put(item->view.bytes+0x630,0);
            put(p+0x15c4,0);
        }
        if(p[0x2f5]>=3)p[0x2f5]=0;
        if(p[0x2f5]!=1&&p[0x2f5]!=2)return stop(s,0x288a58,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=p[0x2f5]==1?HEAVY_DEATH_SOLID:HEAVY_DEATH_FADE;
    }
    if(s->stage==HEAVY_DEATH_SOLID){
        if(gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids,root,0,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        put_float(p+0x54c,3);
        s->stage=p[0x2f6]==0?HEAVY_DEATH_MARK:p[0x2f6]==1?HEAVY_DEATH_STEP:12;
    }
    if(s->stage==HEAVY_DEATH_MARK){
        gh_actor_motion_status status=heavy_mark_room(s,prefix);
        if(status)return status;
        s->stage=HEAVY_DEATH_COUNT;
    }
    if(s->stage==HEAVY_DEATH_COUNT){
        /* Original 1FBEE8: null data is a no-op; both fields wrap at 16 bits. */
        if(s->death_save.bytes){
            if(s->death_save.size<GH_CORE_SAVE_BYTES)return stop(s,0x1fbee8,GH_ACTOR_MOTION_BOUNDS);
            put_half(s->death_save.bytes+0x96,(uint16_t)(half(s->death_save.bytes+0x96)+1));
            put_half(s->death_save.bytes+0xbb6,(uint16_t)(half(s->death_save.bytes+0xbb6)+1));
        }
        s->stage=HEAVY_DEATH_BIND;
    }
    if(s->stage==HEAVY_DEATH_BIND){
        const gh_object_view *r=&prefix->resource;
        if(!r->bytes||!r->file_extent_known||r->file_extent<0x138||r->file_extent>r->size)
            return stop(s,0x288bd8,GH_ACTOR_MOTION_BOUNDS);
        if(!s->motion.active){
            gh_actor_motion_bindings b=prefix->motion.b;
            b.effect=s->effect;b.context=s->effect_context;b.sound=s->sound;b.sound_context=s->sound_context;
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(&s->motion,
                &prefix->motion,&b,word(r->bytes+0x130),word(r->bytes+0x134),0,5,0,1);
            if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        }
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(&s->motion);
        if(status)return stop(s,s->motion.frontier?s->motion.frontier:0x2a8578,status);
        s->stage=HEAVY_DEATH_SOUND;
    }
    if(s->stage==HEAVY_DEATH_SOUND){
        if(!s->sound)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
        if(!s->sound_request.model)s->sound_request=(gh_motion_sound_request){
            .model=&prefix->model.model,.actor=root,.bank=1,.program=0x5f};
        uint32_t handle;
        gh_actor_motion_status status=s->sound(s->sound_context,&s->sound_request,&handle,&pc);
        if(status)return stop(s,pc?pc:0x2cba48,status);
        ++p[0x2f6];s->stage=HEAVY_DEATH_STEP;
    }
    if(s->stage==HEAVY_DEATH_STEP){
        if(!actor->pose.bindings.rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(&prefix->motion,
            *actor->pose.bindings.rate,prefix->bindings.policy,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(ended){p[0x2f4]=2;p[0x2f5]=2;p[0x2f6]=0;p[0x2f7]=0;s->stage=12;}
        else s->stage=HEAVY_DEATH_ROTATE;
    }
    if(s->stage==HEAVY_DEATH_ROTATE){
        if(gh_player_root_rotation_0014f9f0(root,prefix->bindings.work,prefix->bindings.policy,&pc))
            return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=HEAVY_DEATH_TRANSLATE;
    }
    if(s->stage==HEAVY_DEATH_TRANSLATE){
        if(gh_player_root_translation_0014f928(root,prefix->bindings.work,prefix->bindings.policy,&pc))
            return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=12;
    }
    if(s->stage==HEAVY_DEATH_FADE){
        put_float(p+0x54c,3);
        if(!p[0x2f6]){
            gh_actor_motion_status status=heavy_mark_room(s,prefix);
            if(status)return status;
            ++p[0x2f6];
        }
        if(p[0x2f6]==1){
            fenv_t env;
            const float alpha=scalar(p+0x24c);
            if(!isfinite(alpha)||!begin(&env))return stop(s,0x288cf0,GH_ACTOR_MOTION_CALLEE);
            float next=sub(alpha,.1f);
            if(fesetenv(&env))return stop(s,0x288cf0,GH_ACTOR_MOTION_CALLEE);
            if(next<=0){next=0;s->stage=HEAVY_DEATH_RELEASE;}else s->stage=12;
            put_float(p+0x24c,next);
        }else s->stage=12;
    }
    if(s->stage==HEAVY_DEATH_RELEASE){
        if(!s->death_release)return stop(s,0x290770,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=s->death_release(s->death_context,s->actor_handle,&pc);
        if(status)return stop(s,pc?pc:0x290770,status);
        ++p[0x2f6];s->stage=12;
    }
    return GH_ACTOR_MOTION_OK;
}

/*285C58: the heavy/civilian Take applies five times the original
 * Give power, then emits bank0:0A and the actual part4 CORE58:10.
 * Keep mutation, sound and positioned birth separate across retries. */
static gh_actor_motion_status heavy_hit_00285c58(gh_enemy_other_move *s, gh_enemy2a2_virtual_init *actor)
{
  gh_enemy2a2_init *prefix = &actor->prefix;
  gh_title_player_view *root = prefix->root;
  uint8_t *p = root->bytes;
  gh_actor_model *model = &prefix->model.model;
  uint32_t pc = 0;
  gh_hitarea_object *hit = &actor->pose.hitarea;
  if (s->stage == GH_OTHER_HIT_BEGIN) {
    gh_title_player_view *owner = NULL;
    const gh_title_player_view *source = NULL;
    if (!actor->pose.hitarea_created || !hit->bytes || hit->size < 0x64 || hit->fallback ||
        hit->group != 2 || hit->state != actor->pose.bindings.init ||
        gh_hitarea_object_actor(hit, &owner) || owner != root ||
        gh_hitarea_object_last_hit_actor(hit, &source) || !source || !source->bytes ||
        source->size < 0x300 || !gh_enemy_entry_model_is_registered_heavy(model))
      return stop(s, 0x285c58, GH_ACTOR_MOTION_UNSUPPORTED);
    s->hit_source_kind = half(source->bytes + 0x2fe);
    const unsigned effect = half(hit->bytes + 0x46);
    const int normal = effect >= 1 && effect <= 0x36 && effect != 0x24 && effect != 0x28;
    const int player_hit = s->hit_source_kind == 0x100 || normal;
    put_float(p + 0x54c, normal ? 3.0f : 15.0f);
    if (scalar(p + 0x15c0) <= 0 && player_hit)
      put(p + 0x15b0, word(p + 0x15b0) | 0x40u);
    const int32_t hp = (int16_t)half(p + 0x54a), maximum = (int16_t)half(p + 0x548);
    int32_t next = (int32_t)((uint32_t)hp - 5u * word(hit->bytes + 0x4c));
    if (next <= 0)
      next = 0;
    else if (next >= maximum)
      next = maximum;
    put_half(p + 0x54a, (uint16_t)next);
    s->sound_request = (gh_motion_sound_request){.model = model, .actor = root, .bank = 0, .program = 10};
    s->stage = GH_OTHER_HIT_SOUND;
  }
  if (s->stage == GH_OTHER_HIT_SOUND) {
    uint32_t handle = 0;
    if (!s->sound)
      return stop(s, 0x2cba48, GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion_status status = s->sound(s->sound_context, &s->sound_request, &handle, &pc);
    if (status)
      return stop(s, pc ? pc : 0x2cba48, status);
    s->stage = GH_OTHER_HIT_EFFECT;
  }
  if (s->stage == GH_OTHER_HIT_EFFECT) {
    if (model->part_count > 4) {
      const gh_actor_part *part = NULL;
      if (gh_actor_model_part_at(model, 4, &part) || !part || !part->alias_f0)
        return stop(s, 0x285dd8, GH_ACTOR_MOTION_UNSUPPORTED);
      if (!s->landing_effect.active) {
        uint32_t xyz[3];
        memcpy(xyz, part->alias_f0, sizeof xyz);
        if (gh_effect_create_enemy_impact_begin_00306838(&s->landing_effect, xyz))
          return stop(s, 0x306838, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      if (!s->create_effect)
        return stop(s, 0x306838, GH_ACTOR_MOTION_UNSUPPORTED);
      if (s->create_effect(s->create_effect_context, &s->landing_effect, model, &pc) ||
          !s->landing_effect.complete)
        return stop(s, pc ? pc : 0x306838, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    s->stage = GH_OTHER_HIT_FINISH;
  }
  if (s->stage == GH_OTHER_HIT_FINISH) {
    if (s->hit_source_kind >= 0x200 && s->hit_source_kind < 0x300)
      put_float(p + 0x54c, 8.0f);
    const int strong = (half(p + 0x3ac) & 2u) != 0;
    if ((int16_t)half(p + 0x54a) <= 0) {
      p[0x2f4] = 2;
      p[0x2f5] = (uint8_t)strong;
    } else {
      p[0x2f4] = 1;
      p[0x2f5] = (uint8_t)(strong || !!(word(p + 0x15b0) & 2u));
    }
    p[0x2f6] = p[0x2f7] = 0;
    s->stage = 1;
  }
  return GH_ACTOR_MOTION_OK;
}

#include "game_enemy_other_r408_switch.inc"

#include "game_enemy_ema5_move.inc"

gh_actor_motion_status gh_enemy2a2_move_002856c0(gh_enemy_other_move *s,
    gh_enemy2a2_virtual_init *actor,const gh_title_player_view *player)
{
    if(actor&&actor->prefix.bindings.work&&
       gh_enemy_ema5_is_entry(&actor->prefix.request,actor->prefix.bindings.work->room))
      return gh_enemy_ema5_move_00289e38(s,actor,player);
    if(!s||!actor||!actor->final.complete||!actor->prefix.root||
       !actor->prefix.bindings.work||!actor->pose.bindings.solids||!player||
       !player->alias_f0||!actor->prefix.root->alias_f0)
        return GH_ACTOR_MOTION_ARGUMENT;
    if(s->owner&&(s->owner!=actor||s->player!=player))return GH_ACTOR_MOTION_BUSY;
    if(s->original_returned)return GH_ACTOR_MOTION_OK;
    s->owner=actor;
    s->player=player;
    s->frontier=0;
    gh_title_player_view *root=actor->prefix.root;
    uint8_t *p=root->bytes;
    const gh_boot_work *work=actor->prefix.bindings.work;
    if(!s->stage){
        if(word((const uint8_t*)work+0x5d8)&0x40000000u)return finished(s);
        fenv_t env;
        if(!begin(&env))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_CALLEE);
        float x=sub(scalar(player->alias_f0),scalar(root->alias_f0));
        float z=sub(scalar(player->alias_f0+8),scalar(root->alias_f0+8));
        float range=add(mul(x,x),mul(z,z));
        if(fesetenv(&env)||!isfinite(range))return stop(s,0x1f7eb0,GH_ACTOR_MOTION_UNSUPPORTED);
        put_float(p+0x618,range);
        s->stage=1;
    }
    if(s->stage>=GH_OTHER_HIT_BEGIN&&s->stage<=GH_OTHER_HIT_FINISH){
        gh_actor_motion_status status=heavy_hit_00285c58(s,actor);if(status)return status;
    }
    if(s->stage==1){
        if((int16_t)half(p+0x54a)>0){
            gh_hitarea_object *hit=&actor->pose.hitarea;
            if(word(p+0x670)||!actor->pose.hitarea_created||!hit->bytes)
                return stop(s,0x285c58,GH_ACTOR_MOTION_UNSUPPORTED);
            if ((word(hit->bytes + 0x60) & 1u) && scalar(p + 0x54c) <= 0) {
              s->stage = GH_OTHER_HIT_BEGIN;
              gh_actor_motion_status status = heavy_hit_00285c58(s, actor);
              if (status)
                return status;
            }
        }
        put(p+0x15b0,word(p+0x15b0)&0xfffeffddu);
        s->stage=2;
    }
    if(s->stage==2){
        uint32_t pc=0;
        if(gh_collision_solid_set_enabled_001351d8(actor->pose.bindings.solids,root,1,&pc))
            return stop(s,pc?pc:0x1351d8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=3;
    }
    if(s->stage==3){
        const float rate=scalar(p+0x5a8),timer_a=scalar(p+0x15bc),timer_b=scalar(p+0x15c0);
        fenv_t env;
        if(!isfinite(rate)||!isfinite(timer_a)||!isfinite(timer_b)||!begin(&env))
            return stop(s,0x285728,GH_ACTOR_MOTION_UNSUPPORTED);
        if(timer_a>0)put_float(p+0x15bc,sub(timer_a,rate));
        if(timer_b>0)put_float(p+0x15c0,sub(timer_b,rate));
        if(fesetenv(&env))return stop(s,0x285728,GH_ACTOR_MOTION_CALLEE);
        s->stage=4;
    }
    if(s->stage==4){
        int found;
        gh_actor_motion_status status=mode1_lookup_00291010(s,actor,&found);
        if(status)return status;
        if(found)put(p+0x15c0,0x43160000u);
        put(p+0x600,word(p+0x600)&0x7fffffffu);
        s->stage=5;
    }
    if ((s->stage == 5 && !p[0x2f4] && p[0x2f5] == 7 &&
         gh_enemy2a2_is_r408_entry(&actor->prefix.request, work->room)) ||
        (s->stage >= R408_SW_BIND && s->stage <= R408_SW_TIMER)) {
      gh_actor_motion_status z = heavy_r408_switch_002873b8(s, actor);
      if (z)
        return z;
    } else if ((s->stage == 5 && p[0x2f4] == 2) ||
               (s->stage >= HEAVY_DEATH_DISPATCH && s->stage <= HEAVY_DEATH_RELEASE)) {
      gh_actor_motion_status status = heavy_death(s, actor);
      if (status)
        return status;
    } else if ((s->stage == 5 && p[0x2f4] == 1 && p[0x2f5] == 0 &&
                heavy_registered_reaction_owner(&actor->prefix)) ||
               (s->stage >= HEAVY_LIGHT_SELECT && s->stage <= HEAVY_LIGHT_OPACITY)) {
      gh_actor_motion_status status = heavy_light_reaction_00288660(s, actor);
      if (status)
        return status;
    } else if ((s->stage == 5 && p[0x2f4] == 1) || s->stage == HEAVY_REACTION_OPACITY ||
               (s->stage >= HEAVY_REACTION_SOLID && s->stage <= HEAVY_REACTION_WORLD)) {
      gh_actor_motion_status status = heavy_reaction_002887d0(s, actor);
      if (status)
        return status;
    } else if ((s->stage == 5 && !p[0x2f4] && (p[0x2f5] == 5 || (p[0x2f5] == 6 && work->room == 0x204))) ||
               (s->stage >= HEAVY_POISON_SOLID && s->stage <= HEAVY_POISON_RELOAD) ||
               (s->stage >= HEAVY_POISON_DEATH_BIND && s->stage <= HEAVY_POISON_DEATH_VOICE)) {
      gh_actor_motion_status status = heavy_poison_or_fire_wait(s, actor);
      if (status)
        return status;
    } else if ((s->stage == 5 && !p[0x2f4] && p[0x2f5] == 4) ||
               (s->stage >= HEAVY_HOME_ROUTE && s->stage <= HEAVY_HOME_ARRIVAL)) {
      gh_actor_motion_status status = heavy_walk_home_00286d10(s, actor);
      if (status)
        return status;
    } else if ((s->stage == 5 && !half(p + 0x2f4) &&
                ((actor->prefix.request.object_kind == 0x2a2 &&
                  (work->room == 0x606 || work->room == 0x701)) ||
                 (actor->prefix.request.object_kind == 0x2a4 ||
                  actor->prefix.request.object_kind == 0x2a8)) &&
                gh_enemy2a2_is_later_entry(&actor->prefix.request, work->room) &&
                gh_enemy_entry_model_is_registered_heavy(&actor->prefix.model.model) &&
                !gh_game_objects_validate_source(
                    actor->prefix.resource.source.owner, &actor->prefix.resource.source,
                    actor->prefix.resource.bytes, actor->prefix.resource.file_extent)) ||
               (s->stage == 5 && !half(p + 0x2f4) && work->room == 0x101) ||
               (s->stage == 5 && !half(p + 0x2f4) && work->room == 0x100 &&
                ((word(p + 0x564) == 0x2a2 && half(p + 0x640) == 6) ||
                 (word(p + 0x564) == 0x2a3 && half(p + 0x640) == 14 &&
                  actor->prefix.request.object_kind == 0x2a2 &&
                  actor->prefix.request.dependency_kind == 0x2a3 &&
                  actor->prefix.request.entry_number == 14))) ||
               (s->stage >= HEAVY_IDLE_BIND && s->stage <= HEAVY_IDLE_RECOVER_CUE)) {
      gh_actor_motion_status status = heavy_idle_00285f78(s, actor);
      if (status)
        return status;
    } else if ((s->stage == 5 && !p[0x2f4] && p[0x2f5] == 3 &&
                ((work->room == 0x200 && gh_enemy2a2_is_r200_entry(&actor->prefix.request)) ||
                 (work->room == 0x304 && actor->prefix.request.appearance == 10 &&
                  gh_enemy2a2_is_stage3_entry(&actor->prefix.request, work->room)))) ||
               (s->stage >= R200_EMA3_BIND && s->stage <= R200_EMA3_ROUTE)) {
      gh_actor_motion_status status = r200_ema3_wait_00286aa8(s, actor);
      if (status)
        return status;
    } else if ((s->stage == 5 && !p[0x2f4] && p[0x2f5] == 11 &&
                actor->prefix.request.object_kind == 0x2a4 &&
                gh_enemy2a2_is_later_entry(&actor->prefix.request, work->room)) ||
               (s->stage >= HEAVY_LOOK_BIND && s->stage <= HEAVY_LOOK_QUERY)) {
      gh_actor_motion_status status = heavy_lookout_00288350(s, actor);
      if (status)
        return status;
    } else if ((s->stage == 5 && !p[0x2f4] && (p[0x2f5] == 10 || p[0x2f5] == 12) &&
                actor->prefix.request.object_kind == 0x2a8 &&
                gh_enemy2a2_is_later_entry(&actor->prefix.request, work->room)) ||
               (s->stage >= HEAVY_SCRIPT_BIND && s->stage <= HEAVY_POSE_WORLD)) {
      gh_actor_motion_status status = heavy_later_pose(s, actor);
      if (status)
        return status;
    } else if ((s->stage == 5 && !p[0x2f4] && p[0x2f5] == 9 && actor->prefix.request.object_kind == 0x2a7 &&
                gh_enemy2a2_is_later_entry(&actor->prefix.request, work->room)) ||
               s->stage == HEAVY_CHEER_BIND || s->stage == HEAVY_CHEER_STEP) {
      gh_actor_motion_status status = heavy_cheer_002880c8(s, actor);
      if (status)
        return status;
    } else if ((s->stage == 5 && !p[0x2f4] && p[0x2f5] == 8 &&
                gh_enemy2a2_is_r500_entry(&actor->prefix.request, work->room)) ||
               (s->stage >= HEAVY_DRINK_SOLID && s->stage <= HEAVY_DRINK_RANDOM_B)) {
      gh_actor_motion_status status = heavy_drinking_00287e50(s, actor);
      if (status)
        return status;
    } else if (s->stage < 12 || (s->stage >= HEAVY_TIMER_CONVERT && s->stage <= HEAVY_TIMER_DRAW) ||
               (s->stage >= HEAVY_LEAVE_BIND && s->stage <= HEAVY_LEAVE_ROOT)) {
      gh_actor_motion_status status = heavy_move_substate_002866f8(s, actor);
      if (status)
        return status;
    }
    return heavy_move_tail(s,actor);
}

static gh_actor_motion_status shield_sweep_001cb338(gh_enemy_other_move*s,gh_enemy_weapon_init*owner,uint8_t*p)
{
  gh_object_view r;
  const gh_enemy_weapon *w = owner->weapon;
  gh_boot_work *work = w->bindings.work;
  const gh_actor_model *parent = owner->parent_model;
  const gh_enemy_entry *carrier = parent ? parent->enemy_entry : NULL;
  /* A child sweep can finish after the carrier changes motion. Require
   * the issuing pair on entry and the original equipment on every step. */
  const int app35 =
      work && work->room == 0x803 && carrier && carrier->b.work == work &&
      gh_enemy_mixed_matches_runtime(&carrier->request, 0x803, 0x21c) &&
      gh_enemy_entry_model_has_registered_resource(parent) && parent->root.size >= 0x1978 &&
      word(parent->root.bytes + 0x564) == 0x21c &&
      ((p[0x2f6] & 1u) || (parent->motion_owner && gh_r803_shield_binding(&parent->motion_owner->b) &&
                           gh_r203_shield48_pair(parent->motion_owner)));
  const unsigned phase = p[0x2f6] & ~1u;
  const unsigned r302_row = parent && parent->motion_owner ? gh_r302_shield48_row(parent->motion_owner) : 0;
  const int r302 =
      work && work->room == 0x302 && carrier && carrier->b.work == work && parent->motion_owner &&
      gh_r302_shield48_resource(&parent->motion_owner->b) &&
      ((p[0x2f6] & 1u) || (phase == 2 && r302_row == 0x1170) || (phase == 6 && r302_row == 0x1188));
  const int r203 = work && (work->room == 0x203 || app35 || r302);
  if (p[0x2f7] > 1 || !owner->parent_model || !owner->parent_model->enemy_entry ||
      !gh_enemy_entry_model_requests_weapon(owner->parent_model, 0x366) ||
      !gh_registered_equipment_owner(owner->parent_model->enemy_entry, owner, 0x366) ||
      !gh_registered_equipment_resource(w, &r) || r.file_extent < 0x48 || !work ||
      (r302 ? (phase!=2&&phase!=6)
       : r203 ? (phase != 6 && phase != 12 && phase != 14)
              : (work->room != 0x601 || phase != 14 || p[0x2f7])))
    return stop(s, 0x1cb338, GH_ACTOR_MOTION_UNSUPPORTED);
  const unsigned row = phase == 2    ? 0x14
                       : phase == 6    ? 0x24
                       : phase == 12 ? 0x2c
                                     : 0x40,
                 index = phase == 2    ? (p[0x2f7] ? 0x65 : 0x64)
                         : phase == 6    ? (p[0x2f7] ? 0x78 : 0x77)
                         : phase == 14 ? (p[0x2f7] ? 0x94 : 0x93)
                                       : 0;
  const size_t seq = p[0x2f7] ? word(r.bytes + row + 4) : SIZE_MAX;
  gh_actor_motion *m = &owner->shield_motion;
  if (!(p[0x2f6] & 1u)) {
    const gh_actor_motion_bindings binding = {.model = &owner->model,
                                              .work = work,
                                              .resource = r.bytes,
                                              .resource_bytes = r.file_extent,
                                              .effect = s->effect,
                                              .context = s->effect_context};
    if (!s->motion.active) {
      const gh_actor_motion_status z = gh_actor_motion_call_open_parameters_002a8578(
          &s->motion, m, &binding, word(r.bytes + row), seq, 0, 0, 0, 1);
      if (z)
        return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, z);
    }
    const gh_actor_motion_status z = gh_actor_motion_call_step_002a8578(&s->motion);
    if (z)
      return stop(s, s->motion.frontier ? s->motion.frontier : 0x2a8578, z);
    if (index) {
      if (!s->landing_effect.active) {
        put_half(p + 0x570, 0);
        put(p + 0x574, 2);
        const gh_effect_status e =
            r203 ? gh_effect_create_r203_shield_002a8608(&s->landing_effect, &owner->model, index)
                 : gh_effect_create_shield_wait_002a8608(&s->landing_effect, &owner->model);
        if (e)
          return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
      }
      gh_game_effects *effects = w->bindings.effects;
      if (!effects || !w->bindings.init)
        return stop(s, 0x306528, GH_ACTOR_MOTION_ARGUMENT);
      const gh_effect_create_bindings b = {
          .storage = {effects, effects->esp_storage, effects->emitter_storage, effects->esp_storage_bytes,
                      effects->emitter_storage_bytes, gh_effect_create_actor_match, effects},
          .work = work,
          .random = &w->bindings.init->random,
          .model = &owner->model};
      const gh_effect_status e = gh_game_effect_create_00306528(&s->landing_effect, &b);
      if (e)
        return stop(s, s->landing_effect.frontier ? s->landing_effect.frontier : 0x306528,
                    GH_ACTOR_MOTION_UNSUPPORTED);
      if (!s->landing_effect.complete)
        return stop(s, 0x306528, GH_ACTOR_MOTION_BUSY);
    }
    p[0x2f6] = (uint8_t)(phase + 1);
  }
  if (!m->bound || !m->complete || m->b.model != &owner->model || m->b.resource != r.bytes ||
      m->motion.offset != word(r.bytes + row) || m->sequence_offset != seq || !m->original_call.complete ||
      !m->original_call.release_previous || m->original_call.start_frame_bits ||
      m->original_call.blend_frames || m->original_call.flags)
    return stop(s, 0x1cb3dc, GH_ACTOR_MOTION_UNSUPPORTED);
  uint32_t pc = 0;
  int ended = 0;
  const gh_actor_motion_status z =
      gh_actor_motion_step_00157c18(m, work->canonical_rate574, w->bindings.policy, &ended, &pc);
  if (z)
    return stop(s, pc ? pc : 0x157c18, z);
  if (ended)
    p[0x2f6] = 0;
  return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status shield_idle_001cb030(gh_enemy_other_move *s,
 gh_enemy_weapon_init *owner,uint8_t *p)
{
    const gh_enemy_weapon *weapon=owner->weapon;
    const gh_object_view *resource=&weapon->resource;
    const float rate=scalar(owner->parent->bytes+0x5a8);
    if(!isfinite(rate)||!resource->bytes||!resource->file_extent_known||
       resource->file_extent<0x10||resource->file_extent>resource->size)
        return stop(s,0x1cb030,GH_ACTOR_MOTION_UNSUPPORTED);
    put_float(p+0x5a8,rate);
    put_float(p+0x444,half(p+0x434)&4?-rate:rate);
    gh_actor_motion *motion=&owner->shield_motion;
    /*42A2C0[2/3]:1CB0E4/1CB3DC, own14/18 and58:64/65. */
    if(p[0x2f6]==2||p[0x2f6]==3||p[0x2f6]==6||p[0x2f6]==7||p[0x2f6]==12||p[0x2f6]==13||p[0x2f6]==14||p[0x2f6]==15)return shield_sweep_001cb338(s,owner,p);
    if(p[0x2f6]==0||p[0x2f6]==4||p[0x2f6]==8||p[0x2f6]==10){
        const int strike=p[0x2f6]==4,captured=p[0x2f6]==10,grab=p[0x2f6]==8||captured||strike;
        if(grab){
            gh_object_view certified;
            if(p[0x2f7]>1||!owner->parent_model||!owner->parent_model->enemy_entry||
               !gh_registered_equipment_owner(owner->parent_model->enemy_entry,owner,0x366)||
               !gh_registered_equipment_resource(weapon,&certified)||resource->file_extent<(captured?0x40u:0x3cu)||
               (captured&&p[0x2f7]))
                return stop(s,0x1cb24c,GH_ACTOR_MOTION_UNSUPPORTED);
        }else put(p+0x250,word(p+0x250)|0x40000u);
        /* 42A2C0[10]=1CB2B4: own3C, NULL SEQ;11 shares1CB3DC. */
        const size_t row=strike?0x1c:captured?0x3c:grab?0x34:0xc;
        const size_t sequence=grab&&!captured&&p[0x2f7]?word(resource->bytes+(strike?0x20:0x38)):SIZE_MAX;
        const gh_actor_motion_bindings binding={.model=&owner->model,.work=weapon->bindings.work,
            .effect=s->effect,.context=s->effect_context,.resource=resource->bytes,.resource_bytes=resource->file_extent};
        if(!grab&&!motion->bound){
            const gh_actor_motion_status initial=gh_actor_motion_begin_002a8578(
                motion,&binding,word(resource->bytes+row),sequence,0);
            if(initial)return stop(s,motion->frontier?motion->frontier:0x2a8578,initial);
        }else{
        gh_actor_motion_call *call=&s->motion;
        if(!call->active){
            const gh_actor_motion_status opened=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&binding,word(resource->bytes+row),sequence,0,0,0,1);
            if(opened)return stop(s,call->frontier?call->frontier:0x2a8578,opened);
        }
        const gh_actor_motion_status bound=gh_actor_motion_call_step_002a8578(call);
        if(bound)return stop(s,call->frontier?call->frontier:0x2a8578,bound);
        }
        if (strike) {
          put(p + 0x574, 2);
          put_half(p + 0x570, 0);
          if (!s->landing_effect.active && gh_effect_create_r203_shield_002a8608(
                                               &s->landing_effect, &owner->model, p[0x2f7] ? 0x63 : 0x62))
            return stop(s, 0x2a8608, GH_ACTOR_MOTION_UNSUPPORTED);
          uint32_t pc = 0;
          if (!s->create_effect ||
              s->create_effect(s->create_effect_context, &s->landing_effect, &owner->model, &pc) ||
              !s->landing_effect.complete)
            return stop(s, pc ? pc : 0x306528, GH_ACTOR_MOTION_UNSUPPORTED);
        }
        ++p[0x2f6];
    }
    const int strike=p[0x2f6]==5,captured=p[0x2f6]==11,grab=p[0x2f6]==9||captured||strike;
    if((p[0x2f6]!=1&&!grab)||p[0x2f7]>1||(captured&&p[0x2f7]))return stop(s,0x1cb068,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_object_view retained_resource;
    if(grab&&!gh_registered_equipment_resource(weapon,&retained_resource))return stop(s,0x1cb3dc,GH_ACTOR_MOTION_UNSUPPORTED);
    if (grab &&
        (!motion->bound || motion->b.model != &owner->model || motion->b.resource != resource->bytes ||
         motion->motion.offset != word(resource->bytes + (strike     ? 0x1c
                                                          : captured ? 0x3c
                                                                     : 0x34)) ||
         motion->sequence_offset !=
             (!captured && p[0x2f7] ? word(resource->bytes + (strike ? 0x20 : 0x38)) : SIZE_MAX) ||
         !motion->original_call.complete || !motion->original_call.release_previous ||
         motion->original_call.start_frame_bits || motion->original_call.blend_frames ||
         motion->original_call.flags))
      return stop(s, 0x1cb3dc, GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    int ended;
    const gh_actor_motion_status e=gh_actor_motion_step_00157c18(
        motion,weapon->bindings.work->canonical_rate574,weapon->bindings.policy,&ended,&pc);
    if(!e&&grab&&ended)p[0x2f6]=0; /*1CB3E4/3E8, shared9/11 then next native call's idle. */
    return e?stop(s,pc?pc:0x157c18,e):GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status weapon_move_001c9860(gh_enemy_other_move *s,
    gh_enemy_weapon_init *actor,gh_motion_effect_consumer effect,void *effect_context,
    const gh_om_frame_runtime *ground)
{
    if(!s||!actor||!actor->weapon||actor->attach_stage!=5||
       (!ground&&(!actor->parent||!actor->parent_model))||
       !actor->weapon->bindings.init||!actor->weapon->bindings.work)
        return GH_ACTOR_MOTION_ARGUMENT;
    if(s->owner&&s->owner!=actor)return GH_ACTOR_MOTION_BUSY;
    if(s->original_returned)return GH_ACTOR_MOTION_OK;
    s->owner=actor;
    s->frontier=0;
    gh_title_player_view *root=&actor->weapon->object.view;
    uint8_t *p=root->bytes;
    const gh_boot_work *work=actor->weapon->bindings.work;
    const gh_static_transform_policy policy=actor->weapon->bindings.policy;
    /* The new R802/OM379 carrier retains both registry generations at Move,
     * before texture traversal or external-parent following. */
    if (!ground && work->room == 0x802 && actor->weapon->kind == 0x379) {
      gh_object_view source;
      if (!actor->parent_model->enemy_entry ||
          !gh_enemy_stage8_is_cem00_entry(&actor->parent_model->enemy_entry->request, work->room) ||
          !gh_registered_equipment_owner(actor->parent_model->enemy_entry, actor, 0x379) ||
          !gh_registered_equipment_resource(actor->weapon, &source))
        return stop(s, 0x1c9a50, GH_ACTOR_MOTION_UNSUPPORTED);
    }
    if(!s->stage){
        if(word((const uint8_t*)work+0x5d8)&0x20000000u)return finished(s);
        put(p+0x5b4,0);
        s->stage=1;
    }
    while(s->stage<=2){
        unsigned i=s->stage-1;
        if(word(p+0x650+8*i))return stop(s,0x1c9860,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_hitarea_object *hit=&actor->hit[i];
        if(hit->bytes){
            put_half(hit->bytes+0x46,0);
            put(hit->bytes+0x4c,0);
            uint32_t pc=0;
            if(gh_hitarea_object_set_active_001fd668(hit,0,&pc))
                return stop(s,pc?pc:0x1fd668,GH_ACTOR_MOTION_UNSUPPORTED);
        }
        ++s->stage;
    }
    if(s->stage==3){
        const float base=scalar(actor->weapon->bindings.init->enemies+0x548);
        const float timer=scalar(p+0x66c);
        fenv_t env;
        if(!isfinite(base)||!isfinite(work->canonical_rate574)||!isfinite(timer)||!begin(&env))
            return stop(s,0x292f50,GH_ACTOR_MOTION_UNSUPPORTED);
        float rate=mul(base,work->canonical_rate574);
        if(isfinite(rate)){
            put_float(p+0x5a8,rate);
            if(timer>0)put_float(p+0x66c,sub(timer,rate));
        }
        if(fesetenv(&env)||!isfinite(rate))return stop(s,0x292f50,GH_ACTOR_MOTION_UNSUPPORTED);
        p[0x664]=0;p[0x665]=0;
        s->stage=4;
    }
    if(s->stage==4){
        if(p[0x2f4]!=0)return stop(s,0x1c9860,GH_ACTOR_MOTION_UNSUPPORTED);
        const uint16_t kind=half(p+0x2fe);
        if(ground){
            if(p[0x2f5])return stop(s,0x1c9a50,GH_ACTOR_MOTION_UNSUPPORTED);
            const gh_om363_ground receiver={root,&actor->model,&s->sound_request,&s->landing_effect};
            if(!s->ground_phase)s->ground_phase=1;
            uint32_t pc=0;
            fenv_t env;
            if(feholdexcept(&env))return stop(s,0x1c9af0,GH_ACTOR_MOTION_CALLEE);
            const gh_object_step_status status=fesetround(FE_TONEAREST)?GH_OBJSTEP_CALLEE:
                gh_om363_ground_001c9af0(&receiver,ground,&s->ground_phase,scalar(p+0x5a8),&pc);
            if(fesetenv(&env)||status)return stop(s,pc?pc:0x1c9af0,GH_ACTOR_MOTION_UNSUPPORTED);
            s->stage=7;
        /* Stage 2 shield carriers use PMF 3BDEC8. */
        } else if (kind == 0x366 && kind == actor->weapon->kind && p[0x2f5] == 6 &&
                   (work->room == 0x200 ||
                    ((work->room == 0x203 || work->room == 0x204 || work->room == 0x205 ||
                      work->room == 0x400 || work->room == 0x403 || work->room == 0x405) &&
                     gh_enemy_entry_model_requests_weapon(actor->parent_model, kind)) ||
                    /* R206's real EMS/20C shield carriers use the same original
             * 3BDEC8 ->1CB030 PMF. Retain both registered generations. */
                    (actor->parent_model && actor->parent_model->enemy_entry &&
                     (work->room == 0x206 ||
                      (work->room == 0x302 && actor->parent_model->enemy_entry->request.entry_number == 2 &&
                       gh_enemy252_is_r302_reinforcement(&actor->parent_model->enemy_entry->request,work->room) &&
                       gh_enemy_entry_model_requests_weapon(actor->parent_model,kind)) ||
                      (work->room == 0x300 && actor->parent_model->enemy_entry->request.entry_number == 2 &&
                       gh_enemy_stage3_is_cem00_entry(&actor->parent_model->enemy_entry->request, 0x300)) ||
                      gh_enemy_stage6_is_cem00_entry(&actor->parent_model->enemy_entry->request,
                                                     work->room) ||
                      gh_enemy_stage5_is_cem00_entry(&actor->parent_model->enemy_entry->request,
                                                     work->room) ||
                      gh_enemy_mixed_is_cem00_entry(&actor->parent_model->enemy_entry->request,
                                                    work->room)) &&
                     gh_enemy_entry_model_requests_weapon(actor->parent_model, kind) &&
                     gh_registered_equipment_owner(actor->parent_model->enemy_entry, actor, kind) &&
                     gh_registered_equipment_resource(actor->weapon, &(gh_object_view){0})))) {
          const gh_actor_motion_status status = shield_idle_001cb030(s, actor, p);
          if (status)
            return status;
          s->stage = 7;
        } else {
          /* PMF 3BDEA0 selects 1CA040 for the ordinary held weapon kinds. */
          const int carried_b7 = (kind == 0x3b7 || kind == 0x379) &&
                                 actor->model.external_parent == actor->parent_model &&
                                 gh_enemy_entry_model_requests_weapon(actor->parent_model, kind);
          if (p[0x2f5] != 1 ||
              ((kind < 0x361 || kind > 0x363) &&
               !(kind == 0x368 && gh_enemy_entry_model_requests_weapon(actor->parent_model, kind)) &&
               !carried_b7) ||
              kind != actor->weapon->kind)
            return stop(s,0x1c9a50,GH_ACTOR_MOTION_UNSUPPORTED);
        if(p[0x2f6]==0){
            p[0x531]=0xff;
            s->stage=5;
        }else s->stage=6;
        }
    }
    if(s->stage==5){
        uint32_t pc=0;
        if(!effect)return stop(s,0x306200,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=effect(effect_context,root,8,2,&pc);
        if(status)return stop(s,pc?pc:0x306200,status);
        ++p[0x2f6];
        s->stage=6;
    }
    if(s->stage==6){
        if(scalar(p+0x684)>0)return stop(s,0x1ca040,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=7;
    }
    if(s->stage==7){
        uint32_t pc=0;
        if(gh_game_model_texture_scroll_0014e4d0(&actor->model,scalar(p+0x5a8),&s->texture_cursor,&pc))
            return stop(s,pc?pc:0x14e4d0,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=ground?9:8; /* 1CF3A8 has no parent to follow after 1CF4A8. */
    }
    if(s->stage==8){
        const gh_event_weapon_attachment attachment={root,&actor->model,
            actor->parent,actor->parent_model,word(p+0x604)};
        uint32_t pc=0;
        if(gh_event_weapon_follow_001cf3a8(&attachment,policy,&pc))
            return stop(s,pc?pc:0x1cf3a8,GH_ACTOR_MOTION_UNSUPPORTED);
        s->stage=9;
    }
    if(gh_actor_model_update_hierarchy_00149eb8(&actor->model,policy))
        return stop(s,actor->model.frontier?actor->model.frontier:0x149eb8,GH_ACTOR_MOTION_UNSUPPORTED);
    memmove(p+0x490,root->alias_f0,12);
    memmove(p+0x5d0,p+0x100,12);
    return finished(s);
}

gh_actor_motion_status gh_enemy363_move_001c9860(gh_enemy_other_move *s,
    gh_enemy_weapon_init *actor,gh_motion_effect_consumer effect,void *effect_context)
{
    if(s){s->effect=effect;s->effect_context=effect_context;}
    return weapon_move_001c9860(s,actor,effect,effect_context,NULL);
}

#include "game_enemy_other_move_r804_break.inc"

gh_actor_motion_status gh_enemy363_ground_move_001c9860(gh_enemy_other_move *s,
    gh_enemy_weapon_init *actor,const gh_om_frame_runtime *runtime)
{
    if(s&&actor&&runtime&&gh_r804_broken362_model(&actor->model))
      return r804_broken362_move(s,actor,runtime);
    void *registered=NULL;
    gh_enemy_weapon *w=actor?actor->weapon:NULL;
    if(!s||!w||!runtime||runtime->scene_tables!=actor->actors||!actor->actors||
       runtime->init!=w->bindings.init||actor->parent||actor->parent_model||
       (w->kind!=0x363&&!gh_ems_dropped_live(w->bindings.pools,w,w->handle,&actor->model,0x361)&&
        !gh_ems_dropped_live(w->bindings.pools,w,w->handle,&actor->model,0x368)&&
        !gh_ems_dropped_live(w->bindings.pools,w,w->handle,&actor->model,0x3b7))||
       actor->model.external_parent||actor->model.external_owner||!actor->model.ready||
       actor->model.native_identity!=&actor->model||actor->model.root.bytes!=w->object.view.bytes||
       !w->object.view.bytes||w->object.view.size!=GH_ENEMY_WEAPON_363_BYTES||
       word(w->object.view.bytes+0x600)||half(w->object.view.bytes+0x2fe)!=w->kind||
       word(w->object.view.bytes+0x214)!=0x42aa98||
       gh_room_object_lookup(w->bindings.pools,w->handle,GH_ROOM_OBJECT_ENEMY_WEAPON,w,&registered)||
       registered!=&w->object)return GH_ACTOR_MOTION_ARGUMENT;
    return weapon_move_001c9860(s,actor,NULL,NULL,runtime);
}

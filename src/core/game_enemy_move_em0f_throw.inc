/*The original20F dispatcher is shared by EM0F and R700 EM76/MD2.
 *Keep the actual registered resource and issued C1, never room-only admission. */
#include "game_actor_motion_r700_throw.h"
static int r700_em0f_throw_owner(const gh_enemy202_move *s, const uint8_t *p, unsigned action)
{
  if (!s || !s->enemy || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r700_em0f_throw_binding(&s->runtime.motion->b) ||
      word(p + 0x564) != 0x20f || !registered_stage6_owner_mirror(s, p, p[0x17c3]) ||
      !registered_own_motion_resource(s) || invalid_registered_motion_witness(s) || !positive_hp(p) ||
      p[0x17c3] > 1 || word(p + 0x6ec) || word(p + 0x6f0) || s->runtime.timers->held ||
      s->runtime.timers->loose || s->runtime.timers->room_weapon_handle || half(p + 0x2f4) != action ||
      (action == 0x3400 ? (p[0x2f6] > 2 || p[0x2f7] > 1) : (p[0x2f6] > 5 || p[0x2f7])))
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const unsigned rows[] = {0xdc4, 0xdd0, 0xddc, 0xde4, 0xdec};
  for (unsigned i = 0; i < 5; i++) {
    if ((action == 0x3400) != (i < 2))
      continue;
    const unsigned row = rows[i], delta = row == 0xdc4 && heat_category(s) == 5 ? 8 : 4;
    if (s->substate67_motion.active && !s->substate67_motion.complete &&
        gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, &s->substate67_motion, m, row,
                                                   row + delta, 0, 3, 2u * p[0x17c3], 1))
      return 1;
    /* Both original calls pass raw t1=0: 2A8578 releases the prior C1. */
    if (registered_motion_invocation(s, 0, 3, 2u * p[0x17c3], 1, 1) &&
        m->motion.offset == word(m->b.resource + row) &&
        m->sequence_offset == word(m->b.resource + row + delta))
      return 1;
  }
  if (p[0x2f6] || s->substate67_stage > 201)
    return 0;
  if (r700_wave_terminal_predecessor(s, p))
    return 1;
  return completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) &&
         (bound_recovery_row(s, 0xcf8) || bound_recovery_row(s, 0xd00) || bound_recovery_row(s, 0xd08) ||
          bound_recovery_row(s, 0xd10) || bound_recovery_row(s, 0xd18) || bound_recovery_row(s, 0xd20) ||
          bound_recovery_row(s, 0xf94));
}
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


static gh_actor_motion_status em0f_held_throw(gh_enemy202_move *s,uint32_t handle,
    unsigned hand,uint32_t original,gh_om_object **out)
{
    gh_om_factory *factory=s->projectile_factory;
    void *registered=NULL;
    if(!factory||factory->bindings.pools!=s->enemy->entry.b.pools||
       factory->bindings.work!=s->enemy->entry.b.work||
       gh_room_object_lookup(factory->bindings.pools,handle,GH_ROOM_OBJECT_OM,factory,&registered))
        return stop(s,original,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_om_object *object=registered;
    if(!object||!object->registered||!object->runtime_created||object->runtime_kind!=0x364||
       object->view.original_vtable214!=0x4282f0||!object->initialization||
       object->view.size!=0x680||!object->view.bytes)
        return stop(s,original,GH_ACTOR_MOTION_ARGUMENT);
    gh_om364_state *throw_state=(gh_om364_state *)object->initialization;
    uint8_t *item=object->view.bytes;
    if(throw_state->parent_handle!=s->enemy->entry.handle||word(item+0x600)!=s->enemy->entry.handle||
       throw_state->parent!=s->enemy->motion.motion.b.model||object->handle!=handle||
       word(item+0x604)!=(hand?16u:10u))
        return stop(s,original,GH_ACTOR_MOTION_UNSUPPORTED);
    *out=object;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status em0f_release_throw(gh_enemy202_move *s,uint8_t *p,unsigned hand,
    int close,int preserve_fuse)
{
    const size_t slot=0x6e4+hand*4;
    const uint32_t handle=word(p+slot);
    if(!handle)return GH_ACTOR_MOTION_OK;
    const uint32_t original=close?0x26a938u:0x26a838u;
    gh_om_object *object=NULL;
    const gh_actor_motion_status lookup=em0f_held_throw(s,handle,hand,original,&object);
    if(lookup)return lookup;
    gh_om364_state *throw_state=(gh_om364_state *)object->initialization;
    uint8_t *item=object->view.bytes;
    if(!throw_state->fuse_sound_submitted||!item[0x667])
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
    if(!preserve_fuse)put(item+0x630,0x43160000);
    put(item+0x104,bits(yaw));
    put(item+0x650,0x3f060a92);
    put(item+0x24c,0x3f800000);
    put(item+0x250,word(item+0x250)&~0x10u);
    item[0x666]=0;
    throw_state->parent=NULL;
    throw_state->parent_handle=0;
    return GH_ACTOR_MOTION_OK;
}


/* 1B1A80 runs even on the frame of 26A638, before the OM frame has
 * installed its spark and sound. An expired hand drops both objects. */
static gh_actor_motion_status em0f_poll_fuse_001b1a80(gh_enemy202_move *s,uint32_t handle,unsigned hand,int *expired)
{
    gh_om_object *object=NULL;
    gh_actor_motion_status status=em0f_held_throw(s,handle,hand,0x1b1a80,&object);
    if(status)return status;
    uint8_t *item=object->view.bytes;
    const gh_game_init_state *init=s->enemy->b.entry.init;
    const float timer=number(word(item+0x630));
    fenv_t env;
    if(!init||!s->enemy->b.canonical_rate||!isfinite(timer)||!set_round(&env,FE_TOWARDZERO))
        return stop(s,0x1b1a80,GH_ACTOR_MOTION_UNSUPPORTED);
    const float rate=mul(number(word(init->enemies+0x548)),*s->enemy->b.canonical_rate);
    const float next=timer>0?sub(timer,rate):timer;
    if(fesetenv(&env)||!isfinite(rate)||rate<0||!isfinite(next))
        return stop(s,0x292f50,GH_ACTOR_MOTION_UNSUPPORTED);
    if(timer>0)put(item+0x630,bits(next));
    *expired=next<=0;
    return GH_ACTOR_MOTION_OK;
}

/* EM0F holds the grenade while closing the distance. 22B358 tracks
 * the stored waypoint, not necessarily PL00's current position. */
static gh_actor_motion_status advance_em0f_substate36_0022b358(gh_enemy202_move *s,uint8_t *p)
{
    enum { BIND=211, TRACK, SAMPLE, ROTATE, TRANSLATE, EVENT, LEFT_FUSE, RIGHT_FUSE, DROP, FINISH };
    gh_enemy_actor *enemy=s->enemy;
    if((!r101_arena_em0f(enemy)&&!r700_em0f_throw_owner(s,p,0x3600))||s->runtime.entry!=&enemy->entry||
       s->runtime.motion!=&enemy->motion.motion||!registered_motion(&s->runtime)||
       !gh_enemy_entry_model_has_registered_resource(s->runtime.motion->b.model)||
       word(p+0x564)!=0x20f||half(p+0x2f4)!=0x3600||p[0x2f6]>5||p[0x2f7]||p[0x17c3]>1)
        return stop(s,0x22b358,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_actor_motion *motion=s->runtime.motion;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    uint32_t pc=0;
    if(!s->substate67_stage){
        p[0x186a]=2;
        put(p+0x16d4,word(p+0x16d4)|0x400u);
        s->substate67_phase=p[0x2f6]|1u;
        s->substate67_stage=(p[0x2f6]&1u)?TRACK:BIND;
    }
    const unsigned phase=s->substate67_phase;
    const size_t row=0xddcu+4u*(phase-1u);
    const uint16_t flags=p[0x17c3]?2:0;
    if(s->substate67_stage==BIND){
        const gh_object_view *r=&enemy->entry.resource;
        gh_actor_motion_call *call=&s->substate67_motion;
        if(phase!=p[0x2f6]+1u||!r->bytes||!r->file_extent_known||r->file_extent<row+8||
           r->file_extent>r->size||motion->b.resource_bytes!=r->file_extent)
            return stop(s,0x22b3ec,GH_ACTOR_MOTION_BOUNDS);
        const size_t clip=word(r->bytes+row),sequence=word(r->bytes+row+4);
        if(!call->active){
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,clip,sequence,0,3,flags,1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }else if(call->current!=motion||call->next.model!=motion->b.model||call->next.work!=work||
                 call->next.resource!=r->bytes||call->next.resource_bytes!=r->file_extent||
                 call->motion_offset!=clip||call->candidate_offset!=sequence||call->flags!=flags||
                 call->start_frame_bits||call->blend_frames!=3||!call->release_previous)
            return stop(s,0x2a8578,GH_ACTOR_MOTION_UNSUPPORTED);
        gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        if(phase==1)put(p+0x5fc,0);
        ++p[0x2f6];
        s->substate67_stage=TRACK;
    }
    if(s->substate67_stage==TRACK){
        if(phase!=p[0x2f6]||!registered_motion_invocation(s,0,3,flags,1,1)||!bound_recovery_row(s,row))
            return stop(s,0x22b430,GH_ACTOR_MOTION_UNSUPPORTED);
        put(p+0x16dc,100);
        put(p+0x16e0,150);
        if(phase!=1)put(p+0x16d0,word(p+0x16d0)|0x400u);
        float target[3];
        memcpy(target,p+0x16a0,sizeof(target));
        gh_actor_motion_status status=turn_toward_point_002a7498(s,p,target,number(0x3dc90fdb));
        if(status)return status;
        s->substate67_stage=SAMPLE;
    }
    if(s->substate67_stage==SAMPLE){
        if(!enemy->b.canonical_rate)return stop(s,0x157c18,GH_ACTOR_MOTION_UNSUPPORTED);
        int ended;
        gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
            GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status)return stop(s,pc?pc:0x157c18,status);
        if(phase==1&&ended)++p[0x2f6];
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
        s->substate67_stage=EVENT;
    }
    if(s->substate67_stage==EVENT){
        if(phase==1&&(half(p+0x3ac)&1u)){
            gh_actor_motion_status status=em0f_create_throw_0026a638(s,p);
            if(status)return status;
        }
        const float distance=number(word(p+0x618));
        if(phase==3&&distance<2.25f)p[0x2f6]=4;
        if(phase==5&&distance>6.25f)p[0x2f6]=2;
        s->substate67_stage=LEFT_FUSE;
    }
    while(s->substate67_stage==LEFT_FUSE||s->substate67_stage==RIGHT_FUSE){
        const unsigned hand=s->substate67_stage-LEFT_FUSE;
        const uint32_t handle=word(p+0x6e4+hand*4);
        int expired=0;
        if(handle){
            gh_actor_motion_status status=em0f_poll_fuse_001b1a80(s,handle,hand,&expired);
            if(status)return status;
        }
        s->substate67_stage=expired?DROP:hand?FINISH:RIGHT_FUSE;
    }
    if(s->substate67_stage==DROP){
        for(unsigned hand=0;hand<2;++hand){
            gh_actor_motion_status status=em0f_release_throw(s,p,hand,1,1);
            if(status)return status;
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

/* Original EM0F 22ACE0 selects long or close launch and tracks the target. */
static gh_actor_motion_status advance_em0f_substate34_0022ace0(gh_enemy202_move *s,uint8_t *p)
{
    enum { SELECT=201, BIND, TRACK, SAMPLE, CHOOSE, ROTATE, TRANSLATE, THROW };
    gh_enemy_actor *enemy=s->enemy;
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_title_player_view *actor=&enemy->entry.object.view;
    const gh_boot_work *work=enemy->b.entry.work;
    uint32_t pc=0;
    if((!r101_arena_em0f(enemy)&&!r700_em0f_throw_owner(s,p,0x3400))||p[0x2f7]>1)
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
                0,3,p[0x17c3]?2:0,1);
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
                const gh_actor_motion_status status=em0f_release_throw(s,p,hand,p[0x2f7]!=0,0);
                if(status)return status;
            }
        }
        if(flags&3u)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

/* The three button offers check the same player and manager state.
 * 2DC390 offers a longer window from the attacker's fourth-index part. */
#include "game_player_idle_input.h"

static gh_actor_motion_status grab_button_offer(gh_enemy202_move *s, unsigned life, uint32_t callback)
{
  gh_enemy_entry *entry = s->runtime.entry;
  const gh_game_init_state *init = entry->b.init;
  const uint8_t *player = s->player->bytes;
  if (gh_player_prompt_disabled(player, init))
    return GH_ACTOR_MOTION_OK;
  if (!s->grab_buttons)
    return stop(s, 0x1f7858, GH_ACTOR_MOTION_UNSUPPORTED);
  const gh_action_set_request request = {
      .priority = 11, .life = life, .callback_id = callback, .argument = entry->object.view.bytes};
  int emitted;
  unsigned slot;
  uint32_t pc = 0;
  if (gh_action_button_set_001f7858(s->grab_buttons, &request, &emitted, &slot, &pc))
    return stop(s, pc ? pc : 0x1f7858, GH_ACTOR_MOTION_UNSUPPORTED);
  if (emitted) {
    const gh_object_source_witness *source = &entry->resource.source;
    s->grab_buttons->actor_refs[slot] =
        (gh_action_actor_ref){source->owner_identity, source->generation, entry->handle, callback};
  }
  return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_player_grab_commit_00129718(uint8_t *p, uint8_t *manager, unsigned state,
                                                      gh_soft_player_abort abort_player, void *context,
                                                      uint32_t *frontier)
{
  if (!p || !manager || !state || !abort_player || !frontier)
    return GH_ACTOR_MOTION_ARGUMENT;
  *frontier = 0;
  p[0x2f4] = (uint8_t)state;
  p[0x2f5] = (uint8_t)(state >> 8);
  p[0x2f6] = p[0x2f7] = 0;
  gh_soft_event_status status = abort_player(context, frontier);
  if (status)
    return status == GH_SOFT_EVENT_UNSUPPORTED ? GH_ACTOR_MOTION_UNSUPPORTED : GH_ACTOR_MOTION_CALLEE;
  const uint32_t cooldown = 0x40a00000;
  memcpy(p + 0x54c, &cooldown, 4);
  /* 126770 already cleared +1620, so the second SeStop sees handle zero. */
  manager[0x53c] = 2;
  const int32_t minimum = 2;
  int32_t count;
  memcpy(&count, manager + 0x514, 4);
  if (count < minimum)
    memcpy(manager + 0x514, &minimum, 4);
  return GH_ACTOR_MOTION_OK;
}

/* 2DC2F0, 2DC420 and 2DC670 all resolve PL00 again when pressed.
 * The raw callback argument is only compared with a live typed EMS entry. */
gh_action_step_status gh_enemy_prompt_press(gh_action_button_frame *f, gh_enemy_entry *e,
                                            gh_soft_player_abort abort_player, void *context,
                                            uint32_t *captor, uint32_t *pc)
{
  if (!pc || !captor || !f || !e || !f->bindings || f->identity != f || !f->active || f->complete ||
      f->stage != 3 || !f->pressed || f->callback_kind || f->selected >= 8)
    return GH_ACTION_STEP_ARGUMENT;
  const gh_action_step_bindings *b = f->bindings;
  const gh_game_action_buttons *a = b->buttons;
  const gh_title_player_view *pl = b->current_player;
  const uint32_t callback = f->callback_entry;
  *pc = callback;
  if (!a || a->native_identity != a || !a->links_ready || !b->work || !b->init || !pl || !pl->bytes ||
      pl->size < 0x1660 || !e->object.view.bytes || e->b.work != b->work ||
      e->entry_room != b->work->room || e->b.init != b->init)
    return GH_ACTION_STEP_ARGUMENT;
  const gh_action_prompt *slot = a->entries + f->selected;
  const gh_action_actor_ref *ref = a->actor_refs + f->selected;
  const gh_object_source_witness *source = &e->resource.source;
  if ((slot->flags & 0x201u) != 1 || slot->state0c != 1 || slot->priority != 11 || slot->kind ||
      slot->unknown20 || slot->life != (callback == 0x2dc420 ? 33 : 12) ||
      slot->callback_id10 != callback || slot->callback_argument != f->callback_argument ||
      f->callback_argument != e->object.view.bytes || !e->handle || !e->published ||
      ref->handle != f->actor_ref.handle || ref->handle != e->handle || ref->callback != callback ||
      ref->callback != f->actor_ref.callback || ref->owner_identity != f->actor_ref.owner_identity ||
      ref->owner_identity != source->owner_identity || ref->generation != f->actor_ref.generation ||
      ref->generation != source->generation ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model))
    return GH_ACTION_STEP_UNSUPPORTED;
  if (callback != 0x2dc2f0 && callback != 0x2dc420 && callback != 0x2dc670)
    return GH_ACTION_STEP_UNSUPPORTED;
  uint8_t *p = pl->bytes;
  uint8_t *enemy = e->object.view.bytes;
  *pc = 0;
  if (!f->grab_pending && gh_player_prompt_disabled(p, b->init))
    return GH_ACTION_STEP_OK;
  if (callback == 0x2dc420) {
    const unsigned state = gh_player_grab_state_00129718(e->b.boot_elf, e->b.boot_elf_bytes, 22);
    if (!state || !abort_player ||
        (f->grab_pending && (word(enemy + 0x2f4) != 0x25d00 || word(p + 0x2f4) != state))) {
      *pc = 0x129718;
      return GH_ACTION_STEP_UNSUPPORTED;
    }
    if (!f->grab_pending) {
      put(enemy + 0x2f4, 0x25d00);
      f->grab_pending = 1;
    }
    const gh_actor_motion_status result =
        gh_player_grab_commit_00129718(p, b->init->enemies, state, abort_player, context, pc);
    if (result)
      return result == GH_ACTOR_MOTION_UNSUPPORTED ? GH_ACTION_STEP_UNSUPPORTED : GH_ACTION_STEP_CALLEE;
    *captor = e->handle;
    f->grab_pending = 0;
    return GH_ACTION_STEP_OK;
  }
  const float pi = number(0x40490fdb), yaw = number(word(p + 0x104));
  float from[3], to[3], angle;
  if (f->grab_pending || !position(pl, from) || !position(&e->object.view, to) ||
      gh_player_target_angle_002da038(e->b.boot_elf, e->b.boot_elf_bytes, from, to, yaw, pi, &angle, pc)) {
    if (!*pc)
      *pc = 0x2da038;
    return GH_ACTION_STEP_UNSUPPORTED;
  }
  if (callback == 0x2dc670) {
    fenv_t env;
    if (!set_round(&env, FE_TOWARDZERO))
      return GH_ACTION_STEP_CALLEE;
    float next = add(yaw, add(angle, pi));
    if (fesetenv(&env) || gh_id_angle_reference_001f7d48(next, &next)) {
      *pc = 0x1f7d48;
      return GH_ACTION_STEP_CALLEE;
    }
    put(p + 0x104, bits(next));
  }
  put(p + 0x2f4, callback == 0x2dc670 ? 0x01001700 : 0x1700);
  return GH_ACTION_STEP_OK;
}

/* 271148 uses 2DC5E0 for EM0F and 2DC260 for the ordinary Devil offer. */
static gh_actor_motion_status em0f_lunge_offer_00271148(gh_enemy202_move *s,const uint8_t *p)
{
    const gh_enemy_entry *entry=s->runtime.entry;
    const gh_title_player_view *actor=&entry->object.view;
    const gh_title_player_view *player=s->player;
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
    if(ordered_abs(angle)<1.7453293f||ordered_abs(sub(from[1],to[1]))>0.5f)
        return GH_ACTOR_MOTION_OK;
    return grab_button_offer(s, 12, word(p + 0x564) == 0x20f ? 0x2dc670 : 0x2dc2f0);
}

/*The native EM76/MD3 keeps the original EM0F63 controller and its
 *release0 C1s. Admission never turns an arbitrary old clip into1034. */
static int r700_em0f63_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s || !s->enemy || s->pending_ai_pc != 0x239b88 || s->runtime.entry != &s->enemy->entry ||
      s->runtime.motion != &s->enemy->motion.motion || s->runtime.timers != &s->enemy->timers ||
      s->runtime.entry->object.view.bytes != p || !gh_r700_wave_walk_binding(&s->runtime.motion->b) ||
      word(p + 0x564) != 0x20f || p[0x17c3] > 1 || p[0x2f7] ||
      !registered_stage6_owner_mirror(s, p, p[0x17c3]) || !registered_own_motion_resource(s) ||
      invalid_registered_motion_witness(s) || s->runtime.timers->held || s->runtime.timers->loose)
    return 0;
  const gh_actor_motion *m = s->runtime.motion;
  const gh_actor_motion_call *c = &s->substate67_motion;
  const unsigned phase = p[0x2f6];
  /*The actual successful270DB0 has already committed64 before PL00 arg9. */
  if (half(p + 0x2f4) == 0x6400 && phase == 0 && s->substate67_stage == 211)
    return registered_motion_invocation(s, 0, 3, 2u * p[0x17c3], 1, 0) && bound_recovery_row(s, 0x104c) &&
           card_attack_ended(m, p, 36, half(p + 0x3ac));
  if (half(p + 0x2f4) != 0x6300 || phase > 7)
    return 0;
  const unsigned row = 0x1034u + 8u * (phase >> 1), blend = phase < 2 ? 5u : 3u;
  if (c->active && !c->complete)
    return !(phase & 1u) && gh_actor_motion_matches_pending_enemy_call(s->runtime.entry, c, m, row, row + 4,
                                                                       0, blend, 2u * p[0x17c3], 0);
  if (registered_motion_invocation(s, 0, blend, 2u * p[0x17c3], 1, 0) && bound_recovery_row(s, row))
    return 1;
  if (!phase) {
    /* 213E58 can select 63 directly from a sampled D10 approach.
     * Its original C1 survives the change of action until 239BD4. */
    return r700_wave_idle_predecessor(s, p) ||
           (!m->step_stage && !m->sequence_stage && !m->sequence_pending &&
            completed_registered_motion_call(s, 0, 10, 2u * p[0x17c3]) && bound_recovery_row(s, 0xd10) &&
            completed_interval_sample(m, p, 0));
  }
  if (phase & 1u)
    return 0;
  const unsigned prior = row - 8, prior_blend = phase == 2 ? 5u : 3u;
  if (!registered_motion_invocation(s, 0, prior_blend, 2u * p[0x17c3], 1, 0) ||
      !bound_recovery_row(s, prior))
    return 0;
  /*Phase3's five-tick dash advances before its longer MOT ends. */
  if (phase == 4)
    return isfinite(number(word(p + 0x600))) && number(word(p + 0x600)) <= 0;
  return card_attack_ended(m, p, phase == 2 ? 27u : 22u, half(p + 0x3ac));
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
    if((!r101_arena_em0f(enemy)&&!r700_em0f63_owner(s,p))||p[0x2f7]||p[0x2f6]>7)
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
                0,p[0x2f6]?3:5,p[0x17c3]?2:0,work->room==0x101?1:0);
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
        const gh_enemy202_move *previous=enemy->entry.reaction_move;
        if(previous&&previous!=s)return stop(s,0x129718,GH_ACTOR_MOTION_BUSY);
        enemy->entry.reaction_move=s;
        const gh_actor_motion_status status=s->player_grab(s->player_grab_context,enemy,9,&pc);
        enemy->entry.reaction_move=previous;
        if(status)return stop(s,pc?pc:0x129718,status);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

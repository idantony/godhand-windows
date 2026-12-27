/*226E28 shares the real ranged loop; only EM65's rows and type18 differ. */
static int r704_ranged_choice_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  return s && s->enemy && s->pending_ai_pc == 0x2269f0 && s->substate67_stage == 203 &&
         s->runtime.entry == &s->enemy->entry && m == &s->enemy->motion.motion && gh_r704_ranged_bound(m) &&
         !invalid_registered_motion_witness(s) && p == s->runtime.entry->object.view.bytes &&
         p[0x2f6] == 1 && gh_r704_ranged_issued_row(m) &&
         r702_issued_attack_ended_sample(m,p) &&
         !m->step_stage && !m->sequence_stage && !m->sequence_pending;
}
static int r704_ranged_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  if (!s->enemy || s->runtime.entry != &s->enemy->entry || s->runtime.motion != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || !gh_r704_ranged_binding(&s->runtime.motion->b) ||
      invalid_registered_motion_witness(s) || !registered_own_motion_resource(s) || !positive_hp(p) ||
      ((s->substate67_stage<204||s->substate67_stage>206)&&half(p + 0x2f4)!=0x2300) ||
      p[0x17c3] || word(p + 0x6ec) || word(p + 0x6f0) ||
      s->runtime.timers->held || s->runtime.timers->loose || s->runtime.timers->room_weapon_handle)
    return 0;
  if(s->substate67_stage>=204&&s->substate67_stage<=206)
    return gh_r704_ranged_issued_row(s->runtime.motion)&&
           r702_issued_attack_ended_sample(s->runtime.motion,p);
  if (p[0x2f6] == 1)
    return gh_r704_ranged_bound(s->runtime.motion);
  if (p[0x2f6])
    return 0;
  if (s->substate67_stage == 200 && s->substate67_motion.active) {
    const unsigned row = s->reaction_resource_offset, heat = heat_category(s);
    return (row == 0x37e8 || row == 0x38e8) && heat &&
           gh_actor_motion_matches_pending_enemy_call(
               s->runtime.entry, &s->substate67_motion, s->runtime.motion, row,
               row + (row == 0x37e8 && heat == 5 ? 8 : 4), 0, 10, 0, 1);
  }
  /*The native terminal chooser may select23 again. Consume the
   *old complete sample once, then use the existing original Bind. */
  if (!p[0x2f7] && (!s->substate67_stage || s->substate67_stage == 200) &&
      gh_r704_ranged_issued_row(s->runtime.motion) && r702_issued_attack_ended_sample(s->runtime.motion, p))
    return 1;
  return !p[0x2f7] && completed_registered_motion_call(s, 0, 10, 0) &&
         (bound_recovery_row(s, 0x3724) || bound_recovery_row(s, 0x372c) || bound_recovery_row(s, 0x3734) ||
          bound_recovery_row(s, 0x3768) || bound_recovery_row(s, 0x3770) ||
          /*The same native9C floating idle is also the original
           *226E28 predecessor. No fabricated ground-idle rebind. */
          ((word(p + 0x16d4) & 0x20000000u) && bound_recovery_row(s, 0x38b8)));
}
static gh_actor_motion_status launch_r704_projectile_0026bef0(gh_enemy202_move *s, uint8_t *p)
{
  gh_enemy_entry *e = s->runtime.entry;
  gh_om_factory *f = s->projectile_factory;
  if (!f)
    return stop(s, 0x26bef0, GH_ACTOR_MOTION_UNSUPPORTED);
  put(p + 0x5f8, 0);
  gh_om_object *o = NULL;
  gh_scene_placement_status made = gh_om_factory_create_r704_3be(f, &s->projectile_create[0], e, &o);
  if (made)
    return stop(s, f->frontier ? f->frontier : 0x30fa98, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!o)
    return GH_ACTOR_MOTION_OK;
  float matrix[16], origin[4], sine, cosine;
  const float local[3] = {0, number(0x3fa66666), number(0x3e99999a)};
  memcpy(matrix, p + 0x80, 64);
  uint32_t pc = 0;
  const unsigned rank = heat_category(s);
  if (!rank || rank > 5)
    return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
  if (gh_scene_at_apply_world_001508d8(matrix, local, origin))
    return stop(s, 0x30a2b0, GH_ACTOR_MOTION_UNSUPPORTED);
  if (gh_sdk_rotation_sincos_reference_0030a5d0(number(word(p + 0x104)), &sine, &cosine,
                                                GH_STATIC_BINARY32_REFERENCE, &pc))
    return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
  const float speed = rank == 5 ? number(0x3f4ccccd) : 0.5f;
  const float velocity[3] = {mul(sine, speed), 0, mul(cosine, speed)};
  made = gh_om_factory_initialize_runtime_3be(f, o);
  if (made)
    return stop(s, f->frontier ? f->frontier : 0x1b90d0, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_om3be_state *state = (gh_om3be_state *)o->initialization;
  made = gh_om3be_launch_r704_001bb548(state, e, origin, velocity, rank, &s->impact_bindings);
  return made ? stop(s, state->common.frontier ? state->common.frontier : 0x1bb548,
                     GH_ACTOR_MOTION_UNSUPPORTED)
              : GH_ACTOR_MOTION_OK;
}

/* Original26CB8C/26CC4C/26D3D8 have no aiming or additional random draw. */
static gh_actor_motion_status launch_r406_projectile_0026bef0(gh_enemy202_move*s,uint8_t*p)
{
 gh_enemy_entry*e=s->runtime.entry;gh_om_factory*f=s->projectile_factory;
 if(!f||!gh_om3be_r406_launch_source(e))return stop(s,0x26bef0,GH_ACTOR_MOTION_UNSUPPORTED);
 const unsigned heat=heat_category(s),variant=p[0x2f7],type=variant==6?24:variant==7?25:26;
 if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
 put(p+0x5f8,0);gh_om_object*o=NULL;
 gh_scene_placement_status made=gh_om_factory_create_r406_3be(f,&s->projectile_create[0],e,&o);
 if(made)return stop(s,f->frontier?f->frontier:0x30fa98,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!o)return GH_ACTOR_MOTION_OK;
 float matrix[16],origin[4],sine,cosine;const float local[3]={0,variant==6?number(0x3e99999a):number(0x3fa66666),number(0x3e99999a)};
 memcpy(matrix,p+0x80,64);uint32_t pc=0;
 if(gh_scene_at_apply_world_001508d8(matrix,local,origin))return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
 if(gh_sdk_rotation_sincos_reference_0030a5d0(number(word(p+0x104)),&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
 const float speed=variant==9?number(0x3e99999a):heat==5?1.0f:number(0x3f4ccccd);
 const float velocity[3]={mul(sine,speed),0,mul(cosine,speed)};
 made=gh_om_factory_initialize_runtime_3be(f,o);if(made)return stop(s,f->frontier?f->frontier:0x1b90d0,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_om3be_state*state=(gh_om3be_state*)o->initialization;
 made=gh_om3be_launch_r406_001bb548(state,e,origin,velocity,heat,type,&s->impact_bindings);
 return made?stop(s,state->common.frontier?state->common.frontier:0x1bb548,GH_ACTOR_MOTION_UNSUPPORTED):GH_ACTOR_MOTION_OK;
}

#include "game_actor_motion_r406_ranged.h"
/* 226FDC reaches the common chooser only after the registered EM56
 * ranged sample ends. R406 and R806 use the same owned MD/SEQ pairs. */
static int em60_ranged23_owner(const gh_enemy202_move *s, const uint8_t *p)
{
  const gh_enemy_entry *e = s && s->enemy ? &s->enemy->entry : NULL;
  const gh_actor_motion *m = s ? s->runtime.motion : NULL;
  if (!e || !m || s->runtime.entry != e || m != &s->enemy->motion.motion ||
      s->runtime.timers != &s->enemy->timers || e->object.view.bytes != p ||
      !gh_em60_ranged23_resource(&m->b) || !positive_hp(p) || invalid_registered_motion_witness(s) ||
      !registered_own_motion_resource(s) || p[0x17c3] > 1 || word(p + 0x6ec) || word(p + 0x6f0) ||
      s->runtime.timers->held || s->runtime.timers->loose || gh_enemy_timers_room_weapon(s->runtime.timers))
    return 0;
  if (s->substate67_stage >= 204)
    return gh_em60_ranged23_bound(m);
  if (half(p + 0x2f4) != 0x2300 || p[0x2f6] > 1)
    return 0;
  if (p[0x2f6])
    return p[0x2f7] == 8 && gh_em60_ranged23_bound(m);
  if (!p[0x2f7])
    return 1;
  return p[0x2f7] == 8 && s->substate67_stage == 200 &&
         gh_actor_motion_matches_pending_enemy_call(e, &s->substate67_motion, m, 0x30c4, 0x30c8, 0, 10,
                                                    2u * p[0x17c3], 0);
}
/* The actual selector20 dependency is recovered separately from this C1. */
static gh_actor_motion_status launch_em60_projectile_0026bef0(gh_enemy202_move *s, uint8_t *p)
{
  gh_enemy_entry *e = s->runtime.entry;
  gh_om_factory *f = s->projectile_factory;
  if (!f || !gh_om3be_em60_launch_source(e))
    return stop(s, 0x26bef0, GH_ACTOR_MOTION_UNSUPPORTED);
  const unsigned heat = heat_category(s);
  if (!heat)
    return stop(s, 0x1fa010, GH_ACTOR_MOTION_UNSUPPORTED);
  put(p + 0x5f8, 0);
  gh_om_object *o = NULL;
  gh_scene_placement_status made = gh_om_factory_create_em60_3be(f, &s->projectile_create[0], e, &o);
  if (made)
    return stop(s, f->frontier ? f->frontier : 0x30fa98, GH_ACTOR_MOTION_UNSUPPORTED);
  if (!o)
    return GH_ACTOR_MOTION_OK;
  if (!e->object.view.alias_f0)
    return stop(s, 0x26d12c, GH_ACTOR_MOTION_UNSUPPORTED);
  float origin[3], sine, cosine;
  memcpy(origin, e->object.view.alias_f0, 12);
  origin[1] = add(origin[1], 1.5f);
  uint32_t pc = 0;
  if (gh_sdk_rotation_sincos_reference_0030a5d0(number(word(p + 0x104)), &sine, &cosine,
                                                GH_STATIC_BINARY32_REFERENCE, &pc))
    return stop(s, pc ? pc : 0x147988, GH_ACTOR_MOTION_UNSUPPORTED);
  const float speed = heat == 5 ? 1.0f : number(0x3f4ccccd),
              velocity[3] = {mul(sine, speed), 0, mul(cosine, speed)};
  made = gh_om_factory_initialize_runtime_3be(f, o);
  if (made)
    return stop(s, f->frontier ? f->frontier : 0x1b90d0, GH_ACTOR_MOTION_UNSUPPORTED);
  gh_om3be_state *state = (gh_om3be_state *)o->initialization;
  made = gh_om3be_launch_em60_001bb548(state, e, origin, velocity, heat, &s->impact_bindings);
  return made ? stop(s, state->common.frontier ? state->common.frontier : 0x1bb548,
                     GH_ACTOR_MOTION_UNSUPPORTED)
              : GH_ACTOR_MOTION_OK;
}
static int late_boss_ranged_return(const gh_enemy202_move*s,const uint8_t*p)
{
 if(r704_ranged_choice_owner(s,p))return 1;
 if(s&&s->enemy&&s->pending_ai_pc==0x2269f0&&s->substate67_stage==203&&em60_ranged23_owner(s,p)&&
    gh_em60_ranged23_bound(s->runtime.motion)&&card_attack_ended(s->runtime.motion,p,84,half(p+0x3ac)))return 1;
 return s&&s->enemy&&s->pending_ai_pc==0x2269f0&&s->substate67_stage==203&&
  s->runtime.entry==&s->enemy->entry&&s->runtime.motion==&s->enemy->motion.motion&&
  !invalid_registered_motion_witness(s)&&registered_own_motion_resource(s)&&positive_hp(p)&&
  half(p+0x2f4)==0x2300&&p[0x2f6]==1&&gh_actor_motion_bound_r406_ranged(s->runtime.motion);
}
static int r406_ranged_owner(const gh_enemy202_move*s,const uint8_t*p)
{
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||s->runtime.motion!=&s->enemy->motion.motion||
    s->runtime.timers!=&s->enemy->timers||invalid_registered_motion_witness(s)||!registered_own_motion_resource(s)||
    !gh_r406_ranged_binding(&s->runtime.motion->b)||!positive_hp(p)||s->runtime.timers->held||
    s->runtime.timers->room_weapon_factory||half(p+0x2f4)!=0x2300)return 0;
 if(p[0x2f6]==1)return gh_actor_motion_bound_r406_ranged(s->runtime.motion);
 if(p[0x2f6])return 0;
 if(s->substate67_stage==200&&s->reaction_resource_offset)return gh_r406_ranged_row(p[0x2f7])==s->reaction_resource_offset;
 return !p[0x2f7]&&completed_registered_motion_call(s,0,10,2u*p[0x17c3])&&
   (bound_recovery_row(s,0x25ac)||bound_recovery_row(s,0x25dc)||bound_recovery_row(s,0x25ec)||bound_recovery_row(s,0x25f4));
}
/* Selector 23 shares its turning and motion update between EM20 and EM03. */
#include "game_enemy_move_r806_phase8d.inc"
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
    /* 226A8C..226B0C share this path for 250 and 251. Preserve the
     * selected clip if 2705D8 changes the actor state before 22710C. */
    const int r202=r202_ai_owner(s,p)&&
        ((half(p+0x2f4)==0x2300&&p[0x2f7]<=1&&
          (!p[0x2f6]||(p[0x2f6]==1&&gh_actor_motion_bound_r202_ranged(motion,p[0x2f7]))))||
         (s->substate67_stage>=ROTATE&&
          (gh_actor_motion_bound_r202_ranged(motion,0)||gh_actor_motion_bound_r202_ranged(motion,1))));
    const int em03=r202||(s->enemy&&p[0x2f7]<=1&&gh_enemy203_is_r104_entry(&entry->request,work->room));
    const int em56=r406_ranged_owner(s,p);
    const int em65=r704_ranged_owner(s,p);
    const int em60=em60_ranged23_owner(s,p);
    if((!devil&&!em03&&!em56&&!em65&&!em60)||!runtime->bindings->canonical_rate)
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
            if(em56&&!s->reaction_resource_offset){
                gh_game_mt random=s->enemy->b.entry.init->random;uint32_t draw=0;unsigned variant=6;
                if(p[0x186b]!=4){
                    if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(draw&1u)variant=9;
                }
                if(variant!=9){
                    if(gh_game_mt_next_0030f348(&random,&draw))return stop(s,0x31cfe0,GH_ACTOR_MOTION_UNSUPPORTED);
                    if(!(draw&1u)&&heat>=2)variant=7;
                }
                s->enemy->b.entry.init->random=random;p[0x2f7]=(uint8_t)variant;
                s->reaction_resource_offset=gh_r406_ranged_row(variant);
                put(p+0x5f4,variant==9?80:30);put(p+0x5f0,variant==9?80:25);
            }
            if(em60&&!s->reaction_resource_offset){s->reaction_resource_offset=0x30c4;p[0x2f7]=8;put(p+0x5f0,50);put(p+0x5f4,60);}
            if (em65 && !s->reaction_resource_offset) {
              s->reaction_resource_offset = (word(p + 0x16d4) & 0x20000000u) ? 0x38e8 : 0x37e8;
              /*226E94/C4 only addresses a real optional split child. */
              if (s->reaction_resource_offset == 0x37e8 && word(p + 0x744))
                return stop(s, 0x27ea50, GH_ACTOR_MOTION_UNSUPPORTED);
              p[0x2f7] = 10;
              put(p + 0x5f4, 60);
              put(p + 0x5f0, 50);
            }
            const size_t row = (em65 || em56 || em60) ? s->reaction_resource_offset
                               : em03         ? (p[0x2f7] ? 0x19a4 : 0x19c8)
                                              : (current > maximum / 2 ? 0x1cd0 : 0x1cdc);
            const size_t sequence=row+((devil||(em65&&row==0x37e8))&&heat==5?8u:4u);
            if(!resource->bytes||!resource->file_extent_known||resource->file_extent<sequence+4||
               resource->file_extent>resource->size||motion->b.resource!=resource->bytes)
                return stop(s,0x226b10,GH_ACTOR_MOTION_BOUNDS);

            p[0x1864]=0;
            if(!em56&&!em65&&!em60){put(p+0x5f4,em03?60u:0u);put(p+0x5f0,em03?50u:25u);}
            gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,
                motion,&motion->b,word(resource->bytes+row),word(resource->bytes+sequence),
                0,10,p[0x17c3]?2:0,em60?0:1);
            if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
        static const uint32_t devil_turns[]={0,18,20,22,22,25};
        if(em03||em56||em65||em60){
            /* 226F04 scales the selected turning period by heat. */
            static const uint32_t multiplier[]={0,0x3f400000,0x3f4ccccd,0x3f666666,
                                               0x3f666666,0x3f800000};
            fenv_t env;
            if(!set_round(&env,(em65||em60)?FE_TONEAREST:FE_TOWARDZERO))return stop(s,0x226f84,GH_ACTOR_MOTION_UNSUPPORTED);
            const float turns=mul(em56?(float)word(p+0x5f0):50.0f,number(multiplier[heat]));
            if(fesetenv(&env))return stop(s,0x226f84,GH_ACTOR_MOTION_UNSUPPORTED);
            put(p+0x5f0,(uint32_t)((em65||em60)?nearbyintf(turns):turns));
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
        if(em56)put(p+0x16d4,word(p+0x16d4)|0x00400000u);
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
      if (em65) {
        int chosen = 0;
        gh_actor_motion_status status = attack_choice_00262aa8(s, p, &chosen);
        if (status)
          return status;
        if (!chosen) {
          status = choose_after_substate_002705d8(s, p);
          if (status)
            return status;
        }
        /*2270C8/D8: EM65 returns immediately, before root/markers. */
        s->substate67_stage = 5;
        return advance_state0_tail(s, p);
      }
        const gh_actor_motion_status status=(em03||em56||em60)?choose_after_substate_002705d8(s,p):
            choose_devil_002705d8(s,p);
        if(status)return status;
        s->substate67_stage=(em03||em56||em60)?ROTATE:5;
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
        if (em60) {
          if (((marks & 1u) && word(p + 0x5f8)) || s->projectile_create[0].bound) {
            gh_actor_motion_status launch = launch_em60_projectile_0026bef0(s, p);
            if (launch)
              return launch;
          }
        } else if (em65) {
          const gh_om_runtime_create *create = &s->projectile_create[0];
          const int pending =
              create->bound &&
              (!create->complete || (create->object && create->object->initialization &&
                                     ((const gh_om3be_state *)create->object->initialization)->stage < 9));
          if (((marks & 1u) && word(p + 0x5f8)) || pending) {
            gh_actor_motion_status launch = launch_r704_projectile_0026bef0(s, p);
            if (launch)
              return launch;
          }
        } else if (em56) {
          if (((marks & 1u) && word(p + 0x5f8)) || s->projectile_create[0].bound) {
            gh_actor_motion_status launch = launch_r406_projectile_0026bef0(s, p);
            if (launch)
              return launch;
          }
        } else if (em03) {
          /* 227130/227158 consume the shared arming bit before 26BEF0. */
          if (((marks & 1u) && word(p + 0x5f8)) || s->projectile_create[0].bound) {
            gh_actor_motion_status launch = launch_em03_projectile_0026bef0(s, p);
            if (launch)
              return launch;
          }
        } else if (marks && word(p + 0x5f8)) {
          gh_om_factory *factory = s->projectile_factory;
          if (!factory)
            return stop(s, 0x26bef0, GH_ACTOR_MOTION_UNSUPPORTED);
          for (unsigned side = 0; side < 2; side++) {
            if (!(marks & (1u << side)))
              continue;
            gh_om_object *projectile = NULL;
            gh_om_runtime_create *create = &s->projectile_create[side];
            gh_scene_placement_status status =
                owned ? gh_om_factory_create_transform_3be(factory, create, entry, &projectile)
                      : gh_om_factory_create_0030fa98(factory, create, 0x3be, 0xffff, &projectile);
            if (status)
              return stop(s, factory->frontier ? factory->frontier : 0x30fa98, GH_ACTOR_MOTION_UNSUPPORTED);
            if (projectile) {
              status = gh_om_factory_initialize_runtime_3be(factory, projectile);
              if (status)
                return stop(s, factory->frontier ? factory->frontier : 0x1b90d0,
                            GH_ACTOR_MOTION_UNSUPPORTED);
              gh_actor_motion_status launch = launch_devil_projectile_0026bef0(s, p, side, projectile);
              if (launch)
                return launch;
            }
          }
          put(p + 0x5f8, 0);
        } else
          put(p + 0x5f8, 1);
        if(marks)put(p+0x5fc,1);
        if(word(p+0x5fc))put(p+0x16d4,word(p+0x16d4)&~0x400u);
        s->substate67_stage=5;
    }
    return advance_state0_tail(s,p);
}

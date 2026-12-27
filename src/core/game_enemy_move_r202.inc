/* 26A558/273F08: 251 swaps its own TM3 members, flashing while the
 * hit timer is active and exposing the named eye mesh at half vitality. */
static gh_actor_motion_status r202_texture_0026a558(gh_enemy202_move *s,uint8_t *p)
{
 gh_actor_motion *motion=s->runtime.motion;
 if(!motion||!gh_actor_motion_r202_entry_owner(&motion->b))return stop(s,0x26a558,GH_ACTOR_MOTION_UNSUPPORTED);
 if(word(p+0x16d4)&0x10u)return GH_ACTOR_MOTION_OK;
 gh_enemy_entry *entry=s->runtime.entry;gh_actor_model *model=&entry->initialize.model.model;
 gh_bundle_entry exchange={0};
 if(gh_enemy_resource_directory_entry(&entry->resource,0x60,"TXE",&exchange))return stop(s,0x149ad8,GH_ACTOR_MOTION_BOUNDS);
 uint8_t mapped[16];int applied=0;
 gh_actor_model_status status=gh_actor_texture_exchange_00149ad8(&entry->initialize.model.texture,&exchange,0,mapped,&applied);
 if(status)return stop(s,0x149ad8,GH_ACTOR_MOTION_BOUNDS);
 const int half_vitality=(int16_t)half(p+0x54a)<=(int16_t)half(p+0x548)/2;
 gh_player_mesh_reference eye={0};int found=0;
 if(half_vitality){const uint8_t *name=elf_span(s->elf,s->elf_bytes,0x42cac8,8);
  if(!name)return stop(s,0x14b730,GH_ACTOR_MOTION_BOUNDS);
  if(gh_actor_model_find_mesh_0014b730(model,name,8,&eye,&found))return stop(s,0x14b730,GH_ACTOR_MOTION_UNSUPPORTED);
 }
 if(half_vitality){put(p+0x16d4,word(p+0x16d4)|0x10u);put(p+0x254,word(p+0x254)|0x10000000u);}
 if(applied)memcpy(p+0x2d4,mapped,16);
 if(half_vitality){if(found&&gh_actor_model_node_mask_flags(model,(unsigned)eye.mesh_index,0x380,0xfffffffeu,0))return stop(s,0x273f84,GH_ACTOR_MOTION_UNSUPPORTED);}
 else{const unsigned timer=p[0x17b0];const int flash=timer&&((timer&1u)||timer>=8);
  put(p+0x254,flash?word(p+0x254)|0x10000000u:word(p+0x254)&~0x10000000u);}
 return GH_ACTOR_MOTION_OK;
}

/* 2412A8: chapter2's registered251 entry, preserving both explicit C1 calls,
 * the mode2/options0 peer query and ten genuinely empty polls. */
static gh_actor_motion_status advance_r202_entry_002412a8(gh_enemy202_move *s,uint8_t *p)
{
 enum{BIND=110,SAMPLE,ROTATE,TRANSLATE,QUERY};
 gh_enemy_actor *a=s->enemy;gh_actor_motion *m=a?&a->motion.motion:NULL;
 if(!m||!gh_actor_motion_r202_entry_owner(&m->b)||(word(p+0x2f4)&0xff00ffffu)!=0x7700u||p[0x2f6]>3||!a->b.canonical_rate)
  return stop(s,0x2412a8,GH_ACTOR_MOTION_UNSUPPORTED);
 uint32_t pc=0;const gh_title_player_view *actor=&a->entry.object.view;
 if(!s->substate67_stage){s->substate67_phase=p[0x2f6];s->substate67_stage=(p[0x2f6]==0||p[0x2f6]==2)?BIND:SAMPLE;}
 if(s->substate67_stage==BIND){const int rest=s->substate67_phase==2;
  const size_t row=rest?0x18f0:0x1a50;gh_actor_motion_call *call=&s->substate67_motion;
  if(!call->active){gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(call,m,&m->b,
    word(m->b.resource+row),word(m->b.resource+row+4),rest?0x41200000u:0,rest?0:3,0,1);
   if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);}
  gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
  if(status)return stop(s,call->frontier?call->frontier:0x2a8578,status);
  put_half(p+0x568,10);++p[0x2f6];s->substate67_phase=p[0x2f6];s->substate67_stage=SAMPLE;
 }
 if(s->substate67_stage==SAMPLE){
  if(!gh_actor_motion_bound_r202_entry(m))return stop(s,0x2412a8,GH_ACTOR_MOTION_UNSUPPORTED);
  put(p+0x16d0,word(p+0x16d0)|0x30000u);put(p+0x54c,0x40400000);int ended=0;
  gh_actor_motion_status status=gh_actor_motion_step_00157c18(m,*a->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
  if(status)return stop(s,pc?pc:0x157c18,status);
  if(s->substate67_phase==1&&ended)++p[0x2f6];
  s->substate67_stage=ROTATE;
 }
 if(s->substate67_stage==ROTATE){
  if(gh_player_root_rotation_scaled_0014f9f0(actor,a->entry.b.work,1,GH_STATIC_BINARY32_REFERENCE,&pc))
   return stop(s,pc?pc:0x14f9f0,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=TRANSLATE;
 }
 if(s->substate67_stage==TRANSLATE){float scale=1;
  if(s->substate67_phase==1){const float own_scale=number(word(p+0x118));fenv_t env;
   if(!isfinite(own_scale)||own_scale<=0||!set_round(&env,FE_TOWARDZERO))return stop(s,0x241394,GH_ACTOR_MOTION_UNSUPPORTED);
   volatile float inverse=1.0f/own_scale;scale=inverse;
   if(fesetenv(&env)||!isfinite(scale))return stop(s,0x241394,GH_ACTOR_MOTION_UNSUPPORTED);}
  if(gh_player_root_translation_scaled_0014f928(actor,a->entry.b.work,scale,GH_STATIC_BINARY32_REFERENCE,&pc))
   return stop(s,pc?pc:0x14f928,GH_ACTOR_MOTION_UNSUPPORTED);
  s->substate67_stage=QUERY;
 }
 if(s->substate67_stage==QUERY){
  if(s->substate67_phase==3){int wake=!!(word(p+0x16d0)&0x20000000u);
   if(!wake){const gh_player_target_bindings *b=&s->targets;float origin[3];
    if(b->pools!=a->entry.b.pools||b->actors!=a->b.actors||b->player!=s->player||!position(actor,origin))return stop(s,0x291010,GH_ACTOR_MOTION_UNSUPPORTED);
    gh_player_target peer={0};gh_player_target_status status=gh_enemy_entry_target_00291010(b,a->entry.b.init,origin,
      number(word(p+0x104)),100,number(0x40490fdb),actor,&peer,&pc);
    if(status)return stop(s,pc?pc:0x291010,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!peer.handle){const uint16_t timer=(uint16_t)(half(p+0x568)-1u);put_half(p+0x568,timer);wake=(int16_t)timer<=0;}
   }
   if(wake){memcpy(p+0x6d0,actor->alias_f0,12);put(p+0x6e0,word(p+0x104));enemy_decision(p,0,0x75,0);}
  }
  s->substate67_stage=5;
 }
 return advance_state0_tail(s,p);
}

/* 43DB40[251-200]=24C6B8: live ordinary Square uses the same
 * three MD1 hurt rows as 250. The issued C1 and debit survive Take expiry. */
static int r202_square_reaction(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_actor_motion *m=s->runtime.motion;const gh_enemy_entry *e=s->runtime.entry;
 if(!s->enemy||e!=&s->enemy->entry||m!=&s->enemy->motion.motion||!m||
    !(gh_actor_motion_r202_entry_owner(&m->b)||gh_r202_escort_model(m->b.model,&e->object.view))||
    m->b.model->root.bytes!=p||
    !positive_hp(p)||word(p+0x17b4)!=3||word(p+0x17ac)!=half(p+0x54a)+3u||
    word(p+0x17ac)>half(p+0x548)||word(p+0x6ec)||p[0x17c3]>1||p[0x2f7]||
    (s->pending_ai_pc&&s->pending_ai_pc!=0x24c3c8))return 0;
 const int escort=e->request.entry_number!=0;
 const unsigned mode=half(p+0x2f4),phase=p[0x2f6];
 if((mode!=1||phase>1)&&!(mode==0&&s->state1_phase>=17))return 0;
 if(s->substate67_motion.active&&s->state1_phase==7){
  for(size_t row=escort?0x1680:0x9b0;row<=(escort?0x1688u:0x9c0u);row+=8)
   if(gh_actor_motion_matches_pending_enemy_call(e,&s->substate67_motion,m,row,row+4,0,2,p[0x17c3]?2:0,1))return 1;
  return 0;
 }
 if(phase||(s->state1_phase>=8&&s->state1_phase!=29))
  return completed_registered_motion_call(s,0,2,p[0x17c3]?2:0)&&
   (escort?(bound_recovery_row(s,0x1680)||bound_recovery_row(s,0x1688)):
    (bound_recovery_row(s,0x9b0)||bound_recovery_row(s,0x9b8)||bound_recovery_row(s,0x9c0)));
 if(escort&&gh_r202_native_guard_square_sample(m))return 1;
 if(escort)return completed_registered_motion_call(s,0,10,0)&&bound_recovery_row(s,0x17f8);
 return registered_motion(&s->runtime)&&!invalid_registered_motion_witness(s)&&m->bound&&m->complete&&m->sequence_valid;
}
/* Shared with the separately owned death/reaction sound certificate. Only
 * the synchronous original call publishes this native producer pointer. */
static gh_actor_motion_status r202_square_sound(gh_enemy202_move *s,
 const gh_motion_sound_request *request,uint32_t *handle,uint32_t *pc)
{
 gh_actor_motion *m=s->runtime.motion;
 if(!m||!m->b.sound||!r202_square_reaction(s,m->b.model->root.bytes)||
    s->enemy->entry.reaction_move)return stop(s,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
 s->reaction_sound=*request;s->enemy->entry.reaction_move=s;
 const gh_actor_motion_status status=m->b.sound(m->b.sound_context,&s->reaction_sound,handle,pc);
 s->enemy->entry.reaction_move=NULL;return status;
}

/* 437150[250/251-202] and437988[250/251-202] select the same
 * original EM50 attack leaves. Reuse the recovered MD1 FSM and AT shapes. */
static int r202_melee_owner(const gh_enemy202_move *s,const uint8_t *p,unsigned action)
{
 if(action!=0x15&&action!=0x16)return 0;
 const gh_actor_motion *m=s->runtime.motion;
 if(!s->enemy||s->runtime.entry!=&s->enemy->entry||m!=&s->enemy->motion.motion||
  !m||!gh_actor_motion_r202_entry_owner(&m->b)||m->b.model->root.bytes!=p||!positive_hp(p)||
  p[0x17c3]>1||p[0x2f7]||word(p+0x6ec)||s->enemy->timers.held||s->enemy->timers.room_weapon_factory||
  s->enemy->timers.room_weapon_handle||s->enemy->timers.room_weapon_stage||
  s->pending_ai_pc!=(action==0x15?0x21a538u:0x21fd50u))return 0;
 if(half(p+0x2f4)==action*0x100u&&!p[0x2f6]){
  const gh_actor_motion_call *call=&s->substate67_motion;
  if(call->active){
   static const uint16_t rows[][2]={{0x1974,0x197c},{0x1974,0x1980},{0x19d0,0x19d4},
    {0x19d0,0x19dc},{0x19e0,0x19e4},{0x924,0x928},{0x19bc,0x19c0},{0x19bc,0x19c4}};
   for(unsigned i=action==0x16?6u:0u;i<(action==0x16?8u:6u);++i)
    if(gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,call,m,rows[i][0],rows[i][1],0,10,2u*p[0x17c3],1))return 1;
   return 0;
  }
  return registered_motion(&s->runtime)&&!invalid_registered_motion_witness(s);
 }
 return (p[0x2f6]==1||s->substate67_stage)&&gh_actor_motion_bound_r202_melee(m,action);
}
static int r202_melee_return(const gh_enemy202_move *s,const uint8_t *p)
{
 const unsigned action=s->pending_ai_pc==0x21a538?0x15:s->pending_ai_pc==0x21fd50?0x16:0;
 const gh_actor_motion *m=s->runtime.motion;
 return action&&s->state71_exit&&s->substate67_stage==(action==0x15?166u:205u)&&
  r202_melee_owner(s,p,action)&&m->motion.frames&&card_attack_ended(m,p,m->motion.frames,half(p+0x3ac));
}

/* 43C240/43C420 select 1964/196C for 251. Only take this branch
 * after 2413D0 has issued the frame-10 idle and switched to 75. */
static int r202_jump75_owner(const gh_enemy202_move *s,const uint8_t *p)
{
 const gh_actor_motion *m=s->runtime.motion;
 if(s->pending_ai_pc!=0x240548||!m||half(p+0x2f4)!=0x7500||p[0x2f6]>3||p[0x2f7]||
    !gh_actor_motion_r202_entry_owner(&m->b)||m->b.model->root.bytes!=p)return 0;
 const uint16_t flags=p[0x17c3]?2:0;
 const unsigned phase=p[0x2f6];
 const gh_actor_motion_call *call=&s->substate67_motion;
 if(call->active&&((!phase&&s->substate67_stage==60)||(phase==2&&s->substate67_stage==67))){
  const size_t row=phase?0x196c:0x1964;
  return gh_actor_motion_matches_pending_enemy_call(s->runtime.entry,call,m,row,row+4,0,3,flags,1);
 }
 if(!phase)return completed_registered_motion_call(s,0x41200000u,0,0)&&bound_recovery_row(s,0x18f0);
 return completed_registered_motion_call(s,0,3,flags)&&bound_recovery_row(s,phase==3?0x196c:0x1964);
}

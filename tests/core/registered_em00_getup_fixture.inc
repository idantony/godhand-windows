static gh_actor_motion_status getup_release_probe(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *frontier)
{
 landing_release_probe *p=opaque;
 /* Old528 flags7 releases kind0/mode2; explicit actor570 uses0/0. */
 C(actor->bytes==p->actor->bytes&&kind==0&&(mode==0||mode==2));++p->attempts;
 if(p->reject){*frontier=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 ++p->accepted;return GH_ACTOR_MOTION_OK;
}
/* Genuine factory MD0, retained own resource, new257948 invocation. */
static void registered_em00_getup_rows(const uint8_t *elf,size_t elf_bytes,
 const uint8_t *resource,size_t bytes,gh_enemy_actor *enemy,const gh_title_player_view *player)
{
 gh_enemy_entry *e=&enemy->entry;gh_actor_model *model=&e->initialize.model.model;uint8_t *p=model->root.bytes;
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_bytes));
 landing_release_probe release={.actor=&model->root};
 gh_actor_motion_bindings b={.model=model,.work=e->b.work,.resource=resource,.resource_bytes=bytes,
   .ik_globals=&ik,.effect=getup_release_probe,.context=&release};
 gh_actor_motion *motion=&enemy->motion.motion;word_at(p+0x570,0);word_at(p+0x574,0);
 C(!gh_actor_motion_begin_002a8578(motion,&b,read_word(resource+0x528),SIZE_MAX,0));
 gh_actor_motion_call old={0};C(!gh_actor_motion_call_open_parameters_002a8578(&old,motion,&b,
   read_word(resource+0x528),read_word(resource+0x52c),0,0,0,1)&&!gh_actor_motion_call_step_002a8578(&old));
 const gh_game_mt random=e->b.init->random;uint8_t heat[sizeof(e->b.init->heat)];memcpy(heat,e->b.init->heat,sizeof(heat));
 const gh_object_view resource_before=e->resource;const uint32_t flags=read_word(p+0x16d0);
 const uint32_t rate=read_word(p+0x5a8);word_at(p+0x548,0x0018004a);enemy->b.canonical_rate=NULL;
 /* A former counter is NOT a phase1 getup; no oldC1/state borrowing. */
 word_at(p+0x2f4,0x00010d01);gh_enemy202_move denied={.stage=8};
 C(gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_bytes)&&denied.frontier==0x24c0f0);
 for(unsigned profile=0;profile<3;++profile)for(unsigned mirror=0;mirror<2;++mirror){
  const unsigned row=profile==0?0x360:profile==1?0x358:0x368;
  word_at(p+0x2f4,0x0d01);word_at(p+0x3ac,profile?0x200:0);word_at(p+0x17cc,profile==1?0x3f800000:0);
  word_at(p+0x5b4,0);word_at(p+0x5b8,0);word_at(p+0x6ec,0);p[0x17c3]=(uint8_t)mirror;
  word_at(p+0x570,0);word_at(p+0x574,0); /* Component active-effect0 exercises real release pause. */
  const unsigned before=release.attempts;release.reject=1;
  gh_enemy202_move move={.stage=8};C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes));
  gh_actor_motion_call *call=&move.substate67_motion;
  if(move.frontier!=0x306200)fprintf(stderr,"getup row%X mirror%u pc%X stage%u\n",row,mirror,move.frontier,move.substate67_stage);
  C(move.frontier==0x306200&&call->active&&!call->complete&&call->release_previous&&
    call->motion_offset==read_word(resource+row)&&call->candidate_offset==read_word(resource+row+4)&&
    !call->start_frame_bits&&call->blend_frames==10&&call->flags==mirror*2&&release.attempts==before+1&&!p[0x2f6]);
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x306200&&release.attempts==before+2&&!p[0x2f6]);
  release.reject=0;C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes));
  if(move.frontier!=0x157c18)fprintf(stderr,"getup bound row%X pc%X stage%u phase%u\n",row,move.frontier,move.substate67_stage,p[0x2f6]);
  const unsigned after=release.attempts;C(after>=before+3);
  C(move.frontier==0x157c18&&call->complete&&motion->original_call.complete&&motion->original_call.release_previous&&p[0x2f6]==1&&release.attempts==after);
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_bytes)&&move.frontier==0x157c18&&release.attempts==after);
  gh_enemy202_move fresh={.stage=8};C(gh_enemy202_move_00208be0(&fresh,enemy,player,elf,elf_bytes)&&fresh.frontier==0x157c18&&release.attempts==after);
  const gh_actor_motion bound=*motion;
  for(unsigned bad=0;bad<9;++bad){
   *motion=bound;e->resource=resource_before;model->native_identity=model;e->published=1;
   if(bad==0)e->resource.source.generation++;
   if(bad==1)motion->original_call.release_previous=0;
   if(bad==2)motion->sequence_offset++;
   if(bad==3)motion->original_call.blend_frames=3;
   if(bad==4)motion->original_call.start_frame_bits=0x40a00000;
   if(bad==5)motion->b.borrowed_resource_handle=1;
   if(bad==6)model->native_identity=NULL;
   if(bad==7)e->published=0;
   if(bad==8)p[0x2f7]=1;
   denied=(gh_enemy202_move){.stage=8};const gh_actor_motion_status no=gh_enemy202_move_00208be0(&denied,enemy,player,elf,elf_bytes);
   if(!no||((bad!=7||denied.frontier)&&denied.frontier!=0x24c0f0&&denied.frontier!=0x257948))fprintf(stderr,"getup guard%u row%X pc%X status%u\n",bad,row,denied.frontier,no);
   C(no&&
      (denied.frontier==0x24c0f0||denied.frontier==0x257948||(bad==7&&no==GH_ACTOR_MOTION_ARGUMENT&&!denied.frontier))&&release.attempts==after);
   p[0x2f7]=0;
  }
  *motion=bound;e->resource=resource_before;model->native_identity=model;e->published=1;
  /* The original200 pressure trigger has real CORE8C side effects: retain
   * that boundary, but never repeat the already completed C1 on retry. */
  word_at(p+0x5b4,200);p[0x2f6]=0;
  gh_enemy202_move wake={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x257948,.substate67_stage=231};
  C(gh_enemy202_move_00208be0(&wake,enemy,player,elf,elf_bytes)&&wake.frontier==0x26f120&&release.attempts==after&&!p[0x2f6]);
  C(gh_enemy202_move_00208be0(&wake,enemy,player,elf,elf_bytes)&&wake.frontier==0x26f120&&release.attempts==after);
  word_at(p+0x5b4,0);p[0x2f6]=1;
  if(profile==1){
   /* Explicit ended-sampler continuation: actual270C78 default200 stores
    * 010F with no sound/MT call; do not pretend a clip was sampled here. */
   gh_enemy202_move choose={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x257948,.substate67_stage=233};
   (void)gh_enemy202_move_00208be0(&choose,enemy,player,elf,elf_bytes);
   C(read_word(p+0x2f4)==0x0f01&&choose.frontier!=0x270c78);word_at(p+0x2f4,0x00010d01);
  }
  /* Consumer vectors use the actual stored FX descriptor; no claim that
   * this component sampled its frame28 or played any future SEQ sound. */
  word_at(p+0x3ac,(1u<<16)|8u);memset(p+0x3b0,0,12);p[0x3b0]=0x58;p[0x3b1]=2;
  word_at(p+0x3b4,UINT32_MAX);p[0x3b9]=1;
  gh_game_effects *effects=calloc(1,sizeof(*effects));C(effects);
  gh_enemy202_move fx={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x257948,.substate67_stage=9};
  fx.impact_bindings.storage.effects=effects;
  C(gh_enemy202_move_00208be0(&fx,enemy,player,elf,elf_bytes));
  if(profile==2){
   C(fx.frontier==0x306528&&fx.death_effect_create.active&&!fx.death_effect_cursor);
   const gh_effect_create_call paused=fx.death_effect_create;
   C(gh_enemy202_move_00208be0(&fx,enemy,player,elf,elf_bytes)&&fx.frontier==0x306528&&!memcmp(&paused,&fx.death_effect_create,sizeof(paused)));
  }else C(fx.frontier==0x14fb48&&!fx.death_effect_create.active);
  free(effects);word_at(p+0x3ac,8);
  gh_enemy202_move pitch={.stage=8,.dispatch_pc=0x24c0f0,.pending_ai_pc=0x257948,.substate67_stage=11};
  C(gh_enemy202_move_00208be0(&pitch,enemy,player,elf,elf_bytes)&&pitch.frontier==0x131e10&&!pitch.death_ground_cursor);
  C(gh_enemy202_move_00208be0(&pitch,enemy,player,elf,elf_bytes)&&pitch.frontier==0x131e10&&!pitch.death_ground_cursor);
  C(read_word(p+0x548)==0x0018004a&&!memcmp(&random,&e->b.init->random,sizeof(random))&&!memcmp(heat,e->b.init->heat,sizeof(heat)));
  printf("PASS genuineMD0 dep%X getup row%X mirror%u start0/blend10/C1, release+sampler retry, nine typed/source/parameter refusals, pressure200 boundary, original HP24/fullMT/Heat retained\n",read_word(p+0x564),row,mirror);
 }
 /* Genuine original release before the factory/model lifetime ends. */
 word_at(p+0x3ac,0);gh_actor_motion_call cleanup={0};C(!gh_actor_motion_call_open_release_002a84a8(&cleanup,motion,getup_release_probe,&release)&&!gh_actor_motion_call_release_step_002a84a8(&cleanup));
 word_at(p+0x16d0,flags);word_at(p+0x5a8,rate);
}

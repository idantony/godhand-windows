/* Own220 ordinary AI input, genuine factory resource and idle C1. */
typedef struct {const gh_enemy_entry *entry;const gh_motion_sound_request *pending;} transform_idle_sound_probe;
static gh_actor_motion_status transform_idle_sample_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 transform_idle_sound_probe *p=context;gh_sequence_sound_proof proof;
 TM_CHECK(cue->model==&p->entry->initialize.model.model&&gh_actor_motion_sequence_sound_proof(cue,&proof));
 if(!p->pending){p->pending=cue;*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 TM_CHECK(p->pending==cue);p->pending=NULL;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static void transform_idle_component(gh_enemy_entry *e,gh_actor_motion *motion,const gh_enemy_actor_bindings *b)
{
 /* Retain the registered MD and its paired texture for either dependency. */
 uint8_t *a=e->object.view.bytes;const gh_actor_motion_bindings binding=motion->b;
 gh_actor_motion_call call={0};TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&binding,
  word(e->resource.bytes+0x1bc0),word(e->resource.bytes+0x1bc4),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&call));
 uint8_t player_bytes[0x700]={0};tf_put(player_bytes+0x548,0x00640064);
 gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes),.alias_f0=player_bytes+0xf0};
 gh_enemy_node_cache nodes={0};gh_enemy_hitareas hitareas={0};gh_enemy_timers timers={0};
 const gh_enemy_move_actor runtime={e,b,&nodes,&hitareas,motion,&timers};
 uint8_t before[GH_EM202_BYTES];memcpy(before,a,sizeof(before));const gh_game_mt random=e->b.init->random;
 const int street=e->request.dependency_kind==0x221;
 const int16_t room=e->b.work->room;
 if(!street)e->b.work->room=0x102;
 const gh_core_save_view save=e->b.save;uint8_t level[0x20]={0};e->b.save=(gh_core_save_view){level,sizeof(level)};
 tf_put(a+0x2f4,0x00010000);tf_put(a+0x16d0,word(a+0x16d0)&~0x200000u);
 tf_put(a+0x618,0x42c80000);tf_put(a+0x760,0);tf_put(a+0x768,0);tf_put(a+0x16d8,1);
 tf_put(a+0x6ec,0);tf_put(a+0x16c0,0);tf_put(a+0x1734,0);tf_put(a+0x770,0);tf_put(a+0x17cc,0);
 uint8_t *manager=e->b.init->enemies;uint8_t saved_manager[sizeof(e->b.init->enemies)];memcpy(saved_manager,manager,sizeof(saved_manager));
 manager[0x53b]=manager[0x53c]=manager[0x53d]=manager[0x5a5]=manager[0x5b5]=0;
 tf_put(manager+0x530,0);tf_put(manager+0x514,0);tf_put(manager+0x510,0);
 const uint32_t flags=word((uint8_t*)e->b.work+0x5e4);tf_put((uint8_t*)e->b.work+0x5e4,flags&~0x01000000u);
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46,
   .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
 const gh_actor_motion_status status=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
 fprintf(stderr,"OWN220_IDLE profile rank1/far status%u pc%08X state%08X mt%u/%u\n",status,move.frontier,word(a+0x2f4),e->b.init->random.index,random.index);
 TM_CHECK(status&&move.frontier!=0x262aa8&&word(a+0x2f4)==0x1200&&!memcmp(&random,&e->b.init->random,sizeof(random)));
 /* Pure caller threshold vectors: disable the attack bit, keep actual C1,
  * and make both door predicates return on their original angle gate. */
 uint8_t base[GH_EM202_BYTES];memcpy(base,a,sizeof(base));
 memset(base+0xf0,0,12);tf_put(base+0xfc,0x3f800000);tf_put(base+0x104,0);
 memset(base+0x490,0,12);memset(base+0x16a0,0,12);tf_put(base+0x16a0,0x41200000);
 memset(base+0x1690,0,12);tf_put(base+0x1698,0x41200000);tf_put(base+0x16dc,0);tf_put(base+0x16ec,0);base[0x1864]=0;
 const unsigned ranks[]={0,1,2,3,6,100},scores[]={0,1000,3000,5000},categories[]={1,2,3,5};
 const float ranges[]={0,1,4,9,25,64,100,145};unsigned vectors=0;
 const gh_actor_motion bound=*motion;const gh_object_view resource=e->resource;
 if(e->request.flags==0x02000000u){
  for(unsigned low=0;low<2;++low)for(unsigned high=0;high<2;++high)for(unsigned mirror=0;mirror<2;++mirror){
   memcpy(a,base,sizeof(base));*motion=bound;
   const uint16_t score=high?5000:1000;memcpy(level+0x1c,&score,2);
   tf_put(a+0x2f4,0);a[0x17c3]=(uint8_t)mirror;
   gh_actor_motion_call idle={0};
   TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&idle,motion,&binding,
     word(resource.bytes+0x1bc0),word(resource.bytes+0x1bc4),0,10,2u*mirror,1)&&
     !gh_actor_motion_call_step_002a8578(&idle));
   tf_put(a+0x2f4,0x02002300);tf_put(a+0x548,((low?165u:306u)<<16)|330u);
   tf_put(a+0x16d0,0x04200102);tf_put(a+0x16d4,0x08100000);tf_put(a+0x570,0xffff);
   tf_put(player_bytes+0xf8,0x41200000);
   gh_enemy202_move ranged={.stage=10,.pending_ai_pc=0x2269f0,.devil_selector=transform_reaction_unused_selector};
   const gh_game_mt expected=e->b.init->random;
   motion->original_call.candidate_offset++;
   TM_CHECK(gh_enemy_devil_move_00208be0(&ranged,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
      ranged.frontier==0x2269f0&&!ranged.substate67_motion.active&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
   motion->original_call.candidate_offset--;
   const unsigned row=low?0x1cdc:0x1cd0;
   for(unsigned retry=0;retry<2;++retry){
    int rc=gh_enemy_devil_move_00208be0(&ranged,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
    if(ranged.frontier!=0x1fd610)fprintf(stderr,"Devil ranged pc%X stage%u state%X rc%d\n",ranged.frontier,ranged.substate67_stage,word(a+0x2f4),rc);
    TM_CHECK(rc&&ranged.frontier==0x1fd610&&ranged.substate67_motion.complete&&
      motion->original_call.release_previous&&motion->motion.offset==word(resource.bytes+row)&&
      motion->flags==mirror*2&&motion->sequence_offset==word(resource.bytes+row+4+4*high)&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
   }
   TM_CHECK(death_half(a+0x3ae)==1&&a[0x3b1]==0x42+2*low+high);
   a[0x3b1]^=1;
   TM_CHECK(gh_enemy_sequence_effects_0014fb48(&ranged)&&ranged.frontier==0x14fb48);
   a[0x3b1]^=1;
   TM_CHECK(gh_enemy_sequence_effects_0014fb48(&ranged)&&ranged.frontier==0x306528);
  }
  memset(level+0x1c,0,2);*motion=bound;memcpy(a,base,sizeof(base));tf_put(player_bytes+0xf8,0);
 }
 for(unsigned row=0;row<2;++row)for(unsigned mirror=0;mirror<2;++mirror){
  memcpy(a,base,sizeof(base));tf_put(a+0x2f4,row?0x00020000:0);a[0x17c3]=(uint8_t)mirror;
  gh_actor_motion_call idle={0};TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&idle,motion,&motion->b,
    word(e->resource.bytes+0x1bc0+row*8),word(e->resource.bytes+0x1bc4+row*8),0,10,(uint16_t)(mirror*2),1)&&
    !gh_actor_motion_call_step_002a8578(&idle)&&idle.complete&&idle.release_previous&&
    motion->flags==mirror*2&&motion->original_call.flags==mirror*2);
  if(mirror){
   for(unsigned bad=0;bad<12;++bad){
    gh_actor_motion_bindings next=motion->b;gh_actor_motion_call denied={0};
    const uint32_t state=row?0x00020000:0;tf_put(a+0x2f4,state);a[0x17c3]=1;
    if(bad==0)e->resource.source.generation++;if(bad==1)next.borrowed_resource_handle=1;
    if(bad==2)next.resource_bytes--;if(bad==3)a[0x2f6]=1;if(bad==4)a[0x2f7]=1;
    if(bad==5)a[0x17c3]=0;
    TM_CHECK(gh_actor_motion_call_open_parameters_002a8578(&denied,motion,&next,
      word(resource.bytes+0x1bc0+row*8)+(bad==6),word(resource.bytes+0x1bc4+row*8)+(bad==7),
      bad==8?0x3f800000:0,bad==9?2:10,bad==10?0x42:bad==11?4:2,1)==GH_ACTOR_MOTION_UNSUPPORTED&&
      denied.frontier==0x157568&&!denied.active);
    e->resource=resource;
   }
  }
  /* A rank-two decision can replace either idle with a combo. The
   * outgoing idle and its exact mirror still own the first call. */
  if(!row&&!street){
   const gh_actor_motion old=*motion;
   e->b.work->room=0x105;
   tf_put(a+0x2f4,0x1600);tf_put(a+0x548,(330u<<16)|330);tf_put(a+0x6ec,0);
   tf_put(a+0x5a8,0x3f800000);tf_put(a+0x104,0);tf_put(a+0x570,0xffff);
   tf_put(level+0x1c,1000);
   memcpy(player.alias_f0,e->object.view.alias_f0,16);tf_put(player_bytes+0xf8,0x40000000);
   const gh_game_mt initial=e->b.init->random;
   gh_enemy_hitareas empty={0};
   for(unsigned unit=1;unit<5;unit++){empty.created[unit]=1;empty.units[unit].fallback=1;}
   gh_enemy_move_actor combo_runtime=runtime;combo_runtime.hitareas=&empty;
   gh_enemy202_move combo={.stage=10,.pending_ai_pc=0x21fd50,.player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
   motion->original_call.candidate_offset++;
   gh_actor_motion_status denied_combo=gh_enemy_devil_move_00208be0(&combo,&combo_runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
   if(combo.frontier!=0x21fd50)fprintf(stderr,"devil combo rejected mirror%u rc%d pc%X stage%u state%X\n",mirror,denied_combo,combo.frontier,combo.substate67_stage,word(a+0x2f4));
   TM_CHECK(denied_combo&&combo.frontier==0x21fd50&&!combo.substate67_motion.active&&
      !memcmp(&initial,&e->b.init->random,sizeof(initial)));
   motion->original_call.candidate_offset--;
   combo=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x21fd50,.player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
   gh_actor_motion_status rc=gh_enemy_devil_move_00208be0(&combo,&combo_runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
   if(!combo.substate67_motion.complete)fprintf(stderr,"devil combo mirror%u rc%d pc%X stage%u state%X\n",mirror,rc,combo.frontier,combo.substate67_stage,word(a+0x2f4));
   TM_CHECK(rc&&combo.substate67_motion.complete&&motion->original_call.complete&&
      motion->original_call.flags==2u*mirror&&motion->original_call.blend_frames==5&&
      motion->motion.offset==word(resource.bytes+0x1c7c)&&motion->sequence_offset==word(resource.bytes+0x1c80)&&
      !memcmp(&initial,&e->b.init->random,sizeof(initial)));
   *motion=old;e->b.work->room=0x102;tf_put(level+0x1c,0);tf_put(player_bytes+0xf8,0);
  }
  /* Actual211C08 opens both C1 calls, then pauses before sample on a bad
   * rate. Resume that same call through its genuine sampler/root consumers;
   * this component deliberately retains the absent-body1FD610 boundary. */
  memcpy(a,base,sizeof(base));tf_put(a+0x2f4,row?0x00020000:0);a[0x17c3]=(uint8_t)mirror;
  memcpy(player.alias_f0,e->object.view.alias_f0,16);float xyz[3];memcpy(xyz,player.alias_f0,12);xyz[0]+=2;xyz[2]+=2;
  memcpy(player.alias_f0,xyz,12);manager[0x53c]=1;
  const gh_actor_motion_bindings prior_bindings=motion->b;
  transform_idle_sound_probe cue={.entry=e};motion->b.sound=transform_idle_sample_sound;motion->b.sound_context=&cue;
  gh_enemy_actor_bindings sample_b=*b;float sample_rate;const uint32_t nan=0x7fc00000;memcpy(&sample_rate,&nan,4);sample_b.canonical_rate=&sample_rate;
  gh_enemy_move_actor sample_runtime=runtime;sample_runtime.bindings=&sample_b;
  const gh_game_mt initial=e->b.init->random;
  gh_enemy202_move sample={.stage=10,.pending_ai_pc=0x211c08,.player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
  TM_CHECK(gh_enemy_devil_move_00208be0(&sample,&sample_runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    sample.frontier==0x157c18&&sample.substate67_motion.complete&&sample.substate67_motion.release_previous&&
    motion->flags==mirror*2&&motion->original_call.flags==mirror*2&&!word(a+0x430)&&
    !memcmp(&initial,&e->b.init->random,sizeof(initial)));
  sample_rate=*b->canonical_rate;
  gh_actor_motion_status sampled=gh_enemy_devil_move_00208be0(&sample,&sample_runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
  if(sampled==GH_ACTOR_MOTION_CALLEE&&sample.frontier==0x2cba48)
   sampled=gh_enemy_devil_move_00208be0(&sample,&sample_runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
  TM_CHECK(sampled&&sample.frontier==0x1fd610&&word(a+0x430)==0x3f800000&&
    !cue.pending&&!motion->step_stage&&!motion->sequence_stage&&!memcmp(&initial,&e->b.init->random,sizeof(initial)));
  const uint32_t sampled_time=word(a+0x430);
  TM_CHECK(gh_enemy_devil_move_00208be0(&sample,&sample_runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
    sample.frontier==0x1fd610&&word(a+0x430)==sampled_time&&!memcmp(&initial,&e->b.init->random,sizeof(initial)));
  motion->b=prior_bindings;manager[0x53c]=0;
  for(unsigned rr=0;rr<6;++rr)for(unsigned hh=0;hh<4;++hh)for(unsigned dd=0;dd<8;++dd)for(unsigned facing=0;facing<2;++facing){
   memcpy(a,base,sizeof(base));a[0x17c3]=(uint8_t)mirror;memcpy(manager,saved_manager,sizeof(saved_manager));manager[0x53b]=manager[0x53c]=manager[0x53d]=manager[0x5a5]=manager[0x5b5]=0;tf_put(manager+0x530,0);tf_put(manager+0x514,0);tf_put(manager+0x510,0);
   /* A continuous R103 victory leaves the raw turn latch set. The
    * retired pair no longer publishes its signal to R101. */
   if(street){manager[0x5a5]=1;manager[0x5a2]=0;}
   const unsigned rank=ranks[rr],category=categories[hh];const float distance=ranges[dd];
   level[0x1c]=(uint8_t)scores[hh];level[0x1d]=(uint8_t)(scores[hh]>>8);
   tf_put(a+0x2f4,0x00010000);tf_put(a+0x16d8,rank);memcpy(a+0x618,&distance,4);tf_put(a+0x768,facing?0x3f860a92:0);tf_put(a+0x5f4,0);
   gh_game_mt_seed_0030f2b0(&e->b.init->random,8);gh_game_mt expected=e->b.init->random;
   float radius=rank>=6?144:rank>=3?64:(rank<(category==1?1u:category==2?2u:3u)?3.2399998f:25);
   if(rank<3&&facing)radius=0;
   uint32_t expected_state=0x00010000,clock=0,draw=0;
   if(distance>radius)expected_state=0x1200;
   else{
    TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));/* 2129AC takes the unsigned HI. Check the clock's full range. */
    clock=60+20*(draw%10u);TM_CHECK(clock>=60&&clock<=240);
    const unsigned retreat_rank=category==5?100u:category==1?1u:category==2?2u:3u;
    if(rank>=retreat_rank&&distance<9)expected_state=0x01001200;
   }
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46,.player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
   gh_actor_motion_status result=gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
   if(!result||word(a+0x2f4)!=expected_state||word(a+0x5f4)!=clock||memcmp(&expected,&e->b.init->random,sizeof(expected)))fprintf(stderr,"idle row%u rank%u cat%u distance%g face%u pc%X state%X/%X clock%X/%X mt%u/%u\n",row,rank,category,distance,facing,move.frontier,word(a+0x2f4),expected_state,word(a+0x5f4),clock,e->b.init->random.index,expected.index);
   TM_CHECK(result&&move.frontier!=0x262aa8&&move.frontier!=0x212670&&word(a+0x2f4)==expected_state&&word(a+0x5f4)==clock&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
   if(street)TM_CHECK(manager[0x5a5]==1&&!manager[0x5a2]);
   uint8_t paused[GH_EM202_BYTES];memcpy(paused,a,sizeof(paused));TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&!memcmp(paused,a,sizeof(paused))&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));++vectors;
  }
 }
 /* Restore the already authenticated unmirrored component binding for the
  * existing chooser vectors below; no pending consumer is overwritten. */
 *motion=bound;
 /* 218548 samples the previous side before the landing bind. For
  * 221, forward reads bit 28 and backward keeps the side. For 220
  * the delay slot clears the previous mirror before drawing. */
 for(unsigned back=0;back<2;++back)for(unsigned previous=0;previous<2;++previous)
 for(unsigned side=0;side<2;++side){
  memcpy(a,base,sizeof(base));*motion=bound;
  tf_put(a+0x2f4,0x041200|(back<<24));tf_put(a+0x16d0,side<<28);
  tf_put(a+0x570,0xffff);tf_put(a+0x5a8,0x3f800000);a[0x17c3]=(uint8_t)previous;
  gh_game_mt expected=e->b.init->random;uint32_t draw=0;
  if(!street)TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const unsigned current=street?(back?previous:side):!(draw&1u);
  const unsigned mirror=2u*(current|(street?previous:0));
  const unsigned row=back?0x1c00:0x1bf0;
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x217980,
    .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
  gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes);
  TM_CHECK(a[0x2f6]==5&&a[0x17c3]==current&&motion->original_call.complete&&
     motion->motion.offset==word(resource.bytes+row)&&motion->sequence_offset==word(resource.bytes+row+4)&&
     motion->blend_frames==2&&!motion->start_frame_bits&&motion->flags==mirror&&
     !memcmp(&expected,&e->b.init->random,sizeof(expected)));
 }
 *motion=bound;e->b.init->random=random;
 if(street){
  TM_CHECK(vectors==1536);
  memcpy(a,before,sizeof(before));memcpy(manager,saved_manager,sizeof(saved_manager));
  e->b.init->random=random;e->b.work->room=room;e->b.save=save;tf_put((uint8_t*)e->b.work+0x5e4,flags);
  return;
 }
 /* Explicit post-ray continuation: the real jump helper still needs its
  * AT service. A pause at55 must not re-enter choice/clock or the ray. */
 memcpy(a,base,sizeof(base));tf_put(a+0x2f4,0x00010000);tf_put(a+0x16a0,0);tf_put(a+0x16a8,0x41200000);tf_put(a+0x17d0,word((uint8_t*)e->b.work+0x210));
 gh_game_mt jump_random=e->b.init->random;uint8_t jump_actor[GH_EM202_BYTES];memcpy(jump_actor,a,sizeof(jump_actor));
 move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=55,.player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
 TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&move.frontier==0x2c2b58&&move.substate67_stage==55);
 TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&move.frontier==0x2c2b58&&move.substate67_stage==55&&!memcmp(jump_actor,a,sizeof(jump_actor))&&!memcmp(&jump_random,&e->b.init->random,sizeof(jump_random)));
 e->resource.source.generation++;TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&move.frontier==0x211c08&&!memcmp(jump_actor,a,sizeof(jump_actor))&&!memcmp(&jump_random,&e->b.init->random,sizeof(jump_random)));e->resource=resource;
 TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&move.frontier==0x2c2b58&&!memcmp(&jump_random,&e->b.init->random,sizeof(jump_random)));
 /* Direct melee uses the original signed remainder, including negative MT
  * words (actual ELF, unlike the upstream C unsigned spelling). */
 for(unsigned category=1;category<=3;++category){
  memcpy(a,base,sizeof(base));tf_put(a+0x16d0,word(a+0x16d0)|0x200000);tf_put(a+0x2f4,0x00010000);tf_put(a+0x618,0x40800000);tf_put(a+0x16d8,1);tf_put(a+0x5f4,0);
  manager[0x53b]=manager[0x53c]=manager[0x53d]=manager[0x5a5]=manager[0x5b5]=0;tf_put(manager+0x530,0);tf_put(manager+0x514,0);tf_put(manager+0x510,0);
  const unsigned score=category==1?0:category==2?1000:3000;level[0x1c]=(uint8_t)score;level[0x1d]=(uint8_t)(score>>8);
  gh_game_mt_seed_0030f2b0(&e->b.init->random,8);gh_game_mt expected=e->b.init->random;uint32_t draw=0;unsigned selector=0x15;
  if(category>=2){TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));if(draw%5u==3)selector=0x16;}
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46,.player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&word(a+0x2f4)==selector*256&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
 }
 /* Genuine issued resource/C1/current-owner negatives, before any draw. */
 const gh_actor_motion live=*motion;const gh_model_view script=e->initialize.model.model.script;
 for(unsigned bad=0;bad<10;++bad){
  *motion=live;e->resource=resource;e->published=1;e->initialize.model.model.script=script;memcpy(a,base,sizeof(base));tf_put(a+0x2f4,0x00010000);
  if(bad==0)e->resource.source.generation++;if(bad==1)motion->original_call.release_previous=0;
  if(bad==2)motion->sequence_offset++;if(bad==3)motion->original_call.blend_frames=3;
  if(bad==4)motion->original_call.flags=2;if(bad==5)motion->b.resource_bytes--;
  if(bad==6)motion->b.borrowed_resource_handle=1;if(bad==7)e->initialize.model.model.script.bytes++;
  if(bad==8)e->resource.source.owner=e->b.global_objects;if(bad==9)e->published=0;
  gh_game_mt expected=e->b.init->random;uint8_t prior[GH_EM202_BYTES];memcpy(prior,a,sizeof(prior));
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x211c08,.substate67_stage=46,.player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&!memcmp(prior,a,sizeof(prior))&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
 }
 *motion=live;e->resource=resource;e->published=1;e->initialize.model.model.script=script;(void)bound;
 /* Exercise the issued MD0 and original 217980 rows, including the old
  * mirror retained by the randomized front/back landing. */
 memcpy(a,base,sizeof(base));
 static const size_t rows[2][4]={{0x1be8,0x1bf8,0x1c08,0x1c18},{0x1be8,0x1bf8,0x1c18,0x1c08}};
 for(unsigned side=0;side<2;++side)for(unsigned variant=0;variant<4;++variant){
  tf_put(a+0x2f4,0x1200|(variant<<24));a[0x17c3]=(uint8_t)side;
  const size_t row=rows[side][variant];
  for(unsigned seek=0;seek<2;++seek)
   TM_CHECK(gh_actor_motion_registered_transform_retreat(&motion->b,word(resource.bytes+row),
     word(resource.bytes+row+4),seek?0x40000000:0,2,side*2));
  a[0x2f6]=4;
  TM_CHECK(gh_actor_motion_registered_transform_retreat(&motion->b,word(resource.bytes+row+8),
    word(resource.bytes+row+12),0,2,side*2));
  if(!side)TM_CHECK(gh_actor_motion_registered_transform_retreat(&motion->b,
    word(resource.bytes+row+8),word(resource.bytes+row+12),0,2,2)==(variant<2));
  a[0x2f6]=6;
  TM_CHECK(gh_actor_motion_registered_transform_retreat(&motion->b,word(resource.bytes+0x1bc0),
    word(resource.bytes+0x1bc4),0,10,side*2));
 }
 const size_t launch=word(resource.bytes+0x1bf8),seq=word(resource.bytes+0x1bfc);
 for(unsigned bad=0;bad<12;++bad){
  memcpy(a,base,sizeof(base));tf_put(a+0x2f4,0x01001200);a[0x17c3]=1;
  gh_actor_motion_bindings next=motion->b;gh_actor_motion_call denied={0};
  if(bad==0)e->resource.source.generation++;
  if(bad==1)next.borrowed_resource_handle=1;
  if(bad==2)next.resource_bytes--;
  if(bad==3)a[0x2f5]=0;
  if(bad==4)a[0x2f6]=4;
  if(bad==5)a[0x2f7]=4;
  if(bad==6)tf_put(a+0x564,0x221);
  TM_CHECK(gh_actor_motion_call_open_parameters_002a8578(&denied,motion,&next,
   launch+(bad==7),seq+(bad==8),bad==9?0x3f800000:0x40000000,bad==10?3:2,bad==11?0:2,1)==
   GH_ACTOR_MOTION_UNSUPPORTED&&denied.frontier==0x157568&&!denied.active&&
   !memcmp(&live,motion,sizeof(live)));
  e->resource=resource;
 }
 memcpy(a,base,sizeof(base));tf_put(a+0x2f4,0x01001200);a[0x17c3]=1;
 motion->b.sound=NULL;
 move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x217980,.substate67_stage=211,.substate67_phase=2,
  .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
 const gh_game_mt launch_mt=e->b.init->random;
 for(unsigned retry=0;retry<2;++retry)
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   move.frontier==0x2cba48&&move.substate67_stage==212&&motion->original_call.complete&&
   motion->original_call.release_previous&&motion->motion.offset==launch&&motion->sequence_offset==seq&&
   motion->flags==2&&word(a+0x430)==0x40000000&&motion->blend_frames==2&&
   !memcmp(&launch_mt,&e->b.init->random,sizeof(launch_mt)));
 motion->b.sound=live.b.sound;
 a[0x2f6]=4;a[0x17c3]=0;
 gh_actor_motion_call land={0};
 TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&land,motion,&motion->b,
   word(resource.bytes+0x1c00),word(resource.bytes+0x1c04),0,2,2,1)&&
   !gh_actor_motion_call_step_002a8578(&land)&&motion->original_call.release_previous&&
   motion->flags==2&&!word(a+0x430));
 a[0x2f6]=6;
 puts("PASS own220 retreat four directions both sides, frame-two launch, sound retry, retained mirror landing, twelve refusals");
 /* Selector12 calls262AA8 with holding C1 and the current side.
  * Stop at the genuine chooser capability boundary after that decision. */
 gh_actor_motion_call holding={0};
 TM_CHECK(!gh_actor_motion_call_open_parameters_002a8578(&holding,motion,&motion->b,
  word(resource.bytes+0x1bc0),word(resource.bytes+0x1bc4),0,10,0,1)&&
  !gh_actor_motion_call_step_002a8578(&holding));
 const gh_actor_motion retreat=*motion;
 memcpy(a,base,sizeof(base));tf_put(a+0x2f4,0x00071200);tf_put(a+0x738,1);
 tf_put(a+0x618,0x42c80000);manager[0x53c]=1;
 uint8_t retreat_actor[GH_EM202_BYTES];memcpy(retreat_actor,a,sizeof(retreat_actor));
 const gh_game_mt retreat_mt=e->b.init->random;
 for(unsigned bad=0;bad<8;++bad){
  *motion=retreat;e->resource=resource;
  if(bad==0)motion->original_call.release_previous=0;
  if(bad==1)motion->original_call.start_frame_bits=0x40000000;
  if(bad==2)motion->original_call.blend_frames=2;
  if(bad==3)motion->original_call.flags=2;
  if(bad==4)motion->sequence_offset++;
  if(bad==5)motion->b.borrowed_resource_handle=1;
  if(bad==6)e->resource.source.generation++;
  if(bad==7)motion->original_call.motion_offset=word(resource.bytes+0x1bc8);
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x217980,.substate67_stage=226,
   .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   !memcmp(retreat_actor,a,sizeof(retreat_actor))&&!memcmp(&retreat_mt,&e->b.init->random,sizeof(retreat_mt)));
 }
 *motion=retreat;e->resource=resource;
 move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x217980,.substate67_stage=226,
  .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
 for(unsigned retry=0;retry<2;++retry)
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   move.frontier==0x1d0408&&move.substate67_stage==228&&
   !memcmp(retreat_actor,a,sizeof(retreat_actor))&&!memcmp(&retreat_mt,&e->b.init->random,sizeof(retreat_mt)));
 /* Resume after the completed ray: unavailable AT must not repeat motion,
  * root movement, alpha or holding countdown while24BDA0 is pending. */
 tf_put(a+0x16a0,0);tf_put(a+0x16a8,0x41200000);
 memcpy(retreat_actor,a,sizeof(retreat_actor));
 move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x217980,.substate67_stage=233,
  .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
 for(unsigned retry=0;retry<2;++retry)
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   move.frontier==0x2c2b58&&move.substate67_stage==233&&
   !memcmp(retreat_actor,a,sizeof(retreat_actor))&&!memcmp(&retreat_mt,&e->b.init->random,sizeof(retreat_mt)));
 puts("PASS own220 retreat real holding C1 reaches chooser, eight identity refusals, chooser/door-jump retry preserves actor and MT");
 /* 23C168 uses the low bit once, then 23C344 binds the real C1 before
  * the first sample. A missing body must not replay that draw or sample. */
 for(unsigned six_c=0;six_c<2;++six_c)for(unsigned side=0;side<2;++side)for(unsigned odd=0;odd<2;++odd){
  memcpy(a,base,sizeof(base));tf_put(a+0x2f4,six_c?0x6c00:0x6b00);a[0x17c3]=(uint8_t)side;
  a[0x1864]=1;tf_put(a+0x6ec,0);tf_put(a+0x3ac,0);tf_put(a+0x104,0);
  gh_game_mt input=random,expected;uint32_t draw;
  for(unsigned n=0;;++n){
   TM_CHECK(n<64);expected=input;TM_CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if((draw&1u)==odd)break;
   input=expected;
  }
  const size_t row=odd?0x1d68:0x1d70;
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=six_c?0x23c620:0x23b968,
   .player_aux_698_known=1,.devil_selector=transform_reaction_unused_selector};
  e->b.init->random=input;
  e->resource.source.generation++;
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   move.frontier==(six_c?0x23c620u:0x23b968u)&&!memcmp(&input,&e->b.init->random,sizeof(input))&&a[0x1864]);
  e->resource=resource;
  for(unsigned retry=0;retry<2;++retry){
   TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes));
   TM_CHECK(move.frontier==0x1fd610&&a[0x2f6]==1&&!a[0x1864]&&
    motion->motion.offset==word(resource.bytes+row)&&motion->sequence_offset==word(resource.bytes+row+4)&&
    motion->flags==side*2&&gh_actor_motion_bound_transform_recovery(motion)&&
    !memcmp(&expected,&e->b.init->random,sizeof(expected)));
  }
  move.wait_resource.generation++;
  TM_CHECK(gh_enemy_devil_move_00208be0(&move,&runtime,&player,e->b.boot_elf,e->b.boot_elf_bytes)&&
   move.frontier==(six_c?0x23c620u:0x23b968u)&&!memcmp(&expected,&e->b.init->random,sizeof(expected)));
 }
 puts("PASS own220 6B/6C both original rows and mirrors, real first sample, single MT, stale source and body retry");
 printf("PASS own220 idle flags%08X %u radius/retreat/frontness/rank/level/mirror vectors, both idle/turn C1 rows and real first samples, signed clock/attack MT, rate/body retries, 24 mirror-param and ten source/C1/owner refusals; bounded body only\n",e->request.flags,vectors);
 memcpy(a,before,sizeof(before));memcpy(manager,saved_manager,sizeof(saved_manager));e->b.init->random=random;e->b.work->room=room;e->b.save=save;tf_put((uint8_t*)e->b.work+0x5e4,flags);
}

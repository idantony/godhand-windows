/* Component-boundary retry probes. The actor, old motion, Take, MT,
 * selector, C1 and SEQ are real. Only the lethal fall uses the muted mixer. */
typedef struct {unsigned releases,sounds,sequence_release;} boss70_probe;
static gh_actor_motion_status boss70_release(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 boss70_probe *probe=opaque;
 if(!actor||mode!=2)return GH_ACTOR_MOTION_ARGUMENT;
 /* Rows 144, 19C, 1B30 and 1B38 release SEQ kind zero before the actor-local slot. */
 if(kind!=(probe->sequence_release&&probe->releases<2?0:321))return GH_ACTOR_MOTION_ARGUMENT;
 if(!probe->releases++){*pc=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 *pc=0;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status boss70_sound(void *opaque,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 boss70_probe *probe=opaque;
 if(!cue||!cue->sequence_owner||cue->program!=141)return GH_ACTOR_MOTION_ARGUMENT;
 if(!probe->sounds++){*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 *handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* EM15's 138 plays AA at frame 12 and again on the fast terminal
 * sample at 94.8, inside the window of the cue at frame 94. */
static gh_actor_motion_status boss70_combo_cue(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 gh_sequence_sound_proof proof;
 CHECK(cue->model==context&&gh_actor_motion_sequence_sound_proof(cue,&proof)&&
  proof.resource_bytes>=0x144&&cue->bank==0&&cue->program==0xaa&&
  ((proof.record_index==1&&word(cue->sequence_record)==0x00aa000cu&&
    (proof.sequence_offset==word(proof.resource+0x13c)||proof.sequence_offset==word(proof.resource+0x140)))||
   (proof.record_index==10&&word(cue->sequence_record)==0x00aa005eu&&
    proof.sequence_offset==word(proof.resource+0x140))));
 *handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
/* 1B38 opens SEQ1 on the last SEQ10 sample, with a local 1F cue. */
static gh_actor_motion_status boss70_sweep_cue(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 gh_sequence_sound_proof proof;
 CHECK(cue->model==context&&gh_actor_motion_sequence_sound_proof(cue,&proof)&&
  proof.resource_bytes>=0x1b40&&proof.sequence_offset==word(proof.resource+0x1b3c)&&
  proof.record_index==2&&cue->bank==1&&cue->program==0x1f&&word(cue->sequence_record)==0x001f001cu);
 *handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
/* The final clamped thrust sample also issues AA at frame 60. */
static gh_actor_motion_status boss70_thrust_cue(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 gh_sequence_sound_proof proof;
 CHECK(cue->model==context&&gh_actor_motion_sequence_sound_proof(cue,&proof)&&
  proof.resource_bytes>=0x1b4c&&proof.record_index==5&&!cue->bank&&cue->program==0xaa&&
  word(cue->sequence_record)==0x00aa003cu&&
  (proof.sequence_offset==word(proof.resource+0x1b44)||proof.sequence_offset==word(proof.resource+0x1b48)));
 *handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}
static gh_actor_motion_status boss70_turn_cue(void *opaque,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 boss70_probe *probe=opaque;
 if(!cue||!cue->sequence_owner||cue->sequence_record_index||cue->sequence_record[0]!=11||
    cue->bank||cue->program!=0xaa||probe->sounds)return GH_ACTOR_MOTION_ARGUMENT;
 ++probe->sounds;*handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* Move's post-pose spring simulation owns a distinct MT word. */
static int boss70_finish(gh_enemy202_move *move,const gh_cloth_step_bindings *cloth,
 gh_player_shared_vector *pivot,gh_game_mt *expected)
{
 uint32_t draw;
 CHECK(!gh_enemy204_move_bind_springs(move,cloth,pivot)&&!gh_game_mt_next_0030f348(expected,&draw));
 const gh_actor_motion_status status=gh_enemy202_move_00208be0(move,move->enemy,move->player,move->elf,move->elf_bytes);
 /* The pressure effect is submitted after the spring step. Its 58:07
  * entries each draw a seed. The three 58:0F entries use fixed seeds. */
 if(move->timer_effect_create.complete){
  uint32_t seed;
  CHECK(!gh_game_mt_next_0030f348(expected,&seed)&&!gh_game_mt_next_0030f348(expected,&seed));
 }
 if(status)fprintf(stderr,"boss70 post pc%08X stage%u/%u\n",move->frontier,move->stage,move->substate67_stage);
 CHECK(!status&&move->original_returned&&move->spring_frame.finish.complete&&
  move->spring_frame.prefix.random_words[0]==draw&&!memcmp(expected,cloth->random,sizeof(*expected)));
 return 0;
}

/* SEQ100 rejects all three counter probes before the first draw.
 * Keep Take independent of the subsequent 24C0F0 Move. */
static gh_actor_motion_status twin_swing_150_sound(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *pc)
{
 gh_sequence_sound_proof proof;
 CHECK(request->model==context&&gh_actor_motion_sequence_sound_proof(request,&proof)&&
  !request->bank&&request->program==0x87&&word(request->sequence_record)==0x00870014&&
  !proof.record_index&&proof.resource_bytes>=0x15c&&
  (proof.sequence_offset==word(proof.resource+0x154)||proof.sequence_offset==word(proof.resource+0x158)));
 *handle=0;*pc=0;
 return GH_ACTOR_MOTION_OK;
}

static int check_twin_amplified_attack(gh_enemy_actor *enemy,const gh_title_player_view *player,
 unsigned index,unsigned mirror)
{
 static const struct {uint16_t row,sample,mask;} rows[]={
  {0x12c,16,0x940},{0x144,22,0x941},{0x150,18,0x980},
  {0x18c,14,0x900},{0x19c,18,0x900},{0x1ac,27,0x900},
  {0x150,20,0x180},{0x150,21,0x180}
 };
 const gh_object_view r=enemy->entry.resource;
 gh_actor_motion *m=&enemy->motion.motion;
 gh_game_init_state *init=enemy->entry.b.init;
 uint8_t *p=enemy->entry.object.view.bytes;
 const size_t row=rows[index].row;
 uint32_t pc=0;
 memcpy(p+0x2f4,&(uint32_t){0x1500},4);p[0x17c3]=(uint8_t)mirror;
 gh_actor_motion_call attack={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&attack,m,&m->b,word(r.bytes+row),
  word(r.bytes+row+4),0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&attack)&&attack.complete);
 p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 if(row==0x150){m->b.sound=twin_swing_150_sound;m->b.sound_context=m->b.model;}
 memcpy(p+0x430,&(float){rows[index].sample},4);int ended=0;
 CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
  (uint16_t)word(p+0x3ac)==rows[index].mask);
 memcpy(p+0x54a,&(uint16_t){383},2);memcpy(p+0x16d4,&(uint32_t){0x08001400},4);
 const gh_game_mt expected=init->random;
 const gh_actor_motion issued=*m;
 if(!index)for(unsigned bad=0;bad<7;bad++){
  gh_enemy202_hit_call rejected={0};
  if(!bad)m->original_call.release_previous=0;
  if(bad==1)m->original_call.blend_frames=m->blend_frames=3;
  if(bad==2)m->sequence_time=17;
  if(bad==3)p[0x3ac]^=1;
  if(bad==4)p[0x17c3]^=1;
  if(bad==5)enemy->entry.resource.source.generation++;
  if(bad==6)m->b.borrowed_resource_handle=1;
  CHECK(gh_enemy202_hit_0020a178(&rejected,enemy,player,2,&pc)&&pc==0x20a4e8&&
   !rejected.phase&&word(p+0x2f4)==0x11500&&word(p+0x548)>>16==383&&!memcmp(&expected,&init->random,sizeof(expected)));
  *m=issued;enemy->entry.resource=r;p[0x17c3]=(uint8_t)mirror;memcpy(p+0x3ac,&rows[index].mask,2);
 }
 gh_enemy202_hit_call hit={0};
 for(unsigned repeat=0;repeat<2;repeat++)
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,2,&pc)&&!pc&&hit.reacted&&hit.phase==5&&
   word(p+0x2f4)==0x701&&word(p+0x17ac)==383&&word(p+0x548)>>16==359&&word(p+0x17b4)==24&&
   p[0x17c3]==mirror&&!memcmp(&expected,&init->random,sizeof(expected)));
 return 0;
}

static int check_evade_recoil(gh_enemy_actor *enemy,gh_title_player_view *player,
 gh_enemy202_hit_call hit,const uint8_t *elf,size_t elf_size,gh_disc *disc,
 const gh_object_opacity_environment *opacity,const gh_cloth_step_bindings *cloth,gh_player_shared_vector *pivot)
{
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=enemy->entry.object.view.bytes;
 const gh_object_view r=enemy->entry.resource;
 const unsigned mirror=p[0x17c3],row=mirror?0x1258:0x1260;
 const gh_game_mt before=*cloth->random;
 hit.phase=12;
 for(unsigned i=0;i<6;i++){
  gh_enemy202_move reject={.stage=8,.player_aux_698_known=1,.damage=hit};
  if(!i)reject.damage.effect=0x12;
  if(i==1)p[0x2f7]^=1;
  if(i==2)p[0x17c3]^=1;
  if(i==3)m->original_call.release_previous=0;
  if(i==4)enemy->entry.resource.source.generation++;
  if(i==5)p[0x17b4]^=1;
  CHECK(gh_enemy202_move_00208be0(&reject,enemy,player,elf,elf_size)&&
    reject.frontier==0x24c0f0&&!reject.state1_phase&&!memcmp(&before,cloth->random,sizeof before));
  if(i==1)p[0x2f7]^=1;
  if(i==2)p[0x17c3]^=1;
  if(i==3)m->original_call.release_previous=1;
  if(i==4)enemy->entry.resource=r;
  if(i==5)p[0x17b4]^=1;
 }
 gh_enemy202_move move={.stage=8,.player_aux_698_known=1,.damage=hit};
 m->b.sound=NULL;
 const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size);
 if(move.frontier!=0x2cba48)fprintf(stderr,"evade recoil bind pc%X status%u state%X phase%u\n",move.frontier,status,word(p+0x2f4),move.state1_phase);
 CHECK(status&&move.frontier==0x2cba48&&move.state1_phase==8&&move.pending_ai_pc==0x24f050&&
  p[0x2f7]==1-mirror&&move.reaction_resource_offset==row&&m->motion.offset==word(r.bytes+row)&&
  m->sequence_offset==word(r.bytes+row+4)&&m->original_call.release_previous&&m->blend_frames==2&&
  m->flags==2*mirror&&!memcmp(&before,cloth->random,sizeof(before)));
 m->original_call.release_previous=0;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.frontier==0x24f050);
 m->original_call.release_previous=1;
 gh_audio_registry *registry=NULL;gh_audio_output *output=NULL;int32_t native;
 gh_se_mix mix;em14_fall_audio audio={.enemy=enemy};
 CHECK(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
   !gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0));
 size_t bytes;void *data=load(disc,"se/em14.ses",&bytes);gh_audio_token token;
 CHECK(data&&!gh_audio_commit_se_with_external_index(registry,1,data,bytes,disc,&token)&&
   gh_audio_token_complete(registry,token));free(data);
 CHECK(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
  !gh_se_voice_create(registry,output,&mix,&audio.voices)&&!gh_se_voice_bind_pitch_reference(audio.voices,disc));
 m->b.sound=em14_fall_cue;m->b.sound_context=&audio;
 gh_game_mt expected=before;uint32_t delay;
 CHECK(!gh_game_mt_next_0030f348(&expected,&delay));
 CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&!boss70_finish(&move,cloth,pivot,&expected));
 CHECK(audio.count==1&&word(p+0x5f0)==9&&word(p+0x5f4)==delay%15+19&&
  word(p+0x2f4)==(mirror?0x10201:0x1010201)&&!gh_se_voice_update(audio.voices));
 move=(gh_enemy202_move){.stage=8,.player_aux_698_known=1};
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.frontier==0x26ef60);
 CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&
  gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.frontier==0x2714e8&&
  !boss70_finish(&move,cloth,pivot,&expected));
 CHECK(audio.count==1&&word(p+0x5f0)==8&&word(p+0x5f4)==delay%15+18&&p[0x2f7]==1-mirror);
 /* The first SEQ10 sample clears 5F4 immediately, then one modulo-12
  * draw can select 274238(0), using the twins' short timer. */
 unsigned seed;
 for(seed=1;seed<256;seed++){
  gh_game_mt_seed_0030f2b0(&expected,seed);
  CHECK(!gh_game_mt_next_0030f348(&expected,&delay));
  if(!(delay%12))break;
 }
 CHECK(seed<256&&!gh_game_mt_next_0030f348(&expected,&delay));
 gh_game_mt_seed_0030f2b0(cloth->random,seed);
 memcpy(p+0x430,&(float){10},4);memcpy(p+0x618,&(float){4},4);
 move=(gh_enemy202_move){.stage=8,.player_aux_698_known=1};
 CHECK(gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.frontier==0x26ef60);
 CHECK(word(p+0x2f4)==0x6900&&!word(p+0x5f4)&&word(p+0x173c)>=0x41000000&&word(p+0x173c)<0x41400000&&
  !memcmp(&expected,cloth->random,sizeof(expected))&&audio.count==1);
 CHECK(!gh_enemy202_move_bind_opacity(&move,opacity)&&
  gh_enemy202_move_00208be0(&move,enemy,player,elf,elf_size)&&move.frontier==0x2714e8&&
  !boss70_finish(&move,cloth,pivot,&expected));
 CHECK(!gh_se_voice_abort_attached_owner(audio.voices,enemy)&&!m->b.model->sound_borrowers);
 gh_se_voice_destroy(audio.voices);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
 m->b.sound=NULL;m->b.sound_context=NULL;
 return 0;
}

/* Give18 arrives one tick after the PL00 strike box was published. */
static int check_twin_evade_take(gh_enemy_actor *enemy,gh_title_player_view *player,int counter,
 const uint8_t *elf,size_t elf_size,gh_disc *disc,const gh_object_opacity_environment *opacity,
 const gh_cloth_step_bindings *cloth,gh_player_shared_vector *pivot)
{
 gh_game_init_state *init=enemy->entry.b.init;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint8_t *p=enemy->entry.object.view.bytes,*q=player->bytes;
 gh_actor_motion *m=&enemy->motion.motion;
 memcpy(q+0x2f4,&(uint32_t){0x10d00},4);memcpy(q+0x15f4,&(uint32_t){0x40020},4);
 memcpy(body->bytes+0x46,&(uint16_t){0x18},2);memcpy(body->bytes+0x4c,&(uint32_t){8},4);
 memcpy(enemy->entry.b.save.bytes+0x1c,&(uint16_t){1000},2);
 const unsigned hp=word(p+0x548)>>16;
 p[0x17bf]=0;p[0x17c1]=1;
 memset(p+0x5b4,0,8);
 gh_game_mt expected;uint32_t d,pc=0;unsigned seed;
 for(seed=1;seed<64;seed++){
  gh_game_mt_seed_0030f2b0(&expected,seed);
  CHECK(!gh_game_mt_next_0030f348(&expected,&d));
  if((!(d&7u))==counter)break;
 }
 CHECK(seed<64);
 gh_game_mt_seed_0030f2b0(&init->random,seed);
 const gh_game_mt before=init->random;
 const uint32_t gauge=word(init->heat+4);
 for(unsigned i=0;i<16;i++){
  gh_enemy202_hit_call bad={0};
  uint8_t *which[]={q+0x2f5,q+0x15f6,body->bytes+0x44,body->bytes+0x4c,body->bytes+0x60,
    p+0x2f6,p+0x17c3,p+0x17c1,p+0x3ac,&m->original_call.release_previous,p+0x16d5,p+0x2f5,p+0x41c};
  if(i<13)*which[i]^=(i==1||i==10)?4:1;
  if(i==13)m->sequence_offset=m->original_call.candidate_offset^=4;
  if(i==14)memcpy(p+0x54a,&(uint16_t){8},2);
  CHECK(gh_enemy202_hit_0020a178(&bad,enemy,player,i==15?3:2,&pc)&&pc==0x20a178&&
    !bad.phase&&word(p+0x548)>>16==(i==14?8:hp)&&!memcmp(&before,&init->random,sizeof(before))&&word(init->heat+4)==gauge);
  if(i<13)*which[i]^=(i==1||i==10)?4:1;
  if(i==13)m->sequence_offset=m->original_call.candidate_offset^=4;
  if(i==14)memcpy(p+0x54a,&(uint16_t){hp},2);
 }
 if(!counter)CHECK(!gh_game_mt_next_0030f348(&expected,&d));
 gh_enemy202_hit_call hit={0};
 for(unsigned repeat=0;repeat<2;repeat++){
  const gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,player,2,&pc);
  CHECK(!status&&!pc&&hit.phase==5&&hit.effect==0x18&&hit.reacted==!counter&&
    word(p+0x2f4)==(counter?0xa00:0x1000201)&&word(p+0x548)>>16==(counter?hp:hp-8)&&
    word(p+0x17ac)==hp&&word(p+0x17b4)==8&&word(p+0x54c)==0x40400000&&
    p[0x17bf]==!counter&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 if(!counter){
  CHECK(!gh_game_mt_next_0030f348(&expected,&d)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
    word(p+0x5b4)==(15u<<(d&1))&&word(p+0x5b8)==0x42b40000&&!memcmp(&expected,&init->random,sizeof(expected)));
  hit.phase=9;
  CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.impact.bank==0x58&&hit.impact.index==0x10);
  CHECK(!check_evade_recoil(enemy,player,hit,elf,elf_size,disc,opacity,cloth,pivot));
 }
 memcpy(q+0x2f4,&(uint32_t){0x10b00},4);memset(q+0x15f4,0,4);
 memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
 return 0;
}

static gh_actor_motion_status boss70_grab_cue(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *pc)
{
 gh_sequence_sound_proof proof;
 CHECK(request->model==context&&gh_actor_motion_sequence_sound_proof(request,&proof)&&
   proof.resource_bytes>=0x1b54&&proof.sequence_offset==word(proof.resource+0x1b50)&&
   !request->bank&&request->program==0x8d&&word(request->sequence_record)==0x008d001au);
 *handle=0;*pc=0;return GH_ACTOR_MOTION_OK;
}

/* Two shockwave victims can publish the same 578 collision in the
 * same frame. A real 20A3B0 refreshes the Take timer on either side. */
static int bind_twin_wall(gh_enemy_actor *enemy,unsigned hp,unsigned recovery)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=entry->object.view.bytes;
 const unsigned row=recovery?0x584:0x578;
 const uint8_t *r=entry->resource.bytes;
 memcpy(p+0x548,&(uint32_t){621|(hp<<16)},4);
 memcpy(p+0x17ac,&(uint32_t){hp+90},4);
 memcpy(p+0x17b4,&(uint32_t){80},4);
 memcpy(p+0x2f4,&(uint32_t){recovery?0x40401:0x20401},4);
 memcpy(p+0x16d0,&(uint32_t){0x04201002},4);p[0x17c3]=0;
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+row),word(r+row+4),
   0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 ++p[0x2f6];
 CHECK(gh_actor_motion_bound_twin_wall(m)&&!check_r103_wall_root(entry,m,1+recovery));
 ++p[0x17ac];CHECK(!gh_actor_motion_bound_twin_wall(m));--p[0x17ac];
 m->original_call.release_previous=0;
 CHECK(!gh_actor_motion_bound_twin_wall(m));m->original_call.release_previous=1;
 if(!recovery){
  memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
  memcpy(p+0x430,&(float){7},4);
  uint32_t pc;int ended;
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
        !ended&&(uint16_t)word(p+0x3ac)==4&&m->sequence_time==7);
 }
 return 0;
}

static int check_twin_wall_contact(gh_enemy_ems *owner,gh_enemy_actor *enemy,gh_title_player_view *player,unsigned stamp)
{
 gh_game_init_state *init=enemy->entry.b.init;
 gh_game_title_player *other=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp^1,&other)&&other&&
       !gh_enemy_ems_handle_for_actor(owner,other,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *peer=live.enemy202;
 const gh_actor_model model=*live.model;const gh_actor_motion motion=peer->motion.motion;
 const gh_game_mt random=init->random;
 uint8_t *p=enemy->entry.object.view.bytes,*s=other->view.bytes;
 const size_t n=enemy->entry.object.view.size;
 uint8_t *before=malloc(n),*backup=malloc(other->view.size),*parts=malloc(model.part_count*0x220u);
 CHECK(before&&backup&&parts);
 memcpy(backup,s,other->view.size);
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 CHECK(!bind_twin_wall(enemy,stamp?371:472,0)&&!bind_twin_wall(peer,stamp?472:371,0));
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint8_t old[0x64];memcpy(old,body->bytes,sizeof(old));
 gh_title_player_view **last=&init->hitarea_native->last_hit_actors[body->index],*previous=*last;
 *last=&other->view;
 memcpy(body->bytes+0x40,&(uint32_t){UINT32_MAX},4);
 memcpy(body->bytes+0x44,&(uint32_t){0x002e0000},4);
 memcpy(body->bytes+0x4c,&(uint32_t){1},4);
 memset(p+0x54c,0,4);memset(p+0x17ca,0,2);
 uint8_t *bad[]={p+0x17ac,s+0x17b4,body->bytes+0x4c,&peer->motion.motion.original_call.release_previous};
 for(unsigned i=0;i<sizeof(bad)/sizeof(*bad);i++){
  gh_enemy202_hit_call rejected={0};
  *bad[i]^=1;memcpy(before,p,n);
  CHECK(gh_enemy202_hit_0020a178(&rejected,enemy,player,3,&pc)&&pc==0x20a178&&
        !rejected.phase&&!memcmp(before,p,n)&&!memcmp(&init->random,&random,sizeof(random)));
  *bad[i]^=1;
 }
 memcpy(before,p,n);memcpy(before+0x17ca,&(uint16_t){10},2);
 gh_enemy202_hit_call hit={0};
 CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,3,&pc)&&hit.phase==5&&!hit.reacted&&
       hit.effect==0x2e&&!memcmp(before,p,n)&&!memcmp(&init->random,&random,sizeof(random)));
 CHECK(!bind_twin_wall(enemy,stamp?371:472,1));
 *last=previous;memcpy(body->bytes,old,sizeof(old));
 *live.model=model;peer->motion.motion=motion;memcpy(s,backup,other->view.size);
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 free(before);free(backup);free(parts);
 return 0;
}

static int check_r103_boss_counter70(gh_enemy_ems *owner,gh_game_init_state *init,
 const uint8_t *elf,size_t elf_size,unsigned stamp,gh_disc *disc,
 const uint8_t *core,size_t core_size,const gh_bundle *room)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;gh_hitarea_object *body=&enemy->hitareas.units[0];
 /* These independent counter trials stop emitters without advancing a room
  * frame to retire them. Keep their 256 slots local to this boss. */
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *provider=calloc(1,sizeof(*provider));
 CHECK(esp&&emit&&provider&&!gh_game_effects_initialize_00305a68(provider,esp,0x100180,emit,0x26060,core,core_size,room));
 const gh_effect_create_bindings effects={.storage={.effects=provider,.esp=esp,.emitters=emit,.esp_bytes=0x100180,.emitter_bytes=0x26060},
  .work=entry->b.work,.random=&init->random,.atan_coeff=enemy->b.atan_coeff};
 const gh_object_view r=entry->resource;const gh_game_mt random=init->random;
 const gh_actor_motion old=*m;const gh_actor_model model=*live.model;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*bound=malloc(actor->view.size);
 uint8_t *parts=malloc(model.part_count*0x220u),raw[GH_TITLE_PLAYER_BYTES]={0};
 uint8_t packet[0x64],heat[sizeof(init->heat)],*score=entry->b.save.bytes+0x1c;
 const uint32_t old_score=word(score);
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*previous=*source;
 CHECK(saved&&bound&&parts&&gh_enemy_entry_model_has_registered_resource(live.model)&&
  r.file_extent>=0x1258&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
 memcpy(raw+0x5e8,&(uint32_t){29},4);memcpy(player.view.alias_f0,(float[]){0,0,6},12);
 const size_t prior=stamp?0x1248:0x10a8;
 memcpy(p+0x2f4,&(uint32_t){stamp?0x0101:0},4);
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+prior),
  word(r.bytes+prior+4),0,stamp?2:10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;memcpy(p+0x3ac,&(uint16_t){stamp?16:0},2);
 memcpy(p+0x548,&(uint16_t){621},2);memcpy(p+0x54a,&(uint16_t){stamp?561:505},2);
 memset(p+0x54c,0,4);memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
 p[0x17bd]=p[0x17b9]=p[0x17bb]=1;p[0x17bc]=0;p[0x17ba]=2;
 memcpy(p+0x760,&(float){1},4);memcpy(p+0x5a8,&(float){1},4);
 memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
 memcpy(body->bytes+0x40,&(uint32_t){0},4);memcpy(body->bytes+0x44,&(uint16_t){10},2);
 memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player.view;
 const gh_game_camera identity=init->camera;gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player.view,1};
 gh_cloth_templates tables={0};gh_cloth_runtime_globals globals={0};gh_player_shared_vector pivot={0};
 uint8_t springs[0x1b80];
 CHECK(enemy->tail.springs_ready&&enemy->tail.spring_records.pointer&&
  !gh_cloth_templates_from_elf(&tables,elf,elf_size)&&!gh_cloth_templates_initialize_00100fb8(&tables,1,0xffff)&&
  !gh_cloth_runtime_from_elf(&globals,elf,elf_size)&&!gh_cloth_runtime_initialize_00107de0(&globals,1,0xffff)&&
  !gh_player_shared_vector_from_elf(&pivot,elf,elf_size));
 memcpy(springs,enemy->tail.spring_records.pointer,sizeof(springs));
 const gh_cloth_step_bindings cloth={.templates=&tables,.globals=&globals,.random=&init->random,
  .actors=enemy->b.actors,.matrix_policy=GH_STATIC_BINARY32_REFERENCE,.random_policy=GH_FRAME_CHOP_REFERENCE};
 memcpy(bound,p,actor->view.size);const gh_actor_motion active=*m;
 if(!stamp)CHECK(!check_twin_pair_recovery_death(enemy,&player.view,disc,elf,elf_size,&effects));
 for(unsigned index=0;index<8;index++)for(unsigned mirror=0;mirror<2;mirror++){
  memcpy(p,bound,actor->view.size);*m=active;live.model->motion_owner=m;
  memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  memcpy(score,&(uint16_t){1000},2);
  CHECK(!check_twin_amplified_attack(enemy,&player.view,index,mirror));
 }
 memcpy(p,bound,actor->view.size);*m=active;live.model->motion_owner=m;
 CHECK(!check_twin_wall_contact(owner,enemy,&player.view,stamp));
 /* 251C34 consumes the wall latch on both sides of distance²=4.
  * The live projectile saved 538 before the 80+10 point impact. */
 for(unsigned trial=0;trial<7;trial++){
  memcpy(p,bound,actor->view.size);*m=active;live.model->motion_owner=m;
  memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  const int far=trial==0,blocked=trial==1,spent=trial==2;
  const int low=trial==3||trial==4,roll=!far&&!blocked&&!spent;
  const int flip=roll&&trial!=3;
  memcpy(score,&(uint16_t){low?1000:4000},2);
  memcpy(p+0x2f4,&(uint32_t){0x40401},4);
  memcpy(p+0x54a,&(uint16_t){448},2);memcpy(p+0x17ac,&(uint32_t){538},4);
  memcpy(p+0x17b4,&(uint32_t){80},4);p[0x17c1]=1;p[0x17c3]=0;
  memcpy(p+0x56e,&(uint16_t){!spent},2);
  memcpy(p+0x17cc,&(float){blocked?1:0},4);
  if(blocked)p[0x16d0]|=0x80;
  memcpy(p+0x618,&(float){far?4:1.87f},4);
  gh_actor_motion_call wall={0};
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&wall,m,&m->b,word(r.bytes+0x584),
    word(r.bytes+0x588),0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&wall)&&wall.complete);
  p[0x2f6]=5;memcpy(p+0x430,&(float){7},4);memcpy(p+0x444,&(float){1},4);
  memcpy(p+0x3a8,&(float){1},4);
  gh_game_mt expected;uint32_t draw;
  unsigned seed=1;
  for(;seed<128;seed++){
   gh_game_mt_seed_0030f2b0(&expected,seed);
   if(!roll)break;
   CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
   if((draw&3u)==(trial==3||trial==5?0u:3u))break;
  }
  CHECK(seed<128);
  gh_game_mt_seed_0030f2b0(&init->random,seed);
  gh_enemy202_move move={.stage=8,.player_aux_698_known=1};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
  if(move.frontier!=0x2714e8||word(p+0x2f4)!=(flip?0x1401u:0x50401u))
    fprintf(stderr,"wall boss%u case%u result%u pc%08X state%X flags%X latch%u dist%X rng%u want%u\n",
      stamp,trial,status,move.frontier,word(p+0x2f4),word(p+0x3ac)&0xffff,word(p+0x56e)&0xffff,
      word(p+0x618),init->random.index,expected.index);
  CHECK(status&&move.frontier==0x2714e8&&(word(p+0x16d0)&0x1000u)&&word(p+0x2f4)==(flip?0x1401u:0x50401u)&&
    (word(p+0x56e)&0xffff)==(unsigned)blocked&&(!flip||word(p+0x54c)==0x40a00000)&&
    !memcmp(&expected,&init->random,sizeof(expected))&&!boss70_finish(&move,&cloth,&pivot,&expected));
 }
 static const struct {unsigned row,sample,mask;} windups[]={
  {0x12c,2,0x800},{0x144,2,0x840},{0x150,2,0x880},
  {0x18c,2,0x800},{0x19c,2,0x800},{0x1ac,11,0x800},
  /* 150 at sample 25 carries 80 after SEQ100 ends at 22. */
  {0x150,25,0x80},{0x1ac,43,0}
 };
 /* Captured sample, first and last accepted integral samples, high rank. */
 static const float jab_samples[]={39,33,41,39},thrust_samples[]={47,45,57,30};
 /* Keep each post-windup setup in its own four-case group. The final
  * evade strikes use Give18. The last Give12 interrupts a rear evade. */
 enum { STEP, RECOIL, COMBO_WINDUP, COMBO_RECOVERY, COMBO_REPEAT, JAB_RECOVERY, THRUST_RECOVERY, PAIRED_SWEEP, SWEEP_RANK_DROP, TURN, TURN_ACTIVE, APPROACH, REAR_EVADE, GRAB_MISS, EVADE_STEP, EVADE_ATTACK, LETHAL_EVADE, GUARD_HIT, SPECIAL_PUNCH, GRAB_RANK_DROP, THRUST_CLAMP, SWEEP_PRESSURE, GRAB_WINDUP, PAIRED_STRIDE, IDLE_EVADE, SPECIAL_PRESSURE, PARTNER_RESPONSE, COMBO_END, THRUST_FAST_END, GRAB_LETHAL, EXTRA_GROUPS };
 const unsigned step_start=16+4*sizeof(windups)/sizeof(*windups);
 for(unsigned pass=0;pass<step_start+4*EXTRA_GROUPS;pass++){
  const unsigned trial=pass&3;
  const unsigned group=pass<step_start?EXTRA_GROUPS:(pass-step_start)/4;
  const int idle_evade=group==IDLE_EVADE,special_pressure=group==SPECIAL_PRESSURE;
  if((idle_evade||special_pressure)&&!(trial&1))continue;
  const int special=group==SPECIAL_PUNCH||special_pressure,fast_grab=group==GRAB_RANK_DROP;
  if((special&&stamp)||(fast_grab&&trial!=1&&trial!=2))continue;
  const int windup=group==COMBO_WINDUP;
  const int repeat=group==COMBO_REPEAT;
  const int short_recovery=pass<step_start-4&&pass>=step_start-8;
  const int clear_recovery=pass<step_start&&pass>=step_start-4;
  const int combo_end=group==COMBO_END;
  if(combo_end&&(!stamp||!(trial&1)))continue;
  const int combo=windup||repeat||group==COMBO_RECOVERY||combo_end,turn=group==TURN||group==TURN_ACTIVE;
  const int moving_turn=group==TURN_ACTIVE,approach=group==APPROACH;
  const int lethal_grab=group==GRAB_LETHAL;
  if(lethal_grab&&(!stamp||trial!=3))continue;
  const int lethal_evade=group==LETHAL_EVADE;
  if(lethal_evade&&(trial!=1||!stamp))continue;
  const int rear=group==REAR_EVADE||lethal_evade,miss=group==GRAB_MISS;
  const int stride=group==PAIRED_STRIDE,braced=group==GRAB_WINDUP;
  if((stride||braced)&&!(trial&1))continue;
  const int guard=group==GUARD_HIT,idle=(pass<4&&!stamp)||idle_evade;
  if(guard&&trial!=1&&trial!=3)continue;
  const int held_timer=rear&&trial==2;
  const int fast_end=group==THRUST_FAST_END;
  if(fast_end&&(!stamp||trial!=3))continue;
  const int clamped=group==THRUST_CLAMP||fast_end;
  const int jab=group==JAB_RECOVERY,late=group==THRUST_RECOVERY||clamped;
  const int recoil=group==RECOIL||(pass<4&&stamp);
  const int sidestep=group==STEP||group==EVADE_STEP;
  const int step_pressure=group==STEP&&(trial&1);
  const int partner=group==PARTNER_RESPONSE;
  const int moving=sidestep||approach||partner;
  const int attack=(pass>=16&&pass<step_start)||group==EVADE_ATTACK;
  const int rank_drop=group==SWEEP_RANK_DROP;
  if(rank_drop&&trial)continue;
  const int pressure_sweep=group==SWEEP_PRESSURE;
  if(pressure_sweep&&!(trial&1))continue;
  const int sweep=group==PAIRED_SWEEP||rank_drop||pressure_sweep;
  const int thrust=(pass>=12&&pass<16)||late||sweep,recovery=pass>=8&&pass<12,grab=pass>=4&&pass<8;
  memcpy(p,bound,actor->view.size);*m=active;live.model->motion_owner=m;
  memcpy(enemy->tail.spring_records.pointer,springs,sizeof(springs));
  memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  const unsigned rank=trial==0?2:trial==3?5:3;
  memcpy(score,&(uint16_t){stride&&trial==1?3944:rank==2?1000:rank==3?3000:4000},2);
  p[0x17c3]=(trial&1)^(recovery||moving||combo||turn);
  boss70_probe prior_probe={0};
  if(idle||guard){
   /* 211EE8 binds 10A8 on either side. 23B084 binds 1B80 before
    * the two pressure sounds and the subsequent 20B128 refund. */
   const unsigned row=guard?0x1b80:0x10a8;
   if(guard){
    memset(actor->view.alias_f0,0,12);memset(p+0x104,0,4);
    memcpy(p+0x2f4,&(uint32_t){0x01006900},4);
    memcpy(p+0x16d0,&(uint32_t){0x04202402},4);
    memset(p+0x173c,0,4);memcpy(p+0x600,&(float){6},4);
    p[0x17c3]=(uint8_t)stamp;
   }
   gh_actor_motion_call call={0};int ended;
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,m,&m->b,word(r.bytes+row),
    word(r.bytes+row+4),0,guard?3:10,2u*p[0x17c3],1)&&
    !gh_actor_motion_call_step_002a8578(&call)&&call.complete);
   p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   memcpy(p+0x430,&(float){guard?2:0},4);uint32_t sample_pc;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&sample_pc)&&
    !ended&&!((uint16_t)word(p+0x3ac))&&m->sequence_time==(guard?2:0));
   if(idle_evade){
    memcpy(p+0x2f4,&(uint32_t){0x01000a00},4);
    memcpy(p+0x16d0,&(uint32_t){0x04200402},4);
    memcpy(p+0x5fc,&(uint32_t){1},4);
   }
  }else if(turn){
   /* end56/hold: the 214298 turn ends on 7504, choosing 0A00.
    * The next published Give12 runs before 0A00 can bind its motion. */
   const gh_enemy_actor_bindings bindings=enemy->b;
   gh_enemy202_move prior_turn={.stage=10,.pending_ai_pc=0x214298};
   memcpy(p+0x2f4,&(uint32_t){0x800},4);memcpy(p+0x54a,&(uint16_t){141},2);
   memset(actor->view.alias_f0,0,12);memset(p+0x104,0,4);
   memcpy(p+0x16a0,(float[]){trial<2?-2:2,0,1},12);
   m->b.effect=boss70_release;m->b.context=&prior_probe;
   memcpy(p+0x570,&(uint16_t){321},2);memcpy(p+0x574,&(uint32_t){2},4);
   CHECK(gh_enemy202_move_00208be0(&prior_turn,enemy,&player.view,elf,elf_size)&&
    prior_turn.frontier==0x306200&&prior_turn.substate67_motion.release_previous&&prior_probe.releases==1);
   enemy->b.canonical_rate=NULL;
   const gh_actor_motion_status status=gh_enemy202_move_00208be0(&prior_turn,enemy,&player.view,elf,elf_size);
   enemy->b=bindings;
   if(prior_turn.frontier!=0x157c18)fprintf(stderr,"turn bind %u pc%X\n",status,prior_turn.frontier);
   CHECK(status==GH_ACTOR_MOTION_UNSUPPORTED&&prior_turn.frontier==0x157c18&&p[0x2f6]==1);
   const size_t row=((trial>=2)^p[0x17c3])?0x10d4:0x10cc;
   CHECK(m->motion.offset==word(r.bytes+row)&&m->sequence_offset==word(r.bytes+row+4)&&
    m->original_call.release_previous&&m->blend_frames==5&&m->flags==2*p[0x17c3]);
   memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   int ended=0;
   m->b.sound=boss70_turn_cue;m->b.sound_context=&prior_probe;
   for(unsigned frame=0;frame<(moving_turn?6u:16u)&&!ended;frame++)
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
   CHECK(prior_probe.releases==2&&!(word(p+0x3ac)&0xffff));
   if(moving_turn)CHECK(!ended&&!p[0x436]&&m->sequence_time>0&&m->sequence_time<15&&
     (word(p+0x430)>word(p+0x41c)));
   else CHECK(ended&&prior_probe.sounds==1&&p[0x436]==1&&
    word(p+0x41c)==(row==0x10d4?0x416ffffcu:0x416ffff8u)&&word(p+0x430)==0x41700000u);
   if(!trial)CHECK(m->motion.offset==0x41cc40&&m->sequence_offset==0x41da80);
   if(!moving_turn){memcpy(p+0x2f4,&(uint32_t){0xa00},4);p[0x16d4]&=0xfe;}
  }else if(recoil){
   /* At tick 6760 the second twin retains 357 HP after Take interrupts
    * a 1250 recoil at sample two. Exercise both sides of each SEQ10. */
   const unsigned row=pass<4?0x1248:0x1250,gate=pass<4?41:34;
   const float sample=trial==0?2:trial==1?gate-1:gate+trial-2;
   memcpy(p+0x2f4,&(uint32_t){0x0101},4);memcpy(p+0x54a,&(uint16_t){pass<4?561:357},2);
   gh_actor_motion_call hurt={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&hurt,m,&m->b,word(r.bytes+row),
    word(r.bytes+row+4),0,2,p[0x17c3]?2:0,1)&&
    !gh_actor_motion_call_step_002a8578(&hurt)&&hurt.complete);
   p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   memcpy(p+0x430,&sample,4);int ended=0;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
    m->sequence_time==sample&&(uint16_t)word(p+0x3ac)==(sample>=gate?16:0));
   /* A second kick interrupts the open recoil. With manager+514 positive,
    * 271CAC selects CORE0:C even when the target is a twin. */
   if(group==RECOIL&&trial==2){
    const gh_game_mt original=init->random;
    gh_game_mt impact_rng=original;
    uint32_t value;
    for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&impact_rng,&value));
    uint32_t manager=word(init->enemies+0x514);
    uint8_t prior_hit[12];memcpy(prior_hit,p+0x17ac,12);
    memcpy(init->enemies+0x514,&(uint32_t){1},4);
    memcpy(p+0x17ac,&(uint32_t){369},4);memcpy(p+0x17b4,&(uint32_t){12},4);
    p[0x2f6]=0;
    gh_enemy202_hit_call impact={.phase=9,.effect=0x12,.reacted=1};
    uint8_t *faults[]={p+0x640,p+0x17ac,p+0x17b4,p+0x2f6,body->bytes+0x44,
      body->bytes+0x4c,&m->original_call.release_previous};
    for(unsigned fault=0;fault<sizeof(faults)/sizeof(*faults);fault++){
     *faults[fault]^=1;
     CHECK(gh_enemy202_impact_00271810(&impact,enemy,&player.view,&pc)&&pc==0x271810&&
       impact.phase==9&&!memcmp(&original,&init->random,sizeof(original)));
     *faults[fault]^=1;
    }
    CHECK(!gh_enemy202_impact_00271810(&impact,enemy,&player.view,&pc)&&!pc&&impact.phase==10&&
      !impact.impact.bank&&impact.impact.index==0xc&&!impact.impact.heat_after_critical&&
      !gh_enemy202_impact_00271810(&impact,enemy,&player.view,&pc)&&
      (word(p+0x548)>>16)==357&&!memcmp(&impact_rng,&init->random,sizeof(impact_rng)));
    init->random=original;memcpy(init->enemies+0x514,&manager,4);
    memcpy(p+0x17ac,prior_hit,12);p[0x2f6]=1;
   }
  }else if(combo){
   /* save52/cross 6837 interrupts mirrored 1B24 at 61, cursor 62.
    * 138 instead carries C0 through 63. Both bind +8 at rank five. */
   const unsigned pair=stamp?0x138:0x1b24;
   /* The high-rank 1B24 can still counter at 11.5 with +430 at
    * 12.75. Exercise the final clear sample and both SEQ pairs. */
   float terminal=95;
   if(combo_end&&rank==5){
    const uint32_t captured=0x42bd9993u;
    memcpy(&terminal,&captured,4);p[0x17c3]=1;
   }
   const float sample=combo_end?terminal:repeat?27:windup?(trial==3?11.5f:trial==2?12:trial?1:10):
    stamp?(trial==2?93:65):(trial==1?46:trial==2?70:61);
   memcpy(p+0x2f4,&(uint32_t){0x1600},4);memcpy(p+0x54a,&(uint16_t){combo_end?47:64},2);
   memcpy(p+0x16d4,&(uint32_t){0x08001400},4);
   gh_actor_motion_call prior={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&prior,m,&m->b,word(r.bytes+pair),
    word(r.bytes+pair+(rank==5?8:4)),0,10,2*p[0x17c3],1)&&
    !gh_actor_motion_call_step_002a8578(&prior)&&prior.complete);
   p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   memcpy(p+0x430,&sample,4);int ended=0;
   if((combo_end||windup)&&stamp){m->b.sound=boss70_combo_cue;m->b.sound_context=live.model;}
   const gh_actor_motion_status combo_step=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
   const unsigned mask=(windup||repeat?(stamp?0x8c0u:0x800u):0u)|(repeat?0x100u:0u);
   if(repeat)memcpy(p+0x17ca,&(uint16_t){5},2);
   if(combo_step||!!ended!=combo_end||m->sequence_time!=sample||(word(p+0x3ac)&0xffff)!=mask)
    fprintf(stderr,"combo sample stamp%u trial%u status%d pc%08X time%g flags%x\n",
     stamp,trial,combo_step,pc,m->sequence_time,word(p+0x3ac));
   CHECK(!combo_step&&!!ended==combo_end&&m->sequence_time==sample&&(word(p+0x3ac)&0xffff)==mask&&
    (windup||repeat||stamp||trial||word(p+0x430)==0x42780000u));
   if(combo_end){
    CHECK(p[0x436]==1&&word(p+0x430)==0x42be0000u&&gh_twin_combo_end(m,p,stamp));
    memset(p+0x2f4,0,4);
   }
   if(windup&&rank==5){
    const size_t seq=word(r.bytes+pair+8);
    CHECK(seq<=r.file_extent&&r.file_extent-seq>=40&&word(r.bytes+seq+8)==0x10020u);
    float rate;
    memcpy(&rate,r.bytes+seq+36,4);
    const float cursor=sample+rate;
    CHECK(rate>1&&rate<1.26f&&!memcmp(p+0x430,&cursor,4));
   }
  }else if(attack||moving||jab){
   /* The 144 windup counter retains 220 HP and SEQ840 at sample 2.
    * Forward evade then Triangle interrupts 10EC at samples 16 and 13. */
   /* survive19 tick 6521: same Give18 also finds row 150, HP405,
    * last sample 1, next cursor 2. Only the low-rank SEQ is live. */
   const int second=group==EVADE_ATTACK;
   /* jab 4818: 144 at cursor 40 combines SEQ40 with SEQ10. */
   const unsigned index=second?2:jab?1:(pass-16)/4;
   const unsigned variant=step_pressure?(trial==1):trial>>1;
   if(step_pressure)p[0x17c3]=(uint8_t)!stamp;
   const unsigned row=partner?0x1c0:approach?0x10c0:sidestep?((variant^p[0x17c3])?0x10ec:0x10e4):windups[index].row;
   /* A rank-five Give12 can catch EM14 at sample six, variant zero,
    * with the mirrored 10EC pair. Cross both sides and mirrors. */
   /* 231254 binds the same empty channel for either recipient.
    * The interrupted mirrored response has sample 35, next cursor 36. */
   const float partner_samples[]={35,0,49,35};
   const float sample=partner?partner_samples[trial]:step_pressure&&rank==5?6:approach?7:jab?jab_samples[trial]:second?1:attack?(float)windups[index].sample:row==0x10ec&&!stamp?16:13;
   memcpy(p+0x2f4,&(uint32_t){partner?0x6500:approach?0x600:sidestep?0x0900|(variant<<24):0x1500},4);
   memcpy(p+0x54a,&(uint16_t){partner?172:jab?585:second?405:attack?220:280},2);
   if(!moving)memcpy(p+0x16d4,&(uint32_t){0x08001400},4);
   else if(sidestep)memcpy(p+0x16d0,&(uint32_t){0x04200402},4);
   gh_actor_motion_call windup={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&windup,m,&m->b,word(r.bytes+row),
    word(r.bytes+row+(!moving&&!second&&rank==5?8:4)),0,10,p[0x17c3]?2:0,1)&&
    !gh_actor_motion_call_step_002a8578(&windup)&&windup.complete);
   p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   memcpy(p+0x430,&sample,4);int ended=0;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
    m->sequence_time==sample&&(uint16_t)word(p+0x3ac)==(jab?0x50:attack?windups[index].mask:0));
   if(partner)CHECK(m->motion.frames==51&&m->motion.offset==word(r.bytes+0x1c0)&&
    m->sequence_offset==word(r.bytes+0x1c4)&&(!trial?word(p+0x430)==0x42100000u:!p[0x436]));
   if(jab&&!trial)CHECK(word(p+0x430)==0x42200000u&&m->motion.offset==1920320&&m->sequence_offset==1926336);
  }else if(thrust){
   /* step12 tick 6470 interrupted the paired lunge with +430 at 18.
    * Include the leading clear sample, first 800 and rank-five SEQ. */
   /* slip 4800: 1B40 at cursor 48 is clear between SEQ100 and SEQ10. */
   if(rank_drop)memcpy(score,&(uint16_t){4000},2);
   const unsigned pair=sweep?((rank_drop||rank==5)?0x1b30:0x1b38):0x1b40;
   /* 1B38 retains SEQ1 at 32 but has closed it at 60.
    * 1B30 has the equivalent transition between 29 and 44. */
   float last=60;
   if(fast_end){
    const uint32_t captured=0x426b3339u;
    memcpy(&last,&captured,4);
   }
   const float sample=pressure_sweep?(trial==3?(stamp?44:29):(stamp?60:32)):
    rank_drop?27:sweep?(trial==3?(stamp?27:26):trial==2?35:trial?28:30):
    clamped?last:late?thrust_samples[trial]:trial==1?1:trial==2?8:17;
   memcpy(p+0x2f4,&(uint32_t){0x1700},4);memcpy(p+0x54a,&(uint16_t){late?585:405},2);
   memcpy(p+0x16d4,&(uint32_t){0x08001400},4);p[0x186a]=2;
   if(!pressure_sweep&&sweep&&trial==1){m->b.sound=boss70_sweep_cue;m->b.sound_context=live.model;}
   if(clamped){m->b.sound=boss70_thrust_cue;m->b.sound_context=live.model;}
   gh_actor_motion_call lunge={0};
   CHECK(r.file_extent>=0x1b4c&&
    !gh_actor_motion_call_open_parameters_002a8578(&lunge,m,&m->b,word(r.bytes+pair),
     word(r.bytes+pair+(!sweep&&rank==5?8:4)),0,3,p[0x17c3]?2:0,1)&&
    !gh_actor_motion_call_step_002a8578(&lunge)&&lunge.complete);
   p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   memcpy(p+0x430,&sample,4);int ended=0;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!!ended==clamped&&
    m->sequence_time==sample&&(uint16_t)word(p+0x3ac)==(clamped?0x10:pressure_sweep?!stamp:sweep?(trial==2?0:trial==1?0x11:1):late||sample<8?0:0x800)&&
    (clamped?(p[0x436]==1&&word(p+0x430)==0x42700000u):trial||word(p+0x430)==(rank_drop?0x41e00000u:sweep?0x41f80000u:late?0x42400000u:0x41900000u)));
   if(sweep)CHECK(gh_twin_sweep_row(m,p)==pair);
   if(rank_drop){
    CHECK(m->motion.offset==word(r.bytes+0x1b30)&&m->sequence_offset==word(r.bytes+0x1b34));
    memcpy(score,&(uint16_t){1000},2);
    memcpy(p+0x16d4,&(uint32_t){0x08001000},4);memcpy(p+0x5fc,&(uint32_t){1},4);
   }
   if(late&&!trial)CHECK(m->motion.offset==5184128&&m->sequence_offset==5192128);
  }else if(recovery){
   /* 23C92C opens the fixed 1A98 without a lottery. Suspend 2A84A8
    * at the old effect release, then sample the observed post-cue frame. */
   gh_enemy202_move prior_move={.stage=10,.pending_ai_pc=0x20fa64};
   gh_game_mt prior_mt=init->random;
   m->b.effect=boss70_release;m->b.context=&prior_probe;
   memcpy(p+0x570,&(uint16_t){321},2);memcpy(p+0x574,&(uint32_t){2},4);
   memcpy(p+0x2f4,&(uint32_t){0x6c00},4);memcpy(p+0x54a,&(uint16_t){414},2);
   memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   CHECK(gh_enemy202_move_00208be0(&prior_move,enemy,&player.view,elf,elf_size)&&
    prior_move.frontier==0x306200&&prior_move.reaction_resource_offset==0x1a98&&
    prior_move.substate67_motion.release_previous&&prior_probe.releases==1&&!memcmp(&prior_mt,&init->random,sizeof(prior_mt)));
   CHECK(!gh_enemy202_move_bind_opacity(&prior_move,&opacity)&&
    gh_enemy202_move_00208be0(&prior_move,enemy,&player.view,elf,elf_size)&&prior_move.frontier==0x2714e8&&
    !boss70_finish(&prior_move,&cloth,&pivot,&prior_mt)&&prior_probe.releases==2&&
    m->original_call.release_previous&&m->original_call.motion_offset==word(r.bytes+0x1a98)&&
    m->original_call.candidate_offset==word(r.bytes+0x1a9c)&&word(p+0x2f4)==0x16c00);
   const float sampled=trial==3?62:58;
   memcpy(p+0x430,&sampled,4);int ended=0;
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
    m->sequence_time==sampled&&word(p+0x430)==(trial==3?0x427c0000u:0x426c0000u)&&!(word(p+0x3ac)&0xffffu));
  }else if(stride||braced){
   /* The pincer stride ignores the old mirror. The grab uses it. */
   const unsigned row=stride?0x10c0:0x1b4c;
   const unsigned seq=stride?0x10c8:rank==5?0x1b54:0x1b50;
   memcpy(p+0x2f4,&(uint32_t){stride?0x3c00:0x4b00},4);
   memcpy(p+0x16d4,&(uint32_t){stride?0x08001004:0x08001400},4);
   memcpy(p+0x54a,&(uint16_t){stride&&trial==1?436:395},2);
   p[0x17c3]=(uint8_t)stamp;
   gh_actor_motion_call prior={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&prior,m,&m->b,word(r.bytes+row),
     word(r.bytes+seq),0,10,stride?0:2*stamp,!stride)&&!gh_actor_motion_call_step_002a8578(&prior)&&prior.complete);
   p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   const float sample=stride?(trial==1?0x1.7ffff2p+1f:15):9;
   int ended=0;
   if(stride&&trial==1){
    /* Run the previous samples as well. 2C7FD0 copies the previous
     * speed into the window and publishes +440 for the next tick. */
    memset(p+0x430,0,4);
    for(unsigned tick=0;tick<2;tick++)
     CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
      word(p+0x3a8)==0x3fbffff9u);
    CHECK(!memcmp(p+0x430,&sample,4));
   }else memcpy(p+0x430,&sample,4);
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended&&
      !(word(p+0x3ac)&0xffffu)&&m->sequence_time==sample);
   if(stride&&trial==1)CHECK(word(p+0x41c)==0x403ffff9u&&word(p+0x430)==0x408ffffbu&&
      word(p+0x440)==0x3fbffff9u&&!m->flags&&!m->original_call.release_previous&&
      m->motion.offset==0x41a880&&m->sequence_offset==0x41be00&&m->motion.frames==36);
  }else if(rear||miss){
   /* A rear evade can take Give12 at 2.6, a missed grab at 52.
    * Use the real C1 and a completed sample for the two pressure cues. */
   const unsigned mot=rear?0xec:0x1b4c,seq=mot+(miss&&rank==5?8:4);
   memcpy(p+0x2f4,&(uint32_t){rear?0x01000a00u:0x4b00u},4);
   memcpy(p+0x54a,&(uint16_t){lethal_evade?3:73},2);
   gh_actor_motion_call prior={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&prior,m,&m->b,word(r.bytes+mot),
     word(r.bytes+seq),0,rear?3:10,(rear?0x40u:0u)|2u*p[0x17c3],1)&&
     !gh_actor_motion_call_step_002a8578(&prior)&&prior.complete);
   p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   memcpy(p+0x430,&(float){rear?0:52},4);
   int ended=0;
   for(unsigned i=0;i<(lethal_evade?1u:held_timer?2u:rear?3u:1u);i++)
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
   if(lethal_evade){
    const gh_game_mt before=init->random;
    gh_enemy202_hit_call hit={0};
    CHECK(!m->sequence_time&&m->original_call.flags==0x42&&!word(p+0x16ec));
    CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player.view,rank,&pc)&&!pc&&hit.reacted&&
     word(p+0x2f4)==0x701&&!(word(p+0x548)>>16)&&word(p+0x17ac)==3&&word(p+0x17b4)==12&&
     !memcmp(&init->random,&before,sizeof(before)));
    m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
    CHECK(!em14_knockdown(enemy,&player.view,disc,elf,elf_size,&effects));
    continue;
   }
   CHECK(!(word(p+0x3ac)&0xffffu)&&(held_timer?m->sequence_time>1&&m->sequence_time<2:
     rear?m->sequence_time>2&&m->sequence_time<3:m->sequence_time==52));
  }else if(special||fast_grab||lethal_grab){
   /* The fast grab was issued at rank five. The simultaneous player
    * Take lowers rank before the enemy can dispatch its counter. */
   if(fast_grab)memcpy(score,&(uint16_t){4000},2);
   const unsigned pair=special?0x1b18:0x1b4c;
   const int fast=fast_grab||rank==5;
   memcpy(p+0x2f4,&(uint32_t){special?0x1500:0x4b00},4);
   memcpy(p+0x54a,&(uint16_t){lethal_grab?11:special?586:598},2);
   gh_actor_motion_call previous={0};int ended=0;
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&previous,m,&m->b,word(r.bytes+pair),
    word(r.bytes+pair+(fast?8:4)),0,10,2u*p[0x17c3],1)&&
    !gh_actor_motion_call_step_002a8578(&previous)&&previous.complete);
   p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   if(special_pressure)memcpy(p+0x16d4,&(uint32_t){0x08001400},4);
   memcpy(p+0x430,&(uint32_t){lethal_grab?0x41b3fffeu:special_pressure?0x4157fffcu:special?0x408ffffdu:0x41bffffeu},4);
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
    !ended&&(word(p+0x3ac)&0xffffu)==(special?0x80u:0u));
   if(lethal_grab){
    CHECK(gh_twin_fast_sample(m)&&word(p+0x430)==0x41bffffeu&&p[0x17c3]==1);
    gh_enemy202_hit_call hit={0};
    p[0x16d1]|=8;memcpy(p+0x16ec,&(uint32_t){148},4);
    const gh_game_mt before=init->random;
    CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player.view,rank,&pc)&&!pc&&hit.reacted&&
     word(p+0x2f4)==0x701&&!(word(p+0x548)>>16)&&word(p+0x17ac)==11&&word(p+0x17b4)==12&&
     !memcmp(&init->random,&before,sizeof(before)));
    /* Resume at state one after the zero-HP timer update. */
    memset(p+0x16ec,0,4);memcpy(p+0x17ca,&(uint16_t){9},2);p[0x17b0]=14;
    m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
    CHECK(!em14_knockdown(enemy,&player.view,disc,elf,elf_size,&effects));
    continue;
   }
   if(fast)CHECK(gh_twin_fast_sample(m)&&word(p+0x430)==(special_pressure?0x416ffffcu:special?0x40bffffcu:0x41cbfffeu));
   if(fast_grab)memcpy(score,&(uint16_t){3000},2);
  }else if(grab){
   /* EM15 at the rank-two threshold is struck between samples 1 and 2.
    * Both registered bosses share this row, with an alternate rank-five SEQ. */
   CHECK(r.file_extent>=0x1b58);
   memcpy(p+0x2f4,&(uint32_t){0x4b00},4);memcpy(p+0x54a,&(uint16_t){465},2);
   gh_actor_motion_call prior_grab={0};
   CHECK(!gh_actor_motion_call_open_parameters_002a8578(&prior_grab,m,&m->b,word(r.bytes+0x1b4c),
    word(r.bytes+(rank==5?0x1b54:0x1b50)),0,10,p[0x17c3]?2:0,1)&&
    !gh_actor_motion_call_step_002a8578(&prior_grab)&&prior_grab.complete);
   p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
   int ended=0;
   for(unsigned step=0;step<2;step++)
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
   CHECK(word(p+0x41c)==(rank==5?0x3fbffffcu:0x3f800000u)&&
    word(p+0x430)==(rank==5?0x403ffffcu:0x40000000u)&&!(word(p+0x3ac)&0xffffu));
   if(trial==1||trial==2){
    m->b.sound=boss70_grab_cue;m->b.sound_context=live.model;
    const float sample=trial==1?26.999996185302734375f:30.0f;
    memcpy(p+0x430,&sample,4);
    const gh_actor_motion_status grab_step=gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
    if(grab_step||m->sequence_time!=sample||(word(p+0x3ac)&0xffffu)!=1)
     fprintf(stderr,"sampled grab trial%u status%u pc%X time%g flags%X sound%X/%X record%X\n",
       trial,grab_step,pc,m->sequence_time,word(p+0x3ac),m->pending_sound.bank,m->pending_sound.program,
       word(m->pending_sound.sequence_record));
    CHECK(!grab_step&&!ended&&m->sequence_time==sample&&(word(p+0x3ac)&0xffffu)==1);
   }
  }
  if(group==EVADE_STEP||group==EVADE_ATTACK){
   CHECK(!check_twin_evade_take(enemy,&player.view,trial>=2,elf,elf_size,disc,&opacity,&cloth,&pivot));
   continue;
  }
  gh_game_mt expected;unsigned seed;uint32_t counter,draw,finish;
  for(seed=1;seed<4096;seed++){
   gh_game_mt_seed_0030f2b0(&expected,seed);
   CHECK(!gh_game_mt_next_0030f348(&expected,&counter)&&!gh_game_mt_next_0030f348(&expected,&draw));
   for(unsigned i=0;i<(trial>=2?4u:3u);i++)CHECK(!gh_game_mt_next_0030f348(&expected,&finish));
   if(!(counter&3u)&&(draw&1u)==(trial==1)&&(!(finish&3u))==(trial==2))break;
  }
  CHECK(seed<4096);gh_game_mt_seed_0030f2b0(&init->random,seed);expected=init->random;
  if(turn&&!trial){
   /* hold stopped after 20D398 at block 62, index 135. */
   gh_game_mt_seed_0030f2b0(&init->random,0xd8a9523du);
   for(unsigned j=0;j<62*624+134;j++)CHECK(!gh_game_mt_next_0030f348(&init->random,&draw));
   expected=init->random;
  }
  /* Resume at the ELF selector after navigation, supplied separately by
   * the replay host. The registered Take below chooses the selector. */
  gh_enemy202_move move={.stage=10,.pending_ai_pc=0x20fa64};
  /* Give12 can cross 200 on recoil, recovery or the twins' own combo.
   * The cues precede the counter draw and the refund of the HP loss. */
  arena_front_probe cue={.entry=entry};
  const int active_sweep=(group==PAIRED_SWEEP&&trial==3)||(pressure_sweep&&!stamp);
  const int paired_cue=active_sweep||pressure_sweep||recovery||group==THRUST_RECOVERY;
  if(paired_cue){
   memcpy(p+0x2f4,&(uint32_t){recovery?0x16c00:0x01011700},4);
   memcpy(p+0x16d0,&(uint32_t){active_sweep?0x04300002:recovery?0x04200402:0x04200002},4);
   memcpy(p+0x16d4,&(uint32_t){0x08001000},4);memcpy(p+0x5fc,&(uint32_t){1},4);
  }
  const int pressure_case=step_pressure||idle_evade||special_pressure||guard||recoil||clear_recovery||combo||rear||miss||paired_cue||stride||braced;
  const int crossing=pressure_case&&(trial==1||trial==3)&&(!stride||trial==3);
  if(pressure_case){
   m->b.sound=arena_pressure_sound;m->b.sound_context=&cue;
   memcpy(p+0x16e8,&(uint32_t){stride&&trial==1?40:held_timer?0:trial==2?180:185},4);
   memcpy(p+0x16ec,&(uint32_t){held_timer?148:0},4);
   if(held_timer)p[0x16d1]|=8;
  }
  if(crossing)for(unsigned i=0;i<2;i++){
   CHECK(gh_enemy202_hit_0020a178(&move.damage,enemy,&player.view,rank,&pc)==GH_ACTOR_MOTION_CALLEE&&
    pc==0x2cba48&&cue.calls==2*i+1&&word(p+0x16e8)==205&&!word(p+0x16ec)&&
    word(p+0x17ac)==(word(p+0x548)>>16)+12u&&!memcmp(&expected,&init->random,sizeof(expected)));
   const gh_enemy202_hit_call pending=move.damage;
   /* Keep the substituted sequence and its interrupted state byte together. */
   size_t wrong_seq=0,field=0x5fc;
   if(step_pressure){
    wrong_seq=m->sequence_offset==word(r.bytes+0x10e8)?0x10f0:0x10e8;
    field=0x16d1;
   }else if(idle_evade){wrong_seq=0x10b4;field=0x16d1;}
   else if(special_pressure){wrong_seq=rank==5?0x1b1c:0x1b20;field=0x16d4;}
   else if(stride){wrong_seq=0x10c4;field=0x16d4;}
   else if(braced){wrong_seq=rank==5?0x1b50:0x1b54;field=0x16d5;}
   else if(paired_cue){
    wrong_seq=pressure_sweep&&rank!=5?0x1b34:0x1b3c;
    if(recovery)field=0x16d1;
   }else if(combo)field=0x17ca;
   const uint8_t held=p[field];
   for(unsigned bad=0;bad<(combo_end?17:step_pressure?12:wrong_seq?11:combo?10:7);bad++){
    const gh_actor_motion prior_motion=*m;
    if(!bad)move.damage.pressure_sound.program++;
    if(bad==1)m->original_call.release_previous^=1;
    if(bad==2)p[0x17ac]^=1;
    if(bad==3)m->b.borrowed_resource_handle=1;
    if(bad==5)p[0x640]^=1;
    if(bad==6)entry->resource.source.generation++;
    if(bad==7){
     if(wrong_seq)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+wrong_seq);
     else move.damage.cleared_amplification^=1;
    }
    if(bad==8)p[field]=combo?held-1:held^(field==0x5fc?1:4);
    if(bad==10)p[0x16d2]^=0x10;
    if(bad==11)p[0x2f7]^=1;
    if(bad==12)p[0x436]=0;
    if(bad==13)p[0x430]^=1;
    if(bad==14)m->step_dt=0;
    if(bad==15)m->motion.frames++;
    if(bad==16)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+(rank==5?0x13c:0x140));
    if(bad==9)p[0x3ac]^=1;
    CHECK(gh_enemy202_hit_0020a178(&move.damage,enemy,&player.view,bad==4?2:rank,&pc)&&
     cue.calls==2*i+1&&word(p+0x16e8)==205&&!word(p+0x16ec)&&!memcmp(&expected,&init->random,sizeof(expected)));
    move.damage=pending;*m=prior_motion;
    if(bad==2)p[0x17ac]^=1;
    if(bad==5)p[0x640]^=1;
    if(bad==6)entry->resource.source.generation--;
    if(bad==8)p[field]=held;
    if(bad==11)p[0x2f7]^=1;
    if(bad==12)p[0x436]=1;
    if(bad==13)p[0x430]^=1;
    if(bad==10)p[0x16d2]^=0x10;
    if(bad==9)p[0x3ac]^=1;
   }
  }
  if(guard){
   for(unsigned retry=0;retry<2;retry++){
    CHECK(!gh_enemy202_hit_0020a178(&move.damage,enemy,&player.view,rank,&pc)&&
     move.damage.reacted&&move.damage.phase==5&&word(p+0x2f4)==0x6f00&&cue.calls==4&&
     word(p+0x16ec)==300&&!word(p+0x16e8)&&(word(p+0x548)>>16)==word(p+0x17ac)&&
     word(p+0x17b4)==12&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   continue;
  }
  CHECK(!gh_enemy202_hit_0020a178(&move.damage,enemy,&player.view,rank,&pc)&&
   !move.damage.reacted&&move.damage.phase==5&&move.damage.effect==0x12&&word(p+0x2f4)==0x7000&&
   !gh_game_mt_next_0030f348(&expected,&counter)&&!memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(move.damage.cleared_amplification==repeat);
  if(combo_end||fast_end){
   /* This fixture resumes at the selector after 2090C4. Apply its
    * status mask before checking the retained counter input. */
   CHECK(word(p+0x16d4)==0x08001400u);
   memcpy(p+0x16d4,&(uint32_t){word(p+0x16d4)&0xffb1dbbbu},4);
   const gh_actor_motion issued=*m;
   for(unsigned bad=0;bad<(combo_end?5u:4u);bad++){
    gh_enemy202_move reject=move;
    if(!bad)m->step_dt=0;
    if(bad==1)p[0x430]^=1;
    if(bad==2)p[0x436]=0;
    if(bad==3){m->sequence_time-=1;memcpy(p+0x41c,&m->sequence_time,4);}
    if(bad==4)p[0x16d5]^=4;
    const gh_actor_motion_status rejected=gh_enemy202_move_00208be0(&reject,enemy,&player.view,elf,elf_size);
    if(!rejected||reject.frontier!=0x23e6b0)
     fprintf(stderr,"terminal case%u trial%u bad%u pc%08X\n",group,trial,bad,reject.frontier);
    CHECK(rejected&&reject.frontier==0x23e6b0&&!reject.substate67_stage&&
     !memcmp(&expected,&init->random,sizeof(expected)));
    *m=issued;memcpy(p+0x41c,&m->sequence_time,4);
    if(bad==1)p[0x430]^=1;
    if(bad==2)p[0x436]=1;
    if(bad==4)p[0x16d5]^=4;
   }
  }
  if(repeat){
   gh_enemy202_move reject=move;
   reject.damage.cleared_amplification=0;
   CHECK((word(p+0x3ac)&0xffff)==(stamp?0x8c0u:0x800u)&&
    gh_enemy202_move_00208be0(&reject,enemy,&player.view,elf,elf_size)&&
    reject.frontier==0x23e6b0&&!reject.substate67_stage&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  }
  if(pressure_case){
   CHECK(cue.calls==(crossing?4u:0u)&&word(p+0x16ec)==(crossing?300u:held_timer?148u:0u)&&
    word(p+0x16e8)==(crossing||held_timer?0u:stride?60u:trial?200u:185u));
   CHECK(!gh_enemy202_hit_0020a178(&move.damage,enemy,&player.view,rank,&pc)&&
    cue.calls==(crossing?4u:0u)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  if(stride||braced){
   const unsigned hp=stride&&trial==1?436:395;
   CHECK((word(p+0x548)>>16)==hp&&word(p+0x17ac)==hp&&word(p+0x17b4)==12);
   if(stride){
    /* Resume at the selector after the actual209040 caller mask.
     * The native refund carry has cooldown9 at score3944/HP436. */
    memcpy(p+0x16d4,&(uint32_t){word(p+0x16d4)&0xffb1dbbbu},4);
    if(trial==1){
     memcpy(p+0x17ca,&(uint16_t){9},2);
     CHECK(rank==3&&(word(score)&0xffffu)==3944&&word(p+0x16e8)==60&&!word(p+0x16ec));
    }
    const gh_actor_motion carried=*m;
    const uint16_t carried_score=(uint16_t)word(score);
    uint8_t *carry=malloc(actor->view.size),*before=malloc(actor->view.size);CHECK(carry&&before);
    memcpy(carry,p,actor->view.size);
    for(unsigned bad=0;bad<30;bad++){
     gh_enemy202_move reject=move;
     if(bad==0)m->original_call.release_previous=1;
     if(bad==1)m->original_call.candidate_offset++;
     if(bad==2)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+0x10c4);
     if(bad==3)m->flags=m->original_call.flags=2;
     if(bad==4)m->blend_frames=m->original_call.blend_frames=3;
     if(bad==5)m->start_frame_bits=m->original_call.start_frame_bits=1;
     if(bad==6)p[0x41c]^=1;
     if(bad==7)p[0x430]^=1;
     if(bad==8)m->step_dt=1;
     if(bad==9)p[0x440]^=1;
     if(bad==10)p[0x436]=1;
     if(bad==11)m->motion.frames++;
     if(bad==12)p[0x3ac]^=1;
     if(bad==13)m->original_call.work=NULL;
     if(bad==14)m->b.borrowed_resource_handle=1;
     if(bad==15)entry->resource.source.generation++;
     if(bad==16)reject.damage.phase=0;
     if(bad==17)reject.damage.reacted=1;
     if(bad==18)body->bytes[0x4c]=11;
     if(bad==19)*source=NULL;
     if(bad==20)memcpy(score,&(uint16_t){999},2);
     if(bad==21)p[0x17ac]^=1;
     if(bad==22)body->bytes[0x44]=11;
     if(bad==23)p[0x16d4]^=4;
     if(bad==24)m->sequence_window=0;
     if(bad==25)m->sequence_pending=1;
     if(bad==26)m->sequence_rate_bits^=1;
     if(bad==27)m->motion.flags^=1;
     if(bad==28)p[0x3a8]^=1;
     if(bad==29)m->sequence_window=2;
     memcpy(before,p,actor->view.size);
     CHECK(gh_enemy202_move_00208be0(&reject,enemy,&player.view,elf,elf_size)&&
      reject.frontier==0x23e6b0&&!reject.substate67_stage&&!reject.substate67_motion.active&&
      !memcmp(before,p,actor->view.size)&&!memcmp(&expected,&init->random,sizeof(expected)));
     memcpy(p,carry,actor->view.size);*m=carried;entry->resource=r;*source=&player.view;
     body->bytes[0x4c]=12;body->bytes[0x44]=10;memcpy(score,&carried_score,2);
    }
    free(before);free(carry);
   }
  }
  if(special||fast_grab){
   const gh_actor_motion issued=*m;
   for(unsigned bad=0;bad<5;++bad){
    gh_enemy202_move reject=move;
    if(!bad)m->original_call.candidate_offset++;
    if(bad==1)p[0x3ac]^=1;
    if(bad==2)m->sequence_time++;
    if(bad==3)m->original_call.release_previous=0;
    if(bad==4){
     if(fast_grab)m->step_dt=1;
     else m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+(rank==5?0x1b1c:0x1b20));
    }
    CHECK(gh_enemy202_move_00208be0(&reject,enemy,&player.view,elf,elf_size)&&
     reject.frontier==0x23e6b0&&!reject.substate67_stage&&!memcmp(&expected,&init->random,sizeof(expected)));
    *m=issued;
    if(bad==1)p[0x3ac]^=1;
   }
  }
  if(turn&&!trial)CHECK(counter==1924988392u&&expected.index==135&&expected.words[0]==3842864249u);
  if(turn)CHECK((word(p+0x548)>>16)==141&&word(p+0x17ac)==141);
  if(rear||miss)CHECK((word(p+0x548)>>16)==73&&word(p+0x17ac)==73);
  if(combo_end)CHECK((word(p+0x548)>>16)==47&&word(p+0x17ac)==47);
  else if(combo)CHECK((word(p+0x548)>>16)==64&&word(p+0x17ac)==64);
  if(partner)CHECK((word(p+0x548)>>16)==172&&word(p+0x17ac)==172);
  else if(moving)CHECK((word(p+0x548)>>16)==280&&word(p+0x17ac)==280);
  if(recoil)CHECK((word(p+0x548)>>16)==(pass<4?561:357)&&word(p+0x17ac)==(pass<4?561:357));
  if(attack)CHECK((word(p+0x548)>>16)==220&&word(p+0x17ac)==220);
  if(jab||late)CHECK((word(p+0x548)>>16)==585&&word(p+0x17ac)==585);
  const int sequence_release=sweep||jab||(attack&&(windups[(pass-16)/4].row==0x144||windups[(pass-16)/4].row==0x19c));
  if(idle){
   gh_enemy202_move retry=move;
   p[0x17c3]^=1;
   CHECK(gh_enemy202_move_00208be0(&retry,enemy,&player.view,elf,elf_size)&&
    retry.frontier==0x23e6b0&&!retry.substate67_stage&&!memcmp(&expected,&init->random,sizeof(expected)));
   p[0x17c3]^=1;
  }
  if(held_timer){
   /* Only a live 26ECD0 timer with cleared pressure owns bit 800. */
   for(unsigned bad=0;bad<3;++bad){
    gh_enemy202_move retry=move;
    memcpy(p+0x16e8,&(uint32_t){bad==2},4);
    memcpy(p+0x16ec,&(uint32_t){bad==0?0:bad==1?301:148},4);
    CHECK(gh_enemy202_move_00208be0(&retry,enemy,&player.view,elf,elf_size)&&
     retry.frontier==0x23e6b0&&!retry.substate67_stage&&!memcmp(&expected,&init->random,sizeof(expected)));
   }
   memset(p+0x16e8,0,4);
  }
  if(crossing)CHECK(!gh_enemy202_move_bind_impact(&move,&effects));
  boss70_probe probe={.sequence_release=sequence_release};
  m->b.effect=boss70_release;m->b.context=&probe;m->b.sound=boss70_sound;m->b.sound_context=&probe;
  memcpy(p+0x570,&(uint16_t){321},2);memcpy(p+0x574,&(uint32_t){2},4);
  if(!trial){
   const gh_actor_motion prior_motion=*m;
   const uint32_t dependency=word(p+0x564),sample=word(p+0x41c);
   for(unsigned bad=0;bad<(clamped?26u:turn||approach||partner||rear?28u:miss?21u:combo?24u:jab||late||sweep?23u:thrust?22u:recoil?19u:attack||sidestep?21u:grab||recovery?18u:10u);bad++){
    gh_enemy202_move reject=move;
    if(bad==0)entry->resource.source.generation++;
    if(bad==1)m->b.borrowed_resource_handle=1;
    if(bad==2)m->original_call.release_previous=0;
    if(bad==3)live.model->motion_owner=NULL;
    if(bad==4)reject.damage.reacted=1;
    if(bad==5)reject.damage.phase=0;
    if(bad==6)body->bytes[0x44]=11;
    if(bad==7)*source=NULL;
    if(bad==8)p[0x17b4]=11;
    if(bad==9)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+0x3b0);
    if(bad==10)m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+0x1b54);
    if(bad==11)m->blend_frames=m->original_call.blend_frames=recoil?3:2;
    if(bad==12)p[0x640]^=1;
    if(bad==13)p[0x564]^=1;
    if(bad==14)m->sequence_time++;
    if(bad==15){m->sequence_time=rank_drop?22:repeat?12:short_recovery?22:recoil?44:26;memcpy(p+0x41c,&m->sequence_time,4);}
    if(bad==16)memcpy(score,&(uint16_t){999},2);
    if(bad==17)p[0x17c3]^=1;
    if(bad==18){
     const unsigned wrong=rank_drop?0x1b3c:sweep?0x1b34:approach?0x10c8:turn?0x10d0:jab?0x14c:combo?(stamp?0x140:0x1b2c):recoil?(pass<4?0x1254:0x124c):
        attack?windups[(pass-16)/4].row+8:sidestep?0x10e8:0x1b48;
     m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+wrong);
    }
    if(bad==19){m->sequence_time=miss?55:jab?32:late?29:windup?13:repeat?(stamp?65:46):combo?(stamp?63:45):short_recovery?31:attack||sidestep?25:18;memcpy(p+0x41c,&m->sequence_time,4);}
    if(bad==20)p[0x3ad]^=8;
    if(bad==21){m->sequence_time=jab?42:late?58:combo?(stamp?95:72):partner?50:approach?35:7;memcpy(p+0x41c,&m->sequence_time,4);}
    if(bad==22)p[0x436]=clamped||(turn&&!moving_turn)?0:1;
    if(bad==23){
     const unsigned other=stamp?0x1b24:0x138;
     m->motion.offset=m->original_call.motion_offset=word(r.bytes+other);
     m->sequence_offset=m->original_call.candidate_offset=word(r.bytes+other+4);
    }
    if(bad==24)p[0x430]^=1;
    if(bad==25){m->sequence_time=13;memcpy(p+0x41c,&m->sequence_time,4);}
    if(bad==26)m->step_dt=0;
    if(bad==27)m->motion.frames++;
    CHECK(gh_enemy202_move_00208be0(&reject,enemy,&player.view,elf,elf_size)&&
     reject.frontier==0x23e6b0&&!reject.substate67_stage&&!probe.releases&&
     !memcmp(&expected,&init->random,sizeof(expected))&&word(p+0x54c)==0x40000000u);
    entry->resource=r;*m=prior_motion;live.model->motion_owner=m;*source=&player.view;
    if(bad==20)p[0x3ad]^=8;
    if(bad==22)p[0x436]=(uint8_t)(clamped||(turn&&!moving_turn));
    if(bad==24)p[0x430]^=1;
    if(grab||recovery||thrust||attack||moving||recoil||combo||jab||turn||rear||miss){
     memcpy(p+0x640,&(uint16_t){stamp},2);memcpy(p+0x564,&dependency,4);
     memcpy(p+0x41c,&sample,4);memcpy(score,&(uint16_t){1000},2);p[0x17c3]=(uint8_t)(recovery||moving||combo||turn);
    }
    body->bytes[0x44]=10;p[0x17b4]=12;
   }
  }
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size));
  if(move.frontier!=0x306200)fprintf(stderr,"boss70 stamp%u pass%u trial%u open pc%08X ai%08X stage%u/%u releases%u\n",
   stamp,pass,trial,move.frontier,move.pending_ai_pc,move.stage,move.substate67_stage,probe.releases);
  const int alternate=trial>=2;const size_t row=alternate?0x3b4:0x3ac;
  CHECK(move.frontier==0x306200&&move.pending_ai_pc==0x23e6b0&&probe.releases==1&&
   move.reaction_resource_offset==row&&word(p+0x54c)==(alternate?0x41200000u:0x40a00000u)&&
   !gh_game_mt_next_0030f348(&expected,&draw)&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(turn&&!trial)CHECK(draw==462180555u);
  const gh_actor_motion_call pending=move.substate67_motion;
  CHECK(pending.active&&!pending.complete&&pending.flags==2*p[0x17c3]&&pending.release_previous&&
   pending.blend_frames==2&&pending.start_frame_bits==0x40000000u&&
   pending.motion_offset==word(r.bytes+row)&&pending.candidate_offset==word(r.bytes+row+4));
  CHECK(!gh_actor_motion_parameters_supported(&m->b,pending.motion_offset,pending.candidate_offset,
   0,2,pending.flags)&&!gh_actor_motion_parameters_supported(&m->b,word(r.bytes+(alternate?0x3ac:0x3b4)),
   word(r.bytes+(alternate?0x3b0:0x3b8)),0x40000000u,2,pending.flags));
  for(unsigned bad=0;bad<6;bad++){
   if(bad==0)move.substate67_motion.start_frame_bits=0;
   if(bad==1)move.substate67_motion.blend_frames++;
   if(bad==2)move.substate67_motion.flags^=2;
   if(bad==3)move.substate67_motion.candidate_offset++;
   if(bad==4)move.substate67_motion.next.borrowed_resource_handle=1;
   if(bad==5)move.substate67_motion.release_previous=0;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&
    move.frontier==0x23eca4&&probe.releases==1&&!memcmp(&expected,&init->random,sizeof(expected)));
   move.substate67_motion=pending;
  }
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
  const gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size);
  if(move.frontier!=0x2714e8)fprintf(stderr,"boss70 stamp%u trial%u resume pc%08X stage%u/%u releases%u\n",
   stamp,trial,move.frontier,move.stage,move.substate67_stage,probe.releases);
  CHECK(status&&move.frontier==0x2714e8&&!memcmp(&expected,&init->random,sizeof(expected))&&
   !boss70_finish(&move,&cloth,&pivot,&expected));
  if(crossing)CHECK(move.timer_effect_create.complete&&move.timer_effect_create.request.index==0xf&&
   (word(p+0x16d0)&0x800u));
  CHECK(move.original_returned&&probe.releases==2u+sequence_release&&word(p+0x2f4)==0x17000&&
   m->original_call.complete&&m->motion.offset==pending.motion_offset&&m->sequence_offset==pending.candidate_offset&&
   word(p+0x41c)==0x40000000u&&word(p+0x430)==(alternate?0x40400000u:0x40800000u)&&
   word(p+0x5f0)==9&&!memcmp(&expected,&init->random,sizeof(expected)));
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x20fa64};
  /* 3AC doubles the rate before frame ten, crossing the frame-three cue.
   * The alternate starts at normal rate and has its first cue at four. */
  memcpy(p+0x430,&(float){4},4);
  if(crossing||held_timer){
   /* Stage 10 starts after tick_timers. Exercise the expired value
    * and mode-five release before the ordinary power-20 Give37. */
   memset(p+0x16ec,0,4);
   gh_effect_create_bindings release=effects;
   release.storage.actor_match=gh_effect_create_actor_match;
   release.storage.context=release.storage.effects;
   CHECK(!gh_enemy202_move_bind_impact(&move,&release));
  }
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x2cba48&&
   probe.sounds==1&&word(p+0x5f0)==8);
  m->original_call.candidate_offset++;
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x23e6b0&&
   probe.sounds==1&&word(p+0x5f0)==8);
  m->original_call.candidate_offset--;
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&
   gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x2714e8&&
   !boss70_finish(&move,&cloth,&pivot,&expected)&&
   probe.sounds==2&&word(p+0x5f0)==8&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(crossing||held_timer)CHECK(!(word(p+0x16d0)&0x800u)&&!word(p+0x16ec));
  if(alternate){
   gh_hitarea_object *give=&enemy->hitareas.units[4];uint8_t give_packet[0x60],geometry[4][0x1fc];
   gh_collision_pair_shape shape[4];const uint8_t *node;
   CHECK(give->size>=sizeof(give_packet));memcpy(give_packet,give->bytes,sizeof(give_packet));
   for(unsigned i=0;i<4;i++){
    CHECK(!gh_hitarea_node_at(&enemy->hitareas.units[i+1],0,&node,&shape[i]));
    memcpy(geometry[i],shape[i].record,sizeof(geometry[i]));
   }
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x20fa64};
   memcpy(p+0x430,&(float){13},4);memcpy(p+0x76c,&(float){1},4);memset(p+0x16ec,0,4);
   CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&
    gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x2714e8&&
    !boss70_finish(&move,&cloth,&pivot,&expected)&&
    (word(p+0x3ac)&0xffff)==0x81&&(word(shape[3].record)&2)&&
    (word(give->bytes+0x46)&0xffff)==0x37&&word(give->bytes+0x4c)==20&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   for(unsigned i=0;i<4;i++)memcpy(shape[i].record,geometry[i],sizeof(geometry[i]));
   memcpy(give->bytes,give_packet,sizeof(give_packet));
  }
  move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x20fa64};
  memcpy(p+0x430,&(float){alternate?30:10},4);
  if(rank<5)CHECK(!gh_game_mt_next_0030f348(&expected,&finish));
  CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x26ef60&&
   word(p+0x2f4)==(trial>=2?0x1600u:0x1500u)&&(word(p+0x17c8)>>16)==30&&
   !memcmp(&expected,&init->random,sizeof(expected)));
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&
   gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x2714e8&&
   !boss70_finish(&move,&cloth,&pivot,&expected)&&
   probe.releases==2u+sequence_release&&probe.sounds==2&&!memcmp(&expected,&init->random,sizeof(expected)));
  if(pass<4&&alternate){
   const size_t next=stamp?0x138:0x1b24;
   const unsigned mirror=p[0x17c3];
   for(unsigned bad=0;bad<3;bad++){
    uint8_t *key=bad==0?p+0x564:bad==1?p+0x640:p+0x17c3;
    const unsigned mask=bad==2?2:1;
    *key^=mask;
    move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x20fa64};
    CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&
     move.frontier==0x21fd50&&!move.substate67_stage&&!memcmp(&expected,&init->random,sizeof(expected)));
    *key^=mask;
   }
   move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x20fa64};
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size));
   if(move.frontier!=0x26ef60)fprintf(stderr,"combo16 boss%u rank%u pc%08X stage%u/%u\n",
     stamp,rank,move.frontier,move.stage,move.substate67_stage);
   CHECK(move.frontier==0x26ef60&&word(p+0x2f4)==0x11600&&word(p+0x5f0)==49&&
    m->original_call.complete&&m->motion.offset==word(r.bytes+next)&&
    m->sequence_offset==word(r.bytes+next+(rank==5?8:4))&&m->original_call.release_previous&&
    !m->original_call.start_frame_bits&&m->original_call.blend_frames==10&&m->original_call.flags==2*mirror&&
    word(p+0x1874)==5&&word(p+0x1878)==0x3d&&word(p+0x1888)==10&&word(p+0x188c)==0x37&&
    word(p+0x1890)==(stamp?UINT32_MAX:0)&&(word(p+0x1894)&0xffff)==(stamp?0:0xf6));
   CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity)&&
    gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&move.frontier==0x2714e8&&
    !boss70_finish(&move,&cloth,&pivot,&expected));
  }
 }
 memcpy(enemy->tail.spring_records.pointer,springs,sizeof(springs));
 init->active_camera=old_camera;init->camera=identity;
 *source=previous;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
 memcpy(score,&old_score,4);memcpy(p,saved,actor->view.size);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 init->random=random;free(parts);free(bound);free(saved);
 CHECK(!gh_effect_create_begin_native_shutdown(provider));
 free(provider);free(emit);free(esp);
 printf("PASS R103 boss%u D398 to 23E6B0 from idle/recoil, active and completed 10CC/10D4 turns, 10C0 approach, 1C0 formation recipient, 10E4/10EC sidestep and 150 windup with Give18, 24F050 recoil and local cue, 1B40 thrust, 1B4C grab, 144 SEQ50, 1B40, 1A98, 1B24/138 recovery and 138 idle transition, rows3AC/3B4 rank2/3/5, mirror, release and sound retry, 3B4 Give37, 15/16 exit\n",stamp);
 return 0;
}

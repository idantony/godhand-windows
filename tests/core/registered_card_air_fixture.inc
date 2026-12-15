/* The direct pair, then the 26ECD0 pressure pair, precede phase one.
 * Park each request once before submission and retain the physical bank. */
typedef struct {
 gh_enemy_entry *entry;
 gh_se_voice_engine *voices;
 linked_voice_environment env;
 linked_voice_random random;
 uint32_t handles[6];
 unsigned issued,parked;
 int32_t bank;
} card_air_audio;

static gh_actor_motion_status card_air_cue(void *opaque,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *pc)
{
 card_air_audio *a=opaque;
 const unsigned i=a->issued;
 static const int programs[]={4,0xf6,0xf7,0x14,0x8d,0xae};
 C(i<6&&request->model==&a->entry->initialize.model.model&&
   request->actor==(i<4?&a->entry->object.view:&request->model->root)&&
   request->sequence_owner==(i<4?NULL:request->model->motion_owner)&&
   request->bank==(i==0||i==3)&&request->program==programs[i]);
 if(i<4&&!a->parked){
  a->parked=1;*pc=0x2cba48;*handle=0;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 if(i>=4)C(!request->sequence_record_index&&request->sequence_record[0]==(i==4?3:1));
 const int16_t bank=request->bank?(int16_t)a->bank:0;
 uint32_t *key=a->handles+i;
 gh_voice_status status=gh_se_voice_request_attached_sequence(a->voices,a,key,request->model,-1,bank,
   request->program,0,0,linked_voice_probe,&a->env,linked_voice_draw,&a->random,key,i<4?NULL:request);
 if(status)fprintf(stderr,"card air sound %u bank%d status%u pc%X\n",i,bank,status,gh_se_voice_frontier(a->voices));
 gh_se_voice_info info;
 static const unsigned slot[]={3,120,121,13,92,103};
 C(!status&&*key&&!gh_se_voice_query(a->voices,*key,&info)&&info.pending&&!info.native_voice&&
   info.sample_slot==slot[i]&&info.bank==bank);
 a->parked=0;*handle=*key;++a->issued;*pc=0;return GH_ACTOR_MOTION_OK;
}

static void check_card_air(gh_disc *disc,gh_enemy_actor *enemy,gh_title_player_view *player,
 const uint8_t *elf,size_t elfBytes)
{
 gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *p=e->object.view.bytes,baseline[0x1944];
 gh_game_init_state *init=e->b.init;
 const gh_game_mt start=init->random;const gh_actor_motion old=*m;
 const gh_object_view resource=e->resource;
 /* Match the actual 2090C4 reset before stage 8 in run77. */
 put(p+0x16d0,word(p+0x16d0)&0x77288b82u);
 memcpy(baseline,p,sizeof(baseline));
 C(gh_enemy_em27_fall_recovery_post(enemy,player)&&m->sequence_time==2&&word(p+0x17ac)==202);
 for(unsigned bad=0;bad<11;bad++){
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
  if(!bad)++e->resource.source.generation;
  if(bad==1)m->original_call.release_previous=0;
  if(bad==2)m->b.borrowed_resource_handle=1;
  if(bad==3)++p[0x17ac];
  if(bad==4)++p[0x17b4];
  if(bad==5)++p[0x560];
  if(bad==6)p[0x17c3]=1;
  if(bad==7)++p[0x2f7];
  if(bad==8)++p[0x700];
  if(bad==9)m->sequence_time=13;
  if(bad==10)m->original_call.candidate_offset+=4;
  C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x24c0f0&&
    !move.state1_phase&&!move.substate67_motion.active&&!memcmp(&start,&init->random,sizeof(start)));
  e->resource=resource;*m=old;memcpy(p,baseline,sizeof(baseline));
 }
 gh_audio_registry *registry=NULL;gh_audio_output *output=NULL;int32_t native;
 gh_se_mix mix;gh_sound_control control={0};gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);
 gh_se_voice_engine *voices=NULL;gh_enemy_se_banks *banks=NULL,*previous=e->b.banks;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
   !gh_sound_control_from_startup(&control,disc,registry)&&
   !gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0)&&
   !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,output,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
 const gh_enemy_se_bindings bind={.control=&control,.registry=registry,.disc=disc,.dvd=&dvd,
   .default_heap=e->b.room_heap,.room_heap=e->b.room_heap,.voices=voices};
 int32_t bank=-1;int ready=0;
 /* The outer fixture disables ordinary sound loading. Isolate this bank
  * request from its work flags and submit through the zero-gain output. */
 const gh_boot_work audio_work={.room=0x101};
 C(!gh_enemy_se_banks_from_startup(&bind,&banks)&&
   !gh_enemy_se_request_002cb278(banks,&audio_work,0x227,&bank)&&bank>0);
 for(unsigned n=0;n<16&&!ready;n++)
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks)&&!gh_enemy_se_ready_002cb778(banks,bank,&ready));
 C(ready);e->b.banks=banks;
 unsigned mirrors=0;
 for(unsigned trial=0;mirrors!=3&&trial<12;trial++){
  uint32_t draw;gh_game_mt expected=start;
  for(unsigned n=0;n<trial;n++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  init->random=expected;C(!gh_game_mt_next_0030f348(&expected,&draw));
  const unsigned mirror=draw&1u;
  if(mirrors&(1u<<mirror))continue;
  mirrors|=1u<<mirror;
  *m=old;memcpy(p,baseline,sizeof(baseline));
  card_air_audio audio={.entry=e,.voices=voices,.bank=bank};
  m->b.sound=card_air_cue;m->b.sound_context=&audio;
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
  for(unsigned i=0;i<4;i++){
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
   if(!status||move.frontier!=0x2cba48)fprintf(stderr,"card air direct%u status%u pc%X phase%u\n",i,status,move.frontier,move.state1_phase);
   C(status&&move.frontier==0x2cba48&&move.reaction_resource_offset==0x5d0&&audio.issued==i&&audio.parked&&
     p[0x17c3]==mirror&&m->flags==2*mirror&&m->blend_frames==3&&!memcmp(&expected,&init->random,sizeof(expected)));
   m->original_call.candidate_offset++;
   C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x2557f8&&
     audio.issued==i&&!memcmp(&expected,&init->random,sizeof(expected)));
   m->original_call.candidate_offset--;
  }
  C(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
  if(!status||move.frontier!=0x26ef60)fprintf(stderr,"card air rise status%u pc%X phase%u state%X\n",status,move.frontier,move.state1_phase,word(p+0x2f4));
  C(status&&move.frontier==0x26ef60&&audio.issued==4&&word(p+0x16ec)==150&&!word(p+0x16e8)&&
    !memcmp(&expected,&init->random,sizeof(expected))&&p[0x2f6]==1&&gh_actor_motion_bound_em00_air_recovery(m));
  ++e->resource.source.generation;C(gh_se_voice_update(voices));e->resource=resource;
  C(!gh_se_voice_update(voices));
  for(unsigned i=0;i<4;i++){
   gh_se_voice_info info;C(!gh_se_voice_query(voices,audio.handles[i],&info)&&!info.pending&&info.native_voice);
  }
  C(!gh_se_voice_abort_attached_owner(voices,&audio)&&!m->b.model->sound_borrowers);
 }
 C(mirrors==3);e->b.banks=previous;
 C(!gh_enemy_se_banks_destroy(banks));gh_se_voice_destroy(voices);
 gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
 *m=old;memcpy(p,baseline,sizeof(baseline));init->random=start;
 puts("PASS R101 card 0901 lift, both 5D0 mirrors, 11 invalid entries, four muted direct voices and retry");
}

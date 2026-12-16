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
 /* The authored AE remains AE on R105 surface zero and maps to B8 on R101 surface four. */
 const int west=a->entry->b.work->room==0x105;
 const int programs[]={4,0xf6,0xf7,0x14,0x8d,west?0xae:0xb8};
 if(i==5)C(request->sequence_surface==(west?0:4));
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
 const unsigned slot[]={3,120,121,13,92,west?103u:111u};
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
 const uint32_t behavior=word(p+0x16d0);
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
  if(bad==6)p[0x17c3]^=1;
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
 const int west=e->b.work->room==0x105;
 const gh_boot_work audio_work={.room=e->b.work->room};
 C(!gh_enemy_se_banks_from_startup(&bind,&banks)&&
   !gh_enemy_se_request_002cb278(banks,&audio_work,0x227,&bank)&&bank>0);
 for(unsigned n=0;n<16&&!ready;n++)
  C(!gh_dvd_pump(&dvd)&&!gh_enemy_se_banks_update_002cf440(banks)&&!gh_enemy_se_ready_002cb778(banks,bank,&ready));
 C(ready);e->b.banks=banks;
 size_t room_bytes,core_bytes;
 uint8_t *room_data=load(disc,west?"st1/r105.dat":"st1/r101.dat",&room_bytes),*core=load(disc,"etc/core.dat",&core_bytes);
 gh_bundle room;C(!gh_bundle_open(room_data,room_bytes,&room));
 gh_game_effects *fx=calloc(1,sizeof(*fx));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(fx&&esp&&emit&&!gh_game_effects_initialize_00305a68(fx,esp,0x100180,emit,0x26060,core,core_bytes,&room));
 const gh_effect_create_bindings effects={.storage={.effects=fx,.esp=esp,.esp_bytes=0x100180,.emitters=emit,
   .emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=fx},.work=e->b.work,
   .random=&init->random,.model=m->b.model,.atan_coeff=enemy->b.atan_coeff};
 /* The collision fixture isolates its spheres far outside the room.
  * Use each room's own coordinates for 255B6C's rays. */
 uint8_t source[12];memcpy(source,player->alias_f0,sizeof(source));
 memcpy(player->alias_f0,west?(uint32_t[]){3238335571u,3226291444u,1117416927u}:(uint32_t[]){3248731129u,3204448256u,3220677106u},12);
 unsigned mirrors=0;
 for(unsigned trial=0;mirrors!=3&&trial<12;trial++){
  uint32_t draw;gh_game_mt expected=start;
  for(unsigned n=0;n<trial;n++)C(!gh_game_mt_next_0030f348(&expected,&draw));
  init->random=expected;C(!gh_game_mt_next_0030f348(&expected,&draw));
  const unsigned mirror=draw&1u;
  if(mirrors&(1u<<mirror))continue;
  mirrors|=1u<<mirror;
  *m=old;memcpy(p,baseline,sizeof(baseline));
  memcpy(e->object.view.alias_f0,west?(uint32_t[]){3237393057u,3226085712u,1117515635u}:(uint32_t[]){3248750237u,3204448254u,3212128455u},12);
  memcpy(p+0x16a0,player->alias_f0,12);put(p+0x104,west?3223522622u:1078015924u);
  put(p+0x618,0x3f808c82u);put(p+0x760,1034855744u);
  card_air_audio audio={.entry=e,.voices=voices,.bank=bank};
  m->b.sound=card_air_cue;m->b.sound_context=&audio;
  gh_enemy202_move move={.stage=8,.dispatch_pc=0x24c0f0};
  for(unsigned i=0;i<4;i++){
   gh_actor_motion_status status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
   if(!status||move.frontier!=0x2cba48)fprintf(stderr,"card air direct%u status%u pc%X phase%u\n",i,status,move.frontier,move.state1_phase);
   C(status&&move.frontier==0x2cba48&&move.reaction_resource_offset==0x5d0&&audio.issued==i&&audio.parked&&
     p[0x17c3]==mirror&&m->flags==2*mirror&&m->blend_frames==3&&!memcmp(&expected,&init->random,sizeof(expected)));
   if(!i){
    /* A wrong dynamic slot or an early pressure cue must fail before
     * variant selection or a new sound borrow. */
    uint32_t rejected=0;
    C(gh_se_voice_request_attached(voices,&audio,&rejected,m->b.model,-1,(int16_t)(bank+1),4,0,0,
      linked_voice_probe,&audio.env,linked_voice_draw,&audio.random,&rejected)&&!rejected);
    C(gh_se_voice_request_attached(voices,&audio,&rejected,m->b.model,-1,0,0xf7,0,0,
      linked_voice_probe,&audio.env,linked_voice_draw,&audio.random,&rejected)&&!rejected&&
      !audio.random.calls&&!m->b.model->sound_borrowers);
   }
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
  /* A fresh stage 8 advances the genuine ray, Step, turn and selection
   * up to the deliberately unbound 26EF60 camera on each frame. */
  unsigned floor=0,landing=0;
  for(unsigned tick=1;tick<50&&(word(p+0x2f4)&0xffff)==0x901;tick++){
   move=(gh_enemy202_move){.stage=8,.dispatch_pc=0x24c0f0,.player_aux_698_known=1};
   put(p+0x16d0,word(p+0x16d0)&0x77288b82u);
   p[0x434]&=(uint8_t)~8u;
   C(gh_actor_motion_bound_em00_air_recovery(m));
   if(p[0x2f6]==2){
    /* run78/alt touches down at 1986. On 1987 the third phase
     * starts only after the part-zero dust effect has committed. */
    C(tick==19);
    ++floor;
    const gh_game_mt before=init->random;
    C(m->motion.offset==word(resource.bytes+0x5d0));
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x306528&&
      move.death_effect_create.active&&p[0x2f6]==2&&m->motion.offset==word(resource.bytes+0x5d8)&&
      m->flags==2*mirror&&!m->blend_frames&&!gh_actor_motion_bound_em00_air_recovery(m));
    ++m->original_call.candidate_offset;
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x2557f8);
    --m->original_call.candidate_offset;
    move.death_effect_create.request.index=3;
    C(gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes)&&move.frontier==0x306900&&
      !memcmp(&before,&init->random,sizeof(before)));
    move.death_effect_create.request.index=2;
   }
   C(!gh_enemy202_move_bind_impact(&move,&effects));
   const unsigned issued=audio.issued;
   status=gh_enemy202_move_00208be0(&move,enemy,player,elf,elfBytes);
   if(!status||move.frontier!=0x26ef60)fprintf(stderr,"card air tick%u status%u pc%X phase%u state%X time%f\n",
      tick,status,move.frontier,move.state1_phase,word(p+0x2f4),m->sequence_time);
   C(status&&move.frontier==0x26ef60&&!gh_se_voice_update(voices));
   if(issued!=audio.issued){
    gh_se_voice_info info;
    C(audio.issued==issued+1&&!gh_se_voice_query(voices,audio.handles[issued],&info)&&
      !info.pending&&info.native_voice);
   }
   if(move.reaction_resource_offset==0x5d8){
    C(p[0x2f6]==3&&move.death_effect_create.complete&&move.death_effect_create.request.index==2);
    ++landing;
   }
  }
  /* With a stationary target this component fixture reaches the end
   * of 5D8 and the normal 2705D8 idle choice. */
  C(floor==1&&landing==1&&audio.issued==6&&!word(p+0x2f4)&&p[0x436]==1&&
    m->sequence_time==16&&(word(p+0x548)>>16)==202);
  C(!gh_se_voice_abort_attached_owner(voices,&audio)&&!m->b.model->sound_borrowers);
 }
 C(mirrors==3);e->b.banks=previous;memcpy(player->alias_f0,source,sizeof(source));
 C(!gh_effect_create_begin_native_shutdown(fx));free(fx);free(esp);free(emit);free(core);free(room_data);
 C(!gh_enemy_se_banks_destroy(banks));gh_se_voice_destroy(voices);
 gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
 *m=old;memcpy(p,baseline,sizeof(baseline));put(p+0x16d0,behavior);init->random=start;
 printf("PASS R%X EM27 0901 both 5D0/5D8 mirrors, 11 invalid entries, six muted voices, dust retry and 2705D8\n",e->b.work->room);
}

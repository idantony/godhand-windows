/* 429AC0's 1/2/3-stock pickups. Exercise the registered item and the
 * shared real PL00 sound provider at zero output gain. */
static void check_orb_benefit(gh_disc *disc,gh_om_factory *factory,gh_om_object *object,
 gh_game_scene_tables *tables)
{
 const gh_om_initializer_bindings *initializer=factory->bindings.initializer;
 gh_game_init_state *init=initializer->init;gh_boot_work *work=initializer->work;
 const uint16_t kind=object->runtime_kind;
 const unsigned orbs=kind==0x3e0?1:kind==0x3e1?2:3;
 const unsigned price=kind==0x3e0?300:kind==0x3e1?700:1500;
 const int program=kind==0x3e0?0xd4:0xdf;
 const gh_game_mt before=init->random;const gh_boot_work saved_work=*work;
 uint8_t *save=initializer->save.bytes,saved[GH_CORE_SAVE_BYTES],heat[sizeof(init->heat)];
 memcpy(saved,save,sizeof(saved));memcpy(heat,init->heat,sizeof(heat));
 size_t bytes;uint8_t *pl=load(disc,"pl/pl00.dat",&bytes);gh_bundle bundle;gh_bundle_entry md,texture;
 C(!gh_bundle_open(pl,bytes,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));
 _Alignas(16) uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 gh_game_title_player player={.ready=1};C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 e2_put(raw+0x2fc,0x01000000);e2_put(raw+0x4f0,0x200);
 gh_actor_model model={0};int original=0;
 C(!gh_actor_model_bind_packet_inputs(&model,initializer->packet_heap,initializer->fog_rgb));
 C(!gh_actor_model_initialize_00149738(&model,&player.view,work,factory->bindings.pools,&md,&texture,
     0,0,GH_STATIC_BINARY32_REFERENCE,&original)&&original&&model.ready);
 const gh_om_item_heat_benefit_bindings bindings={.factory=factory,.init=init,.work=work,
   .save=initializer->save,.player=&player,.player_model=&model};
 uint32_t pc=0;
 e2_put((uint8_t *)work+0x594,0);e2_put((uint8_t *)work+0x59c,0);
 for(unsigned trial=0;trial<7;trial++){
  memcpy(save,saved,sizeof(saved));save[0x156]=trial==3?0:trial==4?2:trial==5?7:6;
  e2_put((uint8_t *)work+0x598,trial==4?0x08000000:0);
  e2_put(raw+0x15f4,trial==1?0x1000:0);
  memset(save+0xa8,2,6);
  if(trial==0||trial==4){save[0xaa]=save[0xac]=save[0xad]=0;}
  if(trial==1)save[0xa9]=0;
  if(trial==2)save[0x10]=1;
  e2_put(save+0x20,10);e2_put(save+0x24,0);
  uint8_t expected[GH_CORE_SAVE_BYTES];memcpy(expected,save,sizeof(expected));
  if(trial==4)expected[0x156]=6;
  if(trial==0||trial==4){expected[0xaa]=1;if(orbs>1)expected[0xac]=1;if(orbs>2)expected[0xad]=1;}
  if(trial==1)expected[0xa9]=1;
  if(trial==2||trial==3||trial==6){
   const unsigned payout=price*(trial==2?2:1);
   e2_put(expected+0x20,10+payout);e2_put(expected+0x24,1);e2_put(expected+0x28,payout);
  }
  gh_om_item_heat_benefit call={0};
  if(trial==6){
   e2_put(save+0x24,UINT32_MAX);
   C(gh_om_item_registered_benefit_001c0678(&call,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&
     pc==0x1fa750&&call.stage==1&&w(save+0x20)==10);
   e2_put(save+0x24,0);
  }
  C(gh_om_item_registered_benefit_001c0678(&call,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&
    pc==0x2cba48&&call.stage==3&&call.sound.bank==(trial==1?2:0)&&call.sound.program==(trial==1?0xc8:program));
  object->resource.source.generation++;
  C(gh_om_item_registered_benefit_001c0678(&call,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc!=0x2cba48);
  object->resource.source.generation--;
  C(gh_om_item_registered_benefit_001c0678(&call,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&
    pc==0x2cba48&&!memcmp(expected,save,sizeof(expected))&&!memcmp(heat,init->heat,sizeof(heat))&&
    !memcmp(&before,&init->random,sizeof(before)));
  C(!gh_om_item_heat_benefit_abort(&call,&pc));
 }
 memcpy(save,saved,sizeof(saved));save[0x156]=6;
 gh_om_item_heat_benefit denied={0};
 object->view.bytes[0x2f6]=3;
 C(gh_om_item_registered_benefit_001c0678(&denied,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&!denied.bound);
 object->view.bytes[0x2f6]=4;
 const gh_model_view script=object->initialization->model.script;object->initialization->model.script.bytes++;
 C(gh_om_item_registered_benefit_001c0678(&denied,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&!denied.bound);
 object->initialization->model.script=script;
 C(!save[0xa8]&&w(save+0x20)==w(saved+0x20));
 gh_audio_registry *registry=NULL;gh_audio_output *output=NULL;int32_t native=0;
 C(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc));
 gh_sound_control control={0};gh_sound_scene scene={0};
 C(!gh_sound_control_from_startup(&control,disc,registry)&&!gh_sound_scene_from_startup(&scene,&control,registry));
 uint8_t *sound_data=load(disc,"st1/r101.dat",&bytes);gh_bundle room;C(!gh_bundle_open(sound_data,bytes,&room));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);
 gh_task_record32 records[4]={0};gh_task_manager manager={.records=records,.capacity=4,.count=4,.current_index=-1};
 gh_task_threads *threads=NULL;C(!gh_task_threads_create(&manager,&threads));
 e2_audio_load loading={&scene,&room,work,&dvd,initializer->packet_heap,threads,0};int32_t slot;
 C(!gh_task_threads_start(threads,2,e2_load_audio,&loading,0,&slot));
 for(unsigned i=0;!loading.done&&i<16;++i)C(!gh_tasks_run_matching_002d52a0(&manager).status&&!gh_dvd_pump(&dvd));
 C(loading.done&&scene.ready);
 gh_se_mix mix;gh_se_voice_engine *voices=NULL;
 C(!gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0)&&
   !gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&
   !gh_se_voice_create(registry,output,&mix,&voices));
 const gh_actor_attached_sound_bindings audio={voices,&control,&scene,work,&init->random};
 gh_actor_attached_sound source={0};
 C(!gh_actor_attached_sound_bind(&source,&audio)&&!gh_actor_attached_sound_bind_scene_tables(&source,tables));
 gh_motion_sound_request spawn={.model=&object->initialization->model,.actor=&object->view,.bank=0,.program=0xfa};
 uint32_t birth=0;
 object->resource.source.generation++;
 C(gh_actor_attached_sound_motion(&source,&spawn,&birth,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
   pc==0x2cbf78&&!birth&&!gh_se_voice_attached_reservations(voices));
 object->resource.source.generation--;
 C(!gh_actor_attached_sound_motion(&source,&spawn,&birth,&pc)&&birth);
 gh_om_item_heat_benefit award={0};
 C(gh_om_item_registered_benefit_001c0678(&award,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&
   pc==0x2cba48&&award.sound.bank==0&&award.sound.program==program);
 /* 12C530 was already sampled before the provider stalled. */
 e2_put(raw+0x15f4,0x1000);award.sound_source=&source;
 const uint32_t gain=control.gain_bits[0];control.gain_bits[0]=0;
 C(gh_om_item_registered_benefit_001c0678(&award,&bindings,&object->view,&pc)==GH_OBJSTEP_UNSUPPORTED&&
    pc==0x375630&&gh_om_item_roulette_sound_owner(&award)&&gh_se_voice_attached_reservations(voices)==1);
 control.gain_bits[0]=gain;
 gh_om_item_heat_benefit copied=award;
 C(!gh_om_item_roulette_sound_owner(&copied));
 award.handle++;C(!gh_om_item_roulette_sound_owner(&award));award.handle--;
 award.sound.program^=1;C(!gh_om_item_roulette_sound_owner(&award));award.sound.program^=1;
 object->resource.source.generation++;
 C(!gh_om_item_roulette_sound_owner(&award));object->resource.source.generation--;
 /* Even the same provider and exact request pointer cannot resume this
  * registration through the untyped player sound path. */
 uint32_t forged=0;
 C(gh_actor_attached_sound_motion(&source,&award.sound,&forged,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
    pc==0x2cbf78&&!forged&&gh_se_voice_attached_reservations(voices)==1);
 const gh_object_step_status status=gh_om_item_registered_benefit_001c0678(&award,&bindings,&object->view,&pc);
 if(status)fprintf(stderr,"ORB %x award status%u pc%X\n",kind,status,pc);
 C(!status&&award.complete&&award.sound_handle&&!gh_om_item_roulette_sound_owner(&award));
 const int16_t *pcm=NULL;size_t frames=0;
 C(!gh_se_voice_pcm_view(voices,birth,&pcm,&frames)&&frames);
 C(!gh_se_voice_pcm_view(voices,award.sound_handle,&pcm,&frames)&&frames);
 C(!gh_om_item_registered_benefit_001c0678(&award,&bindings,&object->view,&pc)&&save[0xa8+orbs]==0);
 C(!gh_actor_attached_sound_abort(&source));gh_se_voice_destroy(voices);
 gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
 C(!gh_task_threads_destroy(threads));free(sound_data);
 C(!gh_actor_model_release(&model));free(pl);memcpy(save,saved,sizeof(saved));*work=saved_work;init->random=before;
 printf("PASS registered %X orbs, capacity, bonus, retries, real FA and %X PCM\n",kind,program);
}

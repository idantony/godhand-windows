/* Original EV10 EST2 row0, EL00 part10, actual mode0/response0. */
static void check_ev10_esp02(const uint8_t*core,size_t core_bytes,gh_event_actor_factory*actors,gh_boot_work*work,
 const gh_bundle*room,const uint8_t*elf,size_t elf_bytes,gh_event_actor_play*play,
 const gh_event_actor_play_bindings*bindings,gh_event_component_view env,const gh_event_data_prefix*data)
{
 gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*sprites=calloc(1,0x100180),*emitters=calloc(1,0x26060);CHECK(effects&&sprites&&emitters);
 CHECK(!gh_game_effects_initialize_00305a68(effects,sprites,0x100180,emitters,0x26060,core,core_bytes,room));const size_t off=word(data->data+0x1c);CHECK(off&&off<data->bytes&&!gh_game_effects_register_event_002fa0b0(effects,data->data+off,data->bytes-off));
 const float old_rate=work->canonical_rate574;const uint32_t old_flags=word((uint8_t*)work+0x5e4),old_cut=word(env.bytes+0x10),old_frame=word(env.bytes+0x14);work->canonical_rate574=1;put_word((uint8_t*)work+0x5e4,0x20000000u);put_word(env.bytes+0x10,1);put_word(env.bytes+0x14,0);
 uint32_t pc=0;CHECK(!gh_event_actor_play_move_000014c8(play,bindings,&pc));
 gh_game_init_state*init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);const gh_game_mt expected=init->random;
 gh_effects_frame_globals globals={0};CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes));gh_camera_envelope envelope={0};CHECK(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&pc));
 const gh_effect_release_bindings storage={.effects=effects,.esp=sprites,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060};
 ev09_fx_actors lookup={actors,7,0};const gh_effect_create_bindings producer={.storage=storage,.work=work,.random=&init->random,.event_actor=ev09_fx_actor,.event_actor_context=&lookup,.atan_coeff=envelope.atan_coeff};
 gh_effect_create_call created={0};CHECK(!gh_effect_create_event_cut_begin_002fa158(&created,1)&&!gh_game_effect_create_00306528(&created,&producer)&&created.complete&&created.count==2&&!memcmp(&expected,&init->random,sizeof(expected)));
 gh_effect_view row={created.est.bytes+16,0x2f0};CHECK(row.bytes[0x133]==2&&!word(row.bytes+0x16c)&&!word(row.bytes+0x170)&&row.bytes[0xbe]==10&&!row.bytes[0xbf]);
 for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(!gh_effect_create_emitter_at(effects,i,&v)&&v.record.bytes!=row.bytes)put_word(v.payload+0x114,word(v.payload+0x114)|0x40000000u);}
 gh_display_state display={0};gh_game_motion_camera camera={0};CHECK(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));CHECK(!gh_game_motion_camera_construct_00138be8(&camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE)&&!gh_event_camera_init_play_00004bd8((gh_event_components*)data->components,init,&camera,&pc));
 const gh_camera_projection_display cd={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 gh_event_camera_cut camera_cut;gh_event_camera_track track={.apply_motion=1};CHECK(!gh_event_camera_cut_at(data,1,&camera_cut)&&camera_cut.primary&&!gh_motion_open_mtb3(data->data,data->bytes,camera_cut.primary_offset,&track.track));
 gh_game_scene_tables scene={0};gh_game_scene_aux profile={0};uint32_t clock=0;
 gh_effects_frame_bindings update={.storage=storage,.work=work,.init=init,.globals=&globals,.profile=&profile,.clock=ev09_fx_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.camera=&camera.camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
 int paused=0,cache=0,settled=0,done=0,bounced=0;uint32_t friction_bits=0;uint64_t cached_queries=0;unsigned born=0,seen[1024]={0},frames=0,particle_slot=1024;uint8_t*snapshot=malloc(0x1261e0);CHECK(snapshot);
 for(unsigned tick=0;tick<500&&!done;tick++){
  float t=(float)(tick<track.track.frames?tick:track.track.frames-1);memcpy(env.bytes+0x14,&t,4);CHECK(!gh_event_actor_play_move_000014c8(play,bindings,&pc));track.frame=t;CHECK(!gh_game_motion_camera_set_001390b8(&camera,&track)&&!gh_game_motion_camera_move_00138600(&camera,init,work,&cd,&pc));
  if(paused&&!bounced){gh_effect_esp_view v;if(!gh_effect_create_esp_at(effects,particle_slot,&v))put_word(v.payload+0x2b0,0x7fc00000u);}
  gh_game_effects_frame frame={0};gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(!paused&&status==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x131e10){
   CHECK(frame.esp_update.stage==16&&frame.esp_update.esp02_stage==10);particle_slot=frame.esp_update.slot;gh_effect_esp_view v;CHECK(!gh_effect_create_esp_at(effects,particle_slot,&v)&&v.initialized&&v.parent_emitter==-1&&gh_effect_event_esp02_is_bound(effects,&v));
   gh_effect_esp_view bad=v;bad.serial++;CHECK(!gh_effect_event_esp02_is_bound(effects,&bad));uint8_t copy[0x2f0];memcpy(copy,row.bytes,sizeof(copy));bad=v;bad.record.bytes=copy;CHECK(!gh_effect_event_esp02_is_bound(effects,&bad));
   CHECK(frame.esp_update.esp02_from[0]==frame.esp_update.esp02_to[0]&&frame.esp_update.esp02_from[2]==frame.esp_update.esp02_to[2]);volatile float distance=frame.esp_update.esp02_from[1]-frame.esp_update.esp02_to[1];CHECK(distance==12);
   memcpy(snapshot,emitters,0x26060);memcpy(snapshot+0x26060,sprites,0x100180);
   CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x131e10&&!memcmp(snapshot,emitters,0x26060)&&!memcmp(snapshot+0x26060,sprites,0x100180)&&!memcmp(&expected,&init->random,sizeof(expected)));
   for(unsigned mutation=0;mutation<3;mutation++){uint32_t mode=word(v.payload+0x2c4),response=word(v.payload+0x2c8),flags=word(v.payload+0x2cc);if(!mutation)put_word(v.payload+0x2c4,2);if(mutation==1)put_word(v.payload+0x2c8,1);if(mutation==2)put_word(v.payload+0x2cc,flags|8u);
    CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2e2800&&!memcmp(&expected,&init->random,sizeof(expected)));put_word(v.payload+0x2c4,mode);put_word(v.payload+0x2c8,response);put_word(v.payload+0x2cc,flags);}
   friction_bits=word(v.payload+0x2b0);put_word(v.payload+0x2b0,0x7fc00000u);
   CHECK(!gh_scene_actors_0012e670(&scene,room)&&!gh_effect_create_bind_frame_actors(effects,&scene));update.actors=&scene;status=gh_game_effects_frame_update_0030f228(&frame,&update);paused=1;
   if(!status)CHECK(scene.ray.mask174==2&&!scene.ray.flags178);
  }
  if(!bounced&&status==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2e2b60){
   gh_effect_esp_view v;CHECK(!gh_effect_create_esp_at(effects,particle_slot,&v)&&frame.esp_update.esp02_stage==12&&(word(v.payload+0x2cc)&2u)&&v.parent_emitter==-1);
   float friction,restitution,velocity[3],radius,ground;memcpy(&friction,&friction_bits,4);memcpy(&restitution,v.payload+0x2b4,4);memcpy(velocity,v.payload+0x124,12);memcpy(&radius,v.payload+0x24,4);memcpy(&ground,v.payload+0x2d0,4);
   volatile float vx=velocity[0]*friction,vy=velocity[1]*-restitution,vz=velocity[2]*friction,target=ground+radius*.5f;
   float wanted[3]={vx,vy,vz};CHECK(sqrtf(vx*vx+vy*vy+vz*vz)>=.1f);
   memcpy(snapshot,emitters,0x26060);memcpy(snapshot+0x26060,sprites,0x100180);const uint64_t queries=scene.ray.native_queries;
   CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2e2b60&&!memcmp(snapshot,emitters,0x26060)&&!memcmp(snapshot+0x26060,sprites,0x100180)&&queries==scene.ray.native_queries&&!memcmp(&expected,&init->random,sizeof(expected)));
   put_word(v.payload+0x2b0,friction_bits);status=gh_game_effects_frame_update_0030f228(&frame,&update);CHECK(!status&&!memcmp(v.payload+0x124,wanted,12)&&!memcmp(v.payload+0x44,(const void*)&target,4));bounced=1;
  }
  if(status)fprintf(stderr,"EV10 ESP02 tick%u status%d PC%X emitter%u/%u ESP%u/%u phase%u\n",tick,status,frame.frontier,frame.emitter_index,frame.emitter_stage,frame.esp_update.slot,frame.esp_update.stage,frame.esp_update.esp02_stage);
  CHECK(!status&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned i=0;i<1024;i++){gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,i,&v))continue;if(v.serial!=seen[i]){seen[i]=v.serial;++born;CHECK(v.type==2&&v.initialized&&v.record.bytes==row.bytes);}
   const uint32_t flags=word(v.payload+0x2cc);if(flags&2u){if(!cache)cached_queries=scene.ray.native_queries;else CHECK(cached_queries==scene.ray.native_queries);cache=1;}if(flags&1u){settled=1;CHECK(!word(v.payload+0x124)&&!word(v.payload+0x128)&&!word(v.payload+0x12c)&&!word(v.payload+0x134)&&!word(v.payload+0x138)&&!word(v.payload+0x13c)&&!word(v.payload+0x178)&&!word(v.payload+0x17c)&&!word(v.payload+0x180));}
  }
  done=ev09_fx_empty(emitters+0x26000,8)&&ev09_fx_empty(sprites+0x100000,32);frames=tick+1;
 }
 fprintf(stderr,"EV10 ESP02 born%u pause%d cached%d settle%d done%d frames%u slot%u\n",born,paused,cache,settled,done,frames,particle_slot);CHECK(born==1&&paused&&cache&&bounced&&settled&&done);free(snapshot);
 CHECK(!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);CHECK(!gh_scene_actors_reset_0012e800(&scene));free(init);free(effects);free(sprites);free(emitters);work->canonical_rate574=old_rate;put_word((uint8_t*)work+0x5e4,old_flags);put_word(env.bytes+0x10,old_cut);put_word(env.bytes+0x14,old_frame);
 puts("PASS actual EV10 EST2 EL00part10 ESP02mode0 originalInit/baseDetach/mask2floorCache/exactBounce+setterRetry/stop9floats/nativeRetire/mainMT0, missinggeometry and mode/response/flag samecursor negatives");
}

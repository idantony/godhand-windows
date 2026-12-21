/* All seven original EV13 attached atlas descriptors, on real EL15/EL16.
 * Other cut rows use original bit26 freeze; their effects are not claimed. */
static void check_event_world08(const uint8_t*core,size_t core_bytes,gh_event_actor_factory*actors,unsigned count,
 const gh_event_actor_create*creation,gh_boot_work*work,const gh_bundle*room,const uint8_t*elf,size_t elf_bytes,
 gh_event_actor_play*play,const gh_event_actor_play_bindings*pb,gh_event_component_view env,const gh_event_data_prefix*data)
{
 static const unsigned indices[]={9,9,9,11,15,17,18},ordinals[]={3,4,5,0,1,0,0};
 const float old_rate=work->canonical_rate574;work->canonical_rate574=1;
 const uint32_t old_flags=word((uint8_t*)work+0x5e4);put_word((uint8_t*)work+0x5e4,old_flags|0x20000000u);
 uint8_t old_env[0x44];memcpy(old_env,env.bytes,sizeof(old_env));gh_event_component_view cc;CHECK(!gh_event_component_at((gh_event_components*)data->components,1,&cc));uint8_t old_camera[0x18];memcpy(old_camera,cc.bytes,sizeof(old_camera));
 for(unsigned test=0;test<7;test++){
  const unsigned index=indices[test],row=ordinals[test];
  gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);CHECK(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,room));
  const size_t eo=word(data->data+0x1c);CHECK(eo&&eo<data->bytes&&!gh_game_effects_register_event_002fa0b0(effects,data->data+eo,data->bytes-eo));
  gh_effect_view est;CHECK(!gh_effect_est_at_00306030(effects,6,index,&est)&&est.bytes&&row<word(est.bytes+4));uint8_t*r=(uint8_t*)est.bytes+16+row*0x2f0;CHECK(r[0x133]==8);
  put_word(env.bytes+0x10,index-1);put_word(env.bytes+0x14,0);put_word(env.bytes+0x28,word(env.bytes+0x28)|1u);uint32_t pc=0;CHECK(!gh_event_actor_play_move_000014c8(play,pb,&pc));
  gh_game_init_state*init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);
  gh_effects_frame_globals globals={0};gh_game_scene_tables scene={0};gh_camera_envelope envelope={0};CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes)&&!gh_scene_actors_0012e670(&scene,room)&&!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&pc));
  const gh_effect_release_bindings storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects};shake_event_actors lookup={actors,count,creation};
  const gh_effect_create_bindings producer={.storage=storage,.work=work,.random=&init->random,.event_actor=shake_event_actor,.event_actor_context=&lookup,.atan_coeff=envelope.atan_coeff};
  gh_effect_create_call start={0};CHECK(!gh_effect_create_event_cut_begin_002fa158(&start,index-1));gh_effect_status created=gh_game_effect_create_00306528(&start,&producer);if(created)fprintf(stderr,"EV13 08 create%d pc%X cut%u row%u\n",created,start.frontier,index,start.row);CHECK(!created&&start.complete);
  unsigned target_slot=UINT_MAX;uint32_t target_serial=0;
  for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,i,&v))continue;if(v.record.bytes!=r)put_word(v.payload+0x114,word(v.payload+0x114)|0x04000000u);else{CHECK(target_slot==UINT_MAX);target_slot=i;target_serial=v.serial;}}
  CHECK(target_slot!=UINT_MAX);
  gh_display_state display={0};gh_game_motion_camera camera={0};CHECK(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff)&&!gh_game_motion_camera_construct_00138be8(&camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE)&&!gh_event_camera_init_play_00004bd8((gh_event_components*)data->components,init,&camera,&pc));
  const gh_camera_projection_display cd={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};gh_event_camera_cut cut;gh_event_camera_track track={.apply_motion=1};CHECK(!gh_event_camera_cut_at(data,index-1,&cut)&&cut.primary&&!gh_motion_open_mtb3(data->data,data->bytes,cut.primary_offset,&track.track));
  gh_game_scene_aux profile={0};uint32_t clock=0;gh_effects_frame_bindings b={.storage=storage,.work=work,.init=init,.globals=&globals,.profile=&profile,.clock=ev09_fx_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.actors=&scene,.camera=&camera.camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
  gh_effect_esp_view atlas={0};unsigned atlas_slot=0,born=0,paused=0;
  if(!test)effects->event_registered_41c=0;
  for(unsigned frame=0;frame<100&&!born;frame++){
   track.frame=(float)(frame<track.track.frames?frame:track.track.frames-1);CHECK(!gh_game_motion_camera_set_001390b8(&camera,&track)&&!gh_game_motion_camera_move_00138600(&camera,init,work,&cd,&pc));
   gh_game_effects_frame call={0};gh_effect_status e=gh_game_effects_frame_update_0030f228(&call,&b);
   if(e){
    if(test||paused||e!=GH_EFFECT_UNSUPPORTED||call.frontier!=0x2faca8)fprintf(stderr,"EV13 08 cut%u row%u frame%u e%d pc%X stage%u\n",index,row,frame,e,call.frontier,call.esp_call.stage);
    CHECK(!test&&!paused&&e==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2faca8);
    const gh_game_mt before=init->random;const gh_esp_create_call pending=call.esp_call;uint8_t payload[0x260];memcpy(payload,emit+target_slot*0x260,sizeof(payload));
    for(unsigned retry=0;retry<2;retry++)CHECK(gh_game_effects_frame_update_0030f228(&call,&b)==e&&call.frontier==0x2faca8&&!memcmp(&before,&init->random,sizeof(before))&&!memcmp(payload,emit+target_slot*0x260,sizeof(payload))&&!memcmp(&pending,&call.esp_call,sizeof(pending)));
    effects->event_registered_41c=1;r[0x18f]=1;
    CHECK(gh_game_effects_frame_update_0030f228(&call,&b)==e&&call.frontier==0x2faca8&&!memcmp(&before,&init->random,sizeof(before)));r[0x18f]=0;
    CHECK(!gh_game_effects_frame_update_0030f228(&call,&b));paused=1;
   }

   for(unsigned i=0;i<1024;i++){gh_effect_esp_view v;if(!gh_effect_create_esp_at(effects,i,&v)&&v.record.bytes==r){CHECK(v.type==8&&v.initialized);atlas=v;atlas_slot=i;born=1;break;}}
  }
  if(test==6){
   CHECK(!born&&!r[0xbc]);gh_effect_emitter_view owner;CHECK(gh_effect_create_emitter_at(effects,target_slot,&owner)||owner.serial!=target_serial);
   gh_effect_create_forget_on_owner_destroy(effects);CHECK(!gh_scene_actors_reset_0012e800(&scene));free(init);free(effects);free(esp);free(emit);fprintf(stderr,"PASS EV13 cut18 original zero emission/100 frames/native source retirement\n");continue;
  }
  CHECK(born&&atlas.actor&&gh_effect_event_esp08_is_bound(effects,&atlas)&&(test||paused));
  CHECK(word(atlas.payload+0xf0)==0x44e820&&word(atlas.payload+0x2b0)==0x3f800000&&word(atlas.payload+0x2b4)==0x3f800000&&word(atlas.payload+0x2c8)==2+r[0x18c]&&!word(atlas.payload+0x2cc));
  const gh_game_mt after=init->random;
  gh_esp_update_bindings ub={.storage=storage,.work=work,.globals=&globals,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera.camera,.active_camera=init->active_camera,.random=&init->random};
  for(unsigned bad=0;bad<14;bad++){gh_effect_esp_view wrong=atlas;uint8_t copy[0x2f0];memcpy(copy,r,sizeof(copy));
   if(!bad)wrong.record.bytes=copy;if(bad==1)wrong.serial++;if(bad==2)wrong.emitter_serial++;if(bad==3)wrong.creator_identity++;if(bad==4)wrong.actor=atlas.actor==&actors[0].object.view?NULL:&actors[0].object.view;if(bad==5)effects->event_registered_41c=0;if(bad==6)wrong.emitter_slot++;if(bad==7)wrong.selector=&actors[0].object.view;if(bad==8)wrong.type=0;if(bad==9)r[0x18f]=1;if(bad==10)wrong.payload=copy;if(bad==11)wrong.parent_emitter++;if(bad==12)wrong.parent_serial++;if(bad==13)wrong.initialized^=1;
   CHECK(!gh_effect_event_esp08_is_bound(effects,&wrong)&&!memcmp(&after,&init->random,sizeof(after)));
   if(bad==5||bad==9){uint8_t payload[0x400];memcpy(payload,atlas.payload,sizeof(payload));gh_esp_update_call paused={0};for(unsigned retry=0;retry<2;retry++)CHECK(gh_game_esp_update_002fbed0(&paused,&ub,atlas_slot,atlas.serial)==GH_EFFECT_UNSUPPORTED&&paused.frontier==0x2ea9f0&&!memcmp(payload,atlas.payload,sizeof(payload))&&!memcmp(&after,&init->random,sizeof(after)));}
   effects->event_registered_41c=1;r[0x18f]=0;
  }
  gh_esp_update_call update={0};CHECK(!gh_game_esp_update_002fbed0(&update,&ub,atlas_slot,atlas.serial)&&update.complete&&!memcmp(&after,&init->random,sizeof(after)));
  CHECK(!word(atlas.payload+0x2b8)&&!word(atlas.payload+0x2bc));
#ifdef GH_TEST_EVENT_WORLD08_DRAW
  check_event_world08_draw(&storage,work,&globals,&display,&camera.camera,init,&atlas,atlas_slot);
#else
  /* Full world Draw is exercised by the explicit draw target above. */
  gh_effects_trans_bindings tb={.storage=storage,.work=work,.globals=&globals,.display=&display,.camera=&camera.camera,.init=init,.policy=GH_STATIC_BINARY32_REFERENCE,.cvt_policy=GH_FRAME_CHOP_REFERENCE};gh_game_effects_trans draw={0};CHECK(!gh_effects_trans_begin_002fb310(&draw));gh_effect_status ds=gh_game_effects_trans_002fb310(&draw,&tb);if(ds!=GH_EFFECT_ARGUMENT||draw.frontier!=0x151398)fprintf(stderr,"EV13 draw%d pc%X\n",ds,draw.frontier);CHECK(ds==GH_EFFECT_ARGUMENT&&draw.frontier==0x151398&&!draw.enqueued);
#endif
  for(unsigned moved=0;moved<12;moved++){gh_game_effects_frame frame={0};gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&b);if(status)fprintf(stderr,"EV13 08 extraMove%d pc%X\n",status,frame.frontier);CHECK(!status);}
  unsigned next=0;CHECK(!gh_game_effect_sweep_003062a8(&storage,&next,2,-1,0,&pc));unsigned drained=0;
  for(;drained<260;drained++){gh_game_effects_frame frame={0};gh_effect_status e=gh_game_effects_frame_update_0030f228(&frame,&b);if(e)fprintf(stderr,"EV13 08 drain%d pc%X\n",e,frame.frontier);CHECK(!e);gh_effect_emitter_view owner;int live=!gh_effect_create_emitter_at(effects,target_slot,&owner)&&owner.serial==target_serial;for(unsigned i=0;i<1024;i++){gh_effect_esp_view child;if(!gh_effect_create_esp_at(effects,i,&child)&&child.record.bytes==r)live=1;}if(!live)break;}
  CHECK(drained<260);gh_effect_create_forget_on_owner_destroy(effects);CHECK(!gh_scene_actors_reset_0012e800(&scene));free(init);free(effects);free(esp);free(emit);
  fprintf(stderr,"PASS EV13 world08 cut%u row%u genuine EL%X Init/Move/drain%u,14 provenance refusals,stable registry/descriptor retry,worldDraw provider boundary\n",index,row,(unsigned)(word(atlas.actor->bytes+0x2fc)>>16),drained);
 }
 memcpy(env.bytes,old_env,sizeof(old_env));memcpy(cc.bytes,old_camera,sizeof(old_camera));work->canonical_rate574=old_rate;put_word((uint8_t*)work+0x5e4,old_flags);
}

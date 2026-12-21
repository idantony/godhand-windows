/* This fixture is reached only by the explicit --events roster path.
 * Real event cuts create all EST rows; unrelated emitters receive original
 * bit26 freeze requests, isolating this class without claiming full-event FX. */
typedef struct{gh_event_actor_factory*actors;unsigned count;const gh_event_actor_create*creation;} shake_event_actors;
static gh_effect_status shake_event_actor(void*opaque,uint16_t kind,uint8_t code,const gh_title_player_view**actor,const gh_actor_model**model,uint32_t*pc)
{
 shake_event_actors*c=opaque;*actor=NULL;*model=NULL;*pc=0x297c50;
 for(unsigned i=0;i<c->count;i++){const uint8_t*row;size_t offset;if(gh_event_actor_create_work_at(c->creation,i,&row,&offset))return GH_EFFECT_BOUNDS;
  if(word(row+4)!=kind||row[8]!=code)continue;gh_title_player_view registered;
  if(gh_event_actor_factory_view(c->actors+i,c->creation->actor_handles[i],&registered)||!c->actors[i].model.ready)return GH_EFFECT_ARGUMENT;
  *actor=&c->actors[i].object.view;*model=&c->actors[i].model;break;
 }*pc=0;return GH_EFFECT_OK;
}
static void check_event_shake18(const uint8_t*core,size_t core_bytes,gh_event_actor_factory*actors,unsigned count,
 const gh_event_actor_create*creation,gh_boot_work*work,const gh_bundle*room,const uint8_t*elf,size_t elf_bytes,
 gh_event_actor_play*play,const gh_event_actor_play_bindings*pb,gh_event_component_view env,const gh_event_data_prefix*data,unsigned event,unsigned cuts)
{
 const float old_rate=work->canonical_rate574;work->canonical_rate574=1;
 const uint32_t old_flags=word((uint8_t*)work+0x5e4);put_word((uint8_t*)work+0x5e4,old_flags|0x20000000u);
 uint8_t old_env[0x44];memcpy(old_env,env.bytes,sizeof(old_env));gh_event_component_view camera_component;CHECK(!gh_event_component_at((gh_event_components*)data->components,1,&camera_component));uint8_t old_camera[0x18];memcpy(old_camera,camera_component.bytes,sizeof(old_camera));
 unsigned rows_tested=0,axis_variants=0;
 for(unsigned index=1;index<=cuts;index++)for(unsigned variant=0;variant<4;variant++){
  if(variant&&(event!=9||index!=8))continue;
  gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);CHECK(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_bytes,room));
  const size_t eo=word(data->data+0x1c);CHECK(eo&&eo<data->bytes&&!gh_game_effects_register_event_002fa0b0(effects,data->data+eo,data->bytes-eo));
  gh_effect_view est;CHECK(!gh_effect_est_at_00306030(effects,6,index,&est));unsigned row=UINT_MAX;
  if(est.bytes)for(unsigned k=0;k<word(est.bytes+4);k++)if(est.bytes[16+k*0x2f0+0x133]==0x18){CHECK(row==UINT_MAX);row=k;}
  if(row==UINT_MAX){gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emit);continue;}
  uint8_t*r=(uint8_t*)est.bytes+16+row*0x2f0;const uint8_t original_axes[2]={r[0x18c],r[0x18d]};
  if(variant){static const int8_t axes[3][2]={{-1,-1},{0,-1},{4,3}};memcpy(r+0x18c,axes[variant-1],2);axis_variants++;}else rows_tested++;
  put_word(env.bytes+0x10,index-1);put_word(env.bytes+0x14,0);put_word(env.bytes+0x28,word(env.bytes+0x28)|1u);uint32_t pc=0;
  gh_game_event_status pose=gh_event_actor_play_move_000014c8(play,pb,&pc);if(pose)fprintf(stderr,"EV%X ESP18 index%u pose%d pc%X\n",event,index,pose,pc);CHECK(!pose);
  gh_game_init_state*init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);
  gh_effects_frame_globals globals={0};gh_game_scene_tables scene={0};gh_camera_envelope envelope={0};CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes)&&!gh_scene_actors_0012e670(&scene,room)&&!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&pc));
  const gh_effect_release_bindings storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects};shake_event_actors lookup={actors,count,creation};
  const gh_effect_create_bindings producer={.storage=storage,.work=work,.random=&init->random,.event_actor=shake_event_actor,.event_actor_context=&lookup,.atan_coeff=envelope.atan_coeff};
  gh_effect_create_call start={0};CHECK(!gh_effect_create_event_cut_begin_002fa158(&start,index-1));gh_effect_status created=gh_game_effect_create_00306528(&start,&producer);if(created)fprintf(stderr,"EV%X ESP18 index%u create%d pc%X row%u\n",event,index,created,start.frontier,start.row);CHECK(!created&&start.complete);
  unsigned target_slot=UINT_MAX;uint32_t target_serial=0;
  for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,i,&v))continue;if(v.record.bytes!=r)put_word(v.payload+0x114,word(v.payload+0x114)|0x04000000u);else{CHECK(target_slot==UINT_MAX);target_slot=i;target_serial=v.serial;}}
  CHECK(target_slot!=UINT_MAX);
  gh_display_state display={0};gh_game_motion_camera camera={0};CHECK(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff)&&!gh_game_motion_camera_construct_00138be8(&camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE)&&!gh_event_camera_init_play_00004bd8((gh_event_components*)data->components,init,&camera,&pc));
  const gh_camera_projection_display cd={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};gh_event_camera_cut cut;gh_event_camera_track track={.apply_motion=1};CHECK(!gh_event_camera_cut_at(data,index-1,&cut)&&cut.primary&&!gh_motion_open_mtb3(data->data,data->bytes,cut.primary_offset,&track.track));
  gh_game_scene_aux profile={0};uint32_t clock=0;gh_effects_frame_bindings b={.storage=storage,.work=work,.init=init,.globals=&globals,.profile=&profile,.clock=ev09_fx_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.actors=&scene,.camera=&camera.camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
  gh_effect_esp_view shake={0};unsigned shake_slot=0;int born=0,paused=0;
  for(unsigned frame=0;frame<180&&!born;frame++){
   track.frame=(float)(frame<track.track.frames?frame:track.track.frames-1);CHECK(!gh_game_motion_camera_set_001390b8(&camera,&track)&&!gh_game_motion_camera_move_00138600(&camera,init,work,&cd,&pc));
   gh_game_effects_frame call={0};if(event==9&&index==8&&!variant&&!paused)effects->event_registered_41c=0;
   gh_effect_status e=gh_game_effects_frame_update_0030f228(&call,&b);
   if(e){
    if(e!=GH_EFFECT_UNSUPPORTED||call.frontier!=0x2f3f30)fprintf(stderr,"EV%X ESP18 index%u frame%u e%d pc%X stage%u\n",event,index,frame,e,call.frontier,call.esp_call.stage);
    CHECK(event==9&&index==8&&!variant&&!paused&&e==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2f3f30&&call.esp_call.stage==10);
    const gh_game_mt before=init->random;const gh_esp_create_call pending=call.esp_call;uint8_t payload[0x400];memcpy(payload,esp+pending.slot*0x400,0x400);
    for(unsigned retry=0;retry<2;retry++)CHECK(gh_game_effects_frame_update_0030f228(&call,&b)==e&&call.frontier==0x2f3f30&&!memcmp(&before,&init->random,sizeof(before))&&!memcmp(payload,esp+pending.slot*0x400,0x400)&&!memcmp(&pending,&call.esp_call,sizeof(pending)));
    effects->event_registered_41c=1;camera.camera.constructed=0;CHECK(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_ARGUMENT&&call.frontier==0x2f3f30&&!memcmp(&before,&init->random,sizeof(before)));camera.camera.constructed=1;
    const uint8_t axis=r[0x18c];r[0x18c]=0xfe;CHECK(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2f3f30&&!memcmp(&before,&init->random,sizeof(before)));r[0x18c]=axis;
    const uint32_t amplitude=word(r+0x13c);put_word(r+0x13c,0x7fc00000u);CHECK(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2f3f30&&!memcmp(&before,&init->random,sizeof(before)));put_word(r+0x13c,amplitude);
    const uint32_t radius=word(r+0x15c);put_word(r+0x15c,0xbf800000u);CHECK(gh_game_effects_frame_update_0030f228(&call,&b)==GH_EFFECT_UNSUPPORTED&&call.frontier==0x2f3e68&&!memcmp(&before,&init->random,sizeof(before)));put_word(r+0x15c,radius);
    CHECK(!gh_game_effects_frame_update_0030f228(&call,&b));paused=1;
   }
   for(unsigned i=0;i<1024;i++){gh_effect_esp_view v;if(!gh_effect_create_esp_at(effects,i,&v)&&v.record.bytes==r){CHECK(v.type==0x18&&v.initialized);shake=v;shake_slot=i;born=1;break;}}
  }
  effects->event_registered_41c=1;CHECK(born&&(event!=9||index!=8||variant||paused)&&gh_effect_event_shake18_is_bound(effects,&shake));
  const gh_game_mt after=init->random;
  for(unsigned bad=0;bad<7;bad++){gh_effect_esp_view wrong=shake;uint8_t copy[0x2f0];memcpy(copy,r,sizeof(copy));if(!bad)wrong.record.bytes=copy;if(bad==1)wrong.serial++;if(bad==2)wrong.emitter_serial++;if(bad==3)wrong.creator_identity++;if(bad==4)wrong.actor=shake.actor==&actors[0].object.view?NULL:&actors[0].object.view;if(bad==5)effects->event_registered_41c=0;if(bad==6)wrong.emitter_slot++;
   CHECK(!gh_effect_event_shake18_is_bound(effects,&wrong)&&!memcmp(&after,&init->random,sizeof(after)));effects->event_registered_41c=1;
  }
  const int h=(int8_t)r[0x18c],v=(int8_t)r[0x18d];CHECK((int16_t)word(shake.payload+0x2b0)==h&&(int16_t)(word(shake.payload+0x2b0)>>16)==v);
  if(h>=0&&v>=0)CHECK(camera.camera.fields[0x278]==(uint8_t)h&&camera.camera.fields[0x264]==(uint8_t)v);
  if(h==-1||v==-1){
   gh_esp_update_bindings ub={.storage=storage,.work=work,.globals=&globals,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera.camera,.active_camera=init->active_camera,.random=&init->random};
   const uint32_t marker=0x3e000000u;camera.camera.fields[0x278]=1;camera.camera.fields[0x264]=1;put_word(camera.camera.fields+0x268,marker);put_word(camera.camera.fields+0x254,marker);
   gh_esp_update_call keep={0};CHECK(!gh_game_esp_update_002fbed0(&keep,&ub,shake_slot,shake.serial));if(h==-1)CHECK(word(camera.camera.fields+0x268)==marker);if(v==-1)CHECK(word(camera.camera.fields+0x254)==marker);if(h>=0)CHECK(camera.camera.fields[0x278]==1&&word(camera.camera.fields+0x268)==marker);if(v>=0)CHECK(camera.camera.fields[0x264]==1&&word(camera.camera.fields+0x254)==marker);
   camera.camera.fields[h==-1?0x278:0x264]=0;gh_esp_update_call refresh={0};CHECK(!gh_game_esp_update_002fbed0(&refresh,&ub,shake_slot,shake.serial));if(h==-1)CHECK(!memcmp(camera.camera.fields+0x268,r+0x13c,16));if(v==-1)CHECK(!memcmp(camera.camera.fields+0x254,r+0x14c,16));
   if(h==-1&&v==-1){camera.camera.fields[0x278]=1;camera.camera.fields[0x264]=0;put_word(camera.camera.fields+0x268,marker);gh_esp_update_call shared={0};CHECK(!gh_game_esp_update_002fbed0(&shared,&ub,shake_slot,shake.serial)&&!memcmp(camera.camera.fields+0x268,r+0x13c,16)&&camera.camera.fields[0x278]==2&&camera.camera.fields[0x264]==2);}
   int near=0;float eye[4],position[4];memcpy(eye,camera.camera.fields+0x210,16);CHECK(!gh_effect_node_world_position_native(effects,0,shake_slot,shake.serial,position,GH_STATIC_BINARY32_REFERENCE,&pc));memcpy(camera.camera.fields+0x210,position,16);
   CHECK(!gh_esp18_shake_range_002f3e68(effects,shake_slot,shake.serial,&camera.camera,1,GH_STATIC_BINARY32_REFERENCE,&near,&pc)&&near);position[0]+=1;memcpy(camera.camera.fields+0x210,position,16);
   CHECK(!gh_esp18_shake_range_002f3e68(effects,shake_slot,shake.serial,&camera.camera,1,GH_STATIC_BINARY32_REFERENCE,&near,&pc)&&!near);
   CHECK(!gh_esp18_shake_range_002f3e68(effects,shake_slot,shake.serial,&camera.camera,0,GH_STATIC_BINARY32_REFERENCE,&near,&pc)&&near);memcpy(camera.camera.fields+0x210,eye,16);
  }
  CHECK(!memcmp(&after,&init->random,sizeof(after)));
  unsigned next=0;CHECK(!gh_game_effect_sweep_003062a8(&storage,&next,2,-1,0,&pc));unsigned drained=0;
  for(;drained<260;drained++){gh_game_effects_frame frame={0};gh_effect_status e=gh_game_effects_frame_update_0030f228(&frame,&b);if(e)fprintf(stderr,"EV%X shake drain%d pc%X\n",event,e,frame.frontier);CHECK(!e);gh_effect_emitter_view owner;int live=!gh_effect_create_emitter_at(effects,target_slot,&owner)&&owner.serial==target_serial;for(unsigned i=0;i<1024;i++){gh_effect_esp_view child;if(!gh_effect_create_esp_at(effects,i,&child)&&child.record.bytes==r)live=1;}if(!live)break;}
  CHECK(drained<260); /* Unrelated frozen rows remain a host-abort boundary. */gh_effect_create_forget_on_owner_destroy(effects);CHECK(!gh_scene_actors_reset_0012e800(&scene));free(init);free(effects);free(esp);free(emit);memcpy(r+0x18c,original_axes,2);
 }
 CHECK(rows_tested==(event==9?5u:1u)&&axis_variants==(event==9?3u:0u));memcpy(env.bytes,old_env,sizeof(old_env));memcpy(camera_component.bytes,old_camera,sizeof(old_camera));work->canonical_rate574=old_rate;put_word((uint8_t*)work+0x5e4,old_flags);
 fprintf(stderr,"PASS EV%02X %u realESP18 rows/%u parameterized axes, genuinecut+camera/creator negatives/dirtyrefresh/registry+camera pause resume/native selected-source drain/unrelated freeze+hostabort\n",event,rows_tested,axis_variants);
}

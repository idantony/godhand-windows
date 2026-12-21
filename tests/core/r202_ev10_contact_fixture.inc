/* EV10 EST2/frame39: four original EL00 part-zero contact sprites. */
#include "game_effect_node.h"
static void check_r202_contacts(const uint8_t*core,size_t core_bytes,gh_event_actor_factory*actors,gh_boot_work*work,
 const gh_bundle*room,const uint8_t*elf,size_t elf_bytes,gh_event_actor_play*play,
 const gh_event_actor_play_bindings*bindings,gh_event_component_view env,const gh_event_data_prefix*data,unsigned event)
{
 CHECK(event==9||event==0x10);const unsigned cut=event==9?7:2,ordinal=event==9?6:1,actor_index=event==9?3:0,other_index=event==9?0:1,want=event==9?10:4;
 gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*sprites=calloc(1,0x100180),*emitters=calloc(1,0x26060);CHECK(effects&&sprites&&emitters);
 CHECK(!gh_game_effects_initialize_00305a68(effects,sprites,0x100180,emitters,0x26060,core,core_bytes,room));const size_t effect_offset=word(data->data+0x1c);CHECK(effect_offset&&effect_offset<data->bytes&&!gh_game_effects_register_event_002fa0b0(effects,data->data+effect_offset,data->bytes-effect_offset));
 const float old_rate=work->canonical_rate574;work->canonical_rate574=1;
 const uint32_t old_flags=word((uint8_t*)work+0x5e4),old_cut=word(env.bytes+0x10),old_frame=word(env.bytes+0x14);
 put_word((uint8_t*)work+0x5e4,0x20000000u);put_word(env.bytes+0x10,cut-1);put_word(env.bytes+0x14,0);
 uint32_t pc=0;CHECK(!gh_event_actor_play_move_000014c8(play,bindings,&pc));
 gh_game_init_state*init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);
 gh_effects_frame_globals globals={0};CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes));
 gh_game_scene_tables scene={0};CHECK(!gh_scene_actors_0012e670(&scene,room));
 gh_camera_envelope envelope={0};CHECK(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&pc));
 const gh_effect_release_bindings storage={.effects=effects,.esp=effects->esp_storage,.esp_bytes=effects->esp_storage_bytes,.emitters=effects->emitter_storage,.emitter_bytes=effects->emitter_storage_bytes};
 ev09_fx_actors lookup={actors,event==9?10u:7u,0};const gh_effect_create_bindings producer={.storage=storage,.work=work,.random=&init->random,.event_actor=ev09_fx_actor,.event_actor_context=&lookup,.atan_coeff=envelope.atan_coeff};
 unsigned ordinary=0,sprites_checked=0;
 for(unsigned group=1;group<=data->camera_count;group++){gh_effect_view set;CHECK(!gh_effect_est_at_00306030(effects,6,group,&set));if(!set.bytes)continue;
  for(unsigned i=0;i<word(set.bytes+4);i++){gh_effect_view r={set.bytes+16+i*0x2f0,0x2f0};if(r.bytes[0x128]||r.bytes[0xbe]>=128||r.bytes[0x136]||!word(r.bytes+0x2a0))continue;unsigned k=0;while(k<(event==9?10u:7u)&&actors[k].kind!=word(r.bytes+0x2a0)>>16)++k;CHECK(k<(event==9?10u:7u)&&gh_effect_event_part_is_bound(r,&actors[k].object.view,NULL));++ordinary;sprites_checked+=!r.bytes[0x133];}}
 CHECK(ordinary==(event==9?58u:6u)&&sprites_checked==(event==9?41u:2u));
 gh_effect_view est;CHECK(!gh_effect_est_at_00306030(effects,6,cut,&est)&&word(est.bytes+4)==(event==9?8u:2u));
 gh_effect_view row={est.bytes+16+ordinal*0x2f0,0x2f0};CHECK(word(row.bytes+0xbc)==(event==9?0x00040202u:4u)&&word(row.bytes+0xc0)==(event==9?0x0019000fu:0x00280027u)&&row.bytes[0x28e]==(event==9?4:2));
 CHECK(gh_effect_event_part_is_bound(row,&actors[actor_index].object.view,NULL)&&!gh_effect_event_part_is_bound(row,&actors[other_index].object.view,NULL)&&!gh_effect_event_part_is_bound(row,&actors[actor_index].object.view,&actors[actor_index].object.view));
 uint8_t altered[0x2f0];memcpy(altered,row.bytes,sizeof(altered));altered[0xc0]++;CHECK(!gh_effect_event_part_is_bound((gh_effect_view){altered,sizeof(altered)},&actors[actor_index].object.view,NULL));
 gh_effect_create_call create={0};gh_game_mt expected=init->random;CHECK(!gh_effect_create_event_cut_begin_002fa158(&create,cut-1)&&!gh_game_effect_create_00306528(&create,&producer)&&create.complete&&create.count==(event==9?8u:2u));
 for(unsigned i=0;i<create.count;i++)if(!create.est.bytes[16+i*0x2f0+0x136]&&!create.est.bytes[16+i*0x2f0+0x28e]){uint32_t raw;CHECK(!gh_game_mt_next_0030f348(&expected,&raw));}CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
 unsigned target_slot=256;uint32_t target_serial=0;
 for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,i,&v))continue;if(v.record.bytes==row.bytes){target_slot=i;target_serial=v.serial;CHECK(v.actor==&actors[actor_index].object.view&&v.model==&actors[actor_index].model&&v.part);}else put_word(v.payload+0x114,word(v.payload+0x114)|0x40000000u);}
 CHECK(target_slot<256);
 gh_display_state display={0};gh_game_motion_camera camera={0};CHECK(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 CHECK(!gh_game_motion_camera_construct_00138be8(&camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE)&&!gh_event_camera_init_play_00004bd8((gh_event_components*)data->components,init,&camera,&pc));
 const gh_camera_projection_display cd={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 gh_event_camera_cut camera_cut;gh_event_camera_track track={.apply_motion=1};CHECK(!gh_event_camera_cut_at(data,cut-1,&camera_cut)&&camera_cut.primary&&!gh_motion_open_mtb3(data->data,data->bytes,camera_cut.primary_offset,&track.track));
 gh_game_scene_aux profile={0};uint32_t clock=0;const gh_effects_frame_bindings update={.storage=storage,.work=work,.init=init,.globals=&globals,.profile=&profile,.clock=ev09_fx_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.actors=&scene,.camera=&camera.camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
 unsigned born=0,seen[1024]={0},frames=0;int done=0,denied=0;uint8_t*snapshot=malloc(0x1261e0);CHECK(snapshot);
 uint16_t duration=0;CHECK(!gh_event_camera_cut_length_00004e60(data,cut-1,&duration)&&duration>40);
 for(unsigned tick=0;tick<(unsigned)duration+160&&!done;tick++){
  float actor_frame=(float)(tick<duration?tick:duration-1);memcpy(env.bytes+0x14,&actor_frame,4);CHECK(!gh_event_actor_play_move_000014c8(play,bindings,&pc));
  track.frame=(float)(tick<track.track.frames?tick:track.track.frames-1);CHECK(!gh_game_motion_camera_set_001390b8(&camera,&track)&&!gh_game_motion_camera_move_00138600(&camera,init,work,&cd,&pc));
  gh_game_effects_frame frame={0};
  if(!tick)((uint8_t*)row.bytes)[0xc0]^=1;
  gh_effect_status moved=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(!denied&&moved==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2b61b0){
   CHECK(moved==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2b61b0&&frame.emitter_index==target_slot);
   memcpy(snapshot,storage.emitters,0x26060);memcpy(snapshot+0x26060,storage.esp,0x100180);
   CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2b61b0&&!memcmp(snapshot,storage.emitters,0x26060)&&!memcmp(snapshot+0x26060,storage.esp,0x100180)&&!memcmp(&expected,&init->random,sizeof(expected)));
   ((uint8_t*)row.bytes)[0xc0]^=1;moved=gh_game_effects_frame_update_0030f228(&frame,&update);denied=1;
  }
  if(moved)fprintf(stderr,"EV%02X contact tick%u FX%d PC%X emitter%u/%u ESP%u/%u\n",event,tick,moved,frame.frontier,frame.emitter_index,frame.emitter_stage,frame.esp_update.slot,frame.esp_update.stage);CHECK(!moved&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned i=0;i<1024;i++){gh_effect_esp_view v;if(!gh_effect_create_esp_at(effects,i,&v)&&seen[i]!=v.serial){seen[i]=v.serial;++born;CHECK(v.initialized&&!v.type&&v.record.bytes==row.bytes&&v.actor==&actors[actor_index].object.view);}}
  if(tick+1==duration){unsigned next=0;CHECK(!gh_game_effect_sweep_003062a8(&storage,&next,4,-1,0,&pc));}
  done=ev09_fx_empty(storage.emitters+0x26000,8)&&ev09_fx_empty(storage.esp+0x100000,32);frames=tick+1;
 }
 fprintf(stderr,"EV%02X attached contact born%u want%u done%d frames%u serial%u\n",event,born,want,done,frames,target_serial);CHECK(done&&denied&&born==want);free(snapshot);
 CHECK(!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(sprites);free(emitters);CHECK(!gh_scene_actors_reset_0012e800(&scene));free(init);
 work->canonical_rate574=old_rate;put_word((uint8_t*)work+0x5e4,old_flags);put_word(env.bytes+0x10,old_cut);put_word(env.bytes+0x14,old_frame);
 puts("PASS R202 EV09/10 complete ordinary source catalog + actual EL10part4/EL00part0 sprite components/nativecamera/MT, wrongactor+selector+row and repeated-node cursor rejection/resume, originalcutend sweep/drain");
}

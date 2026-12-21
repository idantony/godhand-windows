/* Actual EV09 cut5 / EV10 cut0 EFFECT sequence starts R202 EFF1:2.
 * Exercise the shared ESP10 group1 child without changing either event. */
#include "game_event_effect_play.h"
static gh_game_event_status r202_nested_register(void*context,const uint8_t*bundle,size_t bytes,uint32_t*pc)
{*pc=0x2fa0b0;gh_effect_status s=gh_game_effects_register_event_002fa0b0(context,bundle,bytes);if(s)return GH_EVENT_UNSUPPORTED;*pc=0;return GH_EVENT_OK;}
static void check_r202_el10_nested(const uint8_t*core,size_t core_bytes,gh_event_actor_factory*actors,unsigned count,
 gh_boot_work*work,const gh_bundle*room,const uint8_t*elf,size_t elf_bytes,
 gh_event_actor_play*play,const gh_event_actor_play_bindings*bindings,gh_event_component_view env,
 const gh_event_data_prefix*data,const gh_game_event_config*config,unsigned event)
{
 CHECK((event==9||event==0x10)&&count>3&&actors[3].kind==0x610);
 gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*sprites=calloc(1,0x100180),*emitters=calloc(1,0x26060);CHECK(effects&&sprites&&emitters);
 CHECK(!gh_game_effects_initialize_00305a68(effects,sprites,0x100180,emitters,0x26060,core,core_bytes,room));
 const size_t effect_offset=word(data->data+0x1c);CHECK(effect_offset&&effect_offset<data->bytes&&!gh_game_effects_register_event_002fa0b0(effects,data->data+effect_offset,data->bytes-effect_offset));
 gh_event_sequence_view seq;CHECK(!gh_event_sequence_at(data,4,&seq)&&seq.count==2&&seq.stride==0x2c);
 const uint8_t*authored=seq.records+0x2c;const unsigned cut=authored[3];
 CHECK(cut==(event==9?5u:0u)&&word(authored+8)==0x610&&word(authored+0xc)==2&&word(authored+0x10)==0x02000001u);
 const float old_rate=work->canonical_rate574;work->canonical_rate574=1;
 const uint32_t old_flags=word((uint8_t*)work+0x5e4);put_word((uint8_t*)work+0x5e4,0x20000000u);
 const uint32_t old_cut=word(env.bytes+0x10),old_frame=word(env.bytes+0x14),old_play=word(env.bytes+0x28);
 put_word(env.bytes+0x10,cut);put_word(env.bytes+0x14,0);put_word(env.bytes+0x28,old_play|1u);
 uint32_t pc=0;CHECK(!gh_event_actor_play_move_000014c8(play,bindings,&pc));
 gh_game_init_state*init=calloc(1,sizeof(*init));CHECK(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);
 gh_effects_frame_globals globals={0};CHECK(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes));
 gh_game_scene_tables scene={0};CHECK(!gh_scene_actors_0012e670(&scene,room));
 gh_camera_envelope envelope={0};CHECK(!gh_game_camera_envelope_from_elf(&envelope,elf,elf_bytes,&pc));
 const gh_effect_release_bindings storage={.effects=effects,.esp=effects->esp_storage,.esp_bytes=effects->esp_storage_bytes,.emitters=effects->emitter_storage,.emitter_bytes=effects->emitter_storage_bytes};
 ev09_fx_actors lookup={actors,count,0};const gh_effect_create_bindings producer={.storage=storage,.work=work,.random=&init->random,.event_actor=ev09_fx_actor,.event_actor_context=&lookup,.atan_coeff=envelope.atan_coeff};
 gh_display_state display={0};gh_game_motion_camera camera={0};
 CHECK(!gh_display_state_from_elf(&display,elf,elf_bytes)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 CHECK(!gh_game_motion_camera_construct_00138be8(&camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE)&&!gh_event_camera_init_play_00004bd8((gh_event_components*)data->components,init,&camera,&pc));
 gh_event_component_view camera_component;CHECK(!gh_event_component_at((gh_event_components*)data->components,1,&camera_component));
 uint8_t saved_camera[0x18];memcpy(saved_camera,camera_component.bytes,sizeof(saved_camera));
 /* Published primary-camera fields from original4C08 at this authored cut/frame. */
 camera_component.bytes[4]=0;camera_component.bytes[6]=(uint8_t)cut;camera_component.bytes[7]=0;put_word(camera_component.bytes+8,0);put_word(camera_component.bytes+0xc,0);
 gh_event_effect_play effect_play={0};CHECK(!gh_event_effect_init_00005000(&effect_play,data,config,work,effects,&pc));
 const uint8_t *actor_clock;size_t clock_offset;
 CHECK(!gh_event_actor_create_work_at(bindings->creation,0,&actor_clock,&clock_offset));
 const gh_effect_view clocks={actor_clock,data->actor_count*0x48u};
 int relative=1;gh_game_event_status started=gh_event_effect_move_00005050(&effect_play,&producer,&clocks,&pc,&relative);
 if(started)fprintf(stderr,"EV%02X EffectMove%d PC%X stage%u\n",event,started,pc,effect_play.stage);
 CHECK(!started&&!relative&&!effect_play.stage);
 unsigned attached=0;
 for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,i,&v))continue;
  if(word(v.payload+0x18c)==0x00020001u){++attached;CHECK(v.actor==&actors[3].object.view&&word(v.payload+0x118)==2);}
  else put_word(v.payload+0x114,word(v.payload+0x114)|0x40000000u); /* original302918 stop */
 }
 CHECK(attached==3);
 const gh_camera_projection_display cd={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};
 gh_event_camera_cut camera_cut;gh_event_camera_track track={.apply_motion=1};CHECK(!gh_event_camera_cut_at(data,cut,&camera_cut)&&camera_cut.primary&&!gh_motion_open_mtb3(data->data,data->bytes,camera_cut.primary_offset,&track.track));
 gh_game_scene_aux profile={0};uint32_t clock=0;
 const gh_effects_frame_bindings update={.storage=storage,.work=work,.init=init,.globals=&globals,.profile=&profile,.clock=ev09_fx_clock,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.actors=&scene,.camera=&camera.camera,.display=&display,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_effect_view group;CHECK(!gh_effect_est_at_00306030(effects,1,2,&group)&&word(group.bytes+4)==4);
 uint8_t*nested=(uint8_t*)group.bytes+16+0x2f0;const uint32_t nested_header=word(nested);
 const gh_game_mt started_mt=init->random;
 unsigned born10=0,born_nested=0,seen[1024]={0},frames=0;int done=0,denied=0;uint8_t*snapshot=malloc(0x1261e0);CHECK(snapshot);
 for(unsigned tick=0;tick<240&&!done;tick++){
  track.frame=(float)(tick<track.track.frames?tick:track.track.frames-1);CHECK(!gh_game_motion_camera_set_001390b8(&camera,&track)&&!gh_game_motion_camera_move_00138600(&camera,init,work,&cd,&pc));
  gh_game_effects_frame frame={0};
  if(!denied)put_word(nested,nested_header^0x100u);
  gh_effect_status moved=gh_game_effects_frame_update_0030f228(&frame,&update);
  if(!denied&&moved==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x3066d0){
   if(moved!=GH_EFFECT_UNSUPPORTED||frame.frontier!=0x3066d0)fprintf(stderr,"EV%02X early FX%d PC%X emitter%u/%u esp%u/%u\n",event,moved,frame.frontier,frame.emitter_index,frame.emitter_stage,frame.esp_update.slot,frame.esp_update.stage);
   CHECK(moved==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x3066d0&&frame.esp_update.stage==18&&frame.esp_update.nested.count==4);
   const gh_game_mt paused=init->random;memcpy(snapshot,storage.emitters,0x26060);memcpy(snapshot+0x26060,storage.esp,0x100180);
   CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x3066d0&&!memcmp(&paused,&init->random,sizeof(paused))&&!memcmp(snapshot,storage.emitters,0x26060)&&!memcmp(snapshot+0x26060,storage.esp,0x100180));
   put_word(nested,nested_header);work->room=0x203;
   CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x3066d0&&!memcmp(&paused,&init->random,sizeof(paused)));work->room=0x202;
   effects->event_registered_41c=0;CHECK(gh_game_effects_frame_update_0030f228(&frame,&update)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x3066d0&&!memcmp(&paused,&init->random,sizeof(paused)));effects->event_registered_41c=1;
   moved=gh_game_effects_frame_update_0030f228(&frame,&update);denied=1;
  }
  if(moved)fprintf(stderr,"EV%02X tick%u FX%d PC%X emitter%u/%u esp%u/%u\n",event,tick,moved,frame.frontier,frame.emitter_index,frame.emitter_stage,frame.esp_update.slot,frame.esp_update.stage);
  CHECK(!moved);
  for(unsigned i=0;i<1024;i++){gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,i,&v)||v.serial==seen[i])continue;seen[i]=v.serial;if(v.type==0x10){++born10;CHECK(v.initialized&&v.actor==&actors[3].object.view);}if(v.record.bytes==nested){++born_nested;CHECK(v.type==0&&v.initialized&&!v.actor&&!v.selector);}}
  if(tick==4){
   unsigned next=0;int borrowed=0;const gh_title_player_view *el10=&actors[3].object.view;
   CHECK(gh_effect_create_detach_stopped_event_effects(effects,el10,event)==GH_EFFECT_UNSUPPORTED);
   CHECK(!gh_game_effect_sweep_003062a8(&storage,&next,2,-1,0,&pc));
   CHECK(gh_effect_create_detach_stopped_event_effects(effects,el10,7)==GH_EFFECT_UNSUPPORTED);
   CHECK(!gh_effect_create_actor_has_live_refs(effects,el10,&borrowed)&&borrowed);
   CHECK(!gh_effect_create_detach_stopped_event_effects(effects,el10,event));
   CHECK(!gh_effect_create_actor_has_live_refs(effects,el10,&borrowed)&&!borrowed);
   CHECK(!gh_effect_create_detach_stopped_event_effects(effects,el10,event));
  }
  done=ev09_fx_empty(storage.emitters+0x26000,8)&&ev09_fx_empty(storage.esp+0x100000,32);frames=tick+1;
 }
 fprintf(stderr,"EV%02X roomEFF2 nested born10=%u child=%u done=%d frames=%u\n",event,born10,born_nested,done,frames);
 gh_game_mt expected=started_mt;for(unsigned i=0;i<3;i++){uint32_t raw;CHECK(!gh_game_mt_next_0030f348(&expected,&raw));}
 CHECK(done&&denied&&born10==2&&born_nested==1&&!memcmp(&expected,&init->random,sizeof(expected)));free(snapshot);
 CHECK(!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(sprites);free(emitters);
 CHECK(!gh_scene_actors_reset_0012e800(&scene));free(init);work->canonical_rate574=old_rate;put_word((uint8_t*)work+0x5e4,old_flags);
 put_word(env.bytes+0x10,old_cut);put_word(env.bytes+0x14,old_frame);put_word(env.bytes+0x28,old_play);memcpy(camera_component.bytes,saved_camera,sizeof(saved_camera));
 puts("PASS R202 originalEV09/10 EFFECT sequence+EL10part29/ESP10 group1 nativechild, repeated cursor and malformed/room/registry refusals, original sweep and natural drain");
}

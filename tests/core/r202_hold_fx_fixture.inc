#pragma clang diagnostic push
#pragma clang diagnostic error "-Wshadow"
#include "game_player_frame.h"
#include "game_actor_motion_r202_grab_receiver.h"
#include "game_player_factory.h"
#include "game_actor_motion_call.h"
#include "game_actor_sequence.h"
typedef struct{gh_actor_motion*motion;gh_effect_create_bindings bindings;gh_effect_create_call call;unsigned allow,cues,requests;}r202_hold_probe;
static gh_actor_motion_status r202_hold_sound(void*opaque,const gh_motion_sound_request*q,uint32_t*h,uint32_t*pc)
{
 (void)opaque;(void)q;*h=0;*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;
}
static uint32_t r202_hold_clock(void*opaque){return ++*(uint32_t*)opaque;}
static void verify_r202_hold_fx(gh_disc*disc,gh_enemy_ems*owner,const gh_enemy_actor_bindings*b,const gh_bundle*room,const void*elf,size_t elf_size)
{
 size_t pn=0,cn=0;uint8_t*pl=load(disc,"pl/pl00.dat",&pn),*core=load(disc,"etc/core.dat",&cn);gh_bundle bundle={0};gh_bundle_entry md={0},texture={0};
 C(!gh_bundle_open(pl,pn,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));
 gh_stage_slots global_slots={0},room_slots={0};gh_game_objects*global=NULL,*room_objects=NULL;int added=0;
 C(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&room_objects)&&!gh_stage_slots_reset(&global_slots,b->entry.room_heap)&&!gh_stage_slots_reset(&room_slots,b->entry.room_heap)&&!gh_game_objects_add_pinned_001fece0(global,0x100,pl,pn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x100,pl,pn));
 const gh_game_mt saved_mt=b->entry.init->random;
 for(unsigned lender_index=0;lender_index<1;lender_index++){
  gh_game_title_player*enemy=NULL;uint32_t handle=0,pc=0;gh_enemy_ems_live live={0};
  C(!gh_enemy_manager_get_00290868(b->entry.init,(uint8_t)lender_index,&enemy)&&enemy&&!gh_enemy_ems_handle_for_actor(owner,enemy,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
  gh_enemy_entry*entry=&live.enemy202->entry;C(gh_actor_motion_r202_entry_owner(&live.enemy202->motion.motion.b));
  gh_game_title_player player={0};gh_game_player_factory factory={0};uint8_t serial=0x80;int present=0;
  const gh_player_factory_bindings fb={.player=&player,.pools=b->entry.pools,.global_objects=global,.room_objects=room_objects,.work=b->entry.work,.disc=disc,.save=b->entry.save,.factory_serial=&serial};
  C(!gh_game_player_factory_create_0030fa98(&factory,&fb,&present)&&present&&factory.complete);uint8_t*raw=player.view.bytes;
  put(raw+0x548,0x00640064);put(raw+0x2f4,0x20901);raw[0x570]=raw[0x571]=0xff;
  gh_actor_model model={0};int original=0;gh_actor_model_status initialized=gh_actor_model_initialize_00149738(&model,&player.view,b->entry.work,b->entry.pools,&md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original);
  C(initialized==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready&&model.part_count>2&&model.native_identity==&model);
  gh_game_effects*effects=calloc(1,sizeof(*effects));uint8_t*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,cn,room));
  const gh_effect_view bank=entry->initialize.effect_bank;C(bank.bytes&&!gh_game_effects_register_250_00305758(effects,bank)&&!gh_effect_create_bind_trail_pools(effects,b->entry.pools));
  gh_actor_motion motion={.b={.model=&model,.work=b->entry.work},.bound=1,.complete=1};r202_hold_probe probe={.motion=&motion};gh_frame_random sequence={.policy=GH_FRAME_CHOP_REFERENCE,.auxiliary_word=99};
  const gh_actor_motion_bindings mb={.model=&model,.work=b->entry.work,.resource=entry->resource.bytes,.resource_bytes=entry->resource.size,.ik_globals=b->ik,.sound=r202_hold_sound,.sound_context=&probe,.sequence_random=&sequence,.borrowed_resource_owner=live.model,.borrowed_resource_entry=entry,.borrowed_resource_pools=b->entry.pools,.borrowed_resource_handle=handle};
  motion.b=mb;gh_actor_motion_call bind={0};C(!gh_actor_motion_call_open_parameters_002a8578(&bind,&motion,&mb,word(entry->resource.bytes+0x1a84),word(entry->resource.bytes+0x1a88),0,3,0,1));
  gh_actor_motion_status bound=gh_actor_motion_call_step_002a8578(&bind);if(bound)fprintf(stderr,"R202 hold lender%u C1 e%d pc%X stage%u detail%u\n",lender_index,bound,bind.frontier,motion.stage,motion.detail);C(!bound&&bind.complete);raw[0x2f6]=3;C(gh_actor_motion_bound_r202_pair(&motion));
  /* Original2C7FD0 reads the previous completed PL00 frame speed mirror.
   * Supply that canonical pre-hold input, not a forged SEQ queue. */
  put(raw+0x3a8,word(raw+0x440));
  for(unsigned sample=0;sample<3&&!raw[0x3ae];sample++){int ended=0;C(!gh_actor_motion_step_00157c18(&motion,*b->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));}
  fprintf(stderr,"R202 hold queue count%u bank%X id%X cues%u time%g win%g gate%u stage%u sample%X\n",raw[0x3ae],raw[0x3b0],raw[0x3b1],probe.cues,motion.sequence_time,motion.sequence_window,motion.sequence_effect_gate,motion.sequence_stage,word(raw+0x440));
  C(raw[0x3ae]==1&&raw[0x3b0]==0xa8&&raw[0x3b1]==0x19&&probe.cues==0);
  probe.bindings=(gh_effect_create_bindings){.storage={effects,esp,emitters,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=b->entry.work,.random=&b->entry.init->random,.model=&model,.atan_coeff=b->atan_coeff};
  const gh_effect_create_request q={.bank=0xa8,.index=0x19,.actor=&player.view,.mode=-1,.selector=-1};const gh_game_mt before=b->entry.init->random;
  const gh_actor_motion good=motion;
  const uint64_t generation=entry->resource.source.generation;
  for(unsigned bad=0;bad<12;bad++){
   motion=good;gh_effect_create_request changed=q;uint32_t scale=0x3f800000u;const uint8_t flags=raw[0x3b9];
   if(!bad)motion.b.borrowed_resource_handle++;if(bad==1)motion.b.borrowed_resource_owner=NULL;if(bad==2)motion.original_call.release_previous=0;if(bad==3)motion.original_call.candidate_offset+=4;if(bad==4)raw[0x3b9]=7;if(bad==5)changed.bank=0;if(bad==6)changed.mode=0;if(bad==7)changed.selector=0;if(bad==8)scale^=1;if(bad==9)motion.sequence_time=motion.sequence_window;if(bad==10)--entry->resource.source.generation;if(bad==11)changed.actor=&entry->object.view;
   gh_effect_create_call denied={0};C(gh_effect_create_r202_hold_0014fb48(&denied,&changed,scale,&model)==GH_EFFECT_UNSUPPORTED&&!denied.active&&!memcmp(&before,&b->entry.init->random,sizeof(before)));raw[0x3b9]=flags;entry->resource.source.generation=generation;
  }motion=good;
  C(!gh_effect_create_r202_hold_0014fb48(&probe.call,&q,0x3f800000u,&model));
  gh_effect_create_bindings missing=probe.bindings;missing.model=NULL;
  {const gh_effect_status first=gh_game_effect_create_00306528(&probe.call,&missing);fprintf(stderr,"HOLD prefix e%u pc%X stage%u count%u row%u\n",first,probe.call.frontier,probe.call.stage,probe.call.count,probe.call.row);C(first==GH_EFFECT_UNSUPPORTED&&probe.call.frontier==0x303a30&&!memcmp(&before,&b->entry.init->random,sizeof(before)));}
  C(gh_game_effect_create_00306528(&probe.call,&missing)==GH_EFFECT_UNSUPPORTED&&probe.call.frontier==0x303a30&&!memcmp(&before,&b->entry.init->random,sizeof(before)));
  {const gh_effect_status made=gh_game_effect_create_00306528(&probe.call,&probe.bindings);fprintf(stderr,"HOLD create e%u pc%X stage%u count%u row%u\n",made,probe.call.frontier,probe.call.stage,probe.call.count,probe.call.row);if(made)for(unsigned i=0;i<6;i++){const uint8_t *v=probe.call.est.bytes+16+i*0x2f0;fprintf(stderr,"ROW%u flags%X/%X part%u child%u texture%u mode%X group%u\n",i,word(v),word(v+4),v[0xbe],v[0x133],v[0x12e],word(v+0x128),v[0x136]);}C(!made&&probe.call.complete&&probe.call.count==6);}
  gh_game_mt expected=before;for(unsigned row=0;row<6;row++)if(!probe.call.est.bytes[16+row*0x2f0+0x28e]){uint32_t value=0;C(!gh_game_mt_next_0030f348(&expected,&value));}C(!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  unsigned count=0;for(unsigned i=0;i<256;i++){gh_effect_emitter_view emitter={0};if(!gh_effect_create_emitter_at(effects,i,&emitter)){if(!(emitter.actor==&player.view&&emitter.model==&model&&gh_effect_player_attachment_emitter_is_bound(&emitter)))fprintf(stderr,"R202 hold emitter%u actor%d model%d init%u tag%X mode%X p1ec%u part%u ready%d native%d bound%d sourceKnown%u errsrc%d\n",i,emitter.actor==&player.view,emitter.model==&model,emitter.initialized,word(emitter.payload+0x18c),word(emitter.payload+0x110),emitter.payload[0x1ec],emitter.record.bytes[0xbe],model.parts_ready,model.native_identity==&model,model.bound,entry->resource.file_extent_known,gh_game_objects_validate_source(entry->resource.source.owner,&entry->resource.source,entry->resource.bytes,entry->resource.file_extent));C(emitter.actor==&player.view&&emitter.model==&model&&gh_effect_player_attachment_emitter_is_bound(&emitter));count++;}}C(count==6&&!gh_effect_create_bind_trail_pools(effects,b->entry.pools));
  /* Original attachments follow PL00 after its state leaves the hold; they
   * do not re-consult the current borrowed C1 for their retained ownership. */
  put(raw+0x2f4,0);C(!gh_actor_motion_bound_r202_pair(&motion));
  gh_effects_frame_globals globals={0};gh_display_state display={0};gh_game_scene_aux profile={0};uint32_t clock=0;C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&!gh_display_state_from_elf(&display,elf,elf_size)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
  gh_game_pl_camera camera={0};gh_game_camera*old_camera=b->entry.init->active_camera;C(!gh_game_camera_construct_pl_00139bc8(&camera,&b->entry.init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));b->entry.init->active_camera=camera.identity;
  const float target[3]={0,0,0},eye[3]={0,2,5};memcpy(camera.fields+0x200,target,12);memcpy(camera.fields+0x210,eye,12);const gh_camera_projection_display screen={&display.screen_width,&display.screen_height_bits,&display.pixel_aspect_bits,&display.initialized,GH_CAMERA_NATIVE_BINARY32_REFERENCE};C(!gh_game_camera_project_00138740(&camera,&screen,&pc));
  const gh_effects_frame_bindings update={.storage=probe.bindings.storage,.work=b->entry.work,.init=b->entry.init,.current_player=&player.view,.globals=&globals,.profile=&profile,.clock=r202_hold_clock,.clock_context=&clock,.atan_coeff=b->atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.actors=b->actors,.camera=&camera,.display=&display};
  gh_game_effects_frame fx={0};uint32_t serials[1024]={0};unsigned types=0,age=0;
  for(;age<40;age++){
   gh_effect_status advanced=gh_game_effects_frame_update_0030f228(&fx,&update);
   if(advanced){fprintf(stderr,"R202 hold FX lender%u age%u e%d pc%X type-slot%u factorypc%X\n",lender_index,age,advanced,fx.frontier,fx.esp_index,fx.esp_call.frontier);C(advanced==GH_EFFECT_UNSUPPORTED&&fx.frontier==0x2e64b0&&fx.esp_started&&fx.esp_call.allocated&&!fx.esp_call.complete);break;}
   for(unsigned i=0;i<1024;i++){gh_effect_esp_view child={0};if(!gh_effect_create_esp_at(effects,i,&child)){C(child.actor==&player.view&&gh_effect_player_attachment_esp_is_bound(effects,&child));types|=1u<<child.type;if(serials[i]!=child.serial){serials[i]=child.serial;if(!child.record.bytes[0x28e]){uint32_t value=0;C(!gh_game_mt_next_0030f348(&expected,&value));}}}}
   C(!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
  }
  fprintf(stderr,"R202 held first frontier age%u types%X\n",age,types);C(age==28&&types==((1u<<0)|(1u<<7)|(1u<<0x1a)));
  const uint64_t emhash=hash(emitters,0x26060),esphash=hash(esp,0x100180);const gh_game_mt blocked=b->entry.init->random;
  C(gh_game_effects_frame_update_0030f228(&fx,&update)==GH_EFFECT_UNSUPPORTED&&fx.frontier==0x2e64b0&&emhash==hash(emitters,0x26060)&&esphash==hash(esp,0x100180)&&!memcmp(&blocked,&b->entry.init->random,sizeof(blocked)));
  /* Explicit native abort of the unimplemented model Init, not a successful
   * resumed frame. Then original306200+freshcleanup ticks release actual FX. */
  C(!gh_effect_create_esp_abort_native(effects,fx.esp_call.slot,fx.esp_call.serial));
  unsigned found=0;{const gh_effect_status released=gh_game_effect_release_00306200(&probe.bindings.storage,&player.view,-1,2,&pc,&found);fprintf(stderr,"HOLD release e%u pc%X slot%u\n",released,pc,found);C(!released);}
  gh_game_effects_frame cleanup={0};int refs=1;for(unsigned tick=0;tick<5&&refs;tick++)C(!gh_game_effects_frame_update_0030f228(&cleanup,&update)&&!gh_effect_create_actor_has_live_refs(effects,&player.view,&refs));C(!refs);
  C(!gh_game_effects_release_250_00305778(effects,bank)&&!gh_effect_create_begin_native_shutdown(effects));b->entry.init->active_camera=old_camera;
  C(!gh_actor_model_release(&model)&&!gh_game_player_factory_release_prefix(&factory));free(effects);free(esp);free(emitters);
  fprintf(stderr,"PASS R203 PL00 lenderdep%X true1A84/A8:19 sixemitters/samecursor/12negatives/retainedownParts/realFX/nativeCleanup/strictModel04age%u\n",entry->request.dependency_kind,age);
 }
 b->entry.init->random=saved_mt;gh_game_objects_destroy(global);gh_game_objects_destroy(room_objects);free(pl);free(core);
}
#pragma clang diagnostic pop

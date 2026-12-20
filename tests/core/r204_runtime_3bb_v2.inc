#include "game_om3bb.h"
#include "game_om_frame.h"
static uint32_t r204_3bb_elf_word(const uint8_t *e,size_t n,uint32_t va)
{
 C(n>=52);const uint32_t ph=w(e+28),count=e[44]|(unsigned)e[45]<<8,step=e[42]|(unsigned)e[43]<<8;
 for(unsigned i=0;i<count;i++){
  const size_t at=ph+(size_t)i*step;C(at<=n&&n-at>=32);const uint8_t *p=e+at;
  if(w(p)==1&&va>=w(p+8)&&(uint64_t)va+4<=(uint64_t)w(p+8)+w(p+16)){
   const size_t off=w(p+4)+(size_t)(va-w(p+8));C(off<=n&&n-off>=4);return w(e+off);
  }
 }
 C(0);return 0;
}
typedef struct {gh_effect_create_bindings effects;gh_effect_release_bindings release;
 unsigned releases,creates,sounds;} r204_3bb_fire_probe;
static gh_actor_motion_status r204_3bb_release(void *raw,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 r204_3bb_fire_probe *s=raw;unsigned slot=0;++s->releases;
 return gh_game_effect_release_00306200(&s->release,actor,kind,mode,pc,&slot)?
   GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
static gh_object_step_status r204_3bb_create(void *raw,gh_effect_create_call *call,
 const gh_actor_model *model,uint32_t *pc)
{
 r204_3bb_fire_probe *s=raw;C(s->effects.model==model);++s->creates;
 gh_effect_status status=gh_game_effect_create_00306528(call,&s->effects);*pc=call->frontier;
 return status?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_OK;
}
static gh_actor_motion_status r204_3bb_unavailable_voice(void *raw,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *pc)
{
 r204_3bb_fire_probe *s=raw;++s->sounds;
 C(request->bank==2&&(request->program==0x15||request->program==0x16)&&request->model==s->effects.model&&
   request->actor->bytes==s->effects.model->root.bytes);
 *handle=0;*pc=0x2cbf78;return GH_ACTOR_MOTION_UNSUPPORTED;
}
static void test_r204_runtime_3bb_v2(context *shared,gh_player_factory_bindings fb,
 const gh_room_death_bindings *services,const gh_om_factory_bindings *source)
{
 C(r204_3bb_elf_word(shared->elf,shared->elf_size,0x3121b8)==(0x0c000000u|(0x3164d0u>>2))&&
   r204_3bb_elf_word(shared->elf,shared->elf_size,0x31651c)==(0x0c000000u|(0x1b8108u>>2)));
 size_t rn,on;uint8_t *room=load(fb.disc,"st2/r204.dat",&rn),*om=load(fb.disc,"om/ombb.dat",&on);
 gh_bundle bundle;gh_room_pools pools={0};
 C(!gh_bundle_open(room,rn,&bundle)&&!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,shared->heap));
 gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;
 C(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x3bb,om,on,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x3bb,om,on));
 C(!gh_game_enemy_reset_00290230(services->hitarea));
 gh_boot_work work={.room=0x204};uint8_t serial=0;
 gh_om_initializer_bindings ib=*source->initializer;ib.work=&work;
 gh_om_factory_bindings ob=*source;ob.work=&work;ob.pools=&pools;ob.room_objects=objects;
 ob.factory_serial=&serial;ob.initializer=&ib;
 gh_om_factory factory={0};gh_om_runtime_create create={0};gh_om_object *object=NULL;
 C(!gh_om_factory_bind(&factory,&ob,1));work.room=0x200;
 C(gh_om_factory_create_0030fa98(&factory,&create,0x3bb,0xffff,&object)==GH_PLACE_UNSUPPORTED&&
   !object&&!create.bound&&!factory.count&&!serial);work.room=0x204;
 C(!gh_om_factory_create_0030fa98(&factory,&create,0x3bb,0xffff,&object)&&object&&
   create.complete&&object->view.size==0x610&&object->view.original_vtable214==0x428b58&&
   object->registered&&object->stage==4&&serial==1&&!object->initialization);
 gh_om_object copy=*object;
 C(gh_om_factory_initialize_runtime_3bb(&factory,&copy)==GH_PLACE_ARGUMENT&&!copy.initialization);
 C(!gh_om_factory_initialize_runtime_3bb(&factory,object)&&object->initialization->stage==5&&
   object->initialization->model.ready&&!object->initialization->catapult_attack_created&&
   !object->initialization->hitarea_created&&services->hitarea->enemy_rate_receivers[0]==&object->view&&
   !services->hitarea->enemy_rate_receivers[1]);
 C(!gh_om_factory_initialize_runtime_3bb(&factory,object)&&!services->hitarea->enemy_rate_receivers[1]);
 uint8_t *raw=object->view.bytes;const uint32_t pos[]={0xc115eb85,0xc094cccd,0xc1eb0a3d};
 memcpy(raw+0x490,pos,12);memcpy(object->view.alias_f0,pos,12);
 gh_object_move_request q={.handle=object->handle,.actor=object->view,.original_entry=0x1b8228};
 gh_om_frame_state frame={0};uint32_t pc=0;const float rate=1;
 gh_om_frame_runtime runtime={.init=services->hitarea,.canonical_rate=&rate,.solids=services->player.solids};
 C(!gh_om_frame_bind_runtime(&frame,&runtime)&&
   !gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete&&
   !pc&&raw[0x2f6]==1&&(raw[0x434]&8)&&!memcmp(object->view.alias_f0,pos,12)&&
   ((gh_om3bb_state *)object->initialization)->motion.complete);
 C(!gh_om_frame_next_call(&frame)&&!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete);
 size_t cn;uint8_t *core=load(fb.disc,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));
 C(core&&esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&bundle));
 r204_3bb_fire_probe probe={.effects={.storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,
   .emitters=emit,.emitter_bytes=0x26060},.model=&object->initialization->model,.work=&work,
   .random=&services->hitarea->random},.release={.effects=effects,.esp=esp,.esp_bytes=0x100180,
   .emitters=emit,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects}};
 gh_om_frame_runtime control={.init=services->hitarea,.context=&probe,.release_effect=r204_3bb_release,
   .create_effect=r204_3bb_create,.break_sound=r204_3bb_unavailable_voice};
 gh_om3bb_fire_call fire={0};unsigned bomb=999;
 C(!gh_om3bb_ck_bomb_001b8718(&factory,object,&bomb)&&!bomb);
 gh_om_object borrowed=*object;
 C(gh_om3bb_set_fire_001b8480(&fire,&factory,&borrowed,&control,&pc)==GH_OBJSTEP_ARGUMENT&&
   !fire.bound&&!probe.releases&&!probe.creates&&!probe.sounds);
 const gh_game_mt before=services->hitarea->random;
 for(unsigned retry=0;retry<2;retry++){
  C(gh_om3bb_set_fire_001b8480(&fire,&factory,object,&control,&pc)==GH_OBJSTEP_CALLEE&&
    pc==0x2cbf78&&fire.stage==4&&!fire.complete&&fire.effect.complete&&fire.effect.count==6&&
    probe.releases==1&&probe.creates==1&&probe.sounds==retry+1&&!raw[0x600]&&!w(raw+0x608));
 }
 gh_effect_emitter_view proof;C(!gh_effect_create_emitter_at(effects,0,&proof));
 const uint64_t generation=object->resource.source.generation;
 for(unsigned bad=0;bad<5;bad++){
  gh_effect_emitter_view malformed=proof;
  if(bad==0)++malformed.serial;
  if(bad==1)malformed.actor=&borrowed.view;
  if(bad==2)object->registered=0;
  if(bad==3)++object->resource.source.generation;
  if(bad==4)object->resource.kind=0x3bd;
  C(!gh_effect_registered_object_emitter_is_bound(effects,&malformed));
  object->registered=1;if(bad==3)object->resource.source.generation=generation;object->resource.kind=0x3bb;
 }
 C(!gh_effect_create_bind_trail_pools(effects,&pools));
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};
 C(!gh_effects_frame_globals_from_elf(&globals,shared->elf,shared->elf_size)&&
   !gh_game_camera_envelope_from_elf(&envelope,shared->elf,shared->elf_size,&pc));
 const gh_esp_create_bindings children={.storage=probe.effects.storage,.random=&services->hitarea->random,
   .work=&work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=envelope.atan_coeff};
 for(unsigned i=0;i<6;i++){
  gh_effect_emitter_view source_view;gh_effect_esp_view particle;gh_esp_create_call child={0};
  C(!gh_effect_create_emitter_at(effects,i,&source_view)&&
    gh_effect_registered_object_emitter_is_bound(effects,&source_view));
  C(!gh_esp_create_begin_00300e30(&child,i,source_view.serial)&&
    !gh_game_esp_create_00300e30(&child,&children)&&child.complete&&child.allocated&&
    !gh_effect_create_esp_at(effects,child.slot,&particle)&&
    gh_effect_registered_object_esp_is_bound(effects,&particle)&&particle.type==(i==4?9:0));
 }
 uint32_t stop=0;
 C(!r204_3bb_release(&probe,&object->view,0,2,&stop)&&!stop&&
   !memcmp(&before,&services->hitarea->random,sizeof(before)));
 for(unsigned i=0;i<6;i++){
  gh_effect_emitter_view source_view;C(!gh_effect_create_emitter_at(effects,i,&source_view)&&
    (w(source_view.payload+0x114)&0x40000000u));
 }
 gh_om3bb_fire_call clear={0};
 const unsigned released=probe.releases,created=probe.creates,spoken=probe.sounds;
 for(unsigned retry=0;retry<2;retry++){
  C(gh_om3bb_clear_fire_001b8518(&clear,&factory,object,&control,&pc)==GH_OBJSTEP_CALLEE&&
    pc==0x2cbf78&&clear.stage==4&&!clear.complete&&clear.effect.complete&&clear.effect.count==2&&
    probe.releases==released+1&&probe.creates==created+1&&probe.sounds==spoken+retry+1&&!w(raw+0x608));
 }
 C(!r204_3bb_release(&probe,&object->view,0,2,&stop)&&!stop&&
   !memcmp(&before,&services->hitarea->random,sizeof(before)));
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(emit);free(esp);free(core);
 C(!gh_om_factory_release(&factory)&&!services->hitarea->enemy_rate_receivers[0]&&
   !services->hitarea->enemy_rate_receivers[1]&&!gh_game_room_pools_release(&pools));
 gh_game_objects_destroy(objects);free(om);free(room);
 puts("PASS verified factory3121B8->3164D0 real3BB610/428B58 Init1B81A8, original rate registration/SparkD, MOT400 firstMove1B8228 and factory abort");
}

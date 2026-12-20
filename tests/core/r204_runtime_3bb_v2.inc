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
 C(!gh_om_factory_release(&factory)&&!services->hitarea->enemy_rate_receivers[0]&&
   !services->hitarea->enemy_rate_receivers[1]&&!gh_game_room_pools_release(&pools));
 gh_game_objects_destroy(objects);free(om);free(room);
 puts("PASS verified factory3121B8->3164D0 real3BB610/428B58 Init1B81A8, original rate registration/SparkD, MOT400 firstMove1B8228 and factory abort");
}

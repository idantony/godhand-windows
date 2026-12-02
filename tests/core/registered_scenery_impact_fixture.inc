#include "game_om303.h"
#include "game_om_frame.h"
#include "game_enemy_damage.h"

/* Real OMS source, registered EMS receiver and native collision ledger. */
static uint8_t *verify_registered_scenery_impact(gh_disc *disc,const gh_bundle *room_bundle,
 const gh_room_state *room,gh_enemy_ems *owner,const gh_enemy_actor_bindings *b,
 const void *elf,size_t elf_bytes,const gh_effect_release_bindings *storage)
{
 uint32_t pc=0,handle=0;gh_game_title_player *actor=NULL;
 C(!gh_enemy_manager_get_00290868(b->entry.init,9,&actor)&&actor);
 C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle));gh_enemy_ems_live live;
 C(!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&gh_enemy_entry_model_is_registered(live.model));
 gh_enemy_actor *enemy=live.enemy202;uint8_t *a=actor->view.bytes;
 uint8_t *saved=malloc(actor->view.size);C(saved);memcpy(saved,a,actor->view.size);
 gh_game_title_player player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES];
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 put(raw+0x548,0x00640064);memcpy(player.view.alias_f0,actor->view.alias_f0,16);
 size_t om_bytes;uint8_t *om_data=load(disc,"om/om04.dat",&om_bytes);int added=0;
 C(!gh_game_objects_add_pinned_001fece0(b->entry.global_objects,0x304,om_data,om_bytes,&added)&&added&&
   !gh_game_objects_set_file_extent(b->entry.global_objects,0x304,om_data,om_bytes));
 gh_bundle_entry oms;C(!gh_bundle_find(room_bundle,"OMS",0,&oms));
 gh_om_scene_placements placements={0};int original=0;
 (void)gh_om_scene_bind_001c3cb8(&placements,&oms,&original);
 gh_om_placement_record record={0};unsigned found=0;
 for(unsigned i=0;i<placements.count;i++){C(!gh_om_scene_record_at(&placements,i,&record));if(record.type==0x304){found=1;break;}}
 C(found);
 gh_om_initializer_bindings initializer={.work=b->entry.work,.packet_heap=b->entry.packet_heap,
   .fog_rgb=b->entry.fog_rgb,.init=b->entry.init,.shapes=&b->shapes,.player=&player.view};
 uint8_t serial=0;gh_object_resource_bindings resources={0};
 gh_om_factory_bindings fb={.pools=b->entry.pools,.work=b->entry.work,.room_state=room,
   .objects=b->entry.global_objects,.room_objects=b->entry.room_objects,.factory_serial=&serial,
   .resources=&resources,.initializer=&initializer};gh_om_factory factory={0};
 C(!gh_om_factory_bind(&factory,&fb,1)&&!gh_om_factory_create_record(&factory,&record,&original)&&original&&factory.count==1);
 gh_om_object *object=&factory.objects[0];gh_om303_state *om=(gh_om303_state *)object->initialization;
 put(a+0x54c,0);put(a+0x250,word(a+0x250)&~0x8000u);
 C(om->sphere_created&&!gh_om303_set_position_001c3778(om,actor->view.alias_f0));
 C(!gh_hitarea_object_set_active_001fd668(&om->sphere_unit,1,&pc));
 static float receiver_matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
 memcpy(receiver_matrix,object->view.bytes+0x80,sizeof(receiver_matrix));int receiver_index;uint32_t center[3]={0};
 C(!gh_hitarea_add_sphere_001fdaf0(&enemy->hitareas.units[0],&b->shapes,(const uint8_t *)receiver_matrix,center,0x41200000,&receiver_index,&pc));
 C(!gh_hitarea_object_set_active_001fd668(&enemy->hitareas.units[0],1,&pc));
 C(!gh_collision_pairs_step_002b9d58(b->shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc));
 uint32_t pause[2];C(!gh_hitarea_pause_words_from_elf(elf,elf_bytes,pause));
 gh_hitarea_frame ledger={0};gh_hitarea_frame_bindings lb={.tables=b->actors,.boot_elf=elf,
   .boot_elf_size=elf_bytes,.current_player=&player.view,.player_pause_words=pause};
 put((uint8_t *)b->entry.work+0xac,0);put((uint8_t *)b->entry.work+0xb0,0);
 put(b->entry.init->object_pool+0xacd0,0); /* Caller advances beyond prior contact pause. */
 C(!gh_frame_counter_advance(b->entry.work));
 C(!gh_hitarea_frame_resume_bound_001fdfd8(b->entry.init,b->entry.work,1,GH_STATIC_BINARY32_REFERENCE,&ledger,&lb,&pc));
 gh_hitarea_object *take=&enemy->hitareas.units[0];const gh_title_player_view *source=NULL;
 C(!gh_hitarea_object_last_hit_actor(take,&source)&&source==&object->view&&
   word(take->bytes+0x44)==0x002e0000&&!word(take->bytes+0x4c)&&word(take->bytes+0x60)==3);
 put(a+0x2f4,0x1101);memcpy(a+0x3ac,&(uint16_t){0x9c0},2);put(a+0x16d4,0x08000000);
 const uint32_t old_manager=word(b->entry.init->enemies+0x514),old590=word((uint8_t *)b->entry.work+0x590);
 const uint8_t old_heat=b->entry.init->heat[0x10];
 put(b->entry.init->enemies+0x514,0);put((uint8_t *)b->entry.work+0x590,0);b->entry.init->heat[0x10]=0;
 size_t slot=0;while(slot<b->entry.pools->object_slots&&b->entry.pools->objects[slot].handle!=object->handle)slot++;
 C(slot<b->entry.pools->object_slots);const void *factory_owner=b->entry.pools->objects[slot].owner;
 gh_actor_model *identity=live.model->native_identity;
 for(unsigned bad=0;bad<9;bad++){
  if(bad==0)enemy->entry.published=0;
  if(bad==1)live.model->native_identity=NULL;
  if(bad==2)b->entry.pools->objects[slot].owner=NULL;
  if(bad==3)object->view.original_vtable214=0x423230;
  if(bad==4)put(take->bytes+0x4c,1);
  if(bad==5)put(take->bytes+0x40,0);
  if(bad==6)put(take->bytes+0x60,1);
  if(bad==7)put((uint8_t *)b->entry.work+0x590,0x800);
  if(bad==8)put(a+0x16d4,0x08008000);
  gh_game_mt rng=b->entry.init->random;gh_enemy202_hit_call call={.phase=9,.effect=0x2e};
  C(gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
    pc==(bad>=7?0x271d7cu:0x271cf8u)&&call.phase==9&&!memcmp(&rng,&b->entry.init->random,sizeof(rng)));
  enemy->entry.published=1;live.model->native_identity=identity;b->entry.pools->objects[slot].owner=factory_owner;
  object->view.original_vtable214=0x423338;put(take->bytes+0x4c,0);put(take->bytes+0x40,UINT32_MAX);
  put(take->bytes+0x60,3);put((uint8_t *)b->entry.work+0x590,0);put(a+0x16d4,0x08000000);
 }
 gh_game_mt expected=b->entry.init->random;uint32_t draw;
 for(unsigned i=0;i<3;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));
 const uint32_t hp=word(a+0x548);gh_enemy202_hit_call call={.phase=9,.effect=0x2e};
 C(!gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&!pc&&call.phase==10&&
   call.impact.bank==0x58&&call.impact.index==0x12&&call.impact.scale==1&&call.impact.mode==-1&&
   word(a+0x548)==hp&&!memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 gh_enemy202_hit_call completed=call;
 C(!gh_enemy202_impact_00271810(&call,enemy,&player.view,&pc)&&!memcmp(&completed,&call,sizeof(call))&&
   !memcmp(&expected,&b->entry.init->random,sizeof(expected)));
 gh_effect_create_call create={0};uint32_t xyz[3];memcpy(xyz,call.impact.position,12);
 C(!gh_effect_create_enemy_amplified_impact_begin_00306838(&create,xyz));
 gh_effect_create_bindings eb={.storage=*storage,.work=b->entry.work,.random=&b->entry.init->random,.atan_coeff=b->atan_coeff};
 C(!gh_game_effect_create_00306528(&create,&eb)&&create.complete);
 const uint32_t effect_serial=create.serial;gh_game_mt after=b->entry.init->random;
 C(!gh_game_effect_create_00306528(&create,&eb)&&create.serial==effect_serial&&!memcmp(&after,&b->entry.init->random,sizeof(after)));
 printf("PASS registered R101 stamp9 real OM304 Give2E/0 amplified impact58:12: three placement draws, actual effect serial%u, negatives and idempotent retries\n",effect_serial);
 C(!gh_hitarea_forget_actor_native(b->entry.init,&object->view));C(!gh_om_factory_release(&factory));
 C(!gh_hitarea_forget_actor_native(b->entry.init,&player.view));
 memcpy(a,saved,actor->view.size);free(saved);put(b->entry.init->enemies+0x514,old_manager);
 put((uint8_t *)b->entry.work+0x590,old590);b->entry.init->heat[0x10]=old_heat;
 return om_data;
}

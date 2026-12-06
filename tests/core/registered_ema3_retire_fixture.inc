/* Real authored R101 EMA3 factory owners, retired while still alive as scene
 * exit requires. No sound/effect success is substituted for an unknown call. */
#include "game_enemy_2a2_final.h"
#include "game_object_live_trans.h"
static gh_object_step_status ema3_retire_resolve(void *context,uint32_t handle,
 gh_title_player_view *view,uint32_t *pc)
{
 gh_enemy_ems_live live={0};
 if(gh_enemy_ems_live_at(context,handle,&live)||!live.actor){*pc=0x312708;return GH_OBJSTEP_UNSUPPORTED;}
 *view=live.actor->view;*pc=0;return GH_OBJSTEP_OK;
}
static void registered_ema3_retire_fixture(gh_disc *disc,const gh_enemy_ems_bindings *base,
 gh_room_state *room,const uint8_t *elf,size_t elf_bytes,const gh_enemy_retire_bindings *retire)
{
 size_t bytes=0;uint8_t *data=load(disc,"em/ema3.dat",&bytes);C(data);
 gh_stage_slots slots={0};gh_game_objects *objects=NULL;int added=0;
 C(!gh_game_objects_create(&slots,1,&objects)&&!gh_stage_slots_reset(&slots,NULL)&&
   !gh_game_objects_add_pinned_001fece0(objects,0x2a3,data,bytes,&added)&&added&&
   !gh_game_objects_set_file_extent(objects,0x2a3,data,bytes));
 gh_enemy2a2_node_names names={0};C(!gh_enemy2a2_node_names_from_elf(&names,elf,elf_bytes));
 gh_enemy_ems_bindings bindings=*base;bindings.names_2a2=&names;
 bindings.actor.entry.room_objects=objects;
 gh_boot_work *work=bindings.actor.entry.work;
 const uint32_t flags=word((uint8_t *)work+0x5e4);
 const gh_game_mt random=bindings.actor.entry.init->random;
 put((uint8_t *)work+0x5e4,flags|0x20000000u);
 gh_em_resource_prefix prefix={.stage=5,.prefix_complete=1,.page=room->active,
   .spawn_cursor=room->active[8]};
 gh_enemy_ems *owner=NULL;uint32_t pc=0;int detail=0;
 C(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,room,&bindings,&pc,&detail)&&owner);
 uint32_t prior_handle=0;
 for(unsigned stamp=16;stamp<=17;++stamp){
  unsigned physical=0;
  while(physical<room->active[8]&&room->active[12+physical*24+0x13]!=stamp)++physical;
  C(physical<room->active[8]);uint8_t *row=room->active+12+physical*24;
  const uint8_t enabled=row[11];row[11]&=0x7f;
  gh_enemy_ems_set_call set={0};gh_game_title_player *actor=NULL;
  const gh_scene_placement_status made=gh_enemy_ems_set_002952d0(owner,&set,(int)stamp,&actor,&pc);
  row[11]=enabled;
  if(made)fprintf(stderr,"EMA3 factory%u status%u pc%X stage%u\n",stamp,made,pc,set.stage);
  C(!made&&actor);
  uint32_t handle=0;gh_enemy_ems_live live={0};
  C(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
    !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy2a2&&live.model&&
    gh_enemy_ems_ema3_retirement_owner(owner,handle)&&
    word(actor->view.bytes+0x564)==0x2a7&&word(actor->view.bytes+0x214)==0x448ca0);
  if(prior_handle)C(handle!=prior_handle&&!gh_enemy_ems_ema3_retirement_owner(owner,prior_handle));
  const uint16_t hp=(uint16_t)(actor->view.bytes[0x54a]|(unsigned)actor->view.bytes[0x54b]<<8);
  C(hp>0);
  gh_enemy2a2_init *source=&live.enemy2a2->prefix;
  const gh_object_view resource=source->resource;
  const gh_model_view script=live.model->script;
  const gh_game_mt before=bindings.actor.entry.init->random;
  for(unsigned bad=0;bad<5;++bad){
   if(bad==0)live.model->native_identity=NULL;
   if(bad==1)++source->resource.source.generation;
   if(bad==2)source->resource.file_extent=0;
   if(bad==3)++live.model->script.bytes;
   if(bad==4)put(actor->view.bytes+0x564,0x2a2);
   gh_enemy_death_mark mark={0};
   C(!gh_enemy_ems_ema3_retirement_owner(owner,handle)&&
     gh_enemy_death_mark_00312708(&mark,owner,handle,retire->voices,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
     pc==0x312748&&!mark.stage&&!(word(actor->view.bytes+0x250)&0x80000000u));
   live.model->native_identity=live.model;source->resource=resource;live.model->script=script;
   put(actor->view.bytes+0x564,0x2a7);
  }
  gh_enemy_death_mark mark={0};
  C(!gh_enemy_death_mark_00312708(&mark,owner,handle,retire->voices,&pc)&&
    (word(actor->view.bytes+0x250)&0x80000002u)==0x80000002u);
  gh_enemy_manager_remove remove={0};int removed=0;
  C(!gh_enemy_ems_remove_00290770(owner,&remove,handle,retire->voices,&removed,&pc)&&removed&&
    gh_enemy_ems_ema3_retirement_owner(owner,handle));
  gh_game_object_step trans={.live_bound=1,.live_objects={.resolve=ema3_retire_resolve,
    .context=owner,.elf=elf,.elf_bytes=elf_bytes}};
  int erased=0;
  C(!gh_object_live_trans_one_0030f650(&trans,bindings.actor.entry.pools,work,handle,&erased,&pc)&&!erased&&
    !gh_object_live_trans_one_0030f650(&trans,bindings.actor.entry.pools,work,handle,&erased,&pc)&&!erased&&
    (word(actor->view.bytes+0x250)&0xe0000000u)==0xe0000000u);
  gh_enemy_full_retirement call={0};
  const gh_actor_motion_status retired=gh_enemy_ems_retire_0030f8b0(owner,&call,handle,retire,&pc);
  const int still_owned=gh_enemy_ems_ema3_retirement_owner(owner,handle);
  const gh_scene_placement_status lookup=gh_enemy_ems_live_at(owner,handle,&live);
  const int unchanged=!memcmp(&before,&bindings.actor.entry.init->random,sizeof(before));
  fprintf(stderr,"EMA3 retire%u status%u pc%X stage%u dtor%u owner%d lookup%u MTsame%d\n",
    stamp,retired,pc,call.stage,call.destructor.stage,still_owned,lookup,unchanged);
  C(!retired&&call.stage==7&&!still_owned&&!lookup&&!live.actor&&!live.model&&unchanged);
  prior_handle=handle;
  printf("PASS actual EMA3 stamp%u dep2A7 livingHP%u full mark/unlink/284A90/base/resource retirement; five typed-source rejects,0MT\n",stamp,hp);
 }
 C(!gh_enemy_ems_release_native(&owner,&pc));gh_game_objects_destroy(objects);free(data);
 put((uint8_t *)work+0x5e4,flags);bindings.actor.entry.init->random=random;
}

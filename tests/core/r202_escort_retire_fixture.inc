typedef struct {r206_ems_retire_context core;gh_enemy_actor *enemy;unsigned retained;} r202_ed_retire_probe;
static gh_object_step_status r202_ed_retire_invoke(void *opaque,const gh_object_trans_request *request,const gh_boot_work *work,uint32_t *pc)
{
 r202_ed_retire_probe *probe=opaque;gh_game_effects *effects=probe->core.bindings.effects;
 gh_title_player_view *actor=&probe->enemy->entry.object.view;uint8_t *raw=actor->bytes;int borrowed=0;
 C(request->actor.bytes==raw&&!probe->enemy->entry.published&&word(raw+0x2f4)==0x40202u&&!gh_effect_create_actor_has_live_refs(effects,actor,&borrowed)&&borrowed);
 const uint32_t state=word(raw+0x2f4),health=word(raw+0x548),power=word(raw+0x17b4),saved=word(raw+0x17ac);const uint8_t stamp=raw[0x640];
 for(unsigned bad=0;bad<5;bad++){
  if(!bad)put(raw+0x2f4,0x10002);if(bad==1)put(raw+0x548,health|0x10000u);if(bad==2)put(raw+0x17b4,4);if(bad==3)put(raw+0x17ac,0);if(bad==4)raw[0x640]=3;
  C(!gh_effect_create_prepare_actor_retirement(effects,actor)&&!gh_effect_create_actor_has_live_refs(effects,actor,&borrowed)&&borrowed);
  put(raw+0x2f4,state);put(raw+0x548,health);put(raw+0x17b4,power);put(raw+0x17ac,saved);raw[0x640]=stamp;
 }
 gh_title_player_view copy=*actor;C(!gh_effect_create_prepare_actor_retirement(effects,&copy)&&!gh_effect_create_actor_has_live_refs(effects,actor,&borrowed)&&borrowed);
 unsigned count=0,slots[64];uint32_t serials[64],targets120[64];uint8_t before[64][0x400];
 for(unsigned i=0;i<1024;i++){gh_effect_esp_view v={0};if(gh_effect_create_esp_at(effects,i,&v)||v.actor!=actor)continue;
  C(count<64&&v.type==0x1a&&v.selector==actor&&v.parent_emitter==-1&&v.previous==-1&&v.next==-1&&!v.parent_serial&&word(v.payload+0x23a)==0x20058u&&!v.retired_actor.valid);
  slots[count]=i;serials[count]=v.serial;targets120[count]=word(v.payload+0x120);memcpy(before[count],v.payload,0x400);put(v.payload+0x120,1);count++;
 }C(count);
 C(!gh_effect_create_prepare_actor_retirement(effects,actor)&&!gh_effect_create_actor_has_live_refs(effects,actor,&borrowed)&&borrowed);
 for(unsigned i=0;i<count;i++){gh_effect_esp_view v={0};C(!gh_effect_create_esp_at(effects,slots[i],&v)&&v.actor==actor&&!v.retired_actor.valid);put(v.payload+0x120,targets120[i]);}
 /* Registry publication is gone: retain the captured source generation,
  * independently of a later current descriptor and the former emitter. */
 const uint64_t epoch=probe->enemy->entry.resource.source.generation;probe->enemy->entry.resource.source.generation++;
 C(!gh_effect_create_prepare_actor_retirement(effects,actor));probe->enemy->entry.resource.source.generation=epoch;
 C(!gh_effect_create_actor_has_live_refs(effects,actor,&borrowed));if(borrowed)fprintf(stderr,"ED retain flags%X state%X spawn%X dep%X stamp%u hp%u ledger%u/%u vt%X size%zu\n",word(raw+0x250),word(raw+0x2f4),word(raw+0x1644),word(raw+0x564),stamp,r202_opening_half(raw+0x54a),word(raw+0x17ac),word(raw+0x17b4),actor->original_vtable214,actor->size);C(!borrowed);float tint;memcpy(&tint,raw+0x24c,4);
 for(unsigned i=0;i<count;i++){gh_effect_esp_view v={0};C(!gh_effect_create_esp_at(effects,slots[i],&v)&&v.serial==serials[i]&&!v.actor&&!v.selector&&v.retired_actor.valid&&
  v.retired_actor.flags==word(raw+0x250)&&v.retired_actor.tint_alpha==tint&&v.retired_actor.opacity[0]==raw[0x2b6]&&v.retired_actor.opacity[1]==raw[0x2b7]&&v.retired_actor.opacity[2]==raw[0x2bc]&&!memcmp(before[i],v.payload,0x400));}
 probe->retained=count;return r206_ems_destroy(&probe->core,request,work,pc);
}
static void verify_r202_escort_retire(gh_enemy_actor *enemy,const gh_enemy_actor_bindings *b,const void *elf,size_t elf_size,const gh_effects_frame_bindings *update)
{
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,b->actors,b->entry.room_heap));
 const uint32_t handle=enemy->entry.handle;r202_ed_retire_probe probe={.core={.owner=r202_ed_owner,.bindings={.effects=b->spawn_effect->storage.effects,.dynamic=&dynamic,.release_effect=r202_melee_next_release,.effect_context=&r202_next_release_storage}},.enemy=enemy};
 gh_game_object_step trans={0};uint32_t pc=0;C(!gh_game_object_step_construct_002c53a8(&trans,b->entry.init));
 const gh_object_move_bindings resolver={r206_ems_resolve,r206_ems_unused_move,&probe,elf,elf_size};const gh_object_trans_bindings destroy={.invoke=r202_ed_retire_invoke,.context=&probe,.erase=r206_ems_erase};
 C(!gh_game_object_step_bind_live(&trans,&resolver)&&!gh_game_object_step_bind_trans(&trans,&destroy));int erased=0;unsigned age=0;
 for(;!erased&&age<4;age++){gh_object_step_status status=gh_object_live_trans_one_0030f650(&trans,b->entry.pools,b->entry.work,handle,&erased,&pc);if(status)fprintf(stderr,"ED retire age%u e%u pc%X stage%u\n",age,status,pc,probe.core.call.stage);C(!status);}
 C(erased&&probe.retained&&probe.core.invokes==1&&probe.core.erases==1&&probe.core.call.stage==7&&!gh_scene_dynamic_release(&dynamic));
 for(unsigned i=0;i<120;i++){gh_game_effects_frame fx={0};gh_effect_status status=gh_game_effects_frame_update_0030f228(&fx,update);if(status)fprintf(stderr,"ED retired FX age%u e%u pc%X\n",i,status,fx.frontier);C(!status);}
 fprintf(stderr,"PASS R202205 physicalmode3/6negative-gates+target-corruption/retain%u ESP1A display+unchanged payload/120FXframes after backing freed\n",probe.retained);
}

#include "game_effects_frame.h"
#include "game_camera_envelope.h"
static uint32_t r801_fx_clock(void *context){uint32_t *clock=context;return ++*clock;}
static void check_r801_entry_fx(gh_game_effects *effects,gh_effect_release_bindings storage,
 gh_actor_model *model,gh_game_init_state *init,gh_boot_work *work,const uint8_t *elf,size_t elf_size,unsigned slot)
{
 gh_effect_emitter_view view;C(!gh_effect_create_emitter_at(effects,slot,&view)&&gh_effect_em6a_entry_emitter_is_bound(&view));
 const gh_game_mt random=init->random;gh_enemy_entry *entry=(gh_enemy_entry*)model->enemy_entry;
 uint8_t *row=(uint8_t*)view.record.bytes;const uint8_t flags=row[0x12e];
 for(unsigned bad=0;bad<12;bad++){
  gh_effect_emitter_view changed=view;gh_title_player_view clone=*view.actor;gh_actor_model *identity=model->native_identity;
  const uint64_t generation=entry->resource.source.generation;const uint16_t room=work->room;
  if(!bad)changed.creator_identity++;if(bad==1)changed.serial++;if(bad==2)changed.actor=&clone;
  if(bad==3)changed.selector=NULL;if(bad==4)changed.part=model->parts+1;if(bad==5)changed.record.size--;
  if(bad==6)changed.payload++;if(bad==7)entry->resource.source.generation++;
  if(bad==8)model->native_identity=NULL;if(bad==9)row[0x12e]^=1;if(bad==10)work->room=0x800;
  if(bad==11)changed.model=NULL;
  C(!gh_effect_em6a_entry_emitter_is_bound(&changed)&&!memcmp(&random,&init->random,sizeof(random)));
  entry->resource.source.generation=generation;model->native_identity=identity;row[0x12e]=flags;work->room=room;
 }
 gh_effects_frame_globals globals={0};gh_camera_envelope camera={0};uint32_t pc=0,clock=0;
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&!gh_game_camera_envelope_from_elf(&camera,elf,elf_size,&pc));
 gh_game_scene_aux profile={0};gh_game_effects_frame frame={0};
 gh_effects_frame_bindings b={.storage=storage,.work=work,.init=init,.globals=&globals,
  .profile=&profile,.clock=r801_fx_clock,.clock_context=&clock,.atan_coeff=camera.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
 const uint32_t work_flags=late_word((uint8_t*)work+0x5d8);late_put((uint8_t*)work+0x5d8,work_flags&~0x10000000u);
 fprintf(stderr,"R801 birth flags%X time%X delay%X duration%X masks%X recordtiming%X copies%u kind%u seedmode%u\n",late_word(view.payload+0x114),late_word(view.payload+0x180),late_word(view.payload+0x186),late_word(view.payload+0x188),late_word(storage.emitters+0x26000),late_word(row+0xc0),row[0x28e],row[0x133],row[0x2a1]);
 gh_effect_status result=GH_EFFECT_OK;unsigned frames=0;
 do{result=gh_game_effects_frame_update_0030f228(&frame,&b);frames++;}while(!result&&frames<8);
 fprintf(stderr,"R801 C2:C frame result%d pc%X stage%u emitter%u espstage%u slot%u\n",result,frame.frontier,frame.stage,frame.emitter_stage,frame.esp_call.stage,frame.esp_call.slot);
 C(result==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2f1d58&&frame.emitter_stage>=4&&frame.esp_started);
 gh_game_mt expected=random;uint32_t seed;C(!row[0x28e]&&!gh_game_mt_next_0030f348(&expected,&seed)&&
  !memcmp(&expected,&init->random,sizeof(expected))&&late_word(view.payload+0x220)==seed);
 const gh_game_mt paused=init->random;uint8_t prefix[0x260];memcpy(prefix,view.payload,sizeof(prefix));
 for(unsigned i=0;i<2;i++)C(gh_game_effects_frame_update_0030f228(&frame,&b)==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2f1d58&&
  !memcmp(&paused,&init->random,sizeof(paused))&&!memcmp(prefix,view.payload,sizeof(prefix)));
 gh_effect_esp_view child;C(!gh_effect_create_esp_at(effects,frame.esp_call.slot,&child)&&!child.initialized&&
  child.type==0x14&&gh_effect_em6a_entry_esp_is_bound(effects,&child));
 for(unsigned bad=0;bad<8;bad++){
  gh_effect_esp_view changed=child;gh_title_player_view clone=*child.actor;const uint64_t generation=entry->resource.source.generation;
  if(!bad)changed.serial++;if(bad==1)changed.creator_identity++;if(bad==2)changed.actor=&clone;
  if(bad==3)changed.selector=NULL;if(bad==4)changed.type=4;if(bad==5)changed.light_part=NULL;
  if(bad==6)entry->resource.source.generation++;if(bad==7)changed.payload++;
  C(!gh_effect_em6a_entry_esp_is_bound(effects,&changed)&&!memcmp(&paused,&init->random,sizeof(paused)));
  entry->resource.source.generation=generation;
 }
 /* EV33 drops the published slot before the room pool releases the model. */
 C(entry->published&&init->enemy_actors[entry->slot]==&entry->object);
 const uint32_t actor_flags=late_word(model->root.bytes+0x250);
 entry->published=0;
 init->enemy_actors[entry->slot]=NULL;
 C(!gh_effect_em6a_entry_emitter_is_bound(&view));
 late_put(model->root.bytes+0x250,actor_flags|0x80000002u);
 C(gh_effect_em6a_entry_emitter_is_bound(&view)&&gh_effect_em6a_entry_esp_is_bound(effects,&child));
 entry->resource.source.generation++;
 C(!gh_effect_em6a_entry_emitter_is_bound(&view)&&!gh_effect_em6a_entry_esp_is_bound(effects,&child));
 entry->resource.source.generation--;
 late_put(model->root.bytes+0x250,actor_flags);
 init->enemy_actors[entry->slot]=&entry->object;
 entry->published=1;
 C(!gh_effect_create_esp_abort_partial(effects,frame.esp_call.slot,frame.esp_call.serial));
 C(gh_effect_create_esp_at(effects,frame.esp_call.slot,&child)!=GH_EFFECT_OK);
 late_put((uint8_t*)work+0x5d8,work_flags);
 puts("PASS R801 actualC2:C birth part0: 12emitter/8ESP refusals, exact1MTchild; native emitter/node and ESP14 allocation; exact missing2F1D58 provider pause/retry and partialabort (not complete model lifetime)");
}

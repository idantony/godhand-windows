#include "game_esp14.h"
typedef struct {gh_esp14_bindings b;gh_esp14_instance instance;} a9_model_fixture;
static gh_effect_status a9_model_initialize(void *ctx,const gh_effect_esp_view *v,unsigned index,uint32_t scale,int *found,uint32_t *pc){a9_model_fixture *f=ctx;return gh_esp04_initialize_002e64b0(&f->instance,&f->b,v,index,scale,found,pc);}
static uint32_t a9_clock(void *ctx){return ++*(uint32_t*)ctx;}
static unsigned a9_emitters(gh_game_effects *e){unsigned n=0;for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(!gh_effect_create_emitter_at(e,i,&v))n++;}return n;}
static unsigned a9_esps(gh_game_effects *e){unsigned n=0;for(unsigned i=0;i<1024;i++){gh_effect_esp_view v;if(!gh_effect_create_esp_at(e,i,&v))n++;}return n;}
static void a9_fx_step(gh_game_effects *effects,gh_effect_release_bindings storage,gh_game_init_state *init,gh_boot_work *work,const uint8_t *elf,size_t elf_bytes,const gh_title_player_view *player,gh_actor_model *owner,gh_game_scene_tables *actors,int retire)
{
 gh_effects_frame_globals globals={0};C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_bytes));uint32_t clock=0,pc=0;unsigned next=0;
 gh_game_scene_aux profile={0};gh_game_effects_frame frame={0};gh_camera_envelope camera={0};C(!gh_game_camera_envelope_from_elf(&camera,elf,elf_bytes,&pc));
 gh_effects_frame_bindings b={.storage=storage,.work=work,.init=init,.current_player=player,.globals=&globals,.profile=&profile,.clock=a9_clock,.clock_context=&clock,.atan_coeff=camera.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
 const uint32_t flags_e4=late_word((uint8_t*)work+0x5e4);late_put((uint8_t*)work+0x5e4,(flags_e4|0x20000000u)&~0x04000000u);
 const uint32_t flags=late_word((uint8_t*)work+0x5d8);late_put((uint8_t*)work+0x5d8,flags&~0x10000000u);
 if(retire)C(!gh_game_effect_sweep_003062a8(&storage,&next,0,0xc2,0,&pc));
 gh_effect_status result=GH_EFFECT_OK;unsigned frame_no=0,born15=0;
 for(;frame_no<40;frame_no++){
  result=gh_game_effects_frame_update_0030f228(&frame,&b);
  if(result){gh_effect_emitter_view debug={0};gh_effect_create_emitter_at(effects,frame.emitter_index,&debug);fprintf(stderr,"DBG creator%p cert%d tag%X scale%X mode%X part%d type%u override%d\n",(void*)debug.creator,gh_effect_em6a_entry_emitter_is_bound(&debug),late_word(debug.payload+0x18c),late_word(debug.payload+0x1e0),late_word(debug.payload+0x110),(int)(int8_t)debug.record.bytes[0xbe],debug.record.bytes[0x133],(int)(int8_t)debug.payload[0x1ec]);fprintf(stderr,"A9 FX frame%u status%u pc%X stage%u emitter%u child%u slot%u live%u/%u\n",frame_no,result,frame.frontier,frame.stage,frame.emitter_stage,frame.esp_call.stage,frame.esp_call.slot,a9_emitters(effects),a9_esps(effects));break;}
  for(unsigned j=0;j<1024;j++){gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,j,&v))continue;C(!retire&&v.type==0x15&&v.initialized&&gh_effect_em6a_entry_esp_is_bound(effects,&v));unsigned copies=gh_effect_esp_type15_copies(effects,&v);C(copies==7||copies==13||copies==21);born15++;}
  if(retire&&!a9_emitters(effects)&&!a9_esps(effects))break;
 }
 if(retire)C(!result&&!a9_emitters(effects)&&!a9_esps(effects));
 else{
  for(unsigned j=0;j<1024;j++){gh_effect_esp_view child;if(gh_effect_create_esp_at(effects,j,&child)||child.type!=0x15)continue;fprintf(stderr,"A9 ESP15 slot%u init%u copies%u bound%d\n",j,child.initialized,gh_effect_esp_type15_copies(effects,&child),gh_effect_em6a_entry_esp_is_bound(effects,&child));C(child.initialized&&gh_effect_em6a_entry_esp_is_bound(effects,&child));unsigned copies=gh_effect_esp_type15_copies(effects,&child);C(copies==7||copies==13||copies==21);born15++;}
  C(result==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2e64b0&&born15);
  const gh_game_mt mt=init->random;for(unsigned retry=0;retry<2;retry++)C(gh_game_effects_frame_update_0030f228(&frame,&b)==result&&frame.frontier==0x2e64b0&&!memcmp(&mt,&init->random,sizeof(mt)));
  gh_effect_esp_view v;C(!gh_effect_create_esp_at(effects,frame.esp_call.slot,&v)&&v.type==4&&!v.initialized&&gh_effect_em6a_entry_esp_is_bound(effects,&v));
  C(!gh_effect_create_esp_abort_partial(effects,frame.esp_call.slot,frame.esp_call.serial));
  /* Direct original virtual Init/Move components for every actual ESP15 row.
   * The full scheduler remains paused at the genuine ESP04 provider. */
  unsigned masks=0,direct=0;
  gh_esp_create_bindings create_b={.storage=storage,.random=&init->random,.work=work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=camera.atan_coeff};
  gh_esp_update_bindings update_b={.storage=storage,.random=&init->random,.work=work,.policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=camera.atan_coeff};
  for(unsigned j=0;j<256;j++){gh_effect_emitter_view emitter;if(gh_effect_create_emitter_at(effects,j,&emitter)||emitter.record.bytes[0x133]!=0x15)continue;
   gh_esp_create_call create={0};C(!gh_esp_create_begin_00300e30(&create,j,emitter.serial));gh_effect_status st=gh_game_esp_create_00300e30(&create,&create_b);if(st)fprintf(stderr,"ESP15 direct init%d pc%X row%u\n",st,create.frontier,j);C(!st&&create.complete);
   gh_effect_esp_view child;C(!gh_effect_create_esp_at(effects,create.slot,&child)&&child.initialized&&gh_effect_em6a_entry_esp_is_bound(effects,&child));const unsigned copies=gh_effect_esp_type15_copies(effects,&child);masks|=copies==7?1u:copies==13?2u:copies==21?4u:0u;
   for(unsigned tick=0;tick<4;tick++){gh_esp_update_call update={0};C(!gh_game_esp_update_002fbed0(&update,&update_b,create.slot,create.serial)&&update.complete);}
   C(!gh_effect_create_esp_abort_native(effects,create.slot,create.serial));direct++;
  }
  C(direct==6&&masks==7);
  unsigned models=0;create_b.actors=actors;
  for(unsigned j=0;j<256;j++){gh_effect_emitter_view emitter;if(gh_effect_create_emitter_at(effects,j,&emitter)||emitter.record.bytes[0x133]!=4)continue;
   a9_model_fixture model={.b={.model={.pools=owner->pools,.work=work,.factory_serial=owner->enemy_entry->b.factory_serial,.packet_heap=owner->packet_heap,.fog_rgb=owner->borrowed_fog_rgb,.policy=GH_STATIC_BINARY32_REFERENCE,.canonical_rate=&work->canonical_rate574},.effects=effects,.atan_coeff=camera.atan_coeff}};
   const gh_esp14_provider provider={.context=&model,.initialize=a9_model_initialize};create_b.model_effect=&provider;
   gh_esp_create_call create={0};C(!gh_esp_create_begin_00300e30(&create,j,emitter.serial));gh_effect_status st=gh_game_esp_create_00300e30(&create,&create_b);if(st)fprintf(stderr,"A9 actual04 Init status%u pc%X stage%u modelstage%u childstage%u row%u\n",st,create.frontier,create.stage,model.instance.stage,model.instance.child.model.stage,j);C(!st&&create.complete&&model.instance.complete&&model.instance.child.model.parts_ready);
   gh_effect_esp_view child;C(!gh_effect_create_esp_at(effects,create.slot,&child)&&child.initialized&&child.type==4&&gh_effect_em6a_entry_esp_is_bound(effects,&child));
   C(late_word(child.payload+0x2d4)==2&&late_word(child.payload+0x2d8)==3&&late_word(child.payload+0x2e8)==0x41a00000u);
   for(unsigned tick=0;tick<4;tick++){gh_esp_update_call update={0};C(!gh_esp14_model_move_002b8850(&model.instance.child,work,GH_STATIC_BINARY32_REFERENCE,&pc));st=gh_game_esp_update_002fbed0(&update,&update_b,create.slot,create.serial);if(st)fprintf(stderr,"A9 actual04 base status%u pc%X\n",st,update.frontier);C(!st&&update.complete);st=gh_esp04_move_after_base_002e6868(&model.instance,&model.b,&child,1,&pc);if(st)fprintf(stderr,"A9 actual04 Move status%u pc%X row%u tick%u\n",st,pc,j,tick);C(!st);C(!gh_esp14_trans_002f2758(&model.instance,&child,&pc));}
   C(!gh_esp14_model_dispose(&model.instance.child)&&!gh_effect_create_esp_abort_native(effects,create.slot,create.serial));models++;
  }
  C(models==4);puts("PASS A9 four actualESP04 EFM5 model Init +4nativeModel/ESP/ballisticmode3Moves+Trans+realcancel");
  fprintf(stderr,"PASS A9 actual10 emitters/native scheduler15frames/ESP15 Init7+13; six actualESP15 direct Init/copies7,13,21/fourMoves; originalESP04 model provider2E64B0 stable\n");
 }
 late_put((uint8_t*)work+0x5d8,flags);late_put((uint8_t*)work+0x5e4,flags_e4);
}

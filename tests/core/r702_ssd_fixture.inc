#include "game_camera.h"
static void check_r702_ssd(gh_disc*d,const uint8_t *elf,size_t en)
{
 size_t rn,cn;uint8_t *raw=load(d,"st7/r702.dat",&rn),*core=load(d,"etc/core.dat",&cn);gh_bundle room;C(!gh_bundle_open(raw,rn,&room));
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room));
 gh_game_init_state *init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);
 gh_boot_work work={.room=0x702};work.canonical_rate574=1;uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t frontier=0;
 C(!gh_effects_frame_globals_from_elf(&globals,elf,en)&&!gh_game_camera_envelope_from_elf(&envelope,elf,en,&frontier));globals.factor_741dc0=0x3f800000;
 gh_game_scene_aux profile={0};uint32_t clock=0;gh_game_effects_frame frame={0};
 gh_effects_frame_bindings b={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.init=init,.current_player=&player,.globals=&globals,.profile=&profile,.clock=clock_word,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera};
 const gh_game_mt random_before=init->random;C(!gh_game_effects_frame_update_0030f228(&frame,&b)&&!frame.stage);
 gh_effect_emitter_view source;C(!gh_effect_create_emitter_at(effects,1,&source)&&source.record.bytes[0x133]==0x16&&w(source.payload+0x18c)==3&&w(source.payload+0x110)==0x2200&&!source.actor&&!source.selector&&gh_effect_ambient_row_is_bound(effects,0,source.record));
 gh_game_mt expected=random_before;for(unsigned slot=0;slot<2;slot++){gh_effect_emitter_view v;uint32_t draw;C(!gh_effect_create_emitter_at(effects,slot,&v));if(!v.record.bytes[0x28e])C(!gh_game_mt_next_0030f348(&expected,&draw));}
 C(!memcmp(&expected,&init->random,sizeof(expected)));
 uint32_t seen[1024]={0};unsigned born=0,paused=0;
 uint8_t *size_field=(uint8_t*)source.record.bytes+0x13c;const uint32_t saved_size=w(size_field);put(size_field,0x7fc00000u);
 for(unsigned tick=0;tick<100;tick++){
  gh_effect_status e=gh_game_effects_frame_update_0030f228(&frame,&b);
  if(e)fprintf(stderr,"R702 ambient tick%u status%d PC%X emitter%u/%u esp%u\n",tick,e,frame.frontier,frame.emitter_index,frame.emitter_stage,frame.esp_index);
  if(e){
   C(!paused&&e==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x2f3020&&frame.esp_call.stage==10);
   const gh_game_mt saved=init->random;const gh_esp_create_call pending=frame.esp_call;
   for(unsigned retry=0;retry<2;retry++)C(gh_game_effects_frame_update_0030f228(&frame,&b)==e&&frame.frontier==0x2f3020&&!memcmp(&saved,&init->random,sizeof(saved))&&!memcmp(&pending,&frame.esp_call,sizeof(pending)));
   put(size_field,saved_size);paused=1;C(!gh_game_effects_frame_update_0030f228(&frame,&b));e=GH_EFFECT_OK;
  }
  C(!e&&!frame.stage);
  for(unsigned slot=0;slot<1024;slot++){
   gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,slot,&v)||seen[slot]==v.serial)continue;
   seen[slot]=v.serial;uint32_t draw;if(!v.record.bytes[0x28e])C(!gh_game_mt_next_0030f348(&expected,&draw));
   if(v.type!=0x16)continue;born++;
   C(v.initialized&&w(v.payload+0xf0)==0x44efa0&&w(v.payload+0x2b0)==5&&w(v.payload+0x2b4)==w(v.payload+0x220)&&w(v.payload+0x2b8)==0x3f000000&&w(v.payload+0x2bc)==0x3f333333&&v.emitter_slot==1&&v.emitter_serial==source.serial);
   gh_esp_update_bindings update={.storage=b.storage,.work=&work,.globals=&globals,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.active_camera=init->active_camera,.random=&init->random};
   gh_esp_update_call denied={0};const uint32_t table=w(v.payload+0xf0);memcpy(v.payload+0xf0,"bad!",4);
   C(gh_game_esp_update_002fbed0(&denied,&update,slot,v.serial)==GH_EFFECT_UNSUPPORTED&&denied.frontier==0x2fbed0);put(v.payload+0xf0,table);
   denied=(gh_esp_update_call){0};C(gh_game_esp_update_002fbed0(&denied,&update,slot,v.serial+1)==GH_EFFECT_ARGUMENT&&denied.frontier==0x2fbed0);
  }
  C(!memcmp(&expected,&init->random,sizeof(expected)));
 }
 C(born&&paused);fprintf(stderr,"R702100 full FXframes ESP16 births%u MT%u\n",born,init->random.index);
 /* Genuine ambient group0 mode2 kills both the type6 and type16 owners.
  * The frame lifecycle, not bitmap editing, unlinks and destroys every child. */
 unsigned stopped=0;C(!gh_game_effect_release_00306200(&b.storage,NULL,0x2200,2,&frontier,&stopped));
 unsigned drain=0;
 for(;drain<10;drain++){
  C(!gh_game_effects_frame_update_0030f228(&frame,&b));int live=0;
  for(unsigned i=0;i<8;i++)live|=w(emit+0x26000+4*i)!=0;
  for(unsigned i=0;i<32;i++)live|=w(esp+0x100000+4*i)!=0;
  if(!live)break;
 }
 C(drain<10&&!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);
 free(init);free(effects);free(emit);free(esp);free(core);free(raw);
 puts("PASS actual R702 SSD0 ESP16 ctor/5 copies/seed/.5/.7,100 complete FX frames/full MT, stale serial+VT rejection, original mode2 unlink/drain/base destroy; Trans2F3090 remains unsupported");
}

#include "game_camera.h"
#include "game_effect_node.h"
static void check_ssd_radial_room(gh_disc*d,const uint8_t *elf,size_t en,unsigned room_id)
{
 char path[32];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);
 size_t rn,cn;uint8_t *raw=load(d,path,&rn),*core=load(d,"etc/core.dat",&cn);gh_bundle room;C(!gh_bundle_open(raw,rn,&room));
 gh_game_effects *effects=calloc(1,sizeof(*effects));uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(effects&&esp&&emit&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room));
 gh_game_init_state *init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_game_mt_seed_0030f2b0(&init->random,123);
 gh_boot_work work={0};work.room=(int16_t)room_id;work.canonical_rate574=1;
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};uint32_t frontier=0;
 C(!gh_effects_frame_globals_from_elf(&globals,elf,en)&&!gh_game_camera_envelope_from_elf(&envelope,elf,en,&frontier));
 globals.factor_741dc0=0x3f800000;gh_game_scene_aux profile={0};uint32_t clock=0;gh_game_effects_frame frame={0};
 gh_effects_frame_bindings b={.storage={effects,esp,emit,0x100180,0x26060,gh_effect_create_actor_match,effects},.work=&work,.init=init,.current_player=&player,.globals=&globals,.profile=&profile,.clock=clock_word,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera};
 gh_game_mt expected=init->random;const unsigned count=room_id==0x600?49:34;
 gh_effect_status e=gh_game_effects_frame_update_0030f228(&frame,&b);
 fprintf(stderr,"SSD%X first%d PC%X stage%u ambient%u row%u/%u emit%u/%u esp%u\n",room_id,e,frame.frontier,frame.stage,frame.ambient_started,frame.ambient_call.row,frame.ambient_call.count,frame.emitter_index,frame.emitter_stage,frame.esp_index);
 unsigned births=0;
 for(unsigned i=0;i<256;i++){gh_effect_emitter_view v;if(gh_effect_create_emitter_at(effects,i,&v))continue;births++;if(!v.record.bytes[0x28e]){uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw));}}
 C(!e&&births>=count&&!memcmp(&expected,&init->random,sizeof(expected)));
 const unsigned target=room_id==0x600?1:4;gh_effect_emitter_view radial;C(!gh_effect_create_emitter_at(effects,target,&radial)&&w(radial.payload+0xf0)==0x44fc98&&gh_effect_ambient_radial_row_is_bound(effects,0,radial.record));
 C(w(radial.payload+0x240)==(room_id==0x600?0x40a00000u:0x3f000000u)&&radial.record.bytes[0xbc]==(room_id==0x600?35:15));
 uint8_t copy[0x2f0];memcpy(copy,radial.record.bytes,sizeof(copy));C(!gh_effect_ambient_radial_row_is_bound(effects,0,(gh_effect_view){copy,sizeof(copy)}));
 const unsigned offsets[]={0x128,0xbc,0xbe,0x248,0x248,0x1c4,0x24c,0x27c};
 const uint32_t wrong[]={0,0,0,0x7fc00000,0xff800000,0x3f800000,0x3f800000,1};
 for(unsigned i=0;i<sizeof(offsets)/sizeof(*offsets);i++){
  uint8_t *p=(uint8_t*)radial.record.bytes+offsets[i];const uint32_t saved=w(p);put(p,wrong[i]);
  C(!gh_effect_ambient_radial_row_is_bound(effects,0,radial.record));put(p,saved);
 }
 for(unsigned tick=0;tick<10;tick++){
  e=gh_game_effects_frame_update_0030f228(&frame,&b);
  fprintf(stderr,"SSD%X tick%u status%d PC%X emit%u/%u esp%u MT%u\n",room_id,tick,e,frame.frontier,frame.emitter_index,frame.emitter_stage,frame.esp_index,init->random.index);
  if(e){
   C(room_id==0x801&&!tick&&e==GH_EFFECT_UNSUPPORTED&&frame.frontier==0x301c20&&frame.emitter_index==5);
   const gh_game_mt paused=init->random;const gh_esp_create_call pending=frame.esp_call;
   for(unsigned retry=0;retry<2;retry++)C(gh_game_effects_frame_update_0030f228(&frame,&b)==e&&frame.frontier==0x301c20&&!memcmp(&paused,&init->random,sizeof(paused))&&!memcmp(&pending,&frame.esp_call,sizeof(pending)));
  }
  if(!tick){
   unsigned samples=0;const float radius=room_id==0x600?5.0f:.5f;
   for(unsigned slot=0;slot<1024;slot++){
    gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,slot,&v)||v.emitter_slot!=target||v.emitter_serial!=radial.serial)continue;
    C(v.initialized&&!v.type&&v.parent_emitter==-1);
    float position[4];C(!gh_effect_node_world_position_native(effects,0,slot,v.serial,position,GH_STATIC_BINARY32_REFERENCE,&frontier));
    float center[3];memcpy(center,radial.payload+0xb0+12*4,12);
    const float x=position[0]-center[0],z=position[2]-center[2];
    C(fabsf(x*x+z*z-radius*radius)<.001f&&fabsf(position[1]-center[1])<.001f);samples++;
   }
   C(samples==(room_id==0x600?35u:15u));
  }
  if(e)break;
 }
 C(!gh_effect_create_begin_native_shutdown(effects));gh_effect_create_forget_on_owner_destroy(effects);
 free(init);free(effects);free(emit);free(esp);free(core);free(raw);
}
static void check_ssd_radial(gh_disc*d,const uint8_t *elf,size_t en){check_ssd_radial_room(d,elf,en,0x600);check_ssd_radial_room(d,elf,en,0x801);}

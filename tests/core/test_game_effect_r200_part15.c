#include "game_effects_frame.h"
#include "game_effect_node.h"
#include "game_camera_envelope.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
#define GH_R200_CHECK C
#include "test_r200_entry_fixture.h"
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static uint32_t clock_word(void*p){return ++*(uint32_t*)p;}
static void run(gh_disc*d,unsigned stamp){
 gh_test_r200_entry*f=gh_test_r200_entry_create(d,stamp);
 size_t cn;uint8_t*core=gh_test_r200_asset(d,"etc/core.dat",&cn);
 size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));
 gh_bundle room;size_t ri;gh_disc_entry re;
 C(!gh_disc_find(d,"st2/r200.dat",&ri)&&!gh_disc_entry_at(d,ri,&re)&&!gh_bundle_open(f->room_data,(size_t)re.size,&room));
 gh_game_effects*e=calloc(1,sizeof(*e));uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 C(e&&esp&&emit&&!gh_game_effects_initialize_00305a68(e,esp,0x100180,emit,0x26060,core,cn,&room));
 C(!gh_effect_create_bind_trail_pools(e,&f->pools));
 /* This operation fixture starts after the separately tested ambient refresh. */
 e->field414=1;
 gh_effects_frame_globals g={0};C(!gh_effects_frame_globals_from_elf(&g,elf,en));
 gh_camera_envelope camera={0};uint32_t frontier=0;
 C(!gh_game_camera_envelope_from_elf(&camera,elf,en,&frontier));
 gh_actor_model*m=&f->entry->initialize.model.model;
 /* Distinct root orientation/translation and part basis prove 302B58 uses
  * the root basis with part-15 translation for EST flag 00400000. */
 const float root[16]={0,1,0,0,-1,0,0,0,0,0,1,0,3,4,5,1};
 float part[16]={0};for(unsigned i=0;i<4;i++)part[i*5]=1;
 part[12]=7;part[13]=8;part[14]=9;
 memcpy(m->root.bytes+0x80,root,64);memcpy(m->parts[15].bytes+0x80,part,64);
 gh_effect_create_bindings cb={.storage={.effects=e,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},.work=&f->work,.random=&f->init->random,.model=m,.atan_coeff=camera.atan_coeff};
 gh_effect_create_request request={.bank=0x58,.index=0x2d,.actor=&f->entry->object.view,.mode=0,.selector=-1};
 gh_effect_create_call create={0};C(!gh_effect_create_actor_sequence_in_room_0014fb48(&create,&request,0x3f800000,&f->work));
 C(!gh_game_effect_create_00306528(&create,&cb)&&create.complete&&create.row==4);
 C(!gh_effect_create_bind_trail_pools(e,&f->pools));
 gh_effect_view est;C(!gh_effect_est_at_00306030(e,0x58,0x2d,&est)&&w(est.bytes+4)==4);
 for(unsigned i=0;i<4;i++){
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(e,i,&v)&&gh_effect_r200_part15_attack_emitter_is_bound(e,&v));
  C(v.record.bytes==est.bytes+16+i*0x2f0&&v.part==m->parts+15&&v.model==m);
  size_t old_size=f->entry->object.view.size;f->entry->object.view.size=0x214;C(!gh_effect_r200_part15_attack_emitter_is_bound(e,&v));f->entry->object.view.size=old_size;
  gh_effect_emitter_view bad=v;bad.serial++;C(!gh_effect_r200_part15_attack_emitter_is_bound(e,&bad));
  bad=v;bad.part=m->parts+14;C(!gh_effect_r200_part15_attack_emitter_is_bound(e,&bad));
  uint8_t copied[0x2f0];memcpy(copied,v.record.bytes,sizeof(copied));bad=v;bad.record.bytes=copied;C(!gh_effect_r200_part15_attack_emitter_is_bound(e,&bad));
 }
 gh_game_scene_aux profile={0};uint32_t clock=0,ratio=0;
 C(!gh_effects_frame_set_speed_00292f38(&g,f->init,&ratio,0x3f800000));
 gh_effects_frame_bindings fb={.storage=cb.storage,.work=&f->work,.init=f->init,.globals=&g,.profile=&profile,.clock=clock_word,.clock_context=&clock,.atan_coeff=camera.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
 const uint32_t unit=0x3f800000;memcpy((uint8_t*)&f->work+0x574,&unit,4);
 gh_game_effects_frame frame={0};unsigned types=0,position_checked=0,detached=0,orphan=0,recycled=0;int borrowed=0;
 for(unsigned step=0;step<256;step++){
  gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&fb);
  if(status)fprintf(stderr,"step%u frontier%08X stage%u emitter%u/%u ESP%u/%u\n",step,frame.frontier,frame.stage,frame.emitter_index,frame.emitter_stage,frame.esp_index,frame.esp_stage);
  C(!status);
  for(unsigned i=0;i<4;i++){
   gh_effect_emitter_view v;if(gh_effect_create_emitter_at(e,i,&v)||!v.initialized||!(w(v.payload+0x114)&0x800000))continue;
   float matrix[16];C(!gh_effect_node_world_matrix_native(e,1,i,v.serial,matrix,GH_STATIC_BINARY32_REFERENCE,&frontier));
   C(fabsf(matrix[12]-7)<0.00001f&&fabsf(matrix[13]-8)<0.00001f&&fabsf(matrix[14]-9)<0.00001f);
   for(unsigned j=0;j<12;j++)C(fabsf(matrix[j]-root[j])<0.00001f);position_checked++;
  }
  for(unsigned i=0;i<1024;i++){
   gh_effect_esp_view v;if(gh_effect_create_esp_at(e,i,&v)||!v.initialized)continue;
   C(gh_effect_attack_esp_is_bound(e,&v));types|=v.type==9?1:2;
   gh_effect_esp_view bad=v;bad.serial++;C(!gh_effect_attack_esp_is_bound(e,&bad));
   if(v.parent_emitter<0){detached++;gh_effect_emitter_view parent;if(gh_effect_create_emitter_at(e,v.emitter_slot,&parent)||parent.serial!=v.emitter_serial)orphan++;}
  }
  C(!gh_effect_create_actor_has_live_refs(e,&f->entry->object.view,&borrowed));
  if(orphan&&!recycled){
   gh_effect_create_call again={0};
   C(!gh_effect_create_actor_sequence_in_room_0014fb48(&again,&request,0x3f800000,&f->work));
   C(!gh_game_effect_create_00306528(&again,&cb)&&again.complete);recycled=1;
  }
  if(step>64&&!borrowed){printf("natural release at %u\n",step);break;}
 }
 fprintf(stderr,"position%u types%u detached%u emitmask%08X borrowed%d\n",position_checked,types,detached,w(emit+0x26000),borrowed);
 C(position_checked&&types==3&&detached&&orphan&&recycled);
 C(!gh_effect_create_actor_has_live_refs(e,&f->entry->object.view,&borrowed)&&!borrowed);
 gh_effect_create_forget_on_owner_destroy(e);free(e);free(esp);free(emit);free(elf);free(core);
 gh_test_r200_entry_destroy(f);
 puts("PASS R200 EM02 part15: actual four EST rows, root-basis/part-position math, native slot provenance and natural lifetime");
}

int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));run(d,1);run(d,0x11);gh_disc_close(d);return 0;}

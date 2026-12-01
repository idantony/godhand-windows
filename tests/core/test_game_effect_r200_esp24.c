#include "game_enemy_move.h"
#include "game_effects_frame.h"
#include "game_effect_node.h"
#include "game_camera_envelope.h"
#include <fenv.h>
#include <math.h>
#include "game_enemy_manager.h"
#include "game_actor_sequence.h"
#include "game_actor_motion_ik.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
#define GH_R200_CHECK C
#include "test_r200_entry_fixture.h"
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static gh_actor_motion_status release_effect(void*context,const gh_title_player_view*actor,int32_t kind,uint32_t mode,uint32_t*pc){
 unsigned slot;gh_effect_status e=gh_game_effect_release_00306200(context,actor,kind,mode,pc,&slot);
 return !e?GH_ACTOR_MOTION_OK:e==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE;
}
static uint32_t clock_word(void*raw){return ++*(uint32_t*)raw;}
static unsigned allocations(const gh_room_pools*p){unsigned n=0;for(unsigned i=0;i<sizeof(p->arenas)/sizeof(*p->arenas);i++)n+=p->arenas[i].live_allocations;return n;}
#include "r200_esp24_draw_assertions.h"
static void run(gh_disc*d,unsigned row,unsigned delta,int interrupted){
 /* Same canonical prefix pattern as the original EM0C near/attack fixture:
  * retire the ordinary fixture prefix, then really register bank64 BEFORE
  * constructing the actual occurrence2 EM0C model. */
 gh_test_r200_entry*f=gh_test_r200_entry_create(d,1);C(!gh_enemy_entry_abort_prefix(f->entry));
 size_t cn,ri;gh_disc_entry room_info;C(!gh_disc_find(d,"st2/r200.dat",&ri)&&!gh_disc_entry_at(d,ri,&room_info));
 gh_bundle room;C(!gh_bundle_open(f->room_data,(size_t)room_info.size,&room));
 uint8_t*core=gh_test_r200_asset(d,"etc/core.dat",&cn),*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 gh_game_effects*effects=calloc(1,sizeof(*effects));C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room));
 uint32_t flags=w(f->room.active+12+12*24+8);C(!gh_enemy_set_data_flags_00295498(&f->room,12,flags&0x7fffffffu));
 f->bindings.effects=effects;int spawn;int16_t vitality;uint32_t frontier;
 C(!gh_enemy_request_from_room_00294ca0(&f->room,12,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&f->request,&spawn,&vitality,&frontier)&&spawn);
 C(f->request.dependency_kind==0x20c&&f->request.entry_number==12&&!f->request.flags&&!f->request.dependency_flags);
 int original;C(gh_enemy_entry_002905d0(f->entry,&f->bindings,&f->request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&f->entry->frontier==0x28ebf0);
 gh_actor_model*m=&f->entry->initialize.model.model;uint8_t*actor=m->root.bytes;
 C(gh_enemy_entry_model_is_r200(m)&&f->entry->initialize.model.occurrence==2&&m->part_count>31&&f->entry->initialize.effect_bank.bytes);
 size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,en));
 gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,en,&frontier));
 gh_effects_frame_globals globals={0};C(!gh_effects_frame_globals_from_elf(&globals,elf,en));
 gh_effect_release_bindings storage={.actor_match=gh_effect_create_actor_match,.context=effects,.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060};
 gh_effect_create_bindings cb={.storage=storage,.work=&f->work,.random=&f->init->random,.model=m,.atan_coeff=envelope.atan_coeff};
 const gh_object_view*resource=&f->entry->resource;
 gh_actor_motion_bindings mb={.model=m,.resource=resource->bytes,.resource_bytes=resource->file_extent,.work=&f->work,.effect=release_effect,.context=&storage,.ik_globals=&ik};
 int special;C(!gh_enemy_manager_step_rates_00290250(f->init,1,&special));
 gh_actor_motion current={0};C(!gh_actor_motion_begin_002a8578(&current,&mb,w(mb.resource+0x1eac),w(mb.resource+0x1eb0),0));
 C(!gh_actor_motion_sequence_002c7fd0(&current,1,GH_STATIC_BINARY32_REFERENCE,&frontier));
 gh_actor_motion_call open={0};C(!gh_actor_motion_call_open_parameters_002a8578(&open,&current,&mb,w(mb.resource+row),w(mb.resource+row+delta),0,10,0,1));
 C(!gh_actor_motion_call_step_002a8578(&open)&&open.complete);
 /* Actual four SEQs all queue at frame0; their first sounds are at>=10. */
 C(!gh_actor_motion_sequence_002c7fd0(&current,1,GH_STATIC_BINARY32_REFERENCE,&frontier));
 const unsigned member=row==0x1ef0?(delta==4?0x68:0x69):(delta==4?0x6a:0x6b);
 C((w(actor+0x3ac)>>16)==1&&actor[0x3b0]==0x58&&actor[0x3b1]==member&&!w(actor+0x3b4)&&actor[0x3b8]==0xff&&actor[0x3b9]==7);
 gh_enemy202_move producer={.runtime={.entry=f->entry,.motion=&current},.impact_bindings=cb};producer.reaction_resource_offset=0xffff;
 gh_game_mt before=f->init->random;
 unsigned occurrence=f->entry->initialize.model.occurrence;f->entry->initialize.model.occurrence=0;
 C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&producer.frontier==0x14fb48);f->entry->initialize.model.occurrence=occurrence;
 uint8_t queue_flags=actor[0x3b9];actor[0x3b9]=3;
 C(gh_enemy_sequence_effects_0014fb48(&producer)==GH_ACTOR_MOTION_UNSUPPORTED&&producer.frontier==0x14fb48);actor[0x3b9]=queue_flags;
 C(!w(emit+0x26000)&&!memcmp(&before,&f->init->random,sizeof(before)));
 gh_effect_view est;C(!gh_effect_est_at_00306030(effects,0x58,member,&est)&&est.bytes&&w(est.bytes+4)==3);
 gh_game_mt expected=before;
 for(unsigned i=0;i<3;i++)if(!est.bytes[16+i*0x2f0+0x28e]){uint32_t ignored;C(!gh_game_mt_next_0030f348(&expected,&ignored));}
 put(actor+0x2f4,0xff011500);C(!gh_enemy_sequence_effects_0014fb48(&producer)&&producer.death_effect_create.complete&&producer.death_effect_create.row==3);
 C(!memcmp(&expected,&f->init->random,sizeof(expected)));
 for(unsigned i=0;i<3;i++){
  gh_effect_emitter_view v;C(!gh_effect_create_emitter_at(effects,i,&v)&&v.initialized&&gh_effect_r200_attack_emitter_is_bound(effects,&v));
  C(v.record.bytes==est.bytes+16+i*0x2f0&&v.model==m&&v.part==m->parts+(i<2?31:10)&&v.record.bytes[0x133]==(i<2?0x24:0x12));
  gh_effect_emitter_view bad=v;bad.serial++;C(!gh_effect_r200_attack_emitter_is_bound(effects,&bad));
  bad=v;bad.part=m->parts+(i<2?30:9);C(!gh_effect_r200_attack_emitter_is_bound(effects,&bad));
  uint8_t copied[0x2f0];memcpy(copied,v.record.bytes,sizeof(copied));bad=v;bad.record.bytes=copied;C(!gh_effect_r200_attack_emitter_is_bound(effects,&bad));
 }
 const unsigned variants[]={0,1,255};uint32_t mask=w(emit+0x26000);
 for(unsigned i=0;i<3;i++){put(actor+0x2f4,0x00011500u|(variants[i]<<24));C(!gh_enemy_sequence_effects_0014fb48(&producer)&&w(emit+0x26000)==mask&&!memcmp(&expected,&f->init->random,sizeof(expected)));}
 const unsigned baseline_allocations=allocations(&f->pools);
 const float matrix[16]={0,1,0,0,-1,0,0,0,0,0,1,0,7,8,9,1};
 memcpy(m->parts[31].bytes+0x80,matrix,64);memcpy(m->parts[10].bytes+0x80,matrix,64);
 const uint32_t unit=0x3f800000u;put((uint8_t*)&f->work+0x574,unit);uint32_t ratio;
 C(!gh_effects_frame_set_speed_00292f38(&globals,f->init,&ratio,unit));effects->field414=1;
 gh_game_scene_aux profile={0};uint32_t clock=0;
 gh_effects_frame_bindings fb={.storage=storage,.work=&f->work,.init=f->init,.globals=&globals,.profile=&profile,.clock=clock_word,.clock_context=&clock,.atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE};
 gh_game_effects_frame frame={0};unsigned types=0,seen24=0,seen12=0,missing_retry=0,stopped=0,moved=0;int borrowed=1;
 unsigned draw_checked[2]={0};
 uint32_t first_serial=0;unsigned first_slot=0;float old_head[3]={0};
 for(unsigned step=0;step<256;step++){
  gh_effect_status status=gh_game_effects_frame_update_0030f228(&frame,&fb);
  if(status&&frame.frontier==0x2ebd10&&!missing_retry){
   C(frame.esp_started&&frame.esp_call.stage==10&&frame.esp_call.serial);
   unsigned slot=frame.esp_call.slot;uint32_t serial=frame.esp_call.serial,seed=w(esp+slot*0x400+0x220);
   gh_game_mt at_failure=f->init->random;C(allocations(&f->pools)==baseline_allocations);
   C(!gh_effect_create_bind_trail_pools(effects,&f->pools));
   C(!gh_game_esp_create_00300e30(&frame.esp_call,&frame.esp_call.b)&&frame.esp_call.complete&&frame.esp_call.serial==serial&&w(esp+slot*0x400+0x220)==seed&&!memcmp(&at_failure,&f->init->random,sizeof(at_failure)));
   gh_effect_esp_view v;C(!gh_effect_create_esp_at(effects,slot,&v)&&v.type==0x24&&v.initialized);
   C(w(v.payload+0xf0)==0x44f6d8&&w(v.payload+0x2e0)==0xd&&w(v.payload+0x2e4)==4&&allocations(&f->pools)==baseline_allocations+4);
   const float *head,*edge;unsigned count;
   C(!gh_effect_create_esp_trail_view_edges(effects,slot,serial,&head,&edge,&count)&&count==20&&edge);
   for(unsigned i=0;i<count;i++){
    C(fabsf(head[4*i]-7)<.0001f&&fabsf(head[4*i+1]-8)<.0001f&&fabsf(head[4*i+2]-9)<.0001f&&head[4*i+3]==1);
    C(fabsf(edge[4*i]-7)<.0001f&&fabsf(edge[4*i+1]-8.5f)<.0001f&&fabsf(edge[4*i+2]-9)<.0001f&&edge[4*i+3]==1);
   }
   uint32_t rgba=0;for(unsigned j=0;j<4;j++){float f;memcpy(&f,v.payload+0x188+4*j,4);float a=f*128;if(a<0)a=0;if(a>255)a=255;rgba|=(uint32_t)a<<(j*8);}
   for(unsigned parity=0;parity<2;parity++){
    const uint8_t*packet;size_t bytes;unsigned stride;
    C(!gh_effect_create_esp_trail_packet_view(effects,slot,serial,parity,&packet,&bytes,&stride)&&stride==0x60&&bytes==0xf0+count*0x60);
    C(gh_effect_create_esp_trail_packet_view(effects,slot,serial+1,parity,&packet,&bytes,&stride)==GH_EFFECT_ARGUMENT);
    for(unsigned i=0;i<count;i++){
     const uint8_t*q=packet+0xa0+i*0x60;const unsigned alpha=(rgba>>24)*(count-1-i)/count;
     C((w(q+0x10)&0xffffffu)==(rgba&0xffffffu)&&(w(q+0x10)>>24)==alpha&&w(q+0x14)==unit&&w(q+0x18)==1&&!w(q+0x1c));
     C(!memcmp(q+0x10,q+0x40,16));
    }
   }
   first_serial=serial;first_slot=slot;memcpy(old_head,head,12);missing_retry=1;
   status=gh_game_effects_frame_update_0030f228(&frame,&fb);
  }
  if(status)fprintf(stderr,"member%02X step%u frontier%08X stage%u emitter%u/%u ESP%u/%u\n",member,step,frame.frontier,frame.stage,frame.emitter_index,frame.emitter_stage,frame.esp_index,frame.esp_stage);
  C(!status);
  for(unsigned slot=0;slot<1024;slot++){
   gh_effect_esp_view v;if(gh_effect_create_esp_at(effects,slot,&v)||!v.initialized)continue;
   C(gh_effect_attack_esp_is_bound(effects,&v));
   if(v.type==0x12){seen12++;types|=1;continue;}
   C(v.type==0x24);types|=2;seen24++;
   const float*head,*edge;unsigned count;C(!gh_effect_create_esp_trail_view_edges(effects,slot,v.serial,&head,&edge,&count)&&edge&&(count==15||count==20));
   const uint8_t*packet;size_t bytes;unsigned stride;C(!gh_effect_create_esp_trail_packet_view(effects,slot,v.serial,0,&packet,&bytes,&stride)&&stride==0x60&&bytes==0xf0+count*0x60);
   if(!draw_checked[count==20]){verify_esp24_draw(d,f,effects,&storage,&globals,slot,&v);draw_checked[count==20]=1;}
   if(v.serial==first_serial&&!moved){
    put(m->parts[31].bytes+0xb0,0x41000000u);moved=1;
   }else if(v.serial==first_serial&&moved==1){
    C(fabsf(head[0]-8)<.0001f&&fabsf(head[1]-8)<.0001f&&fabsf(head[2]-9)<.0001f);
    C(!memcmp(head+4,old_head,12));moved=2;
   }
  }
  if(interrupted&&missing_retry&&step>=12&&!stopped){
   unsigned selected;C(!gh_game_effect_release_00306200(&storage,&f->entry->object.view,0,2,&frontier,&selected));
   gh_effect_esp_view v;C(!gh_effect_create_esp_at(effects,first_slot,&v)&&v.serial==first_serial&&v.parent_emitter==-1&&gh_effect_attack_esp_is_bound(effects,&v));
   stopped=1;
  }
  C(!gh_effect_create_actor_has_live_refs(effects,&f->entry->object.view,&borrowed));
  if(step>64&&!borrowed)break;
 }
 C(missing_retry&&seen24&&seen12&&types==3&&moved==2&&(!interrupted||stopped));
 C(!borrowed&&!w(emit+0x26000)&&allocations(&f->pools)==baseline_allocations&&!memcmp(&expected,&f->init->random,sizeof(expected)));
 gh_effect_esp_view gone;C(gh_effect_create_esp_at(effects,first_slot,&gone)||gone.serial!=first_serial);
 gh_effect_create_forget_on_owner_destroy(effects);gh_test_r200_entry_destroy(f);
 free(effects);free(esp);free(emit);free(core);free(elf);
 printf("PASS EM0C row%04X+%u CORE58:%02X genuine ESP24 ctor/Init/Move/4arena lifetime +part10ESP12; interrupted%d\n",row,delta,member,interrupted);
}
int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned mode=0;mode<4;mode++){C(!fesetround(modes[mode]));for(unsigned row=0x1ef0;row<=0x1f00;row+=0x10)for(unsigned delta=4;delta<=8;delta+=4){run(d,row,delta,0);C(fegetround()==modes[mode]);}}C(!fesetround(FE_TONEAREST));run(d,0x1f00,4,1);gh_disc_close(d);return 0;}

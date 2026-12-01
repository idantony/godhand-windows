#include "game_enemy_move.h"
#include "game_actor_motion_ik.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
#define GH_R200_CHECK C
#include "test_r200_entry_fixture.h"
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static uint32_t word(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static float value(uint32_t n){float f;memcpy(&f,&n,4);return f;}
typedef struct {gh_effect_release_bindings release;unsigned calls,completed;int block;int32_t kind;uint32_t mode;} effect_observer;
static gh_actor_motion_status release_effect(void*raw,const gh_title_player_view*actor,int32_t kind,uint32_t mode,uint32_t*pc){
 effect_observer*s=raw;s->calls++;s->kind=kind;s->mode=mode;
 if(s->block){s->block=0;*pc=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 unsigned slot;gh_effect_status e=gh_game_effect_release_00306200(&s->release,actor,kind,mode,pc,&slot);
 if(e)return GH_ACTOR_MOTION_CALLEE;s->completed++;return GH_ACTOR_MOTION_OK;
}
static void attack_selector_vectors(gh_test_r200_entry*f){
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned mode=0;mode<4;mode++)for(unsigned seed=0;seed<512;seed++){
  C(!fesetround(modes[mode]));gh_game_mt mt,expected;gh_game_mt_seed_0030f2b0(&mt,seed);expected=mt;uint32_t draw,pc;
  C(!gh_game_mt_next_0030f348(&expected,&draw));gh_enemy_attack_selection s={0};
  C(!gh_enemy_em0c_attack_select_0021da24(&mt,&s,&pc)&&!pc);
  unsigned odd=draw&1u;C(s.row==(odd?0x1f00:0x1ef0)&&s.power==(odd?10:20)&&!s.shape&&s.kind==(odd?0x3d:0x37)&&s.tracking==(odd?50:20)&&s.timed==odd&&s.speed_bits==0x3f800000);
  C(!memcmp(&mt,&expected,sizeof(mt))&&fegetround()==modes[mode]);
 }
 gh_game_mt mt=f->init->random,before=mt;gh_enemy_attack_selection s;memset(&s,0xa5,sizeof(s));gh_enemy_attack_selection saved=s;uint32_t pc;
 C(gh_enemy_em0c_attack_select_0021da24(NULL,&s,&pc)==GH_ACTOR_MOTION_ARGUMENT&&!memcmp(&s,&saved,sizeof(s)));
 C(gh_enemy_em0c_attack_select_0021da24(&mt,NULL,&pc)==GH_ACTOR_MOTION_ARGUMENT&&!memcmp(&mt,&before,sizeof(mt)));
 mt.index=626;gh_game_mt invalid=mt;
 C(gh_enemy_em0c_attack_select_0021da24(&mt,&s,&pc)==GH_ACTOR_MOTION_ARGUMENT&&!memcmp(&mt,&invalid,sizeof(mt))&&!memcmp(&s,&saved,sizeof(s)));
 uint8_t*p=f->entry->object.view.bytes;uint8_t saved_parameters[40];memcpy(saved_parameters,p+0x1870,40);
 put(p+0x564,0x229);C(gh_enemy_em0c_attack_parameters_0021fa24(f->entry,2)==GH_ACTOR_MOTION_UNSUPPORTED&&!memcmp(saved_parameters,p+0x1870,40));put(p+0x564,0x20c);
 for(unsigned mode=0;mode<4;mode++)for(unsigned flags=0;flags<4;flags++){
  C(!fesetround(modes[mode]));C(!gh_enemy_em0c_attack_parameters_0021fa24(f->entry,flags));
  for(unsigned offset=0x1870;offset<=0x1884;offset+=0x14){
   C(!word(p+offset)&&word(p+offset+4)==((flags&2)?20u:10u)&&word(p+offset+8)==((flags&2)?0x3eu:0x3du)&&word(p+offset+12)==((flags&2)?0:UINT32_MAX));
   uint16_t cue;memcpy(&cue,p+offset+16,2);C(cue==((flags&2)?0xf0:0));
  }
  C(!memcmp(&f->init->random,&before,sizeof(before))&&fegetround()==modes[mode]);
 }
 memcpy(p+0x1870,saved_parameters,40);C(!fesetround(FE_TONEAREST));
}
static void actual_motion_lifecycle(gh_disc*d,gh_test_r200_entry*f,gh_game_effects*effects,uint8_t*esp,uint8_t*emit){
 const uint8_t*resource=f->entry->resource.bytes;size_t bytes=f->entry->resource.file_extent;
 C(word(resource+0x1ef0)==0x4bc0c0&&word(resource+0x1ef4)==0x4bdd80&&word(resource+0x1ef8)==0x4bde40);
 C(word(resource+0x1f00)==0x4bdfc0&&word(resource+0x1f04)==0x4c02c0&&word(resource+0x1f08)==0x4c03c0);
 for(unsigned row=0x1ef0;row<=0x1f00;row+=0x10)for(unsigned delta=4;delta<=8;delta+=4){
  gh_motion_view v;C(!gh_motion_open_mtb3(resource,bytes,word(resource+row),&v));
  size_t sequence=word(resource+row+delta);C(!memcmp(resource+sequence,"SEQ\0",4));
  uint16_t offset,count;memcpy(&offset,resource+sequence+20,2);memcpy(&count,resource+sequence+22,2);
  C(count==1&&sequence+offset+12<=bytes);const uint8_t*r=resource+sequence+offset;
  C(!word(r)&&r[7]==0x58&&r[8]==(row==0x1ef0?(delta==4?0x68:0x69):(delta==4?0x6a:0x6b))&&r[9]==0xff&&r[10]==7);
 }
 size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));
 static gh_motion_ik_globals globals;C(!gh_motion_ik_globals_from_elf(&globals,elf,en));
 effect_observer observer={.release={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060}};
 gh_actor_motion_bindings b={.model=&f->entry->initialize.model.model,.resource=resource,.resource_bytes=bytes,.work=&f->work,.effect=release_effect,.context=&observer,.ik_globals=&globals};
 gh_actor_motion current={0};
 C(!gh_actor_motion_begin_002a8578(&current,&b,word(resource+0x1ef0),word(resource+0x1ef4),0)&&current.complete&&current.sequence_valid);
 gh_game_mt rng=f->init->random;
 for(unsigned row=0x1ef0;row<=0x1f00;row+=0x10)for(unsigned delta=4;delta<=8;delta+=4){
  unsigned old_completed=observer.completed;size_t old_seq=current.sequence_offset,old_mot=current.motion.offset;
  gh_actor_motion_call call={0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&call,&current,&b,word(resource+row),word(resource+row+delta),0,10,0,1));
  observer.block=1;
  C(gh_actor_motion_call_step_002a8578(&call)==GH_ACTOR_MOTION_UNSUPPORTED&&call.frontier==0x306200&&call.stage==0&&call.index==0&&call.pending&&observer.kind==0&&observer.mode==2);
  C(current.sequence_offset==old_seq&&current.motion.offset==old_mot&&current.sequence_valid&&observer.completed==old_completed&&!memcmp(&rng,&f->init->random,sizeof(rng)));
  C(!gh_actor_motion_call_step_002a8578(&call)&&call.complete&&current.complete&&current.sequence_offset==word(resource+row+delta)&&current.motion.offset==word(resource+row)&&observer.completed>old_completed);
  unsigned calls=observer.calls;C(!gh_actor_motion_call_step_002a8578(&call)&&observer.calls==calls&&!memcmp(&rng,&f->init->random,sizeof(rng)));
 }
 free(elf);
 puts("PASS genuine EM0C selector:2048 vectors, exact single-MT draw; timed3AC2; all4 MOT/SEQ pairs; real oldSEQ mode2 release failure/retry before actual blend10 replacement");
}
int main(int argc,char**argv){
 C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));
 gh_test_r200_entry*f=gh_test_r200_entry_create(d,1);
 C(!gh_enemy_entry_abort_prefix(f->entry));
 size_t cn,rn;uint8_t*core=gh_test_r200_asset(d,"etc/core.dat",&cn);
 uint8_t*room_data=gh_test_r200_asset(d,"st2/r200.dat",&rn);gh_bundle room;C(!gh_bundle_open(room_data,rn,&room));
 uint8_t*esp=calloc(1,0x100180),*emit=calloc(1,0x26060);gh_game_effects*effects=calloc(1,sizeof(*effects));
 C(esp&&emit&&effects&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,cn,&room));
 uint32_t original_flags=word(f->room.active+12+12*24+8);
 C(!gh_enemy_set_data_flags_00295498(&f->room,12,original_flags&0x7fffffffu));
 f->bindings.effects=effects;int spawn;int16_t vitality;uint32_t frontier;
 C(!gh_enemy_request_from_room_00294ca0(&f->room,12,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&f->request,&spawn,&vitality,&frontier)&&spawn);
 C(f->request.dependency_kind==0x20c&&f->request.entry_number==12&&!f->request.flags&&!f->request.dependency_flags);
 int original;C(gh_enemy_entry_002905d0(f->entry,&f->bindings,&f->request,0,0,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&f->entry->frontier==0x28ebf0);
 C(gh_enemy_entry_model_is_r200(&f->entry->initialize.model.model)&&f->entry->initialize.model.occurrence==2);
 uint8_t*p=f->entry->object.view.bytes;uint8_t*saved=malloc(f->entry->object.view.size);C(saved);memcpy(saved,p,f->entry->object.view.size);
 gh_game_mt rng=f->init->random;
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 const uint32_t distances[]={0,0x40be309d,0x40c7ffff,0x40c80000,0x40c80001};
 const uint32_t angles[]={0,0x4016cbe3,0x4016cbe4,0x4016cbe5,0xc016cbe5,0x40490fdb};
 unsigned count=0;
 for(unsigned mode=0;mode<4;mode++)for(unsigned a=0;a<6;a++)for(unsigned x=0;x<5;x++){
  C(!fesetround(modes[mode]));memcpy(p,saved,f->entry->object.view.size);
  put(p+0x2f4,0x01010600);int chosen=9;
  C(!gh_enemy_em0c_near_choice_00263214(f->entry,value(distances[x]),value(angles[a]),&chosen));
  int expect=(angles[a]&0x7fffffffu)>0x4016cbe4u&&distances[x]<0x40c80000u;
  C(chosen==expect&&word(p+0x2f4)==(expect?0x4400u:0x01010600u));
  C(!memcmp(&rng,&f->init->random,sizeof(rng))&&fegetround()==modes[mode]);count++;
 }
 memcpy(p,saved,f->entry->object.view.size);int chosen;
 put(p+0x564,0x229);C(gh_enemy_em0c_near_choice_00263214(f->entry,1,3,&chosen)==GH_ACTOR_MOTION_UNSUPPORTED&&!chosen);put(p+0x564,0x20c);
 C(gh_enemy_em0c_near_choice_00263214(f->entry,-1,3,&chosen)==GH_ACTOR_MOTION_BOUNDS&&!chosen);
 C(gh_enemy_em0c_near_choice_00263214(f->entry,NAN,3,&chosen)==GH_ACTOR_MOTION_BOUNDS&&!chosen);
 C(gh_enemy_em0c_near_choice_00263214(f->entry,1,INFINITY,&chosen)==GH_ACTOR_MOTION_BOUNDS&&!chosen);
 C(!memcmp(saved,p,f->entry->object.view.size)&&!memcmp(&rng,&f->init->random,sizeof(rng)));
 attack_selector_vectors(f);actual_motion_lifecycle(d,f,effects,esp,emit);
 memcpy(p,saved,f->entry->object.view.size);
 C(!fesetround(FE_TONEAREST));free(saved);gh_test_r200_entry_destroy(f);
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emit);free(core);free(room_data);gh_disc_close(d);
 printf("PASS genuine R200 EM0C row0C/EM01 occurrence2: %u near/rear boundary vectors, four FEnv, exact no-RNG state choice and foreign-runtime rejection\n",count);return 0;
}

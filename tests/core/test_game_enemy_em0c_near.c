#include "game_enemy_move.h"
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
 C(!fesetround(FE_TONEAREST));free(saved);gh_test_r200_entry_destroy(f);
 gh_effect_create_forget_on_owner_destroy(effects);free(effects);free(esp);free(emit);free(core);free(room_data);gh_disc_close(d);
 printf("PASS genuine R200 EM0C row0C/EM01 occurrence2: %u near/rear boundary vectors, four FEnv, exact no-RNG state choice and foreign-runtime rejection\n",count);return 0;
}

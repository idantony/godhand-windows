#include "game_actor_motion.h"
#include "game_actor_motion_ik.h"
#include "game_actor_motion_step.h"
#include "game_enemy_factory.h"
#include "game_enemy_model.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t rd(const uint8_t*p){uint32_t x;memcpy(&x,p,4);return x;}
static void wr(uint8_t*p,uint32_t x){memcpy(p,&x,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static void em02_zero_blend(const gh_bundle *room,const uint8_t *data,size_t n,const uint8_t *elf,size_t en)
{
 gh_bundle_entry md,tm;C(!gh_enemy_bundle_find(data,n,"MD",1,&md)&&!gh_enemy_bundle_find(data,n,"TM3",1,&tm));
 uint32_t rotations[255][3],part_flags[255],root_values[6];unsigned mirrored_parts=0;
 for(unsigned mirror=0;mirror<2;++mirror){
  gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
  uint8_t raw[GH_EM202_BYTES]={0};gh_title_player_view view;
  C(!gh_enemy202_construct_00201fa0(raw,sizeof(raw),&view));
  wr(raw+0x2fc,0x02020000);wr(raw+0x564,0x203);raw[0x640]=19;raw[0x641]=0;
  wr(raw+0x2f4,0x00020a01);raw[0x17c3]=(uint8_t)mirror;wr(raw+0x16c4,0);raw[0x1650]=0;
  raw[0x570]=raw[0x571]=255;
  gh_boot_work work={.room=0x100};gh_actor_model model={0};int original;
  C(gh_actor_model_initialize_00149738(&model,&view,&work,&pools,&md,&tm,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
  gh_motion_ik_globals globals={0};C(!gh_motion_ik_globals_from_elf(&globals,elf,en));
  gh_actor_motion_bindings b={.model=&model,.resource=data,.resource_bytes=n,.work=&work,.ik_globals=&globals};
  const size_t motion=rd(data+0x630),seq=rd(data+0x634);gh_actor_motion state={0};
  C(!gh_actor_motion_begin_parameters_002a8578(&state,&b,motion,seq,0,0,(uint16_t)(mirror*2))&&state.complete&&
   state.flags==mirror*2&&raw[0x434]==mirror*2&&!rd(raw+0x430)&&!rd(raw+0x438)&&!rd(raw+0x43c)&&!rd(raw+0x27c));
  wr(raw+0x430,0x41200000);uint32_t pc;
  C(!gh_actor_motion_sample_00158328(&state,GH_STATIC_BINARY32_REFERENCE,&pc));
  if(!mirror){
   for(unsigned i=0;i<model.part_count;++i){memcpy(rotations[i],model.parts[i].bytes+0x100,12);part_flags[i]=rd(model.parts[i].bytes+0x154);}
   memcpy(root_values,raw+0x310,12);memcpy(root_values+3,raw+0x340,12);
  }else{
   C(rd(raw+0x310)==(root_values[0]^0x80000000u)&&rd(raw+0x314)==root_values[1]&&rd(raw+0x318)==root_values[2]&&
     rd(raw+0x340)==root_values[3]&&rd(raw+0x344)==(root_values[4]^0x80000000u)&&rd(raw+0x348)==(root_values[5]^0x80000000u));
   for(unsigned i=0;i<model.part_count;++i){
    const gh_actor_part *part=&model.parts[i];
    if((part_flags[i]&0x03800101u)||(!part->mirror_is_self&&part->mirror<0))continue;
    const unsigned target=part->mirror_is_self?i:(unsigned)part->mirror;
    C(target<model.part_count);const uint8_t *angles=model.parts[target].bytes+0x100;
    for(unsigned axis=0;axis<3;++axis){
     int animated=0;for(unsigned k=0;k<state.motion.count;++k){gh_motion_track track;
      C(!gh_motion_track_at(&state.motion,k,&track));if(track.part==i&&track.channel==axis+3)animated=1;}
     /* An absent channel follows original bind/IK zero handling, not a
      * fictitious animated -0. Compare the actual encoded channels. */
     if(animated){C(rd(angles+axis*4)==(rotations[i][axis]^(axis?0x80000000u:0)));++mirrored_parts;}
    }
   }
   C(mirrored_parts);
  }
  C(!gh_actor_model_release(&model)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));
 }
 puts("PASS original EM02 MD1 row630 zero-blend flags0/2: real same-part pose, mirrored root and paired rotations, no blend capture or erased mirror bit");
}
int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t rn,n,em_n;uint8_t*r=load(d,"st1/r100.dat",&rn),*data=load(d,"pl/pl00.dat",&n),*em=load(d,"em/em02.dat",&em_n);size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t *elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));gh_disc_close(d);gh_bundle room,bundle;gh_bundle_entry md,texture;C(!gh_bundle_open(r,rn,&room)&&!gh_bundle_open(data,n,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));
 em02_zero_blend(&room,em,em_n,elf,en);free(em);free(elf);
 gh_heap*heap;C(!gh_heap_create(16*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view view;C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&view));gh_boot_work work={0};gh_actor_model model={0};int original;
 C(gh_actor_model_initialize_00149738(&model,&view,&work,&pools,&md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready&&model.part_count==32); /* realmodel constructor prefix, not animation */
 gh_actor_motion_bindings b={.model=&model,.resource=data,.resource_bytes=n,.work=&work};gh_actor_motion state={0};size_t motion=rd(data+0x28),seq=rd(data+0x2c);
 C(gh_actor_motion_begin_002a8578(&state,&b,motion,seq,0)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x306200); /* cold570 zero genuinely needs effectservice */
 raw[0x570]=raw[0x571]=255;wr(model.parts[0].bytes+0x100,0x3f800000);wr(model.parts[0].bytes+0x154,0);wr(model.parts[0].alias_d0,0x42c80000);
 C(gh_actor_motion_begin_002a8578(&state,&b,motion,seq,0)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x152448&&state.detail==18&&state.stage==5&&!state.complete);
 C(!rd(model.parts[0].bytes+0x100)&&rd(model.parts[0].bytes+0x110)==0x3f800000&&rd(model.parts[0].alias_d0)!=0x42c80000&&rd(raw+0x444)==rd(raw+0x5a8)&&!rd(raw+0x428)&&!rd(raw+0x42c));
 C(state.caches[0].method==1&&state.caches[0].next_frame>0&&state.caches[0].first_value!=0);uint32_t before=rd(model.parts[0].alias_d0);wr(model.parts[0].alias_d0,0x42c80000);C(gh_actor_motion_begin_002a8578(&state,&b,motion,seq,0)==GH_ACTOR_MOTION_UNSUPPORTED&&state.detail==18&&rd(model.parts[0].alias_d0)==0x42c80000);wr(model.parts[0].alias_d0,before);
 gh_actor_motion_bindings foreign=b;foreign.resource=data+1;C(gh_actor_motion_begin_002a8578(&state,&foreign,motion,seq,0)==GH_ACTOR_MOTION_BUSY);
 C(!gh_actor_model_release(&model)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));free(r);free(data);puts("PASS actualPL00 motionbinding same32parts, trueeffect306200 frontier, real158198 pose reset/1595F8 decodedcaches/152448 flags then actualIKpart18 frontier; no sampledpose completion claim");return 0;}

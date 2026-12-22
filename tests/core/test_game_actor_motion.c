#include "game_actor_motion.h"
#include "game_actor_motion_ik.h"
#include "game_actor_motion_step.h"
#include "game_actor_motion_call.h"
#include "game_enemy_factory.h"
#include "game_enemy_model.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#ifdef _WIN32
#include <windows.h>
#endif
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t rd(const uint8_t*p){uint32_t x;memcpy(&x,p,4);return x;}
static void wr(uint8_t*p,uint32_t x){memcpy(p,&x,4);}
static void check_short_actor_flags(void)
{
#ifdef _WIN32
  SYSTEM_INFO info;
  GetSystemInfo(&info);
  const size_t page = info.dwPageSize;
  C(page >= 0x1000);
  uint8_t *region = VirtualAlloc(NULL, 2 * page, MEM_RESERVE, PAGE_NOACCESS);
  C(region && VirtualAlloc(region, page, MEM_COMMIT, PAGE_READWRITE) == region);
  gh_actor_model model = {0};
  gh_boot_work work = {0};
  work.room = 0x606;
  model.root.bytes = region + page - 0x1000;
  model.root.size = 0x1000;
  gh_actor_motion_bindings binding = {.model = &model, .work = &work};
  /* The next page is inaccessible. Reading the enemy mirror at +17C3
  * on an unrelated model must fail this test even on a clean heap. */
  C(gh_actor_motion_begin_flags(&binding) == 0x40u);
  C(VirtualFree(region, 0, MEM_RELEASE));
#endif
}
static void check_forward_evade_seek(void){
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view view;
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&view));
 raw[0x2ff]=1; /* Original factory publishes kind0100 after the constructor. */
 gh_boot_work work={0};gh_actor_model model={.root=view};
 gh_actor_motion_bindings b={.model=&model,.work=&work};
 wr(raw+0x2f4,0x700);
 const uint16_t rooms[]={0x100,0x101,0x102,0x103,0x104,0x105,0x200,0x999};
 for(unsigned i=0;i<sizeof(rooms)/sizeof(*rooms);++i){
  work.room=rooms[i];uint8_t before[sizeof(raw)];memcpy(before,raw,sizeof(raw));
  C(gh_actor_motion_seek_start(&b,0x40000000,3,0));
  C(!gh_actor_motion_seek_start(&b,0x3f800000,3,0)&&
    !gh_actor_motion_seek_start(&b,0x40000000,2,0)&&
    !gh_actor_motion_seek_start(&b,0x40000000,3,2)&&!memcmp(before,raw,sizeof(raw)));
 }
 raw[0x2f6]=1;C(!gh_actor_motion_seek_start(&b,0x40000000,3,0));
 puts("PASS original10D0E0 frame2/blend3 across eight rooms; wrong start/blend/flags/phase reject without actor writes");
}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
typedef struct {gh_actor_model *model;unsigned calls;} bit8_sound_probe;
static gh_actor_motion_status bit8_sound(void *opaque,const gh_motion_sound_request *r,uint32_t *handle,uint32_t *pc)
{
 bit8_sound_probe *p=opaque;C(r->model==p->model&&r->actor==&p->model->root&&!r->bank&&r->program==0xb4);
 ++p->calls;*handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}
static void em02_bit8_steps(const gh_bundle *room,const uint8_t *data,size_t n,const uint8_t *elf,size_t en)
{
 gh_bundle_entry md,tm;C(!gh_enemy_bundle_find(data,n,"MD",1,&md)&&!gh_enemy_bundle_find(data,n,"TM3",1,&tm));
 unsigned rejected=0;
 for(unsigned mirror=0;mirror<2;++mirror)for(unsigned pose=0;pose<3;++pose){
  uint8_t roots[0xa0],parts[255][0x60];gh_motion_cache caches[255];uint32_t frame=0,remaining=0,finish_count=0;unsigned sounds=0;
  for(unsigned caller8=0;caller8<2;++caller8){
   gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
   uint8_t raw[GH_EM202_BYTES]={0};gh_title_player_view view;C(!gh_enemy202_construct_00201fa0(raw,sizeof(raw),&view));
   wr(raw+0x2fc,0x02020000);wr(raw+0x564,0x203);raw[0x640]=19;raw[0x641]=0;
   wr(raw+0x2f4,0x00000a01u);raw[0x17c3]=(uint8_t)mirror;
   wr(raw+0x16c4,0);raw[0x1650]=0;raw[0x570]=raw[0x571]=255;wr(raw+0x548,0x0006004a);
   gh_boot_work work={.room=0x100};gh_actor_model model={0};int original;
   C(gh_actor_model_initialize_00149738(&model,&view,&work,&pools,&md,&tm,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
   gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,en));bit8_sound_probe sound={.model=&model};
   gh_game_mt random;gh_frame_random frame_random={0};C(!gh_frame_seed_0031ceb8(&frame_random,&random,GH_FRAME_CHOP_REFERENCE));
   const gh_game_mt random_before=random;const gh_frame_random frame_before=frame_random;
   gh_actor_motion_bindings b={.model=&model,.resource=data,.resource_bytes=n,.work=&work,.ik_globals=&ik,.sound=bit8_sound,.sound_context=&sound,.sequence_random=&frame_random};
   gh_actor_motion state={0};const size_t row=pose?0x630:0x628;
   C(!gh_actor_motion_begin_parameters_002a8578(&state,&b,rd(data+0x628),rd(data+0x62c),0,3,(uint16_t)(mirror*2))&&state.complete);
   if(pose){
    /* Reach row630 through the real completed opening and explicit C1 call.
     * The old SEQ's frame/window history then naturally permits frame0 B4. */
    wr(raw+0x2f4,0x00010a01u);raw[0x434]|=8;uint32_t prefix_pc;int prefix_ended;
    C(!gh_actor_motion_step_00157c18(&state,1,GH_STATIC_BINARY32_REFERENCE,&prefix_ended,&prefix_pc)&&!prefix_ended&&
      !gh_actor_motion_step_00157c18(&state,1,GH_STATIC_BINARY32_REFERENCE,&prefix_ended,&prefix_pc)&&prefix_ended);
    wr(raw+0x2f4,0x00020a01u);gh_actor_motion_call next={0};
    C(!gh_actor_motion_call_open_parameters_002a8578(&next,&state,&b,rd(data+row),rd(data+row+4),0,0,(uint16_t)(mirror*2),1)&&
      !gh_actor_motion_call_step_002a8578(&next)&&next.complete);
   }
   C(!state.motion.flags&&state.motion.count==82&&state.motion.frames==(pose?31:2));
   wr(raw+0x2f4,pose==2?0x00020801u:pose?0x00030a01u:0x00010a01u);
   raw[0x434]|=(uint8_t)(caller8?8:0);uint32_t pc;int ended=0;
   if(!mirror&&!pose&&caller8){
    /* All negatives stay before sequence, blend decrement and pose writes. */
    uint8_t saved[GH_EM202_BYTES];memcpy(saved,raw,sizeof(saved));
    const gh_motion_view motion=state.motion;const size_t seq=state.sequence_offset;
    for(unsigned bad=0;bad<16;++bad){
     memcpy(raw,saved,sizeof(saved));state.motion=motion;state.sequence_offset=seq;work.room=0x100;
     model.native_identity=&model;model.root.original_vtable214=0x4479c8;model.script.bytes=md.bytes;state.b.resource=data;
     if(bad==0)work.room=0x101;if(bad==1)wr(raw+0x564,0x200);if(bad==2)raw[0x640]=18;
     if(bad==3)raw[0x1650]=5;if(bad==4)wr(raw+0x16c4,6);if(bad==5)model.root.original_vtable214=0;
     if(bad==6)wr(raw+0x214,0);if(bad==7)model.native_identity=NULL;if(bad==8)model.script.bytes=md.bytes+4;
     if(bad==9)state.motion.offset=rd(data+0x630);if(bad==10)state.sequence_offset=rd(data+0x634);
     if(bad==11)raw[0x2f6]=4;if(bad==12)raw[0x2f7]=1;if(bad==13)state.motion.flags=1;
     if(bad==14)wr(raw+0x2fc,0x02010000);if(bad==15)state.b.resource=data+4;
     uint8_t before[GH_EM202_BYTES];memcpy(before,raw,sizeof(before));
     C(gh_actor_motion_step_00157c18(&state,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
       pc==0x157c18&&!state.step_stage&&!state.sequence_stage&&!sound.calls&&!memcmp(raw,before,sizeof(before)));
     ++rejected;
    }
    memcpy(raw,saved,sizeof(saved));state.motion=motion;state.sequence_offset=seq;work.room=0x100;
    model.native_identity=&model;model.root.original_vtable214=0x4479c8;model.script.bytes=md.bytes;state.b.resource=data;
   }
   C(!fesetround(caller8?FE_DOWNWARD:FE_UPWARD));
   if(caller8){
    uint8_t *alias=model.parts[0].alias_d0;model.parts[0].alias_d0=NULL;
    const gh_actor_motion_status paused=gh_actor_motion_step_00157c18(&state,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
    if(!paused||state.step_stage!=1||sound.calls!=(pose?1u:0u)||rd(raw+0x438)!=(pose?0u:0x40000000u))
     fprintf(stderr,"bit8 mirror%u pose%u status%d pc%08X cursor%u sound%u remain%08X frame%08X flags%02X\n",mirror,pose,paused,pc,state.step_stage,sound.calls,rd(raw+0x438),rd(raw+0x430),raw[0x434]);
    C(paused&&state.step_stage==1&&
      !rd(raw+0x430)&&sound.calls==(pose?1u:0u)&&rd(raw+0x438)==(pose?0u:0x40000000u));
    model.parts[0].alias_d0=alias;
   }
   C(!gh_actor_motion_step_00157c18(&state,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!pc&&!state.step_stage&&
      fegetround()==(caller8?FE_DOWNWARD:FE_UPWARD)&&rd(raw+0x548)==0x0006004a);
   /* Complete the actual nonloop two-frame opening; the other two cases
    * prove the same-call phase3/0801 landing sample, including its SEQ. */
   if(!pose)C(!ended&&!gh_actor_motion_step_00157c18(&state,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&ended);
   if(!caller8){
    memcpy(roots,raw+0x310,sizeof(roots));for(unsigned i=0;i<model.part_count;++i)memcpy(parts[i],model.parts[i].bytes+0xe0,sizeof(parts[i]));
    memcpy(caches,state.caches,sizeof(caches));frame=rd(raw+0x430);remaining=rd(raw+0x438);finish_count=raw[0x436];sounds=sound.calls;
   }else{
    C(!memcmp(roots,raw+0x310,sizeof(roots))&&!memcmp(caches,state.caches,sizeof(caches))&&
     frame==rd(raw+0x430)&&remaining==rd(raw+0x438)&&finish_count==raw[0x436]&&sounds==sound.calls);
    for(unsigned i=0;i<model.part_count;++i)C(!memcmp(parts[i],model.parts[i].bytes+0xe0,sizeof(parts[i])));
   }
   C(!memcmp(&random_before,&random,sizeof(random))&&!memcmp(&frame_before,&frame_random,sizeof(frame_random))&&
    !fesetround(FE_TONEAREST)&&!gh_actor_model_release(&model)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));
  }
 }
 C(rejected==16);puts("PASS real EM02 MD1 bit8: mirrored/unmirrored row628 phase1 and row630 phase3/0801 same-call landing, complete nonloop samples/rootdelta/SEQ, paused pose retry no repeated blend/sound,16 owner/row/loop rejects");
}
static void em00_stamp8_bit8_steps(const gh_bundle *room,const uint8_t *data,size_t n,const uint8_t *elf,size_t en)
{
 gh_bundle_entry md,tm,wrong_md;
 C(!gh_enemy_bundle_find(data,n,"MD",0,&md)&&!gh_enemy_bundle_find(data,n,"TM3",0,&tm)&&
   !gh_enemy_bundle_find(data,n,"MD",1,&wrong_md));
 unsigned rejected=0;
 const unsigned powers[]={3,4,6};
 for(unsigned power_index=0;power_index<3;++power_index)for(unsigned choice=0;choice<2;++choice){
  uint8_t roots[0xa0],parts[255][0x60];gh_motion_cache caches[255];uint32_t frame=0,remaining=0;unsigned ended_count=0;
  for(unsigned caller8=0;caller8<2;++caller8){
   gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
   uint8_t raw[GH_EM202_BYTES]={0};gh_title_player_view view;C(!gh_enemy202_construct_00201fa0(raw,sizeof(raw),&view));
   wr(raw+0x2fc,0x02020000);wr(raw+0x564,0x200);raw[0x640]=8;raw[0x641]=0;
   const uint32_t hp=((74u-powers[power_index])<<16)|74u;
   raw[0x1650]=5;wr(raw+0x16c4,0);wr(raw+0x2f4,1);wr(raw+0x548,hp);wr(raw+0x17b4,powers[power_index]);
   raw[0x570]=raw[0x571]=255;
   gh_boot_work work={.room=0x100};gh_actor_model model={0};int original;
   C(gh_actor_model_initialize_00149738(&model,&view,&work,&pools,&md,&tm,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
   gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,en));
   gh_game_mt random;gh_frame_random frame_random={0};C(!gh_frame_seed_0031ceb8(&frame_random,&random,GH_FRAME_CHOP_REFERENCE));
   const gh_game_mt random_before=random;const gh_frame_random frame_before=frame_random;
   gh_actor_motion_bindings b={.model=&model,.resource=data,.resource_bytes=n,.work=&work,.ik_globals=&ik,.sequence_random=&frame_random};
   gh_actor_motion state={0};const size_t row=choice?0x2d8:0x2d0;
   C(!gh_actor_motion_begin_parameters_002a8578(&state,&b,rd(data+row),rd(data+row+4),0,2,0)&&state.complete&&
      !state.motion.flags&&state.motion.frames==11&&state.motion.count==(choice?77u:84u));
   wr(raw+0x2f4,0x00010001);raw[0x434]|=(uint8_t)(caller8?8:0);uint32_t pc;int ended=0;
   if(caller8){
    const gh_actor_motion before=state;uint8_t saved[GH_EM202_BYTES];memcpy(saved,raw,sizeof(saved));
    for(unsigned bad=0;bad<27;++bad){
     state=before;memcpy(raw,saved,sizeof(saved));work.room=0x100;model.native_identity=&model;
     model.root.original_vtable214=0x4479c8;model.script.bytes=md.bytes;model.script.size=md.size;
     if(bad==0)work.room=0x101;if(bad==1)wr(raw+0x564,0x203);if(bad==2)raw[0x640]=9;
     if(bad==3)raw[0x1650]=4;if(bad==4)wr(raw+0x16c4,6);if(bad==5)model.root.original_vtable214=0;
     if(bad==6)wr(raw+0x214,0);if(bad==7)model.native_identity=NULL;if(bad==8)model.script.bytes=wrong_md.bytes;
     if(bad==9)state.motion.offset=rd(data+(choice?0x2d0:0x2d8));if(bad==10)state.sequence_offset=rd(data+(choice?0x2d0:0x2d8)+4);
     if(bad==11)raw[0x2f6]=2;if(bad==12)raw[0x2f7]=1;if(bad==13)state.motion.flags=1;
     if(bad==14)wr(raw+0x2fc,0x02010000);if(bad==15)state.b.resource=data+4;
     if(bad==16)wr(raw+0x17b4,2);if(bad==17)raw[0x17c3]=1;if(bad==18)raw[0x54a]=raw[0x54b]=0;
     if(bad==19)state.start_frame_bits=0x3f800000;if(bad==20)state.blend_frames=3;
     if(bad==21)state.motion.count--;if(bad==22)state.motion.frames--;if(bad==23)state.sequence_valid=0;
     if(bad==24)wr(raw+0x17b4,5);if(bad==25)wr(raw+0x17b4,12);if(bad==26)wr(raw+0x17b4,80);
     uint8_t reject_before[GH_EM202_BYTES];memcpy(reject_before,raw,sizeof(reject_before));
     C(gh_actor_motion_step_00157c18(&state,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&
       pc==0x157c18&&!state.step_stage&&!state.sequence_stage&&!memcmp(raw,reject_before,sizeof(reject_before)));
     ++rejected;
    }
    state=before;memcpy(raw,saved,sizeof(saved));work.room=0x100;model.native_identity=&model;
    model.root.original_vtable214=0x4479c8;model.script.bytes=md.bytes;model.script.size=md.size;
   }
   C(!fesetround(caller8?FE_DOWNWARD:FE_UPWARD));
   if(caller8){
    uint8_t *alias=model.parts[0].alias_d0;model.parts[0].alias_d0=NULL;
    C(gh_actor_motion_step_00157c18(&state,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
      state.step_stage==1&&!rd(raw+0x430)&&rd(raw+0x438)==0x3f800000);
    model.parts[0].alias_d0=alias;
   }
   unsigned samples=0;
   do{C(!gh_actor_motion_step_00157c18(&state,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!pc&&!state.step_stage&&
       fegetround()==(caller8?FE_DOWNWARD:FE_UPWARD));++samples;C(samples<=11);}while(!ended);
   C(samples==11&&rd(raw+0x548)==hp&&rd(raw+0x17b4)==powers[power_index]&&raw[0x434]==(caller8?8:0));
   if(!caller8){
    memcpy(roots,raw+0x310,sizeof(roots));for(unsigned i=0;i<model.part_count;++i)memcpy(parts[i],model.parts[i].bytes+0xe0,sizeof(parts[i]));
    memcpy(caches,state.caches,sizeof(caches));frame=rd(raw+0x430);remaining=rd(raw+0x438);ended_count=raw[0x436];
   }else{
    C(!memcmp(roots,raw+0x310,sizeof(roots))&&!memcmp(caches,state.caches,sizeof(caches))&&
      frame==rd(raw+0x430)&&remaining==rd(raw+0x438)&&ended_count==raw[0x436]);
    for(unsigned i=0;i<model.part_count;++i)C(!memcmp(parts[i],model.parts[i].bytes+0xe0,sizeof(parts[i])));
   }
   C(!memcmp(&random_before,&random,sizeof(random))&&!memcmp(&frame_before,&frame_random,sizeof(frame_random))&&
     !fesetround(FE_TONEAREST)&&!gh_actor_model_release(&model)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));
  }
 }
 C(rejected==162);puts("PASS actual EM02 MD0 stamp8 Squarepowers3/4/6 x rows2D0/2D8 nonloop bit8: full11 samples/cache/rootdelta/pose equal to0 control, paused pose retry doesnotrepeat blend/SEQ, HP/MT/FEnv unchanged,162 identity/row/loop/power2/5/12/80 rejects; no mirror Begin broadening");
}

static void em02_zero_blend(const gh_bundle *room,const uint8_t *data,size_t n,const uint8_t *elf,size_t en)
{
 gh_bundle_entry md,tm;C(!gh_enemy_bundle_find(data,n,"MD",1,&md)&&!gh_enemy_bundle_find(data,n,"TM3",1,&tm));
 const size_t rows[]={0x630,0x5c0,0x370,0x378,0x380,0x388};
 for(unsigned target=0;target<6;++target){
 const unsigned landing=target==1,death=target>=2,blend=death?5:landing?3:0;
 uint32_t rotations[255][3],part_flags[255],root_values[6];unsigned mirrored_parts=0;
 for(unsigned mirror=0;mirror<2;++mirror){
  gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(16*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,room,heap));
  uint8_t raw[GH_EM202_BYTES]={0};gh_title_player_view view;
  C(!gh_enemy202_construct_00201fa0(raw,sizeof(raw),&view));
  wr(raw+0x2fc,0x02020000);wr(raw+0x564,0x203);raw[0x640]=19;raw[0x641]=0;
  wr(raw+0x2f4,death?0x00000102:landing?0x00020801:0x00020a01);raw[0x17c3]=(uint8_t)mirror;wr(raw+0x16c4,0);raw[0x1650]=0;
  wr(raw+0x548,target?0x0000004a:0x0006004a);wr(raw+0x17b4,death?10:0);
  raw[0x570]=raw[0x571]=255;
  gh_boot_work work={.room=0x100};gh_actor_model model={0};int original;
  C(gh_actor_model_initialize_00149738(&model,&view,&work,&pools,&md,&tm,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready);
  gh_motion_ik_globals globals={0};C(!gh_motion_ik_globals_from_elf(&globals,elf,en));
  gh_actor_motion_bindings b={.model=&model,.resource=data,.resource_bytes=n,.work=&work,.ik_globals=&globals};
  const size_t row=rows[target],motion=rd(data+row),seq=rd(data+row+4);gh_actor_motion state={0};
  const uint32_t duration=death?0x40a00000:landing?0x40400000:0;
  C(!gh_actor_motion_begin_parameters_002a8578(&state,&b,motion,seq,0,blend,(uint16_t)(mirror*2))&&state.complete&&
   state.flags==mirror*2&&raw[0x434]==mirror*2&&!rd(raw+0x430)&&rd(raw+0x438)==duration&&rd(raw+0x43c)==duration&&
   rd(raw+0x27c)==(target?0x3f800000u:0));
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
  C(rd(raw+0x548)==(target?0x0000004au:0x0006004au)&&!gh_actor_model_release(&model)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));
 }
 }
 puts("PASS original EM02 MD1 rows630/5C0/370/378/380/388 flags0/2: zero-blend recoil, HP0 landing blend3 and four death blend5 poses, real mirrored root/paired rotations, mirror bit retained");
}
int main(int argc, char **argv)
{
  check_short_actor_flags();
  C(argc == 2);
  gh_disc *d;
  C(!gh_disc_open(argv[1], &d));
  size_t rn, n, em_n;
  uint8_t *r = load(d, "st1/r100.dat", &rn), *data = load(d, "pl/pl00.dat", &n),
          *em = load(d, "em/em02.dat", &em_n);
  size_t en = (size_t)gh_disc_boot_elf_size(d);
  uint8_t *elf = malloc(en);
  C(elf && !gh_disc_read_boot_elf(d, 0, elf, en));
  gh_disc_close(d);
  gh_bundle room, bundle;
  gh_bundle_entry md, texture;
  C(!gh_bundle_open(r, rn, &room) && !gh_bundle_open(data, n, &bundle) &&
    !gh_bundle_find(&bundle, "MD", 0, &md) && !gh_bundle_find(&bundle, "TM3", 0, &texture));
  check_forward_evade_seek();
  em02_zero_blend(&room, em, em_n, elf, en);
  em02_bit8_steps(&room, em, em_n, elf, en);
  em00_stamp8_bit8_steps(&room, em, em_n, elf, en);
  free(em);
  free(elf);
  gh_heap *heap;
  C(!gh_heap_create(16 * 1024 * 1024, &heap));
  gh_room_pools pools = {0};
  C(!gh_game_room_pools_initialize_002a5d80(&pools, &room, heap));
  uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
  gh_title_player_view view;
  C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &view));
  gh_boot_work work = {0};
  gh_actor_model model = {0};
  int original;
  C(gh_actor_model_initialize_00149738(&model, &view, &work, &pools, &md, &texture, 0, 0,
                                       GH_STATIC_BINARY32_REFERENCE,
                                       &original) == GH_ACTOR_MODEL_UNSUPPORTED &&
    model.parts_ready && model.part_count == 32); /* realmodel constructor prefix, not animation */
  gh_actor_motion_bindings b = {.model = &model, .resource = data, .resource_bytes = n, .work = &work};
  gh_actor_motion state = {0};
  size_t motion = rd(data + 0x28), seq = rd(data + 0x2c);
  C(gh_actor_motion_begin_002a8578(&state, &b, motion, seq, 0) == GH_ACTOR_MOTION_UNSUPPORTED &&
    state.frontier == 0x306200); /* cold570 zero genuinely needs effectservice */
  raw[0x570] = raw[0x571] = 255;
  wr(model.parts[0].bytes + 0x100, 0x3f800000);
  wr(model.parts[0].bytes + 0x154, 0);
  wr(model.parts[0].alias_d0, 0x42c80000);
  C(gh_actor_motion_begin_002a8578(&state, &b, motion, seq, 0) == GH_ACTOR_MOTION_UNSUPPORTED &&
    state.frontier == 0x152448 && state.detail == 18 && state.stage == 5 && !state.complete);
  C(!rd(model.parts[0].bytes + 0x100) && rd(model.parts[0].bytes + 0x110) == 0x3f800000 &&
    rd(model.parts[0].alias_d0) != 0x42c80000 && rd(raw + 0x444) == rd(raw + 0x5a8) && !rd(raw + 0x428) &&
    !rd(raw + 0x42c));
  C(state.caches[0].method == 1 && state.caches[0].next_frame > 0 && state.caches[0].first_value != 0);
  uint32_t before = rd(model.parts[0].alias_d0);
  wr(model.parts[0].alias_d0, 0x42c80000);
  C(gh_actor_motion_begin_002a8578(&state, &b, motion, seq, 0) == GH_ACTOR_MOTION_UNSUPPORTED &&
    state.detail == 18 && rd(model.parts[0].alias_d0) == 0x42c80000);
  wr(model.parts[0].alias_d0, before);
  gh_actor_motion_bindings foreign = b;
  foreign.resource = data + 1;
  C(gh_actor_motion_begin_002a8578(&state, &foreign, motion, seq, 0) == GH_ACTOR_MOTION_BUSY);
  C(!gh_actor_model_release(&model) && !gh_game_room_pools_release(&pools) && !gh_heap_destroy(heap));
  free(r);
  free(data);
  puts(
      "PASS actualPL00 motionbinding same32parts, trueeffect306200 frontier, real158198 pose reset/1595F8 decodedcaches/152448 flags then actualIKpart18 frontier; no sampledpose completion claim");
  return 0;
}

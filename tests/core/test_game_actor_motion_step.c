#include "game_actor_motion.h"
#include "game_actor_motion_ik.h"
#include "game_actor_motion_step.h"
#include <math.h>
#include <fenv.h>
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t rd(const uint8_t*p){uint32_t x;memcpy(&x,p,4);return x;}
static void wr(uint8_t*p,uint32_t x){memcpy(p,&x,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static void check_sample_indices(void)
{
 uint8_t actor[GH_TITLE_PLAYER_BYTES]={0},data[8+255*12]={'m','t','b','3',2,0,3,0};
 static uint8_t parts[255][0x160];
 gh_boot_work work={0};
 gh_actor_model model={.root={.bytes=actor,.size=sizeof(actor)},.work=&work};
 gh_actor_motion state={.bound=1,.complete=1,
   .b={.model=&model,.resource=data,.resource_bytes=sizeof(data),.work=&work}};
 uint32_t f=0;
 /* A root without parts still samples all channels up to the terminator. */
 wr(data+8,0xff);wr(data+16,0x3f800000);wr(data+20,0x7f);wr(data+32,0xff);
 C(!gh_motion_open_mtb3(data,sizeof(data),0,&state.motion));
 C(!gh_actor_motion_sample_00158328(&state,GH_STATIC_BINARY32_REFERENCE,&f)&&!f);
 C(rd(actor+0x310)==0x3f800000&&rd(actor+0x314)==0&&rd(actor+0x378)==0x3f800000);
 wr(data+20,0); /* Part zero is out of bounds even when the root is present. */
 C(gh_actor_motion_sample_00158328(&state,GH_STATIC_BINARY32_REFERENCE,&f)==GH_ACTOR_MOTION_UNSUPPORTED&&f==0x158328);

 /* The last of 255 tracks is distinct from an absent channel. */
 data[6]=255;model.part_count=255;
 for(unsigned i=0;i<255;i++){
  model.parts[i].bytes=parts[i];model.parts[i].alias_d0=parts[i]+0xd0;
  wr(data+8+i*12,i<127?i:i+1); /* skip 7F, ending with FF (root) */
  wr(data+16+i*12,0x3f000000+i);
 }
 C(!gh_motion_open_mtb3(data,sizeof(data),0,&state.motion));
 C(!gh_actor_motion_sample_00158328(&state,GH_STATIC_BINARY32_REFERENCE,&f)&&!f);
 C(rd(parts[0]+0xd0)==0x3f000000&&rd(parts[127]+0xd0)==0&&rd(parts[254]+0xd0)==0x3f0000fd);
 C(rd(actor+0x310)==0x3f0000fe&&state.caches[254].first_value!=0);
 model.part_count=256;
 C(gh_actor_motion_sample_00158328(&state,GH_STATIC_BINARY32_REFERENCE,&f)==GH_ACTOR_MOTION_BOUNDS&&!f);

 /* Reject duplicates before sampling. A later sample failure leaves earlier
  * part caches committed and pose bytes untouched, even for root-first data. */
 model.part_count=1;data[6]=3;
 wr(data+8,0x70ff);wr(data+20,0x300);wr(data+28,0x3f800000);wr(data+32,0xff);
 C(!gh_motion_open_mtb3(data,sizeof(data),0,&state.motion));
 C(gh_actor_motion_sample_00158328(&state,GH_STATIC_BINARY32_REFERENCE,&f)==GH_ACTOR_MOTION_UNSUPPORTED&&f==0x158328);
 C(state.caches[1].first_value==0);
 wr(data+32,0x7f);
 C(gh_actor_motion_sample_00158328(&state,GH_STATIC_BINARY32_REFERENCE,&f)==GH_ACTOR_MOTION_UNSUPPORTED&&f==0x3bd910);
 C(state.caches[1].first_value==1&&rd(parts[0]+0x100)==0&&rd(actor+0x310)==0x3f0000fe);
}
/* Exercise the host sampling contract with the already bound, nonconstant
 * PL00 tracks. R200 identity is an explicit caller fixture; the real R200
 * row1270 is separately covered by the unchanged-input room replay. */
#include "r203_unbound_scale_test.inc"
static void check_r200_live_recoil_bit8(const gh_actor_motion *bound)
{
 uint8_t actor[0x1980]={0},saved[0x1980];
 gh_actor_model model=*bound->b.model;
 gh_boot_work work={.room=0x200};
 memcpy(actor,model.root.bytes,model.root.size<sizeof(actor)?model.root.size:sizeof(actor));
 model.root.bytes=actor;model.root.size=sizeof(actor);model.root.alias_f0=actor+0xb0;
 model.root.original_vtable214=0x4479c8;model.work=&work;
 wr(actor+0x2fc,0x02010000);wr(actor+0x564,0x21a);wr(actor+0x640,0);
 wr(actor+0x548,0x00100060);wr(actor+0x2f4,0x00010301);
 actor[0x1650]=0;wr(actor+0x17b4,80);wr(actor+0x16d0,0x04201002);
 wr(actor+0x434,0);wr(actor+0x438,0);wr(actor+0x43c,0);
 wr(actor+0x440,0x3f800000);wr(actor+0x444,0x3dcccccd);wr(actor+0x430,0x3f400000);
 memcpy(saved,actor,sizeof(saved));
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned round=0;round<4;++round){
  C(!fesetround(modes[round]));
  for(unsigned test=0;test<16;++test){
   memcpy(actor,saved,sizeof(saved));work.room=0x200;model.root.size=sizeof(actor);model.root.original_vtable214=0x4479c8;
   gh_actor_motion motion=*bound;motion.b.model=&model;motion.b.work=&work;motion.flags=0;motion.step_stage=0;
   wr(actor+0x434,8);
   switch(test){
   case 1:work.room=0x102;break;
   case 2:wr(actor+0x564,0x21b);break;
   case 3:actor[0x640]=1;break;
   case 4:actor[0x1650]=1;break;
   case 5:wr(actor+0x548,96);break;
   case 6:wr(actor+0x548,0xffff0060);break;
   case 7:actor[0x2f6]=0;break;
   case 8:actor[0x2f6]=4;break;
   case 9:actor[0x2f7]=1;break;
   case 10:wr(actor+0x17b4,79);break;
   case 11:wr(actor+0x16d0,0x04200002);break;
   case 12:model.root.original_vtable214=0x41d220;break;
   case 13:model.root.size=0x17b7;break;
   case 14:actor[0x2fe]=2;break;
   case 15:wr(actor+0x434,0x18);break;
   default:break;
   }
   uint32_t frontier=0;int ended=0;uint32_t before=rd(actor+0x430);
   gh_actor_motion_status status=gh_actor_motion_step_00157c18(&motion,.75f,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier);
   if(test)C(status==GH_ACTOR_MOTION_UNSUPPORTED&&frontier==0x157c18&&rd(actor+0x430)==before);
   else C(!status&&!frontier&&!ended&&rd(actor+0x430)!=before);
   C(fegetround()==modes[round]);
  }
 }
 /* A truncated real track table must fail without advancing time. Restoring
  * that exact borrowed view retries the pending sample, with the same rate. */
 memcpy(actor,saved,sizeof(saved));work.room=0x200;model.root.size=sizeof(actor);model.root.original_vtable214=0x4479c8;
 wr(actor+0x434,8);
 gh_actor_motion retry=*bound;retry.b.model=&model;retry.b.work=&work;retry.flags=0;retry.step_stage=0;
 const size_t complete_size=retry.motion.size;retry.motion.size=0;
 const uint32_t before=rd(actor+0x430);uint32_t frontier=0;int ended=0;
 C(gh_actor_motion_step_00157c18(&retry,.75f,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier)==GH_ACTOR_MOTION_BOUNDS);
 C(retry.step_stage==1&&rd(actor+0x430)==before);
 retry.motion.size=complete_size;
 C(gh_actor_motion_step_00157c18(&retry,1,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier)==GH_ACTOR_MOTION_BUSY&&rd(actor+0x430)==before);
 C(!gh_actor_motion_step_00157c18(&retry,.75f,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier)&&!frontier&&rd(actor+0x430)!=before);
 C(!fesetround(FE_TONEAREST));
 puts("PASS R200 live0301 sample bit8, nontrivial actual PL00 track/rate, 15 negative identities/flags, four rounding modes");
}

int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t rn,n;uint8_t*r=load(d,"st1/r100.dat",&rn),*data=load(d,"pl/pl00.dat",&n);size_t elfsize=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(elfsize);C(elf&&!gh_disc_read_boot_elf(d,0,elf,elfsize));gh_disc_close(d);gh_bundle room,bundle;gh_bundle_entry md,texture;C(!gh_bundle_open(r,rn,&room)&&!gh_bundle_open(data,n,&bundle)&&!gh_bundle_find(&bundle,"MD",0,&md)&&!gh_bundle_find(&bundle,"TM3",0,&texture));
 check_sample_indices();check_unbound_scale_suffix();
 gh_heap*heap;C(!gh_heap_create(16*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view view;C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&view));gh_boot_work work={0};gh_actor_model model={0};int original;
 C(gh_actor_model_initialize_00149738(&model,&view,&work,&pools,&md,&texture,0,0,GH_STATIC_BINARY32_REFERENCE,&original)==GH_ACTOR_MODEL_UNSUPPORTED&&model.parts_ready&&model.part_count==32); /* realmodel constructor prefix, not animation */
 gh_actor_motion_bindings b={.model=&model,.resource=data,.resource_bytes=n,.work=&work};gh_actor_motion state={0};size_t motion=rd(data+0x28),seq=rd(data+0x2c);
 C(gh_actor_motion_begin_002a8578(&state,&b,motion,seq,0)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x306200); /* cold570 zero genuinely needs effectservice */
 raw[0x570]=raw[0x571]=255;wr(model.parts[0].bytes+0x100,0x3f800000);wr(model.parts[0].bytes+0x154,0);wr(model.parts[0].alias_d0,0x42c80000);
 C(gh_actor_motion_begin_002a8578(&state,&b,motion,seq,0)==GH_ACTOR_MOTION_UNSUPPORTED&&state.frontier==0x152448&&state.detail==18&&state.stage==5&&!state.complete);
 C(!rd(model.parts[0].bytes+0x100)&&rd(model.parts[0].bytes+0x110)==0x3f800000&&rd(model.parts[0].alias_d0)!=0x42c80000&&rd(raw+0x444)==rd(raw+0x5a8)&&!rd(raw+0x428)&&!rd(raw+0x42c));
 C(state.caches[0].method==1&&state.caches[0].next_frame>0&&state.caches[0].first_value!=0);uint32_t before=rd(model.parts[0].alias_d0);wr(model.parts[0].alias_d0,0x42c80000);C(gh_actor_motion_begin_002a8578(&state,&b,motion,seq,0)==GH_ACTOR_MOTION_UNSUPPORTED&&state.detail==18&&rd(model.parts[0].alias_d0)==0x42c80000);wr(model.parts[0].alias_d0,before);
 gh_actor_motion_bindings foreign=b;foreign.resource=data+1;C(gh_actor_motion_begin_002a8578(&state,&foreign,motion,seq,0)==GH_ACTOR_MOTION_BUSY);
 gh_motion_ik_globals globals={0};C(!gh_motion_ik_globals_from_elf(&globals,elf,elfsize));C(gh_motion_ik_globals_from_elf(&globals,elf,elfsize)==GH_ACTOR_MOTION_ARGUMENT);
 uint32_t frontier;unsigned part;const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};uint8_t first_output[0x60];unsigned positive=0;
 for(unsigned round=0;round<4;round++){
  C(!fesetround(modes[round]));C(!gh_actor_motion_ik_00152448(&model,&state.motion,&globals,GH_STATIC_BINARY32_REFERENCE,&frontier,&part)&&fegetround()==modes[round]&&!frontier);
  if(!round)memcpy(first_output,model.parts[18].bytes+0x150,sizeof(first_output));else C(!memcmp(first_output,model.parts[18].bytes+0x150,sizeof(first_output)));
 }
 C(!fesetround(FE_TONEAREST));
 for(unsigned i=0;i<model.part_count;i++){
  gh_motion_track track;unsigned ctl=0;for(unsigned j=0;j<state.motion.count;j++){C(!gh_motion_track_at(&state.motion,j,&track));if(track.part==i||track.part==127){ctl=track.control&255;break;}}
  if(!ctl||i+2>=model.part_count)continue;positive++;uint8_t*a=model.parts[i].bytes,*middle=model.parts[i+1].bytes,*last=model.parts[i+2].bytes;float aa[3],bb[3],cc[3],length;memcpy(aa,a+0xc0,12);memcpy(bb,middle+0xc0,12);memcpy(cc,last+0xc0,12);
  long double l1=0,l2=0;for(unsigned j=0;j<3;j++){long double x=(long double)bb[j]-aa[j],y=(long double)cc[j]-bb[j];l1+=x*x;l2+=y*y;}memcpy(&length,a+0x158,4);C(fabsl(length-sqrtl(l1))<1e-5L);memcpy(&length,middle+0x158,4);C(fabsl(length-sqrtl(l2))<1e-5L);
  long double dir[3],side[3],up[3],norm=0;for(unsigned j=0;j<3;j++){dir[j]=(long double)aa[j]-cc[j];norm+=dir[j]*dir[j];}norm=sqrtl(norm);for(unsigned j=0;j<3;j++)dir[j]/=norm;
  /* For actualcontrol1: originalaxisZ; independent orthonormal basis.
   * inversebasis*X is (side.x,up.x,direction.x), noquat algorithm copied. */
  C(ctl==1);side[0]=-dir[1];side[1]=dir[0];side[2]=0;norm=sqrtl(side[0]*side[0]+side[1]*side[1]);side[0]/=norm;side[1]/=norm;up[0]=dir[1]*side[2]-dir[2]*side[1];up[1]=dir[2]*side[0]-dir[0]*side[2];up[2]=dir[0]*side[1]-dir[1]*side[0];
  float out[3];memcpy(out,a+0x1a0,12);C(fabsl(out[0]-side[0])<2e-5L&&fabsl(out[1]-up[0])<2e-5L&&fabsl(out[2]-dir[0])<2e-5L);
  C((rd(a+0x154)&0x6000)==0x6000&&(rd(last+0x154)&0x8000));
 }
 C(positive==2&&(rd(raw+0x250)&0x20));float previous[3];memcpy(previous,model.parts[18].bytes+0x1a0,12);globals.xaxis[0]=0;globals.xaxis[1]=1;C(!gh_actor_motion_ik_00152448(&model,&state.motion,&globals,GH_STATIC_BINARY32_REFERENCE,&frontier,&part));C(memcmp(previous,model.parts[18].bytes+0x1a0,12));C(globals.xaxis[0]==0&&globals.xaxis[1]==1); /* borrowed mutableglobal not reset */
 b.ik_globals=&globals;C(!gh_actor_motion_begin_002a8578(&state,&b,motion,seq,0)&&state.complete);C(!gh_actor_motion_begin_002a8578(&state,&b,motion,seq,0));
 gh_actor_model short_model=model;short_model.root.size=0x578;gh_actor_motion_bindings short_b=b;short_b.model=&short_model;gh_actor_motion short_state={0};C(gh_actor_motion_begin_002a8578(&short_state,&short_b,motion,seq,0)==GH_ACTOR_MOTION_ARGUMENT);
 gh_actor_motion actual_init={0};C(!gh_actor_motion_begin_002a8578(&actual_init,&b,motion,motion,0)&&actual_init.complete&&!actual_init.sequence_valid); /* raw107F58 a2==a1 MTB3 */
 wr(raw+0x410,0x12345678);wr(raw+0x3ac,0xfeedface);int ended;C(!gh_actor_motion_step_00157c18(&actual_init,1,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier)&&!ended);
 C(rd(raw+0x410)==0x12345678&&rd(raw+0x3ac)==0xfeedface); /* trueNULLSEQ skips clear */
 C(rd(raw+0x430)==0x3f800000&&rd(model.parts[1].bytes+0x100)==0xbd81a100&&rd(model.parts[1].bytes+0x104)==0xbf4c04e0&&rd(model.parts[1].bytes+0x108)==0x3d700080);
 C(rd(model.parts[18].bytes+0x100)==0xbd685900&&rd(model.parts[18].bytes+0x104)==0xbec15c20&&rd(model.parts[18].bytes+0x108)==0xbe186800); /* independent sourceendpoint oracle */
 C((rd(model.parts[18].bytes+0x154)&0x400000)&&(rd(model.parts[20].bytes+0x154)&0x200000));
 uint32_t sampled0=rd(model.parts[1].bytes+0x100);C(!gh_actor_motion_step_00157c18(&actual_init,1,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier)&&!ended&&rd(raw+0x430)==0x40000000&&rd(model.parts[1].bytes+0x100)!=sampled0);
 for(unsigned i=2;i<61;i++)C(!gh_actor_motion_step_00157c18(&actual_init,1,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier));C(ended&&raw[0x436]==1&&rd(raw+0x430)==0x3f800000);
 /* The real step just wrapped the loop to 1. A NULL sequence lacks
  * the requested sample. Supply the equivalent completed SEQ sample
  * on the same motion to test the continuation check in isolation. */
 C(!gh_actor_motion_ended_sample(&actual_init));
 {
   gh_actor_motion proof = state;
   const uint32_t prior = rd(raw + 0x41c);
   C(proof.sequence_valid && proof.motion.frames == 61 && (proof.motion.flags & 1));
   proof.sequence_time = 60;
   proof.step_dt = 1;
   memcpy(raw + 0x41c, &proof.sequence_time, 4);
   C(gh_actor_motion_ended_sample(&proof));
   proof.step_dt = .5f;
   C(!gh_actor_motion_ended_sample(&proof));
   wr(raw + 0x430, 0x3f000000);
   C(gh_actor_motion_ended_sample(&proof));
   proof.step_stage = 3;
   C(!gh_actor_motion_ended_sample(&proof));
   wr(raw + 0x430, 0x3f800000);
   wr(raw + 0x41c, prior);
 }
 work.phase569=1;C(!gh_actor_motion_step_00157c18(&actual_init,.5f,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier)&&!ended&&rd(raw+0x430)==0x3fa00000); /* phasehalf .5*.5=.25 */
 work.phase569=2;gh_actor_motion candidate=state;C(candidate.sequence_valid);
 uint32_t before_time=rd(raw+0x430);
 /* Actual cold SEQ has no effect records. Advertise one at its table offset
  * while the borrowed view ends at the header to exercise a real late error. */
 candidate.b.resource_bytes=seq+0x20;data[seq+22]=1;
 C(gh_actor_motion_step_00157c18(&candidate,0,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier)==GH_ACTOR_MOTION_BOUNDS&&frontier==0x2c7f00&&rd(raw+0x430)==before_time);
 data[seq+22]=0;candidate.b.resource_bytes=n;
 C(gh_actor_motion_step_00157c18(&candidate,1,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier)==GH_ACTOR_MOTION_BUSY&&rd(raw+0x430)==before_time);
 C(!gh_actor_motion_step_00157c18(&candidate,0,GH_STATIC_BINARY32_REFERENCE,&ended,&frontier)&&rd(raw+0x410)==0&&rd(raw+0x430)==before_time); check_r200_live_recoil_bit8(&actual_init); free(elf); C(!gh_actor_model_release(&model)&&!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));free(r);free(data);puts("PASS actualPL00 sameMTBraw107F58 candidate=>NULLSEQ, SAME32parts real158328 endpointgoldens/advancingangles,157C18 rootdelta/rate/loop61, genuineSEQzeroeffects +positiveeventfrontier; not149EB8/152A20 completion");return 0;}

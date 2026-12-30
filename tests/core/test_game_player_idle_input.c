#include "game_player_idle_input.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static void put(void*p,uint32_t v){memcpy(p,&v,4);}static uint32_t w(const void*p){uint32_t v;memcpy(&v,p,4);return v;}
typedef struct {unsigned calls;int fail;} effect;
static gh_player_frame_status create(void*o,const gh_player_frame_effect_request*r,uint32_t*f){effect*s=o;s->calls++;C(r->kind==0x2e&&r->mode==0xffffffffu&&!r->argument3&&!r->parameter_bits&&r->selector==-1);if(s->fail){*f=0x306528;return GH_PLAYER_FRAME_UNSUPPORTED;}return GH_PLAYER_FRAME_OK;}
static void check_idle_circle(gh_player_idle_input_bindings *bindings)
{
 const uint16_t rooms[]={0x100,0x103,0x104,0x200};
 uint8_t *player=bindings->frame.player->view.bytes;
 struct {uint8_t stick;uint32_t angle,flags,expected_set;uint8_t substate,variant;} cases[]={
  {0,0,0,2,11,0}, {1,0x4016cbe4u,0,2,11,0}, {1,0x4016cbe5u,0,5,11,0},
  {0,0,0x8000,0,12,2}, {1,0x4016cbe5u,0x8000,5,11,0}
 };
 for(unsigned i=0;i<sizeof(rooms)/sizeof(rooms[0]);i++){
  bindings->frame.work->room=rooms[i];
  for(unsigned j=0;j<sizeof(cases)/sizeof(cases[0]);j++){
   gh_player_idle_input input={.b=*bindings,.source_bindings=bindings,.phase=7,.bound=1};
   int result=-1;
   player[0x623]=1;player[0x61f]=cases[j].stick;
   put(player+0x608,cases[j].angle);put(player+0x15f4,cases[j].flags);
   put(player+0x5e0,0x00040003);put(player+0x2f4,0xaabbccdd);
   C(!gh_game_player_idle_input_00123938(&input,bindings,&result)&&result==1);
   C(w(player+0x2f4)==((uint32_t)cases[j].variant<<24|((uint32_t)cases[j].substate<<8)));
   C(w(player+0x5e0)==(cases[j].substate==12?0x00040003u:cases[j].expected_set<<16));
  }
 }
}
static void test_quick_turn_recovery(gh_room_pools *pools)
{
 /* 10CB10 calls 123938 after root motion. On SEQ50 the turn can
  * repeat without restarting its motion or applying 1242BC. */
 static const struct {
  uint16_t mask,pressed;
  unsigned evade,expected;
 } cases[]={
  {0x50,4,0,0x10400},{0x10,4,0,0x10400},{0x50,4,1,0x600},
  {0x10,4,1,0x10400},{0x50,5,1,0xa00},{0x50,6,1,0x800}
 };
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);++i){
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};gh_boot_work work={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(init,0,sizeof(*init));gh_game_mt_seed_0030f2b0(&init->random,7);const gh_game_mt random=init->random;
  work.room=0x103;put((uint8_t *)&work+8,cases[i].pressed);
  put(raw+0x2f4,0x10400);put(raw+0x548,0x00010064);put(raw+0x15f4,0x20);
  put(raw+0x3ac,cases[i].mask);raw[0x627]=(uint8_t)cases[i].evade;
  put(init->heat+4,0x42f00000);put(init->heat+12,0x42f00000);
  gh_player_idle_input input={0};
  gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,
    .current_player=&player.view,.auxiliary_bindings_known=1,.idle_input=&input,.take_binding_known=1},
    .targets={.pools=pools,.player=&player.view}};
  b.frame.idle_input_bindings=&b;
  gh_game_player_frame frame={.b=b.frame,.bound=1,.stage=15,.state_entry=0x10cb10,.hurt_phase=6};
  const gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&b.frame);
  C(status&&frame.stage>=16&&input.phase==100&&frame.input_result==(cases[i].expected!=0x10400)&&
    w(raw+0x2f4)==cases[i].expected&&w(raw+0x15f4)==0x420&&w(raw+0x548)==0x00010064&&
    !memcmp(&random,&init->random,sizeof(random)));
 }
 free(init);puts("PASS 10CB10 repeated quick turn, dodge mask, taunt and R2 priority");
}

static void test_reaction_triangle(gh_room_pools *pools)
{
 const int rounds[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 const uint16_t rooms[]={0x100,0x101,0x200};
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 for(unsigned room=0;room<3;++room)for(unsigned round=0;round<4;++round)for(unsigned mode=0;mode<16;++mode){
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},save[0x1f8]={0};gh_game_title_player player={0};gh_boot_work work={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));player.view.alias_f0=raw+0xb0;
  memset(init,0,sizeof(*init));gh_game_mt_seed_0030f2b0(&init->random,17);const gh_game_mt random=init->random;
  work.room=rooms[room];put(raw+0x2f4,0x00010101);put(raw+0x548,0x00170064);put(raw+0x15f4,mode==6?0x8020:0x20);
  put(raw+0x5e0,mode==1?1u:0x00010001u);raw[0x622]=2;
  const uint16_t seq=mode==2?0x70:mode==4?0x40:0x50;memcpy(raw+0x3ac,&seq,2);
  put(save+0x1f4,mode==3?2:1);
  if(mode==5)raw[0x623]=1;
  if(mode==7||mode==10)raw[0x624]=1;
  if(mode==8||mode>=11){
   /* Recovering with R2 and a buffered attack. Check the threshold,
    * the already-active bypass and unrelated fresh edges separately. */
   put((uint8_t *)&work+8,mode==14?1:mode==15?4:mode==13?0x82:2);
   put(init->heat+4,mode==11?0x42ee0000u:0x42f00000u);
   put(init->heat+12,0x42f00000u);put(init->heat+0x14,9);
   init->heat[0x10]=(uint8_t)(mode==12);
   if(mode==13){raw[0x621]=3;raw[0x624]=1;save[0xa8]=2;put(raw+0x2f4,0x01010401u);}
  }
  if(mode==10)save[0xa8]=2;
  gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,
   .current_player=&player.view,.auxiliary_bindings_known=1,.save={mode==9?NULL:save,mode==9?0:sizeof(save)}},
   .targets={.pools=pools,.player=&player.view}};
  gh_player_idle_input call={0};int result=17;
  C(!fesetround(rounds[round]));feclearexcept(FE_ALL_EXCEPT);feraiseexcept(FE_DIVBYZERO);const int exceptions=fetestexcept(FE_ALL_EXCEPT);
  gh_player_frame_status status=gh_game_player_reaction_input_active_00123acc(&call,&b,&result);
  if(mode==8||mode==13){
   C(!status&&result==1&&call.phase==100&&w(raw+0x2f4)==0x800&&
     w(init->heat+0x14)==1&&!init->heat[0x10]&&(w(raw+0x15f4)&0x400u));
   if(mode==13)C(raw[0x621]==3&&raw[0x624]==1&&save[0xa8]==2);
  }else if(mode==11||mode==12){
   C(!status&&!result&&call.phase==100&&w(raw+0x2f4)==0x00010101&&
     w(init->heat+0x14)==(mode==11?0u:9u)&&init->heat[0x10]==(mode==12));
  }else if(mode==4||mode==6){
   C(status==(mode==4?GH_PLAYER_FRAME_ARGUMENT:GH_PLAYER_FRAME_UNSUPPORTED)&&
     call.frontier==(mode==6?0x123f44u:0x123accu)&&result==17&&w(raw+0x2f4)==0x00010101);
   const uint32_t flags=w(raw+0x15f4);const unsigned phase=call.phase;
   C(gh_game_player_reaction_input_active_00123acc(&call,&b,&result)==status&&
     w(raw+0x15f4)==flags&&call.phase==phase&&w(raw+0x2f4)==0x00010101);
  }else if(mode==10){
   C(!status&&result==1&&call.phase==100&&w(raw+0x2f4)==0x2b00&&save[0xa8]==2&&raw[0x624]==1);
  }else if(mode==0||mode==7||mode==9||mode==14||mode==15){
   C(!status&&!result&&call.phase==100&&w(raw+0x2f4)==0x00010101&&w(raw+0x5e0)==0x00010001);
  }else C(!status&&result==1&&call.phase==100&&w(raw+0x2f4)==0x0b00&&w(raw+0x5e0)==(mode==5?0x00020000u:0x00010000u));
  C(w(raw+0x548)==0x00170064&&!w(raw+0x54c)&&raw[0x622]==2&&
    !memcmp(&random,&init->random,sizeof(random))&&fegetround()==rounds[round]&&fetestexcept(FE_ALL_EXCEPT)==exceptions);
 }
 C(!fesetround(FE_TONEAREST));free(init);
 puts("PASS actual hurt SEQ50 buffered Triangle mode1: fresh R2 release and fallback, exhausted/no-save return0, new-set/under-limit/SEQ20 attack, face priority over turn and taunt, suffix retry, unchanged HP/cooldown/MT and4FEnv across3 rooms");
}

static gh_player_init_status strike_bind(void *opaque,const gh_player_motion_request *motion,uint32_t *pc)
{
 unsigned *calls=opaque;
 C(motion->motion_offset==746016&&motion->sequence_candidate_offset==751136&&
   motion->blend_frames==3&&!motion->start_frame_bits&&!motion->flags&&motion->release_previous_sequence);
 if(!calls[0]++){*pc=0x306200;return GH_PLAYER_INIT_UNSUPPORTED;}
 return GH_PLAYER_INIT_OK;
}
static gh_player_frame_status strike_step(void *opaque,const gh_player_motion_request *motion,
 int *ended,uint32_t *pc)
{
 unsigned *calls=opaque;
 C(motion->player&&motion->resource&&motion->work);
 if(!calls[1]++){*pc=0x157c18;return GH_PLAYER_FRAME_UNSUPPORTED;}
 *ended=0;return GH_PLAYER_FRAME_OK;
}
static void test_evade_strike(gh_room_pools *pools)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 for(unsigned i=0;i<3;i++){
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},resource[0x1b8]={0};gh_game_title_player player={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(init,0,sizeof(*init));gh_game_mt_seed_0030f2b0(&init->random,17);const gh_game_mt random=init->random;
  gh_boot_work work={.room=0x103};unsigned calls[2]={0};
  put(resource+0x1ac,746016);put(resource+0x1b0,751008);put(resource+0x1b4,751136);
  put(raw+0x2f4,0xd00);put(raw+0x548,i?0x64:0x80064);put(raw+0x5e0,0x10001);
  put(raw+0x600,i==2?0x7fc00000:0x3f99999a);
  gh_player_idle_input_bindings input={.targets={.pools=pools,.player=&player.view}};
  gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,.current_player=&player.view,
   .idle_input_bindings=&input,.resource=resource,.resource_bytes=sizeof(resource)-(i==1),
   .motion_context=calls,.initialize_motion=strike_bind,.advance_motion=strike_step};
  gh_game_player_frame frame={.b=b,.stage=15,.state_entry=0x10e230,.bound=1};
  gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&b);
  C(w(raw+0x548)==(i?0x10064u:0x80064u)&&w(raw+0x15f4)==0x40000u&&
    !w(raw+0x5e0)&&w(raw+0x2f4)==0xd00&& !calls[1]);
  if(i){
   C(status==(i==1?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_NUMERIC)&&
     frame.frontier==(i==1?0x2a8578:0x10e3b4)&&!calls[0]&&!w(raw+0x1660));
  }else{
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x306200&&calls[0]==1);
   for(unsigned j=0;j<2;j++)C(w(raw+0x1660+4*j)==2&&w(raw+0x1668+4*j)==9&&
    w(raw+0x1670+4*j)==0x18&&!w(raw+0x1678+4*j));
   C(w(raw+0x1680)==0xa000a);
   C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x157c18&&
     calls[0]==2&&calls[1]==1&&w(raw+0x2f4)==0x10d00&&(w(raw+0x568)&65535)==49&&raw[0x1603]==2&&
     w(raw+0x15b0)==1&&!w(raw+0x15b4)&&w(raw+0x15b8)==1&&w(raw+0x15c0)==0x3f800000);
   C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x123938&&
     calls[0]==2&&calls[1]==2&&(w(raw+0x568)&65535)==49);
  }
  C(!memcmp(&random,&init->random,sizeof(random)));
 }
 free(init);puts("PASS 10E230 forward evade strike 1AC/1B4, two Give18, retry, short row and numeric rejection");
}
static void test_forward_evade_triangle(gh_room_pools *pools)
{
 /* R103 tick 6500. PL00+622 is still buffered on SEQ50 and +15F4 has
  * the active forward evade window. The special keeps +5E0/+5E2. */
 static const struct {uint32_t flags;uint16_t seq;uint32_t state,pc;} cases[]={
  {0x10420,0x50,0xd00,0},{0x30420,0x50,0xd00,0},
  {0x10420,0x40,0x10700,0},{0x420,0x50,0xb00,0},
  {0x18420,0x50,0x10700,0x123f44},{0x20420,0x50,0x10700,0x123f44}
 };
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);i++){
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(init,0,sizeof(*init));gh_game_mt_seed_0030f2b0(&init->random,17);const gh_game_mt random=init->random;
  gh_boot_work work={.room=0x103};put((uint8_t*)&work+4,16);put((uint8_t*)&work+8,16);
  put(raw+0x2f4,0x10700);put(raw+0x548,0x00080064);put(raw+0x5e0,1);
  put(raw+0x15f4,cases[i].flags);raw[0x622]=3;memcpy(raw+0x3ac,&cases[i].seq,2);
  gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,
   .current_player=&player.view,.auxiliary_bindings_known=1},.targets={.pools=pools,.player=&player.view}};
  gh_player_idle_input call={0};int result=17;
  const gh_player_frame_status status=gh_game_player_dodge_input_00123938(&call,&b,&result);
  if(cases[i].pc){
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&call.frontier==cases[i].pc&&result==17);
   C(gh_game_player_dodge_input_00123938(&call,&b,&result)==status&&call.frontier==cases[i].pc);
  }else C(!status&&call.phase==100&&result==(cases[i].state!=0x10700));
  C(w(raw+0x2f4)==cases[i].state&&w(raw+0x5e0)==(cases[i].state==0xb00?0x10000u:1u)&&
    raw[0x622]==3&&w(raw+0x548)==0x00080064&&!memcmp(&random,&init->random,sizeof(random)));
 }
 free(init);puts("PASS forward evade Triangle SEQ50 to 0D00, closed window, flag priority, retry and preserved combo/HP/MT");
}
static void test_forward_evade_square(gh_room_pools *pools){
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 for(unsigned trial=0;trial<4;++trial){
  memset(init,0,sizeof(*init));gh_game_mt_seed_0030f2b0(&init->random,17);gh_game_mt random=init->random;
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},save[GH_CORE_SAVE_BYTES]={0};gh_game_title_player player={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  gh_boot_work work={.room=0x101};put(raw+0x2f4,0x00010700);put(raw+0x548,0x00640064);
  put(raw+0x15f4,0x20);raw[0x621]=3;put(raw+0x5e0,trial==2?4:1);put(save+0x1d0,4);
  const uint16_t seq=trial==1?0x70:trial==3?0x40:0x50;memcpy(raw+0x3ac,&seq,2);
  gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,
   .current_player=&player.view,.auxiliary_bindings_known=1,.save={save,sizeof(save)}},.targets={.pools=pools,.player=&player.view}};
  gh_player_idle_input call={0};int result=17;
  gh_player_frame_status status=gh_game_player_dodge_input_00123938(&call,&b,&result);
  C(!status&&result==(trial==0||trial==1)&&w(raw+0x2f4)==(trial==0||trial==1?0xb00u:0x10700u));
  C(w(raw+0x548)==0x00640064&&!memcmp(&random,&init->random,sizeof(random)));
 }
 free(init);puts("PASS original forward evade Square: bit10 combo readiness/bit20/exhausted set and closed bit40-only, unchanged HP/MT");
}
static void test_mode_one_closed_attack_window(gh_room_pools *pools)
{
 const uint16_t rooms[]={0x100,0x101,0x102,0x103,0x104,0x200};
 const unsigned states[]={6,7,8,9,10};
 const int rounds[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);unsigned vectors=0;
 for(unsigned room=0;room<6;++room)for(unsigned state=0;state<5;++state)
 for(unsigned round=0;round<4;++round)for(unsigned buttons=1;buttons<16;++buttons){
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};gh_boot_work work={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(init,0,sizeof(*init));gh_game_mt_seed_0030f2b0(&init->random,7);const gh_game_mt random=init->random;
  work.room=rooms[room];const uint32_t initial=0x10000u|(states[state]<<8);
  put(raw+0x2f4,initial);put(raw+0x548,0x00640064);put(raw+0x15f4,0x10);
  put(raw+0x5e0,0x00030002);const uint16_t seq=0x1040;memcpy(raw+0x3ac,&seq,2);
  raw[0x621]=(buttons&1)?3:0;raw[0x622]=(buttons&2)?3:0;
  raw[0x623]=(buttons&4)?3:0;raw[0x624]=(buttons&8)?3:0;
  put((uint8_t*)&work+8,0x80u|((buttons&2)?1u:0u)|((buttons&4)?2u:0u)|((buttons&8)?4u:0u));
  put(init->heat,0x42f00000);put(init->heat+4,0x42f00000);put(init->heat+12,0x42f00000);init->heat[0x10]=1;
  gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,
    .current_player=&player.view,.auxiliary_bindings_known=1},.targets={.pools=pools,.player=&player.view}};
  gh_player_idle_input call={0};int result=17;
  C(!fesetround(rounds[round]));feclearexcept(FE_ALL_EXCEPT);feraiseexcept(FE_DIVBYZERO);
  const int exceptions=fetestexcept(FE_ALL_EXCEPT);
  if(room==2&&states[state]==8&&!round&&buttons==1){
   b.frame.auxiliary_bindings_known=0;
   C(gh_game_player_dodge_input_00123938(&call,&b,&result)==GH_PLAYER_FRAME_UNSUPPORTED&&
     call.frontier==0x1240f8&&result==17&&w(raw+0x2f4)==initial&&raw[0x621]==3);
   /* Bound input owns a copied binding: retry with the missing capability
    * supplied to that same invocation, preserving its source identity. */
   call.b.frame.auxiliary_bindings_known=1;b.frame.auxiliary_bindings_known=1;
  }
  C(!gh_game_player_dodge_input_00123938(&call,&b,&result)&&!result&&call.phase==100&&
    w(raw+0x2f4)==initial&&w(raw+0x5e0)==0x00030002&&w(raw+0x15f4)==0x510&&
    raw[0x621]==((buttons&1)?3:0)&&raw[0x622]==((buttons&2)?3:0)&&
    raw[0x623]==((buttons&4)?3:0)&&raw[0x624]==((buttons&8)?3:0)&&
    w(raw+0x548)==0x00640064&&w(init->heat+4)==0x42f00000&&init->heat[0x10]==1&&
    !memcmp(&random,&init->random,sizeof(random))&&fegetround()==rounds[round]&&fetestexcept(FE_ALL_EXCEPT)==exceptions);
  ++vectors;
 }
 C(!fesetround(FE_TONEAREST));free(init);
 printf("PASS original mode1 SEQ1040 closed attack window: %u early face-button vectors retain buffers/state/Heat/MT and FEnv across rooms/callers\n",vectors);
}
static void test_heat_transition_early_square(gh_room_pools *pools)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 const unsigned rooms[]={0x102,0x106};
 for(unsigned room=0;room<2;++room)for(unsigned finishing=0;finishing<2;++finishing){
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};gh_boot_work work={.room=rooms[room]};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));memset(init,0,sizeof(*init));
  const uint32_t initial=finishing?0x00010900u:0x00010800u;
  put(raw+0x2f4,initial);put(raw+0x548,0x00640064);put(raw+0x15f4,0x10);
  raw[0x621]=3;put((uint8_t*)&work+8,128);const uint16_t seq=0x1040;memcpy(raw+0x3ac,&seq,2);
  put(init->heat,0x42f00000);put(init->heat+4,0x42f00000);put(init->heat+12,0x42f00000);init->heat[0x10]=1;
  gh_game_mt_seed_0030f2b0(&init->random,7);const gh_game_mt random=init->random;
  gh_player_idle_input input={0};
  gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,
    .current_player=&player.view,.auxiliary_bindings_known=1,.idle_input=&input,.take_binding_known=1},
    .targets={.pools=pools,.player=&player.view}};
  b.frame.idle_input_bindings=&b;
  /* Finite continuation after the genuine caller's completed sample/root
   * services. Subsequent post-state capability remains a separate boundary. */
  gh_game_player_frame frame={.b=b.frame,.bound=1,.stage=15,
    .state_entry=finishing?0x1142e0:0x114120,.hurt_phase=9};
  const uint32_t saved_type = w(raw + 0x2fc) & 0xffffu;
  put(raw + 0x2fc, saved_type | 0x01000000u);
  for (unsigned bad = 0; bad < 3; ++bad) {
    gh_game_player_frame trial = frame;
    gh_title_player_view wrong = player.view;
    if (bad == 0)
      put(raw + 0x2fc, saved_type | 0x02000000u);
    if (bad == 1)
      put(raw + 0x214, 0x41b598u);
    if (bad == 2) {
      wrong.bytes = raw + 1;
      trial.b.current_player = &wrong;
    }
    const gh_player_frame_status rejected = gh_game_player_frame_00108ab0(&trial, &trial.b);
    C(rejected == GH_PLAYER_FRAME_UNSUPPORTED && trial.frontier == trial.state_entry &&
      trial.hurt_phase == 9 && !input.phase && w(raw + 0x2f4) == initial &&
      !memcmp(&random, &init->random, sizeof(random)));
    put(raw + 0x2fc, saved_type | 0x01000000u);
    put(raw + 0x214, player.view.original_vtable214);
  }
  const gh_player_frame_status status=gh_game_player_frame_00108ab0(&frame,&b.frame);
  C(status&&frame.stage>=16&&frame.hurt_phase==10&&!frame.input_result&&
    input.phase==100&&frame.frontier!=0x123acc&&w(raw+0x2f4)==initial&&raw[0x621]==3&&
    (w(raw+0x3ac)&0xffffu)==0x1840&&w(raw+0x674)==0x3d4ccccd&&
    w(init->heat+4)==0x42f00000&&init->heat[0x10]==1&&!memcmp(&random,&init->random,sizeof(random)));
 }
 free(init);
 puts(
     "PASS PL00 Heat start/end owner checks and INPUT continuations retain early Square and finish input before the independent post-state boundary");
}
static void test_reaction_square_rooms(gh_room_pools *pools)
{
 const uint16_t rooms[]={0x100,0x101,0x103,0x104,0x200};
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 for(unsigned room=0;room<5;++room)for(unsigned state=6;state<=7;++state)
 for(unsigned variant=0;variant<4;++variant)for(unsigned trial=0;trial<19;++trial){
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},save[GH_CORE_SAVE_BYTES]={0};gh_game_title_player player={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(init,0,sizeof(*init));gh_game_mt_seed_0030f2b0(&init->random,17);const gh_game_mt random=init->random;
  gh_boot_work work={.room=rooms[room]};const uint32_t initial=trial==10?0u:(variant<<24)|0x10000u|(state<<8);
  put(raw+0x2f4,initial);put(raw+0x548,0x00640005);put(raw+0x15f4,0x20);
  raw[0x621]=trial==4?0:2;raw[0x622]=trial==5;raw[0x623]=trial==6;raw[0x624]=trial==7;
  put(raw+0x5e0,trial==2?4:1);put(save+0x1d0,4);
  if(trial>=14){
   /* The R103 backflip reached 123ACC with 621=1 and 623=3. */
   raw[0x621]=trial==18?0:1;raw[0x622]=trial==17?2:0;raw[0x623]=3;
   if(trial==15||trial==16){put(raw+0x5e0,0x20001);put(save+0x218,1);}
  }
  const uint16_t seq=trial==1||trial==16?0x70:trial==3?0x40:trial==11?0x10:0x50;memcpy(raw+0x3ac,&seq,2);
  put(&work,variant&1u?0x4000:0);put((uint8_t *)&work+8,trial==8?1:trial==9?4:trial>=14?0x800040:0);
  gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,
   .current_player=&player.view,.auxiliary_bindings_known=trial!=12,
   .aux_698=trial==13?&player.view:NULL,.save={save,sizeof(save)}},
   .targets={.pools=pools,.player=&player.view}};
  gh_player_idle_input call={0};int result=17;
  const gh_player_frame_status status=gh_game_player_dodge_input_00123938(&call,&b,&result);
  const int denied=trial==12||trial==13;
  if(denied)C(status==GH_PLAYER_FRAME_UNSUPPORTED&&call.frontier==0x123b14u&&result==17&&w(raw+0x2f4)==initial);
  /* 123FCC sees slot 1 of 4 before the movement fallback. */
  else if(trial==8||trial==9)C(!status&&result&&call.phase==100&&w(raw+0x2f4)==0xb00u&&
      w(raw+0x5e0)==1&&raw[0x621]==2&&(w(raw+0x15f4)&0x400u));
  else if(trial==7)C(!status&&result&&call.phase==100&&w(raw+0x2f4)==0xb00u&&
     raw[0x624]==1&&raw[0x621]==2&&!save[0xa8]);
  else if(trial>=14)C(!status&&call.phase==100&&result==(trial!=15)&&
     w(raw+0x2f4)==(trial==15?initial:0xb00u)&&w(raw+0x5e0)==(trial==15?0x20001u:0x20000u)&&
     raw[0x623]==3&&raw[0x621]==(trial==18?0:1)&&w((uint8_t *)&work+8)==0x800040);
  else if(trial==5||trial==6)C(!status&&result==1&&w(raw+0x2f4)==0xb00u&&
     w(raw+0x5e0)==(trial==5?0x10000u:0x20000u)&&raw[0x621]==2);
  else {
    const int ready = trial == 0 || trial == 1 || trial == 10 || trial == 11;
    C(!status && result == ready && w(raw + 0x2f4) == (ready ? 0xb00u : initial));
  }
  C(w(raw+0x548)==0x00640005&&!w(raw+0x54c)&&!memcmp(&random,&init->random,sizeof(random)));
 }
 free(init);puts("PASS original dodge and forward evade in five rooms, overlapping 623/622/621 priority, SEQ10/20 gates and unchanged HP/MT");
}

static gh_player_frame_status r2_modal_probe(void *context,const gh_title_player_view *player,uint32_t *pc)
{
 unsigned *calls=context;(void)player;*pc=0x2c2b58;
 return (*calls)++?GH_PLAYER_FRAME_OK:GH_PLAYER_FRAME_UNSUPPORTED;
}
static void test_mode_one_r2(gh_room_pools *pools)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 const int rounds[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned round=0;round<4;++round)for(unsigned mode=0;mode<14;++mode){
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};gh_boot_work work={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(init,0,sizeof(*init));gh_game_mt_seed_0030f2b0(&init->random,4);const gh_game_mt random=init->random;
  work.room=mode==12?0x700:0x100;unsigned probes=0;
  gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,
   .current_player=&player.view,.auxiliary_bindings_known=1,.door_probe=r2_modal_probe,.door_context=&probes},
   .targets={.pools=pools,.player=&player.view}};
  put(raw+0x2f4,mode==8||mode==10?0:0x01010600);put(raw+0x548,0x00010064);
  put(raw+0x15f4,mode==5?0x10:0x20);
  const uint16_t seq=mode==1||mode==9?0x10:mode==2?0x40:mode==7?0:0x50;
  memcpy(raw+0x3ac,&seq,2);put((uint8_t *)&work+8,mode==3?0:mode==6?1:mode==13?3:2);
  if(mode==9||mode==10)put((uint8_t *)&work+0x5d8,0x02000000);
  put(init->heat,0x42f00000);put(init->heat+4,mode==4?0x42ee0000:0x42f00000);
  put(init->heat+12,mode==11?0x7fc00000:0x42f00000);put(init->heat+0x14,9);
  init->heat[0x10]=(uint8_t)(mode==5);
  gh_player_idle_input call={0};int result=17;
  C(!fesetround(rounds[round]));feclearexcept(FE_ALL_EXCEPT);feraiseexcept(FE_DIVBYZERO);
  const int exceptions=fetestexcept(FE_ALL_EXCEPT);
  gh_player_frame_status status=gh_game_player_dodge_input_00123938(&call,&b,&result);
  if(mode==12){
   /* The R700 query now reaches the missing scene manager. */
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&call.frontier==0x2c2638u&&result==17);
   C(w(raw+0x2f4)==0x01010600&&!probes);
  }else if(mode==6){
   C(!status&&result==1&&call.phase==100&&w(raw+0x2f4)==0xa00&&w(init->heat+0x14)==9);
  }else if(mode==9){
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&call.frontier==0x2c2b58&&call.phase==4&&probes==1&&
     w(init->heat+0x14)==9&&w(raw+0x2f4)==0x01010600&&result==17);
   C(!gh_game_player_dodge_input_00123938(&call,&b,&result)&&result==1&&probes==2&&
     !w(raw+0x2f4)&&w(init->heat+0x14)==9);
  }else if(mode==11){
   C(status==GH_PLAYER_FRAME_NUMERIC&&call.frontier==0x2a9bc0&&call.phase==4&&result==17);
   put(init->heat+12,0x42f00000);
   C(!gh_game_player_dodge_input_00123938(&call,&b,&result)&&result==1&&
     w(raw+0x2f4)==0x800&&w(init->heat+0x14)==1);
  }else if(mode==0||mode==1||mode==8||mode==13){
   C(!status&&result==1&&w(raw+0x2f4)==0x800&&w(init->heat+0x14)==1&&!init->heat[0x10]);
  }else{
   C(!status&&!result&&w(raw+0x2f4)==(mode==10?0u:0x01010600u));
   C(w(init->heat+0x14)==(mode==4?0u:mode==5?2u:9u));
  }
  C(w(raw+0x548)==0x00010064&&!w(raw+0x54c)&&
    w(init->heat+4)==(mode==4?0x42ee0000u:0x42f00000u)&&
    init->heat[0x10]==(mode==5)&&!memcmp(&random,&init->random,sizeof(random))&&
    fegetround()==rounds[round]&&fetestexcept(FE_ALL_EXCEPT)==exceptions);
 }
 C(!fesetround(FE_TONEAREST));free(init);
 puts("PASS original mode1 R2: bit10/50 readiness and packed0 owner, bit40-only/noedge/unready/active fallthrough, modal+numeric retry, unchanged1HP/gauge/MT and4FEnv");
}
static void test_buffered_roulette(gh_room_pools *pools)
{
 const int rounds[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 for(unsigned round=0;round<4;++round)for(unsigned mode=0;mode<14;++mode){
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},save[0x1f8]={0};
  gh_game_title_player player={0};gh_boot_work work={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(init,0,sizeof(*init));gh_game_mt_seed_0030f2b0(&init->random,83);
  const gh_game_mt random=init->random;
  work.room=0x103;put(raw+0x2f4,0x01010600);put(raw+0x548,0x00090064);
  put(raw+0x15f4,0x20);put(raw+0x5e0,1);
  const uint16_t seq=mode==1||mode==6?0x10:mode==2?0x40:0x50;
  memcpy(raw+0x3ac,&seq,2);
  raw[0x624]=mode==13?0:3;
  if(mode==6||mode==12)raw[0x627]=1;
  if(mode==7||mode==8)raw[0x622]=2;
  const unsigned pressed=mode==1?0:mode==3||mode==11?10:mode==10?12:8;
  put((uint8_t *)&work+8,pressed);
  put(init->heat,0x42f00000);put(init->heat+4,mode==3?0x42f00000:0x42ee0000);
  put(init->heat+12,0x42f00000);put(save+0x1f4,1);
  const uint8_t stock=mode==5||mode==6||mode==8||mode==10||mode==12?0:1;
  save[0xa8]=stock;
  gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,
   .current_player=&player.view,.auxiliary_bindings_known=1,
   .save={mode==9?NULL:save,mode==4?0xa8:sizeof(save)}},
   .targets={.pools=pools,.player=&player.view}};
  gh_player_idle_input call={0};int result=17;
  C(!fesetround(rounds[round]));feclearexcept(FE_ALL_EXCEPT);feraiseexcept(FE_DIVBYZERO);
  const int exceptions=fetestexcept(FE_ALL_EXCEPT);
  gh_player_frame_status status=gh_game_player_dodge_input_00123938(&call,&b,&result);
  if(mode==4||mode==9){
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&call.frontier==0x1fac58&&call.phase==4&&result==17);
   C(gh_game_player_dodge_input_00123938(&call,&b,&result)==status&&w(raw+0x2f4)==0x01010600);
  }else if(mode==2||mode==5||mode==6||mode==13){
   C(!status&&!result&&call.phase==100&&w(raw+0x2f4)==0x01010600);
   C(w(raw+0x15f4)==(mode==6?0x420u:0x520u));
  }else{
   const unsigned action=mode==3?8:mode==8?11:mode==10?4:mode==12?6:0x2b;
   C(!status&&result==1&&call.phase==100&&w(raw+0x2f4)==(action<<8));
  }
  C(save[0xa8]==stock&&raw[0x624]==(mode==13?0:3)&&w(raw+0x548)==0x00090064&&
    w((uint8_t *)&work+8)==pressed&&!memcmp(&random,&init->random,sizeof(random))&&
    fegetround()==rounds[round]&&fetestexcept(FE_ALL_EXCEPT)==exceptions);
 }
 C(!fesetround(FE_TONEAREST));free(init);
 puts("PASS mode1 buffered R1 gates, R2 priority, stock/face/evade fallback and short-save retry");
}
static void test_dodge_triangle(gh_room_pools *pools)
{
 const uint16_t rooms[]={0x100,0x101,0x103,0x104,0x200};
 const int rounds[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);
 for(unsigned room=0;room<5;++room)for(unsigned round=0;round<4;++round)for(unsigned mode=0;mode<11;++mode){
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},save[0x1f8]={0};gh_game_title_player player={0};gh_boot_work work={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
  memset(init,0,sizeof(*init));gh_game_mt_seed_0030f2b0(&init->random,31);const gh_game_mt random=init->random;
  put(init->heat,0x42c80000);put(init->heat+4,0x42480000);put(init->heat+12,0x41c80000);
  work.room=rooms[room];put(raw+0x2f4,0x01010600);put(raw+0x548,0x000a0064);put(raw+0x160c,11);
  put(raw+0x15f4,mode==7?0x38010:0x10);put(raw+0x5e0,mode==1||mode==2||mode==8||mode==9?0x00010001:1);
  raw[0x622]=3;const uint16_t seq=mode==2?0x70:mode==4?0x40:0x50;memcpy(raw+0x3ac,&seq,2);
  if(mode==5)raw[0x623]=1;
  put((uint8_t *)&work+4,16);put((uint8_t *)&work+8,mode==6?1:mode==3?16:0);
  put(save+0x1f4,mode==9?2:1);
  gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,.current_player=&player.view,
   .auxiliary_bindings_known=1,.save={mode==8?NULL:save,mode==8?0:sizeof(save)}},
   .targets={.pools=pools,.player=&player.view}};
  gh_player_idle_input call={0};int result=17;
  C(!fesetround(rounds[round]));feclearexcept(FE_ALL_EXCEPT);feraiseexcept(FE_DIVBYZERO);const int exceptions=fetestexcept(FE_ALL_EXCEPT);
  const gh_player_frame_status status=gh_game_player_dodge_input_00123938(&call,&b,&result);
  if(mode==7){
   C(status==GH_PLAYER_FRAME_UNSUPPORTED&&call.frontier==0x123f44u&&
     result==17&&w(raw+0x2f4)==0x01010600);
   C(gh_game_player_dodge_input_00123938(&call,&b,&result)==status&&w(raw+0x2f4)==0x01010600);
  }else if(mode==1||mode==4||mode==8)C(!status&&!result&&call.phase==100&&w(raw+0x2f4)==0x01010600);
  else C(!status&&result==1&&call.phase==100&&w(raw+0x2f4)==0x0b00&&w(raw+0x5e0)==(mode==5?0x00020000u:0x00010000u));
  C(w(raw+0x548)==0x000a0064&&w(raw+0x160c)==11&&!w(raw+0x54c)&&raw[0x622]==3&&w(init->heat+4)==0x42480000&&
    w((uint8_t *)&work+4)==16&&w((uint8_t *)&work+8)==(mode==6?1u:mode==3?16u:0u)&&
    !memcmp(&random,&init->random,sizeof(random))&&fegetround()==rounds[round]&&fetestexcept(FE_ALL_EXCEPT)==exceptions);
 }
 C(!fesetround(FE_TONEAREST));free(init);
 puts("PASS shared mode1 SEQ50 buffered Triangle3 in5 rooms: fresh-edge/held distinction, original set limit/SEQ20, strict inputs, unchanged10HP/residual11/MT and4FEnv");
}
#include "player_attack_height_fixture.inc"
int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t index;gh_disc_entry entry;C(!gh_disc_find(d,"st1/r100.dat",&index)&&!gh_disc_entry_at(d,index,&entry));uint8_t*data=malloc((size_t)entry.size);C(data&&!gh_disc_read(d,index,0,data,(size_t)entry.size));gh_disc_close(d);gh_bundle room;C(!gh_bundle_open(data,(size_t)entry.size,&room));gh_heap*heap;C(!gh_heap_create(16*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));gh_game_init_state*init=calloc(1,sizeof(*init));C(init);uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_game_title_player player={0};C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));gh_boot_work work={0};uint8_t*wb=(uint8_t*)&work;wb[0x5b1]=1;effect fx={0,1};gh_player_idle_input_bindings b={.frame={.player=&player,.work=&work,.init=init,.current_player=&player.view,.auxiliary_bindings_known=1,.effect_create=create,.effect_context=&fx},.targets={.pools=&pools,.player=&player.view}};put(init->heat,0x42c80000);put(init->heat+12,0x42480000);int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned i=0;i<4;i++){memset(raw+0x2f4,0,4);put(raw+0x15f4,0);init->heat[0x10]=0;fx.calls=0;fx.fail=1;gh_player_idle_input s={0};int result=17;C(!fesetround(modes[i]));feclearexcept(FE_ALL_EXCEPT);feraiseexcept(FE_DIVBYZERO);int except=fetestexcept(FE_ALL_EXCEPT);C(gh_game_player_idle_input_00123938(&s,&b,&result)==GH_PLAYER_FRAME_UNSUPPORTED&&s.frontier==0x306528&&s.phase==2&&fx.calls==1&&result==17&&(w(raw+0x15f4)&0x20));C(gh_game_player_idle_input_00123938(&s,&b,&result)==GH_PLAYER_FRAME_UNSUPPORTED&&fx.calls==2&&s.phase==2);fx.fail=0;C(!gh_game_player_idle_input_00123938(&s,&b,&result)&&!result&&fx.calls==3&&s.phase==100&&!s.pickup.handle&&!s.interaction.handle&&(w(raw+0x15f4)&0x500)==0x500&&fegetround()==modes[i]&&fetestexcept(FE_ALL_EXCEPT)==except);C(gh_game_player_idle_input_00123938(&s,&b,&result)==GH_PLAYER_FRAME_BUSY&&fx.calls==3);}
 C(!fesetround(FE_TONEAREST));gh_player_idle_input persistent={0};persistent.pickup.handle=77;C(!gh_player_idle_input_begin(&persistent)&&persistent.pickup.handle==77);put(raw+0x15f4,0x10);put(init->heat+4,0x41200000);put(init->heat+8,0x41200000);put(init->heat+12,0x40400000);init->heat[0x10]=1;gh_player_idle_input depleted={0};int result=17;C(!gh_game_player_idle_input_00123938(&depleted,&b,&result)&&result==1&&!init->heat[0x10]&&w(init->heat+8)==0x40e00000&&raw[0x2f5]==9&&w(raw+0x54c)==0x40400000);memset(raw+0x2f4,0,4);put(raw+0x15f4,0x20);put(init->heat+4,0x42c80000);put(init->heat+12,0x42480000);put(wb+8,2);gh_player_idle_input activate={0};C(!gh_game_player_idle_input_00123938(&activate,&b,&result)&&result==1&&raw[0x2f5]==8&&w(init->heat+0x14)==1);put(wb+8,0);memset(raw+0x2f4,0,4);raw[0x627]=1;gh_player_idle_input dodge={0};C(!gh_game_player_idle_input_00123938(&dodge,&b,&result)&&result==1&&raw[0x2f5]==6&&!raw[0x2f7]);raw[0x627]=0;memset(raw+0x2f4,0,4);raw[0x2f5]=1;put(wb+0x5d8,0x2000000);uint16_t hp=1;memcpy(raw+0x54a,&hp,2);gh_player_idle_input modal={0};result=17;C(gh_game_player_idle_input_00123938(&modal,&b,&result)==GH_PLAYER_FRAME_UNSUPPORTED&&modal.frontier==0x2c2b58&&result==17&&raw[0x2f5]==1);put(init->enemies+0x514,1);C(!gh_game_player_idle_input_00123938(&modal,&b,&result)&&result==1&&!raw[0x2f5]&&(w(raw+0x15f4)&0x100));/* A bounded caller continuation fixture starts AFTER real Step/rootdelta;
  * it tests ordering, not a claim that the full108AB0 frame completed. */
 put(wb+0x5d8,0);put(init->enemies+0x514,0);memset(raw+0x2f4,0,4);memset(raw+0x54a,0,2);put(raw+0x15f4,0x20);gh_player_idle_input input_owner={0};b.frame.idle_input=&input_owner;b.frame.idle_input_bindings=&b;b.frame.take_binding_known=1;gh_game_player_frame caller={.b=b.frame,.stage=15,.state_entry=0x10be18,.idle_phase=9,.bound=1};C(gh_game_player_frame_00108ab0(&caller,&b.frame)==GH_PLAYER_FRAME_UNSUPPORTED&&caller.frontier==0x1236e8&&caller.idle_phase==12&&input_owner.phase==100&&!caller.input_result&&(w(raw+0x15f4)&0x100));C(gh_game_player_frame_00108ab0(&caller,&b.frame)==GH_PLAYER_FRAME_UNSUPPORTED&&caller.frontier==0x1236e8&&input_owner.phase==100);
 /* Verified 2DC108 prompt fields and no publication while battle-gated. */
 gh_game_action_buttons buttons={0};
 gh_game_action_buttons_reset_001f72c0(&buttons);
 b.action_buttons=&buttons;work.room=0x101;
 const float actor_pos[4]={1,0,1,1};
 float target_pos[4]={1.25f,999,1,1};
 memcpy(player.view.alias_f0,actor_pos,12);
 gh_player_target prompt={.handle=8,.view={.alias_f0=(uint8_t *)target_pos}};
 uint32_t pc=99;
 C(!gh_game_player_interact_prompt_002dc108(&b,&prompt,&pc)&&!pc&&!buttons.entries[0].callback_id10);
 memcpy(raw+0x54a,&hp,2);
 C(!gh_game_player_interact_prompt_002dc108(&b,&prompt,&pc)&&!pc);
 C(buttons.entries[0].priority==8&&buttons.entries[0].life==7&&
   buttons.entries[0].callback_id10==0x2dc1d0&&!buttons.entries[0].callback_argument);
 target_pos[0]=3;
 C(!gh_game_player_interact_prompt_002dc108(&b,&prompt,&pc)&&!pc);
 C(buttons.entries[1].priority==7&&buttons.entries[1].life==7&&
   buttons.entries[1].callback_id10==0x2dc1d0);
 put(init->enemies+0x514,1);prompt.view.alias_f0=NULL;
 C(!gh_game_player_interact_prompt_002dc108(&b,&prompt,&pc)&&!pc&&!buttons.entries[2].callback_id10);
 /* Both priority paths are selected by the target, not the room.
  * R105 can publish this command while running between encounters. */
 work.room=0x105;
 C(!gh_game_player_interact_prompt_002dc108(&b,&prompt,&pc)&&!pc&&!buttons.entries[2].callback_id10);
 put(init->enemies+0x514,0);
 C(gh_game_player_interact_prompt_002dc108(&b,&prompt,&pc)==GH_PLAYER_FRAME_ARGUMENT&&pc==0x2dc108);
 prompt.view.alias_f0=(uint8_t *)target_pos;
 C(!gh_game_player_interact_prompt_002dc108(&b,&prompt,&pc)&&!pc&&
   buttons.entries[2].priority==7&&buttons.entries[2].life==7&&buttons.entries[2].callback_id10==0x2dc1d0);
 target_pos[0]=1.25f;
 C(!gh_game_player_interact_prompt_002dc108(&b,&prompt,&pc)&&!pc&&
   buttons.entries[3].priority==8&&buttons.entries[3].life==7&&buttons.entries[3].callback_id10==0x2dc1d0);
 /* Ground and raised actions share the 12A610 switch. Keep the real
  * boot table alive for publication and the separate acceptance check. */
 {
   gh_disc *boot;
   C(!gh_disc_open(argv[1], &boot));
   const size_t elf_size = (size_t)gh_disc_boot_elf_size(boot);
   uint8_t *elf = malloc(elf_size);
   C(elf && !gh_disc_read_boot_elf(boot, 0, elf, elf_size));
   gh_disc_close(boot);
   const gh_player_target_bindings previous = b.targets;
   b.targets.elf = elf;
   b.targets.elf_bytes = elf_size;
   uint8_t item[0x666] = {0};
   put(item + 0x214, 0x42aa98);
   item[0x2fe] = 0x63;
   item[0x2ff] = 3;
   item[0x664] = 1;
   gh_player_target loose = {.handle = 42,
                             .view = {.bytes = item,
                                      .size = sizeof(item),
                                      .original_vtable214 = 0x42aa98,
                                      .alias_f0 = (uint8_t *)target_pos}};
   const uint32_t flags = w(raw + 0x15f4), state = w(raw + 0x2f4);
   const gh_game_action_buttons saved_buttons = buttons;
   const uint8_t kinds[] = {0x61, 0x62, 0x63, 0x68, 0xb7};
   for (unsigned which = 0; which < sizeof(kinds); which++) {
     work.room = 0x100 + which;
     item[0x2fe] = kinds[which];
     gh_game_action_buttons_reset_001f72c0(&buttons);
     put(raw + 0x15f4, 0x22);
     put(raw + 0x2f4, 0x00010b00);
     target_pos[0] = 3;
     C(!gh_game_player_pickup_prompt_002dbd40(&b, &loose, &pc) && !pc && buttons.entries[0].priority == 7 &&
       buttons.entries[0].life == 6 && buttons.entries[0].callback_id10 == 0x2dbe08 &&
       !buttons.entries[0].callback_argument);
     target_pos[0] = 1.25f;
     C(!gh_game_player_pickup_prompt_002dbd40(&b, &loose, &pc) && !pc && buttons.entries[1].priority == 8 &&
       buttons.entries[1].life == 6 && buttons.entries[1].callback_id10 == 0x2dbe08 &&
       !buttons.entries[1].callback_argument);
     int exit_camera = 1;
     put(init->enemies + 0x514, 1);
     C(!gh_game_player_prompt_begin(&player.view, init, buttons.entries[1].callback_id10, &exit_camera) &&
       !exit_camera && w(raw + 0x2f4) == 0x10b00 && w(raw + 0x15f4) == 0x22);
     put(init->enemies + 0x514, 0);
     C(!gh_game_player_prompt_begin(&player.view, init, 0x2dbe08, &exit_camera) && exit_camera &&
       w(raw + 0x2f4) == 0x2d00 && w(raw + 0x15f4) == 0x20);
     C(!gh_game_player_prompt_begin(&player.view, init, 0x2dc1d0, &exit_camera) && !exit_camera &&
       w(raw + 0x2f4) == 0x3000);
     C(gh_game_player_prompt_begin(&player.view, init, 0x2dbfb0, &exit_camera) ==
           GH_PLAYER_FRAME_ARGUMENT &&
       w(raw + 0x2f4) == 0x3000);
     item[0x665] = 1;
     gh_game_action_buttons_reset_001f72c0(&buttons);
     target_pos[0] = 3;
     C(!gh_game_player_pickup_prompt_002dbd40(&b, &loose, &pc) && !pc && buttons.entries[0].priority == 7 &&
       buttons.entries[0].life == 23 && buttons.entries[0].callback_id10 == 0x2dc078 &&
       !buttons.entries[0].callback_argument);
     target_pos[0] = 1.25f;
     C(!gh_game_player_pickup_prompt_002dbd40(&b, &loose, &pc) && !pc && buttons.entries[1].priority == 8 &&
       buttons.entries[1].life == 23 && buttons.entries[1].callback_id10 == 0x2dc078 &&
       !buttons.entries[1].callback_argument);
     put(init->enemies + 0x514, 1);
     C(!gh_game_player_prompt_begin(&player.view, init, 0x2dc078, &exit_camera) && !exit_camera &&
       w(raw + 0x2f4) == 0x3000);
     put(init->enemies + 0x514, 0);
     C(!gh_game_player_prompt_begin(&player.view, init, 0x2dc078, &exit_camera) && !exit_camera &&
       w(raw + 0x2f4) == 0x2f00);
     item[0x664] = 0;
     C(gh_game_player_pickup_prompt_002dbd40(&b, &loose, &pc) == GH_PLAYER_FRAME_UNSUPPORTED &&
       pc == 0x2dbfb0);
     item[0x665] = 0;
     item[0x664] = 0;
     C(gh_game_player_pickup_prompt_002dbd40(&b, &loose, &pc) == GH_PLAYER_FRAME_UNSUPPORTED &&
       pc == 0x2dbd40);
     item[0x664] = 1;
     item[0x214] ^= 1;
     C(gh_game_player_pickup_prompt_002dbd40(&b, &loose, &pc) == GH_PLAYER_FRAME_UNSUPPORTED &&
       pc == 0x2dbd40);
     item[0x214] ^= 1;
     item[0x2fe] = 0x60;
     C(gh_game_player_pickup_prompt_002dbd40(&b, &loose, &pc) == GH_PLAYER_FRAME_UNSUPPORTED &&
       pc == 0x2dbd40);
   }
   /* A shield shares the class, but 12A6D4 selects the skip arm. */
   gh_game_action_buttons_reset_001f72c0(&buttons);
   const gh_game_action_buttons empty = buttons;
   item[0x2fe] = 0x66;
   C(gh_game_player_pickup_prompt_002dbd40(&b, &loose, &pc) == GH_PLAYER_FRAME_UNSUPPORTED &&
     pc == 0x2dbd40);
   item[0x2fe] = 0x62;
   b.targets.elf_bytes = 51;
   C(gh_game_player_pickup_prompt_002dbd40(&b, &loose, &pc) == GH_PLAYER_FRAME_UNSUPPORTED &&
     pc == 0x12a6d4);
   C(!memcmp(&empty, &buttons, sizeof(empty)));
   b.targets = previous;
   free(elf);
   buttons = saved_buttons;
   put(raw + 0x15f4, flags);
   put(raw + 0x2f4, state);
 }
 work.room=0x101;put(init->enemies+0x514,1);
 /* Original 1FAC58 reads CoreSave+0xA8 for the buffered roulette request. */
 uint8_t save[0xa9]={0};
 b.frame.save=(gh_core_save_view){save,sizeof(save)};
 raw[0x624]=1;
 raw[0x2f4]=raw[0x2f5]=raw[0x2f6]=raw[0x2f7]=0;
 save[0xa8]=1;
 gh_player_idle_input circle={.b=b,.source_bindings=&b,.phase=4,.bound=1};
 result=17;
 C(!gh_game_player_idle_input_00123938(&circle,&b,&result)&&result==1&&raw[0x2f5]==0x2b);
 save[0xa8]=0;raw[0x2f5]=0;put(init->enemies+0x514,0);
 circle=(gh_player_idle_input){.b=b,.source_bindings=&b,.phase=4,.bound=1};
 result=17;
 C(!gh_game_player_idle_input_00123938(&circle,&b,&result)&&!result&&raw[0x2f5]==0);
 check_attack_height_object(&b,argv[1]);
 check_idle_circle(&b);
 test_mode_one_r2(&pools);
 test_quick_turn_recovery(&pools);
 test_reaction_triangle(&pools);
 test_forward_evade_triangle(&pools);
 test_evade_strike(&pools);
 test_forward_evade_square(&pools);
 test_dodge_triangle(&pools);
 test_buffered_roulette(&pools);
 test_reaction_square_rooms(&pools);
 test_mode_one_closed_attack_window(&pools);
 test_heat_transition_early_square(&pools);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_destroy(heap));free(init);free(data);puts("PASS R100 same registry idle-input: pending2E retry,4FEnv, Heat minimum/state9,ready8,dodge6,modal preciseDoorquery then originalskipgate");return 0;}

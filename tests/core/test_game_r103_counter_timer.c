#include "disc.h"
#include "game_enemy_damage.h"
#include "game_enemy_counter_timer.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include "game_hitarea_internal.h"
#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d dep%X rank%u skip%u seed%u %s\n",__LINE__,dependency,rank,skip,seed,#x);exit(1);}}while(0)
static unsigned dependency,rank,skip,seed;
static uint8_t *elf;
static size_t elf_size;
static uint32_t word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static void put(void *p,uint32_t n){memcpy(p,&n,4);}
static void half(void *p,uint16_t n){memcpy(p,&n,2);}
/* Independent integer binary32 chop oracle for the positive CVT.S.W,
 * power-of-two scaling and ADD.S. No native floating operations/FEnv. */
static uint32_t timer_bits(unsigned base,uint32_t draw,int jitter){
 uint64_t n=(uint64_t)base<<29;
 if(jitter){uint32_t x=draw>>1;unsigned top=0;for(uint32_t v=x;v>>=1;)++top;
  if(top>23)x=(x>>(top-23))<<(top-23);n+=x;}
 if(!n)return 0;
 unsigned top=0;for(uint64_t v=n;v>>=1;)++top;
 return ((top-29+127)<<23)|((uint32_t)(n>>(top-23))&0x7fffffu);
}
typedef struct {gh_game_init_state *init;gh_game_mt before_sound;const gh_actor_model *model;
 const gh_title_player_view *actor;unsigned calls;int blocked;} probe;
static gh_actor_motion_status sound(void *opaque,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *frontier){probe *p=opaque;++p->calls;
 C(!memcmp(&p->before_sound,&p->init->random,sizeof(p->before_sound)));
 C(request->model==p->model&&request->actor==p->actor&&!request->part&&
   !request->bank&&request->program==0x7c&&!request->argument7&&!request->argument8);
 *handle=0;*frontier=p->blocked?0x2cba48:0;
 return p->blocked?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_OK;
}
static void fixture(gh_enemy_actor *enemy,gh_game_init_state *init,gh_boot_work *work,
 uint8_t raw[0x1980],gh_title_player_view *player,uint8_t player_raw[GH_TITLE_PLAYER_BYTES],probe *observed){
 memset(enemy,0,sizeof(*enemy));memset(raw,0,0x1980);memset(player_raw,0,GH_TITLE_PLAYER_BYTES);
 gh_game_init_state_initialize(init);C(!gh_game_object_pool_reset_001fdea8(init));
 C(!gh_title_player_construct_00107e40(player_raw,GH_TITLE_PLAYER_BYTES,player));half(player_raw+0x2fe,0x100);
 enemy->entry.object.view=(gh_title_player_view){.bytes=raw,.size=0x1980,.alias_f0=raw+0xb0,.original_vtable214=0x4479c8};
 *work=(gh_boot_work){0};work->room=0x103;enemy->entry.b.work=work;enemy->entry.b.init=init;
 enemy->entry.b.boot_elf=elf;enemy->entry.b.boot_elf_bytes=elf_size;
 enemy->entry.request=(gh_enemy_request){.object_kind=0x204,.dependency_kind=(uint16_t)dependency,
  .entry_number=(uint8_t)(dependency==0x20a?4:dependency-0x214),.appearance=(uint8_t)(dependency==0x20a?24:15),.flags=0x14000000};
 C(gh_enemy204_is_r103_entry(&enemy->entry.request,work->room));
 put(raw+0x564,dependency);half(raw+0x2fe,0x204);put(raw+0x214,0x4479c8);
 half(raw+0x640,enemy->entry.request.entry_number);raw[0x1650]=enemy->entry.request.appearance;
 int original;uint32_t pc;C(!gh_hitarea_object_create_001fe218(init,&enemy->entry.object.view,0,&enemy->hitareas.units[0],&original,&pc)&&original);
 enemy->hitareas.created[0]=1;gh_hitarea_object *body=&enemy->hitareas.units[0];
 half(body->bytes+0x46,7);put(body->bytes+0x60,1);init->hitarea_native->last_hit_actors[body->index]=player;
 gh_actor_model *model=&enemy->entry.initialize.model.model;model->root=enemy->entry.object.view;
 *observed=(probe){.init=init,.model=model,.actor=&enemy->entry.object.view,.blocked=1};
 enemy->motion.motion.b=(gh_actor_motion_bindings){.model=model,.work=work,.sound=sound,.sound_context=observed};
 gh_game_mt_seed_0030f2b0(&init->random,seed);
}
/* Typed post-ledger continuation: the actual recording separately verifies
 * factory/producer identity. Test only the shared ordered original probes. */
static void boss_triangle(gh_enemy_actor *enemy,gh_game_init_state *init){
 unsigned seen[3]={0};
 gh_boot_work work;uint8_t raw[0x1980],player_raw[GH_TITLE_PLAYER_BYTES];gh_title_player_view player;probe observed;
 for(dependency=0x214;dependency<=0x215;dependency++)for(rank=1;rank<=5;rank++)for(seed=1;seed<=32;seed++){
  fixture(enemy,init,&work,raw,&player,player_raw,&observed);
  gh_hitarea_object *body=&enemy->hitareas.units[0];half(body->bytes+0x46,0x12);put(body->bytes+0x4c,12);half(body->bytes+0x44,0xa);
  half(raw+0x548,621);half(raw+0x54a,609);put(raw+0x17ac,621);put(raw+0x16d0,0x04200002);put(raw+0x16d4,0x08001400);
  put(raw+0x2f4,0x00011500);raw[0x17bd]=1;raw[0x17bc]=0;raw[0x17ba]=2;raw[0x17b9]=1;raw[0x17bb]=1;
  put(raw+0x760,0x3f800000);put(raw+0x5a8,0x3f800000);
  gh_game_mt expected=init->random;uint32_t draw;unsigned mode=0;
  if(rank>=2){
   C(!gh_game_mt_next_0030f348(&expected,&draw));if(!(draw&3u))mode=0x70;
   if(!mode){C(!gh_game_mt_next_0030f348(&expected,&draw));if((draw&31u)==3)mode=10;}
  }
  ++seen[mode==0?0:mode==0x70?1:2];
  if(!mode)C(!gh_game_mt_next_0030f348(&expected,&draw)); /* ordinary20D140 pressure, count1 below threshold */
  gh_enemy202_hit_call call={.phase=3,.effect=0x12};uint32_t pc=0;
  C(!gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)&&!pc&&call.phase==5);
  C(!memcmp(&expected,&init->random,sizeof(expected)));
  C((word(raw+0x548)>>16)==(mode?621u:609u));
  C(raw[0x2f4]==(mode?0:1)&&raw[0x2f5]==(mode?mode:1)&&!raw[0x2f6]&&!raw[0x2f7]);
  gh_game_mt after=init->random;
  C(!gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)&&!memcmp(&after,&init->random,sizeof(after)));
  C(!gh_game_object_pool_release_001fdfa8(init,&pc));
 }
 C(seen[0]&&seen[1]&&seen[2]);
 dependency=0x214;rank=2;seed=7;
 for(unsigned fault=0;fault<4;fault++){
  fixture(enemy,init,&work,raw,&player,player_raw,&observed);
  gh_hitarea_object *body=&enemy->hitareas.units[0];half(body->bytes+0x46,0x12);put(body->bytes+0x4c,12);half(body->bytes+0x44,0xa);
  half(raw+0x548,621);half(raw+0x54a,609);put(raw+0x17ac,621);put(raw+0x16d0,0x04200002);put(raw+0x16d4,0x08001400);
  put(raw+0x2f4,0x00011500);raw[0x17bd]=1;raw[0x17bc]=0;raw[0x17ba]=2;raw[0x17b9]=1;raw[0x17bb]=1;
  put(raw+0x760,0x3f800000);put(raw+0x5a8,0x3f800000);
  /* A lone 100 still hits the original counter guard. The 900 overlap
   * requires a registered C1 sample before a retake can resume. */
  if(fault==0)half(raw+0x3ac,0x100);
  if(fault==3)half(raw+0x3ac,0x900);
  if(fault==1)raw[0x17ba]=3;
  if(fault==2)enemy->entry.request.flags=0;
  gh_game_mt before=init->random;gh_enemy202_hit_call call={.phase=3,.effect=0x12};uint32_t pc=0;
  C(gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)==GH_ACTOR_MOTION_UNSUPPORTED);
  C(pc==(fault==0?0x20d398u:fault==1?0x20cac8u:fault==3?0x20a4e8u:0x20a178u)&&!memcmp(&before,&init->random,sizeof(before)));
  C((word(raw+0x548)>>16)==609&&!observed.calls);
  C(!gh_game_object_pool_release_001fdfa8(init,&pc));
 }
 puts("PASS twin Give12 selector0 no-pre-draw, selector2/1 ordered MT, modes70/A and retained damage, ranks1..5 x32 seeds, no duplicate consumption; typed continuation only");
}
/* The recorded stamp0 Give07 at tick18823 reaches D140 after its damage
 * ledger: HP248->244, skill4, rank2, state0016, selectors0/2/1.
 * Like boss_triangle this is a typed post-ledger continuation, not a disc
 * factory/collision test. Bind the same owner/resource registry contract so
 * the test enters CD00 and D2A0 naturally rather than starting at phase15. */
static void boss_square(gh_enemy_actor *enemy,gh_game_init_state *init){
 gh_boot_work work;uint8_t raw[0x1980],player_raw[GH_TITLE_PLAYER_BYTES],resource[8]={0};
 gh_title_player_view player;probe observed;
 rank=2;skip=0;
 for(dependency=0x214;dependency<=0x215;dependency++)for(unsigned selected=0;selected<4;selected++){
  /* Keep CD00's 1/32 probe false, then retain both D140 draws. Select a
   * real MT seed for each original second-draw outcome, never force RNG. */
  gh_game_mt expected;uint32_t cd,threshold,choice,jitter=0,reset=0;
  for(seed=1;seed<4096;seed++){
   gh_game_mt_seed_0030f2b0(&expected,seed);
   C(!gh_game_mt_next_0030f348(&expected,&cd));
   C(!gh_game_mt_next_0030f348(&expected,&threshold));
   C(!gh_game_mt_next_0030f348(&expected,&choice));
   if((cd&31u)!=3u&&((choice&3u)==0u)==(selected!=0))break;
  }
  C(seed<4096);
  fixture(enemy,init,&work,raw,&player,player_raw,&observed);
  gh_room_object_binding object={.object=&enemy->entry.object,.owner=&enemy->entry,
   .kind=GH_ROOM_OBJECT_ENEMY,.handle=335+dependency-0x214};
  gh_room_pools pools={.initialized=1,.objects=&object,.object_slots=1,.object_capacity=1};
  enemy->entry.b.pools=&pools;enemy->entry.slot=0;enemy->entry.handle=object.handle;enemy->entry.published=1;
  init->enemy_actors[0]=&enemy->entry.object;init->enemies[16]=1;
  enemy->entry.resource.bytes=resource;enemy->entry.resource.size=sizeof(resource);
  enemy->entry.resource.file_extent_known=1;enemy->entry.resource.file_extent=sizeof(resource);
  enemy->entry.initialize.model.resource=resource;
  C(!gh_enemy_model_occurrence_002ddea0(0x204,dependency,&enemy->entry.initialize.model.occurrence));
  gh_actor_model *model=&enemy->entry.initialize.model.model;
  model->native_identity=model;model->enemy_entry=&enemy->entry;model->bound=model->parts_ready=1;
  model->work=&work;model->pools=&pools;
  enemy->motion.motion.b.resource=resource;enemy->motion.motion.b.resource_bytes=sizeof(resource);
  C(gh_enemy_entry_model_is_registered(model));
  gh_hitarea_object *body=&enemy->hitareas.units[0];
  half(body->bytes+0x46,7);put(body->bytes+0x4c,4);put(body->bytes+0x40,0);
  half(body->bytes+0x44,100);put(body->bytes+0x60,3);
  put(player_raw+0x2f4,0x00010b00);put(player_raw+0x5e8,4);
  half(raw+0x548,621);half(raw+0x54a,244);put(raw+0x17ac,248);
  put(raw+0x2f4,0x00001600);put(raw+0x16d0,0x04200002);put(raw+0x16d4,0x08001000);
  put(raw+0x760,1026024544);put(raw+0x5a8,0x3f800000);
  raw[0x17bd]=1;raw[0x17bc]=0;raw[0x17ba]=2;raw[0x17b9]=1;raw[0x17bb]=1;raw[0x17bf]=7;
  put(raw+0x17c4,0x12345678);half(raw+0x17c8,0xabcd);
  const uint32_t sentinel=0x7fc12345u;put(raw+0x173c,sentinel);
  gh_enemy202_hit_call call={.phase=3,.effect=7};uint32_t pc=0;
  C(8u>=((threshold&3u)+4u));
  if(selected==2){
   /* Same rank2 seed which selects D140 when published. The earlier
    * CD00 owner guard must reject an unpublished model before any draw;
    * do not pretend that an invalid registration can reach D2A0. */
   enemy->entry.published=0;C(!gh_enemy_entry_model_is_registered(model));
   gh_game_mt before=init->random;
   for(unsigned retry=0;retry<2;retry++){
    C(gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x20cd00);
    C(call.phase==3&&!observed.calls&&(word(raw+0x548)>>16)==244&&raw[0x17bf]==7);
    C(word(raw+0x2f4)==0x00001600&&word(raw+0x173c)==sentinel);
    C(word(raw+0x17c4)==0x12345678&&word(raw+0x17c8)==0xabcd);
    C(!memcmp(&init->random,&before,sizeof(before)));
   }
   C(!gh_game_object_pool_release_001fdfa8(init,&pc));continue;
  }
  if(selected==3){
   /* Registered rank2 owner still reaches the original selected D140
    * branch, but an unsupported published Take cue must not gain access
    * to the native counter merely through that owner's identity. */
   half(body->bytes+0x44,101);
   for(unsigned retry=0;retry<2;retry++){
    C(gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x20d2a0);
    C(call.phase==6&&!observed.calls&&(word(raw+0x548)>>16)==244&&raw[0x17bf]==8);
    C(word(raw+0x2f4)==0x00001600&&word(raw+0x173c)==sentinel);
    C(word(raw+0x17c4)==0x12345678&&word(raw+0x17c8)==0xabcd);
    C(!memcmp(&init->random,&expected,sizeof(expected)));
   }
   C(!gh_game_object_pool_release_001fdfa8(init,&pc));continue;
  }
  if(selected){
   C(!gh_game_mt_next_0030f348(&expected,&jitter));observed.before_sound=expected;
   const uint32_t timer=timer_bits(8,jitter,1);
   for(unsigned retry=0;retry<2;retry++){
    C(gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x2cba48);
    C(call.phase==42);
    C(word(raw+0x2f4)==0x01006900&&word(raw+0x173c)==timer&&(word(raw+0x548)>>16)==248);
    C(raw[0x17bf]==8&&word(raw+0x17c4)==0x12345678&&word(raw+0x17c8)==0xabcd);
    C(observed.calls==retry+1&&!memcmp(&init->random,&expected,sizeof(expected)));
   }
   observed.blocked=0;C(!gh_game_mt_next_0030f348(&expected,&reset));
   C(!gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)&&!pc&&call.phase==5);
   C(observed.calls==3&&raw[0x17bf]==reset%3u&&word(raw+0x17c4)==UINT32_MAX&&!word(raw+0x17c8));
   C((word(raw+0x548)>>16)==248&&word(raw+0x173c)==timer);
  }else{
   C(!gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)&&!pc&&call.phase==5);
   C(!observed.calls&&(word(raw+0x548)>>16)==244&&raw[0x17bf]==8);
   C(word(raw+0x2f4)==0x00000001&&word(raw+0x173c)==sentinel);
   C(word(raw+0x17c4)==0x12345678&&word(raw+0x17c8)==0xabcd);
  }
  C(!memcmp(&init->random,&expected,sizeof(expected)));
  C(!gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)&&!memcmp(&init->random,&expected,sizeof(expected)));
  C(!gh_game_object_pool_release_001fdfa8(init,&pc));
 }
 puts("PASS twin rank2 Give07 phase3 CD00/D140 selected and declined, unpublished CD00 and unsupported cue D2A0 rejection, retained HP, exact MT, two audio pauses and completed-call retry; typed continuation only");
}
/* Exercise the staged 20D140 stream separately from the live actor. The
 * first two draws stand for earlier decisions already made by the caller. */
static void check_staged_delay(void)
{
 static const struct {gh_counter_timer_arm arm;unsigned base[5];} arms[]={
  {GH_COUNTER_TIMER_ORDINARY,{40,30,20,20,15}},
  {GH_COUNTER_TIMER_SHORT,{10,8,6,6,5}},
  {GH_COUNTER_TIMER_EM27,{15,13,12,12,10}},
  {GH_COUNTER_TIMER_ZERO,{0,0,0,0,0}}
 };
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 fenv_t saved;C(!feholdexcept(&saved));
 for(unsigned a=0;a<sizeof(arms)/sizeof(arms[0]);++a){
  for(rank=1;rank<=5;++rank)for(unsigned m=0;m<4;++m){
   gh_game_mt staged;
   uint32_t draw=0,delay=0,pc=1;
   seed=123+rank;gh_game_mt_seed_0030f2b0(&staged,seed);
   C(!gh_game_mt_next_0030f348(&staged,&draw)&&!gh_game_mt_next_0030f348(&staged,&draw));
   gh_game_mt expected=staged;
   const int jitter=rank<5&&arms[a].arm!=GH_COUNTER_TIMER_ZERO;
   if(jitter)C(!gh_game_mt_next_0030f348(&expected,&draw));
   C(!fesetround(modes[m])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
   C(!gh_enemy_counter_delay_00274238(arms[a].arm,rank,&staged,&delay,&pc)&&!pc);
   C(timer_bits(arms[a].base[rank-1],draw,jitter)==delay);
   C(!memcmp(&staged,&expected,sizeof(staged)));
   C(fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);
  }
 }
 C(!fesetenv(&saved));
 for(unsigned bad=0;bad<4;bad++){
  gh_game_mt staged;gh_game_mt_seed_0030f2b0(&staged,seed);
  if(bad==3)staged.index=626;
  const gh_game_mt before=staged;
  uint32_t delay=0x7fc12345u,pc=0;
  rank=bad==0?0:bad==1?6:1;
  const gh_counter_timer_arm arm=bad==2?(gh_counter_timer_arm)99:GH_COUNTER_TIMER_ORDINARY;
  C(gh_enemy_counter_delay_00274238(arm,rank,&staged,&delay,&pc)==GH_ACTOR_MOTION_UNSUPPORTED);
  C(pc==(bad==3?0x31d000u:0x274238u)&&delay==0x7fc12345u&&!memcmp(&before,&staged,sizeof(before)));
 }
 puts("PASS 274238 staged stream, four delay profiles, 80 rank/FEnv cases and four atomic rejects");
}
int main(int argc,char **argv){
  if (argc < 2 || argc > 3)
    return 2;
  const int bosses = argc == 3 && !strcmp(argv[2], "boss"), em0a = argc == 3 && !strcmp(argv[2], "em0a");
  /* Post-counter standing reactions use both original dispatch tables. */
  gh_disc *disc = NULL;
  C(!gh_disc_open(argv[1], &disc));
  elf_size = (size_t)gh_disc_boot_elf_size(disc);
  elf = malloc(elf_size);
  C(elf && !gh_disc_read_boot_elf(disc, 0, elf, elf_size));
  gh_disc_close(disc);
  const unsigned deps[] = {0x20a, 0x214, 0x215}, seeds[] = {123, 7, 0xdeadbeef};
  const int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  gh_enemy_actor *enemy = calloc(1, sizeof(*enemy));
  gh_game_init_state *init = malloc(sizeof(*init));
  gh_boot_work work;
  uint8_t raw[0x1980], player_raw[GH_TITLE_PLAYER_BYTES];
  gh_title_player_view player;
  probe observed;
  unsigned cases = 0;
  C(enemy && init);
  check_staged_delay();
  boss_triangle(enemy, init);
  boss_square(enemy, init);
  for (unsigned d = 0; d < 3; d++) {
    dependency = deps[d];
    if ((bosses && !d) || (em0a && d))
      continue;
    for (rank = 1; rank <= 5; rank++)
      for (skip = 0; skip < 2; skip++)
        for (unsigned s = 0; s < 3; s++)
          for (unsigned m = 0; m < 4; m++) {
            seed = seeds[s];
            fixture(enemy, init, &work, raw, &player, player_raw, &observed);
            const unsigned normal[] = {40, 30, 20, 20, 15}, boss[] = {10, 8, 6, 6, 5};
            gh_game_mt expected = init->random;
            uint32_t draw = 0, reset;
            if (!skip && rank < 5)
              C(!gh_game_mt_next_0030f348(&expected, &draw));
            observed.before_sound = expected;
            const uint32_t sentinel = 0x7fc12345u,
                           expected_timer =
                               skip ? sentinel : timer_bits((d ? boss : normal)[rank - 1], draw, rank < 5);
            put(raw + 0x173c, sentinel);
            put(raw + 0x16d0, 0x04000002u | (skip ? 0x2000u : 0));
            put(raw + 0x17c4, 0x12345678);
            half(raw + 0x17c8, 0xabcd);
            half(raw + 0x17ca, 0x7654);
            raw[0x17bf] = 0xa5;
            gh_enemy202_hit_call call = {.phase = 15};
            uint32_t pc;
            C(!fesetround(modes[m]) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_DIVBYZERO));
            for (unsigned retry = 0; retry < 2; retry++) {
              C(gh_enemy202_hit_0020a178(&call, enemy, &player, rank, &pc) == GH_ACTOR_MOTION_UNSUPPORTED &&
                pc == 0x2cba48);
              C(call.phase == 42 && word(raw + 0x173c) == expected_timer &&
                word(raw + 0x2f4) == 0x01006900u);
              C(!memcmp(&init->random, &expected, sizeof(expected)) && raw[0x17bf] == 0xa5 &&
                word(raw + 0x17c4) == 0x12345678 && word(raw + 0x17c8) == 0x7654abcdu);
              C(fegetround() == modes[m] && fetestexcept(FE_ALL_EXCEPT) == FE_DIVBYZERO);
            }
            observed.blocked = 0;
            C(!gh_game_mt_next_0030f348(&expected, &reset));
            C(!gh_enemy202_hit_0020a178(&call, enemy, &player, rank, &pc) && !pc && call.phase == 5 &&
              observed.calls == 3);
            C(!memcmp(&init->random, &expected, sizeof(expected)) && raw[0x17bf] == reset % 3 &&
              word(raw + 0x17c4) == UINT32_MAX && word(raw + 0x17c8) == 0x76540000u);
            C(word(raw + 0x173c) == expected_timer &&
              word(raw + 0x16d0) == (0x04000002u | (skip ? 0x2000u : 0)));
            C(fegetround() == modes[m] && fetestexcept(FE_ALL_EXCEPT) == FE_DIVBYZERO);
            C(!fesetround(FE_TONEAREST));
            C(!gh_game_object_pool_release_001fdfa8(init, &pc));
            cases++;
          }
 }
 /* Existing host admission boundaries are retained, even when flag2000 is set. */
 dependency=0x214;rank=1;skip=1;seed=123;
 for(unsigned fault=0;fault<7;fault++){
  fixture(enemy,init,&work,raw,&player,player_raw,&observed);put(raw+0x16d0,0x2000);put(raw+0x173c,0x7fc12345);
  gh_game_mt before=init->random;gh_enemy202_hit_call call={.phase=15};uint32_t pc;
  if(fault==0)work.room=0x102;if(fault==1)enemy->entry.request.flags=0;
  if(fault==2)put(raw+0x564,0x215);if(fault==3)enemy->entry.request.object_kind=0x202;
  if(fault==4)enemy->entry.request.entry_number=1;if(fault==5)rank=0;if(fault==6)rank=6;
  C(gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x274238);
  C(!observed.calls&&!memcmp(&before,&init->random,sizeof(before))&&word(raw+0x173c)==0x7fc12345);
  C(!gh_game_object_pool_release_001fdfa8(init,&pc));rank=1;
 }
 free(elf);
 free(init);
 free(enemy);
 printf(
     "PASS R103 counter timer %u cases: dep20A vs214/215 all ranks1..5,3seeds,4FEnv,2000 skip,2 cue pauses, exact MT order/widths and7 retained admission rejects; typed continuation fixture, not gameplay replay\n",
     cases);
 return 0;
}

#include "game_enemy_manager.h"
#include "game_title_player.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);return 1;}}while(0)
static uint32_t word(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
static void put(uint8_t*p,uint32_t v){memcpy(p,&v,4);}
static int transform_queries(gh_game_init_state *s)
{
  uint8_t a[0x568] = {0}, b[0x568] = {0};
  gh_game_title_player pa = {0}, pb = {0};
  pa.view.bytes = a;
  pa.view.size = sizeof(a);
  pb.view.bytes = b;
  pb.view.size = sizeof(b);
  uint32_t f;
  int yes = -1;
  const uint32_t quota = 0x200, bypass = 0x01000000, continuation = 0x08000000;
  C(!gh_game_enemy_reset_00290230(s));
  const gh_game_mt rng = s->random;
#define ELIG(r, d, f0, f4, f44, force, want)                                                               \
  do {                                                                                                     \
    yes = -1;                                                                                              \
    C(!gh_enemy_manager_can_transform_0025fe30(s, r, d, f0, f4, f44, force, &yes) && yes == (want));       \
  } while (0)
  C(gh_enemy_manager_can_transform_0025fe30(s, 0, 0x209, quota, 0, 0, 0, &yes) == GH_INIT_ARGUMENT &&
    yes == -1);
  ELIG(1, 0x209, quota, 0, 0, 0, 1);
  ELIG(5, 0x209, 0, 0, 0, 0, 0);
  for (uint32_t dep = 0x220; dep <= 0x223; dep++)
    ELIG(3, dep, quota, 0, 0, 0, 0);
  put(a + 0x564, 0x220);
  put(b + 0x564, 0x221);
  C(!gh_enemy_manager_insert_00290048(s, 7, &pa, 0x203, &f));
  ELIG(1, 0x209, quota, 0, 0, 0, 0);
  ELIG(2, 0x209, quota, 0, 0, 0, 0);
  ELIG(3, 0x209, quota, 0, 0, 0, 1);
  s->enemies[0x53e] = 2;
  ELIG(3, 0x209, quota, 0, 0, 0, 0);
  C(s->enemies[0x53e] == 1);
  ELIG(3, 0x220, 0, bypass, 0, 0, 1);
  C(s->enemies[0x53e] == 1);
  ELIG(3, 0x209, quota, 0, continuation, 0, 1);
  C(s->enemies[0x53e] == 0);
  C(!gh_enemy_manager_insert_00290048(s, 2, &pb, 0x203, &f));
  ELIG(3, 0x209, quota, 0, 0, 0, 0);
  ELIG(5, 0x209, quota, 0, 0, 0, 0);
  s->enemies[0x53e] = 1;
  ELIG(3, 0x220, 0, 0, 0, 1, 0);
  C(s->enemies[0x53e] == 0);
  ELIG(3, 0x220, 0, 0, 0, 1, 1);
#undef ELIG
  yes = 77;
  s->enemy_next[2] = 7;
  s->enemies[0x53e] = 2;
  C(gh_enemy_manager_can_transform_0025fe30(s, 3, 0x209, quota, 0, continuation, 0, &yes) ==
        GH_INIT_LINKS &&
    yes == 77 && s->enemies[0x53e] == 2);
  s->enemies[0x53e] = 0;
  C(gh_enemy_manager_can_transform_0025fe30(s, 3, 0x209, quota, 0, 0, 0, &yes) == GH_INIT_LINKS &&
    yes == 77);
  s->enemy_next[2] = 255;
  pb.view.size = 0x567;
  C(gh_enemy_manager_can_transform_0025fe30(s, 3, 0x209, quota, 0, 0, 0, &yes) == GH_INIT_BOUNDS &&
    yes == 77);
  pb.view.size = sizeof(b);
  C(gh_enemy_manager_can_transform_0025fe30(NULL, 3, 0x209, quota, 0, 0, 0, &yes) == GH_INIT_ARGUMENT &&
    yes == 77);
  C(gh_enemy_manager_can_transform_0025fe30(s, 3, 0x209, quota, 0, 0, 0, NULL) == GH_INIT_ARGUMENT);
  C(gh_enemy_transform_kind_00260054(0x100, 5, 2) == 0x220);
  C(gh_enemy_transform_kind_00260054(0x101, 5, 0) == 0x221);
  C(gh_enemy_transform_kind_00260054(0x105, 4, 2) == 0x220);
  C(gh_enemy_transform_kind_00260054(0x106, 3, 0) == 0x220);
  C(gh_enemy_transform_kind_00260054(0x200, 3, 1) == 0x221);
  C(gh_enemy_transform_kind_00260054(0x200, 3, 2) == 0x221);
  C(gh_enemy_transform_kind_00260054(0x300, 3, 2) == 0x222);
  C(gh_enemy_transform_kind_00260054(0x300, 3, UINT32_MAX) == 0x220);
  C(!memcmp(&rng, &s->random, sizeof(rng)));
  C(!gh_game_enemy_reset_00290230(s));
  return 0;
}
static int queries(gh_game_init_state *s){
 uint8_t a[0x568]={0},b[0x568]={0};
 gh_game_title_player pa={0},pb={0};pa.view.bytes=a;pa.view.size=sizeof(a);pb.view.bytes=b;pb.view.size=sizeof(b);
 uint32_t f,count=99;
 C(!gh_enemy_manager_count_dependency_002919c0(s,0x220,&count)&&count==0);
 put(a+0x564,0x220);put(b+0x564,0x203);
 /* Manager-kind deliberately disagrees; zero HP still counts. */
 C(!gh_enemy_manager_insert_00290048(s,7,&pa,0x203,&f));
 C(!gh_enemy_manager_insert_00290048(s,2,&pb,0x220,&f));
 C(!gh_enemy_manager_insert_00290048(s,63,&pb,0x220,&f));
 s->enemy_actors[63]=NULL;
 C(!gh_enemy_manager_count_dependency_002919c0(s,0x220,&count)&&count==1);
 C(!gh_enemy_manager_count_dependency_002919c0(s,0x203,&count)&&count==1);
 C(!gh_enemy_manager_count_dependency_002919c0(s,0x209,&count)&&count==0);
 put(b+0x564,0x220);C(!gh_enemy_manager_count_dependency_002919c0(s,0x220,&count)&&count==2);
 count=99;pb.view.size=0x567;
 C(gh_enemy_manager_count_dependency_002919c0(s,0x220,&count)==GH_INIT_BOUNDS&&count==99);pb.view.size=sizeof(b);
 pb.view.bytes=NULL;C(gh_enemy_manager_count_dependency_002919c0(s,0x220,&count)==GH_INIT_BOUNDS&&count==99);pb.view.bytes=b;
 s->enemy_next[63]=7;C(gh_enemy_manager_count_dependency_002919c0(s,0x220,&count)==GH_INIT_LINKS&&count==99);s->enemy_next[63]=255;
 s->enemy_prev[2]=255;C(gh_enemy_manager_count_dependency_002919c0(s,0x220,&count)==GH_INIT_LINKS&&count==99);s->enemy_prev[2]=7;
 s->enemy_next[63]=64;C(gh_enemy_manager_count_dependency_002919c0(s,0x220,&count)==GH_INIT_LINKS&&count==99);s->enemy_next[63]=255;
 s->enemy_last=s->enemies+40;C(gh_enemy_manager_count_dependency_002919c0(s,0x220,&count)==GH_INIT_LINKS&&count==99);s->enemy_last=s->enemies+1260;
 put(s->enemies+0x508,2);C(gh_enemy_manager_count_dependency_002919c0(s,0x220,&count)==GH_INIT_LINKS&&count==99);put(s->enemies+0x508,3);
 C(gh_enemy_manager_count_dependency_002919c0(NULL,0,&count)==GH_INIT_ARGUMENT&&count==99);
 C(gh_enemy_manager_count_dependency_002919c0(s,0,NULL)==GH_INIT_ARGUMENT);
 C(!gh_game_enemy_reset_00290230(s));
 const unsigned waits[]={0,1,2,0x7f,0x80,0xff};
 for(unsigned i=0;i<sizeof(waits)/sizeof(*waits);++i){
  s->enemies[0x53d]=0xa5;s->enemies[0x53f]=0x5a;s->enemies[0x53e]=(uint8_t)waits[i];
  for(unsigned n=waits[i];n;--n)C(gh_enemy_manager_consume_wait_00294998(s)==1&&s->enemies[0x53e]==n-1);
  C(!gh_enemy_manager_consume_wait_00294998(s)&&!gh_enemy_manager_consume_wait_00294998(s));
  C(s->enemies[0x53d]==0xa5&&s->enemies[0x53f]==0x5a);
 }
 return 0;
}
int main(void){gh_game_init_state*s=calloc(1,sizeof(*s));C(s);gh_game_init_state_initialize(s);gh_game_mt_seed_0030f2b0(&s->random,7);C(!gh_game_enemy_reset_00290230(s));int index;uint32_t f;int actors[64];
 C(!gh_enemy_manager_find_free_00290958(s,&index)&&index==0);
 C(!gh_enemy_manager_insert_00290048(s,7,&actors[7],0,&f));C(s->enemy_top==s->enemies+140&&s->enemy_last==s->enemy_top&&word(s->enemies+0x508)==1&&word(s->enemies+0x50c)==1);
 C(!gh_enemy_manager_insert_00290048(s,2,&actors[2],0,&f));C(s->enemy_next[7]==2&&s->enemy_prev[2]==7&&word(s->enemies+0x50c)==1);
 C(!gh_enemy_manager_insert_00290048(s,63,&actors[63],-1,&f)&&word(s->enemies+0x50c)==2);
 gh_game_init_state*copy=malloc(sizeof(*copy));C(copy);memcpy(copy,s,sizeof(*s));C(gh_enemy_manager_insert_00290048(s,2,&actors[2],0,&f)==GH_INIT_LINKS&&f==0x290048&&!memcmp(copy,s,sizeof(*s)));
 s->enemy_next[63]=7;memcpy(copy,s,sizeof(*s));C(gh_enemy_manager_insert_00290048(s,3,&actors[3],0,&f)==GH_INIT_LINKS&&f==0x290988&&!memcmp(copy,s,sizeof(*s)));s->enemy_next[63]=255;
 for(unsigned i=0;i<64;i++)if(i!=7&&i!=2&&i!=63)C(!gh_enemy_manager_insert_00290048(s,i,&actors[i],0,&f));
 C(word(s->enemies+0x508)==64&&word(s->enemies+0x50c)==2&&!gh_enemy_manager_find_free_00290958(s,&index)&&index==-1);
 C(!gh_game_enemy_reset_00290230(s)&&!s->enemy_top&&!s->enemy_last&&!word(s->enemies+0x508));for(unsigned i=0;i<64;i++)C(s->enemy_prev[i]==255&&s->enemy_next[i]==255&&!s->enemy_actors[i]);
 C(!queries(s));
 C(!transform_queries(s));
 free(copy);
 free(s);
 puts(
     "PASS SAME64 enemy slots/order/duplicate-kind/unique-count/full/reset/cycle-atomic; dependency query and wait; no virtualInit claim");
 return 0;
}

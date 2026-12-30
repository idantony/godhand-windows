#include "game_enemy_manager.h"
#include "game_title_player.h"
#include <fenv.h>
#include <math.h>
#include <string.h>
static uint32_t word(const uint8_t*p,size_t o){uint32_t v;memcpy(&v,p+o,4);return v;}
static void put(uint8_t*p,size_t o,uint32_t v){memcpy(p+o,&v,4);}
gh_init_status gh_enemy_manager_speed_rate_00292f50(const gh_game_init_state*s,const gh_boot_work*w,float*out)
{
 if(!s||!w||!out)return GH_INIT_ARGUMENT;float local;memcpy(&local,s->enemies+0x548,4);
 if(!isfinite(local)||!isfinite(w->canonical_rate574))return GH_INIT_BOUNDS;
 fenv_t saved;if(feholdexcept(&saved))return GH_INIT_BOUNDS;if(fesetround(FE_TONEAREST)){(void)fesetenv(&saved);return GH_INIT_BOUNDS;}
 volatile float product=local*w->canonical_rate574;const float result=product;const int finite=isfinite(result);if(fesetenv(&saved)||!finite)return GH_INIT_BOUNDS;*out=result;return GH_INIT_OK;
}
static int index_of(const gh_game_init_state*s,const void*p){if(!p)return -1;for(unsigned i=0;i<64;i++)if(p==s->enemies+i*20)return (int)i;return -2;}

static gh_init_status count_dependencies(const gh_game_init_state *s,uint32_t first,uint32_t last_dep,uint32_t *out)
{
 if(!s||!out)return GH_INIT_ARGUMENT;
 const int top=index_of(s,s->enemy_top),last=index_of(s,s->enemy_last);
 if(top< -1||last< -1||(top==-1)!=(last==-1))return GH_INIT_LINKS;
 uint64_t visited=0;
 uint32_t nodes=0,matches=0;
 int previous=-1;
 for(int cursor=top;cursor>=0;){
  unsigned i=(unsigned)cursor;
  if(i>=64||(visited&(UINT64_C(1)<<i))||s->enemies[i*20+16]!=1||
     s->enemy_prev[i]!=(previous<0?UINT8_MAX:(unsigned)previous))return GH_INIT_LINKS;
  visited|=UINT64_C(1)<<i;
  ++nodes;
  const gh_game_title_player *actor=s->enemy_actors[i];
  if(actor){
   if(!actor->view.bytes||actor->view.size<0x568)return GH_INIT_BOUNDS;
   const uint32_t dep = word(actor->view.bytes,0x564);
   if (first <= dep && dep <= last_dep) ++matches;
  }
  previous=cursor;
  cursor=s->enemy_next[i]==UINT8_MAX?-1:s->enemy_next[i];
 }
 if(previous!=last||nodes!=word(s->enemies,0x508))return GH_INIT_LINKS;
 *out=matches;
 return GH_INIT_OK;
}

gh_init_status gh_enemy_manager_count_dependency_002919c0(const gh_game_init_state *s, uint32_t dep,
                                                          uint32_t *out)
{
  return count_dependencies(s, dep, dep, out);
}

int gh_enemy_transform_wait_blocks(const gh_game_init_state *s, uint32_t flags16d4, uint32_t flags1644)
{
  return s && s->enemies[0x53e] && !(flags16d4 & 0x01000000u) && !(flags1644 & 0x08000000u);
}

/* 25FE70..25FF60. These conditions belong to the manager, regardless
 * of which attack, fall or death brought the actor here. A forced
 * caller bypasses the quota but still visits 294998. */
gh_init_status gh_enemy_manager_can_transform_0025fe30(gh_game_init_state *s, unsigned rank, uint32_t dep,
                                                       uint32_t flags16d0, uint32_t flags16d4,
                                                       uint32_t flags1644, int forced, int *eligible)
{
  if (!s || !eligible || !rank || rank > 5)
    return GH_INIT_ARGUMENT;
  int allow = 1;
  if (!(flags16d4 & 0x01000000u)) {
    const uint8_t wait = s->enemies[0x53e];
    const int waiting = gh_enemy_transform_wait_blocks(s, flags16d4, flags1644);
    (void)gh_enemy_manager_consume_wait_00294998(s);
    if (waiting) {
      allow = 0;
    } else if (!forced) {
      if ((dep >= 0x220 && dep <= 0x223) || !(flags16d0 & 0x200u)) {
        allow = 0;
      } else {
        /* Four consecutive 2919C0 reads share an immutable list. */
        uint32_t live;
        gh_init_status status = count_dependencies(s, 0x220, 0x223, &live);
        if (status) {
          s->enemies[0x53e] = wait;
          return status;
        }
        allow = live < (rank > 2 ? 2u : 1u);
      }
    }
  }
  *eligible = allow;
  return GH_INIT_OK;
}

/* 26004C already drew once, even when an early chapter fixes the result. */
uint32_t gh_enemy_transform_kind_00260054(uint16_t room, unsigned rank, uint32_t draw)
{
  if (room == 0x100)
    return 0x220;
  if (room > 0x100 && room < 0x106)
    return rank == 5 ? 0x221 : 0x220;
  const uint32_t dep = 0x220u + draw % 3u;
  return (room >> 8) < 3 && dep == 0x222 ? 0x221 : dep;
}

int gh_enemy_manager_consume_wait_00294998(gh_game_init_state *s)
{
 if(!s->enemies[0x53e])return 0;
 --s->enemies[0x53e];
 return 1;
}
gh_init_status gh_enemy_manager_find_free_00290958(const gh_game_init_state*s,int*out){if(!s||!out)return GH_INIT_ARGUMENT;*out=-1;for(unsigned i=0;i<64;i++)if(!s->enemies[i*20+16]){*out=(int)i;break;}return GH_INIT_OK;}
gh_init_status gh_enemy_manager_insert_00290048(gh_game_init_state*s,unsigned slot,void*actor,int32_t kind,uint32_t*f){
 if(f)*f=0;if(!s||slot>=64||!actor||kind< -1)return GH_INIT_ARGUMENT;
 uint8_t*raw=s->enemies+slot*20;
 if(word(raw,8)||s->enemy_actors[slot]||word(raw,12)!=UINT32_MAX||raw[16]==1){if(f)*f=0x290048;return GH_INIT_LINKS;}
 int top=index_of(s,s->enemy_top),last=index_of(s,s->enemy_last);uint64_t visited=0;uint32_t count=0,matches=0;int previous=-1,current=top;
 if(top< -1||last< -1||(top==-1)!=(last==-1)){if(f)*f=0x2905d0;return GH_INIT_LINKS;}
 while(current>=0){unsigned i=(unsigned)current;if(i>=64||(visited&(UINT64_C(1)<<i))||i==slot||!s->enemy_actors[i]||s->enemies[i*20+16]!=1||s->enemy_prev[i]!=(previous<0?255:(unsigned)previous)){if(f)*f=0x290988;return GH_INIT_LINKS;}
  visited|=UINT64_C(1)<<i;count++;if(word(s->enemies,i*20+12)==(uint32_t)kind)matches++;previous=current;current=s->enemy_next[i]==255?-1:s->enemy_next[i];
 }
 if(previous!=last||count!=word(s->enemies,0x508)){if(f)*f=0x290988;return GH_INIT_LINKS;}
 /* Original290048, then EntryEm append, then290988 kind-count check. */
 s->enemy_actors[slot]=actor;put(raw,12,(uint32_t)kind);raw[16]=1;
 s->enemy_prev[slot]=last<0?255:(uint8_t)last;s->enemy_next[slot]=255;
 if(last>=0)s->enemy_next[last]=(uint8_t)slot;else s->enemy_top=raw;s->enemy_last=raw;
 put(s->enemies,0x508,count+1);if(!matches)put(s->enemies,0x50c,word(s->enemies,0x50c)+1);
 return GH_INIT_OK;
}

gh_init_status gh_enemy_manager_step_rates_00290250(gh_game_init_state *s,float world_rate,int *special)
{
 if(!s||!special)return GH_INIT_ARGUMENT;
 const int top=index_of(s,s->enemy_top),last=index_of(s,s->enemy_last);
 if(top< -1||last< -1||(top==-1)!=(last==-1))return GH_INIT_LINKS;

 uint8_t *actors[64];
 unsigned count=0;
 uint64_t visited=0;
 int previous=-1;
 int special_kind=0;
 for(int cursor=top;cursor>=0;){
  const unsigned index=(unsigned)cursor;
  if(index>=64||(visited&(UINT64_C(1)<<index))||s->enemies[index*20+16]!=1||
     s->enemy_prev[index]!=(previous<0?UINT8_MAX:(unsigned)previous))return GH_INIT_LINKS;
  const gh_game_title_player *actor=s->enemy_actors[index];
  if(!actor||!actor->view.bytes||actor->view.size<0x5ac)return GH_INIT_BOUNDS;
  visited|=UINT64_C(1)<<index;
  actors[count++]=actor->view.bytes;
  const uint32_t kind=word(actor->view.bytes,0x564);
  if(kind-0x220u<4||kind==0x209||kind==0x260||kind==0x263||kind==0x266)special_kind=1;
  previous=cursor;
  cursor=s->enemy_next[index]==UINT8_MAX?-1:s->enemy_next[index];
 }
 if(previous!=last||count!=word(s->enemies,0x508))return GH_INIT_LINKS;
 if(count){
  float enemy_rate;
  memcpy(&enemy_rate,s->enemies+0x548,4);
  if(!isfinite(world_rate)||!isfinite(enemy_rate))return GH_INIT_BOUNDS;
  fenv_t env;
  if(feholdexcept(&env))return GH_INIT_BOUNDS;
  if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);return GH_INIT_BOUNDS;}
  volatile float product=world_rate*enemy_rate;
  const float rate=product;
  if(fesetenv(&env)||!isfinite(rate))return GH_INIT_BOUNDS;
  uint32_t rate_bits;
  memcpy(&rate_bits,&rate,4);
  for(unsigned i=0;i<count;i++){
   uint8_t *actor=actors[i];
   put(actor,0x5a8,rate_bits);
   /* 158288 negates the animation rate when sequence flag 4 is set. */
   put(actor,0x444,rate_bits^((actor[0x434]&4)?UINT32_C(0x80000000):0));
  }
 }
 *special=special_kind;
 return GH_INIT_OK;
}

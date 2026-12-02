#ifndef GH_SOFT_RESET_DISC_H
#define GH_SOFT_RESET_DISC_H
#include "soft_reset_lifecycle.h"
#include "disc_partition.h"
/* Persistent host-owned partition 0. Begin starts one new request; failures
 * are latched until a new reset, never retried implicitly. */
typedef struct {
 gh_disc_partition *partition;gh_disc_partition_token token;
 int attempted;gh_disc_error error;uint32_t frontier;
} gh_soft_reset_disc;
static inline void gh_soft_reset_disc_begin(gh_soft_reset_disc *s){
 if(s){s->attempted=0;s->error=GH_DISC_OK;s->frontier=0;}
}
static inline void gh_soft_reset_disc_destroy(gh_soft_reset_disc *s){
 if(s){gh_disc_partition_destroy(&s->partition);*s=(gh_soft_reset_disc){0};}
}
static inline gh_reset_status gh_soft_reset_disc_step(gh_soft_reset_disc *s,gh_disc *disc,
 int *ready,int *detail,uint32_t *frontier){
 if(!s||!disc||!ready||!detail||!frontier)return GH_RESET_FAILED;
 *ready=0;
 if(!s->attempted){
  s->attempted=1;
  if(!s->partition)s->error=gh_disc_partition_create(&s->partition);
  if(!s->error)s->error=gh_disc_partition_request(s->partition,disc,0,"_DATA.AFS",&s->token);
  if(s->error)s->frontier=0x322af8;
 }
 if(!s->error){
  gh_disc_partition_state state=GH_PARTITION_LOADING;
  s->error=gh_disc_partition_poll(s->partition,0,&state);
  if(s->error)s->frontier=0x323000;
  else if(state==GH_PARTITION_LOADING)return GH_RESET_PENDING;
  else if(state==GH_PARTITION_READY){*ready=1;return GH_RESET_OK;}
  else{s->error=GH_DISC_FORMAT;s->frontier=0x323000;}
 }
 *detail=(int)s->error;*frontier=s->frontier;return GH_RESET_FAILED;
}
#endif

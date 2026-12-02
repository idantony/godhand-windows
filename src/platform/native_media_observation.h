#ifndef GH_NATIVE_MEDIA_OBSERVATION_H
#define GH_NATIVE_MEDIA_OBSERVATION_H
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
/* Observation only: never reads QA replay controls or changes readiness. */
static inline int gh_native_media_observation_enabled(void){
 const char *value=getenv("GODHAND_TRACE_NATIVE_INPUT");
 return value&&!strcmp(value,"1");
}
static inline void gh_native_media_observe_wait(uint64_t tick,uint64_t epoch,
 unsigned room,unsigned next,unsigned state,unsigned phase,int bgm_ready,
 uint32_t se_nodes,int ready){
 fprintf(stderr,"QA_SOUND_EXIT_WAIT {\"tick\":%llu,\"epoch\":%llu,\"room\":%u,\"next_room\":%u,\"state\":%u,\"phase\":%u,\"bgm_ready\":%d,\"se_nodes\":%u,\"exposed_ready\":%d,\"raw_ready\":%d,\"accepted\":1,\"origin\":\"ordinary-observed\"}\n",
 (unsigned long long)tick,(unsigned long long)epoch,room,next,state,phase,bgm_ready,se_nodes,ready,ready);
}
static inline void gh_native_media_observe_movie(const unsigned long *polls,unsigned count){
 char record[91*(3*sizeof(unsigned long)+2)];size_t used=0;
 if(count!=91)return;
 for(unsigned i=0;i<count;i++){
  int n=snprintf(record+used,sizeof(record)-used,"%s%lu",i?",":"",polls[i]);
  if(n<0||(size_t)n>=sizeof(record)-used)return;
  used+=(size_t)n;
 }
 fprintf(stderr,"QA_MOVIE0_READ_POLLS [%s]\n",record);
}
#endif

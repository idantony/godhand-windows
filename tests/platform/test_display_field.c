#include "display_field.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);return 1;}}while(0)
int main(int argc,char **argv){
 gh_boot_work work,before;memset(&work,0xa5,sizeof(work));before=work;
 gh_display_field_sample s={100,102,998,999,60,1,GH_FIELD_RECORDED_DWM};uint32_t value;
 C(!gh_display_field_latch_0030acf0(&work,1,&s));memcpy(&value,(uint8_t*)&work+0x214,4);C(value==0);
 memcpy((uint8_t*)&before+0x214,&value,4);C(!memcmp(&before,&work,sizeof(work)));
 s.refresh_after=103;C(!gh_display_field_latch_0030acf0(&work,1,&s));memcpy(&value,(uint8_t*)&work+0x214,4);C(value==1);
 s.refresh_after=104;C(!gh_display_field_latch_0030acf0(&work,0,&s));memcpy(&value,(uint8_t*)&work+0x214,4);C(value==1);
 before=work;s.refresh_after=100;C(gh_display_field_latch_0030acf0(&work,1,&s)==GH_FIELD_UNAVAILABLE&&!memcmp(&before,&work,sizeof(work)));
 s.refresh_after=105;s.source=0;C(gh_display_field_latch_0030acf0(&work,1,&s)==GH_FIELD_UNAVAILABLE&&!memcmp(&before,&work,sizeof(work)));
 s.source=GH_FIELD_RECORDED_DWM;s.rate_denominator=0;C(gh_display_field_latch_0030acf0(&work,1,&s)==GH_FIELD_UNAVAILABLE);
 s.rate_denominator=1;s.qpc_vblank=s.qpc_before_vblank;
 C(gh_display_field_latch_0030acf0(&work,1,&s)==GH_FIELD_UNAVAILABLE&&!memcmp(&before,&work,sizeof(work)));
 gh_display_field_sample untouched=s;
 C(gh_display_field_wait(1,&s)==GH_FIELD_ARGUMENT&&!memcmp(&untouched,&s,sizeof(s)));
 C(gh_display_field_wait(0,NULL)==GH_FIELD_ARGUMENT);
 if(argc==2&&!strcmp(argv[1],"--device")){
  uint64_t previous=0;
  for(unsigned round=0;round<2;round++){
  s=(gh_display_field_sample){0};gh_display_field_status status=gh_display_field_wait(0,&s);
  printf("NATIVE_DISPLAY_FIELD {\"status\":%u,\"source\":\"dwm-desktop-native-mapping\",\"before\":%llu,\"after\":%llu,\"parity\":%u,\"qpc_before_vblank\":%llu,\"qpc_vblank\":%llu,\"rate_numerator\":%u,\"rate_denominator\":%u}\n",status,(unsigned long long)s.refresh_before,(unsigned long long)s.refresh_after,(unsigned)(s.refresh_after&1),(unsigned long long)s.qpc_before_vblank,(unsigned long long)s.qpc_vblank,s.rate_numerator,s.rate_denominator);
  if(status==GH_FIELD_UNAVAILABLE){puts("DWM unavailable; no device sampling claimed");return 0;}
  C(!status&&s.source==GH_FIELD_DWM_DESKTOP&&s.refresh_after>s.refresh_before&&s.refresh_before>=previous&&s.qpc_vblank>s.qpc_before_vblank);
  previous=s.refresh_after;
  before=work;C(!gh_display_field_latch_0030acf0(&work,1,&s));
  memcpy(&value,(uint8_t*)&work+0x214,4);C(value==(uint32_t)(s.refresh_after&1));
  memcpy((uint8_t*)&before+0x214,&value,4);C(!memcmp(&before,&work,sizeof(work)));
  }
 }
 puts("Display field mapping/isolatedWork214/explicitrecorded-source guards passed");return 0;
}

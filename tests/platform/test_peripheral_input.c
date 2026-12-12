#include "../../src/platform/peripheral_input.h"
#include "../../src/platform/soft_reset_lifecycle.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {gh_native_input input;gh_native_gamepad_sample pad;unsigned calls;uint64_t tick,ordinal;int mode;} fixture;
static gh_input_poll_status sample(void *context,uint64_t tick,uint64_t ordinal,const gh_boot_work *work,gh_native_input_snapshot *out){
 fixture *f=context;f->calls++;f->tick=tick;f->ordinal=ordinal;
 if(f->mode==1)return GH_INPUT_POLL_UNAVAILABLE;
 if(f->mode==2)return GH_INPUT_POLL_CLOSED;
 if(f->mode==3){out->connected=2;return GH_INPUT_POLL_OK;}
 return gh_native_input_tick_device(&f->input,work,&f->pad,out)?GH_INPUT_POLL_OK:GH_INPUT_POLL_FAILED;
}
typedef struct {
 gh_peripheral_input *source;gh_dvd_jobs *dvd;gh_boot_work *work;
 unsigned prepared,polls;uint64_t tick;
} reset_fixture;
static gh_reset_status reset_service(void *context,uint32_t pc,unsigned argument,int *ready,uint32_t *frontier)
{
 reset_fixture *r=context;(void)argument;
 if(pc==0x2b4e48)*ready=1;
 if(pc==0x30b624){++r->prepared;gh_reset_prepare_title_work(r->work);}
 if(pc==0x2be200){
  int detail=0;++r->polls;
  gh_peripheral_status status=gh_peripheral_input_poll_002be200(r->source,r->dvd,r->work,r->tick,&detail,frontier);
  if(status)return status==GH_PERIPHERAL_NO_SAMPLE?GH_RESET_UNSUPPORTED:GH_RESET_FAILED;
 }
 return GH_RESET_OK;
}
static void check_reset_tail(fixture *f,gh_peripheral_input *source,gh_dvd_jobs *dvd,gh_boot_work *work)
{
 gh_soft_reset reset={0};reset_fixture r={source,dvd,work,0,0,21491};
 f->mode=1;uint64_t boundary=21470;gh_reset_status status=GH_RESET_PENDING;
 while(status==GH_RESET_PENDING&&boundary<21500)status=gh_soft_reset_step(&reset,++boundary,reset_service,&r);
 C(status==GH_RESET_UNSUPPORTED&&reset.frontier==0x31a808&&r.prepared==1&&r.polls==1);
 C(work->room==0x20&&source->completed==1&&f->ordinal==1&&f->tick==21491);
 gh_boot_work before=*work;
 C(gh_soft_reset_step(&reset,boundary,reset_service,&r)==GH_RESET_UNSUPPORTED);
 C(!memcmp(work,&before,sizeof(before))&&r.prepared==1&&source->completed==1);
 /* A separately supplied poll at the same host tick is not the earlier frame
  * sample. Preserve mapper history and consume the next ordinal exactly once. */
 f->mode=0;f->pad=(gh_native_gamepad_sample){0};f->pad.connected=1;
 gh_native_input expected_input=f->input;gh_boot_work expected=*work;gh_native_input_snapshot snapshot;
 C(gh_native_input_tick_device(&expected_input,&expected,&f->pad,&snapshot)&&gh_native_input_store_work(&expected,&snapshot));
 C(gh_soft_reset_step(&reset,boundary,reset_service,&r)==GH_RESET_OK);
 C(r.prepared==1&&r.polls==3&&source->completed==2&&f->ordinal==1&&f->tick==21491);
 C(!memcmp(work,&expected,sizeof(expected)));
 unsigned calls=f->calls;
 C(gh_soft_reset_step(&reset,boundary+1,reset_service,&r)==GH_RESET_OK&&f->calls==calls);
}
int main(int argc,char **argv){
 C(argc==2);gh_disc *disc=NULL;C(gh_disc_open(argv[1],&disc)==GH_DISC_OK);
 size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);void *elf=malloc(elf_size);C(elf);
 C(gh_disc_read_boot_elf(disc,0,elf,elf_size)==GH_DISC_OK);
 gh_native_input_map map;C(gh_native_input_map_from_elf(elf,elf_size,1,&map));
 gh_native_input_config config;gh_native_input_defaults(&config);fixture f={0};
 C(gh_native_input_init(&f.input,&config,map));gh_native_input_focus(&f.input,1);
 gh_boot_work work={0},before,expected;gh_native_input_snapshot controls;
 work.language=1;work.flags=0x1234;
 const gh_native_gamepad_sample frame={0x1000,0,0,0,0,0,0,1};
 C(gh_native_input_tick_device(&f.input,&work,&frame,&controls)&&gh_native_input_store_work(&work,&controls));
 before=work;f.pad=(gh_native_gamepad_sample){0x4000,12000,-17000,0,0,0,0,1};
 gh_native_input reference=f.input;expected=work;
 C(gh_native_input_tick_device(&reference,&expected,&f.pad,&controls)&&gh_native_input_store_work(&expected,&controls));
 gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,disc);dvd.queue_state=2;dvd.current=0;
 dvd.jobs[0].id=71;dvd.jobs[0].state=2;gh_dvd_jobs original_dvd=dvd;
 gh_peripheral_input source={sample,&f,0};int detail=0;uint32_t frontier=0;
 C(gh_peripheral_input_poll_002be200(&source,&dvd,&work,10801,&detail,&frontier)==GH_PERIPHERAL_OK);
 C(!frontier&&!detail&&source.completed==1&&f.calls==1&&f.tick==10801&&f.ordinal==0);
 C(!memcmp(&work,&expected,sizeof(work))&&!memcmp(&dvd,&original_dvd,sizeof(dvd)));
 uint32_t press=0,release=0;memcpy(&press,(uint8_t*)&work+8,4);memcpy(&release,(uint8_t*)&work+12,4);
 C((press&0x80)&&(release&0x40)); /* Same mapping history: Cross released, Square pressed. */
 before=work;
 for(int mode=1;mode<=3;mode++){
  f.mode=mode;
  gh_peripheral_status expected_status=mode==1?GH_PERIPHERAL_NO_SAMPLE:mode==2?GH_PERIPHERAL_CLOSED:GH_PERIPHERAL_INPUT_ERROR;
  C(gh_peripheral_input_poll_002be200(&source,&dvd,&work,10801,&detail,&frontier)==expected_status);
  C(frontier==0x31a808&&source.completed==1&&!memcmp(&before,&work,sizeof(work)));
 }
 source.sample=NULL;unsigned calls=f.calls;
 C(gh_peripheral_input_poll_002be200(&source,&dvd,&work,10801,&detail,&frontier)==GH_PERIPHERAL_NO_SAMPLE);
 C(f.calls==calls&&!memcmp(&before,&work,sizeof(work)));
 dvd.disc=NULL;source.sample=sample;
 C(gh_peripheral_input_poll_002be200(&source,&dvd,&work,10801,&detail,&frontier)==GH_PERIPHERAL_DISC_ERROR);
 C(frontier==0x2019f8&&f.calls==calls&&!memcmp(&before,&work,sizeof(work)));
 dvd.disc=disc;f.mode=0;
 check_reset_tail(&f,&source,&dvd,&work);
 gh_disc_close(disc);free(elf);
 puts("peripheral input: PASS (real fixed media, busy queue independent, same input history, exact Work writes, missing/closed/bad source boundaries)");return 0;
}

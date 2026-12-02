#include "../../src/platform/soft_reset_disc.h"
#include <stdio.h>
#include <stdlib.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {gh_soft_reset_disc archive;gh_disc *disc;unsigned calls;} fixture;
static gh_reset_status service(void *v,uint32_t pc,unsigned argument,int *ready,uint32_t *frontier){
 fixture *f=v;(void)argument;f->calls++;
 if(pc!=0x1ffbf0){*frontier=pc;return GH_RESET_UNSUPPORTED;}
 int detail=0;return gh_soft_reset_disc_step(&f->archive,f->disc,ready,&detail,frontier);
}
int main(int argc,char **argv){
 C(argc==2);fixture f={0};C(gh_disc_open(argv[1],&f.disc)==GH_DISC_OK);
 gh_soft_reset s={0};s.operation=33;
 C(gh_soft_reset_step(&s,100,service,&f)==GH_RESET_PENDING);
 gh_disc_partition_view v;C(gh_disc_partition_snapshot(f.archive.partition,&v));
 C(v.generation==1&&v.state==GH_PARTITION_LOADING&&v.polls==1&&v.reader_open);
 C(gh_soft_reset_step(&s,100,service,&f)==GH_RESET_PENDING&&f.calls==1);
 for(uint64_t field=101;field<105;field++)C(gh_soft_reset_step(&s,field,service,&f)==GH_RESET_PENDING);
 C(gh_soft_reset_step(&s,105,service,&f)==GH_RESET_UNSUPPORTED);
 C(s.frontier==0x30ecf8);
 C(gh_disc_partition_snapshot(f.archive.partition,&v));
 C(v.generation==1&&v.state==GH_PARTITION_READY&&v.polls==6&&v.bytes_read==11568&&!v.reader_open);
 C(f.calls==7&&s.completed_sync==5&&f.archive.attempted);
 int ready=0,detail=0;uint32_t frontier=0;
 C(gh_soft_reset_disc_step(&f.archive,f.disc,&ready,&detail,&frontier)==GH_RESET_OK&&ready);
 C(gh_disc_partition_snapshot(f.archive.partition,&v)&&v.polls==6&&v.generation==1);
 gh_soft_reset_disc_begin(&f.archive);
 C(gh_soft_reset_disc_step(&f.archive,f.disc,&ready,&detail,&frontier)==GH_RESET_PENDING);
 C(gh_disc_partition_snapshot(f.archive.partition,&v)&&v.generation==2&&v.polls==1);
 gh_soft_reset_disc_destroy(&f.archive);C(!f.archive.partition&&!f.archive.attempted);
 /* Latched native failure cannot become an unbounded retry/open loop. */
 f.archive.attempted=1;f.archive.error=GH_DISC_IO;f.archive.frontier=0x322af8;
 for(unsigned i=0;i<3;i++){
  C(gh_soft_reset_disc_step(&f.archive,f.disc,&ready,&detail,&frontier)==GH_RESET_FAILED);
  C(detail==GH_DISC_IO&&frontier==0x322af8&&!ready&&!f.archive.partition);
 }
 gh_soft_reset_disc_begin(&f.archive);
 C(gh_soft_reset_disc_step(&f.archive,f.disc,&ready,&detail,&frontier)==GH_RESET_PENDING);
 gh_soft_reset_disc_destroy(&f.archive);gh_soft_reset_disc_destroy(&f.archive);
 gh_disc_close(f.disc);
 puts("soft reset disc: PASS (one request, six real polls, five fresh fields, stable success/failure, repeat/cancel)");return 0;
}

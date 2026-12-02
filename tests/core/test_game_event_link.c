#include "game_event_link.h"
#include "game_event_resource.h"
#include "game_event_timing.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x)do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
static void wr(void*p,uint32_t n){memcpy(p,&n,4);}
typedef struct {gh_game_event *event;gh_event_module *module;gh_event_link *link;
 const gh_event_timing *timing;unsigned unlinks,frees;int block_free;} guard_context;
static gh_game_event_status quiescent(void *context,gh_event_module_release_phase phase,
 const gh_game_event *event,const gh_event_module *module,const gh_event_link *link,
 uint32_t *frontier,int *relative,int *detail){
 guard_context *g=context;C(g&&g->event==event&&g->module==module&&g->link==link);
 if(g->timing&&g->timing->components){*frontier=0x5578;*relative=1;*detail=77;return GH_EVENT_UNSUPPORTED;}
 if(phase==GH_EVENT_MODULE_VERIFY_UNLINK){C(link->bound&&module->allocation.pointer);g->unlinks++;}
 else {C(!link->bound&&module->allocation.pointer);g->frees++;if(g->block_free){*frontier=0x2a9680;*detail=88;return GH_EVENT_CALLEE;}}
 return GH_EVENT_OK;
}
static void load_module(gh_event_module *module,gh_game_event *event,gh_boot_work *work,gh_dvd_jobs *dvd,gh_heap *heap){
 C(!gh_game_event_module_begin_00297378(module,event,work,dvd,heap));int done=0;
 for(unsigned i=0;i<8&&!done;i++)C(!gh_dvd_pump(dvd)&&!gh_game_event_module_poll_00297428(module,&done));C(done&&module->loaded);
}
int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t en=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(d,0,elf,en));gh_game_event event={0};C(!gh_game_event_from_elf(&event,elf,en));gh_boot_work work={0};gh_heap*heap;C(!gh_heap_create(16*1024*1024,&heap));gh_dvd_jobs dvd;gh_dvd_jobs_init(&dvd,d);gh_event_module m={0};C(!gh_game_event_module_begin_00297378(&m,&event,&work,&dvd,heap));int done=0;for(unsigned i=0;i<8&&!done;i++)C(!gh_dvd_pump(&dvd)&&!gh_game_event_module_poll_00297428(&m,&done));C(done&&m.loaded);gh_event_link link={0};gh_game_event_status error=gh_game_event_link_002be890(&link,&m,elf,en);if(error)printf("link error%d frontier%08X rel%d symbol%u\n",error,link.frontier,link.frontier_relative,link.failed_symbol);C(!error&&link.bound&&link.constructors_done&&link.constructor_calls==1&&link.import_count==122&&link.symbol_count==393&&link.reloc_count==518&&!(event.fields.flags&0x80));for(unsigned i=0;i<3;i++)C(!link.vectors_cf30_cf50[i][0]&&!link.vectors_cf30_cf50[i][1]&&!link.vectors_cf30_cf50[i][2]&&link.vectors_cf30_cf50[i][3]==0x3f800000);
 gh_event_symbol_binding symbol;C(!gh_game_event_link_symbol(&link,"ZeroVec",&symbol)&&symbol.imported&&symbol.identity_resolved&&!symbol.callable_native&&symbol.original_address==0x747b00);C(!gh_game_event_link_symbol(&link,"setEventNo__9cEventEnvi",&symbol)&&!symbol.imported&&symbol.callable_native&&symbol.original_address==0x54b8&&symbol.native_kind==GH_EVENT_BINDING_SET_EVENT_NO);uint32_t frontier;int relative;C(gh_game_event_link_require_native(&link,"setCameraCut__12cEventCameraP15cEventCameraCutUi",&frontier,&relative)==GH_EVENT_UNSUPPORTED&&frontier==0x4b88&&relative);C(gh_game_event_link_require_native(&link,"memset",&frontier,&relative)==GH_EVENT_UNSUPPORTED&&!relative);C(!gh_game_event_link_set_event_no_000054b8(&link,7));uint32_t no;memcpy(&no,link.components.components[0].bytes,4);C(no==7);link.components.components[0].bytes[0x20]=0x55;link.vectors_cf30_cf50[0][0]=0x42280000;C(!gh_game_event_link_002be890(&link,&m,elf,en)&&link.constructor_calls==1&&link.components.components[0].bytes[0x20]==0x55&&link.vectors_cf30_cf50[0][0]==0x42280000);C(!gh_event_components_construct_00297680(&link.components,1)&&link.vectors_cf30_cf50[0][0]==0x42280000&&!link.components.components[0].bytes[0x20]);
 uint8_t*bad=malloc(m.file_bytes);C(bad);memcpy(bad,m.allocation.pointer,m.file_bytes);wr(bad+0xca98,0x1234);gh_event_module broken=m;broken.allocation.pointer=bad;gh_event_link reject={0};memset(reject.vectors_cf30_cf50,0xa5,sizeof(reject.vectors_cf30_cf50));C(gh_game_event_link_002be890(&reject,&broken,elf,en)==GH_EVENT_UNSUPPORTED&&!reject.bound&&!reject.constructors_done&&reject.frontier_relative&&reject.frontier==0x1234&&reject.vectors_cf30_cf50[0][0]==0xa5a5a5a5);free(bad);
 bad=malloc(m.file_bytes);C(bad);memcpy(bad,m.allocation.pointer,m.file_bytes);uint32_t relocation_table,first_site;memcpy(&relocation_table,bad+4,4);memcpy(&first_site,bad+relocation_table,4);bad[relocation_table+4]=7;broken=m;broken.allocation.pointer=bad;reject=(gh_event_link){0};C(gh_game_event_link_002be890(&reject,&broken,elf,en)==GH_EVENT_FORMAT&&!reject.bound&&!reject.constructors_done&&reject.frontier_relative&&reject.frontier==first_site);free(bad);
 uint8_t*badelf=malloc(en);C(badelf);memcpy(badelf,elf,en);unsigned edited=0;for(size_t i=0;i+8<=en;i++)if(!memcmp(badelf+i,"ZeroVec",8)){badelf[i]='X';edited++;}C(edited);reject=(gh_event_link){0};C(gh_game_event_link_002be890(&reject,&m,badelf,en)==GH_EVENT_UNSUPPORTED&&!reject.bound&&reject.failed_symbol==1&&!reject.constructors_done);free(badelf);
 /* Original2962F0: separate actual DATA owner survives module teardown. */
 gh_event_resource data={0};event.fields.data_number=1;
 C(!gh_game_event_resource_begin_00297540(&data,&event,&dvd,heap));done=0;
 for(unsigned i=0;i<8&&!done;i++)C(!gh_dvd_pump(&dvd)&&!gh_game_event_resource_poll_002975d0(&data,&done));
 C(done&&data.loaded&&data.allocation.pointer);void *data_pointer=data.allocation.pointer;size_t data_bytes=gh_heap_used(heap)-m.allocated_bytes;
 event.fields.flags=0x180;event.fields.state=3;event.fields.phase=7;event.fields.text_token=0x12345678;
 guard_context guard={.event=&event,.module=&m,.link=&link};
 gh_event_module_release_bindings bindings={&event,&m,&link,quiescent,&guard};gh_event_module_release release={0};
 uint8_t *module_bytes=m.allocation.pointer;wr(module_bytes+0xcaa4,0x1234);
 C(gh_event_module_release_002962f0(&release,&bindings)==GH_EVENT_UNSUPPORTED&&release.frontier_relative&&release.frontier==0x1234&&link.bound&&m.allocation.pointer==module_bytes&&!guard.unlinks);
 wr(module_bytes+0xcaa4,0);
 bindings.verify_quiescent=NULL;
 C(gh_event_module_release_002962f0(&release,&bindings)==GH_EVENT_UNSUPPORTED&&release.frontier==0x394f20&&link.bound&&!release.stage);
 bindings.verify_quiescent=quiescent;gh_event_timing borrowed={.components=&link.components};guard.timing=&borrowed;
 C(gh_event_module_release_002962f0(&release,&bindings)==GH_EVENT_UNSUPPORTED&&release.frontier==0x5578&&release.frontier_relative&&release.detail==77&&link.bound&&m.allocation.pointer);
 C(!gh_event_timing_abort(&borrowed)&&!borrowed.components);guard.block_free=1;
 C(gh_event_module_release_002962f0(&release,&bindings)==GH_EVENT_CALLEE&&release.stage==1&&release.detail==88&&release.frontier==0x2a9680&&!link.bound&&m.allocation.pointer==module_bytes&&guard.unlinks==1&&guard.frees==1);
 C(event.fields.flags==0x180&&event.fields.text_token==0x12345678&&data.allocation.pointer==data_pointer);
 m.job++;C(gh_event_module_release_002962f0(&release,&bindings)==GH_EVENT_ARGUMENT&&release.stage==1&&m.allocation.pointer==module_bytes&&guard.unlinks==1);m.job--;
 gh_heap *foreign_heap;C(!gh_heap_create(1024,&foreign_heap));m.heap=foreign_heap;
 C(gh_event_module_release_002962f0(&release,&bindings)==GH_EVENT_CALLEE&&release.detail==GH_MEM_OWNER&&release.stage==1&&guard.unlinks==1&&m.allocation.pointer==module_bytes);
 m.heap=heap;guard.block_free=0;C(!gh_event_module_release_002962f0(&release,&bindings)&&release.stage==3&&!release.frontier&&!release.detail&&!release.frontier_relative&&guard.unlinks==1&&guard.frees==2);
 C(!m.allocation.pointer&&!m.requested&&!link.bound&&!event.fields.flags&&!event.fields.state&&!event.fields.phase&&!event.fields.resource_token&&!event.fields.text_token&&data.allocation.pointer==data_pointer&&gh_heap_used(heap)==data_bytes);
 C(gh_game_event_link_symbol(&link,"ZeroVec",&symbol)==GH_EVENT_ARGUMENT);
 C(!gh_event_module_release_002962f0(&release,&bindings)&&guard.unlinks==1&&guard.frees==2&&gh_heap_used(heap)==data_bytes);
 C(!gh_heap_destroy(foreign_heap));
 /* Inactive (including bit100) skips DllFree, frees only module+10. */
 event.fields.flags=0x100;load_module(&m,&event,&work,&dvd,heap);
 C(gh_event_module_release_002962f0(&release,&bindings)==GH_EVENT_ARGUMENT&&m.allocation.pointer); /* old invocation cannot free a new generation */
 release=(gh_event_module_release){0};guard.unlinks=guard.frees=0;
 C(!gh_event_module_release_002962f0(&release,&bindings)&&!guard.unlinks&&guard.frees==1&&gh_heap_used(heap)==data_bytes&&data.allocation.pointer==data_pointer);
 /* Pending DVD is not completion or a cancellation invented by2962F0. */
 C(!gh_game_event_module_begin_00297378(&m,&event,&work,&dvd,heap)&&gh_dvd_check(&dvd,m.job));uint32_t pending=m.job;release=(gh_event_module_release){0};
 C(gh_event_module_release_002962f0(&release,&bindings)==GH_EVENT_UNSUPPORTED&&release.frontier==0x201098&&gh_dvd_check(&dvd,pending)&&m.allocation.pointer&&!release.stage);
 done=0;for(unsigned i=0;i<8&&!done;i++)C(!gh_dvd_pump(&dvd)&&!gh_game_event_module_poll_00297428(&m,&done));C(done);
 C(!gh_event_module_release_002962f0(&release,&bindings)&&gh_heap_used(heap)==data_bytes);
 /* Flags cannot disguise a still-published module as inactive. */
 load_module(&m,&event,&work,&dvd,heap);C(!gh_game_event_link_002be890(&link,&m,elf,en));release=(gh_event_module_release){0};
 C(gh_event_module_release_002962f0(&release,&bindings)==GH_EVENT_UNSUPPORTED&&release.frontier==0x2be8b0&&link.bound&&m.allocation.pointer);
 event.fields.flags|=0x80;release=(gh_event_module_release){0};C(!gh_event_module_release_002962f0(&release,&bindings)&&gh_heap_used(heap)==data_bytes);
 /* No module does not mean DATA:297660 only clears its diagnostic field. */
 release=(gh_event_module_release){0};event.fields.resource_token=0x1234;
 C(gh_event_module_release_002962f0(&release,&bindings)==GH_EVENT_UNSUPPORTED&&release.frontier==0x2a9680&&event.fields.resource_token==0x1234);
 event.fields.resource_token=0;event.fields.text_token=0x5678;event.fields.load_handle=77;
 C(!gh_event_module_release_002962f0(&release,&bindings)&&!event.fields.text_token&&event.fields.load_handle==77&&data.allocation.pointer==data_pointer&&gh_heap_used(heap)==data_bytes);
 C(!gh_game_event_resource_abort(&data)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_disc_close(d);free(elf);puts("PASS actual EventSNR2 all122 imports/518 relocs, sole46B8 ctor3VF0 writes once; ONE15banks+vectors mutablelifetime, unknowncode notcallable, strictmissingimport/unknownctor. No guestcode execution or playback claim");return 0;}

#include "../../src/core/mc_exit.h"
#include "../platform/test_scratch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x)do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {gh_mc_task_state s;gh_mc_task_bindings b;gh_mc_control_state control;gh_mc_exit_state exit;gh_heap*wrong;int mode,finished,saw_busy,saw_owner;unsigned draw_calls;gh_mc_task_status result;} flow;
static gh_id_error reject_draw(void*context,const gh_id_draw_job*job){flow*f=context;C(job&&f->s.checks.icon_work.pointer&&*f->b.game_suspend_word&&f->s.id_base.entries&&f->s.module_loaded&&(f->b.work->flags&0x4000));f->draw_calls++;return GH_ID_UNSUPPORTED;}
static void entry(void*context,int32_t unused){
 flow*f=context;gh_mc_task_state*s=&f->s;gh_mc_task_bindings*b=&f->b;gh_heap*real_heap=b->subscreen_heap,*real_module=b->module_heap;gh_mc_result card;int done;C(unused==5);C(gh_mc_task_prepare_002ae8a8(s,b)==GH_MC_TASK_CONTROL_FRONTIER);C(gh_mc_control_advance(&f->control,s,b)==GH_MC_BOOT_OK);
 // Controlleddone fixture, not simulateduserconfirmation/SFXsuccess.
 s->checks.done=1;if(f->mode==0){f->result=gh_mc_exit_run_final_frame(&f->exit,&f->control,s,b,NULL,NULL,reject_draw,f);C(f->result==GH_MC_TASK_ID_ERROR&&f->draw_calls==1&&!f->exit.frame_completed&&s->module_loaded&&s->id_base.entries);C(gh_mc_exit_run_final_frame(&f->exit,&f->control,s,b,NULL,NULL,reject_draw,f)==GH_MC_TASK_ID_ERROR&&f->draw_calls==1);f->finished=1;return;}
 // Actual originalhide branch: Trans hasno visiblejobs. reject_draw cannot
 // fake successfulrender and mustneverbecalled in this successfultestcase.
 s->id_base.hide=1;if(f->mode==2)b->subscreen_heap=f->wrong;if(f->mode==3)b->module_heap=f->wrong;
 f->result=gh_mc_exit_run_final_frame(&f->exit,&f->control,s,b,NULL,NULL,reject_draw,f);
 if(f->mode==2){C(f->result==GH_MC_TASK_MEMORY_ERROR&&f->exit.stage==GH_MC_EXIT_ICONS&&f->exit.memory_error==GH_MEM_OWNER);C(s->checks.icon_work.pointer&&*b->game_suspend_word&&s->id_base.entries&&(b->work->flags&0x4000));f->saw_owner=1;b->subscreen_heap=real_heap;f->result=gh_mc_exit_run_final_frame(&f->exit,&f->control,s,b,NULL,NULL,reject_draw,f);}
 C(f->result==GH_MC_TASK_BUSY&&f->exit.stage==GH_MC_EXIT_CARD_END&&f->exit.card_error==GH_MC_BUSY);C(!s->checks.icon_work.pointer&&*b->game_suspend_word==(f->mode==4?9:0)&&!s->id_base.entries&&!b->id_manager->pair[11].bound&&!s->id_resource.allocation.pointer&&!(s->flags&0x50000000)&&!(b->work->flags&0x4000)&&s->module_loaded&&s->module.pointer);f->saw_busy=1;
 C(gh_memory_card_poll(b->card,&done,&card)==GH_MC_OK&&done);f->result=gh_mc_exit_run_final_frame(&f->exit,&f->control,s,b,NULL,NULL,reject_draw,f);
 if(f->mode==3){C(f->result==GH_MC_TASK_MEMORY_ERROR&&f->exit.stage==GH_MC_EXIT_MODULE_FREE&&f->exit.memory_error==GH_MEM_OWNER&&!s->module_loaded&&s->module.pointer);C(gh_memory_card_request_info(b->card)==GH_MC_ENDED);f->saw_owner=1;b->module_heap=real_module;f->result=gh_mc_exit_run_final_frame(&f->exit,&f->control,s,b,NULL,NULL,reject_draw,f);}
 C(f->result==GH_MC_TASK_OK&&f->exit.body_finished&&f->exit.tail_entry==0x30da08&&f->exit.frame_completed&&!f->draw_calls);C(gh_memory_card_request_info(b->card)==GH_MC_ENDED);C(gh_mc_exit_run_final_frame(&f->exit,&f->control,s,b,NULL,NULL,reject_draw,f)==GH_MC_TASK_BUSY);f->finished=1;
}
int main(int argc,char**argv){gh_disc*disc;gh_dvd_jobs dvd;gh_heap*heap,*module,*wrong;gh_r207_allocation language_alloc;gh_disc_entry de;gh_bundle language;gh_bundle_entry idd;gh_font_state fonts={0};gh_packed_message_state packed={0};gh_id_state*id;gh_id_runtime*runtime;gh_boot_work work;int32_t suspend;size_t index,baseline;unsigned mode;C(argc==2&&gh_disc_open(argv[1],&disc)==GH_DISC_OK);C(gh_heap_create(8*1024*1024,&heap)==GH_MEM_OK&&gh_heap_create(1024*1024,&module)==GH_MEM_OK&&gh_heap_create(1024,&wrong)==GH_MEM_OK);gh_dvd_jobs_init(&dvd,disc);C(gh_dvd_read_alloc(&dvd,"etc/core_usa.bin",&language_alloc,heap,0,0,0,0));C(gh_dvd_pump(&dvd)==GH_DVD_OK&&gh_disc_find(disc,"etc/core_usa.bin",&index)==GH_DISC_OK&&gh_disc_entry_at(disc,index,&de)==GH_DISC_OK&&gh_bundle_open(language_alloc.pointer,(size_t)de.size,&language)==GH_BUNDLE_OK);id=calloc(1,sizeof(*id));C(id&&gh_id_find_language_data(&language,&idd)==GH_MENU_OK&&gh_id_system_init_002acc70(id,&idd)==GH_MENU_OK&&gh_id_runtime_create(id,1,&runtime)==GH_ID_OK&&gh_font_initialize(&fonts,&language,1)==GH_FONT_OK);baseline=gh_heap_used(heap);
 char scratch[GH_TEST_SCRATCH_PATH_BYTES],absent_profile[GH_TEST_SCRATCH_PATH_BYTES];
 C(gh_test_scratch_open(scratch,absent_profile,"absent-profile"));
 for(mode=0;mode<5;mode++){flow f={0};gh_task_record32 records[3]={{0}};gh_task_manager manager={records,3,0,-1,3,0,0,0};int32_t slot;unsigned ticks=0;uint32_t busy;int observed_sleep=0;memset(&work,0,sizeof(work));work.language=1;work.phase569=2;work.flags=0x80000;suspend=mode==4?9:0;f.mode=(int)mode;f.wrong=wrong;f.b=(gh_mc_task_bindings){&dvd,module,heap,NULL,NULL,id,runtime,&fonts,&packed,&language,&work,&suspend};C(gh_memory_card_open(absent_profile,&f.b.card)==GH_MC_OK);C(gh_task_threads_create(&manager,&f.b.threads)==GH_THREAD_OK&&gh_task_threads_start(f.b.threads,-1,entry,&f,5,&slot)==GH_THREAD_OK);
  while(!f.finished&&ticks++<12){C(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK);if(mode&&f.exit.frame_attempted&&!f.exit.frame_completed){observed_sleep=1;C(f.s.checks.icon_work.pointer&&suspend==(mode==4?9:1)&&f.s.id_base.entries&&f.s.module.pointer);C(f.exit.stage==GH_MC_EXIT_FINAL_FRAME);}C(gh_dvd_pump(&dvd)==GH_DVD_OK);}C(f.finished);if(!mode){C(gh_mc_task_abort(&f.s,&f.b)==GH_MC_TASK_OK);}else{C(observed_sleep&&f.saw_busy&&f.exit.frame_completed&&f.exit.pool_reclaimed);C(mode==1||mode==4||f.saw_owner);C(!f.s.module.pointer&&!f.s.module_loaded&&f.s.stage==5&&suspend==(mode==4?9:0)&&work.flags==0x80000);memcpy(&busy,(unsigned char*)&work+0x5e8,4);C(!(busy&0x80000000));C(gh_memory_card_end(f.b.card)==GH_MC_OK);}
  C(gh_task_threads_destroy(f.b.threads)==GH_THREAD_OK);gh_memory_card_close(f.b.card);C(gh_heap_used(heap)==baseline&&gh_heap_used(module)==0&&!id->pool_used&&!id->job_count);}
 gh_mc_task_state unloaded={0};
 gh_mc_task_bindings owners={.module_heap=wrong};
 uint32_t frontier=0;
 C(!gh_heap_allocate(module,32,16,&unloaded.module));
 C(gh_mc_module_unload_002ae5e8(&unloaded,&owners,&frontier)==GH_MC_TASK_MEMORY_ERROR&&frontier==0x2a9680&&unloaded.module.pointer);
 owners.module_heap=module;
 C(!gh_mc_module_unload_002ae5e8(&unloaded,&owners,&frontier)&&!frontier&&!unloaded.module.pointer&&!gh_heap_used(module));
 C(!gh_mc_module_unload_002ae5e8(&unloaded,&owners,&frontier));
 C(gh_test_scratch_directory(scratch,0));
 C(gh_id_runtime_destroy(runtime)==GH_ID_OK);free(id);C(gh_heap_release(heap,language_alloc)==GH_MEM_OK&&gh_heap_destroy(heap)==GH_MEM_OK&&gh_heap_destroy(module)==GH_MEM_OK&&gh_heap_destroy(wrong)==GH_MEM_OK);gh_disc_close(disc);puts("PASS actualISO67ID normalexit: truefinalfiberSleep, nofakehiddenTransdraw; icons/suspend/ID/pair/resource/flags/End/unlink/free/busy/tail order, pendingcardBUSY and wrongowners retainprefix; failedvisibleconsumer nevercleans");return 0;}

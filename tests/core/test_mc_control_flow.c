#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../src/core/mc_control_flow.h"
#include "../../src/core/mc_exit.h"
#include "../../src/core/se_voice.h"
#include "../../src/platform/native_input.h"
#include "../platform/test_scratch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x)do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
typedef struct {gh_mc_task_state task;gh_mc_task_bindings b;gh_mc_control_state control;gh_mc_control_flow flow;gh_mc_exit_state exit;gh_native_input input;gh_se_voice_engine*voice;unsigned sounds,choice_sounds,controls,sleeps;uint32_t handles[8];int missing_sound,finished,automatic;gh_mc_boot_error result;} run;
static int sound(void*context,const gh_mc_sound_request*r){run*f=context;uint32_t handle;C(r->bank==0&&r->parameter3==-1&&r->parameter4==-1&&!r->parameter5&&!r->parameter6);gh_voice_status e=gh_se_voice_request_origin(f->voice,(int16_t)r->bank,(int16_t)r->sound_id,r->parameter3,r->parameter4,r->parameter5,r->parameter6,&handle);C(e==GH_VOICE_OK&&handle&&f->sounds<8);f->handles[f->sounds++]=handle;if(r->sound_id==0x161)f->choice_sounds++;return 0;}
static gh_id_error reject_draw(void*context,const gh_id_draw_job*j){(void)context;(void)j;C(0);return GH_ID_UNSUPPORTED;}
static void input(run*f,unsigned key){gh_native_input_snapshot s;gh_native_input_key(&f->input,'Z',key=='Z');gh_native_input_key(&f->input,39,key==39);C(gh_native_input_tick(&f->input,0,&s));memcpy((unsigned char*)f->b.work+8,&s.raw_pressed,4);memcpy((unsigned char*)f->b.work+0x1a0,&s.pressed,8);memcpy((unsigned char*)f->b.work+0x1b0,&s.repeat_menu,8);}

/* Final-scan boundary cases: supply SlotCheck's already decoded F8 outcome
 * and the completed header scan's mask. Low-space cases are controlled state
 * fixtures, not a claim that the host volume actually has less than 150KB.
 * The ordinary task below separately exercises the real ample-space backend. */
static void free_space_dispatch_cases(run *f)
{
    gh_mc_task_state *task=&f->task;
    const gh_mc_boot_checks initial_checks=task->checks;
    const gh_mc_control_state initial_control=f->control;
    const gh_boot_work initial_work=*f->b.work;
    const uint32_t initial_flags=task->flags;
    uint8_t *record=initial_checks.icon_work.pointer;
    uint8_t initial_record[GH_MC_SAVE_HEADER_BYTES];
    memcpy(initial_record,record,sizeof(initial_record));
    for(unsigned ample=0;ample<2;++ample){
        for(unsigned occupied=0;occupied<2;++occupied){
            task->checks=initial_checks;
            /* SlotCheck establishes mode2; the icon/header scans have both
             * completed at this boundary. A set mask must describe a valid
             * nonempty header, not workInit's -1 empty-slot sentinel. */
            task->checks.mode=2;
            task->checks.phase=2;
            task->checks.frame=1;
            task->checks.file_index=20;
            task->checks.load_index=20;
            task->checks.present_mask=occupied;
            task->checks.has_min_free_space=(uint8_t)ample;
            memcpy(record,initial_record,sizeof(initial_record));
            if(occupied){
                const uint32_t version=UINT32_C(0x3dcccccd),slot_marker=0;
                memset(record,0,GH_MC_SAVE_HEADER_BYTES);
                memcpy(record,&version,4);
                memcpy(record+4,&slot_marker,4);
            }
            uint32_t version,slot_marker;
            memcpy(&version,record,4);
            memcpy(&slot_marker,record+4,4);
            C(occupied?(version==UINT32_C(0x3dcccccd)&&slot_marker==0):slot_marker==UINT32_MAX);
            f->control=(gh_mc_control_state){0};
            *f->b.work=initial_work;
            task->flags=initial_flags;
            gh_mc_control_flow flow={0};
            C(gh_mc_control_flow_advance(&flow,&f->control,task,&f->b,NULL,NULL)==GH_MC_BOOT_OK);
            C(flow.completed_controls==1&&!flow.failure);
            if(ample){
                C(task->checks.done&&task->checks.phase==2&&task->checks.error==-1);
            }else{
                C(!task->checks.done&&task->checks.phase==3&&task->checks.error==(occupied?10:2));
                C(gh_mc_control_flow_advance(&flow,&f->control,task,&f->b,NULL,NULL)==GH_MC_BOOT_OK);
                C(task->checks.mode==(occupied?0x19:0x14)&&!task->checks.done);
                gh_id_entry *message;
                C(gh_id_base_get_work_002aa410(f->b.id_runtime,&task->id_base,0x41,&message,0)==GH_ID_OK);
                C(message->message==(occupied?0x2021:0x2020));
            }
        }
    }
    task->checks=initial_checks;
    f->control=initial_control;
    *f->b.work=initial_work;
    task->flags=initial_flags;
    memcpy(record,initial_record,sizeof(initial_record));
    C(!memcmp(record,initial_record,sizeof(initial_record)));
    puts("PASS Control consumes SlotCheck F8 for ample/low-space and empty/occupied final scans; real original low-space messages retained");
}
static void entry(void*context,int32_t unused){run*f=context;gh_mc_task_state*s=&f->task;C(unused==7);C(gh_mc_task_prepare_002ae8a8(s,&f->b)==GH_MC_TASK_CONTROL_FRONTIER);s->id_base.hide=1;
 if(f->automatic)free_space_dispatch_cases(f);
 for(unsigned n=0;n<30;n++){unsigned key=0;uint32_t before=s->checks.frame;if(s->checks.phase==3&&s->checks.subphase==1&&(s->checks.mode==0x12||s->checks.mode==0x14))key='Z';else if(s->checks.phase==3&&s->checks.mode==0x17)key=f->flow.error.choice? 'Z':39;input(f,key);
  f->result=gh_mc_control_flow_advance(&f->flow,&f->control,s,&f->b,f->missing_sound?NULL:sound,f);
  if(f->result==GH_MC_BOOT_UNSUPPORTED){C(f->missing_sound&&f->flow.first_unported==0x2cb8a0&&!s->checks.done&&s->checks.subphase==1&&s->checks.frame==before);C(gh_mc_control_flow_advance(&f->flow,&f->control,s,&f->b,sound,f)==GH_MC_BOOT_UNSUPPORTED&&!f->sounds);f->finished=1;return;}
  if(f->result==GH_MC_BOOT_NEEDS_SLEEP){uint32_t count=f->flow.delay_remaining,frame=s->checks.frame;C(count==29&&f->flow.completed_controls==1);while(f->result==GH_MC_BOOT_NEEDS_SLEEP){input(f,0);f->result=gh_mc_control_flow_delay_frame(&f->flow,&f->control,s,&f->b,NULL,NULL,reject_draw,f);f->sleeps++;if(f->result==GH_MC_BOOT_NEEDS_SLEEP)C(s->checks.frame==frame&&f->flow.completed_controls==1);}C(s->checks.phase==1&&s->checks.frame==1&&f->flow.delay_frames_completed==count&&f->flow.completed_controls==2);}
  C(f->result==GH_MC_BOOT_OK);f->controls++;if(s->checks.done){if(f->automatic){C(s->checks.has_min_free_space&&s->checks.mode==2&&!f->sounds&&!f->choice_sounds&&!s->checks.present_mask);}else C(s->checks.mode==0x17&&f->flow.error.choice==1&&f->sounds==3&&f->choice_sounds==1);C(gh_mc_exit_run_final_frame(&f->exit,&f->control,s,&f->b,NULL,NULL,reject_draw,f)==GH_MC_TASK_OK);f->sleeps++;C(f->exit.tail_entry==0x30da08&&f->exit.body_finished);f->finished=1;return;}
  C(gh_mc_control_sleep_frame(&f->control,s,&f->b,NULL,NULL,reject_draw,f)==GH_ID_OK);f->sleeps++;
 }C(0);
}
static void*asset(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;void*b;C(gh_disc_find(d,path,&i)==GH_DISC_OK&&gh_disc_entry_at(d,i,&e)==GH_DISC_OK);*n=(size_t)e.size;b=malloc(*n);C(b&&gh_disc_read(d,i,0,b,*n)==GH_DISC_OK);return b;}
int main(int argc,char**argv){gh_disc*disc;gh_heap*heap,*module;gh_r207_allocation lang_alloc;gh_dvd_jobs dvd;gh_bundle language;gh_bundle_entry idd;gh_id_state*id;gh_id_runtime*runtime;gh_font_state fonts={0};gh_packed_message_state packed={0};gh_boot_work work;int32_t suspend;gh_audio_registry*registry;gh_audio_token token;gh_audio_output*output;gh_se_mix mix;int32_t native;void*data;size_t n,baseline;unsigned char*elf;gh_native_input_map map;gh_native_input_config config;char scratch[GH_TEST_SCRATCH_PATH_BYTES],absent_profile[GH_TEST_SCRATCH_PATH_BYTES];char profile[GH_TEST_SCRATCH_PATH_BYTES];C(argc==2&&gh_disc_open(argv[1],&disc)==GH_DISC_OK);C(gh_heap_create(8*1024*1024,&heap)==GH_MEM_OK&&gh_heap_create(1024*1024,&module)==GH_MEM_OK);gh_dvd_jobs_init(&dvd,disc);C(gh_dvd_read_alloc(&dvd,"etc/core_usa.bin",&lang_alloc,heap,0,0,0,0)&&gh_dvd_pump(&dvd)==GH_DVD_OK);data=asset(disc,"etc/core_usa.bin",&n);C(gh_bundle_open(data,n,&language)==GH_BUNDLE_OK);id=calloc(1,sizeof(*id));C(id&&gh_id_find_language_data(&language,&idd)==GH_MENU_OK&&gh_id_system_init_002acc70(id,&idd)==GH_MENU_OK&&gh_id_runtime_create(id,1,&runtime)==GH_ID_OK&&gh_font_initialize(&fonts,&language,1)==GH_FONT_OK);baseline=gh_heap_used(heap);
 C(gh_audio_registry_create(&registry)==GH_AUDIO_OK);{size_t bytes;void*ses=asset(disc,"se/core.ses",&bytes);C(gh_audio_commit_se(registry,0,ses,bytes,&token)==GH_AUDIO_OK);free(ses);}C(gh_audio_output_create(&output,&native)==GH_VOICE_OK&&gh_audio_output_set_gain(output,0)==GH_VOICE_OK);C(gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)==GH_VOICE_OK);
 n=(size_t)gh_disc_boot_elf_size(disc);elf=malloc(n);C(elf&&gh_disc_read_boot_elf(disc,0,elf,n)==GH_DISC_OK&&gh_native_input_map_from_elf(elf,n,1,&map));gh_native_input_defaults(&config);C(gh_test_scratch_open(scratch,absent_profile,"absent-profile"));C(gh_test_scratch_child(profile,scratch,"empty-profile"));C(gh_test_scratch_directory(profile,1));
 for(unsigned mode=0;mode<3;mode++){run f={0};gh_task_record32 records[3]={{0}};gh_task_manager manager={records,3,0,-1,3,0,0,0};int32_t slot;unsigned visits=0;uint32_t active;memset(&work,0,sizeof(work));work.language=1;work.phase569=2;suspend=0;f.b=(gh_mc_task_bindings){&dvd,module,heap,NULL,NULL,id,runtime,&fonts,&packed,&language,&work,&suspend};f.missing_sound=mode==2;f.automatic=mode==1;C(gh_native_input_init(&f.input,&config,map));gh_native_input_focus(&f.input,1);C(gh_memory_card_open(mode==1?profile:absent_profile,&f.b.card)==GH_MC_OK);C(gh_se_voice_create(registry,output,&mix,&f.voice)==GH_VOICE_OK);C(gh_task_threads_create(&manager,&f.b.threads)==GH_THREAD_OK&&gh_task_threads_start(f.b.threads,-1,entry,&f,7,&slot)==GH_THREAD_OK);
  while(!f.finished&&visits++<150){C(gh_tasks_run_matching_002d52a0(&manager).status==GH_TASK_OK&&gh_dvd_pump(&dvd)==GH_DVD_OK&&gh_se_voice_update(f.voice)==GH_VOICE_OK);}C(f.finished);if(mode==2){C(gh_mc_task_abort(&f.task,&f.b)==GH_MC_TASK_OK);}else{C(f.exit.body_finished&&gh_heap_used(heap)==baseline&&!gh_heap_used(module)&&!suspend);C(f.flow.delay_frames_completed==(mode==1?29:0));C(f.flow.completed_controls==f.controls);}
  active=0;for(unsigned i=0;i<f.sounds;i++){gh_se_voice_info info;if(gh_se_voice_query(f.voice,f.handles[i],&info)==GH_VOICE_OK){C(info.native_voice&&!info.pending);active++;}}if(!f.missing_sound&&!f.automatic)C(active>0);printf("case%u visits%u controls%u actualSleeps%u delayFrames%llu nativeSFX%u done%u frontier%08x\n",mode,visits,f.controls,f.sleeps,(unsigned long long)f.flow.delay_frames_completed,f.sounds,f.task.checks.done,f.flow.first_unported);gh_se_voice_destroy(f.voice);C(gh_task_threads_destroy(f.b.threads)==GH_THREAD_OK);gh_memory_card_close(f.b.card);C(gh_heap_used(heap)==baseline&&!gh_heap_used(module));}
 C(gh_test_scratch_directory(profile,0));C(gh_test_scratch_directory(scratch,0));free(elf);gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);C(gh_id_runtime_destroy(runtime)==GH_ID_OK);free(id);free(data);C(gh_heap_release(heap,lang_alloc)==GH_MEM_OK&&gh_heap_destroy(heap)==GH_MEM_OK&&gh_heap_destroy(module)==GH_MEM_OK);gh_disc_close(disc);puts("PASS realISO MCControl ample empty card exits without warning; absent card retains original prompt/choice, real SFX and missingSFX frontier; originalSetDisp/frame and29realinternaldelayframes");return 0;}

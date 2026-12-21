/* Actual1FEAA0->1FEE00/1FF4D0->2CB278 then1FF238/Sleep1.
 * Retains canonicalholder count/tenbankIDs and originalextra-kind ordering. */
#include "game_object_sounds.h"
#include <string.h>
static gh_object_status fail(uint32_t*f,uint32_t pc,gh_object_status e){if(f)*f=pc;return e;}
static uint32_t remap(uint32_t id){switch(id){case 0x200:return 0x227;case 0x203:return 0x22a;case 0x204:return 0x22b;case 0x21a:return 0x22c;case 0x21b:return 0x22d;case 0x21d:return 0x22e;case 0x21e:return 0x22f;case 0x225:return 0x24d;case 0x240:return 0x24a;case 0x242:return 0x243;case 0x249:return 0x24e;default:return id;}}
static gh_object_status bank_status(gh_enemy_se_status e){return e==GH_ENEMY_SE_MEMORY?GH_OBJECT_MEMORY:e==GH_ENEMY_SE_DISC?GH_OBJECT_DISC:e==GH_ENEMY_SE_BUSY?GH_OBJECT_BUSY:GH_OBJECT_UNSUPPORTED;}
gh_object_status gh_enemy_se_object_sound_check(void*context,int32_t slot,int*out,uint32_t*f){if(f)*f=0;if(!out)return GH_OBJECT_ARGUMENT;if(slot==-1){*out=1;return GH_OBJECT_OK;}gh_enemy_se_banks*b=context;if(!b)return fail(f,0x2cb778,GH_OBJECT_UNSUPPORTED);gh_enemy_se_status e=gh_enemy_se_ready_002cb778(b,slot,out);return e?fail(f,gh_enemy_se_frontier(b)?gh_enemy_se_frontier(b):0x2cb778,bank_status(e)):GH_OBJECT_OK;}
gh_object_status gh_game_object_sounds_001feaa0(gh_object_sound_load*op,gh_game_objects*m,uint32_t kind,uint32_t dependency,uint32_t flags,const gh_boot_work*w,gh_enemy_se_banks*banks,gh_task_threads*threads,uint32_t*f){if(f)*f=0;if(!op||!m||!w||!f)return GH_OBJECT_ARGUMENT;if(op->stage&&(op->manager!=m||op->kind!=kind||op->dependency!=dependency||op->flags!=flags||op->work!=w||(op->banks&&op->banks!=banks)||(op->threads&&op->threads!=threads)))return GH_OBJECT_BUSY;if(op->stage){if(!op->banks)op->banks=banks;if(!op->threads)op->threads=threads;}if(op->stage==3)return GH_OBJECT_OK;gh_object_view source;gh_object_status e=gh_game_objects_find(m,kind,&source);
 if(!op->stage){op->manager=m;op->kind=kind;op->dependency=dependency;op->flags=flags;op->work=w;op->banks=banks;op->threads=threads;if(e==GH_OBJECT_MISSING){op->missing=1;op->stage=3;return GH_OBJECT_OK;}if(e)return fail(f,0x1fee00,e);op->source=source.bytes;uint32_t request=(flags&1)?remap(dependency):dependency;if((uint16_t)w->room==0x504&&request-0x250u<2){op->stage=3;return GH_OBJECT_OK;}op->requests[op->count++]=request;if(kind==0x211){op->requests[op->count++]=0x200;op->requests[op->count++]=0x203;op->requests[op->count++]=0x227;op->requests[op->count++]=0x22a;}else if(kind==0x264)op->requests[op->count++]=0x263;else if(kind==0x278)op->requests[op->count++]=0x20f;op->stage=1;}else if(e||source.bytes!=op->source)return fail(f,0x1fee00,e?e:GH_OBJECT_BUSY);
 if(op->stage==1){for(;op->cursor<op->count;op->cursor++){uint32_t request=op->requests[op->cursor];if(request-0x200u>=0xffu)continue;uint32_t disabled;memcpy(&disabled,(const uint8_t*)w+0x5e4,4);if(disabled&0x20000000u)continue;uint32_t count;int32_t slots[10];e=gh_game_objects_sound_slots(m,kind,&count,slots);if(e)return fail(f,0x1ff4d0,e);if(count>=10)return fail(f,0x1ff4d0,GH_OBJECT_BOUNDS);if(!banks)return fail(f,0x2cb278,GH_OBJECT_UNSUPPORTED);int32_t result;gh_enemy_se_status status=gh_enemy_se_request_002cb278(banks,w,(int32_t)request,&result);if(status)return fail(f,gh_enemy_se_frontier(banks),bank_status(status));if(result!=-1){e=gh_game_objects_append_sound_slot(m,kind,result);if(e)return fail(f,0x1ff4d0,e);}}op->stage=2;}
 if(op->stage==2){
  gh_object_resource_bindings binding={.sound_check=gh_enemy_se_object_sound_check,.sound_context=banks};
  for(;;){
   int ready=0;
   e=gh_game_objects_check_ready_001ff238(m,kind,&binding,&ready,f);
   if(e)return e;
   if(ready)break;
   gh_task_threads *current=gh_task_threads_current();
   gh_task_threads *wait=current?current:threads;
   if(!wait||gh_task_threads_sleep(wait,1))return fail(f,0x2d5250,GH_OBJECT_THREAD);
  }
  op->stage=3;
 }
 return GH_OBJECT_OK;
}

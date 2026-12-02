#include "game_cockpit_tutorial.h"
#include "game_scenario_soft_event.h"
#include <stdio.h>
#include <string.h>
static gh_tutorial_status fail(gh_cockpit_tutorial*s,uint32_t pc,gh_tutorial_status e){s->frontier=pc;return e;}
static gh_tutorial_status idfail(gh_cockpit_tutorial*s,uint32_t pc,gh_id_error e){s->id_error=e;return fail(s,pc,GH_TUTORIAL_ID);}
static int contains(const gh_cockpit_tutorial*s,const void*p){uintptr_t a=(uintptr_t)s->resource.pointer,v=(uintptr_t)p;return p&&s->resource.pointer&&v>=a&&v-a<s->image.size;}
gh_tutorial_status gh_cockpit_tutorial_room_init_00147028(gh_cockpit_tutorial*s,const gh_tutorial_bindings*b){
 static const char*const formats[]={"id/%s.idd","id/local/US/%s_US.idd","id/local/EN/%s_EN.idd","id/local/FR/%s_FR.idd","id/local/GE/%s_GE.idd","id/local/IT/%s_IT.idd","id/local/SP/%s_SP.idd"};
 if(!s||!b||!b->cockpit||!b->dvd||!b->dvd->disc||!b->room_heap||!b->id||!b->fonts||!b->packed||!b->work)return GH_TUTORIAL_ARGUMENT;
 gh_cockpit_tutorial_view view;gh_id_error e=gh_game_cockpit_get_tutorial(b->cockpit,&view);if(e)return idfail(s,0x147028,e);if(view.manager!=b->id)return GH_TUTORIAL_ARGUMENT;
 if(!s->bound){s->b=*b;s->bound=1;}else if(s->b.cockpit!=b->cockpit||s->b.dvd!=b->dvd||s->b.room_heap!=b->room_heap||s->b.id!=b->id||s->b.fonts!=b->fonts||s->b.packed!=b->packed||s->b.work!=b->work)return GH_TUTORIAL_ARGUMENT;
 if(s->complete)return GH_TUTORIAL_OK;
 if(s->stage==0){if(view.data_present){if(!s->resource.pointer||!s->pair_bound)return fail(s,0x147028,GH_TUTORIAL_BUSY);s->stage=5;}else{
   if(s->resource.pointer||b->id->pair[0x1d].bound)return fail(s,0x200cb0,GH_TUTORIAL_BUSY);
   size_t index;gh_disc_entry entry;gh_disc_error found=GH_DISC_NOT_FOUND;int lang=b->work->language;
   if((unsigned)lang<7){(void)snprintf(s->path,sizeof(s->path),formats[lang],"idTutorial");found=gh_disc_find(b->dvd->disc,s->path,&index);if(found!=GH_DISC_OK&&found!=GH_DISC_NOT_FOUND)return fail(s,0x2acfa8,GH_TUTORIAL_DVD);}
   if(found!=GH_DISC_OK){(void)snprintf(s->path,sizeof(s->path),formats[0],"idTutorial");if(gh_disc_find(b->dvd->disc,s->path,&index))return fail(s,0x2acfa8,GH_TUTORIAL_DVD);}
   if(gh_disc_entry_at(b->dvd->disc,index,&entry)||entry.size>SIZE_MAX)return fail(s,0x200cb0,GH_TUTORIAL_DVD);
   s->job=gh_dvd_read_alloc(b->dvd,s->path,&s->resource,b->room_heap,0,0,0,0);if(!s->job)return fail(s,0x200cb0,b->dvd->last_error==GH_DVD_MEMORY?GH_TUTORIAL_MEMORY:GH_TUTORIAL_DVD);
   s->image=(gh_bundle_entry){0};s->image.bytes=s->resource.pointer;s->image.size=(size_t)entry.size;
   e=gh_game_cockpit_tutorial_mark_resource(b->cockpit,s->job);if(e)return idfail(s,0x200cb0,e);s->stage=1;
  }}
 if(s->stage==1){while(gh_dvd_check(b->dvd,s->job))if(gh_dvd_pump(b->dvd)!=GH_DVD_OK)return fail(s,0x201160,GH_TUTORIAL_DVD);if(b->dvd->failed_id==s->job)return fail(s,0x201160,GH_TUTORIAL_DVD);s->stage=2;}
 if(s->stage==2){if(gh_id_set_data_002accf8(b->id,0x1d,&s->image))return fail(s,0x2accf8,GH_TUTORIAL_ID);s->pair_bound=1;s->stage=3;}
 if(s->stage==3){e=gh_game_cockpit_tutorial_begin_base(b->cockpit);if(e)return idfail(s,gh_game_cockpit_frontier(b->cockpit)?gh_game_cockpit_frontier(b->cockpit):0x2a9ea0,e);s->stage=4;}
 if(s->stage==4){e=gh_packed_message_bind(view.base,b->id,b->fonts,b->packed,b->language,b->work->language,0x1d,1,&s->packed_return);if(e)return idfail(s,0x2a9f30,e);s->stage=5;}
 if(s->stage==5){e=gh_game_cockpit_tutorial_finish_00147028(b->cockpit);if(e)return idfail(s,gh_game_cockpit_frontier(b->cockpit)?gh_game_cockpit_frontier(b->cockpit):0x2abbe8,e);s->complete=1;s->completed_calls++;s->stage=6;s->frontier=0;}
 return GH_TUTORIAL_OK;
}
static int owner_span(gh_r207_allocation owner,size_t bytes,const void *p,size_t size){
 uintptr_t base=(uintptr_t)owner.pointer,at=(uintptr_t)p;
 return p&&at>=base&&at-base<=bytes&&size<=bytes-(at-base);
}
gh_tutorial_status gh_cockpit_tutorial_heap_owner(const gh_cockpit_tutorial *s,gh_heap *heap,
 gh_r207_allocation *out,size_t *bytes){
 if(!s||!heap||!out||!bytes)return GH_TUTORIAL_ARGUMENT;
 *out=(gh_r207_allocation){0};*bytes=0;
 if(!s->resource.pointer)return GH_TUTORIAL_OK;
 size_t actual;
 if(!s->bound||s->b.room_heap!=heap||s->resource.owner!=heap||
    gh_heap_allocation_bytes(heap,s->resource,&actual))return GH_TUTORIAL_MEMORY;
 if(s->image.bytes&&!owner_span(s->resource,actual,s->image.bytes,s->image.size))return GH_TUTORIAL_MEMORY;
 if(s->pair_bound){
  if(!s->b.id)return GH_TUTORIAL_ARGUMENT;
  const gh_id_pair *pair=&s->b.id->pair[0x1d];
  if(!pair->bound||!owner_span(s->resource,actual,pair->data.bytes,pair->data.size)||
     !owner_span(s->resource,actual,pair->texture_data.bytes,pair->texture_data.size))return GH_TUTORIAL_MEMORY;
 }
 *out=s->resource;*bytes=actual;return GH_TUTORIAL_OK;
}

gh_tutorial_status gh_cockpit_tutorial_next_call(gh_cockpit_tutorial*s){if(!s||!s->bound)return GH_TUTORIAL_ARGUMENT;if(!s->complete)return GH_TUTORIAL_BUSY;s->complete=0;s->stage=0;s->frontier=0;return GH_TUTORIAL_OK;}
gh_tutorial_status gh_cockpit_tutorial_release(gh_cockpit_tutorial*s){
 if(!s)return GH_TUTORIAL_ARGUMENT;if(!s->bound)return GH_TUTORIAL_OK;
 if(!s->resource.pointer){memset(s,0,sizeof(*s));return GH_TUTORIAL_OK;}
 if(s->job&&gh_dvd_check(s->b.dvd,s->job))if(!gh_dvd_cancel(s->b.dvd,s->job))return fail(s,0x201018,GH_TUTORIAL_DVD);
 gh_id_error e=gh_game_cockpit_tutorial_detach(s->b.cockpit);if(e)return idfail(s,0x2aa078,e);
 if(s->pair_bound&&contains(s,s->b.id->pair[0x1d].data.bytes))memset(&s->b.id->pair[0x1d],0,sizeof(s->b.id->pair[0x1d]));
 if(contains(s,s->b.fonts->slots[3].mst)||contains(s,s->b.fonts->slots[3].msa))memset(&s->b.fonts->slots[3],0,sizeof(s->b.fonts->slots[3]));
 if(contains(s,s->b.packed->cursor.bytes))memset(&s->b.packed->cursor,0,sizeof(s->b.packed->cursor));
 if(s->resource.pointer&&gh_heap_release(s->b.room_heap,s->resource))return fail(s,0x30ee40,GH_TUTORIAL_MEMORY);
 memset(s,0,sizeof(*s));return GH_TUTORIAL_OK;
}

static uint32_t tutorial_word(const uint8_t *bytes)
{
 uint32_t word;
 memcpy(&word,bytes,sizeof(word));
 return word;
}
static void tutorial_put(uint8_t *bytes,uint32_t value)
{
 memcpy(bytes,&value,sizeof(value));
}
static int tutorial_sleep(gh_cockpit_tutorial_action *s,int32_t frames)
{
 if(!gh_task_threads_sleep(s->threads,frames))return 1;
 s->status=GH_ACTION_STEP_CALLEE;
 s->frontier=0x2d5aa0;
 return 0;
}
static void tutorial_task_001bf8c8(void *context,int32_t argument)
{
 gh_cockpit_tutorial_action *s=context;
 gh_task_manager *manager=s->scenario.manager;
 s->frontier=0x1bf8c8;
 s->status=GH_ACTION_STEP_CALLEE;
 if(argument!=0||manager->current_index!=s->slot||
    manager->current!=&manager->records[s->slot])return;
 uint8_t *actor=s->actor->bytes,*work=(uint8_t *)s->work;
 const uint16_t message=(uint16_t)(0x2000+(int8_t)actor[0x600]);
 if(gh_game_cockpit_tutorial_select_001471a8(s->cockpit,message)){
  s->frontier=0x1471a8;
  return;
 }
 s->status=GH_ACTION_STEP_OK;
 s->frontier=0;
 if(!tutorial_sleep(s,10))return;
 while(!(tutorial_word(work+0x1a0)&0x30000000u))
  if(!tutorial_sleep(s,1))return;
 if(gh_game_cockpit_tutorial_request_close(s->cockpit)){
  s->status=GH_ACTION_STEP_CALLEE;
  s->frontier=0x1bf920;
  return;
 }
 gh_cockpit_tutorial_view tutorial;
 do{
  if(!tutorial_sleep(s,1))return;
  if(gh_game_cockpit_get_tutorial(s->cockpit,&tutorial)){
   s->status=GH_ACTION_STEP_CALLEE;
   s->frontier=0x1bf960;
   return;
  }
 }while(tutorial.state_b8);
 memset(work+0x5d8,0,8);
 memset(work+0x5e0,0,4);
 manager->current->attributes&=~1u;
 manager->flags&=~1u;
 actor[0x602]=10;
 actor[0x603]=0;
 ++actor[0x2f5];
 s->scheduled=0;
 s->actor=NULL;
}

gh_action_step_status gh_cockpit_tutorial_action_001bf7d8(gh_cockpit_tutorial_action *s,
 gh_scene_scenario_view scenario,gh_task_threads *threads,gh_boot_work *work,
 gh_game_cockpit *cockpit,gh_title_player_view *actor,uint32_t *frontier)
{
 if(!frontier)return GH_ACTION_STEP_ARGUMENT;
 *frontier=0x1bf7d8;
 if(!s||!threads||!work||!cockpit||!actor||!actor->bytes||actor->size<0x604||
    !scenario.bytes||!scenario.manager||gh_task_threads_manager(threads)!=scenario.manager||
    !scenario.manager->records||scenario.manager->count<2)return GH_ACTION_STEP_ARGUMENT;
 if(s->scheduled)return GH_ACTION_STEP_CALLEE;
 *s=(gh_cockpit_tutorial_action){.scenario=scenario,.threads=threads,.work=work,.cockpit=cockpit,
    .actor=actor,.slot=-1};
 uint8_t *raw=(uint8_t *)work;
 ++actor->bytes[0x2f5];
 tutorial_put(raw+0x5e0,tutorial_word(raw+0x5e0)|0x100000u);
 tutorial_put(raw+0x5d8,tutorial_word(raw+0x5d8)|0xfcd00000u);
 if(gh_scenario_stop_input_0031afa0(work)){
  *frontier=0x31afa0;
  return GH_ACTION_STEP_CALLEE;
 }
 if(gh_scenario_exec_002c3890(scenario,threads,1,tutorial_task_001bf8c8,s,0,&s->slot,frontier)){
  if(!*frontier)*frontier=0x2c3920;
  return GH_ACTION_STEP_CALLEE;
 }
 if(s->slot>=0){
  scenario.manager->records[s->slot].attributes|=1;
  s->scheduled=1;
 }
 scenario.manager->flags|=1;
 *frontier=0;
 return GH_ACTION_STEP_OK;
}

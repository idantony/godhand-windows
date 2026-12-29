#include "r100_roof_task.h"
#include <string.h>
static uint32_t rd(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
static gh_r100_script_status fail(gh_r100_roof_task*s,uint32_t pc,gh_r100_script_status e){s->frontier=pc;s->status=e;return e;}
gh_r100_script_status gh_r100_roof_is_broken_002c5168(const gh_r100_roof_bindings*b,const char*name,int*out,uint32_t*f){
  if (!b || !name || !out || !f || !b->pools || !b->room || !b->room->active || b->room->size < 0x1610)
    return GH_R100_SCRIPT_ARGUMENT;
  /* SearchOM walks the shared vector, including 360-byte (hex) scroll objects.
  * Only an OM has a name at 538. Reuse the original type-first lookup. */
  gh_r100_om_view found = {0};
  gh_r100_script_status status =
      gh_r100_find_om_0014fd98(b->pools, b->object_view, b->context, name, &found, f);
  if (status)
    return status;
  return gh_r100_om_is_broken_002c5168(b->room,&found,out,f);
}

/* isOmBreak has independent persistent and live sources. The active
 * request bit (1C3B98) alone does not mean the fragments have spawned. */
gh_r100_script_status gh_r100_om_is_broken_002c5168(const gh_room_state *room,
                                                    const gh_r100_om_view *object, int *out, uint32_t *f)
{
  if (!room || !room->active || room->size < 0x1610 || !object || !out || !f)
    return GH_R100_SCRIPT_ARGUMENT;
  *f = 0;
  if (!object->bytes) {
    *out = 1;
    return GH_R100_SCRIPT_OK;
  }
  if (object->size < 0x5b4) {
    *f = 0x2c5110;
    return GH_R100_SCRIPT_BOUNDS;
  }
  const uint8_t *name = object->bytes + 0x538;
  if (rd(name) || rd(name + 4)) {
    for (unsigned i = 0; i < 256; i++) {
      const uint8_t *saved = room->active + 0x610 + (size_t)i * 16;
      if (memcmp(name, saved, 8))
        continue;
      if (saved[8] == 1) {
        *out = 1;
        return GH_R100_SCRIPT_OK;
      }
      break;
    }
  }
  *out = (rd(object->bytes + 0x5b0) & 2) != 0;
  return GH_R100_SCRIPT_OK;
}

gh_r100_script_status gh_r100_roof_bind(gh_r100_roof_task*s,const gh_r100_roof_bindings*b){
 if(!s||s->bound||!b||!b->room_init||!b->room_init->work.pointer||!b->room||!b->room->active||b->room->size<0x1610||!b->pools||!b->pools->initialized||!b->actors||!b->actors->actors_ready||!b->actors->akg.bytes||!b->threads||gh_task_threads_manager(b->threads)!=b->scenario.manager||!b->scenario.bytes||b->scenario.size<0x114)return GH_R100_SCRIPT_ARGUMENT;s->b=*b;s->bound=1;s->slot=-1;return GH_R100_SCRIPT_OK;
}
static gh_r100_script_status sleep1(gh_r100_roof_task*s){s->sleep_calls++;return gh_task_threads_sleep(s->b.threads,1)?fail(s,0x2d5aa0,GH_R100_SCRIPT_THREAD):GH_R100_SCRIPT_OK;}
static gh_r100_script_status advance(gh_r100_roof_task*s){
 static const char*const objects[]={"rofF00","rofF01"},*const collisions[]={"H03_Jfl2","H03_Jfl3"};s->frontier=0;s->status=GH_R100_SCRIPT_OK;
 for(;;){while(s->scan_index<2){unsigned i=s->scan_index;if(!s->pending_enable){int broken=0;uint32_t f=0;gh_r100_script_status e=gh_r100_roof_is_broken_002c5168(&s->b,objects[i],&broken,&f);if(e)return fail(s,f?f:0x2c5168,e);
   if(broken==1&&!s->enabled[i]){s->enabled[i]=1;s->pending_enable=1;}else{s->scan_index++;continue;}}
   uint32_t changed=0;gh_scene_table_status e=gh_collision_scroll_set_enabled_001332d0(s->b.actors,&s->b.room_init->collision,collisions[i],1,&changed);if(e){s->detail=e;return fail(s,0x1332d0,GH_R100_SCRIPT_CALLEE);}s->changed[i]=changed;s->pending_enable=0;s->scan_index++;
  }
  if(s->enabled[0]&&s->enabled[1]){s->finished=1;return GH_R100_SCRIPT_OK;}s->scan_index=0;gh_r100_script_status e=sleep1(s);if(e)return e;
 }
}
static void roof(void*ctx,int32_t arg){gh_r100_roof_task*s=ctx;(void)arg;s->entered=1;while(!s->finished){s->status=advance(s);if(s->status!=GH_R100_SCRIPT_OK&&sleep1(s))return;}}
gh_r100_script_status gh_r100_roof_register_00002f30(gh_r100_roof_task*s,int32_t request,int32_t*slot){
 if(!s||!s->bound||!slot)return GH_R100_SCRIPT_ARGUMENT;if(s->registered){*slot=s->slot;return GH_R100_SCRIPT_OK;}uint32_t f=0;gh_scenario_exec_status e=gh_scenario_exec_002c3890(s->b.scenario,s->b.threads,request,roof,s,0,slot,&f);if(e)return fail(s,f?f:0x2c3890,GH_R100_SCRIPT_THREAD);s->slot=*slot;s->registered=1;s->status=GH_R100_SCRIPT_OK;s->frontier=0;return GH_R100_SCRIPT_OK;
}

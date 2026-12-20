/* Actual294CA0/294F70 prefix, existing realDVD/fiber/SE owners. */
#include "game_enemy_resources.h"
#include "game_player_frame.h"
#include <string.h>

gh_object_status gh_enemy_transform_ready_kind_0025ff90(gh_game_objects *objects,
 const gh_object_resource_bindings *bindings,uint32_t *kind,uint32_t *frontier)
{
 if(frontier)*frontier=0;
 if(!kind)return GH_OBJECT_ARGUMENT;
 *kind=0xffff;
 /* Each back edge at 25FFC8 rechecks readiness. A previous count or
  * compacted list cannot stand in for the original DVD/bank callbacks. */
 for(int ordinal=0;;++ordinal){
  int count;
  gh_object_status status=gh_game_objects_ready_count_0028fe58(objects,bindings,&count,frontier);
  if(status){
   if(frontier&&!*frontier)*frontier=0x28fe58;
   return status;
  }
  if(ordinal>=count)return GH_OBJECT_OK;
  uint32_t candidate;
  status=gh_game_objects_ready_kind_0028fed8(objects,bindings,ordinal,&candidate,frontier);
  if(status){
   if(frontier&&!*frontier)*frontier=0x28fed8;
   return status;
  }
  if(candidate==0x220||candidate==0x223||candidate==0x209){
   *kind=candidate;
   return GH_OBJECT_OK;
  }
 }
}
static uint32_t w(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
static gh_scene_placement_status fail(gh_em_resource_prefix*s,uint32_t pc,int detail,gh_scene_placement_status status){s->frontier=pc;s->detail=detail;return status;}
static gh_scene_placement_status object_error(gh_object_status e){return e==GH_OBJECT_MEMORY?GH_PLACE_MEMORY:e==GH_OBJECT_BOUNDS?GH_PLACE_BOUNDS:e==GH_OBJECT_BUSY?GH_PLACE_BUSY:GH_PLACE_UNSUPPORTED;}
gh_scene_placement_status gh_em_auxiliary_kind_00294f70(uint16_t room,uint32_t cached,uint32_t*out,uint32_t*f){if(!out||!f)return GH_PLACE_ARGUMENT;*f=0;if(room==0x506){*out=0;return GH_PLACE_OK;}if(cached==0x220||cached==0x209||cached==0x223){*out=cached;return GH_PLACE_OK;}switch(room){case 0x604:case 0x600:case 0x702:*out=0x209;return GH_PLACE_OK;case 0x409:case 0x802:*out=0x223;return GH_PLACE_OK;case 0x801:*out=0x220;return GH_PLACE_OK;default:if((room>>8)<5){*out=0x220;return GH_PLACE_OK;}*f=0x31cef8;return GH_PLACE_UNSUPPORTED;}}
gh_scene_placement_status gh_em_auxiliary_select_00294f70(const gh_em_resource_bindings *b,
 uint32_t *kind,uint32_t *frontier)
{
 if(!b||!b->work||!b->em||!kind||!frontier)return GH_PLACE_ARGUMENT;
 const gh_scene_placement_status fixed=gh_em_auxiliary_kind_00294f70(
    (uint16_t)b->work->room,b->em->room04,kind,frontier);
 if(fixed!=GH_PLACE_UNSUPPORTED||*frontier!=0x31cef8||!b->frame_random)return fixed;

 /* 295104 uses the frame byte generator, independent of the gameplay MT.
  * 29511C reads the rank only on the zero branch. Commit the draw after
  * all inputs for that branch are available, before the yielding load. */
 gh_frame_random next=*b->frame_random;
 uint8_t draw;
 if(gh_frame_random_byte_0031cef8(&next,&draw))return GH_PLACE_UNSUPPORTED;
 unsigned level=0;
 if(!(draw&3u)&&(!b->save.bytes||gh_core_save_game_level_001fa010(
    b->save,b->elf,b->elf_bytes,&level))){
  *frontier=0x1fa010;
  return GH_PLACE_UNSUPPORTED;
 }
 b->frame_random->auxiliary_word=next.auxiliary_word;
 *kind=level>=3?0x223:0x220;
 *frontier=0;
 return GH_PLACE_OK;
}

static gh_object_resource_bindings resources(const gh_em_resource_bindings*b){gh_object_resource_bindings r=b->resources;r.sound_check=gh_enemy_se_object_sound_check;r.sound_context=b->banks;return r;}
gh_scene_placement_status gh_em_resources_00294ca0(gh_em_resource_prefix*s,const gh_em_resource_bindings*b){if(!s||!b||!b->em||!b->em->stop_flag||!b->room||!b->room->active||b->room->size<0x60c||!b->room_objects||!b->work||!b->scenario14)return GH_PLACE_ARGUMENT;if(s->bindings&&s->bindings!=b)return GH_PLACE_BUSY;if(s->stage&&s->page!=b->room->active)return GH_PLACE_BUSY;s->bindings=b;s->page=b->room->active;s->frontier=0;s->detail=0;if(s->stage==9)return GH_PLACE_OK;if(!s->stage){if(*b->em->stop_flag==1){*b->em->stop_flag=0;s->stage=9;return GH_PLACE_OK;}s->stage=1;}if(b->room->active[8]>64)return fail(s,0x2bef08,b->room->active[8],GH_PLACE_BOUNDS);
 if(s->stage==1){while(s->cursor<b->room->active[8]){if(b->room->active!=s->page)return fail(s,0x2bef08,0,GH_PLACE_BUSY);if(b->room->active[8]>64)return fail(s,0x2bef08,b->room->active[8],GH_PLACE_BOUNDS);const uint8_t*row=b->room->active+0xc+(size_t)s->cursor*24;if(row[0x14]==1){s->cursor++;continue;}gh_object_resource_bindings binding=resources(b);uint32_t frontier=0;gh_object_status e;
  if(s->entry_stage==0){uint32_t kind=(uint32_t)row[0x12]+0x200;int ready=0;e=gh_game_objects_check_ready_001ff238(b->room_objects,kind,&binding,&ready,&frontier);if(e!=GH_OBJECT_OK&&e!=GH_OBJECT_MISSING)return fail(s,frontier?frontier:0x1fe9b8,e,object_error(e));if(!ready){e=gh_game_objects_load_wait_001fe8a0(&s->load,b->room_objects,kind,&binding,1,&s->view,&frontier);if(e)return fail(s,frontier?frontier:0x1fe8a0,e,object_error(e));}if(b->room->active!=s->page)return fail(s,0x2bef08,0,GH_PLACE_BUSY);s->entry_stage=1;}
  if(s->entry_stage==1){row=b->room->active+0xc+(size_t)s->cursor*24;uint32_t kind=(uint32_t)row[0x12]+0x200;e=gh_game_object_sounds_001feaa0(&s->sound,b->room_objects,kind,(uint32_t)row[0x11]+0x200,w(row+0xc),b->work,b->banks,b->resources.threads,&frontier);if(e)return fail(s,frontier?frontier:0x1feaa0,e,object_error(e));if(b->room->active!=s->page)return fail(s,0x2bef08,0,GH_PLACE_BUSY);row=b->room->active+0xc+(size_t)s->cursor*24;kind=(uint32_t)row[0x12]+0x200;if(kind<0x2a0&&kind!=0x23b)s->live_count++;s->cursor++;s->entry_stage=0;s->load=(gh_object_resource_load){0};s->sound=(gh_object_sound_load){0};}}
  s->stage=2;}
 if(s->stage==2){/* Real295860 returnsfalse forscenario1 orbothinactive slots. */if(*b->scenario14!=1&&(b->em->scratch10[0x13]||b->em->scratch10[0x2b]))return fail(s,0x2951b0,0,GH_PLACE_UNSUPPORTED);if(!s->live_count){s->stage=5;}else{s->stage=3;}}
 if(s->stage==3){uint32_t frontier=0;gh_scene_placement_status e=gh_em_auxiliary_select_00294f70(b,&s->aux_kind,&frontier);if(e)return fail(s,frontier,0,e);if(!s->aux_kind)s->stage=5;else{s->load=(gh_object_resource_load){0};s->sound=(gh_object_sound_load){0};s->stage=4;}}
 if(s->stage==4){gh_object_resource_bindings binding=resources(b);uint32_t frontier=0;gh_object_status e=gh_game_objects_load_wait_001fe8a0(&s->load,b->room_objects,s->aux_kind,&binding,1,&s->view,&frontier);if(e)return fail(s,frontier?frontier:0x1fe8a0,e,object_error(e));e=gh_game_object_sounds_001feaa0(&s->sound,b->room_objects,s->aux_kind,s->aux_kind,0,b->work,b->banks,b->resources.threads,&frontier);if(e)return fail(s,frontier?frontier:0x1feaa0,e,object_error(e));s->stage=5;}
 if(s->stage==5){s->prefix_complete=1;while(s->spawn_cursor<b->room->active[8]){const uint8_t*row=b->room->active+0xc+(size_t)s->spawn_cursor*24;if(row[0x14]==1||(w(row+8)&0x80000000u)){s->spawn_cursor++;continue;}return fail(s,0x2905d0,(int)s->spawn_cursor,GH_PLACE_UNSUPPORTED);}s->stage=9;}
 return GH_PLACE_OK;}

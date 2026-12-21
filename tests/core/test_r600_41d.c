#include "game_om309.h"
#include "game_scene_at_geometry.h"
#include "game_om30a.h"
#include "game_om_frame.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
#include "game_om041c.h"
#include "r003_flags.h"
#include "id_layout_rotation.h"
#include "game_om35d.h"
#include "game_om35a.h"
#include "game_om35ef.h"
#include "game_om359.h"
#include "game_player_targets.h"
#include "game_esp_create.h"
#include "game_effects_frame.h"
#include "game_camera_envelope.h"
#include "game_om324.h"
#include "game_om310.h"
#include "game_actor_model_nodes.h"
#include <math.h>
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
typedef struct {gh_om300_retire_bindings bindings;gh_om300_full_retirement state;unsigned calls;uint32_t destructor;} retire_probe;
static gh_object_step_status retire_resolve(void *raw,uint32_t handle,gh_title_player_view *view,uint32_t *frontier)
{retire_probe *p=raw;*frontier=0;return gh_om_factory_object_view(p->bindings.factory,handle,view)?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;}
static gh_object_step_status retire_invoke(void *raw,const gh_object_trans_request *q,const gh_boot_work *work,uint32_t *frontier)
{
 retire_probe *p=raw;C(work->room==p->bindings.factory->bindings.work->room&&q->original_entry==p->destructor&&q->argument==3&&q->original_vtable==q->actor.original_vtable214);
 ++p->calls;gh_room_pool_status e=gh_om_destroy_detached_mode3(&p->state,&p->bindings,q->handle,&q->actor,q->original_entry);
 *frontier=p->state.frontier;return e?GH_OBJSTEP_CALLEE:GH_OBJSTEP_OK;
}

#include "game_dynamic_corners.h"
#include "game_scene_dynamic_geometry.h"
static void check_r600_41d(gh_disc *disc,const uint8_t *elf,size_t elf_size,unsigned room_id,unsigned kind,unsigned expected)
{
 const int caller_round=fegetround();
 char path[32];snprintf(path,sizeof(path),"st%u/r%03x.dat",room_id>>8,room_id);
 size_t rn;uint8_t *raw=load(disc,path,&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 char object_path[32];snprintf(object_path,sizeof(object_path),kind==0x35f?"om/om%02x.dat":"ol/ol%02x.dat",kind&255);
 size_t file_size;uint8_t *file=load(disc,object_path,&file_size);int added;
 C(!gh_game_objects_add_pinned_001fece0(global,kind,file,file_size,&added)&&added&&!gh_game_objects_set_file_extent(global,kind,file,file_size));
 gh_boot_work work={0};work.room=(int16_t)room_id;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate)&&!gh_game_enemy_reset_00290230(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment env={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);gh_om_door_shared shared={0};C(!gh_om_door_shared_from_elf(&shared,elf,elf_size));
 uint32_t fog=0x123456;uint8_t serial=0;
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.door_shared=&shared,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,expected));const gh_game_mt before=hitstate->random;

 unsigned count=0;
 for(unsigned index=0;index<placement.count;index++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,index,&row));if(row.type!=kind)continue;
  if(!count){init.dynamic=NULL;C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1bda00);
   gh_om_door2_state *pending=(gh_om_door2_state*)factory.objects[0].initialization;
   C(pending->stage==1&&pending->common.stage==3&&!pending->box);
   const size_t used=gh_heap_used(heap);const uint8_t saved_serial=serial;
   for(unsigned retry=0;retry<2;retry++)C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1bda00&&pending->stage==1&&gh_heap_used(heap)==used&&serial==saved_serial&&!memcmp(&before,&hitstate->random,sizeof(before)));
   init.dynamic=&dynamic;
  }
  gh_scene_placement_status status=gh_om_factory_create_record(&factory,&row,&original);
  if(status)fprintf(stderr,"R%03X row%u Init%d pc%X detail%X\n",room_id,index,status,factory.frontier,factory.detail);
  C(!status&&original&&factory.count==count+1&&fegetround()==caller_round);gh_om_object *o=factory.objects+count;gh_om_door2_state *s=(gh_om_door2_state*)o->initialization;uint8_t *a=o->view.bytes;
  const uint32_t vt=kind==0x40a?0x420920:kind==0x40d?0x420d68:kind==0x41d?0x421c80:0x428228;
  C(gh_om_door2_registered_owner(&s->common.model,NULL)==o&&o->stage==7&&o->view.size==0x780&&o->view.original_vtable214==vt&&w(a+0x214)==vt&&s->stage==5&&s->common.stage==3&&!s->common.hitarea_created&&s->box&&!w(a+0x77c));
  C(w(a+0x600)==(kind==0x40a?0x40800000u:kind==0x40d?0x404ccccdu:kind==0x41d?0x40870a3du:0x3fc00000u)&&w(a+0x604)==(kind==0x40a?0x40833333u:kind==0x40d?0x40466666u:kind==0x41d?0x4073f7cfu:0x4019999au)&&w(a+0x608)==(kind==0x35f?0x3dcccccdu:0x3e4ccccdu)&&w(a+0x60c)==0x3f800000);
  C(w(a+0x770)==(kind==0x40a?0x40866666u:kind==0x40d?0x404ccccdu:kind==0x41d?0x40800000u:0x40200000u)&&!a[0x774]&&!a[0x775]&&!w(a+0x778)&&(w(a+0x5b8)&8)&&!!(w(a+0x5a0)&0x10)==(kind!=0x40a));
  gh_scene_dynamic_box_view bv;C(!gh_scene_dynamic_box_view_at(&dynamic,s->box,&bv)&&bv.actor==&o->view&&bv.matrix==a+0x80&&bv.size==0x190&&!bv.world_ready);
  float size[3];memcpy(size,a+0x600,12);C(!fesetround(FE_TONEAREST));for(unsigned k=0;k<3;k++){const float expected_size=size[k]+.1f;C(!memcmp(bv.bytes+0xa0+k*4,&expected_size,4));}
  const float half_height=size[1]*.5f;C(!w(bv.bytes+0x70)&&!memcmp(bv.bytes+0x74,&half_height,4)&&!w(bv.bytes+0x78));C(!fesetround(caller_round));
  count++;
 }
 C(count==expected&&dynamic.allocation_count==count&&serial==count&&!memcmp(&before,&hitstate->random,sizeof(before)));
 gh_dynamic_corner_tables corners={0};C(!gh_dynamic_corners_from_elf(&corners,elf,elf_size)&&!gh_dynamic_corners_initialize_00133670(&corners,1,0xffff));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 for(unsigned i=0;i<count;i++){
  gh_om_object *o=factory.objects+i;gh_om_door2_state *s=(gh_om_door2_state*)o->initialization;gh_actor_model *m=&s->common.model;uint8_t *a=o->view.bytes;
  gh_object_move_request q={.handle=o->handle,.original_entry=kind==0x40a?0x171000:kind==0x40d?0x171c20:kind==0x41d?0x17c5b0:0x1b0c78,.actor=o->view};
  for(unsigned neg=0;neg<7;neg++){
   gh_om_frame_state denied={0};gh_object_move_request bad=q;gh_actor_model *saved_identity=m->native_identity;
   if(neg==0)o->resource.source.generation++;if(neg==1)a[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)a[0x2fe]^=1;if(neg==4)bad.original_entry=kind==0x40a?0x171c20:0x171000;if(neg==5)bad.handle++;if(neg==6)o->source.type^=1;
   C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.bound);
   uint8_t copy[0x780];memcpy(copy,a,sizeof(copy));C(gh_om_door2_set_open_fix_001bdc48(o,&frontier)!=GH_PLACE_OK||neg==4||neg==5);
   if(neg!=4&&neg!=5)C(!memcmp(copy,a,sizeof(copy)));
   if(neg==0)o->resource.source.generation--;if(neg==1)a[0x214]^=1;if(neg==2)m->native_identity=saved_identity;if(neg==3)a[0x2fe]^=1;if(neg==6)o->source.type^=1;
   if(a[0x774])C(!gh_om_door2_set_close_fix_001bdce8(o,&frontier));
  }
  float original_pos[3],height;memcpy(original_pos,o->view.alias_f0,12);memcpy(&height,a+0x770,4);
  int moving=-1;C(!gh_om_door2_is_moving_001bdd98(o,&moving,&frontier)&&!moving&&!gh_om_door2_set_height_001bdd88(o,height,&frontier));
  C(!gh_om_door2_set_open_fix_001bdc48(o,&frontier)&&a[0x774]==1&&!w(a+0x2f4));
  float y;memcpy(&y,o->view.alias_f0+4,4);C(y==original_pos[1]+height&&(w(a+0x5b8)&0x10)&&!memcmp(a+0x490,o->view.alias_f0,12));
  uint8_t open[0x780];memcpy(open,a,sizeof(open));C(!gh_om_door2_set_open_fix_001bdc48(o,&frontier)&&!memcmp(open,a,sizeof(open)));
  int isopen=0;C(!gh_om_door2_is_open_001bdd90(o,&isopen,&frontier)&&isopen==1);
  C(!gh_om_door2_set_open_type_001bdda0(o,1,&frontier)&&w(a+0x778)==1&&a[0x774]==1);memcpy(&y,o->view.alias_f0+4,4);C(fabsf(y-(original_pos[1]-height))<.00001f);
  C(!gh_om_door2_set_close_fix_001bdce8(o,&frontier)&&!a[0x774]);memcpy(&y,o->view.alias_f0+4,4);C(fabsf(y-original_pos[1])<.00001f);
  C(!gh_om_door2_set_open_type_001bdda0(o,0,&frontier)&&!w(a+0x778));
  /* Ordinary commands exercise original ingress, stopping before unported BA/Sub. */
  C(!gh_om_door2_set_open_001bdbf8(o,&frontier)&&a[0x2f4]==1);
  gh_om_frame_state blocked={0};C(!gh_om_frame_bind_runtime(&blocked,&runtime)&&!gh_om_frame_bind_environment(&blocked,&env));
  C(gh_om_frame_move(&blocked,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1bd780&&!blocked.complete);
  C(!gh_om_door2_set_open_fix_001bdc48(o,&frontier)&&!gh_om_door2_set_close_001bdc20(o,&frontier)&&a[0x2f4]==2);
  blocked=(gh_om_frame_state){0};C(!gh_om_frame_bind_runtime(&blocked,&runtime)&&!gh_om_frame_bind_environment(&blocked,&env));
  C(gh_om_frame_move(&blocked,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1bd8c8&&!blocked.complete);
  C(!gh_om_door2_set_close_fix_001bdce8(o,&frontier)&&!w(a+0x2f4));
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));
  for(unsigned tick=0;tick<100;tick++){
   if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
   if(moved)fprintf(stderr,"R%03X row%u Move%d pc%X phase%u\n",room_id,i,moved,frontier,frame.phase);
   C(!moved&&frame.complete&&frame.opacity_complete&&!memcmp(&before,&hitstate->random,sizeof(before)));
   C(!gh_scene_dynamic_step_0012e840(&dynamic,&corners,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
   gh_scene_dynamic_box_view bv;C(!gh_scene_dynamic_box_view_at(&dynamic,s->box,&bv)&&bv.world_ready);
  }
 }
 gh_audio_registry *audio;gh_se_voice_engine *voices;gh_se_mix mix;C(!gh_audio_registry_create(&audio)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(audio,(gh_audio_output*)(void*)&work,&mix,&voices));
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 for(unsigned i=0;i<count;i++){
  gh_om_object *o=factory.objects+i;gh_om_door2_state *s=(gh_om_door2_state*)o->initialization;
  C(!gh_om_retire_mark_00312708(&factory,o->handle,voices,&frontier));
  retire_probe probe={.bindings=rb,.destructor=gh_om_retire_entry(kind)};
  C(probe.destructor==(kind==0x41d?0x17c4e0:kind==0x40a?0x170f38:kind==0x40d?0x171b48:0x1b0ba8));
  gh_game_object_step trans={0};C(!gh_game_object_step_construct_002c53a8(&trans,hitstate));
  trans.live_objects=(gh_object_move_bindings){.resolve=retire_resolve,.context=&probe,.elf=elf,.elf_bytes=elf_size};trans.live_bound=1;
  gh_object_trans_bindings tb={.invoke=retire_invoke,.context=&probe};C(!gh_game_object_step_bind_trans(&trans,&tb));
  const uint32_t handle=o->handle,bad77c=1;memcpy(o->view.bytes+0x77c,&bad77c,4);const size_t used=gh_heap_used(heap);int erased=0;
  for(unsigned age=0;age<2;age++)C(!gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&frontier)&&!erased&&!probe.calls);
  C(gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&frontier)!=GH_OBJSTEP_OK&&frontier==0x12ec58&&!erased&&s->box&&gh_heap_used(heap)==used);
  memset(o->view.bytes+0x77c,0,4);tables.actors_ready=0;
  C(gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&frontier)!=GH_OBJSTEP_OK&&frontier==0x1331b8&&probe.state.prefix.stage==3&&!s->box&&w(o->view.bytes+0x214)==0x428a20);
  const size_t late_used=gh_heap_used(heap);gh_om300_full_retirement fresh={0};C(gh_om_retire_0030f8b0(&fresh,&rb,handle)!=GH_POOL_OK&&!fresh.stage);
  C(gh_om_door2_set_open_fix_001bdc48(o,&frontier)!=GH_PLACE_OK);
  if(kind!=0x35f){o->resource.source.generation++;C(gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&frontier)!=GH_OBJSTEP_OK&&probe.state.prefix.stage==3&&gh_heap_used(heap)==late_used);o->resource.source.generation--;}
  tables.actors_ready=1;
  for(unsigned retry=0;retry<3&&!erased;retry++)C(!gh_object_live_trans_one_0030f650(&trans,&pools,&work,handle,&erased,&frontier));
  C(erased&&probe.state.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
 }
 gh_se_voice_destroy(voices);gh_audio_registry_destroy(audio);
 C(!dynamic.allocation_count&&!pools.vectors[0].count&&!pools.vectors[3].count&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);
 printf("PASS R%03X actual%u OL%02X Door2: ctor/Init/box,2retry,7owner-negative,fix/openType,2animation-frontier,100Move+world/actualmark/nativeTrans3,retire retry/zeroheap\n",room_id,count,kind&255);
}
int main(int argc,char**argv){C(argc==3);C(!fesetround(FE_TONEAREST));gh_disc *disc;C(!gh_disc_open(argv[1],&disc));
 FILE*f=fopen(argv[2],"rb");C(f);C(!fseek(f,0,SEEK_END));long length=ftell(f);C(length>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)length);C(elf&&fread(elf,1,(size_t)length,f)==(size_t)length);fclose(f);
 const int rounds[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned r=0;r<4;r++){C(!fesetround(rounds[r]));check_r600_41d(disc,elf,(size_t)length,0x600,0x41d,1);C(fegetround()==rounds[r]);}C(!fesetround(FE_TONEAREST));check_r600_41d(disc,elf,(size_t)length,0x302,0x40a,2);check_r600_41d(disc,elf,(size_t)length,0x405,0x40d,1);check_r600_41d(disc,elf,(size_t)length,0x408,0x35f,1);
 free(elf);gh_disc_close(disc);return 0;}

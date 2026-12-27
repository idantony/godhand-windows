#include "game_om35ef.h"
#include "game_om_frame.h"
#include "game_om300_retire.h"
#include "game_collision_pair_shapes.h"
#include "game_actor_model_nodes.h"
#include "disc.h"
#include "game_camera_envelope.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"OM3B0 line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t w(const uint8_t*p){uint32_t x;memcpy(&x,p,4);return x;}
static void put(uint8_t*p,uint32_t x){memcpy(p,&x,4);}
static uint8_t*load(gh_disc*d,const char*p,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,p,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
typedef struct {
  unsigned calls, fades;
} rolling_sound;
static gh_actor_motion_status rolling_start(void *context, const gh_motion_sound_request *q,
                                            uint32_t *handle, uint32_t *pc)
{
  rolling_sound *sound = context;
  C(q->program == 0x71 && q->bank == 2 && gh_om3b0_sound_request(q->model, q));
  gh_motion_sound_request copy = *q;
  C(!gh_om3b0_sound_request(q->model, &copy));
  if (!sound->calls++) {
    *pc = 0x2cba48;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  *handle = 0x1234;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static gh_object_step_status rolling_stop(void *context, uint32_t handle, int16_t ticks, uint32_t *pc)
{
  rolling_sound *sound = context;
  C(handle == 0x1234 && ticks == 30 && !sound->fades);
  sound->fades++;
  *pc = 0;
  return GH_OBJSTEP_OK;
}
static void check(gh_disc*disc,const uint8_t*elf,size_t en)
{
 size_t rn,fn;uint8_t*raw=load(disc,"st5/r505.dat",&rn),*file=load(disc,"om/omb0.dat",&fn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));gh_om_scene_placements p={0};int ret;
 C(gh_om_scene_bind_001c3cb8(&p,&oms,&ret)==GH_PLACE_UNSUPPORTED&&p.count==21);
 gh_om_placement_record row;C(!gh_om_scene_record_at(&p,0,&row)&&row.type==0x3b0);
 for(unsigned i=1;i<p.count;i++){gh_om_placement_record box;C(!gh_om_scene_record_at(&p,i,&box));C(box.type==0x325);}
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_game_prepare prepare={0};gh_room_state save;uint8_t state=0;C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x505,&state)&&!gh_room_state_select_002bebc8(&prepare,0x505,0,&save));
 gh_boot_work work={.room=0x505,.canonical_rate574=1};gh_game_math_globals math={0};C(!gh_game_math_globals_from_elf(&math,elf,en)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));int added;
 C(!gh_game_objects_add_pinned_001fece0(global,0x3b0,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x3b0,file,fn));
 gh_game_init_state*hit=calloc(1,sizeof(*hit));C(hit);gh_game_init_state_initialize(hit);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(hit,&pc)&&!gh_game_object_pool_reset_001fdea8(hit)&&!gh_game_enemy_reset_00290230(hit));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 uint32_t fog=0;uint8_t serial=0;gh_om_initializer_bindings ib={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hit,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=en};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings fb={.pools=&pools,.work=&work,.room_state=&save,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&ib,.resources=&resources};gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&fb,1));
 const gh_game_mt mt=hit->random;gh_scene_placement_status e=gh_om_factory_create_record(&factory,&row,&ret);
 if(e!=GH_PLACE_UNSUPPORTED)fprintf(stderr,"Init initial%d pc%X detail%X\n",e,factory.frontier,factory.detail);
 C(e==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fdaf0&&serial==1&&!factory.count);
 gh_om_object*o=factory.objects;gh_om3b0_state*s=(gh_om3b0_state*)o->initialization;C(s->stage==1&&s->common.stage==3&&s->common.hitarea_created&&!gh_collision_pair_shapes_have_live(&pairs));
 const size_t paused=gh_heap_used(heap);for(unsigned i=0;i<2;i++)C(gh_om_factory_create_record(&factory,&row,&ret)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fdaf0&&serial==1&&gh_heap_used(heap)==paused&&!gh_collision_pair_shapes_have_live(&pairs));
 ib.shapes=&shapes;C(!gh_om_factory_create_record(&factory,&row,&ret)&&ret&&factory.count==1&&serial==1&&s->stage==3&&s->common.stage==3);
 C(o->stage==7&&o->view.size==0x640&&w(o->view.bytes+0x214)==0x428588&&gh_om3b0_registered_owner(&s->common.model,NULL)==o&&gh_collision_pair_shapes_have_live(&pairs));
 C(!w(o->view.bytes+0x600)&&!w(o->view.bytes+0x610)&&!w(o->view.bytes+0x614)&&!w(o->view.bytes+0x618)&&w(o->view.bytes+0x61c)==0x3f800000);
 C(w(o->view.bytes+0x620)==0x3fe66666&&!w(o->view.bytes+0x624)&&w(o->view.bytes+0x628)==0x3d1374bc&&!o->view.bytes[0x62c]&&!o->view.bytes[0x62d]&&!o->view.bytes[0x2f5]&&(w(o->view.bytes+0x5b8)&8)&&w(o->view.bytes+0x548)==0x03e803e8);
 const gh_actor_part*root;C(!gh_actor_model_part_at(&s->common.model,0,&root));const uint8_t *node,*matrix;gh_collision_pair_shape shape,absent;
 C(!gh_hitarea_node_at(&s->common.hitarea,0,&node,&shape)&&gh_hitarea_node_at(&s->common.hitarea,1,&node,&absent)!=GH_HITAREA_OK&&w(shape.record+0x1f0)==0x40100000&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==root->bytes+0x80);
 C((w(s->common.hitarea.bytes)&1)&&!memcmp(&mt,&hit->random,sizeof(mt)));
 for(unsigned i=0;i<s->common.model.script.mesh_count;i++){const gh_actor_node_packets *np;C(!gh_actor_model_packet_at(&s->common.model,i,&np));if(np->node[0x40c]==0)C(!(w(np->node+0x380)&1));if(np->node[0x40c]==0x40)C(w(np->node+0x380)&1);}
 const gh_object_move_request request={.handle=o->handle,.actor=o->view,.original_entry=0x1b2648};
 for(unsigned bad=0;bad<4;bad++){
  const uint8_t stage=s->stage;const uint32_t vt=w(o->view.bytes+0x214);const uint16_t kind=o->source.type;
  if(!bad)o->resource.source.generation++;if(bad==1)put(o->view.bytes+0x214,0x428160);if(bad==2)s->stage=2;if(bad==3)o->source.type=0x35e;
  C(!gh_om3b0_registered_owner(&s->common.model,NULL));gh_om_frame_state rejected={0};C(gh_om_frame_move(&rejected,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&pc)!=GH_OBJSTEP_OK);
  if(!bad)o->resource.source.generation--;put(o->view.bytes+0x214,vt);s->stage=stage;o->source.type=kind;
 }
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hit->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hit->active_camera=&hit->camera;
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_object_opacity_environment env={hit,&camera,&player,1};gh_camera_envelope envelope={0};C(!gh_game_camera_envelope_from_elf(&envelope,elf,en,&pc));
 gh_om_frame_state frame = {0};
 C(!gh_om_frame_bind_environment(&frame, &env));
 rolling_sound sound = {0};
 gh_om_frame_runtime runtime = {.context = &sound,
                                .break_sound = rolling_start,
                                .fade_sound = rolling_stop,
                                .init = hit,
                                .canonical_rate = &work.canonical_rate574,
                                .solids = &solids,
                                .scene_tables = &tables,
                                .fragment_atan_coeff = envelope.atan_coeff};
 C(!gh_om_frame_bind_runtime(&frame, &runtime));
 gh_om_frame_runtime wrong = runtime;
 wrong.fade_sound = NULL;
 C(gh_om_frame_bind_runtime(&frame, &wrong) == GH_OBJSTEP_ARGUMENT);
 const uint32_t initial_y=w(o->view.alias_f0+4),initial_z=w(o->view.alias_f0+8);
 for(unsigned tick=0;tick<6;tick++){
  if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&request,&work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(tick==5){C(moved==GH_OBJSTEP_UNSUPPORTED&&pc==0x2cba48&&!frame.complete&&frame.om35e.phase==4);break;}
  if(moved)fprintf(stderr,"cold tick%u e%d pc%X\n",tick,moved,pc);C(!moved&&frame.complete&&frame.opacity_complete);
 }
 C(w(o->view.alias_f0+4)!=initial_y&&w(o->view.alias_f0+8)!=initial_z&&w(root->bytes+0x100)&&!memcmp(&mt,&hit->random,sizeof(mt)));
 /* Resume at the sound call. A retry cannot integrate the velocity again. */
 uint8_t retry_position[12];
 memcpy(retry_position, o->view.alias_f0, 12);
 C(sound.calls == 1 && !o->view.bytes[0x62d] && !s->pending_frame);
 C(!gh_om_frame_move(&frame, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &pc));
 C(frame.complete && !memcmp(retry_position, o->view.alias_f0, 12) && sound.calls == 2);
 C(!s->pending_frame && o->view.bytes[0x62d] == 1 && w(o->view.bytes + 0x630) == 0x1234);
 C(!gh_om_frame_next_call(&frame));
 C(!gh_om_frame_move(&frame, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &pc));
 C(frame.complete && sound.calls == 2 && !sound.fades);
 memset(o->view.bytes + 0x610, 0, 12);
 C(!gh_om_frame_next_call(&frame));
 C(!gh_om_frame_move(&frame, &factory, &request, &work, GH_STATIC_BINARY32_REFERENCE, &pc));
 C(frame.complete && sound.calls == 2 && sound.fades == 1 && !o->view.bytes[0x62d] &&
   w(o->view.bytes + 0x630) == 0x1234);
 /* Real room-exit death marks preserve the original destructor1B2520:
  * its sole child is1B6F38, whose ordered receiver sweep owns this sphere. */
 gh_audio_registry*registry;gh_se_mix mix;gh_se_voice_engine*voice;max_align_t output;
 C(!gh_audio_registry_create(&registry)&&!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE)&&!gh_se_voice_create(registry,(gh_audio_output*)&output,&mix,&voice));
 C(!gh_om_retire_mark_00312708(&factory,o->handle,voice,&pc));put(o->view.bytes+0x250,w(o->view.bytes+0x250)|0x20000000u);
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};gh_om300_full_retirement death={0};
 gh_room_pool_status de=gh_om_retire_0030f8b0(&death,&rb,o->handle);if(de)fprintf(stderr,"retire%d pc%X prefix%u full%u\n",de,death.frontier,death.prefix.stage,death.stage);
 C(!de&&death.stage==5&&!o->registered&&!o->view.bytes&&!o->acquired&&!gh_om_factory_release_retired(&factory));
 gh_se_voice_destroy(voice);gh_audio_registry_destroy(registry);C(!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_game_object_pool_release_001fdfa8(hit,&pc)&&!gh_collision_pairs_release(&pairs)&&!memcmp(&mt,&hit->random,sizeof(mt)));free(hit);gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);
 puts("PASS actualR505 row0 OM3B0 ctor/Init/receiver2.25/2retry/4owner-negative/rolling-retry/held-voice/30-tick-fade/base-mode3/heap0/noMT");
}
int main(int argc,char**argv){C(argc==3);gh_disc*disc;C(!gh_disc_open(argv[1],&disc));FILE*f=fopen(argv[2],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>0&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);check(disc,elf,(size_t)n);free(elf);gh_disc_close(disc);return 0;}

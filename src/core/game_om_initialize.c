/*Actual1B7118->1867E8 common1B6FB8, independent readable nativeC.*/
#include "game_om_initialize.h"
#include "game_om_r700_373_launch.h"
#include "game_actor_motion_r704_ranged23.h"
#include "game_actor_motion_em60_ranged23.h"
#include "game_om30e.h"
#include "game_om3bb.h"
#include "game_om3b5.h"
#include "game_om_base.h"
#include "game_om3b3.h"
#include "game_om_card.h"
#include "game_player_node_cache.h"
#include "game_om_factory.h"
#include "game_enemy_entry.h"
#include "game_enemy_em11_child.h"
#include "game_om_frame.h"
#include "game_actor_motion_arena_boss.h"
#include "game_actor_motion_r202_melee.h"
#include "game_actor_sequence.h"
#include "game_om_fragments.h"
#include "game_actor_model_nodes.h"
#include "game_actor_model_material.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
#include "id_layout_rotation.h"
#include <stdlib.h>
#include "game_om_base.h"
#include "game_scene_at_geometry.h"
#include "frame_state.h"
#include "game_camera.h"
static uint32_t w(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}static void put(uint8_t*p,size_t o,uint32_t v){memcpy(p+o,&v,4);}
static gh_scene_placement_status fail(gh_om_init_state*s,uint32_t f,gh_scene_placement_status e){s->frontier=f;return e;}
static gh_scene_placement_status select_placement_texture(gh_om_init_state *s,
 const gh_object_view *resource,uint8_t *actor,unsigned row)
{
 /* 1B7DE8 looks up the TXE and invokes 149AD8 with a zero-based row. */
 gh_bundle object;
 gh_bundle_entry exchange={0};
 if(gh_bundle_open(resource->bytes,resource->file_extent,&object))
  return fail(s,0x31ccf0,GH_PLACE_BOUNDS);
 const gh_bundle_error found=gh_bundle_find(&object,"TXE",0,&exchange);
 if(found&&found!=GH_BUNDLE_NOT_FOUND)return fail(s,0x31ccf0,GH_PLACE_BOUNDS);

 int applied;
 uint8_t mapped[16];
 const gh_actor_model_status status=gh_actor_texture_exchange_00149ad8(
     &s->texture,&exchange,row,mapped,&applied);
 if(status)return fail(s,0x149ad8,
     status==GH_ACTOR_MODEL_BOUNDS?GH_PLACE_BOUNDS:GH_PLACE_UNSUPPORTED);
 if(applied)memcpy(actor+0x2d4,mapped,sizeof(mapped));
 put(actor,0x254,w(actor+0x254)|0x10000000u);
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_common_initialize_001b6fb8(gh_om_init_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out){
 if(!s||!o||!b||!out||!b->work||!b->packet_heap||!b->fog_rgb||!o->registered||!o->view.bytes||o->view.size<0x5f8||!o->resource.bytes||!o->resource.file_extent_known||!o->resource.file_extent||o->resource.file_extent>o->resource.size)return GH_PLACE_ARGUMENT;
 const uint16_t kind=o->runtime_kind;
 if(gh_om_item_factory_class(kind)&&!gh_om_runtime_item_resource(o))return GH_PLACE_ARGUMENT;
 const int field_item=gh_om_runtime_field_item(kind)&&
     ((kind!=0x3d8&&kind!=0x3d9)||gh_om_runtime_pickup_supported(b->work->room,kind));
 const int runtime =
     o->runtime_created && !o->source.bytes &&
     (kind == 0x3eb || gh_om_card_resource(o) || kind == 0x376 || kind == 0x363 ||
      (kind == 0x373 && b->work->room == 0x700 && gh_om_r700_373_resource(o)) ||
      (kind == 0x36a && (b->work->room == 0x700 || b->work->room == 0x401) && gh_om_r700_36a_resource(o)) ||
      (kind == 0x365 && (b->work->room == 0x201 || b->work->room == 0x202 || b->work->room == 0x206 || b->work->room == 0x700)) ||
      (b->work->room == 0x704 && gh_om_r704_37e_resource(o)) || gh_om_r506_37a_resource(o) ||
      gh_om_ev7b_36e_resource(o) || (kind == 0x3b1 && b->work->room == 0x500) || gh_om3b8_parent(o) ||
      kind == 0x364 || kind == 0x353 || kind == 0x3be || kind == 0x350 || kind == 0x371 || kind == 0x3b6 ||
      gh_om3b3_resource(o) ||
      ((kind == 0x3b2 || kind == 0x427) && b->work->room == 0x501) ||
      (kind == 0x3b2 && b->work->room == 0x301 && o->cannon3b2_factory &&
       o->cannon3b2_factory->bindings.initializer == b) ||
      (((kind == 0x3c7 && (b->work->room == 0x204 || b->work->room == 0x500)) ||
        (kind == 0x3c6 && b->work->room == 0x104)) && o->r204_book_factory &&
       o->r204_book_factory->bindings.initializer == b) ||
      (kind == 0x3bd && b->work->room == 0x200) || (kind == 0x3bb && b->work->room == 0x204) ||
      (kind == 0x359 && b->work->room == 0x201) || kind == 0x3da || kind == 0x35c || field_item ||
      gh_om_currency_item(o, b->work->room));
 if (!runtime && o->source.type != 0x3ea && o->source.type != 0x416 && o->source.type != 0x42c && o->source.type != 0x42b &&
     o->source.type != 0x421 && o->source.type != 0x422 && o->source.type != 0x426 &&
     o->source.type != 0x429 && o->source.type != 0x420 && o->source.type != 0x42d &&
     o->source.type != 0x423 && o->source.type != 0x428 && !gh_om_placed_weapon_kind(o->source.type) &&
     !gh_om_placed_item_class(o, b->work->room) && !gh_om_fragment_profile_for(o->source.type) &&
     (o->source.type != 0x300 && o->source.type != 0x301 && o->source.type != 0x303 &&
      o->source.type != 0x304 && o->source.type != 0x305 && o->source.type != 0x307 &&
      o->source.type != 0x30a && o->source.type != 0x30e && o->source.type != 0x30f &&
      o->source.type != 0x310 && o->source.type != 0x311 && o->source.type != 0x313 &&
      o->source.type != 0x314 && o->source.type != 0x317 && o->source.type != 0x318 &&
      o->source.type != 0x319 && o->source.type != 0x31a && o->source.type != 0x31f &&
      o->source.type != 0x320 && o->source.type != 0x322 && o->source.type != 0x323 &&
      o->source.type != 0x324 && o->source.type != 0x325 && o->source.type != 0x326 &&
      o->source.type != 0x330 && o->source.type != 0x331 && o->source.type != 0x332 &&
      o->source.type != 0x333 && o->source.type != 0x338 && o->source.type != 0x339 &&
      o->source.type != 0x351 && o->source.type != 0x34f && o->source.type != 0x33f &&
      o->source.type != 0x346 && o->source.type != 0x354 && o->source.type != 0x355 &&
      o->source.type != 0x356 && o->source.type != 0x357 && o->source.type != 0x358 &&
      o->source.type != 0x35b && o->source.type != 0x34e && o->source.type != 0x40b &&
      o->source.type != 0x40f && o->source.type != 0x41e && o->source.type != 0x35a &&
      o->source.type != 0x35d && o->source.type != 0x35e && o->source.type != 0x35f &&
      o->source.type != 0x382 && o->source.type != 0x3b4 && o->source.type != 0x3a9 &&
      o->source.type != 0x3aa && o->source.type != 0x3b0 && o->source.type != 0x3b5 &&
      o->source.type != 0x308 && o->source.type != 0x309 && o->source.type != 0x30b &&
      o->source.type != 0x30c && o->source.type != 0x3da && o->source.type != 0x3d3 &&
      o->source.type != 0x3d4 && o->source.type != 0x3d5 && !gh_om_simple_box_kind(o->source.type) &&
      o->source.type != 0x40a && o->source.type != 0x40d && o->source.type != 0x41d &&
      o->source.type != 0x424 && o->source.type != 0x40c && o->source.type != 0x40e &&
      o->source.type != 0x410 && o->source.type != 0x419 && o->source.type != 0x41a &&
      o->source.type != 0x42e && o->source.type != 0x41f && o->source.type != 0x411 &&
      o->source.type != 0x412 && o->source.type != 0x413 && o->source.type != 0x41c &&
      o->source.type != 0x425 && o->source.type != 0x41b && o->source.type != 0x430))
   return GH_PLACE_ARGUMENT;
 if(!runtime&&(!o->source.bytes||o->source.size<0x2e))return GH_PLACE_BOUNDS;
 if(runtime&&w(o->view.bytes+0x5e0))return fail(s,0x1b7de8,GH_PLACE_UNSUPPORTED);
 *out=0;s->frontier=0;
 if(s->object&&(s->object!=o||s->bindings!=b))return GH_PLACE_BUSY;s->object=o;s->bindings=b;uint8_t*p=o->view.bytes;
 if(!s->stage){if(!runtime){put(p,0x5e0,0);uint32_t v=w(o->source.bytes+0x20);if(v)put(p,0x560,v+(v>0x1ff?0x700u:0x300u));}gh_bundle resource;if(gh_bundle_open(o->resource.bytes,o->resource.file_extent,&resource))return fail(s,0x31ccf0,GH_PLACE_BOUNDS);
  gh_bundle_error e=gh_bundle_find(&resource,"MD",0,&s->geometry);if(e!=GH_BUNDLE_OK&&e!=GH_BUNDLE_NOT_FOUND)return fail(s,0x31ccf0,GH_PLACE_BOUNDS);if(e==GH_BUNDLE_NOT_FOUND)s->geometry=(gh_bundle_entry){0};e=gh_bundle_find(&resource,"TM3",0,&s->texture);if(e==GH_BUNDLE_NOT_FOUND){s->texture_mode=1;e=gh_bundle_find(&resource,"T3L",0,&s->texture);if(e==GH_BUNDLE_NOT_FOUND){s->texture_mode=0;e=gh_bundle_find(&resource,"T32",0,&s->texture);}}if(e!=GH_BUNDLE_OK&&e!=GH_BUNDLE_NOT_FOUND)return fail(s,0x31ccf0,GH_PLACE_BOUNDS);
  gh_actor_model_status me=gh_actor_model_bind_packet_inputs(&s->model,b->packet_heap,b->fog_rgb);if(me)return fail(s,0x149738,GH_PLACE_BUSY);s->stage=1;}
 if(s->stage==1){gh_actor_model_status e=gh_actor_model_initialize_00149738(&s->model,&o->view,b->work,o->allocation.pools,&s->geometry,&s->texture,0,s->texture_mode,GH_STATIC_BINARY32_REFERENCE,&s->model_return);if(e)return fail(s,s->model.frontier,e==GH_ACTOR_MODEL_UNSUPPORTED?GH_PLACE_UNSUPPORTED:e==GH_ACTOR_MODEL_MEMORY?GH_PLACE_MEMORY:GH_PLACE_BOUNDS);if(!s->model_return)return fail(s,0x312708,GH_PLACE_UNSUPPORTED);s->stage=2;}
 if(s->stage==2){if(!runtime&&o->source.bytes[0x2d]){
  gh_scene_placement_status status=select_placement_texture(s,&o->resource,p,o->source.bytes[0x2d]-1u);
  if(status)return status;
 }p[0x140]=0;put(p,0x5b8,w(p+0x5b8)|0x40u);put(p,0x254,w(p+0x254)|0x88000000u);put(p,0x4a8,w(p+0x4a8)|0x10000000u);uint16_t h=0xffff;memcpy(p+0x570,&h,2);put(p,0x574,2);put(p,0x3a8,0x3f800000);s->stage=3;}

 *out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_door_initialize_001b7118(gh_om_init_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out){if(!o||(o->source.type!=0x300&&o->source.type!=0x30f&&o->source.type!=0x313&&o->source.type!=0x331&&o->source.type!=0x333)||!out)return GH_PLACE_ARGUMENT;
 const int r101_door=o->source.type==0x313;
 /* 19D3F0 uses the same hinge setup with the taller 333 box. */
 const uint32_t height=o->source.type==0x333?0x40466666:r101_door?0x401ba29c:0x4019999a;
 const uint32_t size[3]={r101_door?0x3fb978d5:0x3fc00000,height,0x3e4ccccd};
 int common_return=0;gh_scene_placement_status ce=gh_om_common_initialize_001b6fb8(s,o,b,&common_return);if(ce)return ce;*out=0;if(!common_return)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);uint8_t*p=o->view.bytes;
 if(s->stage==3){if(!b->init)return fail(s,0x1fe218,GH_PLACE_UNSUPPORTED);uint32_t frontier=0;int nonnull=0;gh_hitarea_status e=gh_hitarea_object_create_001fe218(b->init,&o->view,2,&s->hitarea,&nonnull,&frontier);if(e)return fail(s,frontier?frontier:0x1fe218,e==GH_HITAREA_MEMORY?GH_PLACE_MEMORY:GH_PLACE_UNSUPPORTED);s->hitarea_created=(uint8_t)nonnull;put(p,0x600,0);s->stage=4;}
 if(s->stage==4){if(s->hitarea_created){if(!b->shapes)return fail(s,0x1fd9d8,GH_PLACE_UNSUPPORTED);const uint32_t offset[3]={r101_door?0xbf3978d5:0xbf400000,0,0},rotation[3]={0,0,0};uint32_t frontier=0;int original_index;gh_hitarea_status e=gh_hitarea_add_box_001fd9d8(&s->hitarea,b->shapes,p+0x80,offset,rotation,size,&original_index,&frontier);if(e)return fail(s,frontier?frontier:0x1fd9d8,e==GH_HITAREA_MEMORY?GH_PLACE_MEMORY:GH_PLACE_UNSUPPORTED);}
  uint16_t hp=1;memcpy(p+0x548,&hp,2);memcpy(p+0x54a,&hp,2);memcpy(p+0x610,size,12);s->stage=5;}
 if(s->stage==5){if(!b->dynamic||!b->door_shared)return fail(s,0x1bd228,GH_PLACE_UNSUPPORTED);gh_scene_placement_status e=gh_om_door_geometry_001bd228(&s->geometry_state,o,b->dynamic,b->door_shared,GH_STATIC_BINARY32_REFERENCE);if(e)return fail(s,s->geometry_state.frontier,e);s->stage=6;}
 if(s->stage==6){p[0x624]=7;put(p,0x628,0);s->door_segments=p+0x650;
  /*1BBF68->1B7280 layer0visible/layer40hidden, SAME realnode records. */
  for(unsigned i=0;i<s->model.script.mesh_count;i++){const gh_actor_node_packets*packet;if(gh_actor_model_packet_at(&s->model,i,&packet))return fail(s,0x14b6f8,GH_PLACE_BOUNDS);uint8_t*n=packet->node;if(n[0x40c]==0)put(n,0x380,w(n+0x380)&~1u);else if(n[0x40c]==0x40)put(n,0x380,w(n+0x380)|1u);}
  for(unsigned i=1;i<7&&i<s->model.part_count;i++){const gh_actor_part*part;if(gh_actor_model_part_at(&s->model,i,&part))return fail(s,0x1bbf68,GH_PLACE_BOUNDS);put(part->bytes,0x154,w(part->bytes+0x154)|0x18u);}put(p,0x5b8,w(p+0x5b8)|4u);if(s->hitarea_created)put(s->hitarea.bytes,0,w(s->hitarea.bytes)|1u);s->stage=7;}
 s->frontier=0;*out=1;return GH_PLACE_OK;
}

static uint16_t item_half(const uint8_t *p){uint16_t v;memcpy(&v,p,2);return v;}
static void item_put_half(uint8_t *p,uint16_t v){memcpy(p,&v,2);}

gh_scene_placement_status gh_om_r101_item_construct_001c0068(void *data,size_t size,gh_title_player_view *out)
{
 if(!data||!out)return GH_PLACE_ARGUMENT;
 if(size<0x690)return GH_PLACE_BOUNDS;
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(data,size,out);
 if(status)return status;
 uint8_t *p=data;
 const uint32_t vf0[4]={0,0,0,0x3f800000};
 memcpy(p+0x610,vf0,16);memcpy(p+0x640,vf0,16);memcpy(p+0x650,vf0,16);
 put(p,0x214,0x429b88);put(p,0x4ac,0x4298b0);
 out->original_vtable214=0x429b88;out->original_kind4ac=0x4298b0;
 p[0x676]=p[0x677]=0;item_put_half(p+0x662,0);
 memset(p+0x668,0,8);put(p,0x680,0);
 return GH_PLACE_OK;
}

static gh_scene_placement_status item_save_values(gh_om_init_state *s,const uint8_t *position,
 uint8_t *record,uint32_t frontier)
{
 const uint8_t *actor=s->object->view.bytes;
 uint16_t xyz[3];
 for(unsigned i=0;i<3;++i){
  float coord;memcpy(&coord,position+4*i,4);
  /* Exact f32 times integer10 in binary64, then the bounded original
   * chop-zero integral result. No intermediate can cross an integer. */
  const double tenths=(double)coord*10.0;
  if(!isfinite(tenths)||tenths<=-32769||tenths>=32768)
   return fail(s,frontier,GH_PLACE_UNSUPPORTED);
  xyz[i]=(uint16_t)(int32_t)tenths;
 }
 float yaw;memcpy(&yaw,actor+0x104,4);
 /* 1FB1C0 packs yaw in signed two-degree units. */
 const double encoded=(double)yaw*57.2957763671875*0.5;
 if(!isfinite(encoded)||encoded<=-129||encoded>=128)
  return fail(s,frontier,GH_PLACE_UNSUPPORTED);
 record[4]=actor[0x676];record[5]=(uint8_t)(int32_t)encoded;
 for(unsigned i=0;i<3;++i)item_put_half(record+8+2*i,xyz[i]);
 item_put_half(record+14,(uint16_t)w(actor+0x560));
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_r101_item_initialize_001c0128(gh_om_init_state *s,gh_om_object *o,
 const gh_om_initializer_bindings *b,int *out)
{
 if(!s||!o||!b||!out||!b->work||!o->view.bytes||o->view.size<0x690)
  return GH_PLACE_ARGUMENT;
 const uint16_t kind=o->runtime_created?o->runtime_kind:(uint16_t)o->source.type;
 if (o->runtime_created && gh_om_runtime_currency_value(kind) &&
     (!gh_om_runtime_currency_item(o) || o->item_factory->bindings.work != b->work ||
      o->item_factory->bindings.initializer != b))
   return GH_PLACE_ARGUMENT;
 if (o->runtime_created && (kind == 0x3da || kind == 0x3db) &&
     (!gh_om_runtime_casket_item(o) || o->item_factory->bindings.work != b->work ||
      o->item_factory->bindings.initializer != b))
   return GH_PLACE_ARGUMENT;
 const int ticket=kind==0x3da&&((!o->runtime_created&&gh_om_placed_item_class(o,b->work->room))||(o->runtime_created&&
    ((b->work->room==0x102&&w(o->view.bytes+0x560)==0x905)||
     ((b->work->room==0x104||b->work->room==0x204||b->work->room==0x500)&&w(o->view.bytes+0x560)==0xffff))));
 const int placed=gh_om_placed_item_class(o,b->work->room);
 /* Original shared Init chooses fixed1.5/action0 by the physical3DC
  * resource. Retry restores the saved9C2 at1FB3F0 only AFTER Init. */
 const int casket=gh_om_r700_reward_casket_resource(o)||gh_om_runtime_casket_item(o);
 const int16_t room=b->work->room;
 if(o->runtime_created&&gh_om_item_factory_class(kind)&&!gh_om_runtime_item_resource(o))return GH_PLACE_ARGUMENT;
 const int pickup=o->runtime_created&&gh_om_runtime_pickup_supported(room,kind);
 const int restored=o->runtime_created&&gh_om_currency_item(o,room);
 if(!ticket&&!placed&&!restored&&!pickup&&!casket)return GH_PLACE_ARGUMENT;
 *out=0;
 int original=0;
 gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(s,o,b,&original);
 if(status)return status;
 if(!original)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 uint8_t *actor=o->view.bytes;
 if(s->stage==3){
  uint8_t *save=b->save.bytes;
  if(!save||b->save.size<GH_CORE_SAVE_BYTES)return fail(s,0x1faff0,GH_PLACE_UNSUPPORTED);
  put(actor,0x600,0x3ca3d70a);put(actor,0x614,0x3e4ccccc);put(actor,0x670,0x31);
  put(actor,0x610,0);put(actor,0x618,0);put(actor,0x630,0);put(actor,0x634,0);
  actor[0x660]=actor[0x674]=actor[0x675]=0;
  if(pickup&&((kind>=0x3c2&&kind<=0x3c4)||(kind>=0x3d6&&kind<=0x3d8))){
   put(actor,0x110,0x40000000);put(actor,0x114,0x40000000);put(actor,0x118,0x40000000);
  }
  if(kind==0x3e3||kind==0x3d9)actor[0x531]=1;
  if(ticket||casket||(placed&&kind>=0x3db&&kind<=0x3dd)){ /* Original4298C0 shared1C01D8: fixed1.5/action0. */
   for(size_t offset=0x110;offset<=0x118;offset+=4)put(actor,offset,0x3fc00000);
   put(actor,0x670,0);
   put(actor,0x5b8,w(actor+0x5b8)|8u);
  }
  actor[0x676]=(uint8_t)((actor[0x676]&~4u)|1u);
  put(actor,0x5b8,w(actor+0x5b8)&~0x40u);
  if(!(w(actor+0x5b0)&0x20u)&&!item_half(actor+0x662)){
   unsigned i=0;
   for(;i<128;++i)if(item_half(save+0x28a+i*16)==0xffff)break;
   if(i==128)return fail(s,0x1faff0,GH_PLACE_UNSUPPORTED);
   uint8_t *record=save+0x28a+i*16;
   status=item_save_values(s,o->view.alias_f0,record,0x1faff0);
   if(status)return status;
   const uint16_t serial=item_half(save+0x288);
   item_put_half(record,(uint16_t)b->work->room);item_put_half(record+2,(uint16_t)kind);
   item_put_half(record+6,serial);item_put_half(save+0x288,(uint16_t)(serial+1));
   item_put_half(actor+0x662,serial);
  }
  put(actor,0x67c,w(actor+0x560));
  actor[0x677]=actor[0x676];
  s->stage=4;
 }
 s->frontier=0;
 *out=1;
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_r101_item_follow_001c2378(gh_om_init_state *s)
{
 if(!s||!s->object||!s->item_attachment_owner)return GH_PLACE_ARGUMENT;
 const gh_title_player_view *root=&s->object->view;
 const gh_actor_part *part=NULL;
 if(!root->bytes||root->size<0x690||!root->alias_f0||!w(root->bytes+0x630)||
    gh_actor_model_part_at(s->item_attachment_owner,w(root->bytes+0x634),&part))
  return fail(s,0x1c2378,GH_PLACE_UNSUPPORTED);
 float matrix[16],offset[3],position[4];
 memcpy(matrix,part->bytes+0x80,sizeof(matrix));
 memcpy(offset,root->bytes+0x640,sizeof(offset));
 if(gh_scene_at_apply_world_001508d8(matrix,offset,position))
  return fail(s,0x30a2b0,GH_PLACE_UNSUPPORTED);
 memcpy(root->alias_f0,position,sizeof(position));
 s->frontier=0;
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_r101_item_collect_001c24e8(gh_om_init_state *s)
{
 if(!s||s->stage!=4||!s->object||!s->bindings||!s->bindings->work)return GH_PLACE_ARGUMENT;
 gh_om_object *item=s->object;
 const unsigned kind=item->runtime_kind;
 const int16_t room=s->bindings->work->room;
 if (item->runtime_created && gh_om_runtime_currency_value(kind) &&
     (!gh_om_runtime_currency_item(item) || item->item_factory->bindings.work != s->bindings->work ||
      item->item_factory->bindings.initializer != s->bindings))
   return fail(s, 0x1c24e8, GH_PLACE_UNSUPPORTED);
 uint8_t *actor=item->view.bytes;
 uint8_t *save=s->bindings->save.bytes;
 const int placed=!item->runtime_created&&(gh_om_placed_currency_value(room,item->source.type)||gh_om_r302_placed_roulette(item))&&
     actor&&item->view.size>=0x690&&item_half(actor+0x2fe)==item->source.type&&
     item->view.original_vtable214==0x429b88;
 const int restored=item->runtime_created&&gh_om_currency_item(item,room);
 if(gh_om_item_factory_class(kind)&&!gh_om_runtime_item_resource(item))
  return fail(s,0x1c24e8,GH_PLACE_UNSUPPORTED);
 if((!item->runtime_created&&!placed)||(!placed&&!restored&&!gh_om_runtime_item_resource(item)&&!gh_om_runtime_pickup_supported(room,kind))||
    !actor||item->view.size<0x690||
    actor[0x2f4]||actor[0x2f5]||actor[0x2f6]!=3||
    (!(w(actor+0x5b0)&0x20u)&&(!save||s->bindings->save.size<GH_CORE_SAVE_BYTES)))
  return fail(s,0x1c24e8,GH_PLACE_UNSUPPORTED);
 const int fixed=(w(actor+0x5b0)&0x20u)!=0;
 if(fixed){
  uint64_t name;memcpy(&name,actor+0x538,8);
  if(!placed||name!=item->source.key||!s->bindings->room_state)
   return fail(s,0x2becb0,GH_PLACE_UNSUPPORTED);
  if(gh_room_state_mark_object_broken_002becb0(s->bindings->room_state,name))
   return fail(s,0x2becb0,GH_PLACE_BOUNDS);
 }
 actor[0x2f6]=4;
 actor[0x660]=1;
 put(actor,0x630,0);
 if(fixed)return GH_PLACE_OK;
 const uint16_t serial=item_half(actor+0x662);
 for(unsigned i=0;i<128;i++){
  uint8_t *entry=save+0x28a+16*i;
  if(item_half(entry+6)==serial){
   item_put_half(entry,0xffff);
   break;
  }
 }
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_r101_item_save_001fb1c0(gh_om_init_state *s,
 const uint8_t *position)
{
 if(!s||s->stage!=4||!s->object||!s->bindings||!position)return GH_PLACE_ARGUMENT;
 if(gh_om_item_factory_class(s->object->runtime_kind)&&!gh_om_runtime_item_resource(s->object))return GH_PLACE_ARGUMENT;
 const uint8_t *actor=s->object->view.bytes;
 uint8_t *save=s->bindings->save.bytes;
 if(!save||s->bindings->save.size<GH_CORE_SAVE_BYTES)return fail(s,0x1fb1c0,GH_PLACE_ARGUMENT);
 for(unsigned i=0;i<128;++i){
  uint8_t *record=save+0x28a+i*16;
  if(item_half(record)==0xffff||item_half(record+6)!=item_half(actor+0x662))continue;
  return item_save_values(s,position,record,0x1fb1c0);
 }
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_r101_item_fix_position_001c25f0(gh_om_init_state *s,
 gh_om_object *o,const gh_om_initializer_bindings *b)
{
 if(!s||!o||!b||!b->work||s->stage||o->runtime_created||!o->registered||
    !o->source.bytes||o->source.size<12||!gh_om_placed_item_class(o,b->work->room)||
    !(w(o->view.bytes+0x5b0)&0x20u))return GH_PLACE_ARGUMENT;
 s->object=o;s->bindings=b;
 gh_scene_placement_status status=gh_om_r101_item_position_001c2630(s,o->source.bytes);
 if(status)return status;
 o->view.bytes[0x676]|=2u;
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om_r101_item_position_001c2630(gh_om_init_state *s,const uint8_t *position)
{
 if(!s||!s->object||!s->bindings||!s->bindings->work||!position)return GH_PLACE_ARGUMENT;
 if(gh_om_item_factory_class(s->object->runtime_kind)&&!gh_om_runtime_item_resource(s->object))return GH_PLACE_ARGUMENT;
 uint8_t *actor=s->object->view.bytes;
 const int preinit=s->stage==0&&!s->object->runtime_created&&
     gh_om_placed_item_class(s->object,s->bindings->work->room)&&
     s->object->source.bytes==position&&(w(actor+0x5b0)&0x20u);
 if(s->stage!=4&&!preinit)return GH_PLACE_ARGUMENT;
 if(!(w(actor+0x5b0)&0x20u)&&memcmp(actor+0x490,position,12)){
  gh_scene_placement_status status=gh_om_r101_item_save_001fb1c0(s,position);
  if(status)return status;
 }
 memmove(s->object->view.alias_f0,position,12);
 memmove(actor+0x490,position,12);
 put(actor,0x5b8,w(actor+0x5b8)|0x10u);
 s->frontier=0;
 return GH_PLACE_OK;
}

/* Actual 3BE runtime creator allocates 0x630, initializes cOm and overwrites its vtable. */
gh_scene_placement_status gh_om3be_construct_001b8ff8(void *bytes,size_t size,gh_title_player_view *view)
{
 if(!bytes||!view)return GH_PLACE_ARGUMENT;
 if(size<0x630)return GH_PLACE_BOUNDS;
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(bytes,size,view);
 if(status)return status;
 put(bytes,0x214,0x4290c8);
 view->original_vtable214=0x4290c8;
 return GH_PLACE_OK;
}

static gh_scene_placement_status projectile_hitarea_failure(gh_om3be_state *s,
 gh_hitarea_status status,uint32_t frontier,uint32_t original)
{
 return fail(&s->common,frontier?frontier:original,
    status==GH_HITAREA_MEMORY?GH_PLACE_MEMORY:
    status==GH_HITAREA_BOUNDS?GH_PLACE_BOUNDS:GH_PLACE_UNSUPPORTED);
}

/* 1B90D0 sets up the hidden model and reserves the original A-pool box and
 * contact sphere. Keep both typed relations across suspension and release. */
gh_scene_placement_status gh_om3be_initialize_001b90d0(gh_om3be_state *s,gh_om_object *o,
 const gh_om_initializer_bindings *b)
{
 if(!s||!o||!b||!b->init||!b->shapes||!o->runtime_created||o->runtime_kind!=0x3be||
    !o->view.bytes||o->view.size!=0x630||o->view.original_vtable214!=0x4290c8)
  return GH_PLACE_ARGUMENT;
 int original=0;
 gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(&s->common,o,b,&original);
 if(status)return status;
 if(!original)return fail(&s->common,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 uint8_t *p=o->view.bytes;
 gh_actor_model *model=&s->common.model;
 uint32_t frontier=0;
 if(s->stage==0){
  for(size_t i=0;i<model->script.mesh_count;i++){
   const gh_actor_node_packets *packet;
   if(gh_actor_model_packet_at(model,i,&packet))return fail(&s->common,0x14b6f8,GH_PLACE_BOUNDS);
   put(packet->node,0x380,w(packet->node+0x380)|1u);
  }
  uint32_t draw;
  if(gh_game_mt_next_0030f348(&b->init->random,&draw))return fail(&s->common,0x31d020,GH_PLACE_UNSUPPORTED);
  const uint32_t jitter=gh_frame_jitter_bits_0031d020_word(draw);
  float unit;
  memcpy(&unit,&jitter,4);
  const float phase=unit*3.1415927410125732f;
  memcpy(p+0x620,&phase,4);
  memset(p+0x580,0,12);
  s->stage=1;
 }
 if(s->stage==1){
  gh_hitarea_status hit=gh_hitarea_object_create_001fe0e8(b->init,&o->view,1,&s->attack,&original,&frontier);
  if(hit)return projectile_hitarea_failure(s,hit,frontier,0x1fe0e8);
  s->attack_created=(uint8_t)original;
  s->stage=2;
 }
 if(s->stage==2){
  if(s->attack_created){
   const uint32_t offset[3]={0,0xbf000000,0},rotation[3]={0,0,0};
   const uint32_t size[3]={0x3f000000,0x3f800000,0x3f000000};
   gh_hitarea_status hit=gh_hitarea_add_box_001fd9d8(&s->attack,b->shapes,p+0x80,
      offset,rotation,size,&s->attack_index,&frontier);
   if(hit)return projectile_hitarea_failure(s,hit,frontier,0x1fd9d8);
  }
  s->stage=3;
 }
 if(s->stage==3){
  gh_hitarea_status hit=gh_hitarea_object_create_001fe0e8(b->init,&o->view,0,&s->contact,&original,&frontier);
  if(hit)return projectile_hitarea_failure(s,hit,frontier,0x1fe0e8);
  s->contact_created=(uint8_t)original;
  s->stage=4;
 }
 if(s->stage==4){
  if(s->contact_created){
   const gh_actor_part *part;
   if(gh_actor_model_part_at(model,0,&part))return fail(&s->common,0x1fdaf0,GH_PLACE_BOUNDS);
   const uint32_t offset[3]={0,0,0};
   gh_hitarea_status hit=gh_hitarea_add_sphere_001fdaf0(&s->contact,b->shapes,part->bytes+0x80,
      offset,0x3ecccccd,&s->contact_index,&frontier);
   if(hit)return projectile_hitarea_failure(s,hit,frontier,0x1fdaf0);
  }
  s->stage=5;
 }
 if(s->stage==5){
  gh_hitarea_object *const objects[]={&s->attack,&s->contact};
  const uint8_t present[]={s->attack_created,s->contact_created};
  const uint16_t reactions[]={0x41,0x2e},zero=0;
  for(unsigned i=0;i<2;i++){
   if(!present[i])continue;
   gh_hitarea_status hit=gh_hitarea_object_set_active_001fd668(objects[i],0,&frontier);
   if(hit)return projectile_hitarea_failure(s,hit,frontier,0x1fd668);
   uint8_t *record=objects[i]->bytes;
   memcpy(record+0x46,&reactions[i],2);
   put(record,0x4c,0x14);
   memcpy(record+0x10,p+0x580,12);
   put(record,0x40,UINT32_MAX);
   memcpy(record+0x44,&zero,2);
  }
  put(p,0x624,0x43520000);
  s->stage=6;
 }
 return GH_PLACE_OK;
}

/* This is a completed original225E30 marker sample, not merely a live
 * leader in the same room. Factory and launch share the issued-call proof. */
/* 2269F0 invokes26BEF0 type0 during the original19C8 firing interval.
 * Eligibility belongs to this issued call, never a room-wide OM allowlist. */
int gh_om3be_r202_em50_launch_source(const gh_enemy_entry *entry)
{
 if(!entry)return 0;const gh_actor_model *model=&entry->initialize.model.model;
 const gh_actor_motion *motion=model->motion_owner;const uint8_t *p=entry->object.view.bytes;
 if(!motion||motion->b.model!=model||model->enemy_entry!=entry||p!=model->root.bytes||
    p[0x2f7]>1||!gh_actor_motion_bound_r202_ranged(motion,p[0x2f7])||
    w(p+0x2f4)!=(0x12300u|((uint32_t)p[0x2f7]<<24))||
    motion->sequence_stage||motion->sequence_pending||memcmp(p+0x41c,&motion->sequence_time,4)||
    !isfinite(motion->sequence_time)||!isfinite(motion->sequence_window)||motion->sequence_time<0||
    motion->sequence_time>=(float)motion->motion.frames-1||motion->sequence_window<=0)return 0;
 const size_t seq=motion->sequence_offset,bytes=motion->b.resource_bytes;
 if(seq>bytes||bytes-seq<0x20)return 0;const uint8_t *s=motion->b.resource+seq;
 uint16_t at,count;memcpy(&at,s+0x10,2);memcpy(&count,s+0x12,2);
 if(memcmp(s,"SEQ",4)||s[0x1b]!=1||at<0x20||at>bytes-seq||count>(bytes-seq-at)/8)return 0;
 const unsigned mask=gh_actor_sequence_interval_mask(s+at,count,motion->sequence_time,motion->sequence_window);
 return (mask&1u)&&(w(p+0x3ac)&0xffffu)==mask;
}

int gh_om3be_em0b_launch_source(const gh_enemy_entry*e)
{
 const gh_actor_motion*m=e?e->initialize.model.model.motion_owner:NULL;
 if(!m||!gh_actor_motion_r203_em0b_owner(&m->b)||
    !gh_actor_motion_matches_enemy_call(e,m,2,1,0)||m->blend_frames!=10)return 0;
 const uint8_t*p=e->object.view.bytes,*r=e->resource.bytes;
 if(w(p+0x2f4)!=0x11f00||w(p+0x5f8)!=1||m->flags!=(p[0x17c3]?2u:0u)||
    !isfinite(m->sequence_time)||!isfinite(m->sequence_window)||m->sequence_window<0)return 0;
 unsigned expected=0;
 for(unsigned i=0;i<2;i++){
  const size_t row=i?0x1df0:0x1de4;
  if(m->motion.offset==w(r+row)&&(m->sequence_offset==w(r+row+4)||m->sequence_offset==w(r+row+8)))expected=i?9:5;
 }
 uint16_t count,flags;const uint8_t*interval=gh_twin_sample_intervals(m,p,0,&count,&flags);
 return expected&&interval&&count==expected&&(flags&2u)&&
  gh_actor_sequence_interval_mask(interval,count,m->sequence_time,m->sequence_window)==flags;
}

/* Validate the registered projectile before reading its typed state. */
static const gh_om_object *registered_3be_model(const gh_actor_model*m,const gh_om_factory**factory)
{
 if(factory)*factory=NULL;
 if(!m||m->native_identity!=m||!m->bound||!m->ready||!m->pools||!m->work)return NULL;
 const gh_room_pools*p=m->pools;
 if(!p->initialized||!p->objects||p->object_slots>p->object_capacity)return NULL;
 for(size_t i=0;i<p->object_slots;i++){
  const gh_room_object_binding*b=p->objects+i;
  if(b->kind!=GH_ROOM_OBJECT_OM||!b->owner||!b->object)continue;
  const gh_om_factory*f=b->owner;const gh_om_object*o=b->object;
  if(!f->bound||f->bindings.pools!=p||f->bindings.work!=m->work||!o->registered||
     !o->runtime_created||o->runtime_kind!=0x3be||o->runtime_resource_id!=0xffff||
     o->stage!=4||o->handle!=b->handle||o->source.bytes||o->view.bytes!=m->root.bytes||
     o->view.size!=0x630||o->view.original_vtable214!=0x4290c8||!o->initialization||
     !o->resource_manager||!o->resource.file_extent_known||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))continue;
  void*live=NULL;gh_actor_model*canonical=NULL;
  if(gh_room_object_lookup(p,b->handle,GH_ROOM_OBJECT_OM,f,&live)||live!=o||
     gh_om_factory_model_at(f,b->handle,&canonical)||canonical!=m)continue;
  const gh_om3be_state*s=(const gh_om3be_state*)o->initialization;
  if(m!=&s->common.model||s->common.stage!=3||s->stage<6||s->stage>9)continue;
  if(factory)*factory=f;
  return o;
 }
 return NULL;
}
const gh_om_object*gh_om3be_em0b_registered_owner(const gh_actor_model *m,const gh_om_factory **factory)
{
 if(factory)*factory=NULL;const gh_om_factory *owner=NULL;const gh_om_object *o=registered_3be_model(m,&owner);if(!o)return NULL;
 const gh_om3be_state *s=(const gh_om3be_state*)o->initialization;
 if(s->stage<7||!s->em0b_issued||s->em0b_sound.model!=m||s->em0b_sound.actor!=&o->view||s->em0b_sound.bank!=1||
    s->em0b_sound.program!=0x23||s->em0b_sound.part||s->em0b_sound.sequence_owner||
    s->em0b_sound.argument7||s->em0b_sound.argument8||w(o->view.bytes+0x610)!=4)return NULL;
 if(factory)*factory=owner;return o;
}
/* Native 26D42C ->1BB548 type17 receipt. The projectile keeps its own
 * model/handle and the shooter's resource epoch after the firing C1 changes. */
const gh_om_object *gh_om3be_r704_registered_owner(const gh_actor_model *m, const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  const gh_om_factory *owner = NULL;
  const gh_om_object *o = registered_3be_model(m, &owner);
  if (!o || !m->work || m->work->room != 0x704 || !m->parts_ready)
    return NULL;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  const gh_object_view *r = &s->r704_resource;
  if (!s->r704_issued || s->stage < 7 || o->resource.kind != 0x3be || w(o->view.bytes + 0x610) != 17 ||
      w(o->view.bytes + 0x214) != 0x4290c8 || !s->r704_shooter ||
      s->shooter != &s->r704_shooter->object.view || r->kind != 0x265 || !r->file_extent_known ||
      r->file_extent != 2102208 || r->file_extent > r->size || !r->source.owner ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
    return NULL;
  const gh_effect_create_call *c = &s->launch_effect;
  if (!c->active || c->request.actor != &o->view || c->request.bank != 0xbd || c->request.index != 2 ||
      c->request.mode || c->request.selector != -1 || (s->stage >= 8 && !c->complete))
    return NULL;
  if (factory)
    *factory = owner;
  return o;
}
int gh_om3be_r704_launch_request(const gh_actor_model *m, const gh_effect_create_call *c)
{
  const gh_om_object *o = gh_om3be_r704_registered_owner(m, NULL);
  if (!o)
    return 0;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  return s->stage == 7 && c == &s->launch_effect && !c->configuration_model &&
         !c->configuration_positioned && !c->configuration_nested_scale;
}
const gh_om_object *gh_om3be_r202_em50_registered_owner(const gh_actor_model *m,const gh_om_factory **factory)
{
 if(factory)*factory=NULL;const gh_om_factory *owner=NULL;const gh_om_object *o=registered_3be_model(m,&owner);if(!o)return NULL;
 const gh_om3be_state *s=(const gh_om3be_state*)o->initialization;const gh_object_view *r=&s->em50_resource;
 if(!s->em50_issued||s->stage<7||m->work->room!=0x202||!m->parts_ready||o->resource.kind!=0x3be||
    s->em50_issued>2||w(o->view.bytes+0x214)!=0x4290c8||
    w(o->view.bytes+0x610)!=(unsigned)s->em50_issued-1||!s->em50_shooter||
    s->shooter!=&s->em50_shooter->object.view||!r->file_extent_known||r->file_extent>r->size||!r->source.owner||
    gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent))return NULL;
 const gh_effect_create_call *call=&s->launch_effect;
 if(!call->active||call->request.actor!=&o->view||call->request.bank!=0xa8||
    call->request.index!=(s->em50_issued==2?0x15:0xf)||
    call->request.mode||call->request.selector!=-1||(s->stage==9&&!call->complete))return NULL;
 if(factory)*factory=owner;return o;
}
const gh_om_object *gh_om3be_r801_spread_request(const gh_actor_model *m,const gh_effect_create_call *call,const gh_om_factory **out)
{
 if(out)*out=NULL;
 if(!call||!m||!m->work||m->work->room!=0x801||!m->parts_ready||call->request.bank!=0xc2||
    call->request.index!=0xd||call->request.selector!=-1||call->request.mode||call->configuration_model||
    call->configuration_positioned||call->configuration_nested_scale||!call->active)return NULL;
 const gh_om_factory *factory=NULL;
 const gh_om_object *o=registered_3be_model(m,&factory);
 if(!o||call->request.actor!=&o->view||w(o->view.bytes+0x610)!=31||o->resource.kind!=0x3be)return NULL;
 const gh_om3be_state *s=(const gh_om3be_state *)o->initialization;
 const gh_object_view *r=&s->r801_resource;
 if(s->stage!=7||s->r801_issued_type!=31||call!=&s->launch_effect||!s->r801_shooter||
    s->shooter!=&s->r801_shooter->object.view||r->kind!=0x26a||!r->file_extent_known||!r->source.owner||
    gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent))return NULL;
 if(out)*out=factory;
 return o;
}
int gh_om3be_r202_em50_launch_request(const gh_actor_model *m,const gh_effect_create_call *call)
{
 const gh_om_object *o=gh_om3be_r202_em50_registered_owner(m,NULL);if(!o)return 0;
 const gh_om3be_state *s=(const gh_om3be_state*)o->initialization;
 return s->stage==7&&call==&s->launch_effect&&!call->configuration_positioned&&!call->configuration_model&&!call->configuration_nested_scale;
}
gh_scene_placement_status gh_om3be_launch_r202_em50_001bb548(gh_om3be_state *s,const gh_enemy_entry *entry,
 const float origin[3],const float velocity[3],unsigned heat,const gh_effect_create_bindings *effects)
{
 if(!s||!entry||!s->common.object||!effects||s->stage<6||s->stage>9)return GH_PLACE_ARGUMENT;
 if(!s->em50_issued){
  if(s->stage!=6||!gh_om3be_r202_em50_launch_source(entry)||s->common.model.work!=entry->b.work||
     s->common.model.pools!=entry->b.pools||registered_3be_model(&s->common.model,NULL)!=s->common.object)return GH_PLACE_ARGUMENT;
  s->em50_resource=entry->resource;s->em50_shooter=entry;s->em50_issued=(uint8_t)(entry->object.view.bytes[0x2f7]+1);
 }else if(s->em50_shooter!=entry||!s->em50_resource.source.owner||
    gh_game_objects_validate_source(s->em50_resource.source.owner,&s->em50_resource.source,s->em50_resource.bytes,s->em50_resource.file_extent))return GH_PLACE_ARGUMENT;
 return gh_om3be_launch_001bb548(s,&entry->object.view,origin,velocity,heat,(unsigned)s->em50_issued-1,effects);
}

int gh_om3be_em0b_sound_request(const gh_actor_model*m,const gh_motion_sound_request*q)
{
 const gh_om_object*o=gh_om3be_em0b_registered_owner(m,NULL);if(!o)return 0;
 const gh_om3be_state*s=(const gh_om3be_state*)o->initialization;const gh_enemy_entry*e=s->em0b_shooter;
 void*live=NULL;
 if(s->stage!=7||q!=&s->em0b_sound||!e||!s->em0b_shooter_handle||
    gh_room_object_lookup(m->pools,s->em0b_shooter_handle,GH_ROOM_OBJECT_ENEMY,e,&live)||live!=&e->object)return 0;
 const gh_actor_motion*motion=e->initialize.model.model.motion_owner;
 return motion&&gh_om3be_em0b_launch_source(e)&&e->b.pools==m->pools&&e->b.work==m->work&&
    q->other_actor==&e->object.view&&s->shooter==&e->object.view&&
    e->handle==s->em0b_shooter_handle&&!w(e->object.view.bytes+0x424);
}
/* 1BB7C8 takes this path instead of306528. Its source position is the
 * projectile, while2CB418 resolves logicalbank1 using the shooter. */
gh_scene_placement_status gh_om3be_launch_em0b_001bb548(gh_om3be_state*s,const gh_enemy_entry*e,
 const float origin[3],const float velocity[3],unsigned heat,gh_motion_sound_consumer sound,void*context)
{
 if(s)s->common.frontier=0;
 if(!s||!e||!s->common.object||s->stage<6||s->stage>9)return GH_PLACE_ARGUMENT;
 const gh_actor_motion*m=e->initialize.model.model.motion_owner;
 if(!m||!gh_om3be_em0b_launch_source(e)||w(e->object.view.bytes+0x424)||
    s->common.model.work!=e->b.work||s->common.model.pools!=e->b.pools)return GH_PLACE_ARGUMENT;
 if(!s->em0b_issued){
  if(s->stage!=6)return GH_PLACE_ARGUMENT;
  s->em0b_shooter=e;s->em0b_shooter_handle=e->handle;s->em0b_issued=1;
  s->em0b_sound=(gh_motion_sound_request){.model=&s->common.model,.actor=&s->common.object->view,
   .other_actor=&e->object.view,.bank=1,.program=0x23};
 }else if(s->em0b_shooter!=e||s->em0b_shooter_handle!=e->handle)return GH_PLACE_ARGUMENT;
 s->em0b_sound_consumer=sound;s->em0b_sound_context=context;
 return gh_om3be_launch_001bb548(s,&e->object.view,origin,velocity,heat,4,NULL);
}

#include "game_actor_motion_r406_ranged.h"
/* 227324/227400 issue only the completed authored interval, not a room grant. */
int gh_om3be_r704_launch_source(const gh_enemy_entry *e)
{
  const gh_actor_model *m = e ? &e->initialize.model.model : NULL;
  const gh_actor_motion *c = m ? m->motion_owner : NULL;
  const uint8_t *p = e ? e->object.view.bytes : NULL;
  return p && e->published && e->handle && c && gh_r704_ranged_bound(c) && p[0x2f6] == 1 &&
         p[0x2f7] == 10 && (p[0x3ac] & 1u) && !w(p + 0x5f8) && !w(p + 0x6ec) && !w(p + 0x6f0);
}
gh_scene_placement_status gh_om3be_launch_r704_001bb548(gh_om3be_state *s, const gh_enemy_entry *e,
                                                        const float origin[3], const float velocity[3],
                                                        unsigned heat,
                                                        const gh_effect_create_bindings *effects)
{
  if (!s || !e || !effects || s->stage < 6 || s->stage > 9 || !gh_om3be_r704_launch_source(e) ||
      s->common.model.work != e->b.work || s->common.model.pools != e->b.pools)
    return GH_PLACE_ARGUMENT;
  if (!s->r704_issued) {
    s->r704_shooter = e;
    s->r704_resource = e->resource;
    s->r704_issued = 1;
  }
  if (s->r704_shooter != e || s->r704_resource.bytes != e->resource.bytes ||
      s->r704_resource.source.owner != e->resource.source.owner ||
      s->r704_resource.source.generation != e->resource.source.generation)
    return GH_PLACE_ARGUMENT;
  return gh_om3be_launch_001bb548(s, &e->object.view, origin, velocity, heat, 17, effects);
}

const gh_om_object *gh_om3be_em56_registered_owner(const gh_actor_model *m, const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = registered_3be_model(m, &f);
  if (!o)
    return NULL;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  const gh_object_view *r = &s->r406_resource;
  /* A released shot outlives the firing motion. The launch pins the
     * shooter's resource and object identity before 1BB548 changes stage. */
  const unsigned type = w(o->view.bytes + 0x610);
  if (!s->r406_issued || !s->r406_shooter || s->shooter != &s->r406_shooter->object.view ||
      (s->stage != 9 && (s->stage != 7 || !gh_om3be_em56_init_effect_request(m, &s->launch_effect))) ||
      !m->work || (m->work->room != 0x406 && m->work->room != 0x806) ||
      (type != 24 && type != 25 && type != 26) || !r->source.owner || r->kind != 0x256 ||
      !r->file_extent_known ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
    return NULL;
  if (factory)
    *factory = f;
  return o;
}

/* 26D12C selector20. Immutable shooter resource is captured before the
 * original Init publishes the projectile; subsequent flight does not borrow
 * the firing C1 or dereference a retired shooter's fields. */
int gh_om3be_em60_launch_source(const gh_enemy_entry *e)
{
  const gh_actor_motion *m = e ? e->initialize.model.model.motion_owner : NULL;
  if (!m || !gh_em60_ranged23_bound(m) || e->object.view.bytes[0x2f4] ||
      e->object.view.bytes[0x2f5] != 0x23 || e->object.view.bytes[0x2f6] != 1 ||
      e->object.view.bytes[0x2f7] != 8 || m->sequence_stage || m->sequence_pending ||
      memcmp(e->object.view.bytes + 0x41c, &m->sequence_time, 4) || !isfinite(m->sequence_time) ||
      !isfinite(m->sequence_window) || m->sequence_window <= 0 || m->sequence_time < 0 ||
      m->sequence_time >= (float)m->motion.frames - 1)
    return 0;
  const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
  if (seq > n || n - seq < 32)
    return 0;
  const uint8_t *s = m->b.resource + seq;
  uint16_t at, count;
  memcpy(&at, s + 0x10, 2);
  memcpy(&count, s + 0x12, 2);
  if (memcmp(s, "SEQ", 4) || s[0x1b] != 1 || at < 32 || at > n - seq || count > (n - seq - at) / 8)
    return 0;
  const unsigned mask =
      gh_actor_sequence_interval_mask(s + at, count, m->sequence_time, m->sequence_window);
  return (mask & 1u) && (w(e->object.view.bytes + 0x3ac) & 0xffffu) == mask;
}
const gh_om_object *gh_om3be_em60_registered_owner(const gh_actor_model *m, const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = registered_3be_model(m, &f);
  if (!o)
    return NULL;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  const gh_object_view *r = &s->em60_resource;
  if (!s->em60_issued || !s->em60_shooter || s->shooter != &s->em60_shooter->object.view ||
      (s->stage != 7 && s->stage != 9) || !m->work || m->work->room != 0x504 ||
      w(o->view.bytes + 0x610) != 2 || !r->source.owner || r->kind != 0x260 || !r->file_extent_known ||
      r->file_extent != 3340928 ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
    return NULL;
  if (s->stage == 9 && (!s->launch_effect.complete || s->launch_effect.request.bank != 0xb8 ||
                        s->launch_effect.request.index != 4 || s->launch_effect.request.actor != &o->view))
    return NULL;
  if (factory)
    *factory = f;
  return o;
}
int gh_om3be_em60_launch_request(const gh_actor_model *m, const gh_effect_create_call *call)
{
  const gh_om_object *o = gh_om3be_em60_registered_owner(m, NULL);
  if (!o || !call)
    return 0;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  return s->stage == 7 && gh_om3be_em60_launch_source(s->em60_shooter) && call == &s->launch_effect &&
         call->identity == call && call->active && !call->complete && call->request.bank == 0xb8 &&
         call->request.index == 4 && call->request.actor == &o->view && !call->request.mode &&
         call->request.selector == -1 && (!call->configuration_model || call->configuration_model == m) &&
         !call->configuration_nested_scale && !call->configuration_nested_flags &&
         !call->configuration_nested_group && !call->configuration_positioned &&
         !call->configuration_scale_explicit && !call->configuration_sequence_part_plus_one &&
         !call->attachment_selector;
}
gh_scene_placement_status gh_om3be_launch_em60_001bb548(gh_om3be_state *s, const gh_enemy_entry *e,
                                                        const float origin[3], const float velocity[3],
                                                        unsigned heat,
                                                        const gh_effect_create_bindings *effects)
{
  if (!s || !e || !effects || s->stage < 6 || s->stage > 9 || !gh_om3be_em60_launch_source(e) ||
      s->common.model.work != e->b.work || s->common.model.pools != e->b.pools ||
      registered_3be_model(&s->common.model, NULL) != s->common.object)
    return GH_PLACE_ARGUMENT;
  if (!s->em60_issued) {
    if (s->stage != 6)
      return GH_PLACE_ARGUMENT;
    s->em60_shooter = e;
    s->em60_resource = e->resource;
    s->em60_issued = 1;
  } else if (s->em60_shooter != e || !s->em60_resource.source.owner ||
             gh_game_objects_validate_source(s->em60_resource.source.owner, &s->em60_resource.source,
                                             s->em60_resource.bytes, s->em60_resource.file_extent))
    return GH_PLACE_ARGUMENT;
  return gh_om3be_launch_001bb548(s, &e->object.view, origin, velocity, heat, 2, effects);
}

int gh_om3be_r406_launch_source(const gh_enemy_entry*e)
{
 const gh_actor_motion*m=e?e->initialize.model.model.motion_owner:NULL;
 if(!m||!gh_actor_motion_bound_r406_ranged(m)||e->object.view.bytes[0x2f6]!=1||
    m->sequence_stage||m->sequence_pending||memcmp(e->object.view.bytes+0x41c,&m->sequence_time,4)||
    !isfinite(m->sequence_time)||!isfinite(m->sequence_window)||m->sequence_window<=0||
    m->sequence_time<0||m->sequence_time>=(float)m->motion.frames-1)return 0;
 const size_t seq=m->sequence_offset,n=m->b.resource_bytes;if(seq>n||n-seq<32)return 0;
 const uint8_t*s=m->b.resource+seq;uint16_t at,count;memcpy(&at,s+0x10,2);memcpy(&count,s+0x12,2);
 if(memcmp(s,"SEQ",4)||s[0x1b]!=1||at<32||at>n-seq||count>(n-seq-at)/8)return 0;
 const unsigned mask=gh_actor_sequence_interval_mask(s+at,count,m->sequence_time,m->sequence_window);
 return (mask&1u)&&(w(e->object.view.bytes+0x3ac)&0xffffu)==mask;
}
/* The original1BB730/1BB914 invocation exists only during this
 *real stage7 Init. The released projectile's later frame proof is separate. */
int gh_om3be_em56_init_effect_request(const gh_actor_model *model, const gh_effect_create_call *call)
{
  const gh_om_factory *factory = NULL;
  const gh_om_object *o = registered_3be_model(model, &factory);
  if (!o || !factory || !call)
    return 0;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  const gh_object_view *r = &s->r406_resource;
  const unsigned type = w(o->view.bytes + 0x610);
  if (s->stage != 7 || !s->r406_issued || !s->r406_shooter || s->shooter != &s->r406_shooter->object.view ||
      !model->work || (model->work->room != 0x406 && model->work->room != 0x806) ||
      (type != 25 && type != 26) || !gh_om3be_r406_launch_source(s->r406_shooter) || !r->source.owner ||
      r->kind != 0x256 || !r->file_extent_known ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent) ||
      call != &s->launch_effect || call->identity != call || !call->active || call->complete ||
      call->request.bank != (type == 25 ? 0xaeu : 0u) || call->request.index != (type == 25 ? 6u : 0x3cu) ||
      call->request.actor != &o->view || call->request.mode || call->request.selector != -1 ||
      call->configuration_model || call->configuration_nested_scale || call->configuration_nested_flags ||
      call->configuration_nested_group || call->configuration_positioned ||
      call->configuration_scale_explicit || call->configuration_sequence_part_plus_one ||
      call->attachment_selector)
    return 0;
  return 1;
}
gh_scene_placement_status gh_om3be_launch_r406_001bb548(gh_om3be_state*s,const gh_enemy_entry*e,
 const float origin[3],const float velocity[3],unsigned heat,unsigned type,const gh_effect_create_bindings*effects)
{
 if(!s||!e||!effects||s->stage<6||s->stage>9||!gh_om3be_r406_launch_source(e)||
    type!=(e->object.view.bytes[0x2f7]==6?24u:e->object.view.bytes[0x2f7]==7?25u:26u)||
    s->common.model.work!=e->b.work||s->common.model.pools!=e->b.pools||
    registered_3be_model(&s->common.model,NULL)!=s->common.object)return GH_PLACE_ARGUMENT;
 if(!s->r406_issued){if(s->stage!=6)return GH_PLACE_ARGUMENT;s->r406_shooter=e;s->r406_resource=e->resource;s->r406_issued=1;}
 else if(s->r406_shooter!=e||!s->r406_resource.source.owner||gh_game_objects_validate_source(s->r406_resource.source.owner,&s->r406_resource.source,s->r406_resource.bytes,s->r406_resource.file_extent))return GH_PLACE_ARGUMENT;
 return gh_om3be_launch_001bb548(s,&e->object.view,origin,velocity,heat,type,effects);
}

const gh_om_object*gh_om3be_r801_registered_owner(const gh_actor_model*m,const gh_om_factory**factory)
{
 if(factory)*factory=NULL;const gh_om_factory*f=NULL;const gh_om_object*o=registered_3be_model(m,&f);if(!o)return NULL;
 const gh_om3be_state*s=(const gh_om3be_state*)o->initialization;const uint8_t*p=o->view.bytes;
 const gh_object_view*r=&s->r801_resource;
 /* The issuing actor may have changed action. Never reread its AI or C1. */
 const unsigned kind=s->r801_issued_type;
 if ((kind != 40 && kind != 39 && kind != 31 && kind != 33 && kind != 34 && kind != 35 && kind != 36 && kind != 37 &&
      kind != 38) ||
     s->stage != 9 || m->work->room != 0x801 || w(p + 0x610) != kind ||
     (s->r801_trail_released
          ? (kind != 31 || s->r801_trail_released != 1 || s->r801_shooter || s->shooter ||
             r->source.owner || r->bytes)
          : (!s->r801_shooter || s->shooter != &s->r801_shooter->object.view || !r->source.owner ||
             r->kind != 0x26a || !r->file_extent_known ||
             gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))) ||
     w(p + 0x584) ||
     (kind == 31 ? (!s->launch_effect.complete || s->launch_effect.request.actor != &o->view ||
                    s->launch_effect.request.bank != 0xc2 || s->launch_effect.request.index != 0xd)
                 : (w(p + 0x580) || w(p + 0x588))))
   return NULL;
 if(factory)*factory=f;return o;
}
#include "game_actor_motion_r801_projectile.h"
#include "game_actor_motion_r801_a6.h"
#include "game_actor_motion_r801_a3.h"
#include "game_actor_motion_r801_aaab.h"
#include "game_actor_motion_r801_a8.h"
#include "game_actor_motion_r801_a45.h"
gh_scene_placement_status gh_om3be_launch_r801_001bb548(gh_om3be_state*s,const gh_enemy_entry*e,
 const float origin[3],const float velocity[3],unsigned heat,unsigned type,const gh_effect_create_bindings*effects)
{
  if (!s || !e || !origin || !velocity || !effects || s->stage < 6 || s->stage > 9 ||
      (type == 40                   ? !gh_r801_projectile_source(e)
       : (type == 33 || type == 34) ? !gh_r801_a8_side_source(e, type - 33)
       : type == 35                 ? !gh_r801_a4_source(e)
        : type == 36                 ? !gh_r801_a3_source(e)
       : (type == 37 || type == 38)
           ? (!gh_r801_aaab_source(e) ||
              gh_r801_aaab_row(e->initialize.model.model.motion_owner) != (type == 38 ? 0x3da4u : 0x3db0u))
           : ((type != 31 && type != 39) || !gh_r801_a6_source(e))) ||
      velocity[1] || (type != 31 && (velocity[0] || velocity[2])) || s->common.model.work != e->b.work ||
      s->common.model.pools != e->b.pools ||
      registered_3be_model(&s->common.model, NULL) != s->common.object)
    return GH_PLACE_ARGUMENT;
  if (!s->r801_issued_type) {
    if (s->stage != 6)
      return GH_PLACE_ARGUMENT;
    s->r801_shooter = e;
    s->r801_resource = e->resource;
    s->r801_issued_type = (uint8_t)type;
  } else if (s->r801_issued_type != type || s->r801_shooter != e || !s->r801_resource.source.owner ||
             gh_game_objects_validate_source(s->r801_resource.source.owner, &s->r801_resource.source,
                                             s->r801_resource.bytes, s->r801_resource.file_extent))
    return GH_PLACE_ARGUMENT;
  return gh_om3be_launch_001bb548(s, &e->object.view, origin, velocity, heat, type, effects);
}
#include "game_om_em0d25.inc"
#include "game_om_r301_em70_projectile.inc"
/* Original 26BEF0 hands the positioned object to subtype dispatch 1BB548. */
gh_scene_placement_status gh_om3be_launch_001bb548(gh_om3be_state *s,
 const gh_title_player_view *shooter,const float origin[3],const float velocity[3],
 unsigned heat,unsigned launch_type,const gh_effect_create_bindings *effects)
{
  if (!s || !s->common.object || s->stage < 6 || !origin || !velocity || (!effects && launch_type != 4) ||
      !shooter || !shooter->bytes || !heat || heat > 5 ||
      (launch_type != 0 && launch_type != 3 && launch_type != 4 &&
       !(launch_type==2&&s->em60_issued&&s->em60_shooter&&shooter==&s->em60_shooter->object.view) &&
       !(launch_type==1&&s->em50_issued==2&&s->em50_shooter&&shooter==&s->em50_shooter->object.view) &&
       !(launch_type==0x13&&s->em0d25_issued&&s->em0d25_shooter&&shooter==&s->em0d25_shooter->object.view) &&
       !(gh_om3be_r301_em70_launch_index(launch_type)&&s->em70_type==launch_type&&s->em70_shooter&&shooter==&s->em70_shooter->object.view)&&
       !(launch_type == 17 && s->r704_issued && s->r704_shooter &&
         shooter == &s->r704_shooter->object.view) &&
       !((launch_type == 40 || launch_type == 39 || launch_type == 31 || launch_type == 36 ||
          launch_type == 37 || launch_type == 38 || launch_type == 33 || launch_type == 34 || launch_type == 35) &&
         launch_type == s->r801_issued_type && s->r801_shooter &&
         shooter == &s->r801_shooter->object.view) &&
       !(s->r406_issued && launch_type >= 24 && launch_type <= 26 && s->r406_shooter &&
         shooter == &s->r406_shooter->object.view)) ||
      (launch_type == 4 && (!s->em0b_issued || !s->em0b_shooter || s->em0b_sound.other_actor != shooter)))
    return GH_PLACE_ARGUMENT;
  gh_om_object *object = s->common.object;
  uint8_t *raw = object->view.bytes;
  if (s->stage > 6 && (w(raw + 0x610) != launch_type || s->shooter != shooter))
    return GH_PLACE_ARGUMENT;
  if (s->stage == 6) {
    uint32_t frontier = 0;
    float yaw;
    if (gh_game_angle_001f8180(velocity[0], velocity[2], &yaw, GH_CAMERA_NATIVE_BINARY32_REFERENCE,
                               &frontier))
      return fail(&s->common, frontier ? frontier : 0x1f8180, GH_PLACE_UNSUPPORTED);
    memcpy(object->view.alias_f0, origin, 12);
    memcpy(raw + 0x490, origin, 12);
    memset(raw + 0x100, 0, 12);
    memcpy(raw + 0x580, velocity, 12);
    if (s->attack_created)
      memcpy(s->attack.bytes + 0x10, velocity, 12);
    if (s->contact_created)
      memcpy(s->contact.bytes + 0x10, velocity, 12);
    memcpy(raw + 0x104, &yaw, 4);
    s->shooter = shooter;
    if (gh_actor_model_update_hierarchy_00149eb8(&s->common.model, GH_STATIC_BINARY32_REFERENCE))
      return fail(&s->common, s->common.model.frontier ? s->common.model.frontier : 0x149eb8,
                  GH_PLACE_UNSUPPORTED);
    put(raw, 0x610, launch_type);
    s->stage = 7;
  }
 /* 428FF0[39,40] share 1BB96C. Both hit once and expire. */
  if (s->stage == 7 && (launch_type == 33 || launch_type == 34 || launch_type == 35 || launch_type == 36 || launch_type == 37 ||
                        launch_type == 38 || launch_type == 39 || launch_type == 40)) {
    put(raw, 0x624, 0);
    s->stage = 8;
  }
 if(s->stage==7&&launch_type>=24&&launch_type<=26){
  if(launch_type==24){put(raw,0x61c,10);put(raw,0x618,0x40400000);s->stage=8;
  } else {
    gh_effect_create_call *call = &s->launch_effect;
    if (!call->active) {
      const gh_effect_create_request request = {.bank = launch_type == 25 ? 0xae : 0,
                                                .index = launch_type == 25 ? 6 : 0x3c,
                                                .actor = &object->view,
                                                .mode = 0,
                                                .selector = -1};
      if (gh_effect_create_begin(call, &request))
        return fail(&s->common, 0x306528, GH_PLACE_UNSUPPORTED);
    }
    if (!gh_om3be_em56_init_effect_request(&s->common.model, call))
      return fail(&s->common, launch_type == 25 ? 0x1bb730 : 0x1bb914, GH_PLACE_UNSUPPORTED);
    gh_effect_create_bindings bindings = *effects;
    bindings.model = &s->common.model;
    const gh_effect_status status = gh_game_effect_create_00306528(call, &bindings);
    if (status || !call->complete)
      return fail(&s->common, call->frontier ? call->frontier : 0x306528, GH_PLACE_UNSUPPORTED);
    /*1BB730 returns directly to the shared lifetime.1BB914 additionally
    *sets150 and replaces the root velocity with the original(0,0,.3). */
    if (launch_type == 26) {
      put(raw, 0x624, 0x43160000);
      put(raw, 0x580, 0);
      put(raw, 0x584, 0);
      put(raw, 0x588, 0x3e99999a);
    }
    s->stage = 8;
  }
 }
 if(s->stage==7&&launch_type==4){
  uint32_t pc=0;
  if(!gh_om3be_em0b_sound_request(&s->common.model,&s->em0b_sound))return fail(&s->common,0x1bb7c8,GH_PLACE_UNSUPPORTED);
  if(!s->em0b_sound_consumer)return fail(&s->common,0x2cba48,GH_PLACE_UNSUPPORTED);
  const gh_actor_motion_status sound=s->em0b_sound_consumer(s->em0b_sound_context,&s->em0b_sound,&s->em0b_sound_handle,&pc);
  if(sound)return fail(&s->common,pc?pc:0x2cba48,GH_PLACE_UNSUPPORTED);
  put(raw,0x61c,10);put(raw,0x618,0x40400000);s->stage=8;
 }
 if(s->stage==7){
  gh_effect_create_call *call=&s->launch_effect;
  if(!call->active){
    const gh_effect_create_request request = {.bank = gh_om3be_r301_em70_launch_index(launch_type) ? 0xc8
                                                      : launch_type == 2                           ? 0xb8
                                                      : launch_type == 17                          ? 0xbd
                                                      : launch_type == 31                          ? 0xc2
                                                      : (launch_type == 3 || launch_type == 0x13)  ? 0x58
                                                                                                   : 0xa8,
                                              .index = gh_om3be_r301_em70_launch_index(launch_type)
                                                           ? gh_om3be_r301_em70_launch_index(launch_type)
                                                       : launch_type == 2                          ? 4
                                                       : launch_type == 17                         ? 2
                                                       : launch_type == 31                         ? 0x0d
                                                       : (launch_type == 3 || launch_type == 0x13) ? 0x40
                                                       : launch_type == 1                          ? 0x15
                                                                                                   : 0x0f,
                                              .actor = &object->view,
                                              .selector = -1};
    if (gh_effect_create_begin(call, &request))
      return fail(&s->common, 0x306528, GH_PLACE_UNSUPPORTED);
  }
  gh_effect_create_bindings bindings=*effects;
  bindings.model=&s->common.model;
  gh_effect_status status=gh_game_effect_create_00306528(call,&bindings);
  if(status||!call->complete)
   return fail(&s->common,call->frontier?call->frontier:0x306528,GH_PLACE_UNSUPPORTED);
  /*428FF0[1]=1BB610: real A8:15 first, then local speed and one
   *31D020 yaw perturbation. Retry before the completed effect draws none. */
  if (launch_type == 1) {
    if (!s->common.bindings || !s->common.bindings->init)
      return fail(&s->common, 0x31d020, GH_PLACE_ARGUMENT);
    gh_game_mt random = s->common.bindings->init->random;
    uint32_t draw = 0;
    if (gh_game_mt_next_0030f348(&random, &draw))
      return fail(&s->common, 0x31d020, GH_PLACE_UNSUPPORTED);
    const uint32_t jitter_bits = gh_frame_jitter_bits_0031d020_word(draw), limit_bits = 0x3f060a92u;
    float jitter, limit, yaw;
    memcpy(&jitter, &jitter_bits, 4);
    memcpy(&limit, &limit_bits, 4);
    memcpy(&yaw, raw + 0x104, 4);
    fenv_t saved;
    if (feholdexcept(&saved))
      return fail(&s->common, 0x1bb65c, GH_PLACE_UNSUPPORTED);
    if (fesetround(FE_TOWARDZERO)) {
      (void)fesetenv(&saved);
      return fail(&s->common, 0x1bb65c, GH_PLACE_UNSUPPORTED);
    }
    volatile float delta = jitter * limit;
    volatile float candidate = yaw + delta;
    float wrapped = 0;
    const int bad = gh_id_angle_reference_001f7d48(candidate, &wrapped);
    const int restored = fesetenv(&saved);
    if (bad || restored || !isfinite(wrapped))
      return fail(&s->common, 0x1f7d48, GH_PLACE_UNSUPPORTED);
    put(raw, 0x580, 0);
    put(raw, 0x584, 0);
    put(raw, 0x588, 0x3d4ccccd);
    memcpy(raw + 0x104, &wrapped, 4);
    s->common.bindings->init->random = random;
  }
  if(launch_type==17){put(raw,0x624,0x42700000);put(raw,0x628,0x3c54fdf4);}
  if(launch_type==31)put(raw,0x624,0x43160000); /* 1BB994 */
  s->stage=8;
 }
 if(s->stage==8){
  static const float lifetimes[]={0,150,210,270,270,360};
  memcpy(raw+0x614,&lifetimes[heat],4);
  if(s->contact_created&&gh_hitarea_object_set_excluded_actor(&s->contact,shooter))
   return fail(&s->common,0x1fcf20,GH_PLACE_UNSUPPORTED);
  s->stage=9;
 }
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om3be_launch_roulette_001bb548(gh_om3be_state *s,
 const gh_title_player_view *shooter,const float origin[3],const float velocity[3],unsigned rank)
{
 if(!s||!s->common.object||s->stage!=6||!shooter||!shooter->bytes||!origin||!velocity||rank>5)
  return GH_PLACE_ARGUMENT;
 gh_title_player_view *object=&s->common.object->view;
 uint8_t *raw=object->bytes;
 uint32_t frontier=0;
 float yaw;
 if(gh_game_angle_001f8180(velocity[0],velocity[2],&yaw,
      GH_CAMERA_NATIVE_BINARY32_REFERENCE,&frontier))
  return fail(&s->common,frontier?frontier:0x1f8180,GH_PLACE_UNSUPPORTED);
 memcpy(object->alias_f0,origin,12);
 memcpy(raw+0x490,origin,12);
 memset(raw+0x100,0,12);
 memcpy(raw+0x104,&yaw,4);
 memcpy(raw+0x580,velocity,12);
 if(s->attack_created)memcpy(s->attack.bytes+0x10,velocity,12);
 if(s->contact_created)memcpy(s->contact.bytes+0x10,velocity,12);
 if(gh_actor_model_update_hierarchy_00149eb8(&s->common.model,GH_STATIC_BINARY32_REFERENCE))
  return fail(&s->common,s->common.model.frontier?s->common.model.frontier:0x149eb8,GH_PLACE_UNSUPPORTED);
 if(s->contact_created&&gh_hitarea_object_set_excluded_actor(&s->contact,shooter))
  return fail(&s->common,0x1fcf20,GH_PLACE_UNSUPPORTED);
 static const float lifespan[]={150,150,210,270,270,360};
 memcpy(raw+0x614,lifespan+rank,4);
 put(raw,0x610,0x2c);
 put(raw,0x618,0x40400000);
 put(raw,0x61c,20);
 put(raw,0x624,0x43160000);
 s->shooter=shooter;
 s->stage=9;
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om3be_abort(gh_om3be_state *s)
{
 if(!s)return GH_PLACE_ARGUMENT;
 gh_hitarea_object *const objects[]={&s->attack,&s->contact};
 uint8_t *const present[]={&s->attack_created,&s->contact_created};
 for(unsigned i=0;i<2;i++){
  if(!*present[i])continue;
  uint32_t frontier=0;
  gh_hitarea_status status=gh_hitarea_shapes_abort_object(objects[i],&frontier);
  if(status)return projectile_hitarea_failure(s,status,frontier,0x1fd580);
  status=gh_hitarea_object_release_empty_001fe278(objects[i],&frontier);
  if(status)return projectile_hitarea_failure(s,status,frontier,0x1fe148);
  *present[i]=0;
 }
 return gh_om_initialize_abort(&s->common);
}

/* 311098 ->312468 ->3177A0 allocates exactly600 before this base ctor. */
const gh_om_object *gh_ol25_registered_owner(const gh_actor_model*m,const gh_om_factory **factory)
{
 if(factory)*factory=NULL;if(!m||m->native_identity!=m||!m->pools||!m->pools->initialized||!m->pools->objects||
  m->pools->object_slots>m->pools->object_capacity||!m->ready||!m->parts_ready||!m->work)return NULL;
 const gh_room_pools*p=m->pools;
 for(size_t i=0;i<p->object_slots;i++){
  const gh_room_object_binding*r=p->objects+i;if(r->kind!=GH_ROOM_OBJECT_OM||!r->object||!r->owner)continue;
  const gh_om_object*o=r->object;const gh_om_factory*f=r->owner;
  if(!f->bound||f->bindings.pools!=p||f->bindings.work!=m->work||o->runtime_created||!o->registered||
   o->handle!=r->handle||(o->stage!=4&&o->stage!=7)||o->source.type!=0x425||!o->source.bytes||o->source.size<64||
   !o->initialization||o->view.size!=0x600||o->view.bytes!=m->root.bytes||
   o->view.original_vtable214!=0x422240||w(o->view.bytes+0x214)!=0x422240||
   (w(o->view.bytes+0x2fc)>>16)!=0x425||o->resource.kind!=0x425||!o->resource_manager||
   !o->resource.file_extent_known||gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))continue;
  const gh_ol25_state*s=(const gh_ol25_state*)o->initialization;
  if(m!=&s->common.model||s->common.stage!=3||s->stage<2||s->stage>3||!s->effects||
   m->root.size!=0x600||m->root.original_vtable214!=0x422240||s->resource.bytes!=o->resource.bytes||
   s->resource.file_extent!=o->resource.file_extent||
   gh_game_objects_validate_source(o->resource_manager,&s->resource.source,s->resource.bytes,s->resource.file_extent))continue;
  if(factory)*factory=f;return o;
 }return NULL;
}
int gh_ol25_init_effect_request(const gh_actor_model*m,const gh_effect_create_call*c)
{
 const gh_om_object*o=gh_ol25_registered_owner(m,NULL);if(!o||!c)return 0;
 const gh_ol25_state*s=(const gh_ol25_state*)o->initialization;
 return s->stage==2&&s->bank_registered&&c==&s->effect&&c->active&&c->request.actor==&o->view&&
  c->request.bank==0x27d&&c->request.index==1&&c->request.mode==-1&&c->request.selector==-1&&
  !c->configuration_model&&!c->attachment_selector;
}

gh_scene_placement_status gh_ol25_construct_0017ec08(void *data,size_t n,gh_title_player_view *out)
{
 if(!data||!out)return GH_PLACE_ARGUMENT;if(n<0x600)return GH_PLACE_BOUNDS;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,n,out);if(e)return e;
 put(data,0x214,0x422240);out->original_vtable214=0x422240;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol25_initialize_0017ec98(gh_ol25_state*s,gh_om_object*o,const gh_om_initializer_bindings*b,int*out)
{
 if(!s||!o||!b||!out||o->runtime_created||o->source.type!=0x425||o->view.size!=0x600||
    o->view.original_vtable214!=0x422240||w(o->view.bytes+0x214)!=0x422240||
    !o->registered||!o->source.bytes||o->source.size<64||o->resource.kind!=0x425||
    !o->resource_manager||!o->resource.file_extent_known||
    gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))return GH_PLACE_ARGUMENT;
 if(s->stage&&(o->resource.bytes!=s->resource.bytes||o->resource.file_extent!=s->resource.file_extent||
    gh_game_objects_validate_source(o->resource_manager,&s->resource.source,s->resource.bytes,s->resource.file_extent)))
  return fail(&s->common,0x305758,GH_PLACE_UNSUPPORTED);
 *out=0;int inherited=0;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&inherited);
 if(e)return e;if(!inherited)return fail(&s->common,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 if(!s->stage){
  const gh_object_view*r=&o->resource;gh_bundle bundle;gh_bundle_entry eff;
  if(!r->file_extent_known||r->file_extent<16||gh_bundle_open(r->bytes,r->file_extent,&bundle)||
     gh_bundle_find(&bundle,"EFF",0,&eff)||w(r->bytes+12)!=eff.offset)
   return fail(&s->common,0x305758,GH_PLACE_BOUNDS);
  s->effect_data=(gh_effect_view){eff.bytes,eff.size};s->resource=o->resource;s->stage=1;
 }
 if(s->stage==1){
  if(!b->init||!b->effects||!b->effects->storage.effects||b->effects->work!=b->work||b->effects->random!=&b->init->random||
     (b->effects->model&&b->effects->model!=&s->common.model))return fail(&s->common,0x305758,GH_PLACE_UNSUPPORTED);
  s->effects=b->effects->storage.effects;
  gh_effect_status fx=gh_game_effects_register_27d_00305758(s->effects,s->effect_data);
  if(fx)return fail(&s->common,s->effects->frontier?s->effects->frontier:0x305758,GH_PLACE_UNSUPPORTED);
  s->bank_registered=1;s->stage=2;
 }
 if(s->stage==2){
  if(!b->init||!b->effects||b->effects->storage.effects!=s->effects||b->effects->work!=b->work||b->effects->random!=&b->init->random||
     (b->effects->model&&b->effects->model!=&s->common.model))return fail(&s->common,0x306528,GH_PLACE_UNSUPPORTED);
  if(!s->effect.active){const gh_effect_create_request request={.bank=0x27d,.index=1,.actor=&o->view,.mode=-1,.selector=-1};
   if(gh_effect_create_begin(&s->effect,&request))return fail(&s->common,0x306528,GH_PLACE_UNSUPPORTED);}
  gh_effect_create_bindings fx=*b->effects;fx.model=&s->common.model;
  gh_effect_status status=gh_game_effect_create_00306528(&s->effect,&fx);
  if(status)return fail(&s->common,s->effect.frontier?s->effect.frontier:0x306528,GH_PLACE_UNSUPPORTED);
  if(!s->effect.complete)return fail(&s->common,0x306528,GH_PLACE_UNSUPPORTED);
  s->stage=3;
 }
 s->common.frontier=0;*out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol25_release_effect_0017ec40(gh_ol25_state*s)
{
 if(!s)return GH_PLACE_ARGUMENT;if(!s->bank_registered)return GH_PLACE_OK;
 gh_effect_status e=gh_game_effects_release_27d_00305778(s->effects,s->effect_data);
 if(e)return fail(&s->common,s->effects->frontier?s->effects->frontier:0x305778,GH_PLACE_UNSUPPORTED);
 s->bank_registered=0;return GH_PLACE_OK;
}
gh_scene_placement_status gh_ol25_abort(gh_ol25_state*s)
{
 if(!s)return GH_PLACE_ARGUMENT;gh_scene_placement_status e=gh_ol25_release_effect_0017ec40(s);if(e)return e;
 int live=0;if(s->effects&&s->common.object&&(gh_effect_create_actor_has_live_refs(s->effects,&s->common.object->view,&live)||live))return fail(&s->common,0x306200,GH_PLACE_BUSY);
 return gh_om_initialize_abort(&s->common);
}

gh_scene_placement_status gh_om3bb_construct_001b8108(void *data,size_t bytes,
 gh_title_player_view *view)
{
 if(!data||!view||bytes!=0x610)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(data,bytes,view);
 if(status)return status;
 put(data,0x214,0x428b58);view->original_vtable214=0x428b58;
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om3bb_initialize_001b81a8(gh_om3bb_state *s,
 gh_om_object *o,const gh_om_initializer_bindings *b,int *result)
{
 if(!s||!o||!b||!result||!b->work||b->work->room!=0x204||!b->init||
    !o->runtime_created||o->runtime_kind!=0x3bb||o->source.bytes||o->view.size!=0x610||
    o->view.original_vtable214!=0x428b58||w(o->view.bytes+0x214)!=0x428b58||
    o->resource.kind!=0x3bb)return GH_PLACE_ARGUMENT;
 *result=0;int common=0;
 gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(&s->common,o,b,&common);
 if(status)return status;
 if(!common)return fail(&s->common,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 uint8_t *actor=o->view.bytes;
 if(s->common.stage==3){
  put(actor,0x250,w(actor+0x250)|0x10000u);actor[0x600]=actor[0x601]=0;
  /*294898 stores in the first free of the original two slots. */
  for(unsigned i=0;i<2;i++)if(!b->init->enemy_rate_receivers[i]){
   b->init->enemy_rate_receivers[i]=&o->view;s->registered_rate=1;break;
  }
  s->common.stage=4;
 }
 if(s->common.stage==4){
  static const uint8_t name[8]={'S','p','a','r','k','D',0,0}; /* ELF428AF0 */
  gh_player_mesh_reference node;int present=0;
  if(gh_actor_model_find_mesh_0014b730(&s->common.model,name,sizeof(name),&node,&present))
   return fail(&s->common,0x14b730,GH_PLACE_UNSUPPORTED);
  if(present&&gh_actor_model_node_or_flags(&s->common.model,(unsigned)node.mesh_index,0x380,1))
   return fail(&s->common,0x14b730,GH_PLACE_UNSUPPORTED);
  put(actor,0x608,0);s->common.stage=5;
 }
 *result=1;return GH_PLACE_OK;
}

gh_scene_placement_status gh_om3bb_abort(gh_om3bb_state *s)
{
 if(!s)return GH_PLACE_ARGUMENT;
 const gh_om_initializer_bindings *b=s->common.bindings;
 const gh_title_player_view *actor=s->common.object?&s->common.object->view:NULL;
 gh_scene_placement_status status=gh_om_initialize_abort(&s->common);
 if(status)return status;
 if(b&&b->init&&actor)for(unsigned i=0;i<2;i++)
  if(b->init->enemy_rate_receivers[i]==actor)b->init->enemy_rate_receivers[i]=NULL;
 memset(s,0,sizeof(*s));return GH_PLACE_OK;
}

gh_scene_placement_status gh_om3bd_construct_001b87a8(void *data,size_t bytes,
 gh_title_player_view *view)
{
 if(!data||!view||bytes!=0x640)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(data,bytes,view);
 if(status)return status;
 put(data,0x214,0x428c20);
 view->original_vtable214=0x428c20;
 ((uint8_t *)data)[0x630]=0;
 put(data,0x620,0);
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om3bd_initialize_001b8868(gh_om_init_state *s,
 gh_om_object *o,const gh_om_initializer_bindings *b,int *result)
{
 if(!s||!o||!b||!result||!b->work||b->work->room!=0x200||!b->shapes||
    !b->shapes->math||!b->init||o->runtime_kind!=0x3bd||o->view.size!=0x640||
    o->view.original_vtable214!=0x428c20)return GH_PLACE_ARGUMENT;
 int common=0;
 *result=0;
 gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(s,o,b,&common);
 if(status)return status;
 if(!common)return fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);

 uint32_t frontier=0;
 int present,index;
 uint8_t *actor=o->view.bytes;
 if(s->stage==3){
  if(gh_hitarea_object_create_001fe0e8(b->init,&o->view,3,&s->catapult_attack,&present,&frontier))
   return fail(s,frontier?frontier:0x1fe0e8,GH_PLACE_UNSUPPORTED);
  s->catapult_attack_created=(uint8_t)present;
  s->stage=4;
 }
 if(s->stage==4){
  if(s->catapult_attack_created){
   const uint32_t offset[3]={0};
   if(gh_hitarea_add_sphere_001fdaf0(&s->catapult_attack,b->shapes,
       (const uint8_t *)b->shapes->math->identity,offset,0x40200000,&index,&frontier))
    return fail(s,frontier?frontier:0x1fdaf0,GH_PLACE_UNSUPPORTED);
  }
  s->stage=5;
 }
 if(s->stage==5){
  if(s->catapult_attack_created){
   uint8_t *attack=s->catapult_attack.bytes;
   item_put_half(attack+0x46,0x52);
   put(attack,0x4c,0x14);
   if(gh_hitarea_object_set_active_001fd668(&s->catapult_attack,0,&frontier))
    return fail(s,frontier?frontier:0x1fd668,GH_PLACE_UNSUPPORTED);
   put(attack,0,w(attack)|1u);
  }
  if(gh_hitarea_object_create_001fe218(b->init,&o->view,1,&s->hitarea,&present,&frontier))
   return fail(s,frontier?frontier:0x1fe218,GH_PLACE_UNSUPPORTED);
  s->hitarea_created=(uint8_t)present;
  s->stage=6;
 }
 if(s->stage==6){
  const uint32_t offset[3]={0,0,0x40400000u};
  if(s->hitarea_created&&gh_hitarea_add_sphere_001fdaf0(&s->hitarea,b->shapes,
      actor+0x80,offset,0x3fc00000,&index,&frontier))
   return fail(s,frontier?frontier:0x1fdaf0,GH_PLACE_UNSUPPORTED);
  s->stage=7;
 }
 if(s->stage==7){
  if(s->hitarea_created&&gh_hitarea_object_set_active_001fd668(&s->hitarea,0,&frontier))
   return fail(s,frontier?frontier:0x1fd668,GH_PLACE_UNSUPPORTED);
  put(actor,0x5b8,w(actor+0x5b8)&~1u);
  s->stage=8;
 }
 *result=1;
 return GH_PLACE_OK;
}

/* Actual3159E0 allocates and zeroes7A0, then invokes1A42E8. */
gh_scene_placement_status gh_om34f_construct_001a42e8(void *memory,size_t bytes,gh_title_player_view *view)
{
 if(!memory||!view)return GH_PLACE_ARGUMENT;if(bytes<0x7a0)return GH_PLACE_BOUNDS;
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(memory,bytes,view);if(status)return status;
 uint8_t *p=memory;put(p,0x214,0x427230);view->original_vtable214=0x427230;
 for(unsigned off=0x650;off<=0x720;off+=16){memset(p+off,0,12);put(p,off+12,0x3f800000);}
 for(unsigned off=0x770;off<=0x780;off+=16){memset(p+off,0,12);put(p,off+12,0x3f800000);}
 memset(p+0x600,0,3);const unsigned fields[]={0x604,0x608,0x630,0x634,0x638,0x63c,0x730,0x734,0x738,0x73c,0x790};
 for(unsigned i=0;i<sizeof(fields)/sizeof(*fields);i++)put(p,fields[i],0);
 memset(p+0x60c,0,32);return GH_PLACE_OK;
}
gh_scene_placement_status gh_om34f_initialize_001a4430(gh_om_init_state *s,gh_om_object *o,
 const gh_om_initializer_bindings *b,int *out)
{
 if(!s||!o||!b||!out||o->runtime_created||o->source.type!=0x34f||o->view.size!=0x7a0)return GH_PLACE_ARGUMENT;
 int original=0;*out=0;gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(s,o,b,&original);
 if(status||!original)return status?status:fail(s,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 uint8_t *p=o->view.bytes;uint32_t pc=0;
 if(s->stage==3){
  if(!b->init)return fail(s,0x1fe218,GH_PLACE_UNSUPPORTED);int present=0;
  gh_hitarea_status hit=gh_hitarea_object_create_001fe218(b->init,&o->view,1,&s->hitarea,&present,&pc);
  if(hit)return fail(s,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);s->hitarea_created=(uint8_t)present;put(p,0x764,0);s->stage=4;
 }
 if(s->stage==4){
  const uint32_t offset[]={0,0,0x3f333333u};
  if(s->hitarea_created){if(!b->shapes)return fail(s,0x1fdaf0,GH_PLACE_UNSUPPORTED);int index;
   if(gh_hitarea_add_sphere_001fdaf0(&s->hitarea,b->shapes,p+0x80,offset,0x3f000000u,&index,&pc))return fail(s,pc?pc:0x1fdaf0,GH_PLACE_UNSUPPORTED);}
  const uint16_t hp=9999;memcpy(p+0x548,&hp,2);memcpy(p+0x54a,&hp,2);memcpy(p+0x770,offset,12);s->stage=5;
 }
 if(s->stage==5){
  /* 1A4FE0 retains both authored limits and writes selected part0 pitch. */
  put(p,0x794,0x3f860a92u);put(p,0x798,0xbf860a92u);
  if(s->model.part_count){const gh_actor_part *part;if(gh_actor_model_part_at(&s->model,0,&part))return fail(s,0x14bfe0,GH_PLACE_BOUNDS);
   put(part->bytes,0x100,p[0x761]==1?0x3f860a92u:0xbf860a92u);put(part->bytes,0x104,0);put(part->bytes,0x108,0);}
  put(p,0x5b8,w(p+0x5b8)|8u);p[0x762]=0;p[0x760]=0;
  /* 1A4E88 is a no-op on original constructor761==0. */
  if(p[0x761])return fail(s,0x1a4e88,GH_PLACE_UNSUPPORTED);
  p[0x763]=1;s->stage=6;
 }
 s->frontier=0;*out=1;return GH_PLACE_OK;
}

/* Actual315F20 zeroes630 bytes before1ADB88; Init44 targets1ADBE8. */
gh_scene_placement_status gh_om35c_construct_001adb88(void *memory,size_t bytes,gh_title_player_view *view)
{
 if(!memory||!view)return GH_PLACE_ARGUMENT;if(bytes<0x630)return GH_PLACE_BOUNDS;
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(memory,bytes,view);
 if(status)return status;put(memory,0x214,0x427f48);put(memory,0x620,0);
 view->original_vtable214=0x427f48;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om35c_initialize_001adbe8(gh_om35c_state *s,gh_om_object *o,
 const gh_om_initializer_bindings *b,int *out)
{
 if(!s||!o||!b||!out||!o->runtime_created||o->runtime_kind!=0x35c||
    o->view.size!=0x630||o->view.original_vtable214!=0x427f48)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(&s->common,o,b,out);
 if(status||!*out)return status;
 if(s->common.stage==3){uint8_t *p=o->view.bytes;put(p,0x250,w(p+0x250)|0x10000u);
  put(p,0x600,0);put(p,0x5b8,w(p+0x5b8)&~0x40u);s->common.stage=4;}
 return GH_PLACE_OK;
}

/* Original310B68->312198->3163F0, not the unrelated371 creator3161C0. */
gh_scene_placement_status gh_om3b5_construct_001b56d8(void *data,size_t bytes,gh_title_player_view *view)
{
 if(!data||!view||bytes!=0x860)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,bytes,view);if(e)return e;
 uint8_t *p=data;put(p,0x214,0x428840);view->original_vtable214=0x428840;
 for(unsigned i=0;i<6;i++){for(unsigned j=0;j<5;j++){memset(p+0x610+i*0x60+j*16,0,12);put(p,0x61c+i*0x60+j*16,0x3f800000);}p[0x664+i*0x60]=0;}
 put(p,0x600,0);put(p,0x604,0);put(p,0x608,0);return GH_PLACE_OK;
}
gh_scene_placement_status gh_om3b6_construct_001b6710(void *data,size_t bytes,gh_title_player_view *view)
{
 if(!data||!view||bytes!=0x630)return GH_PLACE_ARGUMENT;
 gh_scene_placement_status e=gh_om_base_construct_001b6e90(data,bytes,view);if(e)return e;
 uint8_t *p=data;put(p,0x214,0x428928);view->original_vtable214=0x428928;
 for(unsigned i=0;i<2;i++){memset(p+0x600+i*16,0,12);put(p,0x60c+i*16,0x3f800000);}
 put(p,0x620,0);put(p,0x624,0);return GH_PLACE_OK;
}
static void capture_b5(gh_om3b5_state *s,const gh_om_object *o)
{s->resource_source=o->resource.source;s->resource_identity=o->resource.bytes;s->resource_extent=o->resource.file_extent;}
gh_scene_placement_status gh_om3b6_initialize_001b67d0(gh_om3b5_state *s,gh_om_object *o,const gh_om_initializer_bindings *b,int *out)
{
 if(!s||!o||!b||!out||!o->runtime_created||o->runtime_kind!=0x3b6||o->source.bytes||o->view.size!=0x630||!b->init||!b->shapes)return GH_PLACE_ARGUMENT;
 int ready;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&ready);if(e||!ready)return e?e:GH_PLACE_UNSUPPORTED;*out=0;
 gh_om_init_state *c=&s->common;uint32_t pc=0;int present,index;
 if(!s->stage){capture_b5(s,o);if(gh_hitarea_object_create_001fe0e8(b->init,&o->view,2,&c->catapult_attack,&present,&pc))return fail(c,pc?pc:0x1fe0e8,GH_PLACE_UNSUPPORTED);c->catapult_attack_created=(uint8_t)(present&&!c->catapult_attack.fallback);s->stage=1;}
 while(s->stage<=3){static const uint32_t z[]={0x3f000000,0,0xbf000000};const uint32_t v[]={0,0,z[s->stage-1]};
  if(c->catapult_attack_created&&gh_hitarea_add_sphere_001fdaf0(&c->catapult_attack,b->shapes,o->view.bytes+0x80,v,0x3e800000,&index,&pc))return fail(c,pc?pc:0x1fdaf0,GH_PLACE_UNSUPPORTED);s->stage++;}
 if(s->stage==4){if(c->catapult_attack_created){uint8_t *a=c->catapult_attack.bytes;
  if(gh_hitarea_object_set_active_001fd668(&c->catapult_attack,0,&pc))return fail(c,pc?pc:0x1fd668,GH_PLACE_UNSUPPORTED);
  put(a,0,w(a)|1u);item_put_half(a+0x46,0x41);put(a,0x4c,20);item_put_half(a+0x44,0xf0);put(a,0x40,0);put(a,0x10,0);put(a,0x14,0);put(a,0x18,0x3f800000);}
  put(o->view.bytes,0x5b8,w(o->view.bytes+0x5b8)&~1u);s->stage=8;}
 *out=1;return GH_PLACE_OK;
}
gh_scene_placement_status gh_om3b5_initialize_001b57e8(gh_om3b5_state *s,gh_om_object *o,const gh_om_initializer_bindings *b,gh_om_factory *factory,int *out)
{
 if(!s||!o||!b||!factory||!out||o->runtime_created||o->source.type!=0x3b5||o->view.size!=0x860||!b->init||!b->shapes)return GH_PLACE_ARGUMENT;
 int ready;gh_scene_placement_status e=gh_om_common_initialize_001b6fb8(&s->common,o,b,&ready);if(e||!ready)return e?e:GH_PLACE_UNSUPPORTED;*out=0;
 gh_om_init_state *c=&s->common;uint32_t pc=0;int present,index;
 if(!s->stage){capture_b5(s,o);s->stage=1;}
 while(s->stage<=2){unsigned i=s->stage-1;e=gh_om_factory_create_0030fa98(factory,s->create+i,0x3b6,0xffff,s->children+i);
  if(e)return fail(c,factory->frontier?factory->frontier:0x30fa98,e);s->child_handle[i]=s->children[i]?s->children[i]->handle:0;s->stage++;}
 while(s->stage<=4){unsigned i=s->stage-3;gh_om_object *child=s->children[i];
  if(child){void *live=NULL;if(gh_room_object_lookup(factory->bindings.pools,s->child_handle[i],GH_ROOM_OBJECT_OM,factory,&live)||live!=child)return fail(c,0x30fa98,GH_PLACE_ARGUMENT);
   if(!child->initialization){child->initialization=calloc(1,sizeof(gh_om3b5_state));if(!child->initialization)return fail(c,0x149738,GH_PLACE_MEMORY);}
   int child_ready;e=gh_om3b6_initialize_001b67d0((gh_om3b5_state*)child->initialization,child,b,&child_ready);if(e||!child_ready)return fail(c,child->initialization->frontier?child->initialization->frontier:0x1b67d0,e?e:GH_PLACE_UNSUPPORTED);
   put(child->view.bytes,0x62c,w(child->view.bytes+0x62c)&0x7fffffffu);}
  s->stage++;}
 if(s->stage==5){if(gh_hitarea_object_create_001fe218(b->init,&o->view,2,&c->hitarea,&present,&pc))return fail(c,pc?pc:0x1fe218,GH_PLACE_UNSUPPORTED);c->hitarea_created=(uint8_t)present;s->stage=6;}
 if(s->stage==6){const uint32_t zero[]={0,0,0},size[]={0x3f800000,0x40000000,0x3f800000};
  if(c->hitarea_created&&gh_hitarea_add_box_001fd9d8(&c->hitarea,b->shapes,o->view.bytes+0x80,zero,zero,size,&index,&pc))return fail(c,pc?pc:0x1fd9d8,GH_PLACE_UNSUPPORTED);s->stage=7;}
 if(s->stage==7){uint8_t *p=o->view.bytes;if(c->hitarea_created&&gh_hitarea_object_set_active_001fd668(&c->hitarea,1,&pc))return fail(c,pc?pc:0x1fd668,GH_PLACE_UNSUPPORTED);
  item_put_half(p+0x548,10);item_put_half(p+0x54a,10);
  for(unsigned i=0;i<c->model.script.mesh_count;i++){const gh_actor_node_packets *packet;if(gh_actor_model_packet_at(&c->model,i,&packet))return fail(c,0x14b6f8,GH_PLACE_BOUNDS);
   if(packet->node[0x40c]==0)put(packet->node,0x380,w(packet->node+0x380)&~1u);else if(packet->node[0x40c]==0x40)put(packet->node,0x380,w(packet->node+0x380)|1u);}
  for(unsigned i=1;i<c->model.part_count&&i<6;i++){const gh_actor_part *part;if(gh_actor_model_part_at(&c->model,i,&part))return fail(c,0x14bfe0,GH_PLACE_BOUNDS);put(part->bytes,0x154,w(part->bytes+0x154)|0x18u);}
  put(p,0x5b8,(w(p+0x5b8)&~1u)|0x80u);s->stage=8;}
 c->frontier=0;*out=1;return GH_PLACE_OK;
}

#include "game_om3b3_initialize.inc"

gh_scene_placement_status gh_om_initialize_abort(gh_om_init_state*s){if(!s)return GH_PLACE_ARGUMENT;
 if(s->catapult_attack_created){
  uint32_t frontier=0;
  if(gh_hitarea_shapes_abort_object(&s->catapult_attack,&frontier)||
     gh_hitarea_object_release_empty_001fe278(&s->catapult_attack,&frontier))
   return fail(s,frontier?frontier:0x1fe278,GH_PLACE_UNSUPPORTED);
  s->catapult_attack_created=0;
 }
 gh_scene_placement_status ge=gh_om_door_geometry_abort(&s->geometry_state);if(ge)return ge;if(s->hitarea_created){uint32_t frontier=0;gh_hitarea_status he=gh_hitarea_shapes_abort_object(&s->hitarea,&frontier);if(he)return fail(s,frontier?frontier:0x1fd580,GH_PLACE_UNSUPPORTED);he=gh_hitarea_object_release_empty_001fe278(&s->hitarea,&frontier);if(he)return fail(s,frontier?frontier:0x1fe278,GH_PLACE_UNSUPPORTED);s->hitarea_created=0;}gh_actor_model_status e=gh_actor_model_release(&s->model);if(e)return GH_PLACE_BUSY;memset(s,0,sizeof(*s));return GH_PLACE_OK;}

/* 3160E0 allocates the 680-byte cOmThrow before 1B0CE8. */
gh_scene_placement_status gh_om364_construct_001b0ce8(void *memory,size_t size,gh_title_player_view *out)
{
 if(!memory||!out)return GH_PLACE_ARGUMENT;
 if(size!=0x680)return GH_PLACE_BOUNDS;
 gh_scene_placement_status status=gh_om_base_construct_001b6e90(memory,size,out);
 if(status)return status;
 uint8_t *p=memory;
 out->original_vtable214=0x4282f0;
 put(p,0x214,out->original_vtable214);
 static const unsigned offsets[]={0x610,0x620,0x640,0x650};
 for(unsigned i=0;i<sizeof(offsets)/sizeof(*offsets);++i){
  memset(p+offsets[i],0,12);
  put(p,offsets[i]+12,0x3f800000);
 }
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om364_initialize_001b0de8(gh_om364_state *s,gh_om_object *o,
 const gh_om_initializer_bindings *b)
{
 if(!s||!o||!b||!b->init||!b->shapes||!o->runtime_created||o->runtime_kind!=0x364||
    !o->view.bytes||o->view.size!=0x680||o->view.original_vtable214!=0x4282f0)
  return GH_PLACE_ARGUMENT;
 int original=0;
 gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(&s->common,o,b,&original);
 if(status)return status;
 if(!original)return fail(&s->common,0x1b6fb8,GH_PLACE_UNSUPPORTED);
 uint8_t *p=o->view.bytes;
 const gh_actor_part *part;
 if(gh_actor_model_part_at(&s->common.model,0,&part))
  return fail(&s->common,0x1fdaf0,GH_PLACE_BOUNDS);
 if(!s->setup_stage){
  put(p,0x600,0);
  put(p,0x604,0);
  put(p,0x630,0x43160000);
  s->setup_stage=1;
 }
 const uint32_t offset[3]={0,0,0};
 uint32_t pc=0;
 for(unsigned i=0;i<2;++i){
  if(s->setup_stage>3*i+3)continue;
  if(s->setup_stage==3*i+1){
   const gh_hitarea_status hit=gh_hitarea_object_create_001fe0e8(b->init,&o->view,i,
       &s->areas[i],&original,&pc);
   if(hit||!original)return fail(&s->common,pc?pc:0x1fe0e8,
       hit==GH_HITAREA_MEMORY?GH_PLACE_MEMORY:GH_PLACE_UNSUPPORTED);
   s->areas_created[i]=1;
   ++s->setup_stage;
  }
  if(s->setup_stage==3*i+2){
   const gh_hitarea_status hit=gh_hitarea_add_sphere_001fdaf0(&s->areas[i],b->shapes,
       part->bytes+0x80,offset,0x40400000,&s->sphere_indices[i],&pc);
   if(hit)return fail(&s->common,pc?pc:0x1fdaf0,
       hit==GH_HITAREA_MEMORY?GH_PLACE_MEMORY:GH_PLACE_UNSUPPORTED);
   ++s->setup_stage;
  }
  if(s->setup_stage==3*i+3){
   if(gh_hitarea_object_set_active_001fd668(&s->areas[i],0,&pc))
    return fail(&s->common,pc?pc:0x1fd668,GH_PLACE_UNSUPPORTED);
   ++s->setup_stage;
  }
 }
 if(s->setup_stage==7){
  memset(p+0x650,0,12);
  put(p,0x668,0);
  p[0x667]=0;
  put(p,0x5b8,(w(p+0x5b8)&~0x40u)|8u);
  ++s->setup_stage;
 }
 return GH_PLACE_OK;
}

gh_scene_placement_status gh_om364_abort(gh_om364_state *s)
{
 if(!s)return GH_PLACE_ARGUMENT;
 uint32_t pc=0;
 for(unsigned i=0;i<2;++i){
  if(!s->areas_created[i])continue;
  if(gh_hitarea_shapes_abort_object(&s->areas[i],&pc)||
     gh_hitarea_object_release_empty_001fe278(&s->areas[i],&pc))
   return fail(&s->common,pc?pc:0x1fe278,GH_PLACE_UNSUPPORTED);
  s->areas_created[i]=0;
 }
 return gh_om_initialize_abort(&s->common);
}

#include "game_om_card_initialize.inc"

#include "game_camera_envelope.h"
#include "game_om309.h"
#include "game_om_frame.h"
#include "game_om300_retire.h"
#include "game_object_live_trans.h"
#include "game_om307.h"
#include "game_om322.h"
#include "game_om323.h"
#include "game_om346.h"
#include "game_om35d.h"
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
static void put(uint8_t*p,uint32_t n){memcpy(p,&n,4);}
static uint32_t move_entry(unsigned kind){switch(kind){case 0x322:return 0x1965f8;case 0x323:return 0x197c20;case 0x346:return 0x1a13e8;default:return 0;}}
static uint32_t next_entry(unsigned kind){switch(kind){case 0x322:return 0x1969d8;case 0x323:return 0x198000;case 0x346:return 0x1a17c8;default:return 0;}}
#include "r100_om323_break_fixture.inc"
static void fragment_frames(gh_om_factory*f,gh_boot_work*work,gh_game_init_state*init,const gh_title_player_view*player){
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;float eye[3]={0,0,0},pp[3]={8,0,0};memcpy(camera.fields+0x210,eye,12);memcpy(player->alias_f0,pp,12);gh_object_opacity_environment env={init,&camera,player,1};unsigned visited=0;
 for(size_t i=0;i<f->count;i++){gh_om_object*o=f->objects+i;if(!move_entry(o->source.type))continue;visited++;uint32_t entry=move_entry(o->source.type);gh_object_move_request q={.handle=o->handle,.original_entry=entry,.actor=o->view};gh_om_frame_state state={0};uint8_t*p=o->view.bytes;uint32_t next_state=next_entry(o->source.type);uint32_t frontier;int rounding=fegetround(),flags=fetestexcept(FE_ALL_EXCEPT);
  C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&state.complete&&!state.opacity_complete);C(!gh_om_frame_next_call(&state));
  C(!gh_om_frame_bind_environment(&state,&env)&&!gh_om_frame_bind_environment(&state,&env));
  gh_object_step_status e=gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier);if(e)fprintf(stderr,"fragment%zu kind%X status%d frontier%08X phase%u\n",i,o->source.type,e,frontier,state.phase);C(!e&&state.complete&&!state.opacity_complete&&!frontier&&fegetround()==rounding&&fetestexcept(FE_ALL_EXCEPT)==flags);C(!memcmp(p+0x490,o->view.alias_f0,12)&&!memcmp(p+0x5d0,p+0x100,12));
  C(!gh_om_frame_next_call(&state));p[0x2f4]=2;C(gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==next_state&&state.phase==2);C(gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==next_state);p[0x2f4]=0;C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  gh_om_init_state*c=o->source.type==0x322?&((gh_om322_state*)o->initialization)->common:o->source.type==0x323?&((gh_om323_state*)o->initialization)->common:&((gh_om346_state*)o->initialization)->common;gh_actor_model*out=NULL;C(!gh_om_frame_model_at(&state,&out)&&out==&c->model&&out->root.bytes==p);gh_actor_model marker={0};gh_om_frame_state foreign=state;foreign.handle^=0x80000000u;out=&marker;C(gh_om_frame_model_at(&foreign,&out)==GH_OBJSTEP_ARGUMENT&&out==&marker);gh_actor_model*identity=c->model.native_identity;c->model.native_identity=NULL;C(gh_om_frame_model_at(&state,&out)==GH_OBJSTEP_UNSUPPORTED&&out==&marker);c->model.native_identity=identity;
  /* Original PMF state 1 counts down without entering the state-0 damage handler. */
  const size_t timer_offset=o->source.type==0x346?0xd94:0x9d4;
  C(o->view.size>=timer_offset+2 && c->hitarea_created);
  uint32_t previous_hit=w(c->hitarea.bytes+0x60);
  put(c->hitarea.bytes+0x60,previous_hit|1);
  p[0x2f4]=1;p[0x2f5]=0;
  for(unsigned tick=0;tick<15;tick++){
   uint16_t remaining;
   C(!gh_om_frame_next_call(&state));
   C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&state.complete&&!frontier&&!state.hit_index);
   memcpy(&remaining,p+timer_offset,sizeof(remaining));
   C(remaining==14-tick&&p[0x2f4]==(tick<14?1:0));
   C(w(c->hitarea.bytes+0x60)==(previous_hit|1));
   C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier));
   uint16_t repeated;memcpy(&repeated,p+timer_offset,sizeof(repeated));C(repeated==remaining);
  }
  put(c->hitarea.bytes+0x60,previous_hit);
  if(c->hitarea_created){C(!gh_om_frame_next_call(&state));uint32_t old=w(c->hitarea.bytes+0x60);put(c->hitarea.bytes+0x60,old|1);C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&state.complete&&state.hit_index>=1&&w(p+0x54c)==0x40400000);C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier));put(c->hitarea.bytes+0x60,old);C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier));p[0x2f4]=0;
}
  if(o->source.type==0x346){gh_om346_state*d=(gh_om346_state*)o->initialization;C(!gh_om_frame_next_call(&state));uint32_t second=w(d->box_b2.bytes+0x60);put(d->box_b2.bytes+0x60,second|1);C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&state.complete&&state.hit_index>=1&&w(p+0x54c)==0x40400000);put(d->box_b2.bytes+0x60,second);C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier));p[0x2f4]=0;}


  C(!gh_om_frame_next_call(&state));uint8_t*segment=p+0x610;uint8_t inactive=segment[0x54];C(inactive==0);segment[0x54]=1;C(gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x292f50&&state.phase==4);uint8_t before[0xda0];memcpy(before,p,o->view.size);C(gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x292f50&&!memcmp(before,p,o->view.size));segment[0x54]=2;C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&state.complete);C(!gh_om_frame_next_call(&state));segment[0x54]=255;C(!gh_om_frame_move(&state,f,&q,work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&state.complete);segment[0x54]=inactive;
 }
 C(visited==3);init->active_camera=NULL;
}
int main(int argc, char **argv)
{
  C(argc == 2);
  gh_disc *d;
  C(!gh_disc_open(argv[1], &d));
  size_t en = (size_t)gh_disc_boot_elf_size(d);
  uint8_t *elf = malloc(en);
  C(elf && !gh_disc_read_boot_elf(d, 0, elf, en));
  size_t rn, fn, f3n, f4n, f5n, f7n, fan, fen, f10n, f20n, f22n, f23n, f24n, f3fn, f46n, f54n, f5dn, f9n;
  uint8_t *raw = load(d, "st1/r100.dat", &rn), *file = load(d, "om/om00.dat", &fn);
  uint8_t *file3 = load(d, "om/om03.dat", &f3n);
  uint8_t *file4 = load(d, "om/om04.dat", &f4n);
  uint8_t *file5 = load(d, "om/om05.dat", &f5n);
  uint8_t *file7 = load(d, "om/om07.dat", &f7n);
  uint8_t *filea = load(d, "om/om0a.dat", &fan);
  uint8_t *filee = load(d, "om/om0e.dat", &fen);
  uint8_t *file10 = load(d, "om/om10.dat", &f10n);
  uint8_t *file20 = load(d, "om/om20.dat", &f20n);
  uint8_t *file22 = load(d, "om/om22.dat", &f22n);
  uint8_t *file23 = load(d, "om/om23.dat", &f23n);
  uint8_t *file24 = load(d, "om/om24.dat", &f24n);
  uint8_t *file3f = load(d, "om/om3f.dat", &f3fn);
  uint8_t *file46 = load(d, "om/om46.dat", &f46n);
  uint8_t *file54 = load(d, "om/om54.dat", &f54n);
  uint8_t *file5d = load(d, "om/om5d.dat", &f5dn);
  uint8_t *file9 = load(d, "om/om09.dat", &f9n);
  gh_bundle room;
  gh_bundle_entry oms;
  C(!gh_bundle_open(raw, rn, &room) && !gh_bundle_find(&room, "OMS", 0, &oms));
  gh_om_scene_placements placement = {0};
  int original;
  C(gh_om_scene_bind_001c3cb8(&placement, &oms, &original) == GH_PLACE_UNSUPPORTED);
  gh_om_placement_record first;
  C(!gh_om_scene_record_at(&placement, 0, &first) && first.type == 0x300 && first.bytes[0x2d] == 0);
  gh_game_prepare prepare = {0};
  uint8_t state = 0;
  C(!gh_game_prepare_002a5d40(&prepare, (gh_core_save_view){0}, 0x100, &state));
  gh_room_state room_state;
  C(!gh_room_state_select_002bebc8(&prepare, 0x100, 0, &room_state));
  gh_heap *heap;
  gh_room_pools pools = {0};
  C(!gh_heap_create(16 * 1024 * 1024, &heap) &&
    !gh_game_room_pools_initialize_002a5d80(&pools, &room, heap));
  size_t baseline = gh_heap_used(heap);
  gh_stage_slots gs = {0}, rs = {0};
  gh_game_objects *global, *local;
  C(!gh_game_objects_create(&gs, 0, &global) && !gh_game_objects_create(&rs, 1, &local) &&
    !gh_stage_slots_reset(&gs, NULL) && !gh_stage_slots_reset(&rs, NULL));
  int added;
  C(!gh_game_objects_add_pinned_001fece0(global, 0x300, file, fn, &added) &&
    !gh_game_objects_set_file_extent(global, 0x300, file, fn));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x303, file3, f3n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x303, file3, f3n));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x304, file4, f4n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x304, file4, f4n));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x305, file5, f5n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x305, file5, f5n));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x307, file7, f7n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x307, file7, f7n));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x30a, filea, fan, &added) &&
    !gh_game_objects_set_file_extent(global, 0x30a, filea, fan));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x30e, filee, fen, &added) &&
    !gh_game_objects_set_file_extent(global, 0x30e, filee, fen));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x310, file10, f10n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x310, file10, f10n));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x320, file20, f20n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x320, file20, f20n));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x322, file22, f22n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x322, file22, f22n));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x323, file23, f23n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x323, file23, f23n));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x324, file24, f24n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x324, file24, f24n));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x33f, file3f, f3fn, &added) &&
    !gh_game_objects_set_file_extent(global, 0x33f, file3f, f3fn));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x346, file46, f46n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x346, file46, f46n));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x354, file54, f54n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x354, file54, f54n));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x35d, file5d, f5dn, &added) &&
    !gh_game_objects_set_file_extent(global, 0x35d, file5d, f5dn));
  C(!gh_game_objects_add_pinned_001fece0(global, 0x309, file9, f9n, &added) &&
    !gh_game_objects_set_file_extent(global, 0x309, file9, f9n));
  gh_boot_work work = {0};
  uint8_t serial = 0;
  uint32_t fog = 0x123456;
  gh_om_initializer_bindings init = {
      .work = &work, .packet_heap = heap, .fog_rgb = &fog, .elf = elf, .elf_bytes = (size_t)en};
  gh_om_factory_bindings b = {.pools = &pools,
                              .work = &work,
                              .room_state = &room_state,
                              .objects = global,
                              .room_objects = local,
                              .factory_serial = &serial,
                              .initializer = &init};
  const int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  gh_game_math_globals math = {0};
  C(!gh_game_math_globals_from_elf(&math, elf, (size_t)en) &&
    !gh_game_math_static_initialize_003079c8(&math, &work, 1, 0xffff));
  gh_collision_pairs pairs = {0};
  C(!gh_collision_pairs_construct_002b8ae0(&pairs, heap) &&
    !gh_collision_pairs_initialize_002b8b50(&pairs));
  baseline = gh_heap_used(heap);
  gh_game_init_state *hitstate = malloc(sizeof(*hitstate));
  C(hitstate);
  gh_game_init_state_initialize(hitstate);
  uint32_t frontier;
  C(!gh_hitarea_objects_construct_001fde00(hitstate, &frontier) &&
    !gh_game_object_pool_reset_001fdea8(hitstate));
  gh_hitarea_shape_bindings shapes = {&pairs, &math, GH_STATIC_BINARY32_REFERENCE};
  uint8_t foreign_raw[GH_TITLE_PLAYER_BYTES] = {0};
  gh_title_player_view foreign_actor;
  C(!gh_title_player_construct_00107e40(foreign_raw, sizeof(foreign_raw), &foreign_actor));
  gh_hitarea_object foreign_unit;
  int nonnull;
  C(!gh_hitarea_object_create_001fe218(hitstate, &foreign_actor, 0, &foreign_unit, &nonnull, &frontier) &&
    nonnull);
  uint32_t zero[3] = {0};
  int index;
  C(!gh_hitarea_add_sphere_001fdaf0(&foreign_unit, &shapes, foreign_raw + 0x80, zero, 0x3e800000, &index,
                                    &frontier) &&
    index == 0);
  const uint8_t *foreign_node;
  gh_collision_pair_shape foreign_shape;
  C(!gh_hitarea_node_at(&foreign_unit, 0, &foreign_node, &foreign_shape));
  gh_game_collision_solids solids = {0};
  gh_game_collision_solids_reset_00134690(&solids);
  gh_collision_solid_unit *foreign_solid;
  gh_collision_native_sphere *foreign_solid_sphere;
  C(!gh_collision_solid_create_unit_001346f8(&solids, heap, &foreign_actor, 5, 0x3e4ccccd, &foreign_solid,
                                             &frontier) &&
    !gh_collision_solid_create_sphere_00134880(&solids, &foreign_actor, foreign_raw + 0x80, zero,
                                               0x3f000000, &foreign_solid_sphere, &frontier));
  baseline = gh_heap_used(heap);
  gh_game_scene_tables tables = {0};
  C(!gh_scene_actors_0012e670(&tables, &room));
  gh_scene_dynamic_owner dynamic = {0};
  C(!gh_scene_dynamic_bind(&dynamic, &tables, heap));
  gh_om_door_shared shared = {0};
  C(!gh_om_door_shared_from_elf(&shared, elf, (size_t)en));

  _Alignas(16) uint8_t constructor[0x9c0];
  memset(constructor, 0xa5, sizeof(constructor));
  gh_title_player_view constructed;
  C(gh_om309_construct_0018b290(constructor, sizeof(constructor) - 1, &constructed) == GH_PLACE_BOUNDS &&
    constructor[0] == 0xa5);
  C(!gh_om309_construct_0018b290(constructor, sizeof(constructor), &constructed) &&
    w(constructor + 0x214) == 0x4237e8 && (w(constructor + 0x5b0) & 8));
  for (unsigned i = 0; i < 9; i++) {
    uint8_t *p = constructor + 0x660 + i * 0x60;
    for (unsigned j = 0; j < 5; j++)
      C(!w(p + j * 16) && w(p + j * 16 + 12) == 0x3f800000);
    C(!p[0x54] && p[0x55] == 0xa5);
  }
  for (unsigned mode = 0; mode < 4; mode++) {
    init.solids = NULL;
    ((uint8_t *)&work)[0x5b1] = (uint8_t)(mode == 0 ? 0 : mode == 1 ? 2 : mode == 2 ? 5 : 8);
    init.player = NULL;
    init.init = hitstate;
    init.shapes = &shapes;
    init.dynamic = &dynamic;
    init.door_shared = &shared;
    gh_om_factory factory = {0};
    C(!gh_om_factory_bind(&factory, &b, 69));
    gh_object_resource_bindings resources = {0};
    factory.bindings.resources = &resources;
    C(!fesetround(modes[mode]) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_DIVBYZERO));
    gh_om_scene_placements live = {0};
    C(gh_om_scene_bind_native_001c3cb8(&live, &oms, &factory, &original) == GH_PLACE_UNSUPPORTED &&
      !original && live.cursor == 44 && live.created == 44 && live.frontier == 0x2db6b0 &&
      factory.count == 44);
    uint32_t factor = 0x3fa00000;
    memcpy(foreign_raw + 0x600, &factor, 4);
    init.player = &foreign_actor;
    C(gh_om_scene_bind_native_001c3cb8(&live, &oms, &factory, &original) == GH_PLACE_UNSUPPORTED &&
      !original && live.cursor == 66 && live.created == 66 && live.frontier == 0x1346f8 &&
      factory.count == 66);
    init.solids = &solids;
    C(!gh_om_scene_bind_native_001c3cb8(&live, &oms, &factory, &original) && original &&
      live.cursor == 69 && live.created == 69 && !live.skipped && !live.frontier && factory.count == 69);
    C(!gh_om_scene_bind_native_001c3cb8(&live, &oms, &factory, &original) && original &&
      factory.count == 69);
    for (size_t mi = 0; mi < factory.count; mi++) {
      gh_om_object *mo = factory.objects + mi;
      gh_actor_model *model = NULL;
      C(!gh_om_factory_model_at(&factory, mo->handle, &model) && model &&
        model->root.bytes == mo->view.bytes && model->root.size == mo->view.size);
      gh_actor_model *saved = model;
      void *identity = model->native_identity;
      model->native_identity = NULL;
      C(gh_om_factory_model_at(&factory, mo->handle, &model) == GH_OBJSTEP_UNSUPPORTED && model == saved);
      model->native_identity = identity;
      uint8_t registered = mo->registered;
      mo->registered = 0;
      C(gh_om_factory_model_at(&factory, mo->handle, &model) == GH_OBJSTEP_ARGUMENT && model == saved);
      mo->registered = registered;
    }

    C(tables.pending_actor_count == 5 && solids.unit_count == 2 && solids.global_00460d18 == 2);
    C(pools.blocks[0].used_count == 472 && pools.blocks[1].used_count == 137 &&
      pools.vectors[0].count == 69 && pools.vectors[3].count == 69);
    C(fegetround() == modes[mode] && fetestexcept(FE_ALL_EXCEPT) == FE_DIVBYZERO);
    for (unsigned oi = 67; oi < 69; oi++) {
      gh_om_object *o = factory.objects + oi;
      gh_om309_state *st = (gh_om309_state *)o->initialization;
      uint8_t *p = o->view.bytes;
      C(st->common.model.part_count == 9 && st->common.model.script.mesh_count == 2);
      C(o->source.type == 0x309 && o->allocation.bytes == 0x9c0 && st->stage == 5 &&
        st->common.model.ready && w(p + 0x548) == 0x10001 && st->common.hitarea_created);
      const uint8_t *node, *matrix;
      gh_collision_pair_shape cylinder;
      C(!gh_hitarea_node_at(&st->common.hitarea, 0, &node, &cylinder) &&
        !gh_collision_pair_shape_source_matrix(&cylinder, &matrix) && matrix == p + 0x80 &&
        st->common.hitarea.bytes[0x48] == 2 && w(cylinder.record + 0x1f0) == 0x3fa4dd2f &&
        w(cylinder.record + 0x1f4) == 0x3f028f5c && !w(cylinder.record + 0x120) &&
        !w(cylinder.record + 0x124) && !w(cylinder.record + 0x128));
      const gh_actor_node_packets *first, *second;
      C(!gh_actor_model_packet_at(&st->common.model, 0, &first) &&
        !gh_actor_model_packet_at(&st->common.model, 1, &second) && (w(first->node + 0x380) & 1) &&
        !(w(second->node + 0x380) & 1));
      for (unsigned i = 0; i < st->common.model.part_count; i++)
        C((w(st->common.model.parts[i].bytes + 0x154) & 0x18) == ((i > 0 && i < 9) ? 0x18u : 0));
      C(!memcmp(p + 0x490, o->source.bytes, 12) && !memcmp(p + 0x100, o->source.bytes + 0x10, 12));
    }
    fragment_frames(&factory, &work, hitstate, &foreign_actor);
    if (mode == 3)
      for (unsigned kind = 0x322; kind <= 0x323; kind++)
        plank_break_fixture(kind, &factory, &work, hitstate, &solids, &tables, elf, en);
    gh_om_placement_record next;
    C(gh_om_scene_record_at(&placement, 69, &next) == GH_PLACE_BOUNDS);
    C(!gh_om_factory_release(&factory) && !pools.blocks[0].used_count && !pools.blocks[1].used_count &&
      !pools.vectors[0].count && !pools.arenas[2].live_allocations && gh_heap_used(heap) == baseline &&
      !tables.pending_actor_head && !tables.pending_actor_count && foreign_unit.bytes[0x4a] &&
      w(foreign_shape.record) == 3 && solids.unit_count == 1 && solids.native_units == foreign_solid &&
      solids.global_00460d18 == 1);
  }
  /* Numeric leaf is deliberately boundedPCSX2-defaultChopZeroREFERENCE,
 nothardwareproof. Fourcallerroundingmodes mustnotchange111 vsnearest112. */
  for (unsigned m = 0; m < 4; m++) {
    C(!fesetround(modes[m]) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_DIVBYZERO));
    int32_t value = 777;
    uint32_t pc = 0;
    C(!gh_om310_damage_rz_reference(0x3fb33333, &value, &pc) && value == 111 && !pc);
    C(!gh_om310_damage_rz_reference(0xbfb33333, &value, &pc) && value == -111);
    C(!gh_om310_damage_rz_reference(0x3fa00000, &value, &pc) && value == 100);
    C(!gh_om310_damage_rz_reference(0x3f800000, &value, &pc) && value == 80);
    value = 777;
    C(gh_om310_damage_rz_reference(0x49800000, &value, &pc) == GH_PLACE_UNSUPPORTED && pc == 0x18f218 &&
      value == 777);
    C(gh_om310_damage_rz_reference(0x7fc00000, &value, &pc) == GH_PLACE_UNSUPPORTED && value == 777);
    C(fegetround() == modes[m] && fetestexcept(FE_ALL_EXCEPT) == FE_DIVBYZERO);
  }
  for (unsigned m = 0; m < 4; m++) {
    C(!fesetround(modes[m]) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_DIVBYZERO));
    for (unsigned selector = 0; selector < 256; selector++) {
      uint32_t result[3], pc = 0;
      C(!gh_om324_scale_reference((uint8_t)selector, result, &pc) && !pc);
      const uint32_t raw[3] = {0x40000000, 0x3f99999a, 0x3e4ccccd};
      float den[3], num[3], actual[3];
      memcpy(den, raw, 12);
      memcpy(num, raw, 12);
      memcpy(actual, result, 12);
      if (selector == 1) {
        num[0] = 1;
        uint32_t n = 0x3fb33333;
        memcpy(num + 1, &n, 4);
      } else if (selector == 2) {
        uint32_t n = 0x3f666666;
        memcpy(num, &n, 4);
        memcpy(num + 1, &n, 4);
      }
      fenv_t oracle;
      C(!feholdexcept(&oracle));
      for (unsigned k = 0; k < 3; k++)
        C(fabsl((long double)actual[k] - (long double)num[k] / den[k]) < 0.00000006L);
      C(!fesetenv(&oracle));
      C(fegetround() == modes[m] && fetestexcept(FE_ALL_EXCEPT) == FE_DIVBYZERO);
    }
  }
  /* Independent exactbinary64 rational-product oracle for all256originalswitchinputs. */ for (unsigned m =
                                                                                                   0;
                                                                                               m < 4; m++) {
    C(!fesetround(modes[m]) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_DIVBYZERO));
    const uint32_t factors[] = {0x3f800000, 0x3f800000, 0x3fa66666, 0x3fcccccd, 0x40000000,
                                0x40133333, 0x40266666, 0x40400000, 0x40533333};
    for (unsigned level = 0; level < 256; level++) {
      uint16_t hp;
      uint32_t pc = 0;
      C(!gh_om35d_hp_chopzero_reference((uint8_t)level, &hp, &pc) && !pc);
      uint32_t bits = factors[level <= 8 ? level : 0];
      float f;
      memcpy(&f, &bits, 4);
      fenv_t oracle;
      C(!feholdexcept(&oracle));
      double exact = (double)f * 140.0;
      volatile uint16_t expected = (uint16_t)exact;
      C(hp == expected);
      C(!fesetenv(&oracle));
      C(fegetround() == modes[m] && fetestexcept(FE_ALL_EXCEPT) == FE_DIVBYZERO);
    }
    uint16_t hp;
    uint32_t pc = 0;
    C(!gh_om35d_hp_chopzero_reference(2, &hp, &pc) && hp == 181 &&
      !gh_om35d_hp_chopzero_reference(5, &hp, &pc) && hp == 321 &&
      !gh_om35d_hp_chopzero_reference(8, &hp, &pc) && hp == 461);
  }
  C(!fesetround(FE_TONEAREST));
  float factor;
  uint32_t bits = 0x3fb33333;
  memcpy(&factor, &bits, 4);
  volatile float nearest = factor * 80.0f;
  C((int)nearest == 112);
  C(!gh_collision_solid_release_unit_001347e8(&solids, &foreign_actor, &frontier) &&
    gh_collision_solid_units_empty(&solids));
  C(!gh_hitarea_shapes_abort_object(&foreign_unit, &frontier) &&
    !gh_hitarea_object_release_empty_001fe278(&foreign_unit, &frontier) &&
    !gh_game_object_pool_release_001fdfa8(hitstate, &frontier));
  free(hitstate);
  C(!gh_scene_dynamic_release(&dynamic) && !gh_scene_actors_reset_0012e800(&tables) &&
    !gh_collision_pairs_release(&pairs));
  C(!fesetround(FE_TONEAREST));
  gh_game_objects_destroy(local);
  gh_game_objects_destroy(global);
  C(!gh_game_room_pools_release(&pools) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
  free(file9);
  free(file5d);
  free(file54);
  free(file46);
  free(file3f);
  free(file24);
  free(file23);
  free(file22);
  free(file20);
  free(file10);
  free(filee);
  free(filea);
  free(file7);
  free(file5);
  free(file4);
  free(file3);
  free(elf);
  free(file);
  free(raw);
  gh_disc_close(d);
  puts(
      "PASS actualR100 3segmentMoves322/323/346 raw54==1 exactgate/noActiveGeometryAck originaltwobox/single-hitgate+noOpacityCall+UV+hierarchy/4FEnv/noReplay/unknownstate; actualR100 all69OMS real1C3CB8original1 incltwo309 realOM09/cylinder/rootmatrix/nodegates/scopedSolidSphereAndHitArea/4FEnv/requiredowner-resume");
  return 0;
}

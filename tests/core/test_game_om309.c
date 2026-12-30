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
#include "game_core_gold.h"
#include "game_om_item_benefit.h"
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
static uint32_t w(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
/* Lower-level factory only: a real supported cOmItem request reaches the
 * original registry-capacity NULL return before resource/arena acquisition. */
static void check_item_capacity_null_retry(gh_om_factory *factory,gh_heap *heap,uint16_t kind)
{
 gh_room_pools *pools=factory->bindings.pools;
 gh_room_pools saved_pools;
 memcpy(&saved_pools,pools,sizeof(saved_pools));
 const size_t used=gh_heap_used(heap),count=factory->count;
 const uint8_t serial=*factory->bindings.factory_serial;
 const size_t bytes=factory->capacity*sizeof(*factory->objects);
 gh_om_object *saved_objects=malloc(bytes);C(saved_objects);memcpy(saved_objects,factory->objects,bytes);
 gh_object_view before;C(!gh_game_objects_find(factory->bindings.objects,kind,&before));
 C(!factory->runtime_pending);
 const unsigned vectors[]={0,3};
 for(unsigned i=0;i<2;++i){
  gh_room_vector *registry=pools->vectors+vectors[i];
  C(registry->count<registry->capacity);
  registry->capacity=registry->count;
  gh_om_runtime_create create={0};gh_om_object *object=(void*)(uintptr_t)1;
  C(!gh_om_factory_create_0030fa98(factory,&create,kind,UINT16_MAX,&object)&&!object&&
    create.bound&&create.complete&&create.factory==factory&&create.kind==kind&&!create.object);
  /* Capacity becomes available again, but this SAME original invocation
   * already returned NULL. It must not silently turn into another CreateObj. */
  registry->capacity=saved_pools.vectors[vectors[i]].capacity;
  C(!memcmp(pools,&saved_pools,sizeof(saved_pools)));
  object=(void*)(uintptr_t)1;
  C(!gh_om_factory_create_0030fa98(factory,&create,kind,UINT16_MAX,&object)&&!object&&create.complete);
  gh_object_view after;C(!gh_game_objects_find(factory->bindings.objects,kind,&after)&&
    after.bytes==before.bytes&&after.size==before.size&&after.use_count==before.use_count&&
    after.file_extent==before.file_extent&&after.file_extent_known==before.file_extent_known);
  C(factory->count==count&&!factory->runtime_pending&&*factory->bindings.factory_serial==serial&&
    gh_heap_used(heap)==used&&!memcmp(pools,&saved_pools,sizeof(saved_pools))&&
    !memcmp(factory->objects,saved_objects,bytes));
 }
 free(saved_objects);
 puts("PASS cOmItem factory actual all/OM registry capacity NULL then same-cursor NULL after capacity restore: no registration, acquisition, serial or allocation");
}


typedef struct {
  gh_om300_retire_bindings bindings;
  gh_om300_full_retirement retirement;
  unsigned calls;
} item_retire_case;
static gh_object_step_status item_resolve(void *raw, uint32_t handle, gh_title_player_view *view,
                                          uint32_t *frontier) {
  item_retire_case *fixture = raw;
  *frontier = 0;
  return gh_om_factory_object_view(fixture->bindings.factory, handle, view) ? GH_OBJSTEP_CALLEE
                                                                            : GH_OBJSTEP_OK;
}
static gh_object_step_status item_destroy(void *raw, const gh_object_trans_request *request,
                                          const gh_boot_work *work, uint32_t *frontier) {
  (void)work;
  item_retire_case *fixture = raw;
  C(request->kind == GH_OBJECT_TRANS_DESTROY && request->original_entry == 0x1c00c8 &&
    request->original_vtable == 0x429b88 && request->argument == 3 && !request->this_delta);
  ++fixture->calls;
  gh_om300_full_retirement negative = {0};
  request->actor.bytes[0x2fe] ^= 1;
  gh_room_pool_status denied = gh_om_destroy_detached_mode3(
      &negative, &fixture->bindings, request->handle, &request->actor, request->original_entry);
  C(denied == GH_POOL_UNSUPPORTED && negative.frontier == 0x1c00c8 && !negative.prefix.stage);
  request->actor.bytes[0x2fe] ^= 1;
  gh_room_pool_status status =
      gh_om_destroy_detached_mode3(&fixture->retirement, &fixture->bindings, request->handle,
                                   &request->actor, request->original_entry);
  *frontier = fixture->retirement.frontier;
  return status ? GH_OBJSTEP_CALLEE : GH_OBJSTEP_OK;
}
static void verify_placed_item_retirement(gh_om_factory *factory, gh_game_scene_tables *tables,
                                          gh_game_collision_solids *solids, gh_boot_work *work,
                                          const uint8_t *elf, size_t elf_size) {
  gh_collision_scroll_mutation scroll = {0};
  gh_room_pools *pools = factory->bindings.pools;
  C(work == factory->bindings.work);
  for (unsigned i = 0; i < 3; i++) {
    gh_om_object *object = factory->objects + 9 + i;
    C(object->source.type == 0x3d3 + i && !object->runtime_created && object->registered &&
      object->acquired);
    gh_title_player_view actor = object->view;
    uint32_t handle = object->handle;
    gh_actor_model *model = &object->initialization->model;
    gh_object_view resource;
    C(!gh_game_objects_find(factory->bindings.objects, object->source.type, &resource));
    C(resource.use_count == -100);
    /* Fixture resources are pinned in the original resource manager. */
    const int32_t original_refs = resource.use_count;
    uint32_t flags = 0xa0000002u;
    memcpy(actor.bytes + 0x250, &flags, 4);
    item_retire_case fixture = {
        .bindings = {.factory = factory, .tables = tables, .scroll = &scroll, .solids = solids}};
    gh_om300_full_retirement rejected = {0};
    uint8_t before[0x690];
    memcpy(before, actor.bytes, sizeof(before));
    gh_title_player_view wrong = actor;
    uint8_t other[0x690];
    memcpy(other, actor.bytes, sizeof(other));
    wrong.bytes = other;
    C(gh_om_destroy_detached_mode3(&rejected, &fixture.bindings, handle, &wrong, 0x1c00c8) ==
          GH_POOL_ARGUMENT &&
      !rejected.stage);
    C(gh_om_destroy_detached_mode3(&rejected, &fixture.bindings, handle, &actor, 0x1c00cc) ==
          GH_POOL_ARGUMENT &&
      !rejected.stage);
    C(gh_om_destroy_detached_mode3(&rejected, &fixture.bindings, handle + 1, &actor, 0x1c00c8) ==
          GH_POOL_ARGUMENT &&
      !rejected.stage);
    uint16_t room = work->room;
    work->room = 0x102;
    C(gh_om_destroy_detached_mode3(&rejected, &fixture.bindings, handle, &actor, 0x1c00c8) ==
          GH_POOL_ARGUMENT &&
      !rejected.stage);
    work->room = room;
    /* Wrong raw kind is exercised after the live caller detaches the secondary registry. */
    actor.bytes[0x214] ^= 1;
    C(gh_om_destroy_detached_mode3(&rejected, &fixture.bindings, handle, &actor, 0x1c00c8) ==
          GH_POOL_ARGUMENT &&
      !rejected.stage);
    actor.bytes[0x214] ^= 1;
    model->external_borrowers = 1;
    C(gh_om_destroy_detached_mode3(&rejected, &fixture.bindings, handle, &actor, 0x1c00c8) ==
          GH_POOL_UNSUPPORTED &&
      rejected.frontier == 0x1496c0 && !rejected.stage);
    model->external_borrowers = 0;
    C(!memcmp(before, actor.bytes, sizeof(before)) && object->acquired && object->registered);
    C(!gh_game_objects_find(factory->bindings.objects, object->source.type, &resource) &&
      resource.use_count == original_refs);
    gh_game_object_step step = {0};
    C(!gh_game_object_step_construct_002c53a8(&step, object->initialization->bindings->init));
    step.live_objects = (gh_object_move_bindings){
        .resolve = item_resolve, .context = &fixture, .elf = elf, .elf_bytes = elf_size};
    step.live_bound = 1;
    const gh_object_trans_bindings trans = {.invoke = item_destroy, .context = &fixture};
    C(!gh_game_object_step_bind_trans(&step, &trans));
    uint32_t count = pools->vectors[0].count, frontier = 0;
    int erased = 0;
    gh_object_step_status status =
        gh_object_live_trans_one_0030f650(&step, pools, work, handle, &erased, &frontier);
    if (status)
      fprintf(stderr, "item retire kind%X status%d frontier%08X prefix%u stage%u\n", 0x3d3 + i,
              status, frontier, fixture.retirement.prefix.stage, fixture.retirement.stage);
    C(!status && erased && !frontier && fixture.calls == 1 && fixture.retirement.stage == 5 &&
      pools->vectors[0].count == count - 1 && !object->view.bytes && !object->registered &&
      !object->acquired);
    void *lookup = NULL;
    C(gh_room_object_lookup(pools, handle, GH_ROOM_OBJECT_OM, factory, &lookup) == GH_POOL_BOUNDS);
    C(!gh_game_objects_find(factory->bindings.objects, 0x3d3 + i, &resource) &&
      resource.use_count == original_refs && resource.state == 3);
    C(!gh_om_destroy_detached_mode3(&fixture.retirement, &fixture.bindings, handle, &actor,
                                    0x1c00c8) &&
      fixture.calls == 1 && pools->vectors[0].count == count - 1);
    rejected = (gh_om300_full_retirement){0};
    C(gh_om_destroy_detached_mode3(&rejected, &fixture.bindings, handle, &actor, 0x1c00c8) ==
          GH_POOL_ARGUMENT &&
      !rejected.stage);
  }
  C(!gh_collision_scroll_mutation_release(&scroll));
  puts("PASS actual R101 D3/D4/D5 detached mode3: shared original destructor, wrong "
       "identity/room/entry/VT/kind and borrowed model rejection, resource/registry release, "
       "duplicate idempotence");
}

#include "e2_heat_benefit_fixture.inc"
#include "roulette_orb_fixture.inc"
/* Real disc resources enter through the existing loader; no captured game
 * bytes or private route state are compiled into this focused regression. */
typedef struct {
  gh_om_factory *factory;
  gh_om_object *parent;
  unsigned sounds, drops, collision_calls;
  int wrong_parent;
} casket_test;
static gh_actor_motion_status casket_sound_test(void *context, const gh_motion_sound_request *request,
                                                uint32_t *handle, uint32_t *pc)
{
  casket_test *test = context;
  C(request->model == &test->parent->initialization->model && request->actor == &test->parent->view &&
    !request->bank && request->program == 0xfa && !request->part);
  C(gh_om_r700_casket_sound_request(request->model, request));
  test->sounds++;
  *handle = 1;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}
static gh_object_step_status casket_drop_test(void *context, gh_om_box_item_drop *drop,
                                              const gh_title_player_view *source, uint32_t *pc)
{
  casket_test *test = context;
  C(source == &test->parent->view && drop->configured && drop->selected_kind == 0x3d2);
  C(test->parent->view.bytes[0x2f6] == 11);
  test->drops++;
  gh_om_object *child = NULL;
  C(!gh_om_factory_create_0030fa98(test->factory, &drop->create, 0x3d2, UINT16_MAX, &child) && child);
  C(gh_om_runtime_item_resource(child));
  child->r700_casket_reward_parent = test->wrong_parent ? test->parent->handle + 1 : test->parent->handle;
  *pc = 0;
  return GH_OBJSTEP_OK;
}
static gh_object_step_status casket_collision_test(void *context, uint64_t key, uint32_t *pc)
{
  casket_test *test = context;
  uint64_t expected;
  memcpy(&expected, test->parent->view.bytes + 0x540, 8);
  C(key == expected);
  test->collision_calls++;
  *pc = 0;
  return GH_OBJSTEP_OK;
}
static void check_r700_casket_open(gh_disc *disc, const gh_om_factory_bindings *base,
                                   gh_game_scene_tables *tables, gh_game_collision_solids *solids)
{
  size_t dc_bytes, d2_bytes;
  uint8_t *dc = load(disc, "om/omdc.dat", &dc_bytes), *d2 = load(disc, "om/omd2.dat", &d2_bytes);
  gh_stage_slots slots = {0};
  gh_game_objects *resources = NULL;
  int added;
  C(!gh_game_objects_create(&slots, 1, &resources) && !gh_stage_slots_reset(&slots, NULL));
  C(!gh_game_objects_add_pinned_001fece0(resources, 0x3dc, dc, dc_bytes, &added) && added);
  C(!gh_game_objects_set_file_extent(resources, 0x3dc, dc, dc_bytes));
  C(!gh_game_objects_add_pinned_001fece0(resources, 0x3d2, d2, d2_bytes, &added) && added);
  C(!gh_game_objects_set_file_extent(resources, 0x3d2, d2, d2_bytes));
  uint8_t save[GH_CORE_SAVE_BYTES] = {0};
  for (unsigned i = 0; i < 128; i++)
    memset(save + 0x28a + 16 * i, 0xff, 2);
  gh_om_initializer_bindings init = *base->initializer;
  init.save = (gh_core_save_view){save, sizeof(save)};
  gh_om_factory_bindings bindings = *base;
  bindings.room_objects = resources;
  bindings.initializer = &init;
  gh_object_resource_bindings unused = {0};
  bindings.resources = &unused;
  gh_boot_work *work = init.work;
  const int16_t old_room = work->room;
  work->room = 0x700;
  gh_om_factory factory = {0};
  C(!gh_om_factory_bind(&factory, &bindings, 2));
  gh_om_runtime_create create = {0};
  gh_om_object *parent = NULL;
  C(!gh_om_factory_create_0030fa98(&factory, &create, 0x3dc, UINT16_MAX, &parent) && parent);
  uint8_t *p = parent->view.bytes;
  memcpy(p + 0x560, &(uint32_t){0x9c2}, 4);
  int original = 0;
  C(!gh_om_factory_initialize_runtime_item_001c0128(&factory, parent, &original) && original);
  C(gh_om_r700_reward_casket(parent) && !w(p + 0x670) && w(p + 0x110) == 0x3fc00000u);
  C(!gh_om_currency_item(parent, 0x700));
  /* A matching class cannot impersonate the authored reward or another room. */
  work->room = 0x701;
  C(!gh_om_r700_reward_casket(parent));
  work->room = 0x700;
  memcpy(p + 0x560, &(uint32_t){0x3d2}, 4);
  C(!gh_om_r700_reward_casket(parent));
  memcpy(p + 0x560, &(uint32_t){0x9c2}, 4);
  memcpy(p + 0x670, &(uint32_t){0x31}, 4);
  C(!gh_om_r700_reward_casket(parent));
  memset(p + 0x670, 0, 4);
  parent->resource.source.generation++;
  C(!gh_om_r700_reward_casket(parent));
  parent->resource.source.generation--;
  C(gh_om_r700_reward_casket(parent));
  gh_om_frame_state frame = {0};
  const float rate = 1;
  casket_test test = {.factory = &factory, .parent = parent, .wrong_parent = 1};
  gh_om_frame_runtime runtime = {.init = init.init,
                                 .scene_tables = tables,
                                 .canonical_rate = &rate,
                                 .solids = solids,
                                 .context = &test,
                                 .break_sound = casket_sound_test,
                                 .drop_item = casket_drop_test,
                                 .break_collision = casket_collision_test};
  C(!gh_om_frame_bind_runtime(&frame, &runtime));
  const gh_object_opacity_environment env = {.init = init.init, .player_binding_known = 1};
  C(!gh_om_frame_bind_environment(&frame, &env));
  const gh_object_move_request request = {
      .handle = parent->handle, .original_entry = 0x1c0378, .actor = parent->view};
  uint32_t pc = 0;
  /* Start at the real confirmed phaseA: a single call must not open and emit
  * the reward in the same frame. A repeated completed call is idempotent. */
  p[0x2f6] = 10;
  for (unsigned frames = 0; p[0x2f6] == 10 && frames < 20; frames++) {
    C(!gh_om_frame_move(&frame, &factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc));
    C(!test.sounds && !test.drops);
    const uint8_t phase = p[0x2f6];
    C(!gh_om_frame_move(&frame, &factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc) &&
      p[0x2f6] == phase);
    C(!gh_om_frame_next_call(&frame));
  }
  C(p[0x2f6] == 11);
  /* Wrong generation-bearing producer receipt must stop before phaseC.
  * Retry resumes the drop boundary without replaying CORE FA or allocating
  * a second child. */
  /* Flag5 is already persisted before this isolated phaseB test. Native
   * 1C0450 rejects an unrelated dirty-save transition; this regression is
   * testing inheritance and the drop-boundary retry, not that producer. */
  p[0x676] = p[0x677] = 5;
  C(gh_om_frame_move(&frame, &factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc) ==
        GH_OBJSTEP_ARGUMENT &&
    pc == 0x1c1d0c);
  C(p[0x2f6] == 11 && test.sounds == 1 && test.drops == 1 && !parent->r700_casket_pending_frame);
  gh_om_object *child = frame.box_item_drop.create.object;
  C(child && factory.count == 2);
  test.wrong_parent = 0;
  C(!gh_om_frame_move(&frame, &factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc));
  C(p[0x2f6] == 12 && test.sounds == 1 && test.drops == 2 && factory.count == 2 &&
    frame.box_item_drop.create.object == child && (child->view.bytes[0x676] & 5) == 5);
  C(!gh_om_r700_casket_sound_request(&parent->initialization->model, &frame.break_sound));
  C(!gh_om_frame_next_call(&frame));
  /* .18 minus .02 remains alive; .16 minus .02 crosses the .15 boundary.
  * Collision is disabled through the real callback before either result. */
  float alpha = .18f;
  memcpy(p + 0x24c, &alpha, 4);
  C(!gh_om_frame_move(&frame, &factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc));
  C(!p[0x2f4] && p[0x660] && p[0x675] && (w(p + 0x250) & 0x10) && test.collision_calls == 1);
  C(!gh_om_frame_move(&frame, &factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc) &&
    test.collision_calls == 1);
  C(!gh_om_frame_next_call(&frame));
  alpha = .16f;
  memcpy(p + 0x24c, &alpha, 4);
  C(!gh_om_frame_move(&frame, &factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc));
  C(w(p + 0x2f4) == 1 && !w(p + 0x24c) && (w(p + 0x250) & 0x12) == 2 && test.collision_calls == 2);
  C(child->registered && gh_om_runtime_item_resource(child) &&
    child->r700_casket_reward_parent == parent->handle);
  C(!gh_om_factory_release(&factory));
  gh_game_objects_destroy(resources);
  free(dc);
  free(d2);
  work->room = old_room;
  puts(
      "PASS R700 native3DC action0 certificate/open-lid/frame idempotence/3D2 producer receipt retry/captured sound witness/fade boundary");
}
static void check_registered_item_lifecycle(gh_disc *disc,const gh_om_factory_bindings *base,
 gh_game_scene_tables *tables,gh_game_collision_solids *solids,uint16_t kind,int16_t room)
{
 const int heat=kind==0x3e2;
 char path[24];snprintf(path,sizeof(path),"om/om%02x.dat",kind&255u);
 const int currency=kind==0x3c2||kind==0x3c3||kind==0x3c4||kind==0x3d6||kind==0x3d7||kind==0x3d8;
 size_t bytes;uint8_t *data=load(disc,path,&bytes);
 static const struct {unsigned kind,bytes;float fraction;int16_t gold,program;} health[]={
  {0x3c1,12640,0.2f,100,0xd3},{0x3c8,9056,0.3f,200,0xd2},
  {0x3d0,12000,1.0f,1000,0xdc},{0x3d1,16608,0.5f,500,0xdf}
 };
 unsigned slot=0,count=sizeof(health)/sizeof(health[0]);
 while(slot<count&&health[slot].kind!=kind)slot++;
 C(bytes==(slot<count?health[slot].bytes:kind==0x3c2?17376u:kind==0x3c3?16480u:kind==0x3c4?16352u:currency?10208u:5472u));
 gh_stage_slots slots={0};gh_game_objects *resources=NULL;
 C(!gh_game_objects_create(&slots,1,&resources)&&!gh_stage_slots_reset(&slots,NULL));
 int added=0;C(!gh_game_objects_add_pinned_001fece0(resources,kind,data,bytes,&added)&&added);
 C(!gh_game_objects_set_file_extent(resources,kind,data,bytes));
 uint8_t save[GH_CORE_SAVE_BYTES]={0};
 for(unsigned i=0;i<128;++i)memset(save+0x28a+16*i,0xff,2);
 gh_om_initializer_bindings initializer=*base->initializer;
 initializer.save=(gh_core_save_view){save,sizeof(save)};
 gh_om_factory_bindings bindings=*base;
 bindings.room_objects=resources;bindings.initializer=&initializer;
 gh_object_resource_bindings unused_resources={0};bindings.resources=&unused_resources;
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&bindings,1));
 gh_boot_work *work=initializer.work;const int16_t old_room=work->room;work->room=room;
 /* The original capacity NULL return remains final for this invocation. */
 gh_room_vector *registry=bindings.pools->vectors+3;
 const uint32_t capacity=registry->capacity;registry->capacity=registry->count;
 gh_om_runtime_create full={0};gh_om_object *object=(void *)(uintptr_t)1;
 C(!gh_om_factory_create_0030fa98(&factory,&full,kind,UINT16_MAX,&object)&&!object&&full.complete);
 registry->capacity=capacity;
 C(!gh_om_factory_create_0030fa98(&factory,&full,kind,UINT16_MAX,&object)&&!object);
 gh_om_runtime_create create={0};
 gh_scene_placement_status status=gh_om_factory_create_0030fa98(&factory,&create,kind,UINT16_MAX,&object);
 printf("Item %04X real DAT bytes=%zu CreateObj status=%d frontier=%08x detail=%x\n",kind,bytes,status,factory.frontier,factory.detail);fflush(stdout);
 C(!status&&object&&object->registered&&object->allocation.bytes==0x690);
 int original=0;
 C(!gh_om_factory_initialize_runtime_item_001c0128(&factory,object,&original)&&original);
 C(gh_om_runtime_pickup_supported(work->room,kind));
 if (gh_om_runtime_currency_value(kind)) {
   static const unsigned values[] = {1000, 500, 200, 200, 1000, 2000},
                         programs[] = {0xdc, 0xde, 0xd4, 0xd4, 0xde, 0xdc};
   unsigned index = kind >= 0x3d6 ? 3 + (kind - 0x3d6) : kind - 0x3c2;
   const gh_om_currency_benefit *benefit = gh_om_currency_benefit_001c0678(kind);
   C(index < 6 && benefit && benefit->value == values[index] && benefit->program == programs[index] &&
     gh_om_runtime_currency_value(kind) == values[index] && gh_om_runtime_currency_item(object) &&
     gh_om_currency_item(object, work->room));
   const gh_om_initializer_bindings *bound = object->initialization->bindings;
   gh_om_initializer_bindings foreign = *bound;
   object->initialization->bindings = &foreign;
   C(!gh_om_runtime_currency_item(object) && !gh_om_currency_item(object, work->room));
   object->initialization->bindings = bound;
   const gh_om_factory *owner = object->item_factory;
   gh_om_factory wrong = factory;
   object->item_factory = &wrong;
   C(!gh_om_runtime_currency_item(object));
   object->item_factory = owner;
   const gh_object_source_witness source = object->resource.source;
   object->resource.source.generation++;
   C(!gh_om_runtime_currency_item(object));
   object->resource.source = source;
   C(gh_om_runtime_currency_item(object));
 }
 const gh_om_object *owned=NULL;
 C(gh_om_factory_runtime_item_owner(&factory,&object->view,kind,&owned)&&owned==object);
 C(object->initialization->model.ready&&w(object->view.bytes+0x110)==(currency?0x40000000u:0x3f800000u));
 C((w(save+0x28a)&0xffff)==(unsigned)room&&w(save+0x28a)>>16==kind);
 const float position[4]={3.25f,2.0f,-1.5f,1.0f};
 C(!gh_om_r101_item_position_001c2630(object->initialization,(const uint8_t *)position));
 C(!memcmp(object->view.alias_f0,position,12)&&!memcmp(object->view.bytes+0x490,position,12));
 C((int16_t)(save[0x292]|save[0x293]<<8)==32);
 if(slot<count){
  uint8_t *p=object->view.bytes;
  const uint32_t original_phase=w(p+0x2f4);
  const uint8_t collected=p[0x660];
  memcpy(p+0x2f4,&(uint32_t){0x40000},4);p[0x660]=1;
  C(!w(p+0x630)&&!w(p+0x634));
  const gh_om_health_pickup *row=gh_om_item_health_001c0678(&factory,&object->view,kind);
  C(row&&row->fraction==health[slot].fraction&&row->gold==health[slot].gold&&row->program==health[slot].program);
  memcpy(p+0x634,&(uint32_t){10},4);
  C(row==gh_om_item_health_001c0678(&factory,&object->view,kind));
  memset(p+0x634,0,4);p[0x660]=0;
  C(!gh_om_item_health_001c0678(&factory,&object->view,kind));p[0x660]=1;
  p[0x2f6]=5;C(!gh_om_item_health_001c0678(&factory,&object->view,kind));p[0x2f6]=4;
  object->registered=0;C(!gh_om_item_health_001c0678(&factory,&object->view,kind));object->registered=1;
  C(!gh_om_item_health_001c0678(&factory,&object->view,health[(slot+1)%count].kind));
  object->resource.source.generation++;
  C(!gh_om_item_health_001c0678(&factory,&object->view,kind));object->resource.source.generation--;
  memcpy(p+0x2f4,&original_phase,4);p[0x660]=collected;
 }
 /* A vtable/MD match does not replace the creator, registry or source proof. */
 const uint32_t creator=object->item_creator;object->item_creator=0x3165b0;
 C(!gh_om_factory_runtime_item_owner(&factory,&object->view,kind,&owned));object->item_creator=creator;
 const gh_om_factory *owner=object->item_factory;gh_om_factory other=factory;object->item_factory=&other;
 C(!gh_om_factory_runtime_item_owner(&factory,&object->view,kind,&owned));object->item_factory=owner;
 object->registered=0;C(!gh_om_runtime_item_resource(object));object->registered=1;
 const uint32_t handle=object->handle;object->handle++;
 C(!gh_om_runtime_item_resource(object));object->handle=handle;
 const gh_object_source_witness source=object->resource.source;object->resource.source.generation++;
 C(!gh_om_runtime_item_resource(object));
 C(gh_om_r101_item_position_001c2630(object->initialization,(const uint8_t *)position)==GH_PLACE_ARGUMENT);
 C(gh_om_r101_item_initialize_001c0128(object->initialization,object,&initializer,&original)==GH_PLACE_ARGUMENT);
 const uint8_t phase=object->view.bytes[0x2f6];object->view.bytes[0x2f6]=3;
 C(gh_om_r101_item_collect_001c24e8(object->initialization)==GH_PLACE_UNSUPPORTED&&
   object->initialization->frontier==0x1c24e8&&object->view.bytes[0x2f6]==3&&(w(save+0x28a)&0xffff)==(unsigned)room);
 object->view.bytes[0x2f6]=phase;
 object->resource.source=source;
 C(gh_om_runtime_item_resource(object));
 const size_t extent=object->resource.file_extent;object->resource.file_extent=0;
 C(!gh_om_runtime_item_resource(object));object->resource.file_extent=extent;
 gh_actor_model *native_identity=object->initialization->model.native_identity;
 object->initialization->model.native_identity=NULL;C(!gh_om_runtime_item_resource(object));
 object->initialization->model.native_identity=native_identity;
 C(gh_om_runtime_item_resource(object));
 C(!gh_om_factory_initialize_runtime_item_001c0128(&factory,object,&original)&&original);
 C((w(save+0x288)&0xffff)==1); /* No duplicate save registration on retry. */
 gh_om_frame_state frame={0};
 const float rate=1.0f;
 const gh_om_frame_runtime runtime={.init=initializer.init,.scene_tables=tables,
  .canonical_rate=&rate,.solids=solids};
 C(!gh_om_frame_bind_runtime(&frame,&runtime));
 const gh_object_opacity_environment environment={.init=initializer.init,.player_binding_known=1};
 C(!gh_om_frame_bind_environment(&frame,&environment));
 const gh_object_move_request request={.handle=handle,.original_entry=0x1c0378,.actor=object->view};
 uint32_t frontier=0;
 status=(gh_scene_placement_status)gh_om_frame_move(&frame,&factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&frontier);
 if(status)fprintf(stderr,"Item Move status%d frontier%08x phase%u\n",status,frontier,frame.phase);
 C(!status&&frame.complete&&object->view.bytes[0x2f6]==1);
 const gh_game_mt completed_mt=runtime.init->random;
 C(!gh_om_frame_move(&frame,&factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&frontier));
 C(!memcmp(&runtime.init->random,&completed_mt,sizeof(completed_mt))); /* Same completed call does not draw twice. */
 /* Benefit is a separate callback boundary; ordinary class support gives no award. */
 C(!gh_om_frame_next_call(&frame));object->view.bytes[0x2f6]=4;
 C(gh_om_frame_move(&frame,&factory,&request,work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1c2408);
 C(object->view.bytes[0x2f6]==4&&!frame.pickup.stage);
 if(heat)check_e2_heat_benefit(disc,&factory,object,tables);
 else {
  const gh_om_object *wrong=NULL;
  C(!gh_om_item_heat_benefit_owner(&factory,&object->view,&wrong)&&!wrong);
  if(gh_om_roulette_orbs(kind))check_orb_benefit(disc,&factory,object,tables);
  object->view.bytes[0x2f6]=3;
  C(!gh_om_r101_item_collect_001c24e8(object->initialization));
  C((w(save+0x28a)&0xffff)==0xffff);
  if (gh_om_runtime_currency_value(kind)) {
    const unsigned price = gh_om_runtime_currency_value(kind);
    const uint32_t gold = w(save + 0x20), count = w(save + 0x24);
    const unsigned mult =
        (save[0x10] || save[0x11] || (w((const uint8_t *)work + 0x59c) & 0x40000u)) ? 2u : 1u;
    C(!gh_om_item_gold_001c2408(initializer.save, work, price) && w(save + 0x20) == gold + price * mult &&
      w(save + 0x24) == count + 1);
    const uint32_t paid = w(save + 0x20), paid_count = w(save + 0x24);
    C(gh_om_r101_item_collect_001c24e8(object->initialization) == GH_PLACE_UNSUPPORTED &&
      w(save + 0x20) == paid && w(save + 0x24) == paid_count && object->view.bytes[0x660] == 1);
  }
 }
 /* Component starts at original mode3 admission, after the separate mark. */
 const gh_title_player_view retired_view=object->view;
 uint32_t flags=0xa0000002;memcpy(object->view.bytes+0x250,&flags,4);
 gh_collision_scroll_mutation scroll={0};
 gh_om300_retire_bindings retire={.factory=&factory,.tables=tables,.scroll=&scroll,.solids=solids};
 gh_om300_full_retirement retirement={0};
 C(!gh_om_retire_0030f8b0(&retirement,&retire,handle)&&retirement.stage==5);
 C(!object->registered&&!object->view.bytes&&!object->acquired);
 const gh_om_object *gone_benefit=NULL;
 C(!gh_om_item_heat_benefit_owner(&factory,&retired_view,&gone_benefit)&&!gone_benefit);
 C(!gh_om_retire_0030f8b0(&retirement,&retire,handle));
 C(!gh_collision_scroll_mutation_release(&scroll));
 C(!gh_om_factory_release(&factory));gh_game_objects_destroy(resources);free(data);work->room=old_room;
 printf("PASS item %04X original factory/creator class: real MD/TM3 Init/save/position/ordinary Move/mode3 release; capacity NULL and creator/owner/registry/source rejection even with benefit capability; missing award callback remains strict\n",kind);
}

/* Real R204 OMS16/17, real om58/om5b packets; no fabricated geometry. */
static void check_r204_scenery(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 size_t rn,sz[2];uint8_t *raw=load(disc,"st2/r204.dat",&rn);
 uint8_t *files[2]={load(disc,"om/om58.dat",sz),load(disc,"om/om5b.dat",sz+1)};
 gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==18);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x204,&state)&&
   !gh_room_state_select_002bebc8(&prepare,0x204,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(32*1024*1024,&heap)&&
   !gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&
   !gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 const unsigned kinds[]={0x358,0x35b};
 for(unsigned i=0;i<2;i++){int added;C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],sz[i],&added)&&added&&
   !gh_game_objects_set_file_extent(global,kinds[i],files[i],sz[i]));}
 gh_boot_work work={0};work.room=0x204;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);
 uint32_t frontier=0;C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t foreign_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view foreign_actor;
 C(!gh_title_player_construct_00107e40(foreign_bytes,sizeof(foreign_bytes),&foreign_actor));
 gh_hitarea_object foreign_unit;int nonnull;
 C(!gh_hitarea_object_create_001fe218(hitstate,&foreign_actor,0,&foreign_unit,&nonnull,&frontier)&&nonnull);
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 uint32_t fog=0x123456;uint8_t serial=0;
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids};
 gh_om_factory_bindings bindings={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,
   .room_objects=local,.factory_serial=&serial,.initializer=&init};
 gh_object_resource_bindings resources={0};bindings.resources=&resources;
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&bindings,2));
 const uint32_t vt[]={0x427b20,0x428a20},move[]={0x1a9720,0x1b7168},destroy[]={0x1a96c0,0x1b6f38};
 for(unsigned i=0;i<2;i++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,16+i,&row)&&row.type==kinds[i]);
  gh_scene_placement_status status=gh_om_factory_create_record(&factory,&row,&original);
  if(status)fprintf(stderr,"R204 %X create status%d pc%X detail%X\n",kinds[i],status,factory.frontier,factory.detail);
  C(!status&&original&&factory.count==i+1&&serial==i+1);
  gh_om_object *o=factory.objects+i;gh_actor_model *m=&o->initialization->model;
  C(o->stage==7&&o->view.size==0x600&&o->allocation.bytes==0x600&&o->registered&&o->acquired&&
    o->initialization->stage==3&&m->ready&&m->native_identity==m&&m->root.bytes==o->view.bytes&&
    o->view.original_vtable214==vt[i]&&w(o->view.bytes+0x214)==vt[i]&&
    !memcmp(o->view.alias_f0,row.bytes,12)&&!memcmp(o->view.bytes+0x538,row.bytes+0x30,8)&&!memcmp(o->view.bytes+0x540,row.bytes+0x38,8));
  C(!!(w(o->view.bytes+0x250)&0x10000)==!i&&gh_om_retire_entry(kinds[i])==destroy[i]);
  gh_object_move_request q={.handle=o->handle,.original_entry=move[i],.actor=o->view};
  uint8_t before[0x600];memcpy(before,o->view.bytes,sizeof(before));
  for(unsigned neg=0;neg<6;neg++){
   gh_om_frame_state denied={0};gh_object_move_request bad=q;
   if(neg==0)bad.handle++;if(neg==1)bad.original_entry+=4;
   if(neg==2)o->view.bytes[0x214]^=1;if(neg==3)o->resource.source.generation++;
   if(neg==4)m->native_identity=NULL;if(neg==5)o->view.bytes[0x2fe]^=1;
   C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.phase);
   if(neg==2)o->view.bytes[0x214]^=1;if(neg==3)o->resource.source.generation--;
   if(neg==4)m->native_identity=m;if(neg==5)o->view.bytes[0x2fe]^=1;
   C(!memcmp(before,o->view.bytes,sizeof(before)));
  }
  gh_om_frame_state frame={0};const gh_game_mt mt=hitstate->random;
  C(!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete&&frame.phase==8);
  C(!memcmp(o->view.bytes+0x490,o->view.alias_f0,12)&&!memcmp(o->view.bytes+0x5d0,o->view.bytes+0x100,12)&&
    !memcmp(&mt,&hitstate->random,sizeof(mt)));
  C(!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  C(!gh_om_frame_next_call(&frame));
  o->view.bytes[0x2f4]=2;
  if(!i)C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1a9720);
  else C(!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete);
  o->view.bytes[0x2f4]=0;
 }
 gh_collision_scroll_mutation scroll={0};
 gh_om300_retire_bindings retirement={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 for(unsigned i=0;i<2;i++){
  gh_om_object *o=factory.objects+i;const uint32_t handle=o->handle;uint32_t flags=0xa0000002;
  memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement r={0};
  gh_room_pool_status retired=gh_om_retire_0030f8b0(&r,&retirement,handle);
  if(retired)fprintf(stderr,"R204 %X retire status%d pc%X prefix%u full%u\n",kinds[i],retired,r.frontier,r.prefix.stage,r.stage);
  C(!retired&&r.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
  C(!gh_om_retire_0030f8b0(&r,&retirement,handle));
 }
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count);
 C(!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll));
 C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));gh_game_objects_destroy(local);gh_game_objects_destroy(global);
 C(foreign_unit.bytes[0x4a]);C(!gh_hitarea_shapes_abort_object(&foreign_unit,&frontier)&&
   !gh_hitarea_object_release_empty_001fe278(&foreign_unit,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier));free(hitstate);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(files[0]);free(files[1]);free(raw);
 puts("PASS real R204 OMS16/17 OM358/35B: original600-byte constructors, packet Init, complete Move/no-MT, six ownership negatives each, class state dispatch distinction, full registry/resource/model retirement");
}

/* The stone voice target supplies its own recording backend. */
#ifndef GH_TEST_R206_STONE_VOICE
#include "r202_graves_break_fixture.inc"
#endif
static void check_stage2_static(gh_disc *disc,const uint8_t *elf,size_t elf_size,int graves)
{
 const unsigned room_id=graves?0x202:0x201,object_count=graves?6:10,file_count=graves?6:4;
 size_t rn;uint8_t *raw=load(disc,graves?"st2/r202.dat":"st2/r201.dat",&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==(graves?6:30));
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_id,&state)&&!gh_room_state_select_002bebc8(&prepare,room_id,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 const unsigned kinds[]={0x32b,0x32c,0x349,0x3b4};const char *paths[]={"om/om2b.dat","om/om2c.dat","om/om49.dat","om/omb4.dat"};
 uint8_t *files[6];size_t sizes[6];for(unsigned i=0;i<file_count;i++){int added;
  char path[32];snprintf(path,sizeof(path),"om/om4%u.dat",i);
  const unsigned kind=graves?0x340+i:kinds[i];
  files[i]=load(disc,graves?path:paths[i],sizes+i);C(!gh_game_objects_add_pinned_001fece0(global,kind,files[i],sizes[i],&added)&&added&&!gh_game_objects_set_file_extent(global,kind,files[i],sizes[i]));}
 gh_boot_work work={0};work.room=room_id;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate)&&!gh_game_enemy_reset_00290230(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;
 C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_hitarea_object foreign;int nonnull;C(!gh_hitarea_object_create_001fe218(hitstate,&player,0,&foreign,&nonnull,&frontier)&&nonnull);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment env={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,&room));
 uint32_t fog=0x123456;uint8_t serial=0;gh_game_action_buttons actions={0};gh_game_action_buttons_reset_001f72c0(&actions);
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,10));
 const unsigned r201_rows[]={17,18,19,20,21,22,26,27,28,29};
 const uint32_t r201_vt[]={0x425630,0x425630,0x425630,0x425718,0x427148,0x427148,0x42aa98,0x42aa98,0x42aa98,0x42aa98};
 const uint32_t r201_move[]={0x19aba8,0x19aba8,0x19aba8,0x19ae28,0x1a3fd8,0x1a3fd8,0x1c9860,0x1c9860,0x1c9860,0x1c9860};
 const unsigned r202_rows[]={0,1,2,3,4,5};
 const uint32_t r202_vt[]={0x4268c8,0x4269b0,0x426a98,0x426b80,0x426c68,0x426d50};
 const uint32_t r202_move[]={0x1a00b0,0x1a0320,0x1a0598,0x1a0810,0x1a0a80,0x1a0cf8};
 const unsigned *rows=graves?r202_rows:r201_rows;
 const uint32_t *vt=graves?r202_vt:r201_vt,*move=graves?r202_move:r201_move;
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables,.action_buttons=&actions};
 for(unsigned i=0;i<object_count;i++){
  gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,rows[i],&row));
  gh_scene_placement_status status=gh_om_factory_create_record(&factory,&row,&original);
  if(status)fprintf(stderr,"stage 2 kind%X row%u Init status%d pc%X detail%X\n",row.type,rows[i],status,factory.frontier,factory.detail);
  C(!status&&original&&factory.count==i+1&&serial==i+1);
  gh_om_object *o=factory.objects+i;gh_actor_model *m;C(!gh_om_factory_model_at(&factory,o->handle,&m)&&m->native_identity==m&&m->root.bytes==o->view.bytes&&m->ready);
  C(o->stage==7&&o->view.original_vtable214==vt[i]&&w(o->view.bytes+0x214)==vt[i]&&!memcmp(o->view.alias_f0,row.bytes,12));
  if(graves){
   gh_om303_state *s=(gh_om303_state*)o->initialization;
   C(row.type==0x340+i&&s->stage==5&&s->common.hitarea_created&&s->segments==o->view.bytes+0x620);
   C(o->view.bytes[0x60c]==((i==1||i==4)?5:6)&&w(o->view.bytes+0x548)==0x10001);
   C(w(o->view.bytes+0x5ec)==17&&w(o->view.bytes+0x5f4)==0x002effff);
   const uint8_t *node;gh_collision_pair_shape shape;
   C(!gh_hitarea_node_at(&s->common.hitarea,0,&node,&shape));
  }else if(i<6){gh_om303_state *s=(gh_om303_state*)o->initialization;C(s->stage==5&&s->common.hitarea_created&&s->segments==o->view.bytes+0x620&&o->view.bytes[0x60c]==(i<4?7:9)&&w(o->view.bytes+0x548)==(i<4?0x10001u:0x320032u));
   const uint8_t *node;gh_collision_pair_shape shape;C(!gh_hitarea_node_at(&s->common.hitarea,0,&node,&shape));
   if(i>=4)C(s->sphere_created&&(w(s->common.hitarea.bytes)&1)&&((w(o->view.bytes+0x5b8)&0x180)==0x180)&&s->sphere_unit.bytes[0x46]==0x52&&w(s->sphere_unit.bytes+0x4c)==20);
  }else C(w(o->view.bytes+0x2f4)==0x30000&&w(o->view.bytes+0x668)==60);
  gh_object_move_request q={.handle=o->handle,.original_entry=move[i],.actor=o->view};
  for(unsigned neg=0;neg<4;neg++){
   gh_om_frame_state denied={0};if(neg==0)o->resource.source.generation++;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)o->view.bytes[0x2fe]^=1;
   C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.phase);
   if(neg==0)o->resource.source.generation--;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)o->view.bytes[0x2fe]^=1;
  }
  gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));const gh_game_mt mt=hitstate->random;
  gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
  if(moved)fprintf(stderr,"stage 2 row%u Move%d pc%X phase%u\n",rows[i],moved,frontier,frame.phase);
  C(!moved&&frame.complete&&frame.phase==8&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
  C(!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier));
  if(i>=6)C(o->view.bytes[0x664]==1&&o->view.bytes[0x665]==1&&!memcmp(o->view.bytes+0x490,o->view.alias_f0,12));
  if(!graves&&i==4){
   float player_position[3];memcpy(player_position,o->view.alias_f0,12);player_position[2]-=1;
   memcpy(player.alias_f0,player_position,12);memset(player.bytes+0x104,0,4);
   gh_game_action_buttons_reset_001f72c0(&actions);
   C(!gh_om_frame_next_call(&frame));
   C(!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete);
   C(actions.entries[0].flags&1u);C(actions.entries[0].priority==3&&actions.entries[0].life==0x1b&&actions.entries[0].unknown20==0x12&&!actions.entries[0].callback_id10&&!actions.entries[0].callback_argument&&!actions.entries[0].kind);
   C(!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&!(actions.entries[1].flags&1u));
   /* Exact radius2 excludes the boundary before any action publication. */
   gh_game_action_buttons_reset_001f72c0(&actions);player_position[2]-=1;memcpy(player.alias_f0,player_position,12);
   C(!gh_om_frame_next_call(&frame)&&!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&!(actions.entries[0].flags&1u));
   memset(player.alias_f0,0,12);
  }
 }
#ifndef GH_TEST_R206_STONE_VOICE
 if(graves){const gh_effect_release_bindings storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};check_r202_graves_break(disc,elf,elf_size,&factory,&room,&env,runtime,storage,&tables,&camera);}
#endif
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,
  .effects={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emitters,.emitter_bytes=0x26060}};
 for(unsigned i=0;i<object_count;i++){
  gh_om_object *o=factory.objects+i;const uint32_t handle=o->handle,flags=0xa0000002;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
  gh_room_pool_status status=gh_om_retire_0030f8b0(&retired,&rb,handle);
  if(status)fprintf(stderr,"stage 2 row%u retire%d pc%X prefix%u full%u\n",rows[i],status,retired.frontier,retired.prefix.stage,retired.stage);
  C(!status&&retired.stage==5&&!o->view.bytes&&!o->acquired&&!o->registered);
 }
 C(!pools.vectors[0].count&&!pools.vectors[3].count&&foreign.bytes[0x4a]);
 C(!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_hitarea_shapes_abort_object(&foreign,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 gh_effect_create_forget_on_owner_destroy(effects);
 free(effects);free(esp);free(emitters);free(core);for(unsigned i=0;i<file_count;i++)free(files[i]);free(raw);
 if(graves)puts("PASS R202 six grave models, hit areas, fragments, Move and full retirement");
 else puts("PASS R201 actual10 OMS:32B/32C/349/3B4 native model/hitarea Init,activePlCamera completeMove,40 owner negatives,10 genuine effect-aware mode3 retirements; excludes35A/359");
}

static void check_r201_35a(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 size_t rn;uint8_t *raw=load(disc,"st2/r201.dat",&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==30);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x201,&state)&&!gh_room_state_select_002bebc8(&prepare,0x201,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 const unsigned kinds[]={0x35a};const char *paths[]={"om/om5a.dat"};
 uint8_t *files[4];size_t sizes[4];for(unsigned i=0;i<1;i++){int added;files[i]=load(disc,paths[i],sizes+i);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],sizes[i],&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],sizes[i]));}
 gh_boot_work work={0};work.room=0x201;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate)&&!gh_game_enemy_reset_00290230(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;
 C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_hitarea_object foreign;int nonnull;C(!gh_hitarea_object_create_001fe218(hitstate,&player,0,&foreign,&nonnull,&frontier)&&nonnull);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment env={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,&room));
 uint32_t fog=0x123456;uint8_t serial=0;gh_game_action_buttons actions={0};gh_game_action_buttons_reset_001f72c0(&actions);
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,1));
 gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,25,&row)&&row.type==0x35a);
 gh_scene_placement_status created=gh_om_factory_create_record(&factory,&row,&original);
 if(created)fprintf(stderr,"R201 35A Init%d pc%X detail%X\n",created,factory.frontier,factory.detail);C(!created&&original&&factory.count==1);
 gh_om_object *o=factory.objects;gh_om35a_state *s=(gh_om35a_state*)o->initialization;gh_actor_model *m=&s->common.model;
 C(o->view.size==0x7a0&&o->stage==7&&s->stage==5&&m->native_identity==m&&m->ready&&o->view.original_vtable214==0x427e60&&w(o->view.bytes+0x548)==0x6f006fu);
 C(s->common.hitarea_created&&s->attack_created&&s->common.hitarea.group==2&&s->attack.group==1&&s->attack.bytes[0x46]==0x37&&w(s->attack.bytes+0x4c)==20&&s->common.geometry_state.box&&tables.pending_actor_count==1);
 const gh_actor_part *root;C(!gh_actor_model_part_at(m,0,&root));
 const uint8_t *node,*matrix;gh_collision_pair_shape sphere;
 C(!gh_hitarea_node_at(&s->common.hitarea,0,&node,&sphere)&&!gh_collision_pair_shape_source_matrix(&sphere,&matrix)&&matrix==root->bytes+0x80);
 gh_scene_dynamic_box_view box;C(!gh_scene_dynamic_box_view_at(&dynamic,s->common.geometry_state.box,&box)&&box.actor==&o->view&&box.matrix==o->view.bytes+0x80);
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables,.action_buttons=&actions};
 gh_object_move_request q={.handle=o->handle,.original_entry=0x1ac838,.actor=o->view};
 for(unsigned neg=0;neg<5;neg++){gh_om_frame_state denied={0};gh_object_move_request bad=q;
  if(neg==0)o->resource.source.generation++;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)o->view.bytes[0x2fe]^=1;if(neg==4)bad.handle++;
  C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.phase);
  if(neg==0)o->resource.source.generation--;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)o->view.bytes[0x2fe]^=1;
 }
 gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));const gh_game_mt mt=hitstate->random;
 for(unsigned tick=0;tick<24;tick++){
  if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
  if(moved)fprintf(stderr,"R201 35A tick%u Move%d pc%X phase%u special%u\n",tick,moved,frontier,frame.phase,frame.special_phase);
  C(!moved&&frame.complete&&frame.phase==8&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
 }
 C(!w(o->view.bytes+0x608)&&o->view.bytes[0x60c]==1&&w(o->view.bytes+0x604)==0x3f800000&&s->common.hitarea.bytes[0x49]);
 C(!gh_om35a_set_fix(s,1)&&o->view.bytes[0x60d]==1&&o->view.bytes[0x2f4]==3);
 C(!memcmp(o->view.bytes+0x490,o->view.alias_f0,12));
 float open_y;memcpy(&open_y,o->view.alias_f0+4,4);C(!gh_om35a_set_fix(s,1));float again;memcpy(&again,o->view.alias_f0+4,4);C(open_y==again);
 C(!gh_om_frame_next_call(&frame)&&!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete);
 C(!gh_om35a_set_mode_001ada88(s,1)&&w(o->view.bytes+0x600)==1&&o->view.bytes[0x60d]==1);
 C(!gh_om35a_set_fix(s,0)&&!o->view.bytes[0x60d]&&!o->view.bytes[0x2f4]);
 C(!gh_om35a_set_face_001adae8(s,0));
 for(unsigned tick=0;tick<52;tick++){C(!gh_om_frame_next_call(&frame)&&!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete);}
 C(!w(o->view.bytes+0x608)&&!o->view.bytes[0x60c]);
 /* New damage and the subsequent authored mechanical sequence stay strict. */
 C(!gh_om_frame_next_call(&frame));uint32_t contact=w(s->common.hitarea.bytes+0x60),hit=contact|1u;memcpy(s->common.hitarea.bytes+0x60,&hit,4);
 C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1aca7c);
 memcpy(s->common.hitarea.bytes+0x60,&contact,4);
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 uint32_t flags=0xa0000002;memcpy(o->view.bytes+0x250,&flags,4);const uint32_t handle=o->handle;gh_om300_full_retirement retired={0};
 C(gh_om_retire_0030f8b0(&retired,&rb,handle)==GH_POOL_UNSUPPORTED&&retired.frontier==0x12ecf0&&s->common.geometry_state.box);
 /* Actual room12ECF0 owns scene-box deletion, not the35A destructor. */
 C(!gh_scene_dynamic_room_quit_0012ecf0(&dynamic)&&!s->common.geometry_state.box&&!tables.pending_actor_count);
 C(!gh_om_retire_0030f8b0(&retired,&rb,handle)&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired);
 C(!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_hitarea_shapes_abort_object(&foreign,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(effects);free(esp);free(emitters);free(core);free(files[0]);free(raw);
 puts("PASS R201 real35A: full Init/hitarea+scene owners,24 completefade/idle Move calls,5 owner negatives,open/close/mode/fade setters,52 hide Moves,strict newdamage,real room12ECF0 then mode3 retirement; no mechanical reaction/audio claim");
}

#include "game_effects_trans.h"
#include "game_camera_projection.h"
#include "r201_359_trans_fixture.inc"
static uint32_t r201_359_effect_clock(void *raw){uint32_t *clock=raw;return ++*clock;}
static void check_r201_359(gh_disc *disc,const uint8_t *elf,size_t elf_size)
{
 size_t rn;uint8_t *raw=load(disc,"st2/r201.dat",&rn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==30);
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x201,&state)&&!gh_room_state_select_002bebc8(&prepare,0x201,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;
 C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 const unsigned kinds[]={0x359};const char *paths[]={"om/om59.dat"};
 uint8_t *files[4];size_t sizes[4];for(unsigned i=0;i<1;i++){int added;files[i]=load(disc,paths[i],sizes+i);C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],files[i],sizes[i],&added)&&added&&!gh_game_objects_set_file_extent(global,kinds[i],files[i],sizes[i]));}
 gh_boot_work work={0};gh_boot_work_system_start_0030b728(&work);work.room=0x201;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t frontier=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&frontier)&&!gh_game_object_pool_reset_001fdea8(hitstate)&&!gh_game_enemy_reset_00290230(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;
 C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_hitarea_object foreign;int nonnull;C(!gh_hitarea_object_create_001fe218(hitstate,&player,0,&foreign,&nonnull,&frontier)&&nonnull);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment env={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size),*esp=calloc(1,0x100180),*emitters=calloc(1,0x26060);
 gh_game_effects *effects=calloc(1,sizeof(*effects));C(effects&&esp&&emitters&&!gh_game_effects_initialize_00305a68(effects,esp,0x100180,emitters,0x26060,core,core_size,&room));
 uint32_t fog=0x123456;uint8_t serial=0;gh_game_action_buttons actions={0};gh_game_action_buttons_reset_001f72c0(&actions);
 gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,3));
 gh_om_runtime_create create={0};gh_om_object *o=NULL;
 C(!gh_om_factory_create_0030fa98(&factory,&create,0x359,0xffff,&o)&&o&&o->stage==4&&o->view.size==0xa00&&o->view.original_vtable214==0x427cf0);
 C(!o->initialization&&!w(o->view.bytes+0x9a0)&&w(o->view.bytes+0x9ec)==0x4e2&&w(o->view.bytes+0x9f0)==0x101);
 const uint32_t settings[]={1,3,1,0xb};memcpy(o->view.bytes+0x9ec,settings,16);
 /* RealR201 caller stops here until both native FX dependencies are supplied. */
 C(gh_om_factory_initialize_runtime_359(&factory,o,NULL)==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1a9fd4);
 gh_om359_state *s=(gh_om359_state*)o->initialization;gh_actor_model*m=&s->common.model;
 C(s->stage==14&&s->solid&&s->common.hitarea_created&&s->attack_created&&s->boxes[0]&&s->boxes[1]&&s->boxes[2]&&tables.pending_actor_count==3);
 C(w(o->view.bytes+0x548)==0x00c800c8u&&o->view.bytes[0x2f5]==0&&s->attack.bytes[0x46]==0x52&&w(s->attack.bytes+0x4c)==20);
 const gh_actor_part *p4,*p10;C(!gh_actor_model_part_at(m,4,&p4)&&!gh_actor_model_part_at(m,10,&p10));
 const uint8_t *node,*matrix;gh_collision_pair_shape shape;
 C(!gh_hitarea_node_at(&s->common.hitarea,0,&node,&shape)&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==p4->bytes+0x80);
 C(!gh_hitarea_node_at(&s->attack,0,&node,&shape)&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==p10->bytes+0x80);
 C(!gh_hitarea_node_at(&s->attack,1,&node,&shape)&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==p4->bytes+0x80);
 const gh_game_mt before=hitstate->random;const size_t used=gh_heap_used(heap);const gh_hitarea_object receiving=s->common.hitarea,attack=s->attack;
 for(unsigned repeat=0;repeat<2;repeat++)C(gh_om_factory_initialize_runtime_359(&factory,o,NULL)==GH_PLACE_UNSUPPORTED&&s->stage==14&&gh_heap_used(heap)==used&&tables.pending_actor_count==3&&!memcmp(&before,&hitstate->random,sizeof(before))&&!memcmp(&receiving,&s->common.hitarea,sizeof(receiving))&&!memcmp(&attack,&s->attack,sizeof(attack)));
 gh_effect_release_bindings storage={.effects=effects,.esp=esp,.emitters=emitters,.esp_bytes=0x100180,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=effects};
 gh_effects_frame_globals globals={0};gh_camera_envelope envelope={0};
 C(!gh_effects_frame_globals_from_elf(&globals,elf,elf_size)&&!gh_game_camera_envelope_from_elf(&envelope,elf,elf_size,&frontier));
 gh_effect_create_bindings fx={.storage=storage,.work=&work,.random=&hitstate->random,.model=m,.atan_coeff=envelope.atan_coeff};
 gh_scene_placement_status status=gh_om_factory_initialize_runtime_359(&factory,o,&fx);
 if(status)fprintf(stderr,"R201359 Init%d pc%X stage%u fx0pc%X fx1pc%X\n",status,factory.frontier,s->stage,s->init_effects[0].frontier,s->init_effects[1].frontier);
 C(!status&&s->stage==17&&s->init_effects[0].complete&&s->init_effects[1].complete&&s->init_effects[0].count==1&&s->init_effects[1].count==3&&w(o->view.bytes+0x2f4)==0x400);
 C(gh_om359_registered_owner(m,NULL)==o&&!gh_om359_init_effect_request(m,s->init_effects));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables,.action_buttons=&actions};
 gh_object_move_request q={.handle=o->handle,.original_entry=0x1aa188,.actor=o->view};
 gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));
 const gh_game_mt at_move=hitstate->random;
 for(unsigned tick=0;tick<3;tick++){if(tick)C(!gh_om_frame_next_call(&frame));gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
  if(moved)fprintf(stderr,"R201359 Move%u error%d pc%X special%u motionpc%X/detail%X\n",tick,moved,frontier,frame.special_phase,s->motion.frontier,s->motion.detail);
  C(!moved&&frame.complete&&frame.phase==8&&s->motion.complete&&s->motion.sequence_valid&&o->view.bytes[0x2f6]==1&&!memcmp(&at_move,&hitstate->random,sizeof(at_move)));
 }
 /* Actual1AA058 changes center only for originalactive ownB node. */
 float target_position[3];C(!gh_om359_target_position_001aa058(s,NULL,target_position)&&!memcmp(target_position,o->view.alias_f0,12));
 C(!gh_hitarea_object_set_active_001fd668(&s->common.hitarea,1,&frontier));
 uint8_t old_target[12];memcpy(old_target,o->view.bytes+0x630,12);
 C(gh_om359_target_position_001aa058(s,NULL,target_position)==GH_PLACE_UNSUPPORTED&&!memcmp(old_target,o->view.bytes+0x630,12));
 const uint8_t *target_node,*center;gh_collision_pair_shape target_shape;
 C(!gh_hitarea_node_at(&s->common.hitarea,0,&target_node,&target_shape)&&!gh_collision_pair_shape_position(&target_shape,&center));
 float expected_position[3];memcpy(expected_position,center,12);expected_position[1]-=2;float floor_y;memcpy(&floor_y,player.alias_f0+4,4);floor_y+=.5f;if(expected_position[1]<floor_y)expected_position[1]=floor_y;
 C(!gh_om359_target_position_001aa058(s,&player,target_position)&&!memcmp(expected_position,target_position,12)&&!memcmp(target_position,o->view.bytes+0x630,12));
 gh_player_target_bindings bindings359={.pools=m->pools,.player=&player,.elf=elf,.elf_bytes=elf_size};
 gh_player_target target359={o->handle,o->view};
 float acquired[3];
 C(!gh_player_throw_target_position(&bindings359,&target359,acquired,&frontier)&&!memcmp(acquired,expected_position,12));
 ++target359.handle;
 C(gh_player_throw_target_position(&bindings359,&target359,acquired,&frontier)==GH_PLAYER_TARGET_UNSUPPORTED&&frontier==0x1aa058);
 C(!gh_hitarea_object_set_active_001fd668(&s->common.hitarea,0,&frontier));
 for(unsigned neg=0;neg<5;neg++){gh_om_frame_state denied={0};gh_object_move_request bad=q;
  if(neg==0)o->resource.source.generation++;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=NULL;if(neg==3)o->view.bytes[0x2fe]^=1;if(neg==4)bad.handle++;
  C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.phase);
  if(neg==0)o->resource.source.generation--;if(neg==1)o->view.bytes[0x214]^=1;if(neg==2)m->native_identity=m;if(neg==3)o->view.bytes[0x2fe]^=1;
 }
 /* One actual init emitter seed and one ESP38 seed use the global MT. */
 gh_game_mt after_init=before;uint32_t draw;
 C(!gh_game_mt_next_0030f348(&after_init,&draw)&&!memcmp(&after_init,&hitstate->random,sizeof(after_init)));
 C(s->init_effects[1].request.selector==GH_EFFECT_SELECTOR_OM359&&s->init_effects[1].attachment_selector==&o->view);
 const gh_game_mt before_children=hitstate->random;
 const gh_esp_create_bindings children={.storage=storage,.random=&hitstate->random,.work=&work,
   .policy=GH_STATIC_BINARY32_REFERENCE,.globals=&globals,.atan_coeff=envelope.atan_coeff,.actors=&tables};
 for(unsigned i=0;i<4;i++){
  gh_effect_emitter_view source_view;C(!gh_effect_create_emitter_at(effects,i,&source_view)&&
    (i?gh_effect_registered_object_emitter_is_bound(effects,&source_view):gh_effect_registered_object_root_emitter_is_bound(effects,&source_view)));
  gh_esp_create_call child={0};gh_effect_esp_view particle;
  gh_effect_status status=gh_esp_create_begin_00300e30(&child,i,source_view.serial);
  if(!status)status=gh_game_esp_create_00300e30(&child,&children);
  if(status)fprintf(stderr,"359 child%u status%u pc%X stage%u\n",i,status,child.frontier,child.stage);
  C(!status&&child.complete&&child.allocated&&!gh_effect_create_esp_at(effects,child.slot,&particle)&&
    particle.type==(i?0:0x26)&&particle.actor==&o->view&&particle.selector==&o->view&&
    gh_effect_registered_object_esp_is_bound(effects,&particle));
  if(!i)C(w(particle.payload+0xf0)==0x44f880&&w(particle.payload+0x2b0)==0x41f00000&&
    w(particle.payload+0x2b8)==0x40400000&&w(particle.payload+0x2bc)==0x42200000&&w(particle.payload+0x2b4)==5);
  gh_esp_update_call update={0};const gh_esp_update_bindings step={.storage=storage,.work=&work,.globals=&globals,
    .atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.random=&hitstate->random};
  status=gh_game_esp_update_002fbed0(&update,&step,child.slot,child.serial);
  if(status)fprintf(stderr,"359 childMove%u status%u pc%X stage%u\n",i,status,update.frontier,update.stage);
  C(!status&&update.complete);
 }
 gh_game_mt after_children=before_children;C(!gh_game_mt_next_0030f348(&after_children,&draw)&&
   !memcmp(&after_children,&hitstate->random,sizeof(after_children)));
 check_r201_359_trans(effects,&storage,&work,hitstate,&camera,&tables,&globals,m,elf,elf_size,core,core_size);
 gh_effect_create_call forged={0};C(!gh_effect_create_r201_om359_begin(&forged,m,0xb));
 const uint32_t mask_before=w(emitters+0x26000);
 C(gh_game_effect_create_00306528(&forged,&fx)==GH_EFFECT_UNSUPPORTED&&forged.frontier==0x303a30&&
   w(emitters+0x26000)==mask_before&&!memcmp(&after_children,&hitstate->random,sizeof(after_children)));
 /* Real modes3/B/A are released before native owner abort, never pool-zeroed. */
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids,.effects=storage};
 uint32_t flags=0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
 const gh_game_mt before_pause=hitstate->random;
 for(unsigned retry=0;retry<2;retry++){
  C(gh_om_retire_0030f8b0(&retired,&rb,o->handle)==GH_POOL_UNSUPPORTED&&retired.frontier==0x306200&&
    o->view.bytes&&o->registered&&m->ready&&s->retire_effect==3&&!s->common.hitarea_created&&!s->attack_created&&
    !s->boxes[0]&&!s->boxes[1]&&!s->boxes[2]&&!memcmp(&before_pause,&hitstate->random,sizeof(before_pause)));
 }
 int live=0;C(!gh_effect_create_actor_has_live_refs(effects,&o->view,&live)&&live);
 gh_game_effects *baseline=calloc(1,sizeof(*baseline));uint8_t *baseline_esp=calloc(1,0x100180),*baseline_emitters=calloc(1,0x26060);
 gh_game_init_state *baseline_init=malloc(sizeof(*baseline_init));C(baseline&&baseline_esp&&baseline_emitters&&baseline_init);
 memcpy(baseline_init,hitstate,sizeof(*baseline_init));
 C(!gh_game_effects_initialize_00305a68(baseline,baseline_esp,0x100180,baseline_emitters,0x26060,core,core_size,&room));
 gh_effect_release_bindings baseline_storage={.effects=baseline,.esp=baseline_esp,.emitters=baseline_emitters,.esp_bytes=0x100180,.emitter_bytes=0x26060,.actor_match=gh_effect_create_actor_match,.context=baseline};
 gh_effects_frame_globals baseline_globals=globals;
 gh_game_scene_aux baseline_profile={0};uint32_t baseline_clock=0;gh_game_effects_frame baseline_frame={0};
 const gh_effects_frame_bindings baseline_bind={.storage=baseline_storage,.work=&work,.init=baseline_init,.current_player=&player,
   .globals=&baseline_globals,.profile=&baseline_profile,.clock=r201_359_effect_clock,.clock_context=&baseline_clock,
   .atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.actors=&tables};
 gh_game_scene_aux profile={0};uint32_t clock=0;gh_game_effects_frame effects_frame={0};
 const gh_effects_frame_bindings frame_bind={.storage=storage,.work=&work,.init=hitstate,.current_player=&player,
   .globals=&globals,.profile=&profile,.clock=r201_359_effect_clock,.clock_context=&clock,
   .atan_coeff=envelope.atan_coeff,.policy=GH_STATIC_BINARY32_REFERENCE,.camera=&camera,.actors=&tables};
 for(unsigned pass=0;live&&pass<6;pass++){
  gh_effect_status result=gh_game_effects_frame_update_0030f228(&effects_frame,&frame_bind);
  if(result)fprintf(stderr,"359 FX drain%u status%u pc%X stage%u emitter%u esp%u\n",pass,result,effects_frame.frontier,effects_frame.stage,effects_frame.emitter_index,effects_frame.esp_index);
  C(!result&&!gh_effect_create_actor_has_live_refs(effects,&o->view,&live));
  C(!gh_game_effects_frame_update_0030f228(&baseline_frame,&baseline_bind)&&
    !memcmp(&baseline_init->random,&hitstate->random,sizeof(hitstate->random)));
 }
 C(!live);gh_effect_create_forget_on_owner_destroy(baseline);
 free(baseline);free(baseline_esp);free(baseline_emitters);free(baseline_init);

 gh_room_pool_status retired_status=gh_om_retire_0030f8b0(&retired,&rb,o->handle);
 if(retired_status)fprintf(stderr,"R201359 retire%d pc%X prefix%u/%X stage%u\n",retired_status,retired.frontier,retired.prefix.stage,retired.prefix.frontier,retired.stage);
 C(!retired_status&&retired.stage==5&&!o->view.bytes&&!tables.pending_actor_count&&gh_collision_solid_units_empty(&solids));
 C(!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 gh_effect_create_forget_on_owner_destroy(effects);

 C(!gh_hitarea_shapes_abort_object(&foreign,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier)&&!gh_collision_pairs_release(&pairs));free(hitstate);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
 free(effects);free(esp);free(emitters);free(core);free(files[0]);free(raw);
 puts("PASS R201 runtime359: actualresource/constructor/fullInit twoFX, realB/A/solid/3boxes,missingFX retry,3 completeunparentedidle Move calls,5ownernegatives,nativeESP38/3sprites Move/typedB/MTambientcomparison/FXdrain/fullmode3retire; noattached/combat claim");
}

/* Actual R205 OMS0 bit2E80 selects40F. 310F74 ->312548 ->314390,
 * genuine base600 cOm/428A20; not similarly numbered hinged cOm0F. */
static void check_r205_40f(gh_disc*disc,const uint8_t*elf,size_t elf_size)
{
 size_t rn,fn;uint8_t*raw=load(disc,"st2/r205.dat",&rn),*file=load(disc,"ol/ol0f.dat",&fn);
 gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==18&&placement.version==3);
 gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,0,&row)&&row.type==0x40f&&(row.bytes[0x2e]&0x80)&&!memcmp(row.bytes+0x30,"dr_01",6));
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x205,&state)&&!gh_room_state_select_002bebc8(&prepare,0x205,0,&room_state));
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(24*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 int added;C(!gh_game_objects_add_pinned_001fece0(global,0x40f,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x40f,file,fn));
 gh_boot_work work={0};work.room=0x205;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&pc)&&!gh_game_object_pool_reset_001fdea8(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_hitarea_object foreign;int present;C(!gh_hitarea_object_create_001fe218(hitstate,&player,0,&foreign,&present,&pc)&&present);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment environment={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 uint32_t fog=0x123456;uint8_t serial=0;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,1));
 gh_om_placement_record wrong=row;wrong.type=0x30f;
 C(gh_om_factory_create_record(&factory,&wrong,&original)==GH_PLACE_UNSUPPORTED&&!factory.count&&!serial&&!factory.objects->allocation.pointer);
 C(!gh_om_factory_create_record(&factory,&row,&original)&&original&&factory.count==1&&serial==1);
 gh_om_object*o=factory.objects;gh_actor_model*m=&o->initialization->model;
 C(o->stage==7&&o->registered&&o->acquired&&!o->runtime_created&&o->view.size==0x600&&o->view.original_vtable214==0x428a20&&w(o->view.bytes+0x214)==0x428a20&&o->initialization->stage==3&&m->native_identity==m&&m->ready&&m->parts_ready&&!o->initialization->hitarea_created&&!tables.pending_actor_count);
 C(!memcmp(o->view.alias_f0,row.bytes,12)&&!memcmp(o->view.bytes+0x538,row.bytes+0x30,8)&&!memcmp(o->view.bytes+0x540,row.bytes+0x38,8)&&!(w(o->view.bytes+0x250)&0x10000)&&gh_om_retire_entry(0x40f)==0x1b6f38);
 gh_object_move_request q={.handle=o->handle,.original_entry=0x1b7168,.actor=o->view};
 for(unsigned n=0;n<6;n++){gh_om_frame_state denied={0};gh_object_move_request bad=q;uint8_t before[0x600];memcpy(before,o->view.bytes,sizeof(before));
  if(n==0)bad.handle++;if(n==1)bad.original_entry=0x18f0a0;if(n==2)o->view.bytes[0x214]^=1;if(n==3)o->resource.source.generation++;if(n==4)m->native_identity=NULL;if(n==5)o->view.bytes[0x2fe]^=1;
  C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&pc)!=GH_OBJSTEP_OK&&!denied.phase);
  if(n==2)o->view.bytes[0x214]^=1;if(n==3)o->resource.source.generation--;if(n==4)m->native_identity=m;if(n==5)o->view.bytes[0x2fe]^=1;C(!memcmp(before,o->view.bytes,sizeof(before)));
 }
 gh_om_frame_state frame={0};C(!gh_om_frame_bind_environment(&frame,&environment));const gh_game_mt mt=hitstate->random;
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};const int original_round=fegetround();
 for(unsigned n=0;n<4;n++){C(!fesetround(modes[n]));for(unsigned j=0;j<4;j++){
  if(n||j)C(!gh_om_frame_next_call(&frame));gh_object_step_status result=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(result)fprintf(stderr,"R20540F Move%d pc%X phase%u\n",result,pc,frame.phase);
  C(!result&&frame.complete&&frame.phase==8&&fegetround()==modes[n]&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
 }}C(!fesetround(original_round));
 /* 1B7168 has no state table: a different2F4 byte must not select30F AI. */
 o->view.bytes[0x2f4]=0xff;C(!gh_om_frame_next_call(&frame)&&!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete);o->view.bytes[0x2f4]=0;
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 uint32_t flags=0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
 gh_room_pool_status result=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(result)fprintf(stderr,"R20540F retire%d pc%X prefix%u/%X\n",result,retired.frontier,retired.prefix.stage,retired.prefix.frontier);
 C(!result&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired&&foreign.bytes[0x49]&&!tables.pending_actor_count&&gh_collision_solid_units_empty(&solids));
 C(!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_hitarea_shapes_abort_object(&foreign,&pc)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&pc)&&!gh_game_object_pool_release_001fdfa8(hitstate,&pc)&&!gh_collision_pairs_release(&pairs));free(hitstate);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);
 puts("PASS R205 actual OMS0 40F/dr_01 +ol0f: truebase600 Init,registered resource/model,16 completeMove across4FEnv,6ownerrejects,noMT/state-dispatch,foreignowner-preserving fullmode3 cleanup; not30F/40C");
}

#include "game_om3b5.h"
#include "r205_3b5_fixture.inc"
/* Actual R203 OMS0 flag_01,40C:35 point cloth, not static40F. */
static void check_r203_room_wind(gh_om_factory*factory,gh_om_object*o,gh_boot_work*work)
{
 gh_om041c_state*flag=(gh_om041c_state*)o->initialization;uint8_t initial[35*0x50];memcpy(initial,o->view.bytes+0x600,sizeof(initial));
 gh_game_mt mt,expected;gh_game_mt_seed_0030f2b0(&mt,5489);expected=mt;
 float state[4]={1,0,0,0};uint32_t pc=1;
 /* Missing named flag returns before reading countdown or drawing RNG. */
 o->view.bytes[0x538]^=1;float untouched[4];memcpy(untouched,state,sizeof(state));
 C(!gh_r203_move_flag_wind_00000620(work,state,factory,&mt,NULL,NULL,&pc)&&!pc&&!memcmp(state,untouched,sizeof(state))&&!memcmp(&mt,&expected,sizeof(mt)));o->view.bytes[0x538]^=1;
 for(unsigned bad=0;bad<5;++bad){
  if(bad==0)o->source.type=0x40f;if(bad==1)o->view.bytes[0x214]^=1;if(bad==2)o->resource.source.generation++;if(bad==3)o->initialization->model.native_identity=NULL;if(bad==4)o->view.bytes[0x2fe]^=1;
  C(gh_r203_move_flag_wind_00000620(work,state,factory,&mt,NULL,NULL,&pc)!=GH_R003_OK&&!memcmp(state,untouched,sizeof(state))&&!memcmp(&mt,&expected,sizeof(mt))&&!memcmp(initial,o->view.bytes+0x600,sizeof(initial)));
  if(bad==0)o->source.type=0x40c;if(bad==1)o->view.bytes[0x214]^=1;if(bad==2)o->resource.source.generation--;if(bad==3)o->initialization->model.native_identity=&o->initialization->model;if(bad==4)o->view.bytes[0x2fe]^=1;
 }
 /* Original Init only writes timer1/phase0: speed/amplitude are ignored while waiting. */
 const uint32_t poison[4]={0x3f800000,0,0x7fc00000,0x7fc00001};memcpy(state,poison,sizeof(state));
 const int saved_round=fegetround();C(!fesetround(FE_TOWARDZERO));volatile float countdown=1.0f-0x1.111112p-5f;
 C(!gh_r203_move_flag_wind_00000620(work,state,factory,&mt,NULL,NULL,&pc)&&!pc&&state[0]==countdown&&!memcmp(state+1,poison+1,12)&&!memcmp(&mt,&expected,sizeof(mt)));
 /* Expiry initializes two scalars, performs no wind, and consumes exactly two MT words. */
 state[0]=0x1.111112p-5f;uint32_t draw;C(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_game_mt_next_0030f348(&expected,&draw));
 C(!gh_r203_move_flag_wind_00000620(work,state,factory,&mt,NULL,NULL,&pc)&&!pc&&!state[0]&&!state[1]&&state[2]>=.003f&&state[2]<=.01f&&state[3]>=.1f&&state[3]<=.32f&&!memcmp(&mt,&expected,sizeof(mt))&&!memcmp(initial,o->view.bytes+0x600,sizeof(initial)));
 /* Negative cosine is clamped before the shared wind leaf, with no extra RNG. */
 C(!gh_r203_move_flag_wind_00000620(work,state,factory,&mt,NULL,NULL,&pc)&&!pc&&state[1]==state[2]&&!memcmp(&mt,&expected,sizeof(mt))&&!memcmp(initial,o->view.bytes+0x600,sizeof(initial)));
 const int rounds[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned mode=0;mode<4;++mode){
  memcpy(o->view.bytes+0x600,initial,sizeof(initial));float center[3],direction[3]={0,0,1};memcpy(center,o->view.alias_f0,12);
  C(!fesetround(FE_TONEAREST));center[1]+=2.5f;center[2]+=-.2f;
  float cosine;C(!gh_id_cos_reference_001f7fb8(0,&cosine));C(!fesetround(FE_TOWARDZERO));volatile float strength=.2f*cosine;
  C(!gh_om041c_add_wind_002ae218(flag,center,direction,1.7f,strength));uint8_t expected_points[sizeof(initial)];memcpy(expected_points,o->view.bytes+0x600,sizeof(initial));
  unsigned affected=0;for(unsigned i=0;i<35;++i)if(memcmp(initial+i*0x50+0x10,expected_points+i*0x50+0x10,12))++affected;C(affected>0);
  memcpy(o->view.bytes+0x600,initial,sizeof(initial));state[0]=0;state[1]=.5f;state[2]=.003f;state[3]=.2f;
  C(!fesetround(rounds[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_INVALID));int exceptions=fetestexcept(FE_ALL_EXCEPT);
  C(!gh_r203_move_flag_wind_00000620(work,state,factory,&mt,NULL,NULL,&pc)&&!pc&&fegetround()==rounds[mode]&&fetestexcept(FE_ALL_EXCEPT)==exceptions&&!memcmp(expected_points,o->view.bytes+0x600,sizeof(initial))&&!memcmp(&mt,&expected,sizeof(mt)));
 }
 /* A real native SetEuler rotates both the cloth and source wind geometry.
  * Yaw pi/2 sends +Z to +X, and local -.2Z to -.2X. */
 float authored_angles[3];memcpy(authored_angles,o->view.bytes+0x100,12);const float quarter_turn[3]={0,0x1.921fb6p+0f,0};
 C(!gh_om40c_set_euler_00171a70(flag,quarter_turn));uint8_t rotated_initial[sizeof(initial)];memcpy(rotated_initial,o->view.bytes+0x600,sizeof(initial));
 float rotated_center[3],rotated_direction[3]={1,0,0};memcpy(rotated_center,o->view.alias_f0,12);C(!fesetround(FE_TONEAREST));rotated_center[0]+=-.2f;rotated_center[1]+=2.5f;
 float rotated_cosine;C(!gh_id_cos_reference_001f7fb8(0,&rotated_cosine));C(!fesetround(FE_TOWARDZERO));volatile float rotated_strength=.2f*rotated_cosine;
 C(!gh_om041c_add_wind_002ae218(flag,rotated_center,rotated_direction,1.7f,rotated_strength));uint8_t rotated_expected[sizeof(initial)];memcpy(rotated_expected,o->view.bytes+0x600,sizeof(initial));
 unsigned rotated_affected=0;for(unsigned i=0;i<35;++i)if(memcmp(rotated_initial+i*0x50+0x10,rotated_expected+i*0x50+0x10,12))++rotated_affected;C(rotated_affected>0);
 memcpy(o->view.bytes+0x600,rotated_initial,sizeof(initial));state[0]=0;state[1]=.5f;state[2]=.003f;state[3]=.2f;
 C(!gh_r203_move_flag_wind_00000620(work,state,factory,&mt,NULL,NULL,&pc)&&!pc&&!memcmp(rotated_expected,o->view.bytes+0x600,sizeof(initial))&&!memcmp(&mt,&expected,sizeof(mt)));
 C(!gh_om40c_set_euler_00171a70(flag,authored_angles));
 /* Completed pulse draws exactly one wait duration [1,6], then only subtracts1/30. */
 memcpy(o->view.bytes+0x600,initial,sizeof(initial));state[0]=0;state[1]=1;state[2]=.003f;state[3]=.2f;
 C(!gh_game_mt_next_0030f348(&expected,&draw));C(!gh_r203_move_flag_wind_00000620(work,state,factory,&mt,NULL,NULL,&pc)&&!pc&&state[0]>=1&&state[0]<=6&&state[1]>1&&!memcmp(&mt,&expected,sizeof(mt)));
 float waiting=state[0];C(!gh_r203_move_flag_wind_00000620(work,state,factory,&mt,NULL,NULL,&pc)&&!pc&&state[0]<waiting&&!memcmp(&mt,&expected,sizeof(mt)));
 /* Full natural cycle from actual Init scalars, independent RNG-count receipt. */
 gh_game_mt_seed_0030f2b0(&mt,5489);expected=mt;state[0]=1;state[1]=0;state[2]=state[3]=0;unsigned starts=0,ends=0;
 for(unsigned tick=0;tick<1200;++tick){const float old=state[0];C(!gh_r203_move_flag_wind_00000620(work,state,factory,&mt,NULL,NULL,&pc)&&!pc);if(old>0&&state[0]<=0)++starts;else if(old<=0&&state[0]>0)++ends;}
 C(starts>=2&&ends>=1);for(unsigned i=0;i<2*starts+ends;++i)C(!gh_game_mt_next_0030f348(&expected,&draw));C(!memcmp(&mt,&expected,sizeof(mt)));
 memcpy(o->view.bytes+0x600,initial,sizeof(initial));C(!fesetround(saved_round));
 puts("PASS real R203 flag_01 REL620 wind: timer/2+1 globalMT,1200 natural ticks,exact shared-cloth forces,4FEnv preservation,missing flag/5owner negatives; no auxRNG");
}

static void check_r203_40c(gh_disc*disc,const uint8_t*elf,size_t elf_size)
{
 size_t rn,fn;uint8_t*raw=load(disc,"st2/r203.dat",&rn),*file=load(disc,"ol/ol0c.dat",&fn);
 gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==17&&placement.version==3);
 gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,0,&row)&&row.type==0x40c&&(row.bytes[0x2e]&0x80)&&!memcmp(row.bytes+0x30,"flag_01",8));
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x203,&state)&&!gh_room_state_select_002bebc8(&prepare,0x203,0,&room_state));
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(24*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 int added;C(!gh_game_objects_add_pinned_001fece0(global,0x40c,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x40c,file,fn));
 gh_boot_work work={0};work.room=0x203;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&pc)&&!gh_game_object_pool_reset_001fdea8(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_hitarea_object foreign;int present;C(!gh_hitarea_object_create_001fe218(hitstate,&player,0,&foreign,&present,&pc)&&present);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment environment={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 uint32_t fog=0x123456;uint8_t serial=0;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,4));
 uint8_t no_prefix[64];memcpy(no_prefix,row.bytes,64);no_prefix[0x2e]&=0x7f;
 gh_om_scene_placements altered=placement;altered.entries.bytes=no_prefix;altered.entries.size=64;altered.count=1;
 gh_om_placement_record wrong;C(!gh_om_scene_record_at(&altered,0,&wrong)&&wrong.type==0x30c&&row.type==0x40c&&!factory.count&&!serial);
 C(!gh_om_factory_create_record(&factory,&row,&original)&&original&&factory.count==1&&serial==1);
 gh_om_object*o=factory.objects;gh_om041c_state*cloth=(gh_om041c_state*)o->initialization;gh_actor_model*m=&cloth->common.model;
 C(o->stage==7&&o->registered&&o->acquired&&!o->runtime_created&&o->view.size==GH_OM40C_BYTES&&o->view.original_vtable214==0x420ca0&&w(o->view.bytes+0x214)==0x420ca0&&cloth->initialized&&cloth->common.stage==3&&m->native_identity==m&&m->ready&&m->parts_ready&&!o->initialization->hitarea_created&&!tables.pending_actor_count);
 C(!memcmp(o->view.alias_f0,row.bytes,12)&&!memcmp(o->view.bytes+0x538,row.bytes+0x30,8)&&!memcmp(o->view.bytes+0x540,row.bytes+0x38,8)&&!(w(o->view.bytes+0x250)&0x10000)&&gh_om_retire_entry(0x40c)==0x1710f0);
 gh_object_move_request q={.handle=o->handle,.original_entry=0x171200,.actor=o->view};
 for(unsigned n=0;n<6;n++){gh_om_frame_state denied={0};gh_object_move_request bad=q;uint8_t before[GH_OM40C_BYTES];memcpy(before,o->view.bytes,sizeof(before));
  if(n==0)bad.handle++;if(n==1)bad.original_entry=0x1b7168;if(n==2)o->view.bytes[0x214]^=1;if(n==3)o->resource.source.generation++;if(n==4)m->native_identity=NULL;if(n==5)o->view.bytes[0x2fe]^=1;
  C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&pc)!=GH_OBJSTEP_OK&&!denied.phase);
  if(n==2)o->view.bytes[0x214]^=1;if(n==3)o->resource.source.generation--;if(n==4)m->native_identity=m;if(n==5)o->view.bytes[0x2fe]^=1;C(!memcmp(before,o->view.bytes,sizeof(before)));
 }
 check_r203_room_wind(&factory,o,&work);
 C(m->part_count==35&&w(o->view.bytes+0x1ae0)==4&&w(o->view.bytes+0x1ae4)==6&&w(o->view.bytes+0x1ae8)==106);
 float total_mass=0;for(unsigned i=0;i<35;i++){float mass;const uint8_t*p=o->view.bytes+0x600+i*0x50;memcpy(&mass,p+0x40,4);total_mass+=mass;C(isfinite(mass)&&mass>0&&w(p+0xc)==0x3f800000);}
 C(fabsf(total_mass-5)<.00001f);
 gh_motion_ik_globals ik={0};C(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size));
 const float canonical_rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&canonical_rate,.ik_globals=&ik,.solids=&solids,.scene_tables=&tables};
 gh_om_frame_state frame={0};C(!gh_om_frame_bind_environment(&frame,&environment));const gh_game_mt mt=hitstate->random;
 uint8_t before_dependency[GH_OM40C_BYTES];memcpy(before_dependency,o->view.bytes,sizeof(before_dependency));
 C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x15a190&&!memcmp(before_dependency,o->view.bytes,sizeof(before_dependency)));
 C(!gh_om_frame_bind_runtime(&frame,&runtime));

 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};const int original_round=fegetround();
 for(unsigned n=0;n<4;n++){C(!fesetround(modes[n]));for(unsigned j=0;j<4;j++){
  if(n||j)C(!gh_om_frame_next_call(&frame));gh_object_step_status result=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(result)fprintf(stderr,"R20340C Move%d pc%X phase%u\n",result,pc,frame.phase);
  C(!result&&frame.complete&&frame.phase==8&&fegetround()==modes[n]&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
 }}C(!fesetround(original_round));
 /* Late missing opacity dependency must not integrate cloth again. */
 gh_om_frame_state retry={0};C(!gh_om_frame_bind_runtime(&retry,&runtime));
 C(gh_om_frame_move(&retry,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x2db6b0&&retry.special_phase==2);
 uint8_t integrated[35*0x50];memcpy(integrated,o->view.bytes+0x600,sizeof(integrated));
 for(unsigned i=0;i<2;i++)C(gh_om_frame_move(&retry,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&!memcmp(integrated,o->view.bytes+0x600,sizeof(integrated)));
 C(!gh_om_frame_bind_environment(&retry,&environment)&&!gh_om_frame_move(&retry,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&retry.complete&&!memcmp(integrated,o->view.bytes+0x600,sizeof(integrated)));
 /* Original shared2AE218 reaches point34; avoid a 32bit host mask. */
 uint8_t*last=o->view.bytes+0x600+34*0x50;C(!last[0x48]);float center34[3],before34;memcpy(center34,last,12);memcpy(&before34,last+0x18,4);
 const float wind34[]={0,0,1};C(!gh_om041c_add_wind_002ae218(cloth,center34,wind34,.1f,.5f));
 float after34;memcpy(&after34,last+0x18,4);C(after34==before34+.5f&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
 /* Unknown R0 dispatch retains its actual original frontier. */
 o->view.bytes[0x2f4]=0xff;C(!gh_om_frame_next_call(&frame)&&gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x171200);o->view.bytes[0x2f4]=0;
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 uint32_t flags=0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
 gh_room_pool_status result=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(result)fprintf(stderr,"R20340C retire%d pc%X prefix%u/%X\n",result,retired.frontier,retired.prefix.stage,retired.prefix.frontier);
 C(!result&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired&&foreign.bytes[0x49]&&!tables.pending_actor_count&&gh_collision_solid_units_empty(&solids));
 /* The three real R203 shelves already share the recovered33F path. */
 size_t shelf_size;uint8_t*shelf_file=load(disc,"om/om3f.dat",&shelf_size);
 C(!gh_game_objects_add_pinned_001fece0(global,0x33f,shelf_file,shelf_size,&added)&&added&&!gh_game_objects_set_file_extent(global,0x33f,shelf_file,shelf_size));
 for(unsigned i=14;i<17;i++){
  gh_om_placement_record shelf_row;C(!gh_om_scene_record_at(&placement,i,&shelf_row)&&shelf_row.type==0x33f);
  gh_scene_placement_status e=gh_om_factory_create_record(&factory,&shelf_row,&original);
  if(e)fprintf(stderr,"R20333F row%u Init%d pc%X\n",i,e,factory.frontier);
  C(!e&&original);gh_om_object*shelf=factory.objects+factory.count-1;
  C(shelf->view.size==0xb40&&shelf->view.original_vtable214==0x4267f8&&shelf->initialization->hitarea_created&&w(shelf->view.bytes+0x548)==0x00010001u);
  gh_object_move_request move={.handle=shelf->handle,.original_entry=0x19f378,.actor=shelf->view};gh_om_frame_state shelf_frame={0};
  C(!gh_om_frame_bind_runtime(&shelf_frame,&runtime)&&!gh_om_frame_bind_environment(&shelf_frame,&environment));
  for(unsigned tick=0;tick<2;tick++){if(tick)C(!gh_om_frame_next_call(&shelf_frame));gh_object_step_status r=gh_om_frame_move(&shelf_frame,&factory,&move,&work,GH_STATIC_BINARY32_REFERENCE,&pc);
   if(r)fprintf(stderr,"R20333F row%u Move%d pc%X\n",i,r,pc);C(!r&&shelf_frame.complete&&shelf_frame.phase==8&&!memcmp(&mt,&hitstate->random,sizeof(mt)));}
  memcpy(shelf->view.bytes+0x250,&flags,4);gh_om300_full_retirement clean={0};C(!gh_om_retire_0030f8b0(&clean,&rb,shelf->handle)&&clean.stage==5&&!shelf->view.bytes&&foreign.bytes[0x49]);
 }
 C(factory.count==4&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_hitarea_shapes_abort_object(&foreign,&pc)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&pc)&&!gh_game_object_pool_release_001fdfa8(hitstate,&pc)&&!gh_collision_pairs_release(&pairs));free(hitstate);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(shelf_file);free(raw);
 puts("PASS R203 actual OMS0 40C/flag_01 +ol0c:35points106springs/35bones,16complete4FEnvMove,6ownerrejects,missingIK+lateopacityretry/noMT,foreignowner-preserving fullmode3cleanup; three actual R20333F shelves Init/2Moves/retire");
}

/* Real R206 switch placements: original3106BC ->312548 ->314390,
 * genuine base600 cOm/428A20, independently authenticating both OMS rows. */
static void check_r206_sw_one(gh_disc*disc,const uint8_t*elf,size_t elf_size,unsigned row_index)
{
 size_t rn,fn;uint8_t*raw=load(disc,"st2/r206.dat",&rn),*file=load(disc,"om/om4e.dat",&fn);
 gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==18&&placement.version==3);
 gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,row_index,&row)&&row.type==0x34e&&!(row.bytes[0x2e]&0x80)&&!memcmp(row.bytes+0x30,row_index==7?"sw_1":"sw_2",5));
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x206,&state)&&!gh_room_state_select_002bebc8(&prepare,0x206,0,&room_state));
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(24*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 int added;C(!gh_game_objects_add_pinned_001fece0(global,0x34e,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x34e,file,fn));
 gh_boot_work work={0};work.room=0x206;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&pc)&&!gh_game_object_pool_reset_001fdea8(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_hitarea_object foreign;int present;C(!gh_hitarea_object_create_001fe218(hitstate,&player,0,&foreign,&present,&pc)&&present);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment environment={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 uint32_t fog=0x123456;uint8_t serial=0;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,1));
 gh_om_placement_record wrong=row;wrong.type=0x30f;
 C(gh_om_factory_create_record(&factory,&wrong,&original)==GH_PLACE_UNSUPPORTED&&!factory.count&&!serial&&!factory.objects->allocation.pointer);
 C(!gh_om_factory_create_record(&factory,&row,&original)&&original&&factory.count==1&&serial==1);
 gh_om_object*o=factory.objects;gh_actor_model*m=&o->initialization->model;
 C(o->stage==7&&o->registered&&o->acquired&&!o->runtime_created&&o->view.size==0x600&&o->view.original_vtable214==0x428a20&&w(o->view.bytes+0x214)==0x428a20&&o->initialization->stage==3&&m->native_identity==m&&m->ready&&m->parts_ready&&!o->initialization->hitarea_created&&!tables.pending_actor_count);
 C(!memcmp(o->view.alias_f0,row.bytes,12)&&!memcmp(o->view.bytes+0x538,row.bytes+0x30,8)&&!memcmp(o->view.bytes+0x540,row.bytes+0x38,8)&&!(w(o->view.bytes+0x250)&0x10000)&&gh_om_retire_entry(0x34e)==0x1b6f38);
 gh_object_move_request q={.handle=o->handle,.original_entry=0x1b7168,.actor=o->view};
 for(unsigned n=0;n<6;n++){gh_om_frame_state denied={0};gh_object_move_request bad=q;uint8_t before[0x600];memcpy(before,o->view.bytes,sizeof(before));
  if(n==0)bad.handle++;if(n==1)bad.original_entry=0x18f0a0;if(n==2)o->view.bytes[0x214]^=1;if(n==3)o->resource.source.generation++;if(n==4)m->native_identity=NULL;if(n==5)o->view.bytes[0x2fe]^=1;
  C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&pc)!=GH_OBJSTEP_OK&&!denied.phase);
  if(n==2)o->view.bytes[0x214]^=1;if(n==3)o->resource.source.generation--;if(n==4)m->native_identity=m;if(n==5)o->view.bytes[0x2fe]^=1;C(!memcmp(before,o->view.bytes,sizeof(before)));
 }
 gh_om_frame_state frame={0};C(!gh_om_frame_bind_environment(&frame,&environment));const gh_game_mt mt=hitstate->random;
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};const int original_round=fegetround();
 for(unsigned n=0;n<4;n++){C(!fesetround(modes[n]));for(unsigned j=0;j<4;j++){
  if(n||j)C(!gh_om_frame_next_call(&frame));gh_object_step_status result=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(result)fprintf(stderr,"R20634E Move%d pc%X phase%u\n",result,pc,frame.phase);
  C(!result&&frame.complete&&frame.phase==8&&fegetround()==modes[n]&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
 }}C(!fesetround(original_round));
 /* 1B7168 has no state table: a different2F4 byte must not select30F AI. */
 o->view.bytes[0x2f4]=0xff;C(!gh_om_frame_next_call(&frame)&&!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete);o->view.bytes[0x2f4]=0;
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 uint32_t flags=0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
 gh_room_pool_status result=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(result)fprintf(stderr,"R20634E retire%d pc%X prefix%u/%X\n",result,retired.frontier,retired.prefix.stage,retired.prefix.frontier);
 C(!result&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired&&foreign.bytes[0x49]&&!tables.pending_actor_count&&gh_collision_solid_units_empty(&solids));
 C(!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_hitarea_shapes_abort_object(&foreign,&pc)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&pc)&&!gh_game_object_pool_release_001fdfa8(hitstate,&pc)&&!gh_collision_pairs_release(&pairs));free(hitstate);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);
 puts("PASS real R20634E switch: base600 Init/16 complete Moves/6 owner negatives/noMT/foreign-owner preserving mode3");
}

static void check_r206_switches(gh_disc*d,const uint8_t*e,size_t n){check_r206_sw_one(d,e,n,7);check_r206_sw_one(d,e,n,8);}

static uint16_t r206_half(const uint8_t*p){uint16_t v;memcpy(&v,p,2);return v;}
/* Real R206 switch placements: actual35E/35F native constructors/Init and their certified cold states. */
#ifdef GH_TEST_R206_STONE_VOICE
#include "r206_stone_voice_fixture.inc"
#endif
#include "r206_stone_motion_fixture.inc"
static void check_r206_mechanism_one(gh_disc*disc,const uint8_t*elf,size_t elf_size,unsigned row_index)
{
 const unsigned kind=row_index==14?0x35f:0x35e;const uint32_t vt=kind==0x35e?0x428160:0x428228;
 size_t rn,fn;uint8_t*raw=load(disc,"st2/r206.dat",&rn),*file=load(disc,kind==0x35e?"om/om5e.dat":"om/om5f.dat",&fn);
 gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==18&&placement.version==3);
 gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,row_index,&row)&&row.type==kind&&!(row.bytes[0x2e]&0x80)&&!memcmp(row.bytes+0x30,row_index==12?"st_1":row_index==13?"st_2":"door_1",5));
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x206,&state)&&!gh_room_state_select_002bebc8(&prepare,0x206,0,&room_state));
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(24*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 int added;C(!gh_game_objects_add_pinned_001fece0(global,kind,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(global,kind,file,fn));
 gh_boot_work work={0};work.room=0x206;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&pc)&&!gh_game_object_pool_reset_001fdea8(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_hitarea_object foreign;int present;C(!gh_hitarea_object_create_001fe218(hitstate,&player,0,&foreign,&present,&pc)&&present);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment environment={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 uint32_t fog=0x123456;uint8_t serial=0;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,1));
 gh_om_placement_record wrong=row;wrong.type=0x30f;
 C(gh_om_factory_create_record(&factory,&wrong,&original)==GH_PLACE_UNSUPPORTED&&!factory.count&&!serial&&!factory.objects->allocation.pointer);
 /* Real late Init frontier: model/registry and earlier owned shapes survive. */
 if(kind==0x35e)init.solids=NULL;else init.dynamic=NULL;
 C(gh_om_factory_create_record(&factory,&row,&original)==GH_PLACE_UNSUPPORTED&&!original&&!factory.count&&serial==1&&factory.objects->registered);
 const void *pending=factory.objects->view.bytes;const uint32_t pending_handle=factory.objects->handle;
 if(kind==0x35e){C(factory.frontier==0x1346f8&&((gh_om35ef_state*)factory.objects->initialization)->stage==2&&factory.objects->initialization->hitarea_created);init.solids=&solids;}
 else{C(factory.frontier==0x1bda00&&((gh_om35ef_state*)factory.objects->initialization)->stage==1);init.dynamic=&dynamic;}
 C(!gh_om_factory_create_record(&factory,&row,&original)&&original&&factory.count==1&&serial==1&&factory.objects->view.bytes==pending&&factory.objects->handle==pending_handle);
 gh_om_object*o=factory.objects;gh_actor_model*m=&o->initialization->model;
 C(o->stage==7&&o->registered&&o->acquired&&!o->runtime_created&&o->view.size==(kind==0x35e?0x630u:0x780u)&&o->view.original_vtable214==vt&&w(o->view.bytes+0x214)==vt&&o->initialization->stage==3&&m->native_identity==m&&m->ready&&m->parts_ready&&((gh_om35ef_state*)o->initialization)->stage==5&&o->initialization->hitarea_created==(kind==0x35e)&&tables.pending_actor_count==(kind==0x35f));
 C(!memcmp(o->view.alias_f0,row.bytes,12)&&!memcmp(o->view.bytes+0x538,row.bytes+0x30,8)&&!memcmp(o->view.bytes+0x540,row.bytes+0x38,8)&&!(w(o->view.bytes+0x250)&0x10000)&&gh_om_retire_entry(kind)==(kind==0x35e?0x1b02c8u:0x1b0ba8u));
 gh_object_move_request q={.handle=o->handle,.original_entry=kind==0x35e?0x1b0468:0x1b0c78,.actor=o->view};
 for(unsigned n=0;n<6;n++){gh_om_frame_state denied={0};gh_object_move_request bad=q;uint8_t before[0x780];memcpy(before,o->view.bytes,o->view.size);
  if(n==0)bad.handle++;if(n==1)bad.original_entry=0x18f0a0;if(n==2)o->view.bytes[0x214]^=1;if(n==3)o->resource.source.generation++;if(n==4)m->native_identity=NULL;if(n==5)o->view.bytes[0x2fe]^=1;
  C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&pc)!=GH_OBJSTEP_OK&&!denied.phase);
  if(n==2)o->view.bytes[0x214]^=1;if(n==3)o->resource.source.generation--;if(n==4)m->native_identity=m;if(n==5)o->view.bytes[0x2fe]^=1;C(!memcmp(before,o->view.bytes,o->view.size));
 }
 gh_om35ef_state*derived=(gh_om35ef_state*)o->initialization;
 C(gh_om35ef_registered_owner(m,NULL)==o&&solids.unit_count==(kind==0x35e));
 if(kind==0x35e)C(w(o->view.bytes+0x61c)==0x3f800000);
 else{C(w(o->view.bytes+0x60c)==0x3f800000);for(size_t off=0x660;off<=0x730;off+=16){C(!w(o->view.bytes+off)&&!w(o->view.bytes+off+4)&&!w(o->view.bytes+off+8)&&w(o->view.bytes+off+12)==0x3f800000);}C(!w(o->view.bytes+0x740)&&!w(o->view.bytes+0x744)&&!w(o->view.bytes+0x748)&&!w(o->view.bytes+0x74c));}
 if(kind==0x35e){
  C(r206_half(o->view.bytes+0x54a)==1000&&r206_half(o->view.bytes+0x548)==1000&&derived->solid_created&&derived->sphere&&derived->sphere->radius_bits==0x3fc00000&&derived->sphere->matrix==m->parts[0].bytes+0x80);
  gh_om_frame_state denied={0};C(!gh_om_frame_bind_environment(&denied,&environment));uint8_t before[0x780];memcpy(before,o->view.bytes,o->view.size);
  C(gh_om_frame_move(&denied,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_ARGUMENT&&pc==0x1b0838&&!memcmp(before,o->view.bytes,o->view.size));
  C(!gh_om35e_set_stop_001b0b08(o)&&o->view.bytes[0x2f4]==1&&!o->view.bytes[0x2f5]&&!o->view.bytes[0x2f6]&&!o->view.bytes[0x2f7]);
 }else{
  gh_scene_dynamic_box_view box;C(derived->box&&!gh_scene_dynamic_box_view_at(&dynamic,derived->box,&box)&&box.actor==&o->view&&box.matrix==o->view.bytes+0x80&&w(o->view.bytes+0x600)==0x3fc00000&&w(o->view.bytes+0x604)==0x4019999a&&w(o->view.bytes+0x608)==0x3dcccccd&&w(o->view.bytes+0x770)==0x40200000&&(w(o->view.bytes+0x5a0)&0x10));
  const uint32_t size[3]={0x3fcccccd,0x40200000,0x3e4ccccd},offset[3]={0,0x3f99999a,0};
  C(box.size==0x190&&!memcmp(box.bytes+0xa0,size,12)&&!memcmp(box.bytes+0x70,offset,12));
  for(unsigned face=0;face<6;++face){const uint32_t attribute=face==0?0x20000:face==1?0x40000:0x10000;C(w(box.bytes+0xb0+face*16)==attribute&&r206_half(box.bytes+0xb8+face*16)==0xffff);}
  C(gh_om35e_set_stop_001b0b08(o)==GH_PLACE_ARGUMENT);o->view.bytes[0x775]=1;
 }
 gh_om_frame_state frame={0};C(!gh_om_frame_bind_environment(&frame,&environment));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};C(!gh_om_frame_bind_runtime(&frame,&runtime));const gh_game_mt mt=hitstate->random;
 if(kind==0x35e){
  o->view.bytes[0x2f4]=0;const uint64_t queries=tables.ray.native_queries;
  gh_object_step_status cold=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(cold)fprintf(stderr,"real R20635E cold%d pc%X physics%u wall%u floor%u\n",cold,pc,frame.om35e.phase,frame.om35e.wall.phase,frame.om35e.floor.phase);
  C(!cold&&frame.complete&&frame.om35e.phase==3&&tables.ray.native_queries>queries&&!memcmp(&mt,&hitstate->random,sizeof(mt))&&w(o->view.bytes+0x614)==0xbca3d70a);
#ifdef GH_TEST_R206_STONE_VOICE
  r206_voice_open(disc,&room,&factory,&tables,&hitstate->random);
#endif
  check_r206_stone_motion(&factory,o,&work,&q,&environment,&runtime);
#ifdef GH_TEST_R206_STONE_VOICE
  r206_voice_close();C(!o->initialization->model.sound_borrowers);
#endif
  C(!gh_om_frame_next_call(&frame)&&!gh_om35e_set_stop_001b0b08(o));
 }

 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};const int original_round=fegetround();
 for(unsigned n=0;n<4;n++){C(!fesetround(modes[n]));for(unsigned j=0;j<4;j++){
  if(n||j)C(!gh_om_frame_next_call(&frame));gh_object_step_status result=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(result)fprintf(stderr,"R20634E Move%d pc%X phase%u\n",result,pc,frame.phase);
  C(!result&&frame.complete&&frame.phase==8&&fegetround()==modes[n]&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
 }}C(!fesetround(original_round));
 if(kind==0x35f){C(!o->view.bytes[0x775]);o->view.bytes[0x2f4]=1;C(!gh_om_frame_next_call(&frame));
  C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&pc==0x1bd780);o->view.bytes[0x2f4]=0;}

 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 uint32_t flags=0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
 gh_room_pool_status result=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(result)fprintf(stderr,"R20634E retire%d pc%X prefix%u/%X\n",result,retired.frontier,retired.prefix.stage,retired.prefix.frontier);
 C(!result&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired&&foreign.bytes[0x49]&&!tables.pending_actor_count&&gh_collision_solid_units_empty(&solids));
 C(!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_hitarea_shapes_abort_object(&foreign,&pc)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&pc)&&!gh_game_object_pool_release_001fdfa8(hitstate,&pc)&&!gh_collision_pairs_release(&pairs));free(hitstate);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);
 puts("PASS real R20635E/F Init/certified stopped-or-cold16Moves/6owner negatives/noMT/strict motion frontier/foreign-owner preserving mode3");
}

static void check_r206_mechanisms(gh_disc*d,const uint8_t*e,size_t n){check_r206_mechanism_one(d,e,n,12);check_r206_mechanism_one(d,e,n,13);check_r206_mechanism_one(d,e,n,14);}

/* Real R206 switch placements: original3106BC ->312548 ->314390,
 * genuine base600 cOm/428A20, independently authenticating both OMS rows. */
static void check_r206_3da(gh_disc*disc,const uint8_t*elf,size_t elf_size)
{
 size_t rn,fn;uint8_t*raw=load(disc,"st2/r206.dat",&rn),*file=load(disc,"om/omda.dat",&fn);
 gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==18&&placement.version==3);
 gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,17,&row)&&row.type==0x3da&&!(row.bytes[0x2e]&0x80)&&!memcmp(row.bytes+0x30,"box",4));
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x206,&state)&&!gh_room_state_select_002bebc8(&prepare,0x206,0,&room_state));
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(24*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 int added;C(!gh_game_objects_add_pinned_001fece0(global,0x3da,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x3da,file,fn));
 gh_boot_work work={0};work.room=0x206;memcpy((uint8_t*)&work+0x610,&(uint16_t){0xffff},2);gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&pc)&&!gh_game_object_pool_reset_001fdea8(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_hitarea_object foreign;int present;C(!gh_hitarea_object_create_001fe218(hitstate,&player,0,&foreign,&present,&pc)&&present);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment environment={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 uint32_t fog=0x123456;uint8_t serial=0;uint8_t save[GH_CORE_SAVE_BYTES]={0},saved[GH_CORE_SAVE_BYTES]={0};
 gh_om_initializer_bindings init={.save={save,sizeof(save)},.room_state=&room_state,.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,1));
 gh_om_placement_record wrong=row;wrong.type=0x30f;
 C(gh_om_factory_create_record(&factory,&wrong,&original)==GH_PLACE_UNSUPPORTED&&!factory.count&&!serial&&!factory.objects->allocation.pointer);
 C(!gh_om_factory_create_record(&factory,&row,&original)&&original&&factory.count==1&&serial==1);
 gh_om_object*o=factory.objects;gh_actor_model*m=&o->initialization->model;
 C(o->stage==7&&o->registered&&o->acquired&&!o->runtime_created&&o->view.size==0x690&&o->view.original_vtable214==0x429b88&&w(o->view.bytes+0x214)==0x429b88&&o->initialization->stage==4&&m->native_identity==m&&m->ready&&m->parts_ready&&!o->initialization->hitarea_created&&!tables.pending_actor_count);
 C(!memcmp(o->view.alias_f0,row.bytes,12)&&!memcmp(o->view.bytes+0x538,row.bytes+0x30,8)&&!memcmp(o->view.bytes+0x540,row.bytes+0x38,8)&&!(w(o->view.bytes+0x250)&0x10000)&&gh_om_retire_entry(0x3da)==0x1c00c8);
 gh_object_move_request q={.handle=o->handle,.original_entry=0x1c0378,.actor=o->view};
 for(unsigned n=0;n<8;n++){gh_om_frame_state denied={0};gh_object_move_request bad=q;uint8_t before[0x690];memcpy(before,o->view.bytes,sizeof(before));
  if(n==0)bad.handle++;if(n==1)bad.original_entry=0x18f0a0;if(n==2)o->view.bytes[0x214]^=1;if(n==3)o->resource.source.generation++;if(n==4)m->native_identity=NULL;if(n==5)o->view.bytes[0x2fe]^=1;if(n==6)o->view.bytes[0x560]^=1;if(n==7)o->view.bytes[0x5b0]^=0x20;
  C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&pc)!=GH_OBJSTEP_OK&&!denied.phase);
  if(n==2)o->view.bytes[0x214]^=1;if(n==3)o->resource.source.generation--;if(n==4)m->native_identity=m;if(n==5)o->view.bytes[0x2fe]^=1;if(n==6)o->view.bytes[0x560]^=1;if(n==7)o->view.bytes[0x5b0]^=0x20;C(!memcmp(before,o->view.bytes,sizeof(before)));
 }
 C(gh_om_placed_item_class(o,0x206)&&!gh_om_currency_item(o,0x206)&&!gh_om_placed_currency_value(0x206,0x3da)&&!gh_om_placed_item_class(o,0x205));
 C((w(o->view.bytes+0x5b0)&0x20)&&w(o->view.bytes+0x560)==0x3d0&&w(o->view.bytes+0x670)==0&&w(o->view.bytes+0x110)==0x3fc00000&&(o->view.bytes[0x676]&3)==3&&!memcmp(save,saved,sizeof(save)));
 gh_om_frame_state frame={0};C(!gh_om_frame_bind_environment(&frame,&environment));
 const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};C(!gh_om_frame_bind_runtime(&frame,&runtime));const gh_game_mt mt=hitstate->random;
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};const int original_round=fegetround();
 for(unsigned n=0;n<4;n++){C(!fesetround(modes[n]));for(unsigned j=0;j<4;j++){
  if(n||j)C(!gh_om_frame_next_call(&frame));gh_object_step_status result=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(result)fprintf(stderr,"R20634E Move%d pc%X phase%u\n",result,pc,frame.phase);
  C(!result&&frame.complete&&frame.phase==8&&fegetround()==modes[n]&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
 }}C(!fesetround(original_round));
 C(o->view.bytes[0x2f6]==3&&!memcmp(save,saved,sizeof(save)));
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 uint32_t flags=0xa0000002u;memcpy(o->view.bytes+0x250,&flags,4);gh_om300_full_retirement retired={0};
 gh_room_pool_status result=gh_om_retire_0030f8b0(&retired,&rb,o->handle);if(result)fprintf(stderr,"R20634E retire%d pc%X prefix%u/%X\n",result,retired.frontier,retired.prefix.stage,retired.prefix.frontier);
 C(!result&&retired.stage==5&&!o->view.bytes&&!o->registered&&!o->acquired&&foreign.bytes[0x49]&&!tables.pending_actor_count&&gh_collision_solid_units_empty(&solids));
 C(!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_hitarea_shapes_abort_object(&foreign,&pc)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&pc)&&!gh_game_object_pool_release_001fdfa8(hitstate,&pc)&&!gh_collision_pairs_release(&pairs));free(hitstate);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(file);free(raw);
 puts("PASS real R206 OMS17 placed3DA/D0: original item ctor/fixPos/Init,16 far coldMoves/noMT/no save/payout change,owner negatives,foreign-owner preserving mode3; interaction remains strict");
}

static void check_r206_lever_link(gh_disc*disc,const uint8_t*elf,size_t elf_size)
{
 const unsigned row_index=14,kind=0x35f;
 size_t rn,fn;uint8_t*raw=load(disc,"st2/r206.dat",&rn),*file=load(disc,kind==0x35e?"om/om5e.dat":"om/om5f.dat",&fn);
 gh_bundle room;gh_bundle_entry oms;C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));
 gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==18&&placement.version==3);
 gh_om_placement_record row;C(!gh_om_scene_record_at(&placement,row_index,&row)&&row.type==kind&&!(row.bytes[0x2e]&0x80)&&!memcmp(row.bytes+0x30,row_index==12?"st_1":row_index==13?"st_2":"door_1",5));
 gh_game_prepare prepare={0};uint8_t state=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},0x206,&state)&&!gh_room_state_select_002bebc8(&prepare,0x206,0,&room_state));
 gh_heap*heap;gh_room_pools pools={0};C(!gh_heap_create(24*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 int added;C(!gh_game_objects_add_pinned_001fece0(global,kind,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(global,kind,file,fn));
 gh_boot_work work={0};work.room=0x206;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state*hitstate=malloc(sizeof(*hitstate));C(hitstate);gh_game_init_state_initialize(hitstate);uint32_t pc=0;
 C(!gh_hitarea_objects_construct_001fde00(hitstate,&pc)&&!gh_game_object_pool_reset_001fdea8(hitstate));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 gh_hitarea_object foreign;int present;C(!gh_hitarea_object_create_001fe218(hitstate,&player,0,&foreign,&present,&pc)&&present);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&hitstate->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));hitstate->active_camera=&hitstate->camera;
 gh_object_opacity_environment environment={hitstate,&camera,&player,1};
 gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));
 gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 uint32_t fog=0x123456;uint8_t serial=0;gh_om_initializer_bindings init={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=hitstate,.shapes=&shapes,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&init,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,2));
 C(!gh_om_factory_create_record(&factory,&row,&original)&&original&&factory.count==1);
 size_t ln;uint8_t*lever_file=load(disc,"om/om4f.dat",&ln);
 C(!gh_game_objects_add_pinned_001fece0(global,0x34f,lever_file,ln,&added)&&added&&!gh_game_objects_set_file_extent(global,0x34f,lever_file,ln));
 gh_om_placement_record lever_row;C(!gh_om_scene_record_at(&placement,9,&lever_row)&&lever_row.type==0x34f&&!memcmp(lever_row.bytes+0x30,"lever_1",8));
 C(!gh_om_factory_create_record(&factory,&lever_row,&original)&&original&&factory.count==2&&serial==2);
 gh_om_object*door=factory.objects,*lever=factory.objects+1;
 C(gh_om35ef_registered_owner(&door->initialization->model,NULL)==door&&gh_om34f_registered_owner(&lever->initialization->model,NULL)==lever);
 uint8_t lever_before[0x7a0];memcpy(lever_before,lever->view.bytes,sizeof(lever_before));
 C(!gh_om34f_close_fix_001a4e88(lever,&pc)&&!pc&&!memcmp(lever_before,lever->view.bytes,sizeof(lever_before)));
 int is_open=9;C(!gh_om34f_is_open_001a4f10(lever,&is_open,&pc)&&!is_open&&!pc);
 C(!gh_om34f_set_lock_001a4f28(lever,1,&pc)&&lever->view.bytes[0x762]==1&&!gh_om34f_set_lock_001a4f28(lever,0,&pc)&&!lever->view.bytes[0x762]);
 C(gh_om34f_connect_door_001a4f30(door,lever,&pc)==GH_PLACE_ARGUMENT&&pc==0x1a4f30);
 C(!gh_om34f_connect_door_001a4f30(lever,door,&pc)&&!pc&&w(lever->view.bytes+0x790)==door->handle);
 gh_om34f_state*link=(gh_om34f_state*)lever->initialization;
 C(link->door_factory==&factory&&link->door_pools==&pools&&link->door_cached==door&&link->door_handle==door->handle);
 C(!gh_om34f_sync_door_001a4f38(lever,&pc)&&!pc&&!door->view.bytes[0x2f4]);
 /* Feed the original published open/closed/busy bytes to the shared control.
  * This tests the authentic setters, not unimplemented lever animation. */
 lever->view.bytes[0x761]=1;door->view.bytes[0x2f5]=door->view.bytes[0x2f6]=door->view.bytes[0x2f7]=7;
 C(!gh_om34f_sync_door_001a4f38(lever,&pc)&&!pc&&door->view.bytes[0x2f4]==1&&!door->view.bytes[0x2f5]&&!door->view.bytes[0x2f6]&&!door->view.bytes[0x2f7]);
 door->view.bytes[0x2f4]=0;door->view.bytes[0x775]=1;C(!gh_om34f_sync_door_001a4f38(lever,&pc)&&!door->view.bytes[0x2f4]);
 door->view.bytes[0x774]=1;door->view.bytes[0x775]=0;lever->view.bytes[0x761]=0;
 C(!gh_om34f_sync_door_001a4f38(lever,&pc)&&door->view.bytes[0x2f4]==2);
 lever->view.bytes[0x761]=1;lever->view.bytes[0x760]=1;lever->view.bytes[0x2f4]=3;
 const gh_actor_part*part;C(!gh_actor_model_part_at(&lever->initialization->model,0,&part));memcpy(part->bytes+0x100,&(float){1},4);
 C(!gh_om34f_close_fix_001a4e88(lever,&pc)&&!lever->view.bytes[0x761]&&!lever->view.bytes[0x760]&&!lever->view.bytes[0x2f4]&&w(part->bytes+0x100)==w(lever->view.bytes+0x798)&&!w(part->bytes+0x104)&&!w(part->bytes+0x108));
 door->view.bytes[0x774]=door->view.bytes[0x775]=door->view.bytes[0x2f4]=0;
 for(unsigned n=0;n<4;++n){uint8_t before[0x780];memcpy(before,door->view.bytes,sizeof(before));const gh_om_object*cached=link->door_cached;
  if(n==0)link->door_handle++;if(n==1)lever->view.bytes[0x790]^=1;if(n==2)door->resource.source.generation++;if(n==3)link->door_cached=NULL;
  C(gh_om34f_sync_door_001a4f38(lever,&pc)==GH_PLACE_ARGUMENT&&pc==0x1a4f38&&!memcmp(before,door->view.bytes,sizeof(before)));
  if(n==0)link->door_handle--;if(n==1)lever->view.bytes[0x790]^=1;if(n==2)door->resource.source.generation--;if(n==3)link->door_cached=cached;
 }
 /* Full linked idle Move consults exactly this typed relation. */
 const float distant[3]={10000,0,10000};memcpy(player.alias_f0,distant,12);
 gh_om_frame_state frame={0};const float rate=1;gh_om_frame_runtime runtime={.init=hitstate,.canonical_rate=&rate,.solids=&solids,.scene_tables=&tables};
 C(!gh_om_frame_bind_environment(&frame,&environment)&&!gh_om_frame_bind_runtime(&frame,&runtime));const gh_game_mt mt=hitstate->random;
 gh_object_move_request move={.handle=lever->handle,.actor=lever->view,.original_entry=0x1a4528};
 C(!gh_om_frame_move(&frame,&factory,&move,&work,GH_STATIC_BINARY32_REFERENCE,&pc)&&frame.complete&&!memcmp(&mt,&hitstate->random,sizeof(mt)));
 gh_collision_scroll_mutation scroll={0};gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 const uint32_t retired_flags=0xa0000002u;memcpy(door->view.bytes+0x250,&retired_flags,4);gh_om300_full_retirement death={0};
 C(!gh_om_retire_0030f8b0(&death,&rb,door->handle)&&death.stage==5&&!door->registered&&!door->view.bytes);
 memcpy(lever_before,lever->view.bytes,sizeof(lever_before));
 C(gh_om34f_sync_door_001a4f38(lever,&pc)==GH_PLACE_ARGUMENT&&pc==0x1a4f38&&!memcmp(lever_before,lever->view.bytes,sizeof(lever_before)));
 memcpy(lever->view.bytes+0x250,&retired_flags,4);death=(gh_om300_full_retirement){0};C(!gh_om_retire_0030f8b0(&death,&rb,lever->handle)&&death.stage==5&&!lever->registered&&!lever->view.bytes&&foreign.bytes[0x49]);
 C(!tables.pending_actor_count&&gh_collision_solid_units_empty(&solids)&&!gh_om_factory_release_retired(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_hitarea_shapes_abort_object(&foreign,&pc)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&pc)&&!gh_game_object_pool_release_001fdfa8(hitstate,&pc)&&!gh_collision_pairs_release(&pairs));free(hitstate);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(lever_file);free(file);free(raw);
 puts("PASS real R206 lever/door: typedlink+closeFix+lock+command/busy semantics,4link negatives,complete idleMove/noMT,door-first mode3/stale-link rejection/foreign owner preservation");
}


static void check_gold_queue(void)
{
 gh_boot_work work={0};
 uint8_t save[GH_CORE_SAVE_BYTES]={0};
 const gh_core_save_view v={save,sizeof(save)};
 C(!gh_om_item_gold_001c2408(v,&work,200)&&w(save+0x20)==200&&w(save+0x24)==1&&w(save+0x28)==200);
 save[0x10]=1;
 C(!gh_om_item_gold_001c2408(v,&work,200)&&w(save+0x20)==600&&w(save+0x24)==2&&w(save+0x2c)==400);
 save[0x10]=0;
 memcpy(save+0x24,&(uint32_t){16},4);
 memcpy(save+0x20,&(uint32_t){999900},4);
 C(!gh_om_item_gold_001c2408(v,&work,200)&&w(save+0x20)==999999&&w(save+0x24)==16&&!w(save+0x68));
 memcpy(save+0x20,&(uint32_t){INT32_MAX},4);
 C(!gh_om_item_gold_001c2408(v,&work,200)&&!w(save+0x20));
 memcpy(save+0x24,&(uint32_t){UINT32_MAX},4);
 C(gh_om_item_gold_001c2408(v,&work,200)==GH_OBJSTEP_UNSUPPORTED&&!w(save+0x20)&&w(save+0x24)==UINT32_MAX);
 /* Card tables spend the unmodified sum and never enqueue debits. */
 memset(save, 0, sizeof save);
 save[0x10] = 1;
 C(gh_core_save_add_gold_001fa750(v, &work, 300, 1));
 C(w(save + 0x20) == 300 && !w(save + 0x24) && w(save + 0x28) == 300);
 C(gh_core_save_sub_gold_001fa870(v, &work, 100) && w(save + 0x20) == 200 && !w(save + 0x24));
 C(gh_core_save_sub_gold_001fa870(v, &work, 201) && !w(save + 0x20));
 C(gh_core_save_sub_gold_001fa870(v, &work, UINT32_MAX) && w(save + 0x20) == 1);
 memcpy((uint8_t *)&work + 0x594, &(uint32_t){0x02000000}, 4);
 C(gh_core_save_get_gold_001fa710(v, &work) == 999999 && w(save + 0x20) == 999999);
 C(gh_core_save_sub_gold_001fa870(v, &work, 999999) && w(save + 0x20) == 999999);
}

static void check_carry_entries(void)
{
 /* R200's fourteen OM325 placements use the same base as OM309.
  * Their own VT+0C still selects the 199040 destructor. */
 uint8_t crate[0x9c0]={0};gh_title_player_view view;
 C(gh_om325_construct_00198fb8(crate,sizeof(crate)-1,&view)==GH_PLACE_BOUNDS);
 C(!gh_om325_construct_00198fb8(crate,sizeof(crate),&view)&&
   view.original_vtable214==0x4250f0&&w(crate+0x214)==0x4250f0&&
   gh_om_retire_entry(0x325)==0x199040&&gh_om_retire_entry(0x309)==0x18b318);
 _Alignas(16) uint8_t raw[0x9c0];
 C(!gh_om_carry_move_entry(NULL));
 for(unsigned box=0;box<=1;box++){
  memset(raw,0,sizeof(raw));
  gh_title_player_view v;
  C(!(box?gh_om30a_construct_0018c098(raw,sizeof(raw),&v):
          gh_om309_construct_0018b290(raw,sizeof(raw),&v)));
  const uint16_t type=box?0x30a:0x309;
  memcpy(raw+0x2fe,&type,2);
  C(gh_om_carry_move_entry(&v)==(box?0x18c370u:0x18b568u));
  raw[0x2fe]^=3;C(!gh_om_carry_move_entry(&v));raw[0x2fe]^=3;
  raw[0x214]^=1;C(!gh_om_carry_move_entry(&v));raw[0x214]^=1;
  v.original_vtable214^=1;C(!gh_om_carry_move_entry(&v));v.original_vtable214^=1;
  float player_xyz[3]={1,2,3},held_xyz[3]={-1,-2,-3};
  const gh_title_player_view player={.alias_f0=(uint8_t*)player_xyz};
  uint8_t root[0x220]={0};memset(root+0x100,0xff,12);
  gh_actor_part part={.bytes=root,.alias_d0=root+0xd0};
  v.alias_f0=(uint8_t*)held_xyz;raw[0x2b4]=1;
  memcpy(raw+0x630,player_xyz,12);
  C(gh_om_carry_drop_0012b928(&v,&player,&part)&&!w(raw+0x2f4));
  raw[0x5b0]=4;
  C(gh_om_carry_drop_0012b928(&v,&player,NULL)&&held_xyz[1]==-2);
  C(!gh_om_carry_drop_0012b928(&v,&player,&part)&&w(raw+0x2f4)==0x200&&
    !w(raw+0x610)&&w(raw+0x614)==0x3d851eb8&&!w(raw+0x618)&&
    held_xyz[0]==1&&held_xyz[1]==3.6f&&held_xyz[2]==3&&player_xyz[1]==2&&
    !memcmp(raw+0x490,held_xyz,12)&&!memcmp(part.alias_d0,raw+0x630,12)&&
    !w(root+0x100)&&!w(root+0x104)&&!w(root+0x108));
  --v.size;C(!gh_om_carry_move_entry(&v));
 }
}
typedef struct {
 const gh_om_object *object;
 unsigned calls;
} om351_cue_test;

static gh_actor_motion_status check_351_cue(void *context,const gh_motion_sound_request *request,
 uint32_t *handle,uint32_t *pc)
{
 om351_cue_test *test=context;
 C(request->bank==2&&request->program==0x96&&!request->part&&request->actor==&test->object->view);
 C(gh_om_registered_model_owner(request->model,NULL)==test->object);
 *handle=0;
 if(!test->calls++){*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
 *pc=0;return GH_ACTOR_MOTION_OK;
}

static void check_351_rock(gh_om_factory *factory,const gh_om_object *object,gh_boot_work *work,
 gh_game_init_state *init,gh_game_collision_solids *solids,const gh_title_player_view *player)
{
 gh_om_frame_state frame={0};om351_cue_test test={.object=object};
 const gh_object_move_request q={.handle=object->handle,.original_entry=0x1a6188,.actor=object->view};
 uint8_t *p=object->view.bytes;
 const float rate=1;
 const gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.solids=solids,
  .break_sound=check_351_cue,.context=&test};
 const uint16_t was=work->room;work->room=0x101;
 const gh_game_mt prior=init->random;
 gh_game_mt_seed_0030f2b0(&init->random,21503);
 const gh_game_mt before=init->random;
 gh_game_mt expected=before;uint32_t draw,pc=0;
 for(unsigned i=0;i<2;i++)C(!gh_game_mt_next_0030f348(&expected,&draw));
 gh_game_pl_camera camera={0};gh_game_camera *old=init->active_camera;
 C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=&init->camera;
 gh_object_opacity_environment env={init,&camera,player,1};
 C(!gh_om_frame_bind_environment(&frame,&env)&&!gh_om_frame_bind_runtime(&frame,&runtime));
 const float hit[3]={1,0,0.5f};memcpy(p+0x5c0,hit,sizeof(hit));
 const uint32_t tail=w(p+0x670);p[0x2f4]=1;
 C(gh_om_frame_move(&frame,factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&
   pc==0x2cba48&&!frame.special_phase&&test.calls==1&&!memcmp(&before,&init->random,sizeof(before)));
 memcpy(p+0x5c0,&(uint32_t){0x7fc00000},4);
 C(gh_om_frame_move(&frame,factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc)==GH_OBJSTEP_UNSUPPORTED&&
   pc==0x101e28&&frame.special_phase==1&&test.calls==2&&!memcmp(&before,&init->random,sizeof(before)));
 memcpy(p+0x5c0,hit,sizeof(hit));
 const unsigned clock[]={1,0x10002,0x10001,0x20002,0x20001,0x20000};
 for(unsigned i=0;i<6;i++){
  if(i)C(!gh_om_frame_next_call(&frame));
  int status=gh_om_frame_move(&frame,factory,&q,work,GH_STATIC_BINARY32_REFERENCE,&pc);
  if(status)fprintf(stderr,"351 rocker tick%u pc%08X stage%u\n",i,pc,frame.phase);
  C(!status&&frame.complete&&test.calls==2&&p[0x604]==1&&w(p+0x600)==clock[i]&&w(p+0x670)==tail&&
     w(p+0x2f4)==(i<5?0x101u:0u)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 C(!w(p+0x100)&&!w(p+0x108)&&w(p+0x610)&&w(p+0x618));
 work->room=was;init->random=prior;init->active_camera=old;
 puts("PASS R101 OM351 ground reaction, registered cue 2/96 retry, two draws and six ticks");
}

static void check_r205_34f(gh_disc *disc,const uint8_t *elf,size_t elf_size,uint16_t room_no,unsigned row)
{
 char path[32];snprintf(path,sizeof(path),"st2/r%03x.dat",room_no);size_t rn,fn;
 uint8_t *raw=load(disc,path,&rn),*file=load(disc,"om/om4f.dat",&fn);gh_bundle room;gh_bundle_entry oms;
 C(!gh_bundle_open(raw,rn,&room)&&!gh_bundle_find(&room,"OMS",0,&oms));gh_om_scene_placements placement={0};int original=0;
 C(gh_om_scene_bind_001c3cb8(&placement,&oms,&original)==GH_PLACE_UNSUPPORTED&&placement.count==18);gh_om_placement_record record;
 C(!gh_om_scene_record_at(&placement,row,&record)&&record.type==0x34f&&record.size==64);
 gh_game_prepare prepare={0};uint8_t room_byte=0;gh_room_state room_state;
 C(!gh_game_prepare_002a5d40(&prepare,(gh_core_save_view){0},room_no,&room_byte)&&!gh_room_state_select_002bebc8(&prepare,room_no,0,&room_state));
 gh_heap *heap;gh_room_pools pools={0};C(!gh_heap_create(48*1024*1024,&heap)&&!gh_game_room_pools_initialize_002a5d80(&pools,&room,heap));
 gh_stage_slots gs={0},rs={0};gh_game_objects *global,*local;C(!gh_game_objects_create(&gs,0,&global)&&!gh_game_objects_create(&rs,1,&local)&&!gh_stage_slots_reset(&gs,NULL)&&!gh_stage_slots_reset(&rs,NULL));
 int added=0;C(!gh_game_objects_add_pinned_001fece0(global,0x34f,file,fn,&added)&&added&&!gh_game_objects_set_file_extent(global,0x34f,file,fn));
 gh_boot_work work={0};gh_boot_work_system_start_0030b728(&work);work.room=room_no;gh_game_math_globals math={0};
 C(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
 gh_collision_pairs pairs={0};C(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);uint32_t frontier=0;
 C(!gh_hitarea_objects_construct_001fde00(init,&frontier)&&!gh_game_object_pool_reset_001fdea8(init)&&!gh_game_enemy_reset_00290230(init));
 gh_hitarea_shape_bindings shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE};
 uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player;C(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
 float far_player[3]={100,0,100};memcpy(player.alias_f0,far_player,12);
 gh_hitarea_object foreign;int nonnull;C(!gh_hitarea_object_create_001fe218(init,&player,0,&foreign,&nonnull,&frontier)&&nonnull);
 gh_game_pl_camera camera={0};C(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));init->active_camera=&init->camera;
 gh_object_opacity_environment env={init,&camera,&player,1};gh_game_scene_tables tables={0};C(!gh_scene_actors_0012e670(&tables,&room));
 gh_scene_dynamic_owner dynamic={0};C(!gh_scene_dynamic_bind(&dynamic,&tables,heap));gh_game_collision_solids solids={0};gh_game_collision_solids_reset_00134690(&solids);
 uint32_t fog=0x123456;uint8_t serial=0;gh_om_initializer_bindings ib={.work=&work,.packet_heap=heap,.fog_rgb=&fog,.init=init,.dynamic=&dynamic,.solids=&solids,.elf=elf,.elf_bytes=elf_size};
 gh_object_resource_bindings resources={0};gh_om_factory_bindings b={.pools=&pools,.work=&work,.room_state=&room_state,.objects=global,.room_objects=local,.factory_serial=&serial,.initializer=&ib,.resources=&resources};
 gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,1));
 gh_scene_placement_status first=gh_om_factory_create_record(&factory,&record,&original);
 if(first!=GH_PLACE_UNSUPPORTED||factory.frontier!=0x1fdaf0)fprintf(stderr,"R%X 34F prefix%d pc%X detail%X outer%u inner%u model%X\n",room_no,first,factory.frontier,factory.detail,factory.objects[0].stage,factory.objects[0].initialization?factory.objects[0].initialization->stage:0,factory.objects[0].initialization?factory.objects[0].initialization->model.frontier:0);
 C(first==GH_PLACE_UNSUPPORTED&&factory.frontier==0x1fdaf0&&!original);
 gh_om_object *o=factory.objects;gh_om_init_state *s=o->initialization;C(o->registered&&o->view.size==0x7a0&&s->stage==4&&s->hitarea_created&&serial==1);
 const size_t paused=gh_heap_used(heap);const gh_hitarea_object own=s->hitarea;const gh_game_mt before=init->random;
 C(gh_om_factory_create_record(&factory,&record,&original)==GH_PLACE_UNSUPPORTED&&s->stage==4&&gh_heap_used(heap)==paused&&!memcmp(&own,&s->hitarea,sizeof(own))&&serial==1&&!memcmp(&before,&init->random,sizeof(before)));
 ib.shapes=&shapes;gh_scene_placement_status created=gh_om_factory_create_record(&factory,&record,&original);
 if(created)fprintf(stderr,"R%X 34F Init%d pc%X stage%u modelpc%X\n",room_no,created,factory.frontier,s->stage,s->model.frontier);
 C(!created&&original&&o->stage==7&&s->stage==6&&o->view.original_vtable214==0x427230&&w(o->view.bytes+0x548)==0x270f270fu&&o->view.bytes[0x763]==1);
 const gh_actor_part *part;C(!gh_actor_model_part_at(&s->model,0,&part)&&w(part->bytes+0x100)==0xbf860a92u&&!w(part->bytes+0x104)&&!w(part->bytes+0x108));
 C(w(o->view.bytes+0x794)==0x3f860a92u&&w(o->view.bytes+0x798)==0xbf860a92u);
 const uint8_t *node,*matrix;gh_collision_pair_shape shape;C(!gh_hitarea_node_at(&s->hitarea,0,&node,&shape)&&!gh_collision_pair_shape_source_matrix(&shape,&matrix)&&matrix==o->view.bytes+0x80);
 gh_game_action_buttons actions={0};gh_game_action_buttons_reset_001f72c0(&actions);const float rate=1;
 gh_om_frame_runtime runtime={.init=init,.canonical_rate=&rate,.solids=&solids,.action_buttons=&actions};
 gh_om_frame_state frame={0};C(!gh_om_frame_bind_runtime(&frame,&runtime)&&!gh_om_frame_bind_environment(&frame,&env));
 gh_object_move_request q={.handle=o->handle,.original_entry=0x1a4528,.actor=o->view};const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned tick=0;tick<4;tick++){
  C(!fesetround(modes[tick])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
  gh_object_step_status status=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
  if(status)fprintf(stderr,"R%X 34F Move%u status%d pc%X phase%u\n",room_no,tick,status,frontier,frame.phase);
  C(!status&&frame.complete&&frame.phase==8&&fegetround()==modes[tick]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO&&!memcmp(&before,&init->random,sizeof(before)));
  C(!gh_om_frame_next_call(&frame));
 }
 C(!fesetround(FE_TONEAREST)&&!feclearexcept(FE_ALL_EXCEPT));
 float world[16],point[3],target[4];memcpy(world,o->view.bytes+0x80,64);memcpy(point,o->view.bytes+0x770,12);
 C(!gh_scene_at_apply_world_001508d8(world,point,target));target[1]-=1;C(!memcmp(o->view.bytes+0x780,target,12)&&w(o->view.bytes+0x78c)==0x3f800000);
 const gh_player_target_bindings bindings34f={.elf=elf,.elf_bytes=elf_size,.pools=&pools,.player=&player};
 gh_player_target target34f={.handle=o->handle,.view=o->view};float acquired[3];
 C(!gh_player_throw_target_position(&bindings34f,&target34f,acquired,&frontier)&&!memcmp(acquired,target,12));
 target34f.view.size--;
 C(gh_player_throw_target_position(&bindings34f,&target34f,acquired,&frontier)==GH_PLAYER_TARGET_UNSUPPORTED&&frontier==0x1a50f8);
 /* Actual R0 prompt ABI, then exact height/radius/facing/disable gates. */
 for(unsigned variant=0;variant<6;variant++){
  gh_game_action_buttons_reset_001f72c0(&actions);float near_player[3]={target[0],target[1],target[2]+1};
  if(variant==1)near_player[1]+=2;if(variant==2)near_player[2]=target[2]+1.5f;
  memcpy(player.alias_f0,near_player,12);const uint32_t yaw=variant==3?0:0x40490fdbu;memcpy(player.bytes+0x104,&yaw,4);
  o->view.bytes[0x762]=(uint8_t)(variant==4);o->view.bytes[0x760]=(uint8_t)(variant==5);
  gh_object_step_status moved=gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier);
  if(moved)fprintf(stderr,"R%X 34F prompt%u status%d pc%X\n",room_no,variant,moved,frontier);C(!moved&&frame.complete);
  unsigned offered=0;for(unsigned j=0;j<8;j++)if(actions.entries[j].callback_id10){
   C(actions.entries[j].callback_id10==0x1a4b90&&actions.entries[j].callback_argument==o&&actions.entries[j].priority==4&&actions.entries[j].life==0x1e);++offered;
  }
  C(offered==(unsigned)(variant==0)&&!memcmp(&before,&init->random,sizeof(before)));C(!gh_om_frame_next_call(&frame));
 }
 o->view.bytes[0x762]=o->view.bytes[0x760]=0;gh_game_action_buttons_reset_001f72c0(&actions);memcpy(player.alias_f0,far_player,12);
 /* Candidate corruption to an unresolved linked door pauses after R0,
  * preserving the same cursor; restoring the real NULL link resumes. */
 const uint32_t bad_link=0x12345678;memcpy(o->view.bytes+0x790,&bad_link,4);
 for(unsigned retry=0;retry<2;retry++)C(gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)==GH_OBJSTEP_UNSUPPORTED&&frontier==0x1a4f38&&frame.special_phase==1&&!memcmp(&before,&init->random,sizeof(before)));
 memset(o->view.bytes+0x790,0,4);C(!gh_om_frame_move(&frame,&factory,&q,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)&&frame.complete);
 C(!gh_om_frame_next_call(&frame));
 for(unsigned neg=0;neg<4;neg++){
  gh_om_frame_state denied={0};gh_object_move_request bad=q;
  if(neg==0)o->resource.source.generation++;if(neg==1)s->model.native_identity=NULL;if(neg==2)o->view.bytes[0x214]^=1;if(neg==3)bad.handle++;
  C(gh_om_frame_move(&denied,&factory,&bad,&work,GH_STATIC_BINARY32_REFERENCE,&frontier)!=GH_OBJSTEP_OK&&!denied.phase);
  if(neg==0)o->resource.source.generation--;if(neg==1)s->model.native_identity=&s->model;if(neg==2)o->view.bytes[0x214]^=1;
 }
 const uint32_t handle=o->handle;C(gh_om_fragment_destroy_descriptor(&factory,handle,&o->view,0x1a43b8,0x427230));
 const uint32_t flags=0xa0000002;memcpy(o->view.bytes+0x250,&flags,4);gh_collision_scroll_mutation scroll={0};gh_om300_full_retirement retired={0};
 const gh_om300_retire_bindings rb={.factory=&factory,.tables=&tables,.scroll=&scroll,.solids=&solids};
 gh_room_pool_status removed=gh_om_retire_0030f8b0(&retired,&rb,handle);if(removed)fprintf(stderr,"R%X 34F retire%d pc%X prefix%u\n",room_no,removed,retired.frontier,retired.prefix.stage);
 C(!removed&&retired.stage==5&&!factory.objects[0].stage&&foreign.bytes[0x4a]);
 C(!gh_om_factory_release(&factory)&&!gh_collision_scroll_mutation_release(&scroll)&&!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables));
 C(!gh_hitarea_shapes_abort_object(&foreign,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign,&frontier)&&!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));free(init);
 gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(raw);free(file);
 printf("PASS actual R%X OMS%u 34F constructor/model/Bsphere Init retry,4FEnv default Move/target,owner denials,registered native mode3; foreign shape preserved\n",room_no,row);
}

#include "r300_entry_fixture.inc"
#include "r300_ol11_fixture.inc"
#include "r300_ol12_fixture.inc"
#include "r300_fragments_fixture.inc"
#include "r300_umbrella_fixture.inc"
#include "r404_31f_fixture.inc"
#include "r303_3a9_fixture.inc"
#include "round_props_fixture.inc"
#include "r508_bridge_fixture.inc"
#include "r600_3ae_fixture.inc"
#include "r507_laundry_fixture.inc"
#include "r409_425_fixture.inc"
#include "r406_boxes_fixture.inc"
#include "r302_items_fixture.inc"
#include "r200_om325_break_fixture.inc"
int main(int argc,char**argv){C(argc==3||argc==4);check_gold_queue();check_carry_entries();FILE*ef=fopen(argv[2],"rb");C(ef&&!fseek(ef,0,SEEK_END));long en=ftell(ef);C(en>0&&!fseek(ef,0,SEEK_SET));uint8_t*elf=malloc((size_t)en);C(elf&&fread(elf,1,(size_t)en,ef)==(size_t)en);fclose(ef);gh_disc*d;C(!gh_disc_open(argv[1],&d));if(argc==4&&!strcmp(argv[3],"--r202-graves")){check_stage2_static(d,elf,(size_t)en,1);gh_disc_close(d);free(elf);return 0;}const int device=argc==4&&!strcmp(argv[3],"--hardware-audio");
 if(device)--argc;
 check_r200_om325_break(d, elf, (size_t)en, device);
 check_r300_entry(d, elf, (size_t)en);
 check_stage3_ol11(d, elf, (size_t)en);
 check_stage3_ol12(d, elf, (size_t)en);
 check_stage3_fragments(d, elf, (size_t)en);
 check_stage3_umbrella(d, elf, (size_t)en);
 check_r404_31f(d, elf, (size_t)en);
 check_r303_3a9(d, elf, (size_t)en);
 check_round_props(d, elf, (size_t)en, device);
 check_r508_bridge(d, elf, (size_t)en);
 check_r600_3ae(d, elf, (size_t)en);
 check_r507_laundry(d, elf, (size_t)en);
 check_r409_425(d, elf, (size_t)en);
 check_plain_boxes(d, elf, (size_t)en);
 if (argc == 4) {
   C(!strcmp(argv[3], "--r300-entry") || !strcmp(argv[3], "--r300-ol11") ||
     !strcmp(argv[3], "--r300-ol12") || !strcmp(argv[3], "--r300-fragments") ||
     !strcmp(argv[3], "--r300-umbrella") || !strcmp(argv[3], "--round-props") ||
     !strcmp(argv[3], "--r302-40a"));
   gh_disc_close(d);
   free(elf);
   return 0;
 }
 check_r204_scenery(d, elf, (size_t)en);
 check_r205_40f(d, elf, (size_t)en);
 check_r206_switches(d, elf, (size_t)en);
 check_r206_mechanisms(d, elf, (size_t)en);
 check_r206_lever_link(d, elf, (size_t)en);
 check_r206_3da(d, elf, (size_t)en);
 check_r302_items(d, elf, (size_t)en);
 check_r203_40c(d, elf, (size_t)en);
 check_stage2_static(d, elf, (size_t)en, 0);
 check_stage2_static(d, elf, (size_t)en, 1);
 check_r201_35a(d, elf, (size_t)en);
 check_r205_3b5(d, elf, (size_t)en);
 check_r201_359(d, elf, (size_t)en);
 check_r205_34f(d, elf, (size_t)en, 0x205, 14);
 check_r205_34f(d, elf, (size_t)en, 0x206, 9);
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
 C(!gh_collision_pairs_construct_002b8ae0(&pairs, heap) && !gh_collision_pairs_initialize_002b8b50(&pairs));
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
   !gh_collision_solid_create_sphere_00134880(&solids, &foreign_actor, foreign_raw + 0x80, zero, 0x3f000000,
                                              &foreign_solid_sphere, &frontier));
 baseline = gh_heap_used(heap);
 gh_game_scene_tables tables = {0};
 C(!gh_scene_actors_0012e670(&tables, &room));
 gh_scene_dynamic_owner dynamic = {0};
 C(!gh_scene_dynamic_bind(&dynamic, &tables, heap));
 gh_om_door_shared shared = {0};
 C(!gh_om_door_shared_from_elf(&shared, elf, (size_t)en));

 _Alignas(16) uint8_t fragment308[0x920];
 memset(fragment308,0xa5,sizeof(fragment308));
 gh_title_player_view view308;
 C(gh_om308_construct_0018a598(fragment308,0x90f,&view308)==GH_PLACE_BOUNDS&&fragment308[0]==0xa5);
 C(!gh_om308_construct_0018a598(fragment308,0x910,&view308)&&view308.original_vtable214==0x423700);
 for(unsigned i=0;i<8;++i){
  const uint8_t *segment=fragment308+0x610+i*0x60;
  for(unsigned j=0;j<5;++j) C(!w(segment+j*16)&&!w(segment+j*16+4)&&!w(segment+j*16+8)&&w(segment+j*16+12)==0x3f800000);
  C(!segment[0x54]&&segment[0x55]==0xa5);
 }
 C(fragment308[0x910]==0xa5);
 _Alignas(16)uint8_t constructor[0x9c0];memset(constructor,0xa5,sizeof(constructor));gh_title_player_view constructed;C(gh_om309_construct_0018b290(constructor,sizeof(constructor)-1,&constructed)==GH_PLACE_BOUNDS&&constructor[0]==0xa5);C(!gh_om309_construct_0018b290(constructor,sizeof(constructor),&constructed)&&w(constructor+0x214)==0x4237e8&&(w(constructor+0x5b0)&8));for(unsigned i=0;i<9;i++){uint8_t*p=constructor+0x660+i*0x60;for(unsigned j=0;j<5;j++)C(!w(p+j*16)&&w(p+j*16+12)==0x3f800000);C(!p[0x54]&&p[0x55]==0xa5);}
 for(unsigned mode=0;mode<4;mode++){init.solids=NULL;((uint8_t*)&work)[0x5b1]=(uint8_t)(mode==0?0:mode==1?2:mode==2?5:8);init.player=NULL;init.init=hitstate;init.shapes=&shapes;init.dynamic=&dynamic;init.door_shared=&shared;gh_om_factory factory={0};C(!gh_om_factory_bind(&factory,&b,69));gh_object_resource_bindings resources={0};factory.bindings.resources=&resources;C(!fesetround(modes[mode])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
 gh_om_scene_placements live={0};C(gh_om_scene_bind_native_001c3cb8(&live,&oms,&factory,&original)==GH_PLACE_UNSUPPORTED&&!original&&live.cursor==44&&live.created==44&&live.frontier==0x2db6b0&&factory.count==44);uint32_t factor=0x3fa00000;memcpy(foreign_raw+0x600,&factor,4);init.player=&foreign_actor;C(gh_om_scene_bind_native_001c3cb8(&live,&oms,&factory,&original)==GH_PLACE_UNSUPPORTED&&!original&&live.cursor==66&&live.created==66&&live.frontier==0x1346f8&&factory.count==66);init.solids=&solids;C(!gh_om_scene_bind_native_001c3cb8(&live,&oms,&factory,&original)&&original&&live.cursor==69&&live.created==69&&!live.skipped&&!live.frontier&&factory.count==69);C(!gh_om_scene_bind_native_001c3cb8(&live,&oms,&factory,&original)&&original&&factory.count==69);
 C(tables.pending_actor_count==5&&solids.unit_count==2&&solids.global_00460d18==2);C(pools.blocks[0].used_count==472&&pools.blocks[1].used_count==137&&pools.vectors[0].count==69&&pools.vectors[3].count==69);C(fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);for(unsigned oi=67;oi<69;oi++){gh_om_object*o=factory.objects+oi;gh_om309_state*st=(gh_om309_state*)o->initialization;uint8_t*p=o->view.bytes;C(st->common.model.part_count==9&&st->common.model.script.mesh_count==2);C(o->source.type==0x309&&o->allocation.bytes==0x9c0&&st->stage==5&&st->common.model.ready&&w(p+0x548)==0x10001&&st->common.hitarea_created);const uint8_t*node,*matrix;gh_collision_pair_shape cylinder;C(!gh_hitarea_node_at(&st->common.hitarea,0,&node,&cylinder)&&!gh_collision_pair_shape_source_matrix(&cylinder,&matrix)&&matrix==p+0x80&&st->common.hitarea.bytes[0x48]==2&&w(cylinder.record+0x1f0)==0x3fa4dd2f&&w(cylinder.record+0x1f4)==0x3f028f5c&&!w(cylinder.record+0x120)&&!w(cylinder.record+0x124)&&!w(cylinder.record+0x128));const gh_actor_node_packets*first,*second;C(!gh_actor_model_packet_at(&st->common.model,0,&first)&&!gh_actor_model_packet_at(&st->common.model,1,&second)&&(w(first->node+0x380)&1)&&!(w(second->node+0x380)&1));for(unsigned i=0;i<st->common.model.part_count;i++)C((w(st->common.model.parts[i].bytes+0x154)&0x18)==((i>0&&i<9)?0x18u:0));C(!memcmp(p+0x490,o->source.bytes,12)&&!memcmp(p+0x100,o->source.bytes+0x10,12));}
 gh_om_placement_record next;C(gh_om_scene_record_at(&placement,69,&next)==GH_PLACE_BOUNDS);C(!gh_om_factory_release(&factory)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count&&!pools.vectors[0].count&&!pools.arenas[2].live_allocations&&gh_heap_used(heap)==baseline&&!tables.pending_actor_head&&!tables.pending_actor_count&&foreign_unit.bytes[0x4a]&&w(foreign_shape.record)==3&&solids.unit_count==1&&solids.native_units==foreign_solid&&solids.global_00460d18==1);}
 C(!fesetround(FE_TONEAREST));
 size_t r101_size;
 uint8_t *r101=load(d,"st1/r101.dat",&r101_size),*r101_models[16];
 gh_bundle r101_room;gh_bundle_entry r101_oms;
 C(!gh_bundle_open(r101,r101_size,&r101_room)&&!gh_bundle_find(&r101_room,"OMS",0,&r101_oms));
 gh_om_scene_placements r101_placement={0};
 C(gh_om_scene_bind_001c3cb8(&r101_placement,&r101_oms,&original)==GH_PLACE_UNSUPPORTED&&r101_placement.count==46);
 const unsigned rows[]={8,19,23};
 const unsigned kinds[]={0x308,0x30b,0x30c};
 const uint32_t vtables[]={0x423700,0x4239c8,0x423ab8};
 const char *paths[]={"om/om08.dat","om/om0b.dat","om/om0c.dat"};
 gh_om_factory fragments={0};
 C(!gh_om_factory_bind(&fragments,&b,20)); /* 12 placements and 8 runtime items. */
 for(unsigned i=0;i<3;++i){
  size_t model_size;
  r101_models[i]=load(d,paths[i],&model_size);
  C(!gh_game_objects_add_pinned_001fece0(global,kinds[i],r101_models[i],model_size,&added)&&
    !gh_game_objects_set_file_extent(global,kinds[i],r101_models[i],model_size));
  gh_om_placement_record record;
  C(!gh_om_scene_record_at(&r101_placement,rows[i],&record)&&record.type==kinds[i]);
  gh_object_resource_bindings resource_bindings={0};fragments.bindings.resources=&resource_bindings;
  C(!gh_om_factory_create_record(&fragments,&record,&original)&&original);
  const gh_om_object *object=fragments.objects+i;
  const gh_om309_state *fragment=(const gh_om309_state*)object->initialization;
  C(object->view.original_vtable214==vtables[i]&&fragment->common.hitarea_created&&fragment->common.model.ready);
  const uint8_t *node;gh_collision_pair_shape cylinder;
  C(!gh_hitarea_node_at(&fragment->common.hitarea,0,&node,&cylinder)&&
    w(cylinder.record+0x1f0)==0x3fa4dd2f&&w(cylinder.record+0x1f4)==0x3f028f5c);
  for(unsigned j=0;j<fragment->common.model.script.mesh_count;++j){
   const gh_actor_node_packets *packet;
   C(!gh_actor_model_packet_at(&fragment->common.model,j,&packet));
   const unsigned layer=packet->node[0x40c],hidden=w(packet->node+0x380)&1u;
   if(!i&&j<2)C(hidden==(j==0));
   if(i&&(layer==0||layer==0x40))C(hidden==(layer==0x40));
  }
 }
 /* Real R101 factory objects:308 uses604;30B/30C use654. */
 {
   const int16_t old_room = work.room;
   work.room = 0x101;
   uint8_t camera_before[sizeof(hitstate->camera)];
   memcpy(camera_before, &hitstate->camera, sizeof(camera_before));
   void *active_before = hitstate->active_camera;
   gh_game_pl_camera wait_camera = {0};
   C(!gh_game_camera_construct_pl_00139bc8(&wait_camera, &hitstate->camera,
                                           GH_CAMERA_NATIVE_BINARY32_REFERENCE));
   hitstate->active_camera = &hitstate->camera;
   gh_object_opacity_environment wait_env = {hitstate, &wait_camera, &foreign_actor, 1};
   const float wait_rate = 1;
   gh_om_frame_runtime wait_runtime = {
       .init = hitstate, .canonical_rate = &wait_rate, .solids = &solids, .scene_tables = &tables};
   const uint32_t move_entries[] = {0x18a870, 0x18d160, 0x18df18};
   for (unsigned i = 0; i < 3; i++) {
     gh_om_object *o = fragments.objects + i;
     C(o->source.type == kinds[i]);
     gh_object_move_request q = {.handle = o->handle, .original_entry = move_entries[i], .actor = o->view};
     check_prop_hit_wait(&fragments, o, &q, &work, &wait_runtime, &wait_env, i ? 0x654 : 0x604, 0);
   }
   memcpy(&hitstate->camera, camera_before, sizeof(camera_before));
   hitstate->active_camera = active_before;
   work.room = old_room;
 }
 const unsigned next_rows[]={28,30,31,33,38};
 const unsigned next_kinds[]={0x313,0x317,0x318,0x330,0x351};
 const uint32_t next_vtables[]={0x424128,0x4243f0,0x4244d8,0x425ac0,0x427400};
 const char *next_paths[]={"om/om13.dat","om/om17.dat","om/om18.dat","om/om30.dat","om/om51.dat"};
 for(unsigned i=0;i<5;++i){
  size_t model_size;
  r101_models[3+i]=load(d,next_paths[i],&model_size);
  C(!gh_game_objects_add_pinned_001fece0(global,next_kinds[i],r101_models[3+i],model_size,&added)&&
    !gh_game_objects_set_file_extent(global,next_kinds[i],r101_models[3+i],model_size));
  gh_om_placement_record record;
  C(!gh_om_scene_record_at(&r101_placement,next_rows[i],&record)&&record.type==next_kinds[i]);
  gh_object_resource_bindings resources={0};fragments.bindings.resources=&resources;
  C(!gh_om_factory_create_record(&fragments,&record,&original)&&original);
  const gh_om_object *object=fragments.objects+3+i;
  const gh_om_init_state *model=(i==1||i==2)?&((const gh_om303_state*)object->initialization)->common:object->initialization;
  C(object->view.original_vtable214==next_vtables[i]&&model->hitarea_created&&model->model.ready);
  const uint8_t *node;gh_collision_pair_shape shape;
  C(!gh_hitarea_node_at(&model->hitarea,0,&node,&shape));
  if(i==2)C(!gh_hitarea_node_at(&model->hitarea,1,&node,&shape));
  if(i==0)C(model->geometry_state.box&&model->door_segments==object->view.bytes+0x650);
  else if(i==3)C(object->view.size==0x610&&w(object->view.bytes+0x548)==0x10001&&
      w(shape.record+0xe0)==4&&w(shape.record+0x1f0)==0x3f570a3d&&
      w(shape.record+0x1f4)==0x3fad9168&&w(shape.record+0x1f8)==0x3f570a3d&&
      w(shape.record+0x124)==0xbf2d9168);
  else if(i==4)C(w(object->view.bytes+0x548)==0x00280028&&
    w(shape.record+0x1f0)==0x400f5c29&&w(shape.record+0x1f4)==0x3f4ccccd);
  else C(object->view.bytes[0x60c]==6);
  if(i==4)check_351_rock(&fragments,object,&work,hitstate,&solids,&foreign_actor);
 }
 size_t canopy_size;
 r101_models[8]=load(d,"om/om57.dat",&canopy_size);
 C(!gh_game_objects_add_pinned_001fece0(global,0x357,r101_models[8],canopy_size,&added)&&
    !gh_game_objects_set_file_extent(global,0x357,r101_models[8],canopy_size));
 gh_om_placement_record canopy_record;
 C(!gh_om_scene_record_at(&r101_placement,39,&canopy_record)&&canopy_record.type==0x357);
 gh_object_resource_bindings canopy_resources={0};fragments.bindings.resources=&canopy_resources;
 init.elf=elf;init.elf_bytes=(size_t)en;
 C(!gh_om_factory_create_record(&fragments,&canopy_record,&original)&&original);
 const gh_om_object *canopy=fragments.objects+8;
 const gh_om041c_state *cloth=(const gh_om041c_state*)canopy->initialization;
 const uint8_t *canopy_bytes=canopy->view.bytes;
 C(cloth->initialized&&cloth->common.model.ready&&canopy->view.original_vtable214==0x427a58);
 C(w(canopy_bytes+0xe40)==2&&w(canopy_bytes+0xe44)==4&&w(canopy_bytes+0xe48)==38&&
    (w(canopy_bytes+0x5a0)&0x10));
 float cloth_mass=0;
 for(unsigned i=0;i<15;++i){
  float mass;memcpy(&mass,canopy_bytes+0x600+i*0x50+0x40,4);
  C(isfinite(mass)&&mass>0);
  cloth_mass+=mass;
 }
 C(fabsf(cloth_mass-5.0f)<0.00001f&&w(canopy_bytes+0xab0+37*0x18+0x10));
 uint8_t item_save_bytes[GH_CORE_SAVE_BYTES];
 init.save=(gh_core_save_view){item_save_bytes,sizeof(item_save_bytes)};
 C(!gh_core_save_system_init(init.save));
 uint8_t saved_before[GH_CORE_SAVE_BYTES];
 memcpy(saved_before,item_save_bytes,sizeof(saved_before));
 work.room=0x101;
 gh_room_state item_room;
 C(!gh_room_state_select_002bebc8(&prepare,work.room,0,&item_room));
 init.room_state=&item_room;
 fragments.bindings.room_state=&item_room;
 const char *item_paths[]={"om/omd3.dat","om/omd4.dat","om/omd5.dat"};
 for(unsigned i=0;i<3;++i){
  size_t item_size;
  const unsigned kind=0x3d3+i;
  r101_models[9+i]=load(d,item_paths[i],&item_size);
  C(!gh_game_objects_add_pinned_001fece0(global,kind,r101_models[9+i],item_size,&added)&&
    !gh_game_objects_set_file_extent(global,kind,r101_models[9+i],item_size));
  gh_om_placement_record record;
  C(!gh_om_scene_record_at(&r101_placement,43+i,&record)&&record.type==kind);
  C(!gh_om_factory_create_record(&fragments,&record,&original)&&original);
  const gh_om_object *placed=&fragments.objects[9+i];
  const uint8_t *actor=placed->view.bytes;
  C(gh_om_currency_item(placed,work.room)&&placed->registered&&placed->stage==7);
  C((w(actor+0x5b0)&0x20)&&actor[0x676]==3&&actor[0x677]==3&&!(w(actor+0x662)&0xffff));
  C(!memcmp(placed->view.alias_f0,record.bytes,12)&&!memcmp(actor+0x490,record.bytes,12));
  C(!memcmp(item_save_bytes,saved_before,sizeof(saved_before)));
 }
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3e2,0x102);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3d7,0x100);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3d7,0x103);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3d6,0x105);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3d8,0x106);
 /* Actual ISO omc2.dat, 316540/1C0068: same registered Init/scale2,
  * capacity NULL/retry, native Move, strict award boundary and full mode3. */
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3c2,0x203);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3c3,0x102);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3c3,0x103);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3c3,0x105);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3c4,0x104);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3c4,0x105);
 C(!gh_om_runtime_pickup_supported(0x105, 0x3e3) && gh_om_runtime_pickup_supported(0x104, 0x3c3) &&
   gh_om_runtime_pickup_supported(0x106, 0x3c4));
 check_registered_item_lifecycle(d, &b, &tables, &solids, 0x3c2, 0x106);
 check_registered_item_lifecycle(d, &b, &tables, &solids, 0x3c3, 0x201);
 check_registered_item_lifecycle(d, &b, &tables, &solids, 0x3c4, 0x301);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3c1,0x100);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3c8,0x100);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3d0,0x100);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3d1,0x100);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3e1,0x101);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3e0,0x101);
 check_registered_item_lifecycle(d,&b,&tables,&solids,0x3de,0x101);
 check_r700_casket_open(d,&b,&tables,&solids);
 /* Actual CreateObj and 1C0128 dispatch on the registered runtime kind. */
 const struct {uint16_t room,kind;const char *path;uint32_t scale;} drops[]={
  {0x101,0x3c1,"om/omc1.dat",0x3f800000},
  {0x101,0x3c3,"om/omc3.dat",0x40000000},
  {0x103,0x3d0,"om/omd0.dat",0x3f800000},
  {0x103,0x3e0,"om/ome0.dat",0x3f800000}
 };
 for(unsigned i=0;i<sizeof(drops)/sizeof(drops[0]);++i){
  size_t size;
  uint8_t *data=load(d,drops[i].path,&size);
  r101_models[12+i]=data;
  work.room=drops[i].room;
  C(!gh_game_objects_add_pinned_001fece0(global,drops[i].kind,data,size,&added)&&added);
  C(!gh_game_objects_set_file_extent(global,drops[i].kind,data,size));
  if(!i)check_item_capacity_null_retry(&fragments,heap,drops[i].kind);
  gh_om_runtime_create create={0};
  gh_om_object *object=NULL;
  C(!gh_om_factory_create_0030fa98(&fragments,&create,drops[i].kind,UINT16_MAX,&object));
  C(object&&object->registered&&object->view.original_vtable214==0x429b88);
  C(!gh_om_factory_initialize_runtime_item_001c0128(&fragments,object,&original)&&original);
  for(unsigned axis=0;axis<3;++axis)C(w(object->view.bytes+0x110+4*axis)==drops[i].scale);
  const gh_om_object *owned=NULL;
  C(gh_om_factory_runtime_item_owner(&fragments,&object->view,drops[i].kind,&owned)&&owned==object);
  gh_title_player_view foreign=object->view;foreign.bytes=(uint8_t *)(uintptr_t)1;
  C(!gh_om_factory_runtime_item_owner(&fragments,&foreign,drops[i].kind,&owned)&&!owned);
  gh_om_factory wrong_owner=fragments;
  C(!gh_om_factory_runtime_item_owner(&wrong_owner,&object->view,drops[i].kind,&owned));
  uint16_t saved_id=object->runtime_resource_id;object->runtime_resource_id=0;
  C(!gh_om_factory_runtime_item_owner(&fragments,&object->view,drops[i].kind,&owned));
  object->runtime_resource_id=saved_id;
  uint8_t registered=object->registered;object->registered=0;
  C(!gh_om_factory_runtime_item_owner(&fragments,&object->view,drops[i].kind,&owned));
  object->registered=registered;
  const uint8_t *resource_bytes=object->resource.bytes;object->resource.bytes++;
  C(!gh_om_factory_runtime_item_owner(&fragments,&object->view,drops[i].kind,&owned));
  object->resource.bytes=resource_bytes;
  C(gh_om_factory_runtime_item_owner(&fragments,&object->view,drops[i].kind,&owned)&&owned==object);

  const uint8_t *saved=item_save_bytes+0x28a+16*i;
  C((w(saved)&0xffff)==drops[i].room&&w(saved)>>16==drops[i].kind);
  C(!gh_om_factory_initialize_runtime_item_001c0128(&fragments,object,&original)&&original);
  C((w(item_save_bytes+0x288)&0xffff)==2+i);
 }
 /* The R102 OM331 lottery can select the same registered OMD0 model. */
 work.room=0x102;
 gh_om_runtime_create gong_drop={0};
 gh_om_object *gong_item=NULL;
 C(!gh_om_factory_create_0030fa98(&fragments,&gong_drop,0x3d0,UINT16_MAX,&gong_item));
 C(gong_item&&gong_item->registered&&gong_item->runtime_kind==0x3d0&&
   gong_item->view.original_vtable214==0x429b88);
 C(!gh_om_factory_initialize_runtime_item_001c0128(&fragments,gong_item,&original)&&original);
 C(w(item_save_bytes+0x28a+4*16)==0x03d00102u);
 C(!gh_om_factory_initialize_runtime_item_001c0128(&fragments,gong_item,&original)&&original);
 C((w(item_save_bytes+0x288)&0xffff)==6);
 /* Reuse the already loaded OMC1 resource for the R103 arena drop. */
 work.room=0x103;
 gh_om_runtime_create arena_drop={0};
 gh_om_object *arena_item=NULL;
 const gh_om_object *arena_owner=NULL;
 C(!gh_om_factory_create_0030fa98(&fragments,&arena_drop,0x3c1,UINT16_MAX,&arena_item));
 C(arena_item&&arena_item->resource.bytes==r101_models[12]);
 C(!gh_om_factory_initialize_runtime_item_001c0128(&fragments,arena_item,&original)&&original);
 C(gh_om_factory_runtime_item_owner(&fragments,&arena_item->view,0x3c1,&arena_owner)&&arena_owner==arena_item);
 C(w(item_save_bytes+0x28a+5*16)==0x03c10103u);
 C(!gh_om_factory_initialize_runtime_item_001c0128(&fragments,arena_item,&original)&&original);
 C((w(item_save_bytes+0x288)&0xffff)==7);
 work.room=0x102;
 gh_om_runtime_create orb_drop={0};
 gh_om_object *orb=NULL;
 const gh_om_object *orb_owner=NULL;
 C(!gh_om_factory_create_0030fa98(&fragments,&orb_drop,0x3e0,UINT16_MAX,&orb));
 C(orb&&orb->resource.bytes==r101_models[15]&&orb->resource.file_extent==5472);
 C(!gh_om_factory_initialize_runtime_item_001c0128(&fragments,orb,&original)&&original);
 C(gh_om_factory_runtime_item_owner(&fragments,&orb->view,0x3e0,&orb_owner)&&orb_owner==orb);
 C(w(item_save_bytes+0x28a+6*16)==0x03e00102u);
 C(!gh_om_factory_initialize_runtime_item_001c0128(&fragments,orb,&original)&&original);
 C((w(item_save_bytes+0x288)&0xffff)==8);
 /* The original fallback lottery can also select the global OMC1 in R100. */
 work.room=0x100;
 gh_om_runtime_create first_drop={0};gh_om_object *health_drop=NULL;
 C(!gh_om_factory_create_0030fa98(&fragments,&first_drop,0x3c1,UINT16_MAX,&health_drop));
 C(health_drop&&health_drop->resource.bytes==r101_models[12]&&gh_om_runtime_item_resource(health_drop));
 const gh_object_source_witness witness=health_drop->resource.source;
 health_drop->resource.source.generation++;
 C(gh_om_factory_initialize_runtime_item_001c0128(&fragments,health_drop,&original)==GH_PLACE_ARGUMENT&&
   !health_drop->initialization&&(w(item_save_bytes+0x288)&0xffff)==8);
 health_drop->resource.source=witness;
 C(!gh_om_factory_initialize_runtime_item_001c0128(&fragments,health_drop,&original)&&original);
 C(gh_om_factory_runtime_item_owner(&fragments,&health_drop->view,0x3c1,&arena_owner)&&arena_owner==health_drop);
 C(!gh_om_factory_initialize_runtime_item_001c0128(&fragments,health_drop,&original)&&original);
 C((w(item_save_bytes+0x288)&0xffff)==9&&w(item_save_bytes+0x28a+7*16)==0x03c10100u);
 health_drop->item_creator++;
 C(!gh_om_factory_runtime_item_owner(&fragments,&health_drop->view,0x3c1,&arena_owner));
 health_drop->item_creator--;
 work.room=0x101;
 C(!gh_om_placed_currency_value(0x102,0x3d5)&&!gh_om_placed_currency_value(0x101,0x3d6));
 memcpy(saved_before,item_save_bytes,sizeof(saved_before));
 gh_game_scene_tables item_tables={0};gh_collision_scroll_mutation item_collision={0};
 C(!gh_scene_actors_0012e670(&item_tables,&r101_room));
 const unsigned gold[]={200,200,1000};
 for(unsigned i=0;i<3;++i){
  gh_om_object *placed=&fragments.objects[9+i];
  uint8_t *actor=placed->view.bytes;
  int used;
  C(!gh_om_room_slot_used_002bed08(&item_room,placed->source.key,&used)&&!used);
  C(gh_om_placed_currency_value(work.room,placed->source.type)==gold[i]);
  /* Advance the actual room placement to its settled, accepted interaction. */
  actor[0x2f6]=3;
  uint16_t kind;
  memcpy(&kind,actor+0x2fe,2);
  C(kind==placed->source.type);
  actor[0x2fe]^=1;
  C(gh_om_r101_item_collect_001c24e8(placed->initialization)==GH_PLACE_UNSUPPORTED);
  C(actor[0x2f6]==3&&!gh_om_room_slot_used_002bed08(&item_room,placed->source.key,&used)&&!used);
  actor[0x2fe]^=1;
  C(!gh_om_r101_item_collect_001c24e8(placed->initialization));
  C(actor[0x2f6]==4&&actor[0x660]==1&&!w(actor+0x630));
  C(!gh_om_room_slot_used_002bed08(&item_room,placed->source.key,&used)&&used);
  C(!memcmp(item_save_bytes,saved_before,sizeof(saved_before)));
  gh_om_scene_placements reentry=r101_placement;
  reentry.native_bound=1;reentry.cursor=43+i;reentry.count=reentry.cursor+1;
  const size_t live_count=fragments.count;
  C(!gh_om_scene_bind_native_with_collision_001c3cb8(&reentry,&r101_oms,&fragments,
       &item_tables,&item_collision,&original));
  C(original&&reentry.cursor==reentry.count&&reentry.skipped==1&&!reentry.created&&fragments.count==live_count);
  C(gh_om_r101_item_collect_001c24e8(placed->initialization)==GH_PLACE_UNSUPPORTED);
 }
 C(!gh_collision_scroll_mutation_release(&item_collision));
 C(!gh_scene_actors_reset_0012e800(&item_tables));
 verify_placed_item_retirement(&fragments,&tables,&solids,&work,elf,(size_t)en);
 C(!gh_om_factory_release(&fragments)&&!pools.arenas[2].live_allocations);
 free(r101);
 /* Numeric leaf is deliberately boundedPCSX2-defaultChopZeroREFERENCE,
 nothardwareproof. Fourcallerroundingmodes mustnotchange111 vsnearest112. */
 for(unsigned m=0;m<4;m++){C(!fesetround(modes[m])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));int32_t value=777;uint32_t pc=0;C(!gh_om310_damage_rz_reference(0x3fb33333,&value,&pc)&&value==111&&!pc);C(!gh_om310_damage_rz_reference(0xbfb33333,&value,&pc)&&value==-111);C(!gh_om310_damage_rz_reference(0x3fa00000,&value,&pc)&&value==100);C(!gh_om310_damage_rz_reference(0x3f800000,&value,&pc)&&value==80);value=777;C(gh_om310_damage_rz_reference(0x49800000,&value,&pc)==GH_PLACE_UNSUPPORTED&&pc==0x18f218&&value==777);C(gh_om310_damage_rz_reference(0x7fc00000,&value,&pc)==GH_PLACE_UNSUPPORTED&&value==777);C(fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}
 for(unsigned m=0;m<4;m++){C(!fesetround(modes[m])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));for(unsigned selector=0;selector<256;selector++){uint32_t result[3],pc=0;C(!gh_om324_scale_reference((uint8_t)selector,result,&pc)&&!pc);const uint32_t raw[3]={0x40000000,0x3f99999a,0x3e4ccccd};float den[3],num[3],actual[3];memcpy(den,raw,12);memcpy(num,raw,12);memcpy(actual,result,12);if(selector==1){num[0]=1;uint32_t n=0x3fb33333;memcpy(num+1,&n,4);}else if(selector==2){uint32_t n=0x3f666666;memcpy(num,&n,4);memcpy(num+1,&n,4);}fenv_t oracle;C(!feholdexcept(&oracle));for(unsigned k=0;k<3;k++)C(fabsl((long double)actual[k]-(long double)num[k]/den[k])<0.00000006L);C(!fesetenv(&oracle));C(fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}}
 /* Independent exactbinary64 rational-product oracle for all256originalswitchinputs. */for(unsigned m=0;m<4;m++){C(!fesetround(modes[m])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));const uint32_t factors[]={0x3f800000,0x3f800000,0x3fa66666,0x3fcccccd,0x40000000,0x40133333,0x40266666,0x40400000,0x40533333};for(unsigned level=0;level<256;level++){uint16_t hp;uint32_t pc=0;C(!gh_om35d_hp_chopzero_reference((uint8_t)level,&hp,&pc)&&!pc);uint32_t bits=factors[level<=8?level:0];float f;memcpy(&f,&bits,4);fenv_t oracle;C(!feholdexcept(&oracle));double exact=(double)f*140.0;volatile uint16_t expected=(uint16_t)exact;C(hp==expected);C(!fesetenv(&oracle));C(fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO);}uint16_t hp;uint32_t pc=0;C(!gh_om35d_hp_chopzero_reference(2,&hp,&pc)&&hp==181&&!gh_om35d_hp_chopzero_reference(5,&hp,&pc)&&hp==321&&!gh_om35d_hp_chopzero_reference(8,&hp,&pc)&&hp==461);}
 C(!fesetround(FE_TONEAREST));float factor;uint32_t bits=0x3fb33333;memcpy(&factor,&bits,4);volatile float nearest=factor*80.0f;C((int)nearest==112);
 C(!gh_collision_solid_release_unit_001347e8(&solids,&foreign_actor,&frontier)&&gh_collision_solid_units_empty(&solids));C(!gh_hitarea_shapes_abort_object(&foreign_unit,&frontier)&&!gh_hitarea_object_release_empty_001fe278(&foreign_unit,&frontier)&&!gh_game_object_pool_release_001fdfa8(hitstate,&frontier));free(hitstate);C(!gh_scene_dynamic_release(&dynamic)&&!gh_scene_actors_reset_0012e800(&tables)&&!gh_collision_pairs_release(&pairs));C(!fesetround(FE_TONEAREST));gh_game_objects_destroy(local);gh_game_objects_destroy(global);C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));for(unsigned i=0;i<16;++i)free(r101_models[i]);free(file9);free(file5d);free(file54);free(file46);free(file3f);free(file24);free(file23);free(file22);free(file20);free(file10);free(filee);free(filea);free(file7);free(file5);free(file4);free(file3);free(elf);free(file);free(raw);gh_disc_close(d);puts("PASS actual R100 69-object/4-FEnv fixture and actual R101 fragment, door, canopy, pillar and persistent pickup placement");return 0;}

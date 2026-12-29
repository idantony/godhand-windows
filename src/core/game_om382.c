#include "game_om382.h"
#include "game_om_r700_373_launch.h"
#include "game_om_r202_dagger.h"
#include "game_actor_motion_r201_throw7c.h"
#include "game_actor_motion_late_take.h"
#include "game_actor_motion_r401_wait.h"
#include "game_enemy_r704.h"
#include "game_event_actor_extra.h"
#include "game_actor_motion_r202_escort.h"
#include "game_player_frame.h"
#include "game_actor_sequence.h"
#include "frame_state.h"
#include "game_player_targets.h"
static gh_object_step_status dagger_flight(gh_om382_state *,const gh_om_frame_runtime *,const gh_object_opacity_environment *,uint8_t *,float,uint32_t *);
static gh_object_step_status r700_boss_flight(gh_om382_state *,const gh_om_frame_runtime *,const gh_object_opacity_environment *,uint8_t *,float,uint32_t *);
#include "game_ray_query.h"
#include "game_actor_model_nodes.h"
#include "game_actor_external_parent.h"
#include "game_event_player_reset.h"
#include "game_actor_motion_step.h"
#include "game_enemy_weapon.h"
#include "game_enemy_actor.h"
#include "game_om300_retire.h"
#include "game_enemy_row2.h"
#include "game_enemy_em11_child.h"
#include "registered_em27_room363.h"
#include "game_player_root_delta.h"
#include "game_actor_matrix.h"
#include "game_scene_at_geometry.h"
#include "id_layout_rotation.h"

#include <fenv.h>
#include <math.h>
#include <string.h>

static uint32_t word(const uint8_t *p){uint32_t v;memcpy(&v,p,4);return v;}
static uint16_t half(const uint8_t *p){uint16_t v;memcpy(&v,p,2);return v;}
static float value(const uint8_t *p){float v;memcpy(&v,p,4);return v;}
static void put(uint8_t *p,uint32_t v){memcpy(p,&v,4);}
static void put_half(uint8_t *p,uint16_t v){memcpy(p,&v,2);}
static void put_float(uint8_t *p,float v){memcpy(p,&v,4);}
static float add(float a,float b){volatile float v=a+b;return v;}
static float mul(float a,float b){volatile float v=a*b;return v;}

/* Original EM13 companion DAT from20814C. Full resource witness prevents
 * a global OM file or another class from impersonating the embedded owner. */
/* REL26AC ordinary CreateObj36E: standalone OM6E.dat, not an EM76 borrow. */
/*2080B8+2260 is the real padded embedded DAT, not standalone OM6A. */
int gh_om_r700_36a_view(const gh_object_view *v)
{
  if (!v || v->kind != 0x36a || !v->bytes || !v->file_extent_known || v->file_extent != 8448u ||
      v->file_extent > v->size || !v->source.owner || v->source.kind != 0x36a ||
      gh_game_objects_validate_source(v->source.owner, &v->source, v->bytes, v->file_extent))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < v->file_extent; i++)
    hash = (hash ^ v->bytes[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0xb8b543951d93d8be);
}
int gh_om_r700_36a_resource(const gh_om_object *o)
{
  return o && o->runtime_created && o->runtime_kind == 0x36a && o->runtime_resource_id == 0xffff &&
         !o->source.bytes && o->view.size == 0x790 && o->view.original_vtable214 == 0x42aa98 &&
         o->acquired && o->resource_manager == o->resource.source.owner &&
         gh_om_r700_36a_view(&o->resource);
}
int gh_om_ev7b_36e_view(const gh_object_view *v)
{
  if (!v || v->kind != 0x36e || !v->bytes || !v->file_extent_known || v->file_extent != 26848 ||
      v->size < v->file_extent)
    return 0;
  uint64_t h = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < v->file_extent; i++)
    h = (h ^ v->bytes[i]) * UINT64_C(1099511628211);
  return h == UINT64_C(0x61008c08e22d7c79);
}
int gh_om_ev7b_36e_resource(const gh_om_object *o)
{
  return o && o->runtime_created && o->runtime_kind == 0x36e && o->runtime_resource_id == 0xffff &&
         !o->source.bytes && o->view.size == 0x790 && o->view.original_vtable214 == 0x42aa98 &&
         gh_om_ev7b_36e_view(&o->resource);
}
static int ev7b_36e_link(gh_om_factory *f, gh_om_object *o, gh_actor_model *parent)
{
  const gh_event_actor_factory *actor = gh_event_actor_ev7b_el4d_owner(parent);
  void *registered = NULL;
  return f && f->bound && f->bindings.work && f->bindings.work->room == 0x700 && actor &&
         actor->bindings.pools == f->bindings.pools && parent->work == f->bindings.work &&
         gh_om_ev7b_36e_resource(o) && o->stage == 4 && o->registered && o->acquired &&
         (o->resource_manager == f->bindings.room_objects || o->resource_manager == f->bindings.objects) &&
         !gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                          o->resource.file_extent) &&
         !gh_room_object_lookup(f->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, f, &registered) &&
         registered == o;
}
gh_scene_placement_status gh_om_ev7b_36e_attach(gh_om_factory *f, gh_om_object *o, gh_actor_model *parent,
                                                uint32_t *pc)
{
  if (!pc)
    return GH_PLACE_ARGUMENT;
  *pc = 0x1cfa20;
  if (!ev7b_36e_link(f, o, parent) || !o->initialization || !o->initialization->model.ready)
    return GH_PLACE_ARGUMENT;
  gh_actor_model *child = &o->initialization->model;
  const gh_actor_part *part;
  if (gh_actor_model_part_at(child, 0, &part) || !part->alias_d0)
    return GH_PLACE_BOUNDS;
  if (child->external_owner &&
      (child->external_owner != o || child->external_parent != parent || child->external_parent_index != 4))
    return GH_PLACE_BUSY;
  if (!child->external_owner) {
    if (gh_actor_model_bind_external_parent(child, 0, parent, 4, o))
      return GH_PLACE_UNSUPPORTED;
    memset(part->alias_d0, 0, 12);
    memset(part->bytes + 0x100, 0, 12);
    memset(o->view.bytes + 0x610, 0, 12);
    memset(o->view.bytes + 0x620, 0, 12);
    put(o->view.bytes + 0x604, 4);
    put(o->view.bytes + 0x2f4, 0x100);
    o->view.bytes[0x664] = 0;
  }
  const gh_event_weapon_attachment link = {&o->view, child, &parent->root, parent, 4};
  if (gh_event_weapon_follow_001cf3a8(&link, GH_STATIC_BINARY32_REFERENCE, pc) ||
      gh_actor_model_update_hierarchy_00149eb8(child, GH_STATIC_BINARY32_REFERENCE))
    return GH_PLACE_UNSUPPORTED;
  *pc = 0;
  return GH_PLACE_OK;
}
gh_scene_placement_status gh_om_ev7b_36e_retire(gh_om_factory *f, gh_om_object *o, gh_actor_model *parent,
                                                gh_se_voice_engine *voices, uint32_t *pc)
{
  if (!pc)
    return GH_PLACE_ARGUMENT;
  *pc = 0x312708;
  if (!ev7b_36e_link(f, o, parent))
    return GH_PLACE_ARGUMENT;
  if (!o->initialization || o->initialization->stage < 6) {
    gh_scene_placement_status status = gh_om_ev7b_36e_abort_prefix(f, o);
    if (!status)
      *pc = 0;
    return status;
  }
  if (o->initialization) {
    gh_actor_model *child = &o->initialization->model;
    if (child->external_owner) {
      if (child->external_owner != o || child->external_parent != parent ||
          child->external_parent_index != 4 || gh_actor_model_clear_external_parent(child, o))
        return GH_PLACE_BUSY;
    }
  }
  return gh_om_retire_mark_00312708(f, o->handle, voices, pc) ? GH_PLACE_BUSY : GH_PLACE_OK;
}

int gh_om_r506_37a_resource(const gh_om_object *o)
{
  if (!o || !o->runtime_created || o->runtime_kind != 0x37a || o->source.bytes ||
      o->runtime_resource_id != 0xffff || !o->acquired || !o->resource_manager ||
      o->resource.kind != 0x37a || !o->resource.file_extent_known || o->resource.file_extent != 61952 ||
      o->resource.size < 61952 || !o->resource.bytes ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes, 61952))
    return 0;
  uint64_t h = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < 61952; i++)
    h = (h ^ o->resource.bytes[i]) * UINT64_C(1099511628211);
  return h == UINT64_C(0x8bd43d5fee4b1978);
}
const gh_om_object *gh_om_r506_37a_model_owner(const gh_actor_model *model)
{
  if (!model || model->native_identity != model || !model->pools || !model->pools->initialized ||
      !model->work || model->work->room != 0x506)
    return NULL;
  const gh_room_pools *pools = model->pools;
  if (!pools->objects || pools->object_slots > pools->object_capacity)
    return NULL;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *r = pools->objects + i;
    if (r->kind != GH_ROOM_OBJECT_OM || !r->owner || !r->object)
      continue;
    const gh_om_factory *f = r->owner;
    const gh_om_object *o = r->object;
    if (!f->bound || f->bindings.work != model->work || f->bindings.pools != pools || !o->initialization ||
        o->r506_factory != f || o->handle != r->handle || o->resource_manager != f->bindings.room_objects ||
        o->stage != 4 || !o->registered || !gh_om_r506_37a_resource(o) ||
        o->view.bytes != model->root.bytes || o->view.size != 0x790 || model->root.size != 0x790 ||
        model != &o->initialization->model || o->initialization->object != o ||
        o->initialization->bindings != f->bindings.initializer || o->initialization->stage != 6 ||
        !model->bound || !model->ready || !model->parts_ready)
      continue;
    return o;
  }
  return NULL;
}
int gh_om_r506_37a_motion_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                     uint32_t start, unsigned blend, uint16_t flags)
{
  const gh_om_object *o = b ? gh_om_r506_37a_model_owner(b->model) : NULL;
  if (!o || b->work != b->model->work || b->resource != o->resource.bytes || b->resource_bytes != 61952 ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_handle ||
      b->borrowed_resource_pools || b->borrowed_resource_snapshot_known || start || blend || flags)
    return 0;
  const uint8_t *p = o->view.bytes;
  if (!p[0x2f4] && p[0x2f5] == 7 && p[0x2f6] == 0xc && p[0x2f7] <= 1)
    return mot == word(b->resource + 0x24) && seq == (p[0x2f7] ? word(b->resource + 0x28) : SIZE_MAX);
  return seq == SIZE_MAX && !p[0x2f4] && p[0x2f5] == 7 && !p[0x2f7] &&
         ((!p[0x2f6] && mot == word(b->resource + 12)) ||
          (p[0x2f6] == 0x1c && mot == word(b->resource + 0x58)));
}

static int r506_37a_parent(const gh_enemy_actor *a)
{
  const gh_enemy_entry *e = a ? &a->entry : NULL;
  return e && a->bound && e->b.work && e->b.work->room == 0x506 && e->object.view.bytes &&
         e->request.object_kind == 0x213 && e->request.dependency_kind == 0x213 &&
         gh_enemy_mixed_matches_runtime(&e->request, 0x506, word(e->object.view.bytes + 0x564)) &&
         gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) &&
         e->resource.file_extent == 4078464;
}
gh_actor_motion_status gh_enemy_r506_37a_initialize_00205e24(gh_enemy_actor *a, uint32_t *frontier)
{
  if (!frontier || !r506_37a_parent(a))
    return GH_ACTOR_MOTION_ARGUMENT;
  *frontier = 0x205e24;
  if (a->r506_37a_stage == 4)
    return GH_ACTOR_MOTION_OK;
  gh_om_factory *f = a->b.om_factory;
  if (!f || f->bindings.work != a->entry.b.work || f->bindings.pools != a->entry.b.pools)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_om_object *o = a->r506_37a.object;
  if (!a->r506_37a_stage) {
    if (gh_om_factory_create_0030fa98(f, &a->r506_37a, 0x37a, 0xffff, &o)) {
      *frontier = f->frontier;
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    if (!o) {
      a->r506_37a_stage = 4;
      return GH_ACTOR_MOTION_OK;
    }
    o->r506_parent = &a->entry;
    o->r506_parent_handle = a->entry.handle;
    o->r506_factory = f;
    a->r506_37a_stage = 1;
  }
  if (!o || !gh_om_r506_37a_resource(o) || o->r506_parent != &a->entry ||
      o->r506_parent_handle != a->entry.handle)
    return GH_ACTOR_MOTION_ARGUMENT;
  if (a->r506_37a_stage == 1) {
    if (gh_om_factory_initialize_runtime_weapon_001c9268(f, o)) {
      *frontier = f->frontier;
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    memcpy(o->view.alias_f0, a->entry.object.view.alias_f0, 12);
    memcpy(o->view.bytes + 0x490, o->view.alias_f0, 12);
    memset(o->view.bytes + 0x100, 0, 12);
    put(a->entry.object.view.bytes + 0x708, o->handle);
    a->r506_37a_stage = 2;
  }
  gh_om382_state *s = (gh_om382_state *)o->initialization;
  if (a->r506_37a_stage == 2) {
    const gh_actor_part *part;
    if (gh_actor_model_part_at(&s->common.model, 0, &part) || !part->alias_d0 ||
        gh_actor_model_bind_external_parent(&s->common.model, 0, &a->entry.initialize.model.model, 2, o))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    memset(part->alias_d0, 0, 12);
    memset(part->bytes + 0x100, 0, 12);
    memset(o->view.bytes + 0x610, 0, 12);
    memset(o->view.bytes + 0x620, 0, 12);
    put(o->view.bytes + 0x604, 2);
    o->view.bytes[0x2f4] = o->view.bytes[0x2f6] = o->view.bytes[0x2f7] = o->view.bytes[0x664] = 0;
    o->view.bytes[0x2f5] = 1;
    a->r506_37a_stage = 3;
  }
  if (a->r506_37a_stage == 3) {
    const gh_event_weapon_attachment link = {&o->view, &s->common.model, &a->entry.object.view,
                                             &a->entry.initialize.model.model, 2};
    if (gh_event_weapon_follow_001cf3a8(&link, GH_STATIC_BINARY32_REFERENCE, frontier) ||
        gh_actor_model_update_hierarchy_00149eb8(&s->common.model, GH_STATIC_BINARY32_REFERENCE))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    if (!a->b.actors || !a->b.weapon_scroll)
      return GH_ACTOR_MOTION_ARGUMENT;
    uint64_t key;
    uint32_t changed;
    memcpy(&key, o->view.bytes + 0x540, 8);
    if (gh_collision_scroll_set_key_enabled_001331b8(a->b.actors, a->b.weapon_scroll, key, 0, &changed))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    put(o->view.bytes + 0x2f4, 0x00000700u);
    a->r506_37a_stage = 4;
  }
  *frontier = 0;
  return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_enemy_r506_37a_entry_001d0778(gh_enemy_actor *a, uint32_t *frontier)
{
  if (!frontier || !r506_37a_parent(a) || a->r506_37a_stage != 4)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_om_object *o = a->r506_37a.object;
  if (!o) {
    *frontier = 0;
    return GH_ACTOR_MOTION_OK;
  }
  if (o->r506_parent != &a->entry || word(a->entry.object.view.bytes + 0x708) != o->handle ||
      !o->initialization || !gh_om_r506_37a_model_owner(&o->initialization->model))
    return GH_ACTOR_MOTION_ARGUMENT;
  put(o->view.bytes + 0x2f4, 0x001c0700u);
  *frontier = 0;
  return GH_ACTOR_MOTION_OK;
}
const gh_om_object *gh_enemy_r506_37a_object(const gh_enemy_actor *a)
{
  if (!r506_37a_parent(a) || a->r506_37a_stage != 4)
    return NULL;
  const gh_om_object *o = a->r506_37a.object;
  return o && o->initialization && o->r506_parent == &a->entry &&
                 o->r506_parent_handle == a->entry.handle &&
                 word(a->entry.object.view.bytes + 0x708) == o->handle &&
                 gh_om_r506_37a_model_owner(&o->initialization->model) &&
                 o->initialization->model.external_owner == o &&
                 o->initialization->model.external_parent == &a->entry.initialize.model.model &&
                 o->initialization->model.external_parent_index == 2
             ? o
             : NULL;
}
gh_actor_motion_status gh_enemy_r506_37a_attack_001d0678(gh_enemy_actor *a, unsigned hot,
                                                         uint32_t *frontier)
{
  const gh_om_object *o = gh_enemy_r506_37a_object(a);
  if (!o || !frontier || hot > 1)
    return GH_ACTOR_MOTION_ARGUMENT;
  put(o->view.bytes + 0x2f4, 0x000c0700u | (hot << 24));
  ((gh_om382_state *)o->initialization)->r506_attack_effect_stage = 1;
  *frontier = 0;
  return GH_ACTOR_MOTION_OK;
}
int gh_om_r506_37a_attack_effect(const gh_actor_model *m, const gh_effect_create_call *q)
{
  const gh_om_object *o = gh_om_r506_37a_model_owner(m);
  if (!o || !q)
    return 0;
  const gh_om382_state *s = (const gh_om382_state *)o->initialization;
  const uint8_t *p = o->view.bytes;
  return q == &s->landing_effect && s->r506_attack_effect_stage == 2 && s->motion.complete &&
         q->configuration_model == m && q->request.actor == &o->view && q->request.bank == 0x6f &&
         q->request.index == (p[0x2f7] ? 0xb : 0xa) && !q->request.mode && q->request.selector == -1 &&
         !p[0x2f4] && p[0x2f5] == 7 && p[0x2f6] == 0xd && p[0x2f7] <= 1 && !half(p + 0x570) &&
         word(p + 0x574) == 2;
}
gh_actor_motion_status gh_enemy_r506_37a_idle_001d05c0(gh_enemy_actor *a, uint32_t *frontier)
{
  const gh_om_object *o = gh_enemy_r506_37a_object(a);
  if (!o || !frontier)
    return GH_ACTOR_MOTION_ARGUMENT;
  put(o->view.bytes + 0x2f4, 0x700u);
  *frontier = 0;
  return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_enemy_r506_37a_mark(gh_enemy_actor *a, gh_se_voice_engine *voices,
                                              uint32_t *frontier)
{
  if (!a || !frontier)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_om_object *o = a->r506_37a.object;
  if (!o || !o->r506_parent)
    return GH_ACTOR_MOTION_OK;
  if (o->r506_parent != &a->entry || word(a->entry.object.view.bytes + 0x708) != o->handle ||
      !o->initialization || !gh_om_r506_37a_model_owner(&o->initialization->model))
    return GH_ACTOR_MOTION_UNSUPPORTED;
  if (gh_actor_model_clear_external_parent(&o->initialization->model, o))
    return GH_ACTOR_MOTION_UNSUPPORTED;
  if (gh_om_retire_mark_00312708(o->r506_factory, o->handle, voices, frontier))
    return GH_ACTOR_MOTION_UNSUPPORTED;
  o->r506_parent = NULL;
  put(a->entry.object.view.bytes + 0x708, 0);
  return GH_ACTOR_MOTION_OK;
}

static gh_scene_placement_status placement_status(gh_actor_model_status status)
{
    switch(status){
    case GH_ACTOR_MODEL_OK:return GH_PLACE_OK;
    case GH_ACTOR_MODEL_ARGUMENT:return GH_PLACE_ARGUMENT;
    case GH_ACTOR_MODEL_BOUNDS:return GH_PLACE_BOUNDS;
    case GH_ACTOR_MODEL_MEMORY:return GH_PLACE_MEMORY;
    case GH_ACTOR_MODEL_BUSY:return GH_PLACE_BUSY;
    default:return GH_PLACE_UNSUPPORTED;
    }
}

static gh_object_step_status dagger_warning(gh_om382_state *,const gh_om_frame_runtime *,const gh_object_opacity_environment *,uint32_t *);
static gh_object_step_status stop(uint32_t *frontier,uint32_t address,gh_object_step_status status);
#include "game_om_r500_1a_3b1.inc"
gh_scene_placement_status gh_om382_construct_001c9140(void *data,size_t size,gh_title_player_view *out)
{
    return placement_status(gh_om_weapon_construct_001c9140(data,size,out));
}

gh_scene_placement_status gh_om382_initialize_001c9268(gh_om382_state *s,gh_om_object *object,
    const gh_om_initializer_bindings *b,int *out)
{
    if(!s||!object||!b||!out)return GH_PLACE_ARGUMENT;
    const int paper=object->runtime_created&&object->runtime_kind==0x376&&!object->source.bytes;
    const int room_weapon=object->runtime_created&&object->runtime_kind==0x363&&!object->source.bytes;
    /* 284F10 creates the item held by EMA2 in R500. 429FA0[50]
     * selects durability 100, then 1C96A8 selects mode 00/00/02. */
    const int held_b1=object->runtime_created&&object->runtime_kind==0x3b1&&!object->source.bytes&&
        b->work&&b->work->room==0x500;
    const int em11=gh_om3b8_parent(object)!=NULL;
    const int dagger =
        (object->runtime_created && object->runtime_kind == 0x365 && !object->source.bytes && b->work &&
         (b->work->room == 0x201 || b->work->room == 0x202 || b->work->room == 0x206 || b->work->room == 0x700)) ||
        (b->work && b->work->room == 0x704 && gh_om_r704_37e_resource(object));
    const int r506 = gh_om_r506_37a_resource(object);
    const int ev7b=gh_om_ev7b_36e_resource(object);
    const int native36a=b->work&&(b->work->room==0x700||b->work->room==0x401)&&gh_om_r700_36a_resource(object);
    const int native373=b->work&&b->work->room==0x700&&gh_om_r700_373_resource(object);
    if (!paper && !room_weapon && !held_b1 && !dagger && !em11 && !r506 && !ev7b && !native373 && !native36a &&
        (object->runtime_created || !gh_om_placed_weapon_kind(object->source.type)))
      return GH_PLACE_ARGUMENT;
    *out=0;
    s->frontier=0;
    int initialized=0;
    gh_scene_placement_status status=gh_om_common_initialize_001b6fb8(&s->common,object,b,&initialized);
    if(status||!initialized){
        s->frontier=s->common.frontier?s->common.frontier:0x1b6fb8;
        return status?status:GH_PLACE_UNSUPPORTED;
    }
    uint8_t *p=object->view.bytes;
    if(s->common.stage==3){
        put(p+0x600,0);
        put(p+0x604,0);
        put(p+0x630,0);
        /* Original429FA0[3A9-361] ->1C932C:90; 3AB ->1C9314:60, parked by 1C9644..50. */
        put(p+0x668,(object->source.type==0x3a9||object->source.type==0x3a8||object->source.type==0x379)?90:(object->source.type==0x3b4||object->source.type==0x3aa||object->source.type==0x3ab||object->source.type==0x3ae||object->source.type==0x363)?60:room_weapon?60:100);
        s->common.stage=4;
    }
    if(s->common.stage==4){
        if(!b->init||!b->shapes){s->frontier=0x1fe0e8;return GH_PLACE_UNSUPPORTED;}
        gh_actor_model_status model_status=gh_om_weapon_spheres_001c9268(&s->common.model,
            &object->view,b->init,b->shapes,s->hit,s->shape_index,&s->hit_owned,&s->hit_phase,&s->frontier);
        if(model_status)return placement_status(model_status);
        put(p+0x654,(uint32_t)s->shape_index[0]);
        if(s->hit[1].bytes)put(p+0x65c,(uint32_t)s->shape_index[1]);
        s->common.stage=5;
    }
    if(s->common.stage==5){
      if (em11) {
        if (!b->effects || !b->effects->storage.effects || b->effects->work != b->work || !b->init ||
            b->effects->random != &b->init->random) {
          s->frontier = 0x1c957c;
          return GH_PLACE_UNSUPPORTED;
        }
        for (; s->em11_effect_stage < 2; s->em11_effect_stage++) {
          unsigned i = s->em11_effect_stage;
          gh_effect_create_call *call = &s->em11_effect[i];
          if (!call->active) {
            const gh_effect_create_request q = {.bank = 0x69,
                                                .index = i ? 9u : 4u,
                                                .actor = &object->view,
                                                .mode = i ? -1 : 8,
                                                .selector = -1};
            if (gh_effect_create_begin(call, &q)) {
              s->frontier = 0x306528;
              return GH_PLACE_UNSUPPORTED;
            }
          }
          gh_effect_create_bindings fx = *b->effects;
          fx.model = &s->common.model;
          gh_effect_status status = gh_game_effect_create_00306528(call, &fx);
          if (status || !call->complete) {
            s->frontier = call->frontier ? call->frontier : 0x306528;
            return GH_PLACE_UNSUPPORTED;
          }
        }
      }
        if(object->source.type==0x3ae){
            if(!s->pod_stage){
                gh_bundle bundle;gh_bundle_entry bank;
                if(gh_bundle_open(object->resource.bytes,object->resource.file_extent,&bundle)||gh_bundle_find(&bundle,"EFF",0,&bank)){
                    s->frontier=0x305758;return GH_PLACE_BOUNDS;
                }
                s->pod_bank=(gh_effect_view){bank.bytes,bank.size};s->pod_resource=object->resource;s->pod_stage=1;
            }
            if(object->resource.bytes!=s->pod_resource.bytes||object->resource.file_extent!=s->pod_resource.file_extent||
               gh_game_objects_validate_source(object->resource_manager,&s->pod_resource.source,s->pod_resource.bytes,s->pod_resource.file_extent)){
                s->frontier=0x305758;return GH_PLACE_ARGUMENT;
            }
            if(!b->effects||!b->effects->storage.effects||!b->init||b->effects->work!=b->work||b->effects->random!=&b->init->random||
               (b->effects->model&&b->effects->model!=&s->common.model)){
                s->frontier=0x305758;return GH_PLACE_UNSUPPORTED;
            }
            if(s->pod_stage==1){
                s->pod_effects=b->effects->storage.effects;
                if(gh_game_effects_register_206_00305758(s->pod_effects,s->pod_bank)){
                    s->frontier=s->pod_effects->frontier?s->pod_effects->frontier:0x305758;return GH_PLACE_UNSUPPORTED;
                }
                s->pod_registered=1;s->pod_stage=2;
            }
            if(s->pod_stage==2){
                if(s->pod_effects!=b->effects->storage.effects){s->frontier=0x306528;return GH_PLACE_ARGUMENT;}
                if(!s->pod_effect.active){const gh_effect_create_request request={.bank=0x206,.index=1,.actor=&object->view,.mode=8,.selector=-1};
                    if(gh_effect_create_begin(&s->pod_effect,&request)){s->frontier=0x306528;return GH_PLACE_UNSUPPORTED;}}
                gh_effect_create_bindings fx=*b->effects;fx.model=&s->common.model;
                if(gh_game_effect_create_00306528(&s->pod_effect,&fx)||!s->pod_effect.complete){s->frontier=s->pod_effect.frontier?s->pod_effect.frontier:0x306528;return GH_PLACE_UNSUPPORTED;}
                s->pod_stage=3;
            }
        }
        for(unsigned i=0;i<s->common.model.script.mesh_count;i++){
            const gh_actor_node_packets *node;
            if(gh_actor_model_packet_at(&s->common.model,i,&node)){
                s->frontier=0x14b6f8;
                return GH_PLACE_BOUNDS;
            }
            if(node->node[0x40c]==0x40&&gh_actor_model_node_or_flags(&s->common.model,i,0x380,1)){
                s->frontier=0x1b7280;
                return GH_PLACE_UNSUPPORTED;
            }
        }
        /*1C96D0 changes only scale for36A, retaining constructor-zero mode. */
        if(native36a){put(p+0x110,0x3fa66666);put(p+0x114,0x3fa66666);put(p+0x118,0x3fa66666);}
        p[0x2f4]=0;
        p[0x2f5] = (paper || room_weapon || held_b1 || dagger || em11 || r506 || native373 || native36a ||
                    (gh_om_placed_weapon_kind(object->source.type) && object->source.type != 0x382))
                       ? 0
                       : 0x17;
        p[0x2f6] = gh_om_parked_weapon_kind(object->source.type) ? 3
                   : (paper || room_weapon || held_b1 || dagger || em11 || r506 || native373 ||
                      (!object->runtime_created && gh_om_ground_weapon_kind(object->source.type)))
                       ? 2
                       : 0;
        p[0x2f7]=0;
        put(p+0x5b8,word(p+0x5b8)&~0x40u);
        p[0x688]=0;
        put(p+0x68c,0);
        if(paper)put(p+0x2d0,(word(p+0x2d0)&~0x20000000u)|0x80000000u);
        s->common.stage=6;
    }
    *out=1;
    return GH_PLACE_OK;
}

gh_scene_placement_status gh_om382_abort(gh_om382_state *s)
{
    if(!s)return GH_PLACE_ARGUMENT;
    if(s->pod_effects&&s->common.object){int live=0;if(gh_effect_create_actor_has_live_refs(s->pod_effects,&s->common.object->view,&live)||live)return GH_PLACE_BUSY;}
    gh_scene_placement_status released=gh_om3ae_release_bank_001c921c(s);if(released)return released;
    const gh_actor_model_status status=gh_om_weapon_spheres_release(s->hit,&s->hit_owned,&s->frontier);
    if(status)return placement_status(status);
    return gh_om_initialize_abort(&s->common);
}

const gh_om_object *gh_om3b8_registered_owner(const gh_actor_model *m, const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  if (!m || m->native_identity != m || !m->ready || !m->bound || !m->parts_ready || !m->part_count ||
      !m->pools || !m->work)
    return NULL;
  const gh_room_pools *p = m->pools;
  if (!p->initialized || !p->objects || p->object_slots > p->object_capacity)
    return NULL;
  for (size_t i = 0; i < p->object_slots; i++) {
    const gh_room_object_binding *b = p->objects + i;
    if (b->kind != GH_ROOM_OBJECT_OM || !b->owner || !b->object)
      continue;
    const gh_om_factory *f = b->owner;
    const gh_om_object *o = b->object;
    if (!f->bound || f != o->em11_factory || f->bindings.pools != p || f->bindings.work != m->work ||
        m->work->room != 0x605 || !o->runtime_created || o->runtime_kind != 0x3b8 ||
        o->runtime_resource_id != 0xffff || o->source.bytes || !o->em11_parent_handle || !o->registered ||
        !o->acquired || o->handle != b->handle || (o->stage != 4 && o->stage != 7) || !o->initialization ||
        o->view.bytes != m->root.bytes || o->view.size != 0x790 || m->root.size != 0x790 ||
        word(o->view.bytes + 0x214) != 0x42aa98 || half(o->view.bytes + 0x2fe) != 0x3b8 ||
        !o->resource_manager || !o->resource.file_extent_known || o->resource.kind != 0x3b8 ||
        gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                        o->resource.file_extent) ||
        !o->em11_bank_owner || o->em11_bank_resource.kind != 0x211 ||
        !o->em11_bank_resource.file_extent_known ||
        gh_game_objects_validate_source(o->em11_bank_owner, &o->em11_bank_resource.source,
                                        o->em11_bank_resource.bytes, o->em11_bank_resource.file_extent))
      continue;
    const gh_om382_state *s = (const gh_om382_state *)o->initialization;
    if (&s->common.model != m || s->common.object != o || s->common.bindings != f->bindings.initializer ||
        s->common.stage < 5)
      continue;
    if (factory)
      *factory = f;
    return o;
  }
  return NULL;
}
int gh_om3b8_init_effect_request(const gh_actor_model *m, const gh_effect_create_call *c)
{
  const gh_om_object *o = gh_om3b8_registered_owner(m, NULL);
  if (!o || !c || !c->active || !gh_om3b8_parent(o))
    return 0;
  const gh_om382_state *s = (const gh_om382_state *)o->initialization;
  unsigned i = s->em11_effect_stage;
  return i < 2 && c == &s->em11_effect[i] && s->common.stage == 5 && c->request.bank == 0x69 &&
         c->request.index == (i ? 9u : 4u) && c->request.actor == &o->view &&
         c->request.mode == (i ? -1 : 8) && c->request.selector == -1 && !c->configuration_model &&
         !c->attachment_selector && !c->configuration_305e88 && !c->configuration_positioned;
}
int gh_om3b8_effect_row(const gh_actor_model *m, uint32_t profile, gh_effect_view row)
{
  const gh_om_object *o = gh_om3b8_registered_owner(m, NULL);
  if (!o || !row.bytes || row.size != 0x2f0)
    return 0;
  const gh_om382_state *s = (const gh_om382_state *)o->initialization;
  const unsigned i = profile == 0x00040069u ? 0u : profile == 0x00090069u ? 1u : 2u;
  if (i == 2)
    return 0;
  const gh_effect_create_call *c = &s->em11_effect[i];
  const unsigned count = i ? 5u : 2u;
  if (!c->active || c->count != count || !c->est.bytes || c->est.size < 16 + (size_t)count * 0x2f0)
    return 0;
  for (unsigned j = 0; j < count; j++)
    if (row.bytes == c->est.bytes + 16 + (size_t)j * 0x2f0)
      return 1;
  return 0;
}

const gh_om_object *gh_om3ae_registered_owner(const gh_actor_model *m,const gh_om_factory **factory)
{
 if(factory)*factory=NULL;
 if(!m||m->native_identity!=m||!m->ready||!m->bound||!m->parts_ready||m->part_count<5||!m->pools||!m->work)return NULL;
 const gh_room_pools *p=m->pools;if(!p->initialized||!p->objects||p->object_slots>p->object_capacity)return NULL;
 for(size_t i=0;i<p->object_slots;i++){
  const gh_room_object_binding *b=p->objects+i;if(b->kind!=GH_ROOM_OBJECT_OM||!b->owner||!b->object)continue;
  const gh_om_factory *f=b->owner;const gh_om_object *o=b->object;
  if(!f->bound||f->bindings.pools!=p||f->bindings.work!=m->work||!o->registered||!o->acquired||o->handle!=b->handle||
     (o->stage!=4&&o->stage!=7)||o->runtime_created||o->source.type!=0x3ae||!o->source.bytes||!o->initialization||!o->view.bytes||
     o->view.size!=0x790||o->view.alias_f0!=o->view.bytes+0xb0||o->view.original_vtable214!=0x42aa98||
     memcmp(o->view.bytes+0x214,"\230\252\102\0",4)||o->view.bytes[0x2fe]!=0xae||o->view.bytes[0x2ff]!=3||
     o->resource.kind!=0x3ae||!o->resource_manager||!o->resource.file_extent_known||!o->resource.file_extent||o->resource.file_extent>o->resource.size)continue;
  const gh_om382_state *s=(const gh_om382_state*)o->initialization;
  if(&s->common.model!=m||s->common.object!=o||s->common.bindings!=f->bindings.initializer||s->common.stage<5||
     s->pod_stage<2||!s->pod_registered||!s->pod_effects||m->root.bytes!=o->view.bytes||
     m->root.alias_f0!=o->view.alias_f0||m->root.size!=0x790||m->root.original_vtable214!=0x42aa98||
     s->pod_resource.bytes!=o->resource.bytes||s->pod_resource.file_extent!=o->resource.file_extent||
     gh_game_objects_validate_source(o->resource_manager,&s->pod_resource.source,s->pod_resource.bytes,s->pod_resource.file_extent)||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))continue;
  if(factory)*factory=f;return o;
 }return NULL;
}
int gh_om3ae_init_effect_request(const gh_actor_model *m,const gh_effect_create_call *c)
{
 const gh_om_object *o=gh_om3ae_registered_owner(m,NULL);if(!o||!c||!c->active)return 0;
 const gh_om382_state *s=(const gh_om382_state*)o->initialization;
 return c==&s->pod_effect&&s->common.stage==5&&s->pod_stage==2&&c->request.bank==0x206&&c->request.index==1&&
  c->request.actor==&o->view&&c->request.mode==8&&c->request.selector==-1&&!c->configuration_model&&
  !c->attachment_selector&&!c->configuration_305e88;
}
gh_scene_placement_status gh_om3ae_release_bank_001c921c(gh_om382_state *s)
{
 if(!s)return GH_PLACE_ARGUMENT;if(!s->pod_registered)return GH_PLACE_OK;
 int live=0;if(!s->common.object||gh_effect_create_actor_has_live_refs(s->pod_effects,&s->common.object->view,&live)||live){s->frontier=0x306200;return GH_PLACE_UNSUPPORTED;}
 if(gh_game_effects_release_206_00305778(s->pod_effects,s->pod_bank)){
  s->frontier=s->pod_effects->frontier?s->pod_effects->frontier:0x305778;return GH_PLACE_UNSUPPORTED;
 }
 s->pod_registered=0;return GH_PLACE_OK;
}

static gh_object_step_status stop(uint32_t *frontier,uint32_t address,gh_object_step_status status)
{
    *frontier=address;
    return status;
}

static gh_object_step_status select_clip(gh_om382_state *s,unsigned index,uint32_t *frontier)
{
    gh_om_object *object=s->common.object;
    if(!s->clip[index].bytes){
        gh_bundle bundle;
        if(gh_bundle_open(object->resource.bytes,object->resource.file_extent,&bundle)||
           gh_bundle_at(&bundle,2+index,&s->clip[index])||memcmp(s->clip[index].tag,"MOT",3))
            return stop(frontier,0x2a8578,GH_OBJSTEP_UNSUPPORTED);
    }
    const gh_actor_motion_bindings b={.model=&s->common.model,.work=s->common.bindings->work,
        .resource=object->resource.bytes,.resource_bytes=object->resource.file_extent};
    gh_actor_motion_status status;
    uint32_t pc=0;
    if(!index){
        status=gh_actor_motion_begin_002a8578(&s->motion,&b,s->clip[index].offset,SIZE_MAX,0);
        pc=s->motion.frontier;
    }else{
        if(!s->select_motion.active){
            status=gh_actor_motion_call_open_002a8578(&s->select_motion,&s->motion,&b,
                s->clip[index].offset,SIZE_MAX,0);
            if(status)return stop(frontier,s->select_motion.frontier?s->select_motion.frontier:0x2a8578,
                GH_OBJSTEP_UNSUPPORTED);
        }
        status=gh_actor_motion_call_step_002a8578(&s->select_motion);
        pc=s->select_motion.frontier;
    }
    return status?stop(frontier,pc?pc:0x2a8578,GH_OBJSTEP_UNSUPPORTED):GH_OBJSTEP_OK;
}

/* Original shared 00/01 (1CA040) after an ordinary weapon or paper attach. */
static gh_object_step_status weapon_attached(gh_om382_state *s,const gh_om_frame_runtime *runtime,
    float rate,uint32_t *frontier)
{
    gh_title_player_view *view=&s->common.object->view;
    uint8_t *p=view->bytes;
    if(!p[0x2f6]){
        p[0x531]=0xff;
        if(!runtime->release_effect)return stop(frontier,0x306200,GH_OBJSTEP_UNSUPPORTED);
        const gh_actor_motion_status status=runtime->release_effect(runtime->context,view,8,2,frontier);
        if(status)return stop(frontier,*frontier?*frontier:0x306200,
            status==GH_ACTOR_MOTION_UNSUPPORTED?GH_OBJSTEP_UNSUPPORTED:GH_OBJSTEP_CALLEE);
        p[0x2f6]=1;
    }
    const float timer=value(p+0x684);
    if(!isfinite(timer))return stop(frontier,0x1ca040,GH_OBJSTEP_UNSUPPORTED);
    if(timer<=0)return GH_OBJSTEP_OK;
    const gh_actor_part *part;
    if(gh_actor_model_part_at(&s->common.model,0,&part))
        return stop(frontier,0x14bfe0,GH_OBJSTEP_CALLEE);
    const int mode=fegetround();
    if(mode<0||fesetround(FE_TOWARDZERO))return stop(frontier,0x1ca040,GH_OBJSTEP_CALLEE);
    const float remaining=add(timer,-rate);
    const float angle=add(value(part->bytes+0x104),mul(rate,0.5235988f));
    if(fesetround(mode))return stop(frontier,0x1ca040,GH_OBJSTEP_CALLEE);
    if(remaining>0){
        float wrapped;
        if(gh_id_angle_reference_001f7d48(angle,&wrapped))
            return stop(frontier,0x1f7d48,GH_OBJSTEP_UNSUPPORTED);
        put_float(part->bytes+0x104,wrapped);
    }else memcpy(part->bytes+0x100,p+0x620,12);
    put_float(p+0x684,remaining);
    return GH_OBJSTEP_OK;
}

/* Original 00/13 (1CE6C8): rotate the local falling component, add the
 * already world-space launch vector, and fade after 30 rate units. */
static gh_object_step_status paper_loose(gh_title_player_view *actor,float rate,
    gh_static_transform_policy policy,uint32_t *frontier)
{
    uint8_t *p=actor->bytes;
    if(p[0x2f6]>1)return GH_OBJSTEP_OK;
    float euler[3],rotation[16],local[4];
    const float fall[3]={0,-0.1f,0};
    memcpy(euler,p+0x100,sizeof(euler));
    const float old_timer=p[0x2f6]?value(p+0x660):30.0f;
    const float opacity=value(p+0x24c);
    if(!isfinite(old_timer)||!isfinite(opacity))return stop(frontier,0x1ce6c8,GH_OBJSTEP_UNSUPPORTED);
    const int mode=fegetround();
    if(mode<0||fesetround(FE_TOWARDZERO))return stop(frontier,0x1ce6c8,GH_OBJSTEP_CALLEE);
    const float x_angle=add(euler[0],mul(rate,0.17453292f));
    const float timer=add(old_timer,-rate);
    const float fade=timer<=0?add(opacity,-mul(rate,0.1f)):opacity;
    if(fesetround(mode))return stop(frontier,0x1ce6c8,GH_OBJSTEP_CALLEE);
    if(gh_id_angle_reference_001f7d48(x_angle,euler))
        return stop(frontier,0x1f7d48,GH_OBJSTEP_UNSUPPORTED);
    if(gh_actor_matrix_rotation_00147728(euler,0,rotation,policy,frontier))
        return stop(frontier,*frontier?*frontier:0x147728,GH_OBJSTEP_UNSUPPORTED);
    if(gh_scene_at_apply_world_001508d8(rotation,fall,local))
        return stop(frontier,0x30a2b0,GH_OBJSTEP_UNSUPPORTED);
    float position[3];
    for(unsigned i=0;i<3;i++){
        const float old=value(actor->alias_f0+4*i),launch=value(p+0x640+4*i);
        position[i]=add(add(old,mul(local[i],rate)),mul(launch,rate));
        if(!isfinite(position[i]))return stop(frontier,0x1ce6c8,GH_OBJSTEP_UNSUPPORTED);
    }
    memcpy(actor->alias_f0,position,sizeof(position));
    put_float(p+0x100,euler[0]);
    put_float(p+0x660,timer);
    put_float(p+0x24c,fade);
    p[0x2f6]=1;
    if(timer<=0&&fade<=0){
        p[0x2f4]=1;
        p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
    }
    return GH_OBJSTEP_OK;
}

/* 1D0B38 checks the line from the drop origin for a water attribute.
 * A water hit needs the original splash and position sound before +688. */
static gh_object_step_status dropped_surface_001d0b38(const gh_om363_ground *s,
    const gh_om_frame_runtime *runtime,uint32_t *frontier)
{
    const gh_title_player_view *actor=s->actor;
    const uint8_t *p=actor->bytes;
    if(p[0x688])return GH_OBJSTEP_OK;
    gh_scene_ray_report report={0};
    float point[4];
    gh_scene_ray_request ray={.mask=7,.segmented=1,.native_reports=&report,.report_limit=1,.hit_position=point};
    memcpy(ray.from,p+0x490,12);
    memcpy(ray.to,actor->alias_f0,12);
    int hit=0;
    uint32_t pc=0;
    if(gh_scene_ray_query_00131e10(runtime->scene_tables,&ray,&hit,&pc))
        return stop(frontier,pc?pc:0x131e10,GH_OBJSTEP_UNSUPPORTED);
    if(hit){
        if(!report.attributes||report.attribute_bytes<8)return stop(frontier,0x1d0ba4,GH_OBJSTEP_UNSUPPORTED);
        if(word(report.attributes+4)&0x400u)return stop(frontier,0x306838,GH_OBJSTEP_UNSUPPORTED);
    }
    return GH_OBJSTEP_OK;
}

/* 42A100[0,1]. The first falling update runs on the release tick. The
 * ground ray can suspend before publication. Once published, retry the
 * positional sound, EST and final surface query independently. */
static gh_object_step_status falling_363(const gh_om363_ground *s,const gh_om_frame_runtime *runtime,
    uint8_t *phase,float rate,uint32_t *frontier)
{
    const gh_title_player_view *actor=s->actor;
    gh_actor_model *model=s->model;
    uint8_t *p=actor->bytes;
    if(!model->parts_ready||!model->part_count||!model->parts[0].bytes||
       !model->parts[0].parent_is_model||model->external_parent||model->root.bytes!=p||
       p[0x2f7]||word(p+0x214)!=0x42aa98)
        return stop(frontier,0x1c9af0,GH_OBJSTEP_UNSUPPORTED);
    uint8_t *angle=model->parts[0].bytes+0x100;
    if(*phase==1){
        const uint32_t turn=0x3f060a92;
        float spin=add(value(angle),mul(rate,value((const uint8_t *)&turn)));
        const float prior=value(p+0x630);
        float y=add(value(actor->alias_f0+4),mul(prior,rate));
        float speed=add(prior,-mul(rate,0.013f));
        if(!isfinite(spin)||!isfinite(y)||!isfinite(speed))
            return stop(frontier,0x1c9bc8,GH_OBJSTEP_UNSUPPORTED);
        int landed=0;
        if(speed>=-1.95f){
            float ground[4];
            gh_scene_ray_request ray={.mask=2,.flags=0x534,.hit_position=ground,.segmented=1};
            memcpy(ray.from,actor->alias_f0,12);
            memcpy(ray.to,actor->alias_f0,12);
            ray.from[1]=add(ray.from[1],0.5f);
            ray.to[1]=add(y,-1.0f);
            int hit=0;
            uint32_t pc=0;
            if(gh_scene_ray_query_00131e10(runtime->scene_tables,&ray,&hit,&pc))
                return stop(frontier,pc?pc:0x131e10,GH_OBJSTEP_UNSUPPORTED);
            if(hit&&y<add(ground[1],0.15f)){
                y=add(ground[1],0.15f);
                speed=0;
                landed=1;
            }
        }
        if(!p[0x2f6]){
            p[0x531]=2;
            put_float(p+0x674,450.0f);
            p[0x2f6]=1;
            put_half(p+0x56a,0);
        }
        put_float(angle,spin);
        put_float(actor->alias_f0+4,y);
        put_float(p+0x630,speed);
        if(speed<-1.95f){
            put(p+0x2f4,1);
            return GH_OBJSTEP_OK;
        }
        if(landed){
            /* 42A120 selects the sound at 1C9CFC / 1C9D10 / 1C9D24.
             * All three emit CORE 2D after the positional sound. */
            *s->sound = (gh_motion_sound_request){
                .model = model,
                .actor = actor,
                .bank = gh_ems_dropped_owner(model, actor, 0x3b7) ? 2 : 0,
                .program = gh_ems_dropped_owner(model, actor, 0x3b7) ? 0x27
                           : gh_ems_dropped_owner(model, actor, 0x362) ? 0x116
                           : (half(p + 0x2fe) == 0x361 || gh_ems_dropped_owner(model, actor, 0x368))
                               ? 0x115
                               : 0x11e};
            memset(s->effect,0,sizeof(*s->effect));
        }
        *phase=landed?3:5;
    }
    if(*phase==3){
        if(!runtime->break_sound)return stop(frontier,0x2cba48,GH_OBJSTEP_UNSUPPORTED);
        uint32_t handle=0,pc=0;
        if(runtime->break_sound(runtime->context,s->sound,&handle,&pc))
            return stop(frontier,pc?pc:0x2cba48,GH_OBJSTEP_UNSUPPORTED);
        *phase=4;
    }
    if(*phase==4){
        if(!runtime->create_effect)return stop(frontier,0x306528,GH_OBJSTEP_UNSUPPORTED);
        if(!s->effect->active){
            const gh_effect_create_request request={.bank=0,.index=0x2d,.actor=actor,.mode=-1,.selector=-1};
            if(gh_effect_create_begin(s->effect,&request))return stop(frontier,0x306528,GH_OBJSTEP_UNSUPPORTED);
        }
        gh_object_step_status status=runtime->create_effect(runtime->context,s->effect,model,frontier);
        if(status)return status;
        p[0x2f6]=2;
        memset(angle,0,12);
        *phase=5;
    }
    if(*phase!=5)return stop(frontier,0x1c9af0,GH_OBJSTEP_UNSUPPORTED);
    return dropped_surface_001d0b38(s,runtime,frontier);
}

int gh_om_placed_ground_weapon(const gh_actor_model *model)
{
 const gh_om_factory *factory=NULL;
 const gh_om_object *o=gh_om_registered_model_owner(model,&factory);
 if(!o||!factory||o->runtime_created||!gh_om_ground_weapon_kind(o->source.type)||
    !o->source.bytes||o->source.size!=64||o->stage!=7||!o->registered||!o->acquired||
    !o->initialization||o->view.size!=0x790||o->view.original_vtable214!=0x42aa98||
    word(o->view.bytes+0x214)!=0x42aa98||half(o->view.bytes+0x2fe)!=o->source.type||
    model!=&o->initialization->model||model->work!=factory->bindings.work||
    !o->resource_manager||!o->resource.file_extent_known||
    gh_game_objects_validate_source(o->resource_manager,&o->resource.source,
       o->resource.bytes,o->resource.file_extent))return 0;
 const gh_om382_state *s=(const gh_om382_state*)o->initialization;
 return s->common.object==o&&s->common.stage==6&&s->hit_owned==3;
}

int gh_om_placed_ground_sparkle(const gh_actor_model *model,const uint32_t position[3],uint32_t yaw)
{
 if(!position||yaw||!gh_om_placed_ground_weapon(model))return 0;
 const uint8_t *p=model->root.bytes;
 return word(p+0x2f4)==0x00020000u&&!word(p+0x600)&&!model->external_owner&&
    (int16_t)(uint16_t)(half(p+0x56a)-1u)<1&&model->root.alias_f0&&
    !memcmp(position,model->root.alias_f0,12);
}

/* 1C9AF0, 0363's ordinary unattached state. Its sparkle is emitted before
 * descent. Keep the completed emission when the subsequent ray needs retry. */
gh_object_step_status gh_om363_ground_001c9af0(const gh_om363_ground *s,const gh_om_frame_runtime *runtime,
    uint8_t *phase,float rate,uint32_t *frontier)
{
    if(!s||!s->actor||!s->actor->bytes||s->actor->size<0x689||!s->model||
       !s->sound||!s->effect||!runtime||!phase||!frontier)return GH_OBJSTEP_ARGUMENT;
    const gh_title_player_view *actor=s->actor;
    uint8_t *p=actor->bytes;
    if(word(p+0x600)||s->model->external_owner||!actor->alias_f0)
        return stop(frontier,0x1cf3a8,GH_OBJSTEP_UNSUPPORTED);
    if (half(p + 0x2fe) != 0x363 && !gh_ems_dropped_owner(s->model, actor, half(p + 0x2fe)) &&
        !gh_om_placed_ground_weapon(s->model))
        return stop(frontier,0x1c9af0,GH_OBJSTEP_UNSUPPORTED);
    /* Newly admitted placed kinds have proved the authored phase2 cold
     * invocation. Their airborne landing-voice table is not the 363 pair;
     * stop at its genuine entry before the unported branch has side effects. */
    if(half(p+0x2fe)>=0x375&&half(p+0x2fe)<=0x37a&&p[0x2f6]<2)
        return stop(frontier,0x1c9b7c,GH_OBJSTEP_UNSUPPORTED);
    if(p[0x2f6]<2||(*phase==5&&p[0x2f6]==2))return falling_363(s,runtime,phase,rate,frontier);
    if(p[0x2f6]==3){
        p[0x664]=p[0x665]=1;
        return GH_OBJSTEP_OK;
    }
    if(p[0x2f6]!=2)return stop(frontier,0x1c9af0,GH_OBJSTEP_UNSUPPORTED);
    if(*phase==1){
        uint16_t timer=(uint16_t)(half(p+0x56a)-1u);
        if((int16_t)timer<1){
            if(!runtime->break_effect)return stop(frontier,0x306838,GH_OBJSTEP_UNSUPPORTED);
            uint32_t position[3];
            memcpy(position,actor->alias_f0,sizeof(position));
            gh_object_step_status status=runtime->break_effect(runtime->context,s->model,position,0,frontier);
            if(status)return status;
            timer=60;
        }
        put_half(p+0x56a,timer);
        *phase=2;
    }
    float old_position[4];
    memcpy(old_position,actor->alias_f0,sizeof(old_position));
    const float old_speed=value(p+0x630);
    float y=add(old_position[1],mul(old_speed,rate));
    float speed=add(old_speed,-mul(rate,0.013f));
    if(!isfinite(speed)||!isfinite(y))return stop(frontier,0x1c9e6c,GH_OBJSTEP_UNSUPPORTED);
    if(speed<-1.95f){
        p[0x2f4]=1;
        p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
    }else{
        float hit[4];
        gh_scene_ray_request ray={.mask=2,.flags=0x534,.hit_position=hit,.segmented=1};
        memcpy(ray.from,old_position,sizeof(old_position));
        memcpy(ray.to,old_position,sizeof(old_position));
        ray.from[1]=add(old_position[1],0.5f);
        ray.to[1]=add(y,-1.0f);
        int did_hit;
        uint32_t pc=0;
        if(gh_scene_ray_query_00131e10(runtime->scene_tables,&ray,&did_hit,&pc))
            return stop(frontier,pc?pc:0x131e10,GH_OBJSTEP_UNSUPPORTED);
        if(did_hit&&y<add(hit[1],0.15f)){
            y=add(hit[1],0.15f);
            speed=0;
        }
    }
    p[0x664]=1;
    put_float(actor->alias_f0+4,y);
    put_float(p+0x630,speed);
    return GH_OBJSTEP_OK;
}

gh_object_step_status gh_om382_move_prefix_001c9860(gh_om382_state *s,const gh_om_frame_runtime *runtime,
    const gh_object_opacity_environment *env,uint8_t *phase,float *rate,
    gh_static_transform_policy policy,uint32_t *frontier)
{
    if(!s||!runtime||!runtime->init||!runtime->canonical_rate||!phase||!rate||!frontier||
       s->common.stage!=6||runtime->init!=s->common.bindings->init)return GH_OBJSTEP_ARGUMENT;
    *frontier=0;
    gh_om_object *object=s->common.object;
    uint8_t *p=object->view.bytes;
    const gh_boot_work *work=s->common.bindings->work;
    if(policy!=GH_STATIC_BINARY32_REFERENCE)return stop(frontier,0x1c9860,GH_OBJSTEP_UNSUPPORTED);

    if(!*phase){
        for(unsigned i=0;i<2;i++)if(s->hit[i].bytes){
            put_half(s->hit[i].bytes+0x46,0);
            put(s->hit[i].bytes+0x4c,0);
            uint32_t pc=0;
            if(gh_hitarea_object_set_active_001fd668(&s->hit[i],0,&pc))
                return stop(frontier,pc?pc:0x1fd668,GH_OBJSTEP_CALLEE);
        }
        *rate=mul(value(runtime->init->enemies+0x548),*runtime->canonical_rate);
        if(!isfinite(*rate)||*rate<0)return stop(frontier,0x292f50,GH_OBJSTEP_UNSUPPORTED);
        put_float(p+0x5a8,*rate);
        const float timer=value(p+0x66c);
        if(timer>0)put_float(p+0x66c,add(timer,-*rate));
        p[0x664]=p[0x665]=0;
        *phase=1;
    }
    if(p[0x2f4]==1){
        *phase=7;
        p[0x531]=0xff; /* 1CF140 delay slot before 1B79B0. */
        return GH_OBJSTEP_OK;
    }
    if (gh_om_r506_37a_resource(object)) {
      const int melee = p[0x2f6] == 0xc || p[0x2f6] == 0xd;
      if (*phase != 1 || p[0x2f4] || p[0x2f5] != 7 || (melee ? p[0x2f7] > 1 : p[0x2f7] != 0) ||
          (p[0x2f6] != 0 && p[0x2f6] != 1 && !melee && p[0x2f6] != 0x1c && p[0x2f6] != 0x1d))
        return stop(frontier, 0x1cb400, GH_OBJSTEP_UNSUPPORTED);
      if (!object->r506_parent || object->r506_parent_handle != object->r506_parent->handle ||
          !s->common.model.external_owner ||
          s->common.model.external_parent != &object->r506_parent->initialize.model.model)
        return stop(frontier, 0x1cf3a8, GH_OBJSTEP_UNSUPPORTED);
      *rate = value(object->r506_parent->object.view.bytes + 0x5a8);
      put_float(p + 0x5a8, *rate);
      if (!isfinite(*rate) || *rate < 0)
        return stop(frontier, 0x158288, GH_OBJSTEP_UNSUPPORTED);
      if (!(p[0x2f6] & 1)) {
        const gh_actor_motion_bindings b = {.model = &s->common.model,
                                            .work = s->common.bindings->work,
                                            .resource = object->resource.bytes,
                                            .resource_bytes = object->resource.file_extent};
        const size_t offset = word(b.resource + (melee ? 0x24 : p[0x2f6] ? 0x58 : 12));
        const size_t candidate = melee && p[0x2f7] ? word(b.resource + 0x28) : SIZE_MAX;
        if (!s->motion.bound) {
          if (gh_actor_motion_begin_002a8578(&s->motion, &b, offset, candidate, 0))
            return stop(frontier, s->motion.frontier, GH_OBJSTEP_UNSUPPORTED);
        } else {
          if (!s->select_motion.active || s->select_motion.complete) {
            if (gh_actor_motion_call_open_parameters_002a8578(&s->select_motion, &s->motion, &b, offset,
                                                              candidate, 0, 0, 0, 0))
              return stop(frontier, 0x2a8578, GH_OBJSTEP_UNSUPPORTED);
          }
          if (gh_actor_motion_call_step_002a8578(&s->select_motion))
            return stop(frontier, s->select_motion.frontier, GH_OBJSTEP_UNSUPPORTED);
        }
        p[0x2f6]++;
      }
      if (melee && s->r506_attack_effect_stage) {
        if (s->r506_attack_effect_stage == 1) {
          memset(p + 0x570, 0, 2);
          put(p + 0x574, 2);
          const gh_effect_create_request request = {.actor = &object->view,
                                                    .bank = 0x6f,
                                                    .index = p[0x2f7] ? 0xb : 0xa,
                                                    .mode = 0,
                                                    .selector = -1};
          if (gh_effect_create_begin(&s->landing_effect, &request))
            return stop(frontier, 0x2a8608, GH_OBJSTEP_UNSUPPORTED);
          s->landing_effect.configuration_model = &s->common.model;
          s->landing_effect.configuration_nested_scale =
              (half(p + 0x434) & 2) ? word(p + 0x114) : 0x3f800000u;
          s->landing_effect.configuration_nested_flags = (half(p + 0x434) & 2) ? 0x80u : 0;
          s->r506_attack_effect_stage = 2;
        }
        uint32_t pc = 0;
        if (!gh_om_r506_37a_attack_effect(&s->common.model, &s->landing_effect) || !runtime->create_effect)
          return stop(frontier, 0x2a8608, GH_OBJSTEP_UNSUPPORTED);
        if (runtime->create_effect(runtime->context, &s->landing_effect, &s->common.model, &pc))
          return stop(frontier, pc ? pc : 0x306528, GH_OBJSTEP_UNSUPPORTED);
        if (!s->landing_effect.complete)
          return stop(frontier, 0x306528, GH_OBJSTEP_CALLEE);
        s->r506_attack_effect_stage = 0;
      }
      put_float(p + 0x444, *rate);
      int ended = 0;
      uint32_t pc = 0;
      if (gh_actor_motion_step_00157c18(&s->motion, *runtime->canonical_rate, policy, &ended, &pc))
        return stop(frontier, pc ? pc : 0x157c18, GH_OBJSTEP_UNSUPPORTED);
      if (ended && (p[0x2f6] == 0x1d || p[0x2f6] == 0xd))
        p[0x2f6] = 0;
      *phase = 6;
      return GH_OBJSTEP_OK;
    }
    if(object->runtime_created&&object->runtime_kind==0x376){
        if(p[0x2f4])return stop(frontier,0x1c9860,GH_OBJSTEP_UNSUPPORTED);
        if(*phase!=1)return GH_OBJSTEP_ARGUMENT;
        gh_object_step_status status;
        if(p[0x2f5]==1)status=weapon_attached(s,runtime,*rate,frontier);
        else if(p[0x2f5]==0x13)status=paper_loose(&object->view,*rate,policy,frontier);
        else return stop(frontier,0x1c9a50,GH_OBJSTEP_UNSUPPORTED);
        if (!status)
          *phase = 6;
        return status;
    }
    if (object->runtime_created && object->runtime_kind == 0x3b8) {
      if (*phase != 1)
        return GH_OBJSTEP_ARGUMENT;
      gh_object_step_status status = gh_om3b8_follow_001cd7a8(object, frontier);
      if (!status)
        *phase = 6;
      return status;
    }
    if (gh_om_r700_373_resource(object) || gh_om_r700_36a_resource(object))
        return r700_boss_flight(s,runtime,env,phase,*rate,frontier);
    if(object->runtime_created&&(object->runtime_kind==0x365||
        (work->room==0x704&&gh_om_r704_37e_resource(object)))){
        return dagger_flight(s,runtime,env,phase,*rate,frontier);
    }
    if (gh_om_ev7b_36e_resource(object)) {
      if (work->room != 0x700 || p[0x2f4] || p[0x2f5] != 1 || !s->common.model.external_owner ||
          !gh_event_actor_ev7b_el4d_owner(s->common.model.external_parent))
        return stop(frontier, 0x1c9a50, GH_OBJSTEP_UNSUPPORTED);
      gh_object_step_status status = weapon_attached(s, runtime, *rate, frontier);
      if (!status)
        *phase = 6;
      return status;
    }
    if(object->runtime_created&&object->runtime_kind==0x3b1){
        if(gh_om_r500_1a_3b1_resource(object)&&(p[0x2f5]==0x14||p[0x2f5]==0x15))
            return r500_1a_3b1_flight(s,runtime,env,phase,*rate,frontier);
        if(work->room!=0x500||p[0x2f4]||p[0x2f5]!=1||!s->common.model.external_owner)
            return stop(frontier,0x1c9a50,GH_OBJSTEP_UNSUPPORTED);
        gh_object_step_status status=weapon_attached(s,runtime,*rate,frontier);
        if(!status)*phase=6;
        return status;
    }
    if(((object->runtime_created&&object->runtime_kind==0x363)||(!object->runtime_created&&gh_om_ground_weapon_kind(object->source.type)))&&!p[0x2f4]&&p[0x2f5]<=1){
        const gh_om363_ground ground={&object->view,&s->common.model,&s->landing_sound,&s->landing_effect};
        gh_object_step_status status=p[0x2f5]?
            weapon_attached(s,runtime,*rate,frontier):gh_om363_ground_001c9af0(&ground,runtime,phase,*rate,frontier);
        if(!status)*phase=6;
        return status;
    }
    if(!object->runtime_created&&gh_om_parked_weapon_kind(object->source.type)){
        const gh_om_factory *factory=NULL;
        if(gh_om_registered_model_owner(&s->common.model,&factory)!=object||
            !factory||object->stage!=7||object->view.size!=0x790||
            !object->resource_manager||gh_game_objects_validate_source(object->resource_manager,
                &object->resource.source,object->resource.bytes,object->resource.file_extent))
            return stop(frontier,0x1c9af0,GH_OBJSTEP_ARGUMENT);
        /* Original1C9AF0 substate3: parked authored prop is available
         * for the ordinary weapon interaction; no fall/ray/sparkle path. */
        if(!p[0x2f4]&&!p[0x2f5]&&p[0x2f6]==3){p[0x664]=p[0x665]=1;*phase=6;return GH_OBJSTEP_OK;}
        return stop(frontier,0x1c9af0,GH_OBJSTEP_UNSUPPORTED);
    }
    if(p[0x2f4]!=0||p[0x2f5]!=0x17)
        return stop(frontier,p[0x2f4]?0x1c9860:0x1c9a50,GH_OBJSTEP_UNSUPPORTED);
    if(*phase==1){
        put_float(p+0x444,half(p+0x434)&4?-*rate:*rate);
        unsigned step=p[0x2f6];
        if(step==0||step==2){
            gh_object_step_status status=select_clip(s,step/2,frontier);
            if(status)return status;
            if(!step)put_half(p+0x568,0);
            put_float(p+0x674,step?90.0f:150.0f);
            p[0x2f6]++;
        }
        *phase=2;
    }
    if(p[0x2f6]!=1&&p[0x2f6]!=3)return GH_OBJSTEP_OK;
    if(*phase==2){
        int ended=0;
        uint32_t pc=0;
        if(gh_actor_motion_step_00157c18(&s->motion,*runtime->canonical_rate,policy,&ended,&pc))
            return stop(frontier,pc?pc:0x157c18,GH_OBJSTEP_UNSUPPORTED);
        *phase=3;
    }
    if(*phase==3&&p[0x2f6]==1){
        if(!env||!env->player_binding_known||!env->current_player||
           !env->current_player->alias_f0||!object->view.alias_f0)
            return stop(frontier,0x2db6b0,GH_OBJSTEP_UNSUPPORTED);
        const uint8_t *a=env->current_player->alias_f0,*b=object->view.alias_f0;
        const float dx=add(value(a),-value(b)),dz=add(value(a+8),-value(b+8));
        if(!isfinite(dx)||!isfinite(dz))return stop(frontier,0x1f7eb0,GH_OBJSTEP_UNSUPPORTED);
        if(add(mul(dx,dx),mul(dz,dz))<4)put_half(p+0x568,1);
        if(half(p+0x568)){
            const float timer=add(value(p+0x674),-*rate);
            put_float(p+0x674,timer);
            if(timer<=0)p[0x2f6]++;
        }
        *phase=6;
    }else if(*phase==3){
        uint32_t pc=0;
        if(gh_player_root_rotation_0014f9f0(&object->view,work,policy,&pc))
            return stop(frontier,pc?pc:0x14f9f0,GH_OBJSTEP_UNSUPPORTED);
        *phase=4;
    }
    if(*phase==4){
        uint32_t pc=0;
        if(gh_player_root_translation_0014f928(&object->view,work,policy,&pc))
            return stop(frontier,pc?pc:0x14f928,GH_OBJSTEP_UNSUPPORTED);
        *phase=5;
    }
    if(*phase==5){
        const float timer=add(value(p+0x674),-*rate);
        put_float(p+0x674,timer);
        if(timer<=0){
            const float opacity=add(value(p+0x24c),-mul(*rate,0.1f));
            put(p+0x250,word(p+0x250)|0x10u);
            put_float(p+0x24c,opacity<0?0:opacity);
            if(opacity<0){
                p[0x2f4]=1;
                p[0x2f5]=p[0x2f6]=p[0x2f7]=0;
            }
        }
        *phase=6;
    }
    return GH_OBJSTEP_OK;
}


gh_scene_placement_status gh_om376_set_paper_0012c8d8(gh_om376_paper *call,
    gh_om_factory *factory,gh_actor_model *player,gh_core_save_view save,
    gh_game_scene_tables *tables,gh_collision_scroll_mutation *scroll,uint32_t *frontier)
{
    if(!frontier)return GH_PLACE_ARGUMENT;
    *frontier=0x12c8d8;
    if(!call||!factory||!factory->bound||
       !gh_om376_paper_room_supported(factory->bindings.work->room)||
       !player||!player->ready||!player->root.bytes||!player->root.alias_f0||
       player->root.size<0x6ac||player->root.original_vtable214!=0x41d220||
       player->pools!=factory->bindings.pools||!save.bytes||save.size<GH_CORE_SAVE_BYTES||
       !tables||!scroll)return GH_PLACE_ARGUMENT;
    if(call->stage&&(call->player!=player||call->create.factory!=factory))return GH_PLACE_BUSY;
    uint8_t *pl=player->root.bytes;
    if(call->stage>=6||(!call->stage&&word(pl+0x6a8))){
        *frontier=0;
        return GH_PLACE_OK;
    }
    if(!call->stage){
        save.bytes[0x157]=1; /* 001FC120 */
        gh_om_object *paper=NULL;
        const gh_scene_placement_status status=gh_om_factory_create_0030fa98(factory,
            &call->create,0x376,0xffff,&paper);
        if(status){*frontier=factory->frontier;return status;}
        if(!paper){*frontier=0;return GH_PLACE_OK;}
        call->player=player;
        put(pl+0x6a8,paper->handle);
        call->stage=1;
    }
    gh_om_object *paper=call->create.object;
    if(call->stage==1){
        const gh_scene_placement_status status=gh_om_factory_initialize_runtime_376(factory,paper);
        if(status){*frontier=factory->frontier;return status;}
        call->stage=2;
    }
    gh_actor_model *model=&paper->initialization->model;
    uint8_t *p=paper->view.bytes;
    if(call->stage==2){
        const gh_actor_part *part;
        *frontier=0x1cf160;
        if(gh_actor_model_part_at(model,0,&part)||!part->alias_d0)return GH_PLACE_BOUNDS;
        const gh_actor_model_status status=gh_actor_model_bind_external_parent(model,0,player,2,paper);
        if(status)return placement_status(status);
        memcpy(paper->view.alias_f0,player->root.alias_f0,12);
        memcpy(p+0x490,player->root.alias_f0,12);
        memset(p+0x100,0,12);

        const unsigned stage=save.bytes[0xae];
        const uint32_t offset[]={0,0x3d408312u,(stage>=2&&stage<=5)?0xbe1eb852u:0xbe0f5c29u};
        const uint32_t orientation[]={0,0,0};
        memcpy(part->alias_d0,offset,12);
        memcpy(part->bytes+0x100,orientation,12);
        memcpy(p+0x610,offset,12);
        memcpy(p+0x620,orientation,12);
        put(p+0x604,2);
        p[0x2f4]=p[0x2f6]=p[0x2f7]=p[0x664]=0;
        p[0x2f5]=1;
        call->stage=3;
    }
    if(call->stage==3){
        const gh_event_weapon_attachment attachment={&paper->view,model,&player->root,player,2};
        if(gh_event_weapon_follow_001cf3a8(&attachment,GH_STATIC_BINARY32_REFERENCE,frontier))
            return GH_PLACE_UNSUPPORTED;
        call->stage=4;
    }
    if(call->stage==4){
        const gh_actor_model_status status=gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE);
        if(status){*frontier=model->frontier?model->frontier:0x149eb8;return placement_status(status);}
        call->stage=5;
    }
    if(call->stage==5){
        uint64_t key;
        uint32_t changed;
        memcpy(&key,p+0x540,8);
        if(gh_collision_scroll_set_key_enabled_001331b8(tables,scroll,key,0,&changed)){
            *frontier=0x1331b8;
            return GH_PLACE_UNSUPPORTED;
        }
        call->stage=6;
    }
    *frontier=0;
    return GH_PLACE_OK;
}

/* 12349C detaches its stored cOm382, then clears the PL00 handle and the
 * actual CoreSave paper byte. The pending hierarchy operation is resumable. */
gh_scene_placement_status gh_om376_release_paper_001cf6e0(gh_om376_paper *call,
    const gh_title_player_view *player,gh_core_save_view save,uint32_t *frontier)
{
    if(!frontier)return GH_PLACE_ARGUMENT;
    *frontier=0x1cf6e0;
    if(!call||call->stage<6||!call->player||!player||!player->bytes||
       player->bytes!=call->player->root.bytes||player->size<0x6ac||!player->alias_f0||
       !save.bytes||save.size<GH_CORE_SAVE_BYTES)return GH_PLACE_ARGUMENT;
    if(call->stage==8){*frontier=0;return GH_PLACE_OK;}
    gh_om_object *paper=call->create.object;
    if(!paper||!paper->registered||paper->runtime_kind!=0x376||!paper->initialization||
       !paper->view.alias_f0||word(player->bytes+0x6a8)!=paper->handle)return GH_PLACE_ARGUMENT;
    uint8_t *p=paper->view.bytes;
    gh_actor_model *model=&paper->initialization->model;
    const gh_actor_part *part;
    if(gh_actor_model_part_at(model,0,&part)||!part->alias_f0||!part->parent_is_model)
        return GH_PLACE_BOUNDS;
    if(call->stage==6){
        const uint8_t *parent;
        if(model->external_parent!=call->player||model->external_owner!=paper||
           gh_actor_model_external_parent_at(model,0,&parent))return GH_PLACE_ARGUMENT;
        float position[3],rotation[16],launch[4];
        const float euler[3]={0,value(player->bytes+0x104),0};
        const float impulse[3]={0.1f,0.05f,-0.1f};
        memcpy(position,player->alias_f0,sizeof(position));
        position[1]=value(part->alias_f0+4);
        if(!isfinite(position[0])||!isfinite(position[1])||!isfinite(position[2]))return GH_PLACE_UNSUPPORTED;
        if(gh_actor_matrix_rotation_00147728(euler,0,rotation,GH_STATIC_BINARY32_REFERENCE,frontier))
            return GH_PLACE_UNSUPPORTED;
        if(gh_scene_at_apply_world_001508d8(rotation,impulse,launch)){
            *frontier=0x30a2b0;
            return GH_PLACE_UNSUPPORTED;
        }
        const gh_actor_model_status status=gh_actor_model_clear_external_parent(model,paper);
        if(status)return placement_status(status);
        memcpy(p+0x490,position,sizeof(position));
        memcpy(paper->view.alias_f0,position,sizeof(position));
        put(p+0x24c,0x3f800000u);
        put(p+0x250,word(p+0x250)&~0x10u);
        put(p+0x630,0x3d851eb8u);
        memcpy(p+0x640,launch,12);
        memset(part->bytes+0x100,0,12);
        call->stage=7;
    }
    const gh_actor_model_status status=gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE);
    if(status){
        *frontier=model->frontier?model->frontier:0x149eb8;
        return placement_status(status);
    }
    p[0x2f4]=p[0x2f6]=p[0x2f7]=0;
    p[0x2f5]=0x13;
    put(player->bytes+0x6a8,0);
    save.bytes[0x157]=0;
    call->stage=8;
    *frontier=0;
    return GH_PLACE_OK;
}


/* 2166CC/216718: ordinary cOmWeapon factory, then26B240's aimed throw.
 * Only this genuine MD2/0C producer is admitted. The next native Move
 * retains1CA238's first CORE58:51/53 frontier until those effects are bound. */
static gh_actor_motion_status r202_dagger_stop(uint32_t *pc,uint32_t at,gh_actor_motion_status status)
{*pc=at;return status;}
static int r202_dagger_source(const gh_enemy_entry *e,unsigned part)
{
 if(gh_r201_em08_7c_dagger_source(e,part))return 1;
  /*22A258 uses the same26AA30/26B240 transaction for original37E,
  * on parts14/18. Only its issued3914/3918 C1 and live bit1 window
  * may enter; consumers retain37E's distinct1CA2C0 projectile leaf. */
  if (e && (part == 14 || part == 18) && gh_enemy_r704_model(&e->initialize.model.model)) {
    const gh_actor_model *model = &e->initialize.model.model;
    const gh_actor_motion *m = model->motion_owner;
    const uint8_t *p = e->object.view.bytes, *r = e->resource.bytes;
    if (!m || word(p + 0x2f4) != 0x13100u || !(half(p + 0x3ac) & 1u) || p[0x17c3] || !m->bound ||
        !m->complete || !m->sequence_valid || m->start_frame_bits || m->blend_frames != 3 || m->flags ||
        m->b.model != model || m->b.resource != r || m->b.resource_bytes != e->resource.file_extent ||
        m->motion.bytes != r || m->motion.size != e->resource.file_extent ||
        m->motion.offset != word(r + 0x3914) || m->sequence_offset != word(r + 0x3918) ||
        !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->sequence_stage || m->sequence_pending ||
        m->b.borrowed_resource_owner || m->b.borrowed_resource_entry || m->b.borrowed_resource_pools ||
        m->b.borrowed_resource_handle || m->b.borrowed_resource_snapshot_known ||
        !isfinite(m->sequence_time) || !isfinite(m->sequence_window) || m->sequence_window <= 0 ||
        m->sequence_offset > e->resource.file_extent || e->resource.file_extent - m->sequence_offset < 32)
      return 0;
    const uint8_t *seq = r + m->sequence_offset;
    const unsigned n = half(seq + 18), off = half(seq + 16);
    static const uint8_t intervals[40] = {34, 0, 35, 0, 2,  0, 0,  0, 39, 0, 40, 0, 1,  0,
                                          0,  0, 44, 0, 45, 0, 2,  0, 0,  0, 49, 0, 50, 0,
                                          1,  0, 0,  0, 54, 0, 55, 0, 2,  0, 0,  0};
    if (memcmp(seq, "SEQ\0", 4) || seq[27] != 1 || n != 5 || off < 32 ||
        off > e->resource.file_extent - m->sequence_offset ||
        e->resource.file_extent - m->sequence_offset - off < 40 || memcmp(seq + off, intervals, 40))
      return 0;
    const unsigned flags =
        gh_actor_sequence_interval_mask(seq + off, n, m->sequence_time, m->sequence_window);
    return (flags & 1u) && ((half(p + 0x3ac) & ~8u) == (flags & ~8u));
  }

 if(!e||(part!=10&&part!=16))return 0;
 const gh_actor_model *model=&e->initialize.model.model;
 if (!model->motion_owner || e->resource.file_extent < 0x163c)
   return 0;
 const int native0c = gh_r700_em24_0c_owner(&model->motion_owner->b) &&
                      model->motion_owner->b.model == model && model->enemy_entry == e &&
                      (word(e->object.view.bytes + 0x2f4) == 0x70c00||word(e->object.view.bytes + 0x2f4)==0x31100);
 if (!gh_r202_escort_model(model, &e->object.view) && !native0c)
   return 0;
 const gh_actor_motion *m=model->motion_owner;const uint8_t *p=e->object.view.bytes,*r=e->resource.bytes;
 const int thrown11=half(p+0x2f4)==0x1100&&p[0x2f6]==3&&!p[0x2f7]&&p[0x1864]==1&&(half(p+0x3ac)&3u);
 if(thrown11&&e->resource.file_extent<0x1670)return 0;
 const int admitted =
     (thrown11 || (half(p + 0x2f4) == 0xc00 && p[0x2f6] == 7 && !p[0x2f7] &&
                   (half(p + 0x3ac) & (part == 10 ? 1u : 2u)))) &&
     (!p[0x17c3] || (native0c && p[0x17c3] == 1)) && !word(p + 0x6ec) && !word(p + 0x6f0) &&
     (int16_t)half(p + 0x54a) > 0 && m->bound && m->complete && m->sequence_valid && m->b.model == model &&
     m->b.resource == r && m->b.resource_bytes == e->resource.file_extent && m->motion.bytes == r &&
     m->motion.size == e->resource.file_extent &&
     m->motion.offset == word(r + (thrown11 ? 0x1668 : 0x1634)) &&
     m->sequence_offset == word(r + (thrown11 ? 0x166c : 0x1638)) && !m->start_frame_bits &&
     m->blend_frames == 3 && m->flags == (native0c ? 2u * p[0x17c3] : 0u) &&
     gh_actor_motion_matches_enemy_call(e, m, native0c ? 2 : 0, 1, 0) && !m->sequence_stage &&
     !m->sequence_pending && !m->b.borrowed_resource_owner && !m->b.borrowed_resource_entry &&
     !m->b.borrowed_resource_pools && !m->b.borrowed_resource_handle &&
     !m->b.borrowed_resource_snapshot_known;
 if(!admitted||!isfinite(m->sequence_time)||!isfinite(m->sequence_window)||m->sequence_time<0||m->sequence_window<=0||
    m->sequence_offset>e->resource.file_extent||e->resource.file_extent-m->sequence_offset<0x20)return 0;
 const uint8_t *seq=r+m->sequence_offset;const unsigned count=half(seq+0x12),offset=half(seq+0x10);
 if(memcmp(seq,"SEQ\0",4)||seq[0x1b]!=1||count!=(thrown11?1u:3u)||offset<0x20||offset>e->resource.file_extent-m->sequence_offset||
    count*8u>e->resource.file_extent-m->sequence_offset-offset)return 0;
 const unsigned flags=gh_actor_sequence_interval_mask(seq+offset,count,m->sequence_time,m->sequence_window);
 return (flags&(thrown11?3u:part==10?1u:2u))&&((half(p+0x3ac)&~8u)==(flags&~8u));
}

/*26AA6C..26AB00: native36A create/init, root origin and zero Euler.
 *26BBD0 is a separate original call; no RNG, velocity or sender is invented. */
/* Original275/276 share2080B8,26AA30,26BBD0 and1CD9C0.
 *The MD0 embedded36A DAT is byte-identical; sources retain their own
 *registered EM75/R401 or EM76/R700 placement and C1 identities. */
static int native36a_launcher_owner(const gh_enemy_entry *e)
{
  const gh_actor_model *m = e ? &e->initialize.model.model : NULL;
  const gh_actor_motion *a = m ? m->motion_owner : NULL;
  const gh_late_boss *profile = m ? gh_late_take_profile(m) : NULL;
  return a && a->b.model == m && ((profile && profile->dependency == 0x276) || gh_r401_em75_binding(&a->b));
}
gh_actor_motion_status gh_om_r700_native36a_0026aa30(gh_om_runtime_create *call, gh_om_factory *factory,
                                                     gh_enemy_entry *source, gh_om_object **object,
                                                     uint32_t *pc)
{
  if (!pc)
    return GH_ACTOR_MOTION_ARGUMENT;
  *pc = 0;
  if (!call || !factory || !factory->bound || !source || !object)
    return GH_ACTOR_MOTION_ARGUMENT;
  const gh_actor_model *parent = &source->initialize.model.model;
  const gh_actor_motion *motion = parent->motion_owner;
  const uint8_t *p = source->object.view.bytes, *r = source->resource.bytes;
  void *same = NULL;
  if (!native36a_launcher_owner(source) || source->b.work != factory->bindings.work ||
      source->b.pools != factory->bindings.pools || !factory->bindings.initializer ||
      source->b.init != factory->bindings.initializer->init ||
      gh_room_object_lookup(factory->bindings.pools, source->handle, GH_ROOM_OBJECT_ENEMY, source, &same) ||
      same != &source->object || !motion || word(p + 0x2f4) != (0x23900u | ((uint32_t)p[0x2f7] << 24)) ||
      p[0x2f7] > 1 || (int16_t)half(p + 0x54a) <= 0 || (int8_t)p[0x1869] <= 0 || !motion->bound ||
      !motion->complete || !motion->sequence_valid || motion->start_frame_bits || motion->step_stage ||
      motion->sequence_stage || motion->sequence_pending || motion->blend_frames != 3 || motion->flags ||
      motion->b.model != parent || motion->b.resource != r ||
      motion->b.resource_bytes != source->resource.file_extent || motion->motion.bytes != r ||
      motion->motion.size != source->resource.file_extent || motion->motion.offset != word(r + 0x233c) ||
      (motion->sequence_offset != word(r + 0x2340) && motion->sequence_offset != word(r + 0x2344)) ||
      !gh_actor_motion_matches_enemy_call(source, motion, 0, 1, 0) || motion->b.borrowed_resource_owner ||
      motion->b.borrowed_resource_entry || motion->b.borrowed_resource_pools ||
      motion->b.borrowed_resource_handle || motion->b.borrowed_resource_snapshot_known) {
    *pc = 0x26aa30;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  gh_scene_placement_status status = gh_om_factory_create_0030fa98(factory, call, 0x36a, 0xffff, object);
  if (status) {
    *pc = factory->frontier ? factory->frontier : 0x30fa98;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  if (!*object)
    return GH_ACTOR_MOTION_OK;
  gh_om_object *o = *object;
  if (!gh_om_r700_36a_resource(o) || o->resource_manager != factory->bindings.room_objects) {
    *pc = 0x312778;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  status = gh_om_factory_initialize_runtime_weapon_001c9268(factory, o);
  if (status) {
    *pc = factory->frontier ? factory->frontier : 0x1c9268;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  gh_actor_model *model = o->initialization ? &o->initialization->model : NULL;
  same = NULL;
  if (!model || o->initialization->stage != 6 || !model->bound || !model->ready || !model->parts_ready ||
      model->native_identity != model || model->work != factory->bindings.work ||
      model->pools != factory->bindings.pools || model->root.bytes != o->view.bytes ||
      model->root.size != o->view.size ||
      gh_room_object_lookup(factory->bindings.pools, o->handle, GH_ROOM_OBJECT_OM, factory, &same) ||
      same != o || !source->object.view.alias_f0 || !o->view.alias_f0) {
    *pc = 0x26aaa0;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  float origin[3];
  memcpy(origin, source->object.view.alias_f0, 12);
  for (unsigned i = 0; i < 3; i++)
    if (!isfinite(origin[i])) {
      *pc = 0x26aaa0;
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
  memcpy(o->view.alias_f0, origin, 12);
  memcpy(o->view.bytes + 0x490, origin, 12);
  put(o->view.bytes + 0x100, 0);
  put(o->view.bytes + 0x104, 0);
  put(o->view.bytes + 0x108, 0);
  return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_om_r202_escort_dagger_0026aa30(gh_om_r202_dagger_call *call,
 gh_om_factory *factory,gh_enemy_entry *source,const gh_title_player_view *player,unsigned part,
 gh_motion_sound_consumer sound,void *sound_context,uint32_t *pc)
{
 if(!pc)return GH_ACTOR_MOTION_ARGUMENT;*pc=0;
 if(!call||!factory||!factory->bound||!source||!player||!player->bytes||!player->alias_f0)
  return GH_ACTOR_MOTION_ARGUMENT;
 if(call->stage&&(call->factory!=factory||call->source!=source||call->player!=player||call->part!=part))
  return GH_ACTOR_MOTION_BUSY;
 if(call->complete)return GH_ACTOR_MOTION_OK;
 if(call->stage){void *same=NULL;
  if(gh_room_object_lookup(factory->bindings.pools,call->source_handle,GH_ROOM_OBJECT_ENEMY,source,&same)||same!=&source->object)
   return r202_dagger_stop(pc,0x26aa30,GH_ACTOR_MOTION_UNSUPPORTED);
 }
 if(!r202_dagger_source(source,part)||source->b.work!=factory->bindings.work||source->b.pools!=factory->bindings.pools||
  !factory->bindings.initializer||source->b.init!=factory->bindings.initializer->init)
  return r202_dagger_stop(pc,0x26aa30,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!call->stage){call->factory=factory;call->source=source;call->source_handle=source->handle;call->player=player;call->part=part;call->stage=1;}
 if(call->stage==1){
  const uint16_t kind=gh_enemy_r704_model(&source->initialize.model.model)?0x37e:0x365;
  gh_scene_placement_status status=gh_om_factory_create_0030fa98(factory,&call->create,kind,0xffff,&call->object);
  if(status)return r202_dagger_stop(pc,factory->frontier?factory->frontier:0x30fa98,GH_ACTOR_MOTION_CALLEE);
  if(!call->object){call->complete=1;return GH_ACTOR_MOTION_OK;}
  status=gh_om_factory_initialize_runtime_weapon_001c9268(factory,call->object);
  if(status)return r202_dagger_stop(pc,factory->frontier?factory->frontier:0x1c9268,GH_ACTOR_MOTION_CALLEE);
  uint8_t *p=call->object->view.bytes;
  memcpy(call->object->view.alias_f0,source->object.view.alias_f0,12);memcpy(p+0x490,call->object->view.alias_f0,12);memset(p+0x100,0,12);
  call->stage=2;
 }
 if(call->stage>=2){
  gh_om_object *object=call->object;void *same=NULL;gh_actor_model *model=NULL;
  if (!object ||
      gh_room_object_lookup(factory->bindings.pools, object->handle, GH_ROOM_OBJECT_OM, factory, &same) ||
      same != object || !object->runtime_created ||
      object->runtime_kind != (gh_enemy_r704_model(&source->initialize.model.model) ? 0x37eu : 0x365u) ||
      object->source.bytes || object->runtime_resource_id != 0xffff || object->view.size != 0x790 ||
      object->view.original_vtable214 != 0x42aa98 || !object->view.bytes ||
      word(object->view.bytes + 0x214) != 0x42aa98 || !object->resource_manager ||
      gh_game_objects_validate_source(object->resource_manager, &object->resource.source,
                                      object->resource.bytes, object->resource.file_extent) ||
      gh_om_factory_model_at(factory, object->handle, &model) || model != &object->initialization->model ||
      !model->parts_ready || !model->part_count)
    return r202_dagger_stop(pc, 0x26b240, GH_ACTOR_MOTION_UNSUPPORTED);
 }
 if(call->stage==2){
  const gh_actor_part *node=NULL;unsigned rank=0;
  if(gh_actor_model_part_at(&source->initialize.model.model,part,&node)||!node->alias_f0)
   return r202_dagger_stop(pc,0x26b29c,GH_ACTOR_MOTION_UNSUPPORTED);
  if(gh_core_save_game_level_001fa010(source->b.save,source->b.boot_elf,source->b.boot_elf_bytes,&rank)||!rank)
   return r202_dagger_stop(pc,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
  float target[3];memcpy(target,player->alias_f0,12);memcpy(call->origin,node->alias_f0,12);
  for(unsigned i=0;i<3;i++)if(!isfinite(target[i])||!isfinite(call->origin[i]))return r202_dagger_stop(pc,0x26b240,GH_ACTOR_MOTION_UNSUPPORTED);
  gh_game_mt random=source->b.init->random;fenv_t env;
  if(feholdexcept(&env))return r202_dagger_stop(pc,0x26b240,GH_ACTOR_MOTION_UNSUPPORTED);
  if(fesetround(FE_TOWARDZERO)){(void)fesetenv(&env);return r202_dagger_stop(pc,0x26b240,GH_ACTOR_MOTION_UNSUPPORTED);}
  for(unsigned i=0;i<3;i++){uint32_t draw=0;if(gh_game_mt_next_0030f348(&random,&draw)){(void)fesetenv(&env);return r202_dagger_stop(pc,0x31cfe0,GH_ACTOR_MOTION_CALLEE);}
   uint32_t raw=gh_frame_jitter_bits_0031d020_word(draw);float jitter;memcpy(&jitter,&raw,4);
   const float offset=i==1?add(mul(jitter,0.2f),1.5f):mul(jitter,0.2f);target[i]=add(add(target[i],offset),-call->origin[i]);}
  const float length=sqrtf(add(add(mul(target[0],target[0]),mul(target[1],target[1])),mul(target[2],target[2])));
  const float inverse=length>0?1.0f/length:0,velocity=rank==5?0.9f:0.6f;
  for(unsigned i=0;i<3;i++)call->velocity[i]=mul(mul(target[i],inverse),velocity);
  const int restored=fesetenv(&env);if(restored||!isfinite(length))return r202_dagger_stop(pc,0x26b240,GH_ACTOR_MOTION_UNSUPPORTED);
  source->b.init->random=random;
  call->sound=(gh_motion_sound_request){.model=&source->initialize.model.model,.actor=&source->object.view,.bank=1,.program=0x1e};
  call->stage=3;
 }
 if(call->stage==3){uint32_t handle=0;
  if(!sound)return r202_dagger_stop(pc,0x2cba48,GH_ACTOR_MOTION_UNSUPPORTED);
  gh_actor_motion_status status=sound(sound_context,&call->sound,&handle,pc);
  if(status)return r202_dagger_stop(pc,*pc?*pc:0x2cba48,status);
  call->stage=4;
 }
 if(call->stage==4){
  gh_om_object *object=call->object;gh_om382_state *state=(gh_om382_state*)object->initialization;
  uint8_t *p=object->view.bytes;gh_actor_model *model=&state->common.model;
  memcpy(object->view.alias_f0,call->origin,12);memcpy(p+0x490,call->origin,12);
  put_float(p+0x24c,1);put(p+0x250,word(p+0x250)&~0x10u);put(p+0x600,0);put(p+0x630,0);
  if(!model->part_count)return r202_dagger_stop(pc,0x1cfab4,GH_ACTOR_MOTION_UNSUPPORTED);
  memset(model->parts[0].bytes+0x100,0,12);
  if(gh_actor_model_update_hierarchy_00149eb8(model,GH_STATIC_BINARY32_REFERENCE))
   return r202_dagger_stop(pc,model->frontier?model->frontier:0x149eb8,GH_ACTOR_MOTION_UNSUPPORTED);
  memcpy(p+0x640,call->velocity,12);put(p+0x670,source->handle);p[0x2f4]=0;p[0x2f5]=3;p[0x2f6]=p[0x2f7]=0;
  state->dagger_owner=source->handle;state->dagger_launched=1;
  call->stage=5;call->complete=1;
 }
 return GH_ACTOR_MOTION_OK;
}

#include "game_om_r700_36a_launch.inc"
#include "game_om_r700_373_launch.inc"
#include "game_om_r700_373_contract.inc"

#include "game_om_r700_36a_effect.inc"

const gh_om_object *gh_om_r202_dagger_owner(const gh_actor_model *model,const gh_om_factory **factory)
{
 if(factory)*factory=NULL;
 if (!model || model->native_identity != model || !model->ready || !model->parts_ready || !model->pools ||
     !model->work ||
     (model->work->room != 0x201 && model->work->room != 0x202 && model->work->room != 0x206 &&
      model->work->room != 0x704 && model->work->room != 0x700))
   return NULL;
 const gh_room_pools *pools=model->pools;if(!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return NULL;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=pools->objects+i;void *same=NULL;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->owner||!binding->object||gh_room_object_lookup(pools,binding->handle,GH_ROOM_OBJECT_OM,binding->owner,&same)||same!=binding->object)continue;
  const gh_om_factory *f=binding->owner;const gh_om_object *o=same;
  const unsigned kind = model->work->room == 0x704 ? 0x37e : 0x365;
  if (kind == 0x37e && (!gh_om_r704_37e_resource(o) || o->resource_manager != f->bindings.room_objects))
    continue;
  if (!f->bound || f->bindings.work != model->work || f->bindings.pools != pools || !o->runtime_created ||
      o->runtime_kind != kind || o->runtime_resource_id != 0xffff || o->source.bytes || !o->registered ||
      !o->acquired || o->stage != 4 || o->handle != binding->handle || !o->initialization ||
      !o->view.bytes || o->view.size != 0x790 || o->view.original_vtable214 != 0x42aa98 ||
      word(o->view.bytes + 0x214) != 0x42aa98 || half(o->view.bytes + 0x2fe) != kind ||
      !o->resource_manager || o->resource.kind != kind || !o->resource.file_extent_known ||
      o->resource.file_extent > o->resource.size ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent))
    continue;
  const gh_om382_state *s=(const gh_om382_state*)o->initialization;const uintptr_t base=(uintptr_t)o->resource.bytes,at=(uintptr_t)model->script.bytes;
  if(s->common.object!=o||s->common.bindings!=f->bindings.initializer||s->common.stage!=6||!s->dagger_launched||!s->dagger_owner||word(o->view.bytes+0x670)!=s->dagger_owner||model!=&s->common.model||model->root.bytes!=o->view.bytes||model->root.size!=o->view.size||model->root.alias_f0!=o->view.alias_f0||model->part_count!=2||at<base||model->script.size>o->resource.file_extent||at-base>o->resource.file_extent-model->script.size)continue;
  if(factory)*factory=f;return o;
 }return NULL;
}
/* A thrown knife owns its Give independently of the throwing escort. */
int gh_om_r202_dagger_give(const gh_room_pools *pools,const gh_boot_work *work,const gh_title_player_view *source)
{
  if (!pools || !pools->initialized || !work ||
      (work->room != 0x201 && work->room != 0x202 && work->room != 0x206 && work->room != 0x704 &&
       work->room != 0x700) ||
      !source || !pools->objects || pools->object_slots > pools->object_capacity)
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *slot = pools->objects + i;
    if (slot->kind != GH_ROOM_OBJECT_OM || !slot->owner || !slot->object)
      continue;
    const gh_om_object *o = slot->object;
    if (source != &o->view)
      continue;
    const gh_om_factory *factory = slot->owner;
    gh_actor_model *model = NULL;
    if (factory->bindings.pools != pools || factory->bindings.work != work || o->handle != slot->handle ||
        gh_om_factory_model_at(factory, slot->handle, &model) || gh_om_r202_dagger_owner(model, NULL) != o)
      return 0;
    const gh_om382_state *s = (const gh_om382_state *)o->initialization;
    const gh_hitarea_object *give = &s->hit[0];
    gh_title_player_view *owner = NULL;
    const uint32_t state = word(source->bytes + 0x2f4);
    return (state == 0x10300 || state == 0x20300) &&
           s->dagger_setup == (o->runtime_kind == 0x37e ? 1u : 2u) && !s->dagger_impact_stage &&
           !give->fallback && give->bytes && give->size >= 0x50 && !gh_hitarea_object_actor(give, &owner) &&
           owner == source && !word(give->bytes + 0x40) && word(give->bytes + 0x44) == 0x003700ff &&
           word(give->bytes + 0x4c) == 10;
  }
 return 0;
}
int gh_om_r202_dagger_effect_request(const gh_actor_model *model,const gh_effect_create_call *call)
{
 const gh_om_object *o=gh_om_r202_dagger_owner(model,NULL);if(!o||!call||!call->active)return 0;
 const gh_om382_state *s=(const gh_om382_state*)o->initialization;const uint8_t *p=o->view.bytes;
 const unsigned index=call==&s->dagger_effect[0]?0:call==&s->dagger_effect[1]?1:2;
 if(o->runtime_kind==0x37e)return index==0&&!s->dagger_setup&&!p[0x2f4]&&p[0x2f5]==3&&!p[0x2f6]&&!p[0x2f7]&&
   call->request.bank==0xbd&&call->request.index==0x1f&&call->request.actor==&o->view&&call->request.mode==8&&
   call->request.selector==-1&&!call->configuration_model&&!call->attachment_selector&&!call->configuration_positioned;
 return index<2&&s->dagger_setup==index&&!p[0x2f4]&&p[0x2f5]==3&&!p[0x2f6]&&!p[0x2f7]&&
  call->request.bank==0x58&&call->request.index==(index?0x53:0x51)&&call->request.actor==&o->view&&call->request.mode==8&&call->request.selector==-1&&!call->configuration_model&&!call->attachment_selector&&!call->configuration_positioned;
}
/* 1CA524/1CA544: the detached effect and attached CORE101 retain
 * distinct stable calls while either real consumer is suspended. */
int gh_om_r202_dagger_impact_request(const gh_actor_model *model,const gh_effect_create_call *call)
{
 const gh_om_object *o=gh_om_r202_dagger_owner(model,NULL);if(!o||!call)return 0;
 const gh_om382_state *s=(const gh_om382_state*)o->initialization;const uint8_t *p=o->view.bytes;
 return call==&s->landing_effect&&call->active&&call->identity==call&&s->dagger_impact_stage==1&&
  !p[0x2f4]&&p[0x2f5]==3&&p[0x2f6]==2&&!p[0x2f7]&&call->request.bank==0x58&&call->request.index==0x52&&
  !call->request.actor&&call->request.mode==-1&&call->request.selector==-1&&call->configuration_positioned&&
  !call->configuration_positioned_yaw&&!call->configuration_model&&!call->attachment_selector&&
  !memcmp(call->configuration_positioned_position,o->view.alias_f0,12);
}
int gh_om_r202_dagger_sound_request(const gh_actor_model *model,const gh_motion_sound_request *q)
{
 const gh_om_object *o=gh_om_r202_dagger_owner(model,NULL);if(!o||!q)return 0;
 const gh_om382_state *s=(const gh_om382_state*)o->initialization;const uint8_t *p=o->view.bytes;
 return q==&s->landing_sound&&s->dagger_impact_stage==2&&s->landing_effect.complete&&
  !p[0x2f4]&&p[0x2f5]==3&&p[0x2f6]==2&&!p[0x2f7]&&q->model==model&&q->actor==&o->view&&
  !q->bank&&q->program==0x101&&!q->part&&!q->other_actor&&!q->argument7&&!q->argument8&&!q->sequence_owner&&!q->sequence_record_index&&!q->sequence_surface&&!memcmp(q->sequence_record,(uint8_t[12]){0},12);
}
static gh_object_step_status dagger_warning(gh_om382_state *s,const gh_om_frame_runtime *runtime,const gh_object_opacity_environment *env,uint32_t *pc)
{
 const gh_title_player_view *player=env&&env->player_binding_known?env->current_player:NULL;
 if(!player||!player->alias_f0||!player->bytes)return stop(pc,0x292f70,GH_OBJSTEP_ARGUMENT);
 float position[3],from[3];memcpy(position,s->common.object->view.alias_f0,12);memcpy(from,player->alias_f0,12);
 const float dx=add(position[0],-from[0]),dz=add(position[2],-from[2]),distance=add(mul(dx,dx),mul(dz,dz));
 if(distance>=3.2399998f&&distance<=25){float angle;
  if(gh_player_target_angle_002da038(s->common.bindings->elf,s->common.bindings->elf_bytes,from,position,value(player->bytes+0x104),3.1415927f,&angle,pc))return stop(pc,*pc?*pc:0x2da038,GH_OBJSTEP_UNSUPPORTED);
  const float absolute=fabsf(angle);if(absolute>=0.7853982f)put(runtime->init->enemies+(absolute>2.3561945f?0x550:angle>0?0x554:0x558),2);
 }
 memcpy(runtime->init->enemies+0x520,position,12);put(runtime->init->enemies+0x530,2);return GH_OBJSTEP_OK;
}
#include "game_om_r700_36a_flight.inc"

static gh_object_step_status dagger_flight(gh_om382_state *s,const gh_om_frame_runtime *runtime,
 const gh_object_opacity_environment *env,uint8_t *phase,float rate,uint32_t *pc)
{
 const gh_om_object *o=gh_om_r202_dagger_owner(&s->common.model,NULL);if(o!=s->common.object)return stop(pc,0x1ca238,GH_OBJSTEP_UNSUPPORTED);
 uint8_t *p=o->view.bytes;
 if(p[0x2f4]||p[0x2f5]!=3||p[0x2f7]||p[0x2f6]>3)return stop(pc,0x1ca238,GH_OBJSTEP_UNSUPPORTED);
 if(p[0x2f6]==2){
  if(!s->dagger_impact_stage){if(!runtime->release_effect)return stop(pc,0x306200,GH_OBJSTEP_UNSUPPORTED);
   gh_actor_motion_status status=runtime->release_effect(runtime->context,&o->view,8,2,pc);if(status)return stop(pc,*pc?*pc:0x306200,GH_OBJSTEP_UNSUPPORTED);s->dagger_impact_stage=1;}
  if(s->dagger_impact_stage==1){
   if(!s->landing_effect.active){uint32_t position[3];memcpy(position,o->view.alias_f0,12);
    if(gh_effect_create_om365_impact_begin_00306838(&s->landing_effect,position))return stop(pc,0x306838,GH_OBJSTEP_ARGUMENT);}
   if(!gh_om_r202_dagger_impact_request(&s->common.model,&s->landing_effect))return stop(pc,0x306838,GH_OBJSTEP_UNSUPPORTED);
   if(!runtime->create_effect)return stop(pc,0x306838,GH_OBJSTEP_UNSUPPORTED);
   gh_object_step_status status=runtime->create_effect(runtime->context,&s->landing_effect,&s->common.model,pc);if(status)return status;
   if(!s->landing_effect.complete)return stop(pc,0x306838,GH_OBJSTEP_CALLEE);s->dagger_impact_stage=2;
   s->landing_sound=(gh_motion_sound_request){.model=&s->common.model,.actor=&o->view,.program=0x101};
  }
  if(s->dagger_impact_stage==2){uint32_t handle=0;
   if(!gh_om_r202_dagger_sound_request(&s->common.model,&s->landing_sound))return stop(pc,0x2cba48,GH_OBJSTEP_UNSUPPORTED);
   if(!runtime->break_sound)return stop(pc,0x2cba48,GH_OBJSTEP_UNSUPPORTED);
   if(runtime->break_sound(runtime->context,&s->landing_sound,&handle,pc))return stop(pc,*pc?*pc:0x2cba48,GH_OBJSTEP_UNSUPPORTED);
   s->dagger_impact_stage=3;put_half(p+0x568,30);p[0x2f6]=3;
  }
 }
 if(p[0x2f6]==3){const int16_t timer=(int16_t)((uint16_t)(p[0x568]|(uint16_t)p[0x569]<<8)-1u);put_half(p+0x568,(uint16_t)timer);
  if(timer<=0){p[0x2f4]=1;p[0x2f5]=p[0x2f6]=p[0x2f7]=0;}*phase=6;return GH_OBJSTEP_OK;
 }
 if(*phase==1&&!p[0x2f6]){
   while (s->dagger_setup < (o->runtime_kind == 0x37e ? 1u : 2u)) {
     const unsigned i = s->dagger_setup;
     gh_effect_create_call *call = &s->dagger_effect[i];
     if (!call->active) {
       const gh_effect_create_request request = {.bank = o->runtime_kind == 0x37e ? 0xbd : 0x58,
                                                 .index = o->runtime_kind == 0x37e ? 0x1f
                                                          : i                      ? 0x53
                                                                                   : 0x51,
                                                 .actor = &o->view,
                                                 .mode = 8,
                                                 .selector = -1};
       if (gh_effect_create_begin(call, &request))
         return stop(pc, 0x306528, GH_OBJSTEP_ARGUMENT);
     }
     if (!runtime->create_effect)
       return stop(pc, 0x306528, GH_OBJSTEP_UNSUPPORTED);
     gh_object_step_status status = runtime->create_effect(runtime->context, call, &s->common.model, pc);
     if (status)
       return status;
     if (!call->complete)
       return stop(pc, 0x306528, GH_OBJSTEP_ARGUMENT);
     ++s->dagger_setup;
   }
  const float x=value(p+0x640),y=value(p+0x644),z=value(p+0x648),horizontal=sqrtf(add(mul(x,x),mul(z,z)));float pitch,yaw;
  if(gh_game_angle_001f8180(y,horizontal,&pitch,GH_CAMERA_NATIVE_BINARY32_REFERENCE,pc)||gh_game_angle_001f8180(x,z,&yaw,GH_CAMERA_NATIVE_BINARY32_REFERENCE,pc))return stop(pc,*pc?*pc:0x1f8180,GH_OBJSTEP_UNSUPPORTED);
  put_float(p+0x100,-pitch);put_float(p+0x104,yaw);put(p+0x108,0);put_float(p+0x660,90);p[0x531]=2;p[0x2f6]=1;
 }
 if(*phase<=2){
  float from[4],to[4],hit_point[4];memcpy(from,o->view.alias_f0,16);memcpy(to,from,16);
  for(unsigned i=0;i<3;i++){to[i]=add(from[i],mul(value(p+0x640+4*i),rate));if(!isfinite(to[i]))return stop(pc,0x1ca398,GH_OBJSTEP_UNSUPPORTED);}
  const gh_scene_ray_request ray={.from={from[0],from[1],from[2],1},.to={to[0],to[1],to[2],1},.hit_position=hit_point,.mask=7,.flags=0x534,.segmented=1};int hit=0;
  if(!runtime->scene_tables||gh_scene_ray_query_00131e10(runtime->scene_tables,&ray,&hit,pc))return stop(pc,*pc?*pc:0x131e10,GH_OBJSTEP_UNSUPPORTED);
  if(!s->hit[0].bytes)return stop(pc,0x1fd988,GH_OBJSTEP_UNSUPPORTED);
  if(gh_hitarea_object_set_mode_001fd988(&s->hit[0],1,pc))return stop(pc,*pc?*pc:0x1fd988,GH_OBJSTEP_UNSUPPORTED);
  put_half(s->hit[0].bytes+0x46,0x37);put(s->hit[0].bytes+0x4c,10);
  if(gh_hitarea_object_set_active_001fd668(&s->hit[0],1,pc)||gh_hitarea_object_set_node_scalar_001fd7b0(&s->hit[0],(int16_t)s->shape_index[0],0x3e99999a,pc))return stop(pc,*pc?*pc:0x1fd7b0,GH_OBJSTEP_UNSUPPORTED);
  put_half(s->hit[0].bytes+0x44,0xff);put(s->hit[0].bytes+0x40,0);memcpy(s->hit[0].bytes+0x10,p+0x640,12);
  memcpy(o->view.alias_f0,hit?hit_point:to,12);if(hit)p[0x2f6]=2;*phase=3;
 }
 if(*phase==3){gh_object_step_status status=dagger_warning(s,runtime,env,pc);if(status)return status;*phase=4;}
 if(*phase==4){const float timer=add(value(p+0x660),-rate);put_float(p+0x660,timer);if(timer<=0)p[0x2f6]=2;*phase=6;}
 return GH_OBJSTEP_OK;
}

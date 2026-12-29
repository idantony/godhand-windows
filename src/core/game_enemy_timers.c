#include "game_enemy_timers.h"
#include "frame_state.h"
#include "game_actor_model_nodes.h"
#include "game_enemy_row2.h"
#include "game_actor_external_parent.h"
#include "game_om_initialize.h"
#include "registered_exchanged_pickup.h"
#include "registered_em27_room363.h"
#include "game_actor_motion_r205_carriers.h"
#include "game_actor_motion_r301_cannon_attack.h"
#include "game_actor_motion_r204_3b7_death.h"
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r804_entry.h"
#include "game_om_frame.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <fenv.h>
#include "game_ray_query.h"
static uint32_t word(const uint8_t*p,size_t o){uint32_t v;memcpy(&v,p+o,4);return v;}
static void put(uint8_t*p,size_t o,uint32_t v){memcpy(p+o,&v,4);}
/* Positive normalbinary32 operations inthisboundedreference domain. Exact
 * uint64 significands replace hostFEnv/implicit conversions. */
static uint32_t pack(uint64_t n,int power){if(!n)return 0;unsigned high=0;for(uint64_t k=n;k>>=1;)high++;int exponent=(int)high+power;uint64_t mantissa=high>23?n>>(high-23):n<<(23-high);return (uint32_t)(exponent+127)<<23|((uint32_t)mantissa&0x7fffff);}
static uint32_t multiply(uint32_t a,uint32_t b){if(!a||!b)return 0;uint64_t n=(uint64_t)((a&0x7fffff)|0x800000)*((b&0x7fffff)|0x800000);return pack(n,(int)(a>>23)+(int)(b>>23)-300);}
/* Inputs are bounded positive normals from the enemy timer expressions.
 * Their significand exponent difference is at most 32 bits. */
static uint32_t add_timer_base(uint32_t value,uint32_t base)
{
 if(!value)return base;
 int power=(int)(value>>23)-150,base_power=(int)(base>>23)-150;
 uint64_t a=(value&0x7fffff)|0x800000,b=(base&0x7fffff)|0x800000;
 if(power<base_power)return pack(a+(b<<(unsigned)(base_power-power)),power);
 return pack((a<<(unsigned)(power-base_power))+b,base_power);
}
static uint32_t mt_unit_bits(uint32_t raw)
{
 uint32_t half=raw>>1;
 return half?pack(half,0)-(31u<<23):0;
}
gh_actor_motion_status gh_enemy_mt_timer_reference(uint32_t raw,gh_em_numeric_policy policy,uint32_t*unit,uint32_t*timer){
 if(!unit||!timer)return GH_ACTOR_MOTION_ARGUMENT;if(policy!=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)return GH_ACTOR_MOTION_UNSUPPORTED;
 uint32_t u=mt_unit_bits(raw);
 uint32_t value=multiply(u,0x40a00000);value=multiply(value,0x41f00000);value=add_timer_base(value,0x43160000);*unit=u;*timer=value;return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_enemy2a2_mt_timer_reference(uint32_t raw,gh_em_numeric_policy policy,
 uint32_t *timer_bits)
{
 if(!timer_bits)return GH_ACTOR_MOTION_ARGUMENT;
 if(policy!=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)return GH_ACTOR_MOTION_UNSUPPORTED;
 *timer_bits=add_timer_base(multiply(mt_unit_bits(raw),0x42b40000),0x42b40000);
 return GH_ACTOR_MOTION_OK;
}
struct gh_enemy_held_weapon {
 gh_enemy_weapon factory;
 gh_enemy_weapon_init init;
 struct gh_enemy_held_weapon *next_factory;
 gh_game_scene_tables *actors;
 gh_collision_scroll_mutation *scroll;
 uint8_t finished,present;
};

static gh_actor_motion_status weapon_error(gh_enemy_timers *s,uint32_t pc,gh_actor_model_status status)
{
 s->frontier=pc;
 switch(status){
 case GH_ACTOR_MODEL_ARGUMENT: return GH_ACTOR_MOTION_ARGUMENT;
 case GH_ACTOR_MODEL_BOUNDS: return GH_ACTOR_MOTION_BOUNDS;
 case GH_ACTOR_MODEL_BUSY: return GH_ACTOR_MOTION_BUSY;
 case GH_ACTOR_MODEL_UNSUPPORTED: return GH_ACTOR_MOTION_UNSUPPORTED;
 default: return GH_ACTOR_MOTION_CALLEE;
 }
}

static int r804_loose_chain_bound(const gh_enemy_timers *,const gh_enemy_entry *);

static gh_actor_motion_status equip_weapon(gh_enemy_timers *s,gh_enemy_entry *e,uint16_t kind,
 gh_game_scene_tables *actors,gh_collision_scroll_mutation *scroll,const gh_hitarea_shape_bindings *shapes)
{
 if(!actors||!scroll){s->frontier=0x26aa30;return GH_ACTOR_MOTION_UNSUPPORTED;}
 if(!s->held){
  s->held=calloc(1,sizeof(*s->held));
  if(!s->held){s->frontier=0x26aa30;return GH_ACTOR_MOTION_CALLEE;}
  s->held->actors=actors;
  s->held->scroll=scroll;
 }
 gh_enemy_held_weapon *held=s->held;
 if(held->actors!=actors||held->scroll!=scroll)return GH_ACTOR_MOTION_BUSY;
 if(held->finished)return GH_ACTOR_MOTION_OK;

 int present;
 gh_actor_model_status status=gh_enemy_weapon_create_kind_0030fa98(&held->factory,&e->b,kind,&present);
 if(status)return weapon_error(s,held->factory.frontier?held->factory.frontier:0x30fa98,status);
 if(present){
  /* Same collision-pair and math providers used by the original scene. */
  int initialized;
  status=gh_enemy_weapon_initialize_001c9268(&held->init,&held->factory,shapes,&initialized);
  if(status)return weapon_error(s,held->init.frontier?held->init.frontier:0x1c9268,status);
  if(!initialized){s->frontier=0x1c9268;return GH_ACTOR_MOTION_UNSUPPORTED;}
  status=gh_enemy_weapon_attach_0026ab20(&held->init,&e->object.view,&e->initialize.model.model,
      actors,scroll);
  if(status)return weapon_error(s,held->init.frontier?held->init.frontier:0x1cf160,status);
 }
 held->present=(uint8_t)present;
 held->finished=1;
 return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_timers_r804_362_0026aa30(gh_enemy_timers *s, gh_enemy_entry *e,
                                                         gh_game_scene_tables *actors,
                                                         gh_collision_scroll_mutation *scroll,
                                                         const gh_hitarea_shape_bindings *shapes)
{
  if (!s || !e || !e->object.view.bytes || !shapes)
    return GH_ACTOR_MOTION_ARGUMENT;
  s->frontier = 0x26aa30;
  const uint8_t *p = e->object.view.bytes;
  gh_actor_model *m = &e->initialize.model.model;
  if (!m->motion_owner || !gh_r804_side4a_pair(m->motion_owner) || m->enemy_entry != e ||
      word(p, 0x2f4) != 0x14a00u || !(word(p, 0x3ac) & 2u) || word(p, 0x5f4) || word(p, 0x6ec) ||
      word(p, 0x6f0) || (s->held && s->held->factory.kind && s->held->factory.kind != 0x362) ||
      (s->loose&&!r804_loose_chain_bound(s,e)) ||
      s->room_weapon_factory || s->room_weapon_handle || s->room_weapon_stage || s->room_weapon_drop_stage)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  gh_actor_motion_status z = equip_weapon(s, e, 0x362, actors, scroll, shapes);
  if (!z)
    s->frontier = 0;
  return z;
}
static gh_enemy_weapon_init *registered_factory(gh_enemy_held_weapon *held)
{
 if(!held||!held->finished||!held->present)return NULL;
 void *object=NULL;
 if(gh_room_object_lookup(held->factory.bindings.pools,held->factory.handle,
      GH_ROOM_OBJECT_ENEMY_WEAPON,&held->factory,&object)||object!=&held->factory.object)
  return NULL;
 return &held->init;
}

static gh_enemy_weapon_init *registered_weapon(const gh_enemy_timers *s)
{
 return s?registered_factory(s->held):NULL;
}

static gh_enemy_held_weapon **factory_link(gh_enemy_held_weapon **head, uint32_t handle)
{
  while (*head && (*head)->factory.handle != handle)
    head = &(*head)->next_factory;
  return head;
}
gh_enemy_weapon_init *gh_enemy_timers_held_weapon_runtime_at(const gh_enemy_timers *s, uint32_t handle)
{
  if (!s || !handle)
    return NULL;
  for (gh_enemy_held_weapon *n = s->held; n; n = n->next_factory)
    if (n->factory.handle == handle)
      return registered_factory(n);
  return NULL;
}
gh_enemy_weapon_init *gh_enemy_timers_loose_weapon_runtime_at(const gh_enemy_timers *s, uint32_t handle)
{
  if (!s)
    return NULL;
  for (gh_enemy_held_weapon *n = s->loose; n; n = n->next_factory) {
    if (handle && n->factory.handle != handle)
      continue;
    gh_enemy_weapon_init *init = registered_factory(n);
    return init && !init->parent && !init->parent_model && !init->model.external_owner &&
                   !init->model.external_parent && init->weapon == &n->factory
               ? init
               : NULL;
  }
  return NULL;
}
gh_enemy_weapon_init *gh_enemy_timers_loose_weapon_runtime(const gh_enemy_timers *s)
{return gh_enemy_timers_loose_weapon_runtime_at(s,0);}
int gh_enemy_timers_loose_chain_is_registered(const gh_enemy_timers *s)
{
  if (!s)
    return 0;
  for (gh_enemy_held_weapon *n = s->loose; n; n = n->next_factory) {
    gh_object_view resource;
    if (gh_enemy_timers_loose_weapon_runtime_at(s, n->factory.handle) != &n->init ||
        n->init.attach_stage != 5 || n->factory.loose_model != &n->init.model ||
        !n->factory.loose_source_handle || !gh_registered_equipment_resource(&n->factory, &resource))
      return 0;
  }
  return 1;
}
static int r804_loose_chain_bound(const gh_enemy_timers *s, const gh_enemy_entry *e)
{
  if (!s || !e)
    return 0;
  for (gh_enemy_held_weapon *n = s->loose; n; n = n->next_factory) {
    gh_enemy_weapon_init *init = registered_factory(n);
    if (n == s->held || !init || init->parent || init->parent_model || init->model.external_owner ||
        init->model.external_parent || init->weapon != &n->factory || n->factory.r804_break_stage != 5 ||
        n->factory.loose_source_handle != e->handle || n->factory.bindings.work != e->b.work ||
        n->factory.bindings.pools != e->b.pools || !gh_r804_broken362_model(&init->model))
      return 0;
  }
  return 1;
}
static gh_actor_motion_status transfer_factory(gh_enemy_held_weapon **source, gh_enemy_held_weapon **target,
                                               uint32_t handle)
{
  if (!source || !target || source == target || !handle)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_enemy_held_weapon **link = factory_link(source, handle), *node = *link;
  if (!node || !registered_factory(node))
    return GH_ACTOR_MOTION_UNSUPPORTED;
  for (gh_enemy_held_weapon *n = *target; n; n = n->next_factory)
    if (n == node || n->factory.handle == handle)
      return GH_ACTOR_MOTION_BUSY;
  *link = node->next_factory;
  node->next_factory = *target;
  *target = node;
  return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_enemy_timers_transfer_loose_factory(gh_enemy_timers *from, gh_enemy_timers *to,
                                                              uint32_t handle)
{
  return from && to ? transfer_factory(&from->loose, &to->held, handle) : GH_ACTOR_MOTION_ARGUMENT;
}
gh_actor_motion_status gh_enemy_timers_queue_held_retirement(gh_enemy_timers *from, gh_enemy_timers *to,
                                                             uint32_t handle)
{
  return from && to && from != to ? transfer_factory(&from->held, &to->held, handle)
                                  : GH_ACTOR_MOTION_ARGUMENT;
}

const gh_enemy_weapon_init *gh_enemy_timers_held_weapon(const gh_enemy_timers *s)
{
 return registered_weapon(s);
}

gh_enemy_weapon_init *gh_enemy_timers_held_weapon_runtime(gh_enemy_timers *s)
{
 return registered_weapon(s);
}


static gh_om_object *room_weapon_at(gh_om_factory *factory,uint32_t handle)
{
 void *registered=NULL;
 if(!factory||!factory->bound||!handle||gh_room_object_lookup(factory->bindings.pools,
      handle,GH_ROOM_OBJECT_OM,factory,&registered)||!registered)return NULL;
 gh_om_object *object=registered;
 return object->registered&&object->handle==handle&&object->runtime_created&&object->runtime_kind==0x363&&
    !object->source.bytes&&object->view.bytes&&object->view.size==GH_ENEMY_WEAPON_363_BYTES&&
    object->view.original_vtable214==0x42aa98&&object->initialization&&
    object->initialization->object==object&&object->initialization->model.ready?object:NULL;
}

const gh_om_object *gh_enemy_timers_room_weapon(const gh_enemy_timers *s)
{
 if(!s||s->room_weapon_stage!=5)return NULL;
 const gh_om_object *object=room_weapon_at(s->room_weapon_factory,s->room_weapon_handle);
 return object&&object->initialization->model.external_owner==object?object:NULL;
}

unsigned gh_enemy_timers_weapon_kind(const gh_enemy_timers *s)
{
 const gh_enemy_weapon_init *held=registered_weapon(s);
 if(held)return held->weapon->kind;
 const gh_om_object *room_weapon=gh_enemy_timers_room_weapon(s);
 return room_weapon?room_weapon->runtime_kind:0;
}

/* A dropped EMS weapon stays in its factory registry. Move the same
 * allocation once from the loose list to the receiver's held list.
 * 26AB20 resumes at attach_stage without replaying spawn placement. */
gh_actor_motion_status gh_enemy_timers_pickup_loose(gh_enemy_timers *s, gh_enemy_entry *entry,
                                                    gh_enemy_timers *source, uint32_t handle,
                                                    gh_game_scene_tables *actors,
                                                    gh_collision_scroll_mutation *scroll)
{
 if(!s||!entry||!actors||!scroll||!handle)return GH_ACTOR_MOTION_ARGUMENT;
 s->frontier=0x26ab20;
 gh_actor_model *parent = &entry->initialize.model.model;
 const uint8_t *p = entry->object.view.bytes;
 if (!entry->b.work || !p || entry->object.view.size <= 0x17c3 || entry->request.dependency_flags ||
     p[0x17c3] > 1 || !gh_enemy_entry_model_has_registered_resource(parent) || s->room_weapon_stage ||
     s->room_weapon_handle || s->room_weapon_factory || s->room_weapon_drop_stage)
   return GH_ACTOR_MOTION_UNSUPPORTED;
 const int reclaim = source == s && entry->request.dependency_kind == 0x202 &&
                     entry->initialize.model.occurrence == 4 && !p[0x17c3] &&
                     gh_registered_pickup_clip(entry, parent->motion_owner);
 /* 26AB20 takes a registered actor and weapon. The receiving MD0
  * can outlive the source row. Check its live resource and work, even
  * on a retry after the original allocation has changed hands. */
 const int transfer = entry->request.object_kind == 0x202 && entry->request.dependency_kind == 0x200 &&
                      !entry->initialize.model.occurrence && parent->root.bytes == p &&
                      parent->work == entry->b.work && parent->pools == entry->b.pools &&
                      parent->enemy_entry == entry && word(p, 0x564) == 0x200 && !word(p, 0x6ec) &&
                      !s->loose;
 if (!reclaim && !transfer)
   return GH_ACTOR_MOTION_UNSUPPORTED;
 const unsigned kind = reclaim ? 0x363 : 0x361;
 if(!s->held){
    gh_enemy_weapon_init *item=gh_enemy_timers_loose_weapon_runtime_at(source,handle);
    if(!item||source->held||source->room_weapon_drop_stage||word(p,0x6ec)||item->attach_stage!=5||
       !gh_ems_dropped_live(entry->b.pools,item->weapon,handle,&item->model,kind)||
       item->weapon->bindings.work!=entry->b.work||!item->model.root.bytes[0x664]||
       (word(item->model.root.bytes,0x250)&0x80008000u)||
       (word(item->model.root.bytes,0x2f4)&0xffffu))return GH_ACTOR_MOTION_UNSUPPORTED;
    if (reclaim) {
      gh_object_view resource;
      if (!entry->handle || word(p, 0x6f0) || !s->loose || s->loose->next_factory ||
          item != &s->loose->init || !gh_registered_em02_loose363(entry, item) ||
          item->weapon->loose_source_handle != entry->handle || item->weapon->loose_model != &item->model ||
          !gh_registered_equipment_resource(item->weapon, &resource) || resource.kind != kind)
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    gh_actor_motion_status moved=gh_enemy_timers_transfer_loose_factory(source,s,handle);
    if(moved)return moved;
    s->held->actors=actors;s->held->scroll=scroll;
    item->weapon->loose_source_handle=0;item->weapon->loose_model=NULL;
    item->parent=&entry->object.view;item->parent_model=parent;
    item->actors=actors;item->scroll=scroll;item->attach_stage=1;
 }
 gh_enemy_weapon_init *item=registered_weapon(s);
 if(!item||item->weapon!=&s->held->factory||item->weapon->handle!=handle||item->weapon->kind!=kind||
    item->parent_model!=parent||item->parent!=&entry->object.view||item->weapon->loose_model||
    item->weapon->loose_source_handle||!item->attach_stage||item->attach_stage>5||
    item->actors!=actors||item->scroll!=scroll||s->held->actors!=actors||s->held->scroll!=scroll||
    (reclaim&&(s->held->next_factory||s->loose||item->weapon->bindings.pools!=entry->b.pools||
               item->weapon->bindings.work!=entry->b.work)))return GH_ACTOR_MOTION_BUSY;
 const gh_actor_model_status status=gh_enemy_weapon_attach_0026ab20(item,&entry->object.view,parent,actors,scroll);
 if(status)return weapon_error(s,item->frontier?item->frontier:0x26ab20,status);
 s->frontier=0;
 return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_timers_pickup_room_weapon_0026ab20(gh_enemy_timers *s,
 gh_enemy_entry *enemy,gh_om_factory *factory,uint32_t handle,gh_game_scene_tables *actors,
 gh_collision_scroll_mutation *scroll)
{
 if(!s||!enemy||!enemy->b.work||!enemy->object.view.bytes||
    enemy->object.view.size<=0x17c3||!actors||!scroll)
  return GH_ACTOR_MOTION_ARGUMENT;
 s->frontier=0x26ab20;
 gh_om_object *object=room_weapon_at(factory,handle);
 const int issued=gh_registered_pickup_clip(enemy,enemy->initialize.model.model.motion_owner);
 const int legacy=enemy->b.work->room==0x102&&word(enemy->object.view.bytes,0x564)==0x200&&
    !(enemy->request.dependency_kind==0x200&&(enemy->request.dependency_flags&1u));
 if(!object||s->held||factory->bindings.pools!=enemy->b.pools||
    (!issued&&!legacy))
  return GH_ACTOR_MOTION_UNSUPPORTED;
 if(s->room_weapon_handle&&(s->room_weapon_factory!=factory||s->room_weapon_handle!=handle))
  return GH_ACTOR_MOTION_BUSY;
 gh_actor_model *model=&object->initialization->model;
 gh_actor_model *parent=&enemy->initialize.model.model;
 if(!s->room_weapon_handle){
  const uint8_t *p=object->view.bytes;
  if(model->external_owner||p[0x2f4]||p[0x2f5]||!p[0x664])
   return GH_ACTOR_MOTION_UNSUPPORTED;
  s->room_weapon_drop_stage=0;s->room_weapon_drop_enemy=NULL;s->room_weapon_drop_actors=NULL;
  s->room_weapon_factory=factory;
  s->room_weapon_handle=handle;
 }else if(model->external_owner&&(model->external_owner!=object||model->external_parent!=parent))
  return GH_ACTOR_MOTION_BUSY;
 const gh_event_weapon_attachment attachment={&object->view,model,&enemy->object.view,parent,
    enemy->object.view.bytes[0x17c3]?10:16};
 const gh_actor_model_status status=gh_om_weapon_bind_0026ab20(&attachment,object->runtime_kind,
    object,actors,scroll,enemy->b.policy,&s->room_weapon_stage,&s->frontier);
 if(status)return weapon_error(s,s->frontier?s->frontier:0x26ab20,status);
 return GH_ACTOR_MOTION_OK;
}

/* 1CF4A8 uses ordered ADD.S, independent of the caller host rounding mode. */
static int drop_add(float a,float b,float *out)
{
 fenv_t saved;if(!isfinite(a)||!isfinite(b)||fegetenv(&saved)||fesetround(FE_TOWARDZERO))return 0;
 volatile float sum=a+b;*out=sum;const int restored=fesetenv(&saved);return !restored&&isfinite(*out);
}
static gh_actor_motion_status drop_stop(gh_enemy_timers *s,uint32_t *frontier,uint32_t pc,gh_actor_motion_status status)
{
 s->frontier=pc;*frontier=pc;return status;
}
static gh_actor_motion_status detach_001cf4a8(gh_enemy_timers *,gh_enemy_entry *,
 gh_game_scene_tables *,gh_actor_model *,const void *,uint32_t *);

gh_actor_motion_status gh_enemy_timers_drop_room_weapon_0026b1e8(gh_enemy_timers *s,
 gh_enemy_entry *enemy,gh_game_scene_tables *actors,gh_collision_scroll_mutation *scroll,uint32_t *frontier)
{
 (void)scroll; /* Neither26B1E8 nor1CF4A8 reads scroll collision state. */
 if(!s||!enemy||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
 if(s->room_weapon_drop_stage>3)return drop_stop(s,frontier,0x1cf4a8,GH_ACTOR_MOTION_UNSUPPORTED);
 *frontier=0;
 if(!s->room_weapon_handle){
  if(s->room_weapon_factory||s->room_weapon_stage)return drop_stop(s,frontier,0x26b1e8,GH_ACTOR_MOTION_UNSUPPORTED);
  s->frontier=0;return GH_ACTOR_MOTION_OK;
 }
 gh_om_object *object=room_weapon_at(s->room_weapon_factory,s->room_weapon_handle);
 gh_actor_model *parent=&enemy->initialize.model.model;
 if(!object||!enemy->b.work||enemy->b.work->room!=0x102||s->held||
    !enemy->object.view.bytes||!enemy->object.view.alias_f0||!actors||word(enemy->object.view.bytes,0x6ec)||
    s->room_weapon_stage!=5||s->room_weapon_factory->bindings.pools!=enemy->b.pools||
    s->room_weapon_factory->bindings.work!=enemy->b.work||
    !gh_enemy_entry_model_has_registered_resource(parent)||
    enemy->request.dependency_kind!=0x200||enemy->request.object_kind!=0x202||
    ((word(enemy->object.view.bytes,0x564)!=0x200||enemy->request.dependency_flags)&&
     (word(enemy->object.view.bytes,0x564)!=0x227||enemy->request.dependency_flags!=1)))
  return drop_stop(s,frontier,0x26b1e8,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_actor_model *model=&object->initialization->model,*canonical=NULL;uint8_t *p=object->view.bytes;
 if(gh_om_factory_model_at(s->room_weapon_factory,object->handle,&canonical)||canonical!=model||
    model->native_identity!=model||model->work!=enemy->b.work||model->pools!=enemy->b.pools||
    model->root.bytes!=p||model->root.alias_f0!=object->view.alias_f0||
    word(p,0x214)!=0x42aa98||(word(p,0x2fc)>>16)!=0x363)
  return drop_stop(s,frontier,0x1cf4a8,GH_ACTOR_MOTION_UNSUPPORTED);
 if(!model->root.alias_f0||!model->part_count||!model->parts[0].alias_f0||
    !object->resource_manager||!object->resource.file_extent_known||
    object->resource.file_extent>object->resource.size||
    gh_game_objects_validate_source(object->resource_manager,&object->resource.source,object->resource.bytes,object->resource.file_extent))
  return drop_stop(s,frontier,0x1cf4a8,GH_ACTOR_MOTION_UNSUPPORTED);
 return detach_001cf4a8(s,enemy,actors,model,object,frontier);
}

gh_actor_motion_status gh_enemy_timers_drop_equipped_0026b1e8(gh_enemy_timers *s,
 gh_enemy_entry *enemy,gh_game_scene_tables *actors,uint32_t *frontier)
{
 if(!s||!enemy||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
 gh_enemy_weapon_init *init=registered_weapon(s);
 const unsigned kind=init&&init->weapon==&s->held->factory?init->weapon->kind:0;
 const gh_actor_motion *r205_motion = enemy->initialize.model.model.motion_owner;
 const uint8_t *r205_raw = enemy->object.view.bytes;
 const int r205_368 = kind == 0x368 && r205_motion && !enemy->request.entry_number &&
                      gh_r205_carrier_resource(&r205_motion->b) && r205_raw &&
                      !(uint16_t)word(r205_raw, 0x54a) && word(r205_raw, 0x17b4) == 3 &&
                      word(r205_raw, 0x17ac) > 0 && word(r205_raw, 0x17ac) <= 3 &&
                      (word(r205_raw, 0x2f4) & 0xffffu) == 2 && !r205_raw[0x2f7];
 const int r200_368=kind==0x368&&gh_r200_stamp11_368_source(enemy);
 /* R301 EMS8 is physicalEM70's original MD3/native202, not EM02.
  * The exact source survives a suspended1CF4A8; typed attachment checks
  * below still require the actual OM368 and its same registered epoch. */
 const int r301_368 = kind == 0x368 && r205_motion && enemy->request.entry_number == 8 &&
                      gh_r301_cannon_wait_resource(&r205_motion->b) &&
                      gh_enemy_entry_model_requests_weapon(&enemy->initialize.model.model, 0x368);
 const gh_actor_motion *r204_motion=enemy->initialize.model.model.motion_owner;
 const int r204_3b7=kind==0x3b7&&r204_motion&&gh_r204_3b7_death_resource(&r204_motion->b);
 /* 26B208 bypasses dep279. Both registered 202/363 and 203/361
  * call 1CF4A8 before the write to +6EC in 26B228. */
 if(!init||s->loose||s->room_weapon_handle||s->room_weapon_factory||s->room_weapon_stage||
    s->room_weapon_drop_stage>3||(kind!=0x361&&kind!=0x363&&!r200_368&&!r205_368&&!r301_368&&!r204_3b7)||
    !actors||init->actors!=actors||init->attach_stage!=5||
    init->parent!=&enemy->object.view||init->parent_model!=&enemy->initialize.model.model||
    !enemy->object.view.alias_f0||!gh_enemy_entry_model_has_registered_resource(init->parent_model)||
    (!r200_368&&!r205_368&&!r301_368&&!r204_3b7&&(kind==0x361?(!gh_registered_em03_owner361(enemy)&&
      !(enemy->initialize.model.model.motion_owner&&
        gh_r702_armed_binding(&enemy->initialize.model.model.motion_owner->b))):
      (enemy->request.dependency_kind!=0x202||enemy->request.object_kind!=0x202||
       word(enemy->object.view.bytes,0x564)!=0x202||word(enemy->object.view.bytes,0x6ec))))||
    (s->room_weapon_drop_stage<3?!gh_registered_equipment_owner(enemy,init,kind):
      (init->model.external_owner||init->model.external_parent)))
  return drop_stop(s,frontier,0x26b1e8,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_enemy_weapon *factory=init->weapon;
 gh_actor_model *model=&init->model;
 /* 1C9268 can resume after publication of the actual file extent. The
  * factory view predates it, so resolve the very same resource generation. */
 gh_object_view resource;
 if(model->native_identity!=model||!model->ready||model->work!=enemy->b.work||
    model->pools!=enemy->b.pools||model->root.bytes!=factory->object.view.bytes||
    !model->root.bytes||model->root.alias_f0!=factory->object.view.alias_f0||
    !model->root.alias_f0||!model->part_count||!model->parts[0].alias_f0||
    word(model->root.bytes,0x214)!=0x42aa98||(word(model->root.bytes,0x2fc)>>16)!=kind||
    !gh_registered_equipment_resource(factory,&resource))
  return drop_stop(s,frontier,0x1cf4a8,GH_ACTOR_MOTION_UNSUPPORTED);
 gh_actor_motion_status status=detach_001cf4a8(s,enemy,actors,model,init,frontier);
 if(status)return status;
 init->parent=NULL;init->parent_model=NULL;
 /* Retain the exact resolved extent for deferred landing sound/EST. */
 factory->resource=resource;factory->loose_model=model;factory->loose_source_handle=enemy->handle;
 if(r200_368)factory->r200_368_drop_issued=1;
 if(r205_368)factory->r205_368_drop_issued=1;
 if(r301_368)factory->r301_368_drop_issued=1;
 if(r204_3b7)factory->r204_3b7_drop_issued=1;
 s->loose=s->held;s->held=NULL;
 return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status detach_001cf4a8(gh_enemy_timers *s,gh_enemy_entry *enemy,
 gh_game_scene_tables *actors,gh_actor_model *model,const void *object,uint32_t *frontier)
{
 gh_actor_model *parent=&enemy->initialize.model.model;
 uint8_t *p=model->root.bytes;
 if(s->room_weapon_drop_stage&&(s->room_weapon_drop_enemy!=enemy||s->room_weapon_drop_actors!=actors))
  return drop_stop(s,frontier,0x1cf4a8,GH_ACTOR_MOTION_BUSY);
 if(!s->room_weapon_drop_stage){
  const uint8_t *hand=NULL;
  if(model->external_owner!=object||model->external_parent!=parent||
     model->external_parent_index!=(enemy->object.view.bytes[0x17c3]?10u:16u)||
     gh_actor_model_external_parent_at(model,0,&hand)||!hand||p[0x2f4]||p[0x2f5]!=1)
   return drop_stop(s,frontier,0x1cf4a8,GH_ACTOR_MOTION_UNSUPPORTED);
  float xyz[3],y;memcpy(xyz,enemy->object.view.alias_f0,12);memcpy(&y,model->parts[0].alias_f0+4,4);
  if(!isfinite(xyz[0])||!isfinite(xyz[1])||!isfinite(xyz[2])||!drop_add(y,0.1f,&y))
   return drop_stop(s,frontier,0x1cf570,GH_ACTOR_MOTION_UNSUPPORTED);
  memcpy(p+0x490,xyz,12);xyz[1]=y;memcpy(s->room_weapon_drop_xyz,xyz,12);
  s->room_weapon_drop_enemy=enemy;s->room_weapon_drop_actors=actors;s->room_weapon_drop_stage=1;
 }
 if(s->room_weapon_drop_stage==1){
  float xyz[3],hit[4],top;memcpy(xyz,s->room_weapon_drop_xyz,12);
  if(!drop_add(xyz[1],0.5f,&top))return drop_stop(s,frontier,0x1cf5bc,GH_ACTOR_MOTION_UNSUPPORTED);
  gh_scene_ray_request ray={.mask=7,.flags=0x534,.hit_position=hit,.segmented=1};
  memcpy(ray.from,xyz,12);memcpy(ray.to,xyz,12);ray.from[1]=top;int did_hit=0;uint32_t pc=0;
  if(gh_scene_ray_query_00131e10(actors,&ray,&did_hit,&pc))return drop_stop(s,frontier,pc?pc:0x131e10,GH_ACTOR_MOTION_UNSUPPORTED);
  if(did_hit){float ground;if(!drop_add(hit[1],0.1f,&ground))return drop_stop(s,frontier,0x1cf5f8,GH_ACTOR_MOTION_UNSUPPORTED);if(xyz[1]<ground)xyz[1]=ground;}
  memcpy(p+0x490,xyz,12);memcpy(model->root.alias_f0,xyz,12);
  put(p,0x24c,0x3f800000);put(p,0x250,word(p,0x250)&~0x10u);put(p,0x630,0x3d851eb8);put(p,0x600,0);
  s->room_weapon_drop_stage=2;
 }
 if(s->room_weapon_drop_stage==2){
  gh_actor_model_status status=gh_actor_model_clear_external_parent(model,object);
  if(status)return drop_stop(s,frontier,0x1cf6a4,GH_ACTOR_MOTION_UNSUPPORTED);
  model->parts[0].parent_is_model=1;memset(model->parts[0].bytes+0x100,0,12);
  s->room_weapon_drop_stage=3;
 }
 if(s->room_weapon_drop_stage==3){
  const gh_actor_model_status status=gh_actor_model_update_hierarchy_00149eb8(model,enemy->b.policy);
  if(status)return drop_stop(s,frontier,model->frontier?model->frontier:0x149eb8,GH_ACTOR_MOTION_UNSUPPORTED);
  memset(p+0x2f4,0,4);s->room_weapon_handle=0;s->room_weapon_factory=NULL;s->room_weapon_stage=0;
  s->room_weapon_drop_stage=0;s->room_weapon_drop_enemy=NULL;s->room_weapon_drop_actors=NULL;
 }
 s->frontier=0;*frontier=0;return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_timers_release_room_weapon(gh_enemy_timers *s)
{
 if(!s)return GH_ACTOR_MOTION_ARGUMENT;
 if(!s->room_weapon_handle)return GH_ACTOR_MOTION_OK;
 gh_om_object *object=room_weapon_at(s->room_weapon_factory,s->room_weapon_handle);
 if(object){
  gh_actor_model *model=&object->initialization->model;
  if(model->external_owner){
   const gh_actor_model_status status=gh_actor_model_clear_external_parent(model,object);
   if(status)return weapon_error(s,0x1cf160,status);
  }
 }
 s->room_weapon_factory=NULL;
 s->room_weapon_handle=0;
 s->room_weapon_stage=0;
 return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_timers_finish_weapon_retirement(gh_enemy_timers *s,
                                                                gh_enemy_weapon_init *init)
{
  if (!s || !init)
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_enemy_held_weapon **link = &s->held;
  while (*link && &(*link)->init != init)
    link = &(*link)->next_factory;
  gh_enemy_held_weapon *held = *link;
  if (!held)
    return GH_ACTOR_MOTION_ARGUMENT;
  if (held->factory.handle || held->factory.object.view.bytes || held->factory.resource_owner ||
      held->init.hit_owned || held->init.model.ready)
    return GH_ACTOR_MOTION_BUSY;
  *link = held->next_factory;
  free(held);
  return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_enemy_timers_finish_held_retirement(gh_enemy_timers *s)
{return s&&s->held?gh_enemy_timers_finish_weapon_retirement(s,&s->held->init):GH_ACTOR_MOTION_ARGUMENT;}

static gh_actor_motion_status release_factory_native(gh_enemy_timers *s,gh_enemy_held_weapon **slot)
{
 gh_enemy_held_weapon *item=*slot;
 if(!item)return GH_ACTOR_MOTION_OK;
 item->present=0;
 gh_actor_model_status status=gh_enemy_weapon_release_init(&item->init);
 if(status)return weapon_error(s,item->init.frontier,status);
 status=gh_enemy_weapon_release_factory(&item->factory);
 if(status)return weapon_error(s,item->factory.frontier,status);
 *slot=item->next_factory;free(item);
 return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_timers_release_native(gh_enemy_timers *s)
{
 gh_actor_motion_status detached=gh_enemy_timers_release_room_weapon(s);
 if(detached)return detached;
 while(s->loose){detached=release_factory_native(s,&s->loose);if(detached)return detached;}
 while(s->held){detached=release_factory_native(s,&s->held);if(detached)return detached;}
 return GH_ACTOR_MOTION_OK;
}

#include "game_enemy_timers_r804_break.inc"

gh_actor_motion_status gh_enemy_timers_with_weapon_00205ae4(gh_enemy_timers*s,
 gh_enemy_node_cache*nodes,gh_em_numeric_policy policy,gh_game_scene_tables *actors,
 gh_collision_scroll_mutation *scroll,const gh_hitarea_shape_bindings *shapes){
 if(!s||!nodes||nodes->stage!=2||!nodes->solids)return GH_ACTOR_MOTION_ARGUMENT;if(s->nodes&&s->nodes!=nodes)return GH_ACTOR_MOTION_BUSY;
 if(policy!=GH_EM_NUMERIC_EXACT&&policy!=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE)return GH_ACTOR_MOTION_ARGUMENT;
 gh_enemy_entry*e=nodes->solids->shadow->pose->motion->hp->tail->entry;uint8_t*p=e->object.view.bytes;
 if(!s->stage){
  if(word(p,0x6ec)||word(p,0x6f0))return GH_ACTOR_MOTION_BUSY;
  unsigned items=word(p,0x1644)&255u;
  if(items){
   uint16_t kind=0;
   if(e->request.object_kind==0x202){
    if(items==1&&e->request.dependency_kind==0x203&&e->request.appearance==0&&
       (e->request.entry_number==2||(e->b.work->room==0x101&&e->request.entry_number==13)))
     kind=0x361;
    else if(items==1&&e->b.work->room==0x102&&e->request.dependency_kind==0x200&&
       e->request.entry_number==0x0a&&e->request.appearance==9)
     kind=0x361; /* Original 205B00 and 205B10 pass OM0361 for bit 1. */
    else if(items==2&&e->request.dependency_kind==0x202&&e->request.entry_number==16&&e->request.appearance==0)
     kind=0x362;
    else if(items==4&&e->request.dependency_kind==0x202&&e->request.entry_number==18&&e->request.appearance==9)
     kind=0x363;
   }
   if(items==1&&gh_enemy_entry_model_requests_weapon(&e->initialize.model.model,0x361))
    kind=0x361; /* Original205B00/205B10, same native OM361 attachment. */
   if(items==4&&gh_enemy_entry_model_requests_weapon(&e->initialize.model.model,0x363))
    kind=0x363; /* Original205B70/205B80 bit4, same OM363 factory. */
   if(items==0x10&&gh_enemy_entry_model_requests_weapon(&e->initialize.model.model,0x368))
    kind=0x368; /* Original205BA8/205BB8, same factory and real virtual Init. */
   if(items==0x20&&gh_enemy_entry_model_requests_weapon(&e->initialize.model.model,0x3b7))
    kind=0x3b7; /* Original205BE0/205BF0, same cOmWeapon constructor/Init. */
   if(items==0x40&&gh_enemy_entry_model_requests_weapon(&e->initialize.model.model,0x379))
    kind=0x379; /* Original205C34/205C50 then26AB20, same cOmWeapon factory. */
   if(items==8&&gh_enemy_entry_model_requests_weapon(&e->initialize.model.model,0x366))
    kind=0x366; /* 205C18 attaches the authored left-hand shield. */
   if(!kind||!shapes||!actors||!scroll){
    s->frontier=0x26aa30;return GH_ACTOR_MOTION_UNSUPPORTED;
   }
   s->nodes=nodes;
   gh_actor_motion_status status=equip_weapon(s,e,kind,actors,scroll,shapes);
   if(status)return status;
  }
  static const uint16_t clear[]={0x6f8,0x6fc,0x700,0x708,0x704,0x738,0x734,0x6f4,0x70c,0x1964,0x1968,0x196c,0x740,0x744,0x748,0x74c,0x750,0x1970,0x1974};
  for(unsigned i=0;i<sizeof(clear)/sizeof(clear[0]);i++)put(p,clear[i],0);put(p,0x17d4,0x40800000);s->nodes=nodes;s->stage=1;
 }
 if(s->stage==1){static const unsigned fields[]={0x16e4,0x1720,0x1724};for(;s->cursor<3;s->cursor++){
   if(!s->pending){if(gh_game_mt_next_0030f348(&e->b.init->random,&s->pending_word)){s->frontier=0x31d000;return GH_ACTOR_MOTION_ARGUMENT;}s->pending=1;}
   uint32_t unit,timer;gh_actor_motion_status status=gh_enemy_mt_timer_reference(s->pending_word,policy,&unit,&timer);if(status){s->frontier=0x30f530;return status;}
   s->words[s->cursor]=s->pending_word;s->timer_bits[s->cursor]=timer;put(p,fields[s->cursor],timer);s->pending=0;
  }p[0x1869]=0;s->stage=2;
 }
 s->frontier=0x2064fc;e->frontier=s->frontier;return GH_ACTOR_MOTION_UNSUPPORTED;
}

gh_actor_motion_status gh_enemy_timers_initialize_00205ae4(gh_enemy_timers *s,
 gh_enemy_node_cache *nodes,gh_em_numeric_policy policy)
{
 return gh_enemy_timers_with_weapon_00205ae4(s,nodes,policy,NULL,NULL,NULL);
}

#ifndef GH_REGISTERED_EM27_ROOM363_H
#define GH_REGISTERED_EM27_ROOM363_H
#include "registered_exchanged_pickup.h"
#include "game_enemy_row2.h"
#include "game_om_frame.h"
#include "game_actor_external_parent.h"
#include "game_enemy_weapon.h"
#include "game_actor_motion_r804_entry.h"
/* 26AB20 equipment and exchanged room objects are different owners.
 * Both 213398 and 221E10 consume the typed +6EC of this registered EM02. */
static inline int gh_r200_stamp11_368_source(const gh_enemy_entry *e)
{
  if (!e || !e->b.work || e->b.work->room != 0x200 || !e->object.view.bytes ||
      e->object.view.size < 0x1944 || !gh_enemy201_is_r200_entry(&e->request, 0x200) ||
      e->request.object_kind != 0x201 || e->request.entry_number != 0x11 ||
      e->request.dependency_kind != 0x202 || e->request.dependency_flags != 1 || e->request.flags != 0x10 ||
      e->request.appearance || !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      e->initialize.model.model.root.bytes != e->object.view.bytes ||
      e->initialize.model.model.motion_owner == NULL || e->resource.file_extent != 5101120u)
    return 0;
  const gh_actor_motion *m = e->initialize.model.model.motion_owner;
  const uint8_t *a = e->object.view.bytes;
  return m->b.model == &e->initialize.model.model && m->b.resource == e->resource.bytes &&
         m->b.resource_bytes == e->resource.file_extent && !m->b.borrowed_resource_owner &&
         !m->b.borrowed_resource_entry && !m->b.borrowed_resource_handle && !m->b.borrowed_resource_pools &&
         !m->b.borrowed_resource_snapshot_known && gh_pickup_word(a + 0x564) == 0x229 &&
         gh_pickup_word(a + 0x1644) == 0x10 && (gh_pickup_word(a + 0x2fc) >> 16) == 0x201 &&
         (gh_pickup_word(a + 0x640) & 65535u) == 0x11 && a[0x1651] == 0x11 && !a[0x1650] &&
         !gh_pickup_word(a + 0x6ec);
}
static inline int gh_r200_dropped368_factory(const gh_enemy_weapon *f, const gh_actor_model *m)
{
  /* Both native229 producers call the same1CF4A8 and368 ground leaf.
   * Each room mints its own receipt before the parent may retire. */
  return f && m && f->kind == 0x368 && f->loose_model == m && f->loose_source_handle && f->bindings.work &&
         ((f->r200_368_drop_issued == 1 && f->bindings.work->room == 0x200) ||
          (f->r205_368_drop_issued == 1 && f->bindings.work->room == 0x205) ||
          (f->r301_368_drop_issued == 1 && f->bindings.work->room == 0x301));
}
static inline int gh_r204_dropped3b7_factory(const gh_enemy_weapon *f, const gh_actor_model *m)
{
  return f && m && f->kind == 0x3b7 && f->r204_3b7_drop_issued == 1 && f->loose_model == m &&
         f->loose_source_handle && f->bindings.work && f->bindings.work->room == 0x204;
}
static inline int gh_registered_equipment_owner(const gh_enemy_entry *entry,const gh_enemy_weapon_init *held,unsigned kind)
{
 if(!entry||!held||!held->weapon||held->weapon->kind!=kind||held->attach_stage!=5||
    !entry->object.view.bytes||entry->object.view.size<0x6f0)return 0;
 const gh_actor_model *model=&entry->initialize.model.model;
 return !gh_pickup_word(entry->object.view.bytes+0x6ec)&&
    held->parent==&entry->object.view&&held->parent_model==model&&held->model.ready&&
    held->model.root.bytes==held->weapon->object.view.bytes&&held->model.external_owner==held&&
    held->model.external_parent==model&&held->weapon->bindings.pools==entry->b.pools&&
    held->weapon->bindings.work==entry->b.work;
}
/* 1C9268 can resume after publication of the file extent. Resolve the
 * same object generation for both the deflection and the eventual drop. */
static inline int gh_registered_equipment_resource(const gh_enemy_weapon *factory,gh_object_view *out)
{
 gh_object_view resource;
 if(!factory||!out||factory->resource.kind!=factory->kind||
    !factory->resource_owner||gh_game_objects_find(factory->resource_owner,factory->kind,&resource)||
    !resource.file_extent_known||resource.file_extent>resource.size||
    resource.bytes!=factory->resource.bytes||resource.size!=factory->resource.size||
    (factory->resource.file_extent_known&&resource.file_extent!=factory->resource.file_extent)||
    resource.source.owner!=factory->resource.source.owner||
    resource.source.owner_identity!=factory->resource.source.owner_identity||
    resource.source.kind!=factory->resource.source.kind||resource.source.generation!=factory->resource.source.generation||
    gh_game_objects_validate_source(factory->resource_owner,&resource.source,resource.bytes,resource.file_extent))return 0;
 *out=resource;
 return 1;
}
/* The same 23D860 C1 publishes Give49 and later supplies the +6EC
 * decision. The caller resolves the live EMS and its typed attachment. */
static inline int gh_registered_equipped_deflect(const gh_enemy_entry *entry,
 const gh_actor_motion *motion,const gh_enemy_weapon_init *held)
{
 if(!entry||!motion||!entry->object.view.bytes||entry->object.view.size<0x70c||!held||!held->weapon)return 0;
 const gh_enemy_weapon *item=held->weapon;
 gh_object_view resource;
 if((item->resource_owner!=entry->b.global_objects&&item->resource_owner!=entry->b.room_objects)||
    !gh_registered_equipment_resource(item,&resource))return 0;
 const uint8_t *p=entry->object.view.bytes;
 const gh_actor_model *model=&entry->initialize.model.model;
 const gh_actor_motion_bindings *b=&motion->b;
 const unsigned dep=entry->request.dependency_kind;
 return entry->request.object_kind==0x202&&!entry->request.dependency_flags&&
    ((dep==0x203&&entry->initialize.model.occurrence==1&&gh_registered_equipment_owner(entry,held,0x361))||
     (dep==0x202&&entry->initialize.model.occurrence==4&&gh_registered_equipment_owner(entry,held,0x363)))&&
    gh_pickup_word(p+0x564)==dep&&!gh_pickup_word(p+0x6f0)&&!gh_pickup_word(p+0x708)&&
    gh_enemy_entry_model_has_registered_resource(model)&&b->model==model&&b->work==entry->b.work&&
    b->resource==entry->resource.bytes&&b->resource_bytes==entry->resource.file_extent&&
    !b->borrowed_resource_owner&&!b->borrowed_resource_entry&&!b->borrowed_resource_pools&&
    !b->borrowed_resource_handle&&!b->borrowed_resource_snapshot_known&&
    gh_actor_motion_bound_deflect(motion,0x3bc);
}
/* 26B1E8 branches on the parent dependency. MD4 uses the same
 * attachment and detach operations for both of its hand weapons. */
static inline int gh_em02_hand_weapon(unsigned kind)
{
  return kind == 0x362 || kind == 0x363;
}
/* 205AE4 tests the low-byte equipment flags in original priority
 * order. These are the three supported single right-hand requests.
 * Read the live +1644 byte, which can differ from the original flags.
 * Multiple simultaneous flags require additional original effects. */
static inline unsigned gh_em02_spawn_hand(const gh_enemy_entry *entry, unsigned items)
{
  if (!entry || entry->request.object_kind != 0x202 || !entry->object.view.bytes ||
      entry->object.view.size < 0x1648 || entry->object.view.bytes[0x1644] != items)
    return 0;
  const unsigned dependency = entry->request.dependency_kind;
  if (items == 1 && (dependency == 0x200 || dependency == 0x203))
    return 0x361;
  if (dependency == 0x202 && (items == 2 || items == 4))
    return items == 2 ? 0x362 : 0x363;
  return 0;
}
static inline int gh_registered_em02_attachment(const gh_enemy_entry *entry,
 const gh_enemy_weapon_init *held,unsigned expected)
{
 return gh_em02_hand_weapon(expected)&&gh_registered_equipment_owner(entry,held,expected)&&
    entry->request.object_kind==0x202&&gh_pickup_word(entry->object.view.bytes+0x564)==0x202&&
    entry->request.dependency_kind==0x202;
}
static inline int gh_registered_held_resource(const gh_enemy_weapon *f)
{
  return f && !f->loose_model && !f->loose_source_handle && !f->r804_break_stage &&
         f->object.view.size >= 0x300 && f->object.view.bytes &&
         (gh_pickup_word(f->object.view.bytes + 0x2fc) >> 16) == f->kind &&
         gh_registered_equipment_resource(f, &(gh_object_view){0});
}
static inline int gh_registered_em02_held(const gh_enemy_entry *entry, const gh_enemy_weapon_init *held)
{
  return held && held->weapon && gh_registered_em02_attachment(entry, held, held->weapon->kind) &&
         gh_registered_held_resource(held->weapon);
}
/* 2C85BC/2A8608 read the very same +6EC actor as 21FD50. A live
 * sequence lends its view only while sampling. EST instead retains
 * the external parent and its validated part link. */
static inline int gh_registered_em03_owner361(const gh_enemy_entry *entry);
static inline int gh_registered_hand_swing(const gh_actor_model *parent,
 const gh_title_player_view *view,const gh_actor_model *child,unsigned kind)
{
  if (!view || !view->bytes || view->size < 0x300 || (gh_pickup_word(view->bytes + 0x2fc) >> 16) != kind ||
      !gh_enemy_entry_model_has_registered_resource(parent) || gh_pickup_word(parent->root.bytes + 0x6ec))
    return 0;
  if (kind == 0x361) {
    if (!gh_registered_em03_owner361(parent->enemy_entry) ||
        !gh_actor_motion_matches_enemy_call(parent->enemy_entry, parent->motion_owner, 2, 1, 0))
      return 0;
  } else if (kind != 0x362 || !((parent->enemy_entry->request.dependency_kind == 0x202 &&
                                 !parent->enemy_entry->request.dependency_flags &&
                                 parent->enemy_entry->initialize.model.occurrence == 4) ||
                                (parent->motion_owner && gh_r804_side4a_pair(parent->motion_owner))))
    return 0;
  const gh_room_pools *pools = parent->pools;
  if (!pools || !pools->initialized || !pools->objects || pools->object_slots > pools->object_capacity)
    return 0;
  if (child) {
    const uint8_t *part = NULL;
    if (child->external_parent != parent || child->root.bytes != view->bytes ||
        child->work != parent->work || child->pools != pools ||
        gh_actor_model_external_parent_at(child, 0, &part) || !part)
      return 0;
  } else if (!parent->motion_owner || parent->motion_owner->b.model != parent ||
             parent->motion_owner->sequence_held_weapon != view)
    return 0;
  for (size_t i = 0; i < pools->object_slots; i++) {
    const gh_room_object_binding *binding = pools->objects + i;
    if (binding->kind != GH_ROOM_OBJECT_ENEMY_WEAPON || !binding->owner)
      continue;
    const gh_enemy_weapon *item = binding->owner;
    if (binding->object != &item->object || &item->object.view != view)
      continue;
    gh_object_view r;
    return item->kind == kind && item->handle && item->handle == binding->handle && !item->loose_model &&
           item->bindings.work == parent->work && item->bindings.pools == pools && item->resource_owner &&
           !gh_game_objects_find(item->resource_owner, item->kind, &r) && r.file_extent_known &&
           r.bytes == item->resource.bytes && r.size == item->resource.size && r.file_extent <= r.size &&
           !gh_game_objects_validate_source(item->resource_owner, &item->resource.source, r.bytes,
                                            r.file_extent);
  }
 return 0;
}
static inline int gh_registered_em02_swing362(const gh_actor_model *parent,
                                              const gh_title_player_view *view, const gh_actor_model *child)
{
  return gh_registered_hand_swing(parent, view, child, 0x362);
}
/* 26B228 only ends the +6EC attachment. The same published EMS factory
 * still supplies the independent 1C9860 receiver after the drop. */
static inline int gh_registered_em02_loose(const gh_enemy_entry *entry,const gh_enemy_weapon_init *loose)
{
 return entry&&loose&&loose->weapon&&gh_em02_hand_weapon(loose->weapon->kind)&&loose->attach_stage==5&&
    loose->weapon->loose_model==&loose->model&&loose->weapon->loose_source_handle==entry->handle&&
    !loose->weapon->r804_break_stage&&loose->weapon->loose_source_dependency==0x202&&
    !loose->parent&&!loose->parent_model&&!loose->model.external_parent&&!loose->model.external_owner&&
    loose->model.ready&&loose->model.root.bytes==loose->weapon->object.view.bytes&&
    loose->weapon->bindings.pools==entry->b.pools&&loose->weapon->bindings.work==entry->b.work&&
    entry->request.object_kind==0x202&&entry->request.dependency_kind==0x202&&
    entry->object.view.bytes&&entry->object.view.size>=0x6f0&&
    gh_pickup_word(entry->object.view.bytes+0x564)==0x202&&!gh_pickup_word(entry->object.view.bytes+0x6ec);
}
static inline int gh_registered_em02_loose363(const gh_enemy_entry *entry,
                                              const gh_enemy_weapon_init *loose)
{
  return gh_registered_em02_loose(entry, loose) && loose->weapon->kind == 0x363;
}
/* Native source certificate for the original279 detached362 fade. */
static inline const gh_enemy_weapon *gh_r804_broken362_factory(const gh_actor_model *m)
{
  if (!m || m->native_identity != m || !m->ready || !m->parts_ready || !m->work || m->work->room != 0x804 ||
      !m->root.bytes || m->root.size != GH_ENEMY_WEAPON_363_BYTES || m->external_owner ||
      m->external_parent || gh_pickup_word(m->root.bytes + 0x214) != 0x42aa98 ||
      (gh_pickup_word(m->root.bytes + 0x2fc) >> 16) != 0x362 || !m->pools)
    return NULL;
  const gh_room_pools *p = m->pools;
  if (!p->initialized || !p->objects || p->object_slots > p->object_capacity)
    return NULL;
  for (size_t i = 0; i < p->object_slots; i++) {
    const gh_room_object_binding *b = p->objects + i;
    if (b->kind != GH_ROOM_OBJECT_ENEMY_WEAPON || !b->owner)
      continue;
    const gh_enemy_weapon *f = b->owner;
    if (b->object != &f->object || f->object.view.bytes != m->root.bytes)
      continue;
    gh_object_view r;
    return f->kind == 0x362 && f->handle == b->handle && f->r804_break_stage >= 3 &&
                   f->r804_break_stage <= 5 && f->loose_source_handle && f->loose_model == m &&
                   f->bindings.work == m->work && f->bindings.pools == p &&
                   gh_registered_equipment_resource(f, &r)
               ? f
               : NULL;
  }
  return NULL;
}
static inline int gh_r804_broken362_model(const gh_actor_model *m)
{
  return gh_r804_broken362_factory(m) != NULL;
}
/* Resolve a retained EMS registration before touching its borrowed model.
 * 1C9D24 samples the landing pose only once. Pending clients recheck
 * registration and generation, as the live actor may have reached phase2. */
static inline int gh_ems_weapon_live(const gh_room_pools *pools,const gh_enemy_weapon *item,
 uint32_t handle,const gh_actor_model *model,unsigned kind,int follow_pickup)
{
 void *object=NULL;
 if(!pools||!item||!handle||!model||
    gh_room_object_lookup(pools,handle,GH_ROOM_OBJECT_ENEMY_WEAPON,item,&object)||
    object!=&item->object||item->handle!=handle||item->kind!=kind||(kind!=0x363&&kind!=0x361&&
      !(kind==0x362&&((!item->r804_break_stage&&item->loose_source_dependency==0x202&&
                        item->loose_source_handle&&item->loose_model==model)||
                       gh_r804_broken362_factory(model)==item))&&
      !(kind==0x368&&gh_r200_dropped368_factory(item,model))&&
      !(kind==0x3b7&&gh_r204_dropped3b7_factory(item,model)))||
    item->bindings.pools!=pools||!item->resource_owner||
    (item->resource_owner!=item->bindings.global_objects&&item->resource_owner!=item->bindings.room_objects))return 0;
 /* Existing positional sound and EST clients keep the same object
  * through 26AB20. A new landing or retirement still needs a loose OM. */
 if(item->loose_model!=model||(!item->loose_source_handle&&kind==0x361)){
    if(!follow_pickup||kind!=0x361||item->loose_source_handle||item->loose_model||
       !item->bindings.work||item->bindings.work->room!=0x101||
       !model->external_owner||!model->external_parent||
       (model->external_parent_index!=10&&model->external_parent_index!=16))return 0;
    const gh_actor_model *parent=model->external_parent;
    if(parent->work!=item->bindings.work||parent->pools!=pools||
       !gh_enemy_entry_model_has_registered_resource(parent)||!parent->enemy_entry||
       parent->enemy_entry->request.dependency_kind!=0x200||parent->enemy_entry->request.dependency_flags||
       parent->enemy_entry->initialize.model.occurrence)return 0;
 }
 const gh_object_view *r=&item->resource;
 return model->native_identity==model&&model->bound&&model->ready&&model->parts_ready&&
    model->work==item->bindings.work&&model->pools==pools&&model->root.bytes==item->object.view.bytes&&
    model->root.bytes&&model->root.size==GH_ENEMY_WEAPON_363_BYTES&&
    model->root.original_vtable214==0x42aa98&&gh_pickup_word(model->root.bytes+0x214)==0x42aa98&&
    (gh_pickup_word(model->root.bytes+0x2fc)>>16)==kind&&r->kind==kind&&r->source.kind==r->kind&&
    r->bytes&&r->file_extent_known&&r->file_extent&&r->file_extent<=r->size&&
    !gh_game_objects_validate_source(item->resource_owner,&r->source,r->bytes,r->file_extent);
}
static inline int gh_ems_dropped_live(const gh_room_pools *pools,const gh_enemy_weapon *item,
 uint32_t handle,const gh_actor_model *model,unsigned kind)
{
 return gh_ems_weapon_live(pools,item,handle,model,kind,0);
}
static inline int gh_ems363_live(const gh_room_pools *pools,const gh_enemy_weapon *item,
 uint32_t handle,const gh_actor_model *model)
{
 return gh_ems_dropped_live(pools,item,handle,model,0x363);
}
static inline int gh_registered_em03_owner361(const gh_enemy_entry *entry)
{
 return entry&&entry->request.dependency_kind==0x203&&!entry->request.dependency_flags&&
    entry->initialize.model.occurrence==1&&gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model)&&
    gh_enemy_entry_model_has_registered_resource(&entry->initialize.model.model)&&
    gh_pickup_word(entry->object.view.bytes+0x564)==0x203&&!gh_pickup_word(entry->object.view.bytes+0x6ec);
}
/* +600 and +6EC are both clear. Link the released model back to its exact
 * generation of the original EMS rather than any loose OM in the room. */
static inline int gh_em03_release_matches361(const gh_enemy_entry *entry,const gh_enemy_weapon *item,
 uint32_t handle,const gh_actor_model *model)
{
 return item&&model&&item->loose_source_handle==entry->handle&&item->bindings.work==entry->b.work&&
    gh_ems_dropped_live(entry->b.pools,item,handle,model,0x361)&&
    !model->external_parent&&!model->external_owner&&!gh_pickup_word(model->root.bytes+0x600);
}
/* Motion bindings carry the registered parent model but not its timers. */
static inline int gh_registered_em03_released361(const gh_enemy_entry *entry)
{
 if(!gh_registered_em03_owner361(entry))return 0;
 const gh_room_pools *pools=entry->b.pools;
 if(!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return 0;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *b=pools->objects+i;
  if(b->kind!=GH_ROOM_OBJECT_ENEMY_WEAPON||!b->owner||!b->object)continue;
  const gh_enemy_weapon *item=b->owner;
  if(gh_em03_release_matches361(entry,item,b->handle,item->loose_model))return 1;
 }
 return 0;
}
static inline int gh_registered_em03_loose361(const gh_enemy_entry *entry,const gh_enemy_weapon_init *loose)
{
 return gh_registered_em03_owner361(entry)&&loose&&loose->weapon&&loose->attach_stage==5&&
    !loose->parent&&!loose->parent_model&&
    gh_em03_release_matches361(entry,loose->weapon,loose->weapon->handle,&loose->model);
}
static inline const gh_enemy_weapon *gh_ems_dropped_owner(const gh_actor_model *model,
 const gh_title_player_view *actor,unsigned kind)
{
 if(!model||!actor||!model->pools||model->external_parent||model->external_owner||
    model->external_parent_bytes||model->external_parent_handle||model->external_child_handle)return NULL;
 const gh_room_pools *pools=model->pools;
 if(!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return NULL;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *b=pools->objects+i;
  if(b->kind!=GH_ROOM_OBJECT_ENEMY_WEAPON||!b->owner||!b->object)continue;
  const gh_enemy_weapon *item=b->owner;
  if(item->loose_model!=model||(actor!=&item->object.view&&actor!=&model->root)||
     !gh_ems_dropped_live(pools,item,b->handle,model,kind))continue;
  return !gh_pickup_word(model->root.bytes+0x600)?item:NULL;
 }
 return NULL;
}
static inline const gh_enemy_weapon *gh_ems_landing_owner(const gh_actor_model *model,
 const gh_title_player_view *actor,unsigned kind)
{
 const gh_enemy_weapon *item=gh_ems_dropped_owner(model,actor,kind);
 if(!item)return NULL;
 const uint8_t *p=model->root.bytes;
 return gh_pickup_word(p+0x2f4)==0x10000&&!gh_pickup_word(p+0x630)&&p[0x531]==2?item:NULL;
}
static inline const gh_enemy_weapon *gh_ems363_landing_owner(const gh_actor_model *model,
 const gh_title_player_view *actor)
{
 return gh_ems_landing_owner(model,actor,0x363);
}
/* The already registered runtime OM remains its own factory/model owner.
 * Resolve the real child through the common room registry, never entry casts. */
static inline const gh_om_object *gh_registered_room363_child(const gh_actor_model *parent,
 const gh_title_player_view *requested)
{
 if(!parent||!parent->root.bytes||parent->root.size<=0x17c3||
    !parent->pools||!parent->pools->initialized||!parent->pools->objects||
    parent->pools->object_slots>parent->pools->object_capacity)return NULL;
 const gh_room_pools *pools=parent->pools;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->object||!binding->owner)continue;
  const gh_om_factory *factory=binding->owner;const gh_om_object *o=binding->object;
  if(!factory->bound||factory->bindings.pools!=pools||factory->bindings.work!=parent->work||
     !o->registered||o->handle!=binding->handle||!o->runtime_created||o->runtime_kind!=0x363||o->source.bytes||
     !o->initialization||(requested&&requested!=&o->view)||!o->view.bytes||o->view.size<0x665)continue;
  gh_actor_model *model=NULL;const uint8_t *hand=NULL;
  if(gh_om_factory_model_at(factory,o->handle,&model)||model!=&o->initialization->model||
     model->external_parent!=parent||model->external_owner!=o||
     model->external_parent_index!=(parent->root.bytes[0x17c3]?10u:16u)||
     gh_actor_model_external_parent_at(model,0,&hand)||!hand||
     gh_pickup_word(o->view.bytes+0x214)!=0x42aa98||
     (gh_pickup_word(o->view.bytes+0x2fc)>>16)!=0x363||
     !o->resource_manager||o->resource.source.owner!=o->resource_manager||
     !o->resource.file_extent_known||!o->resource.bytes||o->resource.file_extent>o->resource.size||
     gh_game_objects_validate_source(o->resource_manager,&o->resource.source,o->resource.bytes,o->resource.file_extent))continue;
  return o;
 }
 return NULL;
}
static inline const gh_om_object *gh_registered_em27_room363_mode(const gh_actor_model *parent,
                                                                  const gh_title_player_view *requested,
                                                                  unsigned mode)
{
  return parent && parent->work && parent->work->room == 0x102 &&
                 gh_registered_exchanged_owner_mode(parent->enemy_entry, parent->motion_owner, mode)
             ? gh_registered_room363_child(parent, requested)
             : NULL;
}
/* Original and exchanged MD0 pickups have different owner identities.
 * Both use the registered scene object, its actual hand and its live generation. */
static inline const gh_om_object *gh_registered_room363_hand(const gh_actor_model *parent,
                                                                   const gh_title_player_view *requested)
{
  if (!parent || !parent->enemy_entry || !parent->work || !parent->root.bytes ||
      parent->root.size < 0x1896 || parent->root.bytes[0x17c3] > 1 || !parent->motion_owner)
    return NULL;
  const gh_enemy_entry *entry = parent->enemy_entry;
  const uint8_t *p = parent->root.bytes;
  if (gh_pickup_word(p + 0x6ec) || entry->object.view.bytes != p ||
      parent != &entry->initialize.model.model || entry->b.work != parent->work ||
      entry->request.object_kind != 0x202 || entry->request.dependency_kind != 0x200 || parent->motion_owner->b.model!=parent ||
      parent->motion_owner->b.resource!=entry->resource.bytes ||
      parent->motion_owner->b.resource_bytes!=entry->resource.file_extent)
    return NULL;
  if (entry->request.dependency_flags)
    return gh_registered_exchanged_owner_mode(entry, parent->motion_owner, 8)
        ? gh_registered_room363_child(parent, requested) : NULL;
  if (gh_pickup_word(p + 0x564) != 0x200 || entry->initialize.model.occurrence ||
      p[0x1650] != entry->request.appearance || gh_pickup_word(p + 0x1644) != entry->request.flags ||
      !gh_enemy_entry_model_has_registered_resource(parent))
    return NULL;
  return gh_registered_room363_child(parent, requested);
}
static inline const gh_om_object *gh_registered_room363_give_owner(const gh_actor_model *parent,
                                                                   const gh_title_player_view *requested)
{
  return parent && gh_actor_motion_matches_enemy_call(parent->enemy_entry, parent->motion_owner, 2, 1, 0)
             ? gh_registered_room363_hand(parent, requested)
             : NULL;
}
static inline const gh_om_object *gh_registered_em27_room363(const gh_actor_model *parent,
 const gh_title_player_view *requested)
{
 return gh_registered_em27_room363_mode(parent,requested,8);
}
/* 20DA18 can select the same 2558E4 clip immediately after
 * 26B1E8. The actor and its local bank survive the detached OM.
 * A child which still names this parent must pass the held check. */
static inline int gh_registered_em27_room_air(const gh_actor_model *parent)
{
 if(gh_registered_em27_room363(parent,NULL))return 1;
 if(!parent||!parent->work||parent->work->room!=0x102||
    !gh_registered_exchanged_pickup_owner(parent->enemy_entry,parent->motion_owner)||
    !gh_enemy_entry_has_exchange_item(parent->enemy_entry))return 0;
 const gh_room_pools *pools=parent->pools;
 if(!pools||!pools->initialized||!pools->objects||pools->object_slots>pools->object_capacity)return 0;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->object)continue;
  const gh_om_object *o=binding->object;
  if(o->runtime_kind==0x363&&o->initialization&&o->initialization->model.external_parent==parent)return 0;
 }
 return 1;
}
/* 26E588 sets the return-home destination and mode6. The previously
 * acquired room object stays attached while the actor turns or walks. */
static inline const gh_om_object *gh_registered_em27_home363(const gh_actor_model *parent,
 const gh_title_player_view *requested)
{
 if(!parent||!parent->root.bytes||parent->root.size<0x17c4||
    gh_pickup_word(parent->root.bytes+0x6ec))return NULL;
 return gh_registered_em27_room363_mode(parent,requested,6);
}
static inline int gh_om363_issued_motion(const gh_actor_model *model)
{
 if(!model||!model->motion_owner||!model->root.bytes||model->root.size<=0x17c3||
    !model->motion_owner->b.resource)return 0;
 const gh_actor_motion *m=model->motion_owner;const gh_actor_motion_invocation *c=&m->original_call;
 if(!m->bound||!m->complete||!m->sequence_valid||m->motion.bytes!=m->b.resource||
    m->motion.size!=m->b.resource_bytes||!c->complete||c->model!=model||c->work!=model->work||
    c->resource!=m->b.resource||c->resource_bytes!=m->b.resource_bytes||c->motion_offset!=m->motion.offset||
    c->candidate_offset!=m->sequence_offset||c->start_frame_bits||m->start_frame_bits||c->release_previous!=1||
    c->blend_frames!=m->blend_frames||c->flags!=m->flags||m->flags!=(model->root.bytes[0x17c3]?2u:0u))return 0;
 return 1;
}

/* 221DD0..221E94 and 23387C. The two columns address the same
 * three impact sounds. A cue identifies a sound, never its sender. */
static inline unsigned gh_armed_impact_kind(unsigned cue)
{
  if (cue >= 0x140 && cue <= 0x142)
    return 0x361 + (cue - 0x140);
  return cue == 0x111 ? 0x361 : cue == 0x112 ? 0x362 : cue == 0x11d ? 0x363 : 0;
}

/* 23387C writes identical Give rows on both sides. The weapon
 * chooses the cue. The movement row chooses 3B/60 or 3A/40. */
static inline int gh_armed_sweep_give_matches(const gh_actor_model *model,unsigned kind,unsigned cue)
{
 if((kind!=0x3a&&kind!=0x3b)||cue<0x140||!gh_armed_impact_kind(cue)||!gh_om363_issued_motion(model)||model->root.size<0x1896)return 0;
 const gh_actor_motion *m=model->motion_owner;
 const uint8_t *p=model->root.bytes;
 const unsigned offset=kind==0x3b?0x474:0x4a4;
 if(gh_pickup_word(p+0x2f4)!=0x14700||gh_pickup_word(p+0x6ec)||m->blend_frames!=3||
    m->b.resource_bytes<offset+8||m->motion.offset!=gh_pickup_word(m->b.resource+offset)||
    m->sequence_offset!=gh_pickup_word(m->b.resource+offset+4))return 0;
 for(unsigned i=0;i<2;i++){
    const uint8_t *row=p+0x1870+0x14*i;
    if(gh_pickup_word(row)!=0x12||gh_pickup_word(row+4)!=(kind==0x3b?60u:40u)||
       gh_pickup_word(row+8)!=kind||gh_pickup_word(row+12)||
       (row[16]|((unsigned)row[17]<<8))!=cue)return 0;
 }
 return 1;
}

static inline int gh_om363_sweep_give_matches(const gh_actor_model *model, unsigned kind)
{
  return gh_armed_sweep_give_matches(model, kind, 0x142);
}
static inline int gh_om363_combo_motion_matches(const gh_actor_model *model)
{
 if(!gh_om363_issued_motion(model))return 0;
 const gh_actor_motion *m=model->motion_owner;
 const uint8_t *r=m->b.resource;
 return m->b.resource_bytes>=0x4e8&&
  ((m->blend_frames==5&&m->motion.offset==gh_pickup_word(r+0x4c0)&&
    (m->sequence_offset==gh_pickup_word(r+0x4c4)||m->sequence_offset==gh_pickup_word(r+0x4c8)))||
   (m->blend_frames==2&&((m->motion.offset==gh_pickup_word(r+0x4cc)&&m->sequence_offset==gh_pickup_word(r+0x4d0))||
                         (m->motion.offset==gh_pickup_word(r+0x4e0)&&m->sequence_offset==gh_pickup_word(r+0x4e4)))));
}
static inline int gh_registered_em27_room363_attack_motion(const gh_actor_model *model)
{
 return gh_registered_em27_room363(model,NULL)&&gh_om363_combo_motion_matches(model);
}
/* 221E94 (361), 221DD0 (362) and 221E10 (363) each publish two rows. The player consumes the power retained by
 * 260B30, after the original attack and work multipliers have been applied. */
static inline int gh_armed_combo_give_matches(const gh_actor_model *model,unsigned kind,unsigned cue)
{
 if((kind!=0x3a&&kind!=0x3b)||(!gh_armed_impact_kind(cue)||cue>=0x140)||!gh_om363_issued_motion(model))return 0;
 const uint8_t *p=model->root.bytes;
 const gh_actor_motion *m=model->motion_owner;
 if(model->root.size<0x1896||gh_pickup_word(p+0x6ec)||p[0x2f7]||
    p[0x2f4]||p[0x2f5]!=0x16||m->blend_frames!=2)return 0;
 const int second=kind==0x3b;
 const uint8_t *row=p+(second?0x1884:0x1870);
 const unsigned offset=second?0x4e0:0x4cc;
 /* 222814 selects the alternate sequence for the second 362 swing. */
 const unsigned seq=offset+(second&&cue==0x112?8:4);
 return m->b.resource_bytes>=0x4e8&&m->b.resource_bytes>=seq+4&&p[0x2f6]==(second?7:5)&&gh_pickup_word(row)==(second?0x12u:0x13u)&&
  gh_pickup_word(row+4)==(second?40u:20u)&&gh_pickup_word(row+8)==kind&&
  !gh_pickup_word(row+12)&&((unsigned)row[16]|((unsigned)row[17]<<8))==cue&&
  m->motion.offset==gh_pickup_word(m->b.resource+offset)&&
  m->sequence_offset==gh_pickup_word(m->b.resource+seq);
}
static inline int gh_registered_em27_room363_give(const gh_actor_model *model,unsigned kind)
{
 return gh_registered_em27_room363(model,NULL)&&gh_armed_combo_give_matches(model,kind,0x11d);
}
#endif

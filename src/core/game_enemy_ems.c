#include "game_camera.h"
#include "game_enemy_r402_short_grab.h"
#include "game_actor_motion_arena_boss.h"
#include "game_actor_motion_r806_counter70.h"
#include "game_enemy_ems.h"
#include "game_actor_motion_r200_grab.h"
#include "game_actor_motion_r200_em00_grab.h"
#include "game_actor_motion_r506_grab.h"
#include "game_enemy_r400_dead_retire.h"
#include "registered_em27_room363.h"
#include "game_enemy_2ad.h"
#include "game_enemy_3031.h"
#include "game_effect_create.h"
#include "game_actor_external_parent.h"
#include "game_enemy_retire.h"
#include "game_om300_retire.h"
#include "game_om382.h"
#include "game_enemy_row2.h"
#include "game_enemy_late_boss.h"
#include "game_actor_motion_r801_wait.h"
#include "game_actor_motion_r702_native.h"
#include "game_enemy_r801_ac_summon.h"
#include "game_player_root_delta.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#ifdef GH_NATIVE_STARTUP_QA
#include <stdio.h>
#endif

enum { EMS_ROWS=64, EMS_ROW_BYTES=24, EMS_ROWS_OFFSET=12 };
typedef struct {
    gh_enemy_entry entry;
    gh_enemy2a2_virtual_init init;
    gh_enemy2a2_node_names ema5_names;
} ems_2a2;

typedef struct {
    gh_enemy_entry entry;
    gh_enemy2ad_init init;
    gh_enemy2ad_init_tail tail;
    gh_enemy2ad_move move;
    gh_actor_motion_call original_release;
    uint8_t bank_released;
} ems_2ad;

typedef struct {
    gh_enemy_actor *enemy202;
    gh_enemy202_move move202;
    gh_enemy_other_move other_move;
    gh_enemy_timers retiring_weapon;
    uint16_t mixed_shield_retire_room; /* Captured parent proof: mixed366 or R501 deck368. */
    ems_2a2 *enemy2a2;
    ems_2ad *enemy2ad;
    gh_enemy3031 *enemy3031;
    gh_game_title_player *actor;
    uint32_t handle;
    const void *registry_owner;
    uint8_t entered;
    /* One-based source row, independent of the registry slot. Zero
     * denotes an inline constructor, clone or other non-RoomSave actor. */
    uint8_t placement;
} ems_entry;

typedef struct ems_devil {
    struct ems_devil *next;
    uint32_t parent_handle;
    gh_enemy_devil_entry factory;
    gh_enemy_devil_initialize initialize;
    gh_enemy_devil_pose pose;
    gh_enemy_devil_finish finish;
    gh_actor_motion_call rise_clip;
    gh_enemy202_move move;
    uint8_t rise_stage;
    const gh_enemy_request *request_identity;
    uint8_t live,original_null;
} ems_devil;

typedef struct ems_retired_2ad {
    ems_entry entry; /* pointer companions only; the allocated wrapper never moves */
    gh_enemy_full_retirement retirement;
    const gh_enemy_deferred_2ad *identity;
    uint64_t serial;
    struct ems_retired_2ad *next;
} ems_retired_2ad;

struct gh_enemy_ems {
    gh_em_resource_prefix *prefix;
    const gh_room_state *room;
    const gh_enemy_ems_bindings *bindings;
    const uint8_t *page;
    ems_entry entries[EMS_ROWS];
    ems_devil *devils;
    ems_retired_2ad *retired_2ad;
    uint64_t retired_serial;
    struct {
        const gh_title_player_view *player;
        const void *registry_owner; /* compared before free, then cleared */
        const uint8_t *page;
        uint32_t handle;
        unsigned row;
        uint8_t stamp,appearance,retired;
        gh_object_view resource;
    } escape_source;
    struct {
        const gh_title_player_view *player;
        uint32_t handle;
        gh_object_view resource;
    } escape_motion;
    uint8_t running, closing;
};

const gh_actor_model *gh_enemy_ems_r200_take_model(const gh_enemy_ems *owner,const gh_title_player_view *view)
{
 if(!owner||!view)return NULL;
 for(unsigned i=0;i<EMS_ROWS;++i){
  const ems_entry *row=&owner->entries[i];
  if(!row->enemy202||row->actor!=&row->enemy202->entry.object||
     view!=&row->actor->view)continue;
  const gh_actor_model *model=&row->enemy202->entry.initialize.model.model;
  if(model->enemy_entry!=&row->enemy202->entry||!gh_enemy_entry_model_is_r200(model)||
     !gh_enemy_entry_model_has_registered_resource(model))return NULL;
  return model;
 }
 return NULL;
}

static uint32_t object_word(const uint8_t *);
/* Authenticate the actual published ledger source, without container casts.
 * Live AI parameters may already differ from the Give committed to Take. */
static const ems_entry *entered_take_slot(
    const gh_enemy_ems *owner, const gh_title_player_view *view, unsigned kind)
{
    if (!owner || !view) return NULL;
    for (unsigned i = 0; i < EMS_ROWS; ++i) {
        const ems_entry *row = &owner->entries[i];
        const gh_enemy_actor *enemy = row->enemy202;
        if (!enemy || row->actor != &enemy->entry.object ||
            view != &row->actor->view) continue;
        const gh_actor_model *model = &enemy->entry.initialize.model.model;
        const uint8_t *p = view->bytes;
        if (!row->entered || enemy->stage != 13 ||
            !gh_enemy_entry_model_is_registered(model) ||
            model->enemy_entry != &enemy->entry ||
            enemy->entry.request.object_kind != kind ||
            object_word(p+0x6ec)) return NULL;
        return row;
    }
    return NULL;
}

static const gh_enemy_actor *entered_take_actor(const gh_enemy_ems *owner, const gh_title_player_view *view,
                                                unsigned kind)
{
  const ems_entry *slot = entered_take_slot(owner, view, kind);
  return slot ? slot->enemy202 : NULL;
}

static const gh_enemy_actor *registered_take_actor(
    const gh_enemy_ems *owner,const gh_title_player_view *view,unsigned kind)
{
    const gh_enemy_actor *enemy=entered_take_actor(owner,view,kind);
    return enemy&&!enemy->timers.room_weapon_handle&&!enemy->timers.room_weapon_stage?enemy:NULL;
}

/* Shared cEm00 Take lifetime contract. The ledger owns the published Give;
 * later AI rows and attack parameter stores do not re-author that packet. */
const gh_actor_model *gh_enemy_ems_cem00_take_model(const gh_enemy_ems *owner,const gh_title_player_view *view)
{
 if(!view||!view->bytes||view->size<0x1898)return NULL;
 const gh_enemy_actor *enemy=registered_take_actor(owner,view,
    (unsigned)view->bytes[0x2fe]|(unsigned)view->bytes[0x2ff]<<8);
 if(!enemy)return NULL;
 const gh_enemy_entry *e=&enemy->entry;const gh_actor_model *m=&e->initialize.model.model;
 return e->b.work&&(gh_enemy_is_cem00_placement(&e->request,e->b.work->room)||
    gh_enemy_entry_model_is_em1f_clone(m)||gh_enemy203_is_r202_entry(&e->request,e->b.work->room))&&
    gh_enemy_entry_model_has_registered_resource(m)&&m->motion_owner==&enemy->motion.motion?m:NULL;
}

static const gh_enemy_actor *registered_unarmed_take_actor(
    const gh_enemy_ems *owner, const gh_title_player_view *view, unsigned kind)
{
    const gh_enemy_actor *enemy=registered_take_actor(owner,view,kind);
    return enemy&&!enemy->timers.held?enemy:NULL;
}

/* 23D860 -> 23DA28 selects the default deflection independently of +6EC.
 * The entered MD1 or MD4 can retain its attachment when 23DB24 publishes Give49. */
const gh_actor_model *gh_enemy_ems_r806_deflect_model(const gh_enemy_ems *owner,
                                                      const gh_title_player_view *view)
{
  const gh_enemy_actor *enemy = registered_unarmed_take_actor(owner, view, 0x256);
  if (!enemy)
    return NULL;
  const gh_actor_model *m = &enemy->entry.initialize.model.model;
  return m->motion_owner == &enemy->motion.motion && gh_em56_deflect_clip(&enemy->motion.motion) ? m : NULL;
}
const gh_actor_model *gh_enemy_ems_equipped_deflect_model(
    const gh_enemy_ems *owner,const gh_title_player_view *view)
{
    const gh_enemy_actor *enemy=entered_take_actor(owner,view,0x202);
    if(!enemy)return NULL;
    if(enemy->timers.room_weapon_handle||enemy->timers.room_weapon_stage){
        /* 23DB24 publishes Give49 from the actor. Its 26AB20 pickup
         * remains attached through the 3BC deflection. */
        const gh_actor_model *model=&enemy->entry.initialize.model.model;
        const gh_om_object *child=gh_enemy_timers_room_weapon(&enemy->timers);
        return !enemy->timers.held&&child&&model->motion_owner==&enemy->motion.motion&&
            gh_registered_em27_room363(model,&child->view)==child&&
            gh_actor_motion_bound_deflect(&enemy->motion.motion,0x3bc)?model:NULL;
    }
    const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&enemy->timers);
    return enemy->entry.initialize.model.model.motion_owner==&enemy->motion.motion&&
        gh_registered_equipped_deflect(&enemy->entry,&enemy->motion.motion,held)?
        &enemy->entry.initialize.model.model:NULL;
}

static const gh_actor_model *registered_unarmed_take_model(
    const gh_enemy_ems *owner, const gh_title_player_view *view, unsigned kind)
{
    const gh_enemy_actor *enemy=registered_unarmed_take_actor(owner,view,kind);
    return enemy?&enemy->entry.initialize.model.model:NULL;
}

const gh_actor_model *gh_enemy_ems_r103_default_deflect_model(
    const gh_enemy_ems *owner, const gh_title_player_view *view)
{
    const gh_enemy_actor *enemy=registered_unarmed_take_actor(owner,view,0x204);
    if(!enemy||object_word(view->bytes+0x6f0)||object_word(view->bytes+0x708))return NULL;
    const gh_actor_model *model=&enemy->entry.initialize.model.model;
    const gh_actor_motion *motion=&enemy->motion.motion;
    return motion->b.model==model&&model->motion_owner==motion&&
        gh_actor_motion_arena_default_deflect(&motion->b)&&
        gh_actor_motion_bound_deflect(motion,0x3bc)?model:NULL;
}

static int actor_registered(const gh_enemy_ems *,const ems_entry *);

/* 109B18 resolves the live hand after the first cue. This can be a
 * scene object or an EMS weapon. A released object is no longer held. */
int gh_enemy_ems_take_uses_blade(const gh_enemy_ems *owner, const gh_title_player_view *view,
                                 const gh_boot_work *work)
{
  if (!work || !view || !view->bytes || view->size < 0x710 || object_word(view->bytes + 0x4ac) != 0x42c7f0)
    return 0;
  const gh_enemy_actor *enemy = entered_take_actor(owner, view, object_word(view->bytes + 0x2fc) >> 16);
  if (!enemy || enemy->entry.b.work != work)
    return 0;
  const gh_actor_model *parent = &enemy->entry.initialize.model.model;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&enemy->timers);
  const gh_om_object *room = gh_enemy_timers_room_weapon(&enemy->timers);
  if (held && !room && held->weapon) {
    const unsigned kind = held->weapon->kind;
    return (kind == 0x363 || kind == 0x3b7) && gh_registered_equipment_owner(&enemy->entry, held, kind) &&
           gh_registered_equipment_resource(held->weapon, &(gh_object_view){0});
  }
  return !held && room && room->runtime_kind == 0x363 &&
         room->initialization->model.external_parent == parent && room->initialization->model.work == work;
}

/* Verify the weapon once for both 21FD50 and 233738. The same cue
 * can refer to an EMS attachment or a picked-up scene object. A stale
 * slot must never fall back to the other weapon provider. */
const gh_actor_model *gh_enemy_ems_weapon_take_model(const gh_enemy_ems *owner, const gh_title_player_view *view,
                                                      unsigned kind, unsigned cue)
{
  if (!gh_armed_impact_kind(cue) || !view || !view->bytes || view->size < 0x1896)
    return NULL;
  const ems_entry *slot = entered_take_slot(owner, view, 0x202);
  if (!slot || !owner->bindings || !actor_registered(owner, slot))
    return NULL;
  return gh_enemy_armed_give_model(slot->enemy202, kind, cue);
}

const gh_actor_model *gh_enemy_armed_give_model(const gh_enemy_actor *enemy, unsigned kind, unsigned cue)
{
  const unsigned weapon = gh_armed_impact_kind(cue);
  if (!weapon || !enemy)
    return NULL;
  const int sweep = cue >= 0x140;
  const gh_title_player_view *view = &enemy->entry.object.view;
  if (!view->bytes || view->size < 0x1896 || view->bytes[0x17c3] > 1)
    return NULL;
  const gh_enemy_entry *entry = &enemy->entry;
  const gh_actor_model *model = &entry->initialize.model.model;
  const gh_enemy_timers *t = &enemy->timers;
  if (model->root.bytes != view->bytes || model->motion_owner != &enemy->motion.motion ||
      !gh_enemy_entry_model_has_registered_resource(model) || t->loose || t->room_weapon_drop_stage ||
      !gh_actor_motion_matches_enemy_call(entry, &enemy->motion.motion, 2, 1, 0))
    return NULL;
  if (!t->held) {
    if (weapon != 0x363 ||
        view->original_kind4ac != 0x42c7f0 || object_word(view->bytes + 0x4ac) != 0x42c7f0)
      return NULL;
    const gh_om_object *child = gh_enemy_timers_room_weapon(t);
    if (!child || gh_registered_room363_give_owner(model, &child->view) != child)
      return NULL;
  } else {
    if (t->room_weapon_handle || t->room_weapon_stage || t->room_weapon_factory)
      return NULL;
    const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(t);
    if (!held || !gh_registered_equipment_resource(held->weapon, &(gh_object_view){0}))
      return NULL;
    if (weapon == 0x361) {
      if (!gh_registered_em03_owner361(entry) || !gh_registered_equipment_owner(entry, held, weapon) ||
          (!sweep && (entry->initialize.model.occurrence != 1 || entry->request.dependency_flags ||
                      object_word(view->bytes + 0x6f0) || object_word(view->bytes + 0x708))))
        return NULL;
    } else if (!gh_registered_em02_attachment(entry, held, weapon))
      return NULL;
  }
  return (sweep ? gh_armed_sweep_give_matches(model, kind, cue)
                : gh_armed_combo_give_matches(model, kind, cue))
             ? model
             : NULL;
}

const gh_actor_model *gh_enemy_ems_armed_combo_take_model(const gh_enemy_ems *owner,
    const gh_title_player_view *view,unsigned kind,unsigned cue)
{
  return cue < 0x140 ? gh_enemy_ems_weapon_take_model(owner, view, kind, cue) : NULL;
}

const gh_actor_model *gh_enemy_ems_unarmed_take_model(
    const gh_enemy_ems *owner, const gh_title_player_view *view)
{
    return registered_unarmed_take_model(owner, view, 0x202);
}

const gh_actor_model *gh_enemy_ems_r103_em00_take_model(
    const gh_enemy_ems *owner, const gh_title_player_view *view)
{
    const gh_actor_model *model=registered_unarmed_take_model(owner,view,0x204);
    if(!model)return NULL;
    const gh_enemy_entry *entry=model->enemy_entry;
    if(entry->request.dependency_flags)return gh_enemy_entry_model_is_r103_balcony(model)?model:NULL;
    return entry->request.dependency_kind==0x200 &&
        (entry->request.entry_number==2 || entry->request.entry_number==3) &&
        gh_enemy204_is_r103_entry(&entry->request,model->work->room) ? model : NULL;
}

const gh_actor_model *gh_enemy_ems_r103_em0a_take_model(
    const gh_enemy_ems *owner, const gh_title_player_view *view)
{
    const gh_actor_model *model=registered_unarmed_take_model(owner,view,0x204);
    /* Same factory, registered MD2 script and resource generation as the
     * charge effect. This owner check does not inspect the current action. */
    return model&&gh_effect_registered_em0a_charge_owner(model,view)?model:NULL;
}

const gh_actor_model *gh_enemy_ems_unarmed_em00_take_model(
    const gh_enemy_ems *owner,const gh_title_player_view *view)
{
  /*234DE0 native200 retains its actual EMS object201 publication. */
  const gh_enemy_actor *r200 = registered_unarmed_take_actor(owner, view, 0x201);
  if (r200 && gh_r200_em00_short_grab_resource(&r200->motion.motion.b))
    return &r200->entry.initialize.model.model;
  /*439E48/43A068 use the original default short grab for EM1E/224.
  * Keep the real EMS publication and acquired MD3 resource through520. */
  const gh_enemy_actor *em24 = registered_unarmed_take_actor(owner, view, 0x21e);
  if (em24 && gh_r702_em24_binding(&em24->motion.motion.b) &&
      em24->motion.motion.b.model == &em24->entry.initialize.model.model &&
      em24->entry.initialize.model.model.motion_owner == &em24->motion.motion)
    return &em24->entry.initialize.model.model;

  /* Original EM24 short catch also owns R700 physical EM76/MD3. */
  const gh_enemy_actor *r700 = registered_unarmed_take_actor(owner, view, 0x276);
  if (r700 && gh_r700_em24_recovery_binding(&r700->motion.motion.b) &&
      r700->motion.motion.b.model == &r700->entry.initialize.model.model &&
      r700->entry.initialize.model.model.motion_owner == &r700->motion.motion && !r700->timers.held &&
      !r700->timers.loose && !r700->timers.room_weapon_handle && !r700->timers.room_weapon_factory &&
      !r700->timers.room_weapon_stage && !r700->timers.room_weapon_drop_stage)
    return &r700->entry.initialize.model.model;

  const gh_enemy_actor *r701 = registered_unarmed_take_actor(owner, view, 0x21d);
  if (r701 && gh_stage7_em24_short_binding(&r701->motion.motion.b) &&
      r701->motion.motion.b.model == &r701->entry.initialize.model.model &&
      r701->entry.initialize.model.model.motion_owner == &r701->motion.motion && !r701->timers.held &&
      !r701->timers.loose && !r701->timers.room_weapon_handle && !r701->timers.room_weapon_factory &&
      !r701->timers.room_weapon_stage && !r701->timers.room_weapon_drop_stage)
    return &r701->entry.initialize.model.model;

  const gh_actor_model *model = gh_enemy_ems_unarmed_take_model(owner, view);
  return model && model->enemy_entry->request.dependency_kind == 0x200 &&
                 object_word(view->bytes + 0x564) == 0x200
             ? model
             : NULL;
}

const gh_actor_model *gh_enemy_ems_default_short_grab_model(
 const gh_enemy_ems *owner,const gh_title_player_view *view)
{
 const gh_enemy_actor *r201=registered_unarmed_take_actor(owner,view,0x208);
 if(r201&&gh_r201_wave_grab_resource(&r201->motion.motion.b)==1u)return &r201->entry.initialize.model.model;
 const gh_actor_model *model=gh_enemy_ems_unarmed_em00_take_model(owner,view);
 if (!model) {
   const gh_enemy_actor *enemy = registered_take_actor(owner, view, 0x20a);
   if(!enemy)enemy=registered_take_actor(owner,view,0x23a);
   if (!enemy || enemy->timers.held || enemy->timers.loose ||
       !gh_r402_short_lender(&enemy->entry.initialize.model.model))
     return NULL;
   model = &enemy->entry.initialize.model.model;
 }
 if(model&&model->motion_owner&&gh_r200_em00_short_grab_resource(&model->motion_owner->b))return model;
 if(model&&model->motion_owner&&gh_stage7_em24_short_binding(&model->motion_owner->b))return model;
 const int r402 = gh_r402_short_lender(model);
 if (!model || (!r402 && !gh_enemy_entry_model_is_default_counter(model)))
   return NULL;
 const gh_enemy_entry *entry=model->enemy_entry;
 const gh_object_view *r=&entry->resource;const gh_actor_motion *motion=model->motion_owner;
 gh_bundle_entry md;
 return !entry->request.dependency_flags&&entry->initialize.model.occurrence==0&&
    (r402||r->kind==0x202)&&r->bytes&&r->file_extent_known&&r->file_extent>=0x540&&r->file_extent<=r->size&&
    !gh_enemy_bundle_find(r->bytes,r->file_extent,"MD",0,&md)&&md.bytes==model->script.bytes&&md.size==model->script.size&&
    motion&&motion->b.model==model&&motion->b.work==entry->b.work&&
    motion->b.resource==r->bytes&&motion->b.resource_bytes==r->file_extent&&
    !motion->b.borrowed_resource_owner&&!motion->b.borrowed_resource_entry&&
    !motion->b.borrowed_resource_pools&&!motion->b.borrowed_resource_handle?model:NULL;
}

const gh_actor_model *gh_enemy_ems_short_grab_lender(const gh_enemy_ems *owner,
                                                     const gh_title_player_view *view)
{
  const gh_actor_model *model = gh_enemy_ems_default_short_grab_model(owner, view);
  if (!model)
    model = gh_enemy_ems_unarmed_em00_take_model(owner, view);
  if (!model || !model->enemy_entry || !model->work ||
      model->enemy_entry->entry_room != (uint16_t)model->work->room)
    return NULL;
  const gh_object_view *r = &model->enemy_entry->resource;
  return r->file_extent_known && r->file_extent >= 0x528 && r->file_extent <= r->size ? model : NULL;
}

const gh_actor_model *gh_enemy_ems_default_long_grab_model(
 const gh_enemy_ems *owner,const gh_title_player_view *view)
{
  /*Keep pack217 out of the general Take-model registry. Only its
   *four exact original R501 EMS/MD lenders enter this long-grab lookup. */
  if (owner && view)
    for (unsigned i = 0; i < EMS_ROWS; i++) {
      const ems_entry *row = &owner->entries[i];
      const gh_enemy_actor *enemy = row->enemy202;
      if (!enemy || !row->entered || enemy->stage != 13 || row->actor != &enemy->entry.object ||
          view != &row->actor->view)
        continue;
      const gh_enemy_entry *e = &enemy->entry;
      const gh_actor_model *m = &e->initialize.model.model;
      if ((gh_r501_em17_binding(&enemy->motion.motion.b)||
            gh_r506_em13_grab_resource(&enemy->motion.motion.b)||gh_r200_grab_resource(&enemy->motion.motion.b))&&m->enemy_entry==e&&
          m->motion_owner == &enemy->motion.motion && !enemy->timers.held && !enemy->timers.loose &&
          !enemy->timers.room_weapon_handle && !enemy->timers.room_weapon_factory &&
          !enemy->timers.room_weapon_stage && !enemy->timers.room_weapon_drop_stage &&
          gh_enemy_entry_model_is_long_grab_lender(m))
        return m;
      break;
    }
  const gh_enemy_actor *native = registered_unarmed_take_actor(owner, view, 0x21e);
  if (native && gh_r702_plain_binding(&native->motion.motion.b) && !native->timers.loose &&
      !native->timers.room_weapon_handle && !native->timers.room_weapon_stage)
    return &native->entry.initialize.model.model;
  const gh_enemy_actor *r701 = registered_unarmed_take_actor(owner, view, 0x21d);
  if (r701 && r701->entry.b.work && r701->entry.b.work->room == 0x701 &&
      r701->entry.request.dependency_kind == 0x216 && !r701->timers.loose &&
      gh_enemy_entry_model_is_long_grab_lender(&r701->entry.initialize.model.model))
    return &r701->entry.initialize.model.model;
  const gh_actor_model *model = gh_enemy_ems_unarmed_take_model(owner, view);
  if (!model)
    model = registered_unarmed_take_model(owner, view, 0x204);
  return gh_enemy_entry_model_is_long_grab_lender(model) ? model : NULL;
}

static gh_scene_placement_status motion_error(gh_actor_motion_status status)
{
    switch(status) {
    case GH_ACTOR_MOTION_ARGUMENT: return GH_PLACE_ARGUMENT;
    case GH_ACTOR_MOTION_BUSY: return GH_PLACE_BUSY;
    case GH_ACTOR_MOTION_BOUNDS: return GH_PLACE_BOUNDS;
    default: return GH_PLACE_UNSUPPORTED;
    }
}

static int valid_page(const gh_room_state *room)
{
    return room->size>=EMS_ROWS_OFFSET && room->active[8]<=EMS_ROWS &&
        room->size>=EMS_ROWS_OFFSET+(size_t)room->active[8]*EMS_ROW_BYTES;
}

static int actor_registered(const gh_enemy_ems *owner,const ems_entry *entry)
{
    void *object=NULL;
    return entry->actor && entry->handle &&
        !gh_room_object_lookup(owner->bindings->actor.entry.pools,entry->handle,
            GH_ROOM_OBJECT_ENEMY,entry->registry_owner,&object) &&
        object==entry->actor;
}

static gh_actor_motion_status model_error(gh_actor_model_status status)
{
    switch(status){
    case GH_ACTOR_MODEL_OK: return GH_ACTOR_MOTION_OK;
    case GH_ACTOR_MODEL_ARGUMENT: return GH_ACTOR_MOTION_ARGUMENT;
    case GH_ACTOR_MODEL_BOUNDS: return GH_ACTOR_MOTION_BOUNDS;
    case GH_ACTOR_MODEL_BUSY: return GH_ACTOR_MOTION_BUSY;
    case GH_ACTOR_MODEL_UNSUPPORTED: return GH_ACTOR_MOTION_UNSUPPORTED;
    default: return GH_ACTOR_MOTION_CALLEE;
    }
}

static gh_actor_motion_status enter_2a2(ems_entry *slot,const gh_enemy_ems_bindings *b,
    const gh_enemy_request *request,uint32_t *frontier)
{
    const gh_enemy_actor_bindings *actor=&b->actor;
    const gh_enemy_entry_bindings *entry_bindings=&actor->entry;
    ems_2a2 *heavy=slot->enemy2a2;
    gh_enemy_entry *entry=&heavy->entry;
    int ready;
    gh_actor_model_status status=gh_enemy_entry_prepare_2a2_002905d0(
        entry,entry_bindings,request,0,0,&ready);
    if(status){*frontier=entry->frontier;return model_error(status);}
    if(!ready)return GH_ACTOR_MOTION_OK;
    const gh_enemy2a2_init_bindings init={
        .work=entry_bindings->work,.pools=entry_bindings->pools,.packet_heap=entry_bindings->packet_heap,
        .fog=entry_bindings->fog_rgb,.cockpit=actor->cockpit,.random=&entry_bindings->init->random,
        .policy=entry_bindings->policy,.ik=actor->ik
    };
    const gh_enemy2a2_pose_bindings pose={
        .rate=actor->canonical_rate,.actors=actor->actors,.atan_coeff=actor->atan_coeff,
        .init=entry_bindings->init,.shapes=actor->shapes,.solids=actor->solids,.solid_heap=actor->default_heap
    };
    if(gh_enemy2a2_is_r500_entry(request,entry_bindings->work->room)){
        status=gh_enemy2a2_bind_drinking_services(&heavy->init,b->projectile_factory,&b->effects_2ad,entry);
        if(status){*frontier=0x30fa98;return model_error(status);}
    }
    int result;
    const int casino = gh_enemy_ema5_is_entry(request, entry_bindings->work->room);
    if (casino) {
      if (!heavy->ema5_names.initialized &&
          gh_enemy_ema5_node_names_from_elf(&heavy->ema5_names, entry_bindings->boot_elf,
                                            entry_bindings->boot_elf_bytes)) {
        *frontier = 0x14b730;
        return GH_ACTOR_MOTION_UNSUPPORTED;
      }
      status = gh_enemy_ema5_initialize_002897f0(&heavy->init, &entry->object.view, request, 0,
                                                 &entry->resource, &init, &pose, &heavy->ema5_names,
                                                 actor->numeric_policy, &result);
    } else {
      status =
          gh_enemy2a2_initialize_00284af8(&heavy->init, &entry->object.view, request, 0, &entry->resource,
                                          &init, &pose, b->names_2a2, actor->numeric_policy, &result);
    }
    if(status){
        if(!casino && !b->names_2a2->initialized && heavy->init.pose.frontier==0x31d000){
            *frontier=0x14b730;
            return GH_ACTOR_MOTION_UNSUPPORTED;
        }
        *frontier=heavy->init.frontier?heavy->init.frontier:casino?0x2897f0:0x284af8;
        return model_error(status);
    }
    if(result!=1){
        /* The original failure calls the gameplay destructor. Native teardown
         * below is for cancellation only and cannot stand in for that call. */
        *frontier=0x290770;
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    /* Bind the completed separate virtual-Init model to its real factory.
     * Existing model/voice release keeps this entry alive until borrows end. */
    gh_actor_model *model=&heavy->init.prefix.model.model;
    if(heavy->init.prefix.resource.bytes!=entry->resource.bytes||
       heavy->init.prefix.resource.file_extent!=entry->resource.file_extent||
       heavy->init.prefix.model.resource!=entry->resource.bytes)
        return GH_ACTOR_MOTION_ARGUMENT;
    model->enemy_entry=entry;entry->heavy_model=model;
    slot->actor=&entry->object;
    slot->handle=entry->handle;
    slot->registry_owner=entry;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status enter_3031(ems_entry *slot, const gh_enemy_ems_bindings *b,
                                         const gh_enemy_request *request, uint32_t *frontier)
{
  gh_enemy3031 *s = slot->enemy3031;
  int ready = 0;
  gh_actor_model_status status =
      gh_enemy_entry_prepare_3031_002905d0(&s->entry, &b->actor.entry, request, &ready);
  if (status) {
    *frontier = s->entry.frontier;
    return model_error(status);
  }
  if (!ready)
    return GH_ACTOR_MOTION_OK;
  if (!s->stage)
    s->shadow_constructor_empty = 1; /*14EA10 NULL44C; neither derivedInit calls14EF50.*/
  int returned = 0;
  status = gh_enemy3031_initialize(s, &b->actor, &returned);
  if (status) {
    *frontier = s->frontier;
    return model_error(status);
  }
  if (!returned) {
    *frontier = 0x290770;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  slot->actor = &s->entry.object;
  slot->handle = s->entry.handle;
  slot->registry_owner = &s->entry;
  return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status enter_2ad(ems_entry *slot,const gh_enemy_ems_bindings *bindings,
    const gh_enemy_request *request,uint32_t *frontier)
{
    ems_2ad *scenery=slot->enemy2ad;
    gh_enemy_entry *entry=&scenery->entry;
    const gh_enemy_actor_bindings *actor=&bindings->actor;
    const gh_enemy_entry_bindings *owners=&actor->entry;
    gh_game_effects *effects=bindings->effects_2ad.storage.effects;
    if(!effects){*frontier=0x305758;return GH_ACTOR_MOTION_UNSUPPORTED;}

    int ready;
    gh_actor_model_status status=gh_enemy_entry_prepare_2ad_002905d0(entry,owners,request,&ready);
    if(status){*frontier=entry->frontier;return model_error(status);}
    if(!ready)return GH_ACTOR_MOTION_OK;
    int result;
    status=gh_enemy2ad_init_prefix_0028e0e0(&scenery->init,&entry->object.view,request,
        &entry->resource,owners->work,owners->save,effects,owners->pools,owners->packet_heap,
        owners->fog_rgb,actor->cockpit,&owners->init->random,owners->policy,&result);
    /* A completed room or absent model makes virtual Init return zero.
     * The caller releases the partial entry in that case. */
    if(!status&&scenery->init.stage==5)return GH_ACTOR_MOTION_OK;
    if(status!=GH_ACTOR_MODEL_UNSUPPORTED||scenery->init.stage!=4||
       scenery->init.frontier!=0x2a8578){
        *frontier=status?scenery->init.frontier:0x28e068;
        return status?model_error(status):GH_ACTOR_MOTION_UNSUPPORTED;
    }
    gh_actor_model *model=&scenery->init.model.model;
    gh_enemy2ad_tail_bindings tail={
        .rate=actor->canonical_rate,
        .solve={.model=model,.work=owners->work,.actors=actor->actors,.ray=actor->ray,
            .context=actor->ray_context,.ik_globals=actor->ik,.atan_coeff=actor->atan_coeff},
        .motion={.model=model,.work=owners->work,.resource=entry->resource.bytes,
            .resource_bytes=entry->resource.file_extent,.ik_globals=actor->ik,
            .save=owners->save,.save_binding_known=1},
        .effect=bindings->effects_2ad
    };
    tail.effect.model=model;
    tail.effect.source=scenery->init.source;
    status=gh_enemy2ad_init_tail_0028e320(&scenery->tail,&scenery->init,&entry->object.view,
        &entry->resource,&tail,owners->policy,&result);
    if(status||result!=1){
        *frontier=status?scenery->tail.frontier:0x28e068;
        return status?model_error(status):GH_ACTOR_MOTION_UNSUPPORTED;
    }
    slot->actor=&entry->object;
    slot->handle=entry->handle;
    slot->registry_owner=entry;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status release_2ad(ems_entry *slot,gh_game_effects *effects,uint32_t *frontier)
{
    ems_2ad *scenery=slot->enemy2ad;
    gh_effect_view backing;
    int borrowed=0;
    if(scenery->init.stage&&(gh_enemy2ad_effect_data(&scenery->entry.resource,&backing)||
       gh_effect_create_source_has_live_refs(effects,backing.bytes,backing.size,&borrowed)||borrowed)){
        *frontier=0x28e068;
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    if(scenery->init.stage&&!scenery->bank_released){
        gh_effect_view data;
        if(effects!=scenery->init.effects_owner||
           gh_enemy2ad_effect_data(&scenery->entry.resource,&data)||
           gh_game_effects_release_2ad_native(effects,data)){
            *frontier=0x28e068;
            return GH_ACTOR_MOTION_UNSUPPORTED;
        }
        scenery->bank_released=1;
    }
    gh_actor_model_status status=gh_enemy_model_release_prefix(&scenery->init.model);
    if(!status)status=gh_enemy_entry_abort_prefix(&scenery->entry);
    if(status){*frontier=0x28e068;return model_error(status);}
    free(scenery);
    slot->enemy2ad=NULL;
    return GH_ACTOR_MOTION_OK;
}

int gh_enemy_ems_ema5_retirement_owner(gh_enemy_ems *owner, uint32_t handle)
{
  gh_enemy_ems_live live;
  if (!owner || gh_enemy_ems_live_at(owner, handle, &live) || !live.enemy2a2 || !live.actor || !live.model)
    return 0;
  const gh_enemy2a2_init *p = &live.enemy2a2->prefix;
  const gh_title_player_view *v = &live.actor->view;
  return p->bindings.work && gh_enemy_ema5_is_entry(&p->request, p->bindings.work->room) && v == p->root &&
         v->bytes && v->size >= 0x1600 && v->original_vtable214 == 0x448e20 &&
         live.model == &p->model.model && live.model->root.bytes == v->bytes &&
         live.model->native_identity == live.model && live.model->bound && live.model->ready &&
         p->resource.bytes && p->resource.file_extent_known &&
         p->resource.file_extent <= p->resource.size && p->resource.source.owner &&
         !gh_game_objects_validate_source(p->resource.source.owner, &p->resource.source, p->resource.bytes,
                                          p->resource.file_extent) &&
         p->motion.b.model == live.model && p->motion.b.resource == p->resource.bytes &&
         p->motion.b.resource_bytes == p->resource.file_extent;
}

static gh_actor_motion_status release_2a2(ems_entry *entry,uint32_t *frontier)
{
    ems_2a2 *heavy=entry->enemy2a2;
    if(heavy->entry.published){
        unsigned index=(unsigned)heavy->entry.slot;
        const gh_game_init_state *manager=heavy->entry.b.init;
        if(index>=EMS_ROWS||!manager||manager->enemy_actors[index]!=&heavy->entry.object){
            *frontier=0x290770;
            return GH_ACTOR_MOTION_BUSY;
        }
    }
    const gh_enemy2a2_init *prefix = &heavy->init.prefix;
    const int ema5 =
        prefix->bindings.work && gh_enemy_ema5_is_entry(&prefix->request, prefix->bindings.work->room);
    gh_actor_model_status status =
        ema5 ? gh_enemy_ema5_release_native(&heavy->init) : gh_enemy2a2_release_native(&heavy->init);
    if(status){*frontier=heavy->init.frontier;return model_error(status);}
    status=gh_enemy_entry_abort_prefix(&heavy->entry);
    if(status){*frontier=heavy->entry.frontier;return model_error(status);}
    free(heavy);
    entry->enemy2a2=NULL;
    return GH_ACTOR_MOTION_OK;
}

/* Original00260278: the optional EM6B source is tested before the
 * global-resource walk and before 31CFE0. Do not manufacture a summon,
 * registry row, count, or random draw when original +748 is NULL. */
gh_actor_motion_status gh_enemy_r801_ac_summon_00260278(gh_enemy202_move*s)
{
 if(!s)return GH_ACTOR_MOTION_ARGUMENT;
 s->frontier=0;
 const gh_enemy_actor*owner=s->enemy;
 const gh_enemy_entry*e=owner?&owner->entry:NULL;
 const gh_actor_motion*m=s->runtime.motion;
 if(!e||s->runtime.entry!=e||m!=&owner->motion.motion||
  s->runtime.timers!=&owner->timers||!gh_r801_wait_binding(&m->b)||
  !m->bound||!m->complete||!m->sequence_valid||!m->b.model||m->b.model->motion_owner!=m||
  e->resource.file_extent<0x3e1c||m->motion.bytes!=e->resource.bytes||
  m->motion.size!=e->resource.file_extent||
  m->motion.offset!=object_word(e->resource.bytes+0x3e14)||
  m->sequence_offset!=object_word(e->resource.bytes+0x3e18)){
  s->frontier=0x260278;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 const uint8_t*p=e->object.view.bytes;
 if(s->pending_ai_pc!=0x24b660||s->substate67_stage!=228||
  object_word(p+0x2f4)!=0x0001ac00u||
  !gh_actor_motion_matches_enemy_call(e,m,2u*p[0x17c3],1,0)){
  s->frontier=0x260278;return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 /* 26029C: a different dependency takes the same genuine empty arm. */
 if(object_word(p+0x564)!=0x26au)return GH_ACTOR_MOTION_OK;
 if(!object_word(p+0x748))return GH_ACTOR_MOTION_OK;
 /* A non-NULL child must have a native typed EM6B/model relationship
  * before part10, loaded-resource enumeration and the 2905D0 EMS entry. */
 s->frontier=0x2602ac;return GH_ACTOR_MOTION_UNSUPPORTED;
}

static gh_actor_motion_status enter_202(ems_entry *entry,const gh_enemy_ems_bindings *bindings,
    const gh_enemy_request *request,uint32_t *frontier)
{
    if(!entry->enemy202)entry->enemy202=calloc(1,sizeof(*entry->enemy202));
    if(!entry->enemy202)return GH_ACTOR_MOTION_CALLEE;
    gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(entry->enemy202,
        &bindings->actor,request,0,0,&entry->actor);
    if(status)*frontier=entry->enemy202->frontier;
    else if(entry->actor){
        entry->handle=entry->enemy202->entry.handle;
        entry->registry_owner=&entry->enemy202->entry;
    }
    return status;
}

#include "game_enemy_ems_em1f_clone.inc"

static gh_scene_placement_status spawn(gh_enemy_ems *owner,uint32_t *frontier,int *detail)
{
    gh_em_resource_prefix *prefix=owner->prefix;
    const gh_room_state *room=owner->room;
    const gh_enemy_ems_bindings *bindings=owner->bindings;
    while(prefix->spawn_cursor<room->active[8]) {
        unsigned index=prefix->spawn_cursor;
        *detail=(int)index;
        ems_entry *entry=&owner->entries[index];
        gh_enemy_request request;
        int16_t saved;
        int spawn_row;
        gh_scene_placement_status error=gh_enemy_request_from_room_00294ca0(
            room,index,bindings->actor.numeric_policy,&request,&spawn_row,&saved,frontier);
        if(error)return error;
        if(!spawn_row){
            if(entry->enemy202||entry->enemy2a2||entry->enemy2ad||entry->enemy3031)return GH_PLACE_BUSY;
            prefix->spawn_cursor++;
            continue;
        }

        if(!entry->entered){
            if(owner->escape_source.retired&&owner->escape_source.row==index)
                memset(&owner->escape_source,0,sizeof(owner->escape_source));
            gh_actor_motion_status status;
            if(request.object_kind==0x202 &&
                (gh_enemy202_is_room_supported_profile(&request,bindings->actor.entry.work->room) ||
                 (request.dependency_kind==0x20a&&(request.appearance==0||request.appearance==3)))) {
                status=enter_202(entry,bindings,&request,frontier);
                if(status&&!entry->enemy202)return GH_PLACE_MEMORY;
            }else if(gh_enemy204_is_r103_entry(&request,bindings->actor.entry.work->room)||
                     gh_enemy203_is_r104_entry(&request,bindings->actor.entry.work->room)||
                     gh_enemy203_is_r202_entry(&request,bindings->actor.entry.work->room)||
                     gh_enemy_is_cem00_placement(&request,bindings->actor.entry.work->room)){
                status=enter_202(entry,bindings,&request,frontier);
                if(status&&!entry->enemy202)return GH_PLACE_MEMORY;
            }else if (bindings->names_2a2 &&
                (gh_enemy_ema5_is_entry(&request,bindings->actor.entry.work->room) ||
                 (index==5 && request.entry_number==6 && request.object_kind==0x2a2 &&
                  request.dependency_kind==0x2a2 && request.appearance==0) ||
                 (bindings->actor.entry.work->room==0x102 && gh_enemy2a2_is_r102_entry(&request)) ||
                 (bindings->actor.entry.work->room==0x200 && gh_enemy2a2_is_r200_entry(&request)) ||
                 (gh_enemy2a2_is_r204_entry(&request,bindings->actor.entry.work->room)||
                  gh_enemy2a2_is_stage3_entry(&request,bindings->actor.entry.work->room)||
                  (gh_enemy2a2_is_r500_entry(&request,bindings->actor.entry.work->room)||
                   gh_enemy2a2_is_later_entry(&request,bindings->actor.entry.work->room))))) {
                if(!entry->enemy2a2)entry->enemy2a2=calloc(1,sizeof(*entry->enemy2a2));
                if(!entry->enemy2a2)return GH_PLACE_MEMORY;
                status=enter_2a2(entry,bindings,&request,frontier);
            } else if (gh_enemy3031_is_entry(&request, bindings->actor.entry.work->room)) {
              if (!entry->enemy3031)
                entry->enemy3031 = calloc(1, sizeof(*entry->enemy3031));
              if (!entry->enemy3031)
                return GH_PLACE_MEMORY;
              status = enter_3031(entry, bindings, &request, frontier);
            } else if (gh_enemy2ad_is_room_supported_profile(&request, bindings->actor.entry.work->room)) {
              if (!entry->enemy2ad)
                entry->enemy2ad = calloc(1, sizeof(*entry->enemy2ad));
              if (!entry->enemy2ad)
                return GH_PLACE_MEMORY;
              status = enter_2ad(entry, bindings, &request, frontier);
            } else
              return GH_PLACE_UNSUPPORTED;
            if(status){*detail=status;return motion_error(status);}
            entry->entered=1;
            entry->placement=(uint8_t)(index+1);
        }

        if(room->active!=owner->page||!valid_page(room)||index>=room->active[8])
            return GH_PLACE_BUSY;
        if(entry->actor){
            if(!actor_registered(owner,entry))return GH_PLACE_BUSY;
            /* The original caller reads saved HP after the possibly sleeping call. */
            const uint8_t *row=room->active+EMS_ROWS_OFFSET+(size_t)index*EMS_ROW_BYTES;
            uint16_t raw=(uint16_t)(row[22]|((uint16_t)row[23]<<8));
            saved=(int16_t)(raw<32768?(int)raw:(int)raw-65536);
            gh_actor_motion_status status=gh_enemy_apply_saved_vitality_00294f34(entry->actor,saved);
            if(status){*frontier=0x294f34;*detail=status;return motion_error(status);}
        }else{
            if(entry->handle)return GH_PLACE_ARGUMENT;
            if(entry->enemy202){
                gh_actor_motion_status status=gh_enemy_actor_shutdown_native(entry->enemy202);
                if(status){*detail=status;return motion_error(status);}
                free(entry->enemy202);
                entry->enemy202=NULL;
            }
        }
        if(!entry->actor&&entry->enemy2a2){
            gh_actor_motion_status status=release_2a2(entry,frontier);
            if(status){*detail=status;return motion_error(status);}
        }
        if(!entry->actor&&entry->enemy2ad){
            gh_actor_motion_status status=release_2ad(entry,bindings->effects_2ad.storage.effects,frontier);
            if(status){*detail=status;return motion_error(status);}
        }
        prefix->spawn_cursor++;
    }
    prefix->stage=9;
    prefix->frontier=0;
    prefix->detail=0;
    return GH_PLACE_OK;
}

/* R501 REL1AD0 rewrites the four-row deferred EMS page after the old
 * native actors have retired. The previous completed traversal's cursor16
 * is historical; it is not a cursor into this replacement four-row page.
 * Bind an EMPTY owner for the original four subsequent2952D0 calls. */
gh_scene_placement_status gh_enemy_ems_bind_r501_rewrite_native(gh_enemy_ems **slot,
                                                                gh_em_resource_prefix *prefix,
                                                                const gh_room_state *room,
                                                                const gh_enemy_ems_bindings *bindings,
                                                                uint32_t *frontier)
{
  if (!frontier)
    return GH_PLACE_ARGUMENT;
  *frontier = 0x2905d0;
  if (!slot || *slot || !prefix || !room || !bindings || !bindings->actor.entry.work ||
      !bindings->actor.entry.pools || !room->record || room->record->room != 0x501 ||
      bindings->actor.entry.work->room != 0x501 || !valid_page(room) || room->active[8] != 4 ||
      !(object_word(room->active) & 0x80000000u) || prefix->stage != 9 || !prefix->prefix_complete ||
      prefix->page != room->active || prefix->spawn_cursor != 16 || !prefix->bindings ||
      prefix->bindings->room != room || prefix->bindings->work != bindings->actor.entry.work ||
      !prefix->bindings->em)
    return GH_PLACE_BUSY;
  const gh_em_scene_placements *em = prefix->bindings->em;
  if (!em->file.bytes || em->file.size < 12 + 4 * 64 || object_word(em->file.bytes) != 0x534d45 ||
      object_word(em->file.bytes + 4) != 4 || em->source_entries.bytes != em->file.bytes + 12 ||
      em->source_entries.size != em->file.size - 12)
    return GH_PLACE_BUSY;
  static const uint8_t dependencies[4] = {0x17, 2, 3, 0x16};
  for (unsigned i = 0; i < 4; i++) {
    const uint8_t *r = room->active + 12 + i * 24, *source = em->source_entries.bytes + i * 64;
    if (object_word(r + 8) != 0xc4080000u || object_word(r + 12) || r[16] || r[17] != dependencies[i] ||
        r[18] != 0x17 || r[19] != i || r[20] || memcmp(r + 8, source + 0x20, 8) ||
        memcmp(r + 16, source + 0x28, 4))
      return GH_PLACE_BUSY;
  }
  gh_enemy_ems *owner = calloc(1, sizeof(*owner));
  if (!owner)
    return GH_PLACE_MEMORY;
  owner->prefix = prefix;
  owner->room = room;
  owner->page = room->active;
  owner->bindings = bindings;
  *slot = owner;
  *frontier = 0;
  return GH_PLACE_OK;
}

gh_scene_placement_status gh_enemy_ems_spawn_00294ca0(gh_enemy_ems **slot,
    gh_em_resource_prefix *prefix,const gh_room_state *room,const gh_enemy_ems_bindings *bindings,
    uint32_t *frontier,int *detail)
{
    if(!slot||!prefix||!room||!room->active||!bindings||!frontier||!detail ||
        !bindings->actor.entry.pools)return GH_PLACE_ARGUMENT;
    *frontier=0;
    *detail=0;
    gh_enemy_ems *owner=*slot;
    if(owner&&(owner->running||owner->closing||owner->prefix!=prefix||owner->room!=room||
        owner->bindings!=bindings||owner->page!=room->active))return GH_PLACE_BUSY;
    if(prefix->stage==9&&(!prefix->prefix_complete||!room->active[8]))return GH_PLACE_OK;
    *frontier=0x2905d0;
    *detail=(int)prefix->spawn_cursor;
    if((prefix->stage!=5&&prefix->stage!=9)||!prefix->prefix_complete||prefix->page!=room->active)return GH_PLACE_BUSY;
    if(!valid_page(room)||prefix->spawn_cursor>room->active[8])return GH_PLACE_BOUNDS;
    if(!owner){
        owner=calloc(1,sizeof(*owner));
        if(!owner)return GH_PLACE_MEMORY;
        owner->prefix=prefix;
        owner->room=room;
        owner->page=room->active;
        owner->bindings=bindings;
        *slot=owner;
    }
    /* A fully loaded, deferred-only page still owns later SetEm calls.
     * Stop-gate early returns above do not manufacture an EMS owner. */
    if(prefix->stage==9){*frontier=0;*detail=0;return GH_PLACE_OK;}
    owner->running=1;
    gh_scene_placement_status status=spawn(owner,frontier,detail);
    owner->running=0;
    if(status){
        if(!*frontier)*frontier=0x2905d0;
#ifdef GH_NATIVE_STARTUP_QA
        /* A saved room can differ from the authored EMS table. The detail
         * field may now hold a callee status instead of the page cursor. */
        const unsigned i=prefix->spawn_cursor;
        if(bindings->actor.entry.work&&room->active&&valid_page(room)&&i<room->active[8]){
            const uint8_t *row=room->active+EMS_ROWS_OFFSET+i*EMS_ROW_BYTES;
            uint32_t flags,dependencies;
            memcpy(&flags,row+8,4);memcpy(&dependencies,row+12,4);
            fprintf(stderr,"QA_EMS_SPAWN_STOP {\"pc\":\"%08X\",\"room\":%u,\"index\":%u,"
                "\"stamp\":%u,\"kind\":%u,\"dependency\":%u,\"appearance\":%u,\"flags\":%u,"
                "\"dependency_flags\":%u,\"retired\":%u,\"saved_hp_bits\":%u,\"status\":%u,\"detail\":%d}\n",
                *frontier,(unsigned)bindings->actor.entry.work->room,i,(unsigned)row[19],0x200u+row[18],
                0x200u+row[17],(unsigned)row[16],flags,dependencies,(unsigned)row[20],
                row[22]+256u*row[23],(unsigned)status,*detail);
        }
#endif
        prefix->frontier=*frontier;
        prefix->detail=*detail;
    }else{
        *frontier=0;
        *detail=0;
    }
    return status;
}

gh_scene_placement_status gh_enemy_ems_set_002952d0(gh_enemy_ems *owner,
    gh_enemy_ems_set_call *call,uint8_t stamp,gh_game_title_player **original,uint32_t *frontier)
{
    if(!owner||!call||!original||!frontier)return GH_PLACE_ARGUMENT;
    *original=NULL;*frontier=0;
    if(owner->running||owner->closing||owner->page!=owner->room->active||!valid_page(owner->room))
        return GH_PLACE_BUSY;
    if(call->stage&&(call->owner!=owner||call->page!=owner->page||call->stamp!=stamp))
        return GH_PLACE_BUSY;
    if(call->stage==2){
        if(call->index==UINT8_MAX)return GH_PLACE_OK;
        ems_entry *entry=&owner->entries[call->index];
        if(entry->actor&&!actor_registered(owner,entry))return GH_PLACE_BUSY;
        *original=entry->actor;
        return GH_PLACE_OK;
    }
    if(!call->stage){
        uint32_t loaded;
        memcpy(&loaded,owner->page,4);
        call->owner=owner;call->page=owner->page;call->stamp=stamp;call->index=UINT8_MAX;
        if(!(loaded&0x80000000u)||stamp==0xff){call->stage=2;return GH_PLACE_OK;}
        unsigned index=0;
        uint8_t *row=owner->room->active+EMS_ROWS_OFFSET;
        for(;index<owner->page[8];index++,row+=EMS_ROW_BYTES)if(row[0x13]==stamp)break;
        if(index==owner->page[8]||row[0x14]==1){call->stage=2;return GH_PLACE_OK;}
        gh_game_title_player *existing;
        if(gh_enemy_manager_get_00290868(owner->bindings->actor.entry.init,stamp,&existing)){
            *frontier=0x290868;return GH_PLACE_BUSY;
        }
        if(existing){call->stage=2;return GH_PLACE_OK;}
        ems_entry *entry=&owner->entries[index];
        unsigned slot=index;
        if(entry->enemy202||entry->enemy2a2||entry->enemy2ad||entry->enemy3031||entry->entered){
            /* REL0828 unlinks EM08 stamps 2 and 3 and immediately replaces
             * them. The old objects still occupy their original 30F650
             * nodes until Trans. Keep them intact and allocate the new
             * owners outside the authored row range. */
            if (!entry->entered || !entry->enemy202 || entry->enemy202->entry.published ||
                entry->actor != &entry->enemy202->entry.object ||
                entry->enemy202->entry.request.entry_number != stamp)
              return GH_PLACE_BUSY;
            const gh_enemy_request *retired = &entry->enemy202->entry.request;
            const unsigned room = owner->bindings->actor.entry.work->room;
            /* R501 REL2144 removes the preview before REL21F0 issues
             * SetEm again on the same tick. Keep its detached owner until
             * Trans, as in R201. Only the original ship EMS has app24. */
            const int preview = room == 0x501 && stamp < 15 && retired->object_kind == 0x21c &&
                                retired->appearance == 24 && gh_enemy_stage5_is_cem00_entry(retired, room);
            if (!preview &&
                !(room == 0x201 && stamp >= 2 && stamp <= 3 && gh_enemy_is_cem00_placement(retired, room)))
              return GH_PLACE_BUSY;
            for(slot=owner->page[8];slot<EMS_ROWS;slot++){
                const ems_entry *spare=&owner->entries[slot];
                if(!spare->entered&&!spare->actor&&!spare->enemy202&&!spare->enemy2a2&&
                   !spare->enemy2ad&&!spare->retiring_weapon.held&&!spare->retiring_weapon.loose)break;
            }
            if(slot==EMS_ROWS)return GH_PLACE_MEMORY;
        }
        row[11]&=0x7fu; /* Original SetEm activates this RoomSave row before CreateEm. */
        int spawn_row;int16_t ignored_saved_hp;
        gh_scene_placement_status status=gh_enemy_request_from_room_00294ca0(owner->room,index,
            owner->bindings->actor.numeric_policy,&call->request,&spawn_row,&ignored_saved_hp,frontier);
        if(status)return status;
        if(!spawn_row){*frontier=0x2951b0;return GH_PLACE_UNSUPPORTED;}
        /* SetEm can replace a detached actor before Trans frees its slot. */
        owner->entries[slot].placement=(uint8_t)(index+1);
        call->index=(uint8_t)slot;call->stage=1;
    }
    ems_entry *entry=&owner->entries[call->index];
    const gh_enemy_request *request=&call->request;
    const int heavy=request->entry_number==14&&request->object_kind==0x2a2&&
        request->dependency_kind==0x2a3&&!request->appearance&&!request->flags&&!request->dependency_flags;
    const uint16_t room=owner->bindings->actor.entry.work->room;
    const int gate_appearance3=room==0x102&&request->object_kind==0x202&&
        request->entry_number==0x13&&request->dependency_kind==0x20a&&
        request->appearance==3&&!request->flags&&!request->dependency_flags;
    *frontier=0x2905d0;
    if(owner->escape_source.retired&&owner->escape_source.row==call->index)
        memset(&owner->escape_source,0,sizeof(owner->escape_source));
    gh_actor_motion_status status;
    /* Dynamic2952D0 uses the same ordinary20A app0/3 constructor as
     * the initial294CA0 traversal above; retain its original entry contract. */
    const int default20a=request->object_kind==0x202&&request->dependency_kind==0x20a&&
        (request->appearance==0||request->appearance==3);
    if(gh_enemy202_is_room_supported_profile(request,room)||default20a||gate_appearance3||
       gh_enemy203_is_r202_entry(request,room)||
       (gh_enemy204_is_r103_entry(request,room)&&request->appearance==10)||
       gh_enemy_is_cem00_placement(request,room)){
        status=enter_202(entry,owner->bindings,request,frontier);
        if(!entry->enemy202)return GH_PLACE_MEMORY;
    } else if ((heavy || gh_enemy_ema5_is_entry(request,room) || (room == 0x101 && gh_enemy2a2_is_r101_entry(request)) ||
                (room == 0x200 && gh_enemy2a2_is_r200_entry(request)) || gh_enemy2a2_is_r205_entry(request,room) ||
                (gh_enemy2a2_is_r204_entry(request, room) || gh_enemy2a2_is_stage3_entry(request, room) ||
                 gh_enemy2a2_is_r500_entry(request, room) || gh_enemy2a2_is_later_entry(request, room))) &&
               owner->bindings->names_2a2) {
      if (!entry->enemy2a2)
        entry->enemy2a2 = calloc(1, sizeof(*entry->enemy2a2));
      if (!entry->enemy2a2)
        return GH_PLACE_MEMORY;
      status = enter_2a2(entry, owner->bindings, request, frontier);
    } else if (room == 0x401 && gh_enemy3031_is_entry(request, room)) {
      if (!entry->enemy3031)
        entry->enemy3031 = calloc(1, sizeof(*entry->enemy3031));
      if (!entry->enemy3031)
        return GH_PLACE_MEMORY;
      status = enter_3031(entry, owner->bindings, request, frontier);
    } else if (gh_enemy2ad_is_room_supported_profile(request, room)) {
      if (!entry->enemy2ad)
        entry->enemy2ad = calloc(1, sizeof(*entry->enemy2ad));
      if (!entry->enemy2ad)
        return GH_PLACE_MEMORY;
      status = enter_2ad(entry, owner->bindings, request, frontier);
    } else
      return GH_PLACE_UNSUPPORTED;
    if(status){
        if(!*frontier)*frontier=0x2905d0;
        return motion_error(status);
    }
    *frontier=0;
    if(entry->actor&&!actor_registered(owner,entry))return GH_PLACE_BUSY;
    if(!entry->actor&&entry->enemy202){
        status=gh_enemy_actor_shutdown_native(entry->enemy202);
        if(status)return motion_error(status);
        free(entry->enemy202);entry->enemy202=NULL;
    }
    if(!entry->actor&&entry->enemy2a2){
        status=release_2a2(entry,frontier);
        if(status)return motion_error(status);
    }
    if (!entry->actor && entry->enemy3031) {
      gh_actor_model_status aborted = gh_enemy3031_abort_native(entry->enemy3031, &owner->bindings->actor);
      if (aborted) {
        *frontier = entry->enemy3031->frontier;
        return motion_error(model_error(aborted));
      }
      free(entry->enemy3031);
      entry->enemy3031 = NULL;
    }
    if(!entry->actor&&entry->enemy2ad){
        status=release_2ad(entry,owner->bindings->effects_2ad.storage.effects,frontier);
        if(status)return motion_error(status);
    }
    entry->entered=entry->actor!=NULL;
    *original=entry->actor;
    if(!entry->actor)call->index=UINT8_MAX;
    call->stage=2;
    return GH_PLACE_OK;
}

gh_scene_placement_status gh_enemy_ems_r607_inline_002905d0(gh_enemy_ems *owner,
                                                            gh_enemy_ems_set_call *call,
                                                            const gh_enemy_request *request,
                                                            gh_game_title_player **original,
                                                            uint32_t *frontier)
{
  if (!owner || !call || !request || !original || !frontier)
    return GH_PLACE_ARGUMENT;
  *original = NULL;
  *frontier = 0x2905d0;
  if (owner->running || owner->closing)
    return GH_PLACE_BUSY;
  if (!owner->room || !owner->bindings->actor.entry.work ||
      owner->bindings->actor.entry.work->room != 0x607 || !owner->page || owner->page[8] >= EMS_ROWS ||
      request->object_kind != 0x242 || request->dependency_kind != 0x201 || request->dependency_flags ||
      request->appearance || request->entry_number != 255 || request->flags != 0x44000020u ||
      !gh_enemy_stage6_is_cem00_entry(request, 0x607))
    return GH_PLACE_UNSUPPORTED;
  if (!call->stage) {
    unsigned index = EMS_ROWS;
    for (unsigned i = EMS_ROWS; i > owner->page[8]; --i) {
      ems_entry *slot = owner->entries + i - 1;
      if (!slot->enemy202 && !slot->enemy2a2 && !slot->enemy2ad && !slot->enemy3031 && !slot->actor &&
          !slot->entered) {
        index = i - 1;
        break;
      }
    }
    if (index == EMS_ROWS)
      return GH_PLACE_MEMORY;
    call->owner = owner;
    call->page = owner->page;
    call->request = *request;
    call->index = (uint8_t)index;
    call->stamp = 255;
    call->stage = 1;
  }
  if (call->owner != owner || call->page != owner->page || call->index >= EMS_ROWS ||
      call->index < owner->page[8] || call->stamp != 255 ||
      call->request.object_kind != request->object_kind ||
      memcmp(call->request.position_xyz, request->position_xyz, 12) ||
      call->request.yaw_bits != request->yaw_bits || call->request.flags != request->flags ||
      call->request.dependency_kind != request->dependency_kind ||
      call->request.dependency_flags != request->dependency_flags ||
      call->request.appearance != request->appearance ||
      call->request.entry_number != request->entry_number)
    return GH_PLACE_BUSY;
  ems_entry *slot = owner->entries + call->index;
  if (call->stage == 1) {
    gh_actor_motion_status status = enter_202(slot, owner->bindings, &call->request, frontier);
    if (status)
      return motion_error(status);
    if (slot->actor && !actor_registered(owner, slot))
      return GH_PLACE_BUSY;
    if (!slot->actor && slot->enemy202) {
      status = gh_enemy_actor_shutdown_native(slot->enemy202);
      if (status)
        return motion_error(status);
      free(slot->enemy202);
      slot->enemy202 = NULL;
    }
    slot->entered = slot->actor != NULL;
    call->stage = 2;
  }
  if (call->stage != 2)
    return GH_PLACE_BUSY;
  if (slot->actor && !actor_registered(owner, slot))
    return GH_PLACE_BUSY;
  *original = slot->actor;
  *frontier = 0;
  return GH_PLACE_OK;
}

/* Each 2905D0 invocation owns stable storage. A moving array would
 * invalidate the pool's entry pointer, the animation and effect owners.
 * The parent handle identifies retries only. Children can outlive it. */
static ems_devil *devil_by_handle(const gh_enemy_ems *owner, uint32_t handle)
{
  for (ems_devil *d = owner->devils; d; d = d->next)
    if (handle && d->factory.entry.handle == handle)
      return d;
  return NULL;
}

static ems_devil *devil_by_view(const gh_enemy_ems *owner, const gh_title_player_view *view)
{
  for (ems_devil *d = owner->devils; d; d = d->next)
    if (view == &d->factory.entry.object.view)
      return d;
  return NULL;
}

static int devil_registered(const ems_devil *devil)
{
  const gh_enemy_entry *entry = &devil->factory.entry;
  void *registered = NULL;
  return entry->published && entry->handle &&
         !gh_room_object_lookup(entry->b.pools, entry->handle, GH_ROOM_OBJECT_ENEMY, entry, &registered) &&
         registered == &entry->object;
}

const gh_actor_model *gh_enemy_ems_transform_take_model(const gh_enemy_ems *owner,
    const gh_title_player_view *source)
{
  if (!owner || owner->running || owner->closing)
    return NULL;
  const ems_devil *devil = devil_by_view(owner, source);
  if (!devil || !devil->live)
    return NULL;
  const gh_enemy_entry *entry = &devil->factory.entry;
  if (entry->transform_owner != &devil->factory || !gh_enemy_entry_has_registered_transform_resource(entry))
    return NULL;
  return &entry->initialize.model.model;
}

gh_actor_motion_status gh_enemy_ems_spawn_devil_002905d0(gh_enemy_ems *owner,
    const gh_enemy_actor *parent,const gh_enemy_request *request,
    const gh_effect_create_bindings *effects,gh_motion_sound_consumer sound,void *sound_context,
    uint32_t *frontier)
{
    if(!owner||!parent||!request||!effects||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(owner->running||owner->closing)return GH_ACTOR_MOTION_BUSY;
    const ems_entry *parent_slot=NULL;
    for(unsigned i=0;i<EMS_ROWS;i++)if(owner->entries[i].enemy202==parent){
        parent_slot=&owner->entries[i];
        break;
    }
    if(!parent_slot||!parent_slot->entered||!actor_registered(owner,parent_slot)){
        *frontier=0x2905d0;
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    const gh_enemy_actor_bindings *b=&owner->bindings->actor;
    if(!b->canonical_rate||!b->node_names)return GH_ACTOR_MOTION_ARGUMENT;
    ems_devil *devil = owner->devils;
    while (devil && devil->parent_handle != parent->entry.handle)
      devil = devil->next;
    if (!devil) {
      devil = calloc(1, sizeof(*devil));
      if (!devil) {
        *frontier = 0x2905d0;
        return GH_ACTOR_MOTION_CALLEE;
      }
      devil->parent_handle = parent->entry.handle;
      devil->request_identity = request;
      devil->next = owner->devils;
      owner->devils = devil;
    } else if (devil->request_identity != request ||
               (devil->factory.bound && (devil->factory.parent != &parent->entry ||
                                         !gh_enemy_request_equal(&devil->factory.request, request))))
      return GH_ACTOR_MOTION_BUSY;
    if(devil->original_null){
        const gh_actor_model_status status=gh_enemy_devil_entry_002905d0(
            &devil->factory,&b->entry,request,&parent->entry);
        return model_error(status);
    }
    if(devil->live){
        if(devil->factory.parent!=&parent->entry||!devil_registered(devil))
            return GH_ACTOR_MOTION_BUSY;
        return GH_ACTOR_MOTION_OK;
    }
    gh_enemy_entry *entry=&devil->factory.entry;
    if(!devil->initialize.owner){
        const gh_actor_model_status status=gh_enemy_devil_entry_002905d0(
            &devil->factory,&b->entry,request,&parent->entry);
        if(!status&&!entry->published){devil->original_null=1;return GH_ACTOR_MOTION_OK;}
        if(status!=GH_ACTOR_MODEL_UNSUPPORTED||entry->frontier!=0x28ebf0){
            *frontier=entry->frontier?entry->frontier:0x2905d0;
            return model_error(status);
        }
    }
    if(devil->factory.parent!=&parent->entry||!devil_registered(devil))
        return GH_ACTOR_MOTION_BUSY;
    if(devil->initialize.motion.stage<4){
        const gh_enemy_devil_bindings bind={.cockpit=b->cockpit,.solids=b->solids,.ik=b->ik,
            .sound=sound,.sound_context=sound_context,.rate=*b->canonical_rate};
        const gh_actor_motion_status status=gh_enemy_devil_initialize_0028ebf0(
            &devil->initialize,&devil->factory,&bind);
        if(status!=GH_ACTOR_MOTION_UNSUPPORTED||devil->initialize.frontier!=0x152a20){
            *frontier=devil->initialize.frontier?devil->initialize.frontier:0x28ebf0;
            return status;
        }
    }
    if(!devil->pose.spawn_effect.active){
        const gh_motion_solve_bindings bind={.model=&entry->initialize.model.model,
            .work=b->entry.work,.actors=b->actors,.ray=b->ray,.context=b->ray_context,
            .ik_globals=b->ik,.atan_coeff=b->atan_coeff};
        const gh_actor_motion_status status=gh_enemy_devil_pose_00152a20(
            &devil->pose,&devil->initialize,&bind,b->default_heap);
        if(status!=GH_ACTOR_MOTION_UNSUPPORTED||devil->pose.frontier!=0x306528){
            *frontier=devil->pose.frontier?devil->pose.frontier:0x152a20;
            return status;
        }
    }
    if(devil->pose.solids.stage!=4){
        const gh_actor_motion_status status=gh_enemy_devil_spawn_effect_00306528(&devil->pose,effects);
        if(status!=GH_ACTOR_MOTION_UNSUPPORTED||devil->pose.frontier!=0x14b730){
            *frontier=devil->pose.frontier?devil->pose.frontier:0x306528;
            return status;
        }
    }
    int original=0;
    const gh_actor_motion_status status=gh_enemy_devil_finish_002055b8(
        &devil->finish,&devil->pose,b->node_names,&b->shapes,&original);
    if(status||!original){
        *frontier=devil->finish.frontier?devil->finish.frontier:0x14b730;
        return status?status:GH_ACTOR_MOTION_ARGUMENT;
    }
    devil->live=1;
    return GH_ACTOR_MOTION_OK;
}

static uint32_t object_word(const uint8_t *);
static void retire_put_word(uint8_t *,uint32_t);

gh_actor_motion_status gh_enemy_ems_devil_move_00212c08(gh_enemy_ems *owner,uint32_t handle,
    gh_game_devil_camera *camera,gh_camera_follow *follow,uint32_t *frontier)
{
    if(!owner||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x212c08;
    ems_devil *devil = devil_by_handle(owner, handle);
    if (!devil || !devil->live || !devil_registered(devil))
        return GH_ACTOR_MOTION_ARGUMENT;
    gh_enemy_entry *entry=&devil->factory.entry;
    const gh_enemy_actor_bindings *b=&owner->bindings->actor;
    uint8_t *p=entry->object.view.bytes;
    /* 212CCC selects the common 1D08/1D0C wake for 220 through 222.
     * The alternate rise below still needs its own entry proof. */
    const unsigned dep = object_word(p + 0x564);
    /*212CCC dispatches221/222 to the same1D08 wake. The shared
     *registered transform request already restricts zero-flag births
     *to their certified native25E790 rooms (including R804/R504). */
    const int r200_wake =
        entry->b.work && gh_enemy220_transform_request(&entry->request, entry->b.work->room) &&
        (dep == 0x221 || dep == 0x222) && dep == entry->request.dependency_kind && !entry->request.flags &&
        gh_enemy_entry_has_registered_transform_resource(entry) && !devil->rise_stage && !p[0x2f4] &&
        p[0x2f5] == 4 && p[0x2f6] <= 1;
    if ((dep != 0x220 && !r200_wake) || !b->canonical_rate)
      return GH_ACTOR_MOTION_UNSUPPORTED;
    if(devil->move.devil_wake_stage||(!devil->rise_stage&&!p[0x2f4]&&p[0x2f5]==4&&p[0x2f6]<=1)){
        const gh_actor_motion_status status=gh_enemy_devil_wake_00212c08(&devil->move);
        *frontier=status?(devil->move.frontier?devil->move.frontier:0x212c08):0;
        return status;
    }
    if(devil->rise_stage<2||devil->rise_stage>3){
        if(p[0x2f4]||p[0x2f5]!=4||(p[0x2f6]!=2&&p[0x2f6]!=3))
            return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    gh_actor_motion *motion=&devil->initialize.motion.motion;
    if(p[0x2f6]==2){
        const gh_object_view *resource=&entry->resource;
        *frontier=0x2a8578;
        if(!resource->bytes||!resource->file_extent_known||resource->file_extent<0x1d80||
           resource->file_extent>resource->size)return GH_ACTOR_MOTION_BOUNDS;
        gh_actor_motion_call *call=&devil->rise_clip;
        if(!call->stage){
            gh_actor_motion_bindings bindings=motion->b;
            bindings.effect=b->effect;
            bindings.context=b->effect_context;
            const gh_actor_motion_status status=gh_actor_motion_call_open_parameters_002a8578(
                call,motion,&bindings,object_word(resource->bytes+0x1d78),
                object_word(resource->bytes+0x1d7c),0,0,p[0x17c3]?2:0,1);
            if(status){if(call->frontier)*frontier=call->frontier;return status;}
        }
        const gh_actor_motion_status status=gh_actor_motion_call_step_002a8578(call);
        if(status){if(call->frontier)*frontier=call->frontier;return status;}
        p[0x616]=1;
        p[0x2f6]=3;
    }
    uint32_t pc=0;
    if(devil->rise_stage==0){
        *frontier=0x138e38;
        if(!camera)return GH_ACTOR_MOTION_UNSUPPORTED;
        const gh_camera_status status=gh_game_devil_camera_bind_00138e38(camera,
            b->entry.init,&entry->initialize.model.model,frontier);
        if(status)return status==GH_CAMERA_BUSY?GH_ACTOR_MOTION_BUSY:GH_ACTOR_MOTION_UNSUPPORTED;
        retire_put_word(p+0x54c,0x40400000);
        devil->rise_stage=1;
    }
    if(devil->rise_stage==1){
        int ended=0;
        const gh_actor_motion_status status=gh_actor_motion_step_00157c18(motion,
            *b->canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        if(status){*frontier=pc?pc:0x157c18;return status;}
        devil->rise_stage=ended?4:2;
    }
    if(devil->rise_stage==4){
        *frontier=0x124f60;
        if(!camera)return GH_ACTOR_MOTION_UNSUPPORTED;
        const gh_camera_status status=gh_game_devil_camera_restore_00124f60(camera,follow,
            b->entry.init,frontier);
        if(status)return status==GH_CAMERA_BUSY?GH_ACTOR_MOTION_BUSY:GH_ACTOR_MOTION_UNSUPPORTED;
        devil->rise_stage=5;
    }
    if(devil->rise_stage==5){
        const gh_actor_motion_status status=gh_enemy_devil_choose_rise_002705d8(&devil->move);
        if(status){*frontier=devil->move.frontier?devil->move.frontier:0x2705d8;return status;}
        p[0x616]=0;
        devil->rise_stage=2;
    }
    if(devil->rise_stage==2){
        if(gh_player_root_rotation_0014f9f0(&entry->object.view,b->entry.work,
            GH_STATIC_BINARY32_REFERENCE,&pc)){
            *frontier=pc?pc:0x14f9f0;
            return GH_ACTOR_MOTION_UNSUPPORTED;
        }
        devil->rise_stage=3;
    }
    if(gh_player_root_translation_0014f928(&entry->object.view,b->entry.work,
        GH_STATIC_BINARY32_REFERENCE,&pc)){
        *frontier=pc?pc:0x14f928;
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    devil->rise_stage=0;
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

typedef struct {
    gh_enemy_ems *ems;
    uint32_t handle;
    gh_game_devil_camera *camera;
    gh_camera_follow *follow;
    gh_object_opacity_environment *opacity;
} devil_move_context;

static gh_actor_motion_status devil_selector(void *context,uint32_t *frontier)
{
    devil_move_context *b=context;
    const gh_actor_motion_status status=gh_enemy_ems_devil_move_00212c08(
        b->ems,b->handle,b->camera,b->follow,frontier);
    if(!status){
        if(b->opacity->init->active_camera==&b->camera->identity)
            b->opacity->camera=&b->camera->camera;
        else if(b->follow&&b->follow->camera&&
            b->opacity->init->active_camera==b->follow->camera->identity)
            b->opacity->camera=b->follow->camera;
    }
    return status;
}

gh_actor_motion_status gh_enemy_ems_devil_bind_scene_jump(gh_enemy_ems *owner,uint32_t handle,
    gh_scene_at_manager *at,const gh_bundle *room)
{
    if(!owner||owner->running||owner->closing||!at||!at->ready||!room||!room->bytes||!room->count)
        return GH_ACTOR_MOTION_ARGUMENT;
    ems_devil *devil = devil_by_handle(owner, handle);
    if (!devil || !devil->live || !devil_registered(devil))
        return GH_ACTOR_MOTION_ARGUMENT;
    gh_enemy202_move *move=&devil->move;
    /* Same next-invocation reset as the normal step, before binding. A paused
     * Move retains its captured bundle and rejects a different room owner. */
    if(move->original_returned)*move=(gh_enemy202_move){0};
    return gh_enemy202_move_bind_scene_jump(move,at,room);
}

gh_actor_motion_status gh_enemy_ems_devil_step_00208be0(gh_enemy_ems *owner,uint32_t handle,
    gh_game_devil_camera *camera,gh_camera_follow *follow,gh_object_opacity_environment *opacity,
    const gh_scene_nearcheck *navigation,const gh_effect_create_bindings *effects,const gh_title_player_view *player,const void *elf,
    size_t elf_bytes,uint32_t *frontier)
{
    if(!owner||!camera||!opacity||!effects||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x208be0;
    ems_devil *devil = devil_by_handle(owner, handle);
    if (!devil || !devil->live || !devil_registered(devil))
        return GH_ACTOR_MOTION_ARGUMENT;
    const gh_enemy_move_actor runtime={&devil->factory.entry,&owner->bindings->actor,
        &devil->finish.nodes,&devil->finish.hitareas,&devil->initialize.motion.motion,&devil->finish.timers};
    gh_enemy202_move *move=&devil->move;
    if(move->original_returned)*move=(gh_enemy202_move){0};
    move->projectile_factory=owner->bindings->projectile_factory;
    move->devil_item_spawn=owner->bindings->devil_item_spawn;
    move->devil_item_context=owner->bindings->devil_item_context;
    move->devil_release=owner->bindings->devil_release;
    move->devil_release_context=owner->bindings->devil_release_context;
    move->devil_player_grab=owner->bindings->devil_player_grab;
    move->devil_grab_context=owner->bindings->devil_grab_context;
    move->grab_buttons=owner->bindings->action_buttons;
    move->impact_bindings=*effects;
    move->opacity=opacity;
    move->navigation=navigation;
    /* PL00 construction publishes a NULL auxiliary actor at +698.
     * Nonzero references require the original typed owner. */
    if(!move->stage&&player&&player->bytes&&player->size>=0x69c&&
       !object_word(player->bytes+0x698)){
        const gh_actor_motion_status status=gh_enemy202_move_bind_player_aux_698(move,NULL);
        if(status)return status;
    }
    devil_move_context context={owner,handle,camera,follow,opacity};
    move->devil_selector=devil_selector;
    move->devil_selector_context=&context;
    gh_actor_motion_status status=gh_enemy_devil_move_00208be0(move,&runtime,player,elf,elf_bytes);
    move->devil_selector_context=NULL;
    *frontier=status?(move->frontier?move->frontier:0x208be0):0;
    if(!status&&!move->original_returned){*frontier=0x208be0;return GH_ACTOR_MOTION_UNSUPPORTED;}
    return status;
}

gh_actor_motion_status gh_enemy_ems_abort_devil_native(gh_enemy_ems *owner,uint32_t *frontier)
{
    if(!owner||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    /* Newest first. Keep the current node linked if a borrower suspends cleanup. */
    while (owner->devils) {
    ems_devil *devil = owner->devils;
    gh_enemy_entry *entry=&devil->factory.entry;
    if(entry->initialize.model.model.sound_borrowers){*frontier=0x2ce488;return GH_ACTOR_MOTION_BUSY;}
    if(devil->pose.spawn_effect.owner&&devil->pose.spawn_effect.owner->native){
        *frontier=0x306200;
        return GH_ACTOR_MOTION_BUSY;
    }
    gh_actor_motion_status status=gh_enemy_hitareas_abort_prefix(&devil->finish.hitareas);
    if(status){*frontier=0x1fd580;return status;}
    status=gh_enemy_solids_abort_prefix(&devil->pose.solids);
    if(status){*frontier=0x1347e8;return status;}
    const gh_actor_model_status released=gh_enemy_devil_entry_abort_prefix(&devil->factory);
    if(released){*frontier=0x290770;return model_error(released);}
    owner->devils = devil->next;
    free(devil);
    }
    return GH_ACTOR_MOTION_OK;
}

gh_game_title_player *gh_enemy_ems_lookup(const gh_enemy_ems *owner,uint32_t handle)
{
    if(!owner||!handle||owner->running||owner->closing)return NULL;
    ems_devil *devil = devil_by_handle(owner, handle);
    if (devil && devil->live && devil_registered(devil)) return &devil->factory.entry.object;
    for(unsigned i=0;i<EMS_ROWS;i++){
        const ems_entry *entry=&owner->entries[i];
        if(entry->entered&&entry->handle==handle&&actor_registered(owner,entry))return entry->actor;
    }
    return NULL;
}

gh_scene_placement_status gh_enemy_ems_handle_for_actor(const gh_enemy_ems *owner,
    const gh_game_title_player *actor,uint32_t *handle)
{
    if(!actor||!handle)return GH_PLACE_ARGUMENT;
    *handle=0;
    if(!owner||owner->running||owner->closing)return GH_PLACE_OK;
    const ems_devil *devil = devil_by_view(owner, &actor->view);
    if (devil && devil->live) {
      if (!devil_registered(devil))
        return GH_PLACE_BUSY;
      *handle = devil->factory.entry.handle;
      return GH_PLACE_OK;
    }
    for(unsigned i=0;i<EMS_ROWS;i++){
        const ems_entry *entry=&owner->entries[i];
        if(!entry->entered||entry->actor!=actor)continue;
        if(!actor_registered(owner,entry))return GH_PLACE_BUSY;
        *handle=entry->handle;
        break;
    }
    return GH_PLACE_OK;
}

static int escape_page(const gh_enemy_ems *owner)
{
 return owner&&owner->bindings&&owner->room&&owner->room->record&&
    owner->bindings->actor.entry.work&&
    owner->room->record->room==owner->bindings->actor.entry.work->room&&!owner->running&&!owner->closing&&
    owner->page==owner->room->active&&valid_page(owner->room);
}
int gh_enemy_ems_begin_em27_escape(gh_enemy_ems *owner,uint32_t handle,
 const gh_title_player_view *attacker,const gh_title_player_view *player)
{
 if(!escape_page(owner)||!player||!player->bytes||player->size<=0x2f6)return 0;
 gh_enemy_ems_live live={0};
 if(gh_enemy_ems_live_at(owner,handle,&live)||!live.enemy202||!live.actor||!live.model||
    attacker!=&live.actor->view||live.physical_row>=owner->page[8]||
    !gh_enemy_entry_model_is_registered(live.model))return 0;
 const gh_enemy_entry *entry=&live.enemy202->entry;
 const gh_enemy_request *r=&entry->request;
 const uint8_t *a=attacker->bytes,*row=owner->page+12+live.physical_row*24;
 const int card=gh_effect_registered_r101_em27_short_owner(live.model,attacker);
 const int canonical=gh_enemy_ems_default_short_grab_model(owner,attacker)==live.model;
 const int stage7_short=canonical&&live.model->motion_owner&&
   gh_stage7_em24_short_binding(&live.model->motion_owner->b);
 const int r201_short=canonical&&live.model->motion_owner&&
   gh_r201_wave_grab_resource(&live.model->motion_owner->b)==1u;
 const int r408_short=canonical&&gh_r408_bridge_short_lender(live.model);
 const int exchanged=owner->room->record->room==0x105&&gh_enemy_entry_model_is_r105_em27(live.model);
 /* TXE0 keeps the registered EM04 MD0 resource, including the shared
  * 518 hold and 538 player escape. Its RoomSave kind remains 204. */
 const int balcony=gh_enemy_entry_model_is_r103_balcony(live.model);
 const gh_actor_motion *motion=live.model->motion_owner;
 const gh_actor_motion_invocation *call=motion?&motion->original_call:NULL;
 const int same_source=owner->escape_source.player==player&&owner->escape_source.handle==handle&&
    owner->escape_source.registry_owner==entry&&owner->escape_source.page==owner->page&&
    owner->escape_source.row==live.physical_row;
 if (!a || attacker->size <= 0x1650 || attacker->original_vtable214 != 0x4479c8 ||
     entry != live.model->enemy_entry || entry->handle != handle ||
     entry->b.init != owner->bindings->actor.entry.init ||
     r->object_kind != (r408_short     ? 0x20au
                        : r201_short   ? 0x208u
                        : stage7_short ? (entry->b.work->room == 0x700   ? 0x276u
                                          : entry->b.work->room == 0x701 ? 0x21du
                                                                         : 0x21eu)
                        : balcony      ? 0x204u
                                       : 0x202u) ||
     r->dependency_kind != (r408_short     ? 0x240u
                            : r201_short   ? entry->request.dependency_kind
                            : stage7_short ? 0x224u
                                           : 0x200u) ||
     (!canonical && !exchanged && !balcony &&
      (owner->room->record->room != 0x101 ||
       (!card && (r->appearance != 6 || (r->entry_number != 30 && r->entry_number != 38))))) ||
     object_word(a + 0x564) != (r408_short     ? 0x240u
                                : r201_short   ? entry->request.dependency_kind
                                : stage7_short ? 0x224u
                                : canonical    ? 0x200u
                                               : 0x227u) ||
     (a[0x640] | (unsigned)a[0x641] << 8) != r->entry_number || a[0x1650] != r->appearance ||
     a[0x2f4] != 1 || a[0x2f5] != 0x1d || a[0x2f7] != 1 || (row[0x14] && !same_source) ||
     row[0x13] != r->entry_number || row[0x10] != r->appearance || row[0x11] != 0 ||
     row[0x12] != ((r408_short || stage7_short || r201_short) ? (r->object_kind & 0xffu)
                   : balcony                                  ? 4u
                                                              : 2u))
   return 0;
 if((canonical||exchanged||balcony)&&(!motion||!motion->bound||!motion->complete||!motion->sequence_valid||
    !entry->resource.bytes||!entry->resource.file_extent_known||entry->resource.file_extent<0x540||
    entry->resource.file_extent>entry->resource.size||motion->b.model!=live.model||
    motion->b.work!=entry->b.work||motion->b.resource!=entry->resource.bytes||
    motion->b.resource_bytes!=entry->resource.file_extent||
    ((exchanged||balcony)&&(!gh_em27_hold_sample(motion,a)||motion->b.borrowed_resource_owner||
       motion->b.borrowed_resource_handle||motion->b.borrowed_resource_entry||
       motion->b.borrowed_resource_pools||motion->b.borrowed_resource_snapshot_known))||
    motion->motion.bytes!=entry->resource.bytes||motion->motion.size!=entry->resource.file_extent||
    motion->motion.offset!=object_word(entry->resource.bytes+0x518)||
    motion->sequence_offset!=object_word(entry->resource.bytes+0x51c)||
    motion->start_frame_bits||motion->blend_frames||motion->flags||
    !call->complete||call->model!=live.model||call->work!=entry->b.work||
    call->resource!=entry->resource.bytes||call->resource_bytes!=entry->resource.file_extent||
    call->motion_offset!=motion->motion.offset||call->candidate_offset!=motion->sequence_offset||
    call->start_frame_bits||call->blend_frames||call->flags||call->release_previous!=(unsigned)(canonical||balcony)||
    (int16_t)(object_word(a+0x568)&0xffffu)>=1||!(object_word(a+0x3ac)&0x10u)||
    !((player->bytes[0x2f4]==1&&player->bytes[0x2f5]==0xa)||
      (same_source&&!player->bytes[0x2f4]&&player->bytes[0x2f5]==0x39))))return 0;
 if(owner->escape_source.player&&(owner->escape_source.player!=player||
    (player->bytes[0x2f4]==0&&player->bytes[0x2f5]==0x39&&owner->escape_source.handle!=handle)))return 0;
 owner->escape_source.player=player;
 owner->escape_source.registry_owner=entry;
 owner->escape_source.page=owner->page;
 owner->escape_source.handle=handle;
 owner->escape_source.row=live.physical_row;
 owner->escape_source.stamp=(uint8_t)r->entry_number;
 owner->escape_source.appearance=r->appearance;
 owner->escape_source.retired=0;
 owner->escape_source.resource=entry->resource;
 owner->escape_motion.player=player;
 owner->escape_motion.handle=handle;
 owner->escape_motion.resource=entry->resource;
 return 1;
}

static int escape_resource_current(const gh_enemy_ems *owner,unsigned kind)
{
 const gh_object_view *r=&owner->escape_source.resource;
 return r->kind==kind&&r->bytes&&r->file_extent_known&&r->file_extent>=0x540&&
    r->file_extent<=r->size&&r->source.owner&&
    !gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent);
}

/* Original 117760 skips every attacker read when timer56E is zero.  This
 * authenticates the already borrowed clip independently of an actor slot.  It
 * is a source witness, not a new owning reference or a motion rebind. */
int gh_enemy_ems_em27_escape_motion(const gh_enemy_ems *owner,uint32_t handle,
 const gh_title_player_view *player,const gh_object_view **resource)
{
 if(resource)*resource=NULL;
 if(!owner||owner->closing||!player||!handle||
    owner->escape_motion.player!=player||owner->escape_motion.handle!=handle||
    !player->bytes||player->size<=0x56f||player->bytes[0x2f4]||
    player->bytes[0x2f5]!=0x39||player->bytes[0x2f6]!=1||
    player->bytes[0x56e]||player->bytes[0x56f])return 0;
 const gh_object_view *r=&owner->escape_motion.resource;
 /*The21D/21E witness is issued only by the authenticated EM24 begin
  *above; its captured resource generation remains checked independently. */
 if ((r->kind != 0x202 && r->kind != 0x204 && r->kind != 0x21d && r->kind != 0x21e &&
      !(r->kind == 0x208 && owner->room && owner->room->record && owner->room->record->room == 0x201 &&
        r->file_extent == 4093120u)) ||
     !r->bytes || !r->file_extent_known || r->file_extent < 0x540 || r->file_extent > r->size ||
     !r->source.owner ||
     gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
   return -1;
 if(resource)*resource=r;
 return 1;
}

static int escape_lender_matches(const gh_enemy_ems *owner,uint32_t handle,
 const gh_title_player_view *player,const gh_title_player_view *attacker,
 const gh_object_view *resource)
{
  if (!escape_page(owner) || !player || !attacker || !resource || !handle ||
      owner->escape_source.player != player || owner->escape_source.handle != handle ||
      owner->escape_source.retired || !owner->escape_source.registry_owner ||
      owner->escape_source.page != owner->page || owner->escape_source.row >= owner->page[8] ||
      !player->bytes || player->size <= 0x2f6 || player->bytes[0x2f4] || player->bytes[0x2f5] != 0x39 ||
      player->bytes[0x2f6] > 1)
    return 0;
  const unsigned captured_kind = owner->escape_source.resource.kind;
  if (!escape_resource_current(owner, 0x202) &&
      !(((captured_kind == 0x21d && owner->room->record->room == 0x701) ||
         (captured_kind == 0x21e && owner->room->record->room == 0x702) ||
         (captured_kind == 0x208 && owner->room->record->room == 0x201&&owner->escape_source.resource.file_extent==4093120u)) &&
        escape_resource_current(owner, captured_kind)))
    return 0;
  const gh_object_view *r = &owner->escape_source.resource;
  if (resource->bytes != r->bytes || resource->size != r->size || resource->kind != r->kind ||
      !resource->file_extent_known || resource->file_extent != r->file_extent ||
      resource->source.owner != r->source.owner ||
      resource->source.owner_identity != r->source.owner_identity ||
      resource->source.generation != r->source.generation)
    return 0;
  return 1;
}

int gh_enemy_ems_r105_escape(gh_enemy_ems *owner,uint32_t handle,
 const gh_title_player_view *player,const gh_title_player_view *attacker,
 const gh_object_view *resource)
{
 if(!escape_lender_matches(owner,handle,player,attacker,resource)||owner->room->record->room!=0x105)return 0;
 gh_enemy_ems_live live={0};
 return !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202&&live.actor&&
    live.physical_row==owner->escape_source.row&&attacker==&live.actor->view&&
    owner->escape_source.registry_owner==&live.enemy202->entry&&
    live.enemy202->entry.resource.bytes==resource->bytes&&
    live.enemy202->entry.resource.source.generation==resource->source.generation&&
    gh_enemy_entry_model_is_r105_em27(live.model);
}

int gh_enemy_ems_unlinked_em27_escape(const gh_enemy_ems *owner,uint32_t handle,
 const gh_title_player_view *player,const gh_title_player_view *attacker,
 const gh_object_view *resource)
{
 if(!escape_lender_matches(owner,handle,player,attacker,resource)||player->bytes[0x2f6]!=1)return 0;
 const gh_object_view *r=&owner->escape_source.resource;
 const ems_entry *slot=&owner->entries[owner->escape_source.row];
 if(!slot->entered||!slot->enemy202||slot->handle!=handle||
    slot->registry_owner!=owner->escape_source.registry_owner||!actor_registered(owner,slot)||
    attacker!=&slot->actor->view)return 0;
 const gh_enemy_entry *entry=&slot->enemy202->entry;
 const gh_actor_model *model=&entry->initialize.model.model;
 const uint8_t *row=owner->page+12+owner->escape_source.row*24;
 size_t allocated=0;
 return entry==owner->escape_source.registry_owner&&!entry->published&&entry->handle==handle&&
    entry->object.allocation_domain==GH_PLAYER_ALLOCATION_DEFAULT_HEAP&&
    entry->object.allocation.pointer==attacker->bytes&&entry->object.allocation.owner&&
    !gh_heap_allocation_bytes(entry->object.allocation.owner,entry->object.allocation,&allocated)&&
    allocated>=attacker->size&&model->native_identity==model&&model->bound&&model->ready&&
    model->parts_ready&&model->enemy_entry==entry&&model->root.bytes==attacker->bytes&&
    entry->resource.bytes==r->bytes&&entry->resource.file_extent==r->file_extent&&
    row[0x14]==1&&row[0x13]==owner->escape_source.stamp&&
    row[0x10]==owner->escape_source.appearance&&!row[0x11]&&row[0x12]==(r->kind&0xffu);
}

int gh_enemy_ems_retired_em27_escape(const gh_enemy_ems *owner,uint32_t handle,
 const gh_title_player_view *player)
{
 if(!escape_page(owner)||!player||owner->escape_source.player!=player||!handle||
    owner->escape_source.handle!=handle||!owner->escape_source.retired||
    owner->escape_source.registry_owner||owner->escape_source.page!=owner->page||
    owner->escape_source.row>=owner->page[8]||!player->bytes||player->size<=0x2f6||
    player->bytes[0x2f4]||player->bytes[0x2f5]!=0x39||player->bytes[0x2f6]!=1)return 0;
 /* The R103 lender retires before PL00 completes 538. 117760 no
  * longer reads +694 at timer zero. Only the original borrowed EM04
  * and its retired RoomSave row can authorize this continuation. */
 const gh_object_view *r=&owner->escape_source.resource;
 const int balcony=r->kind==0x204;
 const int stage7_short=(r->kind==0x21d&&owner->room->record->room==0x701)||
    (r->kind==0x21e&&owner->room->record->room==0x702)||
    (r->kind==0x276&&owner->room->record->room==0x700);
 const int r201_short=r->kind==0x208&&owner->room->record->room==0x201&&r->file_extent==4093120u;
 if(!escape_resource_current(owner,(stage7_short||r201_short)?r->kind:balcony?0x204:0x202))return 0;
 if(balcony){
    const gh_object_view *clip=NULL;
    if(owner->room->record->room!=0x103||
       (owner->escape_source.stamp!=8&&owner->escape_source.stamp!=9)||
       gh_enemy_ems_em27_escape_motion(owner,handle,player,&clip)!=1||
       clip->bytes!=r->bytes||clip->size!=r->size||clip->file_extent!=r->file_extent||
       clip->kind!=r->kind||clip->source.owner!=r->source.owner||
       clip->source.owner_identity!=r->source.owner_identity||
       clip->source.generation!=r->source.generation)return 0;
 }
 const unsigned i=owner->escape_source.row;
 const ems_entry *entry=&owner->entries[i];
 const uint8_t *row=owner->page+12+i*24;
 return !entry->entered&&!entry->actor&&!entry->handle&&!entry->registry_owner&&
    !entry->enemy202&&!entry->enemy2a2&&!entry->enemy2ad&&row[0x14]==1&&
    row[0x13]==owner->escape_source.stamp&&row[0x10]==owner->escape_source.appearance&&!row[0x11]&&
    row[0x12]==((stage7_short||r201_short)?(r->kind&0xffu):balcony?4u:2u);
}
void gh_enemy_ems_end_em27_escape(gh_enemy_ems *owner,const gh_title_player_view *player)
{
 if(owner&&owner->escape_source.player==player)
  memset(&owner->escape_source,0,sizeof(owner->escape_source));
 if(owner&&owner->escape_motion.player==player)
  memset(&owner->escape_motion,0,sizeof(owner->escape_motion));
}

gh_scene_placement_status gh_enemy_ems_live_at(gh_enemy_ems *owner,uint32_t handle,
    gh_enemy_ems_live *out)
{
    if(!out||!handle)return GH_PLACE_ARGUMENT;
    *out=(gh_enemy_ems_live){0};
    if(!owner||owner->running||owner->closing)return GH_PLACE_OK;
    ems_devil *devil = devil_by_handle(owner, handle);
    if (devil && devil->live) {
        gh_enemy_entry *actor=&devil->factory.entry;
        if(!devil_registered(devil)){
            /* 290770 unlinks cEms before 30F8B0 destroys the registered cObj. */
            void *registered=NULL;
            if(actor->published||!actor->object.view.bytes||actor->object.view.size<0x300||
               !(object_word(actor->object.view.bytes+0x250)&0x80000000u)||
               gh_room_object_lookup(actor->b.pools,handle,GH_ROOM_OBJECT_ENEMY,actor,&registered)||
               registered!=&actor->object)return GH_PLACE_BUSY;
        }
        out->actor=&actor->object;
        out->model=&devil->factory.entry.initialize.model.model;
        out->shadow=&devil->pose.shadow.shadow;
        out->marker_id=&devil->initialize.tail.base.cockpit_base;
        out->devil=1;
        out->move202=&devil->move; /* Same shared Move, not an enemy202 cast. */
        out->devil_motion=&devil->initialize.motion.motion;
        out->devil_entry=actor;
        out->devil_hitareas=&devil->finish.hitareas;
        out->devil_solids=&devil->pose.solids;
        out->init=devil->factory.entry.b.init;
        out->physical_row=EMS_ROWS;
        return GH_PLACE_OK;
    }
    for(unsigned i=0;i<EMS_ROWS;i++){
        ems_entry *entry=&owner->entries[i];
        if(!entry->entered||entry->handle!=handle)continue;
        if(!actor_registered(owner,entry))return GH_PLACE_BUSY;
        out->actor=entry->actor;
        out->physical_row=i;
        if(entry->enemy202){
            out->model=&entry->enemy202->entry.initialize.model.model;
            out->shadow=&entry->enemy202->shadow.shadow;
            out->enemy202=entry->enemy202;
            out->move202=&entry->move202;
            out->marker_id=&entry->enemy202->tail.base.cockpit_base;
        }else if(entry->enemy2a2){
            out->model=&entry->enemy2a2->init.prefix.model.model;
            out->shadow=&entry->enemy2a2->init.pose.shadow;
            out->enemy2a2=&entry->enemy2a2->init;
            out->marker_id=&entry->enemy2a2->init.prefix.base.cockpit_base;
            out->other_move=&entry->other_move;
        } else if (entry->enemy3031) {
          out->enemy3031 = entry->enemy3031;
          out->model = &entry->enemy3031->model.model;
          out->init = entry->enemy3031->entry.b.init;
          out->solids = owner->bindings->actor.solids;
          out->marker_id = &entry->enemy3031->base.cockpit_base;
        } else if (entry->enemy2ad) {
          out->enemy2ad = &entry->enemy2ad->tail;
          out->init = entry->enemy2ad->entry.b.init;
          out->solids = owner->bindings->actor.solids;
          out->model = &entry->enemy2ad->init.model.model;
          out->shadow = &entry->enemy2ad->tail.shadow;
          out->marker_id = &entry->enemy2ad->init.base.cockpit_base;
        }
        return out->model?GH_PLACE_OK:GH_PLACE_UNSUPPORTED;
    }
    for(unsigned i=0;i<EMS_ROWS;i++){
        ems_entry *entry=&owner->entries[i];
        gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon_runtime_at(&entry->retiring_weapon,handle);
        if(!held)held=gh_enemy_timers_loose_weapon_runtime_at(&entry->retiring_weapon,handle);
        if(!held&&entry->entered&&entry->enemy202&&actor_registered(owner,entry)){
            held=gh_enemy_timers_held_weapon_runtime_at(&entry->enemy202->timers,handle);
            if(!held)held=gh_enemy_timers_loose_weapon_runtime_at(&entry->enemy202->timers,handle);
        }
        if(!held||!held->weapon||held->weapon->handle!=handle)continue;
        void *registered=NULL;
        if(gh_room_object_lookup(owner->bindings->actor.entry.pools,handle,GH_ROOM_OBJECT_ENEMY_WEAPON,
            held->weapon,&registered)||registered!=&held->weapon->object)return GH_PLACE_BUSY;
        out->actor=&held->weapon->object;
        out->model=&held->model;
        out->physical_row=i;
        out->held_weapon=1;
        out->weapon=held;
        out->other_move=&entry->other_move;
        return GH_PLACE_OK;
    }
    return GH_PLACE_OK;
}

gh_actor_motion_status gh_enemy_ems_pickup_0026ab20(gh_enemy_ems *owner,gh_enemy_actor *actor,uint32_t handle)
{
 if(!owner||!actor||!handle)return GH_ACTOR_MOTION_ARGUMENT;
 gh_enemy_ems_live receiver,weapon;
 gh_enemy_timers *to=&actor->timers;
 to->frontier=0x26ab20;
 if(gh_enemy_ems_live_at(owner,actor->entry.handle,&receiver)||receiver.enemy202!=actor||
    gh_enemy_ems_live_at(owner,handle,&weapon)||!weapon.held_weapon||!weapon.weapon||
    weapon.physical_row>=EMS_ROWS||receiver.physical_row>=EMS_ROWS)return GH_ACTOR_MOTION_UNSUPPORTED;
 ems_entry *row=owner->entries+weapon.physical_row;
 ems_entry *target=owner->entries+receiver.physical_row;
 /* MD4 only reclaims its own exact live hand weapon. Keep361's original
  * cross-identity/retired-row transfer contract below unchanged. */
 if (weapon.weapon->weapon && gh_em02_hand_weapon(weapon.weapon->weapon->kind)) {
   if (row != target || target->enemy202 != actor || target->retiring_weapon.loose ||
       target->retiring_weapon.held || (target->other_move.stage && !target->other_move.original_returned))
     return GH_ACTOR_MOTION_UNSUPPORTED;
   if (!to->held) {
     if (gh_enemy_timers_loose_weapon_runtime_at(to, handle) != weapon.weapon ||
         !gh_registered_em02_loose(&actor->entry, weapon.weapon))
       return GH_ACTOR_MOTION_UNSUPPORTED;
   } else if (gh_enemy_timers_held_weapon_runtime_at(to, handle) != weapon.weapon)
     return GH_ACTOR_MOTION_BUSY;
   return gh_enemy_timers_pickup_loose(to, &actor->entry, to, handle, actor->b.actors,
                                       actor->b.weapon_scroll);
 }
 gh_enemy_timers *from=NULL;
 if(!to->held){
    /* A loose weapon can outlive the EMS row that published it. */
    if(row==target||target->retiring_weapon.loose||target->retiring_weapon.held||
       (row->other_move.stage&&!row->other_move.original_returned)||
       (target->other_move.stage&&!target->other_move.original_returned))return GH_ACTOR_MOTION_BUSY;
    if(row->retiring_weapon.loose)from=&row->retiring_weapon;
    else if(row->enemy202&&gh_registered_em03_loose361(&row->enemy202->entry,weapon.weapon))
       from=&row->enemy202->timers;
    if(!from||gh_enemy_timers_loose_weapon_runtime_at(from,handle)!=weapon.weapon)return GH_ACTOR_MOTION_UNSUPPORTED;
 }else if(row!=target||gh_enemy_timers_held_weapon_runtime(to)!=weapon.weapon)return GH_ACTOR_MOTION_BUSY;
 return gh_enemy_timers_pickup_loose(to,&actor->entry,from,handle,actor->b.actors,actor->b.weapon_scroll);
}

int gh_enemy_ems_registered_weapon_view(gh_enemy_ems *owner,uint32_t handle,
    const gh_title_player_view *view)
{
    gh_enemy_ems_live live={0};
    return view&&view->bytes&&!gh_enemy_ems_live_at(owner,handle,&live)&&
        live.held_weapon&&live.actor&&live.weapon&&live.physical_row<EMS_ROWS&&
        live.actor->view.bytes==view->bytes&&live.actor->view.size==view->size;
}

const gh_enemy_weapon_init *gh_enemy_ems_held_weapon(const gh_enemy_ems *owner,
    uint32_t enemy_handle,uint32_t weapon_handle)
{
    if(!owner||(!enemy_handle&&!weapon_handle)||owner->running||owner->closing)return NULL;
    for(unsigned i=0;i<EMS_ROWS;i++){
        const ems_entry *entry=&owner->entries[i];
        if(!entry->enemy202||!entry->entered||!actor_registered(owner,entry)||
            (enemy_handle&&entry->handle!=enemy_handle))continue;
        const gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon(&entry->enemy202->timers);
        if(held&&(!weapon_handle||held->weapon->handle==weapon_handle))return held;
    }
    return NULL;
}

gh_actor_motion_status gh_enemy_manager_get_00290868(const gh_game_init_state *manager,
    uint8_t number,gh_game_title_player **actor)
{
    if(!manager||!actor)return GH_ACTOR_MOTION_ARGUMENT;
    *actor=NULL;
    if(number==UINT8_MAX||!manager->enemy_top)return GH_ACTOR_MOTION_OK;

    unsigned index=EMS_ROWS;
    for(unsigned i=0;i<EMS_ROWS;i++)
        if(manager->enemy_top==manager->enemies+i*20){index=i;break;}
    uint64_t visited=0;
    while(index!=UINT8_MAX){
        if(index>=EMS_ROWS||(visited&(UINT64_C(1)<<index)))return GH_ACTOR_MOTION_BUSY;
        visited|=UINT64_C(1)<<index;
        const uint8_t *record=manager->enemies+index*20;
        gh_game_title_player *object=manager->enemy_actors[index];
        if(record[16]!=1||!object||!object->view.bytes||object->view.size<0x642)
            return GH_ACTOR_MOTION_BUSY;
        const uint8_t *stamp=object->view.bytes+0x640;
        if((uint16_t)(stamp[0]|((uint16_t)stamp[1]<<8))==number){
            *actor=object;
            return GH_ACTOR_MOTION_OK;
        }
        index=manager->enemy_next[index];
    }
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy2a2_start_escape_00289028(gh_game_title_player *actor)
{
  if (!actor || !actor->view.bytes)
    return GH_ACTOR_MOTION_ARGUMENT;
  const gh_title_player_view *v = &actor->view;
  uint32_t vt, kind, flags;
  if (v->size < GH_EM2A2_BYTES || v->original_vtable214 != 0x448ca0 || v->original_kind4ac != 0x448a00)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  memcpy(&vt, v->bytes + 0x214, 4);
  memcpy(&kind, v->bytes + 0x4ac, 4);
  if (vt != 0x448ca0 || kind != 0x448a00)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  memcpy(&flags, v->bytes + 0x15b0, 4);
  flags |= 8u;
  memcpy(v->bytes + 0x15b0, &flags, 4);
  return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy2a2_goto_switch_00289480(gh_game_title_player *actor,
                                                        const float position[3])
{
  if (!actor || !actor->view.bytes || !position)
    return GH_ACTOR_MOTION_ARGUMENT;
  const gh_title_player_view *v = &actor->view;
  uint32_t vt, kind, flags;
  if (v->size < GH_EM2A2_BYTES || v->original_vtable214 != 0x448ca0 || v->original_kind4ac != 0x448a00)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  memcpy(&vt, v->bytes + 0x214, 4);
  memcpy(&kind, v->bytes + 0x4ac, 4);
  if (vt != 0x448ca0 || kind != 0x448a00)
    return GH_ACTOR_MOTION_UNSUPPORTED;
  if ((const void *)position != v->bytes + 0x15a0)
    memmove(v->bytes + 0x15a0, position, 12);
  memcpy(&flags, v->bytes + 0x15b0, 4);
  flags |= 0x80u;
  memcpy(v->bytes + 0x15b0, &flags, 4);
  return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy2a2_set_escape_position_00289038(gh_game_title_player *actor,
    const float position[4])
{
    if(!actor||!actor->view.bytes||!position)return GH_ACTOR_MOTION_ARGUMENT;
    if(actor->view.size<GH_EM2A2_BYTES||actor->view.original_vtable214!=0x448ca0)
        return GH_ACTOR_MOTION_UNSUPPORTED;
    uint8_t *destination=actor->view.bytes+0x1590;
    if((const void *)position!=destination)memmove(destination,position,3*sizeof(float));
    return GH_ACTOR_MOTION_OK;
}

static uint32_t object_word(const uint8_t *bytes)
{
    uint32_t value;
    memcpy(&value, bytes, sizeof(value));
    return value;
}

static int suspend_view(const gh_title_player_view *view, uint32_t vtable, size_t bytes)
{
    return view->bytes && view->size >= bytes && view->original_vtable214 == vtable &&
        object_word(view->bytes + 0x214) == vtable;
}

/* Actual 2A9350 and the own-object prefix of 275308. */
static void set_enemy_suspend_flags(const gh_title_player_view *view, int suspend)
{
    uint32_t flags = object_word(view->bytes + 0x250);
    flags = suspend ? flags | 0x8000u : flags & ~0x8000u;
    memcpy(view->bytes + 0x250, &flags, sizeof(flags));
    flags = object_word(view->bytes + 0x5a0);
    flags = suspend ? flags | 8u : flags & ~8u;
    memcpy(view->bytes + 0x5a0, &flags, sizeof(flags));
}

static gh_actor_motion_status set_ema202_suspend(const gh_title_player_view *view,
    const gh_enemy_weapon_init *held, gh_enemy_actor *aux_parent, int suspend, uint32_t *frontier)
{
    *frontier = 0x275308;
    if (!suspend_view(view, 0x4479c8, 0x1978))
        return GH_ACTOR_MOTION_UNSUPPORTED;
    static const uint16_t attachment_offsets[] = {
        0x6ec, 0x6f0, 0x6f8, 0x6fc, 0x700, 0x704, 0x708, 0x734, 0x6f4, 0x70c,
        0x1964, 0x196c, 0x1970, 0x1974, 0x740, 0x744, 0x748, 0x74c, 0x750
    };
    const gh_om_object *aux=gh_enemy_r506_37a_object(aux_parent);
    for (unsigned i = 0; i < sizeof(attachment_offsets) / sizeof(*attachment_offsets); ++i) {
        if(attachment_offsets[i]==0x708&&aux&&object_word(view->bytes+0x708)==aux->handle)continue;
        if (object_word(view->bytes + attachment_offsets[i])) {
            *frontier = 0x275384 + i * 0x20;
            return GH_ACTOR_MOTION_UNSUPPORTED;
        }
    }
    const gh_title_player_view *weapon = held ? &held->weapon->object.view : NULL;
    if (weapon && !suspend_view(weapon, 0x42aa98, 0x5a4)) {
        *frontier = 0x275384;
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    if(aux)set_enemy_suspend_flags(&aux->view,suspend);
    set_enemy_suspend_flags(view, suspend);
    if (weapon) set_enemy_suspend_flags(weapon, suspend);
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status set_entry_suspend(const ems_entry *entry, int suspend,
    uint32_t *frontier)
{
    const gh_title_player_view *view = &entry->actor->view;
    if (entry->enemy2a2 || entry->enemy2ad) {
        *frontier = 0x2a9350;
        /* EMA5 shares EMA2 storage. Its own VT 448E20 (+60/+64) also
         * dispatches 2A9350 with zero this adjustment. */
        const gh_enemy2a2_init *prefix = entry->enemy2a2 ? &entry->enemy2a2->init.prefix : NULL;
        const int ema5 = prefix && prefix->bindings.work &&
                         gh_enemy_ema5_is_entry(&prefix->request, prefix->bindings.work->room);
        if (ema5 && (prefix->root != view || prefix->model.model.root.bytes != view->bytes))
          return GH_ACTOR_MOTION_ARGUMENT;
        const uint32_t vtable = entry->enemy2ad ? 0x44a528 : ema5 ? 0x448e20 : 0x448ca0;
        if (!suspend_view(view, vtable, ema5 ? 0x1600 : 0x5a4))
          return GH_ACTOR_MOTION_ARGUMENT;
        set_enemy_suspend_flags(view, suspend);
        return GH_ACTOR_MOTION_OK;
    }
    /*294934 dispatches the registered actor's VT+60/64, not every
     *200..2FF kind to cEm00::275308. Both original EM30/31 VT slots
     *447BA0/447D48 select2A9350 with zero this-adjustment. */
    if (entry->enemy3031) {
      const unsigned kind = entry->enemy3031->entry.request.object_kind;
      *frontier = 0x2a9350;
      if (entry->actor != &entry->enemy3031->entry.object || (kind != 0x230 && kind != 0x231 && kind != 0x232) ||
          !suspend_view(view, kind == 0x230 ? 0x447ba0u : 0x447d48u, kind == 0x230 ? 0x1570u : 0x15b0u))
        return GH_ACTOR_MOTION_ARGUMENT;
      set_enemy_suspend_flags(view, suspend);
      return GH_ACTOR_MOTION_OK;
    }
    *frontier = 0x275308;
    if (!entry->enemy202) return GH_ACTOR_MOTION_UNSUPPORTED;
    return set_ema202_suspend(view, gh_enemy_timers_held_weapon(&entry->enemy202->timers),
        entry->enemy202, suspend, frontier);
}

static gh_actor_motion_status find_stamp_entry(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,uint8_t stamp,const ems_entry **entry,uint32_t *frontier)
{
    *entry=NULL;
    gh_game_title_player *actor;
    gh_actor_motion_status status=gh_enemy_manager_get_00290868(manager,stamp,&actor);
    if(status){*frontier=0x290868;return status;}
    if(!actor)return GH_ACTOR_MOTION_OK;
    if(!owner||owner->running||owner->closing||owner->bindings->actor.entry.init!=manager)
        return GH_ACTOR_MOTION_UNSUPPORTED;
    for(unsigned i=0;i<EMS_ROWS;i++){
        const ems_entry *candidate=&owner->entries[i];
        if(candidate->actor!=actor)continue;
        if(!candidate->entered||!actor_registered(owner,candidate))return GH_ACTOR_MOTION_UNSUPPORTED;
        *entry=candidate;
        return GH_ACTOR_MOTION_OK;
    }
    return GH_ACTOR_MOTION_UNSUPPORTED;
}

gh_actor_motion_status gh_enemy_ems_set_actor_suspend_00275308(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,const gh_game_title_player *actor,int suspend,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x275308;
    if(!manager||!actor||(suspend!=0&&suspend!=1))return GH_ACTOR_MOTION_ARGUMENT;
    if(!owner||owner->running||owner->closing||owner->bindings->actor.entry.init!=manager||
       actor->view.original_vtable214!=0x4479c8)return GH_ACTOR_MOTION_UNSUPPORTED;
    const ems_devil *devil = devil_by_view(owner, &actor->view);
    if (devil) {
        if(!devil->live||!devil_registered(devil))return GH_ACTOR_MOTION_BUSY;
        gh_actor_motion_status status=set_ema202_suspend(&actor->view,NULL,NULL,suspend,frontier);
        if(!status)*frontier=0;
        return status;
    }
    for(unsigned i=0;i<EMS_ROWS;++i){
        const ems_entry *entry=owner->entries+i;
        if(entry->actor!=actor)continue;
        if(!entry->entered||!actor_registered(owner,entry))return GH_ACTOR_MOTION_BUSY;
        gh_actor_motion_status status=set_entry_suspend(entry,suspend,frontier);
        if(!status)*frontier=0;
        return status;
    }
    return GH_ACTOR_MOTION_UNSUPPORTED;
}

gh_actor_motion_status gh_enemy_ems_set_stamp_suspend_00295bc0(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,uint8_t stamp,int suspend,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x295bc0;
    if(!manager||(suspend!=0&&suspend!=1))return GH_ACTOR_MOTION_ARGUMENT;
    const ems_entry *entry;
    gh_actor_motion_status status=find_stamp_entry(owner,manager,stamp,&entry,frontier);
    if(!status&&entry)status=set_entry_suspend(entry,suspend,frontier);
    if(!status)*frontier=0;
    return status;
}

gh_actor_motion_status gh_enemy_ems_set_stamp_radar_type_00295ee0(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,uint8_t stamp,int8_t type,uint32_t *frontier)
{
    if(!frontier||!manager)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x295ee0;const ems_entry *entry;
    gh_actor_motion_status status=find_stamp_entry(owner,manager,stamp,&entry,frontier);
    if(status)return status;
    if(entry){
        if(!entry->actor->view.bytes||entry->actor->view.size<=0x531)return GH_ACTOR_MOTION_BOUNDS;
        entry->actor->view.bytes[0x531]=(uint8_t)type;
    }
    *frontier=0;return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_set_stamp_alpha_00296230(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,uint8_t stamp,int enabled,uint32_t *frontier)
{
    if(!frontier||!manager||(enabled!=0&&enabled!=1))return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x296230;
    const ems_entry *entry;
    gh_actor_motion_status status=find_stamp_entry(owner,manager,stamp,&entry,frontier);
    if(status)return status;
    /* 296230 calls 273D28 only when the concrete type string is cEm00. */
    if(entry&&entry->actor->view.original_kind4ac==0x42c7f0){
        const gh_title_player_view *view=&entry->actor->view;
        if(!entry->enemy202||!suspend_view(view,0x4479c8,0x1978))return GH_ACTOR_MOTION_UNSUPPORTED;
        view->bytes[0x1868]=(uint8_t)enabled;
        const uint16_t timer=enabled?600:6000;
        memcpy(view->bytes+0x2ae,&timer,sizeof(timer));
    }
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status set_em00_position_00276228(const ems_entry *entry,
    gh_enemy_stamp_pose *call,const float position[3],uint32_t *frontier)
{
    gh_enemy_actor *enemy=entry->enemy202;
    const gh_title_player_view *view=&entry->actor->view;
    if(!enemy||!suspend_view(view,0x4479c8,0x1978))return GH_ACTOR_MOTION_UNSUPPORTED;
    gh_actor_model *model=&enemy->entry.initialize.model.model;
    uint8_t *bytes=view->bytes;
    if(!model->bound||!model->parts_ready||model->root.bytes!=bytes||
       model->root.alias_f0!=view->alias_f0||!view->alias_f0)return GH_ACTOR_MOTION_ARGUMENT;
    const gh_static_transform_policy policy=enemy->b.entry.policy;
    if(!call->stage){
        call->actor=entry->actor;
        memcpy(call->position,position,sizeof(call->position));
        memcpy(view->alias_f0,call->position,sizeof(call->position));
        memcpy(bytes+0x490,call->position,sizeof(call->position));
        memcpy(bytes+0xb0,call->position,sizeof(call->position));
        call->stage=1;
    }
    if(call->stage==1){
        gh_actor_model_status model_status=gh_actor_model_update_hierarchy_00149eb8(model,policy);
        if(model_status){*frontier=model->frontier?model->frontier:0x149eb8;return model_error(model_status);}
        call->stage=2;
    }
    if(call->stage==2){
        const gh_motion_solve_bindings solve={.model=model,.work=enemy->b.entry.work,.actors=enemy->b.actors,
            .ray=enemy->b.ray,.context=enemy->b.ray_context,.ik_globals=enemy->b.ik,.atan_coeff=enemy->b.atan_coeff};
        gh_actor_motion_status status=gh_actor_motion_solve_00152a20(&call->solve,&solve,policy,frontier);
        if(status){if(!*frontier)*frontier=0x152a20;return status;}
        call->stage=3;
    }
    if(call->stage==3){
        gh_actor_model_status model_status=gh_actor_finish_model_resume_0014a038(&call->finish,model,policy);
        if(model_status){*frontier=model->frontier?model->frontier:0x14a038;return model_error(model_status);}
        call->stage=4;
    }
    if(call->stage==4){
        /* Original 276228 follows these attachments before applying the new yaw. */
        static const struct {uint16_t offset;uint32_t entry;} attachments[]={
            {0x6ec,0x1cf3a8},{0x6f0,0x1cf3a8},{0x6f8,0x1cf3a8},{0x6fc,0x1cf3a8},
            {0x700,0x1cf3a8},{0x704,0x1cf3a8},{0x708,0x1cf3a8},{0x734,0x1cf3a8},
            {0x6f4,0x1cf3a8},{0x70c,0x1c2378},{0x740,0x27d300},{0x744,0x27e950},
            {0x748,0x280db8},{0x74c,0x283070},{0x750,0x283070}
        };
        if(gh_enemy_timers_held_weapon(&enemy->timers)){*frontier=0x1cf3a8;return GH_ACTOR_MOTION_UNSUPPORTED;}
        for(unsigned i=0;i<sizeof(attachments)/sizeof(*attachments);i++){
            if(!object_word(bytes+attachments[i].offset))continue;
            if (attachments[i].offset == 0x708) {
              gh_om_object *o = enemy->r506_37a.object;
              if (o != gh_enemy_r506_37a_object(enemy))
                return GH_ACTOR_MOTION_UNSUPPORTED;
              if (o && o->handle == object_word(bytes + 0x708)) {
                const gh_event_weapon_attachment link = {&o->view, &o->initialization->model,
                                                         &enemy->entry.object.view,
                                                         &enemy->entry.initialize.model.model, 2};
                if (gh_event_weapon_follow_001cf3a8(&link, policy, frontier))
                  return GH_ACTOR_MOTION_UNSUPPORTED;
                continue;
              }
            }
            *frontier=attachments[i].entry;
            return GH_ACTOR_MOTION_UNSUPPORTED;
        }
        call->stage=5;
    }
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_set_position_00276228(gh_enemy_ems *owner,
    uint32_t handle,const float position[3],uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x276228;
    if(!owner||!handle||!position||!isfinite(position[0])||!isfinite(position[1])||
       !isfinite(position[2]))return GH_ACTOR_MOTION_ARGUMENT;
    gh_enemy_ems_live live;
    if(gh_enemy_ems_live_at(owner,handle,&live)||!live.enemy202||!live.model)
        return GH_ACTOR_MOTION_UNSUPPORTED;
    gh_enemy_stamp_pose call={0};
    return set_em00_position_00276228(&owner->entries[live.physical_row],&call,position,frontier);
}

gh_actor_motion_status gh_enemy_ems_set_stamp_pose_00295a08(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,gh_enemy_stamp_pose *call,uint8_t stamp,const float position[3],
    float yaw,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x295a08;
    if(!manager||!call||!position||!isfinite(position[0])||!isfinite(position[1])||
       !isfinite(position[2])||!isfinite(yaw))return GH_ACTOR_MOTION_ARGUMENT;
    const ems_entry *entry;
    gh_actor_motion_status status=find_stamp_entry(owner,manager,stamp,&entry,frontier);
    if(status)return status;
    if(call->stage&&(!entry||call->actor!=entry->actor||
       memcmp(call->position,position,sizeof(call->position))||memcmp(&call->yaw,&yaw,sizeof(yaw))))
        return GH_ACTOR_MOTION_BUSY;
    if(!entry){*frontier=0;return GH_ACTOR_MOTION_OK;}
    const int update_yaw=call->stage<5;
    if(!call->stage)call->yaw=yaw;
    gh_actor_model *model;
    gh_static_transform_policy policy;
    /* 295A08 calls the position and angle setters at vtable slots 70/78.
     * Handcart riders use 2A93D0 then 2A9420 and the final hierarchy update. */
    if (entry->enemy2a2) {
      gh_enemy2a2_init *rider = &entry->enemy2a2->init.prefix;
      const gh_title_player_view *view = &entry->actor->view;
      model = &rider->model.model;
      policy = rider->bindings.policy;
      if (!suspend_view(view, 0x448ca0, GH_EM2A2_BYTES) || rider->root != view || !view->alias_f0 ||
          !rider->bindings.work || rider->bindings.work->room != 0x601 ||
          rider->request.entry_number != stamp || rider->request.object_kind != 0x2a8 ||
          !gh_enemy2a2_is_later_entry(&rider->request, 0x601) ||
          !gh_enemy_entry_model_is_registered_heavy(model) || model->root.bytes != view->bytes ||
          model->root.alias_f0 != view->alias_f0 || !model->parts_ready)
        return GH_ACTOR_MOTION_UNSUPPORTED;
      if (!call->stage) {
        call->actor = entry->actor;
        memcpy(call->position, position, sizeof(call->position));
        memcpy(view->bytes + 0x490, call->position, sizeof(call->position));
        if ((void *)view->alias_f0 != (void *)(view->bytes + 0x490))
          memcpy(view->alias_f0, call->position, sizeof(call->position));
        call->stage = 5;
      }
      if (call->stage != 5 && call->stage != 6)
        return GH_ACTOR_MOTION_ARGUMENT;
    } else {
      status = set_em00_position_00276228(entry, call, position, frontier);
      if (status)
        return status;
      gh_enemy_actor *enemy = entry->enemy202;
      model = &enemy->entry.initialize.model.model;
      policy = enemy->b.entry.policy;
    }
    if(update_yaw){
        const float angles[3]={0.0f,call->yaw,0.0f};
        memcpy(entry->actor->view.bytes+0x100,angles,sizeof(angles));
    }
    if(call->stage==5){
        gh_actor_model_status model_status=gh_actor_model_update_hierarchy_00149eb8(model,policy);
        if(model_status){*frontier=model->frontier?model->frontier:0x149eb8;return model_error(model_status);}
        call->stage=6;
    }
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status set_enemy_goto(const gh_title_player_view *view,
    const float destination[3],uint32_t mode,int immediate,uint32_t timer,uint32_t *frontier)
{
    uint8_t *bytes=view->bytes;
    int16_t hp;
    memcpy(&hp,bytes+0x54a,2);
    if(hp<=0||view->original_kind4ac!=0x42c7f0)return GH_ACTOR_MOTION_OK;
    memmove(bytes+0x16b0,destination,12);
    memcpy(bytes+0x16c0,&timer,4);
    memcpy(bytes+0x16c4,&mode,4);
    if(immediate)memcpy(bytes+0x2f4,(const uint8_t[]){0,0x13,0,0},4);
    if (mode == 0xf) {
      /*26E9E4 ->273D28(0), then both original HP halfwords become1.
         * This is the alpha selector1868, not the displayed opacity24C.*/
      const uint16_t one = 1;
      bytes[0x1868] = 0;
      memcpy(bytes + 0x548, &one, 2);
      memcpy(bytes + 0x54a, &one, 2);
    }
    if(object_word(bytes+0x738)){*frontier=0x1d0408;return GH_ACTOR_MOTION_UNSUPPORTED;}
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_r607_inline_goto(const gh_enemy_ems *owner, uint32_t handle,
                                                     const float destination[3], uint32_t *frontier)
{
  if (!owner || !destination || !frontier)
    return GH_ACTOR_MOTION_ARGUMENT;
  *frontier = 0x26e988;
  if (owner->running || owner->closing || owner->bindings->actor.entry.work->room != 0x607)
    return GH_ACTOR_MOTION_BUSY;
  if (!isfinite(destination[0]) || !isfinite(destination[1]) || !isfinite(destination[2]))
    return GH_ACTOR_MOTION_ARGUMENT;
  for (unsigned i = owner->page[8]; i < EMS_ROWS; i++) {
    const ems_entry *slot = owner->entries + i;
    if (!slot->entered || slot->handle != handle)
      continue;
    if (!slot->enemy202 || !actor_registered(owner, slot))
      return GH_ACTOR_MOTION_BUSY;
    const gh_enemy_request *r = &slot->enemy202->entry.request;
    if (r->entry_number != 255 || r->object_kind != 0x242 || r->flags != 0x44000020u ||
        !gh_enemy_stage6_is_cem00_entry(r, 0x607))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    if (object_word(slot->actor->view.bytes + 0x738)) {
      *frontier = 0x1d0408;
      return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    gh_enemy_start_action_00272570(slot->actor->view.bytes);
    gh_actor_motion_status status =
        set_enemy_goto(&slot->actor->view, destination, 2, 0, 0x497423feu, frontier);
    if (!status)
      *frontier = 0;
    return status;
  }
  return GH_ACTOR_MOTION_UNSUPPORTED;
}

gh_actor_motion_status gh_enemy_ems_set_stamp_goto_00295f80(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,uint8_t stamp,const float destination[3],uint32_t mode,int immediate,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x295f80;
    if(!manager||!destination||!isfinite(destination[0])||!isfinite(destination[1])||
       !isfinite(destination[2]))return GH_ACTOR_MOTION_ARGUMENT;
    if(!(((mode==0||mode==2)&&immediate==0)||(mode==9&&immediate==1)))
        return GH_ACTOR_MOTION_UNSUPPORTED;
    const ems_entry *entry;
    gh_actor_motion_status status=find_stamp_entry(owner,manager,stamp,&entry,frontier);
    if(status)return status;
    if(entry){
        const gh_title_player_view *view=&entry->actor->view;
        if(!entry->enemy202||!suspend_view(view,0x4479c8,0x1978))return GH_ACTOR_MOTION_UNSUPPORTED;
        status=set_enemy_goto(view,destination,mode,immediate,0x497423feu,frontier);
    }
    if(!status)*frontier=0;
    return status;
}

gh_actor_motion_status gh_enemy_ems_set_stamp_goto_timed_00295f80(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,uint8_t stamp,const float destination[3],uint32_t mode,
    int immediate,uint32_t timer_bits,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x295f80;
    float timer;
    memcpy(&timer,&timer_bits,sizeof(timer));
    if(!manager||!destination||!isfinite(destination[0])||!isfinite(destination[1])||
       !isfinite(destination[2])||!isfinite(timer)||(immediate!=0&&immediate!=1))
        return GH_ACTOR_MOTION_ARGUMENT;
    /* Keep15 exclusive to R408 REL's original four actors and call.
     * A concrete registered owner is checked below before any mutation. */
    if (mode == 0xf && (immediate || timer_bits != 0x497423feu || !owner || !owner->bindings ||
                        !owner->bindings->actor.entry.work ||
                        owner->bindings->actor.entry.work->room != 0x408 || stamp < 1 || stamp > 4))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    const ems_entry *entry;
    gh_actor_motion_status status=find_stamp_entry(owner,manager,stamp,&entry,frontier);
    if(status)return status;
    if (mode == 0xf && entry) {
      const gh_enemy_actor *enemy = entry->enemy202;
      const gh_enemy_entry *e = enemy ? &enemy->entry : NULL;
      const gh_actor_model *m = e ? &e->initialize.model.model : NULL;
      const gh_enemy_request *r = e ? &e->request : NULL;
      const uint8_t *p = entry->actor->view.bytes;
      if (!e || !p || entry->actor != &e->object || entry->handle != e->handle ||
          !actor_registered(owner, entry) || !gh_enemy_stage4_is_cem00_entry(r, 0x408) ||
          r->object_kind != 0x20a || r->dependency_kind != 0x240 || r->dependency_flags || r->appearance ||
          r->entry_number != stamp || r->flags != 0x54000000u || e->initialize.model.occurrence ||
          !gh_enemy_entry_model_has_registered_resource(m) || m->root.bytes != p ||
          m->work != owner->bindings->actor.entry.work || object_word(p + 0x564) != 0x240 ||
          (uint16_t)object_word(p + 0x2fe) != 0x20a || (uint16_t)object_word(p + 0x640) != stamp ||
          p[0x1650] || p[0x1651] != stamp || object_word(p + 0x1648) != 0x240 || object_word(p + 0x164c) ||
          (object_word(p + 0x1644) != 0x54000000u && object_word(p + 0x1644) != 0x44000000u))
        return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    if(entry&&entry->actor->view.original_kind4ac==0x42c7f0){
        const gh_title_player_view *view=&entry->actor->view;
        if(!entry->enemy202||!suspend_view(view,0x4479c8,0x1978))return GH_ACTOR_MOTION_UNSUPPORTED;
        status=set_enemy_goto(view,destination,mode,immediate,timer_bits,frontier);
    }
    if(!status)*frontier=0;
    return status;
}

gh_actor_motion_status gh_enemy_ems_check_stamp_goto_00296018(const gh_game_init_state *manager,
    uint8_t stamp,int *finished)
{
    if(!finished)return GH_ACTOR_MOTION_ARGUMENT;
    gh_game_title_player *actor;
    const gh_actor_motion_status status=gh_enemy_manager_get_00290868(manager,stamp,&actor);
    if(status)return status;
    *finished=0;
    if(!actor||actor->view.original_kind4ac!=0x42c7f0)return GH_ACTOR_MOTION_OK;
    if(!actor->view.bytes||actor->view.size<0x16c4)return GH_ACTOR_MOTION_BOUNDS;
    float remaining;
    memcpy(&remaining,actor->view.bytes+0x16c0,sizeof(remaining));
    *finished=remaining<=0.0f;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_set_stamp_lock_off_00295c10(const gh_game_init_state *init,
    uint8_t stamp,int enabled,uint32_t *frontier)
{
    if(!frontier||(enabled!=0&&enabled!=1))return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x295978;
    gh_game_title_player *actor;
    gh_actor_motion_status status=gh_enemy_manager_get_00290868(init,stamp,&actor);
    if(status)return status;
    if(actor&&actor->view.original_kind4ac==0x42c7f0){
        *frontier=0x276090;
        if(!actor->view.bytes||actor->view.size<0x16d8)return GH_ACTOR_MOTION_BOUNDS;
        uint8_t *lock=actor->view.bytes+0x16d4;
        const uint32_t flags=object_word(lock);
        const uint32_t next=enabled?flags|0x200000u:flags&~0x200000u;
        memcpy(lock,&next,4);
    }
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

static void set_enemy_keep_position(const gh_title_player_view *view,const float destination[3])
{
    if(view->original_kind4ac==0x42c7f0)memmove(view->bytes+0x1660,destination,12);
}

gh_actor_motion_status gh_enemy_ems_set_stamp_keep_length_002960d0(const gh_enemy_ems *owner,
                                                                   const gh_game_init_state *manager,
                                                                   uint8_t stamp, float length,
                                                                   uint32_t *frontier)
{
  if (!frontier || !manager || !isfinite(length))
    return GH_ACTOR_MOTION_ARGUMENT;
  *frontier = 0x2960d0;
  const ems_entry *entry;
  gh_actor_motion_status status = find_stamp_entry(owner, manager, stamp, &entry, frontier);
  if (status)
    return status;
  if (entry && entry->actor->view.original_kind4ac == 0x42c7f0) {
    const gh_title_player_view *view = &entry->actor->view;
    if (!entry->enemy202 || !suspend_view(view, 0x4479c8, 0x1978))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    memcpy(view->bytes + 0x16c8, &length, 4);
  }
  *frontier = 0;
  return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_set_stamp_keep_00296070(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,uint8_t stamp,const float destination[3],uint32_t *frontier)
{
    if(!frontier||!manager||!destination||!isfinite(destination[0])||
       !isfinite(destination[1])||!isfinite(destination[2]))return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x296070;
    const ems_entry *entry;
    gh_actor_motion_status status=find_stamp_entry(owner,manager,stamp,&entry,frontier);
    if(status)return status;
    if(entry&&entry->actor->view.original_kind4ac==0x42c7f0){
        const gh_title_player_view *view=&entry->actor->view;
        if(!entry->enemy202||!suspend_view(view,0x4479c8,0x1978))return GH_ACTOR_MOTION_UNSUPPORTED;
        set_enemy_keep_position(view,destination);
    }
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_start_goto_at2(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,uint8_t stamp,const float destination[3],uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x295bc0;
    if(!manager||!destination||!isfinite(destination[0])||!isfinite(destination[1])||
       !isfinite(destination[2]))return GH_ACTOR_MOTION_ARGUMENT;
    const ems_entry *entry;
    gh_actor_motion_status status=find_stamp_entry(owner,manager,stamp,&entry,frontier);
    if(status)return status;
    if(!entry){*frontier=0;return GH_ACTOR_MOTION_OK;}
    const gh_title_player_view *view=&entry->actor->view;
    status=set_entry_suspend(entry,0,frontier);
    if(status)return status;
    *frontier=0x295ce8;
    if(!entry->enemy202||!suspend_view(view,0x4479c8,0x1978))return GH_ACTOR_MOTION_UNSUPPORTED;
    gh_enemy_start_action_00272570(view->bytes);
    status=set_enemy_goto(view,destination,0,0,0x497423feu,frontier);
    if(status)return status;
    set_enemy_keep_position(view,destination);
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status start_goto_then_resume(const gh_enemy_ems *owner,uint8_t stamp,uint32_t mode,
    const float destination[3],uint32_t *frontier)
{
    if(!owner||!destination||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(owner->running||owner->closing)return GH_ACTOR_MOTION_BUSY;
    gh_game_title_player *actor;
    gh_actor_motion_status status=gh_enemy_manager_get_00290868(owner->bindings->actor.entry.init,stamp,&actor);
    if(status){*frontier=0x290868;return status;}
    if(!actor)return GH_ACTOR_MOTION_OK; /* All three cEmWrap calls recheck missing. */
    const ems_entry *entry=NULL;
    for(unsigned i=0;i<EMS_ROWS;i++)if(owner->entries[i].actor==actor){entry=&owner->entries[i];break;}
    if(!entry||!entry->enemy202||!entry->entered||!actor_registered(owner,entry)||
       !suspend_view(&actor->view,0x4479c8,0x1978)){
        *frontier=0x295ce8;return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    gh_enemy_start_action_00272570(actor->view.bytes);
    status=set_enemy_goto(&actor->view,destination,mode,0,0x497423feu,frontier);
    if(status)return status;
    status=set_entry_suspend(entry,0,frontier);
    if(!status)*frontier=0;
    return status;
}

gh_actor_motion_status gh_enemy_ems_start_goto_at3(const gh_enemy_ems *owner,uint8_t stamp,
    const float destination[3],uint32_t *frontier)
{
    return start_goto_then_resume(owner,stamp,0,destination,frontier);
}

gh_actor_motion_status gh_enemy_ems_start_goto_successor(const gh_enemy_ems *owner,uint8_t stamp,
    const float destination[3],uint32_t *frontier)
{
    if(stamp<23||stamp>25)return GH_ACTOR_MOTION_ARGUMENT;
    return start_goto_then_resume(owner,stamp,2,destination,frontier);
}

gh_actor_motion_status gh_enemy_ems_start_stamp_action_00295ce8(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,uint8_t stamp,uint32_t *frontier)
{
    if(!frontier||!manager)return GH_ACTOR_MOTION_ARGUMENT;
    const ems_entry *entry;
    gh_actor_motion_status status=find_stamp_entry(owner,manager,stamp,&entry,frontier);
    if(status)return status;
    if(entry){
        const gh_title_player_view *view=&entry->actor->view;
        if (entry->enemy3031) {
          status = gh_enemy3031_start_action_00279c88(entry->enemy3031, frontier);
          if (status)
            return status;
        } else if (entry->enemy2a2 && suspend_view(view, 0x448ca0, GH_EM2A2_BYTES) &&
                   gh_enemy_entry_model_is_registered_heavy(entry->enemy2a2->entry.heavy_model)) {
          /* Original448CA0+D8/+DC is28FE48: JR RA / NOP. */
        } else {
          if (!entry->enemy202 || !suspend_view(view, 0x4479c8, 0x1978)) {
            *frontier = 0x295ce8;
            return GH_ACTOR_MOTION_UNSUPPORTED;
          }
          gh_enemy_start_action_00272570(view->bytes);
        }
    }
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_start_goto_battle(const gh_enemy_ems *owner,
    const gh_game_init_state *manager,uint8_t stamp,const float destination[3],uint32_t *frontier)
{
    if(!frontier||!manager||!destination||stamp<26||stamp>28||
       !isfinite(destination[0])||!isfinite(destination[1])||!isfinite(destination[2]))
        return GH_ACTOR_MOTION_ARGUMENT;
    const ems_entry *entry;
    gh_actor_motion_status status=find_stamp_entry(owner,manager,stamp,&entry,frontier);
    if(status)return status;
    if(!entry){*frontier=0;return GH_ACTOR_MOTION_OK;}
    const gh_title_player_view *view=&entry->actor->view;
    if(!entry->enemy202||!suspend_view(view,0x4479c8,0x1978)){
        *frontier=0x295ce8;return GH_ACTOR_MOTION_UNSUPPORTED;
    }
    status=set_entry_suspend(entry,0,frontier);
    if(status)return status;
    gh_enemy_start_action_00272570(view->bytes);
    status=set_enemy_goto(view,destination,0,0,0x497423feu,frontier);
    if(!status)*frontier=0;
    return status;
}

gh_actor_motion_status gh_enemy_ems_set_suspend_002948e8(const gh_enemy_ems *owner,
    const gh_game_init_state *manager, int suspend, uint32_t *frontier)
{
    if (!frontier) return GH_ACTOR_MOTION_ARGUMENT;
    *frontier = 0x2948e8;
    if (!manager) return GH_ACTOR_MOTION_ARGUMENT;
    if (!manager->enemy_top) {
        if (object_word(manager->enemies + 0x500)) return GH_ACTOR_MOTION_UNSUPPORTED;
        *frontier = 0;
        return GH_ACTOR_MOTION_OK;
    }
    if (!owner || owner->running || owner->closing || owner->bindings->actor.entry.init != manager)
        return GH_ACTOR_MOTION_UNSUPPORTED;

    unsigned index = EMS_ROWS;
    for (unsigned i = 0; i < EMS_ROWS; ++i)
        if (manager->enemy_top == manager->enemies + i * 20) { index = i; break; }
    uint64_t visited = 0;
    while (index != UINT8_MAX) {
        *frontier = 0x2948e8;
        if (index >= EMS_ROWS || (visited & (UINT64_C(1) << index))) return GH_ACTOR_MOTION_BUSY;
        visited |= UINT64_C(1) << index;
        const gh_game_title_player *actor = manager->enemy_actors[index];
        if (actor) {
            if (!actor->view.bytes || actor->view.size < 0x300) return GH_ACTOR_MOTION_BOUNDS;
            const uint8_t *kind_bytes = actor->view.bytes + 0x2fe;
            unsigned kind = (unsigned)kind_bytes[0] | (unsigned)kind_bytes[1] << 8;
            const ems_devil *devil = kind == 0x220 ? devil_by_view(owner, &actor->view) : NULL;
            if (devil) {
                if (!devil->live || !devil_registered(devil))
                    return GH_ACTOR_MOTION_UNSUPPORTED;
                gh_actor_motion_status status = set_ema202_suspend(&actor->view, NULL, NULL, suspend, frontier);
                if (status) return status;
            } else if (kind >= 0x200 && kind < 0x300) {
                const ems_entry *entry = NULL;
                for (unsigned i = 0; i < EMS_ROWS; ++i)
                    if (owner->entries[i].actor == actor) { entry = &owner->entries[i]; break; }
                if (!entry || !entry->entered || !actor_registered(owner, entry))
                    return GH_ACTOR_MOTION_UNSUPPORTED;
                gh_actor_motion_status status = set_entry_suspend(entry, suspend, frontier);
                if (status) return status;
            }
        }
        index = manager->enemy_next[index];
    }
    *frontier = 0;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_unsuspend_002948e8(const gh_enemy_ems *owner,
    const gh_game_init_state *manager, uint32_t *frontier)
{
    return gh_enemy_ems_set_suspend_002948e8(owner, manager, 0, frontier);
}

gh_actor_motion_status gh_enemy_ems_cancel_d140_native(gh_enemy_ems *owner,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(!owner)return GH_ACTOR_MOTION_OK;
    for(unsigned i=0;i<EMS_ROWS;++i){
        gh_enemy_actor *actor=owner->entries[i].enemy202;
        if(!actor)continue;
        const gh_actor_motion_status status=gh_enemy_d140_cancel_native(actor,frontier);
        if(status)return status;
    }
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_release_native(gh_enemy_ems **slot,uint32_t *frontier)
{
    if(!slot||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    gh_enemy_ems *owner=*slot;
    if(!owner)return GH_ACTOR_MOTION_OK;
    const gh_actor_motion_status cancelled=gh_enemy_ems_cancel_d140_native(owner,frontier);
    if(cancelled)return cancelled;
    if(owner->retired_2ad){*frontier=0x30f5a0;return GH_ACTOR_MOTION_UNSUPPORTED;}
    owner->closing=1;
    owner->running=0;
    gh_actor_motion_status devil_status=gh_enemy_ems_abort_devil_native(owner,frontier);
    if(devil_status)return devil_status;
    for(unsigned i=EMS_ROWS;i>0;i--){
        ems_entry *entry=&owner->entries[i-1];
        if(entry->retiring_weapon.held){
            *frontier=0x1c91b0;
            return GH_ACTOR_MOTION_UNSUPPORTED;
        }
        if(entry->retiring_weapon.loose){
            gh_actor_motion_status status=gh_enemy_timers_release_native(&entry->retiring_weapon);
            if(status){*frontier=entry->retiring_weapon.frontier;return status;}
        }
        if (entry->enemy3031) {
          gh_actor_model_status status =
              gh_enemy3031_abort_native(entry->enemy3031, &owner->bindings->actor);
          if (status) {
            *frontier = entry->enemy3031->frontier;
            return model_error(status);
          }
          free(entry->enemy3031);
          entry->enemy3031 = NULL;
        }
        if(entry->enemy2ad){
            gh_actor_motion_status status=release_2ad(entry,owner->bindings->effects_2ad.storage.effects,frontier);
            if(status)return status;
        }
        if(entry->enemy2a2){
            gh_actor_motion_status status=release_2a2(entry,frontier);
            if(status)return status;
        }
        if(entry->enemy202){
            gh_actor_motion_status status=gh_enemy_actor_shutdown_native(entry->enemy202);
            if(status){*frontier=entry->enemy202->frontier;return status;}
            free(entry->enemy202);
        }
        *entry=(ems_entry){0};
    }
    free(owner);
    *slot=NULL;
    return GH_ACTOR_MOTION_OK;
}

static void retire_put_word(uint8_t *bytes,uint32_t value)
{
    memcpy(bytes,&value,4);
}

static ems_entry *retire_find(gh_enemy_ems *owner,uint32_t handle)
{
    for(unsigned i=0;i<EMS_ROWS;i++)
        if(owner->entries[i].entered&&owner->entries[i].handle==handle)return &owner->entries[i];
    return NULL;
}

/* 290770 and 312708 visit the same registered 4479C8 -> 208858
 * actor. A row can move, be disabled, or have saved HP updated during
 * play. Neither current XYZ nor the native slot identifies its spawn. */
int gh_enemy_ems_registered_placement(gh_enemy_ems *owner, uint32_t handle)
{
  if (!owner || !handle || !owner->bindings || !owner->room || !owner->page ||
      owner->page != owner->room->active || !valid_page(owner->room))
    return 0;
  const ems_entry *slot = retire_find(owner, handle);
  if (!slot || !slot->enemy202 || !slot->placement || slot->placement > owner->page[8])
    return 0;
  const gh_enemy_entry *e = &slot->enemy202->entry;
  const gh_enemy_entry_bindings *b = &owner->bindings->actor.entry;
  const gh_title_player_view *v = &e->object.view;
  if (slot->actor != &e->object || slot->registry_owner != e || e->handle != handle ||
      e->b.pools != b->pools || v->original_vtable214 != 0x4479c8 ||
      !gh_enemy_entry_matches_spawn(e, b->work, b->init))
    return 0;
  const gh_enemy_request *r = &e->request;
  const uint8_t *row = owner->page + EMS_ROWS_OFFSET + (slot->placement - 1) * EMS_ROW_BYTES;
  return row[0x13] == r->entry_number && v->bytes[0x1651] == r->entry_number &&
         row[0x12] + 0x200u == r->object_kind && row[0x11] + 0x200u == r->dependency_kind &&
         gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model);
}

gh_actor_motion_status gh_enemy_ems_move_3031(gh_enemy_ems *owner, uint32_t handle,
 const gh_title_player_view *player,gh_frame_random *random,const gh_player_target_bindings *targets,gh_motion_sound_consumer sound, void *sound_context,
                                              uint32_t *frontier)
{
  if (!owner || owner->running || owner->closing || !handle || !frontier)
    return GH_ACTOR_MOTION_ARGUMENT;
  ems_entry *slot = retire_find(owner, handle);
  if (!slot || !slot->enemy3031 || !actor_registered(owner, slot))
    return GH_ACTOR_MOTION_ARGUMENT;
  gh_enemy3031 *s = slot->enemy3031;
  if (s->move_returned) {
    s->move_returned = 0;
    s->move_stage = 0;
  }
  const gh_actor_motion_status result =
      gh_enemy3031_move(s,&owner->bindings->actor,player,random,targets,sound,sound_context);
  *frontier = s->frontier;
  return result;
}

gh_actor_motion_status gh_enemy_ems_move_2ad_0028e420(gh_enemy_ems *owner,uint32_t handle,
    const gh_object_opacity_environment *opacity,const void *elf,size_t elf_bytes,const gh_se_voice_engine *voices,
    gh_motion_sound_consumer sound,void *sound_context,uint32_t *frontier)
{
    if(!owner||owner->running||owner->closing||!handle||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x28e420;
    ems_entry *slot=retire_find(owner,handle);
    if(!slot||!slot->enemy2ad||!actor_registered(owner,slot))return GH_ACTOR_MOTION_ARGUMENT;
    ems_2ad *scenery=slot->enemy2ad;
    const gh_enemy_actor_bindings *actor=&owner->bindings->actor;
    const gh_enemy2ad_move_bindings bindings={
        .room=owner->room,.scenario14=actor->entry.scenario14,.elf=elf,.elf_bytes=elf_bytes,.opacity=opacity,
        .solve={.model=&scenery->init.model.model,.work=actor->entry.work,.actors=actor->actors,.ray=actor->ray,
            .context=actor->ray_context,.ik_globals=actor->ik,.atan_coeff=actor->atan_coeff},
        .release_effect=actor->effect,.effect_context=actor->effect_context,.rate=actor->canonical_rate,
        .voices=voices,.play_sound=sound,.sound_context=sound_context,.buttons=owner->bindings->action_buttons
    };
    return gh_enemy2ad_move_0028e420(&scenery->move,&scenery->tail,slot->actor,&bindings,frontier);
}

gh_actor_motion_status gh_enemy_ems_2ad_dtor_motion_0028e068(gh_enemy_ems *owner,uint32_t handle,
    uint32_t *frontier)
{
    if(!owner||owner->running||owner->closing||!handle||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x28e068;
    ems_entry *slot=retire_find(owner,handle);
    if(!slot||!slot->enemy2ad||!actor_registered(owner,slot))return GH_ACTOR_MOTION_ARGUMENT;
    ems_2ad *scenery=slot->enemy2ad;
    return gh_enemy2ad_dtor_motion_0028e068(&scenery->original_release,&scenery->tail,
        owner->bindings->actor.effect,owner->bindings->actor.effect_context,frontier);
}

static gh_enemy_entry *retire_entry(ems_entry *entry)
{
    return entry->enemy202?&entry->enemy202->entry:entry->enemy2a2?&entry->enemy2a2->entry:
        entry->enemy2ad?&entry->enemy2ad->entry:entry->enemy3031?&entry->enemy3031->entry:NULL;
}

static gh_actor_motion_status retire_stop(uint32_t *frontier,uint32_t pc)
{
    *frontier=pc;
    return GH_ACTOR_MOTION_UNSUPPORTED;
}

gh_actor_motion_status gh_enemy_ems_2ad_dtor_bank_00305778(gh_enemy_ems *owner,
    uint32_t handle,uint32_t *frontier)
{
    if(!owner||owner->running||owner->closing||!handle||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    ems_entry *slot=retire_find(owner,handle);
    if(!slot||!slot->enemy2ad||!actor_registered(owner,slot))return GH_ACTOR_MOTION_ARGUMENT;
    ems_2ad *scenery=slot->enemy2ad;
    gh_game_effects *effects=owner->bindings->effects_2ad.storage.effects;
    gh_effect_view source;
    if(!effects||effects!=scenery->init.effects_owner||
       gh_enemy2ad_effect_data(&scenery->entry.resource,&source))
        return retire_stop(frontier,0x305778);
    if(!scenery->bank_released){
        if(gh_game_effects_release_2ad_00305778(effects,source))
            return retire_stop(frontier,effects->frontier?effects->frontier:0x305778);
        scenery->bank_released=1;
    }
    /* This entry only retires the logical bank. Physical backing/actor/model
     * checks belong before resource release, after the derived/base prefix. */
    return GH_ACTOR_MOTION_OK;
}

static int heavy_retirement_owner(gh_enemy_ems *owner,uint32_t handle,unsigned kind)
{
    gh_enemy_ems_live live={0};
    if(gh_enemy_ems_live_at(owner,handle,&live)||!live.enemy2a2||!live.actor||!live.model)return 0;
    const gh_enemy2a2_init *prefix=&live.enemy2a2->prefix;
    const gh_actor_model *model=&prefix->model.model;
    const gh_title_player_view *actor=&live.actor->view;
    const gh_object_view *resource=&prefix->resource;
    if(live.model!=model||prefix->root!=actor||!actor->bytes||actor->size<GH_EM2A2_BYTES||
       actor->original_vtable214!=0x448ca0||model->native_identity!=model||!model->bound||
       !model->parts_ready||model->root.bytes!=actor->bytes||model->work!=prefix->bindings.work||
       model->pools!=prefix->bindings.pools||prefix->request.object_kind!=kind||
       (object_word(actor->bytes+0x2fc)>>16)!=kind||
       object_word(actor->bytes+0x564)!=prefix->request.dependency_kind||resource->kind!=kind||
       !resource->file_extent_known||resource->file_extent>resource->size||
       prefix->model.resource!=resource->bytes||
       gh_game_objects_validate_source(resource->source.owner,&resource->source,
           resource->bytes,resource->file_extent))return 0;
    unsigned occurrence;gh_bundle_entry md;
    return !gh_enemy_model_occurrence_002ddea0(kind,prefix->request.dependency_kind,&occurrence)&&
        occurrence==prefix->model.occurrence&&
        !gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",occurrence,&md)&&
        model->script.bytes==md.bytes&&model->script.size==md.size;
}

int gh_enemy_ems_ema3_retirement_owner(gh_enemy_ems *owner, uint32_t handle)
{
  return heavy_retirement_owner(owner, handle, 0x2a3);
}
int gh_enemy_ems_ema7_retirement_owner(gh_enemy_ems *owner, uint32_t handle)
{
  gh_enemy_ems_live live = {0};
  if (gh_enemy_ems_live_at(owner, handle, &live) || !live.enemy2a2 ||
      !live.enemy2a2->prefix.bindings.work ||
      !gh_enemy2a2_is_later_entry(&live.enemy2a2->prefix.request,
                                  live.enemy2a2->prefix.bindings.work->room))
    return 0;
  return heavy_retirement_owner(owner, handle, 0x2a7);
}

int gh_enemy_ems_ema4_retirement_owner(gh_enemy_ems *owner, uint32_t handle)
{
  gh_enemy_ems_live live = {0};
  if (gh_enemy_ems_live_at(owner, handle, &live) || !live.enemy2a2 ||
      !live.enemy2a2->prefix.bindings.work ||
      !gh_enemy2a2_is_later_entry(&live.enemy2a2->prefix.request,
                                  live.enemy2a2->prefix.bindings.work->room))
    return 0;
  return heavy_retirement_owner(owner, handle, 0x2a4);
}

int gh_enemy_ems_ema8_retirement_owner(gh_enemy_ems *owner, uint32_t handle)
{
  gh_enemy_ems_live live = {0};
  if (gh_enemy_ems_live_at(owner, handle, &live) || !live.enemy2a2 ||
      !live.enemy2a2->prefix.bindings.work ||
      !gh_enemy2a2_is_later_entry(&live.enemy2a2->prefix.request,
                                  live.enemy2a2->prefix.bindings.work->room))
    return 0;
  return heavy_retirement_owner(owner, handle, 0x2a8);
}

static int slot_index(const gh_game_init_state *manager,const void *slot)
{
    if(!slot)return -1;
    for(unsigned i=0;i<64;i++)if(slot==manager->enemies+i*20)return (int)i;
    return -2;
}

static int unlink_slot(gh_game_init_state *manager,gh_enemy_entry *actor,int commit)
{
    const unsigned slot=(unsigned)actor->slot;
    if(slot>=64||manager->enemy_actors[slot]!=&actor->object||
       manager->enemies[slot*20+16]!=1)return 0;
    int at=slot_index(manager,manager->enemy_top);
    const int last=slot_index(manager,manager->enemy_last);
    if(at<0||last<0)return 0;
    uint64_t visited=0;
    int previous=-1;
    unsigned count=0,same_kind=0;
    const uint32_t kind=object_word(manager->enemies+slot*20+12);
    while(at>=0){
        unsigned i=(unsigned)at;
        if(i>=64||(visited&(UINT64_C(1)<<i))||!manager->enemy_actors[i]||
           manager->enemies[20*i+16]!=1||
           manager->enemy_prev[i]!=(previous<0?UINT8_MAX:(unsigned)previous))
            return 0;
        visited|=UINT64_C(1)<<i;
        if(object_word(manager->enemies+20*i+12)==kind)++same_kind;
        ++count;
        previous=at;
        at=manager->enemy_next[i]==UINT8_MAX?-1:manager->enemy_next[i];
    }
    const uint32_t kind_count=object_word(manager->enemies+0x50c);
    if(previous!=last||!(visited&(UINT64_C(1)<<slot))||
       count!=object_word(manager->enemies+0x508)||!same_kind||!kind_count)
        return 0;
    if(!commit)return 1;
    const unsigned prev=manager->enemy_prev[slot],next=manager->enemy_next[slot];
    if(prev==UINT8_MAX)manager->enemy_top=next==UINT8_MAX?NULL:manager->enemies+20*next;
    else manager->enemy_next[prev]=(uint8_t)next;
    if(next==UINT8_MAX)manager->enemy_last=prev==UINT8_MAX?NULL:manager->enemies+20*prev;
    else manager->enemy_prev[next]=(uint8_t)prev;
    uint8_t *raw=manager->enemies+20*slot;
    retire_put_word(raw+4,0);
    retire_put_word(raw+12,UINT32_MAX);
    retire_put_word(raw+8,0);
    raw[16]=0;
    retire_put_word(raw,0);
    manager->enemy_actors[slot]=NULL;
    manager->enemy_prev[slot]=manager->enemy_next[slot]=UINT8_MAX;
    if(same_kind==1)retire_put_word(manager->enemies+0x50c,kind_count-1);
    retire_put_word(manager->enemies+0x508,count-1);
    actor->published=0;
    return 1;
}

gh_actor_motion_status gh_enemy_ems_remove_00290770(gh_enemy_ems *owner,gh_enemy_manager_remove *call,
    uint32_t handle,gh_se_voice_engine *voices,int *original,uint32_t *frontier)
{
    if(!original||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *original=0;*frontier=0;
    if(!owner||!call||!handle||!voices||owner->running||owner->closing||
       (call->stage&&(call->owner!=owner||call->handle!=handle)))return GH_ACTOR_MOTION_ARGUMENT;
    if(call->stage==2){*original=call->original_return;return GH_ACTOR_MOTION_OK;}
    ems_entry *entry=retire_find(owner,handle);
    ems_devil *devil = devil_by_handle(owner, handle);
    if (devil && !devil->live) return GH_ACTOR_MOTION_BUSY;
    gh_enemy_entry *actor=devil?&devil->factory.entry:entry?retire_entry(entry):NULL;
    if(!actor||!actor->published){
        call->owner=owner;call->handle=handle;call->stage=2;
        return GH_ACTOR_MOTION_OK;
    }
    if((devil?!devil_registered(devil):!actor_registered(owner,entry))||
       !actor->object.view.bytes||actor->object.view.size<0x642)
        return retire_stop(frontier,0x290770);
    gh_game_init_state *manager=actor->b.init;
    if(!manager||!unlink_slot(manager,actor,0))return retire_stop(frontier,0x290988);
    if(!call->stage){
        const uint8_t *bytes=actor->object.view.bytes;
        const unsigned kind=bytes[0x2fe]|(unsigned)bytes[0x2ff]<<8;
        /* 2908C0 removes registered survivors as well as casualties.
         * Resolve the same placement as 312708 before 2956A0 writes HP.
         * A scripted single removal still needs its own action or death. */
        const int placement =
            call->release_placements && entry && entry->enemy202 && actor->request.entry_number != 0xff;
        const int inline_actor = call->release_placements && entry && entry->enemy202 &&
                                 actor->request.entry_number == 0xff &&
                                 kind == actor->request.object_kind &&
                                 gh_enemy_is_cem00_placement(&actor->request, actor->b.work->room);
        if (placement) {
          if (!gh_enemy_ems_registered_placement(owner, handle))
            return retire_stop(frontier, 0x2956f0);
        } else if (!inline_actor) {
          const int r103 = kind == 0x204 && gh_enemy204_is_r103_entry(&actor->request, actor->b.work->room);
          const int r104 =
              kind == 0x203 && (gh_enemy203_is_r104_entry(&actor->request, actor->b.work->room) ||
                                gh_enemy203_is_r202_entry(&actor->request, actor->b.work->room));
          const int r302 = kind == 0x252 && entry && entry->enemy202 &&
                           gh_enemy252_is_r302_entry(&actor->request, actor->b.work->room);
          const int r303 = kind == 0x278 && entry && entry->enemy202 &&
                           gh_enemy278_is_r303_entry(&actor->request, actor->b.work->room);
          uint32_t ems_dependency = 0;
          if (actor->object.view.size >= 0x568)
            memcpy(&ems_dependency, bytes + 0x564, 4);
          const int late = entry && entry->enemy202 && actor == &entry->enemy202->entry &&
                           kind == actor->request.object_kind &&
                           gh_late_boss_placement(&actor->request, actor->b.work->room) &&
                           ems_dependency == actor->request.dependency_kind;
          const int ema3 = kind == 0x2a3 && gh_enemy_ems_ema3_retirement_owner(owner, handle);
          const int ema7 = kind == 0x2a7 && gh_enemy_ems_ema7_retirement_owner(owner, handle);
          const int ema4 = kind == 0x2a4 && gh_enemy_ems_ema4_retirement_owner(owner, handle);
          const int ema8 = kind == 0x2a8 && gh_enemy_ems_ema8_retirement_owner(owner, handle);
          const int em3031 =
              entry && entry->enemy3031 && gh_enemy3031_model_retained(&entry->enemy3031->model.model);
          const unsigned hp = bytes[0x54a] | (unsigned)bytes[0x54b] << 8;
          const unsigned request_stamp = actor->request.entry_number;
          const int r200_key = kind == 0x201 && !hp && bytes[0x2f4] == 2 && bytes[0x2f5] == 2 &&
                               gh_enemy201_is_r200_key_carrier(&actor->request, actor->b.work->room,
                                                               bytes[0x640] | (unsigned)bytes[0x641] << 8);
          const int r400_dead = entry && entry->enemy202 && gh_r400_dead_retirement_owner(entry->enemy202);
          const int r703_dead = entry && entry->enemy202 &&
                                gh_enemy_r703_lethal19_retirement_owner(&entry->move202, entry->enemy202);
          const int r205_dead = (kind == 0x201 || kind == 0x270) && entry && entry->enemy202 &&
                                gh_enemy_r205_carrier_retirement_owner(&entry->move202, entry->enemy202);
          const int r201_wave_dead = kind == 0x208 && entry && entry->enemy202 &&
                                     gh_enemy_r201_wave_retirement_owner(&entry->move202, entry->enemy202);
          const int r201_dead =
              r201_wave_dead ||
              (kind == 0x208 && entry && entry->enemy202 && actor == &entry->enemy202->entry && !hp &&
               object_word(bytes + 0x2f4) == 0x30202 && (object_word(bytes + 0x16d4) & 2u) &&
               (gh_enemy201_is_pair_carrier(&actor->request, actor->b.work->room, request_stamp,
                                            bytes[0x1650], object_word(bytes + 0x564)) ||
                (request_stamp == 6 && object_word(bytes + 0x564) == 0x206 &&
                 gh_enemy_r201_pair_retirement_owner(&entry->move202, entry->enemy202))) &&
               gh_enemy_entry_model_has_registered_resource(&actor->initialize.model.model));
          const int r204_dead =
              kind == 0x205 && entry && gh_enemy_r204_retirement_owner(&entry->move202, entry->enemy202);
          const int r702_dead = entry && entry->enemy202 &&
                                gh_enemy_r702_take19_retirement_owner(&entry->move202, entry->enemy202);
          /* A dying variant belongs to 25F1F0, not the room's survivor list. */
          const int child =
              devil && kind == 0x220 && request_stamp == 0xff && actor->transform_owner == &devil->factory;
          const int retired_devil =
              child && gh_enemy_transform_fade_state(&actor->request, bytes, actor->object.view.size) &&
              gh_enemy_entry_has_registered_transform_resource(actor);
          const int street_devil = child && !retired_devil &&
                                   (gh_enemy_entry_em20_variant_matches(actor, bytes) ||
                                    gh_enemy_entry_r101_standing_survivor(actor, bytes)) &&
                                   gh_enemy_entry_has_registered_transform_resource(actor);
          if (street_devil) {
            const gh_em_resource_bindings *b = owner->prefix ? owner->prefix->bindings : NULL;
            if (!b || !b->scenario14 || !b->em || b->room != owner->room || b->work != actor->b.work ||
                b->scenario14 != actor->b.scenario14)
              return retire_stop(frontier, 0x2956f0);
            uint32_t pc = 0;
            if (gh_enemy_store_survivor_002956f0(b->em, *b->scenario14, &actor->object.view, &pc))
              return retire_stop(frontier, pc ? pc : 0x2956f0);
          }
          /* Manager-only removal retains the registered object/model owner.
             * The existing death-mark service authenticates this scenery profile
             * and its no-op virtual mark before unlink_slot commits. Destruction
             * remains a separate operation, including its live-effect guards. */
          const int scenery = kind == 0x2ad && entry && entry->enemy2ad;
          const int ema5 = kind == 0x2a5 && gh_enemy_ems_ema5_retirement_owner(owner, handle);
          if (kind != 0x202 && kind != 0x2a2 && !ema5 && !scenery && !r103 && !r104 && !ema3 && !ema7 &&
              !ema4 && !ema8 && !em3031 && !r200_key && !r302 && !r303 && !late && !r400_dead &&
              !r703_dead && !r702_dead && !r201_dead && !r204_dead && !r205_dead && !retired_devil &&
              !street_devil &&
              !(entry && kind == 0x20b &&
                gh_enemy_r300_retirement_owner(&entry->move202, entry->enemy202)) &&
              !(entry && kind == 0x270 &&
                gh_enemy_r301_pair_retirement_owner(&entry->move202, entry->enemy202)))
            return retire_stop(frontier, 0x2956f0);
        }
        /* 2956F0 only stores surviving 220/223 actors. 2956A0 separately
         * preserves current vitality in the current placement page. */
        unsigned stamp=bytes[0x640]|(unsigned)bytes[0x641]<<8;
        if(stamp<64){
            if(!owner->room||owner->page!=owner->room->active||!valid_page(owner->room))
                return retire_stop(frontier,0x2bef60);
            for(unsigned i=0;i<owner->page[8];i++){
                uint8_t *row=owner->room->active+EMS_ROWS_OFFSET+i*EMS_ROW_BYTES;
                if(row[0x13]!=stamp)continue;
                int16_t saved_hp;
                memcpy(&saved_hp,bytes+0x54a,2);
                if(saved_hp<1)saved_hp=1;
                memcpy(row+0x16,&saved_hp,2);
                break;
            }
        }
        call->mark.release_placements=(uint8_t)(placement||inline_actor);
        call->owner=owner;call->handle=handle;call->stage=1;
    }
    gh_actor_motion_status status=gh_enemy_death_mark_00312708(&call->mark,owner,handle,voices,frontier);
    if(status)return status;
    if(!unlink_slot(manager,actor,1))return retire_stop(frontier,0x290988);
    call->stage=2;call->original_return=1;*original=1;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status retire_resource(gh_enemy_entry *actor,const gh_enemy_retire_bindings *b,
    uint32_t *frontier)
{
    gh_game_objects *holder=actor->b.room_objects;
    const uint32_t kind=actor->request.object_kind;
    uint8_t *reference=&actor->room_reference;
    int ready=0;
    gh_object_status e=gh_game_objects_check_ready_001ff238(holder,kind,&actor->b.resources,&ready,frontier);
    if(e&&e!=GH_OBJECT_MISSING)return retire_stop(frontier,*frontier?*frontier:0x1fe9b8);
    if(!ready){
        holder=actor->b.global_objects;reference=&actor->global_reference;
        e=gh_game_objects_check_ready_001ff238(holder,kind,&actor->b.resources,&ready,frontier);
        if(e&&e!=GH_OBJECT_MISSING)return retire_stop(frontier,*frontier?*frontier:0x1fe9b8);
    }
    if(!ready)return retire_stop(frontier,0x1fe9b8);
    if(!*reference||(&actor->room_reference!=reference&&actor->room_reference)||
       (&actor->global_reference!=reference&&actor->global_reference))
        return retire_stop(frontier,0x1fed78);
    if(actor->preload_reference){
        /* A cold spawn acquires a room reference at 290650 and a separate
         * actor reference at 1FEA48. Destruction releases only the latter.
         * Check both references before calling 1FED78. */
        gh_object_view resource;
        if(actor->preload_reference!=1||holder!=actor->b.room_objects||
           reference!=&actor->room_reference||actor->load.manager!=holder||
           actor->load.kind!=kind||actor->load.stage!=4||!actor->load.reference||
           actor->load.error||gh_game_objects_find(holder,kind,&resource)||
           resource.bytes!=actor->resource.bytes||resource.use_count<2)
            return retire_stop(frontier,0x1fed78);
    }
    if(gh_game_objects_release_event_001fed78(holder,kind,actor->resource.bytes,
       b->release_sound_slot,b->sound_context,frontier))return retire_stop(frontier,*frontier?*frontier:0x1fed78);
    *reference=0;
    return GH_ACTOR_MOTION_OK;
}

static int same_retire_bindings(const gh_enemy_retire_bindings *a,const gh_enemy_retire_bindings *b)
{
    return a->effects==b->effects&&a->dynamic==b->dynamic&&a->release_effect==b->release_effect&&
        a->effect_context==b->effect_context&&a->release_sound_slot==b->release_sound_slot&&
        a->sound_context==b->sound_context&&a->voices==b->voices;
}

static gh_actor_motion_status retire_backing(gh_enemy_ems *owner,gh_enemy_full_retirement *call,
    gh_enemy_entry *actor,ems_entry *entry,gh_actor_model *model,
    const gh_enemy_retire_bindings *b,uint32_t *frontier)
{
    if(call->stage==2){
        int borrowed=0;
        if(entry&&entry->enemy2ad){
            gh_effect_view source;
            if(gh_enemy2ad_effect_data(&actor->resource,&source)||
               gh_effect_create_source_has_live_refs(b->effects,source.bytes,source.size,&borrowed)||borrowed)
                return retire_stop(frontier,0x305778);
        }
        if(gh_effect_create_prepare_actor_retirement(b->effects,&actor->object.view)||
           gh_effect_create_actor_has_live_refs(b->effects,&actor->object.view,&borrowed)||borrowed){
#ifdef GH_NATIVE_STARTUP_QA
            gh_effect_create_trace_actor_refs_qa(b->effects,&actor->object.view,"ems_stage2_borrowed",actor->handle);
#endif
            return retire_stop(frontier,0x305b90);
        }
        gh_actor_motion_status status=retire_resource(actor,b,frontier);
        if(status)return status;
        call->stage=3;
    }
    if(call->stage==3){
        if(entry&&entry->enemy202){
            gh_actor_motion_status lights=gh_enemy_actor_release_lights_native(entry->enemy202);
            if(lights)return retire_stop(frontier,entry->enemy202->frontier?entry->enemy202->frontier:0x2d9158);
        }
        if(gh_collision_pair_shapes_retire_model_native(owner->bindings->actor.shapes.pairs,model)||
           gh_hitarea_forget_actor_native(actor->b.init,&actor->object.view))
            return retire_stop(frontier,0x1496c0);
        gh_scene_dynamic_forget_sphere_actor(b->dynamic,&actor->object.view);
        call->stage=4;
    }
    if(call->stage==4){
        gh_actor_model_status status=gh_actor_model_retire_001496c0(model,&call->model,frontier);
        if(status)return *frontier?model_error(status):retire_stop(frontier,0x1496c0);
        call->stage=5;
    }
    if(call->stage==5){
        /* Standalone State5 deletes the registered actor directly. Retire
         * the native manager borrow before freeing that same wrapper. */
        if(actor->published&&!unlink_slot(actor->b.init,actor,1))
            return retire_stop(frontier,0x290988);
        if(entry&&entry->enemy202)
            gh_game_cockpit_forget_r104_boss(entry->enemy202->b.cockpit,&actor->object.view);
        if(gh_game_title_player_release(&actor->object))return retire_stop(frontier,0x30f5a0);
        call->stage=6;
    }
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status retire_mode3(gh_enemy_ems *owner,gh_enemy_full_retirement *call,
    uint32_t handle,const gh_title_player_view *detached,const gh_enemy_retire_bindings *b,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(!owner||!call||!b||!b->effects||!b->dynamic||!handle||owner->running||owner->closing||
       (call->stage&&(call->owner!=owner||call->handle!=handle||!same_retire_bindings(&call->bindings,b))))
        return GH_ACTOR_MOTION_ARGUMENT;
    if(call->stage==7)return GH_ACTOR_MOTION_OK;
    ems_entry *entry=retire_find(owner,handle);
    ems_devil *devil = devil_by_handle(owner, handle);
    gh_enemy_entry *actor=devil?&devil->factory.entry:entry?retire_entry(entry):NULL;
    if(devil){
        void *registered=NULL;
        const int marked=actor->object.view.bytes&&actor->object.view.size>=0x300&&
            (object_word(actor->object.view.bytes+0x250)&0x80000000u);
        if(!devil->live||(!actor->published&&call->stage<5&&!marked)||
           gh_room_object_lookup(actor->b.pools,handle,GH_ROOM_OBJECT_ENEMY,actor,&registered)||
           registered!=&actor->object)
            return retire_stop(frontier,0x290770);
    }
    if(!actor||(!devil&&!actor_registered(owner,entry))||(detached&&actor->published))
        return retire_stop(frontier,0x290770);
    if(actor->published&&(!actor->b.init||!unlink_slot(actor->b.init,actor,0)))
        return retire_stop(frontier,0x290988);
    if(detached&&call->stage<6&&
       (detached->bytes!=actor->object.view.bytes||detached->size!=actor->object.view.size))
        return GH_ACTOR_MOTION_ARGUMENT;
    gh_room_pools *pools=actor->b.pools;
    gh_actor_model *model=devil?&actor->initialize.model.model:
        entry->enemy202?&entry->enemy202->entry.initialize.model.model:
        entry->enemy2a2?&entry->enemy2a2->init.prefix.model.model:entry->enemy3031?&entry->enemy3031->model.model:&entry->enemy2ad->init.model.model;
    if(!call->stage){
        const gh_room_vector *primary,*secondary;
        if(!actor->object.view.bytes||actor->object.view.size<0x300||
           (object_word(actor->object.view.bytes+0x250)&0xa0000000u)!=0xa0000000u||
           !model->ready||model->root.bytes!=actor->object.view.bytes||
           gh_room_registry_view(pools,0x754c30,&primary)||gh_room_registry_view(pools,0x754c58,&secondary)||
           !b->dynamic->bound||b->dynamic->tables!=owner->bindings->actor.actors)
            return GH_ACTOR_MOTION_ARGUMENT;
        if(model->external_owner||model->external_parts||model->external_borrowers||model->sound_borrowers)
            return retire_stop(frontier,0x1496c0);
        int borrowed;
        /* The registered 2AD derived destructor itself owns the original
         * bank-wide kill. Its bank step retains the backing guard; all other
         * classes keep the existing preflight. No physical free occurs here. */
        if((!entry||!entry->enemy2ad)&&(gh_effect_create_detach_event_enemy(b->effects,model)||
           gh_effect_create_prepare_actor_retirement(b->effects,&actor->object.view)||
           gh_effect_create_actor_has_live_refs(b->effects,&actor->object.view,&borrowed)||borrowed)){
#ifdef GH_NATIVE_STARTUP_QA
            if(actor->b.work&&actor->b.work->room!=0x100){
                const uint8_t *p=actor->object.view.bytes;
                fprintf(stderr,"QA_RETIRE_BLOCK {\"where\":\"ems_stage0_borrowed\",\"room\":%u,\"work_clock\":%u,"
                    "\"handle\":%u,\"kind\":%u,\"detached\":%d,\"flags250\":%u,\"state\":%u,\"dependency\":%u,\"stamp\":%u}\n",
                    actor->b.work->room,object_word((const uint8_t *)actor->b.work+0x210),handle,
                    actor->request.object_kind,detached!=NULL,object_word(p+0x250),object_word(p+0x2f4),
                    actor->request.dependency_kind,actor->request.entry_number);
                gh_effect_create_trace_actor_refs_qa(b->effects,&actor->object.view,"ems_stage0_borrowed",handle);
            }else if(actor->b.work){
                const uint8_t *p=actor->object.view.bytes;
                uint16_t owner570=0xffff;
                if(actor->object.view.size>=0x572)memcpy(&owner570,p+0x570,2);
                fprintf(stderr,"QA_R100_ENEMY_RETIRE {\"where\":\"ems_stage0_borrowed\",\"tick\":%u,\"handle\":%u,\"kind\":%u,\"dependency\":%u,\"stamp\":%u,\"appearance\":%u,\"detached\":%u,\"devil\":%u,\"published\":%u,\"factory_stage\":%u,\"call_stage\":%u,\"destructor_stage\":%u,\"view214\":%u,\"original_vtable\":%u,\"flags250\":%u,\"state\":%u,\"owner570\":%u,\"model_ready\":%u,\"model_owner\":%u,\"external_parts\":%u,\"external_borrowers\":%u,\"sound_borrowers\":%u}\n",
                    object_word((const uint8_t *)actor->b.work+0x210),handle,
                    object_word(p+0x2fc)>>16,actor->object.view.size>=0x568?object_word(p+0x564):0,
                    actor->object.view.size>=0x642?(unsigned)(p[0x640]|(p[0x641]<<8)):0,
                    actor->object.view.size>=0x1651?p[0x1650]:0,detached!=NULL,devil!=NULL,actor->published,
                    actor->stage,call->stage,call->destructor.stage,object_word(p+0x214),
                    actor->object.view.original_vtable214,object_word(p+0x250),object_word(p+0x2f4),owner570,
                    model->ready,model->root.bytes==p,model->external_parts!=NULL,model->external_borrowers,model->sound_borrowers);
                gh_effect_create_trace_actor_refs_qa(b->effects,&actor->object.view,"ems_stage0_borrowed",handle);
            }
#endif
            return retire_stop(frontier,0x305b90);
        }
        unsigned primary_matches=0,secondary_matches=0,at=0;
        for(unsigned i=0;i<primary->count;i++)
            primary_matches+=object_word((uint8_t *)primary->allocation.pointer+4*i)==handle;
        for(unsigned i=0;i<secondary->count;i++){
            if(object_word((uint8_t *)secondary->allocation.pointer+4*i)!=handle)continue;
            ++secondary_matches;at=i;
        }
        if(primary_matches!=1||secondary_matches!=(unsigned)!detached)
            return retire_stop(frontier,0x312db8);
        if(!detached){
            uint8_t *bytes=secondary->allocation.pointer;
            memmove(bytes+4*at,bytes+4*(at+1),4*(size_t)(secondary->count-at-1));
            --pools->vectors[3].count;
        }
        call->owner=owner;call->handle=handle;call->bindings=*b;call->stage=1;
    }
    if(call->stage==1){
        gh_actor_motion_status status=gh_enemy_destroy_prefix_mode3(&call->destructor,owner,handle,
            b->release_effect,b->effect_context,b->voices,frontier);
        if(status!=GH_ACTOR_MOTION_UNSUPPORTED||*frontier!=0x1fe9b8||call->destructor.stage!=6)
            return status?status:retire_stop(frontier,0x14e5d0);
        call->stage=2;
    }
    return retire_backing(owner,call,actor,entry,model,b,frontier);
}

gh_actor_motion_status gh_enemy_ems_destroy_detached_mode3(gh_enemy_ems *owner,
    gh_enemy_full_retirement *call,uint32_t handle,const gh_title_player_view *actor,
    const gh_enemy_retire_bindings *bindings,uint32_t *frontier)
{
    if(!actor||!actor->bytes)return GH_ACTOR_MOTION_ARGUMENT;
    return retire_mode3(owner,call,handle,actor,bindings,frontier);
}

gh_actor_motion_status gh_enemy_ems_finish_detached_mode3(gh_enemy_ems *owner,
    gh_enemy_full_retirement *call,uint32_t handle,const void *registry_owner,uint32_t *frontier)
{
    if(!frontier||!owner||!call||call->stage!=6||call->owner!=owner||call->handle!=handle)
        return GH_ACTOR_MOTION_ARGUMENT;
    ems_devil **link = &owner->devils;
    while (*link && (*link)->factory.entry.handle != handle)
      link = &(*link)->next;
    if (*link) {
      ems_devil *devil = *link;
      gh_enemy_entry *actor = &devil->factory.entry;
      if (actor->published || registry_owner != actor ||
          gh_room_object_unregister(actor->b.pools, handle, actor))
        return retire_stop(frontier, 0x30f7d0);
      *link = devil->next;
      free(devil);
      call->stage = 7;
      return GH_ACTOR_MOTION_OK;
    }
    ems_entry *entry=retire_find(owner,handle);
    gh_enemy_entry *actor=entry?retire_entry(entry):NULL;
    if(entry&&entry->enemy202&&entry->enemy202->timers.loose&&
       (entry->retiring_weapon.loose||
        !gh_enemy_timers_loose_chain_is_registered(&entry->enemy202->timers)))
        return retire_stop(frontier,0x1c91b0);
    if(!actor||actor->published||!registry_owner||entry->registry_owner!=registry_owner||
       gh_room_object_unregister(actor->b.pools,handle,registry_owner))
        return retire_stop(frontier,0x30f7d0);
    if(owner->escape_source.handle==handle&&owner->escape_source.registry_owner==registry_owner){
        const int page_ok=owner->room&&owner->page==owner->room->active&&valid_page(owner->room)&&
            owner->escape_source.page==owner->page&&owner->escape_source.row==(unsigned)(entry-owner->entries)&&
            owner->escape_source.row<owner->page[8];
        const uint8_t *row=page_ok?owner->page+12+owner->escape_source.row*24:NULL;
        if(row&&row[0x13]==owner->escape_source.stamp&&row[0x14]==1){
            owner->escape_source.retired=1;
            owner->escape_source.registry_owner=NULL;
        }else memset(&owner->escape_source,0,sizeof(owner->escape_source));
    }
    /* A previously dropped 363 remains in the original object pool with
     * its own handle after this EMS actor leaves. Never mark it as held. */
    if(entry->enemy202&&entry->enemy202->timers.loose){
        /* Detached native factories own their own resources. Preserve both
         * the already-marked held queue and every still-loose registration. */
        entry->retiring_weapon.loose=entry->enemy202->timers.loose;
        entry->enemy202->timers.loose=NULL;
    }
    free(entry->enemy202);
    free(entry->enemy2a2);
    free(entry->enemy2ad);
    free(entry->enemy3031);
    gh_enemy_timers retiring_weapon=entry->retiring_weapon;
    const uint16_t mixed_shield_retire_room=entry->mixed_shield_retire_room;
    *entry=(ems_entry){.retiring_weapon=retiring_weapon,.mixed_shield_retire_room=mixed_shield_retire_room};
    call->stage=7;
    return GH_ACTOR_MOTION_OK;
}

static int deferred_2ad_completed(const gh_enemy_ems *owner,const gh_enemy_deferred_2ad *call)
{
    return call->stage==3&&call->serial&&call->serial<=owner->retired_serial&&
        call->retirement.owner==owner&&call->retirement.handle==call->handle&&
        call->retirement.stage==7&&call->retirement.destructor.owner==owner&&
        call->retirement.destructor.handle==call->handle&&
        call->retirement.destructor.stage==6&&call->retirement.destructor.motion.complete;
}

static ems_retired_2ad **deferred_2ad_link(gh_enemy_ems *owner,
    const gh_enemy_deferred_2ad *call)
{
    ems_retired_2ad **link=&owner->retired_2ad;
    while(*link){
        if((*link)->identity==call&&(*link)->serial==call->serial&&
           (*link)->entry.handle==call->handle)return link;
        link=&(*link)->next;
    }
    return link;
}

gh_actor_motion_status gh_enemy_ems_deferred_2ad_view(const gh_enemy_ems *owner,
    const gh_enemy_deferred_2ad *call,gh_enemy_retained_backing *out)
{
    if(!owner||!call||!out||call->identity!=call||call->owner!=owner||call->stage!=2)
        return GH_ACTOR_MOTION_ARGUMENT;
    const ems_retired_2ad *node=owner->retired_2ad;
    while(node&&(node->identity!=call||node->serial!=call->serial||node->entry.handle!=call->handle))
        node=node->next;
    if(!node||!node->entry.enemy2ad)return GH_ACTOR_MOTION_ARGUMENT;
    if(node->retirement.stage!=2)return GH_ACTOR_MOTION_BUSY;
    const ems_2ad *scenery=node->entry.enemy2ad;
    *out=(gh_enemy_retained_backing){.actor=&scenery->entry.object.view,
        .model=&scenery->init.model.model,.source=scenery->entry.resource,
        .serial=node->serial,.handle=node->entry.handle};
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_defer_2ad_mode3(gh_enemy_ems *owner,
    gh_enemy_deferred_2ad *call,uint32_t handle,const gh_title_player_view *detached,
    const gh_enemy_retire_bindings *b,uint32_t *frontier)
{
    if(!owner||!call||!b||!frontier||!handle||owner->running||owner->closing)
        return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(call->stage){
        if(call->stage>3||!call->serial||call->serial>owner->retired_serial||
           call->identity!=call||call->owner!=owner||call->handle!=handle||
           !same_retire_bindings(&call->retirement.bindings,b))return GH_ACTOR_MOTION_ARGUMENT;
        if(call->stage==3)return deferred_2ad_completed(owner,call)?GH_ACTOR_MOTION_OK:GH_ACTOR_MOTION_ARGUMENT;
        if(call->stage==2)return *deferred_2ad_link(owner,call)?GH_ACTOR_MOTION_OK:GH_ACTOR_MOTION_ARGUMENT;
    }else if(call->identity||call->owner||call->serial||call->handle||call->retirement.owner)
        return GH_ACTOR_MOTION_ARGUMENT;
    ems_entry *entry=retire_find(owner,handle);
    gh_enemy_entry *actor=entry?retire_entry(entry):NULL;
    if(!entry||!entry->enemy2ad||entry->enemy202||entry->enemy2a2||
       !actor_registered(owner,entry)||actor->published||entry->registry_owner!=actor||
       !entry->enemy2ad->init.model.model.ready||
       entry->enemy2ad->init.model.model.root.bytes!=actor->object.view.bytes||
       (detached&&detached!=&actor->object.view))return GH_ACTOR_MOTION_ARGUMENT;
    if(!call->stage){
        if(owner->retired_serial==UINT64_MAX)return GH_ACTOR_MOTION_BUSY;
        call->identity=call;call->owner=owner;call->handle=handle;call->stage=1;
        call->serial=++owner->retired_serial;call->retirement.bindings=*b;
    }
    gh_actor_motion_status status=retire_mode3(owner,&call->retirement,handle,detached,b,frontier);
    if(!status&&call->retirement.stage==6){
        status=gh_enemy_ems_finish_detached_mode3(owner,&call->retirement,handle,entry->registry_owner,frontier);
        if(!status)call->stage=3;
        return status;
    }
    if(status!=GH_ACTOR_MOTION_UNSUPPORTED||call->retirement.stage!=2||
       (*frontier!=0x305778&&*frontier!=0x305b90))return status;
    gh_effect_view source;
    int source_borrowed=0,actor_borrowed=0;
    if(!entry->enemy2ad->bank_released||
       gh_enemy2ad_effect_data(&actor->resource,&source)||
       gh_effect_create_source_has_live_refs(b->effects,source.bytes,source.size,&source_borrowed)||
       gh_effect_create_actor_has_live_refs(b->effects,&actor->object.view,&actor_borrowed)||
       (!source_borrowed&&!actor_borrowed))return status;
    ems_retired_2ad *node=calloc(1,sizeof(*node));
    if(!node)return retire_stop(frontier,0x30f550);
    node->entry=*entry;node->retirement=call->retirement;node->identity=call;
    if(gh_room_object_unregister(actor->b.pools,handle,entry->registry_owner)){
        free(node);return retire_stop(frontier,0x30f7d0);
    }
    node->serial=call->serial;
    node->next=owner->retired_2ad;owner->retired_2ad=node;
    *entry=(ems_entry){0};
    call->serial=node->serial;call->stage=2;
    *frontier=0;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_collect_deferred_2ad(gh_enemy_ems *owner,
    gh_enemy_deferred_2ad *call,int *collected,uint32_t *frontier)
{
    if(!owner||!call||!collected||!frontier||call->identity!=call||call->owner!=owner)
        return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;*collected=0;
    if(call->stage==3){
        if(!deferred_2ad_completed(owner,call))return GH_ACTOR_MOTION_ARGUMENT;
        *collected=1;return GH_ACTOR_MOTION_OK;
    }
    if(call->stage!=2||owner->running||owner->closing)return GH_ACTOR_MOTION_ARGUMENT;
    ems_retired_2ad **link=deferred_2ad_link(owner,call),*node=*link;
    if(!node||!node->entry.enemy2ad)return GH_ACTOR_MOTION_ARGUMENT;
    ems_2ad *scenery=node->entry.enemy2ad;
    gh_enemy_entry *actor=&scenery->entry;
    const gh_enemy_retire_bindings *b=&node->retirement.bindings;
    if(node->retirement.stage==2){
        gh_effect_view source;int borrowed=0;
        if(gh_enemy2ad_effect_data(&actor->resource,&source)||
           gh_effect_create_source_has_live_refs(b->effects,source.bytes,source.size,&borrowed))
            return retire_stop(frontier,0x305778);
        if (borrowed && (object_word(actor->object.view.bytes + 0x250) & 0xe0000000u) == 0xe0000000u) {
          /* 28E098 already released D7 and3062A8 stopped its emitters.
             * A detached owner is absent from State5's registry sweep and
             * will receive no more300628 update. Reuse the same strict
             * paused/unlinked room-exit consumer before freeing backing. */
          if (!scenery->bank_released ||
              gh_effect_create_quiesce_actor_room_exit(b->effects, &actor->object.view))
            return retire_stop(frontier, 0x305b90);
          if (gh_effect_create_source_has_live_refs(b->effects, source.bytes, source.size, &borrowed))
            return retire_stop(frontier, 0x305778);
        }
        if(borrowed)return GH_ACTOR_MOTION_OK;
        if(gh_effect_create_actor_has_live_refs(b->effects,&actor->object.view,&borrowed))
            return retire_stop(frontier,0x305b90);
        if(borrowed)return GH_ACTOR_MOTION_OK;
        gh_actor_model *model=&scenery->init.model.model;
        if(model->external_owner||model->external_parts||model->external_borrowers||model->sound_borrowers)
            return GH_ACTOR_MOTION_OK;
    }
    gh_actor_motion_status status=retire_backing(owner,&node->retirement,actor,&node->entry,
        &scenery->init.model.model,b,frontier);
    if(status)return status;
    if(node->retirement.stage!=6)return retire_stop(frontier,0x30f5a0);
    *link=node->next;
    free(scenery);free(node);
    call->retirement.stage=7;call->stage=3;*collected=1;
    return GH_ACTOR_MOTION_OK;
}

/* 30F8B0 visits a released 42AA98 independently. Its original EMS row
 * owns the allocation, even when the actor has already been retired.
 * Do not clear a second parent or register another room object. */
gh_actor_motion_status gh_enemy_ems_mark_loose_weapon_00312708(gh_enemy_ems *owner,
    uint32_t handle,gh_se_voice_engine *voices,uint32_t *frontier)
{
    if(!owner||!handle||!voices||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    gh_enemy_ems_live live;
    if(gh_enemy_ems_live_at(owner,handle,&live)||!live.held_weapon||!live.weapon||
       !live.weapon->weapon||live.physical_row>=EMS_ROWS)return retire_stop(frontier,0x312708);
    ems_entry *entry=owner->entries+live.physical_row;
    gh_enemy_timers *retiring=&entry->retiring_weapon;
    gh_enemy_weapon_init *item=live.weapon;
    gh_enemy_timers *from=gh_enemy_timers_loose_weapon_runtime_at(retiring,handle)==item?retiring:
        entry->enemy202&&gh_enemy_timers_loose_weapon_runtime_at(&entry->enemy202->timers,handle)==item?
            &entry->enemy202->timers:NULL;
    gh_enemy_weapon *factory=item->weapon;
    if(!from||(from->held&&!gh_r804_broken362_model(&item->model))||from->room_weapon_drop_stage||
       gh_enemy_timers_loose_weapon_runtime_at(from,handle)!=item||item->attach_stage!=5||
       !gh_ems_dropped_live(owner->bindings->actor.entry.pools,factory,handle,&item->model,factory->kind)||
       !factory->loose_source_handle||(from!=retiring&&factory->loose_source_handle!=entry->handle))
        return retire_stop(frontier,0x312708);
    uint8_t *actor=item->model.root.bytes;
    if(gh_se_voice_detach_actor_002ce488(voices,&item->model)){
        const uint32_t pc=gh_se_voice_frontier(voices);
        return retire_stop(frontier,pc?pc:0x2ce488);
    }
    retire_put_word(actor+0x250,object_word(actor+0x250)|0x80000002u);
    gh_actor_motion_status moved=gh_enemy_timers_transfer_loose_factory(from,retiring,handle);
    if(moved)return retire_stop(frontier,0x312708);
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_mark_held_weapon_00312708(gh_enemy_ems *owner,
    uint32_t enemy_handle,gh_se_voice_engine *voices,uint32_t *frontier)
{
    if(!owner||!voices||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    ems_entry *entry=retire_find(owner,enemy_handle);
    if(!entry||!entry->enemy202)
        return retire_stop(frontier,0x1b79b0);
    gh_enemy_timers *timers=&entry->enemy202->timers;
    const gh_om_object *room_weapon=gh_enemy_timers_room_weapon(timers);
    if(room_weapon){
        /* +6EC points to an existing OM in this case. Mark the same object,
         * then end the borrow so the ordinary OM destructor retires it. */
        gh_room_pool_status status=gh_om_retire_mark_00312708(timers->room_weapon_factory,
            room_weapon->handle,voices,frontier);
        if(status)return retire_stop(frontier,*frontier?*frontier:0x312708);
        return gh_enemy_timers_release_room_weapon(timers);
    }
    gh_enemy_weapon_init *held=gh_enemy_timers_held_weapon_runtime(timers);
    if(!held||!held->weapon||held->attach_stage!=5||!held->model.ready||
       held->parent!=&entry->actor->view||
       held->parent_model!=&entry->enemy202->entry.initialize.model.model||
       held->model.external_owner!=held)
        return retire_stop(frontier,0x1b79b0);
    uint8_t *actor=held->weapon->object.view.bytes;
    if(!actor||held->weapon->object.view.size!=GH_ENEMY_WEAPON_363_BYTES||
       held->model.root.bytes!=actor||object_word(actor+0x214)!=0x42aa98||
       ((held->weapon->kind<0x361||held->weapon->kind>0x363)&&
        !(held->weapon->bindings.work==entry->enemy202->entry.b.work&&
          gh_enemy_entry_model_requests_weapon(held->parent_model,held->weapon->kind)))||
       (object_word(actor+0x2fc)>>16)!=held->weapon->kind)
        return retire_stop(frontier,0x312748);
    if(!(object_word(actor+0x250)&0x80000000u)){
        if(gh_se_voice_detach_actor_002ce488(voices,&held->model)){
            uint32_t pc=gh_se_voice_frontier(voices);
            return retire_stop(frontier,pc?pc:0x2ce488);
        }
        /* Original VT+4C 14E928 returns before publishing death. */
        retire_put_word(actor+0x250,object_word(actor+0x250)|0x80000002u);
    }
    /* 208858 clears +6EC. End only the corresponding native hierarchy
     * borrow; the same registered weapon survives to its own 30F8B0 visit. */
    const gh_enemy_entry *parent = &entry->enemy202->entry;
    const unsigned parent_room = parent->b.work->room;
    const int r501_deck_368 =
        parent_room == 0x501 && held->weapon->kind == 0x368 && parent->request.object_kind == 0x21c &&
        parent->request.dependency_kind == 0x202 && parent->request.dependency_flags == 1 &&
        parent->request.entry_number == 12 && parent->request.appearance == 24 &&
        parent->request.flags == 0x50110010u && gh_enemy_stage5_is_cem00_entry(&parent->request, 0x501) &&
        object_word(parent->object.view.bytes + 0x564) == 0x229 &&
        gh_registered_equipment_owner(parent, held, 0x368);
    /* R301's real EMS8 owns the same OM368/42AA98, even after its
     * raw parent is unlinked. Capture that immutable authorized holder
     * before208858 ends the native hierarchy borrow. */
    const gh_actor_model *parent_model = &parent->initialize.model.model;
    const int r301_guard_368 =
        parent_room == 0x301 && held->weapon->kind == 0x368 && parent->request.object_kind == 0x270 &&
        parent->request.dependency_kind == 0x202 && parent->request.dependency_flags == 1 &&
        parent->request.entry_number == 8 && !parent->request.appearance &&
        parent->request.flags == 0x14000010u &&
        gh_enemy_mixed_matches_runtime(&parent->request, 0x301, 0x229) &&
        parent->initialize.model.occurrence == 3 && parent_model->part_count == 30 &&
        parent->resource.kind == 0x270 && parent->resource.file_extent_known &&
        parent->resource.file_extent == 5085312u && parent->resource.file_extent <= parent->resource.size &&
        object_word(parent->object.view.bytes + 0x564) == 0x229 &&
        gh_registered_equipment_owner(parent, held, 0x368);
    /* The original second R802 wave's stamp11 requests379 through
     *54120040. Preserve its real holder before208858 clears +6EC
     * and ends the hierarchy borrow; the parent can retire first. */
    const int r802_wave_379 =
        parent_room == 0x802 && held->weapon->kind == 0x379 && parent->request.object_kind == 0x23a &&
        parent->request.dependency_kind == 0x23a && !parent->request.dependency_flags &&
        parent->request.entry_number == 11 && parent->request.appearance == 6 &&
        parent->request.flags == 0x54120040u && gh_enemy_stage8_is_cem00_entry(&parent->request, 0x802) &&
        parent->initialize.model.occurrence == 0 && parent->resource.kind == 0x23a &&
        parent->resource.file_extent_known && parent->resource.file_extent == 5620864u &&
        parent->resource.file_extent <= parent->resource.size &&
        object_word(parent->object.view.bytes + 0x564) == 0x23a &&
        gh_registered_equipment_owner(parent, held, 0x379);
    const uint16_t mixed_shield =
        (r802_wave_379 || r301_guard_368 || r501_deck_368 || (held->weapon->kind == 0x366 && (parent_room == 0x407 || parent_room == 0x803) &&
         gh_enemy_mixed_matches_runtime(&parent->request, (uint16_t)parent_room,
                                        object_word(parent->object.view.bytes + 0x564))))
            ? (uint16_t)parent_room
            : 0;
    if(gh_actor_model_clear_external_parent(&held->model,held))
        return retire_stop(frontier,0x1cf160);
    held->parent=NULL;
    held->parent_model=NULL;
    entry->mixed_shield_retire_room=mixed_shield;
    gh_actor_motion_status moved=gh_enemy_timers_queue_held_retirement(timers,&entry->retiring_weapon,held->weapon->handle);
    if(moved)return retire_stop(frontier,0x312708);
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status retire_weapon_hit(gh_enemy_weapon_init *held,unsigned i,uint32_t *frontier)
{
    if(!(held->hit_owned&(1u<<i)))return GH_ACTOR_MOTION_OK;
    gh_hitarea_object *hit=&held->hit[i];
    int original;
    if(gh_hitarea_object_clear_shapes_001fd580(hit,&original,frontier)||
       gh_hitarea_object_release_empty_001fe278(hit,frontier))
        return retire_stop(frontier,*frontier?*frontier:i?0x1fe148:0x1fe370);
    held->hit_owned&=(uint8_t)~(1u<<i);
    *hit=(gh_hitarea_object){0};
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status retire_weapon_mode3(gh_enemy_ems *owner,
    gh_enemy_full_retirement *call,uint32_t handle,const gh_enemy_retire_bindings *bindings,
    int detached,uint32_t *frontier)
{
    if(!owner||!call||!bindings||!frontier||!handle||owner->running||owner->closing||
       (call->stage&&(call->owner!=owner||call->handle!=handle||
        !same_retire_bindings(&call->bindings,bindings))))return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(call->stage==7)return GH_ACTOR_MOTION_OK;
    gh_enemy_timers *timers=NULL;
    gh_enemy_weapon_init *held=NULL;
    for(unsigned i=0;i<EMS_ROWS;i++){
        gh_enemy_weapon_init *candidate=gh_enemy_timers_held_weapon_runtime_at(&owner->entries[i].retiring_weapon,handle);
        if(candidate&&candidate->weapon->handle==handle){
            held=candidate;
            timers=&owner->entries[i].retiring_weapon;
            break;
        }
    }
    if(!held||!timers)return retire_stop(frontier,0x1c91b0);
    ems_entry *retiring_entry=NULL;
    for(unsigned i=0;i<EMS_ROWS;i++)if(timers==&owner->entries[i].retiring_weapon){retiring_entry=&owner->entries[i];break;}
    gh_enemy_weapon *weapon=held->weapon;
    gh_title_player_view *view=&weapon->object.view;
    uint8_t *actor=view->bytes;
    const uint16_t kind=weapon->kind;
    gh_room_pools *pools=weapon->bindings.pools;
    /* The registered retiring holder was authenticated before ending its
     * parent borrow. 366/368 use the same original 42AA98 destructor; only
     * 03AE takes its extra bank branch in 1C91B0. */
    const unsigned room=weapon->bindings.work->room;
    const int mixed_shield=retiring_entry&&kind==0x366&&
      (room==0x407||room==0x803)&&retiring_entry->mixed_shield_retire_room==room;
    const int r501_deck_368=retiring_entry && room==0x501 && kind==0x368 &&
      retiring_entry->mixed_shield_retire_room==0x501;
    /* The real1CF4A8 drop mints a different immutable receipt from
     *208858's still-held retirement. The parent may already be gone.
     * Validate its registered loose factory before starting the destructor;
     * thereafter the transaction owns the same factory through resource free. */
    const int r301_dropped_368 =
        retiring_entry && room == 0x301 && kind == 0x368 && weapon->r301_368_drop_issued == 1 &&
        weapon->loose_source_handle && weapon->loose_model == &held->model &&
        (call->stage ||
         gh_ems_dropped_live(owner->bindings->actor.entry.pools, weapon, handle, &held->model, 0x368));
    const int r301_guard_368=retiring_entry && room==0x301 && kind==0x368 &&
      (retiring_entry->mixed_shield_retire_room==0x301||r301_dropped_368);
    const int r802_wave_379 = retiring_entry && room == 0x802 && kind == 0x379 &&
        retiring_entry->mixed_shield_retire_room == 0x802;
    const int room_weapon =
        r802_wave_379 || r301_guard_368 || r501_deck_368 || mixed_shield ||
        (kind == 0x366 && (room == 0x200 || room == 0x203 || room == 0x204 || room == 0x205 ||
                           room == 0x206 || room == 0x300 || room == 0x304 || room == 0x400 ||
                           room == 0x403 || room == 0x405 || room == 0x503 || room == 0x508 ||
                           room == 0x600 || room == 0x601 || room == 0x604 || room == 0x606)) ||
        (kind == 0x368 && (room == 0x200 || room == 0x205 || room == 0x601 || room == 0x606)) ||
        (kind == 0x3b7 && (room == 0x204 || room == 0x607)) || (kind == 0x379 && room == 0x402);
    if((kind<0x361||kind>0x363)&&!room_weapon)
        return retire_stop(frontier,0x1c91b0);
    if(!call->stage){
        const gh_room_vector *primary,*secondary;
        if(!actor||view->size!=GH_ENEMY_WEAPON_363_BYTES||object_word(actor+0x214)!=0x42aa98||
           (object_word(actor+0x2fc)>>16)!=kind||
           (object_word(actor+0x250)&0xa0000000u)!=0xa0000000u||object_word(actor+0x650)||
           !held->model.ready||held->model.external_owner||held->model.external_borrowers||
           held->model.sound_borrowers||gh_room_registry_view(pools,0x754c30,&primary)||
           gh_room_registry_view(pools,0x754c58,&secondary))
            return retire_stop(frontier,0x1c91b0);
        uint8_t *bytes=secondary->allocation.pointer;
        unsigned at=0,primary_matches=0,secondary_matches=0;
        for(unsigned i=0;i<primary->count;i++)
            primary_matches+=object_word((uint8_t*)primary->allocation.pointer+4*i)==handle;
        for(unsigned i=0;i<secondary->count;i++)if(object_word(bytes+4*i)==handle){
            at=i;
            ++secondary_matches;
        }
        if(primary_matches!=1||secondary_matches!=(unsigned)!detached)
            return retire_stop(frontier,0x30f9a4);
        if(!detached){
            memmove(bytes+4*at,bytes+4*(at+1),4*(size_t)(secondary->count-at-1));
            --pools->vectors[3].count;
        }
        call->owner=owner;call->handle=handle;call->bindings=*bindings;call->stage=1;
    }
    if(call->stage==1){
        gh_actor_motion_status status=retire_weapon_hit(held,1,frontier);
        if(status)return status;
        actor[0x654]=actor[0x655]=actor[0x656]=actor[0x657]=0xff;
        call->stage=2;
    }
    if(call->stage==2){
        if(!bindings->release_effect)return retire_stop(frontier,0x306200);
        gh_actor_motion_status status=bindings->release_effect(bindings->effect_context,view,8,2,frontier);
        if(status)return status;
        call->stage=3;
    }
    if(call->stage==3){
        if(object_word(actor+0x68c))return retire_stop(frontier,0x1b79b0);
        retire_put_word(actor+0x214,0x428a20);view->original_vtable214=0x428a20;
        uint64_t key;
        memcpy(&key,actor+0x540,sizeof(key));
        uint32_t changed;
        if(gh_collision_scroll_set_key_enabled_001331b8(held->actors,held->scroll,key,0,&changed))
            return retire_stop(frontier,0x1331b8);
        if(gh_collision_solid_release_unit_001347e8(owner->bindings->actor.solids,view,frontier))
            return retire_stop(frontier,*frontier?*frontier:0x1347e8);
        gh_actor_motion_status status=retire_weapon_hit(held,0,frontier);
        if(status)return status;
        call->stage=4;
    }
    if(call->stage==4){
        gh_game_objects *resources=weapon->bindings.room_objects;
        int ready=0;
        gh_object_status status=gh_game_objects_check_ready_001ff238(resources,kind,
            &weapon->bindings.resources,&ready,frontier);
        if(status!=GH_OBJECT_OK&&status!=GH_OBJECT_MISSING)return retire_stop(frontier,*frontier?*frontier:0x1fe9b8);
        if(!ready){
            resources=weapon->bindings.global_objects;
            status=gh_game_objects_check_ready_001ff238(resources,kind,&weapon->bindings.resources,&ready,frontier);
            if(status!=GH_OBJECT_OK&&status!=GH_OBJECT_MISSING)return retire_stop(frontier,*frontier?*frontier:0x1fe9b8);
        }
        if(!ready||resources!=weapon->resource_owner)return retire_stop(frontier,0x1fe9b8);
        if(gh_game_objects_release_event_001fed78(resources,kind,weapon->resource.bytes,
            bindings->release_sound_slot,bindings->sound_context,frontier))
            return retire_stop(frontier,*frontier?*frontier:0x1fed78);
        weapon->resource_owner=NULL;
        call->stage=5;
    }
    if(call->stage==5){
        retire_put_word(actor+0x214,0x41eaf0);view->original_vtable214=0x41eaf0;
        if(gh_collision_pair_shapes_retire_model_native(held->shapes.pairs,&held->model)||
           gh_hitarea_forget_actor_native(weapon->bindings.init,view))
            return retire_stop(frontier,0x1496c0);
        gh_actor_model_status status=gh_actor_model_retire_001496c0(&held->model,&call->model,frontier);
        if(status)return *frontier?model_error(status):retire_stop(frontier,0x1496c0);
        call->stage=6;
    }
    if(weapon->object.view.bytes&&gh_game_title_player_release(&weapon->object))
        return retire_stop(frontier,0x30f5a0);
    if(gh_room_object_unregister(pools,handle,weapon))return retire_stop(frontier,0x30fa08);
    weapon->handle=0;
    gh_actor_motion_status status=gh_enemy_timers_finish_weapon_retirement(timers,held);
    if(status)return retire_stop(frontier,0x1c91b0);
    if(retiring_entry)retiring_entry->mixed_shield_retire_room=0;
    call->stage=7;
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_ems_retire_weapon_0030f8b0(gh_enemy_ems *owner,
    gh_enemy_full_retirement *call,uint32_t handle,const gh_enemy_retire_bindings *bindings,
    uint32_t *frontier)
{
    return retire_weapon_mode3(owner,call,handle,bindings,0,frontier);
}

gh_actor_motion_status gh_enemy_ems_destroy_detached_weapon_001c91b0(gh_enemy_ems *owner,
    gh_enemy_full_retirement *call,uint32_t handle,const gh_enemy_retire_bindings *bindings,
    uint32_t *frontier)
{
    return retire_weapon_mode3(owner,call,handle,bindings,1,frontier);
}

gh_actor_motion_status gh_enemy_ems_retire_0030f8b0(gh_enemy_ems *owner,gh_enemy_full_retirement *call,
    uint32_t handle,const gh_enemy_retire_bindings *bindings,uint32_t *frontier)
{
    gh_actor_motion_status status=retire_mode3(owner,call,handle,NULL,bindings,frontier);
    if(status||call->stage==7)return status;
    ems_devil *devil = devil_by_handle(owner, handle);
    if (devil)
      return gh_enemy_ems_finish_detached_mode3(owner, call, handle, &devil->factory.entry, frontier);
    ems_entry *entry=retire_find(owner,handle);
    return gh_enemy_ems_finish_detached_mode3(owner,call,handle,entry?entry->registry_owner:NULL,frontier);
}

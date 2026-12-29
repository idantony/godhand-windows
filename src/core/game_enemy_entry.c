#include "game_enemy_entry.h"
#include "game_enemy_entry_retained.h"
#include "game_actor_motion_r200_grab.h"
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r701_walk.h"
#include "game_actor_motion_r600_initial.h"
#include "game_actor_motion_r506_grab.h"
#include "game_enemy_3031.h"
#include "game_enemy_row2.h"
#include "game_enemy_2a2.h"
#include "game_enemy_2ad.h"
#include <string.h>
static uint32_t word(const uint8_t*p,size_t o){uint32_t v;memcpy(&v,p+o,4);return v;}
static void put(uint8_t*p,size_t o,uint32_t v){memcpy(p+o,&v,4);}
static void half(uint8_t*p,size_t o,uint16_t v){memcpy(p+o,&v,2);}
static gh_actor_model_status fail(gh_enemy_entry*s,uint32_t pc){s->frontier=pc;return GH_ACTOR_MODEL_UNSUPPORTED;}
static int same_request(const gh_enemy_request*a,const gh_enemy_request*b){return a->object_kind==b->object_kind&&!memcmp(a->position_xyz,b->position_xyz,12)&&a->yaw_bits==b->yaw_bits&&a->flags==b->flags&&a->dependency_kind==b->dependency_kind&&a->dependency_flags==b->dependency_flags&&a->appearance==b->appearance&&a->entry_number==b->entry_number;}
/* 290770 detaches the manager slot. A marked actor's existing objects
 * and effects keep their room registration until 30F8B0. */
static int manager_slot_matches(const gh_enemy_entry *entry,int unlinked)
{
 if(!entry->b.init||entry->slot<0||entry->slot>=64)return 0;
 const int owns=entry->b.init->enemy_actors[entry->slot]==&entry->object;
 /* The final Move can consume the mark bit before its
  * virtual tail. Keep its registry/resource until physical mode3. */
 /* EM76's room-controlled body has 0x400 in place of the regular
  * 0x20 bit. 290770 already consumed the manager link and bit 1. */
 /* 25F1F0 publishes the fade bit before releasing the slot. Stage 9
  * of this same body update then consumes bit 1 of the removal mark.
  * Rendering and object-type flags need not match across actors. */
 if (unlinked == 4) {
   const uint8_t *p = entry->object.view.bytes;
   return !entry->published && !owns && p && (word(p, 0x250) & 0x80010002u) == 0x80010000u &&
          (word(p, 0x2f4) & 0x00ffffffu) == 0x040202u && p[0x531] == 0xff && (word(p, 0x62c) & 4u);
 }
 if (unlinked == 3)
   return !entry->published && !owns && entry->object.view.bytes &&
          word(entry->object.view.bytes, 0x250) == 0x80210400u;
 if (unlinked == 2)
   return !entry->published && !owns && entry->object.view.bytes &&
          (word(entry->object.view.bytes, 0x250) & 0x80210022u) == 0x80210020u;
 if(unlinked)return !entry->published&&!owns&&
    (word(entry->object.view.bytes,0x250)&0x80000002u)==0x80000002u;
 return entry->published&&owns&&entry->b.init->enemies[entry->slot*20+16]==1;
}

static int entry_model_matches(const gh_actor_model *model,int unlinked)
{
 if(!model||model->native_identity!=model||!model->bound||!model->parts_ready||
    !model->root.bytes||model->root.size<0x1978||!model->enemy_entry)return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 if(model!=&entry->initialize.model.model||!entry->handle||!entry->b.work||!entry->b.pools||
    model->work!=entry->b.work||model->pools!=entry->b.pools||
    model->root.bytes!=entry->object.view.bytes||
    model->root.size!=entry->object.view.size||
    model->root.alias_f0!=entry->object.view.alias_f0||
    !manager_slot_matches(entry,unlinked)||model->root.original_vtable214!=0x4479c8||word(model->root.bytes,0x214)!=0x4479c8)return 0;
 void *registered=NULL;
 if(gh_room_object_lookup(entry->b.pools,entry->handle,GH_ROOM_OBJECT_ENEMY,entry,&registered)||
    registered!=&entry->object)return 0;
 unsigned occurrence;
 if(entry->initialize.model.resource!=entry->resource.bytes||
    gh_enemy_model_occurrence_002ddea0(entry->request.object_kind,
        entry->request.dependency_kind,&occurrence)||entry->initialize.model.occurrence!=occurrence)return 0;
 uint32_t expected_dependency=entry->request.dependency_kind;
 /* Original 2082EC/208330/208374 select TXE0/1/2 before writing 227/228/229.
  * The request and selected model occurrence retain the original dependency. */
 unsigned txe_occurrence;uint32_t exchanged;
 if(gh_enemy_texture_exchange_selection_002082c0(expected_dependency,entry->request.dependency_flags,
    &txe_occurrence,&exchanged))expected_dependency=exchanged;
 const uint8_t *actor=model->root.bytes;
 return (word(actor,0x2fc)>>16)==entry->request.object_kind&&
    word(actor,0x564)==expected_dependency&&
    (word(actor,0x640)&0xffffu)==entry->request.entry_number;
}

gh_actor_model_status gh_enemy_set_no_lost_00274140(const gh_actor_model*m,uint32_t*pc)
{
 if(!pc)return GH_ACTOR_MODEL_ARGUMENT;*pc=0x274140;
 if(!gh_enemy_entry_model_has_registered_resource(m))return GH_ACTOR_MODEL_ARGUMENT;
 put(m->root.bytes,0x16d4,word(m->root.bytes,0x16d4)|0x1000u);*pc=0;return GH_ACTOR_MODEL_OK;
}

int gh_enemy_entry_model_is_registered(const gh_actor_model *model)
{
 return entry_model_matches(model,0);
}

/* 2905D0 and 2022D0 retain independent copies of the original request.
 * Check both before borrowing a live cEm00. Mutable AI fields, transformed
 * dependency aliases and the actor's current XYZ are not spawn metadata. */
int gh_enemy_entry_matches_spawn(const gh_enemy_entry *e, const gh_boot_work *work,
                                 const gh_game_init_state *init)
{
  return e && work && init && e->b.work == work && e->b.init == init &&
         e->entry_room == (uint16_t)work->room && e->initialize.root == &e->object.view &&
         same_request(&e->request, &e->initialize.request) &&
         gh_enemy_entry_model_is_registered(&e->initialize.model.model);
}

/* 23566C and 11BAF8 share EM02 MD2. Match the published lender,
 * including the room's actual MD bytes, across C80, C88 and C90. */
#include "game_actor_motion_r301_em0c_grab.h"
int gh_enemy_entry_model_is_md2_grab_lender(const gh_actor_model *model)
{
  /* R702 EMS2 owns original EM1E MD2, the same23566C/11BAF8
  * C5C/C80/C88/C90 capture family. Keep its actual registered lender. */
  if (model && model->enemy_entry && model->work) {
    const gh_enemy_entry *e = model->enemy_entry;
    const gh_actor_motion_bindings own = {.model = (gh_actor_model *)model,
                                          .work = model->work,
                                          .resource = e->resource.bytes,
                                          .resource_bytes = e->resource.file_extent};
    if (gh_r506_md2_grab_resource(&own) || gh_r702_md2_binding(&own) || gh_r301_em0c_grab_resource(&own))
      return 1;
  }

 if(!model||!model->work||model->root.size<=0x1650||
    !gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 /* R102's native EMS stamp19 is the same published EM02 MD2 lender:
  * 439FE0[20A-202] ->23593C ->129718(arg0), PL01/08. Keep this
  * resource identity through C80/C88/C90, not only at the 4C entry. */
 const int r102_gate_md2 = model->work->room == 0x102 && entry->request.entry_number == 19 &&
                           entry->request.appearance == 3 && !entry->request.flags &&
                           (word(model->root.bytes, 0x640) & 0xffffu) == 19 &&
                           word(model->root.bytes, 0x564) == 0x20a && !word(model->root.bytes, 0x1644);
 if (model->work != entry->b.work ||
     (model->work->room != 0x100 && !r102_gate_md2 &&
      !(model->work->room == 0x101 &&
        (entry->request.entry_number == 20 ||
         (entry->request.entry_number == 7 && entry->request.appearance == 1 &&
          entry->request.flags == 0x08000000u && word(model->root.bytes, 0x1644) == 0x08000000u)))))
   return 0;
 return entry->request.object_kind==0x202&&entry->request.dependency_kind==0x20a&&
    !entry->request.dependency_flags&&entry->initialize.model.occurrence==2&&
    model->root.bytes[0x1650]==entry->request.appearance&&
    entry->resource.file_extent>=0xc98&&!word(model->root.bytes,0x6ec);
}

/* Keep the published MD2 and its assigned key across 253DE8 and 257948. */
int gh_enemy_entry_model_is_r101_md2_carrier(const gh_actor_model *model)
{
 return gh_enemy_entry_model_is_md2_grab_lender(model)&&model->work->room==0x101&&
    model->enemy_entry->request.entry_number==7&&word(model->root.bytes,0x560)==0x3e3;
}

/* The MD2 slide, its attached effects and the later body contact share
 * a published actor. Its phase can advance between those callbacks. */
int gh_enemy_entry_model_is_r101_slide_owner(const gh_actor_model *model)
{
 /* 2236E8 uses MD2 for both upstairs placements. The second retains
  * its keycard through the attack and its delayed dust and voice cues.
  * The appearance-6 actor uses the same MD2 and carries no key. */
 if(gh_enemy_entry_model_is_r101_md2_carrier(model))return 1;
 if(!model||!model->work||model->work->room!=0x101||
    !gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 return entry->request.object_kind==0x202&&entry->request.dependency_kind==0x20a&&
    model->root.bytes[0x1650]==entry->request.appearance&&
    ((entry->request.entry_number==20&&!entry->request.appearance)||
     (entry->request.appearance==6&&gh_enemy202_is_room_supported_profile(&entry->request,0x101)&&
      !entry->exchange_item&&word(model->root.bytes,0x560)==0xffff&&
      !word(model->root.bytes,0x1644)&&!word(model->root.bytes,0x6ec)))&&
    !entry->request.flags&&!entry->request.dependency_flags&&entry->initialize.model.occurrence==2&&
    entry->resource.file_extent>=0x9b0;
}

/* 274FE8 may enter 257948 without changing the retained Take.
 * MD2 can complete a slide with no prior hit or with a 12-point
 * kick still recorded. Check that same loss across C1 and 262AA8. */
int gh_enemy_entry_model_has_r101_md2_recovery(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_r101_slide_owner(model))return 0;
 const uint8_t *p=model->root.bytes;
 const uint32_t health=word(p,0x548),hp=health>>16;
 const uint32_t saved=word(p,0x17ac),power=word(p,0x17b4);
 return hp&&hp<0x8000u&&((!saved&&!power)||
    (power==12&&saved==hp+12u&&saved<=(health&0xffffu)));
}

/* 207D90 draws once. A later contact must keep that selection, including
 * the indirect 9C1 value. The attack does not roll or resolve the drop. */
int gh_enemy_entry_has_exchange_item(const gh_enemy_entry *entry)
{
 return entry&&entry->published&&entry->object.view.bytes&&entry->object.view.size>=0x564&&
    (entry->exchange_item==0x3c3||entry->exchange_item==0x9c1)&&
    word(entry->object.view.bytes,0x560)==entry->exchange_item;
}

/* 2952D0 requested EM00 and TXE0 published EM27. Keep the
 * original resource and occurrence through the fourth arena wave. */
int gh_enemy_entry_model_is_r101_wave4(const gh_actor_model *model)
{
 if(!model||!model->work||model->work->room!=0x101||
    !gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const gh_enemy_request *r=&entry->request;
 return gh_enemy202_is_r101_wave4_stamp(r->entry_number)&&r->appearance==6&&
    gh_enemy202_is_room_supported_profile(r,0x101)&&model->root.size>0x1650&&
    model->root.bytes[0x1650]==6&&word(model->root.bytes,0x564)==0x227&&
    !entry->initialize.model.occurrence;
}

/* The two upstairs MD0 guards use TXE0's 227 handler. Registration
 * verifies the live stamp, runtime dependency, selected MD and generation.
 * The assigned drop distinguishes both guards from stamp 9's keycard. */
int gh_enemy_entry_model_is_r101_gate_guard(const gh_actor_model *model)
{
 if(!model||!model->work||model->work->room!=0x101||
    !gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const gh_enemy_request *r=&entry->request;
 return (r->entry_number==10||r->entry_number==11)&&r->object_kind==0x202&&
    r->dependency_kind==0x200&&r->dependency_flags==1&&!r->flags&&
    r->appearance==4&&model->root.bytes[0x1650]==4&&
    !entry->initialize.model.occurrence&&gh_enemy_entry_has_exchange_item(entry);
}

/* 2952D0 admits EM04 entries 8/9. TXE0 publishes EM27 on the same MD0.
 * Registration ties kind, stamp, runtime dependency and model occurrence
 * to the original request and verifies the allocation and file generation. */
int gh_enemy_entry_model_is_r103_balcony(const gh_actor_model *model)
{
 if(!model||!model->work||model->work->room!=0x103||!gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 return gh_enemy204_is_r103_entry(&entry->request,model->work->room)&&
    entry->request.appearance==10&&model->root.bytes[0x1650]==10&&gh_enemy_entry_has_exchange_item(entry);
}

/* These placements request EM00 on MD0. Registration checks the actual
 * stamp, slot, runtime exchange to EM27 and retained MD resource. */
static int placed_em27(const gh_actor_model *model)
{
 const gh_enemy_entry *entry=model->enemy_entry;
 const unsigned stamp=entry->request.entry_number;
 const int placed=(model->work->room==0x101&&stamp==21&&entry->resource.file_extent>=0x540)||
    (model->work->room==0x105&&stamp==2&&entry->resource.file_extent>=0x140)||
    (model->work->room==0x102&&stamp==4&&entry->resource.file_extent>=0x150);
 return placed&&entry->request.object_kind==0x202&&entry->request.dependency_kind==0x200&&
    entry->request.dependency_flags==1&&!entry->request.flags&&
    !entry->request.appearance&&!model->root.bytes[0x1650]&&!entry->initialize.model.occurrence;
}

int gh_enemy_entry_model_is_placed_em27(const gh_actor_model *model)
{
 return model&&model->work&&gh_enemy_entry_model_has_registered_resource(model)&&placed_em27(model);
}

int gh_enemy_entry_model_is_marked_em27(const gh_actor_model *model)
{
 return model&&model->work&&model->enemy_entry&&!model->enemy_entry->published&&
    gh_enemy_entry_model_has_marked_resource(model)&&placed_em27(model);
}

int gh_enemy_entry_model_is_r105_em27(const gh_actor_model *model)
{
 return model&&model->work&&model->work->room==0x105&&gh_enemy_entry_model_is_placed_em27(model);
}

static int em1f_same_source(const gh_object_source_witness *a, const gh_object_source_witness *b)
{
  return a->owner && a->owner == b->owner && a->owner_identity == b->owner_identity &&
         a->generation == b->generation && a->bytes == b->bytes && a->size == b->size && a->kind == b->kind;
}
static int em1f_clone_resource(const gh_enemy_entry *e)
{
  const gh_enemy_em1f_parent *p = &e->em1f_parent;
  return p->entry && p->object && p->view && p->handle && p->pools == e->b.pools && p->work == e->b.work &&
         p->init == e->b.init && e->argument == p->handle && e->initialize.entry_parent == p->view &&
         e->resource.kind == 0x21f && e->resource.file_extent_known &&
         e->resource.file_extent == 1312256u && em1f_same_source(&p->source, &e->resource.source) &&
         !gh_game_objects_validate_source(p->source.owner, &p->source, e->resource.bytes,
                                          e->resource.file_extent);
}

static int entry_model_resource_matches(const gh_actor_model *model,int unlinked)
{
 if(!entry_model_matches(model,unlinked))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const gh_object_view *resource=&entry->resource;
 if(gh_enemy_em1f_clone_request(&entry->request,entry->b.work->room)&&!em1f_clone_resource(entry))return 0;
 gh_game_objects *holder=entry->resource_from_room?entry->b.room_objects:entry->b.global_objects;
 if(!holder||!resource->bytes||!resource->file_extent_known||!resource->file_extent||
    resource->file_extent>resource->size||resource->kind!=entry->request.object_kind||
    resource->source.owner!=holder||resource->source.kind!=resource->kind||
    gh_game_objects_validate_source(holder,&resource->source,resource->bytes,resource->file_extent))return 0;
 gh_object_view held;gh_bundle_entry md;
 return !gh_game_objects_find(holder,resource->kind,&held)&&held.bytes==resource->bytes&&
    held.file_extent_known&&held.file_extent==resource->file_extent&&held.file_extent<=held.size&&
    !gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",entry->initialize.model.occurrence,&md)&&
    model->script.bytes==md.bytes&&model->script.size==md.size;
}

int gh_enemy_entry_model_has_released_body(const gh_actor_model *model)
{
  return entry_model_resource_matches(model, 4);
}

static int gh_enemy_entry_model_has_unlinked_resource(const gh_actor_model *model)
{
  return entry_model_resource_matches(model, 1) || entry_model_resource_matches(model, 2);
}

int gh_enemy_entry_model_has_registered_resource(const gh_actor_model *model)
{
 return entry_model_resource_matches(model,0);
}

int gh_enemy_entry_is_em1f_primary(const gh_enemy_entry *e)
{
  if (!e || !e->b.work || e->b.work->room != 0x703 || !e->b.init || e->request.object_kind != 0x21f ||
      e->request.dependency_kind != 0x21f || e->request.flags || e->request.dependency_flags ||
      e->request.appearance || e->request.entry_number || e->initialize.model.occurrence ||
      e->initialize.model.model.part_count != 29 || e->resource.file_extent != 1312256u ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model))
    return 0;
  const uint8_t *p = e->object.view.bytes;
  return p[0x615] && !(word(p, 0x16d4) & 0x100000u) && e->b.init->enemy_em1f_primary == &e->object;
}
const gh_title_player_view *gh_enemy_em1f_clone_parent(const gh_enemy_entry *e)
{
  if (!e || !e->b.work || !gh_enemy_em1f_clone_request(&e->request, e->b.work->room))
    return NULL;
  const gh_enemy_em1f_parent *p = &e->em1f_parent;
  if (!p->entry || !p->object || !p->view || !p->handle || p->pools != e->b.pools || p->init != e->b.init ||
      p->work != e->b.work || e->argument != p->handle)
    return NULL;
  void *registered = NULL;
  /* Resolve before touching a parent owner which may have retired. */
  if (gh_room_object_lookup(e->b.pools, p->handle, GH_ROOM_OBJECT_ENEMY, p->entry, &registered) ||
      registered != p->object)
    return NULL;
  const gh_enemy_entry *parent = p->entry;
  if (&parent->object != p->object || &parent->object.view != p->view || parent->handle != p->handle ||
      parent->b.pools != p->pools || parent->b.init != p->init || parent->b.work != p->work ||
      !gh_enemy_entry_is_em1f_primary(parent) || !em1f_same_source(&p->source, &parent->resource.source))
    return NULL;
  return p->view;
}
/* Movement, attack and cue tables run on the primary and its registered
 * 260890 children. Creation and damage retain separate rules. */
int gh_enemy_entry_is_em1f_combatant(const gh_enemy_entry *e)
{
  if (!e || !e->b.work || e->b.work->room != 0x703 || e->request.object_kind != 0x21f)
    return 0;
  return gh_enemy_stage7_is_cem00_entry(&e->request, 0x703) ||
         /* The child owns its actor and shared DAT epoch after the primary
          * retires. model_is_em1f_clone verifies the captured birth parent
          * token and source without dereferencing a retired parent entry.
          * Init/appearance still use clone_parent's live-parent resolution. */
         gh_enemy_entry_model_is_em1f_clone(&e->initialize.model.model);
}
int gh_enemy_entry_model_is_em1f_clone(const gh_actor_model *model)
{
  if (!model || !model->enemy_entry || !model->work || model->work->room != 0x703 ||
      !gh_enemy_em1f_clone_request(&model->enemy_entry->request, 0x703) || model->part_count != 29 ||
      model->enemy_entry->initialize.model.occurrence ||
      !gh_enemy_entry_model_has_registered_resource(model))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  return word(p, 0x1644) == e->request.flags && !word(p, 0x164c) && p[0x1650] == e->request.appearance &&
         p[0x1651] == 0xff && word(p, 0x628) == e->em1f_parent.handle;
}

int gh_enemy_entry_model_has_r400_death_tail_resource(const gh_actor_model *model)
{
  if (!model || !model->work || model->work->room != 0x400 || !model->enemy_entry || !model->root.bytes ||
      model->root.size < 0x1978)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  return !e->request.flags && gh_enemy_r400_em10_model(&e->request, word(p, 0x564), NULL) &&
         word(p, 0x2f4) == 0x40202u && !(word(p, 0x548) >> 16) && word(p, 0x17ac) && word(p, 0x17ac) <= 3 &&
         word(p, 0x17b4) == 3 && entry_model_resource_matches(model, 2);
}

/*2097E0 consumes mark bit2 before the last2714E8 call. The existing
 * unlinked2 contract retains all registry, generation and MD ownership
 * checks while matching the original mark-consumed actor flags. */
int gh_enemy_entry_model_has_r700_death_tail_resource(const gh_actor_model *model)
{
  if (!model || !model->work || model->work->room != 0x700 || !model->enemy_entry || !model->root.bytes ||
      model->root.size < 0x1978 || model->part_count != 33)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  return e->request.object_kind == 0x276 && e->request.dependency_kind == 0x276 &&
         !e->request.entry_number && e->resource.file_extent == 5777856 && word(p, 0x2f4) == 0x01040202u &&
         !(word(p, 0x548) >> 16) && (word(p, 0x16d4) & 2u) && word(p, 0x560) == 0x9c2 &&
         entry_model_resource_matches(model, 3);
}
int gh_enemy_entry_model_has_r703_death_tail_resource(const gh_actor_model *model)
{
  if (!model || !model->work || model->work->room != 0x703 || !model->enemy_entry || !model->root.bytes ||
      model->root.size < 0x1980 || model->part_count != 29)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  const unsigned before = word(p, 0x17ac), power = word(p, 0x17b4);
  return e->request.object_kind == 0x21f && e->request.dependency_kind == 0x21f &&
         gh_enemy_stage7_is_cem00_entry(&e->request, 0x703) && !e->request.flags &&
         !e->request.dependency_flags && !e->initialize.model.occurrence &&
         e->resource.file_extent == 1312256u && word(p, 0x2f4) == 0x40202u && !(word(p, 0x548) >> 16) &&
         p[0x615] == 1 && before > 0 && before <= power &&
         (power == 10 || power == 20 ||
          (power == 3 && before <= 3 && !p[0x17c3] && word(p, 0x17a4) >= 3 && word(p, 0x17a8) >= 3)) &&
         entry_model_resource_matches(model, 2);
}
/* The original mode3 mark has been consumed inside the final Move.
 * Preserve the same EMS/MD/source-generation checks with manager unlinked. */
/* One retained-source certificate for authored MD0 and MD1/TXE0 R802.
 * It validates the consumed mark, manager/registry/source/MD generation. */
int gh_enemy_entry_model_has_r802_death_tail_resource(const gh_actor_model *model)
{
  if (!model || !model->work || model->work->room != 0x802 || !model->enemy_entry || !model->root.bytes ||
      model->root.size < 0x1978)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  const unsigned dep = e->request.dependency_kind, before = word(p, 0x17ac), power = word(p, 0x17b4);
  const unsigned md1 = dep == 0x242;
  return (dep == 0x23a || md1) && e->request.object_kind == 0x23a && e->request.entry_number < 8 &&
         !e->request.appearance && (!e->request.dependency_flags || md1) &&
         gh_enemy_stage8_is_cem00_entry(&e->request, 0x802) && e->initialize.model.occurrence == md1 &&
         model->part_count == (md1 ? 40u : 30u) &&
         word(p, 0x564) == (md1 && e->request.dependency_flags ? 0x243u : dep) &&
         e->resource.kind == 0x23a && e->resource.file_extent == 5620864u && word(p, 0x2f4) == 0x40202u &&
         !(word(p, 0x548) >> 16) && before && before <= power && (power == 10 || power == 20) &&
         entry_model_resource_matches(model, 2);
}
int gh_enemy_entry_model_has_r702_death_tail_resource(const gh_actor_model *model)
{
  if(model&&model->work&&model->work->room==0x802)
    return gh_enemy_entry_model_has_r802_death_tail_resource(model);
  if (model && model->work && model->work->room == 0x701 && model->enemy_entry && model->root.bytes &&
      model->root.size >= 0x1978 && model->part_count == 30) {
    const gh_enemy_entry *e = model->enemy_entry;
    const uint8_t *p = model->root.bytes;
    const unsigned before = word(p, 0x17ac), power = word(p, 0x17b4);
    return e->request.object_kind == 0x21d && gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) &&
           (e->request.dependency_kind == 0x203 || e->request.dependency_kind == 0x216 ||
            e->request.dependency_kind == 0x224 || e->request.dependency_kind == 0x225) &&
           e->resource.file_extent == 5155392u && word(p, 0x2f4) == 0x40202u && !(word(p, 0x548) >> 16) &&
           before && before <= power && (power == 10 || power == 20) &&
           entry_model_resource_matches(model, 2);
  }
  if (!model || !model->work || model->work->room != 0x702 || !model->enemy_entry || !model->root.bytes ||
      model->root.size < 0x1978 || (model->part_count != 30 &&
        !(model->part_count==32&&model->enemy_entry->request.dependency_kind==0x20d&&
          model->enemy_entry->request.entry_number==2&&model->enemy_entry->initialize.model.occurrence==4)))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  const unsigned before = word(p, 0x17ac), power = word(p, 0x17b4);
  return e->request.object_kind == 0x21e && gh_enemy_stage7_is_cem00_entry(&e->request, 0x702) &&
         (e->request.dependency_kind == 0x201 || e->request.dependency_kind == 0x224 ||
          e->request.dependency_kind == 0x225 ||
          (e->request.dependency_kind==0x20d&&e->request.entry_number==2&&model->part_count==32&&
           e->initialize.model.occurrence==4)) &&
         e->resource.file_extent == 5711488u && word(p, 0x2f4) == 0x40202u && !(word(p, 0x548) >> 16) &&
         before && before <= power && (power == 10 || power == 20) &&
         entry_model_resource_matches(model, 2);
}

/* 208BE0 consumes mark bit2 before its final2714E8 in the same Move.
 * Keep the unlinked registered resource, not the pre-consumption mark form. */
int gh_enemy_entry_model_has_r501_death_tail_resource(const gh_actor_model *model)
{
  if (!model || !model->work || model->work->room != 0x501 || !model->enemy_entry || !model->root.bytes ||
      model->root.size < 0x1978 || model->part_count != 30)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  const unsigned before = word(p, 0x17ac), power = word(p, 0x17b4);
  static const uint16_t dependencies[4] = {0x217, 0x202, 0x203, 0x216};
  return e->request.object_kind == 0x217 && e->request.entry_number < 4 &&
         e->request.dependency_kind == dependencies[e->request.entry_number] &&
         e->request.flags == 0x44080000u && !e->request.appearance && !e->request.dependency_flags &&
         gh_enemy_stage5_is_cem00_entry(&e->request, 0x501) && e->resource.kind == 0x217 &&
         e->resource.file_extent == 4801920u && word(p, 0x2f4) == 0x40202u && !(word(p, 0x548) >> 16) &&
         before && before <= power && (power == 3 || power == 4 || power == 10 || power == 20) &&
         entry_model_resource_matches(model, 2);
}
/* Original13C8's registered resource after290770 consumes mark bit2. */
int gh_enemy_entry_model_has_r600_death_tail_resource(const gh_actor_model *model)
{
  if (!model || !model->work || model->work->room != 0x600 || !model->enemy_entry || !model->root.bytes ||
      model->root.size < 0x1978 || model->part_count != 30)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  const unsigned before = word(p, 0x17ac), power = word(p, 0x17b4);
  /* Variant1 original209E10 exit has no hit/debit ledger and no drop.
   * Only its marked1040202 tail borrows the already released resource. */
  if (gh_r600_initial_md_matches(e) && e->resource.kind == 0x20d && e->resource.file_extent_known &&
      e->resource.file_extent == 5121344u && !(word(p, 0x548) >> 16) && !p[0x54a] && !p[0x54b] &&
      word(p, 0x2f4) == 0x1040202u)
    return entry_model_resource_matches(model, 2);
  return e->request.object_kind == 0x20d &&
         ((e->request.entry_number >= 20 && e->request.entry_number <= 25 && !e->request.appearance) ||
          (e->request.entry_number >= 27 && e->request.entry_number <= 30 && e->request.appearance == 6)) &&
         e->request.flags == 0x44020000u && gh_enemy_stage6_is_cem00_entry(&e->request, 0x600) &&
         e->resource.kind == 0x20d && e->resource.file_extent == 5121344u && !(word(p, 0x548) >> 16) &&
         ((word(p, 0x2f4) == 0x40202u && before && before <= power &&
           (power == 1 || power == 3 || power == 4 || power == 10 || power == 20)) ||
          /*Resource identity only; the variant1 consumer separately proves
           * its real209E10/251614 source and released captured C1. */
          word(p, 0x2f4) == 0x1040202u) &&
         entry_model_resource_matches(model, 2);
}
/* 290770 has unlinked this actor. Only its paid, marked MD3 tail can
 * finish the spring check with the original resource still retained. */
int gh_enemy_entry_model_has_r301_guard_death_tail_resource(const gh_actor_model *m)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x301 || e->b.work != m->work || !m->root.bytes ||
      m->root.size < 0x1978 || m->part_count != 30 || e->request.object_kind != 0x270 ||
      e->request.dependency_kind != 0x202 || e->request.dependency_flags != 1 ||
      e->request.entry_number != 8 || e->request.appearance || e->request.flags != 0x14000010u ||
      e->initialize.model.occurrence != 3 || !gh_enemy_mixed_is_cem00_entry(&e->request, 0x301) ||
      e->resource.kind != 0x270 || !e->resource.file_extent_known || e->resource.file_extent != 5085312u)
    return 0;
  const uint8_t *p = m->root.bytes;
  const uint32_t before = word(p, 0x17ac), paid = word(p, 0x17b4);
  return word(p, 0x2f4) == 0x40202u && !(word(p, 0x548) >> 16) && before && before <= paid &&
         before <= (word(p, 0x548) & 0xffffu) && (paid == 3 || paid == 6) && word(p, 0x564) == 0x229 &&
         word(p, 0x1644) == 0x04000010u && word(p, 0x1648) == 0x202 && word(p, 0x164c) == 1 && !p[0x1650] &&
         p[0x1651] == 8 && gh_enemy_entry_model_has_unlinked_resource(m);
}
/* R205 original TXE228 remains registered while authored trail borrowers
 * retain its real object after290770. This grants no live-actor admission. */
int gh_enemy_entry_model_has_r205_carrier_death_tail_resource(const gh_actor_model *model)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x205 || e->b.work != model->work || !model->root.bytes ||
      model->root.size < 0x1978 || model->part_count != 30 || e->request.object_kind != 0x201 ||
      e->request.dependency_kind != 0x201 || e->request.dependency_flags != 1 ||
      e->request.entry_number != 1 || e->request.appearance || e->request.flags != 0x40000000u ||
      e->initialize.model.occurrence != 1 || !gh_enemy_stage2_is_cem00_entry(&e->request, 0x205) ||
      e->resource.kind != 0x201 || !e->resource.file_extent_known || e->resource.file_extent != 5101120u)
    return 0;
  const uint8_t *p = model->root.bytes;
  const unsigned before = word(p, 0x17ac), power = word(p, 0x17b4);
  return word(p, 0x2f4) == 0x40202u && !(word(p, 0x548) >> 16) && before && before <= 3 &&
         before <= (word(p, 0x548) & 0xffffu) && power == 3 && word(p, 0x564) == 0x228 &&
         word(p, 0x1644) == 0x40000000u && word(p, 0x1648) == 0x201 && word(p, 0x164c) == 1 && !p[0x1650] &&
         p[0x1651] == 1 &&
         gh_enemy_entry_model_has_unlinked_resource(model);
}
/* EM0B's last Move may run after the manager unlinks the actor.  Only the
 * completed death path can retain its own original DAT and MD here. */
int gh_enemy_entry_model_has_r300_death_tail_resource(const gh_actor_model *m)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || e->b.work != m->work || m->work->room != 0x300 || !m->root.bytes ||
      m->root.size < 0x1978 || e->request.object_kind != 0x20b || e->request.entry_number > 2 ||
      e->request.appearance || !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) ||
      e->resource.file_extent != 5366464u)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned id = e->request.entry_number, dep = id == 0 ? 0x22b : id == 1 ? 0x245 : 0x21e;
  const unsigned before = word(p, 0x17ac), power = word(p, 0x17b4);
  return e->request.dependency_kind == (id ? dep : 0x204) && e->request.dependency_flags == !id &&
         e->initialize.model.occurrence == (id ? id + 1 : 4) && word(p, 0x564) == dep &&
         word(p, 0x2f4) == 0x40202u && !(word(p, 0x548) >> 16) && before && before <= power &&
         before <= (word(p, 0x548) & 0xffffu) && (power == 3 || power == 4 || power == 6) &&
         gh_enemy_entry_model_has_unlinked_resource(m);
}
int gh_enemy_entry_model_has_marked_resource(const gh_actor_model *model)
{
 return entry_model_resource_matches(model,1);
}

/* 284AF8 has a separate native virtual-Init owner. Its factory publishes the
 * same actor/registry/resource contract, without pretending to be an EM202. */
static int registered_heavy_model(const gh_actor_model *model,unsigned kind,int unlinked)
{
 if(!model||model->native_identity!=model||!model->bound||!model->parts_ready||
    !model->ready||!model->root.bytes||model->root.size<0x15c4||!model->enemy_entry)return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 if(entry->heavy_model!=model||!entry->handle||!entry->b.work||!entry->b.pools||model->work!=entry->b.work||model->pools!=entry->b.pools||
    model->root.bytes!=entry->object.view.bytes||model->root.size!=entry->object.view.size||
    model->root.alias_f0!=entry->object.view.alias_f0||
    model->root.original_vtable214!=0x448ca0||word(model->root.bytes,0x214)!=0x448ca0||
    entry->request.object_kind!=kind||word(model->root.bytes,0x564)!=entry->request.dependency_kind||
    (word(model->root.bytes,0x2fc)>>16)!=entry->request.object_kind||
    (word(model->root.bytes,0x640)&0xffffu)!=entry->request.entry_number||
    !entry->resource.bytes||!entry->resource.file_extent_known||entry->resource.file_extent>entry->resource.size)return 0;
 if(!manager_slot_matches(entry,unlinked))return 0;
 void *registered=NULL;
 return !gh_room_object_lookup(entry->b.pools,entry->handle,GH_ROOM_OBJECT_ENEMY,entry,&registered)&&
    registered==&entry->object;
}

static int registered_r408_ema3_model(const gh_actor_model *model)
{
  if (!registered_heavy_model(model, 0x2a3, 0) ||
      !gh_enemy2a2_is_r408_entry(&model->enemy_entry->request, model->work->room))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_object_view *r = &e->resource;
  gh_bundle_entry md;
  return r->kind == 0x2a3 && r->file_extent == 544352u && r->source.owner &&
         !gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent) &&
         !gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", 0, &md) && model->script.bytes == md.bytes &&
         model->script.size == md.size && model->root.bytes[0x1560] == 8 && !model->root.bytes[0x1561] &&
         !word(model->root.bytes, 0x1554) && !word(model->root.bytes, 0x155c);
}
int gh_enemy_entry_model_is_registered_heavy(const gh_actor_model *model)
{
  return registered_r408_ema3_model(model) || registered_heavy_model(model, 0x2a2, 0) ||
         (registered_heavy_model(model, 0x2a3, 0) &&
          gh_enemy2a2_is_r205_entry(&model->enemy_entry->request, model->work->room) &&
          model->root.bytes[0x1560] == 5 && model->root.bytes[0x1561] == 10) ||
         (model && model->enemy_entry && model->work &&
          gh_enemy2a2_is_later_entry(&model->enemy_entry->request, model->work->room) &&
          (registered_heavy_model(model, 0x2a7, 0) || registered_heavy_model(model, 0x2a4, 0) || registered_heavy_model(model, 0x2a8, 0)));
}

static int r101_ema3_model(const gh_actor_model *model,int unlinked)
{
 if(!registered_heavy_model(model,0x2a3,unlinked)||model->work->room!=0x101)return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const gh_object_view *resource=&entry->resource;
 const gh_game_objects *holder=entry->resource_from_room?entry->b.room_objects:entry->b.global_objects;
 unsigned md;gh_bundle_entry script;
 return gh_enemy2a2_is_r101_entry(&entry->request)&&model->root.bytes[0x1561]==entry->request.entry_number&&
    resource->kind==0x2a3&&resource->file_extent>=0x38&&holder&&resource->source.owner==holder&&
    resource->source.kind==resource->kind&&
    !gh_game_objects_validate_source(holder,&resource->source,resource->bytes,resource->file_extent)&&
    !gh_enemy_model_occurrence_002ddea0(0x2a3,0x2a7,&md)&&
    !gh_enemy_bundle_find(resource->bytes,resource->file_extent,"MD",md,&script)&&
    model->script.bytes==script.bytes&&model->script.size==script.size;
}

int gh_enemy_entry_model_is_r101_ema3(const gh_actor_model *model)
{
 return r101_ema3_model(model,0);
}

/* 286454 reads the reward already selected by 285588 or overwritten by
 * the room script.  A retained attachment survives manager unlink, but
 * a new offer must still have a published owner and a live F8/FC cue. */
static int heavy_offer_model(const gh_actor_model *model, uint32_t handle)
{
  if (!model || !model->enemy_entry || !model->work || model->root.size < 0x15c8)
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_object_view *r = &e->resource;
  const unsigned kind = e->request.object_kind;
  if (e->handle != handle || !registered_heavy_model(model, kind, !e->published))
    return 0;
  const uint32_t chosen = word(model->root.bytes, 0x560);
  if (chosen != 0x3c1 && chosen != 0x3c8 && chosen != 0x3d0 && chosen != 0x3d1 && chosen != 0x3d8)
    return 0;
  if (kind == 0x2a3)
    return r101_ema3_model(model, !e->published);
  if (kind != 0x2a2 && kind != 0x2a4)
    return 0;
  if (kind == 0x2a4 && !gh_enemy2a2_is_later_entry(&e->request, model->work->room))
    return 0;
  /* REL owns the fixed green reward here, unlike the Init lottery. */
  if (model->work->room == 0x606 &&
      (kind != 0x2a2 || !gh_enemy2a2_is_later_entry(&e->request, model->work->room) ||
       e->request.entry_number != 14 || r->file_extent != 778784u || chosen != 0x3d0))
    return 0;
  const gh_game_objects *holder = e->resource_from_room ? e->b.room_objects : e->b.global_objects;
  unsigned occurrence;
  gh_bundle_entry md;
  return r->kind == kind && r->file_extent >= 0x100 && holder && r->source.owner == holder &&
         !gh_game_objects_validate_source(holder, &r->source, r->bytes, r->file_extent) &&
         !gh_enemy_model_occurrence_002ddea0(kind, e->request.dependency_kind, &occurrence) &&
         !gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", occurrence, &md) &&
         model->script.bytes == md.bytes && model->script.size == md.size;
}
int gh_enemy_entry_offer_carrier(const gh_actor_model *model, uint32_t handle)
{
  return heavy_offer_model(model, handle) && model->enemy_entry->published;
}

int gh_enemy_entry_offer_ready(const gh_actor_model *model, uint32_t handle)
{
  if (!gh_enemy_entry_offer_carrier(model, handle))
    return 0;
  const uint8_t *p = model->root.bytes;
  const gh_object_view *r = &model->enemy_entry->resource;
  const gh_actor_motion *m = model->motion_owner;
  if (!m || (model->work->room==0x606 &&
             (m->motion.frames!=64u||m->motion.offset!=0x9af20u||m->sequence_offset!=0x9cc60u)))
    return 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  return word(p, 0x2f4) == 0x90000u && (word(p, 0x3ac) & 1u) && !word(p, 0x15c4) && m->bound &&
         m->complete && m->sequence_valid && m->b.model == model && m->b.resource == r->bytes &&
         m->b.resource_bytes == r->file_extent && !m->b.borrowed_resource_owner &&
         !m->b.borrowed_resource_entry && !m->b.borrowed_resource_pools && !m->b.borrowed_resource_handle &&
         !m->b.borrowed_resource_snapshot_known && c->complete && c->release_previous &&
         c->model == model && c->resource == r->bytes && c->resource_bytes == r->file_extent &&
         !c->start_frame_bits && c->blend_frames == 10 && !c->flags &&
         c->motion_offset == word(r->bytes, 0xf8) && c->candidate_offset == word(r->bytes, 0xfc) &&
         m->motion.offset == c->motion_offset && m->sequence_offset == c->candidate_offset;
}
int gh_enemy_entry_offer_attached(const gh_actor_model *model, uint32_t handle, uint32_t item)
{
  return item && heavy_offer_model(model, handle) && word(model->root.bytes, 0x15c4) == item;
}

int gh_enemy_entry_is_released_formation(const gh_enemy_entry *entry)
{
 if(!entry||!gh_enemy_entry_model_is_registered(&entry->initialize.model.model))return 0;
 const uint8_t *p=entry->object.view.bytes;
 const gh_object_view *resource=&entry->resource;
 return entry->request.object_kind==0x202&&
    (entry->request.dependency_kind==0x202||entry->request.dependency_kind==0x203)&&
    !entry->request.dependency_flags&&entry->request.appearance==2&&p[0x1650]==2&&
    !word(p,0x16c4)&&word(p,0x564)==entry->request.dependency_kind&&
    !p[0x17c3]&&!word(p,0x6ec)&&resource->kind==0x202&&resource->file_extent_known&&
    resource->file_extent<=resource->size&&resource->file_extent>=0x700;
}

/* R300 physical EM0B reuses the original dep200/MD0 default probes.
 * Keep the authored SetEm tuple and acquired MD generation, rather than
 * equating the physical 20B factory with the old physical 202 factory. */
static int r300_em0b_default_model(const gh_actor_model *model)
{
  if (!model || !model->work || (model->work->room != 0x300 && model->work->room != 0x304) ||
      !gh_enemy_entry_model_has_registered_resource(model))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_object_view *r = &e->resource;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = model->root.bytes;
  gh_bundle_entry md;
  return e->b.work == model->work && model == &e->initialize.model.model &&
         gh_enemy_stage3_is_cem00_entry(&e->request, model->work->room) && e->request.dependency_kind == 0x200 &&
         !e->request.dependency_flags && e->initialize.model.occurrence == 0 && model->part_count == 30 &&
         model->root.size >= 0x17d0 && p == e->object.view.bytes &&
         model->root.original_vtable214 == 0x4479c8 && word(p, 0x214) == 0x4479c8 &&
         (word(p, 0x2fc) >> 16) == 0x20b && word(p, 0x564) == 0x200 && word(p, 0x1648) == 0x200 &&
         !word(p, 0x164c) && p[0x1651] == e->request.entry_number && p[0x640] == e->request.entry_number &&
         !p[0x641] && p[0x1650] == e->request.appearance && p[0x17c3] <= 1 && r->kind == 0x20b &&
         r->file_extent == 5366464u && r->file_extent <= r->size &&
         !gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", 0, &md) && model->script.bytes == md.bytes &&
         model->script.size == md.size && m && m->b.model == model && m->b.work == e->b.work &&
         m->b.resource == r->bytes && m->b.resource_bytes == r->file_extent &&
         !m->b.borrowed_resource_owner && !m->b.borrowed_resource_entry && !m->b.borrowed_resource_pools &&
         !m->b.borrowed_resource_handle && !m->b.borrowed_resource_snapshot_known;
}

int gh_enemy_entry_model_is_default_counter(const gh_actor_model *model)
{
 if(!gh_enemy_entry_model_is_registered(model))return 0;
 if(r300_em0b_default_model(model))return 1;
 const gh_enemy_entry *entry=model->enemy_entry;
 const uint8_t *p=model->root.bytes;
 return entry->request.object_kind==0x202&&
    entry->object.view.original_vtable214==model->root.original_vtable214&&
    word(p,0x564)>=0x200&&word(p,0x564)<=0x203&&
    p[0x1650]==entry->request.appearance&&entry->resource.kind==0x202&&
    entry->resource.file_extent_known&&entry->resource.file_extent<=entry->resource.size;
}

/* R701 EM1D/MD4 uses the native default long catch (2358D4),
 * the same 7CC/7D8 lender family as ordinary MD4. Keep the immutable
 * original EMS row and the registered resource/MD generation. */
static int r701_em16_long_lender(const gh_actor_model *model)
{
  if (!model || !model->work || model->work->room != 0x701 ||
      !gh_enemy_entry_model_has_registered_resource(model))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const gh_object_view *r = &e->resource;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = model->root.bytes;
  gh_bundle_entry md;
  return e->b.work == model->work && model == &e->initialize.model.model &&
         gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) && e->request.object_kind == 0x21d &&
         e->request.dependency_kind == 0x216 && !e->request.dependency_flags && !e->request.appearance &&
         e->initialize.model.occurrence == 4 && model->part_count == 30 && p == e->object.view.bytes &&
         model->root.size >= 0x1978 && word(p, 0x564) == 0x216 && word(p, 0x1648) == 0x216 &&
         !word(p, 0x164c) && p[0x640] == e->request.entry_number && !p[0x641] && !p[0x1650] &&
         r->kind == 0x21d && r->bytes && r->file_extent_known && r->file_extent == 5155392u &&
         r->file_extent <= r->size && !gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", 4, &md) &&
         md.bytes == model->script.bytes && md.size == model->script.size && m && m->b.model == model &&
         m->b.work == e->b.work && m->b.resource == r->bytes && m->b.resource_bytes == r->file_extent &&
         !m->b.borrowed_resource_owner && !m->b.borrowed_resource_entry && !m->b.borrowed_resource_pools &&
         !m->b.borrowed_resource_handle;
}

int gh_enemy_entry_model_is_long_grab_lender(const gh_actor_model *model)
{
 if(model&&model->motion_owner&&model->motion_owner->b.model==model&&
    gh_r200_grab_resource(&model->motion_owner->b))return 1;
 /*EM13's acquired MD1 lends original7F8/800/808/810 to PL00 arg3.*/
 if(model&&model->motion_owner&&model->motion_owner->b.model==model&&
    gh_r506_em13_grab_resource(&model->motion_owner->b))return 1;
 if(r701_em16_long_lender(model))return 1;
 /* R501 EMS[1] four: physicalEM17 selects its original MD for
  *217/202/203/216. All four439DC0/439FE0 entries select234E24/
  *2358D4 (7CC catch,129718 arg3), then2363E8 lends7F8/800/808/810.
  *The shared binding still rederives each exact original EMS/MD pair. */
 if (model && model->work && model->work->room == 0x501 && model->native_identity == model &&
     model->enemy_entry && model == &model->enemy_entry->initialize.model.model && model->motion_owner &&
     model->motion_owner->b.model == model && gh_r501_em17_binding(&model->motion_owner->b)) {
   gh_bundle_entry md;
   const gh_enemy_entry *e = model->enemy_entry;
   const gh_object_view *r = &e->resource;
   unsigned occurrence;
   return !gh_enemy_model_occurrence_002ddea0(0x217, e->request.dependency_kind, &occurrence) && occurrence < 4 &&
          e->initialize.model.occurrence == occurrence && !word(model->root.bytes, 0x6ec) &&
          !gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", occurrence, &md) &&
          md.bytes == model->script.bytes && md.size == model->script.size;
 }

 /* Original201/228 uses235354's MD1 grab and2363E8, with the same
  * registered acquired EM1E source through the paired player loan. */
 if (model && model->work && model->work->room == 0x702 && model->native_identity == model &&
     model->motion_owner && model->motion_owner->b.model == model &&
     gh_r702_plain_binding(&model->motion_owner->b)) return 1;
 /*R701's real MD0/MD4 share234E24/2363E8 and the original7F8/800/808/810
  *player rows. Authenticate their own EM1D lender, including TXE22A/24B. */
 if (gh_enemy_entry_model_has_registered_resource(model) && model->work && model->work->room == 0x701) {
   const gh_enemy_entry *e = model->enemy_entry;
   const gh_object_view *r = &e->resource;
   const uint8_t *p = model->root.bytes;
   gh_bundle_entry md;
   const unsigned dep = e->request.dependency_kind, occurrence = dep == 0x203 ? 0u : 4u;
   unsigned txe = 0;
   uint32_t expected = dep;
   gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &txe, &expected);
   if (e->request.object_kind == 0x21d && (dep == 0x203 || dep == 0x216) &&
       e->request.dependency_flags <= 1 && gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) &&
       e->initialize.model.occurrence == occurrence && model->part_count == 30 && r->kind == 0x21d &&
       r->file_extent_known && r->file_extent == 5155392u && r->file_extent <= r->size &&
       p == e->object.view.bytes && word(p, 0x564) == expected && !word(p, 0x6ec) &&
       !gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", occurrence, &md) &&
       md.bytes == model->script.bytes && md.size == model->script.size)
     return 1;
 }
 if(!gh_enemy_entry_model_is_registered(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const gh_object_view *r=&entry->resource;const unsigned occurrence=entry->initialize.model.occurrence;
 const uint8_t *p=model->root.bytes;gh_bundle_entry md;
 const int canonical=gh_enemy_entry_model_is_default_counter(model)&&
    ((entry->request.dependency_kind==0x203&&occurrence==1)||
     (entry->request.dependency_kind==0x202&&occurrence==4));
 const int arena=gh_enemy_entry_model_has_registered_resource(model)&&entry->b.work->room==0x103&&entry->request.object_kind==0x204&&r->kind==0x204&&
    entry->request.dependency_kind==0x203&&occurrence==1&&entry->request.appearance==24&&
    (entry->request.entry_number==6||entry->request.entry_number==7)&&p[0x1650]==24&&
    gh_enemy204_is_r103_entry(&entry->request,entry->b.work->room);
 return (canonical||arena)&&!entry->request.dependency_flags&&
    r->bytes&&r->file_extent_known&&r->file_extent<=r->size&&r->file_extent>=0x818&&
    !gh_enemy_bundle_find(r->bytes,r->file_extent,"MD",occurrence,&md)&&
    md.bytes==model->script.bytes&&md.size==model->script.size;
}

int gh_enemy_entry_model_is_r200(const gh_actor_model *model)
{
 return gh_enemy_entry_model_is_registered(model)&&
    gh_enemy201_is_r200_entry(&model->enemy_entry->request,model->work->room);
}

int gh_enemy_entry_model_is_em0c(const gh_actor_model *model)
{
 return gh_enemy_entry_model_has_registered_resource(model)&&
    gh_enemy_is_cem00_placement(&model->enemy_entry->request,model->work->room)&&
    model->enemy_entry->request.dependency_kind==0x20c&&word(model->root.bytes,0x564)==0x20c;
}

int gh_enemy_entry_model_requests_weapon(const gh_actor_model *model,uint16_t kind)
{
 if(!gh_enemy_entry_model_has_registered_resource(model)||
    !gh_enemy_is_cem00_placement(&model->enemy_entry->request,model->work->room))return 0;
 const unsigned items=model->enemy_entry->request.flags&255u;
 return (kind==0x361&&items==1&&(gh_enemy_stage7_is_cem00_entry(&model->enemy_entry->request,model->work->room)||
            (model->work->room==0x606&&model->enemy_entry->request.object_kind==0x225)))||
    (kind==0x366&&items==8)||(kind==0x368&&items==0x10)||(kind==0x3b7&&items==0x20)||
    (kind==0x379&&items==0x40&&(gh_enemy_stage4_is_cem00_entry(&model->enemy_entry->request,model->work->room)||
      gh_enemy_stage8_is_cem00_entry(&model->enemy_entry->request,model->work->room)))||
    (kind==0x363&&items==4&&gh_enemy_stage6_is_cem00_entry(&model->enemy_entry->request,model->work->room));
}

typedef enum { ORDINARY_ENTRY, HEAVY_ENTRY, DEVIL_ENTRY, SCENERY_ENTRY, EM3031_ENTRY } entry_profile;
static gh_actor_model_status prepare_entry(gh_enemy_entry*s,const gh_enemy_entry_bindings*b,const gh_enemy_request*r,int32_t kind,uint32_t argument,int*ready,entry_profile profile){
 if(!s||!b||!ready||!b->init||!b->pools||!b->room_objects||!b->global_objects||!b->work||!b->room_heap||!b->packet_heap||!b->fog_rgb||!b->factory_serial||!b->scenario14||!b->save.bytes)return GH_ACTOR_MODEL_ARGUMENT;
 *ready=0;if(!r||kind< -1)return GH_ACTOR_MODEL_OK;
 if(gh_enemy_em1f_clone_request(r,b->work->room)&&
    (profile!=ORDINARY_ENTRY||kind||argument!=s->em1f_parent.handle||
     !gh_enemy_em1f_clone_parent(s)))return fail(s,0x2905d0);
 if(profile==HEAVY_ENTRY){
  if((b->work->room==0x300||b->work->room==0x304||b->work->room==0x305)&&
     !gh_enemy2a2_is_stage3_entry(r,b->work->room))return fail(s,0x2905d0);
  const int entry_r102=b->work->room==0x102&&gh_enemy2a2_is_r102_entry(r);
  const int entry_r101=b->work->room==0x101&&gh_enemy2a2_is_r101_entry(r);
  const int entry_r200=b->work->room==0x200&&gh_enemy2a2_is_r200_entry(r);
  if (!gh_enemy_ema5_is_entry(r, b->work->room) && !entry_r101 && !entry_r102 && !entry_r200 &&
      !gh_enemy2a2_is_r205_entry(r, b->work->room) && !gh_enemy2a2_is_later_entry(r, b->work->room) &&
      !gh_enemy2a2_is_r500_entry(r, b->work->room) && !gh_enemy2a2_is_r204_entry(r, b->work->room) &&
      !gh_enemy2a2_is_stage3_entry(r, b->work->room) &&
      (r->object_kind != 0x2a2 || r->appearance || r->flags || r->dependency_flags ||
       !((r->dependency_kind == 0x2a2 && r->entry_number == 6) ||
         (r->dependency_kind == 0x2a3 && r->entry_number == 14))))
    return fail(s, 0x2905d0);
 }else if(profile==EM3031_ENTRY){
  if(!gh_enemy3031_is_entry(r,b->work->room)||kind||argument)return fail(s,0x2905d0);
 }else if(profile==SCENERY_ENTRY){
  if(!gh_enemy2ad_is_room_supported_profile(r,b->work->room)||kind!=0||argument)
   return fail(s,0x2905d0);
 }else if(profile==DEVIL_ENTRY){
  if(!gh_enemy220_transform_request(r,b->work->room)||kind!=0||argument)return fail(s,0x2905d0);
 }else if(!gh_enemy204_is_r103_entry(r,b->work->room)&&
     !gh_enemy203_is_r104_entry(r,b->work->room)&&!gh_enemy203_is_r202_entry(r,b->work->room)&&
     !gh_enemy_is_cem00_placement(r,b->work->room)&&
     !gh_enemy_em1f_clone_request(r,b->work->room)&&
     (r->object_kind!=0x202||(r->dependency_kind!=0x20a&&!gh_enemy202_is_room_supported_profile(r,b->work->room))))
  return fail(s,0x2905d0);
 if (s->stage &&
     (s->entry_room != (uint16_t)b->work->room || s->b.init != b->init || s->b.pools != b->pools ||
      s->b.work != b->work || s->b.room_objects != b->room_objects ||
      s->b.global_objects != b->global_objects || s->manager_kind != kind || s->argument != argument ||
      s->b.room_heap != b->room_heap || s->b.packet_heap != b->packet_heap ||
      s->b.factory_serial != b->factory_serial || !same_request(&s->request, r)))
   return GH_ACTOR_MODEL_BUSY;
 if (!s->stage) {
   int slot;
   if (gh_enemy_manager_find_free_00290958(b->init, &slot))
     return GH_ACTOR_MODEL_ARGUMENT;
   if (slot < 0)
     return GH_ACTOR_MODEL_OK;
   s->slot = slot;
   s->b = *b;
   s->entry_room = (uint16_t)b->work->room;
   s->request = *r;
   s->manager_kind = kind;
   s->argument = argument;
   s->stage = 1;
 }
 if(s->stage==1){int resource_ready=0;gh_object_status e=gh_game_objects_check_ready_001ff238(s->b.room_objects,r->object_kind,&s->b.resources,&resource_ready,&s->frontier);if(e==GH_OBJECT_MISSING)resource_ready=0;else if(e)return fail(s,s->frontier?s->frontier:0x1fe9b8);
  if(!resource_ready){e=gh_game_objects_load_wait_001fe8a0(&s->load,s->b.room_objects,r->object_kind,&s->b.resources,1,&s->resource,&s->frontier);if(e)return fail(s,s->frontier?s->frontier:0x1fe8a0);s->preload_reference=1;}s->stage=2;
 }
 if(s->stage==2){gh_object_status e=gh_game_object_sounds_001feaa0(&s->sound,s->b.room_objects,r->object_kind,r->dependency_kind,r->dependency_flags,s->b.work,s->b.banks,s->b.resources.threads,&s->frontier);if(e)return fail(s,s->frontier?s->frontier:0x1feaa0);s->stage=3;}
 if(s->stage==3){const gh_room_vector*a,*v;if(gh_room_registry_view(s->b.pools,0x754c30,&a)||gh_room_registry_view(s->b.pools,0x754c58,&v))return GH_ACTOR_MODEL_ARGUMENT;if(a->count==a->capacity||v->count==v->capacity)return GH_ACTOR_MODEL_OK;
  int present;
  gh_title_player_status e;
  uint32_t factory;
  if (profile == EM3031_ENTRY) {
    factory = r->object_kind == 0x230 ? 0x313510 : 0x313580;
    e = gh_enemy3031_allocate(&s->object, s->b.room_heap, s->b.work, r->object_kind, &present);
  } else if (profile == SCENERY_ENTRY) {
    factory = 0x313970;
    e = gh_enemy2ad_allocate_00313970(&s->object, s->b.room_heap, s->b.work, &present);
  } else if (profile == HEAVY_ENTRY && gh_enemy_ema5_is_entry(r, b->work->room)) {
    factory = 0x313890;
    e = gh_enemy_ema5_allocate_00313890(&s->object, s->b.room_heap, s->b.work, &present);
  } else if (profile == HEAVY_ENTRY) {
    factory = 0x313820;
    e = gh_enemy2a2_allocate_00313820(&s->object, s->b.room_heap, s->b.work, &present);
  } else {
    /* Original 30FEB8 sends 201, 202, 203 and 204 to the same cEm00 factory. */
    factory = 0x3130e0;
    e = gh_enemy202_allocate_003130e0(&s->object, s->b.room_heap, s->b.work, &present);
  }
  if(e)return fail(s,factory);if(!present)return GH_ACTOR_MODEL_OK;
  uint8_t*p=s->object.view.bytes;p[0x2fc]=*s->b.factory_serial;*s->b.factory_serial=(uint8_t)(*s->b.factory_serial+1);half(p,0x2fe,(uint16_t)r->object_kind);put(p,0x2d0,0x40000000);half(p,0x300,(uint16_t)r->object_kind);s->stage=4;
 }
 if(s->stage==4){gh_object_status e=gh_game_objects_acquire_001fea48(s->b.room_objects,r->object_kind,&s->resource);if(e==GH_OBJECT_OK){s->room_reference=1;if(s->resource.bytes)s->resource_from_room=1;}else if(e!=GH_OBJECT_MISSING)return fail(s,0x1fea48);s->stage=5;}
 if(s->stage==5){if(!s->resource_from_room){gh_object_status e=gh_game_objects_load_wait_001fe8a0(&s->global_load,s->b.global_objects,r->object_kind,&s->b.resources,1,&s->resource,&s->frontier);if(e)return fail(s,s->frontier?s->frontier:0x1fe8a0);s->global_reference=1;put(s->object.view.bytes,0x250,word(s->object.view.bytes,0x250)|0x2000000);}
  if(!s->resource.bytes||!s->resource.file_extent_known||s->resource.file_extent>s->resource.size)return fail(s,0x30fe68);put(s->object.view.bytes,0x304,0);put(s->object.view.bytes,0x2c8,0);s->stage=6;}
 if(s->stage==6){if(gh_room_object_register(s->b.pools,&s->object,s,GH_ROOM_OBJECT_ENEMY,9,&s->handle))return fail(s,0x30fcc0);s->stage=7;}
 if(s->stage==7){if(gh_enemy_manager_insert_00290048(s->b.init,(unsigned)s->slot,&s->object,s->manager_kind,&s->frontier))return fail(s,s->frontier?s->frontier:0x290048);s->published=1;half(s->object.view.bytes,0x640,r->entry_number);s->stage=8;}
 *ready=1;
 s->frontier=0;
 return GH_ACTOR_MODEL_OK;
}

gh_actor_model_status gh_enemy_entry_prepare_2a2_002905d0(gh_enemy_entry*s,
 const gh_enemy_entry_bindings*b,const gh_enemy_request*r,int32_t kind,uint32_t argument,int*ready)
{
 return prepare_entry(s,b,r,kind,argument,ready,HEAVY_ENTRY);
}

gh_actor_model_status gh_enemy_entry_prepare_3031_002905d0(gh_enemy_entry *state,
                                                           const gh_enemy_entry_bindings *bindings,
                                                           const gh_enemy_request *request, int *ready)
{
  return prepare_entry(state, bindings, request, 0, 0, ready, EM3031_ENTRY);
}

gh_actor_model_status gh_enemy_entry_prepare_2ad_002905d0(gh_enemy_entry *state,
 const gh_enemy_entry_bindings *bindings,const gh_enemy_request *request,int *ready)
{
 return prepare_entry(state,bindings,request,0,0,ready,SCENERY_ENTRY);
}

gh_actor_model_status gh_enemy_entry_002905d0(gh_enemy_entry*s,const gh_enemy_entry_bindings*b,
 const gh_enemy_request*r,int32_t kind,uint32_t argument,int*original)
{
 if(!original)return GH_ACTOR_MODEL_ARGUMENT;
 *original=0;
 int ready;
 gh_actor_model_status status=prepare_entry(s,b,r,kind,argument,&ready,ORDINARY_ENTRY);
 if(status||!ready)return status;
 s->initialize.effects=s->b.effects;
 gh_actor_model_status e=gh_enemy202_initialize_prefix_002022d0(&s->initialize,&s->object.view,&s->request,&s->resource,s->b.work,s->b.save,s->b.scenario14,s->b.borrowed586aa4,s->b.pools,s->b.packet_heap,s->b.fog_rgb,s->b.policy);if(s->initialize.model.model.bound)s->initialize.model.model.enemy_entry=s;
 s->frontier=s->initialize.frontier;return e;
}
const gh_title_player_view *gh_enemy_devil_entry_parent_view(const gh_enemy_devil_entry *call)
{
 if(!call||!call->bound||call->original_null||!call->parent||!call->parent_pools||!call->parent_handle)return NULL;
 void *registered=NULL;
 /* No parent dereference until its captured same-generation registration resolves. */
 if(gh_room_object_lookup(call->parent_pools,call->parent_handle,GH_ROOM_OBJECT_ENEMY,
     call->parent,&registered)||registered!=call->parent_object)return NULL;
 const gh_enemy_entry *p=call->parent;
 if(p->handle!=call->parent_handle||p->b.pools!=call->parent_pools||
    p->b.init!=call->parent_init||p->b.work!=call->parent_work||
    !gh_enemy_entry_model_is_registered(&p->initialize.model.model))return NULL;
 return &p->object.view;
}

int gh_enemy_entry_has_registered_transform_resource(const gh_enemy_entry *e)
{
 if(!e||!e->transform_owner||&e->transform_owner->entry!=e||!e->transform_owner->bound||
    e->transform_owner->original_null||!e->b.work||!gh_enemy220_transform_request(&e->request,e->b.work->room)||
    !gh_enemy_entry_model_is_registered(&e->initialize.model.model))return 0;
 unsigned occurrence;
 if(gh_enemy_model_occurrence_002ddea0(0x220,e->request.dependency_kind,&occurrence)||
    occurrence!=e->initialize.model.occurrence)return 0;
 const gh_object_view*r=&e->resource;gh_bundle_entry md,texture;
 if(r->kind!=0x220||!r->bytes||!r->file_extent_known||r->file_extent>r->size||
    (r->source.owner!=e->b.room_objects&&r->source.owner!=e->b.global_objects)||
    gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent)||
    gh_enemy_bundle_find(r->bytes,r->file_extent,"MD",occurrence,&md)||
    gh_enemy_bundle_find(r->bytes,r->file_extent,"TM3",occurrence,&texture))return 0;
 return e->initialize.model.geometry.bytes==md.bytes&&e->initialize.model.geometry.size==md.size&&
    e->initialize.model.model.script.bytes==md.bytes&&e->initialize.model.model.script.size==md.size&&
    e->initialize.model.texture.bytes==texture.bytes&&e->initialize.model.texture.size==texture.size;
}

int gh_enemy_entry_standing_transform(const gh_enemy_entry *e)
{
 return e&&e->b.work&&!e->request.flags&&e->request.entry_number==0xff&&
    !e->request.appearance&&!e->request.dependency_flags&&
    gh_enemy_entry_has_registered_transform_resource(e)&&!word(e->object.view.bytes,0x1644);
}

/* 260054 selects 221 or 222 for the same registered EM20 factory.
 * A wall landing may outlive the parent that requested the child. */
int gh_enemy_entry_em20_variant_matches(const gh_enemy_entry *e, const uint8_t *p)
{
  return e && e->b.work && p && e->object.view.bytes == p && e->object.view.size >= 0x1648 &&
         (e->request.dependency_kind == 0x221 || e->request.dependency_kind == 0x222) &&
         e->transform_owner && e->transform_owner->bound && &e->transform_owner->entry == e &&
         same_request(&e->transform_owner->request, &e->request) &&
         gh_enemy220_transform_request(&e->request, e->b.work->room) &&
         word(p, 0x564) == e->request.dependency_kind && word(p, 0x1644) == e->request.flags &&
         (word(p, 0x640) & 0xffffu) == 0xff;
}

/* The R101 side door removes the surviving EM20 after the parent
 * has already dropped its card. At 2600E0 a non-top rank selects the
 * base dependency. 2956F0 saves its current HP and pose before unlink.
 * The caller checks the live or marked resource appropriate to its phase. */
int gh_enemy_entry_r101_standing_survivor(const gh_enemy_entry *e, const uint8_t *p)
{
  return e && e->b.work && e->b.work->room == 0x101 && p && e->object.view.bytes == p &&
         e->object.view.size >= 0x1650 && e->request.dependency_kind == 0x220 && !e->request.flags &&
         gh_enemy220_transform_request(&e->request, e->b.work->room) && e->transform_owner &&
         e->transform_owner->bound && !e->transform_owner->original_null &&
         &e->transform_owner->entry == e && same_request(&e->transform_owner->request, &e->request) &&
         word(p, 0x564) == 0x220 && !word(p, 0x1644) && (word(p, 0x640) & 0xffffu) == 0xff &&
         (int16_t)(word(p, 0x548) >> 16) > 0;
}

/* 2600E0's specific 221 callers still require that exact model. */
int gh_enemy_entry_r101_devil_matches(const gh_enemy_entry *e,const uint8_t *p)
{
 return e&&e->request.dependency_kind==0x221&&gh_enemy_entry_em20_variant_matches(e,p);
}

int gh_enemy_entry_devil_hold_source(const gh_enemy_entry *e)
{
 if(!e||!e->b.work||!gh_enemy220_transform_request(&e->request,e->b.work->room))return 0;
 if(e->request.flags==0x400000u)return e->b.work->room==0x100;
 /* Both 25E790 and 253DE8 children own 1D98/1DA0 after their parent
  * leaves. A zero request alone cannot establish this registration. */
 return (e->request.dependency_kind==0x221||!e->request.flags||e->request.flags==0x02000000u)&&
    gh_enemy_entry_has_registered_transform_resource(e)&&
    word(e->object.view.bytes,0x564)==e->request.dependency_kind&&
    word(e->object.view.bytes,0x1644)==e->request.flags&&e->resource.file_extent>=0x1da8;
}

int gh_enemy_entry_is_registered_transform(const gh_enemy_entry *e)
{
 return gh_enemy_entry_has_registered_transform_resource(e)&&e->initialize.entry_parent&&
    e->initialize.entry_parent==gh_enemy_devil_entry_parent_view(e->transform_owner);
}

gh_actor_model_status gh_enemy_devil_entry_002905d0(gh_enemy_devil_entry *call,
 const gh_enemy_entry_bindings *b,const gh_enemy_request *r,const gh_enemy_entry *parent)
{
 if(!call||!b||!b->init||!b->pools||!b->work||!r||!parent||&call->entry==parent)return GH_ACTOR_MODEL_ARGUMENT;
 gh_enemy_entry *child=&call->entry;
 if(call->bound){
  if(call->parent!=parent||call->parent_pools!=b->pools||call->parent_init!=b->init||
     call->parent_work!=b->work||!same_request(&call->request,r))return GH_ACTOR_MODEL_BUSY;
  /* A completed original NULL is not a new invocation or a parent query. */
  if(call->original_null)return GH_ACTOR_MODEL_OK;
 }else{
  if(parent->b.init!=b->init||parent->b.pools!=b->pools||parent->b.work!=b->work||
     !gh_enemy_entry_model_is_registered(&parent->initialize.model.model))return fail(child,0x2905d0);
  call->parent=parent;call->parent_object=&parent->object;call->parent_handle=parent->handle;
  call->parent_pools=b->pools;call->parent_init=b->init;call->parent_work=b->work;
  call->request=*r;call->bound=1;
 }
 const gh_title_player_view *view=gh_enemy_devil_entry_parent_view(call);
 if(!view)return fail(child,0x2905d0);
 int ready=0;
 gh_actor_model_status status=prepare_entry(child,b,r,0,0,&ready,DEVIL_ENTRY);
 if(status)return status;
 if(!ready){
  status=gh_enemy_entry_abort_prefix(child);
  if(!status)call->original_null=1;
  return status;
 }
 child->transform_owner=call;child->initialize.entry_parent=view;
 status=gh_enemy202_initialize_prefix_002022d0(&child->initialize,&child->object.view,
     &child->request,&child->resource,child->b.work,child->b.save,child->b.scenario14,
     child->b.borrowed586aa4,child->b.pools,child->b.packet_heap,child->b.fog_rgb,child->b.policy);
 if(child->initialize.model.model.bound)child->initialize.model.model.enemy_entry=child;
 child->frontier=child->initialize.frontier;
 /* 2027D8: model setup's genuine return0 invokes original290770 release.
  * An unimplemented/native-pending callee never becomes an original NULL. */
 if(status==GH_ACTOR_MODEL_UNSUPPORTED&&child->frontier==0x290770){
  status=gh_enemy_entry_abort_prefix(child);
  if(!status)call->original_null=1;
 }
 return status;
}

gh_actor_model_status gh_enemy_devil_entry_abort_prefix(gh_enemy_devil_entry *call)
{
 if(!call)return GH_ACTOR_MODEL_ARGUMENT;
 gh_actor_model_status status=gh_enemy_entry_abort_prefix(&call->entry);
 if(!status)*call=(gh_enemy_devil_entry){0};
 return status;
}

gh_actor_model_status gh_enemy_entry_abort_prefix(gh_enemy_entry*s){
 if(!s)return GH_ACTOR_MODEL_ARGUMENT;if(!s->stage)return GH_ACTOR_MODEL_OK;
 if(s->published){unsigned k=(unsigned)s->slot;gh_game_init_state*i=s->b.init;if(k>=64||i->enemy_actors[k]!=&s->object||i->enemies[k*20+16]!=1)return GH_ACTOR_MODEL_BUSY;
 uint8_t prev=i->enemy_prev[k],next=i->enemy_next[k];if((prev!=255&&(prev>=64||i->enemy_next[prev]!=k))||(next!=255&&(next>=64||i->enemy_prev[next]!=k)))return GH_ACTOR_MODEL_BUSY;}
 gh_actor_model_status e=gh_enemy202_initialize_abort_prefix(&s->initialize);if(e)return e;
 if(s->published){gh_game_init_state*i=s->b.init;unsigned k=(unsigned)s->slot;if(k>=64||i->enemy_actors[k]!=&s->object||!i->enemies[k*20+16])return GH_ACTOR_MODEL_BUSY;
  uint8_t prev=i->enemy_prev[k],next=i->enemy_next[k];if((prev!=255&&(prev>=64||i->enemy_next[prev]!=k))||(next!=255&&(next>=64||i->enemy_prev[next]!=k)))return GH_ACTOR_MODEL_BUSY;
  if(prev==255)i->enemy_top=next==255?NULL:i->enemies+next*20;else i->enemy_next[prev]=next;
  if(next==255)i->enemy_last=prev==255?NULL:i->enemies+prev*20;else i->enemy_prev[next]=prev;
  i->enemy_actors[k]=NULL;i->enemy_prev[k]=i->enemy_next[k]=255;put(i->enemies,k*20+12,UINT32_MAX);i->enemies[k*20+16]=0;
  put(i->enemies,0x508,word(i->enemies,0x508)-1);int remains=0;for(unsigned j=0;j<64;j++)if(i->enemies[j*20+16]==1&&word(i->enemies,j*20+12)==(uint32_t)s->manager_kind)remains=1;
  if(!remains)put(i->enemies,0x50c,word(i->enemies,0x50c)-1);s->published=0;
 }
 if(s->handle){if(gh_room_object_unregister(s->b.pools,s->handle,s))return GH_ACTOR_MODEL_BUSY;s->handle=0;}
 if(s->room_reference){if(gh_game_objects_release_reference_001ff0b0(s->b.room_objects,s->request.object_kind))return GH_ACTOR_MODEL_BUSY;s->room_reference=0;}
 if(s->global_reference){if(gh_game_objects_release_reference_001ff0b0(s->b.global_objects,s->request.object_kind))return GH_ACTOR_MODEL_BUSY;s->global_reference=0;}
 if(s->preload_reference){if(gh_game_objects_release_reference_001ff0b0(s->b.room_objects,s->request.object_kind))return GH_ACTOR_MODEL_BUSY;s->preload_reference=0;}
 if(gh_game_title_player_release(&s->object))return GH_ACTOR_MODEL_MEMORY;*s=(gh_enemy_entry){0};return GH_ACTOR_MODEL_OK;
}

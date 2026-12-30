#include "game_enemy_retire.h"
#include "game_actor_motion_r600_initial.h"
#include "game_enemy_em11_child.h"
#include "game_om382.h"
#include "game_enemy_3031.h"
#include "game_enemy_r400_dead_retire.h"
#include "game_actor_motion_r802_take19.h"
#include "game_actor_motion_r501_combat.h"
#include "game_om_initialize.h"
#include "game_enemy_2ad.h"
#include "game_enemy_row2.h"
#include "game_enemy_late_boss.h"
#include "game_hitarea_internal.h"
#include <string.h>

static uint32_t word(const uint8_t *bytes)
{
    uint32_t result;
    memcpy(&result,bytes,sizeof(result));
    return result;
}

static void put(uint8_t *bytes,uint32_t value)
{
    memcpy(bytes,&value,sizeof(value));
}

static gh_actor_motion_status stop(uint32_t *frontier,uint32_t address)
{
    *frontier=address;
    return GH_ACTOR_MOTION_UNSUPPORTED;
}

static gh_actor_motion_status mark_202(gh_enemy_death_mark *state,
    gh_enemy_ems *owner,gh_enemy_ems_live *entry,uint32_t *frontier)
{
    gh_enemy_actor *enemy=entry->enemy202;
    if(enemy){gh_actor_motion_status child=gh_enemy211_child_mark(enemy,state->voices,frontier);if(child)return child;}
    if(enemy){gh_actor_motion_status child=gh_enemy_r506_37a_mark(enemy,state->voices,frontier);if(child)return child;}
    gh_enemy_hitareas *hitareas=entry->devil?entry->devil_hitareas:&enemy->hitareas;
    gh_enemy_solids *solids=entry->devil?entry->devil_solids:&enemy->solids;
    uint8_t *bytes=entry->actor->view.bytes;
    if(!hitareas||!solids)return stop(frontier,0x208858);
    /* 208260 returns directly. 2714B0 checks its auxiliary allocation. */
    if(word(bytes+0x1860))return stop(frontier,0x30f5c8);
    if(enemy&&enemy->tail.spring_records.pointer){
        if(gh_enemy_entry_tail_abort(&enemy->tail))return stop(frontier,0x30f5c8);
        if(entry->move202)entry->move202->spring_frame=(gh_cloth_frame){0};
    }
    static const uint16_t slots[]={0x698,0x670,0x678,0x680,0x688,0x690};
    for(;state->hitarea_cursor<6;++state->hitarea_cursor){
        unsigned i=state->hitarea_cursor;
        gh_hitarea_object *unit=&hitareas->units[i];
        const uint32_t address=i?0x1fe148:0x1fe278;
        if(word(bytes+slots[i]))return stop(frontier,address);
        if(!hitareas->created[i])continue;
        if(unit->fallback||unit->group!=(i?1:2))return stop(frontier,address);
        int original;
        if(gh_hitarea_object_clear_shapes_001fd580(unit,&original,frontier)||
           gh_hitarea_object_release_empty_001fe278(unit,frontier))
            return stop(frontier,*frontier?*frontier:address);
        if(i)put(bytes+slots[i]+4,UINT32_MAX);
        else for(unsigned j=0;j<5;++j)put(bytes+0x69c+j*4,UINT32_MAX);
        hitareas->created[i]=0;
    }

    /* These are original attachment offsets. +6EC additionally has a typed
       owner, because the native constructor does not store guest pointers. */
    static const uint16_t mark_attached[]={0x6ec,0x6f0,0x6f8,0x6fc,0x700,
        0x704,0x708,0x734,0x6f4,0x70c,0x730,0x738};
    if(enemy&&gh_enemy_timers_weapon_kind(&enemy->timers)){
        gh_actor_motion_status status=gh_enemy_ems_mark_held_weapon_00312708(
            owner,state->handle,state->voices,frontier);
        if(status)return status;
    }
    for(unsigned i=0;i<sizeof(mark_attached)/sizeof(*mark_attached);++i)
        if(word(bytes+mark_attached[i]))return stop(frontier,0x1b79b0);
    static const uint16_t mark_actor[]={0x1964,0x1968,0x196c,0x1970,0x1974,
        0x73c,0x740,0x744,0x748,0x74c,0x750,0x754,0x758};
    for(unsigned i=0;i<sizeof(mark_actor)/sizeof(*mark_actor);++i)
        if(word(bytes+mark_actor[i]))return stop(frontier,0x312708);
    if(gh_collision_solid_release_unit_001347e8(solids->manager,
        &entry->actor->view,frontier))return stop(frontier,*frontier?*frontier:0x1347e8);
    solids->unit=NULL;
    solids->sphere=NULL;
    return GH_ACTOR_MOTION_OK;
}

/* 284AB8 calls 1C2370 on the item before clearing the carrier slot.
 * The item remains registered for its own destructor in room order. */
gh_actor_motion_status gh_enemy_detach_offer_001c2370(const gh_actor_model *carrier,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0x1c2370;
    if (!carrier || !carrier->enemy_entry || !carrier->root.bytes || carrier->root.size < 0x15c8)
        return GH_ACTOR_MOTION_UNSUPPORTED;
    uint8_t *p = carrier->root.bytes;
    const uint32_t handle = word(p + 0x15c4), owner = carrier->enemy_entry->handle;
    if (!(handle ? gh_enemy_entry_offer_attached(carrier, owner, handle)
                 : gh_enemy_entry_offer_carrier(carrier, owner)))
      return GH_ACTOR_MOTION_UNSUPPORTED;
    if(!handle){*frontier=0;return GH_ACTOR_MOTION_OK;}
    const gh_room_pools *pools=carrier->pools;
    if(!pools->objects||pools->object_slots>pools->object_capacity)return GH_ACTOR_MOTION_UNSUPPORTED;
    for(size_t i=0;i<pools->object_slots;++i){
        const gh_room_object_binding *link=pools->objects+i;
        if(link->handle!=handle)continue;
        if(link->kind!=GH_ROOM_OBJECT_OM||!link->object||!link->owner)return GH_ACTOR_MOTION_UNSUPPORTED;
        const gh_om_factory *factory=link->owner;
        gh_om_object *item=link->object;
        if(!factory->bound||!factory->objects||factory->count>factory->capacity||
           factory->bindings.pools!=pools||factory->bindings.work!=carrier->work)
            return GH_ACTOR_MOTION_UNSUPPORTED;
        size_t slot=0;
        while(slot<factory->count&&factory->objects+slot!=item)++slot;
        if(slot==factory->count||!item->registered||item->handle!=handle||!item->runtime_created||
           item->runtime_kind!=word(p+0x560)||
           (factory->bindings.initializer && (item->item_factory != factory || !gh_om_runtime_item_resource(item)))||
           !item->view.bytes||item->view.size<0x690||!item->initialization)
            return GH_ACTOR_MOTION_UNSUPPORTED;
        gh_om_init_state *init=item->initialization;
        uint8_t *data=item->view.bytes;
        if(init->object!=item||init->item_attachment_owner!=carrier||init->model.root.bytes!=data||
           init->model.pools!=pools||init->model.native_identity!=&init->model||
           word(data+0x630)!=carrier->enemy_entry->handle||word(data+0x634)!=10)
            return GH_ACTOR_MOTION_UNSUPPORTED;
        put(data+0x630,0);
        init->item_attachment_owner=NULL;
        put(p+0x15c4,0);
        *frontier=0;
        return GH_ACTOR_MOTION_OK;
    }
    return GH_ACTOR_MOTION_UNSUPPORTED;
}

static gh_actor_motion_status mark_2a2(gh_enemy_death_mark *state,
    gh_enemy_ems_live *entry,uint32_t *frontier)
{
    gh_enemy2a2_pose *pose=&entry->enemy2a2->pose;
    if(state->stage==1){
        if(gh_collision_solid_release_unit_001347e8(pose->bindings.solids,
            &entry->actor->view,frontier))return stop(frontier,*frontier?*frontier:0x1347e8);
        pose->unit=NULL;
        pose->sphere=NULL;
        state->stage=2;
    }
    if(word(entry->actor->view.bytes+0x15ec)){
        if(!gh_enemy2a2_is_r500_entry(&entry->enemy2a2->prefix.request,entry->enemy2a2->prefix.bindings.work->room)||
           gh_enemy2a2_drinking_mark_00285678(entry->enemy2a2,state->voices,frontier))
            return stop(frontier,*frontier?*frontier:0x1b79b0);
    }
    return GH_ACTOR_MOTION_OK;
}

/*448E20+4C ->289E10 only releases the solid; 15EC is not EMA2's cup.*/
static gh_actor_motion_status mark_ema5(gh_enemy_death_mark *state, gh_enemy_ems_live *entry,
                                        uint32_t *frontier)
{
  if (state->stage == 1) {
    gh_enemy2a2_pose *pose = &entry->enemy2a2->pose;
    if (gh_collision_solid_release_unit_001347e8(pose->bindings.solids, &entry->actor->view, frontier))
      return stop(frontier, *frontier ? *frontier : 0x1347e8);
    pose->unit = NULL;
    pose->sphere = NULL;
    state->stage = 2;
  }
  return GH_ACTOR_MOTION_OK;
}

static int devil_220(const gh_enemy_ems_live *entry,uint32_t kind)
{
    const gh_title_player_view *view=&entry->actor->view;
    return kind==0x220&&entry->devil&&entry->devil_motion&&entry->devil_hitareas&&
        entry->devil_solids&&entry->init&&view->size>=0x1978&&
        view->original_vtable214==0x4479c8&&
        (word(view->bytes+0x564)==0x220||
         (entry->devil_entry&&entry->model==&entry->devil_entry->initialize.model.model&&
          gh_enemy_entry_em20_variant_matches(entry->devil_entry,view->bytes)));
}

static int r103_204(const gh_enemy_ems_live *entry,uint32_t kind)
{
    const gh_enemy_actor *enemy=entry->enemy202;
    const gh_title_player_view *view=&entry->actor->view;
    return kind==0x204&&enemy&&view->size>=0x1978&&view->original_vtable214==0x4479c8&&
        gh_enemy204_is_r103_entry(&enemy->entry.request,enemy->entry.b.work->room);
}

static int r104_203(const gh_enemy_ems_live *entry,uint32_t kind)
{
    const gh_enemy_actor *enemy=entry->enemy202;
    const gh_title_player_view *view=&entry->actor->view;
    return kind==0x203&&enemy&&view->size>=0x1978&&view->original_vtable214==0x4479c8&&
        (gh_enemy203_is_r104_entry(&enemy->entry.request,enemy->entry.b.work->room)||
         gh_enemy203_is_r202_entry(&enemy->entry.request,enemy->entry.b.work->room));
}

static int stage2_cem00(const gh_enemy_ems_live *entry,uint32_t kind)
{
    const gh_enemy_actor *enemy=entry->enemy202;
    const gh_title_player_view *view=&entry->actor->view;
    return enemy&&kind==enemy->entry.request.object_kind&&view->size>=0x1978&&
        view->original_vtable214==0x4479c8&&
        gh_enemy_is_cem00_placement(&enemy->entry.request,enemy->entry.b.work->room);
}

static int late_boss_owner(const gh_enemy_ems_live *entry,uint32_t kind)
{
    if(!stage2_cem00(entry,kind))return 0;
    const gh_enemy_entry *e=&entry->enemy202->entry;
    return gh_late_boss_placement(&e->request,e->b.work->room)&&
        word(entry->actor->view.bytes+0x564)==e->request.dependency_kind;
}

static int r200_em201(const gh_enemy_ems_live *entry,uint32_t kind)
{
    const gh_enemy_actor *enemy=entry->enemy202;
    const gh_title_player_view *view=&entry->actor->view;
    return kind==0x201&&enemy&&view->size>=0x1978&&view->original_vtable214==0x4479c8&&
        gh_enemy201_is_r200_entry(&enemy->entry.request,enemy->entry.b.work->room);
}

/* 290770 has already unlinked the manager slot. The original resource and
 * room registry still own this same EMS actor through physical mode3. */
static int r200_exchanged_destructor_owner(const gh_enemy_ems_live *live,uint32_t dependency)
{
  if ((dependency < 0x227 || dependency > 0x229) || !live->enemy202 || !live->model)
    return 0;
  const gh_enemy_entry *candidate = &live->enemy202->entry;
  if (dependency == 0x227 &&
      (!candidate->b.work || candidate->b.work->room != 0x200 || candidate->request.entry_number != 0x15 ||
       !r200_em201(live, 0x201) || candidate->request.flags != 0x40000000u ||
       candidate->request.dependency_flags != 1 || candidate->request.appearance))
    return 0;
  const int alias_family =
      candidate->b.work &&
      (((candidate->request.object_kind == 0x20d || candidate->request.object_kind == 0x225 ||
         candidate->request.object_kind == 0x242) &&
        gh_enemy_stage6_is_cem00_entry(&candidate->request, candidate->b.work->room)) ||
       gh_enemy_stage5_is_cem00_entry(&candidate->request, candidate->b.work->room) ||
       (candidate->request.object_kind == 0x21e &&
        gh_enemy_stage7_is_cem00_entry(&candidate->request, candidate->b.work->room)) ||
       /* Original42C884[229-208] ->2022A0: the R301 cannon guards
        * own EM70/MD3, while202+DF1 selects the real runtime229.
        * 290770 can already have consumed their live manager link.
        * Keep this independent of HP/action for Retry and ReleaseEmAll. */
       (candidate->b.work->room == 0x301 && candidate->request.object_kind == 0x270 &&
        candidate->request.dependency_kind == 0x202 && candidate->request.dependency_flags == 1 &&
        ((candidate->request.entry_number == 8 && !candidate->request.appearance) ||
         (candidate->request.entry_number == 9 && candidate->request.appearance == 27)) &&
        gh_enemy_mixed_is_cem00_entry(&candidate->request, 0x301) &&
        candidate->initialize.model.occurrence == 3 && live->model->part_count == 30 &&
        candidate->resource.kind == 0x270 && candidate->resource.file_extent_known &&
        candidate->resource.file_extent == 5085312u && candidate->resource.source.owner &&
        !gh_game_objects_validate_source(candidate->resource.source.owner, &candidate->resource.source,
                                         candidate->resource.bytes, candidate->resource.file_extent)));
  if (!stage2_cem00(live, alias_family ? candidate->request.object_kind : 0x201))
    return 0;
  const gh_enemy_entry *entry = &live->enemy202->entry;
  const gh_actor_model *model = &entry->initialize.model.model;
  if (live->actor != &entry->object || live->model != model || model->native_identity != model ||
      !model->bound || !model->ready || model->root.bytes != entry->object.view.bytes ||
      model->work != entry->b.work || model->pools != entry->b.pools ||
      !(entry->request.dependency_flags & 1u) || dependency != entry->request.dependency_kind + 0x27 ||
      entry->initialize.model.resource != entry->resource.bytes)
    return 0;
  unsigned occurrence;
  if (gh_enemy_model_occurrence_002ddea0(entry->request.object_kind, entry->request.dependency_kind,
                                         &occurrence) ||
      entry->initialize.model.occurrence != occurrence)
    return 0;
  void *registered = NULL;
  if (gh_room_object_lookup(entry->b.pools, entry->handle, GH_ROOM_OBJECT_ENEMY, entry, &registered) ||
      registered != &entry->object)
    return 0;
  gh_game_objects *holder = entry->resource_from_room ? entry->b.room_objects : entry->b.global_objects;
  gh_object_view resource;
  return holder && !gh_game_objects_find(holder, entry->request.object_kind, &resource) &&
         resource.bytes == entry->resource.bytes && resource.file_extent_known &&
         resource.file_extent == entry->resource.file_extent && resource.file_extent <= resource.size;
}

static int r200_key_carrier(const gh_enemy_ems_live *entry,uint32_t kind)
{
    if(!r200_em201(entry,kind))return 0;
    const gh_title_player_view *view=&entry->actor->view;
    const gh_enemy_entry *actor=&entry->enemy202->entry;
    const unsigned stamp=view->bytes[0x640]|(unsigned)view->bytes[0x641]<<8;
    return gh_enemy201_is_r200_key_carrier(&actor->request,actor->b.work->room,stamp)&&view->bytes[0x2f4]==2&&view->bytes[0x2f5]==2&&
        !view->bytes[0x54a]&&!view->bytes[0x54b];
}

static int scenery_2ad(const gh_enemy_ems_live *entry,uint32_t kind)
{
    const gh_title_player_view *view=&entry->actor->view;
    return kind==0x2ad&&entry->enemy2ad&&entry->enemy2ad->stage==7&&
        view->size==GH_EM2AD_BYTES&&view->original_vtable214==0x44a528;
}

gh_actor_motion_status gh_enemy_death_mark_00312708(gh_enemy_death_mark *state,
    gh_enemy_ems *owner,uint32_t handle,gh_se_voice_engine *voices,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(!state||!owner||!handle||!voices||
       (state->stage&&(state->owner!=owner||state->handle!=handle||state->voices!=voices)))
        return GH_ACTOR_MOTION_ARGUMENT;
    gh_enemy_ems_live entry;
    if(gh_enemy_ems_live_at(owner,handle,&entry)||!entry.actor||
       !entry.model||entry.model->root.bytes!=entry.actor->view.bytes)
        return stop(frontier,0x312708);
    const gh_title_player_view *view=&entry.actor->view;
    if(!view->bytes||view->size<0x300)return stop(frontier,0x312708);
    const uint32_t flags=word(view->bytes+0x250);
    if(flags&0x80000000u)return GH_ACTOR_MOTION_OK;
    const uint32_t vtable=word(view->bytes+0x214);
    const unsigned kind=(unsigned)view->bytes[0x2fe]|(unsigned)view->bytes[0x2ff]<<8;
    /* Room close can issue this directly, without a preceding map save.
     * Never fall back to a kind-only check for a stale, placed actor. */
    const int placement =
        state->release_placements && entry.enemy202 && entry.enemy202->entry.request.entry_number != 0xff;
    const int em202 =
        placement ? gh_enemy_ems_registered_placement(owner, handle)
                  : (kind == 0x202 && vtable == 0x4479c8 && entry.enemy202 && view->size >= 0x1978) ||
                        devil_220(&entry, kind) || r103_204(&entry, kind) || r104_203(&entry, kind) ||
                        ((kind == 0x201 || kind == 0x270) && vtable == 0x4479c8 &&
                         gh_enemy_r205_carrier_retirement_owner(entry.move202, entry.enemy202)) ||
                        (kind == 0x20b && vtable == 0x4479c8 &&
                         gh_enemy_r300_retirement_owner(entry.move202, entry.enemy202)) ||
                        (kind == 0x270 && vtable == 0x4479c8 &&
                         gh_enemy_r301_pair_retirement_owner(entry.move202, entry.enemy202)) ||
                        (kind == 0x205 && vtable == 0x4479c8 &&
                         gh_enemy_r204_retirement_owner(entry.move202, entry.enemy202)) ||
                        (kind == 0x208 && vtable == 0x4479c8 &&
                         (gh_enemy_r201_pair_retirement_owner(entry.move202, entry.enemy202) ||
                          gh_enemy_r201_wave_retirement_owner(entry.move202, entry.enemy202))) ||
                        (kind == 0x210 && gh_r400_dead_retirement_owner(entry.enemy202)) ||
                        (kind == 0x21f &&
                         gh_enemy_r703_lethal19_retirement_owner(entry.move202, entry.enemy202)) ||
                        ((kind == 0x21e || kind == 0x21d) &&
                         gh_enemy_r702_take19_retirement_owner(entry.move202, entry.enemy202)) ||
                        /* The real R80225F1F0 fade finished; preserve its release-phase
         * retirement certificate before entering the shared208858 cleanup. */
                        (kind == 0x23a && entry.model && entry.model->motion_owner &&
                         gh_r802_take19_binding(&entry.model->motion_owner->b) &&
                         gh_enemy_r702_take19_retirement_owner(entry.move202, entry.enemy202)) ||
                        /* Original R501 quartet reaches the same4479C8 +4C ->208858.
         * Require its real completed fade before virtual death marking. */
                        (kind == 0x217 && entry.model && entry.model->motion_owner &&
                         gh_r501_em17_resource(&entry.model->motion_owner->b) &&
                         gh_enemy_r702_take19_retirement_owner(entry.move202, entry.enemy202)) ||
                        (kind == 0x20d && entry.model && entry.model->motion_owner &&
                         (gh_r600_reinforcement_resource(&entry.model->motion_owner->b) ||
                          gh_r600_initial_resource_state(&entry.model->motion_owner->b, 0)) &&
                         gh_enemy_r702_take19_retirement_owner(entry.move202, entry.enemy202)) ||
                        r200_key_carrier(&entry, kind) || late_boss_owner(&entry, kind) ||
                        /* R604 EM25 and the R608 bridge actor share 4479C8 +4C ->208858
         * with EM52 and EM78. Require the original placement and owner. */
                        (((state->release_placements && entry.enemy202 &&
                           entry.enemy202->entry.request.entry_number == 0xff) ||
                          kind == 0x278 || kind == 0x252 || kind == 0x214 || kind == 0x225) &&
                         stage2_cem00(&entry, kind));
    const int ema3=kind==0x2a3&&gh_enemy_ems_ema3_retirement_owner(owner,handle);
    const int ema7=kind==0x2a7&&gh_enemy_ems_ema7_retirement_owner(owner,handle);
    const int ema4=kind==0x2a4&&gh_enemy_ems_ema4_retirement_owner(owner,handle);
    const int ema8=kind==0x2a8&&gh_enemy_ems_ema8_retirement_owner(owner,handle);
    const int em2a2=(kind==0x2a2||ema3||ema7||ema4||ema8)&&vtable==0x448ca0&&entry.enemy2a2&&view->size>=0x15f0;
    const int ema5=kind==0x2a5&&vtable==0x448e20&&gh_enemy_ems_ema5_retirement_owner(owner,handle);
    const int em2ad=scenery_2ad(&entry,kind);
    const int em3031=entry.enemy3031&&gh_enemy3031_model_retained(entry.model);
    if(view->original_vtable214!=vtable||(!em202&&!em2a2&&!ema5&&!em2ad&&!em3031))return stop(frontier,0x312748);
    if(!state->stage){
        if(gh_se_voice_detach_actor_002ce488(voices,entry.model)){
            const uint32_t failure=gh_se_voice_frontier(voices);
            return stop(frontier,failure?failure:0x2ce488);
        }
        state->owner=owner;
        state->voices=voices;
        state->handle=handle;
        state->stage=1;
    }
    /* 44A528's +4C target 28E418 returns directly. */
    gh_actor_motion_status result = em202   ? mark_202(state, owner, &entry, frontier)
                                    : ema5  ? mark_ema5(state, &entry, frontier)
                                    : em2a2 ? mark_2a2(state, &entry, frontier)
                                    : em3031
                                        ? gh_enemy3031_mark_solid(entry.enemy3031, entry.solids, frontier)
                                        : GH_ACTOR_MOTION_OK;
    if(result)return result;
    put(view->bytes+0x250,word(view->bytes+0x250)|0x80000002u);
    state->stage=3;
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status release_actor_hitareas(gh_enemy_destructor *state,
    gh_game_init_state *init,gh_title_player_view *actor,uint32_t *frontier)
{
  if (!init)
    return stop(frontier, 0x1fe370);
  if (!init->hitarea_native) {
    /* Original1FE398/1FE3D8 checks occupancy before the actor link.
         * As in OM300 retirement, a cold empty pool has no lazy sidecar. */
    if (!init->hitarea_cold_constructed)
      return stop(frontier, 0x1fe370);
    for (; state->hitarea_cursor < 416; ++state->hitarea_cursor) {
      const unsigned i = state->hitarea_cursor;
      const uint8_t *bytes =
          i < 160 ? init->object_pool + 0x60 * i : init->object_pool + 0x3c00 + 0x70 * (i - 160);
      if (bytes[0x4a])
        return stop(frontier, 0x1fe370);
    }
    return GH_ACTOR_MOTION_OK;
  }
  if (init->hitarea_native->owner != init)
    return stop(frontier, 0x1fe370);
  for (; state->hitarea_cursor < 416; ++state->hitarea_cursor) {
    const unsigned i = state->hitarea_cursor;
    if (init->hitarea_native->actors[i] != actor)
      continue;
    const unsigned group = i < 160 ? 1 : 2;
    uint8_t *bytes =
        group == 1 ? init->object_pool + 0x60 * i : init->object_pool + 0x3c00 + 0x70 * (i - 160);
    if (!bytes[0x4a])
      continue;
    gh_hitarea_object unit = {
        init,           bytes, group == 1 ? 0x60 : 0x70,        init->hitarea_generation, (uint16_t)i,
        (uint8_t)group, 0,     init->hitarea_native->serials[i]};
    int original;
    if (gh_hitarea_object_clear_shapes_001fd580(&unit, &original, frontier) ||
        gh_hitarea_object_release_empty_001fe278(&unit, frontier))
      return stop(frontier, *frontier ? *frontier : (group == 1 ? 0x1fe148 : 0x1fe278));
  }
    return GH_ACTOR_MOTION_OK;
}

gh_actor_motion_status gh_enemy_destroy_prefix_mode3(gh_enemy_destructor *state,gh_enemy_ems *owner,
    uint32_t handle,gh_motion_effect_consumer effect,void *effect_context,
    gh_se_voice_engine *voices,uint32_t *frontier)
{
    if(!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    if(!state||!owner||!handle||(state->stage&&(state->owner!=owner||state->handle!=handle||
       state->effect!=effect||state->effect_context!=effect_context)))return GH_ACTOR_MOTION_ARGUMENT;
    gh_enemy_ems_live entry;
    if(gh_enemy_ems_live_at(owner,handle,&entry)||!entry.actor||!entry.model||
       entry.model->root.bytes!=entry.actor->view.bytes)return stop(frontier,0x30fa00);
    gh_title_player_view *view=&entry.actor->view;
    uint8_t *bytes=view->bytes;
    if(!bytes||view->size<0x300||(word(bytes+0x250)&0xa0000000u)!=0xa0000000u)
        return GH_ACTOR_MOTION_ARGUMENT;
    const uint32_t kind=word(bytes+0x2fc)>>16;
    const int devil=devil_220(&entry,kind);
    const int r103=r103_204(&entry,kind);
    const int r104=r104_203(&entry,kind);
    const int r200_key=r200_key_carrier(&entry,kind);
    const int r200_live=stage2_cem00(&entry,kind);
    const int standard=(kind==0x202&&entry.enemy202&&view->size>=0x1978&&view->original_vtable214==0x4479c8)||
        devil||r103||r104||r200_key||r200_live;
    const int ema3=kind==0x2a3&&gh_enemy_ems_ema3_retirement_owner(owner,handle);
    const int ema7=kind==0x2a7&&gh_enemy_ems_ema7_retirement_owner(owner,handle);
    const int ema4=kind==0x2a4&&gh_enemy_ems_ema4_retirement_owner(owner,handle);
    const int ema8=kind==0x2a8&&gh_enemy_ems_ema8_retirement_owner(owner,handle);
    const int ema5=kind==0x2a5&&gh_enemy_ems_ema5_retirement_owner(owner,handle);
    const int heavy=ema5||((kind==0x2a2||ema3||ema7||ema4||ema8)&&entry.enemy2a2&&view->size>=0x15f0&&view->original_vtable214==0x448ca0);
    const int scenery=scenery_2ad(&entry,kind);
    const int em3031=entry.enemy3031&&gh_enemy3031_model_retained(entry.model);
    if(!standard&&!heavy&&!scenery&&!em3031)return stop(frontier,0x30fa00);
    if(!state->stage){
        const uint32_t vtable=view->original_vtable214;
        if(word(bytes+0x214)!=vtable)return stop(frontier,0x30fa00);
        gh_actor_motion *motion=devil?entry.devil_motion:standard?&entry.enemy202->motion.motion:
            heavy?&entry.enemy2a2->prefix.motion:em3031?&entry.enemy3031->motion:&entry.enemy2ad->motion;
        gh_actor_motion_status status=gh_actor_motion_call_open_release_002a84a8(
            &state->motion,motion,effect,effect_context);
        if(status){*frontier=0x2a84a8;return status;}
        state->owner=owner;state->handle=handle;state->effect=effect;state->effect_context=effect_context;
        if(em3031)entry.enemy3031->retirement_started=1;
        state->entry=standard?0x202058:ema5?0x289788:heavy?0x284a90:em3031?(kind==0x230?0x2772f8:0x2780c0):0x28e068;
        put(bytes+0x214,vtable);
        state->stage=1;
    }
    if(state->stage==1){
        gh_actor_motion_status status=gh_actor_motion_call_release_step_002a84a8(&state->motion);
        if(status){*frontier=state->motion.frontier?state->motion.frontier:0x2a84a8;return status;}
        state->stage=2;
    }
    if(state->stage==2){
        if(standard){
            const uint32_t dependency=word(bytes+0x564);
            /* R102 stamp18 EM0F's 42C81C entry also jumps straight to 2022A0. */
            const int r102_runner=dependency==0x20f&&entry.model->work&&
                entry.model->work->room==0x102&&(word(bytes+0x640)&0xffffu)==0x12&&
                (bytes[0x1650]==0||bytes[0x1650]==4);
            const int r101_em0f=dependency==0x20f&&entry.model->work&&
                entry.model->work->room==0x101&&gh_enemy202_is_r101_em0f_defeat(view);
            /* 0200/0202/0203 lie below the switch; 020A/0227 jump to 2022A0.
             * R104's kind0203 also branches directly there at 202094. */
            /* 42C800[20C-208] and [24F-208] both reach 2020C8.
             * Release the original 64 bank once for each registered owner. */
            const int r200_em0c =
                r200_live && entry.enemy202->entry.request.dependency_kind == dependency &&
                (dependency == 0x20c ||
                 (dependency == 0x24f && kind == 0x24f && entry.enemy202->entry.b.work->room == 0x805 &&
                  gh_enemy_stage8_is_cem00_entry(&entry.enemy202->entry.request, 0x805)));
            /* 42C800 selects the same EM1A effect-bank release for
             * runtime 21E and its exchanged 22F. 22B and 245 skip it. */
            const int em0b=r200_live&&kind==0x20b;
            if ((r200_live &&
                 gh_enemy_mixed_matches_runtime(&entry.enemy202->entry.request,
                                                entry.enemy202->entry.b.work->room, dependency) &&
                 (entry.enemy202->entry.request.dependency_kind == 0x213 ||
                  entry.enemy202->entry.request.dependency_kind == 0x217 ||
                  entry.enemy202->entry.request.dependency_kind == 0x20e ||
                  entry.enemy202->entry.request.dependency_kind == 0x211 ||
                  (entry.enemy202->entry.request.dependency_kind >= 0x270 &&
                   entry.enemy202->entry.request.dependency_kind <= 0x274) ||
                  entry.enemy202->entry.request.dependency_kind == 0x244 ||
                  entry.enemy202->entry.request.dependency_kind == 0x21c)) ||
                /* R001 EM18. 42C840 -> 202244 selects effect bank 9E. */
                (r200_live && kind == 0x218 && dependency == kind &&
                 entry.enemy202->entry.b.work->room == 1 &&
                 entry.enemy202->entry.request.dependency_kind == kind &&
                 gh_enemy_mixed_matches_runtime(&entry.enemy202->entry.request, 1, dependency)) ||
                /* R501 42C83C -> 202220 releases bank 6F before 208858. */
                (r200_live && kind == 0x217 && dependency == kind &&
                 entry.enemy202->entry.b.work->room == 0x501 &&
                 entry.enemy202->entry.request.dependency_kind == kind &&
                 gh_enemy_stage5_is_cem00_entry(&entry.enemy202->entry.request, 0x501)) ||
                /* 42C800[265-208] -> 202148 drops BD before 208858. */
                (r200_live && kind == 0x265 && dependency == kind &&
                 entry.enemy202->entry.b.work->room == 0x704 &&
                 gh_enemy_stage7_is_cem00_entry(&entry.enemy202->entry.request, 0x704)) ||
                late_boss_owner(&entry, kind) ||
                (r200_live && dependency == 0x246 &&
                 entry.enemy202->entry.request.dependency_kind == 0x246 &&
                 gh_enemy_stage5_is_cem00_entry(&entry.enemy202->entry.request,
                                                entry.enemy202->entry.b.work->room)) ||
                (r200_live &&
                 ((kind == 0x278 && dependency == 0x278) || (kind == 0x252 && dependency == 0x252)))) {
              /* 42C928 ->2020F8 releases 72, then AA for EM52.
                 * 42C9C0 ->202250 releases D0, then9E, before208858.
                 * The shared helper records each completed release for retry. */
              if (dependency==0x211&&entry.enemy202->entry.b.work->room==0x605&&
                  gh_enemy211_child_defer_bank(entry.enemy202,frontier))
                return stop(frontier,*frontier?*frontier:0x305778);
              if (gh_enemy204_release_effect_bank_00305778(&entry.enemy202->entry.initialize))
                return stop(frontier, 0x305778);
            } else if (r200_live && kind == 0x214 && entry.enemy202->entry.b.work->room == 0x608 &&
                       (dependency == 0x20d || dependency == 0x247) &&
                       dependency == entry.enemy202->entry.request.dependency_kind) {
              /* 42C800 maps 20D directly to 2022A0, 247 to 202238. */
              if (dependency == 0x247 &&
                  (!entry.enemy202->entry.initialize.effect_bank.bytes ||
                   gh_enemy204_release_effect_bank_00305778(&entry.enemy202->entry.initialize)))
                return stop(frontier, 0x305778);
            } else if (r200_em0c) {
              gh_enemy_initialize *init = &entry.enemy202->entry.initialize;
              /* Original 42C810 -> 2020C8 releases the embedded bank 64. */
              if (!init->effect_bank.bytes || gh_enemy204_release_effect_bank_00305778(init))
                return stop(frontier, 0x305778);
            } else if (r200_live &&
                       gh_enemy_stage8_is_cem00_entry(&entry.enemy202->entry.request,
                                                      entry.enemy202->entry.b.work->room) &&
                       entry.enemy202->entry.request.dependency_kind == 0x225 &&
                       (dependency == 0x225 || dependency == 0x24d)) {
              if (gh_enemy204_release_effect_bank_00305778(&entry.enemy202->entry.initialize))
                return stop(frontier, 0x305778);
            } else if (r200_live && entry.enemy202->entry.request.dependency_kind == 0x242 &&
                       dependency ==
                           (entry.enemy202->entry.request.dependency_flags & 1u ? 0x243u : 0x242u)) {
              /* 42C800 ->202290. The TXE shares the original 9A bank. */
              if (!entry.enemy202->entry.initialize.effect_bank.bytes ||
                  gh_enemy204_release_effect_bank_00305778(&entry.enemy202->entry.initialize))
                return stop(frontier, 0x305778);
            } else if (r200_live &&
                       (gh_enemy_stage6_is_cem00_entry(&entry.enemy202->entry.request,
                                                       entry.enemy202->entry.b.work->room) ||
                        gh_enemy_stage7_is_cem00_entry(&entry.enemy202->entry.request,
                                                       entry.enemy202->entry.b.work->room)) &&
                       ((dependency == entry.enemy202->entry.request.dependency_kind &&
                         (dependency == 0x225 || dependency == 0x209 || dependency == 0x21f)) ||
                        ((kind == 0x225 || kind == 0x21e || kind == 0x21d || kind == 0x242) &&
                         dependency == 0x24d && entry.enemy202->entry.request.dependency_kind == 0x225 &&
                         entry.enemy202->entry.request.dependency_flags == 1))) {
              /* 42C874 ->202278 releases72;42C804 ->202194 releases61. */
              if (gh_enemy204_release_effect_bank_00305778(&entry.enemy202->entry.initialize))
                return stop(frontier, 0x305778);
            } else if ((r103 && (dependency == 0x214 || dependency == 0x215)) ||
                       (em0b && (dependency == 0x21e || dependency == 0x22f)) ||
                       (r200_live &&
                        gh_enemy_stage5_is_cem00_entry(&entry.enemy202->entry.request,
                                                       entry.enemy202->entry.b.work->room) &&
                        (dependency == 0x21b || dependency == 0x22d)) ||
                       (r200_live && (dependency == 0x21a || dependency == 0x208 || dependency == 0x20b ||
                                      dependency == 0x21c || dependency == 0x249 || dependency == 0x24e ||
                                      dependency == 0x22c || dependency == 0x248 || dependency == 0x24c ||
                                      dependency == 0x21d || dependency == 0x22e))) {
              /* 42C848 branches to 202278 to release EM1A bank 72. */
              if (gh_enemy204_release_effect_bank_00305778(&entry.enemy202->entry.initialize))
                return stop(frontier, 0x305778);
            } else if (dependency != 0x200 && dependency != 0x202 && dependency != 0x203 &&
                       dependency != 0x20a && dependency != 0x227 &&
                       !(r104 && (dependency == 0x250 || dependency == 0x251 || dependency == 0x205)) &&
                       /* 2020A0 bypasses the bank switch below dependency 208. */
                       !(r200_live && kind == 0x225 && dependency == 0x204) &&
                       !(r200_live && (dependency == 0x201 || dependency == 0x205 || dependency == 0x206 ||
                                       dependency == 0x240 || dependency == 0x24a)) &&
                       !(r200_live &&
                         gh_enemy_stage7_is_cem00_entry(&entry.enemy202->entry.request,
                                                        entry.enemy202->entry.b.work->room) &&
                         (dependency == 0x20d || dependency == 0x20f || dependency == 0x216 ||
                          dependency == 0x224 || dependency == 0x226 || dependency == 0x22a)) &&
                       !(r200_live &&
                         gh_enemy_stage8_is_cem00_entry(&entry.enemy202->entry.request,
                                                        entry.enemy202->entry.b.work->room) &&
                         (dependency == 0x23a || dependency == 0x22b || dependency == 0x204)) &&
                       !(r200_live &&
                         gh_enemy_mixed_matches_runtime(&entry.enemy202->entry.request,
                                                        entry.enemy202->entry.b.work->room, dependency) &&
                         (dependency == 0x20d || dependency == 0x207)) &&
                       !(em0b && (dependency == 0x22b || dependency == 0x245)) &&
                       !(r200_live &&
                         gh_enemy_stage5_is_cem00_entry(&entry.enemy202->entry.request,
                                                        entry.enemy202->entry.b.work->room) &&
                         (dependency == 0x216 || dependency == 0x245 || dependency == 0x22a ||
                          dependency == 0x24b)) &&
                       !r200_exchanged_destructor_owner(&entry, dependency) && !r102_runner && !r101_em0f &&
                       !devil)
              return stop(frontier, 0x202098);
        }else if(ema5){
            /*2897B0 owns a distinct optional item at15B0. Do not read EMA2's15C4 mesh.*/
            if(word(bytes+0x15b0))return stop(frontier,0x1c2370);
        }else if(heavy){
            if(word(bytes+0x15c4)){
                const gh_actor_motion_status status=gh_enemy_detach_offer_001c2370(entry.model,frontier);
                if(status)return status;
            }
        }else if(!em3031){
            gh_actor_motion_status status=gh_enemy_ems_2ad_dtor_bank_00305778(owner,handle,frontier);
            if(status)return status;
            if(word(bytes+0x1550)&&
               (!voices||gh_se_voice_stop_actor_002cbba0(voices,word(bytes+0x1550))))
                return stop(frontier,0x2cbba0);
        }
        state->virtual_mark.stage=1;
        state->stage=3;
    }
    if(state->stage==3){
      gh_actor_motion_status status = standard ? mark_202(&state->virtual_mark, owner, &entry, frontier)
                                      : ema5   ? mark_ema5(&state->virtual_mark, &entry, frontier)
                                      : heavy  ? mark_2a2(&state->virtual_mark, &entry, frontier)
                                      : em3031
                                          ? gh_enemy3031_mark_solid(entry.enemy3031, entry.solids, frontier)
                                          : GH_ACTOR_MOTION_OK;
      if (status)
        return status;
      put(bytes + 0x214, 0x44a660);
      state->stage = 4;
    }
    if(state->stage==4){
        gh_game_init_state *init=devil?entry.init:standard?entry.enemy202->b.entry.init:
            heavy?entry.enemy2a2->pose.bindings.init:entry.init;
        gh_actor_motion_status status=release_actor_hitareas(state,init,view,frontier);
        if(status)return status;
        if(heavy)entry.enemy2a2->pose.hitarea_created=0;
        if(em3031)entry.enemy3031->hitarea_created=0;
        state->stage=5;
    }
    if(state->stage==5){
        gh_game_collision_solids *solids=devil?entry.devil_solids->manager:standard?entry.enemy202->solids.manager:
            heavy?entry.enemy2a2->pose.bindings.solids:entry.solids;
        if(gh_collision_solid_release_unit_001347e8(solids,view,frontier))
            return stop(frontier,*frontier?*frontier:0x1347e8);
        if(r103){
            gh_game_init_state *manager=entry.enemy202->b.entry.init;
            for(unsigned i=0;i<2;++i)
                if(manager->enemy_r103_boss[i]==entry.actor)
                    manager->enemy_r103_boss[i]=NULL;
        }
        if(r200_live){
            gh_game_init_state *manager=entry.enemy202->b.entry.init;
            for(unsigned i=0;i<3;i++)if(manager->enemy_r203_boss[i]==entry.actor)manager->enemy_r203_boss[i]=NULL;
        }
        if(standard&&entry.enemy202&&entry.enemy202->b.entry.init&&entry.enemy202->b.entry.init->enemy_em1f_primary==entry.actor)
            entry.enemy202->b.entry.init->enemy_em1f_primary=NULL;
        /* Original140860 normally consumes the placement's dead bit.
         * A physical native destructor must also drop typed HUD borrows
         * before this backing allocation is released, including room exit. */
        if (standard && entry.enemy202 && bytes[0x616] &&
            ((kind == 0x21f && entry.enemy202->entry.b.work->room == 0x703 &&
              gh_enemy_stage7_is_cem00_entry(&entry.enemy202->entry.request, 0x703)) ||
             (kind == 0x279 && entry.enemy202->entry.b.work->room == 0x804 &&
              gh_late_boss_placement(&entry.enemy202->entry.request, 0x804)) ||
             (kind == 0x276 && entry.enemy202->entry.b.work->room == 0x700 &&
              gh_late_boss_placement(&entry.enemy202->entry.request, 0x700))))
          gh_game_cockpit_forget_middle_boss(entry.enemy202->b.cockpit, view);
        put(bytes+0x214,0x44ae28);
        put(bytes+0x214,0x41ebe8);
        put(bytes+0x214,0x41eaf0);
        state->stage=6;
    }
    return stop(frontier,0x1fe9b8);
}

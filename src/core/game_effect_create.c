#include "game_actor_motion_r200_creep05.h"
#include "game_actor_motion_r201_solo_locomotion.h"
#include "game_actor_motion_r200_em1a_group.h"
#include "game_actor_motion_r200_em1a_square.h"
#include "game_actor_motion_md1_recoil.h"
#include "game_enemy_placement_flags.h"
#include "game_effect_r103_stun.h"
#include "game_enemy_r204_3b7_movement.h"
#include "game_actor_motion_r301_em0c_jump.h"
#include "game_actor_motion_r204_unarmed.h"
#include "game_actor_motion_r300_wave245.h"
#include "game_actor_motion_r204_far_exchange.h"
#include "game_actor_motion_r204_unarmed_death.h"
#include "game_actor_motion_r300_md2_square_death.h"
#include "game_actor_motion_r300_md4_square_death.h"
#include "game_actor_motion_r201_wave_death.h"
#include "game_actor_motion_r200_em28_death.h"
#include "game_actor_motion_r205_carrier_attack.h"
#include "game_actor_motion_r204_3b7_death.h"
#include "game_enemy_em60_sequence_fx.h"
#include "game_enemy_em1f_clone.h"
#include "game_effect_event_ev14.h"
#include "game_actor_motion_r104_wall.h"
#include "game_actor_motion_r202_entry.h"
#include "game_actor_motion_r202_charge.h"
#include "game_actor_motion_r202_escort.h"
#include "game_actor_motion_r202_escort11.h"
#include "game_actor_motion_r202_escort29.h"
#include "game_actor_motion_r700_em24_wide45.h"
#include "game_actor_motion_r202_escort_death.h"
#include "game_actor_motion_r302_death.h"
#include "game_actor_motion_r302_signal8f.h"
#include "game_enemy_r302_signal8f.h"
#include "game_enemy_late_death.h"
#include "game_actor_motion_r803_em2c_take19.h"
#include "game_actor_motion_r803_em1c_take19.h"
static unsigned ev26_el15_release_row(const uint8_t*);
static int ev22_final_el10_row(gh_effect_view);
static int final_event_nopart_row(gh_effect_view);
static int event_owns_row(const gh_game_effects *,uint32_t,gh_effect_view);
static int event_ev03_release_member(const gh_game_effects *,uint32_t,gh_effect_view);
static unsigned ev20_original_part_row(gh_effect_view,const gh_title_player_view *);
static unsigned ev19_el10_part_row(gh_effect_view);
static int ev37_stopped_row(uint32_t,gh_effect_view,const gh_title_player_view *);
static int ev6c_last_est(gh_effect_view);
static int r603_c8_request(const gh_effect_create_call *, const gh_effect_create_bindings *);
static int r603_c8_row(const gh_game_effects *, const gh_actor_model *, const gh_title_player_view *,
                       unsigned, gh_effect_view);
static int ev6b_world10_burst_est(unsigned, gh_effect_view);
/* Each of EV5D's two world ESP10 parents runs 2EFFF0 once.
 * The last record is the parent and the preceding eight records
 * are the group-1 children, with their original offsets and time. */
static int ev5d_world10_burst_est(unsigned index, gh_effect_view est)
{
  const unsigned count = index == 3 ? 9 : index == 6 ? 12 : 0;
  if (!count || !est.bytes || est.size != 16 + count * 0x2f0)
    return 0;
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < est.size; i++)
    hash = (hash ^ est.bytes[i]) * 16777619u;
  return hash == (index == 3 ? 0xd299fdb4u : 0x3e3e805du);
}
static int ev6b_world10_child_record_bound(const gh_game_effects *, const uint8_t *, gh_effect_view);
static int ev6c_release_row(gh_effect_view,const gh_title_player_view *);
static int deck_event_part(gh_effect_view,const gh_title_player_view *);
static int ev6c_release_est(const gh_game_effects *,unsigned,gh_effect_view,const gh_title_player_view *);
#include "game_actor_motion_r603_attack.h"
#include "game_scene_meshes.h"
#include "game_actor_motion_r202_melee.h"
#include "game_actor_motion_r202_grab_receiver.h"
#include "game_actor_motion_arena_boss.h"
#include "game_enemy_recovery_rows.h"
#include "registered_em27_room363.h"
#include "game_effect_create.h"
#include "game_om_r700_373_launch.h"
#include "game_ol0e_break_witness.h"
#include "game_actor_motion_r303_em78_wait.h"
#include "game_actor_motion_r303_em78_square_death.h"
#include "game_enemy_row2.h"
#include "game_actor_motion_r605_em11.h"
#include "game_actor_motion_r701_walk.h"
#include "game_enemy_3031.h"
#include "game_actor_motion_r702_native.h"
#include "game_om382.h"
#include "game_effect_r702.h"
#include "game_player_r700_sink_effect.h"
#include "game_effect_shield_wait.h"
#include "game_actor_motion_r203_shield_hold.h"
#include "game_effect_em6a.h"
#include "game_effect_late_boss_part.h"
#include "game_enemy_late_boss.h"
#include "game_effect_event_curve.h"
#include "game_player_heat.h"
#include "game_effect_attack.h"
#include "id_layout_rotation.h"
#include "game_effects_frame.h"
#include "game_actor_matrix.h"
#include "game_effect_node.h"
#include "game_om_frame.h"
#include "game_om3bb.h"
#include "game_om350.h"
#include "game_om359.h"
#include "game_r301_cannon_contact.h"
#include "game_om382.h"
#include "game_om_r202_dagger.h"
#include "game_om31f.h"
#include "game_enemy_entry.h"
#include "game_enemy_actor.h"
#include "game_actor_motion_r102_take19_wall.h"
#include "game_enemy_damage.h"
#include "game_enemy_2a2.h"
#include "game_actor_motion.h"
#include "game_actor_motion_r806_melee.h"
#include "game_actor_motion_r302_reinforcement.h"
#include "game_actor_motion_r403_em06.h"
#include "game_enemy_row2.h"
#include "game_enemy_r600_wave_identity.h"
#include "game_actor_two_bone.h"
#include "game_esp14.h"
#include "game_esp03.h"
#include "game_event_actor_factory.h"
#include "game_scene_at_geometry.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdatomic.h>
#include <fenv.h>
#ifdef GH_NATIVE_STARTUP_QA
#include <stdio.h>
#endif
/* Authenticated native803244 birth; copied into particles independently of emitter reuse. */
typedef struct {const gh_enemy_entry *entry;const gh_actor_model *model;gh_object_view resource;
 gh_effect_view est;uint32_t handle,tag;} mixed803_effect_owner;
typedef struct {const gh_om_factory *factory;gh_room_pools *pools;const gh_actor_model *model;uint32_t handle;
 const gh_enemy_weapon *dropped;uint16_t dropped_kind;} object_effect_owner;
static int emad_effect_binding(const gh_game_effects *,gh_effect_view,const gh_title_player_view *,const gh_title_player_view *);
static int object_effect_record(const gh_game_effects *,uint32_t,gh_effect_view);
static int om3ae_effect_record(const gh_game_effects *,uint32_t,gh_effect_view);
static int om3bb_effect_record(const gh_game_effects *,uint32_t,gh_effect_view);
static int om365_effect_record(const gh_game_effects *,uint32_t,gh_effect_view);
static int om350_effect_record(const gh_game_effects *,uint32_t,gh_effect_view);
static int om359_sequence_index(unsigned index)
{
  return (index >= 4 && index <= 9) || (index >= 12 && index <= 14);
}
static unsigned om359_est_count(unsigned index)
{
  if (om359_sequence_index(index))
    return index <= 6 ? 10 : index <= 9 ? 8 : 2;
  return index == 3 ? 1 : index == 10 ? 8 : index == 11 ? 3 : 0;
}
static int om359_effect_record(const gh_game_effects *,uint32_t,gh_effect_view);
static int om425_effect_record(const gh_ol25_state *,gh_effect_view);
static int om31f_effect_record(const gh_game_effects *,uint32_t,gh_effect_view);
static int om31f_impact_record(const gh_game_effects *,uint32_t,gh_effect_view);
static int object_owner_live(const object_effect_owner *owner){
 if(owner->dropped)return !owner->factory&&gh_ems_weapon_live(owner->pools,owner->dropped,
    owner->handle,owner->model,owner->dropped_kind,1);
 if(!owner->handle||!owner->pools||!owner->factory)return 0;
 void *object=NULL;gh_actor_model *model=NULL;
 return !gh_room_object_lookup(owner->pools,owner->handle,GH_ROOM_OBJECT_OM,owner->factory,&object)&&
   !gh_om_factory_model_at(owner->factory,owner->handle,&model)&&model==owner->model;
}
typedef struct {gh_room_pools *pools;const gh_enemy_entry *entry;uint32_t handle;} burst_owner;
typedef struct {const gh_scene_meshes *meshes;const gh_scene_mesh_object *mesh;
 gh_effect_view scp;gh_r207_allocation allocation;const void *node;
 uint32_t handle,node_handle,actor_serial,config_flags,offset[3];} r501_ship_effect_owner;
typedef struct {gh_room_pools *pools;const gh_enemy_entry *entry;const gh_actor_model *model;
 uint32_t handle;gh_object_view resource;gh_bundle_entry md;} r500_drinking_effect_owner;

typedef struct {
  gh_room_pools *pools;
  const gh_enemy_weapon *factory;
  const gh_enemy_weapon_init *attachment;
  const gh_enemy_entry *parent;
  const gh_actor_model *model;
  uint32_t handle, parent_handle;
  gh_object_view resource, parent_resource;
  gh_model_view md;
} r601_shield_effect_owner;

typedef struct {
  gh_object_source_witness source;
  object_effect_owner object;
  mixed803_effect_owner mixed803;
  const gh_title_player_view *actor, *selector;
  const gh_actor_model *model, *provider_model;
  uint32_t part_index, part_handle;
  const uint8_t *record;
  uint32_t serial;
  uint8_t associated, initialized, quiesced, r701_wave, r505_electric,r501_cannon;
  uint8_t r201_om359_explosion;
  r501_ship_effect_owner r501_ship;
  r601_shield_effect_owner shield_wait;
  uint8_t ambient_member, cleanup_stage, street_grab, arena_md2_recoil;
  uint8_t retired_event40_radial; /* Minted only after the complete Quit borrow audit. */
  gh_object_source_witness recoil_source;
  uint32_t r102_wall_handle; /* Issued wall EST owner identity. */
  uint8_t r703_attack, r302_attack, r202_run, r203_evade_member;
  burst_owner r203_owner;
  uint8_t r801_ab_member;
  uint8_t r203_hold, r202_hold;
  gh_object_view r203_hold_resource;
  uint8_t r302_death, late_death, r202_escort_death, partner_landing, r202_escort_landing, r202_charge,
      r206_jump_landing;
  gh_object_view partner_resource;
  const gh_enemy_entry *ambient_entry;
  uint32_t ambient_handle;
  gh_room_pools *ambient_pools;
  gh_object_view ambient_resource;
  gh_effect_view ambient_md;
  int32_t first_esp_child;
  gh_room_pools *counter_pools;
  const gh_enemy_entry *counter_entry;
  uint32_t counter_handle;
  burst_owner burst;
  r500_drinking_effect_owner drinking;
  uint32_t stopped_stage7_tag;
  uint32_t stopped_r700_wave_tag;
  uint8_t stopped_pod, stopped_em11, stopped_emad, stopped_em30, stopped_om3bb_index, stopped_em79, ev09_final, sprite_projectile, particle_event;
  uint8_t stopped_om364_fuse, stopped_om359_index, stopped_heat_ready;
  uint8_t stopped_em26_stun;
  const gh_enemy_weapon *r204_swing_factory;
  const gh_actor_model *r204_swing_model;
  uint32_t r204_swing_handle;
  gh_object_source_witness r204_swing_source;
} emitter_metadata;
typedef struct {
  gh_object_source_witness source;
  object_effect_owner object;
  mixed803_effect_owner mixed803;
  burst_owner burst;
  uint32_t object_profile;
  uint8_t enemy_ambient_member;
  gh_effect_view record, texture, secondary_texture;
  const gh_title_player_view *actor, *selector;
  const gh_actor_part *light_part;
  uint32_t authored_event_child_tag; /* Native issued EV40/EV5C ESP14/07 source receipt. */
  uint32_t serial, emitter_serial;
  unsigned emitter_slot;
  uint8_t associated, initialized, type, quiesced, r701_wave, r505_electric,r501_cannon;
  uint8_t r201_md0_short;
  uint8_t r201_om359_explosion;
  r501_ship_effect_owner r501_ship;
  uint8_t r603_c8_member;
  uint8_t em11_cleanup; /* minted only after the complete real paused69 scan */
  r601_shield_effect_owner shield_wait;
  int32_t parent_emitter, previous, next;
  uint32_t parent_serial;
  uint8_t em26_stun;
  uint8_t sprite_projectile, target120_known_null, knockdown, player_attachment, r200_attack_member,
      r100_stamp20_death, r100_slide_member, registered_em0a_melee, em02_capture, registered_roulette_light,
      arena_stun_stamp, r703_attack, r302_attack, r202_run, r203_evade_member;
  burst_owner r203_owner;
  uint8_t r801_ab_member;
  uint8_t r202_hold;
  gh_object_view r202_hold_resource;
  uint8_t ev2b_prop, r202_charge, particle_event;
  gh_object_view r202_charge_resource;
  uint8_t r202_escort_death;
  gh_object_view r202_death_resource;
  uint16_t ground_dependency;
  uint8_t r702_ground, r802_ground, standing_dust;
  const gh_actor_model *standing_dust_model;
  gh_object_view standing_dust_resource;
  /*R802 dust belongs to the part-emitter model, not provider_model.
   * Retain its actual birth identity across emitter release/slot reuse. */
  const gh_actor_model *r802_ground_model;
  burst_owner r802_ground_owner;
  gh_object_view r802_ground_resource;
  gh_object_view r607_ground_resource;
  gh_object_view r700_ground_resource; /* Captured EM76/MD2 or MD3 ground-sprite birth. */
  gh_effect_retired_actor retired_actor;
  uint8_t drinking_retired;
  uint8_t short_strike_retired; /* captured58:5C world ESP1A after actor retirement */
  gh_room_pools *trail_pools;
  gh_room_arena_allocation trail[4];
  gh_effect_esp25_geometry cylinder;
  gh_esp03_active_state heat;
  const gh_actor_model *heat_model;
  r500_drinking_effect_owner drinking;
} esp_metadata;
struct gh_effect_native {gh_game_effects *owner;uint64_t identity;uint8_t *esp,*emitters;uint32_t serial;gh_room_pools *trail_pools;
 uint8_t retiring_c2_known,retiring_c2_row[0x2f0];
 /* EM11 owns two 69:4 and five 69:9 templates. Event clear may unpin
  * their DAT one frame before the stopped emitters set the pause mask. */
 uint8_t em11_retiring_known,em11_retiring[7][0x2f0];
 uint8_t emad_retiring_known,emad_retiring[3][0x2f0];
 uint8_t om373_retiring[4][0x2f0];
 uint8_t r801_spread_retiring[3][0x2f0];
 uint8_t om364_retiring[4][0x2f0];
 emitter_metadata slots[256];esp_metadata esps[1024];struct gh_effects_frame_globals *frame_globals;gh_game_scene_tables *frame_actors;};
static int r103_em0a_effect_actor(const gh_title_player_view *actor);
static unsigned r200_attack_rows(unsigned);
static int r200_attack_owner(const gh_actor_model *,const gh_title_player_view *,unsigned);
static int r200_attack_row(const gh_game_effects *,unsigned,gh_effect_view);
static int registered_em0a_owner(const gh_actor_model *,const gh_title_player_view *);
static int registered_em0a_trail_owner(const gh_actor_model *,const gh_title_player_view *,unsigned);
static int registered_em00_owner(const gh_actor_model *,const gh_title_player_view *);
static int registered_md1_recoil_owner(const gh_actor_model *,const gh_title_player_view *);
static int north_recoil_owner(const gh_actor_model *,const gh_title_player_view *,int);
static int enemy_ambient_row(const gh_game_effects *,unsigned,gh_effect_view);
static int registered_enemy_resource_owner(const gh_actor_model *,const gh_title_player_view *);
static int r100_slide_owner(const gh_actor_model *,const gh_title_player_view *,unsigned);
static int r100_slide_row(const gh_game_effects *,unsigned,gh_effect_view);
static int registered_em0a_melee_row(const gh_game_effects *,gh_effect_view,unsigned);
static int registered_em0a_charge_row(const gh_game_effects *,gh_effect_view,unsigned);
static int registered_em0a_charge_request(const gh_actor_model *,const gh_effect_create_request *);

static uint32_t w(const uint8_t*p){uint32_t v;memcpy(&v,p,4);return v;}
static uint16_t h(const uint8_t*p){uint16_t v;memcpy(&v,p,2);return v;}
static void ww(uint8_t*p,uint32_t v){memcpy(p,&v,4);}
static void half(uint8_t*p,uint16_t v){memcpy(p,&v,2);}

/* 241EB0's D68 SEQ issues the same CORE58:02 explicit-root landing.
 * The effect retains actor/resource ownership after the original C1 returns. */
/* EM0C jump 74 and 75 landings issue CORE58:2 from their own sequences.
 * Capture the live resource once; native dust may outlive that C1. */
/* Original R400 EM10 stamp0's standing death emits explicit-root
 * CORE58:2 from1338/1340. Native dust may retain that resource past C1. */
static int r400_death_effect_owner(const gh_actor_model *model, const gh_title_player_view *actor,
                                   int issuing)
{
  if (!model || !actor || !actor->bytes || actor->size < 0x1898 || !model->work ||
      model->work->room != 0x400 || !gh_enemy_entry_model_is_registered(model) ||
      !gh_enemy_entry_model_has_registered_resource(model))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = actor->bytes;
  unsigned native_model;
  if (!e || actor != &e->object.view || model != &e->initialize.model.model || model->root.bytes != p ||
      !gh_enemy_r400_em10_model(&e->request, w(p + 0x564), &native_model) || e->request.flags ||
      e->initialize.model.occurrence != native_model || e->resource.file_extent != 3634176u ||
      h(p + 0x640) != e->request.entry_number || p[0x1650] || p[0x1651] != e->request.entry_number ||
      w(p + 0x1644) != e->request.flags || w(p + 0x1648) != e->request.dependency_kind ||
      w(p + 0x164c) != e->request.dependency_flags)
    return 0;
  if (!issuing)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *r = e->resource.bytes;
  return m && m->b.model == model && m->b.resource == r && m->b.resource_bytes == e->resource.file_extent &&
         !h(p + 0x54a) && w(p + 0x17ac) && w(p + 0x17ac) <= 3 && w(p + 0x17b4) == 3 &&
         w(p + 0x2f4) == 0x10002u && !p[0x17c3] && !m->start_frame_bits && m->blend_frames == 5 &&
         !m->flags && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) &&
         ((m->motion.offset == w(r + 0x1338) && m->sequence_offset == w(r + 0x133c)) ||
          (m->motion.offset == w(r + 0x1340) && m->sequence_offset == w(r + 0x1344)));
}

/* Original240548's three landing tables all author the same first-frame
 * explicit part0 CORE58:2. Keep the existing R206 dust emitter/ESP lifetime. */
static int r703_attack_emitter_bound(const gh_effect_emitter_view *v);
static int r607_jump_landing_source(const gh_actor_model *model, const gh_title_player_view *actor,
                                    int issuing)
{
  if (!model || !model->work || model->work->room != 0x607 || !actor || !actor->bytes ||
      actor->size < 0x1978 || !gh_enemy_entry_model_is_registered(model) ||
      !gh_enemy_entry_model_has_registered_resource(model))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  if (!e || actor != &e->object.view || model != &e->initialize.model.model ||
      model->root.bytes != actor->bytes || !gh_enemy_stage6_is_cem00_entry(&e->request, 0x607) ||
      e->request.object_kind != 0x242 || !e->resource.file_extent_known ||
      e->resource.file_extent != 4803968u || e->resource.file_extent > e->resource.size)
    return 0;
  const uint8_t *p = actor->bytes, *r = e->resource.bytes;
  unsigned txe = 0;
  uint32_t dep = e->request.dependency_kind;
  gh_enemy_texture_exchange_selection_002082c0(dep, e->request.dependency_flags, &txe, &dep);
  unsigned row = 0;
  switch (dep) {
  case 0x201:
  case 0x228:
  case 0x242:
  case 0x243:
    row = 0x10c;
    break;
  case 0x21a:
  case 0x22c:
  case 0x24d:
    row = 0x1114;
    break;
  case 0x206:
    row = 0x15c4;
    break;
  default:
    return 0;
  }
  if (w(p + 0x564) != dep || h(p + 0x640) != e->request.entry_number ||
      p[0x1651] != e->request.entry_number || p[0x1650] != e->request.appearance ||
      w(p + 0x1648) != e->request.dependency_kind || w(p + 0x164c) != e->request.dependency_flags ||
      !gh_enemy_placement_flags_match(e->request.flags, w(p + 0x1644)))
    return 0;
  if (!issuing)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  if (!m || w(p + 0x2f4) != 0x37500u || p[0x17c3] || h(p + 0x424) || w(p + 0x6ec) || w(p + 0x6f0) ||
      !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != 3 || m->flags ||
      m->motion.offset != w(r + row) || m->sequence_offset != w(r + row + 4))
    return 0;
  const size_t seq = m->sequence_offset;
  if (seq > e->resource.file_extent || e->resource.file_extent - seq < 24)
    return 0;
  const unsigned offset = h(r + seq + 20), count = h(r + seq + 22);
  return count == 1 && offset >= 24 && offset <= e->resource.file_extent - seq &&
         e->resource.file_extent - seq - offset >= 12 &&
         !memcmp(r + seq + offset, (const uint8_t[]){255, 255, 255, 255, 0, 0, 0, 0x58, 2, 0, 1, 0}, 12);
}

/* The same native58:02 part-zero dust is emitted by2557F8 counter
 * landings and240548 jump SEQs. Capture the issued call, then keep its
 * existing source-generation/part metadata independently of later AI. */
/* R700 EM26 MD2 and EM0F MD3 share CORE58:02 root dust from
 *chase/rear,23513C grab and2367C0 held-body sequences. The canonical
 *SEQ getter proves issue; subsequent frames keep the real source epoch. */
static int r700_wave_ground_source(const gh_actor_model *model, const gh_title_player_view *actor,
                                   int issuing)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !model->work || model->work->room != 0x700 || m->b.model != model ||
      actor != &e->object.view || model->root.bytes != actor->bytes ||
      !gh_r700_wave_owner(&m->b, 1))
    return 0;
  if (!issuing)
    return 1;
  if (!gh_r700_wave_walk_binding(&m->b))
    return 0;
  const uint8_t *record = gh_effect_r701_native_sequence_record(model, actor, 0);
  return record && (int32_t)w(record) == -1 && record[7] == 0x58 && record[8] == 2 && !record[9] &&
         record[10] == 1;
}
#include "game_actor_motion_r700_em0f_grenade_air.h"
/*Only the actual paid OM364 receiver may author EAC48 or EBC/A78 dust.
 *The captured source below then outlives C1, HP and attachment changes. */
static int r700_em0f_blast_effect_source(const gh_actor_model *model, const gh_title_player_view *a,
                                         int issuing, unsigned member)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || a != &e->object.view || model->root.bytes != a->bytes || model->root.size != a->size ||
      !gh_r700_em0f_grenade_resource(&m->b, !issuing))
    return 0;
  if (!issuing)
    return 1;
  if (!m->bound || !m->complete || !m->sequence_valid)
    return 0;
  const unsigned row = gh_r700_em0f_grenade_air_row(m);
  const uint8_t *p = a->bytes, *r = e->resource.bytes;
  if ((member == 0x48 ? (row != 0xeac || w(p + 0x2f4) != 0x02010801u)
                      : (member != 2 || !((row == 0xebc && w(p + 0x2f4) == 0x02030801u) ||
                                          (row == 0xa78 && w(p + 0x2f4) == 0x02050801u)))) ||
      !gh_enemy_r700_grenade_retained((const gh_enemy_actor *)e) || m->sequence_stage ||
      !m->sequence_effect_gate || !(p[0x410] & 0x80) || h(p + 0x3ae) != 1 ||
      memcmp(p + 0x41c, &m->sequence_time, 4) || !isfinite(m->sequence_time) ||
      !isfinite(m->sequence_window) || m->sequence_window <= 0 || m->sequence_time < 1 ||
      m->sequence_time >= 1 + m->sequence_window)
    return 0;
  const size_t se = m->sequence_offset, n = e->resource.file_extent;
  if (se > n || n - se < 32)
    return 0;
  const unsigned off = h(r + se + 20);
  const uint8_t literal[12] = {(uint8_t)(member == 2 ? 255 : 0),
                               (uint8_t)(member == 2 ? 255 : 0),
                               (uint8_t)(member == 2 ? 255 : 0),
                               (uint8_t)(member == 2 ? 255 : 0),
                               1,
                               0,
                               0,
                               0x58,
                               (uint8_t)member,
                               (uint8_t)(member == 2 ? 0 : 255),
                               (uint8_t)(member == 2 ? 1 : 7),
                               0};
  const uint8_t *queued = p + 0x3b0;
  return !memcmp(r + se, "SEQ\0", 4) && r[se + 28] == 1 && h(r + se + 22) == 1 && off >= 32 &&
         off <= n - se && n - se - off >= 12 && !memcmp(r + se + off, literal, 12) && queued[0] == 0x58 &&
         queued[1] == member && w(queued + 4) == (member == 2 ? UINT32_MAX : 0) &&
         queued[8] == (member == 2 ? 0 : 255) && queued[9] == (member == 2 ? 1 : 7);
}
#include "game_actor_motion_r101_md3_square_air.h"
#include "game_actor_motion_r301_em70_square_air.h"
/* Both native20F EBC landings issue the same root58:2 literal.
 * Birth owns the paid3/50 C1; the issued emitter retains its captured
 * source epoch across later death C1 and physical retirement. */
static int r101_md3_ebc_landing_source(const gh_actor_model *model, const gh_title_player_view *actor,
                                       int issuing)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || actor != &e->object.view || model->root.bytes != actor->bytes ||
      model->root.size != actor->size ||
      !(gh_r101_em0f_getup_resource(&m->b) ||
        (model->work && model->work->room==0x301 && gh_native_evade_dust_owner(model,actor))))
    return 0;
  if (!issuing)
    return 1;
  const uint8_t *p = actor->bytes, *r = m->b.resource;
  const size_t se = m->sequence_offset, n = m->b.resource_bytes;
  const uint32_t state = w(p + 0x2f4), power = w(p + 0x17b4), saved = w(p + 0x17ac);
  static const uint8_t literal[12] = {255, 255, 255, 255, 1, 0, 0, 0x58, 2, 0, 1, 0};
  if (h(p + 0x54a) || !saved || saved > power ||
      !((model->work && model->work->room==0x301)
          ? (state==0x01030801u && gh_r301_em70_square_air_row(m)==0xebc)
          : ((power == 3 && state == 0x01030801u) || (power == 50 && state == 0x02030801u))) || !m->bound ||
      !m->complete || !m->sequence_valid || m->b.model != model || model->motion_owner != m ||
      m->motion.bytes != r || m->motion.size != n || m->motion.frames != 19 || m->blend_frames != 3 ||
      m->flags != 2u * p[0x17c3] || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
      m->motion.offset != w(r + 0xebc) || se != w(r + 0xec0) || m->sequence_stage ||
      !m->sequence_effect_gate || !(p[0x410] & 0x80) || h(p + 0x3ae) != 1 || w(p + 0x3b0) != 0x258 ||
      w(p + 0x3b4) != UINT32_MAX || w(p + 0x3b8) != 0x100 || memcmp(p + 0x41c, &m->sequence_time, 4) ||
      !isfinite(m->sequence_time) || !isfinite(m->sequence_window) || m->sequence_window <= 0 ||
      m->sequence_time < 1 || m->sequence_time >= 1 + m->sequence_window || se > n || n - se < 32 ||
      memcmp(r + se, "SEQ\0", 4) || r[se + 28] != 1)
    return 0;
  const unsigned off = h(r + se + 20);
  return h(r + se + 22) == 1 && off >= 32 && off <= n - se && n - se - off >= 12 &&
         !memcmp(r + se + off, literal, 12);
}
static int native_jump_counter_landing_source(const gh_actor_model *model,
                                              const gh_title_player_view *actor, int issuing)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  /* R301 D08 birthday versus retained lifetime. Consumers require this
   * serial's r206_jump_landing marker, leaving standing-death dust on its
   * existing standing_dust_source branch after the C1/HP has changed. */
  if (model && model->work && model->work->room == 0x301 && gh_native_evade_dust_owner(model, actor))
    return !issuing || gh_native_evade_dust_record(model, actor) != NULL ||
           r101_md3_ebc_landing_source(model,actor,1);
  if(r101_md3_ebc_landing_source(model,actor,issuing))return 1;
  if(r700_em0f_blast_effect_source(model,actor,issuing,2))return 1;
  if(!issuing&&gh_r700_em24_issued_effect_owner(model,actor))return 1;
  if(r700_wave_ground_source(model,actor,issuing))return 1;
  if (!e || !m || m->b.model != model || actor != &e->object.view || model != &e->initialize.model.model ||
      model->root.bytes != actor->bytes || !actor->bytes || model->root.size != actor->size ||
      !gh_enemy_entry_model_has_registered_resource(model))
    return 0;
  /* REL688's actual EM52 reinforcements use original MD1/MD2
   * 10C/1114 landings. The captured serial owns the retained source. */
  if (gh_r302_reinforcement_resource(&m->b))
    return !issuing || gh_r302_reinforcement_landing_record(m) != NULL;
  if(gh_r403_em06_resource(&m->b,0))
    return !issuing||gh_r403_em06_landing_record(m)!=NULL;
  /* The AT6 EM70/MD2 landing uses the same canonical58:2 row.
   * Capture its real D68 invocation once; retained emitters/ESP use the
   * existing serial, canonical owner, handle and resource epoch below. */
  if (gh_r301_em0c_jump_resource(&m->b)) {
    if (!issuing)
      return 1;
    const uint8_t *p = actor->bytes, *r = m->b.resource;
    const size_t se = m->sequence_offset, n = m->b.resource_bytes;
    static const uint8_t literal[12] = {255, 255, 255, 255, 0, 0, 0, 0x58, 2, 0, 1, 0};
    return w(p + 0x2f4) == 0x37500u && gh_r301_em0c_jump_row(m) == 0xd68 && !m->sequence_time &&
           h(p + 0x3ae) == 1 && w(p + 0x3b0) == 0x258 && w(p + 0x3b4) == UINT32_MAX &&
           w(p + 0x3b8) == 0x100 && se <= n && n - se >= 0x38 && !memcmp(r + se, "SEQ\0", 4) &&
           r[se + 0x1c] == 1 && h(r + se + 0x14) == 0x2c && h(r + se + 0x16) == 1 &&
           !memcmp(r + se + 0x2c, literal, 12);
  }
  /* Native256 default5C0 has one root58:2 atframe1. The existing
   * landing issuer captures serial/provider/handle/resourceepoch. */
  if (model->work && model->work->room == 0x806 && e->request.object_kind == 0x256 &&
      e->request.dependency_kind == 0x256 && !e->initialize.model.occurrence &&
      e->resource.file_extent_known && e->resource.file_extent == 4474496u) {
    if (!issuing)
      return 1;
    const uint8_t *p = actor->bytes, *r = m->b.resource;
    const size_t se = m->sequence_offset, n = m->b.resource_bytes;
    static const uint8_t literal[12] = {255, 255, 255, 255, 1, 0, 0, 0x58, 2, 0, 1, 0};
    if (!gh_em56_air_paid(&m->b) || w(p + 0x2f4) != 0x01030801u || !m->bound || !m->complete ||
        !m->sequence_valid || m->blend_frames != 3 || m->flags != 2u * p[0x17c3] ||
        !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->motion.offset != w(r + 0x5c0) ||
        se != w(r + 0x5c4) || m->sequence_stage || !m->sequence_effect_gate || !(p[0x410] & 0x80) ||
        h(p + 0x3ae) != 1 || w(p + 0x3b0) != 0x258 || w(p + 0x3b4) != UINT32_MAX || w(p + 0x3b8) != 0x100 ||
        memcmp(p + 0x41c, &m->sequence_time, 4) || !isfinite(m->sequence_time) ||
        !isfinite(m->sequence_window) || m->sequence_window <= 0 || m->sequence_time < 1 ||
        m->sequence_time >= 1 + m->sequence_window || se > n || n - se < 32 || memcmp(r + se, "SEQ\0", 4) ||
        r[se + 28] != 1)
      return 0;
    const size_t off = h(r + se + 0x14);
    return h(r + se + 0x16) == 1 && off >= 32 && off <= n - se && n - se - off >= 12 &&
           !memcmp(r + se + off, literal, sizeof(literal));
  }
  /* REL21F0 deck actors issue the same 58:2 from their landing SEQ.
   * After issue the particles retain the source generation across AI changes. */
  if (model->work && model->work->room == 0x501 && e->request.object_kind == 0x21c &&
      e->request.appearance == 24 && gh_enemy_stage5_is_cem00_entry(&e->request, 0x501)) {
    if (!issuing)
      return 1;
    const unsigned base = gh_r501_deck_jump_row(&m->b);
    const uint8_t *p = actor->bytes, *r = m->b.resource;
    if (!base || w(p + 0x2f4) != 0x37500u || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
        m->blend_frames != 3 || m->flags != 2u * p[0x17c3] || m->motion.offset != w(r + base + 8) ||
        m->sequence_offset != w(r + base + 12))
      return 0;
    const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
    return seq <= n && n - seq >= 0x38 && h(r + seq + 0x14) == 0x2c && h(r + seq + 0x16) == 1 &&
           !memcmp(r + seq + 0x2c, (const uint8_t[]){255, 255, 255, 255, 0, 0, 0, 0x58, 2, 0, 1, 0}, 12);
  }
  /*R204's genuine3B7 still dispatches jump75 by dependency200. The
   * already issued landing dust survives subsequent weapon/AI changes.*/
  if (model->work && model->work->room == 0x204 && gh_enemy205_is_r204_entry(&e->request, 0x204) &&
      e->request.dependency_kind == 0x200 && e->resource.kind == 0x205 && e->resource.file_extent_known &&
      e->resource.file_extent == 5064320u) {
    if (!issuing)
      return 1;
    const uint8_t *p = actor->bytes, *r = e->resource.bytes;
    if (!gh_enemy_r204_3b7_movement_model(model) || w(p + 0x2f4) != 0x37500u ||
        !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) || m->blend_frames != 3 || m->flags ||
        m->motion.offset != w(r + 0x10c) || m->sequence_offset != w(r + 0x110))
      return 0;
    const size_t seq = m->sequence_offset, n = e->resource.file_extent;
    return seq <= n && n - seq >= 0x38 && h(r + seq + 0x14) == 0x2c && h(r + seq + 0x16) == 1 &&
           !memcmp(r + seq + 0x2c, (const uint8_t[]){255, 255, 255, 255, 0, 0, 0, 0x58, 2, 0, 1, 0}, 12);
  }
  if (issuing && gh_r700_em24_recovery_binding(&m->b) && w(actor->bytes + 0x2f4) == 0x02030801u) {
    /* EM24's 254E20 landing emits one part-zero 58:2 at frame one.
     * Capture the same provider and resource as the 162C landing. */
    const uint8_t *p = actor->bytes, *r = m->b.resource;
    const size_t se = m->sequence_offset, n = m->b.resource_bytes;
    static const uint8_t literal[12] = {255, 255, 255, 255, 1, 0, 0, 0x58, 2, 0, 1, 0};
    return gh_enemy_r700_grenade_retained((const gh_enemy_actor *)(const void *)e) && m->bound &&
           m->complete && m->sequence_valid && !m->start_frame_bits && m->blend_frames == 3 &&
           p[0x17c3] <= 1 && m->flags == 2u * p[0x17c3] &&
           gh_actor_motion_matches_enemy_call(e, m, m->flags, 1, 0) && m->motion.offset == w(r + 0x1718) &&
           se == w(r + 0x171c) && !m->sequence_stage && m->sequence_effect_gate && (p[0x410] & 0x80) &&
           h(p + 0x3ae) == 1 && w(p + 0x3b0) == 0x258 && w(p + 0x3b4) == UINT32_MAX &&
           w(p + 0x3b8) == 0x100 && !memcmp(p + 0x41c, &m->sequence_time, 4) &&
           isfinite(m->sequence_time) && isfinite(m->sequence_window) && m->sequence_window > 0 &&
           m->sequence_time >= 1 && m->sequence_time < 1 + m->sequence_window && se <= n &&
           n - se >= 0x48 && !memcmp(r + se, "SEQ\0", 4) && w(r + se + 0x14) == 0x1003c &&
           r[se + 28] == 1 && !memcmp(r + se + 0x3c, literal, sizeof(literal));
  }
  if(gh_native_evade_dust_owner(model,actor))
    return !issuing||gh_native_evade_dust_record(model,actor)!=NULL;
  const int counter = gh_r605_em11_resource(&m->b), jump = gh_r600_reinforcement_binding(&m->b);
  if (!counter && !jump)
    return 0;
  if (!issuing)
    return 1;
  const uint8_t *p = actor->bytes;
  if (counter)
    return h(p + 0x2f4) == 0x901 && p[0x2f6] == 2 && !p[0x2f7] && gh_r605_em11_bound_air(m) &&
           !m->blend_frames && gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0xecc);
  /* 23FA88 publishes phase five after binding the MD0 landing row. */
  if (w(p + 0x2f4) == 0x57400u && w(p + 0x564) == 0x201)
    return m->blend_frames == 3 && !m->start_frame_bits && m->flags == 2u * p[0x17c3] &&
           gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) &&
           gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x10c);
  if (h(p + 0x2f4) != 0x7500 || p[0x2f6] < 1 || p[0x2f6] > 3 || p[0x2f7] || m->blend_frames != 3 ||
      m->start_frame_bits || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  const unsigned rows[] = {0x104, 0x10c, 0x110c, 0x1114};
  for (unsigned i = 0; i < 4; i++)
    if (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, rows[i]))
      return 1;
  return 0;
}
/* The released R300 carrier lands on MD4 row10C. Frame zero issues
 * 58:02 at part zero. Its captured serial can outlive the landing clip. */
static int r300_carrier_landing_source(const gh_actor_model *m, const gh_title_player_view *a, int issuing)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !a || !m->work || m->work->room != 0x300 || a != &e->object.view || !a->bytes ||
      a->size < 0x1978 || m != &e->initialize.model.model || m->root.bytes != a->bytes ||
      e->request.object_kind != 0x20b || e->request.dependency_kind != 0x204 ||
      e->request.dependency_flags != 1 || e->request.entry_number || e->request.appearance ||
      e->request.flags != 0x10000000u || e->initialize.model.occurrence != 4 || m->part_count != 30 ||
      e->resource.file_extent != 5366464u || !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) ||
      w(a->bytes + 0x564) != 0x22b || !gh_enemy_entry_model_has_registered_resource(m))
    return 0;
  if (!issuing)
    return 1;
  const gh_actor_motion *t = m->motion_owner;
  return t && t->b.model == m && t->b.resource == e->resource.bytes &&
         t->b.resource_bytes == e->resource.file_extent && w(a->bytes + 0x2f4) == 0x37500u &&
         !w(a->bytes + 0x6ec) && !w(a->bytes + 0x6f0) &&
         gh_actor_motion_matches_enemy_call(e, t, 0, 1, 0) && t->blend_frames == 3 && !t->flags &&
         t->motion.offset == w(t->b.resource + 0x10c) && t->sequence_offset == w(t->b.resource + 0x110) &&
         t->motion.frames == 16 && !t->sequence_time;
}
static int r206_jump_landing_source(const gh_actor_model *model, const gh_title_player_view *actor,
                                    int issuing)
{
  if(r300_carrier_landing_source(model,actor,issuing))return 1;
  if(native_jump_counter_landing_source(model,actor,issuing))return 1;
  if(r400_death_effect_owner(model,actor,issuing))return 1;
  if(r607_jump_landing_source(model,actor,issuing))return 1;
  if (!model || !actor || !actor->bytes || actor->size < 0x17c4 || !model->work ||
      model->work->room != 0x206 || !gh_enemy_entry_model_is_registered(model) ||
      !gh_enemy_entry_model_has_registered_resource(model))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  if (!e || actor != &e->object.view || model != &e->initialize.model.model ||
      model->root.bytes != actor->bytes ||
      !gh_enemy_stage2_is_cem00_entry(&e->request, model->work->room) || e->request.object_kind != 0x20c)
    return 0;
  const unsigned dep = e->request.dependency_kind;
  const int wall = dep == 0x201 || dep == 0x20c;
  if (dep == 0x21a) {
    if (!gh_enemy_entry_model_requests_weapon(model, 0x366))
      return 0;
  } else if (!wall && dep != 0x205)
    return 0;
  if (wall && (e->request.entry_number > 5 || e->request.appearance))
    return 0;
  if (!issuing)
    return 1;
  /* After the initial drop, 216760 reuses the 15C4 landing.
   * Issue against the current call and keep the existing live owner. */
  if (dep == 0x205 && w(actor->bytes + 0x2f4) == 0x70d00)
    return gh_r202_escort_evade_root(model, actor);
  const uint8_t *a = actor->bytes, *r = e->resource.bytes;
  const gh_actor_motion *m = model->motion_owner;
  const size_t row = dep == 0x201 ? 0x10c : dep == 0x20c ? 0x88c : dep == 0x205 ? 0x15c4 : 0x1114;
  return m && r && e->resource.file_extent >= row + 8 && w(a + 0x564) == dep &&
         (w(a + 0x2f4) == (wall ? 0x57400u : 0x37500u) ||
          (dep==0x205 && w(a+0x2f4)==0x57400 && w(a+0x16c4)==2 && e->request.appearance==6) ||
          (dep==0x21a && w(a+0x2f4)==0x57400) ||
          (dep==0x201 && w(a+0x2f4)==0x37500)) && a[0x1650] == e->request.appearance && !a[0x17c3] &&
         !h(a + 0x424) && !w(a + 0x6ec) && !w(a + 0x6f0) &&
         gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) && m->blend_frames == 3 && !m->flags &&
         m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4);
}

static int r303_partner_landing_source(const gh_actor_model *model,const gh_title_player_view *actor,int issuing)
{
 if(!model||!actor||!actor->bytes||actor->size<0x1898||
    !gh_enemy_entry_model_is_registered(model)||!gh_enemy_entry_model_has_registered_resource(model)||
    !model->enemy_entry||!model->work)return 0;
 const gh_enemy_entry *e=model->enemy_entry;const uint8_t *p=actor->bytes;
 if(!gh_enemy278_is_r303_partner(&e->request,model->work->room)||actor!=&e->object.view||
    model!=&e->initialize.model.model||model->root.bytes!=p||e->initialize.model.occurrence!=1||model->part_count!=29||
    w(p+0x1644)!=e->request.flags||w(p+0x1648)!=0x20f||w(p+0x164c)||p[0x1650]!=13||p[0x1651]!=1||
    w(p+0x564)!=0x20f||p[0x17c3]>1)return 0;
 if(!issuing)return 1;
 const gh_actor_motion *m=model->motion_owner;const uint8_t *r=e->resource.bytes;
 const size_t n=e->resource.file_extent;
 if(!m||m->b.model!=model||m->b.resource!=r||m->b.resource_bytes!=n||n<0xd70||
    !m->bound||!m->complete||!m->sequence_valid||m->motion.bytes!=r||m->motion.size!=n||
    m->motion.offset!=w(r+0xd68)||m->sequence_offset!=w(r+0xd6c)||
    (w(p+0x2f4)!=0x37b00&&w(p+0x2f4)!=0x47b00)||h(p+0x3ae)!=1||
    w(p+0x3b0)!=0x258||w(p+0x3b4)!=UINT32_MAX||w(p+0x3b8)!=0x100)return 0;
 const gh_actor_motion_invocation *call=&m->original_call;
 return call->complete&&!call->release_previous&&call->model==model&&call->work==model->work&&call->resource==r&&
    call->resource_bytes==n&&call->motion_offset==m->motion.offset&&call->candidate_offset==m->sequence_offset&&
    !call->start_frame_bits&&!m->start_frame_bits&&call->blend_frames==3&&m->blend_frames==3&&
    call->flags==m->flags&&m->flags==2u*p[0x17c3];
}

#include "game_effect_shield_wait.inc"

static gh_effect_status fail(gh_effect_create_call*c,uint32_t pc,gh_effect_status e){c->frontier=pc;return e;}
#ifdef GH_NATIVE_STARTUP_QA
/* Multiple EST guards report the same original call site. Keep the
 * source check and the actual request together without touching the row. */
static gh_effect_status fail_at_source(gh_effect_create_call *c,uint32_t pc,gh_effect_status e,
 const char *function,unsigned line)
{
 fprintf(stderr,"QA_EFFECT_CREATE_STOP {\"function\":\"%s\",\"line\":%u,\"pc\":\"%08X\","
   "\"status\":%u,\"stage\":%u,\"bank\":%u,\"index\":%u,\"row\":%u,\"count\":%u,\"positioned\":%u}\n",
   function,line,pc,(unsigned)e,c->stage,(unsigned)c->request.bank,(unsigned)c->request.index,
   c->row,c->count,(unsigned)c->configuration_positioned);
 return fail(c,pc,e);
}
#define fail(c,pc,e) fail_at_source((c),(pc),(e),__func__,__LINE__)
#endif
static void vf0(uint8_t*p){memset(p,0,12);ww(p+12,0x3f800000);}
static void identity(uint8_t*p){memset(p,0,64);for(unsigned i=0;i<4;i++)ww(p+20*i,0x3f800000);}
/*300458 memset guarantees the cold parentless2B5C20 path. 2B6420's local
 * scale1/angle0/position0 compose identity before GetWorld* and detach;
 *2B6400 invalidates90 again. No live cNode hierarchy is generalized here. */
static void construct_emitter_00302790(uint8_t*p){
 ww(p+0xf0,0x44b310);for(unsigned i=0;i<4;i++)ww(p+0x20+4*i,0x3f800000);vf0(p+0x30);vf0(p+0x40);vf0(p+0xa0);identity(p+0x50);identity(p+0xb0);ww(p+0x90,0);
 ww(p+0xf0,0x44fd58);for(unsigned i=0;i<4;i++){ww(p+0x1a0+4*i,0x3f800000);ww(p+0x1d0+4*i,0x3f800000);}vf0(p+0x1b0);vf0(p+0x1c0);ww(p+0x1e0,0x3f800000);p[0x1ec]=p[0x1ef]=0xff;vf0(p+0x200);ww(p+0x22c,0x3f800000);p[0x190]=0;
}
gh_effect_status gh_effect_create_begin(gh_effect_create_call*c,const gh_effect_create_request*r){if(!c||!r||(c->active&&!c->complete))return GH_EFFECT_ARGUMENT;*c=(gh_effect_create_call){.identity=c,.request=*r,.active=1};return GH_EFFECT_OK;}
static gh_effect_status create_stun_part4(gh_effect_create_call *c,const gh_title_player_view *actor,int32_t mode)
{
 const gh_effect_create_request request={.bank=0,.index=4,.actor=actor,.mode=mode,.selector=-1};
 gh_effect_status status=gh_effect_create_begin(c,&request);
 if(!status)c->configuration_part4_stun=1;
 return status;
}

gh_effect_status gh_effect_create_player_stun_part4_00306900(gh_effect_create_call *c,
 const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<0x300||actor->original_vtable214!=0x41d220||
    (w(actor->bytes+0x2fc)>>16)!=0x100)return GH_EFFECT_ARGUMENT;
 return create_stun_part4(c,actor,4);
}

static int r102_gate_guard_effect_actor(const gh_title_player_view *actor)
{
 return actor&&actor->bytes&&actor->size>0x1650&&actor->original_vtable214==0x4479c8&&
    (w(actor->bytes+0x2fc)>>16)==0x202&&w(actor->bytes+0x564)==0x200&&
    (w(actor->bytes+0x640)&0xffffu)==0x10&&!actor->bytes[0x1650];
}

/* The same original 268508 part4 stun request on the registered R102 EM03. */
static int r102_em03_stun_effect_actor(const gh_title_player_view *actor)
{
 const uint8_t *p=actor?actor->bytes:NULL;
 return p&&actor->size>=0x17cc+4&&actor->original_vtable214==0x4479c8&&
    (w(p+0x2fc)>>16)==0x202&&!p[0x1650]&&
    ((w(p+0x564)==0x203&&(w(p+0x640)&0xffffu)==8&&!w(p+0x16c4))||
     (w(p+0x564)==0x202&&(w(p+0x640)&0xffffu)==0x17&&w(p+0x16c4)==2));
}

/* 290770 unlinks the manager before the original physical owner dies.
 * Require the still-owned room registry and exact resource/model lifetime. */
static int r102_em03_stun_model_owner(const gh_actor_model *m,const gh_title_player_view *actor)
{
 if(!m||!r102_em03_stun_effect_actor(actor)||m->native_identity!=m||!m->bound||
    !m->parts_ready||!m->enemy_entry||m->root.bytes!=actor->bytes)return 0;
 const gh_enemy_entry *e=m->enemy_entry;
 if(m!=&e->initialize.model.model||actor->bytes!=e->object.view.bytes||!e->handle||
    e->request.object_kind!=0x202||
    !((e->request.dependency_kind==0x203&&e->request.entry_number==8)||
      (e->request.dependency_kind==0x202&&e->request.entry_number==0x17))||
    e->request.appearance||e->request.dependency_flags||
    (e->request.dependency_kind==0x202&&e->request.flags)||
    m->pools!=e->b.pools||m->work!=e->b.work||e->initialize.model.resource!=e->resource.bytes||
    !e->resource.file_extent_known||e->resource.file_extent>e->resource.size)return 0;
 void *registered=NULL;
 return !gh_room_object_lookup(e->b.pools,e->handle,GH_ROOM_OBJECT_ENEMY,e,&registered)&&
    registered==&e->object;
}

static int r101_side_em00_effect_actor(const gh_title_player_view *actor)
{
 const uint8_t *p=actor?actor->bytes:NULL;
 return p&&actor->size>0x1650&&actor->original_vtable214==0x4479c8&&
    (w(p+0x2fc)>>16)==0x202&&w(p+0x564)==0x200&&p[0x1650]==6&&
    ((w(p+0x640)&0xffffu)==0x16||(w(p+0x640)&0xffffu)==0x18);
}

static int r101_side_em03_effect_actor(const gh_title_player_view *actor)
{
 const uint8_t *p=actor?actor->bytes:NULL;
 return p&&actor->size>0x1650&&actor->original_vtable214==0x4479c8&&
    (w(p+0x2fc)>>16)==0x202&&w(p+0x564)==0x203&&p[0x1650]==6&&
    ((w(p+0x640)&0xffffu)==0x20||(w(p+0x640)&0xffffu)==0x28);
}

/* Targeted R102 EM0A that uses the same authored part-zero ground effect. */
static int r102_gate_em0a_ground_actor(const gh_title_player_view *actor)
{
 const uint8_t *p=actor?actor->bytes:NULL;
 if(!p||actor->size<=0x1650||actor->original_vtable214!=0x4479c8||
    (w(p+0x2fc)>>16)!=0x202||w(p+0x564)!=0x20a||(w(p+0x640)&0xffffu)!=2||
    p[0x1650]!=5)return 0;
 return p[0x2f4]==2||(p[0x2f4]==1&&p[0x2f5]==8&&p[0x2f6]==3&&p[0x2f7]==2);
}

static int r102_em03_death_actor(const gh_title_player_view *actor)
{
 const uint8_t *p=actor?actor->bytes:NULL;
 return p&&actor->size>0x1650&&actor->original_vtable214==0x4479c8&&
    (w(p+0x2fc)>>16)==0x202&&
    ((w(p+0x564)==0x203&&(w(p+0x640)&0xffffu)==8)||
     (actor->size>=0x17b8&&w(p+0x564)==0x202&&(w(p+0x640)&0xffffu)==0x17&&
      w(p+0x16c4)==2&&!(w(p+0x548)>>16)&&w(p+0x17b4)==3))&&
    !p[0x1650]&&p[0x2f4]==2;
}

static int r101_wave4_em27_actor(const gh_title_player_view *actor);

gh_effect_status gh_effect_create_em00_stun_part4_00306900(gh_effect_create_call *c,
 const gh_title_player_view *actor)
{
 if(!r102_gate_guard_effect_actor(actor)&&!r102_em03_stun_effect_actor(actor)&&!r101_side_em00_effect_actor(actor)&&!r101_wave4_em27_actor(actor))return GH_EFFECT_ARGUMENT;
 return create_stun_part4(c,actor,3);
}

gh_effect_status gh_effect_create_em0a_stun_part4_00306900(gh_effect_create_call *c,
 const gh_title_player_view *actor)
{
 if(!r103_em0a_effect_actor(actor))return GH_EFFECT_ARGUMENT;
 return create_stun_part4(c,actor,3);
}

static int registered_md2_stun_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 return gh_enemy_entry_model_has_registered_resource(model)&&registered_em0a_owner(model,actor);
}

static int r103_pincer_boss(const gh_title_player_view *);

/* 268508 uses part 4 and 2515DC uses the root. Both emitters can
 * outlive the motion that created them. Check the live owner here. */
static int registered_twin_effect_actor(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!model||!model->work||model->work->room!=0x103||!r103_pincer_boss(actor)||
    !gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 return actor==&entry->object.view&&entry->request.entry_number<2&&
    gh_enemy204_is_r103_entry(&entry->request,model->work->room)&&
    model->part_count>4&&model->part_count==model->parts_allocated;
}

/* The long attack, 253DE8 fall and 58:2 dust keep their registered
 * skeleton after the originating Take or motion has been replaced. */
static int linked_md0_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(gh_enemy_entry_model_is_r103_balcony(model)||gh_enemy_entry_model_is_r101_gate_guard(model))
    return actor==&model->enemy_entry->object.view;
 if(gh_effect_registered_r101_em27_short_owner(model,actor))return 1;
 if(gh_enemy_entry_model_is_r101_wave4(model))return actor==&model->enemy_entry->object.view;
 return gh_enemy_entry_model_is_placed_em27(model)&&actor==&model->enemy_entry->object.view&&
    actor->size>0x1650&&w(actor->bytes+0x564)==0x227;
}

static int r105_stun_contact(const uint8_t *p)
{
 const unsigned power=w(p+0x17b4);
 if(power==12)return 1;
 return (power==3||power==4||power==6)&&h(p+0x54a)&&
    w(p+0x17ac)==h(p+0x54a)+power&&w(p+0x17ac)<=h(p+0x548)&&p[0x17b8]==2;
}

/* A final particle can outlive the 268508 release flag. Resolve the
 * exact registered actor and its allocated part array for every lookup. */
static int street_stun_model(const gh_actor_model *model,const gh_title_player_view *actor)
{
 return model&&model->work&&model->work->room==0x102&&model->enemy_entry&&
    model==&model->enemy_entry->initialize.model.model&&model->motion_owner&&
    gh_registered_exchanged_pickup_owner(model->enemy_entry,model->motion_owner)&&
    actor==&model->enemy_entry->object.view&&actor->size>=0x17d0&&
    model->root.bytes==actor->bytes&&model->part_count>4&&
    model->part_count==model->parts_allocated;
}

/* 268508 can issue another marker after the 258290 drop. The unarmed
 * invocation is already on a sampled 24DC38 recoil, before bit 80. */
static int street_stun_recoil(const gh_actor_model *model,const uint8_t *p)
{
 const gh_actor_motion *m=model->motion_owner;
 const gh_actor_motion_invocation *c=&m->original_call;
 const gh_object_view *r=&model->enemy_entry->resource;
 float timer;memcpy(&timer,p+0x17cc,4);
 if(w(p+0x2f4)!=0x10101||w(p+0x16d4)!=0x08000000||p[0x17b8]!=2||
    p[0x17c3]>1||w(p+0x6ec)||!isfinite(timer)||timer<=0||!m->bound||!m->sequence_valid||
    !m->complete||m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent||
    m->start_frame_bits||m->blend_frames!=2||m->flags!=2u*p[0x17c3]||
    !c->complete||!c->release_previous||c->model!=model||c->work!=model->work||
    c->resource!=r->bytes||c->resource_bytes!=r->file_extent||c->start_frame_bits||
    c->blend_frames!=2||c->flags!=2u*p[0x17c3]||c->motion_offset!=m->motion.offset||
    c->candidate_offset!=m->sequence_offset)return 0;
 for(unsigned row=0x2e0;row<=0x2e8;row+=8)
    if(w(r->bytes+row)==m->motion.offset&&w(r->bytes+row+4)==m->sequence_offset)return 1;
 return 0;
}

static int registered_card_stun_actor(const gh_actor_model *model,const gh_title_player_view *actor)
{
 /* The marker remains attached after the damage ledger is replaced.
  * Its identity comes from the live registered part, like the twin's. */
 return (gh_effect_registered_r101_em27_short_owner(model,actor)||
    (model&&model->work&&model->work->room==0x101&&model->motion_owner&&
     (gh_enemy_entry_model_is_placed_em27(model)||gh_enemy_entry_model_is_r101_wave4(model))&&
     actor==&model->enemy_entry->object.view&&actor->size>=0x17d0&&
     actor->bytes==model->root.bytes&&w(actor->bytes+0x564)==0x227&&
     gh_enemy_entry_has_exchange_item(model->enemy_entry)&&
     ((w(actor->bytes+0x16d0)&0x80u)||(street_stun_recoil(model,actor->bytes)&&
       h(actor->bytes+0x54a)&&w(actor->bytes+0x17ac)<=h(actor->bytes+0x548)&&
       ((w(actor->bytes+0x17b4)==5&&w(actor->bytes+0x17ac)==h(actor->bytes+0x54a)+5u)||
        (w(actor->bytes+0x17b4)==12&&!actor->bytes[0x622]&&
         (w(actor->bytes+0x17ac)==h(actor->bytes+0x54a)+24u||
          (gh_enemy_entry_model_is_r101_wave4(model)&&w(actor->bytes+0x17ac)==h(actor->bytes+0x54a)+12u)))))))||
    (gh_enemy_entry_model_is_r103_balcony(model)&&actor==&model->enemy_entry->object.view)||
    /* 258290 drops OM363 before the stun marker is released. Its part
     * still belongs to the same registered MD0, independent of the OM. */
    (street_stun_model(model,actor)&&
     ((w(actor->bytes+0x16d0)&0x80u)||((gh_registered_em27_room363(model,NULL)||street_stun_recoil(model,actor->bytes))&&
       w(actor->bytes+0x17b4)==12&&h(actor->bytes+0x54a)&&
       w(actor->bytes+0x17ac)==h(actor->bytes+0x54a)+12u&&w(actor->bytes+0x17ac)<=h(actor->bytes+0x548))))||
    (gh_enemy_entry_model_is_r105_em27(model)&&actor==&model->enemy_entry->object.view&&
     actor->size>=0x17d0&&gh_enemy_entry_has_exchange_item(model->enemy_entry)&&r105_stun_contact(actor->bytes)))&&model->part_count>4&&
    model->part_count==model->parts_allocated;
}

/* 26854C uses the live child's part 4, including after parent retirement. */
static int registered_transform_stun_actor(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!model||!model->enemy_entry||actor!=&model->enemy_entry->object.view||
    model!=&model->enemy_entry->initialize.model.model||!actor->bytes||actor->size<0x17d0||
    model->root.bytes!=actor->bytes||model->work!=model->enemy_entry->b.work||
    model->part_count<=4||model->part_count!=model->parts_allocated)return 0;
 return w(actor->bytes+0x564)==0x220&&h(actor->bytes+0x2fe)==0x220&&
    h(actor->bytes+0x640)==0xff&&gh_enemy_entry_has_registered_transform_resource(model->enemy_entry);
}

#include "game_actor_motion_em26_32.h"
int gh_effect_registered_em26_stun_owner(const gh_actor_model *model, const gh_title_player_view *actor)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || actor != &e->object.view || !actor->bytes || model != &e->initialize.model.model ||
      model->root.bytes != actor->bytes || model->root.alias_f0 != actor->alias_f0 ||
      model->part_count != 31 || model->parts_allocated != 31 || m->b.model != model ||
      m->b.work != model->work || e->b.work != model->work || e->request.dependency_kind != 0x226 ||
      w(actor->bytes + 0x564) != 0x226 || actor->original_vtable214 != 0x4479c8 ||
      w(actor->bytes + 0x214) != 0x4479c8)
    return 0;
  if (gh_r701_em26_resource(&m->b) || gh_r700_wave_owner(&m->b, 1))
    return 1;
  /* A marker's already-published parts survive290770 until physical
  * retirement. Authenticate this same marked EM1D MD2 source epoch. */
  return model->work && model->work->room == 0x701 && e->request.object_kind == 0x21d &&
         !e->request.dependency_flags && (e->request.appearance == 0 || e->request.appearance == 17) &&
         gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) && e->resource.kind == 0x21d &&
         e->resource.file_extent_known && e->resource.file_extent == 5155392u &&
         e->initialize.model.occurrence == 2 && gh_enemy_entry_model_has_marked_resource(model) &&
         m->b.resource == e->resource.bytes && m->b.resource_bytes == e->resource.file_extent &&
         !m->b.borrowed_resource_owner && !m->b.borrowed_resource_entry && !m->b.borrowed_resource_pools &&
         !m->b.borrowed_resource_handle && !m->b.borrowed_resource_snapshot_known &&
         w(actor->bytes + 0x1648) == 0x226 && !w(actor->bytes + 0x164c) &&
         h(actor->bytes + 0x640) == e->request.entry_number &&
         actor->bytes[0x1650] == e->request.appearance && actor->bytes[0x1651] == e->request.entry_number;
}
/* Native R700 EM76 owns a separate MD0/33-part model. The original
 * 268508 marker retains that same registered or marked resource after its
 * hurt C1, timer, HP and manager publication have changed. */
int gh_effect_registered_native276_stun_owner(const gh_actor_model *model,
                                              const gh_title_player_view *actor)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !actor || !actor->bytes || actor->size < 0x1978 || model->native_identity != model ||
      model != &e->initialize.model.model || !model->work || model->work->room != 0x700 ||
      e->b.work != model->work || model->pools != e->b.pools || model->root.bytes != actor->bytes ||
      actor->bytes != e->object.view.bytes || actor->alias_f0 != e->object.view.alias_f0 ||
      model->root.alias_f0 != actor->alias_f0 || !model->bound || !model->parts_ready ||
      model->part_count != 33 || model->parts_allocated != 33 || e->initialize.model.occurrence ||
      !(gh_enemy_entry_model_has_registered_resource(model) ||
        gh_enemy_entry_model_has_marked_resource(model)) ||
      !e->resource.file_extent_known || e->resource.kind != 0x276 || e->resource.file_extent != 5777856u ||
      e->resource.file_extent > e->resource.size || e->initialize.model.resource != e->resource.bytes ||
      m->b.model != model || m->b.work != model->work || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known)
    return 0;
  const gh_late_boss *profile = gh_late_boss_placement(&e->request, model->work->room);
  const uint8_t *p = actor->bytes;
  void *registered = NULL;
  return profile && profile->dependency == 0x276 &&
         !gh_room_object_lookup(e->b.pools, e->handle, GH_ROOM_OBJECT_ENEMY, e, &registered) &&
         registered == &e->object && actor->original_vtable214 == 0x4479c8 && w(p + 0x214) == 0x4479c8 &&
         h(p + 0x2fe) == 0x276 && w(p + 0x564) == 0x276 && w(p + 0x1644) == profile->flags &&
         w(p + 0x1648) == 0x276 && !w(p + 0x164c) && h(p + 0x640) == profile->stamp &&
         p[0x1650] == profile->appearance && p[0x1651] == profile->stamp &&
         w(p + 0x118) == profile->scale && !memcmp(p + 0x17b8, profile->selectors, 6);
}
/* Shared captured CORE04 lifecycle; each owner retains its independent
 * physical resource certificate, never a logical kind-only alias. */
static int r103_wave_ground_owner(const gh_actor_model *);

int gh_effect_r103_md1_stun_owner(const gh_actor_model *model, const gh_title_player_view *actor)
{
  if (!model || !model->work || model->work->room != 0x103 || !actor || !actor->bytes ||
      actor->size < 0x17d0 || model->root.bytes != actor->bytes || !model->motion_owner ||
      !r103_wave_ground_owner(model) || !registered_enemy_resource_owner(model, actor))
    return 0;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = actor->bytes;
  return e->request.dependency_kind == 0x203 && model == &e->initialize.model.model &&
         model->motion_owner->b.model == model &&
         gh_actor_motion_registered_arena_deflect(&model->motion_owner->b) && h(p + 0x2fe) == 0x204 &&
         w(p + 0x564) == 0x203 && w(p + 0x1648) == 0x203 && !w(p + 0x164c) &&
         h(p + 0x640) == e->request.entry_number && p[0x1650] == e->request.appearance &&
         p[0x1651] == e->request.entry_number;
}

static int registered_typed_stun_owner(const gh_actor_model *model, const gh_title_player_view *actor)
{
  return gh_effect_r103_md1_stun_owner(model, actor) ||
         gh_effect_registered_em26_stun_owner(model, actor) ||
         gh_effect_registered_native276_stun_owner(model, actor);
}
static int registered_stun_actor(const gh_actor_model *model,const gh_title_player_view *actor)
{
 return registered_typed_stun_owner(model,actor)||
    registered_md2_stun_owner(model,actor)||registered_twin_effect_actor(model,actor)||
    registered_card_stun_actor(model,actor)||registered_transform_stun_actor(model,actor);
}

static gh_effect_status create_registered_stun_part4(gh_effect_create_call *c,
 const gh_title_player_view *actor,const gh_actor_model *model)
{
 gh_effect_status status=create_stun_part4(c,actor,3);
 if(!status)c->configuration_model=model;
 return status;
}

/* 268508 creates the marker on the paid hurt sample. The actor may
 * change C1 or die while its effect still holds the original owner. */
gh_effect_status gh_effect_create_r103_md1_stun_part4(gh_effect_create_call *c,
                                                      const gh_title_player_view *actor,
                                                      const gh_actor_model *model)
{
  if (!gh_effect_r103_md1_stun_owner(model, actor))
    return GH_EFFECT_UNSUPPORTED;
  const uint8_t *p = actor->bytes;
  const gh_actor_motion *m = model->motion_owner;
  if ((int16_t)h(p + 0x54a) <= 0 || w(p + 0x2f4) != 0x10001u || w(p + 0x17b4) != 3 ||
      w(p + 0x17ac) != h(p + 0x54a) + 3u || w(p + 0x17ac) > h(p + 0x548) || p[0x17c3] > 1 ||
      m->blend_frames != 2 || m->start_frame_bits ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2u * p[0x17c3], 1, 0))
    return GH_EFFECT_UNSUPPORTED;
  for (unsigned row = 0x774; row <= 0x77c; row += 8)
    if (m->motion.offset == w(m->b.resource + row) && m->sequence_offset == w(m->b.resource + row + 4))
      return create_registered_stun_part4(c, actor, model);
  return GH_EFFECT_UNSUPPORTED;
}

gh_effect_status gh_effect_create_registered_boss_stun_part4_00306900(gh_effect_create_call *c,
 const gh_title_player_view *actor,const gh_actor_model *model)
{
 if(!registered_twin_effect_actor(model,actor))return GH_EFFECT_UNSUPPORTED;
 return create_registered_stun_part4(c,actor,model);
}

gh_effect_status gh_effect_create_registered_transform_stun_part4_00306900(gh_effect_create_call *c,
 const gh_title_player_view *actor,const gh_actor_model *model)
{
 if(!registered_transform_stun_actor(model,actor))return GH_EFFECT_UNSUPPORTED;
 return create_registered_stun_part4(c,actor,model);
}

gh_effect_status gh_effect_create_registered_card_stun_part4_00306900(gh_effect_create_call *c,
 const gh_title_player_view *actor,const gh_actor_model *model)
{
 if(!registered_card_stun_actor(model,actor))return GH_EFFECT_UNSUPPORTED;
 return create_registered_stun_part4(c,actor,model);
}

static int registered_stun_request(const gh_effect_create_call *c,const gh_actor_model *model)
{
 const gh_effect_create_request *r=&c->request;
 return !r->bank&&r->index==4&&r->mode==3&&r->selector==-1&&
    registered_stun_actor(model,r->actor);
}

gh_effect_status gh_effect_create_registered_em26_stun_part4_00306900(gh_effect_create_call *c,
                                                                      const gh_title_player_view *actor,
                                                                      const gh_actor_model *model)
{
  if (!gh_effect_registered_em26_stun_owner(model, actor) || (int16_t)h(actor->bytes + 0x54a) <= 0)
    return GH_EFFECT_UNSUPPORTED;
  float timer;
  memcpy(&timer, actor->bytes + 0x17cc, 4);
  if (!isfinite(timer) || !(timer > 0))
    return GH_EFFECT_UNSUPPORTED;
  return create_registered_stun_part4(c, actor, model);
}

gh_effect_status gh_effect_create_registered_native276_stun_part4_00306900(
    gh_effect_create_call *c, const gh_title_player_view *actor, const gh_actor_model *model)
{
  if (!gh_effect_registered_native276_stun_owner(model, actor) || !gh_late_take_profile(model) ||
      !gh_r700_native19_paid(actor->bytes) || h(actor->bytes + 0x2f4) != 0x101 || actor->bytes[0x2f7])
    return GH_EFFECT_UNSUPPORTED;
  float timer;
  memcpy(&timer, actor->bytes + 0x17cc, 4);
  const unsigned row = gh_r700_native_own_call_row(model->motion_owner);
  if (!isfinite(timer) || !(timer > 0) ||
      !((actor->bytes[0x2f6] == 1 && row == 0x2364) || (actor->bytes[0x2f6] == 3 && row == 0x236c)))
    return GH_EFFECT_UNSUPPORTED;
  return create_registered_stun_part4(c, actor, model);
}

gh_effect_status gh_effect_create_registered_em0a_stun_part4_00306900(gh_effect_create_call *c,
 const gh_title_player_view *actor,const gh_actor_model *model)
{
 if(!registered_md2_stun_owner(model,actor))return GH_EFFECT_UNSUPPORTED;
 return create_registered_stun_part4(c,actor,model);
}

int gh_effect_player_stun_row(gh_effect_view record)
{
 if(!record.bytes||record.size!=0x2f0)return 0;
 const uint8_t *row=record.bytes;
 return row[0xbe]==0xff&&!row[0x128]&&!row[0x136]&&
   ((row[0x133]==0&&w(row+4)==0x00e00000u)||(row[0x133]==9&&w(row+4)==0x00e01000u));
}

gh_effect_status gh_effect_create_enemy_death_part0_00306900(gh_effect_create_call *c,
 const gh_title_player_view *actor,int32_t mode)
{
 if(!actor||mode!=-1)return GH_EFFECT_ARGUMENT;
 const gh_effect_create_request request={.bank=0x58,.index=2,.actor=actor,.mode=mode,.selector=-1};
 gh_effect_status status=gh_effect_create_begin(c,&request);
 if(!status)c->configuration_death_part_zero=1;
 return status;
}

static int r104_charge_actor(const gh_title_player_view *actor);

static int r100_stamp10_recoil_owner(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<0x17b8||actor->original_vtable214!=0x4479c8)
  return 0;
 const uint8_t *p=actor->bytes;
 const unsigned state=w(p+0x2f4)&0xffffu;
 return (w(p+0x2fc)>>16)==0x202&&w(p+0x564)==0x200&&(w(p+0x640)&0xffffu)==10&&
    p[0x1650]==5&&w(p+0x16c4)==6&&w(p+0x17b4)==80&&!(w(p+0x548)>>16)&&
    (state==0x0301||state==0x0401||state==0x0102||state==0x0202);
}

static int r200_shockwave_actor(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<0x17b8||actor->original_vtable214!=0x4479c8)return 0;
 const uint8_t *p=actor->bytes;
 return (w(p+0x2fc)>>16)==0x201&&w(p+0x564)==0x21a&&
    !(w(p+0x640)&0xffffu)&&!p[0x1650]&&w(p+0x17b4)==80;
}

/* 24FFFC/250018 publish on the just-bound flight C1. A retained emitter
 * still belongs to that registered transform after the motion changes. */
static int transform_recoil_effect_owner(const gh_actor_model *model,
 const gh_title_player_view *actor,int creating)
{
 if(!model||!actor||!model->enemy_entry||actor!=&model->enemy_entry->object.view||
    !gh_enemy_entry_has_registered_transform_resource(model->enemy_entry)||
    model!=&model->enemy_entry->initialize.model.model||model->root.bytes!=actor->bytes)return 0;
 if(!creating)return 1;
 return w(actor->bytes+0x2f4)==0x0301&&w(actor->bytes+0x17b4)==80&&
    gh_actor_motion_bound_transform_recoil(model->motion_owner,0);
}

/* The 204 wall emitters stay on the registered body after C1 advances. */
static int registered_arena_wall_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!model||!model->work||model->work->room!=0x103||!actor||!actor->bytes||
    actor->size<0x17c4||model->root.bytes!=actor->bytes||
    !gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 const uint32_t kind=w(actor->bytes+0x564);
 return actor==&entry->object.view&&actor->bytes[0x1650]==24&&
    (kind==0x200||kind==0x203)&&entry->request.dependency_kind==kind&&
    gh_enemy204_is_r103_entry(&entry->request,model->work->room)&&
    !actor->bytes[0x54a]&&!actor->bytes[0x54b]&&w(actor->bytes+0x17b4)==80;
}

static int registered_r104_wall_owner(const gh_actor_model *m,const gh_title_player_view *actor)
{
 if(!m||!m->work||!actor||!gh_enemy_entry_model_has_registered_resource(m)||
    actor!=&m->enemy_entry->object.view||m->root.bytes!=actor->bytes)return 0;
 return gh_enemy203_is_r104_entry(&m->enemy_entry->request,m->work->room)&&
    m==&m->enemy_entry->initialize.model.model;
}

static int street_md2_root_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 return model&&model->work&&model->work->room==0x101&&actor&&actor->bytes&&actor->size>=0x17c4&&
    model->root.bytes==actor->bytes&&gh_enemy_entry_model_has_registered_resource(model)&&
    actor==&model->enemy_entry->object.view&&model->enemy_entry->request.dependency_kind==0x20a&&
    w(actor->bytes+0x564)==0x20a&&!h(actor->bytes+0x54a)&&w(actor->bytes+0x17b4)==5&&
    w(actor->bytes+0x17ac)&&w(actor->bytes+0x17ac)<=5;
}

#include "game_actor_motion_late19_recoil.h"
static int late19_wall_effect_owner(const gh_actor_model *m, const gh_title_player_view *actor)
{
  return m && actor && m->enemy_entry && actor == &m->enemy_entry->object.view &&
         m->root.bytes == actor->bytes && m->motion_owner &&
         gh_enemy_entry_model_has_registered_resource(m) &&
         (gh_r804_entry_binding(&m->motion_owner->b) || gh_em1f_recoil_effect_resource(m)) &&
         !h(actor->bytes + 0x54a);
}
/* 2515DC and 2519DC bind the actor's own C1. The first face uses the
 * four root emitters of 58:1, while the other face and landings use 58:2. */
#include "game_actor_motion_r702_take19_wall.h"
#include "game_actor_motion_r702_lethal19_death.h"
#include "game_actor_motion_r702_armed_body_death.h"
/*25E790's1760/1768 death touches down in0002 phase one. Capture
 * the real released C1 and retain its existing generation lifetime proof. */
static int r702_body_death_root_birth(const gh_actor_model *model, const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  /*443AC0[228-205] selects338/340 after the real Give2E lethal
   * receipt and OM361 release. Its SEQ issues the same part-zero58:02
   * while0002 is in phase one; retain its source just like1760/1338.
   * The bound-death certificate includes the registered armed EMS, exact
   * native C1, completed invocation and immutable depleted-body receipt. */
  /* 25E790 also emits 58:02 when a falling actor kills another MD0.
   * The impact ledger distinguishes it from a player Take19. */
  if (m && m->b.model == model &&
      ((gh_r802_take19_binding(&m->b)&&model->enemy_entry->request.dependency_kind==0x23a)||
       gh_r702_plain_binding(&m->b)) && actor == &model->enemy_entry->object.view &&
      actor->size >= 0x1978 && w(actor->bytes + 0x2f4) == 0x10002u && !h(actor->bytes + 0x54a) &&
      gh_enemy_r702_body_retained((const gh_enemy_actor *)model->enemy_entry) && !m->start_frame_bits &&
      m->blend_frames == 5 && m->flags == 2u * actor->bytes[0x17c3] &&
      gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0) &&
      (gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x338) ||
       gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x340)))
    return 1;
  if (m && m->b.model == model && model->enemy_entry && actor &&
      actor == &model->enemy_entry->object.view && model->root.bytes == actor->bytes &&
      actor->size >= 0x1978 && w(actor->bytes + 0x2f4) == 0x10002u && gh_r702_armed_body_bound_death(m))
    return 1;
  if (!m || m->b.model != model ||
      (!gh_r506_native_resource(&m->b) && !gh_r702_md2_binding(&m->b) && !gh_r702_em24_binding(&m->b) &&
       !(gh_r702_em25_binding(&m->b) &&
         (model->enemy_entry->request.entry_number == 1 || model->enemy_entry->request.entry_number == 4 ||
          model->enemy_entry->request.entry_number == 7 ||
          model->enemy_entry->request.entry_number == 10))) ||
      actor != &model->enemy_entry->object.view || model->root.bytes != actor->bytes ||
      w(actor->bytes + 0x2f4) != 0x10002u || m->flags != 2u * actor->bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0))
    return 0;
  return gh_r702_body_death_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                       m->blend_frames, m->flags);
}
static int transform_root_source(const gh_actor_model *model,const gh_effect_create_request *request)
{
 if(!request||request->bank!=0x58||request->mode!=-1||request->selector!=-1||!model)return 0;
 const gh_actor_motion *motion=model->motion_owner;
 if((motion&&motion->b.model==model&&gh_r102_wall_bound(motion)&&
     request->actor==&model->enemy_entry->object.view)||
    (motion&&motion->b.model==model&&gh_r702_19_bound_wall(motion)&&
     request->actor==&model->enemy_entry->object.view)||
    (late19_wall_effect_owner(model,request->actor)&&motion&&motion->b.model==model&&gh_late19_bound_wall(motion))||
    (street_md2_root_owner(model,request->actor)&&motion&&motion->b.model==model&&
     gh_actor_motion_registered_em0a_wall_clip(&motion->b,motion->motion.offset,motion->sequence_offset))||
    (registered_md1_recoil_owner(model,request->actor)&&gh_actor_motion_bound_md1_wall(motion))||
    (north_recoil_owner(model,request->actor,0)&&motion&&motion->b.model==model&&
     gh_actor_motion_bound_em27_wall(motion))||
    (registered_twin_effect_actor(model,request->actor)&&motion&&motion->b.model==model&&
     gh_actor_motion_bound_twin_wall(motion))||
    (registered_r104_wall_owner(model,request->actor)&&motion&&motion->b.model==model&&
     gh_actor_motion_bound_r104_wall(motion))||
    (registered_arena_wall_owner(model,request->actor)&&motion&&motion->b.model==model&&
     gh_actor_motion_bound_arena_wall(motion))){
  const uint8_t *root=model->root.bytes;
  /*Both20F/226 faces author58:1 in E74/E94; recovery E7C/E9C
   *authors58:2. Do not substitute the default back-face58:2. */
  if (gh_r700_em26_take19_resource(&motion->b))
    return (root[0x2f6] == 3 || root[0x2f6] == 5) && request->index == (root[0x2f6] == 3 ? 1u : 2u);
  return (root[0x2f6]==3||root[0x2f6]==5)&&request->index==(root[0x2f6]==3&&!root[0x2f7]?1u:2u);
 }
 if(!transform_recoil_effect_owner(model,request->actor,0))return 0;
 const uint8_t *p=request->actor->bytes;
 /* 253DE8 also queues the 5E0 landing on a critical 1C28 hit.
  * At the shared interval 20C the actor already selected 1401. */
 if(w(p+0x17b4)==24)return request->index==2&&gh_enemy_entry_r101_devil_matches(model->enemy_entry,p)&&
    w(p+0x2f4)==0x1401&&h(p+0x3ac)==0x20c&&h(p+0x54a)&&w(p+0x17ac)==h(p+0x54a)+24u&&
    w(p+0x17ac)<=h(p+0x548)&&gh_actor_motion_bound_transform_fall(motion);
 if(w(p+0x17b4)==12)return request->index==2&&
    (w(p+0x2f4)==0x020901?gh_actor_motion_bound_transform_air(motion,1):
     gh_actor_motion_bound_transform_fall(motion));
 if(w(p+0x17b4)!=80)return 0;
 if(gh_actor_motion_bound_transform_wall(motion,0))
  return request->index==(motion->sequence_offset==w(motion->b.resource+0x57c)?1u:2u);
 return request->index==2&&(gh_actor_motion_bound_transform_wall(motion,1)||
    gh_actor_motion_bound_transform_recoil(motion,1));
}

gh_effect_status gh_effect_create_transform_part0_00306900(gh_effect_create_call *c,
 const gh_effect_create_request *request,const gh_actor_model *model)
{
 if(!transform_root_source(model,request))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_create_begin(c,request);
 if(!status)c->configuration_death_part_zero=3;
 return status;
}

static int transform_root_row(const uint8_t *r,unsigned index,unsigned i)
{
 static const uint8_t seeds[4]={2,14,31,1};
 if(!r||r[0xbe]||r[0x128]||r[0x136])return 0;
 if(index==2)return !i&&w(r)==0x1e3e8010u&&w(r+4)==0x00c00000u&&
    r[0x133]==0x1a&&r[0x28e]==16;
 return index==1&&i<4&&w(r)==(i==2?0x1efe0010u:0x1efe8010u)&&
    w(r+4)==(i?0x00c00000u:0x00e00000u)&&!r[0x133]&&r[0x28e]==seeds[i];
}

/* Emitters already issued from the attack continue to follow the same
 * registered MD0 after the landing has replaced the flight clip. */
static int north_recoil_owner(const gh_actor_model *model,const gh_title_player_view *actor,int issuing)
{
 if(!model||!model->work||model->work->room!=0x101||!gh_enemy_entry_model_is_placed_em27(model)||
    actor!=&model->enemy_entry->object.view||!gh_enemy_entry_has_exchange_item(model->enemy_entry))return 0;
 return !issuing||(model->motion_owner&&model->motion_owner->b.model==model&&
    gh_actor_motion_bound_em27_recoil(model->motion_owner));
}

/* 24FFAC binds one of the 9F8/A00/A08 pairs before 24FFF8 and
 * 250014 issue CORE58:04/08. Capture this depleted Give2A/5 birth.
 * The published EST continues to belong to that resource after AI changes. */
static int r103_md2_exhaustion_recoil_birth(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!model||!model->work||model->work->room!=0x103||
    !gh_effect_registered_em0a_charge_owner(model,actor)||actor->size<0x17c4)return 0;
 const uint8_t *p=actor->bytes;const gh_actor_motion *m=model->motion_owner;
 const gh_enemy_entry *e=model->enemy_entry;const gh_object_view *r=&e->resource;
 if(w(p+0x2f4)!=0x301||h(p+0x54a)||w(p+0x17b4)!=5||!w(p+0x17ac)||w(p+0x17ac)>5||
    p[0x17c3]>1||r->file_extent<0xa10||!gh_actor_motion_matches_enemy_call(e,m,2,1,0)||
    !gh_actor_motion_registered_em0a_recoil(&m->b)||m->step_stage||m->sequence_stage||m->sequence_pending||
    m->blend_frames!=2||m->flags!=2u*p[0x17c3])return 0;
 for(size_t row=0x9f8;row<=0xa08;row+=8)
  if(m->motion.offset==w(r->bytes+row)&&m->sequence_offset==w(r->bytes+row+4))return 1;
 return 0;
}
#include "game_actor_motion_r804_recoil.h"
#include "game_actor_motion_late19_death.h"
#include "game_actor_motion_r703_recoil.h"
#include "game_actor_motion_r702_lethal19.h"
#include "game_actor_motion_r702_take19_wall.h"
static int r804_recoil_effect_birth(const gh_actor_model *model, const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || m->b.model != model || !actor || model->root.bytes != actor->bytes ||
      (!gh_r804_lethal_recoil_binding(&m->b) && !gh_em1f_recoil_binding(&m->b) &&
       !gh_stage7_take19_owner(&m->b)) ||
      actor->bytes[0x2f6] || !model->parts_ready || !model->part_count ||
      model->part_count != model->parts_allocated || !m->bound || !m->complete || !m->sequence_valid ||
      !m->original_call.complete || !m->original_call.release_previous || m->original_call.model != model ||
      m->original_call.motion_offset != m->motion.offset ||
      m->original_call.candidate_offset != m->sequence_offset ||
      m->original_call.resource != m->b.resource ||
      m->original_call.resource_bytes != m->b.resource_bytes ||
      m->original_call.start_frame_bits != m->start_frame_bits ||
      m->original_call.blend_frames != m->blend_frames || m->original_call.flags != m->flags)
    return 0;
  return gh_r804_lethal_recoil_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                          m->blend_frames, m->flags) ||
         gh_em1f_recoil_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                   m->blend_frames, m->flags) ||
         gh_r702_19_recoil_parameters(&m->b,m->motion.offset,m->sequence_offset,m->start_frame_bits,m->blend_frames,m->flags);
}
static gh_effect_status enemy_knockdown(gh_effect_create_call *c,
 const gh_title_player_view *actor,uint32_t index,const gh_actor_model *model)
{
 const int recoil=index==4||index==8;
 if(!actor||!actor->bytes||actor->size<0x436||(!recoil&&index!=0x2f&&index!=0x30))
  return GH_EFFECT_ARGUMENT;
 if(recoil){
  const int arena=actor->size>0x1650&&actor->original_vtable214==0x4479c8&&
      actor->bytes[0x1650]==15&&(w(actor->bytes+0x2fc)>>16)==0x204&&
      w(actor->bytes+0x564)>=0x214&&w(actor->bytes+0x564)<=0x215;
  const int em03=r104_charge_actor(actor)&&actor->size>=0x17b8&&w(actor->bytes+0x17b4)==80;
  const gh_actor_motion *motion=model?model->motion_owner:NULL;
  if(model&&model->work&&model->work->room==0x103&&actor->size>=0x17b8&&r103_em0a_effect_actor(actor)&&
     w(actor->bytes+0x17b4)==5&&!h(actor->bytes+0x54a)&&
     !r103_md2_exhaustion_recoil_birth(model,actor))return GH_EFFECT_UNSUPPORTED;
  const int registered=motion&&motion->b.model==model&&
      ((gh_effect_registered_em0a_charge_owner(model,actor)&&gh_actor_motion_registered_em0a_recoil(&motion->b))||
       north_recoil_owner(model,actor,1)||
       r804_recoil_effect_birth(model,actor)||
       (registered_em00_owner(model,actor)&&gh_actor_motion_registered_em00_recoil(&motion->b))||
       (registered_md1_recoil_owner(model,actor)&&gh_actor_motion_bound_md1_recoil(motion))||
       (model->root.bytes==actor->bytes&&gh_actor_motion_bound_arena_recoil(motion))||
       transform_recoil_effect_owner(model,actor,1));
  if((!registered&&!arena&&!em03&&!r200_shockwave_actor(actor)&&!r100_stamp10_recoil_owner(actor))||(w(actor->bytes+0x2f4)&0xffffu)!=0x0301)return GH_EFFECT_UNSUPPORTED;
 }
 /* 2A86A0 loads the same actor mirror bit for all of these effect IDs. */
 const int mirrored=(actor->bytes[0x434]&2)!=0;
 const gh_effect_create_request request={.bank=0x58,.index=index,.actor=actor,.mode=0,.selector=-1};
 gh_effect_status status=gh_effect_create_begin(c,&request);
 if(!status){
  c->configuration_death_part_zero=2;
  if(mirrored){
   /* Original 2A86A0 reads the motion mirror bit and applies actor scale. */
   c->configuration_nested_flags=0x80;
   c->configuration_nested_scale=w(actor->bytes+0x114);
  }
 }
 return status;
}

gh_effect_status gh_effect_create_enemy_knockdown_002a8608(gh_effect_create_call *c,
 const gh_title_player_view *actor,uint32_t index)
{return enemy_knockdown(c,actor,index,NULL);}

gh_effect_status gh_effect_create_enemy_knockdown_model_002a8608(gh_effect_create_call *c,
 const gh_title_player_view *actor,uint32_t index,const gh_actor_model *model)
{return enemy_knockdown(c,actor,index,model);}

gh_effect_status gh_effect_create_nested_begin_002f1d3c(gh_effect_create_call *c,
 const gh_effect_create_request *request,uint8_t group,uint32_t scale,uint32_t flags){
 if(!request||!group||!request->actor||request->mode!=-1||request->selector!=-1||
    scale!=0x3f800000u||(flags&8u))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_create_begin(c,request);
 if(!status){
  c->configuration_nested_group=group;
  c->configuration_nested_scale=scale;
  c->configuration_nested_flags=flags;
 }
 return status;
}
gh_effect_status gh_effect_create_ambient_begin_00305e88(gh_effect_create_call*c,uint32_t index){if(!c)return GH_EFFECT_ARGUMENT;uint32_t bits=index+0x2200u;int32_t mode;memcpy(&mode,&bits,4);gh_effect_create_request request={.bank=3,.index=index,.actor=NULL,.mode=mode,.selector=-1};gh_effect_status e=gh_effect_create_begin(c,&request);if(!e)c->configuration_305e88=1;return e;}
gh_effect_status gh_effect_create_event_cut_begin_002fa158(gh_effect_create_call *call,uint32_t cut)
{
 if(cut>(uint32_t)INT32_MAX-0x2500u)return GH_EFFECT_BOUNDS;
 const gh_effect_create_request request={.bank=6,.index=cut+1,.mode=(int32_t)(cut+0x2500u),.selector=-1};
 gh_effect_status status=gh_effect_create_begin(call,&request);
 if(!status)call->configuration_2fa158=1;
 return status;
}

/*CORE58:79 and7E have the same two original rows (368 swipe).
 *Keep complete row bytes, rather than borrowing3B7's adjacent7A shape.*/
#include "game_actor_motion_r301_armed16.h"
#include "game_actor_motion_r301_devil222_attack.h"
/*Use the shared one-based effect inspector's complete original rows.
 *7C/81 differ in their fourth row; 7D/82 share all five rows.*/
static int r301_368_est_row(unsigned index, const uint8_t *row, unsigned ordinal)
{
  static const unsigned members[6] = {0x79, 0x7e, 0x7c, 0x81, 0x7d, 0x82};
  static const unsigned counts[6] = {2, 2, 4, 4, 5, 5};
  static const uint64_t hashes[6][5] = {
      {UINT64_C(0x5A349FCF81473495), UINT64_C(0xCF894A913D01638C)},
      {UINT64_C(0x5F113C3FB3ED3BF4), UINT64_C(0x2B4A1ED3522245DA)},
      {UINT64_C(0xB16D5CACE979EF86), UINT64_C(0x992AF44C39D3709E), UINT64_C(0x7A39A5BF0368361C),
       UINT64_C(0xAC4AE759F1D898FE)},
      {UINT64_C(0xB16D5CACE979EF86), UINT64_C(0x992AF44C39D3709E), UINT64_C(0x7A39A5BF0368361C),
       UINT64_C(0x61C5DACF290B7AC6)},
      {UINT64_C(0x2394BF693E3A5280), UINT64_C(0x8F733F459B88060E), UINT64_C(0x805F938383D6478A),
       UINT64_C(0xFFE6DE245B3759B1), UINT64_C(0xE0517B79E68A6336)},
      {UINT64_C(0x2394BF693E3A5280), UINT64_C(0x8F733F459B88060E), UINT64_C(0x805F938383D6478A),
       UINT64_C(0xFFE6DE245B3759B1), UINT64_C(0xE0517B79E68A6336)},
  };
  unsigned member = 0;
  while (member < 6 && members[member] != index)
    ++member;
  if (!row || member == 6 || ordinal >= counts[member])
    return 0;
  uint64_t h = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 0; i < 0x2f0; i++)
    h = (h ^ row[i]) * UINT64_C(0x100000001b3);
  return h == hashes[member][ordinal];
}
static int r301_368_swing_birth(const gh_actor_model *parent, unsigned index)
{
  const gh_actor_motion *m = parent ? parent->motion_owner : NULL;
  if (!m || !parent->root.bytes)
    return 0;
  const uint8_t *p = parent->root.bytes;
  const unsigned state = h(p + 0x2f4), phase = p[0x2f6];
  if (state == 0x4700 && !phase && gh_r301_armed47_bound(m))
    return index == 0x79 || index == 0x7e;
  if (state != 0x1600)
    return 0;
  const unsigned row = gh_r301_armed16_row(m);
  return (phase == 4 && row == 0x4cc && (index == 0x7c || index == 0x81)) ||
         (phase == 6 && row == 0x4e0 && (index == 0x7d || index == 0x82));
}
static unsigned r101_weapon_est_count(unsigned index)
{
 if(index==0x79||index==0x7e)return 2;
 if(index==0x7a||index==0x7b||index==0x7f||index==0x80)return 2;
 if(index==0x7c||index==0x81)return 4;
 if(index==0x7d||index==0x82)return 5;
 return 0;
}

static int r101_weapon_est_row(unsigned index,const uint8_t *row,unsigned ordinal)
{
 if(index==0x79||index==0x7e)return r301_368_est_row(index,row,ordinal);
 if(ordinal>=r101_weapon_est_count(index)||row[0xbe]!=3||row[0x128]||row[0x136])
  return 0;
 if(index==0x7d||index==0x82){
  static const uint8_t type[]={9,0x12,0x18,0x1a,0x1a},texture[]={15,0,0,0,132};
  return row[0x133]==type[ordinal]&&row[0x12e]==texture[ordinal]&&
         w(row+4)==(ordinal<3?0x00800000u:0x00c00000u);
 }
 return w(row+4)==0x00800000u&&row[0x133]==((ordinal&1u)?0x12:9)&&
        row[0x12e]==((ordinal&1u)?0:15);
}

enum { REGISTERED_EM02_SWING=-1, REGISTERED_R702_OM361_SWING=-2 };
static int16_t weapon_swing_room(const gh_title_player_view *weapon,
 const gh_title_player_view *selector)
{
  if (weapon && selector && weapon != selector && weapon->bytes && weapon->size >= 0x300 &&
      selector->bytes && selector->size >= 0x1978 && h(weapon->bytes + 0x2fe) == 0x368 &&
      h(selector->bytes + 0x2fe) == 0x270 && w(selector->bytes + 0x564) == 0x229 &&
      h(selector->bytes + 0x640) == 8)
    return 0x301;
  if (!weapon || !selector || weapon == selector || !weapon->bytes || weapon->size < 0x300 ||
      !selector->bytes || selector->size <= 0x1650 ||
      ((w(selector->bytes + 0x2fc) >> 16) != 0x202 && (w(selector->bytes + 0x2fc) >> 16) != 0x21e &&
       (w(selector->bytes + 0x2fc) >> 16) != 0x205))
    return 0;
  const uint32_t kind = w(weapon->bytes + 0x2fc) >> 16, dependency = w(selector->bytes + 0x564);
  const unsigned stamp = w(selector->bytes + 0x640) & 0xffffu, appearance = selector->bytes[0x1650];
  /*EM05 MD0/4 uses the same original weapon ESTs; the raw tag is
  *only routing. The typed attachment and current C1 are verified below. */
  if ((w(selector->bytes + 0x2fc) >> 16) == 0x205)
    return kind == 0x3b7 && (dependency == 0x200 || dependency == 0x202) && !w(selector->bytes + 0x6ec) &&
                   !w(selector->bytes + 0x6f0)
               ? 0x204
               : 0;
  /* 221E94 uses the same OM361 swing ESTs as the original EM03. */
  if ((w(selector->bytes + 0x2fc) >> 16) == 0x21e)
    return kind == 0x361 && dependency == 0x228 && stamp == 3 && !appearance &&
                   !w(selector->bytes + 0x6ec) && !w(selector->bytes + 0x6f0)
               ? REGISTERED_R702_OM361_SWING
               : 0;
  if (kind == 0x362 && dependency == 0x202 && !w(selector->bytes + 0x6ec))
    return REGISTERED_EM02_SWING;
  if (kind == 0x363 && dependency == 0x202 && stamp == 18 && appearance == 9)
    return 0x100;
  if (kind == 0x361 && dependency == 0x203 && stamp == 13 && !appearance)
    return 0x101;
  if (kind == 0x363 && dependency == 0x200 && stamp == 3 && appearance == 1)
    return 0x102;
  if (kind == 0x363 && dependency == 0x227 && selector->size >= 0x16c8 &&
      gh_pickup_word(selector->bytes + 0x16c4) == 8)
    return 0x102;
  return 0;
}

static int weapon_effect_model(const gh_actor_model *child,const gh_title_player_view *weapon,const gh_title_player_view *selector)
{
  if (weapon_swing_room(weapon, selector) == 0x301) {
    const gh_actor_model *parent = child ? child->external_parent : NULL;
    const gh_enemy_weapon_init *held = child ? child->external_owner : NULL;
    gh_object_view resource;
    return parent && parent->motion_owner && parent->root.bytes == selector->bytes &&
           gh_r301_cannon_armed_resource(&parent->motion_owner->b) && held && &held->model == child &&
           child->root.bytes == weapon->bytes && child->work == parent->work &&
           child->pools == parent->pools &&
           gh_registered_equipment_owner(parent->enemy_entry, held, 0x368) &&
           &held->weapon->object.view == weapon &&
           gh_registered_equipment_resource(held->weapon, &resource);
  }
  if (weapon_swing_room(weapon, selector) == 0x204) {
    const gh_actor_model *parent = child ? child->external_parent : NULL;
    const gh_enemy_weapon_init *held = child ? child->external_owner : NULL;
    gh_object_view resource;
    return parent && parent->root.bytes == selector->bytes && gh_enemy_r204_3b7_group_model(parent) &&
           held && &held->model == child && child->root.bytes == weapon->bytes &&
           child->work == parent->work && child->pools == parent->pools &&
           gh_registered_equipment_owner(parent->enemy_entry, held, 0x3b7) &&
           &held->weapon->object.view == weapon &&
           gh_registered_equipment_resource(held->weapon, &resource);
  }
  if (weapon_swing_room(weapon, selector) == REGISTERED_R702_OM361_SWING) {
    const gh_actor_model *parent = child ? child->external_parent : NULL;
    const gh_enemy_weapon_init *held = child ? child->external_owner : NULL;
    gh_object_view resource;
    return parent && parent->root.bytes == selector->bytes && parent->motion_owner &&
           gh_r702_armed_binding(&parent->motion_owner->b) && held && &held->model == child &&
           child->root.bytes == weapon->bytes && child->work == parent->work &&
           child->pools == parent->pools &&
           gh_registered_equipment_owner(parent->enemy_entry, held, 0x361) &&
           &held->weapon->object.view == weapon &&
           gh_registered_equipment_resource(held->weapon, &resource);
  }
 if(weapon_swing_room(weapon,selector)==REGISTERED_EM02_SWING)
  return child&&child->external_parent&&child->external_parent->root.bytes==selector->bytes&&
         gh_registered_em02_swing362(child->external_parent,weapon,child);
 if(!selector||!selector->bytes||w(selector->bytes+0x564)!=0x227)return 1;
 return child&&child->external_parent&&child->external_parent->root.bytes==selector->bytes&&
  gh_registered_em27_room363(child->external_parent,weapon)!=NULL;
}
static unsigned weapon_est_count(int16_t room,unsigned index)
{
 if(index==0x79||index==0x7e)return room==0x301?2:0;
 return room?r101_weapon_est_count(index):0;
}

gh_effect_status gh_effect_create_r201_om359_begin(gh_effect_create_call *call,
 const gh_actor_model *model,unsigned index)
{
 const gh_om_object *object=gh_om359_registered_owner(model,NULL);
 if(!object||(index!=3&&index!=0xb))return GH_EFFECT_ARGUMENT;
 const gh_effect_create_request request={.bank=1,.index=index,.actor=&object->view,
   .mode=(int32_t)index,.selector=index==3?-1:GH_EFFECT_SELECTOR_OM359};
 gh_effect_status status=gh_effect_create_begin(call,&request);
 if(!status&&index==0xb){call->configuration_model=model;call->attachment_selector=&object->view;}
 return status;
}

/* 1CB15C ->2A8608: the shield itself owns58:62/63, group2. */
gh_effect_status gh_effect_create_r203_shield_002a8608(gh_effect_create_call *c, const gh_actor_model *m,
                                                       unsigned index)
{
  r601_shield_effect_owner owner;
  if (!r601_shield_effect_birth(m, &owner) || (owner.parent->b.work->room != 0x203&&owner.parent->b.work->room!=0x803&&owner.parent->b.work->room!=0x302) ||
      index != r203_shield_effect_index(m))
    return GH_EFFECT_UNSUPPORTED;
  const gh_effect_create_request request = {
      .bank = 0x58, .index = index, .actor = &owner.factory->object.view, .mode = 0, .selector = -1};
  const gh_effect_status status = gh_effect_create_begin(c, &request);
  if (!status) {
    c->configuration_model = m;
    c->configuration_nested_scale = w(m->root.bytes + 0x114);
  }
  return status;
}

gh_effect_status gh_effect_create_r101_weapon_002a8608(gh_effect_create_call *c,
 const gh_title_player_view *weapon,const gh_title_player_view *selector,uint32_t index,uint32_t scale)
{
 if(!weapon_est_count(weapon_swing_room(weapon,selector),index)||
    scale!=w(selector->bytes+0x114))return GH_EFFECT_ARGUMENT;
 const gh_effect_create_request request={.bank=0x58,.index=index,.actor=weapon,.mode=0,.selector=-1};
 gh_effect_status status=gh_effect_create_begin(c,&request);
 if(!status){
  c->attachment_selector=selector;
  c->configuration_nested_scale=scale;
 }
 return status;
}

static gh_effect_status positioned_begin(gh_effect_create_call *call,uint32_t bank,uint32_t index,
 const uint32_t world_xyz[3],uint32_t yaw_bits)
{
 if(!call||!world_xyz)return GH_EFFECT_ARGUMENT;
 for(unsigned i=0;i<3;++i)
  if((world_xyz[i]&0x7f800000u)==0x7f800000u)return GH_EFFECT_UNSUPPORTED;
 if((yaw_bits&0x7f800000u)==0x7f800000u)return GH_EFFECT_UNSUPPORTED;

 uint32_t position[3];
 memcpy(position,world_xyz,sizeof(position));
 const gh_effect_create_request request={.bank=bank,.index=index,.mode=-1,.selector=-1};
 gh_effect_status status=gh_effect_create_begin(call,&request);
 if(status)return status;
 memcpy(call->configuration_positioned_position,position,sizeof(position));
 call->configuration_positioned_yaw=yaw_bits;
 call->configuration_positioned=1;
 return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_om359_break_begin_00306838(gh_effect_create_call *call,
                                                             const uint32_t xyz[3])
{
  gh_effect_status status = positioned_begin(call, 0, 7, xyz, 0);
  if (!status) {
    call->configuration_scale_explicit = 1;
    call->configuration_nested_scale = 0x3f800000u;
  }
  return status;
}

gh_effect_status gh_effect_create_ev07_nested_002effec(gh_effect_create_call *call,uint32_t tag,const float position[3],
 const float rotation[3],const float color[4],float scale)
{
 uint32_t bits[3];
 if(!call||!position||!rotation||!color||!isfinite(scale))return GH_EFFECT_ARGUMENT;
 for(unsigned i=0;i<3;++i)if(!isfinite(rotation[i]))return GH_EFFECT_ARGUMENT;
 for(unsigned i=0;i<4;++i)if(!isfinite(color[i]))return GH_EFFECT_ARGUMENT;
 memcpy(bits,position,sizeof(bits));
 if (tag != 0x00030006u && tag != 0x00050006u && tag != 0x00090006u && tag != 0x000c0006u &&
     tag != 0x000e0006u && tag != 0x000b0006u && tag != 0x00010001u && tag != 0x00020001u &&
     tag != 0x000d0006u && tag != 0x00070006u && tag != 0x00060006u)
   return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=positioned_begin(call,tag&0xffffu,tag>>16,bits,0);
 if(status)return status;
 call->configuration_esp10=1;
 call->configuration_nested_group=1;
 call->configuration_nested_flags=(tag&0xffffu)==1u?2:6;
 memcpy(&call->configuration_nested_scale,&scale,4);
 memcpy(call->configuration_esp10_rotation,rotation,12);
 memcpy(call->configuration_esp10_color,color,16);
 return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_r104_em03_ground_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0xa8,3,world_xyz,0);
}

gh_effect_status gh_effect_create_catapult_impact_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0,0x14,world_xyz,0);
}

gh_effect_status gh_effect_create_devil_projectile_impact_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0x58,0x41,world_xyz,0);
}

gh_effect_status gh_effect_create_em03_projectile_impact_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0xa8,0x10,world_xyz,0);
}

gh_effect_status gh_effect_create_om307_break_begin_00306838(gh_effect_create_call *call,uint32_t index)
{
 static const uint32_t origin[3];
 if(index<1||index>5)return GH_EFFECT_ARGUMENT;
 return positioned_begin(call,1,index,origin,0);
}

gh_effect_status gh_effect_create_om324_break_begin_001bfd28(gh_effect_create_call *call,
 const uint32_t world_xyz[3],uint32_t yaw_bits)
{
 return positioned_begin(call,0,0x1c,world_xyz,yaw_bits);
}

static int r702_wave_row(const gh_game_effects *e, gh_effect_view row)
{
  gh_effect_view est;
  if (!row.bytes || row.size != 0x2f0 || gh_effect_est_at_00306030(e, 0, 0xb, &est) || !est.bytes ||
      est.size != 16 + 6 * 0x2f0 || w(est.bytes + 4) != 6)
    return 0;
  const uint32_t headers[] = {0x1efe8010u, 0x1efe8010u, 0x1efe6010u, 0x1efee010u, 0x1efe8010u, 0x1efee010u};
  const uint32_t repeat[] = {0x00ff0001u, 0x00ff0001u, 0x00ff0001u, 0x00ff0101u, 0x00ff0201u, 0x00ff0003u},
                 time[] = {0x10000u, 0x30002u, 0x10000u, 0x30000u, 0x60000u, 0x30000u};
  for (unsigned k = 0; k < 6; k++) {
    if (row.bytes != est.bytes + 16 + k * 0x2f0)
      continue;
    const uint8_t *r = row.bytes;
    return w(r) == headers[k] && w(r + 4) == (k == 4 ? 0xa00000u : 0x800000u) && w(r + 0xbc) == repeat[k] &&
           w(r + 0xc0) == time[k] && w(r + 0x128) == 0xff000100u && w(r + 0x130) == 1 && !w(r + 0x134) &&
           !w(r + 0x2a0);
  }
  return 0;
}
static int r702_wave_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  const gh_actor_model *m = b->model;
  return c->request.bank == 0 && c->request.index == 0xb && c->request.mode == -1 &&
         c->request.selector == -1 && c->configuration_positioned && c->configuration_scale_explicit &&
         c->configuration_nested_scale == 0x3fc00000u && m && m->work == b->work && m->enemy_entry &&
         c->request.actor == &m->enemy_entry->object.view &&
         gh_enemy_entry_model_has_registered_resource(m) &&
         gh_enemy_stage7_is_cem00_entry(&m->enemy_entry->request, m->work->room);
}

/* R702 REL9E8/A90/B40: same live actor, captured position and scale1.5. */
gh_effect_status gh_effect_create_r702_wave_begin_00306838(gh_effect_create_call *call,
                                                           const gh_actor_model *model)
{
  if (!call || !model || !model->enemy_entry || !model->work || !model->root.alias_f0 || !model->ready ||
      !gh_enemy_entry_model_has_registered_resource(model) ||
      !gh_enemy_stage7_is_cem00_entry(&model->enemy_entry->request, model->work->room))
    return GH_EFFECT_UNSUPPORTED;
  uint32_t position[3];
  memcpy(position, model->root.alias_f0, 12);
  gh_effect_status status = positioned_begin(call, 0, 0xb, position, 0);
  if (status)
    return status;
  call->request.actor = &model->enemy_entry->object.view;
  call->configuration_nested_scale = 0x3fc00000u;
  call->configuration_scale_explicit = 1;
  return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_r501_cannon_impact_scaled_begin_00306838(gh_effect_create_call *call,
                                                                           unsigned index,
                                                                           const uint32_t position[3],
                                                                           uint32_t scale)
{
  if ((index != 0x12 && index != 0x55) || (index == 0x12 && scale != 0x40000000u) ||
      (index == 0x55 && scale != 0x3f800000u && scale != 0x40000000u))
    return GH_EFFECT_ARGUMENT;
  gh_effect_status status = positioned_begin(call, 0, index, position, 0);
  if (!status) {
    call->configuration_scale_explicit = 1;
    call->configuration_nested_scale = scale;
  }
  return status;
}
gh_effect_status gh_effect_create_r501_cannon_impact_begin_00306838(gh_effect_create_call *call,
                                                                    unsigned index,
                                                                    const uint32_t position[3])
{
  return gh_effect_create_r501_cannon_impact_scaled_begin_00306838(
      call, index, position, index == 0x12 ? 0x40000000u : 0x3f800000u);
}

gh_effect_status gh_effect_create_r701_wave_begin_00306838(gh_effect_create_call *call,
                                                           const uint32_t position[3])
{
  /* Keep the real bank1 allocation and all EST/ESP validation. Unsupported
  * room rows must report their native frontier, never publish actors early. */
  return positioned_begin(call, 1, 1, position, 0);
}

gh_effect_status gh_effect_create_enemy_blowaway_begin_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0,0xb,world_xyz,0);
}

gh_effect_status gh_effect_create_om346_break_begin_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0,7,world_xyz,0);
}

gh_effect_status gh_effect_create_enemy_impact_begin_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0x58,0x10,world_xyz,0);
}

gh_effect_status gh_effect_create_enemy_amplified_impact_begin_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0x58,0x12,world_xyz,0);
}

gh_effect_status gh_effect_create_enemy_boosted_impact_begin_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0,0x40,world_xyz,0);
}

gh_effect_status gh_effect_create_enemy_deflect_begin_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0x58,0x11,world_xyz,0);
}

gh_effect_status gh_effect_create_enemy_counter_impact_begin_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0,0xc,world_xyz,0);
}
gh_effect_status gh_effect_create_om373_impact_begin_00306838(gh_effect_create_call *call,const uint32_t position[3])
{return positioned_begin(call,0xcd,0x13,position,0);}

gh_effect_status gh_effect_create_om36a_impact_begin_00306838(gh_effect_create_call *call,const uint32_t position[3])
{return positioned_begin(call,0xcd,0x13,position,0);}

gh_effect_status gh_effect_create_om365_impact_begin_00306838(gh_effect_create_call *call,const uint32_t position[3])
{return positioned_begin(call,0x58,0x52,position,0);}
gh_effect_status gh_effect_create_om364_blast_begin_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0x58,6,world_xyz,0);
}

gh_effect_status gh_effect_create_om_sparkle_begin_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0,0x1b,world_xyz,0);
}


gh_effect_status gh_effect_create_om30a_break_begin_0018c580(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0,7,world_xyz,0);
}
/*1C2DA0's virtual B0 consumes only the placed grave's fixed world position. */
gh_effect_status gh_effect_create_om_grave_break_begin(gh_effect_create_call *call,
 const gh_actor_model *model,const uint32_t position[3])
{
 if(!model||!position||!gh_om_fragment_break_factory(model)||model->root.size<0x5f8||
    !gh_om_is_grave_fragment(w(model->root.bytes+0x2fc)>>16)||model->root.bytes[0x2f4]!=2||model->root.bytes[0x2f5]||w(model->root.bytes+0x5e8)||
    w(model->root.bytes+0x5ec)!=0x11||!model->root.alias_f0||memcmp(position,model->root.alias_f0,12))return GH_EFFECT_UNSUPPORTED;
 return positioned_begin(call,0,0x11,position,0);
}
gh_effect_status gh_effect_create_om331_break_begin_0019ca58(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0,0xcc,world_xyz,0);
}

gh_effect_status gh_effect_create_r101_cylinder_break(gh_effect_create_call *call,
 const gh_actor_model *model,const uint32_t world_xyz[3])
{
 uint32_t index;
 if(gh_om301_r702_break_factory(model))index=0xcc;
 else if(!gh_om_r101_cylinder_break_factory(model,&index))return GH_EFFECT_UNSUPPORTED;
 return positioned_begin(call,0,index,world_xyz,0);
}

gh_effect_status gh_effect_create_om305_break_begin_001c2ce0(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0,0xc9,world_xyz,0);
}

gh_effect_status gh_effect_create_player_impact_begin_00306838(gh_effect_create_call *call,
 const uint32_t world_xyz[3])
{
 return positioned_begin(call,0,3,world_xyz,0);
}

static int em27_attack_actor(const gh_title_player_view *actor)
{
 return actor&&actor->bytes&&actor->size>0x1650&&
        actor->original_vtable214==0x4479c8&&(w(actor->bytes+0x2fc)>>16)==0x202&&
        w(actor->bytes+0x564)==0x227&&(w(actor->bytes+0x640)&0xffffu)==2&&
        !actor->bytes[0x1650];
}

static int r101_wave4_em27_actor(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<=0x1650||actor->original_vtable214!=0x4479c8||
    (w(actor->bytes+0x2fc)>>16)!=0x202||w(actor->bytes+0x564)!=0x227||actor->bytes[0x1650]!=6)
  return 0;
 const unsigned stamp=w(actor->bytes+0x640)&0xffffu;
 return gh_enemy202_is_r101_wave4_stamp(stamp);
}

/* R200 EM00 and EM01 use the same original CORE58:2C trail resources. */
/* Retained native228 is the same EM01 source used at birth. EST metadata
 * keeps the captured actor handle, DAT epoch, part handles and emitter serial;
 * a later action or death must not re-authorize it from another clip. */
#include "game_actor_motion_r300_carrier_attack.h"
/* Only this placed204/1 ->22B MD4 owner may retain its already issued
 * four/six-row CORE trails after the selected C1 changes. */
static int r300_carrier_trail_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!m || !m->enemy_entry || !m->motion_owner || a != &m->enemy_entry->object.view ||
      m->motion_owner->b.model != m)
    return 0;
  return gh_r300_carrier_attack_resource(&m->motion_owner->b);
}
static int r205_carrier_trail_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!m || !m->enemy_entry || !m->motion_owner || a != &m->enemy_entry->object.view ||
      m->motion_owner->b.model != m || !gh_r205_carrier_resource(&m->motion_owner->b))
    return 0;
  return m->enemy_entry->request.entry_number == 1 && w(a->bytes + 0x564) == 0x228;
}
static int r200_short_attack_trail_actor(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<=0x1650||actor->original_vtable214!=0x4479c8||
    (w(actor->bytes+0x2fc)>>16)!=0x201||actor->bytes[0x1650])return 0;
 const uint32_t dependency=w(actor->bytes+0x564);
 const unsigned stamp=w(actor->bytes+0x640)&0xffffu;
 return (dependency==0x201&&(stamp==6||stamp==7))||(dependency==0x200&&stamp==2)||
   (dependency==0x200&&stamp==14&&actor->size>0x1651&&actor->bytes[0x1651]==14&&
    !w(actor->bytes+0x1644)&&w(actor->bytes+0x1648)==0x200&&!w(actor->bytes+0x164c));
}

/* The late native200 keeps the same EM01 source after its 144 C1 ends.
 * A fresh immutable binding avoids recertifying the effect from a later clip. */
static int r200_em00_retained_trail_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || a != &e->object.view || !r200_short_attack_trail_actor(a) || h(a->bytes + 0x640) != 14)
    return 0;
  const gh_actor_motion_bindings b = {.model = (gh_actor_model *)m,
                                      .work = m->work,
                                      .resource = e->resource.bytes,
                                      .resource_bytes = e->resource.file_extent};
  return gh_r200_creep05_resource(&b) && e->request.dependency_kind == 0x200;
}
/* R105 EM27 selects the original EM00-family SEQ 58:2C or 58:5A.
 * The episode's TXE exchange leaves the shared MOT/SEQ resource in EM02.DAT. */
/* Once an EST row owns a slot, later HP/C1/equipment changes do not
 *renew or invalidate its source. The emitter metadata separately pins epoch. */
static int r204_retained_trail_owner(const gh_actor_model *m, const gh_title_player_view *a,unsigned exchange)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || m != &e->initialize.model.model || m->native_identity != m || !m->work ||
      m->work->room != 0x204 || e->b.work != m->work || e->request.object_kind != 0x205 ||
      e->request.dependency_kind != 0x200 || e->request.dependency_flags!=exchange || e->request.appearance ||
      e->initialize.model.occurrence || !gh_enemy205_is_r204_entry(&e->request, 0x204) ||
      e->resource.kind != 0x205 || !e->resource.file_extent_known || e->resource.file_extent != 5064320u ||
      !a || !a->bytes || a->bytes != e->object.view.bytes || a->size != e->object.view.size ||
      a->alias_f0 != e->object.view.alias_f0 || m->root.bytes != a->bytes ||
      a->original_vtable214 != 0x4479c8 || w(a->bytes + 0x214) != 0x4479c8 ||
      h(a->bytes + 0x2fe) != 0x205 || w(a->bytes + 0x564) != (exchange?0x227u:0x200u) ||
      h(a->bytes + 0x640) != e->request.entry_number || a->bytes[0x1650] ||
      a->bytes[0x1651] != e->request.entry_number ||
      !gh_enemy_placement_flags_match(e->request.flags, w(a->bytes + 0x1644)) ||
      w(a->bytes + 0x1648) != 0x200 || w(a->bytes + 0x164c)!=exchange)
    return 0;
  return gh_enemy_entry_model_has_registered_resource(m) || gh_enemy_entry_model_has_marked_resource(m);
}
int gh_effect_r204_exchange_attack_room_exit_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  return r204_retained_trail_owner(m, a, 1);
}
static int stage2_md0_retained_trail_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (m && m->work && (m->work->room == 0x300 || m->work->room == 0x304) && m->enemy_entry && a == &m->enemy_entry->object.view) {
    const gh_enemy_entry *e = m->enemy_entry;
    const gh_actor_motion_bindings binding = {.model = (gh_actor_model *)m,
                                              .work = m->work,
                                              .resource = e->resource.bytes,
                                              .resource_bytes = e->resource.file_extent};
    return gh_r300_md0_effect_resource(&binding)||r300_carrier_trail_owner(m,a);
  }
  if (m && m->work && m->work->room == 0x201) {
    const gh_enemy_entry *e = m->enemy_entry;
    if (!e || m->native_identity != m || !a || a->bytes != e->object.view.bytes ||
        a->alias_f0 != e->object.view.alias_f0 || e->request.dependency_kind != 0x200)
      return 0;
    const gh_actor_motion_bindings b = {.model = (gh_actor_model *)m,
                                        .work = m->work,
                                        .resource = e->resource.bytes,
                                        .resource_bytes = e->resource.file_extent};
    return gh_r201_wave456_resource(&b);
  }
  return r204_retained_trail_owner(m, a, 0);
}
static int r204_far_attack_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  return m && m->motion_owner && gh_r204_far_exchange_attack_bound(m->motion_owner) &&
         a == &m->enemy_entry->object.view;
}
static int em00_family_attack_actor(const gh_title_player_view *actor)
{
 if(em27_attack_actor(actor))return 1;
 if(!actor||!actor->bytes||actor->size<0x568||actor->original_vtable214!=0x4479c8)return 0;
 const unsigned kind=w(actor->bytes+0x2fc)>>16;
 const uint32_t dependency=w(actor->bytes+0x564);
 if(dependency==0x214||dependency==0x215)
  return kind==0x204&&actor->size>0x1650&&actor->bytes[0x1650]==15&&
      (w(actor->bytes+0x640)&0xffffu)==dependency-0x214;
 if(dependency!=0x200)return 0;
 if(kind==0x202)return 1;
 if(kind!=0x204||actor->size<=0x1650||actor->bytes[0x1650]!=24)return 0;
 const unsigned stamp=w(actor->bytes+0x640)&0xffffu;
 return stamp==2||stamp==3;
}

static int r103_paired_kick_actor(const gh_title_player_view *actor)
{
 if(!em00_family_attack_actor(actor))return 0;
 const uint32_t dependency=w(actor->bytes+0x564);
 return dependency==0x214||dependency==0x215;
}

static int r103_paired_kick_row(const uint8_t *row,unsigned member)
{
 if(row[0xbe]||row[0x128]||row[0x136])return 0;
 switch(row[0x133]){
 case 0:
 case 0x1a:
  return w(row)==0x1efe8010u&&w(row+4)==0x00c00000u&&
     row[0x12e]==(row[0x133]==0x1a?132:0);
 case 4:
  return member==0x50&&w(row)==0x1efe0010u&&w(row+4)==0x00802000u&&row[0x12e]==5;
 case 0x14:
  return member==0x14&&w(row)==0x1efe0010u&&
     (w(row+4)==0x00a02000u||w(row+4)==0x00802000u)&&row[0x12e]==5;
 default:
  return 0;
 }
}

static int em00_escape_effect_actor(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<0x644||actor->original_vtable214!=0x4479c8||
    w(actor->bytes+0x564)!=0x200)return 0;
 const unsigned kind=w(actor->bytes+0x2fc)>>16;
 if(kind==0x202)return (w(actor->bytes+0x640)&0xffffu)==20;
 return kind==0x204&&em00_family_attack_actor(actor);
}

static int16_t em0a_attack_room(const gh_title_player_view *actor)
{
 if(r103_em0a_effect_actor(actor))return 0x103;
 if(!actor||!actor->bytes||actor->size<=0x1650||actor->original_vtable214!=0x4479c8||
    (w(actor->bytes+0x2fc)>>16)!=0x202||w(actor->bytes+0x564)!=0x20a)return 0;
 const unsigned stamp=w(actor->bytes+0x640)&0xffffu;
 const unsigned appearance=actor->bytes[0x1650];
 if(!stamp&&appearance==3)return 0x100;
 if(stamp==2&&appearance==5)return 0x102;
 return 0;
}

static int r103_em0a_effect_actor(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<=0x1650||actor->original_vtable214!=0x4479c8||
    (w(actor->bytes+0x2fc)>>16)!=0x204||w(actor->bytes+0x564)!=0x20a||
    actor->bytes[0x1650]!=24)return 0;
 const unsigned stamp=w(actor->bytes+0x640)&0xffffu;
 return stamp==4||stamp==5;
}

static unsigned r103_em0a_slide_rows(unsigned group)
{
 return group==0x15||group==0x1f?5:group==0x16||group==0x18?2:group==0x17?3:0;
}

static int r100_slide_actor(const gh_title_player_view *actor)
{
 return actor&&actor->bytes&&actor->size>=0x1978&&actor->original_vtable214==0x4479c8&&
    w(actor->bytes+0x214)==0x4479c8&&(w(actor->bytes+0x2fc)>>16)==0x202&&
    w(actor->bytes+0x564)==0x20a&&!(w(actor->bytes+0x640)&0xffffu)&&
    actor->bytes[0x1650]==3&&w(actor->bytes+0x16c4)==9;
}

static int r101_slide_actor(const gh_title_player_view *actor)
{
 return actor&&actor->bytes&&actor->size>=0x1978&&actor->original_vtable214==0x4479c8&&
    w(actor->bytes+0x214)==0x4479c8&&(w(actor->bytes+0x2fc)>>16)==0x202&&
    w(actor->bytes+0x564)==0x20a&&
    (((w(actor->bytes+0x640)&0xffffu)==20&&!actor->bytes[0x1650])||
     ((w(actor->bytes+0x640)&0xffffu)==33&&actor->bytes[0x1650]==6&&
      !w(actor->bytes+0x1644)&&w(actor->bytes+0x560)==0xffff&&!w(actor->bytes+0x6ec))||
     ((w(actor->bytes+0x640)&0xffffu)==7&&actor->bytes[0x1650]==1&&
      w(actor->bytes+0x1644)==0x08000000u&&w(actor->bytes+0x560)==0x3e3));
}

static int r102_slide_actor(const gh_title_player_view *actor)
{
 return actor&&actor->bytes&&actor->size>=0x1978&&actor->original_vtable214==0x4479c8&&
    w(actor->bytes+0x214)==0x4479c8&&(w(actor->bytes+0x2fc)>>16)==0x202&&
    w(actor->bytes+0x564)==0x20a&&(w(actor->bytes+0x640)&0xffffu)==2&&
    actor->bytes[0x1650]==5&&actor->bytes[0x1651]==2&&!w(actor->bytes+0x16c4);
}

static unsigned em0a_slide_phase(unsigned group)
{
 return group==0x15||group==0x1f?1:group==0x16?3:group==0x17?5:7;
}

/* Original selector19 CORE58 wind-up, travel and recovery SEQs. */
static int r103_em0a_slide_row(const uint8_t *row,unsigned group,unsigned index)
{
 if(index>=r103_em0a_slide_rows(group)||row[0x128]||row[0x136])return 0;
 if(group==0x16)
  return w(row)==(index?0x1ebe4010u:0x1ebec010u)&&w(row+4)==0x00c00000u&&
     !row[0xbe]&&row[0x133]==(index?0x1a:0)&&!row[0x12e];
 if(group==0x18){
  if(index)return w(row)==0x1e3e8010u&&w(row+4)==0x00c00000u&&
     !row[0xbe]&&row[0x133]==0x1a&&!row[0x12e];
  return w(row)==0x1e3e0010u&&w(row+4)==0x00800000u&&row[0xbe]==0xff&&
     row[0x133]==0x18&&!row[0x12e]&&row[0x18c]==5&&!row[0x18d]&&!w(row+0x15c);
 }
 if(group==0x17){
  static const uint32_t headers[]={0x1e3e0010u,0x1efee010u,0x1e3e8010u};
  static const uint8_t parts[]={0,4,4},types[]={0x18,0,0x1a};
  return w(row)==headers[index]&&w(row+4)==(index?0x00c00000u:0x00800000u)&&
     row[0xbe]==parts[index]&&row[0x133]==types[index]&&!row[0x12e]&&
     (index||((row[0x18c]==5)&&!row[0x18d]));
 }
 static const uint32_t headers[]={0x1e3e8010u,0x1e3e0010u,0x1e3e8010u,
    0x1e3e0010u,0x1e3e8010u};
 static const uint8_t parts[]={4,4,4,0,25};
 static const uint8_t types[]={0,0,0,0x18,0};
 static const uint8_t texture_items[]={11,14,51,0,0};
 return w(row)==headers[index]&&w(row+4)==(index==4?0x00c00000u:0x00800000u)&&
    row[0xbe]==parts[index]&&row[0x133]==types[index]&&row[0x12e]==texture_items[index];
}

static int stamp8_attack_actor(const gh_title_player_view *actor)
{
 return em00_family_attack_actor(actor)&&actor->size>0x1650&&
        w(actor->bytes+0x564)==0x200&&(w(actor->bytes+0x640)&0xffffu)==8&&
        actor->bytes[0x1650]==5;
}

static int em00_attack_58_2b_actor(const gh_title_player_view *actor)
{
 if(stamp8_attack_actor(actor))return 1;
 if(!em00_family_attack_actor(actor)||actor->size<0x16c8||
    (w(actor->bytes+0x2fc)>>16)!=0x202)return 0;
 const unsigned stamp=w(actor->bytes+0x640)&0xffffu;
 const uint32_t home=w(actor->bytes+0x16c4);
 return (stamp==3&&actor->bytes[0x1650]==2&&home==6)||
    (stamp==31&&!actor->bytes[0x1650]&&!home)||
    (stamp==20&&!actor->bytes[0x1650]&&home==6);
}

static int em00_attack_trail_actor(const gh_title_player_view *actor,unsigned index)
{
 if(index==0x2b)return em00_attack_58_2b_actor(actor);
 if(index!=0x46||!em00_family_attack_actor(actor)||actor->size<0x16c8)return 0;
 const uint8_t *p=actor->bytes;
 const unsigned stamp=w(p+0x640)&0xffffu;
 const uint32_t home=w(p+0x16c4);
 return (w(p+0x2fc)>>16)==0x202&&
        ((stamp==20&&!p[0x1650]&&(home==6||(!home&&w(p+0x564)==0x200)))||
         (stamp==10&&p[0x1650]==5&&home==6));
}

static int16_t wide_strike_effect_room(const gh_title_player_view *actor,unsigned index)
{
 if(em00_attack_trail_actor(actor,index))return 0x100;
 /* R105 stamp 0 uses the same dependency-0200 CORE58:46 attachment rows. */
 if(index==0x46&&em00_family_attack_actor(actor)&&actor->size>0x1650&&
    (w(actor->bytes+0x2fc)>>16)==0x202&&w(actor->bytes+0x564)==0x200&&
    !(w(actor->bytes+0x640)&0xffffu)&&!actor->bytes[0x1650])return 0x105;
 if(index!=0x2b)return 0;
 if(stamp8_attack_actor(actor))return 0x100;
 if(r103_paired_kick_actor(actor))return 0x103;
 if(!em00_family_attack_actor(actor)||w(actor->bytes+0x564)!=0x200)return 0;
 if(actor->size>0x1650&&actor->bytes[0x1650]==6&&
    (w(actor->bytes+0x2fc)>>16)==0x202&&(w(actor->bytes+0x640)&0xffffu)==0x18)return 0x101;
 return (w(actor->bytes+0x2fc)>>16)==0x204?0x103:0;
}

static int wide_strike_effect_row(const uint8_t *row)
{
 const unsigned part=row[0xbe];
 if(row[0x128]||row[0x136]||w(row+4)!=0x00c00000u)return 0;
 if(row[0x133]==0x12)return (part==25||part==21)&&w(row)==0x1efe8010u;
 if(row[0x133]==0x20)return (part==24||part==20)&&w(row)==0x1e3e0010u;
 return row[0x133]==0x1a&&((part==24&&w(row)==0x1e3e8010u)||
                            (part==21&&w(row)==0x1efe8010u));
}

static int16_t em00_escape_effect_room(const gh_title_player_view *actor)
{
 if(r101_wave4_em27_actor(actor))return 0x101;
 if(!em00_family_attack_actor(actor)||actor->size<0x644||w(actor->bytes+0x564)!=0x200)return 0;
 const unsigned stamp=w(actor->bytes+0x640)&0xffffu;
 if(stamp==20)return 0x100;
 if(stamp==31&&actor->size>=0x16c8&&(w(actor->bytes+0x2fc)>>16)==0x202&&
    !actor->bytes[0x1650]&&!w(actor->bytes+0x16c4))return 0x100;
 if(actor->size>0x1650&&((stamp==11&&actor->bytes[0x1650]==5)||
    (stamp==3&&actor->bytes[0x1650]==1)||
    (stamp==7&&actor->size>=0x16c8&&!actor->bytes[0x1650]&&w(actor->bytes+0x16c4)==2)))return 0x102;
 return 0;
}

static int em0a_timed_index(unsigned index)
{
 return index==0x20||index==0x22||index==0x24||index==0x26;
}

static int em0a_attack_index(unsigned index)
{
 return index==0x1d||index==0x1e||em0a_timed_index(index);
}

/* The 8CC strike uses the first pair of part 16 emitters. The 8D8
 * sweep also has the part 10 pair and two independent emitters. */
static unsigned em0a_melee_rows(unsigned member)
{
 return (member==0x1d||member==0x26)?6u:(member==0x1e||member==0x22)?2u:(member==0x20||member==0x24)?4u:0;
}

static unsigned em0a_attack_effect_count(int16_t room,unsigned index)
{
 if(index==0x20)return room==0x103?4u:0;
 if(index==0x24)return room==0x100?4u:0;
 if(index==0x1d)return room==0x102||room==0x103?6u:0;
 return index==0x1e&&room?2u:0;
}

static int em0a_attack_effect_row(const uint8_t *row,unsigned index)
{
 if(row[0x128]||row[0x136])return 0;
 const unsigned part=row[0xbe],type=row[0x133];
 const uint32_t flags=w(row),flags4=w(row+4);
 if((index==0x1d||index==0x26)&&!part&&!type)
  return (flags==0x1efee010u&&flags4==0x00800000u)||(flags==0x1efe8010u&&flags4==0x00c00000u);
 return (part==16||((index==0x1d||index==0x20||index==0x24||index==0x26)&&part==10))&&flags4==0x00c00000u&&
        ((type==9&&flags==0x1e3e8010u)||(type==0x12&&flags==0x1efe8010u));
}

static int devil_effect_actor(const gh_title_player_view *actor,const gh_title_player_view *selector);

static int devil_projectile_effect_actor(const gh_title_player_view *actor)
{
 return actor&&actor->bytes&&actor->size==0x630&&actor->original_vtable214==0x4290c8&&
    (w(actor->bytes+0x2fc)>>16)==0x3be&&w(actor->bytes+0x610)==3;
}

static int em03_projectile_effect_actor(const gh_title_player_view *actor)
{
 return actor&&actor->bytes&&actor->size==0x630&&actor->original_vtable214==0x4290c8&&
    (w(actor->bytes+0x2fc)>>16)==0x3be&&!w(actor->bytes+0x610);
}

static int em03_projectile_est_row(unsigned member,const uint8_t *row,unsigned index)
{
 static const uint8_t launch_textures[]={14,10,132};
 static const uint8_t impact_textures[]={14,51,10,132,7};
 if(w(row+4)!=0x00800000u||row[0x128]||row[0x133]||row[0x136])return 0;
 if(member==0xf){
  return index<sizeof(launch_textures)&&!row[0xbe]&&row[0x12e]==launch_textures[index]&&
    w(row)==(index?0x1efe8010u:0x1e3e8010u);
 }
 return member==0x10&&index<sizeof(impact_textures)&&row[0xbe]==0xff&&
    row[0x12e]==impact_textures[index]&&w(row)==(index<2?0x1e3e8010u:0x1efe8010u);
}

#include "game_effect_r202_selector1_projectile.inc"

/* Original CORE58 emission groups for the four ranged EM20 sequences. */
static unsigned devil_ranged_effect_rows(uint32_t index)
{
 static const uint8_t counts[]={7,7,21,25};
 return index>=0x42&&index<=0x45?counts[index-0x42]:0;
}

/* The selector 16 sequences carry normal and heat-5 CORE58 kick rows. */
static unsigned devil_combo_effect_rows(uint32_t index)
{
 if(index==0x37)return 3;
 return (index>=0x35&&index<=0x36)||(index>=0x49&&index<=0x4b)?4:0;
}

static int devil_combo_effect_row(uint32_t index,const uint8_t *row,unsigned slot)
{
 static const uint32_t pair_flags[]={0x1eee0010u,0x1eee8010u,0x1eee0010u,0x1eee8010u};
 static const uint8_t pair_parts[]={15,16,9,10},pair_types[]={0,0x12,0,0x12};
 static const uint32_t finish_flags[]={0x1eee8010u,0x1e2e0010u,0x1eee8010u,0x1e2ea010u};
 static const uint8_t finish_parts[]={15,15,16,16},finish_types[]={0,0,0x12,9};
 if(slot>=devil_combo_effect_rows(index)||w(row+4)!=0x00c00000u||row[0x128]||row[0x136])
  return 0;
 if(index==0x37&&slot)++slot;
 if(index==0x37||index==0x4b)
  return w(row)==finish_flags[slot]&&row[0xbe]==finish_parts[slot]&&row[0x133]==finish_types[slot];
 return w(row)==pair_flags[slot]&&row[0xbe]==pair_parts[slot]&&row[0x133]==pair_types[slot];
}

static int devil_melee_effect_index(uint32_t index)
{
 return (index>=0x4c&&index<=0x4e)||index==0xb0;
}

/* Original21F7B0 / SEQ producer on a real own-resource EM20 attack.
 * Its CORE rows do not depend on the current room. Keep the registered
 * owner and exact completed2A8578 C1 when admitting another placement. */
static int registered_devil_attack_owner(const gh_actor_model *model,const gh_title_player_view *actor,unsigned combo)
{
 if(!model||!actor||!gh_enemy_entry_model_is_registered(model))return 0;
 const gh_enemy_entry *e=model->enemy_entry;
 if(!gh_enemy_entry_has_registered_transform_resource(e)||model!=&e->initialize.model.model||
    actor->bytes!=e->object.view.bytes||model->work!=e->b.work)return 0;
 const gh_actor_motion *m=model->motion_owner;const gh_object_view *r=&e->resource;
 if(!m||m->b.model!=model||m->b.resource!=r->bytes||m->b.resource_bytes!=r->file_extent||
    m->b.borrowed_resource_owner||m->b.borrowed_resource_entry||m->b.borrowed_resource_pools||
    m->b.borrowed_resource_handle||m->b.borrowed_resource_snapshot_known||
    r->file_extent<0x1c4c||!m->bound||!m->complete||!m->sequence_valid||
    m->motion.bytes!=r->bytes||m->motion.size!=r->file_extent)return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 if(!c->complete||!c->release_previous||c->model!=model||c->work!=e->b.work||
    c->resource!=r->bytes||c->resource_bytes!=r->file_extent||c->motion_offset!=m->motion.offset||
    c->candidate_offset!=m->sequence_offset||c->start_frame_bits||m->start_frame_bits||
    c->blend_frames!=m->blend_frames||c->flags!=m->flags||(c->flags&~2u))return 0;
 if(e->request.dependency_kind==0x222)
  return !combo&&gh_r301_devil222_attack_row(m)==0x1c44;
 if(combo){
  if(!devil_combo_effect_rows(combo)||actor->size<=0x17c3||actor->bytes[0x17c3]>1||
     c->flags!=2u*actor->bytes[0x17c3])return 0;
  const unsigned phase=combo>=0x49?combo-0x49:combo-0x35;
  const size_t row=0x1c7c+0x14*phase;
  return r->file_extent>=row+12&&c->blend_frames==(phase?2:5)&&
     w(actor->bytes+0x2f4)==(0x1600u|((3u+2u*phase)<<16))&&
     c->motion_offset==w(r->bytes+row)&&
     (c->candidate_offset==w(r->bytes+row+4)||c->candidate_offset==w(r->bytes+row+8));
 }
 if(c->blend_frames!=10)return 0;
 return (c->motion_offset==w(r->bytes+0x1c30)&&
          (c->candidate_offset==w(r->bytes+0x1c34)||c->candidate_offset==w(r->bytes+0x1c38)))||
        (c->motion_offset==w(r->bytes+0x1c44)&&c->candidate_offset==w(r->bytes+0x1c48));
}

static int devil_melee_effect_row(const uint8_t *row,unsigned index)
{
 return index<2&&w(row)==(index?0x1eee8010u:0x1eee0010u)&&w(row+4)==0x00c00000u&&
    row[0xbe]==9+index&&!row[0x128]&&row[0x133]==(index?0x12:0)&&!row[0x136];
}

/* CORE58:B0 shares4E's part9 sprite and part10 ESP12 topology, but
 * its authored color/velocity differs. Keep both complete ISO rows. */
static int devil_melee_member_row(unsigned member, const uint8_t *row, unsigned index)
{
  if (member != 0xb0)
    return devil_melee_effect_row(row, index);
  static const uint64_t hashes[] = {UINT64_C(0xc6e369fb20bc150a), UINT64_C(0x228679ed87a0ffa4)};
  if (!row || index >= 2 || !devil_melee_effect_row(row, index))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row[i]) * UINT64_C(1099511628211);
  return hash == hashes[index];
}

static int16_t em0f_route_effect_room(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<=0x1650||actor->original_vtable214!=0x4479c8||
    w(actor->bytes+0x564)!=0x20f)return 0;
 const unsigned stamp=w(actor->bytes+0x640)&0xffffu;
 const unsigned appearance=actor->bytes[0x1650];
 const unsigned kind=w(actor->bytes+0x2fc)>>16;
 if(kind==0x276&&appearance==17&&stamp>=11&&stamp<=30)return 0x700;
 if(kind==0x208&&!appearance&&stamp>=7&&stamp<=11&&w(actor->bytes+0x1648)==0x20f&&
    w(actor->bytes+0x1644)==0x40000000u&&!w(actor->bytes+0x164c))return 0x201;
 if(kind!=0x202)return 0;
 if(stamp==0x12&&(appearance==0||appearance==4))return 0x102;
 if(appearance==6&&gh_enemy202_is_r101_em0f_stamp(stamp))return 0x101;
 return 0;
}

static int em0f_route_effect_row(const uint8_t *row)
{
 return w(row)==0x1efe8010u&&w(row+4)==0x00800000u&&!row[0xbe]&&
    !row[0x128]&&row[0x133]==0x1a&&!row[0x136]&&row[0x12e]==132&&
    row[0x28f]==1&&row[0x290]==2&&row[0x291]==1&&row[0x292]==1;
}

#include "game_om364_runtime_owner.h"
static int om364_fuse_source(const gh_title_player_view *actor)
{
 return actor&&actor->bytes&&actor->size==0x680&&actor->original_vtable214==0x4282f0&&
    (w(actor->bytes+0x2fc)>>16)==0x364&&w(actor->bytes+0x214)==0x4282f0;
}

static int om364_fuse_est(const uint8_t *row,unsigned index)
{
 static const uint8_t types[]={0,0,9,0},textures[]={14,8,25,132};
 return index<4&&w(row)==(index?0x1efe8010u:0x1efee010u)&&w(row+4)==0x00800000u&&
    row[0xbe]==1&&!row[0x128]&&!row[0x136]&&row[0x133]==types[index]&&
    row[0x12e]==textures[index]&&row[0x28e]==1;
}

static int em0f_grenade_trail_row(const uint8_t *row)
{
 return row&&w(row)==0x1e3e8010u&&w(row+4)==0x00800000u&&row[0xbe]==4&&
    !row[0x128]&&row[0x133]==9&&!row[0x136]&&row[0x28e]==24;
}

static int r603_short_actor(const gh_title_player_view *actor)
{
  return actor && actor->bytes && actor->size >= 0x1978 && actor->original_vtable214 == 0x4479c8 &&
         (w(actor->bytes + 0x2fc) >> 16) == 0x270 && !w(actor->bytes + 0x1644) && !actor->bytes[0x1650] &&
         gh_enemy_mixed_matches_runtime(&(gh_enemy_request){.object_kind = 0x270,
                                                            .entry_number = h(actor->bytes + 0x640),
                                                            .dependency_kind = w(actor->bytes + 0x1648),
                                                            .dependency_flags = w(actor->bytes + 0x164c)},
                                        0x603, w(actor->bytes + 0x564));
}
/* Original R301 EMS MD0 guards1..4 share EM70 DB0 with R603.
 * Texture-exchange1/2/4 changes runtime271/272/273, never the own DAT.
 * This pure resource receipt is retained by issued5C particles after C1/HP
 * changes and after the manager has marked the original registered owner. */
static int r301_em70_short_resource(const gh_actor_model *model, const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !m || m->b.model != model || !model->work || model->work->room != 0x301 ||
      e->b.work != model->work || m->b.work != model->work || model != &e->initialize.model.model ||
      actor != &e->object.view || model->root.bytes != actor->bytes ||
      model->root.alias_f0 != actor->alias_f0 || !actor->bytes || actor->size < 0x1978 ||
      actor->original_vtable214 != 0x4479c8 || !model->parts_ready || model->part_count != 37 ||
      e->initialize.model.occurrence || e->request.object_kind != 0x270 ||
      e->request.dependency_kind != 0x270 || e->request.flags || e->request.appearance ||
      e->request.entry_number < 1 || e->request.entry_number > 4 ||
      e->request.dependency_flags !=
          (e->request.entry_number == 1 ? 0u : 1u << (e->request.entry_number - 2)) ||
      !e->resource.file_extent_known || e->resource.file_extent != 5085312u ||
      e->resource.file_extent > e->resource.size || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_handle || m->b.borrowed_resource_pools ||
      m->b.borrowed_resource_snapshot_known ||
      !(gh_enemy_entry_model_has_registered_resource(model) ||
        gh_enemy_entry_model_has_marked_resource(model)))
    return 0;
  const uint8_t *p = actor->bytes;
  return (w(p + 0x2fc) >> 16) == 0x270 && h(p + 0x640) == e->request.entry_number && !p[0x1650] &&
         !w(p + 0x1644) && w(p + 0x1648) == 0x270 && w(p + 0x164c) == e->request.dependency_flags &&
         gh_enemy_mixed_matches_runtime(&e->request, 0x301, w(p + 0x564));
}
static const uint8_t *r301_em70_short_record(const gh_actor_model *model, const gh_title_player_view *actor)
{
  if (!r301_em70_short_resource(model, actor))
    return NULL;
  const gh_actor_motion *m = model->motion_owner;
  const uint8_t *p = actor->bytes;
  if (!m->bound || !m->complete || !m->sequence_valid || w(p + 0x2f4) != 0x00011500u || p[0x17c3] > 1 ||
      m->start_frame_bits || m->blend_frames != 10 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0) ||
      m->motion.offset != w(m->b.resource + 0xdb0) ||
      (m->sequence_offset != w(m->b.resource + 0xdb4) && m->sequence_offset != w(m->b.resource + 0xdb8)))
    return NULL;
  const size_t at = m->sequence_offset, n = m->b.resource_bytes;
  if (at > n || n - at < 32)
    return NULL;
  const uint8_t *seq = m->b.resource + at;
  const unsigned off = h(seq + 20);
  if (memcmp(seq, "SEQ", 4) || seq[22] != 1 || seq[23] || seq[28] != 1 || off > n - at || n - at - off < 12)
    return NULL;
  static const uint8_t literal[] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0x5c, 255, 7, 0};
  return memcmp(seq + off, literal, 12) ? NULL : seq + off;
}

static int r603_short_carrier(const gh_actor_model *model, const gh_title_player_view *actor)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if(r301_em70_short_resource(model,actor))return 1;
  if (e && model->motion_owner &&
      /* A pending 5C emitter can outlive active enemy-list membership.
       * The stamped resource and captured model must remain valid. */
      model->motion_owner->b.model == model && (gh_r700_wave_owner(&model->motion_owner->b, 1) ||
       gh_r201_solo_owner(&model->motion_owner->b, 1)) &&
      e->request.dependency_kind == 0x20f && actor == &e->object.view && model->root.bytes == actor->bytes)
    return 1;
  return e && model->work && model->work->room == 0x603 && e->b.work == model->work &&
         model == &e->initialize.model.model && actor == &e->object.view &&
         model->root.bytes == actor->bytes && model->part_count == 37 &&
         e->initialize.model.occurrence == (e->request.dependency_kind == 0x274 ? 1u : 0u) &&
         e->resource.file_extent == 5085312 && h(actor->bytes + 0x640) == e->request.entry_number &&
         (gh_enemy_entry_model_has_registered_resource(model) ||
          gh_enemy_entry_model_has_marked_resource(model)) &&
         r603_short_actor(actor) &&
         gh_enemy_mixed_matches_runtime(&e->request, 0x603, w(actor->bytes + 0x564));
}
static int em0f_short_strike_row(const uint8_t *row,unsigned index)
{
 static const uint8_t parts[]={0,16,16,10,10,0};
 static const uint8_t types[]={0x1a,0x12,9,0x12,9,0x1a};
 static const uint8_t textures[]={132,0,25,0,25,0};
 static const uint32_t flags[]={0x1efe8010u,0x1efe8010u,0x1e3e8010u,0x1efe8010u,0x1e3e8010u,0x1e3e8010u};
 static const uint32_t flags4[]={0x00800000u,0x00c00000u,0x00800000u,0x00c00000u,0x00800000u,0x00c00000u};
 return index<6&&w(row)==flags[index]&&w(row+4)==flags4[index]&&!row[0x128]&&
    !row[0x136]&&row[0xbe]==parts[index]&&row[0x133]==types[index]&&row[0x12e]==textures[index];
}

/* CORE038 is EM20 SEQ12C6C0's single attached PL00 hold effect. */
/* Keep constructor, emitter admission and subsequent ESP updates in
 * agreement. The CORE rows outlive PL00's D01 phase. */
static int devil_player_hold_room(const gh_boot_work *work)
{
 /* The R101 child lends PL00 the same 1DA0/1DA4 pair as the 220
  * grab. Its seven CORE38 records still attach to PL00 after release. */
 return work&&(work->room==0x100||work->room==0x101||work->room==0x102||work->room==0x105||work->room==0x200);
}
/* PL00 C8/CC uses the thirteen original CORE24 emitter records. */
static int player_radial_row(const uint8_t *row,unsigned i)
{
 static const struct {uint32_t a,b;uint8_t type,part,texture;} rows[]={
  {0x1ebea010,0xe03000,9,7,24},{0x1ebea010,0xe03000,9,7,24},
  {0x1ebea010,0xe03000,9,9,24},{0x1ebea010,0xe03000,9,9,24},
  {0x1ebea010,0xe03000,9,10,24},
  {0x1e3e8010,0x802000,7,10,0},{0x1e3e0010,0x802000,7,10,0},
  {0x1ebe4010,0xc02000,0x15,10,1},{0x1e3e8010,0xc02000,0x15,10,2},
  {0x1e3e8010,0xc02000,0x15,10,2},{0x1e3e8010,0xc02000,0x15,10,0},
  {0x1efe0010,0x802000,4,0,5},{0x1efe0010,0x802000,4,0,5}
 };
 static const uint32_t spacing[]={0,0x3ecccccdu,0x3f800000u,0x3e4ccccdu};
 if(!row||i>=13||w(row)!=rows[i].a||w(row+4)!=rows[i].b||
    row[0x133]!=rows[i].type||row[0xbe]!=rows[i].part||row[0xbf]!=(i<7?255:0)||
    row[0x12e]!=rows[i].texture||row[0x128]||row[0x136]||row[0x28c]||row[0x28d])return 0;
 if(i<7)return 1;
 if(w(row+0x170)||w(row+0x174))return 0;
 if(i>=11)return w(row+0x16c)==2&&!w(row+0x18c)&&w(row+0x13c)==0x40a00000u;
 return !w(row+0x16c)&&w(row+0x18c)==((i&1)?8u:15u)&&w(row+0x13c)==spacing[i-7];
}

static int devil_player_hold_row(const uint8_t *row,unsigned index)
{
 static const uint32_t headers[]={0x1e3e0010,0x1e3e0010,0x1efe8010,0x1efe8010,0x1efe8010,0x1efe0010,0x1efe0010};
 static const uint32_t flags[]={0x00802000,0x00800000,0x00c00000,0x00c00000,0x00c00000,0x00802000,0x00802000};
 static const uint32_t configs[]={0xff020001,0x00020001,0x0000000c,0x00000305,0x0000000c,5,6};
 static const uint32_t times[]={0x001c001b,0x00270026,0x00270026,0x00280026,0x002b002a,0x00290027,0x002a0028};
 static const uint8_t types[]={7,7,0x1a,0x1a,0x1a,4,4},textures[]={0,0,132,2,0,5,5};
 static const uint8_t seeds[]={0,0,1,5,1,3,3};
 return index<7&&w(row)==headers[index]&&w(row+4)==flags[index]&&w(row+0xbc)==configs[index]&&
   w(row+0xc0)==times[index]&&row[0xbe]==(index<2?2:0)&&row[0x133]==types[index]&&
   row[0x12e]==textures[index]&&row[0x28e]==seeds[index]&&!row[0x128]&&!row[0x136];
}

/* 11BAF8 uses the live attacker's C88 on PL00. Check the
 * registry before dereferencing a possibly retired lender. */
static int north_md2_grab_impact(const gh_actor_model *model,const gh_title_player_view *actor)
{
 const gh_actor_motion *m=model?model->motion_owner:NULL;
 if(!m||!actor||!actor->bytes||actor->size<0x300||model->root.bytes!=actor->bytes||
    w(actor->bytes+0x2f4)!=0x30801u||!model->work||
    (model->work->room!=0x101&&model->work->room!=0x702)||
    m->b.work!=model->work||m->b.model!=model||!m->bound||!m->complete||!m->sequence_valid)return 0;
 const gh_enemy_entry *entry=m->b.borrowed_resource_entry;
 void *registered=NULL;
 if(!entry||!m->b.borrowed_resource_pools||!m->b.borrowed_resource_handle||
    gh_room_object_lookup(m->b.borrowed_resource_pools,m->b.borrowed_resource_handle,
       GH_ROOM_OBJECT_ENEMY,entry,&registered)||registered!=&entry->object)return 0;
 const gh_actor_model *owner=m->b.borrowed_resource_owner;
 return owner==&entry->initialize.model.model&&owner->work==model->work&&
    owner->pools==m->b.borrowed_resource_pools&&gh_enemy_entry_model_is_md2_grab_lender(owner)&&
    m->b.resource==entry->resource.bytes&&m->b.resource_bytes==entry->resource.size&&
    m->motion.bytes==entry->resource.bytes&&m->motion.size==entry->resource.size&&
    m->motion.offset==w(m->b.resource+0xc88)&&m->sequence_offset==w(m->b.resource+0xc8c);
}

#include "game_actor_motion_r805_attack.h"
#include "game_actor_motion_r301_em0c_attack.h"
/*11BAF8 uses the registered EM4F lender archive in R805 as well. */
static int r805_em4f_grab_impact(const gh_actor_model *model, const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !actor || !actor->bytes || actor->size < 0x300 || model->root.bytes != actor->bytes ||
      w(actor->bytes + 0x2f4) != 0x30801u || !model->work || model->work->room != 0x805 ||
      m->b.work != model->work || m->b.model != model || !m->bound || !m->complete || !m->sequence_valid)
    return 0;
  const gh_enemy_entry *entry = m->b.borrowed_resource_entry;
  void *registered = NULL;
  if (!entry || !m->b.borrowed_resource_pools || !m->b.borrowed_resource_handle ||
      gh_room_object_lookup(m->b.borrowed_resource_pools, m->b.borrowed_resource_handle,
                            GH_ROOM_OBJECT_ENEMY, entry, &registered) ||
      registered != &entry->object)
    return 0;
  const gh_actor_model *owner = m->b.borrowed_resource_owner;
  return owner == &entry->initialize.model.model && owner->work == model->work &&
         owner->pools == m->b.borrowed_resource_pools && owner->motion_owner &&
         gh_r805_em4f_attack_binding(&owner->motion_owner->b) && m->b.resource == entry->resource.bytes &&
         m->b.resource_bytes == entry->resource.size && m->motion.bytes == entry->resource.bytes &&
         m->motion.size == entry->resource.size && m->motion.offset == w(m->b.resource + 0xc88) &&
         m->sequence_offset == w(m->b.resource + 0xc8c);
}

/* CORE035 is the original attached EM0A hold impact on PL00. */
static int em0a_grab_impact_row(const uint8_t *row,unsigned index)
{
 static const uint32_t flags[]={0x00802000u,0x00800000u,0x00c00000u,0x00c00000u};
 return index<4&&w(row)==(index<2?0x1e3e0010u:0x1efe8010u)&&w(row+4)==flags[index]&&
    row[0xbe]==(index<2?2:0)&&row[0x133]==(index<2?7:0x1a)&&
    row[0x12e]==(index==3?7:0)&&!row[0x128]&&!row[0x136];
}

static int player_heat_activation_row(const uint8_t *r,unsigned i)
{
 static const uint8_t parts[]={10,8,7,7,9,10,9,8,10,10,10,8,8,8,8,8,9,8,10,10,0};
 static const uint8_t types[]={0,0,0,9,9,9,0,0,0,0,0,0,0,0,4,4,4,4,7,7,0x15};
 static const uint8_t textures[]={14,14,14,24,24,24,76,76,76,0,11,24,24,24,9,8,8,7,0,0,0};
 static const uint32_t flags[]={0x800000,0x800000,0x800000,0xe00000,0xe00000,0xe00000,
     0xc00000,0xc00000,0xc00000,0xc00000,0x800000,0x802000,0xc02000,0x802000,
     0xc02000,0xc02000,0xc02000,0xc02000,0x800000,0x800000,0xc00000};
 return i<sizeof(parts)&&!r[0x128]&&!r[0x136]&&r[0xbe]==parts[i]&&r[0x133]==types[i]&&
     r[0x12e]==textures[i]&&w(r+4)==flags[i];
}

/* Authored PL00 Heat finish sequence uses all twelve CORE 0:28 rows. */
static int player_heat_finish_row(const uint8_t *r,unsigned i)
{
 static const uint8_t parts[]={10,8,7,7,9,10,9,9,10,9,10,10};
 static const uint8_t types[]={0,0,0,9,9,9,0,0,0,0,7,7};
 static const uint8_t textures[]={14,14,14,24,24,24,76,0,6,51,0,0};
 static const uint32_t headers[]={0x1e3e8010u,0x1e3e8010u,0x1e3e8010u,0x1ebea010u,0x1ebea010u,0x1ebea010u,0x1eeee010u,0x1eeee010u,0x1efee010u,0x1e3e8010u,0x1e3e0010u,0x1e3e8010u};
 static const uint32_t flags[]={0x00800000u,0x00800000u,0x00800000u,0x00e00000u,0x00e00000u,0x00e00000u,0x00c00000u,0x00c00000u,0x00800000u,0x00800000u,0x00800000u,0x00800000u};
 return i<sizeof(parts)&&!r[0x128]&&!r[0x136]&&r[0xbe]==parts[i]&&r[0x133]==types[i]&&
    r[0x12e]==textures[i]&&w(r)==headers[i]&&w(r+4)==flags[i];
}

/* Bank 0/21 is the live God Hand aura once the original Heat sequence ends. */
static int player_heat_active_row(const uint8_t *r,unsigned i)
{
 static const uint8_t parts[]={10,9,8,7,7,0xff,8,9,9,8};
 static const uint8_t types[]={0,0,0,0,0,3,0,0,0x1f,0x1f};
 static const uint8_t textures[]={14,14,14,14,14,29,10,10,12,12};
 static const uint32_t headers[]={0x1e3e8010,0x1e3e8010,0x1e3e8010,0x1e3e8010,0x1e3e8010,
     0x1e3e0010,0x1efee010,0x1efee010,0x1ebea010,0x1ebe8010};
 return i<sizeof(parts)&&!r[0x128]&&!r[0x136]&&r[0xbe]==parts[i]&&r[0x133]==types[i]&&
    r[0x12e]==textures[i]&&w(r)==headers[i]&&w(r+4)==(i<6?0x00802000u:0x00c02000u);
}

static int player_attack_boost_row(const uint8_t *row,unsigned i)
{
 static const uint8_t parts[]={10,10,2,3,2,2,2,2,2,0,0,2,4,2,0};
 static const uint8_t types[]={7,7,9,9,0,0,0,0,0,0x15,0,0,0,0,0};
 static const uint8_t textures[]={0,0,24,24,76,0,32,32,51,0,1,43,14,14,14};
 static const uint32_t flags[]={0x800000,0x800000,0xe00000,0xe00000,0xc00000,0xc00000,
    0x802000,0xc02000,0x800000,0xc00000,0x800000,0x800000,0x800000,0x800000,0x800000};
 return i<sizeof(parts)&&!row[0x128]&&!row[0x136]&&row[0xbe]==parts[i]&&
    row[0x133]==types[i]&&row[0x12e]==textures[i]&&w(row+4)==flags[i];
}


/* EM04 +1BB0 (paired) and +1BB8 (solo) lend different player sequences
 * to 11D4B0. Bank 6C selects a complete EST group for each throw. */
static unsigned r103_boss_throw_count(unsigned kind)
{
 return kind==0x3b?15:kind==1?6:0;
}
static int r103_boss_throw_effect_row(const uint8_t *row,unsigned kind,unsigned index)
{
 static const struct throw_row {uint32_t header,flags;uint8_t delay,part,texture,type;} paired[]={
  {0x1efe8010,0x00c00000,0,25,0x84,0},
  {0x1efe8010,0x00c00000,0,20,0x84,0},
  {0x1e3e0010,0x00800000,0,2,0,7},
  {0x1e3e0010,0x00800000,10,2,0,7},
  {0x1e3e8010,0x00800000,6,0,0,7},
  {0x1e3e0010,0x00800000,0,0,0,7},
  {0x1e3e0010,0x00800000,20,2,0,7},
  {0x1efe8010,0x00c00000,0,0,0x84,0},
  {0x1e3e8010,0x00c00000,4,0,0x33,0},
  {0x1e3e0010,0x00800000,0,0,4,0x14},
  {0x1efe0010,0x00800000,50,0,5,4},
  {0x1efe0010,0x00800000,50,0,5,4},
  {0x1efee010,0x00c00000,0,0,0,0x15},
  {0x1efe8010,0x00c00000,0,0,2,0x15},
  {0x1efe8010,0x00c00000,70,0,0,0},
 },solo[]={
  {0x1e3e0010,0x00800000,50,2,0,7},
  {0x1efe8010,0x00c00000,0,25,0x84,0},
  {0x1efe8010,0x00c00000,0,20,0x84,0},
  {0x1efee010,0x00c00000,50,0,0,0x15},
  {0x1efe8010,0x00c00000,50,0,2,0x15},
  {0x1efe8010,0x00c00000,60,0,0,0},
 };
 const struct throw_row *rows=kind==1?solo:paired;
 return index<r103_boss_throw_count(kind)&&w(row)==rows[index].header&&w(row+4)==rows[index].flags&&
    w(row+12)==rows[index].delay&&row[0xbe]==rows[index].part&&row[0x12e]==rows[index].texture&&
    row[0x133]==rows[index].type&&!row[0x128]&&!row[0x136]&&
    (rows[index].type!=0x15||w(row+0x18c)==(rows[index].texture==2?15u:12u));
}

static unsigned r103_boss_throw_sparks(uint32_t tag,const uint8_t *row)
{
 if(tag!=0x003b006cu&&tag!=0x0001006cu)return 0;
 const unsigned kind=tag>>16,first=kind==1?3:12;
 if(!r103_boss_throw_effect_row(row,kind,first)&&!r103_boss_throw_effect_row(row,kind,first+1))return 0;
 return w(row+0x18c)+1;
}

/* CORE58 groups used by the original 3B/3C paired attack. */
static unsigned r103_pincer_effect_rows(uint32_t index)
{
 switch(index){
 case 0x28:case 0x4f:return 1;
 case 0x32:case 0x34:return 2;
 case 0x33:return 3;
 default:return 0;
 }
}

static int r103_pincer_boss(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<=0x1650||actor->original_vtable214!=0x4479c8)return 0;
 const uint8_t *p=actor->bytes;
 const uint32_t dependency=w(p+0x564);
 return (w(p+0x2fc)>>16)==0x204&&(dependency==0x214||dependency==0x215)&&
    (w(p+0x640)&0xffffu)==dependency-0x214&&p[0x1650]==15;
}

static int r103_pincer_effect_actor(const gh_title_player_view *actor,uint32_t index)
{
 if(!r103_pincer_boss(actor))return 0;
 const uint8_t *p=actor->bytes;
 const unsigned phase=(index==0x34||index==0x4f)?15:11;
 return !p[0x2f4]&&p[0x2f5]==(index==0x32?0x3b:0x3c)&&
    (p[0x2f6]==phase||(phase==15&&p[0x2f6]==16))&&!p[0x2f7];
}

static int r103_pincer_effect_row(const uint8_t *row,uint32_t index,unsigned ordinal)
{
 if(row[0x128]||row[0x136])return 0;
 if(index==0x34){
  if(ordinal==0)return w(row)==0x1e3e0010u&&w(row+4)==0x00800000u&&
      row[0xbe]==20&&row[0x133]==7&&!row[0x12e];
  return ordinal==1&&w(row)==0x1eb00010u&&w(row+4)==0x00c00000u&&
      row[0xbe]==21&&!row[0x133]&&!row[0x12e];
 }
 if(index==0x4f)return !ordinal&&w(row)==0x1efe8010u&&w(row+4)==0x00c00000u&&
     row[0xbe]==20&&row[0x133]==0x1a&&row[0x12e]==132;
 const int foot=index==0x28,dust=!foot&&ordinal+1==r103_pincer_effect_rows(index);
 const unsigned type=foot?0:dust?9:ordinal?0x12:0x1a;
 return w(row)==(foot?0x1efe0010u:dust?0x1e3e8010u:0x1efe8010u)&&
    w(row+4)==(dust?0x00c01000u:0x00c00000u)&&!row[0xbe]&&
    row[0x133]==type&&row[0x12e]==(dust?15u:132u);
}

static int player_step_up_row(const uint8_t *row,unsigned i)
{
 return i<2&&w(row)==(i?0x1e3e8010u:0x1efe0010u)&&w(row+4)==0x00c00000u&&
  w(row+12)==120&&!row[0xbe]&&!row[0x128]&&row[0x133]==(i?0x1a:0)&&!row[0x136];
}

#include "game_effect_r806_counter70.h"
static int em56_counter70_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  if (!c || !b || !b->model || c->configuration_model != b->model || b->work != b->model->work ||
      c->request.bank || c->request.mode || c->request.selector != -1 ||
      c->configuration_nested_scale != w(b->model->root.bytes + 0x114))
    return 0;
  const uint8_t *fx = gh_em56_counter70_effect_record(b->model, c->request.actor);
  return fx && c->request.index == fx[8];
}
static int forward_evade_effect_actor(const gh_title_player_view *actor)
{
 return actor&&actor->bytes&&actor->size>=0x300&&actor->original_vtable214==0x41d220&&
    (w(actor->bytes+0x2fc)>>16)==0x100&&!actor->bytes[0x2f4]&&actor->bytes[0x2f5]==7&&
    actor->bytes[0x2f6]==1&&!actor->bytes[0x2f7];
}

static int r104_charge_actor(const gh_title_player_view *actor)
{
 return actor&&actor->bytes&&actor->size>0x1651&&actor->original_vtable214==0x4479c8&&
    (w(actor->bytes+0x2fc)>>16)==0x203&&w(actor->bytes+0x564)==0x250&&
    w(actor->bytes+0x1644)==0x80000&&!actor->bytes[0x1650]&&!actor->bytes[0x1651];
}

/* R102's authored gate EM0A uses the same CORE58 charge EST members.
 * Keep this identity separate from the R104-only A8 motion effects. */
static int r102_charge_actor(const gh_title_player_view *actor)
{
 /* 1644 is a mutable copy of the spawn flags; the gate clears it on entry. */
 return em0a_attack_room(actor)==0x102&&actor->size>=0x16c8&&
    actor->bytes[0x1651]==2&&!w(actor->bytes+0x16c4);
}

int gh_effect_r102_charge_shake_row(const gh_game_effects *owner,const uint8_t *row)
{
 gh_effect_view est;
 return row&&!gh_effect_est_at_00306030(owner,0x58,0x23,&est)&&est.bytes&&
    est.size>=16+0x2f0&&w(est.bytes+4)==1&&row==est.bytes+16&&
    w(row)==0x1e3e0010u&&w(row+4)==0x00800000u&&!row[0xbe]&&
    !row[0x128]&&row[0x133]==0x18&&!row[0x136]&&
    w(row+0x13c)==0x3c23d70au&&w(row+0x140)==0x3fcccccdu&&
    w(row+0x144)==0x3f800000u&&w(row+0x148)==0x3f800000u&&
    w(row+0x18c)==0xffu;
}

static unsigned em03_sequence_effect_count(unsigned member)
{
 switch(member){
 case 2: case 8: return 10;
 case 0xb: return 3;
 case 0x14: return 13;
 default: return 0;
 }
}

static int em03_sequence_effect_row(unsigned member,const uint8_t *row,unsigned index)
{
 if(member==2||member==8){
  static const uint8_t parts[]={15,15,10,10,15,15,15,15,10,10};
  const int trail=!(index&1);
  return index<sizeof(parts)&&row[0xbe]==parts[index]&&row[0x12e]==(trail?15:0)&&
    !row[0x128]&&!row[0x136]&&row[0x133]==(trail?9:0x12)&&
    w(row)==(trail?0x1e3e8010u:0x1efe8010u)&&w(row+4)==0x00c00000u;
 }
 if(member==0xb){
  static const uint8_t approach_parts[]={0,21,25};
  return index<sizeof(approach_parts)&&row[0xbe]==approach_parts[index]&&
    !row[0x12e]&&!row[0x128]&&!row[0x136]&&row[0x133]==(index?0:7)&&
    w(row)==(index?0x1e360010u:0x1e3e0010u)&&w(row+4)==(index?0x00c00000u:0x00800000u);
 }
 static const uint8_t parts[]={16,10,8,16,14,10,16,0,0,0,0,0,20};
 static const uint8_t textures[]={0,14,14,14,14,14,14,8,10,14,10,14,132};
 if(member!=0x14||index>=sizeof(parts)||row[0xbe]!=parts[index]||row[0x12e]!=textures[index]||
    row[0x128]||row[0x136])return 0;
 const uint32_t properties=!index?0x00802000u:index==12?0x00800000u:0x00c00000u;
 const uint32_t kind=!index?0x1e3e0010u:index==10?0x1efe0010u:0x1efe8010u;
 const unsigned child=!index?7u:index==12?0x1au:0u;
 return w(row)==kind&&w(row+4)==properties&&row[0x133]==child;
}


static unsigned em03_melee_est_lines(unsigned member)
{
 switch(member){
 case 6:case 7:case 9:case 0xa:return 1;
 case 0x1a:case 0x1c:return 2;
 default:return 0;
 }
}

static int wake_strike_effect_row(const uint8_t *row)
{
 const unsigned part=row[0xbe],type=row[0x133],texture=row[0x12e];
 if(row[0x128]||row[0x136])return 0;
 if(!type&&w(row)==0x1e3e8010u){
  if(!texture)return part==21&&w(row+4)==0x00c00000u;
  return texture==14&&w(row+4)==0x00800000u&&
    ((part>=19&&part<=21)||(part>=23&&part<=25));
 }
 if(type!=9||(part!=20&&part!=24)||w(row+4)!=0x00c02000u)return 0;
 if(texture==15)return w(row)==0x1ebe8010u;
 return texture==24&&w(row)==(part==20?0x1e1ea010u:0x1e1ee010u);
}

static int r104_held_impact_row(const uint8_t *row,unsigned index)
{
 static const uint32_t flags[]={0x1e3e0010,0x1efe8010,0x1efe0010,0x1efe0010,0x1efe8010,0x1efe0010};
 static const uint32_t attachment[]={0x00802000,0x00c00000,0x00c00000,0x00c00000,0x00c00000,0x00800000};
 static const uint8_t part[]={16,0,0,0,0,0xff};
 static const uint8_t child[]={7,0,0,0,0x1a,4};
 static const uint8_t texture[]={0,51,132,7,0,5};
 return index<sizeof(child)&&w(row)==flags[index]&&w(row+4)==attachment[index]&&
     row[0xbe]==part[index]&&!row[0x128]&&!row[0x136]&&
     row[0x133]==child[index]&&row[0x12e]==texture[index];
}

/* Only1A84 has an effect in the three paired EM50 holds. Its original
 * frame-zero SEQ requests an explicit PL00 part0 with unit scale. */
static int r202_hold_birth(const gh_actor_model *model,const gh_effect_create_request *q)
{
 if(!q||!model||q->bank!=0xa8||q->index!=0x19||q->mode!=-1||q->selector!=-1||
    !q->actor||q->actor->bytes!=model->root.bytes||!gh_actor_motion_bound_r202_pair(model->motion_owner))return 0;
 const gh_actor_motion *motion=model->motion_owner;const uint8_t *p=q->actor->bytes;
 if(w(p+0x2f4)!=0x30901u||h(p+0x3ae)!=1||!(p[0x410]&0x80)||
    motion->sequence_stage||!motion->sequence_effect_gate||memcmp(p+0x41c,&motion->sequence_time,4)||
    !isfinite(motion->sequence_time)||!isfinite(motion->sequence_window)||motion->sequence_window<=0||
    motion->sequence_time<0||motion->sequence_time>=motion->sequence_window)return 0;
 const size_t off=motion->sequence_offset,bytes=motion->b.resource_bytes;
 if(off>bytes||bytes-off<0x20)return 0;
 const uint8_t *seq=motion->b.resource+off;const size_t at=h(seq+0x14);
 if(memcmp(seq,"SEQ",4)||seq[0x1c]!=1||h(seq+0x16)!=1||at<0x20||at>bytes-off||bytes-off-at<12)return 0;
 const uint8_t *record=seq+at,*queue=p+0x3b0;
 return !memcmp(record,(const uint8_t[]){255,255,255,255,0,0,0,0xa8,0x19,0,1,0},12)&&
    queue[0]==0xa8&&queue[1]==0x19&&w(queue+4)==UINT32_MAX&&!queue[8]&&queue[9]==1;
}
gh_effect_status gh_effect_create_r202_hold_0014fb48(gh_effect_create_call *call,const gh_effect_create_request *q,uint32_t scale,const gh_actor_model *model)
{
 if(scale!=0x3f800000u||!r202_hold_birth(model,q))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_create_begin(call,q);
 if(!status){call->configuration_model=model;call->configuration_nested_scale=scale;call->configuration_held_impact_part_zero=1;}
 return status;
}
static int r202_hold_request(const gh_effect_create_call *call,const gh_effect_create_bindings *b)
{
 return b->model&&call->configuration_model==b->model&&b->model->work==b->work&&
    call->configuration_held_impact_part_zero==1&&call->configuration_nested_scale==0x3f800000u&&
    !call->configuration_nested_group&&!call->attachment_selector&&r202_hold_birth(b->model,&call->request);
}
static int r202_hold_row(const gh_game_effects *owner,gh_effect_view row)
{
 gh_effect_view est;
 if(!row.bytes||row.size!=0x2f0||gh_effect_est_at_00306030(owner,0xa8,0x19,&est)||
    !est.bytes||est.size<16+6*0x2f0||w(est.bytes+4)!=6)return 0;
 for(unsigned i=0;i<6;i++)if(row.bytes==est.bytes+16+i*0x2f0)return r104_held_impact_row(row.bytes,i);
 return 0;
}
#include "game_effect_r205_em1a_melee.inc"
#include "game_effect_r300_md3_attack.inc"
static int r200_em1a_effect_actor(const gh_title_player_view *actor)
{
  if (!actor || !actor->bytes || actor->size <= 0x1651 || actor->original_vtable214 != 0x4479c8 ||
      (w(actor->bytes + 0x2fc) >> 16) != 0x201 || w(actor->bytes + 0x564) != 0x21a || actor->bytes[0x1650])
    return 0;
  const uint8_t *p = actor->bytes;
  const unsigned stamp = h(p + 0x640), flags = w(p + 0x1644);
  return p[0x1651] == stamp && w(p + 0x1648) == 0x21a && !w(p + 0x164c) &&
         ((stamp == 0 && !flags) || (stamp == 8 && flags == 0x40000008u) ||
          ((stamp == 9 || stamp == 0x16) && flags == 0x40000000u) || (stamp == 0xf && !flags) ||
          (stamp == 0x10 && flags == 8));
}

static int r400_ambient_effect_owner(const gh_actor_model *, const gh_title_player_view *);
/* Raw actor identity remains valid after the trail leaves its source C1.
 * Resource ownership is checked separately by strike_trail_owner. */
static int r600_md4_trail_actor(const gh_title_player_view *actor)
{
  if (!actor || !actor->bytes || actor->size < 0x1978 || actor->original_vtable214 != 0x4479c8)
    return 0;
  const uint8_t *p = actor->bytes;
  const unsigned stamp = h(p + 0x640);
  return (w(p + 0x2fc) >> 16) == 0x20d && w(p + 0x564) == 0x22c && stamp >= 20 && stamp <= 25 &&
         !p[0x1650] && p[0x1651] == stamp && w(p + 0x1644) == 0x44020000u && w(p + 0x1648) == 0x21a &&
         w(p + 0x164c) == 1;
}
static int r600_md4_trail_owner(const gh_actor_model *model, const gh_title_player_view *actor)
{
  const gh_enemy_entry *entry = model ? model->enemy_entry : NULL;
  if (!entry || !model->work || model->work->room != 0x600 || actor != &entry->object.view ||
      !r600_md4_trail_actor(actor))
    return 0;
  /* Use the model's own resource, independently of a later borrowed clip. */
  const gh_actor_motion_bindings binding = {.model = (gh_actor_model *)model,
                                            .work = model->work,
                                            .resource = entry->resource.bytes,
                                            .resource_bytes = entry->resource.file_extent};
  return gh_r600_reinforcement_resource(&binding);
}
static int em2c_trail_actor(const gh_title_player_view *actor)
{
  if (!actor || !actor->bytes || actor->size < 0x1898 || actor->original_vtable214 != 0x4479c8)
    return 0;
  const uint8_t *p = actor->bytes;
  return r600_md4_trail_actor(actor) ||
         ((w(p + 0x2fc) >> 16) == 0x244 && w(p + 0x564) == 0x22c && h(p + 0x640) == 1 && p[0x1650] == 35 &&
         p[0x17c3] == 1 && w(p + 0x1644) == 0x64080000u && h(p + 0x1648) == 0x21a && w(p + 0x164c) == 1);
}
static int em10_trail_actor(const gh_title_player_view *actor)
{
  if (!actor || !actor->bytes || actor->size < 0x1898 || actor->original_vtable214 != 0x4479c8 ||
      (w(actor->bytes + 0x2fc) >> 16) != 0x210 || actor->bytes[0x1650] ||
      h(actor->bytes + 0x640) != actor->bytes[0x1651])
    return 0;
  const unsigned slot = actor->bytes[0x1651], dep = w(actor->bytes + 0x564);
  return (dep == 0x248 && (slot == 0 || slot == 5)) || (dep == 0x24c && (slot == 1 || slot == 4));
}
/* A retained trail owns its original registered EM01 source, independently
 * of a later C1 or a dropped shield. Never reauthorize by current attack phase. */
static int r200_em1a_group_trail_owner(const gh_actor_model *model, const gh_title_player_view *actor)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || actor != &e->object.view || !r200_em1a_effect_actor(actor))
    return 0;
  const gh_actor_motion_bindings b = {.model = (gh_actor_model *)model,
                                      .work = model->work,
                                      .resource = e->resource.bytes,
                                      .resource_bytes = e->resource.file_extent};
  return gh_r200_em1a_group_resource(&b);
}
static int strike_trail_owner(const gh_actor_model *model, const gh_title_player_view *actor)
{
  if (!model || !model->work)
    return 0;
  return r300_md3_trail_owner(model,actor) || r205_em1a_melee_owner(model,actor) || r600_md4_trail_owner(model, actor) ||
         (model->work->room == 0x200 && r200_em1a_group_trail_owner(model,actor)) ||
         (em10_trail_actor(actor) && r400_ambient_effect_owner(model, actor)) ||
         (model->work->room == 0x803 && em2c_trail_actor(actor) && model->enemy_entry &&
          gh_enemy_entry_model_has_registered_resource(model) &&
          model->enemy_entry->object.view.bytes == actor->bytes &&
          gh_enemy_mixed_matches_runtime(&model->enemy_entry->request, 0x803, 0x22c));
}
static int r200_em1a_melee_row(const uint8_t *row,unsigned index)
{
 static const uint8_t parts[]={25,24,21,21};
 static const uint8_t children[]={0x12,0x20,0x12,0x20};
 static const uint32_t flags[]={0x1efe8010u,0x1e3e8010u,0x1efe8010u,0x1e3e0010u};
 return index<4&&w(row)==flags[index]&&w(row+4)==0x00c00000u&&row[0xbe]==parts[index]&&
    !row[0x128]&&row[0x133]==children[index]&&!row[0x136];
}

#include "game_effect_r607_player_hold.inc"

gh_effect_status gh_effect_create_actor_sequence_in_room_0014fb48(gh_effect_create_call *call,
 const gh_effect_create_request *request,uint32_t scale,const gh_boot_work *work)
{
 if(!request||!request->actor||request->selector!=-1||!scale||
    (scale&0x80000000u)||(scale&0x7f800000u)==0x7f800000u)return GH_EFFECT_UNSUPPORTED;
 const gh_title_player_view *actor=request->actor;
 const int held_impact=request->bank==0xa8&&request->index==0x19&&request->mode==-1;
 if (request->bank == 1 && om359_sequence_index(request->index)) {
   /*14FB48's OM59 SEQ carries mode in queue+4. The true synchronous
   * producer is authenticated again before creating any native emitter. */
   if (!work || work->room != 0x201 || !actor->bytes || actor->size != 0xa00 ||
       actor->alias_f0 != actor->bytes + 0xb0 || actor->original_vtable214 != 0x427cf0 ||
       w(actor->bytes + 0x214) != 0x427cf0 || h(actor->bytes + 0x2fe) != 0x359 ||
       request->mode != (request->index <= 6 ? -1 : 1) || scale != w(actor->bytes + 0x114))
     return GH_EFFECT_UNSUPPORTED;
 } else if (held_impact) {
   if (scale != 0x3f800000u || !actor->bytes || actor->size < 0x300 ||
       actor->original_vtable214 != 0x41d220 || (w(actor->bytes + 0x2fc) >> 16) != 0x100 ||
       w(actor->bytes + 0x2f4) != 0x00030901u)
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 1 && request->index >= 13 && request->index <= 15 && !request->mode) {
   unsigned phase = request->index == 13 ? 3u : request->index == 14 ? 7u : 5u;
   if (!work || work->room != 0x700 || !actor->bytes || actor->size < 0x1688 ||
       actor->original_vtable214 != 0x41d220 || w(actor->bytes + 0x214) != 0x41d220 ||
       (w(actor->bytes + 0x2fc) >> 16) != 0x100 || w(actor->bytes + 0x2f4) != (0x3700u | (phase << 16)) ||
       scale != w(actor->bytes + 0x114))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0 && request->index == 0x24 && !request->mode) {
   if (!work || work->room != 0x103 || !actor->bytes || actor->size <= 0x1684 ||
       actor->original_vtable214 != 0x41d220 || w(actor->bytes + 0x214) != 0x41d220 ||
       (w(actor->bytes + 0x2fc) >> 16) != 0x100 || w(actor->bytes + 0x2f4) != 0x00011900u ||
       scale != w(actor->bytes + 0x114) || actor->bytes[0x1684] != 1)
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0 && request->index == 0x39 && request->mode == 0) {
   if (!actor->bytes || actor->size < 0x300 || actor->original_vtable214 != 0x41d220 ||
       (w(actor->bytes + 0x2fc) >> 16) != 0x100 || actor->bytes[0x2f4] || actor->bytes[0x2f5] != 0x23 ||
       actor->bytes[0x2f6] != 1 || actor->bytes[0x2f7])
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0 && request->index == 0x38 && !request->mode) {
   if (!devil_player_hold_room(work) || !actor->bytes || actor->size < 0x300 ||
       actor->original_vtable214 != 0x41d220 || (w(actor->bytes + 0x2fc) >> 16) != 0x100 ||
       w(actor->bytes + 0x2f4) != 0x00010d01u || scale != w(actor->bytes + 0x114))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0 && request->index == 0x4d && !request->mode) {
   /* PL00's wake-up strike queues its own frame-zero SEQ on either selection path. */
   if (!actor->bytes || actor->size < 0x300 || actor->original_vtable214 != 0x41d220 ||
       w(actor->bytes + 0x214) != actor->original_vtable214 || (w(actor->bytes + 0x2fc) >> 16) != 0x100 ||
       (w(actor->bytes + 0x2f4) & 0x00ffffffu) != 0x00010401u || scale != w(actor->bytes + 0x114))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0 && request->index >= 0x29 && request->index <= 0x2b && !request->mode) {
   if (!forward_evade_effect_actor(actor))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0 &&
            ((request->index == 0x3e && request->mode == -1) ||
             (request->index == 0x3f && request->mode == -1 && actor->bytes && actor->size >= 0x300 &&
              w(actor->bytes + 0x2f4) == 0x00013100u) ||
             (request->index == 0x42 && !request->mode) ||
             (request->index == 0x28 && !request->mode && actor->bytes && actor->size > 0x1684 &&
              actor->bytes[0x2f4] == 0 && actor->bytes[0x2f5] == 9 && actor->bytes[0x2f6] == 1 &&
              !actor->bytes[0x2f7] && actor->bytes[0x1684] == 1) ||
             (request->index == 0x22 && request->mode == -1 && actor->bytes && actor->size > 0x1684 &&
              actor->bytes[0x2f4] == 0 && actor->bytes[0x2f5] == 8 && actor->bytes[0x2f6] == 1 &&
              !actor->bytes[0x2f7] && actor->bytes[0x1684] == 1) ||
             (request->index == 0x35 && request->mode == -1))) {
   if (!actor->bytes || actor->size < 0x300 || actor->original_vtable214 != 0x41d220 ||
       (w(actor->bytes + 0x2fc) >> 16) != 0x100)
     return GH_EFFECT_UNSUPPORTED;
   if (request->index == 0x35 && (actor->bytes[0x2f4] != 1 || actor->bytes[0x2f5] != 8 ||
                                  actor->bytes[0x2f6] != 3 || actor->bytes[0x2f7]))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x6c && r103_boss_throw_count(request->index) && request->mode == -1) {
   if (!actor->bytes || actor->size < 0x300 || actor->original_vtable214 != 0x41d220 ||
       (w(actor->bytes + 0x2fc) >> 16) != 0x100 || actor->bytes[0x2f4] != 1 || actor->bytes[0x2f5] != 0xf ||
       actor->bytes[0x2f6] != 1 || actor->bytes[0x2f7] != (request->index == 0x3b))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && (request->index == 0x27 || request->index == 0x59) && !request->mode) {
   const int16_t escape_room = em00_escape_effect_room(actor);
   const int west31 = escape_room == 0x100 && (w(actor->bytes + 0x640) & 0xffffu) == 31;
   if ((!escape_room && !em00_escape_effect_actor(actor)) || actor->bytes[0x2f4] != 1 ||
       actor->bytes[0x2f5] != 0x1d ||
       ((escape_room == 0x101 || escape_room == 0x102 || west31) && actor->bytes[0x2f7] != 1) ||
       (west31 && actor->bytes[0x2f6] != 1))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0xa8 && em03_melee_est_lines(request->index) && !request->mode) {
   if (!r104_charge_actor(actor) || actor->bytes[0x2f4] || actor->bytes[0x2f5] != 0x15 ||
       actor->bytes[0x2f6] != 1 || actor->bytes[0x2f7])
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0xa8 && request->index == 0x13 && !request->mode) {
   if (!r104_charge_actor(actor) || actor->bytes[0x2f4] || actor->bytes[0x2f5] != 0x21 ||
       actor->bytes[0x2f6] != 1 || actor->bytes[0x2f7])
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && (request->index == 0x1b || request->index == 0x23) && !request->mode) {
   if (!work || work->room != 0x102 || !r102_charge_actor(actor) || w(actor->bytes + 0x2f4) != 0x00031a00u)
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && request->index == 0x1a && request->mode >= -1 && request->mode <= 0) {
   if ((!r104_charge_actor(actor) && (!work || work->room != 0x102 || !r102_charge_actor(actor))) ||
       actor->bytes[0x2f4] || actor->bytes[0x2f5] != 0x1a ||
       actor->bytes[0x2f6] > (request->mode == -1 ? 0u : 1u) || actor->bytes[0x2f7])
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0xa8 && em03_sequence_effect_count(request->index) && !request->mode) {
   const int approach = request->index == 0xb;
   const unsigned move = approach ? 0xb : request->index == 0x14 ? 0x23 : 0x16;
   if (!r104_charge_actor(actor) || actor->bytes[0x2f4] || actor->bytes[0x2f5] != move ||
       actor->bytes[0x2f6] != (approach ? 3 : 1) || actor->bytes[0x2f7] > (approach ? 1 : 0))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && request->index == 0x1c && request->mode == -1) {
   if ((!r104_charge_actor(actor) && (!work || work->room != 0x102 || !r102_charge_actor(actor))) ||
       actor->bytes[0x2f4] || actor->bytes[0x2f5] != 0x1a || actor->bytes[0x2f6] != 4 ||
       actor->bytes[0x2f7])
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && (request->index == 0x2b || request->index == 0x46) && !request->mode) {
   const int16_t room = wide_strike_effect_room(actor, request->index);
   if (!room || actor->bytes[0x2f4] || actor->bytes[0x2f5] != 0x15)
     return GH_EFFECT_UNSUPPORTED;
   if (room == 0x105 &&
       (!work || work->room != 0x105 || w(actor->bytes + 0x2f4) != 0x00011500u || scale != 0x3f851eb8u))
     return GH_EFFECT_UNSUPPORTED;
   /* R100 kind202's EM02 row19C/SEQ1A9680 publishes the six-row 58:2B trail.
   * Keep its begin tuple narrow; emitter consumers retain the owner later. */
   if (request->index == 0x2b && (w(actor->bytes + 0x640) & 0xffffu) == 20 &&
       (w(actor->bytes + 0x2f4) != 0x00011500u || scale != w(actor->bytes + 0x114)))
     return GH_EFFECT_UNSUPPORTED;
   if (request->index == 0x46 && (w(actor->bytes + 0x640) & 0xffffu) == 10 &&
       (actor->bytes[0x2f6] != 1 || actor->bytes[0x2f7]))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && r103_em0a_slide_rows(request->index) && !request->mode) {
   const unsigned phase = em0a_slide_phase(request->index);
   /* R100 uses the typed model wrapper below, including the two distinct
   * original 1F/17 ESTs. The existing R103 producer scope is unchanged. */
   if (request->index == 0x1f || request->index == 0x17 || !r103_em0a_effect_actor(actor) ||
       actor->bytes[0x2f4] || actor->bytes[0x2f5] != 0x19 || actor->bytes[0x2f6] != phase ||
       actor->bytes[0x2f7])
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 &&
            (request->index == 0x1d || request->index == 0x1e || request->index == 0x24) &&
            !request->mode) {
   const int16_t room = em0a_attack_room(actor);
   if (!em0a_attack_effect_count(room, request->index) || actor->bytes[0x2f4] ||
       actor->bytes[0x2f5] != 0x15 ||
       (request->index == 0x24 && (actor->bytes[0x2f6] != 1 || actor->bytes[0x2f7])))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && (request->index == 0x50 || request->index == 0x14) && !request->mode) {
   if (!r103_paired_kick_actor(actor) || actor->bytes[0x2f4] || actor->bytes[0x2f5] != 0x17 ||
       actor->bytes[0x2f6] != 1 || actor->bytes[0x2f7] != 1)
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && r103_pincer_effect_rows(request->index) && !request->mode) {
   if (!r103_pincer_effect_actor(actor, request->index))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && request->index == 0x48 && !request->mode) {
   /*14FB48's common wrapper has no work argument. The registered model,
    *paid50 ledger and exact EAC/SEQ are checked at factory consumption. */
   if ((em0f_route_effect_room(actor) != 0x101 &&
        ((work && work->room != 0x700) || em0f_route_effect_room(actor) != 0x700)) ||
       actor->size < 0x17b8 || (w(actor->bytes + 0x2f4) & 0xffffu) != 0x0801 || actor->bytes[0x2f6] != 1 ||
       actor->bytes[0x2f7] != 2 || w(actor->bytes + 0x17b4) != 50)
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && request->index == 0x5c && !request->mode) {
   if ((em0f_route_effect_room(actor) != 0x101 && em0f_route_effect_room(actor) != 0x700 && !r603_short_actor(actor)) || actor->bytes[0x2f4] ||
       actor->bytes[0x2f5] != 0x15 || actor->bytes[0x2f6] != 1 || actor->bytes[0x2f7])
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && request->index == 0x5f && !request->mode) {
   if ((em0f_route_effect_room(actor) != 0x101 && em0f_route_effect_room(actor) != 0x700) || actor->bytes[0x2f4] || actor->bytes[0x2f5] != 0x63 ||
       actor->bytes[0x2f6] != 3 || actor->bytes[0x2f7])
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && request->index == 0x66 && !request->mode) {
   if ((!r205_em1a_melee_actor(actor) && !r200_em1a_effect_actor(actor) && !(work && work->room == 0x400 && em10_trail_actor(actor)) &&
        !(work && work->room == 0x803 && em2c_trail_actor(actor)) &&
        !(work && work->room == 0x600 && r600_md4_trail_actor(actor))) ||
       w(actor->bytes + 0x2f4) != 0x00011500u)
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && request->index == 0x5d && !request->mode) {
   if (!em0f_route_effect_room(actor))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && request->index == 0x3f && !request->mode) {
   if (!devil_effect_actor(actor, actor))
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && devil_melee_effect_index(request->index) && !request->mode) {
   const int child222 = request->index == 0xb0 && work && work->room == 0x301 &&
                        actor->original_vtable214 == 0x4479c8 && (w(actor->bytes + 0x2fc) >> 16) == 0x220 &&
                        w(actor->bytes + 0x564) == 0x222;
   if ((!child222 && !devil_effect_actor(actor, actor)) || actor->bytes[0x2f4] ||
       actor->bytes[0x2f5] != 0x15 ||
       actor->bytes[0x2f6] != (request->index == 0x4e || request->index == 0xb0) || actor->bytes[0x2f7])
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && devil_combo_effect_rows(request->index) && !request->mode) {
   const unsigned phase = request->index >= 0x49 ? request->index - 0x49 : request->index - 0x35;
   if (!devil_effect_actor(actor, actor) || actor->bytes[0x2f4] || actor->bytes[0x2f5] != 0x16 ||
       actor->bytes[0x2f6] != 3 + phase * 2)
     return GH_EFFECT_UNSUPPORTED;
 } else if (request->bank == 0x58 && devil_ranged_effect_rows(request->index) && !request->mode) {
   if (!devil_effect_actor(actor, actor) || actor->bytes[0x2f4] || actor->bytes[0x2f5] != 0x23 ||
       actor->bytes[0x2f7] != 2)
     return GH_EFFECT_UNSUPPORTED;
 } else {
   if (request->bank != 0x58 ||
       (request->index != 0x2d && request->index != 0x2c && request->index != 0x5a) || request->mode)
     return GH_EFFECT_UNSUPPORTED;
   const int wave4_short = request->index == 0x2c && r101_wave4_em27_actor(actor) &&
                           (w(actor->bytes + 0x2f4) & 0x00ffffffu) == 0x00011500u && !actor->bytes[0x2f7];
   if (request->index != 0x2d && !wave4_short && !em00_family_attack_actor(actor) &&
       !(request->index == 0x2c && r200_short_attack_trail_actor(actor) &&
         w(actor->bytes + 0x2f4) == 0x00011500u))
     return GH_EFFECT_UNSUPPORTED;
 }
 gh_effect_status status=gh_effect_create_begin(call,request);
 if(!status){
  call->configuration_nested_scale=scale;
  call->configuration_held_impact_part_zero=(uint8_t)held_impact;
  /* The explicit-part 306900 initializes config itself. */
  if(!held_impact&&actor->bytes&&actor->size>=0x436&&(actor->bytes[0x434]&2u))
   call->configuration_nested_flags=0x80;
 }
 return status;
}

/* Native incarnation only; never copied to original payloads or original MT. */
static atomic_uint_fast64_t effect_owner_sequence=ATOMIC_VAR_INIT(0);
static uint64_t next_effect_owner_identity(void)
{
 uint_fast64_t old=atomic_load_explicit(&effect_owner_sequence,memory_order_relaxed);
 while(old<UINT64_MAX)
  if(atomic_compare_exchange_weak_explicit(&effect_owner_sequence,&old,old+1,
      memory_order_relaxed,memory_order_relaxed))return (uint64_t)old+1;
 return 0;
}
static int timed_em0a_request(const gh_actor_model *model,const gh_title_player_view *actor,unsigned index)
{
 if(!em0a_timed_index(index))return 0;
 const uint8_t *record=gh_effect_registered_em0a_timed_record(model,actor);
 return record&&record[8]==index;
}

/* Each attack issues one bank 58 record. Check the actual
 * completed call, including the previous SEQ release, before reading the owner's SEQ. */
static const uint8_t *own_attack_record(const gh_actor_model *model,size_t row,
 unsigned blend,unsigned index)
{
 const gh_enemy_entry *entry=model->enemy_entry;const gh_object_view *r=&entry->resource;
 const int long_em27=row==0x6b8,attack=long_em27||row==0x19c||row==0x144;
 const int sweep=row==0x8d8&&index==0x26;
 const int md2_alt=sweep||(row==0x8cc&&index==0x22)||(row==0x8e4&&index==0x24);
 const size_t candidate=row+((long_em27||md2_alt||index==0x46||index==0x5a)?8u:4u);
 const int directional=attack||md2_alt||(row==0x8e4&&index==0x20);
 if(directional&&(entry->object.view.size<=0x17c3||entry->object.view.bytes[0x17c3]>1))return NULL;
 /* MD2 retains the selected side without changing SEQ flags 7 to 3. */
 const unsigned mirror=directional?2u*entry->object.view.bytes[0x17c3]:0u;
 if(!r->bytes||r->file_extent<candidate+4)return NULL;
 const gh_actor_motion *m=model->motion_owner;
 if(!m||!m->bound||!m->complete||!m->sequence_valid||m->b.model!=model||m->b.work!=entry->b.work||
    m->b.resource!=r->bytes||m->b.resource_bytes!=r->file_extent||m->motion.bytes!=r->bytes||
    m->motion.size!=r->file_extent||m->motion.offset!=w(r->bytes+row)||
    m->sequence_offset!=w(r->bytes+candidate)||m->flags!=mirror||m->start_frame_bits||m->blend_frames!=blend||
    m->b.borrowed_resource_owner||m->b.borrowed_resource_entry||m->b.borrowed_resource_pools||
    m->b.borrowed_resource_handle||m->b.borrowed_resource_snapshot_known)return NULL;
 const gh_actor_motion_invocation *call=&m->original_call;
 if(!call->complete||call->model!=model||call->work!=entry->b.work||call->resource!=r->bytes||
    call->resource_bytes!=r->file_extent||call->motion_offset!=m->motion.offset||
    call->candidate_offset!=m->sequence_offset||call->start_frame_bits||call->blend_frames!=blend||
    call->flags!=mirror||!call->release_previous||m->sequence_offset>r->file_extent||
    r->file_extent-m->sequence_offset<0x20)return NULL;
 const uint8_t *seq=r->bytes+m->sequence_offset;const size_t offset=h(seq+0x14);
 if(memcmp(seq,"SEQ\0",4)||seq[0x1c]!=1||h(seq+0x16)!=1||
    offset<0x20||offset>r->file_extent-m->sequence_offset||r->file_extent-m->sequence_offset-offset<12)return NULL;
 const uint8_t *record=seq+offset;
 return !w(record)&&h(record+4)==(long_em27||sweep?1:0)&&record[7]==0x58&&record[8]==index&&
    record[9]==0xff&&record[10]==(attack||sweep?3:7)?record:NULL;
}

/* 21F658 calls 2A8578 with a3=10 and t1=0. 2C7F00 emits 58:31
 * only in the frame-one window. The caller can already have advanced +430. */
const uint8_t *gh_effect_registered_em27_long_source(const gh_actor_model *model,
 const gh_title_player_view *actor)
{
 if((!linked_md0_owner(model,actor)&&!r204_far_attack_owner(model,actor))||actor->size<=0x17c3||
    w(actor->bytes+0x2f4)!=0x00011500u)return NULL;
 const uint8_t *record=own_attack_record(model,0x6b8,10,0x31);
 if(!record||record[6]||record[11])return NULL;
 return record;
}

static const uint8_t *sampled_em27_record(const gh_actor_model *model,
 const gh_title_player_view *actor,const uint8_t *record)
{
 if(!record||record[6]||record[11])return NULL;
 const float frame=h(record+4);
 const gh_actor_motion *m=model->motion_owner;
 if(m->sequence_stage||!m->sequence_effect_gate||!(actor->bytes[0x410]&0x80)||
    h(actor->bytes+0x3ae)!=1||memcmp(actor->bytes+0x41c,&m->sequence_time,4)||
    !isfinite(m->sequence_time)||!isfinite(m->sequence_window)||m->sequence_time<frame||
    m->sequence_time>=frame+m->sequence_window)return NULL;
 return record;
}

const uint8_t *gh_effect_registered_em27_long_record(const gh_actor_model *model,
 const gh_title_player_view *actor)
{
 return sampled_em27_record(model,actor,gh_effect_registered_em27_long_source(model,actor));
}

const uint8_t *gh_effect_registered_em27_short_source(const gh_actor_model *model,
 const gh_title_player_view *actor)
{
  if (model && model->motion_owner &&
      ((r205_carrier_trail_owner(model, actor) && gh_r205_carrier_attack_row(model->motion_owner)) ||
       (r300_carrier_trail_owner(model,actor)&&gh_r300_carrier_attack_bound(model->motion_owner)) ||
       gh_r702_plain_binding(&model->motion_owner->b) || r204_far_attack_owner(model, actor) ||
       gh_stage2_md0_attack_bound(model->motion_owner)) &&
      actor == &model->enemy_entry->object.view && w(actor->bytes + 0x2f4) == 0x11500) {
    const gh_actor_motion *m = model->motion_owner;
    const uint8_t *r = model->enemy_entry->resource.bytes;
    const unsigned rows[] = {0x144, 0x19c};
    for (unsigned i = 0; i < 2; i++)
      for (unsigned hot = 0; hot < 2; hot++)
        if (m->motion.offset == w(r + rows[i]) && m->sequence_offset == w(r + rows[i] + 4 + 4 * hot)) {
          const unsigned member = i ? (hot ? 0x46 : 0x2b) : (hot ? 0x5a : 0x2c);
          const uint8_t *record = own_attack_record(model, rows[i], 10, member);
          return record && !record[6] && !record[11] ? record : NULL;
        }
    return NULL;
  }

 const int twin=registered_twin_effect_actor(model,actor);
 const int alternate=gh_enemy_entry_model_is_r103_balcony(model)||gh_effect_r101_em27_attack_owner(model,actor);
 if((!twin&&((!gh_enemy_entry_model_is_r105_em27(model)&&!alternate)||
    !linked_md0_owner(model,actor)))||w(actor->bytes+0x2f4)!=0x11500)return NULL;
 /* Validate the actual retained pair before looking up the frame-zero effect. */
 const gh_actor_motion *m=model->motion_owner;
 if(!m)return NULL;
 const gh_object_view *resource=&model->enemy_entry->resource;
 unsigned variant;
 const gh_em27_short_attack *r=gh_em27_short_pair(resource->bytes,resource->file_extent,
    m->motion.offset,m->sequence_offset,&variant);
 if(!r||!r->effect[variant]||(twin?!variant:(variant&&!alternate)))return NULL;
 const uint8_t *record=own_attack_record(model,r->row,10,r->effect[variant]);
 return record&&!record[6]&&!record[11]?record:NULL;
}

const uint8_t *gh_effect_registered_em27_short_record(const gh_actor_model *model,
 const gh_title_player_view *actor)
{
 return sampled_em27_record(model,actor,gh_effect_registered_em27_short_source(model,actor));
}

#include "game_actor_motion_r701_melee.h"
/*EM1D MD4:6D0 publishes BA/frame0 or BB/frame1. Authenticate the
 *SEQ at birth; captured particles retain the registered part/resource. */
static const uint8_t *r701_em16_effect_record(const gh_actor_model *model,
                                              const gh_title_player_view *actor)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || actor != &e->object.view || !gh_r701_melee_resource(&m->b, 0x216) ||
      m->b.model != model || w(actor->bytes + 0x2f4) != 0x11500u ||
      !gh_r701_melee_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                m->blend_frames, m->flags) ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return NULL;
  const uint8_t *r = e->resource.bytes;
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  const unsigned hot = seq == w(r + 0x6d8);
  if (m->motion.offset != w(r + 0x6d0) || (seq != w(r + 0x6d4) && !hot) || seq > n || n - seq < 0x20)
    return NULL;
  const uint8_t *h0 = r + seq;
  const size_t off = h(h0 + 0x14);
  if (memcmp(h0, "SEQ\0", 4) || h0[0x1c] != 1 || h(h0 + 0x16) != 1 || off < 0x20 || off > n - seq ||
      n - seq - off < 12)
    return NULL;
  const uint8_t *fx = h0 + off;
  if (w(fx) || h(fx + 4) != hot || fx[6] || fx[7] != 0x58 || fx[8] != (hot ? 0xbb : 0xba) ||
      fx[9] != 0xff || fx[10] != 7 || fx[11])
    return NULL;
  return sampled_em27_record(model, actor, fx);
}

static const uint8_t *r701_sequence_request_record(const gh_actor_model *, const gh_title_player_view *,
                                                   unsigned, int32_t);
/* Original239B88 second C1:103C/1040, release0, blend3. Both
 * mirrored native MD3 calls issue the same literal mode0 partFF record. */
const uint8_t *gh_effect_r700_em0f_combo5f_record(const gh_actor_model *model,
                                               const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || m->b.model != model || !gh_r700_wave_walk_binding(&m->b) ||
      e->request.dependency_kind != 0x20f || actor != &e->object.view ||
      model->root.bytes != actor->bytes || w(actor->bytes + 0x2f4) != 0x36300u ||
      actor->bytes[0x17c3] > 1 || !m->bound || !m->complete || !m->sequence_valid || m->start_frame_bits ||
      m->blend_frames != 3 || m->flags != 2u * actor->bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, m->flags, 0, 0) ||
      m->motion.offset != w(e->resource.bytes + 0x103c) ||
      m->sequence_offset != w(e->resource.bytes + 0x1040))
    return NULL;
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32)
    return NULL;
  const uint8_t *s = e->resource.bytes + seq;
  const unsigned off = h(s + 20);
  const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0x5f, 0xff, 5, 0};
  if (memcmp(s, "SEQ\0", 4) || s[28] != 1 || h(s + 22) != 1 || off < 32 || off > n - seq ||
      n - seq - off < 12 || memcmp(s + off, literal, 12))
    return NULL;
  return sampled_em27_record(model, actor, s + off);
}
static int registered_attack_request(const gh_actor_model *model,
 const gh_title_player_view *actor,unsigned member)
{
  if ((member == 0x2b || member == 0x2c || member == 0x46 || member == 0x5a) &&
      (r205_carrier_trail_owner(model, actor)||
       (r300_carrier_trail_owner(model,actor)&&gh_r300_carrier_attack_bound(model->motion_owner)))) {
    const uint8_t *r = gh_effect_registered_em27_short_record(model, actor);
    return r && r[8] == member;
  }

  if(member==0x66&&r300_md3_trail_owner(model,actor)&&
     gh_r300_md3_attack_effect_record(model->motion_owner))return 1;
  if (member == 0x66 && model && model->motion_owner && r205_em1a_melee_owner(model, actor) &&
      gh_r205_em1a_melee_effect_record(model->motion_owner))
    return 1;
  if (member == 0x5c && (gh_r603_short_strike_record(model, actor)||r301_em70_short_record(model,actor)))
    return 1;
  if (member == 0x5f && gh_effect_r700_em0f_combo5f_record(model, actor))
    return 1;
  if (r701_sequence_request_record(model, actor, member, 0))
    return 1;
  if (member == 0xba || member == 0xbb) {
    const uint8_t *r = r701_em16_effect_record(model, actor);
    return r && r[8] == member;
  }
 if(member>=0xa4&&member<=0xa7){const uint8_t*r=gh_effect_r607_attack_record(model,actor);return r&&r[8]==member;}
 if(member==0x31&&model&&model->native_identity==model&&model->work&&
    (model->work->room==0x101||model->work->room==0x204||model->work->room==0x102||model->work->room==0x105||
     gh_enemy_entry_model_is_r103_balcony(model)))
  return gh_effect_registered_em27_long_record(model,actor)!=NULL;
 /* Short 144/148 and 19C/1A0 use frame zero. Validate the live
  * original invocation only at emission, before EST takes ownership. */
 if((member==0x2b||member==0x2c||member==0x46||member==0x5a)&&
    ((model&&model->motion_owner&&(gh_r702_plain_binding(&model->motion_owner->b)||
       r204_far_attack_owner(model,actor)||gh_stage2_md0_attack_bound(model->motion_owner)))||
     gh_enemy_entry_model_is_r105_em27(model)||gh_enemy_entry_model_is_r103_balcony(model)||
     gh_effect_r101_em27_attack_owner(model,actor)||
     ((member==0x46||member==0x5a)&&registered_twin_effect_actor(model,actor)))){
  const uint8_t *record=gh_effect_registered_em27_short_record(model,actor);
  return record&&record[8]==member;
 }
 return r200_attack_owner(model,actor,member);
}

static int registered_default_counter_effect(const gh_actor_model *model,
 const gh_title_player_view *actor,unsigned index)
{
 if(index!=0x27&&index!=0x59)return 0;
 if((gh_enemy_entry_model_is_r105_em27(model)||gh_enemy_entry_model_is_r103_balcony(model))&&
    actor==&model->enemy_entry->object.view&&w(actor->bytes+0x564)==0x227&&w(actor->bytes+0x2f4)==0x01011d01u)
    return own_attack_record(model,index==0x27?0x528:0x530,0,index)!=NULL;
 if(!registered_em00_owner(model,actor))return 0;
 const gh_object_view *r=&model->enemy_entry->resource;
 return r->source.owner&&!gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent)&&
    own_attack_record(model,index==0x27?0x528:0x530,0,index)!=NULL;
}
static int registered_short_counter_effect(const gh_actor_model *model,
 const gh_title_player_view *actor,unsigned index)
{
 return registered_default_counter_effect(model,actor,index)||((index==0x27||index==0x59)&&
    gh_effect_registered_r101_em27_short_owner(model,actor)&&
    w(actor->bytes+0x2f4)==0x01011d01u);
}

static unsigned street_melee_rows(unsigned index)
{
 if(index==0x39||index==0x3a)return 6;
 if(index==0xa1||index==0xa2)return 8;
 if(index==0xae||index==0xaf)return 4;
 return 0;
}

static int street_melee_row(unsigned index,const uint8_t *row,unsigned i)
{
 if(i>=street_melee_rows(index)||row[0x128]||row[0x136])return 0;
 unsigned type=0,part=0,attr=0x00c00000u,mask;
 if(index==0xa1||index==0xa2){
  part=i?0:4;
  type=i<4?0:i==7?0x1a:9;
  attr=type==0x1a?0x00800000u:type?0x00e00000u:attr;
  mask=type==9?0x1e3e8010u:i==1?0x1efe0010u:0x1efe8010u;
 }else{
  const int attached=index==0xae||index==0xaf;
  part=(attached||i<2)?29:0;
  type=i<2?0x24:0;
  if(type==0x24&&(row[0x18c]!=3||row[0x18d]!=25||w(row+0x16c)||w(row+0x170)))return 0;
  mask=i==0?0x1e3e8010u:i==1?0x1e1e8010u:attached?0x1e300010u:0x1e320010u;
 }
 return w(row)==mask&&w(row+4)==attr&&row[0xbe]==part&&row[0x133]==type;
}

static int street_attack_index(unsigned index)
{
 return index==0xb0||devil_ranged_effect_rows(index)||devil_combo_effect_rows(index)||street_melee_rows(index);
}

/* The alternate1C4C has exactly one frame-zero 58:B0/partFF/flags7.
 * This birth proof is not reused for particles after their source C1 ends. */
static const uint8_t *r301_devil222_far_record(const gh_actor_model *model,
                                               const gh_title_player_view *actor)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !model->enemy_entry || actor != &model->enemy_entry->object.view ||
      gh_r301_devil222_attack_row(m) != 0x1c44 || w(actor->bytes + 0x2f4) != 0x11500u)
    return NULL;
  const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
  if (seq > n || n - seq < 32)
    return NULL;
  const uint8_t *s = m->b.resource + seq;
  const unsigned off = h(s + 0x14);
  static const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0xb0, 0xff, 7, 0};
  if (memcmp(s, "SEQ\0", 4) || s[0x1c] != 1 || h(s + 0x16) != 1 || off < 32 || off > n - seq ||
      n - seq - off < 12 || memcmp(s + off, literal, 12))
    return NULL;
  return sampled_em27_record(model, actor, s + off);
}
static int street_attack_request(const gh_actor_model *model,const gh_effect_create_request *q)
{
 if(q->bank==0x58&&q->index==0xb0)return !q->mode&&q->selector==-1&&
    r301_devil222_far_record(model,q->actor)!=NULL;
 if(q->mode||q->bank!=0x58||q->selector!=-1||!street_attack_index(q->index)||
    !transform_recoil_effect_owner(model,q->actor,0)||
    !gh_enemy_entry_r101_devil_matches(model->enemy_entry,q->actor->bytes))return 0;
 if(street_melee_rows(q->index)){
  unsigned index;
  return w(q->actor->bytes+0x2f4)==(q->index>=0xae?0x1500u:0x11500u)&&
     gh_actor_motion_street_melee(model->motion_owner,&index)&&index==q->index;
 }
 if(devil_combo_effect_rows(q->index))
  return registered_devil_attack_owner(model,q->actor,q->index);
 return w(q->actor->bytes+0x2f4)==0x02012300&&
    gh_actor_motion_transform_ranged_effect(model->motion_owner)==q->index;
}

/* Original EM06/20B 23B968 rows1E4C/1E54 publish their own63:5/6.
 * Check the complete retained invocation and sampled SEQ before birth. */
static int r203_evade_owner(const gh_actor_model*m,const gh_title_player_view*a)
{
  /* REL3BC's real EM06 MD2 uses the same literal SEQs and CORE58/
  *CORE63 members. Pure placement/resource proof survives issued FX tails. */
  if (m && m->enemy_entry && m->motion_owner && a && a == &m->enemy_entry->object.view &&
      a->bytes == m->root.bytes && gh_r403_em06_resource(&m->motion_owner->b, 0x20b))
    return 1;
  if (!gh_enemy_entry_model_has_registered_resource(m) || !a || a != &m->enemy_entry->object.view)
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  return e->b.work && e->b.work->room == 0x203 && gh_enemy_stage2_is_cem00_entry(&e->request, 0x203) &&
         e->request.object_kind == 0x206 && e->request.dependency_kind == 0x20b &&
         !e->request.entry_number && !e->request.appearance && a->size > 0x1869 &&
         w(a->bytes + 0x564) == 0x20b && (w(a->bytes + 0x2fc) >> 16) == 0x206 && m->parts_ready &&
         m->part_count > 0;
}
static int r202_charge_effect_request(const gh_actor_model*m,const gh_effect_create_request*q)
{
 if(!q||q->bank!=0x58||q->selector!=-1||!gh_r202_charge_model(m,q->actor))return 0;
 const uint8_t*p=q->actor->bytes;const gh_actor_motion*t=m->motion_owner;const unsigned phase=p[0x2f6];
 if((w(p+0x2f4)&0xffffu)!=0x1a00||p[0x2f7]||p[0x17c3]||w(p+0x6ec)||w(p+0x6f0)||!h(p+0x54a)||h(p+0x54a)>=0x8000)return 0;
 if(q->index==0x1a&&q->mode==-1&&!phase)return gh_r202_charge_row(t,0x950,0x958,10);
 if(q->index==0x1a&&!q->mode&&phase==1){
  if(!gh_r202_charge_row(t,0x950,0x958,10)||t->sequence_offset>t->b.resource_bytes||t->b.resource_bytes-t->sequence_offset<0x20)return 0;
  const uint8_t*seq=t->b.resource+t->sequence_offset;const size_t off=h(seq+0x14);static const uint8_t record[]={0,0,0,0,1,0,0,0x58,0x1a,0xff,7,0};
  return seq[0x1c]==1&&h(seq+0x16)==1&&off>=0x20&&off<=t->b.resource_bytes-t->sequence_offset&&t->b.resource_bytes-t->sequence_offset-off>=12&&
   !memcmp(seq+off,record,12)&&!t->sequence_stage&&t->sequence_effect_gate&&(p[0x410]&0x80)&&h(p+0x3ae)==1&&
   w(p+0x3b0)==0x1a58&&!w(p+0x3b4)&&w(p+0x3b8)==0x7ff&&!memcmp(p+0x41c,&t->sequence_time,4)&&
   isfinite(t->sequence_time)&&isfinite(t->sequence_window)&&t->sequence_window>0&&t->sequence_time>=1&&t->sequence_time<1+t->sequence_window;
 }
 return q->index==0x1c&&q->mode==-1&&phase==4&&gh_r202_charge_row(t,0x95c,0x968,3);
}
/* 224F84 and 225024 create the same CORE 1C as the EM0A recovery.
 * Later emitter updates outlive that motion. Retain the registered owner. */
static int shared_charge_owner(const gh_actor_model*m,const gh_title_player_view*a,unsigned member)
{
 return ((member==0x1a||member==0x1c)&&gh_r202_charge_model(m,a))||gh_effect_registered_em0a_charge_owner(m,a)||(member==0x1c&&m&&m->motion_owner&&
   gh_actor_motion_r203_charge_owner(&m->motion_owner->b)&&m->enemy_entry&&a==&m->enemy_entry->object.view);
}
/* Shared original EM06 6B/1F/1B producer. The selected C1 survives Heat
 * changes; every field comes from that complete invocation, never a selector
 * alone. 1B's two frame-one records must both match before either is emitted. */
/* Capture the actual R203 EM08 placement independently of mutable HP,
 * AI, C1 or equipment. Only224A28 phase3/4 may use it at SEQ birth below. */
static int r203_em08_effect_owner(const gh_actor_model*m,const gh_title_player_view*a)
{
 if(!gh_enemy_entry_model_has_registered_resource(m)||!a||a!=&m->enemy_entry->object.view||
    !m->parts_ready||!m->part_count||m->root.bytes!=a->bytes||m->work!=m->enemy_entry->b.work)return 0;
 const gh_enemy_entry*e=m->enemy_entry;const uint8_t*p=a->bytes;
 /* The R403 app6 MD1 retains its own EM06 resource/registered request.
  * Existing15DC/15E0, literal58:6E and subsequent members stay exact. */
 if(m->motion_owner&&gh_r403_em06_resource(&m->motion_owner->b,0x208))return 1;
 return e->b.work&&e->b.work->room==0x203&&gh_enemy_stage2_is_cem00_entry(&e->request,0x203)&&
   e->request.object_kind==0x206&&e->request.dependency_kind==0x208&&e->request.entry_number==1&&
   e->request.appearance==12&&!e->request.dependency_flags&&e->initialize.model.occurrence==1&&
   a->size>=0x1978&&(w(p+0x2fc)>>16)==0x206&&w(p+0x564)==0x208&&h(p+0x640)==1&&
   w(p+0x1644)==e->request.flags&&h(p+0x1648)==0x208&&!w(p+0x164c)&&p[0x1650]==12&&p[0x1651]==1;
}
/* 21C124 and216760 phase5 use the same original CORE58 attached
 * emitter/particle machinery as EM06. Authenticate the actual issued MD2
 * pair and frame-zero record, then capture the owner independently of C1. */
static const uint8_t*r202_escort_sequence_record(const gh_actor_model*m,const gh_title_player_view*a)
{
  /* 21C9FC selects the identical own MD2 15DC/15E0 pair for the
  * original R203 EM08. Its frame-zero 58:6E uses this same native lane. */
  const int em08 = r203_em08_effect_owner(m, a) && m->motion_owner &&
                   gh_actor_motion_r203_em08_owner(&m->motion_owner->b);
  const int native0d=m&&m->motion_owner&&gh_r700_em24_0d_strike(m,a);
  const int native29=m&&m->motion_owner&&gh_r700_em24_0c_owner(&m->motion_owner->b)&&gh_r202_escort29_clip(m,a)&&w(a->bytes+0x2f4)==0x12900;
  if (!em08 && !native0d && !native29 && !gh_r202_escort_model(m, a))
    return NULL;
  const gh_enemy_entry *e = m->enemy_entry;
  const gh_actor_motion *t = m->motion_owner;
  const gh_object_view *r = &e->resource;
  const uint8_t *p = a->bytes;
  const unsigned state = w(p + 0x2f4), phase = p[0x2f6];
  size_t row;
  unsigned blend, member;
  if (em08 && state != 0x11500)
    return NULL;
  if (state == 0x11500) {
    row = 0x15dc;
    blend = 10;
    member = 0x6e;
  } else if ((state & 0xff00ffffu) == 0xd00u && (phase == 5 || phase == 6)) {
    row = 0x1658;
    blend = 3;
    member = 0x6f;
  } else if (state == 0x12900) {
    row = 0x15f0;
    blend = 10;
    member = 0x54;
  } else
    return NULL;
  if (!t || !gh_actor_motion_matches_enemy_call(e, t, (em08||native0d||native29) ? 2u : 0u, 1, 0) || t->blend_frames != blend ||
      r->file_extent < row + 8 || ((em08||native0d||native29) ? (p[0x17c3] > 1 || t->flags != 2u * p[0x17c3]) : p[0x17c3]) ||
      t->motion.offset != w(r->bytes + row) || t->sequence_offset != w(r->bytes + row + 4) ||
      t->sequence_offset > r->file_extent || r->file_extent - t->sequence_offset < 0x20)
    return NULL;
  const uint8_t *s = r->bytes + t->sequence_offset;
  const size_t off = h(s + 0x14);
  if (memcmp(s, "SEQ\0", 4) || s[0x1c] != 1 || h(s + 0x16) != 1 || off < 0x20 ||
      off > r->file_extent - t->sequence_offset || r->file_extent - t->sequence_offset - off < 12)
    return NULL;
  const uint8_t *q = s + off;
  const unsigned frame = member == 0x54 ? 10u : 0u;
  if (w(q) || h(q + 4) != frame || q[6] || q[7] != 0x58 || q[8] != member || q[9] != 0xff || q[10] != 7 ||
      q[11] || t->sequence_stage || !t->sequence_effect_gate || !(p[0x410] & 0x80) || h(p + 0x3ae) != 1 ||
      memcmp(p + 0x41c, &t->sequence_time, 4) || !isfinite(t->sequence_time) ||
      !isfinite(t->sequence_window) || t->sequence_window <= 0 || t->sequence_time < frame ||
      t->sequence_time >= frame + t->sequence_window || w(p + 0x3b0) != (member << 8 | 0x58) ||
      w(p + 0x3b4) || w(p + 0x3b8) != 0x7ff)
    return NULL;
  return q;
}
/* 217560's two side-step clips emit one own-root ESP1A at frame zero.
 * Flags5 selects the original attached position without a scale override. */
/*232790 uses the same real58:6E table as21C124; certify its own
 *15DC C1/14500 SEQ before retaining the source independently of AI. */
static const uint8_t *r700_em24_wide45_effect_record(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!m || !m->motion_owner || !m->enemy_entry || a != &m->enemy_entry->object.view ||
      !gh_r700_em24_wide45_clip(m->motion_owner))
    return NULL;
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = a->bytes, *r = t->b.resource;
  const size_t se = t->sequence_offset, n = t->b.resource_bytes;
  if (w(p + 0x2f4) != 0x14500 || t->sequence_stage || !t->sequence_effect_gate || !(p[0x410] & 0x80) ||
      h(p + 0x3ae) != 1 || w(p + 0x3b0) != 0x6e58 || w(p + 0x3b4) || w(p + 0x3b8) != 0x7ff ||
      memcmp(p + 0x41c, &t->sequence_time, 4) || !isfinite(t->sequence_time) || t->sequence_time < 0 ||
      !isfinite(t->sequence_window) || t->sequence_window <= 0 || t->sequence_time >= t->sequence_window ||
      se > n || n - se < 32)
    return NULL;
  const uint8_t *s = r + se;
  const unsigned off = h(s + 20), count = h(s + 22);
  static const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0x6e, 0xff, 7, 0};
  if (memcmp(s, "SEQ\0", 4) || s[28] != 1 || count != 1 || off < 32 || off > n - se || n - se - off < 12 ||
      memcmp(s + off, literal, 12))
    return NULL;
  return s + off;
}
static const uint8_t*r202_escort11_sequence(const gh_actor_model*m,const gh_title_player_view*a)
{
 if(!gh_r202_escort11_clip(m,a,1))return NULL;const gh_actor_motion*t=m->motion_owner;const uint8_t*p=a->bytes;const gh_object_view*r=&m->enemy_entry->resource;
 if(w(p+0x2f4)!=0x11100||t->sequence_offset>r->file_extent||r->file_extent-t->sequence_offset<32)return NULL;
 const unsigned member=t->motion.offset==w(r->bytes+0x1660)?0x55:0x58;const uint8_t*seq=r->bytes+t->sequence_offset;const size_t off=h(seq+20);
 if(memcmp(seq,"SEQ\0",4)||seq[28]!=1||h(seq+22)!=1||off<32||off>r->file_extent-t->sequence_offset||r->file_extent-t->sequence_offset-off<12)return NULL;
 const uint8_t*q=seq+off;
 return !w(q)&&!h(q+4)&&!q[6]&&q[7]==0x58&&q[8]==member&&q[9]==0xff&&q[10]==5&&!q[11]&&
  !t->sequence_stage&&t->sequence_effect_gate&&(p[0x410]&0x80)&&h(p+0x3ae)==1&&!memcmp(p+0x41c,&t->sequence_time,4)&&
  isfinite(t->sequence_time)&&isfinite(t->sequence_window)&&t->sequence_time>=0&&t->sequence_window>0&&t->sequence_time<t->sequence_window&&
  w(p+0x3b0)==(member<<8|0x58)&&!w(p+0x3b4)&&w(p+0x3b8)==0x5ff?q:NULL;
}
#include "game_actor_motion_r702_native.h"
/* Actual EM1E86C/870 frame-zero58:6C. Keep the emitted source row and
 * complete C1 receipt separate from the later actor AI state. */
static const uint8_t *r702_md2_evade_effect_record(const gh_actor_model *m, const gh_title_player_view *a)
{
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!t || t->b.model != m || !gh_r702_md2_binding(&t->b) || !a || a != &m->enemy_entry->object.view ||
      !t->bound || !t->complete || !t->sequence_valid ||
      !gh_actor_motion_matches_enemy_call(m->enemy_entry, t, 0x42, 1, 0))
    return NULL;
  const uint8_t *p = a->bytes, *r = t->b.resource;
  const gh_actor_motion_invocation *c = &t->original_call;
  if (h(p + 0x2f4) != 0xa00 || p[0x2f6] != 1 || p[0x2f7] > 1 || p[0x17c3] > 1 ||
      t->motion.offset != w(r + 0x86c) || t->sequence_offset != w(r + 0x870) || t->start_frame_bits ||
      t->blend_frames != 3 || t->flags != (0x40u | 2u * p[0x17c3]) || c->flags != t->flags ||
      c->start_frame_bits || c->blend_frames != 3 || t->sequence_offset > t->b.resource_bytes ||
      t->b.resource_bytes - t->sequence_offset < 0x60)
    return NULL;
  const uint8_t *s = r + t->sequence_offset;
  const unsigned off = h(s + 0x14);
  static const uint8_t source[12] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0x6c, 0xff, 5, 0};
  if (memcmp(s, "SEQ\0", 4) || s[0x1c] != 1 || h(s + 0x16) != 1 || off < 0x20 ||
      off > t->b.resource_bytes - t->sequence_offset ||
      t->b.resource_bytes - t->sequence_offset - off < 12 || memcmp(s + off, source, 12) ||
      t->sequence_stage || !t->sequence_effect_gate || !(p[0x410] & 0x80) || h(p + 0x3ae) != 1 ||
      w(p + 0x3b0) != 0x6c58 || w(p + 0x3b4) || w(p + 0x3b8) != 0x5ff ||
      memcmp(p + 0x41c, &t->sequence_time, 4) || !isfinite(t->sequence_time) ||
      !isfinite(t->sequence_window) || t->sequence_time < 0 || t->sequence_window <= 0 ||
      t->sequence_time >= t->sequence_window)
    return NULL;
  return s + off;
}
#include "game_enemy_r402_short_grab.h"
/* Original EM0A144 normal/hot SEQs issue CORE58:2C/5A once at0.
 * The allocated effects retain this registered MD0 issuance afterward. */
static const uint8_t *r402_md0_attack_effect_record(const gh_actor_model *m, const gh_title_player_view *a)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || !a || !m->work || m->work->room != 0x402 || !gh_r402_short_lender(m) ||
      a != &e->object.view || m->root.bytes != a->bytes || t->b.model != m || !t->bound || !t->complete ||
      !t->sequence_valid || !gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0) || t->start_frame_bits ||
      t->blend_frames != 10 || t->flags || t->b.resource != e->resource.bytes ||
      t->b.resource_bytes != e->resource.file_extent || w(a->bytes + 0x2f4) != 0x11500u ||
      a->bytes[0x17c3] || t->motion.offset != w(t->b.resource + 0x144) ||
      (t->sequence_offset != w(t->b.resource + 0x148) && t->sequence_offset != w(t->b.resource + 0x14c)) ||
      t->sequence_offset > t->b.resource_bytes || t->b.resource_bytes - t->sequence_offset < 0x20)
    return NULL;
  const uint8_t *p = a->bytes, *seq = t->b.resource + t->sequence_offset;
  const unsigned off = h(seq + 0x14), index = t->sequence_offset == w(t->b.resource + 0x148) ? 0x2c : 0x5a;
  if (memcmp(seq, "SEQ\0", 4) || seq[0x1c] != 1 || h(seq + 0x16) != 1 || off < 0x20 ||
      off > t->b.resource_bytes - t->sequence_offset || t->b.resource_bytes - t->sequence_offset - off < 12)
    return NULL;
  const uint8_t *fx = seq + off;
  if (w(fx) || h(fx + 4) || fx[6] || fx[7] != 0x58 || fx[8] != index || fx[9] != 0xff || fx[10] != 3 ||
      fx[11] || t->sequence_stage || !t->sequence_effect_gate || !(p[0x410] & 0x80) || h(p + 0x3ae) != 1 ||
      p[0x3b0] != 0x58 || p[0x3b1] != index || w(p + 0x3b4) || p[0x3b8] != 0xff || p[0x3b9] != 3 ||
      memcmp(p + 0x41c, &t->sequence_time, 4) || !isfinite(t->sequence_time) ||
      !isfinite(t->sequence_window) || t->sequence_window <= 0 || t->sequence_time < 0 ||
      t->sequence_time >= t->sequence_window)
    return NULL;
  return fx;
}

const uint8_t*gh_effect_registered_r203_evade_record(const gh_actor_model*m,const gh_title_player_view*a)
{
 const uint8_t *r402=r402_md0_attack_effect_record(m,a);if(r402)return r402;
 const uint8_t*rear=r702_md2_evade_effect_record(m,a);if(rear)return rear;
 const uint8_t*shield48=gh_r203_shield48_effect_record(m,a);if(shield48)return shield48;
 const uint8_t*wide45=r700_em24_wide45_effect_record(m,a);if(wide45)return wide45;
 const uint8_t*side=r202_escort11_sequence(m,a);if(side)return side;
 const uint8_t*escort=r202_escort_sequence_record(m,a);if(escort)return escort;
 const int em08=r203_em08_effect_owner(m,a);
 if(!r203_evade_owner(m,a)&&!em08)return NULL;
 const uint8_t*p=a->bytes;const gh_enemy_entry*e=m->enemy_entry;const gh_object_view*r=&e->resource;const gh_actor_motion*t=m->motion_owner;
 const unsigned action=h(p+0x2f4),phase=p[0x2f6];size_t row=0;unsigned blend=0,member=0,count=1,frame=0;
 const int evade=action==0x6b00||action==0x6c00;
 if(em08&&(!t||!gh_actor_motion_r203_em08_owner(&t->b)||(action!=0x1b00&&action!=0x2a00&&action!=0x2d00)))return NULL;
 if(evade&&phase==1&&!p[0x2f7]&&p[0x17c3]<=1){blend=10;}
 else if(action==0x1f00&&phase==1&&!p[0x2f7]){blend=10;}
 else if(action==0x1500&&phase==1&&!p[0x2f7]){blend=10;}
 else if(em08&&action==0x2d00&&phase==1&&!p[0x2f7]){blend=10;row=0x1e7c;member=13;}
 else if(em08&&action==0x2a00&&(phase==3||phase==4)&&!p[0x2f7]){blend=3;row=0x1e8c;count=1;frame=0;}
 else if(action==0x1b00&&(phase==3||phase==4)&&!p[0x2f7]){blend=3;row=0x1e20;count=2;frame=1;member=12;}
 else return NULL;
 const unsigned mirror=p[0x17c3]?2:0;
 if(!t||t->b.model!=m||t->b.work!=e->b.work||!t->bound||!t->complete||!t->sequence_valid||
  t->b.resource!=r->bytes||t->b.resource_bytes!=r->file_extent||t->motion.bytes!=r->bytes||t->motion.size!=r->file_extent||
  r->file_extent<0x1e5c||t->start_frame_bits||t->blend_frames!=blend||t->flags!=mirror||
  t->b.borrowed_resource_owner||t->b.borrowed_resource_entry||t->b.borrowed_resource_pools||t->b.borrowed_resource_handle||t->b.borrowed_resource_snapshot_known)return NULL;
 if(evade){for(unsigned i=0;i<2;i++){const size_t candidate=0x1e4c+8*i;if(t->motion.offset==w(r->bytes+candidate)&&t->sequence_offset==w(r->bytes+candidate+4)){row=candidate;member=5+i;}}}
 else if(action==0x1f00){for(unsigned i=0;i<2;i++)for(unsigned heat=0;heat<2;heat++){const size_t candidate=0x1de4+12*i;if(t->motion.offset==w(r->bytes+candidate)&&t->sequence_offset==w(r->bytes+candidate+4+4*heat)){row=candidate;member=1+2*i+heat;}}}
 else if(action==0x1500){for(unsigned heat=0;heat<2;heat++){const size_t candidate=0x1e08;if(t->motion.offset==w(r->bytes+candidate)&&t->sequence_offset==w(r->bytes+candidate+4+4*heat)){row=candidate;member=7+heat;}}
 } else if (action == 0x2a00) {
   if (r->file_extent < 0x1e98 || t->motion.offset != w(r->bytes + row))
     return NULL;
   if (t->sequence_offset == w(r->bytes + row + 4))
     member = 9;
   else if (t->sequence_offset == w(r->bytes + row + 8))
     member = 10;
   else
     return NULL;
 } else if (t->motion.offset != w(r->bytes + row) ||
            (t->sequence_offset != w(r->bytes + row + 4) && t->sequence_offset != w(r->bytes + row + 8)))
   return NULL;
 const gh_actor_motion_invocation*c=&t->original_call;
 if(!member||!c->complete||!c->release_previous||c->model!=m||c->work!=e->b.work||c->resource!=r->bytes||c->resource_bytes!=r->file_extent||
  c->motion_offset!=t->motion.offset||c->candidate_offset!=t->sequence_offset||c->start_frame_bits||c->blend_frames!=blend||c->flags!=mirror||
  t->sequence_offset>r->file_extent||r->file_extent-t->sequence_offset<0x20)return NULL;
 const uint8_t*s=r->bytes+t->sequence_offset;const size_t off=h(s+0x14);
 if(memcmp(s,"SEQ\0",4)||s[0x1c]!=1||h(s+0x16)!=count||off<0x20||off>r->file_extent-t->sequence_offset||r->file_extent-t->sequence_offset-off<12*count)return NULL;
 const uint8_t*q=s+off;
 if(t->sequence_stage||!t->sequence_effect_gate||!(p[0x410]&0x80)||h(p+0x3ae)!=count||memcmp(p+0x41c,&t->sequence_time,4)||
  !isfinite(t->sequence_time)||!isfinite(t->sequence_window)||t->sequence_window<=0||t->sequence_time<frame||t->sequence_time>=frame+t->sequence_window)return NULL;
 for(unsigned i=0;i<count;i++){
  const uint8_t*v=q+12*i,*queued=p+0x3b0+12*i;const unsigned bank=i?0x58:0x63,index=i?0x23:member,flags=action==0x2a00?3:count==2&&!i?5:7;
  if(!(p[0x410+i]&0x80)||w(v)||h(v+4)!=frame||v[6]||v[7]!=bank||v[8]!=index||v[9]!=0xff||v[10]!=flags||v[11]||
   queued[0]!=bank||queued[1]!=index||w(queued+4)||queued[8]!=0xff||queued[9]!=flags)return NULL;
 }
 return q;
}
/* Private native captured-part member FC denotes original bank64:1.
 * It never changes the original effect tag or actor data. */
static int r805_effect_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !a || !m->work || m->work->room != 0x805 || e->b.work != m->work ||
      m != &e->initialize.model.model || a != &e->object.view || m->root.bytes != a->bytes ||
      m->root.size < 0x1978 || m->part_count != 33 || !gh_enemy_stage8_is_cem00_entry(&e->request, 0x805) ||
      e->request.object_kind != 0x24f || (e->request.appearance != 34 && e->request.appearance != 0) || e->request.dependency_flags ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->resource.kind != 0x24f ||
      !e->resource.file_extent_known || e->resource.file_extent != 5173952u ||
      e->resource.file_extent > e->resource.size)
    return 0;
  const uint8_t *p = a->bytes;
  return (e->request.dependency_kind == 0x24f || e->request.dependency_kind == 0x20c) &&
         w(p + 0x564) == e->request.dependency_kind && w(p + 0x1648) == e->request.dependency_kind &&
         !w(p + 0x164c) && h(p + 0x640) == e->request.entry_number && p[0x1650] == e->request.appearance &&
         p[0x1651] == e->request.entry_number;
}
static const uint8_t *r805_arrival_effect_record(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!r805_effect_owner(m, a))
    return NULL;
  const gh_enemy_entry *e = m->enemy_entry;
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = a->bytes, *r = e->resource.bytes;
  const unsigned row = e->request.dependency_kind == 0x24f ? 0x1f70 : 0x1f78, index = row == 0x1f70 ? 1 : 2;
  if (!t || t->b.model != m || t->b.work != m->work || t->b.resource != r ||
      t->b.resource_bytes != e->resource.file_extent || t->b.borrowed_resource_owner ||
      t->b.borrowed_resource_entry || t->b.borrowed_resource_pools || t->b.borrowed_resource_handle ||
      t->b.borrowed_resource_snapshot_known || !t->bound || !t->complete || !t->sequence_valid ||
      w(p + 0x2f4) != 0x19400u || p[0x17c3] > 1 || t->start_frame_bits || t->blend_frames != 10 ||
      t->flags != 2u * p[0x17c3] || t->motion.offset != w(r + row) ||
      t->sequence_offset != w(r + row + 4) || !gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0))
    return NULL;
  const size_t seq = t->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 0x20)
    return NULL;
  const uint8_t *hdr = r + seq;
  const size_t off = h(hdr + 0x14);
  if (memcmp(hdr, "SEQ\0", 4) || hdr[0x1c] != 1 || h(hdr + 0x16) != 1 || off < 0x20 || off > n - seq ||
      n - seq - off < 12)
    return NULL;
  const uint8_t *fx = hdr + off;
  if (w(fx) || h(fx + 4) || fx[6] || fx[7] != 0x64 || fx[8] != index || fx[9] != 0xff || fx[10] != 7 ||
      fx[11])
    return NULL;
  return sampled_em27_record(m, a, fx);
}
static const uint8_t *r805_attack_effect_record(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!r805_effect_owner(m, a))
    return NULL;
  const gh_enemy_entry *e = m->enemy_entry;
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = a->bytes, *r = e->resource.bytes;
  const unsigned row = 0x1f4c;
  if (e->request.dependency_kind != 0x24f)
    return NULL;
  const unsigned index = t && t->sequence_offset == w(r + row + 8) ? 5u : 4u;
  if (!t || t->b.model != m || t->b.work != m->work || t->b.resource != r ||
      t->b.resource_bytes != e->resource.file_extent || t->b.borrowed_resource_owner ||
      t->b.borrowed_resource_entry || t->b.borrowed_resource_pools || t->b.borrowed_resource_handle ||
      t->b.borrowed_resource_snapshot_known || !t->bound || !t->complete || !t->sequence_valid ||
      w(p + 0x2f4) != 0x11500u || p[0x17c3] > 1 || t->start_frame_bits || t->blend_frames != 10 ||
      t->flags != 2u * p[0x17c3] || t->motion.offset != w(r + row) ||
      t->sequence_offset != w(r + row + (index == 5 ? 8 : 4)) ||
      !gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0))
    return NULL;
  const size_t seq = t->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 0x20)
    return NULL;
  const uint8_t *hdr = r + seq;
  const size_t off = h(hdr + 0x14);
  if (memcmp(hdr, "SEQ\0", 4) || hdr[0x1c] != 1 || h(hdr + 0x16) != 1 || off < 0x20 || off > n - seq ||
      n - seq - off < 12)
    return NULL;
  const uint8_t *fx = hdr + off;
  if (w(fx) || h(fx + 4) || fx[6] || fx[7] != 0x64 || fx[8] != index || fx[9] != 0xff || fx[10] != 7 ||
      fx[11])
    return NULL;
  return sampled_em27_record(m, a, fx);
}
/*AT6's already-issued CORE68..6B retains actual EM70/MD2 through
 *C1 interruption/mark; the common captured slot still checks handle/epoch.*/
static int r301_em0c_effect_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x301 || a != &e->object.view || m != &e->initialize.model.model ||
      m->root.bytes != a->bytes || m->root.size < 0x1978 || m->part_count != 33 || e->b.work != m->work ||
      e->request.object_kind != 0x270 || e->request.dependency_kind != 0x20c ||
      e->request.dependency_flags || e->request.appearance != 6 || e->request.flags != 0x50100000u ||
      (e->request.entry_number != 5 && e->request.entry_number != 6) ||
      e->initialize.model.occurrence != 2 ||
      !(gh_enemy_entry_model_has_registered_resource(m) || gh_enemy_entry_model_has_marked_resource(m)) ||
      e->resource.kind != 0x270 || !e->resource.file_extent_known || e->resource.file_extent != 5085312u ||
      e->resource.file_extent > e->resource.size)
    return 0;
  const uint8_t *p = a->bytes;
  return h(p + 0x2fe) == 0x270 && h(p + 0x640) == e->request.entry_number && p[0x1650] == 6 &&
         p[0x1651] == e->request.entry_number && w(p + 0x564) == 0x20c && w(p + 0x1648) == 0x20c &&
         !w(p + 0x164c) && gh_enemy_placement_flags_match(e->request.flags, w(p + 0x1644));
}
static const uint8_t *r805_core_attack_effect_record(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!r805_effect_owner(m, a)&&
      !(r301_em0c_effect_owner(m,a)&&gh_r301_em0c_attack_row(m->motion_owner)))
    return NULL;
  const gh_enemy_entry *e = m->enemy_entry;
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = a->bytes, *r = e->resource.bytes;
  const unsigned row = t && t->motion.offset == w(r + 0x1ef0) ? 0x1ef0 : 0x1f00;
  const unsigned high = t && t->sequence_offset == w(r + row + 8);
  const unsigned index = (row == 0x1ef0 ? 0x68u : 0x6au) + high;
  if (!t || t->b.model != m || t->b.work != m->work || t->b.resource != r ||
      t->b.resource_bytes != e->resource.file_extent || t->b.borrowed_resource_owner ||
      t->b.borrowed_resource_entry || t->b.borrowed_resource_pools || t->b.borrowed_resource_handle ||
      t->b.borrowed_resource_snapshot_known || !t->bound || !t->complete || !t->sequence_valid ||
      w(p + 0x2f4) != 0x11500u || p[0x17c3] > 1 || t->start_frame_bits || t->blend_frames != 10 ||
      t->flags != 2u * p[0x17c3] || t->motion.offset != w(r + row) ||
      t->sequence_offset != w(r + row + (high ? 8 : 4)) ||
      !gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0))
    return NULL;
  const size_t seq = t->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 0x20)
    return NULL;
  const uint8_t *hdr = r + seq;
  const size_t off = h(hdr + 0x14);
  if (memcmp(hdr, "SEQ\0", 4) || hdr[0x1c] != 1 || h(hdr + 0x16) != 1 || off < 0x20 || off > n - seq ||
      n - seq - off < 12)
    return NULL;
  const uint8_t *fx = hdr + off;
  if (w(fx) || h(fx + 4) || fx[6] || fx[7] != 0x58 || fx[8] != index || fx[9] != 0xff || fx[10] != 7 ||
      fx[11])
    return NULL;
  return sampled_em27_record(m, a, fx);
}
#include "game_actor_motion_r701_em26.h"
#include "game_enemy_r700_body_air.h"
#include "game_actor_motion_r700_em0d25.h"
#include "game_actor_motion_r605_em11.h"
/* The issued4F children own the original MD/parts across C1 replacement
 * and native list detachment; source generation is checked by the caller. */
static int em0f_hold_captured_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!m || !m->enemy_entry || !m->motion_owner || a != &m->enemy_entry->object.view ||
      m->root.bytes != a->bytes || m->motion_owner->b.model != m)
    return 0;
  const gh_actor_motion_bindings *b = &m->motion_owner->b;
  return gh_r701_em26_resource(b) || (m->work && m->work->room == 0x700 && gh_r700_wave_owner(b, 1) &&
                                      (m->enemy_entry->request.dependency_kind == 0x20f ||
                                       m->enemy_entry->request.dependency_kind == 0x226));
}
static int r701_sequence_captured_owner(const gh_actor_model *m, const gh_title_player_view *a,
                                        unsigned member)
{
  if (!m || !m->enemy_entry || !m->motion_owner || a != &m->enemy_entry->object.view)
    return 0;
  if(member==0x97)return gh_r700_em0d25_resource(&m->motion_owner->b,1);
  /* D08's issued FB dust keeps the original registered EM08 source after
   * C1/AI/HP/equipment changes. The captured owner below still checks its
   * exact factory handle, source epoch, native serial, EST row and part. */
  if (member == 0xfb && gh_r201_solo_resource(&m->motion_owner->b))
    return 1;
  if((member==0x5b||member==0xfb)&&em0f_hold_captured_owner(m,a))return 1;
  if (member == 0x2d) {
    const unsigned dep = w(a->bytes + 0x564);
    /* R501's own EM17 MD1..3 uses the identical original6B0
     * frame1 CORE58:2D trail, including its captured-part lifetime. */
    return gh_r701_melee_resource(&m->motion_owner->b, 0x216) ||
           ((dep == 0x202 || dep == 0x203 || dep == 0x216) && gh_r501_em17_binding(&m->motion_owner->b));
  }
  switch (member) {
  case 0xfb:
  case 0x70:
  case 0x71:
  case 0x73:
  case 0x74:
  case 0x75:
  case 0x76:
  case 0xb7:
  case 0xb8:
    /*EM11 uses these same four original attack rows and CORE effects.
     * Its own published archive/parts and generation remain independently
     * authenticated; shared captured-parts cleanup must survive new C1s. */
    /* The issued trail captures the original parts/resource at birth.
     * 276468 may publish the lethal recoil mirror before2A84A8 erases it;
     * retain the same EM11 resource certificate through that replacement. */
    return gh_r701_em26_resource(&m->motion_owner->b) ||
           gh_r700_em26_attack_resource(&m->motion_owner->b) || gh_r605_em11_resource(&m->motion_owner->b);
  default:
    return 0;
  }
}
/* Authored SEQ record at a queued native slot. Preserve multiple records
 * and explicit-part dust independently of the attack's ordinary trails. */
/*2276B0/1F18's only FX is the original frame0 CORE58:97 flags7.
 *This is a queued SEQ birth receipt; later consumers retain part31/epoch. */
static const uint8_t *r700_em0d25_sequence97_record(const gh_actor_model *m, const gh_title_player_view *a,
                                                    unsigned queued)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || queued || a != &e->object.view || !a->bytes || m->root.bytes != a->bytes ||
      gh_r700_em0d25_issued_row(t) != 0x1f18 || h(a->bytes + 0x2f4) != 0x2500 || a->bytes[0x2f6] != 3 ||
      a->bytes[0x2f7] || h(a->bytes + 0x3ae) != 1 || t->sequence_stage || !t->sequence_effect_gate ||
      !(a->bytes[0x410] & 0x80) || memcmp(a->bytes + 0x41c, &t->sequence_time, 4) ||
      !isfinite(t->sequence_time) || !isfinite(t->sequence_window) || t->sequence_window <= 0 ||
      t->sequence_time < 0 || t->sequence_time >= t->sequence_window)
    return NULL;
  const uint8_t *r = e->resource.bytes;
  const size_t seq = t->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32 || memcmp(r + seq, "SEQ\0", 4) || r[seq + 0x1c] != 1 ||
      h(r + seq + 0x16) != 1)
    return NULL;
  const unsigned off = h(r + seq + 0x14);
  if (off < 32 || off > n - seq || n - seq - off < 12)
    return NULL;
  static const uint8_t literal[12] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0x97, 0xff, 7, 0};
  const uint8_t *fx = r + seq + off, *pending = a->bytes + 0x3b0;
  return !memcmp(fx, literal, 12) && pending[0] == 0x58 && pending[1] == 0x97 && !w(pending + 4) &&
                 pending[8] == 0xff && pending[9] == 7
             ? fx
             : NULL;
}
/*258FC8: prove the paid Give2E owner, both complete authored foot
 *tracks and every item queued by this actual sample before306900. */
/* 2193B4 binds MD0 row114 without mirror and releases the previous C1.
 * Both native warning variants queue these same four CORE01 foot contacts. */
static const uint8_t *r101_wave4_warning_foot_record(const gh_actor_model *m, const gh_title_player_view *a,
                                                     unsigned queued)
{
  if (!m || !a || !a->bytes || a->size < 0x1944 || !m->motion_owner ||
      !gh_enemy_entry_model_is_r101_wave4(m))
    return NULL;
  const gh_enemy_entry *e = m->enemy_entry;
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = a->bytes, *r = e->resource.bytes;
  const size_t n = e->resource.file_extent;
  if (a != &e->object.view || m->native_identity != m || m->root.bytes != p || t->b.model != m ||
      !e->resource.file_extent_known || n > e->resource.size || n < 0x11c || t->b.resource != r ||
      t->b.resource_bytes != n ||
      !((h(p + 0x2f4) == 0x1300 && p[0x2f6] == 1 && p[0x2f7] <= 1) ||
        /* 219F2C selects idle/alignment before the same update drains
         * the original row114 queue. The sampling and literal checks
         * below still authenticate this last contact (e.g. frame16). */
        ((!w(p + 0x2f4) || w(p + 0x2f4) == 0x01000800u) && w(p + 0x16c4) == 7 && !w(p + 0x16c0) &&
         (w(p + 0x16d4) & 1u))) ||
      !t->bound || !t->complete || !t->sequence_valid || t->start_frame_bits || t->blend_frames != 10 ||
      t->flags || !gh_actor_motion_matches_enemy_call(e, t, 0, 1, 0) || t->sequence_stage ||
      !t->sequence_effect_gate || !isfinite(t->sequence_time) || !isfinite(t->sequence_window) ||
      t->sequence_window <= 0 || memcmp(p + 0x41c, &t->sequence_time, 4) ||
      t->motion.offset != w(r + 0x114) || t->sequence_offset != w(r + 0x118) || t->motion.frames != 33 ||
      t->sequence_time < 0 || t->sequence_time >= 33)
    return NULL;
  const size_t at = t->sequence_offset;
  if (at > n || n - at < 0x20)
    return NULL;
  const uint8_t *seq = r + at;
  const size_t off = h(seq + 0x14);
  static const uint8_t literal[48] = {
      255, 255, 255, 255, 8,  0, 0, 0, 1, 21, 1, 0, 255, 255, 255, 255, 16, 0, 0,   0, 1, 25, 1, 0,
      255, 255, 255, 255, 24, 0, 0, 0, 1, 21, 1, 0, 255, 255, 255, 255, 32, 0, 128, 0, 1, 25, 1, 0};
  if (memcmp(seq, "SEQ\0", 4) || seq[0x1c] != 1 || h(seq + 0x16) != 4 || off < 0x20 || off > n - at ||
      n - at - off < sizeof literal || memcmp(seq + off, literal, sizeof literal))
    return NULL;
  unsigned active = 0;
  const uint8_t *selected = NULL;
  for (unsigned i = 0; i < 4; ++i) {
    const uint8_t *f = seq + off + 12 * i;
    const unsigned frame = h(f + 4);
    if (t->sequence_time >= frame && t->sequence_time < frame + t->sequence_window) {
      if (active >= h(p + 0x3ae) || active >= 8 || !(p[0x410 + active] & 0x80))
        return NULL;
      const uint8_t *v = p + 0x3b0 + 12 * active;
      if (v[0] || v[1] != 1 || w(v + 4) != UINT32_MAX || v[8] != f[9] || v[9] != 1)
        return NULL;
      if (active == queued)
        selected = f;
      ++active;
    }
  }
  return active == h(p + 0x3ae) ? selected : NULL;
}
static const uint8_t *r700_wave_body_foot_record(const gh_actor_model *m, const gh_title_player_view *a,
                                                 unsigned queued)
{
  const uint8_t *r101 = r101_wave4_warning_foot_record(m, a, queued);
  if (r101) return r101;
  if (!m || !a || !m->enemy_entry || !m->motion_owner || !a->bytes || a->size < 0x1944)
    return NULL;
  const gh_enemy_entry *e = m->enemy_entry;
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = a->bytes, *r = e->resource.bytes;
  const size_t n = e->resource.file_extent;
  if (a != &e->object.view || m->root.bytes != p || t->b.model != m || m->native_identity != m ||
      !gh_r700_wave_walk_binding(&t->b) || !gh_enemy_entry_model_has_registered_resource(m) ||
      !gh_enemy_r700_wave_body_retained((const gh_enemy_actor *)e) || !e->resource.file_extent_known ||
      n > e->resource.size || n < 0xf34 || t->b.resource != r || t->b.resource_bytes != n ||
      h(p + 0x2f4) != 0x1101u || p[0x2f6] != 1 || p[0x2f7] || p[0x17c3] > 1 || !t->bound || !t->complete ||
      !t->sequence_valid || t->b.borrowed_resource_owner || t->b.borrowed_resource_entry ||
      t->b.borrowed_resource_pools || t->b.borrowed_resource_handle ||
      t->b.borrowed_resource_snapshot_known || t->start_frame_bits || t->blend_frames != 3 ||
      t->flags != 2u * p[0x17c3] || !gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0) ||
      t->sequence_stage || !t->sequence_effect_gate || !isfinite(t->sequence_time) ||
      !isfinite(t->sequence_window) || t->sequence_window <= 0 || memcmp(p + 0x41c, &t->sequence_time, 4))
    return NULL;
  const unsigned row = t->motion.offset == w(r + 0xf24) && t->sequence_offset == w(r + 0xf28)   ? 0xf24
                       : t->motion.offset == w(r + 0xf2c) && t->sequence_offset == w(r + 0xf30) ? 0xf2c
                                                                                                : 0;
  const unsigned count = row == 0xf24 ? 2u : 3u;
  const size_t at = t->sequence_offset;
  if (!row || at > n || n - at < 0x20 || t->motion.frames != (row == 0xf24 ? 31u : 35u) ||
      t->sequence_time < 0 || t->sequence_time >= (float)t->motion.frames)
    return NULL;
  const uint8_t *seq = r + at;
  const size_t off = h(seq + 0x14);
  static const uint8_t f24[24] = {255, 255, 255, 255, 7,  0, 0, 0, 1, 21, 1, 0,
                                  255, 255, 255, 255, 15, 0, 0, 0, 1, 25, 1, 0};
  static const uint8_t f2c[36] = {255, 255, 255, 255, 11, 0, 0,   0, 1, 21, 1, 0,
                                  255, 255, 255, 255, 16, 0, 0,   0, 1, 25, 1, 0,
                                  255, 255, 255, 255, 21, 0, 128, 0, 1, 21, 1, 0};
  if (memcmp(seq, "SEQ\0", 4) || seq[0x1c] != 1 || h(seq + 0x16) != count || off < 0x20 || off > n - at ||
      n - at - off < 12u * count || memcmp(seq + off, row == 0xf24 ? f24 : f2c, 12u * count))
    return NULL;
  unsigned active = 0;
  const uint8_t *selected = NULL;
  for (unsigned i = 0; i < count; i++) {
    const uint8_t *f = seq + off + 12u * i;
    const unsigned frame = h(f + 4);
    if (t->sequence_time >= frame && t->sequence_time < frame + t->sequence_window) {
      if (active >= h(p + 0x3ae) || active >= 8 || !(p[0x410 + active] & 0x80))
        return NULL;
      const uint8_t *v = p + 0x3b0 + 12u * active;
      if (v[0] || v[1] != 1 || w(v + 4) != UINT32_MAX || v[8] != f[9] || v[9] != 1)
        return NULL;
      if (active == queued)
        selected = f;
      active++;
    }
  }
  return active == h(p + 0x3ae) ? selected : NULL;
}
static int r700_wave_body_foot_source(const gh_actor_model *m, const gh_effect_create_request *q,
                                      unsigned part)
{
  if (!q || q->bank || q->index != 1 || q->mode != -1 || q->selector != -1 || (part != 21 && part != 25))
    return 0;
  for (unsigned i = 0; i < 8; i++) {
    const uint8_t *r = r700_wave_body_foot_record(m, q->actor, i);
    if (r && r[9] == part)
      return 1;
  }
  return 0;
}
const uint8_t *gh_effect_r701_native_sequence_record(const gh_actor_model *m, const gh_title_player_view *a,
                                                     unsigned queued)
{
  if (!m || !a || !m->enemy_entry || !m->motion_owner || !a->bytes)
    return NULL;
  const gh_enemy_entry *e = m->enemy_entry;
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = a->bytes, *r = e->resource.bytes;
  const uint8_t *body_foot=r700_wave_body_foot_record(m,a,queued);
  if(body_foot)return body_foot;
  /* The loop at 22A3F8 queues one frame-zero effect on each E14
   * sample. Its final queue can drain after the phase has advanced. */
  if (!queued && a == &e->object.view && m->root.bytes == p && t->b.model == m && a->size >= 0x430 &&
      p[0x3b0] == 0x58 && p[0x3b1] == 0x70 && gh_em26_32_row(t) == 0xe14 && h(p + 0x3ae) == 1 &&
      !t->sequence_stage && t->sequence_effect_gate && (p[0x410] & 0x80) &&
      !memcmp(p + 0x41c, &t->sequence_time, 4) && isfinite(t->sequence_time) &&
      isfinite(t->sequence_window) && t->sequence_time >= 0 && t->sequence_time < t->sequence_window &&
      t->sequence_offset <= t->b.resource_bytes && t->b.resource_bytes - t->sequence_offset >= 0x20) {
    const uint8_t *seq = r + t->sequence_offset;
    const size_t off = h(seq + 0x14);
    const size_t extent = t->b.resource_bytes - t->sequence_offset;
    if (!memcmp(seq, "SEQ\0", 4) && seq[0x1c] == 1 && h(seq + 0x16) == 1 && off >= 0x20 && off <= extent &&
        extent - off >= 12) {
      const uint8_t *fx = seq + off;
      if (!w(fx) && !h(fx + 4) && !fx[6] && fx[7] == 0x58 && fx[8] == 0x70 && fx[9] == 0xff &&
          fx[10] == 3 && !fx[11] && !w(p + 0x3b4) && p[0x3b8] == 0xff && p[0x3b9] == 3)
        return fx;
    }
  }
  const uint8_t *em0d25 = r700_em0d25_sequence97_record(m, a, queued);
  if (em0d25)
    return em0d25;
  /* EM44/MD2 rear10DC emits the same authored CORE58:2 root dust
   * at frame19, even after2705D8 has published idle. Reuse the root
   * emission/captured-parts lifecycle rather than replacing the effect. */
  if (!queued && m->work &&
      ((m->work->room == 0x803 && e->request.appearance == 35 &&
        gh_enemy_mixed_is_cem00_entry(&e->request, 0x803) &&
        gh_enemy_mixed_matches_runtime(&e->request, 0x803, 0x21c)) ||
       (m->work->room == 0x702 && gh_r702_em25_binding(&t->b) &&
        (e->request.entry_number == 1 || e->request.entry_number == 7 || e->request.entry_number == 10)) ||
       gh_r605_em11_binding(&t->b) || gh_r702_em24_binding(&t->b)) &&
      gh_enemy_entry_model_has_registered_resource(m) && t->b.model == m && a == &e->object.view &&
      m->root.bytes == p && t->b.resource == r && e->resource.file_extent_known &&
      t->b.resource_bytes == e->resource.file_extent && t->bound && t->complete && t->sequence_valid &&
      !t->start_frame_bits && t->blend_frames == 3 && t->flags == 0x40 &&
      gh_actor_motion_matches_enemy_call(e, t, 0x40, 1, 0) &&
      t->motion.offset == w(r + (gh_r605_em11_binding(&t->b)   ? 0xd08
                                 : gh_r702_em24_binding(&t->b) ? 0x15a4
                                                               : 0x10dc)) &&
      t->sequence_offset == w(r + (gh_r605_em11_binding(&t->b)   ? 0xd0c
                                   : gh_r702_em24_binding(&t->b) ? 0x15a8
                                                                 : 0x10e0)) &&
      !t->b.borrowed_resource_owner && !t->b.borrowed_resource_entry && !t->b.borrowed_resource_handle &&
      h(p + 0x3ae) == 1 && w(p + 0x3b0) == 0x258 && w(p + 0x3b4) == UINT32_MAX && w(p + 0x3b8) == 0x100 &&
      t->sequence_offset <= t->b.resource_bytes && t->b.resource_bytes - t->sequence_offset >= 0x20) {
    const uint8_t *seq = r + t->sequence_offset;
    const size_t at = h(seq + 0x14);
    static const uint8_t source[12] = {255, 255, 255, 255, 19, 0, 128, 0x58, 2, 0, 1, 0};
    if (!memcmp(seq, "SEQ", 4) && seq[0x1c] == 1 && h(seq + 0x16) == 1 &&
        at <= t->b.resource_bytes - t->sequence_offset &&
        t->b.resource_bytes - t->sequence_offset - at >= 12 &&
        ((gh_r605_em11_binding(&t->b) &&
          !memcmp(seq + at, (const uint8_t[]){255, 255, 255, 255, 21, 0, 0, 0x58, 2, 0, 1, 0}, 12)) ||
         (!gh_r605_em11_binding(&t->b) && !memcmp(seq + at, source, 12))))
      return seq + at;
  }
  /* 213EA8's real EM0F D08/D0C chase authors root dust at21.
   * Strategy variant1 changes the chase decision, not this retained C1. */
  if (!queued && (gh_r700_wave_walk_binding(&t->b)||gh_r201_solo_unarmed_resource(&t->b)) &&
      (e->request.dependency_kind == 0x20f ||
       (e->request.dependency_kind == 0x226 && h(p+0x2f4)==0xa00)) &&
      a == &e->object.view && m->root.bytes == p && p[0x2f6] == 1 && p[0x2f7] <= 1 && p[0x17c3] <= 1 &&
      t->b.model == m && t->bound && t->complete && t->sequence_valid &&
      ((h(p + 0x2f4) == 0x700 && !t->start_frame_bits && t->blend_frames == 10 &&
        t->flags == 2u * p[0x17c3]) ||
       (h(p + 0x2f4) == 0xa00 && t->start_frame_bits == (p[0x2f7] ? 0u : 0x40c00000u) &&
        t->blend_frames == 3 && t->flags == (0x40u | 2u * p[0x17c3]))) &&
      gh_actor_motion_matches_enemy_call(e, t, h(p + 0x2f4) == 0xa00 ? 0x42u : 2u, 1,
                                         h(p + 0x2f4) == 0xa00 ? t->start_frame_bits : 0) &&
      t->motion.offset == w(r + 0xd08) && t->sequence_offset == w(r + 0xd0c) && h(p + 0x3ae) == 1 &&
      !t->sequence_stage && t->sequence_effect_gate && (p[0x410] & 0x80) &&
      !memcmp(p + 0x41c, &t->sequence_time, 4) && isfinite(t->sequence_time) &&
      isfinite(t->sequence_window) && t->sequence_window > 0 && t->sequence_time >= 21 &&
      t->sequence_time < 21 + t->sequence_window && t->sequence_offset <= t->b.resource_bytes &&
      t->b.resource_bytes - t->sequence_offset >= 0x20) {
    const uint8_t *seq = r + t->sequence_offset;
    const size_t off = h(seq + 0x14);
    static const uint8_t source[12] = {255, 255, 255, 255, 21, 0, 0, 0x58, 2, 0, 1, 0};
    const uint8_t *q = p + 0x3b0;
    if (!memcmp(seq, "SEQ\0", 4) && seq[0x1c] == 1 && h(seq + 0x16) == 1 && off >= 0x20 &&
        off <= t->b.resource_bytes - t->sequence_offset &&
        t->b.resource_bytes - t->sequence_offset - off >= 12 && !memcmp(seq + off, source, 12) &&
        q[0] == 0x58 && q[1] == 2 && w(q + 4) == UINT32_MAX && !q[8] && q[9] == 1)
      return seq + off;
  }
  /* EBC emits the same dust at frame one with a clear bank gate. */
  const int body_landing=a==&e->object.view&&m->root.bytes==p&&t->b.model==m&&gh_r700_body_air_parameters(&t->b,t->motion.offset,
    t->sequence_offset,t->start_frame_bits,t->blend_frames,t->flags,1)&&p[0x2f6]==3;
  /*257948 selects the MD2/MD3 getup C1: F34 emits at30, F3C at13.
   * Both records carry the original bank-byte80 gate and part-zero58:2.
   * Capture this sampled invocation before later AI changes; particles
   * retain the existing native ground-source generation/parts receipt. */
  if (!queued && gh_r700_wave_walk_binding(&t->b) && a == &e->object.view && m->root.bytes == p &&
      t->b.model == m && t->bound && t->complete && t->sequence_valid && !t->start_frame_bits &&
      (t->blend_frames == 10 || body_landing) && p[0x17c3] <= 1 && t->flags == 2u * p[0x17c3] &&
      (!p[0x17c3] || body_landing || gh_r700_em26_attack_resource(&t->b) ||
       /*254D48's EBC paid50 landing reaches the same257C8C getup.
        *Only the actual native20F retained explosion may mint this extra
        *mirror capability; the full F34/F3C C1 and literal queue follow. */
       (w(p + 0x2f4) == 0x10d01u && gh_r700_em0f_grenade_resource(&t->b, 0) &&
        gh_enemy_r700_grenade_retained((const gh_enemy_actor *)(const void *)e)) ||
       (w(p + 0x564) == 0x20f && h(p + 0x54a) && (w(p + 0x17b4) == 10 || w(p + 0x17b4) == 20) &&
        w(p + 0x17ac) >= h(p + 0x54a) + w(p + 0x17b4))) &&
      gh_actor_motion_matches_enemy_call(e, t, t->flags, 1, 0) && h(p + 0x3ae) == 1 && !t->sequence_stage &&
      t->sequence_effect_gate && (p[0x410] & 0x80) && !memcmp(p + 0x41c, &t->sequence_time, 4) &&
      isfinite(t->sequence_time) && isfinite(t->sequence_window) && t->sequence_window > 0 &&
      t->sequence_offset <= t->b.resource_bytes && t->b.resource_bytes - t->sequence_offset >= 0x20) {
    const unsigned row = body_landing?0xebc:t->motion.offset == w(r + 0xf34) && t->sequence_offset == w(r + 0xf38)   ? 0xf34
                         : t->motion.offset == w(r + 0xf3c) && t->sequence_offset == w(r + 0xf40) ? 0xf3c
                                                                                                  : 0;
    const unsigned frame = body_landing?1:row == 0xf34 ? 30 : 13;
    const uint8_t *seq = r + t->sequence_offset, *q = p + 0x3b0;
    const size_t off = h(seq + 0x14);
    const uint8_t source[12] = {255, 255, 255, 255, (uint8_t)frame, 0, (uint8_t)(body_landing?0:128), 0x58, 2, 0, 1, 0};
    if (row && t->sequence_time >= frame && t->sequence_time < frame + t->sequence_window &&
        !memcmp(seq, "SEQ\0", 4) && seq[0x1c] == 1 && h(seq + 0x16) == 1 && off >= 0x20 &&
        off <= t->b.resource_bytes - t->sequence_offset &&
        t->b.resource_bytes - t->sequence_offset - off >= 12 && !memcmp(seq + off, source, 12) &&
        q[0] == 0x58 && q[1] == 2 && w(q + 4) == UINT32_MAX && !q[8] && q[9] == 1)
      return seq + off;
  }
  /*23513C FEC/FF0 authors frame80 root dust, independently of the
   * four21CAD4 melee trails and the current grab-contact outcome. */
  if (!queued && gh_r700_wave_walk_binding(&t->b) && a == &e->object.view && m->root.bytes == p &&
      w(p + 0x2f4) == 0x14b00u && !p[0x17c3] && !p[0x2f7] && t->b.model == m && t->bound && t->complete &&
      t->sequence_valid && !t->start_frame_bits && t->blend_frames == 10 && !t->flags &&
      gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0) && t->motion.offset == w(r + 0xfec) &&
      t->sequence_offset == w(r + 0xff0) && h(p + 0x3ae) == 1 && !t->sequence_stage &&
      t->sequence_effect_gate && (p[0x410] & 0x80) && !memcmp(p + 0x41c, &t->sequence_time, 4) &&
      isfinite(t->sequence_time) && isfinite(t->sequence_window) && t->sequence_window > 0 &&
      t->sequence_time >= 80 && t->sequence_time < 80 + t->sequence_window &&
      t->sequence_offset <= t->b.resource_bytes && t->b.resource_bytes - t->sequence_offset >= 0x20) {
    const uint8_t *seq = r + t->sequence_offset;
    const size_t off = h(seq + 0x14);
    static const uint8_t source[12] = {255, 255, 255, 255, 80, 0, 0, 0x58, 2, 0, 1, 0};
    const uint8_t *q = p + 0x3b0;
    if (!memcmp(seq, "SEQ\0", 4) && seq[0x1c] == 1 && h(seq + 0x16) == 1 && off >= 0x20 &&
        off <= t->b.resource_bytes - t->sequence_offset &&
        t->b.resource_bytes - t->sequence_offset - off >= 12 && !memcmp(seq + off, source, 12) &&
        q[0] == 0x58 && q[1] == 2 && w(q + 4) == UINT32_MAX && !q[8] && q[9] == 1)
      return seq + off;
  }
  /*2367C0's own1004 and FFC literal effects; the queue and source
   * window remain independently authenticated before any factory call. */
  if (!queued && gh_em0f_hold4f_binding(&t->b) && a == &e->object.view && m->root.bytes == p &&
      (w(p + 0x2f4) & 65535u) == 0x4f00u && (p[0x2f6] == 5 || p[0x2f6] == 7) && !p[0x2f7] && !p[0x17c3] &&
      t->b.model == m && t->bound && t->complete && t->sequence_valid && !t->start_frame_bits &&
      t->blend_frames == 3 && !t->flags && gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0) &&
      h(p + 0x3ae) == 1 && !t->sequence_stage && t->sequence_effect_gate && (p[0x410] & 0x80) &&
      !memcmp(p + 0x41c, &t->sequence_time, 4) && isfinite(t->sequence_time) &&
      isfinite(t->sequence_window) && t->sequence_window > 0) {
    const int escape = p[0x2f6] == 7;
    const unsigned row = escape ? 0xffc : 0x1004;
    const unsigned frame = escape ? 0 : 27, member = escape ? 0x5b : 2, part = escape ? 255 : 0,
                   flags = escape ? 5 : 1;
    if (t->motion.offset == w(r + row) && t->sequence_offset == w(r + row + 4) &&
        t->sequence_time >= frame && t->sequence_time < frame + t->sequence_window &&
        t->sequence_offset <= t->b.resource_bytes && t->b.resource_bytes - t->sequence_offset >= 0x20) {
      const uint8_t *seq = r + t->sequence_offset;
      const size_t off = h(seq + 0x14);
      const uint8_t *q = p + 0x3b0;
      if (!memcmp(seq, "SEQ\0", 4) && seq[0x1c] == 1 && h(seq + 0x16) == 1 && off >= 0x20 &&
          off <= t->b.resource_bytes - t->sequence_offset &&
          t->b.resource_bytes - t->sequence_offset - off >= 12) {
        const uint8_t *fx = seq + off;
        if (w(fx) == UINT32_MAX && h(fx + 4) == frame && !fx[6] && fx[7] == 0x58 && fx[8] == member &&
            fx[9] == part && fx[10] == flags && !fx[11] && q[0] == 0x58 && q[1] == member &&
            w(q + 4) == UINT32_MAX && q[8] == part && q[9] == flags)
          return fx;
      }
    }
  }
  const int strike = r701_sequence_captured_owner(m, a, 0x2d);
  if (!strike && !r701_sequence_captured_owner(m, a, 0xfb))
    return NULL;
  const int run = !strike && w(p + 0x2f4) == 0x10700u;
  if (w(p + 0x2f4) != (run ? 0x10700u : 0x11500u) || p[0x17c3] > 1 || w(p + 0x6ec) || w(p + 0x6f0) ||
      !t->bound || !t->complete || !t->sequence_valid || t->b.model != m || t->b.work != m->work ||
      t->b.resource != r || t->b.resource_bytes != e->resource.file_extent ||
      t->b.borrowed_resource_owner || t->b.borrowed_resource_entry || t->b.borrowed_resource_handle ||
      t->b.borrowed_resource_pools || t->b.borrowed_resource_snapshot_known || t->start_frame_bits ||
      t->blend_frames != 10 || t->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0))
    return NULL;
  unsigned row = strike ? 0x6b0 : run ? 0xd08 : 0, which = 0, hot = 0;
  if (!row) {
    static const unsigned rows[] = {0xe24, 0xe30, 0xe00, 0xdf4};
    for (unsigned i = 0; i < 4; i++)
      if (t->motion.offset == w(r + rows[i]) &&
          (t->sequence_offset == w(r + rows[i] + 4) || t->sequence_offset == w(r + rows[i] + 8))) {
        row = rows[i];
        which = i;
        hot = t->sequence_offset == w(r + row + 8);
        break;
      }
  }
  if (!row || t->motion.offset != w(r + row) || ((strike || run) && t->sequence_offset != w(r + row + 4)))
    return NULL;
  const size_t seq = t->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 0x20)
    return NULL;
  const uint8_t *hdr = r + seq;
  const size_t off = h(hdr + 0x14);
  const unsigned count = strike || run || which == 0 || which == 3 ? 1 : 2;
  if (memcmp(hdr, "SEQ\0", 4) || hdr[0x1c] != 1 || h(hdr + 0x16) != count || off < 0x20 || off > n - seq ||
      n - seq - off < 12 * count || queued >= h(p + 0x3ae) || h(p + 0x3ae) > 8 || t->sequence_stage ||
      !t->sequence_effect_gate || !(p[0x410 + queued] & 0x80) || memcmp(p + 0x41c, &t->sequence_time, 4) ||
      !isfinite(t->sequence_time) || !isfinite(t->sequence_window) || t->sequence_window <= 0)
    return NULL;
  const uint8_t *selected = NULL, *q = p + 0x3b0 + 12 * queued;
  for (unsigned i = 0; i < count; i++) {
    const uint8_t *fx = hdr + off + 12 * i;
    const int dust = run || (!strike && (which == 1 || which == 2) && !i);
    const unsigned frame = strike ? 1 : dust ? (which == 2 && !run ? 34 : 21) : 0;
    const unsigned member = strike       ? 0x2d
                            : dust       ? 2
                            : which == 0 ? 0x73 + hot
                            : which == 1 ? 0x75 + hot
                            : which == 2 ? 0x71
                                         : 0xb7 + hot;
    const unsigned flags = strike || (!dust && which == 2) ? 3 : dust ? 1 : 7;
    if (w(fx) != (dust ? UINT32_MAX : 0u) || h(fx + 4) != frame || fx[6] || fx[7] != 0x58 ||
        fx[8] != member || fx[9] != (dust ? 0 : 0xff) || fx[10] != flags || fx[11])
      return NULL;
    if (q[0] == fx[7] && q[1] == fx[8] && w(q + 4) == w(fx) && q[8] == fx[9] && q[9] == flags &&
        t->sequence_time >= frame && t->sequence_time < frame + t->sequence_window)
      selected = fx;
  }
  return selected;
}
static const uint8_t *r701_sequence_request_record(const gh_actor_model *m, const gh_title_player_view *a,
                                                   unsigned member, int32_t mode)
{
  if (!a || !a->bytes || a->size < 0x430)
    return NULL;
  const unsigned count = h(a->bytes + 0x3ae);
  if (count > 8)
    return NULL;
  for (unsigned i = 0; i < count; i++) {
    const uint8_t *r = gh_effect_r701_native_sequence_record(m, a, i);
    if (r && r[8] == member && (int32_t)w(r) == mode)
      return r;
  }
  return NULL;
}
struct r701_fx_row {
  uint32_t header, flags, part, mode, texture, type, extra;
};
struct r701_fx_table {
  unsigned member, count;
  uint64_t hash;
  const struct r701_fx_row *rows;
};
static const struct r701_fx_row r701_fx_97[] = {
    {0x1e3e8010u, 0x00800000u, 0x001f0001u, 0xff000100u, 0xff0e0101u, 1u, 0},
    {0x1e3e8010u, 0x00800000u, 0x001f0001u, 0xff000100u, 0xff2b0101u, 1u, 0},
    {0x1efe8010u, 0x00800000u, 0x001f0006u, 0xff000100u, 0xff4c0101u, 1u, 0},
    {0x1efe8010u, 0x00800000u, 0x001f0004u, 0xff000100u, 0xff070101u, 1u, 0},
    {0x1efe8010u, 0x00802000u, 0x001f0007u, 0xff000000u, 0xff840101u, 1u, 0}};
static const struct r701_fx_row r701_fx_fb[] = {
    {0x1e3e8010u, 0x00c00000u, 0x00000007u, 0xff000000u, 0xff000101u, 0x1a000001u, 0x00000000u}};
static const struct r701_fx_row r701_fx_2d[] = {
    {0x1efe8010u, 0x00c00000u, 0x000f0101u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
    {0x1e3e8010u, 0x00e01000u, 0xff0f0006u, 0xff000100u, 0xff000101u, 0x09000001u, 0x00000000u},
    {0x1e3e8010u, 0x00e01000u, 0xff0f0005u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x000f0201u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u}};
static const struct r701_fx_row r701_fx_70[] = {
    {0x1efe8010u, 0x00c00000u, 0x00000201u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00100201u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
    {0x1e3e8010u, 0x00800000u, 0xff100002u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u},
    {0x1efe8010u, 0x00800000u, 0x00000201u, 0xff000000u, 0xff840101u, 0x1a000001u, 0x00000a1eu}};
static const struct r701_fx_row r701_fx_71[] = {
    {0x1e3e8010u, 0x00c00000u, 0x00150001u, 0xff000000u, 0xff000101u, 0x00000001u, 0x00000000u},
    {0x1e3e8010u, 0x00c00000u, 0x00000006u, 0xff000000u, 0xff840101u, 0x1a000001u, 0x00000000u},
    {0x1e3e8010u, 0x00800000u, 0xff0a0002u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u},
    {0x1e3e8010u, 0x00800000u, 0xff100002u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00000008u, 0xff000000u, 0xff000101u, 0x1a000001u, 0x00000000u}};
static const struct r701_fx_row r701_fx_73[] = {
    {0x1efe8010u, 0x00c00000u, 0x00000006u, 0xff000000u, 0xff840101u, 0x1a000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00100201u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
    {0x1e3e8010u, 0x00800000u, 0xff100002u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u}};
static const struct r701_fx_row r701_fx_74[] = {
    {0x1efe8010u, 0x00c00000u, 0x00000006u, 0xff000000u, 0xff840101u, 0x1a000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00100201u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
    {0x1e3e8010u, 0x00800000u, 0xff100002u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u}};
static const struct r701_fx_row r701_fx_75[] = {
    {0x1efe8010u, 0x00c00000u, 0x00000006u, 0xff000000u, 0xff840101u, 0x1a000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00100201u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
    {0x1e3e8010u, 0x00800000u, 0xff100002u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u}};
static const struct r701_fx_row r701_fx_76[] = {
    {0x1efe8010u, 0x00c00000u, 0x00000006u, 0xff000000u, 0xff840101u, 0x1a000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00100201u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
    {0x1e3e8010u, 0x00800000u, 0xff100002u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u}};
static const struct r701_fx_row r701_fx_b7[] = {
    {0x1e3e8010u, 0x00c00000u, 0x00150001u, 0xff000000u, 0xff000101u, 0x00000001u, 0x00000000u},
    {0x1e3e8010u, 0x00c00000u, 0x00000006u, 0xff000000u, 0xff840101u, 0x1a000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x000a0201u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00100201u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
    {0x1e3e8010u, 0x00800000u, 0xff0a0002u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u},
    {0x1e3e8010u, 0x00800000u, 0xff100002u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u},
    {0x1efe0010u, 0x00802000u, 0x00000203u, 0xff000000u, 0xff050101u, 0x14000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00000008u, 0xff000000u, 0xff000101u, 0x1a000001u, 0x00000000u},
    {0x1efe0010u, 0x00802000u, 0x00000203u, 0xff000000u, 0xff050101u, 0x14000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00000001u, 0xff000000u, 0xff840101u, 0x1a000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x000a0001u, 0xff000000u, 0xff840101u, 0x00000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00100001u, 0xff000000u, 0xff840101u, 0x00000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x000a0001u, 0xff000000u, 0xff070101u, 0x00000001u, 0x00000000u}};
static const struct r701_fx_row r701_fx_b8[] = {
    {0x1e3e8010u, 0x00c00000u, 0x00150001u, 0xff000000u, 0xff000101u, 0x00000001u, 0x00000000u},
    {0x1e3e8010u, 0x00c00000u, 0x00000006u, 0xff000000u, 0xff840101u, 0x1a000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x000a0201u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00100201u, 0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
    {0x1e3e8010u, 0x00800000u, 0xff0a0002u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u},
    {0x1e3e8010u, 0x00800000u, 0xff100002u, 0xff000100u, 0xff0f0101u, 0x09000001u, 0x00000000u},
    {0x1efe0010u, 0x00802000u, 0x00000203u, 0xff000000u, 0xff050101u, 0x14000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00000008u, 0xff000000u, 0xff000101u, 0x1a000001u, 0x00000000u},
    {0x1efe0010u, 0x00802000u, 0x00000203u, 0xff000000u, 0xff050101u, 0x14000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00000001u, 0xff000000u, 0xff840101u, 0x1a000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x000a0001u, 0xff000000u, 0xff840101u, 0x00000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00100001u, 0xff000000u, 0xff840101u, 0x00000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x000a0001u, 0xff000000u, 0xff070101u, 0x00000001u, 0x00000000u}};
static const struct r701_fx_row r701_fx_5b[] = {
    {0x1e3e0010u, 0x00802000u, 0xff020001u, 0xff000000u, 0xff000101u, 0x07000001u, 0x00000000u},
    {0x1e3e0010u, 0x00800000u, 0x00020001u, 0xff000000u, 0xff000101u, 0x07000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x0000000cu, 0xff000000u, 0xff840101u, 0x1a000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x00000305u, 0xff000000u, 0xff020101u, 0x1a000001u, 0x00000000u},
    {0x1efe8010u, 0x00c00000u, 0x0000000cu, 0xff000000u, 0xff000101u, 0x1a000001u, 0x00000000u}};
static const struct r701_fx_table r701_fx_tables[] = {
    {0x97,5,UINT64_C(0xb0a2bc974edfe290),r701_fx_97},
    {91,5,UINT64_C(0xa94a604352fb0b25),r701_fx_5b},
    {251, 1, UINT64_C(0xf1832c61cbf84d6d), r701_fx_fb}, {45, 4, UINT64_C(0xd7c940f8a71b3728), r701_fx_2d},
    {112, 4, UINT64_C(0xaa183044888cf2b8), r701_fx_70},
    {113, 5, UINT64_C(0xbb6d2b1095380393), r701_fx_71}, {115, 3, UINT64_C(0x09018472ec48e7ba), r701_fx_73},
    {116, 3, UINT64_C(0x071f84d0a7ef477a), r701_fx_74}, {117, 3, UINT64_C(0x1e7f0bc95c062360), r701_fx_75},
    {118, 3, UINT64_C(0x94b1fa6eb33cc4e8), r701_fx_76}, {183, 13, UINT64_C(0xfef11f8b5101c238), r701_fx_b7},
    {184, 13, UINT64_C(0x498528a6d36e230d), r701_fx_b8}};
static const struct r701_fx_table *r701_fx_table(unsigned member)
{
  for (unsigned i = 0; i < sizeof(r701_fx_tables) / sizeof(*r701_fx_tables); i++)
    if (r701_fx_tables[i].member == member)
      return r701_fx_tables + i;
  return NULL;
}
static unsigned r203_sequence_index(unsigned member)
{
  return member == 0xfe                       ? 4
         : member == 0xff                     ? 5
         : member == 0xfc                     ? 1
         : (member == 0xfb || member == 0xfd) ? 2
                                              : member;
}
static unsigned r203_capture_member(const gh_effect_create_call *c)
{
  return c->request.bank == 0x64 && (c->request.index == 4 || c->request.index == 5)
             ? 0xfau + c->request.index
         : c->request.bank == 0x64 && c->request.index >= 1 && c->request.index <= 2
             ? 0xfbu + c->request.index
         : c->request.bank == 0x58 && c->request.index == 2 && c->configuration_death_part_zero == 1
             ? 0xfb
             : c->request.index;
}

static const uint8_t*r203_sequence_request_record(const gh_actor_model*m,const gh_effect_create_request*q)
{
  if (q && q->bank == 0x58 && q->index >= 0x68 && q->index <= 0x6b && !q->mode && q->selector == -1) {
    const uint8_t *fx = r805_core_attack_effect_record(m, q->actor);
    return fx && fx[8] == q->index ? fx : NULL;
  }
  if (q && q->bank == 0x58 && q->selector == -1) {
    const uint8_t *r = r701_sequence_request_record(m, q->actor, q->index, q->mode);
    if (r)
      return r;
  }
  if (q && q->bank == 0x64 && (q->index == 4 || q->index == 5) && !q->mode && q->selector == -1) {
    const uint8_t *fx = r805_attack_effect_record(m, q->actor);
    return fx && fx[8] == q->index ? fx : NULL;
  }
  if (q && q->bank == 0x64 && (q->index == 1 || q->index == 2) && !q->mode && q->selector == -1) {
    const uint8_t *fx = r805_arrival_effect_record(m, q->actor);
    return fx && fx[8] == q->index ? fx : NULL;
  }
  if (!q || q->mode || q->selector != -1)
    return NULL;
  if (q->bank == 0x58 && (q->index == 0xba || q->index == 0xbb)) {
    const uint8_t *fx = r701_em16_effect_record(m, q->actor);
    return fx && fx[8] == q->index ? fx : NULL;
  }
  const uint8_t *r = gh_effect_registered_r203_evade_record(m, q->actor);
  if (!r)
    return NULL;
  if (r[7] == q->bank && r[8] == q->index)
    return r;
  return r[8] == 12 && q->bank == 0x58 && q->index == 0x23 ? r + 12 : NULL;
}
static int r202_run_effect_owner(const gh_actor_model *m,const gh_title_player_view *actor)
{
 const gh_actor_motion *motion=m?m->motion_owner:NULL;
 return motion&&motion->b.model==m&&gh_actor_motion_r202_entry_owner(&motion->b)&&
    actor==&m->enemy_entry->object.view&&m->root.bytes==actor->bytes;
}
const uint8_t *gh_effect_registered_r202_run_record(const gh_actor_model *m,const gh_title_player_view *actor)
{
 if(!r202_run_effect_owner(m,actor))return NULL;
 const gh_actor_motion *motion=m->motion_owner;const uint8_t *p=actor->bytes,*r=motion->b.resource;
 if(w(p+0x2f4)!=(0x30b00u|((uint32_t)p[0x2f7]<<24))||p[0x2f7]>1||p[0x17c3]>1||
    !gh_actor_motion_matches_enemy_call(m->enemy_entry,motion,2,1,0)||motion->blend_frames!=10||
    motion->flags!=2u*p[0x17c3]||motion->motion.offset!=w(r+0x193c)||motion->sequence_offset!=w(r+0x1940)||
    h(p+0x3ae)!=1||!(p[0x410]&0x80))return NULL;
 const size_t offset=motion->sequence_offset,bytes=motion->b.resource_bytes;
 if(offset>bytes||bytes-offset<0x20)return NULL;
 const uint8_t *seq=r+offset;const size_t at=h(seq+0x14);
 if(memcmp(seq,"SEQ",4)||seq[0x1c]!=1||h(seq+0x16)!=1||at<0x20||at>bytes-offset||bytes-offset-at<12)return NULL;
 const uint8_t *record=seq+at,*queue=p+0x3b0;
 return !memcmp(record,(const uint8_t[]){0,0,0,0,1,0,0,0xa8,0xb,0xff,5,0},12)&&
    queue[0]==0xa8&&queue[1]==0xb&&!w(queue+4)&&queue[8]==0xff&&queue[9]==5?record:NULL;
}
gh_effect_status gh_effect_create_r202_run_0014fb48(gh_effect_create_call *c,const gh_effect_create_request *q,uint32_t scale,const gh_actor_model *m)
{
 if(!q||q->bank!=0xa8||q->index!=0xb||q->mode||q->selector!=-1||
    !gh_effect_registered_r202_run_record(m,q->actor)||scale!=w(q->actor->bytes+0x114))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_create_begin(c,q);
 if(!status){c->configuration_model=m;c->configuration_nested_scale=scale;if(q->actor->bytes[0x434]&2)c->configuration_nested_flags=0x80;}
 return status;
}
/* AA:D..10, original EM52 21BE0C/21F7B8. Row identity remains
 * tied to the registered bank, not an arbitrary copied EST. */
static int r703_attack_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  return b->model && b->model->work == b->work && gh_enemy_r703_attack_effect_request(b->model, c);
}
/* 0x77 uses two rows for every attack group, including split (8).
 * Bind updates to the same group and live EST that were validated on creation. */
static const uint64_t *r703_attack_hashes(unsigned member)
{
  static const uint8_t groups[] = {2, 3, 4, 5, 6, 7, 15, 16, 25, 26, 12, 13, 17, 18, 8, 9, 10};
  static const uint64_t hashes[][2] = {{UINT64_C(0x6370C41FF382005B), UINT64_C(0xCC671CC24595E2D9)},
                                       {UINT64_C(0x8EA51FB17A8E1003), UINT64_C(0xD0E8AF64EEC8FDF1)},
                                       {UINT64_C(0x51723AC9B59B5322), UINT64_C(0x1A5160E5D73F6A18)},
                                       {UINT64_C(0x4E6C125EFB1EF192), UINT64_C(0x4205C9F010176AE8)},
                                       {UINT64_C(0x112B083F32433372), UINT64_C(0xCA6B6921DE099219)},
                                       {UINT64_C(0x99559ABECE726479), UINT64_C(0x1DE9F01C324B785F)},
                                       {UINT64_C(0x9B5ED6A4B3450EAD), UINT64_C(0x5A5D98FEB84C0815)},
                                       {UINT64_C(0x34A3677911D4A53B), UINT64_C(0x88A4C2A62815ED5B)},
                                       {UINT64_C(0x08D2ADD88FF98729), UINT64_C(0x057774F675BAE44E)},
                                       {UINT64_C(0x0134D1AC709971D3), UINT64_C(0x9D3E32C23074DDF8)},
                                       {UINT64_C(0xC95EB523B49A1947), UINT64_C(0x321D60DD7E9E2037)},
                                       {UINT64_C(0xB04083C9277A474A), UINT64_C(0x2C85EFC47C487472)},
                                       {UINT64_C(0x655CDD5691C23CB1), UINT64_C(0x68AB880CE32079D1)},
                                       {UINT64_C(0x5878D8753D19752D), UINT64_C(0x821F02B174B90285)},
                                       {UINT64_C(0xa40dc2b5016f3b2c), UINT64_C(0xf24fd9cbc66a1fd3)},
      {UINT64_C(0x43ab8ace2c445a82),UINT64_C(0x1c0fd78dc084f0ad)},
      {UINT64_C(0x241e1e4a8295bf9d),UINT64_C(0x96aa47e376887185)}};
  for (unsigned i = 0; i < sizeof(groups); ++i)
    if (groups[i] == member)
      return hashes[i];
  return NULL;
}
static int r703_attack_row(const gh_game_effects *owner, unsigned member, gh_effect_view row)
{
  gh_effect_view est;
  return r703_attack_hashes(member) && row.bytes && row.size == 0x2f0 &&
         !gh_effect_est_at_00306030(owner, 0x77, member, &est) && est.bytes && est.size >= 16 + 2 * 0x2f0 &&
         w(est.bytes + 4) == 2 && (row.bytes == est.bytes + 16 || row.bytes == est.bytes + 16 + 0x2f0);
}

static int r302_attack_request(const gh_effect_create_call *c,const gh_effect_create_bindings *b)
{
  return b->model && b->model->work == b->work &&
         (gh_enemy_r302_attack_effect_request(b->model, c) ||
          gh_enemy_r302_signal8f_effect_request(b->model, c));
}
/* Original EM52 second effect bundle, TBL1 index4: all sixteen AA04
 * rows. Reuse the existing R302 handle/source-epoch capture after birth. */
static int r302_signal8f_row(const gh_game_effects *owner, gh_effect_view row)
{
  static const uint64_t hashes[16] = {
      UINT64_C(0x4AAF6FFCFC592F4A), UINT64_C(0x10527743FBC32A4D), UINT64_C(0xC421C02933816B37),
      UINT64_C(0x1C7C2D8922721029), UINT64_C(0x902B50CCF90FF685), UINT64_C(0xA64132658E07667D),
      UINT64_C(0xAC474B1DAB3F68C3), UINT64_C(0xAFEFC4DEF21FE458), UINT64_C(0xA544571B759EF891),
      UINT64_C(0x45C104DC124BA4FC), UINT64_C(0x5D201AEC565E6557), UINT64_C(0x46DA08BE68857B0B),
      UINT64_C(0x9A407E79BA9F2F83), UINT64_C(0xC404B26790E045C4), UINT64_C(0xAD288B756DCFD5D3),
      UINT64_C(0x1C9B9A6962DDAF84)};
  gh_effect_view est;
  if (!row.bytes || row.size != 0x2f0 || gh_effect_est_at_00306030(owner, 0xaa, 4, &est) || !est.bytes ||
      est.size < 16 + 16 * 0x2f0 || w(est.bytes + 4) != 16)
    return 0;
  for (unsigned i = 0; i < 16; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0) {
      uint64_t hash = UINT64_C(1469598103934665603);
      for (unsigned j = 0; j < 0x2f0; j++)
        hash = (hash ^ row.bytes[j]) * UINT64_C(1099511628211);
      return hash == hashes[i];
    }
  return 0;
}
static int r302_attack_row(const gh_game_effects *owner,unsigned member,gh_effect_view row)
{
 if(member==4)return r302_signal8f_row(owner,row);
 static const uint64_t hashes[4][7]={{UINT64_C(0xB3E8D3B0E1EA5A38),UINT64_C(0xFAD1F965832E0D1C),UINT64_C(0xD618BD205A5D134B),UINT64_C(0x5A9CED6C4AD6EF8F),UINT64_C(0xA5A9A786CD55CEB7),UINT64_C(0x657E180B1A4566DC),UINT64_C(0xB3A376F2E9D79BD7)},
{UINT64_C(0x483A741C0822FD61),UINT64_C(0x669EEE62EBF0292E),UINT64_C(0x3C119322D6E9DE24),UINT64_C(0xA6F071A56FAF8BBB),UINT64_C(0xF77E469782A6AB2D),UINT64_C(0x3C2DB26BDC30523D),UINT64_C(0x852DBFB42BF67936)},
{UINT64_C(0xAEB30931E3E1C124),UINT64_C(0xB06E88E5A88BB5BB),UINT64_C(0xBC6DA6CD8746D279),UINT64_C(0x98ECA172EE746EB0),UINT64_C(0x936F508EC1E0BE52),UINT64_C(0x316396BCEE59520C),UINT64_C(0x3EE248036EEB6FE7)},
{UINT64_C(0x199C2773B5A65A5F),UINT64_C(0xE4F8C8CFCCE44947),UINT64_C(0x1E4788DB0F3A7827),UINT64_C(0xF0637D6BEB761AD3),UINT64_C(0x0594F99D979C5831),UINT64_C(0x167629E2714D972A),UINT64_C(0xA8DF9633374F70D1)}};
 gh_effect_view est;
 if(member<0xd||member>0x10||!row.bytes||row.size!=0x2f0||
    gh_effect_est_at_00306030(owner,0xaa,member,&est)||!est.bytes||est.size<16+7*0x2f0||w(est.bytes+4)!=7)return 0;
 for(unsigned i=0;i<7;i++)if(row.bytes==est.bytes+16+i*0x2f0){
  uint64_t hash=UINT64_C(1469598103934665603);for(unsigned j=0;j<0x2f0;j++)hash=(hash^row.bytes[j])*UINT64_C(1099511628211);
  return hash==hashes[member-0xd][i];
 }
 return 0;
}

static int r202_run_request(const gh_effect_create_call *c,const gh_effect_create_bindings *b)
{
 return b->model&&c->configuration_model==b->model&&b->model->work==b->work&&
    c->request.bank==0xa8&&c->request.index==0xb&&!c->request.mode&&c->request.selector==-1&&
    !c->attachment_selector&&!c->configuration_nested_group&&
    gh_effect_registered_r202_run_record(b->model,c->request.actor)&&
    c->configuration_nested_scale==w(c->request.actor->bytes+0x114);
}

/* EM50 attack and brace calls use the authored A8 records. The unused
 * resource SEQs1978/19D8 remain outside the original251 selector. */
const uint8_t *gh_effect_registered_r202_melee_record(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!r202_run_effect_owner(model,actor))return NULL;
 const gh_actor_motion *motion=model->motion_owner;const uint8_t *p=actor->bytes,*r=motion->b.resource;
 const unsigned action=h(p+0x2f4)>>8;
 if((action!=0x15&&action!=0x16&&action!=0x21&&action!=0x22&&action!=0x23)||w(p+0x2f4)!=(0x10000u|(action<<8))||(int16_t)h(p+0x54a)<=0||
    !(action==0x23?gh_actor_motion_bound_r202_ranged(motion,0):action==0x22?gh_r202_em50_row(motion,0x19ac):action==0x21?gh_actor_motion_bound_r202_brace(motion):gh_actor_motion_bound_r202_melee(motion,action))||h(p+0x3ae)!=1||!(p[0x410]&0x80))return NULL;
 unsigned member=0;
 if(action==0x21||action==0x22||action==0x23){
  if(motion->sequence_stage||!motion->sequence_effect_gate||memcmp(p+0x41c,&motion->sequence_time,4)||
     !isfinite(motion->sequence_time)||!isfinite(motion->sequence_window)||motion->sequence_window<=0||
     motion->sequence_time<1||motion->sequence_time>=1+motion->sequence_window)return NULL;
  member=action==0x23?0x14:action==0x22?0x16:0x13;
 }
 else if(action==0x16)member=motion->sequence_offset==w(r+0x19c0)?2:8;
 else if(motion->motion.offset==w(r+0x1974))member=motion->sequence_offset==w(r+0x197c)?9:0xa;
 else if(motion->motion.offset==w(r+0x19d0))member=motion->sequence_offset==w(r+0x19d4)?0x1a:0x1c;
 else if(motion->motion.offset==w(r+0x19e0))member=6;
 if(!member)return NULL;
 const size_t offset=motion->sequence_offset,bytes=motion->b.resource_bytes;
 if(offset>bytes||bytes-offset<0x20)return NULL;
 const uint8_t *seq=r+offset;const size_t at=h(seq+0x14);
 if(memcmp(seq,"SEQ",4)||seq[0x1c]!=1||h(seq+0x16)!=1||at<0x20||at>bytes-offset||bytes-offset-at<12)return NULL;
 const uint8_t *record=seq+at,*queue=p+0x3b0;
 return !w(record)&&h(record+4)==(action==0x21||action==0x22||action==0x23?1u:0u)&&!record[6]&&record[7]==0xa8&&record[8]==member&&record[9]==0xff&&record[10]==(action==0x22?5u:7u)&&!record[11]&&
    queue[0]==0xa8&&queue[1]==member&&!w(queue+4)&&queue[8]==0xff&&queue[9]==(action==0x22?5u:7u)?record:NULL;
}
gh_effect_status gh_effect_create_r202_melee_0014fb48(gh_effect_create_call *call,const gh_effect_create_request *request,uint32_t scale,const gh_actor_model *model)
{
 const uint8_t *record=request?gh_effect_registered_r202_melee_record(model,request->actor):NULL;
 if(!record||request->bank!=record[7]||request->index!=record[8]||request->mode||request->selector!=-1||scale!=w(request->actor->bytes+0x114))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_create_begin(call,request);
 if(!status){call->configuration_model=model;call->configuration_nested_scale=scale;if(request->actor->bytes[0x434]&2)call->configuration_nested_flags=0x80;}
 return status;
}
static int r202_melee_request(const gh_effect_create_call *call,const gh_effect_create_bindings *bindings)
{
 const uint8_t *record=bindings->model?gh_effect_registered_r202_melee_record(bindings->model,call->request.actor):NULL;
 return record&&call->configuration_model==bindings->model&&bindings->work==bindings->model->work&&call->request.bank==record[7]&&call->request.index==record[8]&&
    !call->request.mode&&call->request.selector==-1&&!call->attachment_selector&&!call->configuration_nested_group&&call->configuration_nested_scale==w(call->request.actor->bytes+0x114);
}
/* EM50 SEQ2D9AC0 frame1: eight original sprites and one distortion. */
static int em03_selector22_est_row(const uint8_t *p,unsigned i)
{
 static const struct {uint32_t header,flags,texture,clip,mode;uint8_t child,seed;} rows[]={
  {0x1e3e8010u,0x00800000u,0xff1d0001u,0x00240023u,0xff000100u,0,0},
  {0x1e3e8010u,0x00800000u,0xff1d0001u,0x00330032u,0xff000100u,0,0},
  {0x1e3e0010u,0x00802000u,0xff040001u,0x00510050u,0xff000100u,7,0},
  {0x1efe0010u,0x00c00000u,0x0400000fu,0x00560053u,0xff000100u,0,5},
  {0x1efe8010u,0x00c01000u,0x05040101u,0x00730050u,0xff000100u,0,2},
  {0x1efe8010u,0x00c01000u,0x05040201u,0x00730050u,0xff000700u,0,2},
  {0x1efe0010u,0x00c01000u,0x05040201u,0x006c0050u,0xff000100u,0,3},
  {0x1efe0010u,0x00c00000u,0x05040201u,0x006c0050u,0xff000100u,0,3},
  {0x1efe0010u,0x00c01000u,0x05040401u,0x006c0050u,0xff000700u,0,3},
 };
 return i<9&&w(p)==rows[i].header&&w(p+4)==rows[i].flags&&w(p+0xbc)==rows[i].texture&&
    w(p+0xc0)==rows[i].clip&&w(p+0x128)==rows[i].mode&&p[0x133]==rows[i].child&&
    p[0x28e]==rows[i].seed&&!w(p+0x134);
}

/* SEQ 2DBBC0 frame1 uses the same four EST rows in both rooms. */
static int em03_selector21_est_row(const uint8_t *p,unsigned i)
{
 static const uint32_t clip[]={0x00040003u,0x0026000du,0x0029000du,0x0021000du};
 return i<4&&w(p)==(i?0x1efe8010u:0x1e3e8010u)&&w(p+4)==(i?0x00c00000u:0x00800000u)&&
    w(p+0xbc)==(i?0x05040001u:0xff1d0001u)&&w(p+0xc0)==clip[i]&&
    w(p+0x128)==(i?0xff000000u:0xff000100u)&&w(p+0x130)==1u&&!w(p+0x134)&&
    p[0x12e]==(i?132u:14u)&&!w(p+0x268)&&w(p+0x290)==0x01010102u;
}

/* Pure original EST shape shared with R104; eligibility stays at callers. */
static int em03_melee_est_row(unsigned member,const uint8_t *p,unsigned index)
{
 if(w(p)!=0x1efe8010u||w(p+4)!=0x00c00000u||w(p+0x128)!=0xff000000u||w(p+0x130)!=0x12000001u||w(p+0x134))return 0;
 if(member==6)return !index&&w(p+0xbc)==0x00150001u&&w(p+0xc0)==0x00120010u;
 if(member==7)return !index&&w(p+0xbc)==0x000a0001u&&w(p+0xc0)==0x00060004u;
 if(member==9)return !index&&w(p+0xbc)==0x000a0001u&&w(p+0xc0)==0x000a0008u;
 if(member==0xa)return !index&&w(p+0xbc)==0x000a0201u&&w(p+0xc0)==0x00190012u;
 if(member==0x1a)return (!index&&w(p+0xbc)==0x000a0201u&&w(p+0xc0)==0x000c000au)||(index==1&&w(p+0xbc)==0x00100201u&&w(p+0xc0)==0x00130011u);
 return member==0x1c&&((!index&&p[0xbe]==10&&w(p+0xc0)==0x000e000cu)||(index==1&&p[0xbe]==16&&w(p+0xc0)==0x001c001au));
}

gh_effect_status gh_effect_create_r203_evade_0014fb48(gh_effect_create_call*c,const gh_effect_create_request*q,uint32_t scale,const gh_actor_model*m)
{
 const uint8_t*r=r203_sequence_request_record(m,q);
 if(!r||scale!=w(q->actor->bytes+0x114))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status e=gh_effect_create_begin(c,q);if(!e){c->configuration_model=m;c->configuration_nested_scale=scale;if(q->actor->bytes[0x434]&2)c->configuration_nested_flags=0x80;}return e;
}
static int r203_evade_request(const gh_effect_create_call*c,const gh_effect_create_bindings*b)
{
  if (c->configuration_death_part_zero == 1 && c->request.bank == 0x58 && c->request.index == 2 &&
      c->request.mode == -1 && c->request.selector == -1 && b->model && b->work == b->model->work &&
      r701_sequence_request_record(b->model, c->request.actor, 2, -1))
    return 1;
  return c->configuration_model == b->model && r203_sequence_request_record(b->model, &c->request) &&
         b->work == b->model->work && c->configuration_nested_scale == w(c->request.actor->bytes + 0x114) &&
         !c->attachment_selector && !c->configuration_nested_group;
}

#include "game_actor_motion_mixed_app35.h"
#include "game_actor_motion_r804_entry.h"
#include "game_actor_motion_r506_entry.h"
static int r701_em26_entrance_request(const gh_actor_model *model, const gh_effect_create_request *q)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !q || q->bank != 0x58 || q->index != 0x9a || q->mode || q->selector != -1 ||
      q->actor != &e->object.view || m->b.model!=model || !gh_wave_244cf8_issued(m,e))
    return 0;
  const uint8_t *p=model->root.bytes,*r=e->resource.bytes;
  if (h(p + 0x3ae) != 1 ||
      w(p + 0x3b0) != 0x9a58u || w(p + 0x3b4) || w(p + 0x3b8) != 0x7ffu)
    return 0;
  const uint8_t *seq = r + m->sequence_offset;
  static const uint8_t record[12] = {0, 0, 0, 0, 0, 0, 0, 0x58, 0x9a, 0xff, 7, 0};
  return !memcmp(seq, "SEQ", 4) && h(seq + 0x14) == 0x4c && h(seq + 0x16) == 1 &&
         !memcmp(seq + 0x4c, record, 12);
}
static int entrance_effect_request(const gh_actor_model *model, const gh_effect_create_request *q)
{
  if (model && q && model->motion_owner && model->enemy_entry &&
      q->actor == &model->enemy_entry->object.view && q->bank == 0x6f && q->index == 0x12 && !q->mode &&
      q->selector == -1 && gh_r506_entry_fx_record(model->motion_owner) && model->root.bytes[0x2f6] == 1) {
    const uint8_t *a = model->root.bytes;
    return h(a + 0x3ae) == 1 && w(a + 0x3b0) == 0x126fu && !w(a + 0x3b4) && w(a + 0x3b8) == 0x7ffu;
  }
  if(r701_em26_entrance_request(model,q))return 1;
  if (model && q && q->bank == 0xd0 && q->index>=1 && q->index<=5 && !q->mode && q->selector == -1 &&
      model->motion_owner && model->enemy_entry && q->actor == &model->enemy_entry->object.view) {
    const gh_actor_motion *motion = model->motion_owner;
    const uint8_t *p = model->root.bytes;
    return motion->b.model == model && (q->index==5?gh_r804_entry_fx_record(motion)!=NULL:gh_r804_paired_fx(motion,NULL)==q->index) && p[0x2f6] == 1 &&
           (p[0x3ae] | (unsigned)p[0x3af] << 8) == 1 && w(p + 0x3b0) == (0xd0u | ((uint32_t)q->index<<8)) && !w(p + 0x3b4) &&
           w(p + 0x3b8) == 0x7ff;
  }
  if (!model || !q || q->bank != 0x9a || q->index != 2 || q->mode || q->selector != -1 || !q->actor ||
      !model->enemy_entry || !model->motion_owner || q->actor != &model->enemy_entry->object.view)
    return 0;
  const gh_actor_motion *m = model->motion_owner;
  unsigned row = 0;
  if (!gh_mixed_app35_binding(&m->b, &row) || row != 0x36f0 || m->b.model != model || !m->bound ||
      !m->complete || !m->sequence_valid || m->motion.bytes != m->b.resource ||
      m->motion.offset != w(m->b.resource + row) || m->sequence_offset != w(m->b.resource + row + 4) ||
      !m->original_call.complete || m->original_call.model != model ||
      m->original_call.resource != m->b.resource || m->original_call.motion_offset != m->motion.offset ||
      m->original_call.candidate_offset != m->sequence_offset || m->original_call.start_frame_bits ||
      m->original_call.blend_frames || m->original_call.flags || m->original_call.release_previous)
    return 0;
  const uint8_t *p = model->root.bytes;
  const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
  if (p[0x2f6] != 1 || seq > n || n - seq < 0x20 || memcmp(m->b.resource + seq, "SEQ", 4) ||
      (p[0x3ae] | (unsigned)p[0x3af] << 8) != 1 || w(p + 0x3b0) != 0x29a || w(p + 0x3b4) ||
      w(p + 0x3b8) != 0x7ff)
    return 0;
  const uint8_t *h = m->b.resource + seq;
  const size_t at = (h[0x14] | (unsigned)h[0x15] << 8);
  static const uint8_t record[12] = {0, 0, 0, 0, 0, 0, 0, 0x9a, 2, 0xff, 7, 0};
  return h[0x1c] == 1 && (h[0x16] | (unsigned)h[0x17] << 8) == 1 && at <= n - seq && n - seq - at >= 12 &&
         !memcmp(h + at, record, 12);
}

#include "game_enemy_em60_sequence_fx.h"
gh_effect_status gh_effect_create_actor_sequence_model_0014fb48(gh_effect_create_call *call,
 const gh_effect_create_request *request,uint32_t scale,const gh_actor_model *model)
{
  if (request && !request->bank && request->index >= 0x29 && request->index <= 0x2b) {
    const uint8_t *fx = gh_em56_counter70_effect_record(model, request->actor);
    if (!fx || request->index != fx[8] || request->mode || request->selector != -1 ||
        scale != w(model->root.bytes + 0x114) || !scale || (scale & 0x80000000u) ||
        (scale & 0x7f800000u) == 0x7f800000u)
      return GH_EFFECT_UNSUPPORTED;
    gh_effect_status result = gh_effect_create_begin(call, request);
    if (!result) {
      call->configuration_model = model;
      call->configuration_nested_scale = scale;
    }
    return result;
  }
  if (request && request->bank == 0xaa && request->index == 4) {
    const uint8_t *fx = model ? gh_r302_signal8f_effect_record(model->motion_owner) : NULL;
    if (!fx || request->actor != &model->enemy_entry->object.view || request->mode ||
        request->selector != -1 || scale != w(model->root.bytes + 0x114) || !scale ||
        (scale & 0x80000000u) || (scale & 0x7f800000u) == 0x7f800000u)
      return GH_EFFECT_UNSUPPORTED;
    gh_effect_status status = gh_effect_create_begin(call, request);
    if (!status) {
      call->configuration_model = model;
      call->configuration_nested_scale = scale;
      if (model->root.bytes[0x434] & 2u)
        call->configuration_nested_flags = 0x80;
    }
    return status;
  }
  if (request && request->bank == 0xc8) {
    const uint8_t *fx = gh_r603_attack_effect_record(model, request->actor);
    if (!fx || request->index != fx[8] || request->mode || request->selector != -1 ||
        scale != w(model->root.bytes + 0x114) || !scale || (scale & 0x80000000u) ||
        (scale & 0x7f800000u) == 0x7f800000u)
      return GH_EFFECT_UNSUPPORTED;
    gh_effect_status status = gh_effect_create_begin(call, request);
    if (!status) {
      call->configuration_model = model;
      call->configuration_nested_scale = scale;
      if (model->root.bytes[0x434] & 2u)
        call->configuration_nested_flags = 0x80;
    }
    return status;
  }
  if (request && (request->bank == 0xb8||request->bank==0xcd)) {
    const uint8_t *fx = request->bank==0xcd?gh_em76_sequence_attach_record(model,request->actor):gh_em60_melee_sequence_attach_record(model, request->actor);
    if (!fx || request->index != fx[8] || request->mode || request->selector != -1 ||
        scale != w(model->root.bytes + 0x114) || !scale || (scale & 0x80000000u) ||
        (scale & 0x7f800000u) == 0x7f800000u)
      return GH_EFFECT_UNSUPPORTED;
    gh_effect_status status = gh_effect_create_begin(call, request);
    if (!status) {
      call->configuration_model = model;
      call->configuration_nested_scale = scale;
      if (model->root.bytes[0x434] & 2u)
        call->configuration_nested_flags = 0x80;
    }
    return status;
  }

  if(request&&request->bank==0x58&&request->index==0x5b&&request->mode==-1&&
     request->selector==-1&&r701_sequence_request_record(model,request->actor,0x5b,-1))
    return gh_effect_create_r203_evade_0014fb48(call,request,scale,model);
  if (request && request->bank == 0x64 && (request->index == 4 || request->index == 5))
    return gh_effect_create_r203_evade_0014fb48(call, request, scale, model);
  /* CORE 58:68..6B is also used by the street EM0C. Only R805
   * binds the trails to EM4F's native captured parts. */
  if (request && request->bank == 0x58 && request->index >= 0x68 && request->index <= 0x6b &&
      (r805_effect_owner(model,request->actor)||
       (r301_em0c_effect_owner(model,request->actor)&&
        gh_r301_em0c_attack_row(model->motion_owner))))
    return gh_effect_create_r203_evade_0014fb48(call, request, scale, model);
  if (entrance_effect_request(model, request)) {
    if (scale != w(model->root.bytes + 0x114) || !scale || (scale & 0x80000000u) ||
        (scale & 0x7f800000u) == 0x7f800000u)
      return GH_EFFECT_UNSUPPORTED;
    gh_effect_status status = gh_effect_create_begin(call, request);
    if (!status) {
      call->configuration_nested_scale = scale;
      call->configuration_model = model;
      if (model->root.bytes[0x434] & 2u)
        call->configuration_nested_flags = 0x80;
    }
    return status;
  }
  if (request && request->bank == 0x64 && (request->index == 1 || request->index == 2) && !request->mode &&
      request->selector == -1) {
    const uint8_t *fx = r805_arrival_effect_record(model, request->actor);
    if (!fx || fx[8] != request->index || scale != w(request->actor->bytes + 0x114) || !scale ||
        (scale & 0x80000000u) || (scale & 0x7f800000u) == 0x7f800000u)
      return GH_EFFECT_UNSUPPORTED;
    gh_effect_status result = gh_effect_create_begin(call, request);
    if (!result) {
      call->configuration_model = model;
      call->configuration_nested_scale = scale;
      if (request->actor->bytes[0x434] & 2u)
        call->configuration_nested_flags = 0x80;
    }
    return result;
  }
 if(!request||request->bank!=0x58||request->selector!=-1)return GH_EFFECT_UNSUPPORTED;
 const int charge=registered_em0a_charge_request(model,request);
 const int card=!request->mode&&registered_short_counter_effect(model,request->actor,request->index);
 /* 21F7B8 calls 2A8608 directly. Its scale starts at 1.0 and
  * reads the actor's +114 only when +434 bit 1 is set. */
 const int direct=(request->index==0xae||request->index==0xaf)&&street_attack_request(model,request);
 if((!charge&&request->mode)||
    (!charge&&!card&&!street_attack_request(model,request)&&!registered_attack_request(model,request->actor,request->index)&&
     !timed_em0a_request(model,request->actor,request->index)&&
     !(gh_effect_registered_em0a_melee_owner(model,request->actor,request->index)&&
       w(request->actor->bytes+0x2f4)==0x00011500u)&&
     !(r100_slide_owner(model,request->actor,request->index)&&
       !request->actor->bytes[0x2f4]&&request->actor->bytes[0x2f5]==0x19&&
       request->actor->bytes[0x2f6]==em0a_slide_phase(request->index)&&
       !request->actor->bytes[0x2f7]&&(int16_t)(w(request->actor->bytes+0x548)>>16)>0))||!scale||
    (scale&0x80000000u)||(scale&0x7f800000u)==0x7f800000u||
    scale!=(direct&&!(request->actor->bytes[0x434]&2u)?0x3f800000u:w(request->actor->bytes+0x114)))
  return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_create_begin(call,request);
 if(!status){
  call->configuration_nested_scale=scale;call->configuration_model=model;
  if(request->actor->bytes[0x434]&2u)call->configuration_nested_flags=0x80;
 }
 return status;
}

gh_effect_status gh_effect_create_actor_sequence_0014fb48(gh_effect_create_call *call,
 const gh_effect_create_request *request,uint32_t scale)
{
 return gh_effect_create_actor_sequence_in_room_0014fb48(call,request,scale,NULL);
}

static gh_effect_status lookup_est(const gh_game_effects *owner,uint32_t bank,uint32_t index,
 gh_effect_view *result)
{
 *result=(gh_effect_view){0};
 const gh_effect_resource *resource=NULL;
 for(unsigned i=0;i<64;i++)if(owner->resources[i].kind==(int32_t)bank){resource=owner->resources+i;break;}
 if(!resource||!resource->tbl1.bytes||resource->tbl1.size<4)return GH_EFFECT_OK;
 gh_effect_view table=resource->tbl1;
 const uint32_t count=w(table.bytes);
 if(count>(table.size-4)/4)return GH_EFFECT_BOUNDS;
 if(index>count)return GH_EFFECT_OK;
 const uint32_t offset=w(table.bytes+(size_t)index*4);
 if(!offset)return GH_EFFECT_OK;
 if(offset>table.size||16>table.size-offset)return GH_EFFECT_BOUNDS;
 size_t end=table.size;
 for(unsigned i=1;i<=count;i++){
  const uint32_t next=w(table.bytes+(size_t)i*4);
  if(next>offset&&next<end)end=next;
 }
 *result=(gh_effect_view){table.bytes+offset,end-offset};
 return GH_EFFECT_OK;
}

#include "game_effect_r501_ship.inc"
#include "game_effect_r607_attack.inc"
/* PL00's real R2031E5C C1 borrows EM06, but the effect follows PL00's
 * own parts. Validate issuance before birth; retain that part/resource proof
 * independently of the current player C1 and the lender's later AI state. */
#include "game_effect_r700_em0f64_hold.inc"
static int r203_hold_birth(const gh_actor_model*m,const gh_effect_create_request*q)
{
 if(r700_em0f64_hold_birth(m,q))return 1;
 if(!m||!q||q->bank!=0x63||q->index!=0x3c||q->mode!=-1||q->selector!=-1||!q->actor||
  !m->work||m->work->room!=0x203||q->actor->bytes!=m->root.bytes||q->actor->size!=m->root.size||
  !gh_actor_motion_bound_r203_hold(m->motion_owner))return 0;
 const gh_actor_motion*t=m->motion_owner;const uint8_t*p=m->root.bytes,*r=t->b.resource;const size_t n=t->b.resource_bytes,seq=t->sequence_offset;
 if(!r||seq>n||n-seq<0x20||memcmp(r+seq,"SEQ\0",4)||r[seq+0x1c]!=1||h(r+seq+0x16)!=1)return 0;
 const unsigned off=h(r+seq+0x14);if(off<0x20||off>n-seq||n-seq-off<12)return 0;const uint8_t*effect=r+seq+off;
 return w(effect)==UINT32_MAX&&!h(effect+4)&&!effect[6]&&effect[7]==0x63&&effect[8]==0x3c&&effect[9]==0xff&&effect[10]==1&&!effect[11]&&
  !t->sequence_stage&&t->sequence_effect_gate&&(p[0x410]&0x80)&&h(p+0x3ae)==1&&p[0x3b0]==0x63&&p[0x3b1]==0x3c&&
  w(p+0x3b4)==UINT32_MAX&&p[0x3b8]==0xff&&p[0x3b9]==1&&
  !memcmp(p+0x41c,&t->sequence_time,4)&&isfinite(t->sequence_time)&&isfinite(t->sequence_window)&&
  t->sequence_window>0&&t->sequence_time>=0&&t->sequence_time<t->sequence_window;
}
static int r203_hold_request(const gh_effect_create_call*c,const gh_effect_create_bindings*b)
{
 return c&&b&&c->configuration_model==b->model&&b->model&&b->model->work==b->work&&
  r203_hold_birth(b->model,&c->request)&&c->configuration_nested_scale==w(c->request.actor->bytes+0x114);
}
gh_effect_status gh_effect_create_r203_hold_0014fb48(gh_effect_create_call*c,const gh_effect_create_request*q,uint32_t scale,const gh_actor_model*m)
{
 if(!r203_hold_birth(m,q)||!scale||(scale&0x80000000u)||(scale&0x7f800000u)==0x7f800000u||scale!=w(q->actor->bytes+0x114))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_create_begin(c,q);if(!status){c->configuration_model=m;c->configuration_nested_scale=scale;}return status;
}
static int r203_hold_row(const gh_game_effects*owner,gh_effect_view row)
{
 if(r700_em0f64_hold_row(owner,row))return 1;
 gh_effect_view est;if(!owner||!row.bytes||row.size!=0x2f0||lookup_est(owner,0x63,0x3c,&est)||!est.bytes||est.size!=16+10*0x2f0||w(est.bytes+4)!=10)return 0;
 static const uint64_t hashes[10]={UINT64_C(0x47648ECD2205F1CB),UINT64_C(0x4850CB4B20BAFC48),UINT64_C(0xF0A8C24DF810611D),UINT64_C(0x688867E3C5D86AE2),UINT64_C(0x43889ED43A047ADC),UINT64_C(0x56B04020E064B7D0),UINT64_C(0xF6EE4C409FF65F66),UINT64_C(0x23FE9C220AEE0822),UINT64_C(0x7338035EE2982781),UINT64_C(0x5B57B895CF97C891)};
 for(unsigned i=0;i<10;i++)if(row.bytes==est.bytes+16+i*0x2f0){uint64_t value=UINT64_C(14695981039346656037);for(unsigned byte=0;byte<0x2f0;byte++){value^=row.bytes[byte];value*=UINT64_C(1099511628211);}return value==hashes[i];}
 return 0;
}

static int r203_shield_birth(const gh_actor_model*m,const gh_effect_create_request*q)
{
 if(!m||!q||q->bank||q->index!=0x45||q->mode||q->selector!=-1||!q->actor||
    q->actor->bytes!=m->root.bytes||q->actor->size!=m->root.size||!gh_r203_shield_hold_bound(m->motion_owner))return 0;
 const gh_actor_motion*t=m->motion_owner;const uint8_t*p=m->root.bytes,*r=t->b.resource;
 const size_t n=t->b.resource_bytes,seq=t->sequence_offset;
 if(seq>n||n-seq<0x20||memcmp(r+seq,"SEQ\0",4)||r[seq+0x1c]!=1||h(r+seq+0x16)!=1)return 0;
 const unsigned off=h(r+seq+0x14);if(off<0x20||off>n-seq||n-seq-off<12)return 0;const uint8_t*effect=r+seq+off;
 return !w(effect)&&!h(effect+4)&&!effect[6]&&!effect[7]&&effect[8]==0x45&&effect[9]==0xff&&effect[10]==7&&!effect[11]&&
    !t->sequence_stage&&t->sequence_effect_gate&&(p[0x410]&0x80)&&h(p+0x3ae)==1&&!p[0x3b0]&&p[0x3b1]==0x45&&
    !w(p+0x3b4)&&p[0x3b8]==0xff&&p[0x3b9]==7&&!memcmp(p+0x41c,&t->sequence_time,4)&&
    isfinite(t->sequence_time)&&isfinite(t->sequence_window)&&t->sequence_window>0&&t->sequence_time>=0&&t->sequence_time<t->sequence_window;
}
static int r203_shield_request(const gh_effect_create_call*c,const gh_effect_create_bindings*b)
{
 return c&&b&&b->model&&c->configuration_model==b->model&&b->model->work==b->work&&
    r203_shield_birth(b->model,&c->request)&&c->configuration_nested_scale==w(c->request.actor->bytes+0x114);
}
gh_effect_status gh_effect_create_r203_shield_0014fb48(gh_effect_create_call*c,const gh_effect_create_request*q,uint32_t scale,const gh_actor_model*m)
{
 if(!r203_shield_birth(m,q)||!scale||(scale&0x80000000u)||(scale&0x7f800000u)==0x7f800000u||scale!=w(q->actor->bytes+0x114))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_create_begin(c,q);if(!status){c->configuration_model=m;c->configuration_nested_scale=scale;}return status;
}
static int r203_shield_row(const gh_game_effects*owner,gh_effect_view row)
{
 gh_effect_view est;if(!owner||!row.bytes||row.size!=0x2f0||lookup_est(owner,0,0x45,&est)||!est.bytes||est.size!=16+17*0x2f0||w(est.bytes+4)!=17)return 0;
 static const uint64_t hashes[17]={UINT64_C(0x66CF45EAAB57743D),UINT64_C(0xB26AB6058AABA76D),UINT64_C(0xFFBF0E1312D29D61),UINT64_C(0xFDB33E411A6BAB52),UINT64_C(0xFC6B2BE6ABC7134C),UINT64_C(0xA945C125237F3CF2),UINT64_C(0x2EA556FF922CAC42),UINT64_C(0xA43CCE207DC1C1C6),UINT64_C(0x69FD9733F6C17E25),UINT64_C(0x5A96A1F2D95D87CD),UINT64_C(0x7D21A9D8742EA272),UINT64_C(0xEA5F6A01A021611C),UINT64_C(0x7D56FA11AE737A74),UINT64_C(0x4128FB0EEA043D7A),UINT64_C(0xAA4E173EE8CB41EE),UINT64_C(0x743448882FB137F6),UINT64_C(0xB755F3338E3A8771)};
 for(unsigned i=0;i<17;i++)if(row.bytes==est.bytes+16+i*0x2f0){uint64_t value=UINT64_C(14695981039346656037);for(unsigned byte=0;byte<0x2f0;byte++){value^=row.bytes[byte];value*=UINT64_C(1099511628211);}return value==hashes[i];}
 return 0;
}

static unsigned r203_sequence_bank(unsigned member)
{
 const struct r701_fx_table *table=r701_fx_table(member);if(table)return 0x58;
  if(member>=0xfc&&member<=0xff)return 0x64;
  if((member>=0x68&&member<=0x6b)||member==0xba||member==0xbb)return 0x58;
  if (member == 0x6c || member == 0x66 || member == 0x91 || member == 0x92)
    return 0x58;
  return member == 0x2c || member == 0x5a || member == 0x54 || member == 0x23 || member == 0x6e || member == 0x6f || member == 0x55 ||
                 member == 0x58
             ? 0x58u
             : 0x63u;
}
static int r203_evade_row(const gh_game_effects*e,unsigned member,gh_effect_view r)
{
  if (member >= 0x68 && member <= 0x6b) {
    static const uint32_t authored[3][8] = {{0x1e1ea010u, 0x00800000u, 0xff1f0001u, 0x000b000au,
                                             0xff000100u, 0xff000201u, 0x24000001u, 0x00000000u},
                                            {0x1e1e8010u, 0x00800000u, 0xff1f0001u, 0x000b000au,
                                             0xff000100u, 0xff190101u, 0x24000001u, 0x00000000u},
                                            {0x1efe8010u, 0x00c00000u, 0x000a0201u, 0x001c0008u,
                                             0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u}};
    static const uint32_t timings[4] = {0x001c0008u, 0x00160008u, 0x002d0008u, 0x00210008u};
    gh_effect_view est;
    if (!r.bytes || r.size != 0x2f0 || lookup_est(e, 0x58, member, &est) || !est.bytes ||
        est.size < 16 + 3 * 0x2f0 || w(est.bytes + 4) != 3)
      return 0;
    const uintptr_t first = (uintptr_t)(est.bytes + 16), at = (uintptr_t)r.bytes;
    if (at < first || at - first >= 3 * 0x2f0 || (at - first) % 0x2f0)
      return 0;
    const unsigned row = (unsigned)((at - first) / 0x2f0);
    const uint8_t *p = r.bytes;
    return w(p) == authored[row][0] && w(p + 4) == authored[row][1] && w(p + 0xbc) == authored[row][2] &&
           w(p + 0xc0) == (row == 2 ? timings[member - 0x68] : authored[row][3]) &&
           w(p + 0x128) == authored[row][4] && w(p + 0x12c) == authored[row][5] &&
           w(p + 0x130) == authored[row][6] && w(p + 0x134) == authored[row][7];
  }

  const struct r701_fx_table *table = r701_fx_table(member);
  if (table) {
    gh_effect_view est;
    const unsigned index = member == 0xfb ? 2 : member;
    if (!r.bytes || r.size != 0x2f0 || lookup_est(e, 0x58, index, &est) || !est.bytes ||
        est.size < 16 + table->count * 0x2f0 || w(est.bytes + 4) != table->count)
      return 0;
    for (unsigned i = 0; i < table->count; i++)
      if (r.bytes == est.bytes + 16 + i * 0x2f0) {
        const struct r701_fx_row *v = table->rows + i;
        const uint8_t *p = r.bytes;
        return w(p) == v->header && w(p + 4) == v->flags && w(p + 0xbc) == v->part &&
               w(p + 0x128) == v->mode && w(p + 0x12c) == v->texture && w(p + 0x130) == v->type &&
               w(p + 0x134) == v->extra;
      }
    return 0;
  }
  if (member == 0xfe || member == 0xff) {
    static const uint32_t authored[6][8] = {{0x1e1ea010u, 0x00800000u, 0xff1f0001u, 0x00090008u,
                                             0xff000100u, 0xff000201u, 0x24000001u, 0x00000000u},
                                            {0x1e1e8010u, 0x00800000u, 0xff1f0001u, 0x00090008u,
                                             0xff000100u, 0xff190101u, 0x24000001u, 0x00000000u},
                                            {0x1efe8010u, 0x00c00000u, 0x000a0201u, 0x003f0008u,
                                             0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
                                            {0x1e1ea010u, 0x00800000u, 0xff200001u, 0x00090008u,
                                             0xff000100u, 0xff000201u, 0x24000001u, 0x00000000u},
                                            {0x1e1e8010u, 0x00800000u, 0xff200001u, 0x00090008u,
                                             0xff000100u, 0xff190101u, 0x24000001u, 0x00000000u},
                                            {0x1efe8010u, 0x00c00000u, 0x00100201u, 0x003f0008u,
                                             0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u}};
    gh_effect_view est;
    const unsigned index = r203_sequence_index(member);
    if (!r.bytes || r.size != 0x2f0 || lookup_est(e, 0x64, index, &est) || !est.bytes ||
        est.size < 16 + 6 * 0x2f0 || w(est.bytes + 4) != 6)
      return 0;
    const uintptr_t first = (uintptr_t)(est.bytes + 16), at = (uintptr_t)r.bytes;
    if (at < first || at - first >= 6 * 0x2f0 || (at - first) % 0x2f0)
      return 0;
    const unsigned row = (unsigned)((at - first) / 0x2f0);
    const uint8_t *p = r.bytes;
    const uint32_t timing = member == 0xff && (row == 2 || row == 5) ? 0x002b0008u : authored[row][3];
    return w(p) == authored[row][0] && w(p + 4) == authored[row][1] && w(p + 0xbc) == authored[row][2] &&
           w(p + 0xc0) == timing && w(p + 0x128) == authored[row][4] && w(p + 0x12c) == authored[row][5] &&
           w(p + 0x130) == authored[row][6] && w(p + 0x134) == authored[row][7];
  }
  if (member == 0xfc || member == 0xfd) {
    /*Original EM4F/EM0C64:TBL1 maps1->8 rows,2->2 rows. Index2
   *is exactly the first two rows of1, but remains a distinct EST. */
    static const uint32_t authored[8][8] = {{0x1e300010u, 0x00800000u, 0x0000000fu, 0x00010000u,
                                             0xff000002u, 0xff050101u, 0x00000001u, 0x00000000u},
                                            {0x1efe8010u, 0x00800000u, 0x00000014u, 0x00010000u,
                                             0xff000000u, 0xff840101u, 0x00000001u, 0x00000000u},
                                            {0x1e1ea010u, 0x00800000u, 0xff1f0001u, 0x00630062u,
                                             0xff000100u, 0xff000201u, 0x24000001u, 0x00000000u},
                                            {0x1e1e8010u, 0x00800000u, 0xff1f0001u, 0x00630062u,
                                             0xff000100u, 0xff190101u, 0x24000001u, 0x00000000u},
                                            {0x1efe8010u, 0x00c00000u, 0x000a0201u, 0x00990062u,
                                             0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u},
                                            {0x1e1ea010u, 0x00800000u, 0xff200001u, 0x00630062u,
                                             0xff000100u, 0xff000201u, 0x24000001u, 0x00000000u},
                                            {0x1e1e8010u, 0x00800000u, 0xff200001u, 0x00630062u,
                                             0xff000100u, 0xff190101u, 0x24000001u, 0x00000000u},
                                            {0x1efe8010u, 0x00c00000u, 0x00100201u, 0x00990062u,
                                             0xff000000u, 0xff000101u, 0x12000001u, 0x00000000u}};
    const unsigned count = member == 0xfc ? 8u : 2u, index = member == 0xfc ? 1u : 2u;
    gh_effect_view est;
    if (!r.bytes || r.size != 0x2f0 || lookup_est(e, 0x64, index, &est) || !est.bytes ||
        est.size < 16 + count * 0x2f0 || w(est.bytes + 4) != count)
      return 0;
    const uintptr_t first = (uintptr_t)(est.bytes + 16), at = (uintptr_t)r.bytes;
    if (at < first || at - first >= count * 0x2f0 || (at - first) % 0x2f0)
      return 0;
    const unsigned row = (unsigned)((at - first) / 0x2f0);
    const uint8_t *p = r.bytes;
    return w(p) == authored[row][0] && w(p + 4) == authored[row][1] && w(p + 0xbc) == authored[row][2] &&
           w(p + 0xc0) == authored[row][3] && w(p + 0x128) == authored[row][4] &&
           w(p + 0x12c) == authored[row][5] && w(p + 0x130) == authored[row][6] &&
           w(p + 0x134) == authored[row][7];
  }
  if (member == 0xba || member == 0xbb) {
    gh_effect_view est;
    if (!r.bytes || r.size != 0x2f0 || lookup_est(e, 0x58, member, &est) || !est.bytes ||
        est.size < 16 + 2 * 0x2f0 || w(est.bytes + 4) != 2)
      return 0;
    const uint8_t *p = r.bytes;
    const int trail = p == est.bytes + 16 + 0x2f0;
    return (p == est.bytes + 16 || trail) && w(p) == (trail ? 0x1e3e8010u : 0x1efe8010u) &&
           w(p + 4) == 0x00c00000u && p[0xbe] == 16 && !p[0x136] &&
           w(p + 0x128) == (trail ? 0xff000100u : 0xff000000u) &&
           w(p + 0x12c) == (trail ? 0xff0f0101u : 0xff000101u) &&
           w(p + 0x130) == (trail ? 0x09000001u : 0x12000001u);
  }
  if (member == 0x6c) {
    static const uint64_t hashes[1] = {UINT64_C(0xf727406974fc8a6e)};
    gh_effect_view est;
    if (!r.bytes || r.size != 0x2f0 || lookup_est(e, 0x58, member, &est) || !est.bytes ||
        est.size != 16 + 1 * 0x2f0 || w(est.bytes + 4) != 1)
      return 0;
    const uintptr_t first = (uintptr_t)(est.bytes + 16), at = (uintptr_t)r.bytes;
    if (at < first || at - first >= 1 * 0x2f0 || (at - first) % 0x2f0)
      return 0;
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned i = 0; i < 0x2f0; i++)
      hash = (hash ^ r.bytes[i]) * UINT64_C(1099511628211);
    return hash == hashes[(at - first) / 0x2f0];
  }

  if (member == 0x66) {
    static const uint64_t hashes[4] = {UINT64_C(0xb0ac1476688ee3cf), UINT64_C(0x50e7f58f01654074),
                                       UINT64_C(0x8321be1ff936413e), UINT64_C(0xfda960e28c2dad75)};
    gh_effect_view est;
    if (!r.bytes || r.size != 0x2f0 || lookup_est(e, 0x58, member, &est) || !est.bytes ||
        est.size != 16 + 4 * 0x2f0 || w(est.bytes + 4) != 4)
      return 0;
    const uintptr_t first = (uintptr_t)(est.bytes + 16), at = (uintptr_t)r.bytes;
    if (at < first || at - first >= 4 * 0x2f0 || (at - first) % 0x2f0)
      return 0;
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned j = 0; j < 0x2f0; j++)
      hash = (hash ^ r.bytes[j]) * UINT64_C(1099511628211);
    return hash == hashes[(at - first) / 0x2f0];
  }

  if (member == 0x91 || member == 0x92) {
    static const uint64_t hashes[2][8] = {
        {UINT64_C(0x7ffbb5caea50b062), UINT64_C(0x461a0b9ca59f9a6e), UINT64_C(0x76e84b2e28d8c617),
         UINT64_C(0x669e48bb32194955), UINT64_C(0xde2a9e43e36fc69e), UINT64_C(0xe5ff4986b608d5f3),
         UINT64_C(0xe37e525cc72c5c2f), UINT64_C(0x56254eb1940bea3c)},
        {UINT64_C(0x6db3438f38ddf74d), UINT64_C(0x17e415c8e0b3e17a), UINT64_C(0x9066aac05f082f07),
         UINT64_C(0x6fbc08264a93481d), UINT64_C(0x70313c0078fec9aa), UINT64_C(0xec2c5873b137c24d),
         UINT64_C(0x610d021e99d0c3b0), UINT64_C(0xc3aec2832f892e6d)}};
    gh_effect_view est;
    if (!r.bytes || r.size != 0x2f0 || lookup_est(e, 0x58, member, &est) || !est.bytes ||
        est.size != 16 + 8 * 0x2f0 || w(est.bytes + 4) != 8)
      return 0;
    const uintptr_t first = (uintptr_t)(est.bytes + 16), at = (uintptr_t)r.bytes;
    if (at < first || at - first >= 8 * 0x2f0 || (at - first) % 0x2f0)
      return 0;
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned j = 0; j < 0x2f0; j++)
      hash = (hash ^ r.bytes[j]) * UINT64_C(1099511628211);
    return hash == hashes[member - 0x91][(at - first) / 0x2f0];
  }

 if(!r.bytes||r.size!=0x2f0)return 0;
 static const struct {
   unsigned bank, member, count;
   uint64_t hashes[16];
 } profiles[] = {
     {88,
      44,
      4,
      {UINT64_C(0x0720BF44D9965EC2), UINT64_C(0xDB01388DD57FBB75), UINT64_C(0x21D72F421D611F1E),
       UINT64_C(0x39304524FFA57480)}},
     {88,
      90,
      4,
      {UINT64_C(0xAD46E3B37D4D2DBA), UINT64_C(0xF1BF6F6BD17A9C99), UINT64_C(0xD5CD34419063DF6E),
       UINT64_C(0x2473CF06382E4FD9)}},
     {99, 13, 2, {UINT64_C(0x849A4E09BC22B615), UINT64_C(0xB0B94F5EDCF24B29)}},
     {99, 9, 2, {UINT64_C(0xA0566877112EBD9D), UINT64_C(0x96D5193C30133519)}},
     {99, 10, 2, {UINT64_C(0x413F0446E6E57CCA), UINT64_C(0x86B6C00E29CC88C4)}},
     {88, 84, 1, {UINT64_C(0x13AEC1F46A6B5409)}},
     {88, 85, 1, {UINT64_C(0x25BB8A3F415C094C)}},
     {88, 88, 1, {UINT64_C(0x8024D936C23D6C86)}},
     {99,
      1,
      5,
      {UINT64_C(0xD8E362C7BE89D75B), UINT64_C(0x50B7FC0EADA6735A), UINT64_C(0x2C65DAAEB78CD569),
       UINT64_C(0xC243BE41F5A12A2A), UINT64_C(0x7DAAA62F11F3398C)}},
     {99,
      2,
      5,
      {UINT64_C(0x999872A5B5F5364B), UINT64_C(0x4AE8DC745DF6CE5A), UINT64_C(0x63639F8CE4AAE603),
       UINT64_C(0x353B6438607E618A), UINT64_C(0xB7028F6A411AA2EC)}},
     {99,
      3,
      13,
      {UINT64_C(0x999872A5B5F5364B), UINT64_C(0x4AE8DC745DF6CE5A), UINT64_C(0x7608F3D45EB27F93),
       UINT64_C(0x69B5FBAD88D763EA), UINT64_C(0x32A2F464AB61B59C), UINT64_C(0xE6E89A987AA3528D),
       UINT64_C(0x213BBFD82614801C), UINT64_C(0x64E22A8732B37A73), UINT64_C(0xC531C8EE63C19ACA),
       UINT64_C(0xF1290E99B7ED4C3C), UINT64_C(0x41CBF8619DDB5AC9), UINT64_C(0x067413D13AF09494),
       UINT64_C(0x794E3E4A59513CF8)}},
     {99,
      4,
      15,
      {UINT64_C(0x999872A5B5F5364B), UINT64_C(0x4AE8DC745DF6CE5A), UINT64_C(0x04121F8F8082BEB9),
       UINT64_C(0x1E9D75F546B191B4), UINT64_C(0x4510C670BCFADC64), UINT64_C(0xDFDAF994194B0331),
       UINT64_C(0x49DCEB511BDA16D8), UINT64_C(0x4788C4B932CB2849), UINT64_C(0xD01D25293170AD74),
       UINT64_C(0x720E0C7A9AFFEF18), UINT64_C(0xA36B86D58CF2EC4D), UINT64_C(0x3FC2024FE83DC02C),
       UINT64_C(0x9FED3452A02E9A89), UINT64_C(0xD65BE4FFB4857024), UINT64_C(0x71AA268889CEDCC8)}},
     {99,
      5,
      10,
      {UINT64_C(0xA84877895B5F5C46), UINT64_C(0x2F88E22139F7FFAA), UINT64_C(0xB217C2F45220690C),
       UINT64_C(0x9E540DA9469CE9FC), UINT64_C(0x998F38CE521B70EB), UINT64_C(0xAB825DAD712057DC),
       UINT64_C(0x009ABF82A04CC038), UINT64_C(0xAEA8C3584B27AC66), UINT64_C(0xD5EC166A3C7CAFED),
       UINT64_C(0xC663DD1E58435301)}},
     {99,
      6,
      10,
      {UINT64_C(0x491243A4B9FDAAE4), UINT64_C(0x0503D5B04C904500), UINT64_C(0x92BD3B43D7F649C6),
       UINT64_C(0xF2ED6E5FBCACA2F6), UINT64_C(0x74C55198DC9603C1), UINT64_C(0xBF84F5F29A1DF046),
       UINT64_C(0xB4E4E55FAC0073FA), UINT64_C(0x05DD3DE290E07CCC), UINT64_C(0xC28E4B02C8E59D28),
       UINT64_C(0x866BA259DD845C59)}},
     {99,
      7,
      13,
      {UINT64_C(0x6D746BA4525F305A), UINT64_C(0x464938754A3C3D38), UINT64_C(0x70328AA9D51ACC34),
       UINT64_C(0x92079ECB04E875F1), UINT64_C(0xAC98CAF8C2F9AC4B), UINT64_C(0x13C033AEFCEA4DA5),
       UINT64_C(0x06FCDFBD0BD8DB7D), UINT64_C(0x99DE71CDBA29DD47), UINT64_C(0xF0037AFF16E0676F),
       UINT64_C(0x96AF5561697CAACA), UINT64_C(0xECBE2E0F6E38972C), UINT64_C(0x80E9C8CCF49B12A7),
       UINT64_C(0xC193C40F2167C270)}},
     {99,
      8,
      13,
      {UINT64_C(0xB6A70D943512E5CA), UINT64_C(0xF015C0CA57D648D7), UINT64_C(0x42072A6B91A91A84),
       UINT64_C(0x7E6995B1AA43B3DE), UINT64_C(0x76E84CBB65F99955), UINT64_C(0xC6DD9DD2DFA29F2B),
       UINT64_C(0x1009344D9C36F1B7), UINT64_C(0xDD8B8D5B64985187), UINT64_C(0xE317EAB7DA60CF1E),
       UINT64_C(0x3628C42A2D8DFC8C), UINT64_C(0x13F3CFC03C6D3E07), UINT64_C(0x08970FE1979A90DF),
       UINT64_C(0xBD0F471CD7718FDC)}},
     {99,
      12,
      3,
      {UINT64_C(0xBABF2F3A66F29673), UINT64_C(0xFA33A7D21821F524), UINT64_C(0x57408A175F665C31)}},
     {88,
      110,
      4,
      {UINT64_C(0xAC445598B34DF0F0), UINT64_C(0x0EFA2C8FC7F0E1F3), UINT64_C(0xC3F3319BB4D1D1D7),
       UINT64_C(0xEB91712D6C08A6D8)}},
     {88,
      111,
      16,
      {UINT64_C(0x908F1BF526C52FF8), UINT64_C(0x6D328325285F4D59), UINT64_C(0x87E58E3BE3BFB0D8),
       UINT64_C(0xE6A2385250714E59), UINT64_C(0x7F8C1AA924FE2808), UINT64_C(0x789CC341F847ED69),
       UINT64_C(0xA105FF9FA13B054C), UINT64_C(0x64798867AAFC80DD), UINT64_C(0xA8DE38B810628022),
       UINT64_C(0xE052ABEE5AFFBA0F), UINT64_C(0x9554D3EDA8701214), UINT64_C(0x7943C9562CEE40A5),
       UINT64_C(0xDA7C733CFDACA0B8), UINT64_C(0x4D70B25CC646B059), UINT64_C(0x8E16052B3AD653E2),
       UINT64_C(0x752F1AEA3A744C7E)}},
     {88, 35, 1, {UINT64_C(0x8DEBB08DA1525498)}}};
 unsigned profile;for(profile=0;profile<sizeof(profiles)/sizeof(profiles[0]);profile++)if(profiles[profile].member==member)break;
 if(profile==sizeof(profiles)/sizeof(profiles[0]))return 0;const unsigned count=profiles[profile].count;
 gh_effect_view est;if(lookup_est(e,profiles[profile].bank,member,&est)||!est.bytes||est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 unsigned i;for(i=0;i<count;i++)if(r.bytes==est.bytes+16+i*0x2f0)break;if(i==count)return 0;
 uint64_t hash=UINT64_C(14695981039346656037);for(unsigned k=0;k<0x2f0;k++)hash=(hash^r.bytes[k])*UINT64_C(1099511628211);
 return hash==profiles[profile].hashes[i];
}
static unsigned r203_sequence_rows(unsigned member)
{
  const struct r701_fx_table *table = r701_fx_table(member);
  if (table)
    return table->count;
  if (member >= 0x68 && member <= 0x6b)
    return 3;
  if (member == 0xfe || member == 0xff)
    return 6;
  if (member == 0xfc)
    return 8;
  if (member == 0xfd)
    return 2;
  if (member == 0xba || member == 0xbb)
    return 2;
  if(member==0x6c)return 1;
  if (member == 0x66 || member == 0x2c || member == 0x5a)
    return 4;
  if (member == 0x91 || member == 0x92)
    return 8;
  return member == 0x54                                ? 1
         : (member == 0x55 || member == 0x58)          ? 1
         : member == 0x6e                              ? 4
         : member == 0x6f                              ? 16
         : member <= 2                                 ? 5
         : (member == 3 || member == 7 || member == 8) ? 13
         : member == 4                                 ? 15
         : member == 5 || member == 6                  ? 10
         : (member == 9 || member == 10)               ? 2
         : member == 13                                ? 2
         : member == 12                                ? 3
         : member == 0x23                              ? 1
                                                       : 0;
}

gh_effect_status gh_effect_est_at_00306030(const gh_game_effects*owner,uint32_t bank,uint32_t index,
 gh_effect_view*out){
 if(!owner||!owner->ready||!out||!index||bank==3)return GH_EFFECT_ARGUMENT;
 return lookup_est(owner,bank,index,out);
}

gh_effect_status gh_effect_event_cut_present_002fa128(const gh_game_effects *owner,
 uint32_t cut,int *present)
{
 if(!owner||!owner->ready||!present||cut==UINT32_MAX)return GH_EFFECT_ARGUMENT;
 gh_effect_view entry;
 gh_effect_status status=lookup_est(owner,6,cut+1,&entry);
 if(!status)*present=entry.bytes!=NULL;
 return status;
}
/* Actual305FB0: locate group in SSD's first relative table, then choose the
 * same ordinal from its second table. Views stay within the owned SSD. */
static gh_effect_status ambient_est(gh_effect_create_call*c){
 gh_effect_view ssd=c->owner->ssd;if(!ssd.bytes){if(ssd.size)return fail(c,0x305fb0,GH_EFFECT_BOUNDS);c->original_return=0;c->complete=1;return GH_EFFECT_OK;}if(ssd.size<24)return fail(c,0x305fb0,GH_EFFECT_BOUNDS);
 uint64_t group=(uint64_t)w(ssd.bytes+16)+16,est=(uint64_t)w(ssd.bytes+20)+16;if(group>ssd.size||16>ssd.size-group||est>ssd.size||16>ssd.size-est)return fail(c,0x305fb0,GH_EFFECT_BOUNDS);uint32_t count=w(ssd.bytes+(size_t)group+4);if(count>(ssd.size-(size_t)group-16)/4||count>(ssd.size-(size_t)est-16)/4)return fail(c,0x305fb0,GH_EFFECT_BOUNDS);
 for(unsigned i=0;i<count;i++){uint64_t row=group+w(ssd.bytes+(size_t)group+16+(size_t)i*4)+16;if(row>ssd.size||2>ssd.size-row)return fail(c,0x305fb0,GH_EFFECT_BOUNDS);if((uint32_t)(ssd.bytes[row]|(unsigned)ssd.bytes[row+1]<<8)!=c->request.index)continue;uint64_t start=est+w(ssd.bytes+(size_t)est+16+(size_t)i*4)+16;if(start>ssd.size||16>ssd.size-start)return fail(c,0x305fb0,GH_EFFECT_BOUNDS);size_t end=ssd.size;for(unsigned j=0;j<count;j++){uint64_t next=est+w(ssd.bytes+(size_t)est+16+(size_t)j*4)+16;if(next>start&&next<end)end=(size_t)next;}if(w(ssd.bytes+(size_t)start)!=0x545345){c->original_return=0;c->complete=1;return GH_EFFECT_OK;}c->est=(gh_effect_view){ssd.bytes+(size_t)start,end-(size_t)start};c->count=w(c->est.bytes+4);if(c->count>(c->est.size-16)/0x2f0)return fail(c,0x3066d0,GH_EFFECT_BOUNDS);c->config_flags=0x40;c->stage=1;return GH_EFFECT_OK;
 }
 c->original_return=0;c->complete=1;return GH_EFFECT_OK;
}
int gh_effect_ambient_row_is_bound(gh_game_effects *owner,uint32_t index,gh_effect_view row)
{
 if(!owner||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_create_call lookup={.owner=owner,.request={.index=index}};
 if(ambient_est(&lookup)||!lookup.est.bytes)return 0;
 for(unsigned i=0;i<lookup.count;i++)
  if(row.bytes==lookup.est.bytes+16+(size_t)i*0x2f0)return 1;
 return 0;
}

int gh_effect_ambient_radial_row_is_bound(gh_game_effects *e,uint32_t index,gh_effect_view row)
{
 if(!gh_effect_ambient_row_is_bound(e,index,row))return 0;
 const uint8_t *r=row.bytes;float radius;memcpy(&radius,r+0x248,4);
 return w(r)==0x1e300010u&&w(r+4)==0x00800000u&&(int8_t)r[0xbc]>0&&r[0xbd]<=1&&
  r[0xbe]==0xff&&!r[0xbf]&&w(r+0xc0)==0x00010000u&&w(r+0x128)==0xff000102u&&
  w(r+0x130)==1&&!r[0x136]&&!r[0x137]&&w(r+0x1c0)==0x3f800000u&&
  !w(r+0x1c4)&&!w(r+0x1c8)&&!w(r+0x1cc)&&isfinite(radius)&&
  /* Original30433C..360/3046xx retains a signed radius; R607 uses -0.9/-1/-1.5. */
  !w(r+0x24c)&&!w(r+0x250)&&!w(r+0x254)&&!w(r+0x258)&&!r[0x27c]&&!w(r+0x2a0);
}

static gh_effect_status storage(gh_effect_create_call*c,const gh_effect_create_bindings*b){
 const gh_effect_release_bindings*s=&b->storage;gh_game_effects*e=s->effects;if(!e||!e->ready||!s->esp||s->esp_bytes<0x100180||!s->emitters||s->emitter_bytes<0x26060)return GH_EFFECT_ARGUMENT;
 if(c->owner&&c->owner!=e)return GH_EFFECT_ARGUMENT;c->owner=e;
 if(e->native&&(e->native->owner!=e||e->native->esp!=s->esp||e->native->emitters!=s->emitters))return GH_EFFECT_ARGUMENT;
 return GH_EFFECT_OK;
}
/* Actual ten emitter rows of CORE58:59, from the long escape reaction clip. */
static int escape_effect_row_59(const uint8_t *row,unsigned i)
{
 static const uint8_t parts[]={2,2,0,0,2,0,0,0,0,0};
 static const uint8_t kind[]={7,7,0x1a,0x1a,7,0x14,0x14,0x14,0x1a,0};
 static const uint8_t item[]={0,0,0,7,0,4,5,5,132,0};
 static const uint32_t flags[]={0x00802000,0x00800000,0x00c00000,0x00c00000,
  0x00800000,0x00800000,0x00802000,0x00802000,0x00c00000,0x00c00000};
 return i<10&&!row[0x128]&&!row[0x136]&&row[0xbe]==parts[i]&&row[0x133]==kind[i]&&
    row[0x12e]==item[i]&&w(row+4)==flags[i];
}

static int player_dodge_effect_row(uint32_t index,const uint8_t *row)
{
 if(row[0x128]||row[0x136])return 0;
 if(index==0x15||index==0x16){
  const unsigned part=row[0xbe],child=row[0x133];
  const uint32_t flags=w(row+4);
  if(child==0x12)return part==2&&flags==0x00c00000u;
  if(child==0)return (part==2||part==(index==0x15?23u:19u))&&flags==0x00800000u;
  return child==0x1a&&flags==0x00c00000u&&
         (index==0x15?(part==0||part==21):(part==25||part==24));
 }
 if(index==0x17&&row[0xbe]==0&&row[0x133]==7)
  return w(row+4)==0x00800000u;
 return (index==0x17||index==0x18)&&row[0xbe]==21&&row[0x133]==0&&w(row+4)==0x00c00000u;
}

static int forward_evade_effect_row(unsigned index,const uint8_t *row)
{
 if(index<0x29||index>0x2b||row[0xbe]!=4||row[0x128]||row[0x136])return 0;
 if(row[0x133]==9)return row[0x12e]==15&&w(row+4)==0x00800000u&&
    w(row)==(index==0x2b?0x1e3ec010u:0x1e3e8010u);
 return row[0x133]==0x12&&!row[0x12e]&&w(row)==0x1efe8010u&&w(row+4)==0x00c00000u;
}
int gh_effect_r200_catapult_part_is_bound(gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(!actor||!actor->bytes||actor->size!=0x640||actor->original_vtable214!=0x428c20||
    (w(actor->bytes+0x2fc)>>16)!=0x3bd||selector!=actor||!row.bytes||row.size!=0x2f0)
  return 0;
 const uint8_t *r=row.bytes;
 /* Three original CORE00:13 rows, all attached to the catapult model root. */
 return w(r)==0x1efe8010u&&w(r+4)==0x00c01000u&&!r[0xbe]&&!r[0x128]&&
     r[0x133]==1&&!r[0x136]&&(r[0x12e]==10||r[0x12e]==132);
}

int gh_effect_r101_door_break_part_is_bound(gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(!gh_om_door_break_room(actor)||selector!=actor||!row.bytes||row.size!=0x2f0)return 0;
 const uint8_t *r=row.bytes;
 return w(r)==0x1efe8010u&&w(r+4)==0x00c00000u&&
        !r[0xbe]&&!r[0x128]&&!r[0x133]&&!r[0x136]&&(r[0x12e]==132||r[0x12e]==2);
}

/* CORE58:29 attaches the EM02 capture burst to part 25. */
static int r100_em02_capture_actor(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<0x16c8||actor->original_vtable214!=0x4479c8||
    (w(actor->bytes+0x2fc)>>16)!=0x202)return 0;
 const uint8_t *p=actor->bytes;
 const unsigned stamp=w(p+0x640)&0xffffu;
 const uint32_t dependency=w(p+0x564),home=w(p+0x16c4);
 if(dependency==0x203&&stamp==19&&!p[0x1650])return 1;
 return dependency==0x202&&((stamp==4&&p[0x1650]==2&&home==6)||
    (!p[0x1650]&&((stamp==29&&home==2)||(stamp==32&&!home))));
}

/* 22360C: validate the real 6E8 C1 at issue. The emitter continues with
 * the same registered model and part, independently of later AI choices. */
static int em02_capture_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!registered_enemy_resource_owner(model,actor)||model->part_count<=25)return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 /* The 204 factory's MD1 also dispatches 22360C with its own 6E8.
  * Retain the actual model through expiry even after the AI advances. */
 if(entry->request.object_kind==0x204)
    return entry->request.dependency_kind==0x203&&w(actor->bytes+0x564)==0x203&&
       gh_enemy_entry_model_is_long_grab_lender(model);
 /* The 202 factory selects the same capture for both unarmed
  * pursuers. MD1 and MD4 each supply their own part 25. */
 const uint32_t dep=entry->request.dependency_kind;
 return entry->request.object_kind==0x202&&!entry->request.dependency_flags&&
    gh_enemy_entry_model_is_default_counter(model)&&w(actor->bytes+0x564)==dep&&
    ((dep==0x202&&entry->initialize.model.occurrence==4)||
     (dep==0x203&&entry->initialize.model.occurrence==1));
}
static int em02_capture_motion(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!em02_capture_owner(model,actor))return 0;
 const gh_actor_motion *motion=model->motion_owner;
 const gh_object_view *r=&model->enemy_entry->resource;
 if(!motion||!motion->bound||!motion->complete||!motion->sequence_valid||motion->b.model!=model||
    motion->b.resource!=r->bytes||motion->b.resource_bytes!=r->file_extent||r->file_extent<0x6f4||
    motion->b.borrowed_resource_owner||motion->b.borrowed_resource_entry||
    motion->b.borrowed_resource_pools||motion->b.borrowed_resource_handle||motion->b.borrowed_resource_snapshot_known||
    motion->motion.bytes!=r->bytes||motion->motion.size!=r->file_extent||
    motion->motion.offset!=w(r->bytes+0x6e8)||motion->start_frame_bits||motion->blend_frames!=3||
    motion->flags!=(actor->bytes[0x17c3]?2:0)||!(h(actor->bytes+0x3ac)&2u)||w(actor->bytes+0x5f4)||
    (motion->sequence_offset!=w(r->bytes+0x6ec)&&motion->sequence_offset!=w(r->bytes+0x6f0)))return 0;
 const gh_actor_motion_invocation *call=&motion->original_call;
 return call->complete&&call->model==model&&call->work==model->work&&call->resource==r->bytes&&
    call->resource_bytes==r->file_extent&&call->motion_offset==motion->motion.offset&&
    call->candidate_offset==motion->sequence_offset&&!call->start_frame_bits&&call->blend_frames==3&&
    call->flags==motion->flags&&call->release_previous;
}

static int r100_em02_capture_row(const uint8_t *row)
{
 if(row[0xbe]!=25||row[0x128]||row[0x136]||w(row+4)!=0x00c00000u)return 0;
 if(row[0x133]==0x1a)return w(row)==0x1e3e8010u;
 return !row[0x133]&&(w(row)==0x1efe6010u||w(row)==0x1efee010u);
}

/* A8:03 is the original parentless EM03 ground impact from SEQ 2E7FC0. */
static int r104_em03_ground_row(const uint8_t *row,unsigned index)
{
 static const uint32_t est_flags[]={0x1e3e0010,0x1e3e0010,0x1efe0010,0x1efe0010,
     0x1efe6010,0x1efee010,0x1efee010};
 static const uint32_t node_flags[]={0x800000,0x800000,0xa00000,0x800000,0xc00000,0xc00000,0xc00000};
 static const uint8_t child[]={24,20,20,20,21,21,21};
 return index<sizeof(child)&&w(row)==est_flags[index]&&w(row+4)==node_flags[index]&&
     row[0xbe]==0xff&&row[0x133]==child[index]&&!row[0x136];
}

static int r104_em03_ground_record(const gh_game_effects *effects,gh_effect_view record,unsigned start)
{
 gh_effect_view est;
 if(!record.bytes||record.size!=0x2f0||gh_effect_est_at_00306030(effects,0xa8,3,&est)||
    !est.bytes||est.size<16+7*0x2f0||w(est.bytes+4)!=7)return 0;
 for(unsigned i=start;i<7;++i)
  if(record.bytes==est.bytes+16+i*0x2f0)return r104_em03_ground_row(record.bytes,i);
 return 0;
}

static int actor_ambient_request(const gh_effect_create_request *request)
{
 return request->bank==0x58&&(request->index==0xb||request->index==0xc||request->index==0xd||request->index==0xe||request->index==0x6d);
}

static int actor_ambient_request_bound(const gh_effect_create_call *c,const gh_effect_create_bindings *b)
{
 return c->request.mode==4&&c->request.selector==-1&&b->model&&b->model->work==b->work&&
    gh_effect_enemy_ambient_member(b->model,c->request.actor)==c->request.index&&
    c->configuration_nested_scale==w(c->request.actor->bytes+0x114);
}

static int enemy_pressure_request(const gh_effect_create_request *request)
{
 return request->bank==0x58&&(request->index==7||request->index==0xf);
}
static int enemy_pressure_request_bound(const gh_effect_create_call *c,const gh_effect_create_bindings *b)
{
 return enemy_pressure_request(&c->request)&&
    c->request.mode==(c->request.index==7?5:-1)&&c->request.selector==-1&&
    b->model&&b->model->work==b->work&&registered_enemy_resource_owner(b->model,c->request.actor)&&
    c->configuration_scale_explicit&&c->configuration_nested_scale==w(c->request.actor->bytes+0x114);
}

#include "game_effect_r406_attack.h"
#include "game_effect_r406_attack.inc"
#include "game_effect_r704_attack.inc"
#include "game_effect_r801_a9.h"
/* Original 58:2 ground dust is shared by the EM50 and EM56 death
 * sequences. Keep its actual dependency through deferred ESP release. */
static int late_ground_death(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!model||!actor||!model->motion_owner||model->motion_owner->b.model!=model||
    !gh_late_bound_death(model->motion_owner)||actor!=&model->enemy_entry->object.view)return 0;
 const unsigned dep=w(actor->bytes+0x564);
 return dep==0x250||(dep==0x256&&model->work->room==0x806);
}
/* EM65 BD:2, original type17 projectile launch: three part0 sprites
 * and one unattached model0 ESP14. Authenticate every authored byte. */
/* Original 1BB914 attaches CORE3C to the issued EM56 subtype26. */
static int em56_core3c_row(const gh_game_effects *effects, gh_effect_view row)
{
  static const uint64_t hashes[4] = {UINT64_C(0x33a51867531dde08), UINT64_C(0x03b34f7a14cc8916),
                                     UINT64_C(0xec7bbe0a5f27d8a0), UINT64_C(0xd579dd80799f532f)};
  gh_effect_view group = {0};
  if (!effects || !row.bytes || row.size != 0x2f0 || gh_effect_est_at_00306030(effects, 0, 0x3c, &group) ||
      !group.bytes || group.size != 16 + 4 * 0x2f0 || w(group.bytes + 4) != 4)
    return 0;
  for (unsigned i = 0; i < 4; i++)
    if (row.bytes == group.bytes + 16 + i * 0x2f0) {
      uint64_t hash = UINT64_C(14695981039346656037);
      for (unsigned j = 0; j < 0x2f0; j++)
        hash = (hash ^ row.bytes[j]) * UINT64_C(1099511628211);
      return hash == hashes[i];
    }
  return 0;
}

static int r704_projectile_row(const uint8_t *p, unsigned index)
{
  static const uint64_t hashes[] = {UINT64_C(0x40CC6F6EF5731378), UINT64_C(0xFEA0D6E6263D9E67),
                                    UINT64_C(0xD456D9DE42BEAB20), UINT64_C(0x672E9301F97BCC60)};
  if (!p || index >= 4)
    return 0;
  uint64_t h = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    h = (h ^ p[i]) * UINT64_C(1099511628211);
  return h == hashes[index];
}
static int r801_spread_row(const uint8_t *p,unsigned index)
{
 static const uint64_t rows[]={UINT64_C(0x3148A08E5D9CADD4),UINT64_C(0xD58B937B5ADD0E6D),UINT64_C(0xD5C96FEDFFBECE2F)};
 if(!p||index>=3)return 0;
 uint64_t h=UINT64_C(14695981039346656037);
 for(unsigned i=0;i<0x2f0;i++)h=(h^p[i])*UINT64_C(1099511628211);
 return h==rows[index];
}
/* 3DB4/3DB8 frame0: original AB normal/rank5 groups. All bytes are
 * checked at issuance; captured native metadata owns subsequent frames. */
static int r801_ab_row(gh_effect_view row,unsigned group,unsigned ordinal)
{
 static const uint64_t hashes[]={UINT64_C(0x88FE2C3BB5E1EFC5),UINT64_C(0xA702E4EC449D499C),UINT64_C(0x97C3715CDB3B8C11),UINT64_C(0xC6EB9069C96FC7F0),UINT64_C(0x0FBB72B6AB3F05F4),UINT64_C(0x7F4362066281BC48),UINT64_C(0x774F17FD4CE5F8A0),UINT64_C(0xCCE4D8E81F589395),UINT64_C(0xA98FCA3EF7395CBC),UINT64_C(0x683EB12359C1A2FD),UINT64_C(0x1EE9B70B010F6DAD),UINT64_C(0x8896AB43B459C8D0),UINT64_C(0x19FC3FF42F5B82AD),UINT64_C(0x7CA8397A205CA97B),UINT64_C(0xF5365847405A7CE3),UINT64_C(0x286E98FEDA871C70),UINT64_C(0x2F824BECD0878544),UINT64_C(0x983F734FA288DFE4),UINT64_C(0x1B9453D032C5FD40),UINT64_C(0x528715DF2EBBC9BC),UINT64_C(0x59BAC7868546755D),UINT64_C(0x49B913AE755F868A),UINT64_C(0x3351BB91034955A7),UINT64_C(0xDC89EF9FC3194722),UINT64_C(0xBF59035AF33EEC21),UINT64_C(0xE5B4786B4A4F58EF),UINT64_C(0x3A1BBEE66BF55CF5),UINT64_C(0xA41A228627AB8DC1),UINT64_C(0x2F6EDCD5F3EA9AAE),UINT64_C(0x739E06D7AF5E7766),UINT64_C(0xBAFC2A12A22A6670),UINT64_C(0x81BEE4CAC9546462),UINT64_C(0x6E323DC3BC7D5DB4),UINT64_C(0x0BCEB0E5F92B32D6),UINT64_C(0x46572E30FD38F50E),UINT64_C(0x6936B6A08AAB7E7F),UINT64_C(0x759FE75480859BF7),UINT64_C(0xF507364CC89FEFBD),UINT64_C(0xD22A415D964645A4),UINT64_C(0x4184FBA7E1068CCE),UINT64_C(0x88DA83BF58C4A30F),UINT64_C(0xA9754483D6603C7B),UINT64_C(0xFC97AEF39CD03B15),UINT64_C(0xEE9F3DD403D2CBF3),UINT64_C(0x7938F2FEA6D92517),UINT64_C(0xACE6C6F15AC8A8C1),UINT64_C(0x3C2996D6B41BCC5E),UINT64_C(0xB958FD643BA3FCEE),UINT64_C(0x7CA1C47476069316),UINT64_C(0x4B37DC6EC9511ED4),UINT64_C(0x665DF30D12B110D1),UINT64_C(0xF94E64374FD2EBA2),UINT64_C(0x02C67117CA6288FB),UINT64_C(0x5ECD117830578A3E),UINT64_C(0x095210D6320C9D07),UINT64_C(0x5B36B704A296FFD3),UINT64_C(0x40B3E8E4094901C5),UINT64_C(0xBDBEEE7CE1285052),UINT64_C(0x5C6E45FD627FED3D),UINT64_C(0xE18CB71D2582B6ED),UINT64_C(0x4B65F76EFD503467),UINT64_C(0x370B68687768D33A),UINT64_C(0x8ACFBD608F8864AB),UINT64_C(0x0B4F412B2C96EAC0),UINT64_C(0x1B5937769B787AE2),UINT64_C(0x7FE873B008F6756E),UINT64_C(0x6BD73E51A3964BE2),UINT64_C(0x3B87A5CBF890380B),UINT64_C(0x5874457CC79A3682),UINT64_C(0xCECAC631356A59D5),UINT64_C(0x634D723233981253),UINT64_C(0xC2756C6193829156),UINT64_C(0x4EEEC3A587AEBFD7),UINT64_C(0x7BE2A405F0E56E1D),UINT64_C(0x97663A0A59C7685D),UINT64_C(0x8FD7013331F35670),UINT64_C(0x97FB70524032522A),UINT64_C(0xB38466482409AE2A),UINT64_C(0xBFD3F0896BC56290),UINT64_C(0xDC7E4BB1E5D6A25C),UINT64_C(0x5F3BEA8CB5F0A16D),UINT64_C(0xEFDDDC525C975CB7),UINT64_C(0xE0C33C8B82014C47),UINT64_C(0xB03C13B7F5BC33C2),UINT64_C(0x9E21D836A05ADF71),UINT64_C(0x89D8CE89397BF9AF),UINT64_C(0x1743C401D98EF3B5),UINT64_C(0x45B6C5BE5CA29F51),UINT64_C(0x79A5BE3C781B5B6E),UINT64_C(0xAFB4DEE1107627B6),UINT64_C(0x66F23CDD72E4FC70),UINT64_C(0x11EED40E7DA82272),UINT64_C(0x534C74D708D29604),UINT64_C(0x028DEC22D4D2106E),UINT64_C(0x800BB02771BA8A0E),UINT64_C(0x4C2B189CFC3D457F),UINT64_C(0x7735E6CD0D2165D7),UINT64_C(0x92BF87BDCCF9466D),UINT64_C(0x9B17DA04F0755844),UINT64_C(0x71FAFB71FEC508D6),UINT64_C(0xE5150DA33AC3BFEF),UINT64_C(0xC84994674604194B),UINT64_C(0xE5D8ABC8BB8EA727),UINT64_C(0x37179A6ABC96742B),UINT64_C(0x89FA4ECABEA35FA3),UINT64_C(0xF11CCD4F997731FE),UINT64_C(0x691B2A61DA619C87),UINT64_C(0x988EA7581CA8EB6D),UINT64_C(0x6B4B36E0152949F7),UINT64_C(0x6FD97FA28E790C81),UINT64_C(0xAF420D2D456EEE3C),UINT64_C(0x8E94B08846BA2860)};
 static const uint8_t normal[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59};
 static const uint8_t high[]={60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,30,31,102,103,104,105,106,107,108,109,110,111};
 if(!row.bytes||row.size!=0x2f0||(group!=0xf&&group!=0x20)||ordinal>=(group==0xf?60u:54u))return 0;
 uint64_t hash=UINT64_C(14695981039346656037);
 for(unsigned i=0;i<0x2f0;i++)hash=(hash^row.bytes[i])*UINT64_C(1099511628211);
 return hash==hashes[group==0xf?normal[ordinal]:high[ordinal]];
}
static int r801_a9_row(gh_effect_view row,unsigned index)
{
 static const uint64_t hashes[]={UINT64_C(0x34D66D7F1D91E8E5),UINT64_C(0x60AECD7DF5C14E21),UINT64_C(0x0A058253E764C0FF),UINT64_C(0x1E8263B15DAD3850),UINT64_C(0x04967D76D84794E4),UINT64_C(0x6BA9A8F5FF0E2F15),UINT64_C(0xFF87CDCDA21043FB),UINT64_C(0xE24C8D63DB645BF5),UINT64_C(0x78628B66E3472C4E),UINT64_C(0xF011B7514960AC96),UINT64_C(0x7882EAA18FF39159),UINT64_C(0xB5A16AA601F41071),UINT64_C(0xE559E5D862DB9DF9),UINT64_C(0x79938AABB026FC44),UINT64_C(0xF51279214B671FB1),UINT64_C(0x07DF240E3136F22C),UINT64_C(0xE4F9D036A28A194C),UINT64_C(0x4FAC6A548C52A333),UINT64_C(0x0A1806FCFD1632B5),UINT64_C(0x1F40FAFDC555CF81),UINT64_C(0xAA2DF3D7173B8924),UINT64_C(0x284200859964335D),UINT64_C(0xA712905FACFA6741),UINT64_C(0x6A70537683DD6074),UINT64_C(0x0D8F8767F2EBADDD),UINT64_C(0x69F7357A54B0C5AB),UINT64_C(0xAAB7C7B205A48982),UINT64_C(0x8ED2FEA1EAAE43FA),UINT64_C(0x7D2B4357BECA76F5),UINT64_C(0x5A6C318600CC914F),UINT64_C(0xB7B5237431CF5F28),UINT64_C(0xF0A78795C62E5BF6),UINT64_C(0x2BBD6B2FDA55230D),UINT64_C(0xAD33B6E4B6EEE2D9),UINT64_C(0x5EBC1D6AB3BDAC49),UINT64_C(0x313221E7F0FED9BD),UINT64_C(0x8B6BE9D667F2AD2A),UINT64_C(0x12129D6C86B6BAE1),UINT64_C(0x98A316A0C8B07675),UINT64_C(0x5FEA8CD391328B76),UINT64_C(0x79762D4896E416D1),UINT64_C(0x88FF12DBE2785935),UINT64_C(0x0230CFC823E2455D),UINT64_C(0xD54056484EF106D1),UINT64_C(0xEEB744F954759B4C),UINT64_C(0x93CBC55B2E0D3811)};
 if(!row.bytes||row.size!=0x2f0||index>46)return 0;uint64_t hash=UINT64_C(14695981039346656037);
 for(unsigned i=0;i<0x2f0;i++)hash=(hash^row.bytes[i])*UINT64_C(1099511628211);
 if(index<46)return hash==hashes[index];
 for(unsigned i=0;i<46;i++)if(hash==hashes[i])return 1;return 0;
}
static int r801_a8_effect_row(gh_effect_view row, unsigned index)
{
  static const uint64_t hashes[] = {UINT64_C(0x08043DF71BD5D465), UINT64_C(0xEA9E3D2320FE999B),
                                    UINT64_C(0xB4E2222656FCEF74), UINT64_C(0x90EF475EFC8551F5),
                                    UINT64_C(0x7D9FE251D6492445), UINT64_C(0x916ADD72CF960506)};
  if (!row.bytes || row.size != 0x2f0 || index > 6)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * UINT64_C(1099511628211);
  if (index < 6)
    return hash == hashes[index];
  for (unsigned i = 0; i < 6; i++)
    if (hash == hashes[i])
      return 1;
  return 0;
}
/* Original EM6A TBL1 entries5/6: two A4 opening rows and ten
 * finishing rows. Keep exact row identity after the issuing action ends. */
static int r801_a4_effect_row(gh_effect_view row, unsigned group, unsigned ordinal)
{
  static const uint64_t hashes[] = {
      UINT64_C(0xDAA5880C6770966F), UINT64_C(0x7FBD871194B91DDC), UINT64_C(0xFB1B33FEFEE59B85),
      UINT64_C(0x01108C5DF248DD0B), UINT64_C(0x9A8AE1F9D157763A), UINT64_C(0x17F53ECFBF97AA64),
      UINT64_C(0x6514237FFA42EA3C), UINT64_C(0x60462AB04DEEF2F8), UINT64_C(0xEEFD90FE6F845A39),
      UINT64_C(0x86315E4F961BE1E8), UINT64_C(0xC341AD970926F338), UINT64_C(0x9E21CBCF2C5CE1CA)};
  if (!row.bytes || row.size != 0x2f0 || (group != 5 && group != 6))
    return 0;
  const unsigned count = group == 5 ? 2u : 10u, base = group == 5 ? 0u : 2u;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * UINT64_C(1099511628211);
  if (ordinal < count)
    return hash == hashes[base + ordinal];
  if (ordinal != UINT32_MAX)
    return 0;
  for (unsigned i = 0; i < count; i++)
    if (hash == hashes[base + i])
      return 1;
  return 0;
}
static int r801_a9_record(gh_effect_view row)
{
  return r801_a9_row(row, 46) || r801_a8_effect_row(row, 6);
}
gh_effect_status gh_effect_create_r801_a9_0014fb48(gh_effect_create_call *call,const gh_effect_create_request *q,const gh_actor_model *m)
{
 if(!gh_enemy_r801_a9_source(m,call,q)&&!gh_enemy_r801_a45_effect_source(m,call,q))return GH_EFFECT_UNSUPPORTED;
 gh_effect_status status=gh_effect_create_begin(call,q);
 if(!status){call->configuration_model=m;call->configuration_nested_scale=w(q->actor->bytes+0x114);if(q->actor->bytes[0x434]&2)call->configuration_nested_flags=0x80;}
 return status;
}
static int r801_a9_request(const gh_effect_create_call *c,const gh_effect_create_bindings *b)
{
 return b->model&&b->model->work==b->work&&c->configuration_model==b->model&&
  (gh_enemy_r801_a9_source(b->model,c,&c->request)||gh_enemy_r801_a45_effect_source(b->model,c,&c->request))&&
  !c->attachment_selector&&!c->configuration_nested_group&&
  c->configuration_nested_scale==w(c->request.actor->bytes+0x114)&&
  c->configuration_nested_flags==((c->request.actor->bytes[0x434]&2)?0x80u:0u);
}

/* R806 REL4F4 selects the original forty-row room EST. Full bytes
 * are authenticated once at issuance; runtime consumers use its registered
 * immutable row address rather than rehashing records on each frame. */
/* R700 REL1378 uses the terminal class-2 emitter from 1:2 and then
 * 1:1. Their texture selections differ even though the radius is equal. */
int gh_effect_r700_tower_ring(const gh_game_effects *e, gh_effect_view row, unsigned index)
{
  if (!e || !row.bytes || row.size != 0x2f0 || (index != 1 && index != 2))
    return 0;
  const unsigned n = index == 1 ? 3 : 8;
  gh_effect_view est;
  if (gh_effect_est_at_00306030(e, 1, index, &est) || !est.bytes || est.size != 16 + n * 0x2f0 ||
      w(est.bytes + 4) != n || row.bytes != est.bytes + 16 + (n - 1) * 0x2f0)
    return 0;
  const uint8_t *r = row.bytes;
  return w(r) == 0x1e300010 && w(r + 4) == 0x800000 && w(r + 0xbc) == 0xff0016 &&
         w(r + 0xc0) == (index == 1 ? 0x10000u : 0x410040u) && w(r + 0x128) == 0xff000102u &&
         w(r + 0x12c) == 0xff0f0101u && w(r + 0x130) == 1 && !w(r + 0x134) && w(r + 0x248) == 0x40666666u &&
         !w(r + 0x258) && !w(r + 0x2a0);
}
/* R702's registered room1 ESTs: count4 and3, with no per-frame hashing. */
int gh_effect_r702_row_is_bound(const gh_game_effects *e, gh_effect_view row, unsigned index,
                                unsigned ordinal)
{
  if (!e || !row.bytes || row.size != 0x2f0 || (index != 1 && index != 2))
    return 0;
  const unsigned count = index == 1 ? 4 : 3;
  if (ordinal >= count)
    return 0;
  gh_effect_view est;
  if (gh_effect_est_at_00306030(e, 1, index, &est) || !est.bytes || est.size != 16 + count * 0x2f0 ||
      w(est.bytes + 4) != count || row.bytes != est.bytes + 16 + ordinal * 0x2f0)
    return 0;
  static const uint32_t keys[7][7] = {
      {0x1efe8010, 0x00fc0004, 0x00070006, 0xff000100, 0x00000001, 43, 0},
      {0x1efe8010, 0x00fc0001, 0x00070006, 0xff000100, 0x00000001, 14, 0},
      {0x1e300010, 0x00ff0016, 0x00080007, 0xff000102, 0x00000001, 15, 0x4059999a},
      {0x1efe8010, 0x00ff0018, 0x000c000b, 0xff000102, 0x00000001, 1, 0x3fb33333},
      {0x1e300010, 0x00ff0016, 0x00010000, 0xff000102, 0x00000001, 15, 0x404ccccd},
      {0x1e3e8010, 0x00ff0001, 0xffff0000, 0xff000100, 0x00000001, 14, 0},
      {0x1e3e0010, 0x00ff0001, 0x00010000, 0xff000100, 0x07000001, 0, 0}};
  const uint32_t *k = keys[(index == 1 ? 0 : 4) + ordinal];
  const uint8_t *r = row.bytes;
  return w(r) == k[0] && w(r + 4) == 0x800000u && w(r + 0xbc) == k[1] && w(r + 0xc0) == k[2] &&
         w(r + 0x128) == k[3] && w(r + 0x130) == k[4] && r[0x12e] == k[5] && w(r + 0x248) == k[6] &&
         !r[0x136] && !r[0x137] && !w(r + 0x2a0);
}

int gh_effect_r806_row_is_bound(const gh_game_effects*e,gh_effect_view row,unsigned ordinal)
{
 gh_effect_view group;
 return e&&ordinal<40&&row.bytes&&row.size==0x2f0&&
  !lookup_est(e,1,1,&group)&&group.bytes&&group.size>=16+40*0x2f0&&
  w(group.bytes+4)==40&&w(group.bytes+16)==0x1e3e0010u&&
  w(group.bytes+16+4)==0x800000u&&w(group.bytes+16+0xbc)==0xff0001u&&
  row.bytes==group.bytes+16+ordinal*0x2f0;
}

#include "game_effect_late_part.inc"
#include "game_effect_em60_native_attack.inc"

/*The typed14FB48 creator already captures this exact native model and
 *scale. Its downstream303A30 consumer must recognize the same receipt. */
static int em60_native_sequence_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  if (!c || !b || !b->model || c->configuration_model != b->model || b->model->work != b->work ||
      (c->request.bank != 0xb8&&c->request.bank!=0xcd) || c->request.mode || c->request.selector != -1)
    return 0;
  const uint8_t *fx = c->request.bank == 0xcd
                          ? gh_em76_sequence_attach_record(b->model, c->request.actor)
                          : gh_em60_melee_sequence_attach_record(b->model, c->request.actor);
  return fx && c->request.index == fx[8] && c->configuration_nested_scale &&
         c->configuration_nested_scale == w(b->model->root.bytes + 0x114) &&
         c->configuration_nested_flags == ((b->model->root.bytes[0x434] & 2u) ? 0x80u : 0u);
}
static const emitter_metadata *emitter_creator_record(const gh_effect_emitter_view *);
/* Original EM13 EFF+2F10, TABL occurrence1. 37A owns its own
 * part0/part1; preserve the parent DAT source epoch independently. */
static int r506_37a_row_source(const gh_object_source_witness *source, unsigned index, gh_effect_view row)
{
  /* TBL uses one-based index*4, not a C array following count. */
  if (!source || source->kind != 0x213 || source->size < 4078464 || !source->bytes ||
      (index != 0xa && index != 0xb) || !row.bytes || row.size != 0x2f0 ||
      gh_game_objects_validate_source(source->owner, source, source->bytes, 4078464))
    return 0;
  const uint8_t *table = source->bytes + 0x37e100 + 0x8a0;
  const uint32_t offset = w(table + index * 4);
  if (offset != (index == 0xa ? 0xdf10u : 0xe210u))
    return 0;
  const uint8_t *base = table + offset;
  if (w(base) != 0x545345 || w(base + 4) != 1 || row.bytes != base + 16)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned j = 0; j < 0x2f0; j++)
    hash = (hash ^ row.bytes[j]) * UINT64_C(1099511628211);
  return hash == (index == 0xa ? UINT64_C(0xb42b49405684836d) : UINT64_C(0x4305d6f7b9248e57));
}
static int r506_37a_fx_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  return c && b && c->configuration_model == b->model && b->model && b->model->work == b->work &&
         gh_om_r506_37a_attack_effect(b->model, c);
}
static int r506_37a_fx_owner(const object_effect_owner *owner, const gh_object_source_witness *source,
                             const gh_title_player_view *actor, const gh_actor_model *model, unsigned index,
                             gh_effect_view row)
{
  if (!owner || !object_owner_live(owner) || owner->model != model || !model || !model->work ||
      model->work->room != 0x506 || !actor || model->root.bytes != actor->bytes ||
      !r506_37a_row_source(source, index, row))
    return 0;
  void *registered = NULL;
  if (gh_room_object_lookup(owner->pools, owner->handle, GH_ROOM_OBJECT_OM, owner->factory, &registered) ||
      !registered)
    return 0;
  const gh_om_object *o = registered;
  return o->initialization && model == &o->initialization->model && actor == &o->view &&
         o->r506_factory == owner->factory && gh_om_r506_37a_resource(o);
}
static int r506_37a_fx_emitter(const gh_effect_emitter_view *v)
{
  if (!v || !v->initialized || !v->payload || v->payload_size != 0x260 || v->actor != v->selector ||
      !v->model || !v->part || !v->record.bytes || v->record.size != 0x2f0 || w(v->payload + 0x110) ||
      (w(v->payload + 0x18c) & 65535u) != 0x6f)
    return 0;
  const emitter_metadata *m = emitter_creator_record(v);
  const unsigned part = v->record.bytes[0xbe];
  return m && m->provider_model == v->model && part < v->model->part_count &&
         v->part == v->model->parts + part &&
         r506_37a_fx_owner(&m->object, &m->source, v->actor, v->model, w(v->payload + 0x18c) >> 16,
                           v->record);
}
static int r506_37a_fx_esp(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || !v || !v->payload || v->payload_size != 0x400 || v->actor != v->selector ||
      !v->record.bytes || v->record.size != 0x2f0 || (w(v->payload + 0x23a) & 65535u) != 0x6f)
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const esp_metadata *m = e->native->esps + (at - base) / 0x400u;
  const unsigned part = v->record.bytes[0xbe];
  const gh_actor_model *model = m->object.model;
  return m->associated && m->serial == v->serial && m->actor == v->actor && m->selector == v->selector &&
         m->type == v->type && v->type == v->record.bytes[0x133] && model && model->parts_ready &&
         part < model->part_count &&
         r506_37a_fx_owner(&m->object, &m->source, v->actor, model, w(v->payload + 0x23a) >> 16, v->record);
}
/* Last6F reference runs the original mode2 Kill while the registered
 * 37A model still owns its particles. Prove every remaining bank borrow
 * before allowing that real kill; a failed kill keeps its retry state. */
int gh_effect_r506_37a_bank_release_is_bound(const gh_game_effects *e, gh_effect_view bank)
{
  if (!e || !e->ready || !e->native || e->native->owner != e || !bank.bytes || bank.size != 90368)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t j = 0; j < bank.size; j++)
    hash = (hash ^ bank.bytes[j]) * UINT64_C(1099511628211);
  if (hash != UINT64_C(0xe5fd9052f10456e7))
    return 0;
  gh_bundle bundle;
  gh_bundle_entry a, b, c;
  if (gh_bundle_open(bank.bytes, bank.size, &bundle) || gh_bundle_find(&bundle, "TBL", 0, &a) ||
      gh_bundle_find(&bundle, "TBL", 1, &b) || gh_bundle_find(&bundle, "EMD", 0, &c))
    return 0;
  const gh_effect_resource *resource = NULL;
  for (unsigned j = 0; j < 64; j++)
    if (e->resources[j].kind == 0x6f) {
      resource = e->resources + j;
      break;
    }
  if (!resource || resource->tbl0.bytes != a.bytes || resource->tbl0.size != a.size ||
      resource->tbl1.bytes != b.bytes || resource->tbl1.size != b.size ||
      !((resource->references == 1 && !resource->releasing && e->emd_tables[0x6f].bytes == c.bytes &&
         e->emd_tables[0x6f].size == c.size) ||
        (!resource->references && resource->releasing && !e->emd_tables[0x6f].bytes)))
    return 0;
  const uintptr_t base = (uintptr_t)bank.bytes;
  const struct gh_effect_native *n = e->native;
  for (unsigned j = 0; j < 256; j++) {
    const uint32_t bit = UINT32_C(0x80000000) >> (j & 31);
    if (!(w(n->emitters + 0x26000 + (j >> 5) * 4) & bit))
      continue;
    const emitter_metadata *m = n->slots + j;
    if (!m->associated)
      return 0;
    const uintptr_t at = (uintptr_t)m->record;
    if (at < base || at - base >= bank.size)
      continue;
    gh_effect_emitter_view v;
    if (gh_effect_create_emitter_at(e, j, &v) || !r506_37a_fx_emitter(&v))
      return 0;
  }
  for (unsigned j = 0; j < 1024; j++) {
    const uint32_t bit = UINT32_C(0x80000000) >> (j & 31);
    if (!(w(n->esp + 0x100000 + (j >> 5) * 4) & bit))
      continue;
    const esp_metadata *m = n->esps + j;
    if (!m->associated)
      return 0;
    const uintptr_t r = (uintptr_t)m->record.bytes, t = (uintptr_t)m->texture.bytes,
                    u = (uintptr_t)m->secondary_texture.bytes;
    if (!(r >= base && r - base < bank.size) && !(t >= base && t - base < bank.size) &&
        !(u >= base && u - base < bank.size))
      continue;
    gh_effect_esp_view v;
    if (gh_effect_create_esp_at(e, j, &v) || !r506_37a_fx_esp(e, &v))
      return 0;
  }
  return 1;
}
/*109D10's BD:4 is a NULL-actor effect, tied to the real zero-power
 * Take4D receiver and its registered type17 projectile, not a room cue. */
static int r704_take4d_request(const gh_effect_create_call *c, const gh_actor_model *m)
{
  const gh_hitarea_object *take = c ? c->configuration_r704_take4d : NULL;
  if (!c || !m || !take || !take->bytes || take->size < 0x64 || take->fallback || take->group != 2 ||
      c->configuration_model != m || !m->work || m->work->room != 0x704 || m->native_identity != m ||
      !m->bound || !m->ready || m->root.original_vtable214 != 0x41d220 || m->root.size < 0x15f8 ||
      c->request.actor || c->request.bank != 0xbd || c->request.index != 4 || c->request.mode != -1 ||
      c->request.selector != -1 || c->configuration_positioned || c->attachment_selector ||
      c->configuration_nested_group || c->configuration_nested_scale || c->configuration_nested_flags ||
      h(take->bytes + 0x46) != 0x4d || w(take->bytes + 0x4c) || w(take->bytes + 0x40) != UINT32_MAX ||
      h(take->bytes + 0x44) || w(take->bytes + 0x60) != 3)
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *source = NULL;
  return !gh_hitarea_object_actor(take, &owner) && owner && owner->bytes == m->root.bytes &&
         !gh_hitarea_object_last_hit_actor(take, &source) && source &&
         gh_om3be_r704_give(m->pools, m->work, source);
}
gh_effect_status gh_effect_create_r704_take4d_begin(gh_effect_create_call *c, const gh_actor_model *m,
                                                    const gh_hitarea_object *take)
{
  const gh_effect_create_request r = {.bank = 0xbd, .index = 4, .mode = -1, .selector = -1};
  gh_effect_status status = gh_effect_create_begin(c, &r);
  if (status)
    return status;
  c->configuration_model = m;
  c->configuration_r704_take4d = take;
  return r704_take4d_request(c, m) ? GH_EFFECT_OK : GH_EFFECT_UNSUPPORTED;
}
/*16FE68/170150/170438 publish the three live OM pillar groups. */
#include "game_effect_om36a.inc"
#include "game_effect_om373.inc"
#include "game_effect_em0d25_projectile.inc"
#include "game_effect_em56_ae6.inc"

static int r700_pillar_model(const gh_actor_model *m, const gh_title_player_view *a, unsigned index)
{
  return index >= 3 && index <= 5 && m && a && gh_om_r700_pillar_factory(m) && m->root.bytes == a->bytes &&
         m->root.size == a->size && m->native_identity == m && m->ready && m->parts_ready &&
         m->part_count && !m->enemy_entry && (w(a->bytes + 0x2fc) >> 16) == 0x400u + index;
}
static int r700_pillar_row(const gh_game_effects *e, unsigned index, gh_effect_view row)
{
  static const uint64_t hashes[3][4] = {{UINT64_C(0x0d1f63ed1f8f16f5), UINT64_C(0xfa091c295473042b),
                                         UINT64_C(0x5f22bc6254be00b6), UINT64_C(0xe1ea71c3b2e1306b)},
                                        {UINT64_C(0x8d2141013750219c), UINT64_C(0x695194e92511a7cb),
                                         UINT64_C(0x773ff33f302a540f), UINT64_C(0x1a628567e3ed201d)},
                                        {UINT64_C(0xb516c6b9c05c9378), UINT64_C(0xc15fec414c1d55ad),
                                         UINT64_C(0x99574f88ebcb6706), UINT64_C(0x1cf71e55079b318f)}};
  gh_effect_view est;
  if (index < 3 || index > 5 || !row.bytes || row.size != 0x2f0 ||
      gh_effect_est_at_00306030(e, 1, index, &est) || !est.bytes || est.size != 16 + 4 * 0x2f0 ||
      w(est.bytes) != 0x545345u || w(est.bytes + 4) != 4)
    return 0;
  unsigned i;
  for (i = 0; i < 4; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0)
      break;
  if (i == 4)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned j = 0; j < 0x2f0; j++)
    hash = (hash ^ row.bytes[j]) * UINT64_C(1099511628211);
  return hash == hashes[index - 3][i];
}
static int r700_pillar_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  return c && b && b->work && b->work->room == 0x700 && c->request.bank == 1 && c->request.mode == -1 &&
         c->request.selector == -1 && !c->attachment_selector && !c->configuration_positioned &&
         !c->configuration_nested_group && r700_pillar_model(b->model, c->request.actor, c->request.index);
}
static int r700_sink_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  return c && b && b->work && b->work->room == 0x700 && c->request.bank == 1 && c->request.index >= 13 &&
         c->request.index <= 15 && !c->request.mode && c->request.selector == -1 &&
         !c->configuration_model && !c->attachment_selector && c->configuration_nested_scale &&
         c->request.actor && c->configuration_nested_scale == w(c->request.actor->bytes + 0x114) &&
         gh_r700_sink_effect(b->model, c->request.actor, c->request.index,
                             c->request.index == 13 ? 1u : 5u);
}
static int r700_sink_row(const gh_game_effects *e, unsigned index, gh_effect_view row)
{
  gh_effect_view est;
  unsigned count = index == 13 ? 2 : index == 14 ? 4 : index == 15 ? 2 : 0;
  if (!count || !e || !row.bytes || row.size != 0x2f0 || gh_effect_est_at_00306030(e, 1, index, &est) ||
      !est.bytes || est.size != 16 + count * 0x2f0 || w(est.bytes + 4) != count)
    return 0;
  for (unsigned i = 0; i < count; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0)
      return 1;
  return 0;
}
#include "game_effect_select_est.inc"

static gh_effect_status resolve_event_actor(gh_effect_create_call *call,
 const gh_effect_create_bindings *bindings,const uint8_t *row)
{
 call->event_row_actor=NULL;
 call->event_row_model=NULL;
 const uint32_t id=w(row+0x2a0);
 const uint16_t kind=(uint16_t)(id>>16);
 if(!kind)return GH_EFFECT_OK;
 if(!bindings->event_actor)return fail(call,0x297c50,GH_EFFECT_UNSUPPORTED);
 uint32_t frontier=0;
 const uint8_t code=(uint8_t)id;
 gh_effect_status status=bindings->event_actor(bindings->event_actor_context,kind,code,
  &call->event_row_actor,&call->event_row_model,&frontier);
 if(!status&&!call->event_row_actor&&(kind==0x605||kind==0x3d6)){
  status=bindings->event_actor(bindings->event_actor_context,kind==0x605?0x600:0x668,code,
   &call->event_row_actor,&call->event_row_model,&frontier);
 }
 if(status)return fail(call,frontier?frontier:0x297c50,status);
 if((call->event_row_actor&&(!call->event_row_actor->bytes||call->event_row_actor->size<0x2b5))||
    (call->event_row_model&&(!call->event_row_actor||call->event_row_model->root.bytes!=call->event_row_actor->bytes)))
  return fail(call,0x297c50,GH_EFFECT_ARGUMENT);
 return GH_EFFECT_OK;
}
/* R202 EV09/10 ordinary positive-part cNode attachments share303A30/
 * 302B58 regardless of their child class. Full original EST row witnesses
 * admit that common attachment only; child factories retain their own guards.
 * Existing EV09 radial companions remain in the same captured source domain. */
static int event_ev09_attached_record(const uint8_t*r)
{
 if(!r||r[0xbe]>=0x80||r[0x136]||!w(r+0x2a0))return 0;
 static const uint64_t hashes[]={
  UINT64_C(0x02F962CE837F25EC),UINT64_C(0x07A22292D317B835),UINT64_C(0x08EB14AADDBFBF91),UINT64_C(0x0E8D8E1194BE4A14),
  UINT64_C(0x113E3782C24D70E5),UINT64_C(0x178918CC2FCCB1CD),UINT64_C(0x185389E95489E7A2),UINT64_C(0x1A7938BAC75C50AC),
  UINT64_C(0x2313DA8AC423DE12),UINT64_C(0x233CD62028F70CF4),UINT64_C(0x282F5C0D460BBC30),UINT64_C(0x2E65849CAFEB448E),
  UINT64_C(0x3744C7C262393C45),UINT64_C(0x39D0CAE0EA454156),UINT64_C(0x3A7AC28D30041AEF),UINT64_C(0x421BDAF9CD8FDAF4),
  UINT64_C(0x47DB9A69E8993A77),UINT64_C(0x4D5B5AA59E276C40),UINT64_C(0x528FA5698363999B),UINT64_C(0x5691E266BC9ECFB8),
  UINT64_C(0x5D90556354460547),UINT64_C(0x5E3C50FDEF59B57D),UINT64_C(0x74136DA3A438278F),UINT64_C(0x759E12B03EB431FF),
  UINT64_C(0x7BBDA7B8A71B345A),UINT64_C(0x7E79D6A629F9D149),UINT64_C(0x7F52039702B82ED3),UINT64_C(0x82A78B53E8824D44),
  UINT64_C(0x83E4145AF95548A5),UINT64_C(0x85C8A337324E6A11),UINT64_C(0x88337D7CA2094B59),UINT64_C(0x8A9114FBA0FA4BED),
  UINT64_C(0x8B2624BB5A9E20A9),UINT64_C(0x8B4498220C49E3DE),UINT64_C(0x8CE41ECE657EB53F),UINT64_C(0x931A020E80BA79C7),
  UINT64_C(0x9CC0F749FD019653),UINT64_C(0x9DE7E3278FEFD966),UINT64_C(0xA48E35E83DA5C2F9),UINT64_C(0xA501C9A6269D4DA4),
  UINT64_C(0xAB413BC6396C3AF0),UINT64_C(0xACE1BCC511E93AF3),UINT64_C(0xB03CB938DEB587F6),UINT64_C(0xB1286EAAF74F1981),
  UINT64_C(0xB4522C9930D38040),UINT64_C(0xB7CCA464B170957C),UINT64_C(0xBC0DB2CE6B8094E9),UINT64_C(0xBF2C6034AA7D4290),
  UINT64_C(0xC1226EBBA0150EF0),UINT64_C(0xC6C097BA228C7FAC),UINT64_C(0xCA9501E61901DDDB),UINT64_C(0xCD56FA20792B3C2B),
  UINT64_C(0xD8417790D2AD57B9),UINT64_C(0xDA74EA2B4A48B96A),UINT64_C(0xEA9BFBB6741C89BF),UINT64_C(0xECCB0730536471CB),
  UINT64_C(0xED3D0EC6BCCFE3CE),UINT64_C(0xED56584B097CB63C),UINT64_C(0xED8C00A8593DB993),UINT64_C(0xF4F65ECF56EE5D8B),
  UINT64_C(0xFBEB14115E6F2E6F),
 };
 uint64_t value=UINT64_C(14695981039346656037);for(unsigned i=0;i<0x2f0;i++){value^=r[i];value*=UINT64_C(1099511628211);}
 for(unsigned i=0;i<sizeof(hashes)/sizeof(*hashes);i++)if(value==hashes[i])return 1;
 return 0;
}
/* EV09's six authored EL10 radial records share the original304DB0
 * constructor and3041B8 Move. A registered EST pointer owns the cut number;
 * the row fingerprint keeps unrelated acceleration/axis domains excluded. */
static int ev4c_original_class2_record(const uint8_t *r)
{
  if (!r || r[0x128] != 2 || r[0x136] || r[0x137])
    return 0;
  const uint32_t id = w(r + 0x2a0);
  if (id != 0x06410000u && id != 0x06460000u && id != 0x064a0000u)
    return 0;
  static const uint64_t hashes[] = {UINT64_C(0x0c7a8bd52b40b9c1), UINT64_C(0xa19ec2b554234b15),
                                    UINT64_C(0xa28169d34e173f96)};
  uint64_t value = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    value = (value ^ r[i]) * UINT64_C(1099511628211);
  for (unsigned i = 0; i < sizeof(hashes) / sizeof(*hashes); i++)
    if (value == hashes[i])
      return 1;
  return 0;
}
/* EV5A cut3 EM02/03/16 and cut8 EM17 use the same native304DB0
 * attached class2 emitter. All four immutable original EST rows are
 * certified; cut/row membership and the live event model remain separate. */
static unsigned ev5a_attached_class2_record(const uint8_t *r)
{
  if (!r || r[0x128] != 2 || r[0x136] || r[0x137])
    return 0;
  static const uint64_t hashes[] = {UINT64_C(0xa94894059b2cc96d), UINT64_C(0x43ca9c4a9fd2947b),
                                    UINT64_C(0x1319e44b5f5b97bb), UINT64_C(0xd297f5f83ff1d909)};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ r[i]) * UINT64_C(1099511628211);
  for (unsigned i = 0; i < sizeof(hashes) / sizeof(*hashes); i++)
    if (hash == hashes[i])
      return i + 1;
  return 0;
}
/* EV40 cut7 row0 is the actual EL00/0600 part0 radial emitter.
 * Its twelve directions,35/36 timing,zero radius/acceleration and1.0
 * multiplier remain the original3041B8 configuration, not a world ring. */
static int ev40_el00_class2_record(const uint8_t *r)
{
  if (!r || r[0x128] != 2 || r[0x133] != 0x1a || r[0xbe] || r[0xbf] || r[0x136] || r[0x137] ||
      w(r + 0x2a0) != 0x06000000u)
    return 0;
  uint32_t hash = 2166136261u;
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ r[i]) * 16777619u;
  return hash == 0x6d055554u;
}
static int event_attached_class2_record(const uint8_t*r)
{
 if(ev40_el00_class2_record(r)||ev4c_original_class2_record(r)||ev5a_attached_class2_record(r))return 1;
 if(!r||r[0x128]!=2||r[0x136]||r[0x137]||(w(r+0x2a0)!=0x06100000u&&w(r+0x2a0)!=0x06160000u&&w(r+0x2a0)!=0x02640000u))return 0;
 static const uint64_t hashes[]={UINT64_C(0xe8024b928f6c4987),UINT64_C(0x39D0CAE0EA454156),UINT64_C(0xD8417790D2AD57B9),UINT64_C(0x7BBDA7B8A71B345A),UINT64_C(0x6e7f308228471fe6),UINT64_C(0x252B6A8A3A99B148),UINT64_C(0x9DE7E3278FEFD966),UINT64_C(0x8B2624BB5A9E20A9)};
 uint64_t value=UINT64_C(14695981039346656037);for(unsigned i=0;i<0x2f0;i++){value^=r[i];value*=UINT64_C(1099511628211);}
 for(unsigned i=0;i<sizeof(hashes)/sizeof(*hashes);i++)if(value==hashes[i])return 1;
 return 0;
}
static int event_attached_class2_member(const gh_game_effects*e,unsigned index,gh_effect_view row)
{
 static const struct{unsigned cut,count,row;} cases[]={{6,5,2},{6,5,3},{13,8,2},{13,8,7},{18,6,3},{18,6,4},{16,11,8},{18,23,3}};
 if(!e||!e->event_registered_41c||row.size!=0x2f0||!event_attached_class2_record(row.bytes))return 0;
 gh_effect_view group;if(lookup_est(e,6,index,&group)||!group.bytes||group.size<16)return 0;
 if(ev40_el00_class2_record(row.bytes))return index==7&&w(group.bytes+4)==3&&
   group.size==16+3*0x2f0&&row.bytes==group.bytes+16&&event_owns_row(e,0x70006u,row);
 if(ev4c_original_class2_record(row.bytes)&&event_owns_row(e,(index<<16)|6u,row))return 1;
 const unsigned ev5a = ev5a_attached_class2_record(row.bytes);
 if (ev5a) {
   const unsigned cut = ev5a <= 3 ? 3 : 8, count = ev5a <= 3 ? 5 : 6, ordinal = ev5a <= 3 ? ev5a + 1 : 0;
   return index == cut && w(group.bytes + 4) == count && group.size >= 16 + count * 0x2f0 &&
          row.bytes == group.bytes + 16 + ordinal * 0x2f0 && event_owns_row(e, (index << 16) | 6u, row);
 }
 for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);i++)if(index==cases[i].cut&&w(group.bytes+4)==cases[i].count&&
   group.size>=16+cases[i].count*0x2f0&&row.bytes==group.bytes+16+cases[i].row*0x2f0)return 1;
 return 0;
}
/* Shared ROOM1 radial capabilities: complete original room EST, not
 * event-bank indices. Return ordinal+1 for R400,100h for free R506. */
static unsigned room_400_506_radial_member(const gh_game_effects *e, gh_effect_view row)
{
  gh_effect_view est;
  if (!e || !row.bytes || row.size != 0x2f0 || lookup_est(e, 1, 1, &est) || !est.bytes)
    return 0;
  const unsigned count = w(est.bytes + 4);
  if ((count != 17 && count != 1) || est.size != 16 + count * 0x2f0)
    return 0;
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < est.size; i++)
    hash = (hash ^ est.bytes[i]) * 16777619u;
  if (count == 1)
    return hash == 0x1683e8c6u && row.bytes == est.bytes + 16 ? 0x100u : 0;
  if (hash != 0x1d1bf48eu)
    return 0;
  static const unsigned rows[] = {9, 11, 12, 14, 15, 16};
  for (unsigned i = 0; i < 6; i++)
    if (row.bytes == est.bytes + 16 + rows[i] * 0x2f0)
      return rows[i] + 1;
  return 0;
}
static int event_class2_model(const gh_actor_model*m,const gh_title_player_view*actor)
{
  if (!m || !actor || !m->pools || m->native_identity != m || !m->ready || !m->parts_ready ||
      m->root.bytes != actor->bytes || actor->original_vtable214 != 0x44b528u ||
      actor->size != GH_EVENT_ACTOR_BYTES || !actor->bytes || w(actor->bytes + 0x214) != 0x44b528u ||
      ((h(actor->bytes + 0x2fe) != 0x600 || !m->work || m->work->room != 0x400) &&
       h(actor->bytes + 0x2fe) != 0x610 && h(actor->bytes + 0x2fe) != 0x616 &&
       h(actor->bytes + 0x2fe) != 0x264 && h(actor->bytes + 0x2fe) != 0x641 &&
       h(actor->bytes + 0x2fe) != 0x646 && h(actor->bytes + 0x2fe) != 0x64a && h(actor->bytes + 0x2fe) != 0x670 &&
       h(actor->bytes + 0x2fe) != 0x202 && h(actor->bytes + 0x2fe) != 0x203 &&
       h(actor->bytes + 0x2fe) != 0x216 && h(actor->bytes + 0x2fe) != 0x217))
    return 0;
  const uint16_t kind = h(actor->bytes + 0x2fe);
  for (size_t i = 0; i < m->pools->object_slots; i++) {
    const gh_room_object_binding *slot = m->pools->objects + i;
    if (slot->kind != GH_ROOM_OBJECT_EVENT_ACTOR || !slot->object || !slot->owner)
      continue;
    const gh_event_actor_factory *owner = slot->owner;
    if (slot->object != &owner->object || &owner->model != m || owner->object.view.bytes != actor->bytes ||
        owner->handle != slot->handle)
      continue;
    /* ExtraInitialize changes the actor's logical kind to source EM02/03/
     *16/17, while its factory and acquired file remain the original pack.
     * Authenticate the actual SetPackIndex/MD occurrence, not kind equality. */
    if (owner->kind != kind) {
      unsigned occurrence = 0;
      if ((kind != 0x202 && kind != 0x203 && kind != 0x216 && kind != 0x217) || actor->bytes[0x4d0] != 1 ||
          owner->stage != 5 || owner->init_stage != 4 ||
          gh_enemy_model_occurrence_002ddea0(owner->kind, kind, &occurrence) ||
          w(actor->bytes + 0x4d4) != occurrence || owner->geometry.bytes != m->script.bytes ||
          owner->geometry.size != m->script.size)
        continue;
    }
    return owner->resource.kind == owner->kind && owner->resource.bytes &&
           owner->resource.file_extent_known &&
           !gh_game_objects_validate_source(owner->resource.source.owner, &owner->resource.source,
                                            owner->resource.bytes, owner->resource.file_extent);
  }return 0;
}
static int room_400_506_radial_create(const gh_effect_create_call *c, const gh_effect_create_bindings *b,
                                      const uint8_t *r)
{
  if (!b->work || c->request.bank != 1 || c->request.index != 1 || c->request.selector != -1)
    return 0;
  const unsigned member = room_400_506_radial_member(c->owner, (gh_effect_view){r, 0x2f0});
  const gh_actor_model *m = c->configuration_2fa158 ? c->event_row_model : b->model;
  const gh_title_player_view *a = c->configuration_2fa158 ? c->event_row_actor : c->request.actor;
  if (member == 0x100)
    return b->work->room == 0x506 && !a && !m && !c->configuration_nested_group;
  if (b->work->room != 0x400 || !member || !m || m->work != b->work || !a)
    return 0;
  if (member == 10 || member == 13)
    return c->configuration_nested_group == (member == 10 ? 1u : 2u) && c->request.mode == -1 &&
           m->native_identity == m && m->ready && m->parts_ready && m->root.bytes == a->bytes &&
           gh_esp14_nested_sprite_is_bound((gh_effect_view){r, 0x2f0}, a, a);
  return !c->configuration_nested_group && event_class2_model(m, a) && h(a->bytes + 0x2fe) == 0x670 &&
         gh_effect_event_part_is_bound((gh_effect_view){r, 0x2f0}, a, NULL);
}
/* The resolver result must belong to the source type encoded in2A0.
 * A registered model alone does not certify that relation. ExtraInitialize
 * may expose an EM logical kind while retaining its original EL factory;
 * both identities are authenticated by event_class2_model above. */
static int event_attached_class2_source_model(const gh_actor_model *m, const gh_title_player_view *a,
                                              const uint8_t *r)
{
  if (!r || !event_class2_model(m, a))
    return 0;
  const unsigned source = w(r + 0x2a0) >> 16;
  if (source == h(a->bytes + 0x2fe))
    return 1;
  for (size_t i = 0; i < m->pools->object_slots; i++) {
    const gh_room_object_binding *b = m->pools->objects + i;
    if (b->kind != GH_ROOM_OBJECT_EVENT_ACTOR || !b->owner || !b->object)
      continue;
    const gh_event_actor_factory *f = b->owner;
    if (b->object == &f->object && &f->model == m && f->handle == b->handle && f->kind == source &&
        f->object.view.bytes == a->bytes)
      return 1;
  }
  return 0;
}
static int event_attached_class2_create(const gh_effect_create_call*c,const gh_effect_create_bindings*b,const uint8_t*r)
{
 return c->configuration_2fa158&&c->request.bank==6&&!c->request.actor&&c->request.selector==-1&&
   c->request.mode==(int32_t)(0x24ffu+c->request.index)&&c->event_row_model&&
   c->event_row_model->work==b->work&&event_attached_class2_source_model(c->event_row_model,c->event_row_actor,r)&&
   (h(c->event_row_actor->bytes+0x2fe)!=0x600||
    (b->work->room==0x400&&c->request.index==7&&ev40_el00_class2_record(r)))&&
   event_attached_class2_member(c->owner,c->request.index,(gh_effect_view){r,0x2f0});
}

/* EV25's room EST1:1 row5 follows the real EM64 root. Keep the
 * registered immutable row and native manager/model lifetime together. */
static unsigned r602_room1_shape(gh_effect_view row,const gh_title_player_view*a,const gh_title_player_view*sel)
{
 if(!a||!a->bytes||a->size!=GH_EVENT_ACTOR_BYTES||a->original_vtable214!=0x44b528u||
  (sel&&sel!=a)||w(a->bytes+0x214)!=0x44b528u||(w(a->bytes+0x2fc)>>16)!=0x264u||
  !row.bytes||row.size!=0x2f0)return 0;
 const uint8_t*r=row.bytes;
 static const uint32_t heads[]={0x1e3e0010,0x1e300010,0x1e3e8010,0x1e3e8010,0x1ef08010,0x1efe8010,0x1ef08010};
 static const uint32_t flags[]={0xa00000,0x800000,0xc00000,0x800000,0x800000,0x800000,0x800000};
 static const uint32_t tex[]={0xff0001,2,0x601,0xff000801,0xfe0201,0xfe060c,0xfe0801};
 static const uint32_t times[]={0x780000,0x640000,0x640000,0x640000,0x460000,0x640000,0x780000};
 static const uint32_t modes[]={0xff000300,0xff000000,0xff000100,0xff000100,0xff000100,0xff000002,0xff000300};
 static const uint32_t types[]={0x20000001,1,1,1,1,1,0x8000001};
 for(unsigned i=0;i<7;i++)if(w(r)==heads[i]&&w(r+4)==flags[i]&&w(r+0xbc)==tex[i]&&
  w(r+0xc0)==times[i]&&w(r+0x128)==modes[i]&&w(r+0x130)==types[i]&&
  w(r+0x134)==(i==5?0x20au:0u)&&w(r+0x2a0)==(i?0x2640000u:0u))return i+1;
 return 0;
}
static int r602_room1_radial_record(const uint8_t*r)
{
 if(!r||w(r+0x2a0)!=0x2640000u||w(r)!=0x1efe8010u||w(r+0xbc)!=0xfe060cu||w(r+0x128)!=0xff000002u)return 0;
 uint64_t hash=UINT64_C(14695981039346656037);
 for(unsigned i=0;i<0x2f0;i++){hash^=r[i];hash*=UINT64_C(1099511628211);}
 return hash==UINT64_C(0x346e1d0f37949f99);
}
static int r602_room1_radial_member(const gh_game_effects*e,gh_effect_view row)
{
 gh_effect_view group;
 return e&&row.bytes&&row.size==0x2f0&&r602_room1_radial_record(row.bytes)&&
  !lookup_est(e,1,1,&group)&&group.bytes&&group.size>=16+7*0x2f0&&
  w(group.bytes+4)==7&&row.bytes==group.bytes+16+5*0x2f0;
}
static int r602_room1_radial_model(const gh_actor_model*m,const gh_title_player_view*a)
{
 if(!m||!a||!a->bytes||a->size!=GH_EVENT_ACTOR_BYTES||!m->work||m->work->room!=0x602||
  !m->pools||m->native_identity!=m||!m->ready||!m->parts_ready||
  m->root.bytes!=a->bytes||a->original_vtable214!=0x44b528u||
  w(a->bytes+0x214)!=0x44b528u||(w(a->bytes+0x2fc)>>16)!=0x264u)return 0;
 for(size_t i=0;i<m->pools->object_slots;i++){
  const gh_room_object_binding*slot=m->pools->objects+i;
  if(slot->kind!=GH_ROOM_OBJECT_EVENT_ACTOR||!slot->object||!slot->owner)continue;
  const gh_event_actor_factory*owner=slot->owner;
  if(slot->object!=&owner->object||&owner->model!=m||owner->object.view.bytes!=a->bytes||
   owner->handle!=slot->handle||owner->kind!=0x264||owner->stage!=5)continue;
  return owner->resource.kind==0x264&&owner->resource.bytes&&owner->resource.file_extent_known&&
   owner->geometry.bytes==m->script.bytes&&owner->geometry.size==m->script.size&&
   !gh_game_objects_validate_source(owner->resource.source.owner,&owner->resource.source,
     owner->resource.bytes,owner->resource.file_extent);
 }return 0;
}
static int r602_room1_radial_create(const gh_effect_create_call*c,const gh_effect_create_bindings*b,const uint8_t*r)
{
 const gh_actor_model*m=c->configuration_2fa158?c->event_row_model:b->model;
 const gh_title_player_view*a=c->configuration_2fa158?c->event_row_actor:c->request.actor;
 return c->request.bank==1&&c->request.index==1&&c->request.mode==1&&c->row==5&&c->count==7&&
  c->request.selector==-1&&m&&m->work==b->work&&r602_room1_radial_model(m,a)&&
  r602_room1_radial_member(c->owner,(gh_effect_view){r,0x2f0});
}
static int ev32_member(const gh_game_effects*,uint32_t,gh_effect_view,unsigned);
/* EV6B EST2/4 contain the same free ESP14 radial source on its
 * original alternate axis. Whole-row fingerprints retain all color,
 * EMD, lifetime, interval, scale and motion controls from the mounted ISO. */
int gh_effect_ev6b_world_ring_bound(const gh_game_effects *e, uint32_t tag, uint32_t mode,
                                    gh_effect_view row)
{
  if (!e || !e->event_registered_41c || (tag != 0x20006u && tag != 0x40006u) ||
      mode != 0x24ffu + (tag >> 16) || !row.bytes || row.size != 0x2f0)
    return 0;
  gh_effect_view est;
  if (lookup_est(e, 6, tag >> 16, &est) || !est.bytes || est.size != 16 + 7 * 0x2f0 ||
      w(est.bytes + 4) != 7 || row.bytes != est.bytes + 16 + 2 * 0x2f0)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * UINT64_C(1099511628211);
  return hash == (tag == 0x20006u ? UINT64_C(0x27b604ac8c3c65a2) : UINT64_C(0x48b970d799da895c));
}
/* EV4A repeats the three original world sprite/radius pairs in
 * EST1/3/5/6. Whole EST fingerprints include every authored parameter;
 * the attached prefix of EST3 is deliberately outside this capability. */
int gh_effect_ev4a_world_row_bound(const gh_game_effects *e, uint32_t tag, uint32_t mode,
                                   gh_effect_view row)
{
  if (!e || !e->event_registered_41c || (tag & 65535u) != 6 || mode != 0x24ffu + (tag >> 16) ||
      !row.bytes || row.size != 0x2f0 || !event_owns_row(e, tag, row))
    return 0;
  const unsigned index = tag >> 16;
  static const struct {
    unsigned index, count, first;
    uint64_t hash;
  } groups[] = {{1, 6, 0, UINT64_C(0xbff73add2165ec0f)},
                {3, 10, 4, UINT64_C(0x236fc4ce1897f51f)},
                {5, 6, 0, UINT64_C(0x1b250911eb6cfab9)},
                {6, 7, 0, UINT64_C(0xffcc5cc7cce15333)}};
  for (unsigned i = 0; i < sizeof(groups) / sizeof(*groups); i++)
    if (index == groups[i].index) {
      gh_effect_view est;
      if (lookup_est(e, 6, index, &est) || !est.bytes || est.size != 16 + groups[i].count * 0x2f0 ||
          w(est.bytes + 4) != groups[i].count)
        return 0;
      unsigned ordinal = groups[i].first;
      while (ordinal < groups[i].count && row.bytes != est.bytes + 16 + ordinal * 0x2f0)
        ++ordinal;
      if (ordinal == groups[i].count || row.bytes[0xbe] != 0xff || w(row.bytes + 0x2a0))
        return 0;
      uint64_t hash = UINT64_C(0xcbf29ce484222325);
      for (size_t n = 0; n < est.size; n++)
        hash = (hash ^ est.bytes[n]) * UINT64_C(0x100000001b3);
      return hash == groups[i].hash;
    }
  return 0;
}

static int event_class2(const gh_effect_create_call *c,const gh_effect_create_bindings *b,
 const uint8_t *r)
{
  if (b->work && b->work->room == 0x403 && c->configuration_2fa158 && c->request.bank == 6 &&
      !c->request.actor && c->request.selector == -1 && !c->event_row_actor && !c->event_row_model &&
      r[0x128] == 2 &&
      gh_effect_ev4a_world_row_bound(c->owner, (c->request.index << 16) | 6u, (uint32_t)c->request.mode,
                                     (gh_effect_view){r, 0x2f0}))
    return 1;
  if (room_400_506_radial_create(c, b, r) || r602_room1_radial_create(c, b, r) ||
      event_attached_class2_create(c, b, r))
    return 1;
  if (b->work && b->work->room == 0x605 && c->configuration_2fa158 && c->request.bank == 6 &&
      !c->request.actor && c->request.selector == -1 && !c->event_row_actor && !c->event_row_model &&
      c->count == 7 && c->row == 2 &&
      gh_effect_ev6b_world_ring_bound(c->owner, (c->request.index << 16) | 6u, (uint32_t)c->request.mode,
                                      (gh_effect_view){r, 0x2f0}))
    return 1;
  if (r[0x128] != 2 || !c->configuration_2fa158 || c->request.bank != 6 || c->event_row_actor ||
      c->event_row_model || w(r + 4) != 0x00800000u || r[0xbe] != 0xff || r[0x133] || r[0x137] ||
      r[0x27c] || w(r + 0x2a0) || w(r + 0x24c) || w(r + 0x250) || w(r + 0x254) || w(r + 0x258))
    return 0;
  if (b->work->room == 0x806 && c->request.mode == (int32_t)(0x24ffu + c->request.index) &&
      ev32_member(c->owner, (c->request.index << 16) | 6u, (gh_effect_view){r, 0x2f0}, 0))
    return 1;
  /* Final event E/F share the same parentless radius-.5 radial emitter.
  * The existing3041B8 body consumes its real speed and30-child lifetime. */
  if (b->work->room == 0x801 && (c->request.index == 14 || c->request.index == 15) &&
      c->count == (c->request.index == 14 ? 47u : 5u) && c->row == 3 &&
      c->request.mode == (int32_t)(0x24ffu + c->request.index) && w(r) == 0x1e300010u &&
      w(r + 0xbc) == 0xff000fu && w(r + 0xc0) == 0x10000u && w(r + 0x128) == 0xff000102u &&
      w(r + 0x130) == 1u && w(r + 0x134) == 30u && w(r + 0x248) == 0x3f000000u &&
      event_owns_row(c->owner, (c->request.index << 16) | 6u, (gh_effect_view){r, 0x2f0}))
    return 1;
  if (b->work->room == 0x102)
    return c->request.index == 11 && c->count == 1 && w(r) == 0x1e3e0010u && w(r + 0xbc) == 0x00ff000cu &&
           w(r + 0xc0) == 0x00350034u;
  /* EV1A repeats the same parentless radial ESP00 across several cuts. */
  return b->work->room == 0x103 && w(r) == 0x1e300010u && r[0xbc] >= 9 && r[0xbc] <= 16 && r[0xbd] == 1 &&
         w(r + 0xc0) == 0x00010000u;
}

/* 25F690 supplies the dying registered owner, not a cutscene node. The
 * 304DB0 override applies to row zero only. 304BB8's drag complement is
 * exactly one on this record. All subsequent rows use the base allocator. */
static int transform_burst_source(const gh_effect_create_call *c,const gh_effect_create_bindings *b)
{
 const gh_effect_create_request *q=&c->request;
 if(q->bank!=0x58||(q->index!=0x3d&&q->index!=0x3e)||q->mode||q->selector!=-1||
    c->count!=(q->index==0x3d?14u:1u)||c->configuration_2fa158||c->configuration_nested_group||
    c->configuration_positioned||c->attachment_selector||!c->est.bytes||
    !transform_recoil_effect_owner(b->model,q->actor,0)||
    !b->model->parts_ready||b->model->work!=b->work||!b->model->part_count)return 0;
 const uint8_t *p=q->actor->bytes;
 return w(p+0x2f4)==0x00010202u&&!(w(p+0x548)>>16)&&
    (w(p+0x16d4)&0x101000u)==0x100000u;
}

static int transform_burst_class2(const uint8_t *r)
{
 return w(r)==0x1ef00010u&&w(r+4)==0x00c00000u&&
    w(r+0xbc)==0xff00000cu&&w(r+0xc0)==0x00010000u&&r[0x128]==2&&
    !r[0x133]&&!r[0x136]&&!r[0x137]&&!r[0x27c]&&!w(r+0x2a0)&&
    !w(r+0x248)&&!w(r+0x24c)&&!w(r+0x250)&&!w(r+0x254)&&!w(r+0x258);
}

static int r500_drinking_effect_row(const gh_game_effects *owner,gh_effect_view row,unsigned *ordinal)
{
 gh_effect_view est;if(!owner||!row.bytes||row.size!=0x2f0||
    gh_effect_est_at_00306030(owner,1,2,&est)||!est.bytes||est.size<16+7*0x2f0||w(est.bytes+4)!=7)return 0;
 unsigned i;for(i=0;i<7;i++)if(row.bytes==est.bytes+16+i*0x2f0)break;if(i==7)return 0;
 static const uint8_t parts[]={10,15,4,4,10,15,4},items[]={2,3,1,12,1,2,3};
 const uint8_t *r=row.bytes;const uint32_t timing=i==4?0xffff0003u:i==5?0x00780002u:0xffff0000u;
 if(w(r)!=(i<4?0x1efe8010u:0x1e308010u)||w(r+4)!=0x00c00000u||
    w(r+0xbc)!=((uint32_t)parts[i]<<16|(i<4?1u:0x601u))||w(r+0xc0)!=timing||
    r[0x128]||w(r+0x130)!=0x1a000001u||w(r+0x134)||r[0x136]||
    w(r+0x19c)!=UINT32_MAX||w(r+0x1a0)!=30||w(r+0x2a0)!=0x02a20000u||
    w(r+0x28c)!=(0x01000000u|(uint32_t)items[i]<<16)||w(r+0x290)!=0x01010102u)return 0;
 *ordinal=i;return 1;
}
#include "game_effect_r500_event_rows.inc"
static int r500_drinking_effect_owner_live(const r500_drinking_effect_owner *s)
{
 if(!s||!s->pools||!s->entry||!s->handle||!s->model)return 0;
 void *object=NULL;
 if(gh_room_object_lookup(s->pools,s->handle,GH_ROOM_OBJECT_ENEMY,s->entry,&object)||
    object!=&s->entry->object)return 0; /* Registry before cached actor/model access. */
 const gh_enemy_entry *e=s->entry;const gh_actor_model *m=s->model;const gh_object_view *r=&s->resource;
 return e->heavy_model==m&&e->handle==s->handle&&e->b.pools==s->pools&&m->pools==s->pools&&m->work==e->b.work&&
   gh_enemy2a2_is_r500_entry(&e->request,e->b.work->room)&&m->native_identity==m&&m->bound&&m->ready&&m->parts_ready&&
   m->root.bytes==e->object.view.bytes&&m->root.size==0x1610&&m->root.original_vtable214==0x448ca0&&
   m->script.bytes==s->md.bytes&&m->script.size==s->md.size&&r->kind==0x2a2&&r->bytes&&
   r->file_extent_known&&r->file_extent<=r->size&&r->source.owner&&
   e->resource.bytes==r->bytes&&e->resource.file_extent==r->file_extent&&
   e->resource.source.generation==r->source.generation&&
   !gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent);
}
static int r500_drinking_effect_capture(const gh_effect_create_call *c,const gh_effect_create_bindings *b,
 const uint8_t *row,r500_drinking_effect_owner *out)
{
 unsigned ordinal;const gh_actor_model *m=b->model;
 if(c->request.bank!=1||c->request.index!=2||c->request.mode||c->request.selector!=-1||
    !gh_enemy_entry_model_is_registered_heavy(m)||c->request.actor!=&m->enemy_entry->object.view||
    !gh_enemy2a2_is_r500_entry(&m->enemy_entry->request,b->work->room)||
    !r500_drinking_effect_row(c->owner,(gh_effect_view){row,0x2f0},&ordinal))return 0;
 const gh_enemy_entry *e=m->enemy_entry;gh_bundle_entry md;
 if(gh_enemy_bundle_find(e->resource.bytes,e->resource.file_extent,"MD",0,&md))return 0;
 *out=(r500_drinking_effect_owner){e->b.pools,e,m,e->handle,e->resource,md};
 return r500_drinking_effect_owner_live(out);
}

static gh_effect_status allocate(gh_effect_create_call*c,const gh_effect_create_bindings*b,const uint8_t*r){
 /* Only accept the authored Stage 4 SSD row, child and repeat combinations. */
 const int ambient_class2=r[0x128]==2&&c->configuration_305e88&&!c->request.index&&
   ((b->work->room==0x103&&(c->row==11||c->row==13||c->row==15))||
    (c->row>=2&&c->row<c->count&&!(c->row&1)&&w(r+0xc0)==0x10000u&&
     w(r+0x128)==0xff000102u&&w(r+0x130)==1&&
     ((b->work->room==0x406&&c->count==25&&
       w(r+0xbc)==(c->row>8?0xff0004u:c->row==4?0xff0007u:0xff0008u)&&
       w(r+0x134)==(c->row>8?0xa1eu:0xa3cu))||
      (b->work->room==0x404&&c->count==15&&w(r+0xbc)==(c->row<=10?0xff0108u:0xff0106u)&&
       w(r+0x134)==(c->row<=10?0xa3cu:0u))||
      (w(r+0x134)==0xa1eu&&((((b->work->room==0x402&&c->count==29)||
       (b->work->room==0x407&&c->count==17))&&w(r+0xbc)==0xff0105u)||
       (b->work->room==0x408&&c->count==23&&w(r+0xbc)==(c->row>=8&&c->row<=14?0xff0105u:0xff0108u)))))))&&
   w(r)==0x1e300010u&&w(r+4)==0x00800000u&&r[0xbe]==0xff&&!r[0x133]&&
   w(r+0x24c)==0&&w(r+0x250)==0&&w(r+0x254)==0&&!r[0x27c];
 const int burst=transform_burst_source(c,b);
 /* R506, SSD group 1. Its child is a radius-1.6 emitter, not the
  * zero-radius links of the Stage 4 records above. */
 const int r506_ring=b->work->room==0x506&&c->configuration_305e88&&c->request.index==1&&
    c->count==2&&c->row==1&&w(r)==0x1efe8010u&&w(r+4)==0x00800000u&&
    w(r+0xbc)==0xff030cu&&!w(r+0xc0)&&w(r+0x128)==0xff000102u&&w(r+0x130)==1&&
    !w(r+0x134)&&w(r+0x248)==0x3fcccccdu&&!w(r+0x24c)&&!w(r+0x250)&&!w(r+0x254)&&!r[0x27c];
 const int ambient_radial=c->configuration_305e88&&c->request.bank==3&&!c->request.actor&&
    !c->event_row_actor&&!b->model&&gh_effect_ambient_radial_row_is_bound(c->owner,c->request.index,(gh_effect_view){r,0x2f0});
 const int r806_ring=b->work->room==0x806&&c->request.bank==1&&c->request.index==1&&
   !c->request.actor&&c->request.mode==-1&&c->request.selector==-1&&c->count==40&&c->row==3&&
   gh_effect_r806_row_is_bound(c->owner,(gh_effect_view){r,0x2f0},3);
 const int r700_ring=b->work->room==0x700&&c->request.bank==1&&!c->request.actor&&!b->model&&
     c->request.mode==-1&&c->request.selector==-1&&c->row+1==c->count&&
     gh_effect_r700_tower_ring(c->owner,(gh_effect_view){r,0x2f0},c->request.index);
 const int r702_ring =
     b->work->room == 0x702 && c->request.bank == 1 && !c->request.actor && !b->model &&
     c->request.mode == -1 && c->request.selector == -1 && r[0x128] == 2 &&
     gh_effect_r702_row_is_bound(c->owner, (gh_effect_view){r, 0x2f0}, c->request.index, c->row);
 /* Authenticated ROOM701 EST1:1 row2 is the original class2
  * radius emitter. The whole five-row group was cold-certified before
  * this allocation, including its14 directions and radius acceleration. */
 const int r701_ring = b->work->room == 0x701 && c->configuration_positioned && c->request.bank == 1 &&
                       c->request.index == 1 && c->count == 5 && c->row == 2 && !c->request.actor &&
                       !b->model && c->request.mode == -1 && c->request.selector == -1 && c->est.bytes &&
                       r == c->est.bytes + 16 + 2 * 0x2f0 && w(r) == 0x1e300010u &&
                       w(r + 4) == 0x00800000u && w(r + 0xbc) == 0x00ff000eu &&
                       w(r + 0xc0) == 0x00010000u && w(r + 0x128) == 0xff000102u && w(r + 0x130) == 1 &&
                       w(r + 0x134) == 0x461eu && w(r + 0x240) == 0x3f800000u && !w(r + 0x244) &&
                       w(r + 0x248) == 0x3f333333u && !w(r + 0x24c) && !w(r + 0x250) && !w(r + 0x254) &&
                       !w(r + 0x258) && !w(r + 0x2a0);
 const int r704_ring = r[0x128] == 2 && c->request.bank == 0xbd &&
                       ((c->request.index == 0x18 && c->count == 31 && c->row == 15) ||
                        (c->request.index == 0x19 && c->count == 3 && c->row == 2) ||
                        (c->request.index == 0x1a && c->count == 5 && c->row == 1)) &&
                       r704_fx_request(c, b) &&
                       r704_fx_row(c->owner, c->request.index, (gh_effect_view){r, 0x2f0});
 /* EM4F 64:1 and 64:2 share a class-2 ring attached to part zero. */
 const int entry_ring = c->request.bank == 0x64 && !c->row && c->est.bytes && r == c->est.bytes + 16 &&
                        r[0x128] == 2 && r203_evade_request(c, b) &&
                        r203_evade_row(c->owner, r203_capture_member(c), (gh_effect_view){r, 0x2f0});
 const int curved =
     entry_ring || r700_ring || r701_ring || r704_ring || r702_ring || r806_ring || ambient_class2 || ambient_radial || r506_ring || event_class2(c, b, r) ||
     (burst && c->request.index == 0x3d && !c->row && r == c->est.bytes + 16 && transform_burst_class2(r));
 if(r702_wave_request(c,b)&&!r702_wave_row(c->owner,(gh_effect_view){r,0x2f0}))return fail(c,0x306838,GH_EFFECT_UNSUPPORTED);
 if(r[0x128]&&!curved)
  return fail(c,r[0x128]==1?0x304d70:r[0x128]==2?0x304db0:r[0x128]==3?0x304df0:0x304d48,GH_EFFECT_UNSUPPORTED);
 gh_object_source_witness source={0};
 if(c->request.bank==0xd7&&b->source.owner){
  if(b->source.kind!=0x2ad||!emad_effect_binding(c->owner,(gh_effect_view){r,0x2f0},c->request.actor,c->request.actor)||
     gh_game_objects_validate_source(b->source.owner,&b->source,r,0x2f0))
   return fail(c,0x306030,GH_EFFECT_ARGUMENT);
  source=b->source;
 }
 gh_game_effects*e=c->owner;if(!e->native){e->native=calloc(1,sizeof(*e->native));if(!e->native)return fail(c,0x300458,GH_EFFECT_UNSUPPORTED);e->native->identity=next_effect_owner_identity();if(!e->native->identity){free(e->native);e->native=NULL;return fail(c,0x300458,GH_EFFECT_UNSUPPORTED);}e->native->owner=e;e->native->esp=b->storage.esp;e->native->emitters=b->storage.emitters;}
 if(e->native->serial==UINT32_MAX)return fail(c,0x300458,GH_EFFECT_UNSUPPORTED);
 uint8_t*base=b->storage.emitters;unsigned slot=0;for(;slot<256;slot++)if(!(w(base+0x26000+(slot>>5)*4)&(0x80000000u>>(slot&31))))break;
 if(slot==256){c->original_return=0;c->complete=1;return GH_EFFECT_OK;}if(e->native->slots[slot].associated&&e->native->slots[slot].first_esp_child!=-1)return fail(c,0x300458,GH_EFFECT_UNSUPPORTED);uint32_t mask=0x80000000u>>(slot&31),off=(slot>>5)*4;
 ww(base+0x26000+off,w(base+0x26000+off)|mask);ww(base+0x26020+off,w(base+0x26020+off)&~mask);ww(base+0x26040+off,w(base+0x26040+off)&~mask);
 uint8_t*p=base+(size_t)slot*0x260;memset(p,0,0x260);construct_emitter_00302790(p);
 if(curved)ww(p+0xf0,0x44fc98); /* 304DB0's only override. */
 c->slot=slot;c->serial=++e->native->serial;
 const gh_title_player_view *actor=c->configuration_2fa158?c->event_row_actor:c->request.actor;
 e->native->slots[slot] = (emitter_metadata){
     .source = source,
     .actor = actor,
     .selector = c->attachment_selector ? c->attachment_selector
                                        : (c->request.selector == -1 ? c->request.actor : NULL),
     .record = r,
     .serial = c->serial,
     .associated = 1,
     .r701_wave = (uint8_t)(c->configuration_positioned && b->work && b->work->room == 0x701 &&
                            c->request.bank == 1 && c->request.index == 1),
     .r505_electric = (uint8_t)(b->work && b->work->room == 0x505 && c->request.bank == 1 &&
                                        c->request.index >= 1 && c->request.index <= 3
                                    ? c->request.index
                                    : 0),
     .r501_cannon =
         (uint8_t)(c->configuration_positioned && b->work && c->configuration_scale_explicit &&
                           ((b->work->room == 0x301 && c->request.bank == 1 && c->request.index == 5) ||
                            (b->work->room == 0x501 && !c->request.bank &&
                             (c->request.index == 0x12 || c->request.index == 0x55)))
                       ? c->request.index
                       : 0),
     .first_esp_child = -1,
     .provider_model =
         (r100_slide_owner(c->configuration_model, actor, c->request.index) ||
          gh_effect_registered_em0a_melee_owner(c->configuration_model, actor, c->request.index) ||
          shared_charge_owner(c->configuration_model, actor, c->request.index))
             ? c->configuration_model
             : NULL};
 if (gh_om3b8_init_effect_request(b->model, c)) {
   const gh_om_factory *f = NULL;
   const gh_om_object *o = gh_om3b8_registered_owner(b->model, &f);
   if (!o || !f)
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   e->native->slots[slot].object = (object_effect_owner){f, b->model->pools, b->model, o->handle, NULL, 0};
   e->native->slots[slot].source = o->resource.source;
 }

 if (r506_37a_fx_request(c, b)) {
   const gh_om_object *object = gh_om_r506_37a_model_owner(b->model);
   const gh_om_factory *factory = object ? object->r506_factory : NULL;
   if (!object || !factory || !object->r506_parent ||
       !r506_37a_row_source(&object->r506_parent->resource.source, c->request.index,
                            (gh_effect_view){r, 0x2f0}))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   emitter_metadata *issued = e->native->slots + slot;
   issued->object = (object_effect_owner){factory, b->model->pools, b->model, object->handle, NULL, 0};
   issued->source = object->r506_parent->resource.source;
   issued->provider_model = b->model;
 }
 if (entrance_effect_request(b->model, &c->request)) {
   const gh_enemy_entry *entry = b->model->enemy_entry;
   e->native->slots[slot].mixed803 =
       (mixed803_effect_owner){entry, b->model, entry->resource, c->est, entry->handle,c->request.bank|((uint32_t)c->request.index<<16)};
 }

 /* PL00's escape uses both actor-root (-2) and world (-1) rows.
  * Keep their player owner without inventing a model part. */
 if (c->request.bank == 0xbd && c->request.index == 0x2a && (int8_t)r[0xbe] < 0 &&
     paired_hold_request(c, b) && paired_hold_registered_row(e, (gh_effect_view){r, 0x2f0}, 0x2a))
   e->native->slots[slot].provider_model = b->model;
 if (r702_wave_request(c, b)) {
   emitter_metadata *issued = e->native->slots + slot;
   const gh_enemy_entry *entry = b->model->enemy_entry;
   issued->r203_owner = (burst_owner){entry->b.pools, entry, entry->handle};
   issued->source = entry->resource.source;
   issued->provider_model = b->model;
 }
 if (r704_fx_request(c, b) || r704_nested_request(c, b)) {
   emitter_metadata *m = e->native->slots + slot;
   const gh_enemy_entry *entry = c->configuration_model->enemy_entry;
   m->r203_owner = (burst_owner){entry->b.pools, entry, entry->handle};
   m->source = entry->resource.source;
   m->provider_model = b->model;
 }
 if(r406_attack_request(c,b)||em56_counter70_request(c,b)){
  emitter_metadata*m=e->native->slots+slot;const gh_enemy_entry*entry=b->model->enemy_entry;
  m->r203_owner=(burst_owner){entry->b.pools,entry,entry->handle};m->source=entry->resource.source;m->provider_model=b->model;
 }
 if(late_part_request(c,b)||em60_native_sequence_request(c,b)){
  emitter_metadata*m=e->native->slots+slot;m->provider_model=b->model;
  m->source=b->model->enemy_entry->resource.source;
  m->r203_owner=(burst_owner){b->model->enemy_entry->b.pools,b->model->enemy_entry,b->model->enemy_entry->handle};
 }
 if (c->configuration_2fa158 && c->request.bank == 6 &&
     c->request.mode == 0x24ff + (int32_t)c->request.index && actor && !e->native->slots[slot].selector &&
     gh_effect_event_part_is_bound((gh_effect_view){r, 0x2f0}, actor, NULL) &&
     event_ev03_release_member(e, ((uint32_t)c->request.index << 16) | 6u, (gh_effect_view){r, 0x2f0}))
   e->native->slots[slot].particle_event = 3;
 if (c->configuration_2fa158 && c->request.bank == 6 && e->event_registered_41c && e->event_data.bytes &&
     e->event_data.size == 0x3760u && c->request.mode == 0x24ff + (int32_t)c->request.index && actor &&
     !e->native->slots[slot].selector &&
     ev20_original_part_row((gh_effect_view){r, 0x2f0}, actor) == c->request.index && c->request.index &&
     event_owns_row(e, ((uint32_t)c->request.index << 16) | 6u, (gh_effect_view){r, 0x2f0}))
   e->native->slots[slot].particle_event = 0x20;
 if (c->configuration_2fa158 && c->request.bank == 6 && e->event_registered_41c && e->event_data.bytes &&
     e->event_data.size == 0xb5a0 && c->request.mode == 0x24ff + (int32_t)c->request.index && actor &&
     actor->original_vtable214 == 0x44b528u && actor->bytes && actor->size >= 0x300 &&
     (w(actor->bytes + 0x2fc) >> 16) == 0x610 && !e->native->slots[slot].selector &&
     event_owns_row(e, ((uint32_t)c->request.index << 16) | 6u, (gh_effect_view){r, 0x2f0}) &&
     ev19_el10_part_row((gh_effect_view){r, 0x2f0}) == c->request.index)
   e->native->slots[slot].particle_event = 0x19;
 if (c->configuration_2fa158 && c->request.bank == 6 && e->event_registered_41c && e->event_data.bytes &&
     e->event_data.size == 0xf0a0 && c->request.mode == 0x24ff + (int32_t)c->request.index && actor &&
     !e->native->slots[slot].selector &&
     event_owns_row(e, ((uint32_t)c->request.index << 16) | 6u, (gh_effect_view){r, 0x2f0}) &&
     ev37_stopped_row(((uint32_t)c->request.index << 16) | 6u, (gh_effect_view){r, 0x2f0}, actor))
   e->native->slots[slot].particle_event = 0x37;
 if(c->configuration_2fa158&&c->request.bank==6&&c->request.index==9&&c->request.mode==0x2508&&
    e->event_registered_41c&&actor&&!e->native->slots[slot].selector&&
    ev26_el15_release_row(r)&&event_owns_row(e,0x90006u,(gh_effect_view){r,0x2f0}))
  e->native->slots[slot].particle_event=0x26;
 if(c->configuration_2fa158&&c->request.bank==6&&c->request.index==10&&c->request.mode==0x2509&&
    e->event_registered_41c&&actor&&!e->native->slots[slot].selector&&
    ev22_final_el10_row((gh_effect_view){r,0x2f0})&&event_owns_row(e,0xa0006u,(gh_effect_view){r,0x2f0}))
  e->native->slots[slot].particle_event=0x22;
 /* Capture EV2D's actual second event-bank slot while its EST is
  * mounted. Its ESP1A children can outlive the original emitter slot. */
 if (c->configuration_2fa158 && c->request.bank == 6 && c->request.index == 2 &&
     c->request.mode == 0x2501 && e->event_registered_41c && actor && !e->native->slots[slot].selector &&
     w(r + 0x2a0) == 0x02a20000u &&
     gh_effect_event_part_is_bound((gh_effect_view){r, 0x2f0}, actor, NULL) &&
     event_owns_row(e, 0x20006u, (gh_effect_view){r, 0x2f0}))
   e->native->slots[slot].particle_event = 0x2d;
 /* The final EV4C cut owns attached particles through EventEffect::Quit.
  * Record their provenance while bank 6 is still installed. */
 if (c->configuration_2fa158 && c->request.bank == 6 && c->request.index == 10 &&
     c->request.mode == 0x2509 && e->event_registered_41c && actor && !e->native->slots[slot].selector &&
     (w(r + 0x2a0) == 0x064a0000u || w(r + 0x2a0) == 0x06460000u || w(r + 0x2a0) == 0x06410000u ||
      w(r + 0x2a0) == 0x06250000u) &&
     gh_effect_event_part_is_bound((gh_effect_view){r, 0x2f0}, actor, NULL) &&
     event_owns_row(e, 0xa0006u, (gh_effect_view){r, 0x2f0})) {
   gh_effect_view est;
   if (!lookup_est(e, 6, 10, &est) && est.bytes && est.size >= 16 + 57 * 0x2f0 && w(est.bytes + 4) == 57)
     e->native->slots[slot].particle_event = 0x4c;
 }
 if(c->configuration_2fa158&&c->request.bank==6&&c->request.index==18&&c->request.mode==0x2511&&
    e->event_registered_41c&&actor&&!e->native->slots[slot].selector&&
    (w(r+0x2a0)==0x02630000u||w(r+0x2a0)==0x02640000u)&&
    (r[0x133]==0||r[0x133]==0x1a)&&gh_effect_event_part_is_bound((gh_effect_view){r,0x2f0},actor,NULL)&&
    event_owns_row(e,0x120006u,(gh_effect_view){r,0x2f0}))
  e->native->slots[slot].particle_event=0x25;
 if(c->configuration_2fa158&&c->request.bank==6&&c->request.index==4&&c->request.mode==0x2503&&
    e->event_registered_41c&&actor&&!e->native->slots[slot].selector&&
    w(r+0x2a0)==0x6250000u&&(r[0x133]==0||r[0x133]==0x1f)&&
    gh_effect_event_part_is_bound((gh_effect_view){r,0x2f0},actor,NULL)&&
    event_owns_row(e,0x40006u,(gh_effect_view){r,0x2f0}))
  e->native->slots[slot].particle_event=0x8a;
 if (c->configuration_2fa158 && c->request.bank == 6 &&
     (uint32_t)c->request.mode == 0x24ffu + c->request.index && b->work->room == 0x603 && actor &&
     !e->native->slots[slot].selector &&
     ev6c_release_est(e, c->request.index, (gh_effect_view){r, 0x2f0}, actor))
   e->native->slots[slot].particle_event = 0x6c;
 if (c->configuration_2fa158 && c->request.bank == 6 && b->work->room == 0x301 && actor &&
     (uint32_t)c->request.mode == 0x24ffu + c->request.index && !e->native->slots[slot].selector &&
     deck_event_part((gh_effect_view){r, 0x2f0}, actor) &&
     event_owns_row(e, (c->request.index << 16) | 6u, (gh_effect_view){r, 0x2f0})) {
   gh_effect_view clip;
   if (!lookup_est(e, 6, c->request.index, &clip) && clip.bytes && clip.size >= 16 &&
       clip.size == 16 + (size_t)w(clip.bytes + 4) * 0x2f0) {
     uint32_t hash = 2166136261u;
     for (size_t i = 0; i < clip.size; i++)
       hash = (hash ^ clip.bytes[i]) * 16777619u;
     static const struct {
       unsigned cut, hash, event;
     } cues[] = {
         {1, 0x2d906d47u, 0x3b},  {5, 0x09f37855u, 0x3b},  {6, 0x73df77c9u, 0x3b},  {7, 0xeec0ce99u, 0x3b},
         {8, 0x40d77123u, 0x3b},  {9, 0x07089d51u, 0x3b},  {10, 0xfdf46bd3u, 0x3b}, {11, 0x7adf3d65u, 0x3b},
         {12, 0x16720a48u, 0x3b}, {13, 0x34580b25u, 0x3b}, {14, 0xa96df9bcu, 0x3b}, {1, 0xc2bfbcf7u, 0x3c},
         {2, 0x01ff7a6du, 0x3c},  {5, 0xf2a6a662u, 0x3c},  {6, 0xbc4f5a69u, 0x3c},  {7, 0x5d08c184u, 0x3c},
     };
     for (unsigned i = 0; i < sizeof(cues) / sizeof(*cues); i++)
       if (cues[i].cut == c->request.index && cues[i].hash == hash)
         e->native->slots[slot].particle_event = cues[i].event;
   }
 }
 /* Start can interrupt EV34 in its first group. Its live EL00
  * attachments and boss effects retire in the same two-stage sweep. */
 if(c->configuration_2fa158&&c->request.bank==6&&c->request.index==1&&c->request.mode==0x2500&&
    e->event_registered_41c&&actor&&!e->native->slots[slot].selector&&
    (w(r+0x2a0)==0x06000000u||w(r+0x2a0)==0x026a0000u||w(r+0x2a0)==0x026b0000u)&&
    (r[0x133]==0||r[0x133]==0x1f||r[0x133]==3||r[0x133]==7)&&
    event_owns_row(e,0x10006u,(gh_effect_view){r,0x2f0})){
  gh_effect_view est;
  if(!lookup_est(e,6,1,&est)&&est.bytes&&est.size>=16+28*0x2f0&&w(est.bytes+4)==28)
   e->native->slots[slot].particle_event=0x34;
 }
 /* EL00 emitters from EV32 cut 17 outlive bank 6. Record their origin
  * while the bank is registered so their children inherit it. */
 if(c->configuration_2fa158&&c->request.bank==6&&c->request.index==17&&c->request.mode==0x2510&&
    actor&&!e->native->slots[slot].selector&&w(r+0x2a0)==0x06000000u&&
    gh_effect_event_part_is_bound((gh_effect_view){r,0x2f0},actor,NULL)&&
    ev32_member(e,0x110006u,(gh_effect_view){r,0x2f0},0))
  e->native->slots[slot].particle_event=0x32;
 /* The last EV33 group survives EventEffect::Quit until actor teardown.
  * Capture the group's identity while the event bank is registered. */
 if(c->configuration_2fa158&&c->request.bank==6&&c->request.index==18&&c->request.mode==0x2511&&
    e->event_registered_41c&&actor&&!e->native->slots[slot].selector&&
    (w(r+0x2a0)==0x06000000u||w(r+0x2a0)==0x06020000u)&&
    (r[0x133]==0||r[0x133]==0x1f||r[0x133]==3||r[0x133]==7)&&
    event_owns_row(e,0x120006u,(gh_effect_view){r,0x2f0})){
  gh_effect_view est;
  if(!lookup_est(e,6,18,&est)&&est.bytes&&est.size>=16+23*0x2f0&&w(est.bytes+4)==23)
   e->native->slots[slot].particle_event=0x33;
 }
 /* EventEffect::Quit unregisters the event bank before actor teardown.
  * Remember this long-lived emitter at allocation, while the source is live. */
 if(c->configuration_2fa158&&c->request.bank==6&&c->request.index==18&&
    !c->row&&e->event_registered_41c&&actor&&w(r)==0x1ebe0010u&&
    w(r+0xbc)==0x001d0600u&&w(r+0x2a0)==0x06100000u&&
    gh_effect_event_part_is_bound((gh_effect_view){r,0x2f0},actor,NULL))
  e->native->slots[slot].ev09_final=1;
 if((c->request.bank==0xc2&&c->request.index==0xc&&gh_enemy26a_entry_effect_request(b->model,c))||r801_a9_request(c,b)){
  emitter_metadata *born=e->native->slots+slot;const gh_enemy_entry *entry=b->model->enemy_entry;
  born->r203_owner=(burst_owner){entry->b.pools,entry,entry->handle};
  born->source=entry->resource.source;born->provider_model=b->model;born->r801_ab_member=(uint8_t)(c->request.index==0xf||c->request.index==0x20);
 }
 if (c->request.bank == 0x58 && c->request.index == 0x66 && r300_md3_trail_owner(b->model, actor) &&
     gh_r300_md3_attack_effect_record(b->model->motion_owner)) {
   e->native->slots[slot].provider_model = b->model;
   e->native->slots[slot].source = b->model->enemy_entry->resource.source;
 }
 if (c->request.bank == 0x58 && c->request.index == 0x66 && r205_em1a_melee_owner(b->model, actor) &&
     gh_r205_em1a_melee_effect_record(b->model->motion_owner)) {
   e->native->slots[slot].provider_model = b->model;
   e->native->slots[slot].source = b->model->enemy_entry->resource.source;
 }
 if (c->request.bank == 0x58 && r603_short_carrier(b->model, actor) &&
     ((c->request.index == 0x5c && (gh_r603_short_strike_record(b->model, actor)||r301_em70_short_record(b->model,actor))) ||
      (c->request.index == 0x5f && gh_effect_r700_em0f_combo5f_record(b->model, actor)))) {
   e->native->slots[slot].provider_model = b->model;
   e->native->slots[slot].source = b->model->enemy_entry->resource.source;
 }
 if (r603_c8_request(c, b)) {
   if (!r603_c8_row(e, b->model, actor, c->request.index, (gh_effect_view){r, 0x2f0}))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   e->native->slots[slot].provider_model = b->model;
   e->native->slots[slot].source = b->model->enemy_entry->resource.source;
 }
 if (c->configuration_r501_ship) {
   if (!r501_ship_request(c, b) || !r501_ship_row(e, (gh_effect_view){r, 0x2f0}) ||
       !r501_ship_capture(c, &e->native->slots[slot].r501_ship))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
 }
 const unsigned r500_event=r500_event_birth(c,b,r,e->native->slots+slot);
 if(r500_event)e->native->slots[slot].particle_event=(uint8_t)r500_event;
 (void)r500_drinking_effect_capture(c,b,r,&e->native->slots[slot].drinking);
 if(event_attached_class2_create(c,b,r))e->native->slots[slot].provider_model=c->event_row_model;
 if(room_400_506_radial_create(c,b,r))e->native->slots[slot].provider_model=c->configuration_2fa158?c->event_row_model:b->model;
 if(c->configuration_2fa158&&r[0x133]==3&&final_event_nopart_row((gh_effect_view){r,0x2f0}))e->native->slots[slot].provider_model=c->event_row_model;
 if(r602_room1_radial_create(c,b,r))e->native->slots[slot].provider_model=c->configuration_2fa158?c->event_row_model:b->model;
 if(r203_evade_request(c,b)){
  emitter_metadata*m=e->native->slots+slot;const gh_enemy_entry*entry=b->model->enemy_entry;
  m->r203_evade_member = (uint8_t)r203_capture_member(c);
  m->source = entry->resource.source;
  m->r203_owner = (burst_owner){entry->b.pools, entry, entry->handle};
  m->provider_model = b->model;
 }
 if (r703_attack_request(c, b)) {
   emitter_metadata *issued = e->native->slots + slot;
   const gh_enemy_entry *entry = b->model->enemy_entry;
   issued->r703_attack = (uint8_t)c->request.index;
   issued->source = entry->resource.source;
   issued->r203_owner = (burst_owner){entry->b.pools, entry, entry->handle};
   issued->provider_model = b->model;
 }
 if(r302_attack_request(c,b)){
  emitter_metadata *issued=e->native->slots+slot;const gh_enemy_entry *entry=b->model->enemy_entry;
  issued->r302_attack=(uint8_t)c->request.index;issued->source=entry->resource.source;
  issued->r203_owner=(burst_owner){entry->b.pools,entry,entry->handle};issued->provider_model=b->model;
 }
 if(r202_run_request(c,b)||r202_melee_request(c,b)){
  emitter_metadata *issued=e->native->slots+slot;const gh_enemy_entry *entry=b->model->enemy_entry;
  issued->r202_run=(uint8_t)c->request.index;issued->source=entry->resource.source;issued->r203_owner=(burst_owner){entry->b.pools,entry,entry->handle};issued->provider_model=b->model;
 }
 if(r202_hold_request(c,b)){
  emitter_metadata *issued=e->native->slots+slot;issued->r202_hold=1;issued->provider_model=b->model;
  issued->r203_hold_resource=b->model->motion_owner->b.borrowed_resource_entry->resource;
 }
 if(r203_shield_request(c,b)||r203_hold_request(c,b)){
   emitter_metadata *issued = e->native->slots + slot;
   issued->r203_hold =
       r203_shield_request(c, b) ? 2 : (!c->request.bank && c->request.index == 0x3a ? 3 : 1);
   issued->provider_model = b->model;
   issued->r203_hold_resource = b->model->motion_owner->b.borrowed_resource_entry->resource;
 }
 if (c->configuration_death_part_zero == 2 && c->request.bank == 0x58 && c->request.index == 0x2f &&
     r704_knockdown_birth(b->model, actor)) {
   emitter_metadata *issued = e->native->slots + slot;
   const gh_enemy_entry *entry = b->model->enemy_entry;
   issued->r203_owner = (burst_owner){entry->b.pools, entry, entry->handle};
   issued->source = entry->resource.source;
   issued->provider_model = b->model;
 }
 if (c->configuration_death_part_zero == 3 && c->request.bank == 0x58 &&
     (c->request.index == 1 || c->request.index == 2) && c->request.mode == -1 &&
     c->request.selector == -1 && b->model && b->model->motion_owner &&
     gh_r702_19_bound_wall(b->model->motion_owner) && actor == &b->model->enemy_entry->object.view) {
   e->native->slots[slot].arena_md2_recoil = 4;
   e->native->slots[slot].recoil_source = b->model->enemy_entry->resource.source;
 }
 if (c->configuration_death_part_zero == 3 && c->request.bank == 0x58 &&
     (c->request.index == 1 || c->request.index == 2) && c->request.mode == -1 &&
     c->request.selector == -1 && b->model && b->model->motion_owner &&
     gh_r102_wall_bound(b->model->motion_owner) && actor == &b->model->enemy_entry->object.view) {
   e->native->slots[slot].arena_md2_recoil = 5;
   e->native->slots[slot].r102_wall_handle = b->model->enemy_entry->handle;
   e->native->slots[slot].recoil_source = b->model->enemy_entry->resource.source;
 }
 if(c->configuration_death_part_zero==2&&c->request.bank==0x58&&
    (c->request.index==4||c->request.index==8)&&!c->request.mode&&c->request.selector==-1&&
    (r103_md2_exhaustion_recoil_birth(b->model,actor)||r804_recoil_effect_birth(b->model,actor))){
  e->native->slots[slot].arena_md2_recoil=r804_recoil_effect_birth(b->model,actor)?2:1;
  e->native->slots[slot].recoil_source = b->model->enemy_entry->resource.source;
 }
 if (c->configuration_death_part_zero == 1 && c->request.bank == 0x58 && c->request.index == 2 &&
     c->request.mode == -1 && c->request.selector == -1 && b->model &&
     b->model->root.bytes == actor->bytes && b->model->motion_owner &&
     ((actor->bytes[0x2f6] == 3 && (gh_late19_bound_recoil(b->model->motion_owner) ||
                                    gh_r702_19_bound_recoil(b->model->motion_owner))) ||
      gh_r702_19_wall_tail(b->model->motion_owner)||gh_r702_19_bound_wall(b->model->motion_owner)||gh_r702_19_landing_tail(b->model->motion_owner) ||
      r702_body_death_root_birth(b->model,actor) ||
      gh_late19_bound_landing_tail(b->model->motion_owner) ||
      gh_late19_bound_wall_tail(b->model->motion_owner))) {
   e->native->slots[slot].arena_md2_recoil = 3;
   e->native->slots[slot].recoil_source = b->model->enemy_entry->resource.source;
 }
 if(c->configuration_death_part_zero==1&&c->request.bank==0x58&&c->request.index==2&&
    c->request.mode==-1&&c->request.selector==-1&&
    (gh_r302_death_root(b->model,actor)||late_ground_death(b->model,actor))){
  emitter_metadata *issued=e->native->slots+slot;const gh_enemy_entry *entry=b->model->enemy_entry;
  issued->late_death=late_ground_death(b->model,actor);
  issued->r302_death=!issued->late_death;issued->partner_resource=entry->resource;issued->provider_model=b->model;
  issued->counter_entry=entry;issued->counter_pools=entry->b.pools;issued->counter_handle=entry->handle;
 }
 if(c->configuration_death_part_zero==1&&c->request.bank==0x58&&c->request.index==2&&
    c->request.mode==-1&&c->request.selector==-1&&r303_partner_landing_source(b->model,actor,1)){
  emitter_metadata *issued=e->native->slots+slot;const gh_enemy_entry *entry=b->model->enemy_entry;
  issued->partner_landing=1;issued->partner_resource=entry->resource;issued->provider_model=b->model;
  issued->counter_entry=entry;issued->counter_pools=entry->b.pools;issued->counter_handle=entry->handle;
 }
 if(c->configuration_death_part_zero==1&&c->request.bank==0x58&&c->request.index==2&&
    c->request.mode==-1&&c->request.selector==-1&&b->model&&b->model->work&&(b->model->work->room==0x202||gh_r201_pair205_death_model(b->model)||
     (b->model->work->room==0x206&&w(actor->bytes+0x2f4)==0x50c00u&&gh_r202_escort_model(b->model,actor)))&&
    (gh_r202_escort_evade_root(b->model,actor)||gh_r202_escort_death_root(b->model,actor))){
  emitter_metadata*issued=e->native->slots+slot;const gh_enemy_entry*entry=b->model->enemy_entry;
  issued->r202_escort_landing=1;issued->r202_escort_death=(uint8_t)gh_r202_escort_death_root(b->model,actor);issued->partner_resource=entry->resource;issued->provider_model=b->model;
  issued->counter_entry=entry;issued->counter_pools=entry->b.pools;issued->counter_handle=entry->handle;
 }
 /* Both direct306900 and SEQ part0 calls capture the same native
  * landing source. The canonical58:02 EST row is checked at rebind. */
 if (c->request.bank == 0x58 && c->request.index == 0x48 && !c->request.mode && c->request.selector == -1 &&
     r700_em0f_blast_effect_source(b->model, actor, 1, 0x48)) {
   emitter_metadata *issued = e->native->slots + slot;
   const gh_enemy_entry *entry = b->model->enemy_entry;
   issued->r206_jump_landing = 1;
   issued->partner_resource = entry->resource;
   issued->provider_model = b->model;
   issued->counter_entry = entry;
   issued->counter_pools = entry->b.pools;
   issued->counter_handle = entry->handle;
 }
 if (c->request.bank == 0x58 && c->request.index == 2 && c->request.mode == -1 &&
     c->request.selector == -1 && native_jump_counter_landing_source(b->model, actor, 1)) {
   emitter_metadata *issued = e->native->slots + slot;
   const gh_enemy_entry *entry = b->model->enemy_entry;
   issued->r206_jump_landing = 1;
   issued->partner_resource = entry->resource;
   issued->provider_model = b->model;
   issued->counter_entry = entry;
   issued->counter_pools = entry->b.pools;
   issued->counter_handle = entry->handle;
 }
 if (c->configuration_death_part_zero == 1 && c->request.bank == 0x58 && c->request.index == 2 &&
     c->request.mode == -1 && c->request.selector == -1 && r206_jump_landing_source(b->model, actor, 1)) {
   emitter_metadata *issued = e->native->slots + slot;
   const gh_enemy_entry *entry = b->model->enemy_entry;
   issued->r206_jump_landing = 1;
   issued->partner_resource = entry->resource;
   issued->provider_model = b->model;
   issued->counter_entry = entry;
   issued->counter_pools = entry->b.pools;
   issued->counter_handle = entry->handle;
 }
 if (r601_shield_effect_request(c)) {
   emitter_metadata *issued = e->native->slots + slot;
   if (!r601_shield_effect_birth(b->model, &issued->shield_wait))
     return fail(c, 0x2a8608, GH_EFFECT_UNSUPPORTED);
   issued->provider_model = b->model;
   issued->source = issued->shield_wait.resource.source;
 }
 if(r202_charge_effect_request(b->model,&c->request)){
  emitter_metadata*issued=e->native->slots+slot;const gh_enemy_entry*entry=b->model->enemy_entry;
  issued->r202_charge=1;issued->partner_resource=entry->resource;issued->provider_model=b->model;
  issued->counter_entry=entry;issued->counter_pools=entry->b.pools;issued->counter_handle=entry->handle;
 }
 /* Preserve the specific 11BAF8 grant across PL00's release, without
  * retaining a pointer to the lender or accepting another room's 035. */
 if(!c->request.bank&&c->request.index==0x35&&c->request.mode==-1&&
    c->configuration_nested_scale&&b->work&&
    (north_md2_grab_impact(b->model,actor)||r805_em4f_grab_impact(b->model,actor)))
  e->native->slots[slot].street_grab=1;
 /*Capture the real issued3B7 while26AB20 still owns the hand link.
  *26B228 may drop it before this emitter's next ESP allocation. */
 if (c->attachment_selector && b->model &&
     (weapon_swing_room(c->request.actor, c->attachment_selector) == 0x204 ||
      (weapon_swing_room(c->request.actor,c->attachment_selector)==0x301&&c->request.bank==0x58&&
       r301_368_swing_birth(b->model->external_parent,c->request.index))) &&
     weapon_effect_model(b->model, c->request.actor, c->attachment_selector)) {
   const gh_enemy_weapon_init *held = b->model->external_owner;
   const gh_enemy_weapon *weapon = held ? held->weapon : NULL;
   gh_object_view resource;
   if (weapon && gh_registered_equipment_resource(weapon, &resource)) {
     emitter_metadata *issued = &e->native->slots[slot];
     issued->r204_swing_factory = weapon;
     issued->r204_swing_model = b->model;
     issued->r204_swing_handle = weapon->handle;
     issued->r204_swing_source = resource.source;
   }
 }
 if(c->attachment_selector&&w(c->attachment_selector->bytes+0x564)==0x227&&b->model&&
    weapon_effect_model(b->model,c->request.actor,c->attachment_selector)){
  const gh_actor_model *parent=b->model->external_parent;
  const gh_om_object *weapon=gh_registered_em27_room363(parent,c->request.actor);
  if(weapon)for(size_t i=0;i<parent->pools->object_slots;i++){
   const gh_room_object_binding *binding=parent->pools->objects+i;
   if(binding->kind==GH_ROOM_OBJECT_OM&&binding->object==weapon&&binding->handle==weapon->handle){
    e->native->slots[slot].object=(object_effect_owner){binding->owner,parent->pools,b->model,weapon->handle,NULL,0};
    e->native->slots[slot].source=weapon->resource.source;break;
   }
  }
 }
 /* 306528 emits the same eight rows on the R101 base MD and its variants. Carry the
  * registered child and its em20 generation into each particle. */
 const int street_spawn=c->request.bank==0x58&&c->request.index==3&&
    c->request.mode==1&&c->request.selector==-1&&c->count==8&&
    transform_recoil_effect_owner(b->model,actor,0)&&
    (b->model->enemy_entry->request.dependency_kind == 0x221 ||
     b->model->enemy_entry->request.dependency_kind == 0x222 ||
     gh_enemy_entry_r101_standing_survivor(b->model->enemy_entry, actor->bytes));
 if(burst||street_spawn||street_attack_request(b->model,&c->request)){
  emitter_metadata *m=e->native->slots+slot;
  const gh_enemy_entry *entry=b->model->enemy_entry;
  m->source=entry->resource.source;
  m->burst=(burst_owner){entry->b.pools,entry,entry->handle};
 }
 if((actor_ambient_request(&c->request)&&actor_ambient_request_bound(c,b))||enemy_pressure_request_bound(c,b)){
  emitter_metadata *issued=e->native->slots+slot;
  const gh_enemy_entry *entry=b->model->enemy_entry;
  issued->ambient_member=(uint8_t)c->request.index;issued->ambient_entry=entry;
  issued->ambient_handle=entry->handle;issued->ambient_pools=entry->b.pools;
  issued->ambient_resource=entry->resource;
  issued->ambient_md=(gh_effect_view){b->model->script.bytes,b->model->script.size};
  issued->provider_model=b->model;
 }
 if(registered_default_counter_effect(c->configuration_model,actor,c->request.index)){
  emitter_metadata *captured=e->native->slots+slot;
  const gh_enemy_entry *entry=c->configuration_model->enemy_entry;
  captured->provider_model=c->configuration_model;captured->counter_pools=entry->b.pools;
  captured->counter_entry=entry;captured->counter_handle=entry->handle;
 }
 if(!c->request.bank&&c->request.index<=UINT16_MAX&&c->request.mode==-1&&c->request.selector==-1&&
    object_effect_record(e,c->request.index<<16,(gh_effect_view){r,0x2f0})&&
    b->model&&actor&&b->model->root.bytes==actor->bytes){
  const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om_registered_model_owner(b->model,&factory);
  if(!object&&c->request.index==0x2d){
   object=gh_om_landing_363_owner(b->model,actor);
   if(object)for(size_t i=0;i<b->model->pools->object_slots;i++){
    const gh_room_object_binding *binding=b->model->pools->objects+i;
    if(binding->kind==GH_ROOM_OBJECT_OM&&binding->object==object&&binding->handle==object->handle){factory=binding->owner;break;}
   }
  }
  if(object&&factory&&((int8_t)r[0xbe]>=0||gh_om_landing_363_owner(b->model,actor)==object))
   e->native->slots[slot].object=(object_effect_owner){factory,b->model->pools,b->model,object->handle,NULL,0};
  else if(!object&&c->request.index==0x2d){
   const gh_enemy_weapon *item=actor->bytes&&actor->size>=0x300?
       gh_ems_landing_owner(b->model,actor,w(actor->bytes+0x2fc)>>16):NULL;
   if(item)e->native->slots[slot].object=(object_effect_owner){NULL,b->model->pools,b->model,item->handle,item,item->kind};
  }
 }
 if(c->request.bank==0xc2&&c->request.index==0xd){
  const gh_om_factory *factory=NULL;
  const gh_om_object *object=gh_om3be_r801_spread_request(b->model,c,&factory);
  if(!object||actor!=&object->view||b->model->work!=b->work||c->row>=3||!r801_spread_row(r,c->row))
   return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  emitter_metadata *issued=e->native->slots+slot;
  issued->object=(object_effect_owner){factory,b->model->pools,b->model,object->handle,NULL,0};
  issued->source=object->resource.source;issued->provider_model=b->model;issued->sprite_projectile=2;
 }
 if (!c->request.bank && c->request.index == 0x3c && gh_om3be_em56_init_effect_request(b->model, c)) {
   const gh_om_factory *factory = NULL;
   const gh_om_object *object = gh_om3be_em56_registered_owner(b->model, &factory);
   if (!object || actor != &object->view || w(actor->bytes + 0x610) != 26 || b->model->work != b->work ||
       !em56_core3c_row(e, (gh_effect_view){r, 0x2f0}))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   emitter_metadata *issued = e->native->slots + slot;
   issued->object = (object_effect_owner){factory, b->model->pools, b->model, object->handle, NULL, 0};
   issued->source = object->resource.source;
   issued->provider_model = b->model;
   issued->sprite_projectile = 4;
 }
 if (gh_om3be_r704_launch_request(b->model, c)) {
   const gh_om_factory *factory = NULL;
   const gh_om_object *object = gh_om3be_r704_registered_owner(b->model, &factory);
   if (!object || actor != &object->view || b->model->work != b->work || !r704_projectile_row(r, c->row))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   emitter_metadata *issued = e->native->slots + slot;
   issued->object = (object_effect_owner){factory, b->model->pools, b->model, object->handle, NULL, 0};
   issued->source = object->resource.source;
   issued->provider_model = b->model;
   issued->sprite_projectile = 3;
 }
 if(gh_om3be_r202_em50_launch_request(b->model,c)){
  const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om3be_r202_em50_registered_owner(b->model,&factory);
  const unsigned type = object ? w(object->view.bytes + 0x610) : UINT32_MAX;
  if (!object || actor != &object->view || b->model->work != b->work || type > 1 ||
      c->request.index != (type ? 0x15u : 0xfu) ||
      (type && !r202_selector1_row(e, (gh_effect_view){r, 0x2f0}, c->row)))
    return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
  emitter_metadata *issued=e->native->slots+slot;
  issued->object=(object_effect_owner){factory,b->model->pools,b->model,object->handle,NULL,0};
  issued->source=object->resource.source;issued->provider_model=b->model;issued->sprite_projectile=type?5:1;
 }
 if (c->request.bank == 0xcd && c->request.index == 0x19 && gh_om_r700_36a_effect_request(b->model, c)) {
   const gh_om_factory *f = NULL;
   const gh_om_object *o = gh_om_r700_36a_effect_owner(b->model, &f);
   if (!o || actor != &o->view || !om36a_effect_row(e, 0x19, (gh_effect_view){r, 0x2f0}))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   e->native->slots[slot].object = (object_effect_owner){f, b->model->pools, b->model, o->handle, NULL, 0};
   e->native->slots[slot].source = o->resource.source;
 }
 if (c->request.bank == 0x58 && c->request.index == 0x40 && gh_om3be_em0d25_effect_request(b->model, c)) {
   const gh_om_factory *factory = NULL;
   const gh_om_object *object = gh_om3be_em0d25_registered_owner(b->model, &factory);
   if (!object || actor != &object->view || b->model->work != b->work ||
       !em0d25_projectile_row(e, 0x40, (gh_effect_view){r, 0x2f0}))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   e->native->slots[slot].object =
       (object_effect_owner){factory, b->model->pools, b->model, object->handle, NULL, 0};
   e->native->slots[slot].source = object->resource.source;
 }
 if (c->request.bank == 0xae && c->request.index == 6) {
   const gh_om_factory *factory = NULL;
   const gh_om_object *o = em56_ae6_owner(b->model, &factory);
   if (!o || actor != &o->view || !gh_om3be_em56_init_effect_request(b->model, c) ||
       !em56_ae6_row(e, (gh_effect_view){r, 0x2f0}))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   e->native->slots[slot].object =
       (object_effect_owner){factory, b->model->pools, b->model, o->handle, NULL, 0};
   e->native->slots[slot].source = o->resource.source;
 }
 if (c->request.bank == 0xcd && c->request.index == 0x1a && gh_om_r700_373_effect_request(b->model, c)) {
   const gh_om_factory *f = NULL;
   const gh_om_object *o = gh_om_r700_373_registered_owner(b->model, &f);
   if (!o || actor != &o->view || !om373_effect_row(e, 0x1a, (gh_effect_view){r, 0x2f0}))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   e->native->slots[slot].object = (object_effect_owner){f, b->model->pools, b->model, o->handle, NULL, 0};
   e->native->slots[slot].source = o->resource.source;
 }
 if(gh_om_r202_dagger_effect_request(b->model,c)){
  const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om_r202_dagger_owner(b->model,&factory);
  if (!object || actor != &object->view ||
      !om365_effect_record(e, c->request.index << 16 | c->request.bank, (gh_effect_view){r, 0x2f0}))
    return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
  e->native->slots[slot].object=(object_effect_owner){factory,b->model->pools,b->model,object->handle,NULL,0};e->native->slots[slot].source=object->resource.source;
 }
 if (gh_ol0e_break_effect_request(b->model, c)) {
   const gh_om_factory *factory = NULL;
   const gh_om_object *object = gh_ol0e_registered_owner(b->model, &factory);
   if (!object || actor != &object->view || b->model->work != b->work)
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   emitter_metadata *issued = e->native->slots + slot;
   issued->object = (object_effect_owner){factory, b->model->pools, b->model, object->handle, NULL, 0};
   issued->source = object->resource.source;
   issued->provider_model = b->model;
 }
 if(gh_om350_effect_request(b->model,c)){
  const gh_om_factory*factory=NULL;const gh_om_object*object=gh_om350_registered_owner(b->model,&factory);
  if(!object||actor!=&object->view||b->model->work!=b->work)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  e->native->slots[slot].object=(object_effect_owner){factory,b->model->pools,b->model,object->handle,NULL,0};
  e->native->slots[slot].source=object->resource.source;
 }
 if(c->request.bank==1&&(c->request.index==1||c->request.index==2)&&c->request.mode==0&&
    c->request.selector==-1&&b->model&&om3bb_effect_record(e,c->request.index<<16|1u,(gh_effect_view){r,0x2f0})){
  const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om3bb_registered_owner(b->model,&factory);
  if(!object||actor!=&object->view||b->model->work!=b->work)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  e->native->slots[slot].object=(object_effect_owner){factory,b->model->pools,b->model,object->handle,NULL,0};
 }
 if(gh_om31f_init_effect_request(b->model,c)||gh_om31f_cycle_effect_request(b->model,c)){
  const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om31f_registered_owner(b->model,&factory);
  if(!object||actor!=&object->view)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  e->native->slots[slot].object=(object_effect_owner){factory,b->model->pools,b->model,object->handle,NULL,0};
  e->native->slots[slot].source=object->resource.source;
 }
 if(gh_om3ae_init_effect_request(b->model,c)){
  const gh_om_factory *f=NULL;const gh_om_object *o=gh_om3ae_registered_owner(b->model,&f);
  if(!o||actor!=&o->view)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  e->native->slots[slot].object=(object_effect_owner){f,b->model->pools,b->model,o->handle,NULL,0};
  e->native->slots[slot].source=((const gh_om382_state*)o->initialization)->pod_resource.source;
 }
 if(gh_ol25_init_effect_request(b->model,c)){
  const gh_om_factory*f=NULL;const gh_om_object*o=gh_ol25_registered_owner(b->model,&f);
  if(!o||actor!=&o->view)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  e->native->slots[slot].object=(object_effect_owner){f,b->model->pools,b->model,o->handle,NULL,0};
  e->native->slots[slot].source=((const gh_ol25_state*)o->initialization)->resource.source;
 }
 if(gh_om359_init_effect_request(b->model,c)||gh_om359_sequence_effect_request(b->model,c)||
    (c->request.bank==1&&c->request.index==0xa&&gh_om359_control_effect_request(b->model,c))){
  const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om359_registered_owner(b->model,&factory);
  if(!object||actor!=&object->view)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  emitter_metadata *issued=e->native->slots+slot;
  issued->object=(object_effect_owner){factory,b->model->pools,b->model,object->handle,NULL,0};
  issued->source=object->resource.source;
 }
 if(!c->request.bank&&c->request.index==7&&gh_om359_control_effect_request(b->model,c))
  e->native->slots[slot].r201_om359_explosion=1;
 if(r700_pillar_request(c,b)&&r700_pillar_row(e,c->request.index,(gh_effect_view){r,0x2f0}))
  e->native->slots[slot].provider_model=b->model;
 if(r700_sink_request(c,b)&&r700_sink_row(e,c->request.index,(gh_effect_view){r,0x2f0}))
  e->native->slots[slot].provider_model=b->model;
 c->stage=2;return GH_EFFECT_OK;
}
static gh_effect_status initialize_prefix(gh_effect_create_call*c,const gh_effect_create_bindings*b,const uint8_t*r){
 emitter_metadata*m=&c->owner->native->slots[c->slot];uint8_t*p=b->storage.emitters+(size_t)c->slot*0x260;
 if(!m->associated||m->serial!=c->serial||m->record!=r)return GH_EFFECT_ARGUMENT;
 if(c->request.selector!=-1&&!(c->request.selector==GH_EFFECT_SELECTOR_OM359&&
    (gh_om359_init_effect_request(b->model,c)||
     (c->request.bank==1&&c->request.index==0xa&&gh_om359_control_effect_request(b->model,c)))))return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
 ww(p+0x110,(uint32_t)c->request.mode);half(p+0x18c,(uint16_t)c->request.bank);half(p+0x18e,(uint16_t)c->request.index);
 ww(p+0x118,c->config_flags&~8u);/*303EFC/303F00 copies distinct config+48 verbatim.*/ww(p+0x1e8,c->config_flags);if(c->configuration_nested_group)p[0x214]=c->configuration_nested_group;
 if(c->configuration_death_part_zero||c->configuration_held_impact_part_zero)p[0x1ec]=0;
 if(c->configuration_part4_stun)p[0x1ec]=4;
 if(c->configuration_sequence_part_plus_one)p[0x1ec]=c->configuration_sequence_part_plus_one-1u;
 if (c->configuration_r501_ship) {
   if (!r501_ship_request(c, b))
     return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
   memcpy(p + 0x1c0, c->configuration_positioned_position, 12);
 }
 if(c->configuration_scale_explicit||c->configuration_esp10||(!c->configuration_nested_group&&c->configuration_nested_scale))
  ww(p+0x1e0,c->configuration_nested_scale);
 if(c->configuration_esp10)memcpy(p+0x1d0,c->configuration_esp10_color,16);
 if(!r[0x28e]){if(!b->random)return fail(c,0x31cfe0,GH_EFFECT_UNSUPPORTED);if(c->random_identity&&c->random_identity!=b->random)return GH_EFFECT_ARGUMENT;c->random_identity=b->random;uint32_t seed;if(gh_game_mt_next_0030f348(b->random,&seed))return fail(c,0x31cfe0,GH_EFFECT_ARGUMENT);ww(p+0x220,seed);}else ww(p+0x220,r[0x28e]);c->stage=3;return GH_EFFECT_OK;
}
static gh_effect_status initialize_positioned_transform(gh_effect_create_call *call,
 const gh_effect_create_bindings *bindings,uint8_t *payload)
{
 if(!bindings->atan_coeff)return fail(call,0x147c88,GH_EFFECT_UNSUPPORTED);
 if(call->configuration_positioned_atan_coeff&&call->configuration_positioned_atan_coeff!=bindings->atan_coeff)
  return fail(call,0x147c88,GH_EFFECT_ARGUMENT);
 float config_euler[3]={0},euler[3],rotation[16],translation[16],local[16],world[16];
 if(call->configuration_esp10)memcpy(config_euler,call->configuration_esp10_rotation,12);
 else memcpy(config_euler+1,&call->configuration_positioned_yaw,4);
 identity((uint8_t *)translation);
 memcpy(translation+12,call->configuration_positioned_position,12);
 identity((uint8_t *)world);
 /* Room bank 1 supplies the world offsets in EST, with identity config. */
 if(call->request.bank==1)memcpy(world+12,payload+0x40,12);

 uint32_t frontier=0;
 const gh_static_transform_policy policy=GH_STATIC_BINARY32_REFERENCE;
 /* 3040AC reads the original zero-rotation/zero-position cNode basis.
  * 3040EC forms config T*R, and 3040FC postmultiplies that basis. */
 if(gh_actor_matrix_rotation_00147728(config_euler,0,rotation,policy,&frontier)||
    gh_actor_matrix_product_00147548(translation,rotation,local,policy,&frontier)||
    gh_actor_matrix_product_00147548(world,local,world,policy,&frontier)||
    gh_actor_matrix_extract_euler_00147c88(world,bindings->atan_coeff,euler,policy,&frontier))
  return fail(call,frontier?frontier:0x147c88,GH_EFFECT_UNSUPPORTED);

 call->configuration_positioned_atan_coeff=bindings->atan_coeff;
 memcpy(payload+0x1b0,config_euler,12);
 memcpy(payload+0x1c0,call->configuration_positioned_position,12);
 memcpy(payload+0x30,euler,12);
 memcpy(payload+0x40,world+12,12);
 return GH_EFFECT_OK;
}

/* 303A30 composes the authored parentless cNode with the default config
 * translation and rotation, both identity for these class 2 rows. */
static gh_effect_status initialize_class2_node_00303a30(gh_effect_create_call *c,
 const gh_effect_create_bindings *b,uint8_t *p)
{
 if(!b->atan_coeff)return fail(c,0x147c88,GH_EFFECT_ARGUMENT);
 float local[16],angle[3],position[3],scale[3];
 uint32_t pc=0;
 memcpy(angle,p+0x30,12);
 memcpy(position,p+0x40,12);
 memcpy(scale,p+0x20,12);
 const gh_static_transform_policy policy=GH_STATIC_BINARY32_REFERENCE;
 if(gh_actor_matrix_compose_00147a48(position,angle,scale,0,local,policy,&pc)||
    gh_actor_matrix_extract_euler_00147c88(local,b->atan_coeff,angle,policy,&pc))
  return fail(c,pc?pc:0x147c88,GH_EFFECT_UNSUPPORTED);
 p[0x16]=0;
 ww(p+0x90,0);
 memcpy(p+0x30,angle,12);
 memcpy(p+0x40,local+12,12);
 return GH_EFFECT_OK;
}

static gh_effect_status initialize_record(gh_effect_create_call*c,const gh_effect_create_bindings*b,const uint8_t*r){
 emitter_metadata*m=&c->owner->native->slots[c->slot];uint8_t*p=b->storage.emitters+(size_t)c->slot*0x260;
 /* Exact observed zero-vector domain of30A370: VDIV1/0 saturates finiteQ;
  * VMUL.xyz zero * finiteQ produces zero and destW is explicitlyzero.
  * No VU status flags are consumed by303A30. General norm pending. */
 for(unsigned i=0;i<3;i++)if(w(r+0x230+4*i)!=0)return fail(c,0x30a370,GH_EFFECT_UNSUPPORTED);
 if((w(r+0x23c)&0x80000000u)||(w(r+0x23c)&0x7f800000u)==0x7f800000u)return fail(c,0x30aba0,GH_EFFECT_UNSUPPORTED);
 /* Default config+75 is uninitialized padding in original306528. Raw215
  * stays initialhostzero; typedview marks it UNKNOWN, never an originalvalue
  * claim. It is not read by remaining303A30/type0Init. */
 memset(p+0x11c,0,12);memcpy(p+0x174,r+0x240,4);uint32_t negative=w(r+0x244)^0x80000000u;ww(p+0x178,negative);half(p+0x18a,(uint16_t)(w(r+0x19c)<<1));
 memcpy(p+0x30,r+0x1a4,12);memcpy(p+0x128,r+0x1b4,12);memcpy(p+0x14c,r+0x1d4,12);memcpy(p+0x158,r+0x1e4,12);memcpy(p+0x40,r+0x204,12);memcpy(p+0x164,r+0x214,12);
 int part = r501_ship_request(c, b)                   ? -2
            : c->configuration_sequence_part_plus_one ? (int)c->configuration_sequence_part_plus_one - 1
            : c->configuration_part4_stun             ? 4
            : c->configuration_held_impact_part_zero  ? 0
                                                      : (int8_t)r[0xbe];
 if (part == -3) { /* Original303A30 false -> original3005D8 marks pendingfree. */
   unsigned off = (c->slot >> 5) * 4;
   ww(b->storage.emitters + 0x26020 + off,
      w(b->storage.emitters + 0x26020 + off) | (0x80000000u >> (c->slot & 31)));
   c->original_return = 0;
   c->complete = 1;
   return GH_EFFECT_OK;
 }
 if(part>=0){const gh_actor_model *model=c->configuration_2fa158?c->event_row_model:b->model;if(!model||!model->parts_ready||!m->actor||model->root.bytes!=m->actor->bytes)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);const gh_actor_part*view;if(gh_actor_model_part_at(model,(unsigned)part,&view))return fail(c,0x303a30,GH_EFFECT_BOUNDS);m->model=model;m->part_index=(uint32_t)part;m->part_handle=view->handle;}
 else if(part==-2){if(!m->actor)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);}
 else if(w(p+0xf0)==0x44fc98||
   (part==-1&&c->configuration_305e88&&!c->request.actor&&c->request.bank==3&&
    (w(p+0x30)||w(p+0x34)||w(p+0x38)||w(p+0x40)||w(p+0x44)||w(p+0x48))&&
    !b->model&&gh_effect_ambient_row_is_bound(c->owner,c->request.index,(gh_effect_view){r,0x2f0}))){
  gh_effect_status status=initialize_class2_node_00303a30(c,b,p);
  if(status)return status;
  /*3040EC/3040FC also applies SetEffectPos's captured config to
   * the radial cNode. Without this, row2 wrongly stays at the origin
   * while its four sibling emitters use the selected wave position. */
  if (m->r701_wave && c->configuration_positioned) {
    status = initialize_positioned_transform(c, b, p);
    if (status)
      return status;
  }
 }else{
  /* Actual NULL-config, parentless identity cNode branch. All21 rows except
   * this one bind realparts. 2B64C0/147A48 computes identity; default draw
   * rotation147728/translation1476D0 alsoidentity. 147548 staysidentity;
   *147C88 mode0 zero-angle earlyleaves return(+0,-0,+0),147C60 XYZzero.
   * General unattached transforms remain explicit, not a bindpose fallback. */
  for(unsigned k=0;k<3;k++){
   if(w(p+0x30+4*k)!=0)return fail(c,0x2b61b0,GH_EFFECT_UNSUPPORTED);
   if(!(c->configuration_positioned&&c->request.bank==1)&&w(p+0x40+4*k))
    return fail(c,0x2b61b0,GH_EFFECT_UNSUPPORTED);
  }
  identity(p+0x50);identity(p+0xb0);p[0x16]=0;ww(p+0x90,0);
  if(c->configuration_positioned){
   if(part!=-1)return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
   gh_effect_status status=initialize_positioned_transform(c,b,p);
   if(status)return status;
  }else{
   ww(p+0x30,0);ww(p+0x34,0x80000000u);ww(p+0x38,0);memset(p+0x40,0,12);
  }
 }
 half(p+0x186,(uint16_t)((uint16_t)(r[0xc0]|(unsigned)r[0xc1]<<8)+p[0x1ed]));uint16_t duration=(uint16_t)(r[0xc2]|(unsigned)r[0xc3]<<8);if(duration&&duration<0x8000)duration=(uint16_t)(duration+p[0x1ed]);half(p+0x188,duration);
 if((w(r+4)&0x48000)&&m->actor){if(m->actor->size<0x2f6)return fail(c,0x303a30,GH_EFFECT_BOUNDS);p[0x226]=m->actor->bytes[0x2f4];p[0x227]=m->actor->bytes[0x2f5];}
 if(part==-1&&c->request.bank==0&&c->request.index==0x21&&player_heat_active_row(r,5)){
  if(!b->model||!b->model->parts_ready||b->model->root.bytes!=m->actor->bytes)
   return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
  m->provider_model=b->model;
 }
 c->stage=4;return GH_EFFECT_OK;
}
#include "game_effect_r603_c8_attack.inc"

gh_effect_status gh_game_effect_create_00306528(gh_effect_create_call*c,const gh_effect_create_bindings*b){
 if(!c||!b||!b->work||!c->active||c->identity!=c)return GH_EFFECT_ARGUMENT;
 if (c->configuration_r501_ship || c->configuration_r704_projectile) {
   if (c->configuration_2fa158 || c->configuration_esp10 ||
       (c->configuration_r501_ship && c->configuration_r704_projectile))
     return GH_EFFECT_ARGUMENT;
   if (c->configuration_r501_ship) {
     if (c->request.bank != 1 || c->request.index != 1 || !c->configuration_r501_meshes)
       return GH_EFFECT_ARGUMENT;
   } else if (c->request.bank != 0xbd || c->request.index != 2 ||
              !c->configuration_r704_projectile_parent_slot_plus_one)
     return GH_EFFECT_ARGUMENT;
 }
 if((c->owner&&c->owner->native_shutdown)||
    (b->storage.effects&&b->storage.effects->native_shutdown))
  return fail(c,0x306528,GH_EFFECT_ARGUMENT);
 c->frontier=0;if(c->complete)return GH_EFFECT_OK;
 if(c->configuration_sequence_part_plus_one&&!late_part_request(c,b)&&!r501_ship_request(c,b))
  return fail(c,0x306900,GH_EFFECT_UNSUPPORTED);
 if(b->work->room==0x202&&c->request.bank==0xa8&&c->request.index==1&&
    (!b->model||b->model->work!=b->work||!gh_enemy203_spawn_effect_request(b->model,c)))
  return fail(c,0x306528,GH_EFFECT_UNSUPPORTED);
 if (c->request.bank == 0xc2 &&
     (c->request.index == 5 || c->request.index == 6 || c->request.index == 7 ||
      c->request.index == 9 || c->request.index == 0xa ||
      c->request.index == 0xb || c->request.index == 0xf || c->request.index == 0x20 ||
      c->request.index == 0x1d || c->request.index == 0x1e) &&
     !r801_a9_request(c, b))
   return fail(c, 0x306528, GH_EFFECT_UNSUPPORTED);
 if(c->request.bank==0xc2&&c->request.index==0xc&&
    (!b->model||b->model->work!=b->work||!gh_enemy26a_entry_effect_request(b->model,c)))
  return fail(c,0x306528,GH_EFFECT_UNSUPPORTED);
 if(c->request.bank==0xae&&(c->request.index==7||c->request.index==8)&&
    (!b->model||b->model->work!=b->work||!gh_om3be_em56_effect_request(b->model,c)))
   return fail(c,0x306838,GH_EFFECT_UNSUPPORTED);
 if(c->request.bank==0x77&&!r703_attack_request(c,b))return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
 if(c->request.bank==0xaa&&(c->request.index==4||(c->request.index>=0xd&&c->request.index<=0x10))&&
    !r302_attack_request(c,b))return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
 if(!c->request.bank&&c->request.index==0x36&&
    (!b->model||b->model->work!=b->work||!gh_om3be_em0b_trail_request(b->model,c)))
  return fail(c,0x306838,GH_EFFECT_UNSUPPORTED);
 if(c->configuration_part4_stun&&(c->configuration_model||r103_pincer_boss(c->request.actor)||
    registered_card_stun_actor(b->model,c->request.actor)||registered_transform_stun_actor(b->model,c->request.actor))&&
    (!c->configuration_model||b->model!=c->configuration_model||b->work!=c->configuration_model->work||
     !registered_stun_request(c,b->model)))
  return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
 if(c->request.actor&&(!c->request.actor->bytes||c->request.actor->size<0x2b5))return GH_EFFECT_ARGUMENT;gh_effect_status e=storage(c,b);if(e)return e;
 if (b->model && b->model->work && b->model->work->room == 0x201 && b->model->root.bytes &&
     b->model->root.size == 0xa00 && h(b->model->root.bytes + 0x2fe) == 0x359 &&
     ((!c->request.bank && c->request.index == 7) || (c->request.bank == 1 && c->request.index == 0xa)) &&
     !gh_om359_control_effect_request(b->model, c))
   return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
 if (c->request.bank == 1 && (c->request.index == 3 || om359_sequence_index(c->request.index)) &&
     c->request.actor && c->request.actor->size == 0xa00 && h(c->request.actor->bytes + 0x2fe) == 0x359 &&
     !(c->request.index == 3 && c->request.mode == 3) && !gh_om359_sequence_effect_request(b->model, c))
   return fail(c, 0x14fb48, GH_EFFECT_UNSUPPORTED);
 if(c->stage&&actor_ambient_request(&c->request)&&!actor_ambient_request_bound(c,b))
  return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
 if(c->stage&&enemy_pressure_request(&c->request)&&!enemy_pressure_request_bound(c,b))
  return fail(c,0x303a30,GH_EFFECT_UNSUPPORTED);
 if (c->configuration_model &&
     (b->model != c->configuration_model || b->work != c->configuration_model->work ||
      (!entrance_effect_request(b->model, &c->request) && !r601_shield_effect_request(c) &&
       !r801_a9_request(c, b) && !r406_attack_request(c, b) && !r704_fx_request(c, b) &&
       !r704_nested_request(c, b) && !r704_take4d_request(c, b->model) && !late_part_request(c, b) &&
       !em60_native_sequence_request(c, b) && !r603_c8_request(c, b) && !r506_37a_fx_request(c, b) &&
       !gh_r301_cannon_damage_effect(b->model,c) &&
       !gh_om359_init_effect_request(b->model, c) && !gh_om359_control_effect_request(b->model,c) && !gh_om359_sequence_effect_request(b->model,c) &&
       !registered_attack_request(b->model, c->request.actor, c->request.index) &&
       !em56_counter70_request(c,b) &&
       !registered_short_counter_effect(b->model, c->request.actor, c->request.index) &&
       !r100_slide_owner(b->model, c->request.actor, c->request.index) &&
       !gh_effect_registered_em0a_melee_owner(b->model, c->request.actor, c->request.index) &&
       !(c->request.bank == 0x58 && !c->request.mode && c->request.selector == -1 &&
         c->configuration_nested_scale &&
         timed_em0a_request(b->model, c->request.actor, c->request.index)) &&
       !registered_em0a_charge_request(b->model, &c->request) &&
       !street_attack_request(b->model, &c->request) && !r203_evade_request(c, b) &&
       !paired_hold_request(c, b) && !r203_hold_request(c, b) && !r203_shield_request(c, b) &&
       !r202_hold_request(c, b) && !r202_run_request(c, b) && !r202_melee_request(c, b) &&
       !r703_attack_request(c, b) && !r302_attack_request(c, b) &&
       !(c->configuration_part4_stun && registered_stun_request(c, b->model)))))
   return fail(c, 0x303a30, GH_EFFECT_UNSUPPORTED);
 if(c->request.bank==0xa8&&c->request.index==0x15&&b->work&&b->work->room==0x202&&
    (!b->model||b->model->work!=b->work||!gh_om3be_r202_em50_launch_request(b->model,c)))
   return fail(c,0x306528,GH_EFFECT_UNSUPPORTED);
 if(c->request.bank==0xae&&c->request.index==6&&
    (!b->model||b->model->work!=b->work||!gh_om3be_em56_init_effect_request(b->model,c)))
   return fail(c,0x306528,GH_EFFECT_UNSUPPORTED);
 if(!c->stage){e=select_est(c,b);if(e||c->complete)return e;}
 while(c->row<c->count){const uint8_t*r=c->est.bytes+16+(size_t)c->row*0x2f0;if(c->stage==1){if(r[0x136]!=c->configuration_nested_group){c->row++;continue;}if(c->configuration_2fa158){e=resolve_event_actor(c,b,r);if(e)return e;}const gh_title_player_view *actor=c->configuration_2fa158?c->event_row_actor:c->request.actor;if(!actor&&(int8_t)r[0xbe]!=-1&&(int8_t)r[0xbe]!=-4){c->original_return=0;c->complete=1;return GH_EFFECT_OK;}e=allocate(c,b,r);if(e||c->complete)return e;}
  if(c->stage==2){e=initialize_prefix(c,b,r);if(e||c->complete)return e;}
  if(c->stage==3){e=initialize_record(c,b,r);if(e||c->complete)return e;}
  if(c->stage==4){
   uint8_t*p=b->storage.emitters+(size_t)c->slot*0x260;
   if(w(p+0xf0)==0x44fc98){
    /* Class 2 virtual initializer 304BB8, including the drag complement. */
    memcpy(p+0x240,r+0x248,12);
    ww(p+0x24c,0x3f800000u);
    p[0x254]=r[0x27c];
   }else memcpy(p+0x224,p+0x210,2); /* Class 0 virtual 303A20. */
   c->owner->native->slots[c->slot].initialized=1;
   c->row++;
   c->stage=1;
  }
 }
 c->complete=1;c->original_return=1;return GH_EFFECT_OK;
}
gh_effect_status gh_effect_create_actor_match(void*raw,int emitter,unsigned slot,const gh_title_player_view*a,int*match,uint32_t*f){
 gh_game_effects*e=raw;if(f)*f=0;if(!e||!match||!f||slot>=(emitter?256u:1024u))return GH_EFFECT_ARGUMENT;if(!emitter){gh_effect_esp_view v;gh_effect_status status=gh_effect_create_esp_at(e,slot,&v);if(status){*f=0x2feb80;return GH_EFFECT_UNSUPPORTED;}if(w(v.payload+0x108)){*f=0x2feb80;return GH_EFFECT_UNSUPPORTED;}*match=(!a&&!v.selector)||(a&&v.selector&&a->bytes==v.selector->bytes);return GH_EFFECT_OK;}if(!e->native){*f=0x3039e8;return GH_EFFECT_UNSUPPORTED;}if(e->native->owner!=e)return GH_EFFECT_ARGUMENT;emitter_metadata*m=&e->native->slots[slot];
 /* 1C921C scans all mode-8 emitters after 305B90. The native actor
  * borrow has ended and the stop bit is already set. Do not inspect
  * a retired pod's owner again when the next pod releases its bank. */
 /* 1A9938 scans modes 3, B and A for both arms after the room has
  * stopped the emitters. Only the validated row index survives 305B90. */
 if (a && m->associated && m->quiesced && m->stopped_om359_index && m->serial && !m->actor &&
     !m->selector && !m->model && !m->provider_model && !m->initialized && !m->record &&
     !m->object.handle && !m->source.owner && !m->source.bytes && m->first_esp_child == -1) {
   const uint8_t *p = e->native->emitters + slot * 0x260;
   const uint32_t index = m->stopped_om359_index;
   if ((index == 3 || index == 0xb || index == 0xa) && w(p + 0x110) == index &&
       w(p + 0x18c) == ((index << 16) | 1u) && w(p + 0xf0) == 0x44fd58u && (w(p + 0x114) & 0x40000000u) &&
       !w(p + 4) && !w(p + 8) && !w(p + 0x10)) {
     *match = 0;
     return GH_EFFECT_OK;
   }
 }
 /* The player's stopped CORE25 aura also has mode 3. A subsequent
  * destructor must not borrow the player after State5 released it. */
 if (a && m->associated && m->quiesced && m->stopped_heat_ready && m->serial && !m->actor && !m->selector &&
     !m->model && !m->provider_model && !m->initialized && !m->record && !m->object.handle &&
     !m->source.owner && !m->source.bytes && m->first_esp_child == -1) {
   const uint8_t *p = e->native->emitters + slot * 0x260;
   if (w(p + 0x110) == 3 && w(p + 0x18c) == 0x00250000u && w(p + 0xf0) == 0x44fd58u &&
       (w(p + 0x114) & 0x40000000u) && !w(p + 4) && !w(p + 8) && !w(p + 0x10)) {
     *match = 0;
     return GH_EFFECT_OK;
   }
 }
 /* D7 cleanup receipts retain full original rows, never a freed actor/DAT. */
 if (a && m->associated && m->quiesced && m->stopped_emad && m->serial && !m->initialized && !m->actor &&
     !m->selector && !m->model && !m->provider_model && !m->record && !m->source.owner &&
     !m->source.bytes && m->first_esp_child == -1) {
   const uint8_t *p = e->native->emitters + slot * 0x260;
   if (m->stopped_emad <= 3 && w(p + 0x18c) == 0x000100d7u && w(p + 0x110) == UINT32_MAX &&
       w(p + 0xf0) == 0x44fd58u && (w(p + 0x114) & 0x40000000u) && !w(p + 4) && !w(p + 8) && !w(p + 0x10)) {
     *match = 0;
     return GH_EFFECT_OK;
   }
 }
 /* The same mode-8 scan runs when EM11 retires after unlinking its
  * child. Only a validated, stopped 69:4 emitter is ownerless here. */
 if (a && m->associated && m->quiesced && m->stopped_em11 && m->serial && !m->actor && !m->selector &&
     !m->initialized && m->first_esp_child == -1) {
   const uint8_t *p = e->native->emitters + slot * 0x260;
   if (w(p + 0x110) == 8 && w(p + 0x18c) == 0x40069u && (w(p + 0x114) & 0x40000000u)) {
     *match = 0;
     return GH_EFFECT_OK;
   }
 }
 if(m->associated&&m->quiesced&&m->stopped_pod&&a){
  const uint8_t *p=e->native->emitters+slot*0x260;
  if(w(p+0x110)==8&&w(p+0x18c)==0x10206&&(w(p+0x114)&0x40000000u)){
    *match = 0;
    return GH_EFFECT_OK;
  }
 }
 /* A second 306200 scan can see EM20's mode-zero swing between
  * 305B90 and the arena reset. The stopped, unlinked emitter has no
  * owner to match. Keep its source pointers cleared. */
 if (a && m->associated && m->quiesced && m->serial && m->first_esp_child == -1 && !m->actor &&
     !m->selector && !m->initialized) {
   const uint8_t *p = e->native->emitters + slot * 0x260;
   const uint32_t tag = w(p + 0x18c);
   if (!w(p + 0x110) && ((tag==0x20001u&&m->stopped_em30&&!m->model&&!m->provider_model) ||
       ((tag==0x10001u||tag==0x20001u)&&m->stopped_om3bb_index==(tag>>16)&&
        !m->model&&!m->provider_model&&!m->object.handle&&!m->record&&
        w(p+0xf0)==0x44fd58&&!w(p+0x10)) ||
       ((tag&0xffffu)==0xd0 && (tag>>16)==m->stopped_em79 && m->stopped_em79) ||
       ((tag&0xffffu)==0x77u&&m->r703_attack&&m->r703_attack==(tag>>16)) ||
       ((tag & 0xffffu) == 0x58 && (devil_melee_effect_index(tag >> 16) || r607_attack_rows(tag >> 16)))) &&
       (w(p + 0x114) & 0x40000000u) && !w(p + 4) && !w(p + 8)) {
     *match = 0;
     return GH_EFFECT_OK;
   }
 }
 /* This receipt is minted only after the full room-exit preflight,
  * while the registered Stage 7 resource and authored row are still live.
  * Later3039E8 scans must not resolve its retired actor or DAT again. */
 if (a && m->associated && m->quiesced && m->stopped_stage7_tag && m->serial && !m->actor && !m->selector &&
     !m->model && !m->provider_model && !m->initialized && m->first_esp_child == -1) {
   const uint8_t *p = e->native->emitters + slot * 0x260;
   const uint32_t tag = w(p + 0x18c);
   if (tag == m->stopped_stage7_tag &&
       (((tag & 65535u) == 0xbd && r704_fx_count(tag >> 16) &&
         w(p + 0x110) == ((tag >> 16) == 0x19 ? 1u : 0u)) ||
        ((tag == 0x00510058u || tag == 0x00530058u) && w(p + 0x110) == 8 &&
         w(p + 0xf0) == 0x44fd58u && !m->record && !m->object.handle &&
         !m->source.owner && !m->source.bytes) ||
        ((tag == 0x002f0058u || tag == 0x00040058u || tag == 0x00080058u) && !w(p + 0x110)) ||
        (tag == 0x0012006fu && !w(p + 0x110) && w(p + 0xf0) == 0x44fd58u && !m->record &&
         !m->source.owner && !m->source.bytes && !m->mixed803.entry && !m->mixed803.model) ||
        (tag == 0x002800bdu && w(p + 0x110) == UINT32_MAX)) &&
       (w(p + 0x114) & 0x40000000u) && !w(p + 4) && !w(p + 8) && !w(p + 0x10)) {
     *match = 0;
     return GH_EFFECT_OK;
   }
 }
 /* The EM0F base destructor scans mode0 after305B90 has ended
  * these real R70058:5C/5D borrows. This exact-tag receipt is minted
  * by the full stopped-row/registered-owner preflight below. Keep the
  * native masks and stopped payload for the original arena teardown;
  * do not recover an actor or resource through their former pointers. */
 if (a && m->associated && m->quiesced && m->serial && m->stopped_r700_wave_tag && !m->initialized &&
     !m->actor && !m->selector && !m->model && !m->provider_model && !m->record && !m->source.owner &&
     !m->source.bytes && m->first_esp_child == -1) {
   const uint8_t *p = e->native->emitters + slot * 0x260;
   const uint32_t tag = w(p + 0x18c);
   if (tag == m->stopped_r700_wave_tag && (tag == 0x005c0058u || tag == 0x005d0058u) && !w(p + 0x110) &&
       (w(p + 0x114) & 0x40000000u) && !w(p + 4) && !w(p + 8) && !w(p + 0x10)) {
     *match = 0;
     return GH_EFFECT_OK;
   }
 }
 /* A later268508 Kill3 may scan a marker after the full room-exit
  * preflight has ended its original part/model borrow. Preserve only the
  * authenticated stopped receipt, never resolve its old source again. */
 if (a && m->associated && m->quiesced && m->serial && m->stopped_em26_stun && !m->actor && !m->selector &&
     !m->model && !m->provider_model && !m->record && !m->source.owner && !m->source.bytes &&
     !m->initialized && m->first_esp_child == -1) {
   const uint8_t *p = e->native->emitters + slot * 0x260;
   if (w(p + 0x18c) == 0x00040000u && w(p + 0x110) == 3 && (w(p + 0x114) & 0x40000000u) && !w(p + 4) &&
       !w(p + 8) && !w(p + 0x10)) {
     *match = 0;
     return GH_EFFECT_OK;
   }
 }
 /* 1B0DB4 calls Kill7 after 305B90 has relinquished this OM364's
  * part1 fuse borrow. The receipt is minted only by the complete R700
  * stopped-58:5 preflight; the native live mask remains for arena cleanup.
  * A later Kill7 scan must not resolve the former model/resource again. */
 if (a && m->associated && m->quiesced && m->stopped_om364_fuse && m->serial && !m->actor && !m->selector &&
     !m->model && !m->provider_model && !m->record && !m->source.owner && !m->source.bytes &&
     !m->initialized && m->first_esp_child == -1) {
   const uint8_t *p = e->native->emitters + slot * 0x260;
   if (w(p + 0x110) == 7 && w(p + 0x18c) == 0x00050058u && (w(p + 0x114) & 0x40000000u) && !w(p + 4) &&
       !w(p + 8) && !w(p + 0x10)) {
     *match = 0;
     return GH_EFFECT_OK;
   }
 }
 if(!m->associated||m->quiesced){*f=0x3039e8;return GH_EFFECT_UNSUPPORTED;}
 *match=(!a&&!m->actor)||(a&&m->actor&&a->bytes==m->actor->bytes);
 return GH_EFFECT_OK;
}
static gh_effect_status release_trail(esp_metadata *view)
{
 for(unsigned i=0;i<sizeof(view->trail)/sizeof(view->trail[0]);i++){
  if(!view->trail[i].pointer)continue;
  if(gh_room_arena_free_002a9680(view->trail_pools,view->trail[i]))return GH_EFFECT_ARGUMENT;
  view->trail[i]=(gh_room_arena_allocation){0};
 }
 view->trail_pools=NULL;
 view->cylinder=(gh_effect_esp25_geometry){0};
 return gh_esp03_destroy_002e3500(&view->heat);
}
/* 305B90 stops all producers and pauses their particles before the
 * scene discards 754240. Ambient trails have no retiring actor to
 * relinquish their host arena blocks. Keep the original live masks. */
gh_effect_status gh_effect_exit_ambient_trails(gh_game_effects *effects)
{
 if(!effects||!effects->native)return GH_EFFECT_OK;
 if(effects->native->owner!=effects)return GH_EFFECT_ARGUMENT;
 unsigned slots[1024],count=0;
 for(unsigned i=0;i<1024;i++){
  esp_metadata *m=effects->native->esps+i;
  if(!m->trail_pools||(m->type!=9&&m->type!=0x20&&m->type!=0x25)||m->actor||m->selector)continue;
  gh_effect_esp_view v;
  if(gh_effect_create_esp_at(effects,i,&v))return GH_EFFECT_ARGUMENT;
  /* R806 keeps spawning room 1:1 ribbons after EV8A. Each owns two
   * vertex buffers and two edges, independent of the retiring enemy. */
  const uint32_t tag=w(v.payload+0x23a);
  /* 305B90 pauses world cylinders before their next hidden update.
   * Their four buffers must leave the room arena before 2A9680. */
  const int tower = v.type == 0x25 && gh_effect_r700_esp25_bound(effects, &v);
  if (v.type == 0x25 && !tower)
    return GH_EFFECT_UNSUPPORTED;
  if (!tower && tag != 3 &&
      !(tag == 0x10001u && v.type == 0x20 && gh_effect_r806_row_is_bound(effects, v.record, 4)))
    continue;
  const unsigned off=(i>>5)*4;
  const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!v.initialized||m->trail_pools!=effects->native->trail_pools||
     !(w(effects->native->esp+0x100080+off)&bit)||v.parent_emitter!=-1||
     v.previous!=-1||v.next!=-1||(!tower&&!gh_effect_esp_trail_is_bound(effects,&v)))
   return GH_EFFECT_UNSUPPORTED;
  slots[count++]=i;
 }
 for(unsigned i=0;i<count;i++)
  if(release_trail(effects->native->esps+slots[i]))return GH_EFFECT_ARGUMENT;
 return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_begin_native_shutdown(gh_game_effects *s)
{
 if(!s)return GH_EFFECT_ARGUMENT;
 if(s->native_shutdown)return s->native?GH_EFFECT_ARGUMENT:GH_EFFECT_OK;
 if(s->native){
  if(s->native->owner!=s)return GH_EFFECT_ARGUMENT;
  for(unsigned i=0;i<1024;i++){
   gh_effect_status status=release_trail(s->native->esps+i);
   if(status)return status;
  }
  free(s->native);s->native=NULL;
 }
 s->native_shutdown=1;
 return GH_EFFECT_OK;
}
void gh_effect_create_forget_on_owner_destroy(gh_game_effects*s){if(!s||!s->native)return;if(s->native->owner!=s)return;for(unsigned i=0;i<1024;i++)(void)release_trail(s->native->esps+i);free(s->native);s->native=NULL;}

int gh_effect_player_heat_root_emitter_is_bound(const gh_effect_emitter_view *view)
{
 if(!view||view->model||view->part||!view->actor||view->actor!=view->selector||
    !view->actor->bytes||view->actor->size<0x300||view->actor->original_vtable214!=0x41d220||
    (w(view->actor->bytes+0x2fc)>>16)!=0x100||!view->record.bytes||view->record.size!=0x2f0||
    !view->payload||view->payload_size!=0x260||w(view->payload+0x18c)!=0x00210000u||
    w(view->payload+0x110)!=3)return 0;
 return player_heat_active_row(view->record.bytes,5);
}

static int counter_emitter_actor_live(const emitter_metadata *m)
{
 if(!m->counter_handle||!m->counter_pools||!m->counter_entry||!m->provider_model)return 0;
 void *object=NULL;
 if(gh_room_object_lookup(m->counter_pools,m->counter_handle,GH_ROOM_OBJECT_ENEMY,m->counter_entry,&object)||
    object!=&m->counter_entry->object||m->provider_model!=&m->counter_entry->initialize.model.model)return 0;
 const gh_actor_model *model=m->provider_model;
 return m->model==model&&model->native_identity==model&&model->ready&&model->parts_ready&&
    model->enemy_entry==m->counter_entry&&m->actor==&m->counter_entry->object.view&&
    model->root.bytes==m->actor->bytes;
}
static int r202_charge_capture_live(const burst_owner*owner,const gh_object_view*r,const gh_actor_model*m,const gh_title_player_view*a)
{
 if(!owner||!owner->pools||!owner->entry||!owner->handle||!r||!r->bytes||!r->file_extent_known||!r->source.owner)return 0;
 void*object=NULL;if(gh_room_object_lookup(owner->pools,owner->handle,GH_ROOM_OBJECT_ENEMY,owner->entry,&object)||object!=&owner->entry->object)return 0;
 return m==&owner->entry->initialize.model.model&&gh_r202_charge_model(m,a)&&owner->entry->handle==owner->handle&&
  r->bytes==owner->entry->resource.bytes&&r->file_extent==owner->entry->resource.file_extent&&r->source.generation==owner->entry->resource.source.generation&&
  !gh_game_objects_validate_source(r->source.owner,&r->source,r->bytes,r->file_extent);
}
static const emitter_metadata *emitter_creator_record(const gh_effect_emitter_view *v)
{
 if(!v||!v->creator||!v->creator_identity||!v->creator->native||
    v->creator->native->owner!=v->creator||v->creator->native->identity!=v->creator_identity||
    !v->payload||v->payload_size!=0x260||v->record.size!=0x2f0)return NULL;
 const struct gh_effect_native *n=v->creator->native;
 const uintptr_t base=(uintptr_t)n->emitters,at=(uintptr_t)v->payload;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return NULL;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata *m=n->slots+slot;
 if(!m->associated||m->quiesced||m->serial!=v->serial||m->record!=v->record.bytes||
    m->actor!=v->actor||m->selector!=v->selector||m->model!=v->model||m->initialized!=v->initialized||
    !(w(n->emitters+0x26000+(slot>>5)*4)&(0x80000000u>>(slot&31))))return NULL;
 return m;
}
static int em6a_entry_record(gh_effect_view row)
{
 if(!row.bytes||row.size!=0x2f0)return 0;
 uint64_t hash=UINT64_C(14695981039346656037);
 for(unsigned i=0;i<0x2f0;i++)hash=(hash^row.bytes[i])*UINT64_C(1099511628211);
 return hash==UINT64_C(0x7CED1512B040506F);
}
static int em6a_entry_owner(const burst_owner *owner,const gh_object_source_witness *source,
 const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!owner||!owner->pools||!owner->entry||!owner->handle||!source||!source->owner)return 0;
 void *registered=NULL;
 if(gh_room_object_lookup(owner->pools,owner->handle,GH_ROOM_OBJECT_ENEMY,owner->entry,&registered)||
    registered!=&owner->entry->object)return 0;
 const gh_enemy_entry *entry=owner->entry;const gh_object_view *r=&entry->resource;
 const gh_object_source_witness *live=&r->source;
 /* EV33 unpublishes the boss before this frame's emitter traversal.
  * Its existing attachment still owns the marked model until teardown. */
 if(model!=&entry->initialize.model.model||!model->work||model->work->room!=0x801||
    (!gh_enemy_entry_model_has_registered_resource(model)&&
     !gh_enemy_entry_model_has_marked_resource(model)))return 0;
 const gh_late_boss *profile=gh_late_boss_placement(&entry->request,model->work->room);
 return profile&&profile->dependency==0x26a&&entry->handle==owner->handle&&entry->b.pools==owner->pools&&
  actor==&entry->object.view&&model->root.bytes==actor->bytes&&model->parts_ready&&model->part_count&&
  live->owner==source->owner&&live->owner_identity==source->owner_identity&&live->generation==source->generation&&
  live->bytes==source->bytes&&live->size==source->size&&live->kind==source->kind&&
  !gh_game_objects_validate_source(source->owner,source,r->bytes,r->file_extent);
}
int gh_effect_em6a_entry_emitter_is_bound(const gh_effect_emitter_view *v)
{
 const emitter_metadata *m=emitter_creator_record(v);const gh_actor_part *part=NULL;
 if (m && v && v->payload && (w(v->payload + 0x18c) == 0x500c2u || w(v->payload + 0x18c) == 0x600c2u)) {
   const unsigned group = w(v->payload + 0x18c) >> 16;
   return v->initialized && v->actor == v->selector && v->model == m->provider_model &&
          em6a_entry_owner(&m->r203_owner, &m->source, m->provider_model, v->actor) &&
          r801_a4_effect_row(v->record, group, UINT32_MAX) &&
          w(v->payload + 0x110) == (group == 5 ? 0u : UINT32_MAX) &&
          m->part_index == v->record.bytes[0xbe] &&
          !gh_actor_model_part_at(v->model, m->part_index, &part) && part == v->part &&
          part->handle == m->part_handle;
 }
 return m && v->initialized && v->actor == v->selector && v->model == m->provider_model &&
        em6a_entry_owner(&m->r203_owner, &m->source, m->provider_model, v->actor) &&
        ((!m->r801_ab_member && em6a_entry_record(v->record) && w(v->payload + 0x18c) == 0x000c00c2u &&
          w(v->payload + 0x110) == 1) ||
         ((m->r801_ab_member || r801_a9_record(v->record)) &&
          (w(v->payload + 0x18c) == 0x000700c2u || w(v->payload + 0x18c) == 0x000900c2u ||
           w(v->payload + 0x18c) == 0x000a00c2u || w(v->payload + 0x18c) == 0x000b00c2u ||
           w(v->payload + 0x18c) == 0x001d00c2u || w(v->payload + 0x18c) == 0x001e00c2u ||
           w(v->payload + 0x18c) == 0x000f00c2u || w(v->payload + 0x18c) == 0x002000c2u) &&
          !w(v->payload + 0x110))) &&
        m->part_index == ((w(v->payload + 0x18c) == 0xb00c2u || w(v->payload + 0x18c) == 0x1d00c2u ||
                           w(v->payload + 0x18c) == 0x1e00c2u || w(v->payload + 0x18c) == 0xf00c2u ||
                           w(v->payload + 0x18c) == 0x2000c2u)
                              ? v->record.bytes[0xbe]
                              : 0u) &&
        !gh_actor_model_part_at(v->model, m->part_index, &part) && part == v->part &&
        part->handle == m->part_handle;
}
int gh_effect_em6a_entry_esp_is_bound(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata *m=e->native->esps+slot;
 const gh_actor_part *part=NULL;
 if (w(v->payload + 0x23a) == 0x500c2u || w(v->payload + 0x23a) == 0x600c2u) {
   const unsigned group = w(v->payload + 0x23a) >> 16;
   return m->associated && !m->quiesced && m->serial == v->serial && m->record.bytes == v->record.bytes &&
          m->actor == v->actor && m->selector == v->selector && v->actor == v->selector &&
          m->type == v->type && r801_a4_effect_row(v->record, group, UINT32_MAX) &&
          v->record.bytes[0x133] == v->type && v->creator_identity == e->native->identity &&
          (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))) &&
          em6a_entry_owner(&m->r203_owner, &m->source, m->heat_model, v->actor) &&
          !gh_actor_model_part_at(m->heat_model, v->record.bytes[0xbe], &part) && m->light_part == part &&
          v->light_part == part && part->bytes &&
          (!m->initialized || w(v->payload + 0x10c) == (group == 5 ? 0u : UINT32_MAX));
 }
 return m->associated && !m->quiesced && m->serial == v->serial && m->record.bytes == v->record.bytes &&
        m->actor == v->actor && m->selector == v->selector && v->actor == v->selector &&
        m->type == v->type &&
        ((!m->r801_ab_member && v->type == 0x14 && em6a_entry_record(v->record)) ||
         (v->record.bytes[0x133] == v->type && (m->r801_ab_member || r801_a9_record(v->record)))) &&
        v->creator_identity == e->native->identity &&
        (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))) &&
        em6a_entry_owner(&m->r203_owner, &m->source, m->heat_model, v->actor) &&
        !gh_actor_model_part_at(m->heat_model,
                                (w(v->payload + 0x23a) == 0xb00c2u || w(v->payload + 0x23a) == 0x1d00c2u ||
                                 w(v->payload + 0x23a) == 0x1e00c2u || w(v->payload + 0x23a) == 0xf00c2u ||
                                 w(v->payload + 0x23a) == 0x2000c2u)
                                    ? v->record.bytes[0xbe]
                                    : 0u,
                                &part) &&
        m->light_part == part && v->light_part == part && part->bytes &&
        (!m->initialized ||
         ((v->type == 0x14 && w(v->payload + 0x23a) == 0x000c00c2u && w(v->payload + 0x10c) == 1) ||
          ((w(v->payload + 0x23a) == 0x000700c2u || w(v->payload + 0x23a) == 0x000900c2u ||
            w(v->payload + 0x23a) == 0x000a00c2u || w(v->payload + 0x23a) == 0x000b00c2u ||
            w(v->payload + 0x23a) == 0x001d00c2u || w(v->payload + 0x23a) == 0x001e00c2u ||
            w(v->payload + 0x23a) == 0x000f00c2u || w(v->payload + 0x23a) == 0x002000c2u) &&
           !w(v->payload + 0x10c))));
}

static int registered_counter_emitter_bound(const gh_effect_emitter_view *v,const emitter_metadata *m)
{
 if(!counter_emitter_actor_live(m)||!v->initialized||v->actor!=v->selector||!v->part||
    !v->record.bytes||w(v->payload+0x110)||v->record.bytes[0x128]||v->record.bytes[0x136])return 0;
 const gh_actor_part *part=NULL;
 if(gh_actor_model_part_at(m->provider_model,m->part_index,&part)||part!=v->part||part->handle!=m->part_handle)return 0;
 const uint32_t tag=w(v->payload+0x18c);const unsigned member=tag>>16;
 if((tag&0xffffu)!=0x58||(member!=0x27&&member!=0x59))return 0;
 gh_effect_view est;const unsigned count=member==0x27?4:10;
 if(gh_effect_est_at_00306030(v->creator,0x58,member,&est)||est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 for(unsigned i=0;i<count;++i)if(v->record.bytes==est.bytes+16+i*0x2f0){
  if(member==0x59)return escape_effect_row_59(v->record.bytes,i);
  const uint8_t *r=v->record.bytes;
  return r[0xbe]==(i<2?2:0)&&r[0x133]==(i<2?7:0x1a)&&w(r+4)==(i<2?0x00800000u:0x00c00000u);
 }
 return 0;
}
static int r203_hold_emitter(const gh_effect_emitter_view*v,const emitter_metadata*m)
{
  if (!m || !m->r203_hold || !v->initialized || v->actor != v->selector || !v->actor || !v->model ||
      v->model != m->provider_model || v->model->native_identity != v->model || !v->model->bound ||
      !v->model->parts_ready || v->model->root.bytes != v->actor->bytes ||
      v->actor->original_vtable214 != 0x41d220 || !v->model->work ||
      !((v->model->work->room == 0x700 && m->r203_hold == 3 && m->r203_hold_resource.source.kind == 0x276 &&
         m->r203_hold_resource.file_extent == 5777856u) ||
        (v->model->work->room == 0x101 && m->r203_hold == 3 && m->r203_hold_resource.source.kind == 0x202 &&
         m->r203_hold_resource.file_extent == 4681920u && r700_em0f64_hold_row(v->creator, v->record)) ||
        v->model->work->room == 0x203 ||
        (v->model->work->room == 0x803 && m->r203_hold == 2 && m->r203_hold_resource.source.kind == 0x244 &&
         m->r203_hold_resource.file_extent == 5387008u)) ||
      !v->part ||
      w(v->payload + 0x18c) != (m->r203_hold == 3   ? 0x003a0000u
                                : m->r203_hold == 2 ? 0x00450000u
                                                    : 0x003c0063u) ||
      w(v->payload + 0x110) != (m->r203_hold == 2 ? 0 : UINT32_MAX) || v->payload[0x1ec] != 0xff ||
      !(m->r203_hold == 2 ? r203_shield_row(v->creator, v->record) : r203_hold_row(v->creator, v->record)))
    return 0;
  const gh_object_view *resource = &m->r203_hold_resource;
  const gh_actor_part *part = NULL;
  return resource->file_extent_known && resource->file_extent <= resource->size && resource->source.owner &&
         !gh_game_objects_validate_source(resource->source.owner, &resource->source, resource->bytes,
                                          resource->file_extent) &&
         !gh_actor_model_part_at(v->model, m->part_index, &part) && part == v->part &&
         part->handle == m->part_handle && m->part_index == v->record.bytes[0xbe];
}
static int r202_hold_resource_live(const gh_object_view *resource)
{
 return resource->bytes&&resource->file_extent_known&&resource->file_extent<=resource->size&&
    resource->source.owner&&!gh_game_objects_validate_source(resource->source.owner,&resource->source,resource->bytes,resource->file_extent);
}
static int r202_hold_emitter(const gh_effect_emitter_view *v,const emitter_metadata *m)
{
 if(!m||!m->r202_hold||!v->initialized||v->actor!=v->selector||!v->actor||!v->model||v->model!=m->provider_model||
    v->model->native_identity!=v->model||!v->model->bound||!v->model->parts_ready||v->model->root.bytes!=v->actor->bytes||
    v->actor->original_vtable214!=0x41d220||!v->model->work||v->model->work->room!=0x202||!v->part||
    w(v->payload+0x18c)!=0x001900a8u||w(v->payload+0x110)!=UINT32_MAX||v->payload[0x1ec]||
    !r202_hold_resource_live(&m->r203_hold_resource)||!r202_hold_row(v->creator,v->record))return 0;
 const gh_actor_part *part=NULL;
 return !m->part_index&&!gh_actor_model_part_at(v->model,0,&part)&&part==v->part&&part->handle==m->part_handle;
}
/* Alternate heat-ready CORE73 has the original
 * bilateral 24-row layout. The registered CORE bank owns these rows. */
static int player_heat73_row(const gh_game_effects*e,gh_effect_view row)
{
 if(!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(e,0,0x73,&est)||!est.bytes||
  est.size<16+24*0x2f0||w(est.bytes+4)!=24)return 0;
 const uintptr_t base=(uintptr_t)est.bytes+16,at=(uintptr_t)row.bytes;
 return at>=base&&at-base<24*0x2f0u&&(at-base)%0x2f0u==0;
}
int gh_effect_player_attachment_emitter_is_bound(const gh_effect_emitter_view *view)
{
 if(view&&view->creator_identity){
  const emitter_metadata *captured=emitter_creator_record(view);
  if(!captured)return 0;
  /* EM56 emits the same CORE29..2B part-4 pair as the player's
   * forward evade. Verify its own actor, resource generation and part
   * before using the common sprite path, even after Move70 returns. */
  const uint32_t shot_tag = w(view->payload + 0x18c);
  if (captured->provider_model && captured->r203_owner.handle && captured->source.kind == 0x256 &&
      !(shot_tag & 65535u) && (shot_tag >> 16) >= 0x29 && (shot_tag >> 16) <= 0x2b) {
    const gh_actor_model *m = captured->provider_model;
    gh_effect_view est;
    const unsigned index = shot_tag >> 16;
    if (!r406_attack_owner_live(&captured->r203_owner, &captured->source, m, view->actor, index) ||
        view->model != m || view->actor != view->selector || !view->part || m->part_count <= 4 ||
        view->part != m->parts + 4 || captured->part_index != 4 ||
        captured->part_handle != view->part->handle || w(view->payload + 0x110) ||
        view->record.size != 0x2f0 || !view->record.bytes || lookup_est(view->creator, 0, index, &est) ||
        !est.bytes || est.size != 16 + 2 * 0x2f0 || w(est.bytes + 4) != 2)
      return 0;
    const uint8_t *r = view->record.bytes;
    return (r == est.bytes + 16 || r == est.bytes + 16 + 0x2f0) && forward_evade_effect_row(index, r);
  }
  if (captured->provider_model && (w(view->payload + 0x18c) & 65535u) == 1 &&
      r700_pillar_row(view->creator, w(view->payload + 0x18c) >> 16, view->record)) {
    const gh_actor_model *m = captured->provider_model;
    return r700_pillar_model(m, view->actor, w(view->payload + 0x18c) >> 16) &&
           view->actor == view->selector && view->model == m && view->part == m->parts &&
           /*16FE68/170150/170438 pass SetEffect mode=-1. This is the
     *original field at110, independently of EST class0/timing.*/
           view->payload_size == 0x260 && w(view->payload + 0x110) == UINT32_MAX;
  }
  if (captured->provider_model && captured->provider_model->work &&
      captured->provider_model->work->room == 0x700 && (w(view->payload + 0x18c) & 65535u) == 1 &&
      r700_sink_row(view->creator, w(view->payload + 0x18c) >> 16, view->record)) {
    const gh_actor_model *m = captured->provider_model;
    return m && m->native_identity == m && m->ready && m->parts_ready && !m->enemy_entry && m->work &&
           m->work->room == 0x700 && view->actor && view->actor == view->selector &&
           view->actor->bytes == m->root.bytes && view->model == m && m->part_count &&
           view->part == m->parts && view->payload_size == 0x260 && !w(view->payload + 0x110);
  }
  if (w(view->payload + 0x18c) == 0x002a00bdu && !view->model && !view->part)
    return view->actor == view->selector && paired_hold_owner(captured->provider_model, view->actor) &&
           captured->provider_model->work->room == 0x704 && !w(view->payload + 0x110) &&
           (view->record.bytes[0xbe] == 254 || view->record.bytes[0xbe] == 255) &&
           paired_hold_registered_row(view->creator, view->record, 0x2a);
  if(captured->r202_hold)return r202_hold_emitter(view,captured);
  if(captured->r203_hold)return r203_hold_emitter(view,captured);
  if(captured->counter_handle)return registered_counter_emitter_bound(view,captured);
 }

 if(!view)return 0;
 const gh_title_player_view *actor=view->actor;
 const uint8_t *record=view->record.bytes;
 const uint8_t *payload=view->payload;
 if(om364_fuse_source(actor)&&actor==view->selector&&view->model&&view->model->work&&
    (view->model->work->room==0x101||gh_r700_om364_model(view->model))&&view->model->root.bytes==actor->bytes&&view->model->part_count>1&&
    view->part==view->model->parts+1&&view->record.size==0x2f0&&record&&payload&&
    view->payload_size==0x260&&w(payload+0x18c)==0x00050058u&&w(payload+0x110)==7){
  for(unsigned i=0;i<4;++i)if(om364_fuse_est(record,i))return 1;
  return 0;
 }
 /* 58:5D uses the same part-attached ESP1A path and original unlink order. */
 const int16_t route_room=em0f_route_effect_room(actor);
 if (route_room && actor == view->selector && view->model && view->model->work &&
     view->model->work->room == route_room && view->model->root.bytes == actor->bytes &&
     view->model->part_count &&
     (route_room != 0x201 || (view->model->motion_owner &&
      gh_r201_solo_resource(&view->model->motion_owner->b))) &&
     (route_room != 0x700 ||
      (view->model->motion_owner && view->model->motion_owner->b.model == view->model &&
       gh_r700_wave_resource(&view->model->motion_owner->b))) &&
     view->part == view->model->parts && view->record.size == 0x2f0 && record && payload &&
     view->payload_size == 0x260 &&
     (w(payload + 0x18c) == 0x005d0058u ||
      ((route_room == 0x101 || route_room == 0x700) && w(payload + 0x18c) == 0x005f0058u)) &&
     !w(payload + 0x110) && em0f_route_effect_row(record)) {
   if (route_room == 0x700 && w(payload + 0x18c) == 0x005f0058u) {
     const emitter_metadata *m = emitter_creator_record(view);
     return m && m->initialized && m->provider_model == view->model && m->part_index == 0 &&
            m->part_handle == view->part->handle && r603_c8_source_live(view->model, &m->source);
   }
   return 1;
 }
 /* 58:27 uses the same attached type7/1A pose and lifetime as PL00 0:42. */
 const int16_t escape_room=em00_escape_effect_room(actor);
 if(actor==view->selector&&view->model&&
    ((gh_effect_registered_r101_em27_short_owner(view->model,actor)&&
       w(actor->bytes+0x2f4)==0x01011d01u)||(escape_room==0x100&&((w(actor->bytes+0x640)&0xffffu)!=31||
       (view->model->work&&view->model->work->room==0x100)))||(view->model->work&&
     (((escape_room==0x101||escape_room==0x102)&&view->model->work->room==escape_room)||
      (view->model->work->room==0x103&&em00_escape_effect_actor(actor)))))&&
    view->model->root.bytes==actor->bytes&&view->record.size==0x2f0&&
    record&&view->payload_size==0x260&&payload&&
    (w(payload+0x18c)==0x00270058u||w(payload+0x18c)==0x00590058u)&&
    !w(payload+0x110)&&!record[0x128]&&!record[0x136]){
  const unsigned part=record[0xbe];
  if(part>=view->model->part_count||view->part!=view->model->parts+part)return 0;
  if(w(payload+0x18c)==0x00590058u){
   for(unsigned i=0;i<10;i++)if(escape_effect_row_59(record,i))return 1;
   return 0;
  }
  return (part==2&&record[0x133]==7&&w(record+4)==0x00800000u)||
         (part==0&&record[0x133]==0x1a&&w(record+4)==0x00c00000u);
 }
 if(actor&&actor==view->selector&&view->model&&view->model->work&&
    ((view->model->work->room==0x101&&(r101_side_em00_effect_actor(actor)||r101_wave4_em27_actor(actor)))||
     (view->model->work->room==0x102&&(r102_gate_guard_effect_actor(actor)||
      r102_em03_stun_model_owner(view->model,actor)))||
     (view->model->work->room==0x103&&r103_em0a_effect_actor(actor))||
     /* 268508 can clear +16D0 bit 80 before part 4's last particle.
      * Check the published owner here. Issuing a new marker still
      * requires registered_card_stun_actor and its damage ledger. */
     (north_recoil_owner(view->model,actor,0)&&
      view->model->part_count==view->model->parts_allocated)||
     (gh_enemy_entry_model_is_r105_em27(view->model)&&
      actor==&view->model->enemy_entry->object.view&&actor->size>=0x17d0&&
      gh_enemy_entry_has_exchange_item(view->model->enemy_entry)&&
      view->model->part_count==view->model->parts_allocated)||
     street_stun_model(view->model,actor)||registered_stun_actor(view->model,actor))&&
    view->model->root.bytes==actor->bytes&&view->model->part_count>4&&
    view->part==view->model->parts+4&&payload&&view->payload_size==0x260&&
    w(payload+0x18c)==0x00040000u&&w(payload+0x110)==3&&payload[0x1ec]==4)
  return gh_effect_player_stun_row(view->record);
 if(!actor||actor!=view->selector||!actor->bytes||actor->size<0x300||
    actor->original_vtable214!=0x41d220||(w(actor->bytes+0x2fc)>>16)!=0x100||
    !view->model||view->model->root.bytes!=actor->bytes||view->record.size!=0x2f0||
    !record||view->payload_size!=0x260||!payload)return 0;
 const uint32_t profile=w(payload+0x18c);
 if(profile==0x00730000u&&w(payload+0x110)==3&&view->model->work&&
    view->model->work->room==0x801&&player_heat73_row(view->creator,view->record)){
  const unsigned part=record[0xbe];
  return part<view->model->part_count&&view->part==view->model->parts+part&&
    !record[0x128]&&!record[0x136]&&(record[0x133]==0||record[0x133]==9);
 }
 /* PL00 0C's original borrowed 1014/1018 issues CORE0:49 on part 4.
  * Its lifetime retains the issued row; it is not the R607 CORE0 hold. */
 if (profile == 0x00490000u && !w(payload + 0x110) && paired_hold_owner(view->model, actor) &&
     (view->model->work->room == 0x101 || view->model->work->room == 0x700 || view->model->work->room == 0x701) && record[0xbe] == 4 &&
     view->model->part_count > 4 && view->part == view->model->parts + 4) {
   /* The frame's emitter view retains the original row/model/part, but
   * has no creator handle. Authenticate all 0x2F0 bytes as the other
   * part-attached paired holds do; issuing still checks canonical EST. */
   for (unsigned i = 0; i < 3; i++)
     if (paired_hold_row(record, 0x49, i))
       return 1;
   return 0;
 }
 if (player_hold_count(profile & 65535u, profile >> 16) && !w(payload + 0x110) &&
     paired_hold_owner(view->model, actor) &&
     view->model->work->room == ((profile==0x00470000u||profile==0x00480000u)?0x200:
                               (profile & 65535u) == 0xbd ? 0x704
                                                            : ((profile & 65535u) == 0xcd ? 0x700
                                                            : ((profile & 65535u) == 0x72 ? 0x702
                                                               : (profile & 65535u)       ? 0x804
                                                                                          : 0x607)))) {
   const unsigned member = profile >> 16, part = record[0xbe], count = player_hold_count(profile&65535u,member);
   if (part >= view->model->part_count || view->part != view->model->parts + part)
     return 0;
   for (unsigned i = 0; i < count; i++)
     if (paired_hold_row(record, member, i))
       return 1;
   return 0;
 }
 if(profile==0x004d0000u&&!w(payload+0x110)&&view->model->parts_ready){
  const unsigned part=record[0xbe];
  return part<view->model->part_count&&view->part==view->model->parts+part&&wake_strike_effect_row(record);
 }
 if(profile==0x00380000u&&!w(payload+0x110)&&devil_player_hold_room(view->model->work)){
  const unsigned part=record[0xbe];
  if(part>=view->model->part_count||view->part!=view->model->parts+part)return 0;
  for(unsigned i=0;i<7;++i)if(devil_player_hold_row(record,i))return 1;
  return 0;
 }
 if(profile==0x001900a8u&&w(payload+0x110)==UINT32_MAX&&view->model->work&&
    view->model->work->room==0x104&&view->model->part_count&&
    view->part==view->model->parts&&!payload[0x1ec]){
  for(unsigned i=0;i<6;++i)if(r104_held_impact_row(record,i))return 1;
  return 0;
 }
 if(profile==0x00210000u&&w(payload+0x110)==3&&view->model->work&&
    (gh_player_heat_room(view->model->work->room)||view->model->work->room==0x104||view->model->work->room==0x200)){
  const unsigned part=record[0xbe];
  if(part>=view->model->part_count||view->part!=view->model->parts+part)return 0;
  for(unsigned i=0;i<10;++i)if(player_heat_active_row(record,i))return 1;
  return 0;
 }
 if(profile==0x00220000u&&w(payload+0x110)==UINT32_MAX&&view->model->work&&
    gh_player_heat_room(view->model->work->room)){
  const unsigned part=record[0xbe];
  if(part>=view->model->part_count||view->part!=view->model->parts+part)return 0;
  for(unsigned i=0;i<21;++i)if(player_heat_activation_row(record,i))return 1;
  return 0;
 }
 if(profile==0x00280000u&&!w(payload+0x110)&&view->model->work&&
    gh_player_heat_room(view->model->work->room)){
  const unsigned part=record[0xbe];
  if(part>=view->model->part_count||view->part!=view->model->parts+part)return 0;
  for(unsigned i=0;i<12;++i)if(player_heat_finish_row(record,i))return 1;
  return 0;
 }
 if(profile==0x004e0000u&&w(payload+0x110)==5&&view->model->work&&
    (view->model->work->room==0x100||view->model->work->room==0x101||view->model->work->room==0x102)){
  const unsigned part=record[0xbe];
  if(part>=view->model->part_count||view->part!=view->model->parts+part)return 0;
  for(unsigned i=0;i<15;++i)if(player_attack_boost_row(record,i))return 1;
  return 0;
 }
 /* The player Heat update selects CORE 25 by gauge and costume, including
  * after a room change. Require the live creator checked above and its
  * authored row instead of inferring the emitter's owner from the room. */
 if(profile==0x00250000u&&w(payload+0x110)==3&&view->model->work&&
    view->creator_identity&&view->model->parts_ready){
  const unsigned part=record[0xbe],type=record[0x133];
  const uint32_t flags=w(record+4),header=w(record);
  if(part>=view->model->part_count||view->part!=view->model->parts+part||
     record[0x128]||record[0x136])return 0;
  /* CORE 25's original Heat-ready aura binds all eleven rows to Gene. */
  if(type==9)return (part==8||part==10)&&header==0x1ebea010u&&
     flags==0x00e02000u&&record[0x12e]==24;
  return !type&&record[0x12e]==14&&
     ((part==9&&header==0x1efee010u&&flags==0x00802000u)||
      ((part==7||part==8||part==10)&&header==0x1e3e8010u&&
       (flags==0x00800000u||flags==0x00802000u)));
 }
 /* PL00 114608 emits CORE0:0E from Gene's model part 9. The two
  * original class-0 rows use type-0 sprites and texture 11. */
 if(profile==0x000e0000u&&w(payload+0x110)==UINT32_MAX&&view->model->work&&
    (view->model->work->room==0x100||view->model->work->room==0x103||view->model->work->room==0x104||view->model->work->room==0x200)&&
    view->model->part_count>9&&view->part==view->model->parts+9&&
    record[0xbe]==9&&!record[0x128]&&!record[0x133]&&!record[0x136]&&
    record[0x12e]==11&&w(record+4)==0x00802000u)
  return (w(record)==0x1e320010u&&w(record+0xbc)==0xff090002u)||
         (w(record)==0x1e3e8010u&&w(record+0xbc)==0xff090001u);
 /* 129578's original CORE19 charge and 129630's CORE2E release
  * retain the canonical PL00 model and the authored positive parts. */
 if((profile==0x00190000u||profile==0x002e0000u)&&w(payload+0x110)==UINT32_MAX&&
    view->model->work&&(view->model->work->room==0x100||view->model->work->room==0x103||view->model->work->room==0x104||view->model->work->room==0x200)&&record[0xbe]<view->model->part_count&&
    view->part==view->model->parts+record[0xbe]&&!record[0x128]&&!record[0x136]){
  const unsigned part=record[0xbe],type=record[0x133],texture=record[0x12e];
  const uint32_t flags=w(record+4);
  if(profile==0x00190000u){
   if(type==7)return part==10&&!texture&&flags==0x00802000u;
   if(type==4)return (part==8||part==9)&&(texture==7||texture==8||texture==9)&&flags==0x00c02000u;
   if(type==0)return flags==0x00802000u&&
      ((part==9&&(texture==24||texture==20||texture==6))||(part==8&&(texture==1||texture==51)));
  }else{
   if(type==7)return part==10&&!texture&&flags==0x00800000u;
   if(type==9)return (part==8||part==9)&&texture==24&&flags==0x00e00000u;
   if(type==0)return (part==8||part==9||part==10)&&
      (texture==14||texture==0||texture==51||texture==6||texture==11);
  }
  return 0;
 }
 /* The player state can change while the original attachments remain live. */
 if(profile==0x00240000u&&!w(payload+0x110)&&view->model->work&&view->model->work->room==0x103){
  const unsigned part=record[0xbe];
  if(part>=view->model->part_count||view->part!=view->model->parts+part)return 0;
  for(unsigned i=0;i<13;++i)if(player_radial_row(record,i))return 1;
  return 0;
 }
 /* PL00 motion 0450 uses CORE39's original roulette launch sequence.
  * Positive part attachments use the existing typed part transform. */
 if(profile==0x00390000u&&!w(payload+0x110)&&view->model->work&&
    (view->model->work->room==0x100||view->model->work->room==0x103||view->model->work->room==0x104||view->model->work->room==0x200)&&
    record[0xbe]<view->model->part_count&&
    view->part==view->model->parts+record[0xbe]&&!record[0x128]&&!record[0x136]){
  const unsigned part=record[0xbe],type=record[0x133],texture=record[0x12e];
  if(type==7)return part==10&&!texture&&w(record+4)==0x00802000u&&
     (w(record)==0x1e3e8010u||w(record)==0x1e3e0010u);
  if(type==9)return (part==7||part==9||part==10)&&texture==24&&
     w(record)==0x1ebea010u&&w(record+4)==0x00e02000u;
  if(type==0)return (part==10&&(texture==43||texture==51)&&w(record+4)==0x00802000u)||
     (!part&&(texture==14||texture==18)&&w(record+4)==0x00c02000u);
  return !part&&((type==0x1a&&w(record+4)==0x00c02000u)||
                (type==0x14&&w(record+4)==0x00802000u));
 }
 if(!(profile&0xffffu)&&!w(payload+0x110)&&view->model->work&&
    forward_evade_effect_row(profile>>16,record))
  return view->model->part_count>4&&view->part==view->model->parts+4;
 if(!(profile&0xffffu)&&(profile>>16)>=0x15&&(profile>>16)<=0x18&&
    w(payload+0x110)==UINT32_MAX){
  const unsigned part=record[0xbe];
  return player_dodge_effect_row(profile>>16,record)&&part<view->model->part_count&&
     view->part==view->model->parts+part;
 }
 if(w(payload+0x18c)==0x00040000u&&w(payload+0x110)==4&&payload[0x1ec]==4)
  return view->model->part_count>4&&view->part==view->model->parts+4&&gh_effect_player_stun_row(view->record);
 if((profile==0x003b006cu||profile==0x0001006cu)&&w(payload+0x110)==UINT32_MAX){
  const unsigned part=record[0xbe];
  if(!view->model->work||view->model->work->room!=0x103||
     part>=view->model->part_count||view->part!=view->model->parts+part)return 0;
  for(unsigned i=0;i<r103_boss_throw_count(profile>>16);i++)
   if(r103_boss_throw_effect_row(record,profile>>16,i))return 1;
  return 0;
 }
 if(w(payload+0x18c)==0x00350000u&&w(payload+0x110)==UINT32_MAX){
  const unsigned part=record[0xbe];
  const emitter_metadata *m=emitter_creator_record(view);
  if(!view->model->work||((view->model->work->room==0x101||view->model->work->room==0x702||view->model->work->room==0x805)!=!!(m&&m->street_grab))||
     (view->model->work->room!=0x100&&view->model->work->room!=0x101&&
     view->model->work->room!=0x102&&view->model->work->room!=0x103&&
     view->model->work->room!=0x702&&view->model->work->room!=0x805)||
     part>=view->model->part_count||view->part!=view->model->parts+part)return 0;
  for(unsigned i=0;i<4;i++)if(em0a_grab_impact_row(record,i))return 1;
  return 0;
 }
 /* PL00 takeoff leaves two effects on part 0. They can outlive
  * the motion that first created them. */
 if(profile==0x003f0000u&&w(payload+0x110)==UINT32_MAX)
  return view->model->part_count&&view->part==view->model->parts&&
    (player_step_up_row(record,0)||player_step_up_row(record,1));
 if(w(payload+0x18c)==0x00420000u&&!w(payload+0x110)&&!record[0x128]&&!record[0x136]){
  const uint32_t flags=w(record+4);
  const unsigned part=record[0xbe];
  if(part>=view->model->part_count||view->part!=view->model->parts+part)return 0;
  return (part==2&&record[0x133]==7&&(flags==0x00802000u||flags==0x00800000u))||
      (part==0&&record[0x133]==0x1a&&flags==0x00c00000u);
 }
 return view->model->part_count>27&&view->part==view->model->parts+27&&
    w(record+4)==0x00c00000u&&record[0xbe]==27&&!record[0x128]&&!record[0x133]&&!record[0x136]&&
    w(payload+0x18c)==0x003e0000u&&w(payload+0x110)==UINT32_MAX;
}

/* 26B1E8 can detach the OM before 306200 releases the attack trail.
 * The existing emitter still belongs to the same registered object.
 * New EST creation continues to require the hand attachment. */
static int released_swing_emitter(const gh_effect_emitter_view *v)
{
 const emitter_metadata *m=emitter_creator_record(v);
 if(!m||!m->initialized||!m->model||m->model->external_parent||m->model->external_owner||
    m->object.model!=m->model||!object_owner_live(&m->object)||!m->object.factory||
    !m->selector||w(m->selector->bytes+0x564)!=0x227)return 0;
 void *object=NULL;
 if(gh_room_object_lookup(m->object.pools,m->object.handle,GH_ROOM_OBJECT_OM,
      m->object.factory,&object)||!object)return 0;
 const gh_om_object *weapon=object;
 return weapon->registered&&weapon->runtime_created&&weapon->runtime_kind==0x363&&
    weapon->handle==m->object.handle&&m->actor==&weapon->view&&weapon->resource_manager&&weapon->resource.file_extent_known&&
    weapon->resource.file_extent<=weapon->resource.size&&m->source.owner==weapon->resource_manager&&
    m->source.generation==weapon->resource.source.generation&&
    !gh_game_objects_validate_source(weapon->resource_manager,&m->source,
       weapon->resource.bytes,weapon->resource.file_extent);
}

static int r601_shield_emitter_bound(const gh_effect_emitter_view *v)
{
  if (!v || !v->payload || v->payload_size != 0x260 || (w(v->payload + 0x18c) != 0x00930058 &&
      (w(v->payload+0x18c)!=(r203_shield_effect_row_index(v->creator,v->record)<<16|0x58u)||!r203_shield_effect_row_index(v->creator,v->record))) ||
      w(v->payload + 0x110) || !v->actor || v->selector != v->actor || !v->model || !v->part ||
      !r601_shield_effect_row(v->creator, v->record))
    return 0;
  const emitter_metadata *m = emitter_creator_record(v);
  return m && r601_shield_effect_live(&m->shield_wait) && m->provider_model == v->model &&
         m->shield_wait.model == v->model && v->actor == &m->shield_wait.factory->object.view &&
         v->record.bytes[0xbe] < v->model->part_count && v->part == v->model->parts + v->record.bytes[0xbe];
}

/*The EST belongs to the issued weapon, not the later living hand/C1.
 *Resolve the captured ENEMY_WEAPON registration before reading its resource. */
static int r204_issued_3b7_swing_emitter(const gh_effect_emitter_view *v)
{
  const emitter_metadata *issued = v ? emitter_creator_record(v) : NULL;
  if (!issued || !issued->initialized || !issued->r204_swing_factory || !issued->r204_swing_handle ||
      !v->model || v->model != issued->r204_swing_model || issued->model != v->model || !v->model->work ||
      (v->model->work->room != 0x204&&v->model->work->room != 0x301) || !v->model->pools || !v->payload || v->payload_size != 0x260 ||
      !v->record.bytes || v->record.size != 0x2f0 || v->model->part_count <= 3 ||
      v->part != v->model->parts + 3 || w(v->payload + 0x110) || (w(v->payload + 0x18c) & 65535u) != 0x58)
    return 0;
  const gh_enemy_weapon *factory = issued->r204_swing_factory;
  void *object = NULL;
  if (gh_room_object_lookup(v->model->pools, issued->r204_swing_handle, GH_ROOM_OBJECT_ENEMY_WEAPON,
                            factory, &object) ||
      object != &factory->object || factory->handle != issued->r204_swing_handle ||
      factory->kind != (v->model->work->room==0x301?0x368:0x3b7) || factory->bindings.pools != v->model->pools ||
      factory->bindings.work != v->model->work || v->actor != &factory->object.view ||
      v->model->root.bytes != v->actor->bytes || v->model->native_identity != v->model ||
      !v->model->bound || !v->model->ready || !v->model->parts_ready ||
      v->actor->original_vtable214 != 0x42aa98 ||
      h(v->actor->bytes + 0x2fe) != (v->model->work->room==0x301?0x368:0x3b7))
    return 0;
  if (!v->model->external_parent &&
      (v->model->external_owner || factory->loose_model != v->model || !factory->loose_source_handle))
    return 0;
  gh_object_view resource;
  if (!gh_registered_equipment_resource(factory, &resource))
    return 0;
  const gh_object_source_witness *a = &issued->r204_swing_source, *now = &resource.source;
  if (a->owner != now->owner || a->owner_identity != now->owner_identity ||
      a->generation != now->generation || a->kind != now->kind || a->bytes != now->bytes ||
      a->size != now->size)
    return 0;
  const unsigned index = w(v->payload + 0x18c) >> 16;
  if(v->model->work->room==0x301&&index!=0x79&&index!=0x7e&&index!=0x7c&&index!=0x81&&index!=0x7d&&index!=0x82)return 0;
  if(v->model->work->room==0x204&&(index==0x79||index==0x7e))return 0;
  for (unsigned i = 0; i < r101_weapon_est_count(index); i++)
    if(v->model->work->room==0x301?r301_368_est_row(index,v->record.bytes,i):
       r101_weapon_est_row(index,v->record.bytes,i))
      return 1;
  return 0;
}
int gh_effect_r101_weapon_emitter_is_bound(const gh_effect_emitter_view *v)
{
 if(r204_issued_3b7_swing_emitter(v))return 1;
 if(r506_37a_fx_emitter(v))return 1;
 if(r601_shield_emitter_bound(v))return 1;
 if(!v)return 0;
 const int16_t room=weapon_swing_room(v->actor,v->selector);
 if(!room||!v->model||!v->model->work||
    (room==REGISTERED_R702_OM361_SWING?v->model->work->room!=0x702:(room!=REGISTERED_EM02_SWING&&v->model->work->room!=room))||
    v->model->root.bytes!=v->actor->bytes||
    v->model->part_count<=3||v->part!=v->model->parts+3||
    !v->payload||v->payload_size!=0x260||
    !v->record.bytes||v->record.size!=0x2f0)return 0;
 if(room==0x102&&!v->model->external_parent){
  if(!released_swing_emitter(v))return 0;
 }else if(!weapon_effect_model(v->model,v->actor,v->selector)||
    (room==0x102&&v->model->external_parent->root.bytes!=v->selector->bytes))return 0;
 const uint32_t profile=w(v->payload+0x18c);
 const uint8_t *row=v->record.bytes;
 if((profile&0xffffu)!=0x58||w(v->payload+0x110))return 0;
 for(unsigned i=0;i<weapon_est_count(room,profile>>16);i++)
  if(r101_weapon_est_row(profile>>16,row,i))return 1;
 return 0;
}

static int em02_em03_attack_actor(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<0x644)return 0;
 const unsigned kind=w(actor->bytes+0x2fc)>>16;
 const unsigned stamp=w(actor->bytes+0x640)&0xffffu;
 const uint32_t dependency=w(actor->bytes+0x564);
 if(kind==0x204)return dependency==0x203&&(stamp==6||stamp==7)&&actor->size>0x1650&&
     actor->bytes[0x1650]==24&&actor->original_vtable214==0x4479c8;
 if(kind!=0x202)return 0;
 const int appearance0=actor->size>0x1650&&actor->original_vtable214==0x4479c8&&!actor->bytes[0x1650];
 const int side_em03=r101_side_em03_effect_actor(actor);
 const int side_em02=dependency==0x202&&stamp==0x27&&actor->size>0x1650&&
     actor->original_vtable214==0x4479c8&&actor->bytes[0x1650]==6;
 const int west_formation=actor->size>=0x16c8&&actor->original_vtable214==0x4479c8&&
     actor->bytes[0x1650]==2&&w(actor->bytes+0x16c4)==6&&((dependency==0x202&&stamp==4)||(dependency==0x203&&stamp==5));
 return side_em02||side_em03||west_formation||(dependency==0x203&&(stamp==19||((stamp==1||stamp==8)&&appearance0)))||
        (dependency==0x202&&appearance0&&
         (stamp==0x17||stamp==32||(stamp==0x19&&actor->size>=0x16c8&&w(actor->bytes+0x16c4)==2)));
}

/* The EM02 MD0 factory owns both the short and long EM27 attacks.
 * Current action and sample are dispatch conditions, not lifetime proofs. */
/* The northern EM27 and street carrier use the same short attacks
 * and EST trails. Keep the placement-specific Take and drops separate. */
int gh_effect_r101_em27_attack_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 /* 21A538 can dispatch the same authored short pair or 6B8 for either
  * gate guard. Other short-owner consumers still require stamp 9. */
 return gh_effect_registered_r101_em27_short_owner(model,actor)||
    (model&&model->work&&model->work->room==0x101&&
     (gh_enemy_entry_model_is_placed_em27(model)||gh_enemy_entry_model_is_r101_gate_guard(model)||
      gh_enemy_entry_model_is_r101_wave4(model))&&actor==&model->enemy_entry->object.view);
}

int gh_effect_registered_r101_em27_short_owner(const gh_actor_model *model,
 const gh_title_player_view *actor)
{
 if(!actor||!model||model->native_identity!=model||!model->work||model->work->room!=0x101||
    !gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 return actor==&entry->object.view&&actor->size>0x1650&&
    entry->request.object_kind==0x202&&entry->request.dependency_kind==0x200&&
    entry->request.dependency_flags==1&&!entry->request.flags&&
    entry->request.entry_number==9&&entry->request.appearance==4&&
    w(actor->bytes+0x564)==0x227&&actor->bytes[0x1650]==4&&
    entry->initialize.model.occurrence==0&&entry->resource.file_extent>=0x150;
}

static int r200_attack_owner(const gh_actor_model *model,const gh_title_player_view *actor,
    unsigned member)
{
 if(r607_attack_rows(member))return r607_attack_owner(model,actor);
 if((member==0x2b||member==0x2c||member==0x46||member==0x5a)&&
    (r205_carrier_trail_owner(model,actor)||r300_carrier_trail_owner(model,actor)))return 1;
 if((member==0x31||member==0x2b||member==0x2c||member==0x46||member==0x5a)&&
    r204_retained_trail_owner(model,actor,1))return 1;
 if((member==0x2b||member==0x2c||member==0x46||member==0x5a)&&model&&model->motion_owner&&
    gh_r702_plain_binding(&model->motion_owner->b)&&actor==&model->enemy_entry->object.view)return 1;

 /* The same registered EM27 owns the four-, six- and eleven-row attacks
  * even after its motion changes. */
 if((member==0x31||member==0x2c||member==0x2b||
     ((member==0x46||member==0x5a)&&(gh_enemy_entry_model_is_r103_balcony(model)||
       gh_effect_r101_em27_attack_owner(model,actor))))&&
    linked_md0_owner(model,actor))return 1;
 if((member==0x46||member==0x5a)&&registered_twin_effect_actor(model,actor))return 1;
 if(!model||!actor||!actor->bytes||actor->size<0x1978)return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 /* Actual registered EM00/MD0 uses the existing four/six-row attack
  * services. The original caller still owns its bound SEQ record. */
 if((member==0x2c||member==0x5a||member==0x2b||member==0x46)&&gh_enemy_entry_model_is_default_counter(model)&&
    entry->request.dependency_kind==0x200&&!entry->request.dependency_flags&&
    actor==&entry->object.view){
  gh_game_objects *holder=entry->resource_from_room?entry->b.room_objects:entry->b.global_objects;
  gh_object_view held;gh_bundle_entry md;
  return entry->resource.bytes&&entry->resource.file_extent_known&&
     entry->resource.file_extent<=entry->resource.size&&
     !gh_enemy_bundle_find(entry->resource.bytes,entry->resource.file_extent,"MD",entry->initialize.model.occurrence,&md)&&
     model->script.bytes==md.bytes&&model->script.size==md.size&&holder&&
     !gh_game_objects_find(holder,entry->request.object_kind,&held)&&held.bytes==entry->resource.bytes&&
     held.file_extent_known&&held.file_extent==entry->resource.file_extent&&held.file_extent<=held.size;
 }
 /* Registered EM02-resource dependencies202/203 share CORE58:2D part15.
  * The shared consumer below still verifies the exact EST rows and live slot,
  * serial, actor, model and part handle. No room or mutable AI identity is used. */
 if(member==0x2d&&gh_enemy_entry_model_is_registered(model)&&
    entry->request.object_kind==0x202&&
    (entry->request.dependency_kind==0x202||entry->request.dependency_kind==0x203)&&
    !(entry->request.dependency_flags&1u)&&actor==&entry->object.view){
  gh_game_objects *holder=entry->resource_from_room?entry->b.room_objects:entry->b.global_objects;
  gh_object_view held;
  return entry->resource.kind==0x202&&entry->resource.bytes&&entry->resource.file_extent_known&&
     entry->resource.file_extent&&entry->resource.file_extent<=entry->resource.size&&holder&&
     !gh_game_objects_find(holder,0x202,&held)&&held.bytes==entry->resource.bytes&&
     held.file_extent_known&&held.file_extent==entry->resource.file_extent&&held.file_extent<=held.size;
 }
 if(!entry||model!=&entry->initialize.model.model||model->native_identity!=model||
    !model->ready||!model->parts_ready||!entry->b.work||entry->b.work->room!=0x200||
    !entry->b.pools||model->work!=entry->b.work||model->pools!=entry->b.pools||!entry->handle||
    actor!=&entry->object.view||model->root.bytes!=actor->bytes||model->root.size!=actor->size||
    model->root.alias_f0!=actor->alias_f0||model->root.original_vtable214!=0x4479c8||
    w(actor->bytes+0x214)!=0x4479c8||entry->request.object_kind!=0x201||
    !gh_enemy201_is_r200_entry(&entry->request,0x200)||
    (w(actor->bytes+0x640)&0xffffu)!=entry->request.entry_number||
    (w(actor->bytes+0x2fc)>>16)!=0x201||
    entry->initialize.model.resource!=entry->resource.bytes||entry->resource.kind!=0x201||
    !entry->resource.bytes||!entry->resource.file_extent_known||
    entry->resource.file_extent>entry->resource.size)return 0;
 const unsigned authored=entry->request.dependency_kind;
 uint32_t expected=authored;
 if((entry->request.dependency_flags&1u)&&authored>=0x200&&authored<=0x202)expected+=0x27;
 if(w(actor->bytes+0x564)!=expected)return 0;
 if(authored==0x20c){if(member<0x68||member>0x6b)return 0;}
 else if(authored==0x202){if(member!=0x2d)return 0;}
 else if(authored==0x200||authored==0x201){
  if(!(entry->request.dependency_flags&1u)||
     (member!=0x2c&&member!=0x5a&&member!=0x2b&&member!=0x46&&
      !(member==0x31&&expected==0x227)))return 0;
 }else return 0;
 unsigned occurrence;
 if(gh_enemy_model_occurrence_002ddea0(0x201,authored,&occurrence)||
    entry->initialize.model.occurrence!=occurrence)return 0;
 gh_game_objects *holder=entry->resource_from_room?entry->b.room_objects:entry->b.global_objects;
 gh_object_view held;
 if(!holder||gh_game_objects_find(holder,entry->request.object_kind,&held)||
    held.bytes!=entry->resource.bytes||!held.file_extent_known||
    held.file_extent!=entry->resource.file_extent||held.file_extent>held.size)return 0;
 void *registered=NULL;
 return !gh_room_object_lookup(entry->b.pools,entry->handle,GH_ROOM_OBJECT_ENEMY,entry,&registered)&&
    registered==&entry->object;
}

/* These kind202/20A placements use EM02 MD occurrence2.
 * Keep registration independent of mutable action/phase for live effects. */
static int r100_slide_owner(const gh_actor_model *model,const gh_title_player_view *actor,
    unsigned member)
{
 const int r102=r102_slide_actor(actor),north=r101_slide_actor(actor);
 if(!r103_em0a_slide_rows(member)||(!r100_slide_actor(actor)&&!r102&&!north)||!model)return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 if(!entry||model!=&entry->initialize.model.model||model->native_identity!=model||
    !model->ready||!model->parts_ready||!entry->b.work||entry->b.work->room!=(north?0x101:r102?0x102:0x100)||
    !entry->b.pools||model->work!=entry->b.work||model->pools!=entry->b.pools||!entry->handle||
    actor!=&entry->object.view||model->root.bytes!=actor->bytes||model->root.size!=actor->size||
    model->root.alias_f0!=actor->alias_f0||model->root.original_vtable214!=0x4479c8||
    entry->request.object_kind!=0x202||entry->request.dependency_kind!=0x20a||
    (!north&&entry->request.entry_number!=(unsigned)(r102?2:0))||entry->request.dependency_flags||
    (north&&!gh_enemy_entry_model_is_r101_slide_owner(model))||
    (r102&&(entry->request.appearance!=5||!gh_enemy_entry_model_is_registered(model)))||
    entry->initialize.model.resource!=entry->resource.bytes||entry->resource.kind!=0x202||
    !entry->resource.bytes||!entry->resource.file_extent_known||
    entry->resource.file_extent>entry->resource.size||entry->initialize.model.occurrence!=2)return 0;
 gh_bundle_entry md;
 if(gh_enemy_bundle_find(entry->resource.bytes,entry->resource.file_extent,"MD",2,&md)||
    model->script.bytes!=md.bytes||model->script.size!=md.size)return 0;
 gh_game_objects *holder=entry->resource_from_room?entry->b.room_objects:entry->b.global_objects;
 gh_object_view held;
 if(!holder||gh_game_objects_find(holder,0x202,&held)||held.bytes!=entry->resource.bytes||
    !held.file_extent_known||held.file_extent!=entry->resource.file_extent||held.file_extent>held.size)return 0;
 void *registered=NULL;
 return !gh_room_object_lookup(entry->b.pools,entry->handle,GH_ROOM_OBJECT_ENEMY,entry,&registered)&&
    registered==&entry->object;
}

/* Shared authored EM0A attacks. Authenticate the actual factory/resource owner,
 * independently of room placement and mutable action fields. */
static int registered_enemy_effect_owner(const gh_actor_model *model,
 const gh_title_player_view *actor,uint32_t dependency,unsigned occurrence,size_t extent)
{
 if(!model||!actor||!actor->bytes||actor->size<0x1898||
    w(actor->bytes+0x564)!=dependency||!gh_enemy_entry_model_is_registered(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 if(actor!=&entry->object.view||entry->request.object_kind!=0x202||
    entry->request.dependency_kind!=dependency||entry->request.dependency_flags||
    (w(actor->bytes+0x2fc)>>16)!=0x202||
    entry->initialize.model.occurrence!=occurrence||entry->resource.kind!=0x202||
    !entry->resource.bytes||!entry->resource.file_extent_known||
    entry->resource.file_extent<extent||entry->resource.file_extent>entry->resource.size||
    entry->initialize.model.resource!=entry->resource.bytes)return 0;
 gh_bundle_entry md;
 if(gh_enemy_bundle_find(entry->resource.bytes,entry->resource.file_extent,"MD",occurrence,&md)||
    model->script.bytes!=md.bytes||model->script.size!=md.size)return 0;
 gh_game_objects *holder=entry->resource_from_room?entry->b.room_objects:entry->b.global_objects;
 gh_object_view held;
 return holder&&!gh_game_objects_find(holder,0x202,&held)&&held.bytes==entry->resource.bytes&&
    held.file_extent_known&&held.file_extent==entry->resource.file_extent&&held.file_extent<=held.size;
}

static int registered_em0a_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 return (model&&model->motion_owner&&gh_r702_md2_binding(&model->motion_owner->b)&&
    actor==&model->enemy_entry->object.view)||registered_enemy_effect_owner(model,actor,0x20a,2,0x8e0);
}

static int registered_em00_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 return registered_enemy_effect_owner(model,actor,0x200,0,0x570);
}

static int registered_md1_recoil_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 return registered_enemy_effect_owner(model,actor,0x203,1,0x570);
}

int gh_effect_registered_em0a_melee_owner(const gh_actor_model *model,
 const gh_title_player_view *actor,unsigned member)
{
  /* EM78's21D420 issues the same original CORE58:1E/22 and20/24
  * MD2 groups. Capture the registered source without tying survivors to C1. */
  return (member == 0x1d || member == 0x1e) &&
         ((model&&model->motion_owner&&gh_r300_245_resource(&model->motion_owner->b)&&
           actor==&model->enemy_entry->object.view) || registered_em0a_owner(model, actor) || (member == 0x1e && gh_enemy_r303_em78_wait_model(model) &&
                                                  actor == &model->enemy_entry->object.view));
}

/* A live child may outlast the sequence that emitted it. Validate the
 * published MD2 resource here. At dispatch also require the issued 8CC or 8E4 call. */
static int registered_em0a_trail_owner(const gh_actor_model *model,
 const gh_title_player_view *actor,unsigned member)
{
  /* Published CORE rows keep the registered physical EM0B/MD2 owner
   * through subsequent AI and HP changes. Birth still matches the exact
   * issued 8D8/8CC/8E4 SEQ and original flags in the Move record path. */
  if ((member == 0x20 || member == 0x22 || member == 0x24 || member == 0x26) && model &&
      model->motion_owner && gh_r300_245_resource(&model->motion_owner->b) &&
      actor == &model->enemy_entry->object.view)
    return 1;
  if((member==0x20||member==0x22||member==0x24)&&gh_enemy_r303_em78_wait_model(model)&&
     actor==&model->enemy_entry->object.view)return 1;
  /*EM1E MD4 executes the same21CD78 track and real58 EST members. */
  if ((member == 0x20 || member == 0x22 || member == 0x24 || member == 0x26) && model &&
      model->motion_owner && gh_r702_md2_binding(&model->motion_owner->b) &&
      actor == &model->enemy_entry->object.view)
    return 1;
  if (member == 0x26)
    return registered_enemy_effect_owner(model, actor, 0x20a, 2, 0x8e4) &&
           gh_enemy_entry_model_is_r101_slide_owner(model);
  if (member == 0x22 || member == 0x24)
    return registered_enemy_effect_owner(model, actor, 0x20a, 2, 0x8f0) &&
           gh_enemy_entry_model_is_r101_slide_owner(model);
  if (member == 0x20)
    return registered_enemy_effect_owner(model, actor, 0x20a, 2, 0x8ec);
  return gh_effect_registered_em0a_melee_owner(model, actor, member);
}

static int registered_arena_em0a(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!model||!model->work||model->work->room!=0x103||!r103_em0a_effect_actor(actor)||
    actor->size<0x1898||!gh_enemy_entry_model_has_registered_resource(model))return 0;
 const gh_enemy_entry *entry=model->enemy_entry;
 return actor==&entry->object.view&&entry->request.dependency_kind==0x20a&&
    gh_enemy204_is_r103_entry(&entry->request,model->work->room)&&
    entry->initialize.model.occurrence==2&&entry->resource.file_extent>=0x974;
}

const uint8_t *gh_effect_registered_em0a_timed_record(const gh_actor_model *model,
 const gh_title_player_view *actor)
{
 if((!registered_arena_em0a(model,actor)&&!registered_em0a_trail_owner(model,actor,0x20))||
    w(actor->bytes+0x2f4)!=0x00011500u||actor->bytes[0x17c3]>1)return NULL;
 /* Row 8E4+4 emits 20. Rank five uses a distinct SEQ and EST at +8. */
 const uint8_t *record=own_attack_record(model,0x8e4,10,0x20);
 if(!record&&registered_em0a_trail_owner(model,actor,0x24))
    record=own_attack_record(model,0x8e4,10,0x24);
 /* 8CC/8D4 issues 58:22 at frame zero. Only part 16 is attached. */
 if(!record&&registered_em0a_trail_owner(model,actor,0x22))
    record=own_attack_record(model,0x8cc,10,0x22);
 /* 8D8/8E0 publishes 58:26 on frame one with flags 3. */
 if(!record&&registered_em0a_trail_owner(model,actor,0x26))
    record=own_attack_record(model,0x8d8,10,0x26);
 return record&&!record[6]&&!record[11]?record:NULL;
}

int gh_effect_registered_em0a_charge_owner(const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(r103_em0a_effect_actor(actor))return registered_arena_em0a(model,actor);
 return registered_em0a_owner(model,actor)&&model->enemy_entry->resource.file_extent>=0x974;
}

static int registered_em0a_charge_request(const gh_actor_model *model,const gh_effect_create_request *r)
{
 if(!r||r->bank!=0x58||r->selector!=-1)return 0;
 if(r202_charge_effect_request(model,r))return 1;
 if(r->index==0x1c&&r->mode==-1&&model&&model->motion_owner&&
    gh_actor_motion_r203_charge_owner(&model->motion_owner->b)&&model->enemy_entry&&r->actor==&model->enemy_entry->object.view){
  const gh_actor_motion*t=model->motion_owner;
  const uint8_t*a=r->actor->bytes;
  const size_t row=a[0x2f6]==4?0x96c:0x1e2c;
  return (w(a+0x2f4)==0x41b00||w(a+0x2f4)==0x61b00)&&
    t&&t->b.model==model&&gh_actor_motion_r203_charge_owner(&t->b)&&
    gh_actor_motion_matches_enemy_call(model->enemy_entry,t,2,1,0)&&
    t->blend_frames==3&&!t->start_frame_bits&&t->flags==(a[0x17c3]?2:0)&&
    row+8<=t->b.resource_bytes&&t->motion.offset==w(t->b.resource+row)&&
    t->sequence_offset==w(t->b.resource+row+4);
 }
 if(!gh_effect_registered_em0a_charge_owner(model,r->actor))return 0;
 const uint8_t *p=r->actor->bytes;
 if((w(p+0x2f4)&0xffffu)!=0x1a00||p[0x2f7]||p[0x17c3]||w(p+0x6ec))return 0;
 return (r->index==0x1a&&((r->mode==-1&&!p[0x2f6])||(!r->mode&&p[0x2f6]<=1)))||
    ((r->index==0x1b||r->index==0x23)&&!r->mode&&p[0x2f6]==3)||
    (r->index==0x1c&&r->mode==-1&&p[0x2f6]==4);
}

static int registered_em0a_charge_row(const gh_game_effects *owner,gh_effect_view record,unsigned member)
{
 if(member==0x23)return record.size==0x2f0&&gh_effect_r102_charge_shake_row(owner,record.bytes);
 if(member!=0x1a&&member!=0x1b&&member!=0x1c)return 0;
 gh_effect_view est;
 return record.bytes&&record.size==0x2f0&&!lookup_est(owner,0x58,member,&est)&&
    est.bytes&&est.size>=16+0x2f0&&w(est.bytes+4)==1&&record.bytes==est.bytes+16&&
    w(record.bytes)==0x1e3e8010u&&w(record.bytes+4)==0x00c00000u&&
    !record.bytes[0xbe]&&!record.bytes[0x128]&&record.bytes[0x133]==0x1a&&!record.bytes[0x136];
}

static int registered_em0a_melee_row(const gh_game_effects *owner,gh_effect_view record,unsigned member)
{
 gh_effect_view est;
 const unsigned count=em0a_melee_rows(member);
 if(!count||!record.bytes||record.size!=0x2f0||lookup_est(owner,0x58,member,&est)||
    !est.bytes||est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 static const uint8_t parts[]={16,16,10,10,0,0},types[]={9,0x12,9,0x12,0,0};
 for(unsigned i=0;i<count;i++)if(record.bytes==est.bytes+16+i*0x2f0)
  return record.bytes[0xbe]==parts[i]&&record.bytes[0x133]==types[i]&&
      em0a_attack_effect_row(record.bytes,member);
 return 0;
}

static int r100_slide_row(const gh_game_effects *owner,unsigned member,gh_effect_view record)
{
 gh_effect_view est;const unsigned count=r103_em0a_slide_rows(member);
 if(!count||!record.bytes||record.size!=0x2f0||lookup_est(owner,0x58,member,&est)||
    !est.bytes||est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 for(unsigned i=0;i<count;i++)if(record.bytes==est.bytes+16+i*0x2f0)
  return r103_em0a_slide_row(record.bytes,member,i);
 return 0;
}

static int r100_slide_source_bound(const gh_game_effects *owner,const gh_effect_emitter_view *v)
{
 if(!owner||!owner->native||owner->native->owner!=owner||!v||!v->initialized||
    !v->payload||v->payload_size!=0x260||v->actor!=v->selector||
    (w(v->payload+0x18c)&0xffffu)!=0x58||w(v->payload+0x110)||v->payload[0x1ec]!=0xff)return 0;
 const uintptr_t base=(uintptr_t)owner->native->emitters,at=(uintptr_t)v->payload;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u),member=w(v->payload+0x18c)>>16;
 const emitter_metadata *m=owner->native->slots+slot;
 return m->associated&&!m->quiesced&&m->initialized&&m->serial==v->serial&&
    m->actor==v->actor&&m->selector==v->selector&&m->record==v->record.bytes&&
    r100_slide_owner(m->provider_model,v->actor,member)&&r100_slide_row(owner,member,v->record)&&
    (w(owner->native->emitters+0x26000+(slot>>5)*4)&(0x80000000u>>(slot&31)));
}

static int r100_slide_esp_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(!owner||!owner->native||owner->native->owner!=owner||!v||!v->payload||
    v->payload_size!=0x400||(!r100_slide_actor(v->actor)&&!r102_slide_actor(v->actor)&&!r101_slide_actor(v->actor))||v->actor!=v->selector||
    !v->record.bytes||v->record.size!=0x2f0||v->type!=v->record.bytes[0x133])return 0;
 const uintptr_t base=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata *m=owner->native->esps+slot;
 if(!m->associated||m->quiesced||!m->r100_slide_member||m->serial!=v->serial||
    m->actor!=v->actor||m->selector!=v->selector||m->record.bytes!=v->record.bytes||
    m->type!=v->type||!(w(owner->native->esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31))))return 0;
 /* Retain authenticated allocation provenance across emitter reuse. No new
  * model/part is fabricated for the original part-1 camera or detached ESP. */
 if(m->initialized&&w(v->payload+0x23a)!=((uint32_t)m->r100_slide_member<<16|0x58u))return 0;
 return r100_slide_row(owner,m->r100_slide_member,v->record);
}
static unsigned r200_attack_rows(unsigned member)
{
 if(r607_attack_rows(member))return r607_attack_rows(member);
 if(member==0x2d||member==0x2c||member==0x5a)return 4;
 if(member==0x2b||member==0x46)return 6;
 if(member>=0x68&&member<=0x6b)return 3;
 return member==0x31?11:0;
}
static int r200_attack_row(const gh_game_effects *owner,unsigned member,gh_effect_view record)
{
 if(r607_attack_rows(member))return r607_attack_row(owner,member,record);
 gh_effect_view est;const unsigned count=r200_attack_rows(member);
 if(!count||!record.bytes||record.size!=0x2f0||lookup_est(owner,0x58,member,&est)||
    !est.bytes||est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 for(unsigned i=0;i<count;i++)if(record.bytes==est.bytes+16+i*0x2f0){
  const uint8_t *r=record.bytes;
  if(r[0x128]||r[0x136])return 0;
  if(member>=0x68&&member<=0x6b){
   /* Original EM0C occurrence2: two actual ESP24 rows on part31,
    * then the part10 ESP12. Child execution stays with its real provider. */
   return r[0xbe]==(i<2?31:10)&&r[0x133]==(i<2?0x24:0x12)&&
      w(r)==(i==0?0x1e1ea010u:i==1?0x1e1e8010u:0x1efe8010u)&&
      w(r+4)==(i<2?0x00800000u:0x00c00000u);
  }
  if(member==0x2d)return r[0xbe]==15&&r[0x133]==((i==0||i==3)?0x12:9)&&
      w(r+4)==((i==0||i==3)?0x00c00000u:0x00e01000u);
  if(member==0x2c||member==0x5a){
   static const uint8_t parts[]={10,0,25,21},types[]={0x12,9,0x1a,0x1a};
   return r[0xbe]==parts[i]&&r[0x133]==types[i]&&w(r)==(i?0x1e3e8010u:0x1efe8010u)&&
      w(r+4)==(i==1?0x00e01000u:0x00c00000u);
  }
  if(member==0x2b||member==0x46){
   static const uint8_t parts[]={25,24,21,20,24,21},types[]={0x12,0x20,0x12,0x20,0x1a,0x1a};
   return r[0xbe]==parts[i]&&r[0x133]==types[i]&&wide_strike_effect_row(r);
  }
  static const uint8_t parts[]={16,15,9,9,0,0,0,0,0,0,0};
  static const uint8_t types[]={0x12,9,0x12,9,9,9,0x12,0,0x1a,0,0x1a};
  return r[0xbe]==parts[i]&&r[0x133]==types[i]&&
      w(r)==((i==1||i==3||i==4||i==5)?0x1e3e8010u:0x1efe8010u)&&
      w(r+4)==((i==1||i==3||i==4||i==5)?0x00e00000u:(i==8||i==10)?0x00800000u:0x00c00000u);
 }
 return 0;
}
#include "game_effect_r200_event_retire.inc"

int gh_effect_r200_attack_emitter_is_bound(const gh_game_effects *owner,
 const gh_effect_emitter_view *v)
{
 if(v&&v->payload&&v->payload_size==0x260&&(w(v->payload+0x18c)&65535u)==0xc8)
  return r603_c8_emitter(owner,v);
 if(!owner||!owner->native||owner->native->owner!=owner||!v||!v->initialized||
    !v->payload||v->payload_size!=0x260||v->actor!=v->selector||
    !v->record.bytes||v->record.size!=0x2f0||(w(v->payload+0x18c)&0xffffu)!=0x58||
    w(v->payload+0x110)||v->payload[0x1ec]!=0xff)return 0;
 const unsigned member=w(v->payload+0x18c)>>16,part=v->record.bytes[0xbe];
 /* The 6B8 attack on the street can still have active emitters when
  * 290770 hands the room to the event. This check applies only to
  * already issued slots, never a request to start another attack. */
 const int marked=(member==0x31&&v->model&&v->model->work&&v->model->work->room==0x101&&
    gh_enemy_entry_model_is_marked_em27(v->model)&&v->actor==&v->model->enemy_entry->object.view)||
    r200_marked_attack_owner(v->model,v->actor,member);
 if((!marked&&!r200_attack_owner(v->model,v->actor,member))||part>=v->model->part_count||
    v->part!=v->model->parts+part||!r200_attack_row(owner,member,v->record))return 0;
 const uintptr_t start=(uintptr_t)owner->native->emitters,at=(uintptr_t)v->payload;
 if(at<start||at-start>=256u*0x260u||(at-start)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-start)/0x260u);
 const emitter_metadata *m=owner->native->slots+slot;
 return m->associated&&!m->quiesced&&m->initialized&&m->serial==v->serial&&
    m->actor==v->actor&&m->selector==v->selector&&m->model==v->model&&
    m->record==v->record.bytes&&m->part_index==part&&m->part_handle==v->part->handle&&
    (w(owner->native->emitters+0x26000+(slot>>5)*4)&(0x80000000u>>(slot&31)));
}
/* A typed slot must not fall back to a legacy profile after an identity
 * check fails (in particular, a stale or changed ESP serial). */
static int r200_attack_esp_claimed(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(!owner||!owner->native||owner->native->owner!=owner||!v||!v->payload)return 0;
 const uintptr_t start=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
 if(at<start||at-start>=1024u*0x400u||(at-start)%0x400u)return 0;
 return owner->native->esps[(at-start)/0x400u].r200_attack_member!=0;
}
static int r200_attack_esp_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(!owner||!owner->native||owner->native->owner!=owner||!v||!v->payload||
    v->payload_size!=0x400||!v->record.bytes||v->record.size!=0x2f0||
    v->type!=v->record.bytes[0x133])return 0;
 const uintptr_t start=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
 if(at<start||at-start>=1024u*0x400u||(at-start)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-start)/0x400u);
 const esp_metadata *m=owner->native->esps+slot;
 if(!m->associated||m->quiesced||!m->r200_attack_member||m->serial!=v->serial||
    m->actor!=v->actor||m->selector!=v->selector||m->record.bytes!=v->record.bytes||
    m->type!=v->type||!(w(owner->native->esp+0x100000+(slot>>5)*4)&
      (0x80000000u>>(slot&31))))return 0;
 /* 23A is written later by original3013B8. The allocating emitter's
  * authenticated member is already known and survives emitter recycling. */
 if(m->initialized&&w(v->payload+0x23a)!=((uint32_t)m->r200_attack_member<<16|0x58u))return 0;
 return r200_attack_row(owner,m->r200_attack_member,v->record);
}

int gh_effect_r200_attack_esp_is_bound(const gh_game_effects *owner,const gh_effect_esp_view *view)
{
 const int r603=r603_c8_esp(owner,view);if(r603>=0)return r603;
 return r200_attack_esp_bound(owner,view);
}

int gh_effect_stamp19_attack_part_is_bound(const gh_effect_emitter_view *v)
{
 if(!v||!em02_em03_attack_actor(v->actor)||!v->model)return 0;
 /* The original EM02 and EM03 use 58:2D on part 15. */
 const unsigned stamp=w(v->actor->bytes+0x640)&0xffffu;
 int16_t room=0x102;
 if(stamp==1)room=0x105;
 else if(stamp==4||stamp==5||(stamp==32&&!r101_side_em03_effect_actor(v->actor)))room=0x100;
 else if(stamp==6||stamp==7)room=0x103;
 else if(stamp==0x20||stamp==0x27||stamp==0x28)room=0x101;
 if(stamp!=19&&(!v->model->work||v->model->work->room!=room))return 0;
 return v->selector==v->actor&&
        v->model->root.bytes==v->actor->bytes&&v->model->part_count>15&&
        v->part==v->model->parts+15&&v->record.bytes&&v->record.size==0x2f0&&
        v->payload&&v->payload_size==0x260&&w(v->payload+0x18c)==0x002d0058u&&
        v->record.bytes[0xbe]==15&&
        !v->record.bytes[0x128]&&!v->record.bytes[0x136]&&
        (v->record.bytes[0x133]==0x12||v->record.bytes[0x133]==9)&&
        !w(v->payload+0x110)&&v->payload[0x1ec]==0xff;
}

int gh_effect_slide_camera_emitter_is_bound(const gh_game_effects *owner,const gh_effect_emitter_view *v)
{
 /* 303A30 retains the selector for part -1. The source slot still owns the
  * registered provider model, even though there is no matrix-bearing part. */
 return v&&v->payload&&v->payload_size==0x260&&v->initialized&&
    v->actor==v->selector&&!v->model&&!v->part&&
    v->record.bytes&&v->record.size==0x2f0&&!w(v->payload+0x110)&&v->payload[0x1ec]==0xff&&
    w(v->payload+0x18c)==0x00180058u&&
    (r103_em0a_effect_actor(v->actor)||r100_slide_actor(v->actor)||r100_slide_source_bound(owner,v))&&
    r103_em0a_slide_row(v->record.bytes,0x18,0);
}

int gh_effect_r103_slide_camera_emitter_is_bound(const gh_effect_emitter_view *v)
{
 return gh_effect_slide_camera_emitter_is_bound(NULL,v);
}

/* A shield trail can outlive selector 48. Validate the still-registered
 * carrier and its retained source without depending on the next C1. */
static int r803_shield_trail_live(const gh_actor_model *m, const gh_title_player_view *a, unsigned member)
{
  const gh_enemy_entry *e = m->enemy_entry;
  if(member==0xfb&&e&&m->motion_owner&&a&&a->bytes==m->root.bytes&&a==&e->object.view&&
     gh_enemy_entry_model_has_registered_resource(m)&&
     (gh_r702_em25_binding(&m->motion_owner->b)||gh_r702_em24_binding(&m->motion_owner->b)||gh_r605_em11_binding(&m->motion_owner->b)))return 1;
  /*The same original EM1C carrier publishes58:66 from114C/1150
   *as well as58:91/92 from1194. Birth already captures the exact SEQ,
   *EST row, native part and resource epoch; retain all three until release. */
  /*FB is the exact explicit-part-zero58:2 rear dust. Birth certifies
   *10DC's authored frame19 record; keep its captured owner/epoch and row
   *through emitter/ESP rebind and retirement after the actor changes C1. */
  return (member == 0xfb || member == 0x66 || member == 0x91 || member == 0x92) && e && e->b.work &&
         e->b.work->room == 0x803 && m->work == e->b.work && a->bytes && a->bytes == m->root.bytes &&
         a->size == m->root.size && m->root.size >= 0x1978 && e->object.view.bytes == a->bytes &&
         m->native_identity == m && gh_enemy_entry_model_has_registered_resource(m) &&
         gh_enemy_mixed_matches_runtime(&e->request, 0x803, 0x21c) && h(a->bytes + 0x640) == 2 &&
         a->bytes[0x1650] == 35 && w(a->bytes + 0x564) == 0x21c && (w(a->bytes + 0x2fc) >> 16) == 0x244;
}
static int r203_evade_captured_owner(const burst_owner *b, const gh_object_source_witness *s,
                                     const gh_actor_model *m, const gh_title_player_view *a,
                                     unsigned member)
{
 if(!b->pools||!b->entry||!b->handle||!m||!a||!s->owner)return 0;void*object=NULL;
 if(gh_room_object_lookup(b->pools,b->handle,GH_ROOM_OBJECT_ENEMY,b->entry,&object)||object!=&b->entry->object)return 0;
 return m == &b->entry->initialize.model.model && m->enemy_entry == b->entry &&
        b->entry->handle == b->handle &&
        (((member==0x6f||member==0x54)&&gh_r700_em24_issued_effect_owner(m,a)) ||
         (member == 0x6c && m->motion_owner && gh_r702_md2_binding(&m->motion_owner->b) &&
          a == &m->enemy_entry->object.view) ||
         ((member == 0xba || member == 0xbb) && m->motion_owner && a == &b->entry->object.view &&
          gh_r701_melee_resource(&m->motion_owner->b, 0x216)) ||
         /* PL00 may interrupt the EM17 strike and flip its mirror bit
          * before 306200 stops the issued trail. Keep the captured
          * slot, model, parts and resource proof through that C1 change. */
         (member == 0x2d && m->motion_owner && a == &b->entry->object.view &&
          (w(a->bytes + 0x564) == 0x202 || w(a->bytes + 0x564) == 0x203 || w(a->bytes + 0x564) == 0x216) &&
          gh_r501_em17_resource(&m->motion_owner->b)) ||
         r701_sequence_captured_owner(m, a, member) ||
         ((member == 0x2c || member == 0x5a) && m->work && m->work->room == 0x402 &&
          a == &b->entry->object.view && gh_r402_short_lender(m)) ||
         (((member >= 0xfc && member <= 0xff) || (member >= 0x68 && member <= 0x6b)) &&
          r805_effect_owner(m, a)) ||
         (member>=0x68&&member<=0x6b&&r301_em0c_effect_owner(m,a)) ||
         r803_shield_trail_live(m, a, member) || r203_evade_owner(m, a) || r203_em08_effect_owner(m, a) ||
         gh_r202_escort_model(m, a) ||
         ((member==0x55||member==0x58||member==0x6e)&&m->motion_owner&&a==&b->entry->object.view&&
          gh_r700_em24_recovery_resource(&m->motion_owner->b,1)) ||
         (m->motion_owner && a->bytes == m->root.bytes &&
          gh_actor_motion_r203_em1c_binding(&m->motion_owner->b))) &&
        !gh_game_objects_validate_source(s->owner, s, b->entry->resource.bytes,
                                         b->entry->resource.file_extent) &&
        s->generation == b->entry->resource.source.generation;
}
static int r203_evade_emitter_bound(const gh_effect_emitter_view*v)
{
 const emitter_metadata*m=emitter_creator_record(v);
 if (!m || !m->r203_evade_member || !v->initialized || v->actor != v->selector ||
     !r203_evade_captured_owner(&m->r203_owner, &m->source, m->provider_model, v->actor,
                                m->r203_evade_member) ||
     v->model != m->provider_model || !v->part ||
     w(v->payload + 0x18c) != ((uint32_t)r203_sequence_index(m->r203_evade_member) << 16 |
                               r203_sequence_bank(m->r203_evade_member)) ||
     w(v->payload + 0x110) != ((m->r203_evade_member == 0xfb || m->r203_evade_member == 0x5b) ? UINT32_MAX : 0u) ||
     /*306900 stores the explicit root override0; normal SEQ attachments
   *retain FF. The FB birth still requires its original part0 EST,
   *captured model/part handle, native serial and resource generation. */
     v->payload[0x1ec] != (m->r203_evade_member == 0xfb ? 0 : 0xff) ||
     !r203_evade_row(v->creator, m->r203_evade_member, v->record))
   return 0;
 const gh_actor_part*part=NULL;return !gh_actor_model_part_at(v->model,m->part_index,&part)&&part==v->part&&part->handle==m->part_handle&&m->part_index==v->record.bytes[0xbe];
}
static int r203_evade_esp_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||!v->record.bytes||v->record.size!=0x2f0)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 return m->associated&&!m->quiesced&&m->r203_evade_member&&m->serial==v->serial&&m->actor==v->actor&&m->selector==v->selector&&v->actor==v->selector&&
  m->record.bytes==v->record.bytes&&m->type==v->type&&v->type==v->record.bytes[0x133]&&
  (!m->initialized||w(v->payload+0x23a)==((uint32_t)r203_sequence_index(m->r203_evade_member)<<16|r203_sequence_bank(m->r203_evade_member)))&&
  (!v->creator_identity||v->creator_identity==e->native->identity)&&
  (w(e->native->esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31)))&&
  r203_evade_captured_owner(&m->r203_owner,&m->source,m->heat_model,v->actor,m->r203_evade_member)&&r203_evade_row(e,m->r203_evade_member,v->record);
}

int gh_effect_em00_attack_emitter_is_bound(const gh_effect_emitter_view *v)
{
 if(r703_attack_emitter_bound(v))return 1;
 if(v&&v->creator&&v->record.bytes&&r203_evade_emitter_bound(v))return 1;
 if(!v||!v->payload||v->payload_size!=0x260||!v->initialized||
    !v->actor||v->actor!=v->selector||
    !v->model||v->model->root.bytes!=v->actor->bytes||
    !v->record.bytes||v->record.size!=0x2f0||v->record.bytes[0x128]||v->record.bytes[0x136]||
    w(v->payload+0x110)||v->payload[0x1ec]!=0xff)return 0;
 if(em27_attack_actor(v->actor)&&(!v->model->work||v->model->work->room!=0x105))return 0;
 const uint32_t profile=w(v->payload+0x18c);
 if(profile==0x00660058u){
  const unsigned part=v->record.bytes[0xbe];
  if(!strike_trail_owner(v->model,v->actor)||
     part>=v->model->part_count||v->part!=v->model->parts+part)return 0;
  for(unsigned i=0;i<4;++i)if(r200_em1a_melee_row(v->record.bytes,i))return 1;
  return 0;
 }
 if(profile==0x00290058u)
  return ((v->model->work&&v->model->work->room==0x100&&r100_em02_capture_actor(v->actor))||
     em02_capture_owner(v->model,v->actor))&&
     r100_em02_capture_row(v->record.bytes)&&v->model->part_count>25&&v->part==v->model->parts+25;
 if(profile==0x005c0058u){
  const unsigned part=v->record.bytes[0xbe];
  if(!v->model->work||!((v->model->work->room==0x101&&em0f_route_effect_room(v->actor)==0x101)||
     r603_short_carrier(v->model,v->actor))||
     part>=v->model->part_count||v->part!=v->model->parts+part)return 0;
  if (r603_short_carrier(v->model, v->actor)) {
    const gh_game_effects *e = v->creator;
    if (!e || !e->native)
      return 0;
    const uintptr_t begin = (uintptr_t)e->native->emitters, at = (uintptr_t)v->payload;
    if (at < begin || at - begin >= 256u * 0x260u || (at - begin) % 0x260u)
      return 0;
    const emitter_metadata *m = e->native->slots + (at - begin) / 0x260u;
    if (!m->associated || m->quiesced || !m->initialized || m->serial != v->serial ||
        m->model != v->model || m->provider_model != v->model || m->actor != v->actor ||
        m->selector != v->selector || m->record != v->record.bytes || m->part_index != part ||
        m->part_handle != v->part->handle || !r603_c8_source_live(v->model, &m->source))
      return 0;
  }
  for(unsigned i=0;i<6;i++)
   if(em0f_short_strike_row(v->record.bytes,i))return 1;
  return 0;
 }
 if(profile==0x00500058u||profile==0x00140058u)
  return v->model->work&&v->model->work->room==0x103&&r103_paired_kick_actor(v->actor)&&
     v->model->part_count&&v->part==v->model->parts&&r103_paired_kick_row(v->record.bytes,profile>>16);
 const unsigned pincer_group=profile>>16;
 const unsigned pincer_rows=(profile&0xffffu)==0x58?r103_pincer_effect_rows(pincer_group):0;
 if(pincer_rows){
  const unsigned part=v->record.bytes[0xbe];
  if(!r103_pincer_boss(v->actor)||!v->model->work||v->model->work->room!=0x103||
     part>=v->model->part_count||v->part!=v->model->parts+part)return 0;
  for(unsigned i=0;i<pincer_rows;i++)
   if(r103_pincer_effect_row(v->record.bytes,pincer_group,i))return 1;
  return 0;
 }
 if(profile==0x002b0058u||profile==0x00460058u){
  const unsigned part=v->record.bytes[0xbe];
  const int16_t room=stage2_md0_retained_trail_owner(v->model,v->actor)?v->model->work->room:
      wide_strike_effect_room(v->actor,profile>>16);
  return room&&v->model->work&&v->model->work->room==room&&
         wide_strike_effect_row(v->record.bytes)&&part<v->model->part_count&&
         v->part==v->model->parts+part;
 }
 const unsigned slide_group=profile>>16;
 const unsigned slide_rows=(profile&0xffffu)==0x58?r103_em0a_slide_rows(slide_group):0;
 if(slide_rows){
  const unsigned part=v->record.bytes[0xbe];
  if(!((v->model->work&&v->model->work->room==0x103&&r103_em0a_effect_actor(v->actor)&&
        slide_group!=0x1f&&slide_group!=0x17)||r100_slide_owner(v->model,v->actor,slide_group))||
     part>=v->model->part_count||v->part!=v->model->parts+part)return 0;
  for(unsigned i=0;i<slide_rows;i++)if(r103_em0a_slide_row(v->record.bytes,slide_group,i))return 1;
  return 0;
 }
 if((profile&0xffffu)==0x58&&em0a_attack_index(profile>>16)){
  const int16_t room=em0a_attack_room(v->actor);
  const unsigned part=v->record.bytes[0xbe],index=profile>>16;
  return ((registered_em0a_trail_owner(v->model,v->actor,index))||
         (v->model->work&&room==v->model->work->room&&em0a_attack_effect_count(room,index)))&&
         part<v->model->part_count&&v->part==v->model->parts+part&&
         em0a_attack_effect_row(v->record.bytes,index);
 }
 const int wave4_short=profile==0x002c0058u&&r101_wave4_em27_actor(v->actor)&&
    v->model->work&&v->model->work->room==0x101;
 const int r200_wave=profile==0x002c0058u&&r200_short_attack_trail_actor(v->actor)&&
     v->model->work&&v->model->work->room==0x200&&
     (h(v->actor->bytes+0x640)!=14||r200_em00_retained_trail_owner(v->model,v->actor));
 const int r204_short=(profile==0x002c0058u||profile==0x005a0058u)&&
     stage2_md0_retained_trail_owner(v->model,v->actor);
 if (!((profile == 0x002c0058u || profile == 0x005a0058u) &&
       (r205_carrier_trail_owner(v->model, v->actor)||r300_carrier_trail_owner(v->model,v->actor))) &&
     !wave4_short && !r200_wave && !r204_short &&
     (!em00_family_attack_actor(v->actor) || (profile != 0x002c0058u && profile != 0x005a0058u)))
   return 0;
 const unsigned part=v->record.bytes[0xbe];
 const unsigned type=v->record.bytes[0x133];
 if(!((part==10&&type==0x12)||(part==0&&type==9)||((part==25||part==21)&&type==0x1a)))
    return 0;
 return part<v->model->part_count&&v->part==v->model->parts+part;
}

#include "game_effect_enemy_light.inc"

static int r100_west_death_owner(const gh_title_player_view *actor,const gh_boot_work *work)
{
 if(!work||work->room!=0x100||!actor||!actor->bytes||actor->size<0x16c8||
    actor->original_vtable214!=0x4479c8)return 0;
 const uint8_t *p=actor->bytes;
 const uint32_t dependency=w(p+0x564);
 const unsigned stamp=w(p+0x640)&0xffffu;
 const int formation=w(p+0x16c4)==6&&p[0x1650]==2&&
    ((dependency==0x200&&stamp==3)||(dependency==0x202&&stamp==4)||
     (dependency==0x203&&stamp==5));
 const int wave=w(p+0x16c4)==2&&!p[0x1650]&&
    ((dependency==0x202&&stamp==29)||(dependency==0x203&&stamp==30));
 /* AT03 stamp32 uses the same attached CORE58 knockdown rows from its
  * original EM02 death sequence, with no AT02 home mode. */
 const int at3=!p[0x1650]&&!w(p+0x16c4)&&
    ((dependency==0x202&&stamp==32)||(dependency==0x200&&stamp==31));
 const int north=p[0x1650]==5&&w(p+0x16c4)==6&&
    ((dependency==0x203&&stamp==11)||(dependency==0x200&&stamp==10&&
      actor->size>=0x17b8&&w(p+0x17b4)==80));
 return (w(p+0x2fc)>>16)==0x202&&(formation||wave||at3||north)&&
    (w(p+0x548)>>16)==0&&(p[0x2f4]==1||p[0x2f4]==2);
}

static int r100_stamp20_dead_actor(const gh_title_player_view *actor)
{
 if(!actor||!actor->bytes||actor->size<0x16c8||actor->original_vtable214!=0x4479c8)return 0;
 const uint8_t *p=actor->bytes;
 return (w(p+0x2fc)>>16)==0x202&&w(p+0x564)==0x200&&
    (w(p+0x640)&0xffffu)==20&&!p[0x1650]&&!w(p+0x16c4)&&
    !(w(p+0x548)>>16)&&p[0x2f4]==2;
}

/* The original six CORE58:2F rows retain their registered skeleton owner,
 * independently of room, mutable AI state and the emitter's later children. */
static int registered_knockdown_row(const gh_effect_emitter_view *v,unsigned index)
{
 const int default_model=gh_enemy_entry_model_is_default_counter(v->model);
 const unsigned dep=default_model?v->model->enemy_entry->request.dependency_kind:0;
 /* 254044 uses the same six 58/2F rows on the default MD4.
  * Keep the model owner after C1 advances past the fall. */
 const int canonical=(dep==0x200||dep==0x202||dep==0x203)&&
    v->model->work==v->model->enemy_entry->b.work&&
    registered_enemy_effect_owner(v->model,v->actor,dep,dep==0x202?4:dep==0x203?1:0,0x5f0);
 const int md2=registered_em0a_owner(v->model,v->actor);
 /* 440388/440568 select the paired falls for the linked MD0. Once
  * published, the EST owns its side even after 17C3 changes again. */
 const int mirror=index==0x30;
 /* 254044 attaches 58/2F to the transformed actor's own parts.
  * Preserve that owner after the fall clip has been replaced. */
 const int transformed=!mirror&&transform_recoil_effect_owner(v->model,v->actor,0)&&
    v->model->work==v->model->enemy_entry->b.work&&
    (v->model->enemy_entry->request.flags==0x02000000u||
     v->model->enemy_entry->request.flags==0x01000000u)&&
    v->model->enemy_entry->resource.file_extent>=0x5e8;
 const int linked=linked_md0_owner(v->model,v->actor)&&
    v->model->work==v->model->enemy_entry->b.work&&
    v->model->enemy_entry->resource.file_extent>=(mirror?0x5f0u:0x5e8u);
 const int md1=canonical&&dep==0x203&&v->model->work&&v->model->work->room==0x101&&
    v->model->enemy_entry->request.flags==1&&!v->model->enemy_entry->request.appearance;
 const int paired_md2=md2&&v->model->work&&v->model->work==v->model->enemy_entry->b.work&&
    v->model->enemy_entry->resource.file_extent>=0xacc&&
    (v->model->work->room==0x105||
     (v->model->work->room==0x102&&v->model->enemy_entry->request.entry_number==2&&
      v->model->enemy_entry->request.appearance==5)||
     (v->model->work->room==0x101&&v->model->enemy_entry->request.entry_number==20));
 /* 254044 also uses 58/30 after the mirrored side-arena MD0
  * approach. Keep following the published parts once the C1 changes. */
 const int md3=em0f_route_effect_room(v->actor)==0x101&&
    registered_enemy_effect_owner(v->model,v->actor,0x20f,3,0xf0c);
 const int side=((canonical&&dep==0x200)||md3)&&v->model->work&&v->model->work->room==0x101&&
    v->model->enemy_entry->request.appearance==6&&v->actor->bytes[0x1650]==6&&
    v->model->enemy_entry->request.entry_number==h(v->actor->bytes+0x640)&&
    gh_enemy202_is_room_supported_profile(&v->model->enemy_entry->request,0x101)&&
    gh_enemy_entry_model_has_registered_resource(v->model);
 const emitter_metadata *issued = emitter_creator_record(v);
 const gh_actor_part *part = NULL;
 const int r704 = !mirror && issued && issued->provider_model == v->model && issued->model == v->model &&
                  issued->actor == v->actor && issued->selector == v->selector &&
                  issued->serial == v->serial && issued->part_index == v->record.bytes[0xbe] &&
                  !gh_actor_model_part_at(v->model, issued->part_index, &part) && v->part == part &&
                  issued->part_handle == part->handle &&
                  r704_fx_owner(&issued->r203_owner, &issued->source, v->model, v->actor);
 if (!linked && !md1 && !side && !transformed && !paired_md2 && !r704 && (mirror || (!canonical && !md2)))
   return 0;
 const gh_enemy_entry *entry=v->model->enemy_entry;
 gh_effect_view est;
 if(!entry->b.effects||gh_effect_est_at_00306030(entry->b.effects,0x58,index,&est)||
    !est.bytes||est.size!=16+6*0x2f0||w(est.bytes)!=0x00545345u||w(est.bytes+4)!=6)return 0;
 static const uint8_t parts[2][6]={{25,20,21,25,25,25},{20,25,21,25,25,25}};
 static const uint8_t types[6]={9,9,0,0,0x1a,0};
 for(unsigned i=0;i<6;i++)if(v->record.bytes==est.bytes+16+i*0x2f0)
  return v->record.size==0x2f0&&v->record.bytes[0xbe]==parts[mirror][i]&&
    v->record.bytes[0x133]==types[i]&&w(v->record.bytes+4)==0x00c00000u;
 return 0;
}

/* Once published, the EST row stays bound to this model across C1 changes. */
/* Issued original58:1 wall-root particles retain their actual R702
 * source generation after the native wall C1 advances into death. */
/* Issued row/creator serial and original resource epoch survive later C1/HP changes. */
static int r102_wall_root_issued(const gh_effect_emitter_view *v)
{
  if (!v || !v->model || !v->model->enemy_entry || !v->actor ||
      v->actor != &v->model->enemy_entry->object.view || v->model->root.bytes != v->actor->bytes ||
      v->model->part_count != 30 ||
      (!gh_enemy_entry_model_has_registered_resource(v->model) &&
       !gh_enemy_entry_model_has_marked_resource(v->model)))
    return 0;
  const gh_enemy_entry *e = v->model->enemy_entry;
  const emitter_metadata *m = emitter_creator_record(v);
  if (!m || m->arena_md2_recoil != 5 || m->model != v->model || m->actor != v->actor ||
      m->selector != v->selector || !m->r102_wall_handle || m->r102_wall_handle != e->handle ||
      e->request.object_kind != 0x202 || e->request.dependency_kind != 0x200 ||
      e->request.dependency_flags || e->initialize.model.occurrence || e->resource.file_extent != 4681920u)
    return 0;
  const gh_object_source_witness *a = &m->recoil_source, *b = &e->resource.source;
  return a->owner && a->owner == b->owner && a->owner_identity == b->owner_identity &&
         a->generation == b->generation && a->bytes == b->bytes && a->size == b->size &&
         a->kind == b->kind &&
         !gh_game_objects_validate_source(a->owner, a, e->resource.bytes, e->resource.file_extent);
}
static int r702_wall_root_issued(const gh_effect_emitter_view *v)
{
  if (!v || !v->model || !v->actor || !v->model->motion_owner ||
      (!gh_r702_19_wall_scope(&v->model->motion_owner->b) &&
       !(gh_r700_wave_owner(&v->model->motion_owner->b, 1) &&
         (v->model->enemy_entry->request.dependency_kind == 0x226 ||
          v->model->enemy_entry->request.dependency_kind == 0x20f) &&
         !v->model->enemy_entry->request.dependency_flags)) ||
      v->model->root.bytes != v->actor->bytes)
    return 0;
  const emitter_metadata *m = emitter_creator_record(v);
  if (!m || m->arena_md2_recoil != 4 || m->model != v->model || m->actor != v->actor ||
      m->selector != v->selector)
    return 0;
  const gh_object_view *r = &v->model->enemy_entry->resource;
  const gh_object_source_witness *a = &m->recoil_source, *b = &r->source;
  return a->owner && a->owner == b->owner && a->owner_identity == b->owner_identity &&
         a->generation == b->generation && a->bytes == b->bytes && a->size == b->size &&
         a->kind == b->kind && !gh_game_objects_validate_source(a->owner, a, r->bytes, r->file_extent);
}

static int transform_root_emitter(const gh_effect_emitter_view *v,unsigned index)
{
 if(!v->initialized||!v->part||!v->model||v->part!=v->model->parts||
    v->actor!=v->selector||(!transform_recoil_effect_owner(v->model,v->actor,0)&&
       !registered_twin_effect_actor(v->model,v->actor)&&
       !registered_arena_wall_owner(v->model,v->actor)&&!registered_r104_wall_owner(v->model,v->actor)&&
       !late19_wall_effect_owner(v->model,v->actor)&&!r702_wall_root_issued(v)&&!r102_wall_root_issued(v)&&
       !street_md2_root_owner(v->model,v->actor)&&
       !north_recoil_owner(v->model,v->actor,0)&&
       !(v->model->work&&v->model->work->room==0x101&&registered_md1_recoil_owner(v->model,v->actor)))||
    v->record.size!=0x2f0||v->payload[0x1ec]||w(v->payload+0x110)!=UINT32_MAX)return 0;
 gh_effect_view est;
 gh_game_effects *effects=v->model->enemy_entry->b.effects;
 const unsigned count=index==1?4:1;
 if(!effects||gh_effect_est_at_00306030(effects,0x58,index,&est)||!est.bytes||
    est.size<16+count*0x2f0||w(est.bytes)!=0x00545345u||w(est.bytes+4)!=count)return 0;
 for(unsigned i=0;i<count;i++)
  if(v->record.bytes==est.bytes+16+i*0x2f0)return transform_root_row(v->record.bytes,index,i);
 return 0;
}

/* The creator/slot serial and exact original EST row are authoritative.
 * Do not re-read the old 0301 damage ledger after the effect was issued. */
static int r103_md2_exhaustion_recoil_emitter(const gh_effect_emitter_view *v,unsigned index)
{
 const emitter_metadata *m=emitter_creator_record(v);
 if(!m||!m->arena_md2_recoil||!gh_effect_registered_em0a_charge_owner(v->model,v->actor)||
    !v->model->part_count||v->part!=v->model->parts||v->payload[0x1ec]||
    (w(v->payload+0x1e8)&~0x80u))return 0;
 const gh_object_view *r=&v->model->enemy_entry->resource;
 const gh_object_source_witness *a=&m->recoil_source,*b=&r->source;
 if(a->owner!=b->owner||a->owner_identity!=b->owner_identity||a->generation!=b->generation||
    a->bytes!=b->bytes||a->size!=b->size||a->kind!=b->kind||!a->owner||
    gh_game_objects_validate_source(a->owner,a,r->bytes,r->file_extent))return 0;
 gh_effect_view est;const unsigned count=index==4?1:2;
 if(gh_effect_est_at_00306030(v->creator,0x58,index,&est)||!est.bytes||
    est.size<16+count*0x2f0||w(est.bytes)!=0x545345u||w(est.bytes+4)!=count)return 0;
 for(unsigned i=0;i<count;i++)if(v->record.bytes==est.bytes+16+i*0x2f0){
  const uint8_t *row=v->record.bytes;
  return !row[0xbe]&&!row[0x128]&&!row[0x136]&&row[0x133]==(index==4?0x1a:9)&&
    w(row)==(index==4?0x1efe6010u:0x1e3e8010u)&&w(row+4)==(index==4?0x00c00000u:0x00e00000u);
 }
 return 0;
}
/* Same canonical58:4/8 rows, with the creator serial and original
 * resource generation retained after the recoil clip/state changes. */
/*290770 may unlink the EM76 MD2 manager before30F8B0 quiesces its
 *already-issued recoil borrows. Keep the typed room registry and DAT epoch;
 *neither a later C1, HP nor a newly attached weapon re-issues this effect. */
static int r700_em26_recoil_retained_resource(const gh_actor_motion_bindings *b)
{
  return gh_r700_em24_recovery_resource(b, 1) ||
         (gh_r700_wave_owner(b, 1) &&
          (b->model->enemy_entry->request.dependency_kind == 0x226 ||
           b->model->enemy_entry->request.dependency_kind == 0x20f) &&
          !b->model->enemy_entry->request.dependency_flags);
}
static int r804_recoil_effect_emitter(const gh_effect_emitter_view *v, unsigned index)
{
  const emitter_metadata *m = emitter_creator_record(v);
  const gh_actor_motion *motion = v->model ? v->model->motion_owner : NULL;
  if (!m || m->arena_md2_recoil != (index == 2 ? 3 : 2) || !v->model || !motion ||
      motion->b.model != v->model ||
      (!gh_r804_entry_binding(&motion->b) && !gh_em1f_recoil_effect_resource(v->model) &&
       !gh_stage7_take19_owner(&motion->b) && !r700_em26_recoil_retained_resource(&motion->b)) ||
      v->model->root.bytes != v->actor->bytes || v->part != v->model->parts || v->payload[0x1ec] ||
      (w(v->payload + 0x1e8) & ~0x80u))
    return 0;
  const gh_object_view *r = &v->model->enemy_entry->resource;
  const gh_object_source_witness *a = &m->recoil_source, *b = &r->source;
  if (!a->owner || a->owner != b->owner || a->owner_identity != b->owner_identity ||
      a->generation != b->generation || a->bytes != b->bytes || a->size != b->size || a->kind != b->kind ||
      gh_game_objects_validate_source(a->owner, a, r->bytes, r->file_extent))
    return 0;
 gh_effect_view est;const unsigned count=index==8?2:1;
 if((index!=2&&index!=4&&index!=8)||w(v->payload+0x110)!=(index==2?UINT32_MAX:0))return 0;
 if(gh_effect_est_at_00306030(v->creator,0x58,index,&est)||!est.bytes||est.size!=16+count*0x2f0|| w(est.bytes) != 0x545345u || w(est.bytes + 4) != count)
    return 0;
  for (unsigned i = 0; i < count; i++)
    if (v->record.bytes == est.bytes + 16 + i * 0x2f0) {
      const uint8_t *r = v->record.bytes;
  return !r[0xbe]&&!r[0x128]&&!r[0x136]&&r[0x133]==(index==8?9:0x1a)&&
    w(r)==(index==4?0x1efe6010u:0x1e3e8010u)&&w(r+4)==(index==8?0x00e00000u:0x00c00000u);
    }
  return 0;
}
int gh_effect_knockdown_emitter_is_bound(const gh_effect_emitter_view *v)
{
 if(!v||!v->payload||v->payload_size!=0x260)return 0;
 const uint32_t program=w(v->payload+0x18c);
 if(program==0x00010058u)return transform_root_emitter(v,1);
 if(program==0x00480058u){
   if (v->initialized && v->actor == v->selector &&
       r700_em0f_blast_effect_source(v->model, v->actor, 0, 0x48)) {
     const emitter_metadata *issued = emitter_creator_record(v);
     gh_effect_view est;
     if (!issued || !issued->r206_jump_landing || issued->provider_model != v->model ||
         !counter_emitter_actor_live(issued) ||
         issued->partner_resource.bytes != v->model->enemy_entry->resource.bytes ||
         issued->partner_resource.file_extent != v->model->enemy_entry->resource.file_extent ||
         !issued->partner_resource.source.owner ||
         gh_game_objects_validate_source(issued->partner_resource.source.owner,
                                         &issued->partner_resource.source, issued->partner_resource.bytes,
                                         issued->partner_resource.file_extent) ||
         gh_effect_est_at_00306030(v->creator, 0x58, 0x48, &est) || est.size != 16 + 0x2f0 ||
         w(est.bytes + 4) != 1)
       return 0;
     return v->record.bytes == est.bytes + 16 && v->record.size == 0x2f0 &&
            em0f_grenade_trail_row(v->record.bytes) && v->model->part_count > 4 &&
            v->part == v->model->parts + 4 && !w(v->payload + 0x110) && v->payload[0x1ec] == 0xff;
   }
  return v->initialized&&v->actor==v->selector&&em0f_route_effect_room(v->actor)==0x101&&
    v->model&&v->model->work&&v->model->work->room==0x101&&
    v->model->root.bytes==v->actor->bytes&&v->model->part_count>4&&v->part==v->model->parts+4&&
    v->record.size==0x2f0&&em0f_grenade_trail_row(v->record.bytes)&&
    !w(v->payload+0x110)&&v->payload[0x1ec]==0xff;
 }
 const int recoil=program==0x00040058u||program==0x00080058u;
 if((!recoil&&program!=0x002f0058u&&program!=0x00300058u)||!v->initialized||
    !v->actor||!v->actor->bytes||v->actor->size<0x644||v->actor!=v->selector||
    !v->model||v->model->root.bytes!=v->actor->bytes||
    !v->record.bytes||v->record.size!=0x2f0||v->record.bytes[0x128]||v->record.bytes[0x136]||
    w(v->payload+0x110)||v->payload[0x1ec])return 0;
 if(recoil&&r804_recoil_effect_emitter(v,program>>16))return 1;
 if(recoil&&r103_em0a_effect_actor(v->actor))
  return r103_md2_exhaustion_recoil_emitter(v,program>>16);
 const unsigned stamp=w(v->actor->bytes+0x640)&0xffffu;
 const uint32_t dependency=w(v->actor->bytes+0x564);
 const unsigned kind=w(v->actor->bytes+0x2fc)>>16;
 const int arena=kind==0x204&&v->actor->size>0x1650&&v->actor->bytes[0x1650]==24&&
    v->actor->original_vtable214==0x4479c8&&v->model->work&&v->model->work->room==0x103&&
    ((dependency==0x200&&(stamp==2||stamp==3))||(dependency==0x203&&(stamp==6||stamp==7))||
     r103_em0a_effect_actor(v->actor));
 /* Original 253DE8 attaches CORE 58:2F/30 to the same boss skeleton. */
 const int arena_boss=r103_pincer_boss(v->actor)&&v->model->work&&
    v->model->work->room==0x103;
 /* R104's 253DE8 uses the same attached rows as the arena boss.
  * Keep the original EM03 owner across the normal and mirrored entries. */
 const int r104_boss=v->model->work&&v->model->work->room==0x104&&r104_charge_actor(v->actor);
 const int r200_recoil=recoil&&v->model->work&&v->model->work->room==0x200&&r200_shockwave_actor(v->actor);
 const int west_recoil=recoil&&v->model->work&&v->model->work->room==0x100&&r100_stamp10_recoil_owner(v->actor);
 /* A retained emitter follows its original row after Move/phase advances. */
 const int registered_fall=!recoil&&registered_knockdown_row(v,program>>16);
 const int arena_recoil=arena&&recoil&&v->actor->size>=0x17b8&&
       (dependency==0x200||dependency==0x203)&&w(v->actor->bytes+0x17b4)==80&&
       gh_enemy_entry_model_has_registered_resource(v->model);
 const int registered=registered_fall||arena_recoil||(recoil&&(registered_em0a_owner(v->model,v->actor)||
                              registered_em00_owner(v->model,v->actor)||registered_md1_recoil_owner(v->model,v->actor)||
                              north_recoil_owner(v->model,v->actor,0)||
                              transform_recoil_effect_owner(v->model,v->actor,0)));
 if(recoil&&!registered&&!arena_boss&&!r104_boss&&!r200_recoil&&!west_recoil)return 0;
 if(!registered&&!arena&&!arena_boss&&!r104_boss&&!r200_recoil&&!west_recoil&&(kind!=0x202||
    !((stamp==19&&dependency==0x203)||(stamp==20&&dependency==0x200)||
      (program==0x002f0058u&&v->model->work&&v->model->work->room==0x100&&
       stamp8_attack_actor(v->actor))||r100_west_death_owner(v->actor,v->model->work))))return 0;
 const unsigned part=v->record.bytes[0xbe];
 return part<v->model->part_count&&v->part==v->model->parts+part;
}
/* The 240548 recovery and west 230F20 attack SEQ share the original
 * bank 58/index2 part-0 emitter with the knockdown/death paths. */
/* Standing deaths use the same part-zero CORE 58:02 dust emitter. */
/* Capture the live R101 MD3/resource before EMS unpublishes it.
 * The existing58:02 EST/literal/part proof still owns every child. */
static int r101_md3_ground_source(const gh_actor_model *m, const gh_title_player_view *a)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  return e && a == &e->object.view && m == &e->initialize.model.model && m->work &&
         m->work->room == 0x101 && gh_enemy_entry_model_has_registered_resource(m) &&
         m->root.bytes == a->bytes && e->request.object_kind == 0x202 &&
         e->request.dependency_kind == 0x20f && e->request.appearance == 6 && !e->request.flags &&
         !e->request.dependency_flags && e->initialize.model.occurrence == 3 &&
         gh_enemy202_is_r101_em0f_stamp(e->request.entry_number) &&
         gh_enemy202_is_room_supported_profile(&e->request, 0x101) && e->resource.kind == 0x202 &&
         e->resource.file_extent_known && e->resource.file_extent == 4681920u &&
         e->resource.file_extent <= e->resource.size && h(a->bytes + 0x640) == e->request.entry_number &&
         a->bytes[0x1650] == 6 && a->bytes[0x1651] == e->request.entry_number &&
         w(a->bytes + 0x564) == 0x20f && !w(a->bytes + 0x1644) && w(a->bytes + 0x1648) == 0x20f &&
         !w(a->bytes + 0x164c);
}
/* R200's EM01 MD variants use the same part-zero CORE58:02 for
 * landing and death. Verify the original placement while it is live.
 * Unlinked death particles keep the captured model and DAT at retirement. */
static int r200_ground_runtime(const gh_enemy_request *request, uint32_t runtime)
{
  unsigned texture = 0;
  uint32_t kind = request->dependency_kind;
  if (request->dependency_flags &&
      !gh_enemy_texture_exchange_selection_002082c0(kind, request->dependency_flags, &texture, &kind))
    return 0;
  return kind == runtime;
}
static int r200_ground_source(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!m || !m->work || m->work->room != 0x200 || !a || !a->bytes || a->size < 0x1978 ||
      !gh_enemy_entry_model_is_r200(m) || !gh_enemy_entry_model_has_registered_resource(m))
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *p = a->bytes;
  if (a != &e->object.view || m->root.bytes != p || h(p + 0x2fe) != 0x201 ||
      e->request.entry_number != h(p + 0x640) || !r200_ground_runtime(&e->request,w(p+0x564)) ||
      e->resource.file_extent != 5101120u || e->resource.kind != 0x201)
    return 0;
  if (!h(p + 0x54a) && (h(p + 0x2f4) == 2 || h(p + 0x2f4) == 0x202))
    return 1;
  return !e->request.dependency_flags && !e->request.flags && w(p + 0x564) == 0x202 && w(p + 0x17b4) == 20 &&
         w(p + 0x17ac) == (uint32_t)h(p + 0x54a) + 20u &&
         (w(p + 0x2f4) == 0x02030801u || w(p + 0x2f4) == 0x02050801u);
}

/* Live birthday only. R300 physical EM0B's original dep200 owns
 * the same CORE58:02 part-zero death EST. Its immutable MD resource
 * and real clamped Square ledger survive the death clip's advance. */
static int r300_standing_dust_source(const gh_actor_model *m,const gh_title_player_view *a)
{
  /* ACC/AD4 and1338/1340 are already certified by the death producer.
  * Each original58:2 uses mode-1;1338 record1's byte6=80 is not a mode.
  * The shared EST/part/serial checks below still mint the particle birth. */
  if (m && m->enemy_entry && m->motion_owner && a == &m->enemy_entry->object.view &&
      (gh_r300_md2_square_death_resource(&m->motion_owner->b) ||
       gh_r300_md4_square_death_resource(&m->motion_owner->b)))
    return 1;
  if (!m || !m->work || m->work->room != 0x300 || !m->enemy_entry || a != &m->enemy_entry->object.view ||
      !a->bytes || a->size < 0x1978 || m->enemy_entry->request.object_kind != 0x20b ||
      !gh_enemy_entry_model_is_default_counter(m))
    return 0;
  const uint8_t *p = a->bytes;
  const unsigned before = w(p + 0x17ac), power = w(p + 0x17b4);
  return w(p + 0x564) == 0x200 && !h(p + 0x54a) && !p[0x2f7] &&
         (h(p + 0x2f4) == 2 || h(p + 0x2f4) == 0x202) && before && before <= power &&
         before <= h(p + 0x548) && (power == 3 || power == 4 || power == 6);
}

static int r300_saved_death_dust_source(const gh_actor_model *m, const gh_title_player_view *a,
                                        const gh_object_view *saved)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !saved || !a || !a->bytes || m != &e->initialize.model.model || m->native_identity != m ||
      !m->work || m->work->room != 0x300 || e->b.work != m->work || a->bytes != e->object.view.bytes ||
      a->alias_f0 != e->object.view.alias_f0 || m->root.bytes != a->bytes ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x300) || e->request.object_kind != 0x20b ||
      saved->kind != 0x20b || saved->bytes != e->resource.bytes || saved->file_extent != 5366464u ||
      saved->file_extent != e->resource.file_extent || h(a->bytes + 0x640) != e->request.entry_number ||
      a->bytes[0x1651] != e->request.entry_number || a->bytes[0x1650] != e->request.appearance ||
      w(a->bytes + 0x1648) != e->request.dependency_kind ||
      w(a->bytes + 0x164c) != e->request.dependency_flags ||
      !gh_enemy_placement_flags_match(e->request.flags, w(a->bytes + 0x1644)))
    return 0;
  const unsigned authored = e->request.dependency_kind;
  if (authored != 0x200 && authored != 0x245 && authored != 0x21e && authored != 0x204)
    return 0;
  uint32_t runtime = authored;
  unsigned texture = 0, occurrence = 0;
  gh_bundle_entry md;
  if (e->request.dependency_flags && !gh_enemy_texture_exchange_selection_002082c0(
                                         authored, e->request.dependency_flags, &texture, &runtime))
    return 0;
  return w(a->bytes + 0x564) == runtime &&
         !gh_enemy_model_occurrence_002ddea0(0x20b, authored, &occurrence) &&
         e->initialize.model.occurrence == occurrence && m->part_count == (authored == 0x245 ? 31u : 30u) &&
         !gh_enemy_bundle_find(saved->bytes, saved->file_extent, "MD", occurrence, &md) &&
         md.bytes == m->script.bytes && md.size == m->script.size;
}

/* A retained R303 corpse does not re-enter a live damage or idle owner.
 * The captured immutable EM78/MD0 source outlives its registry publication. */
static int r303_saved_death_dust_source(const gh_actor_model *m, const gh_title_player_view *a,
                                        const gh_object_view *saved)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_bundle_entry md;
  if (!e || !a || !a->bytes || a->size < 0x1978 || !saved || m != &e->initialize.model.model ||
      m->native_identity != m || !m->work || m->work->room != 0x303 || e->b.work != m->work ||
      m->pools != e->b.pools || a->bytes != e->object.view.bytes ||
      a->alias_f0 != e->object.view.alias_f0 || m->root.bytes != a->bytes ||
      !gh_enemy278_is_r303_entry(&e->request, 0x303) || e->initialize.model.occurrence ||
      m->part_count != 30 || saved->kind != 0x278 || saved->bytes != e->resource.bytes ||
      saved->file_extent != 2935232u || saved->file_extent != e->resource.file_extent ||
      h(a->bytes + 0x2fe) != 0x278 || w(a->bytes + 0x564) != 0x278 || h(a->bytes + 0x640) ||
      a->bytes[0x1650] || a->bytes[0x1651] || w(a->bytes + 0x1644) || w(a->bytes + 0x1648) != 0x278 ||
      w(a->bytes + 0x164c))
    return 0;
  return !gh_enemy_bundle_find(saved->bytes, saved->file_extent, "MD", 0, &md) &&
         md.bytes == m->script.bytes && md.size == m->script.size;
}
#include "game_actor_motion_r101_md3_square_death.h"
/* CORE58:02 outlives the model's registration. Only the exact MD held
 * at birth can detach, including TXE substitutions from the normal crew. */
static int em70_saved_dust(const gh_actor_model *m, const gh_title_player_view *a, const gh_object_view *r)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || a != &e->object.view || m != &e->initialize.model.model ||
      !r || !r->bytes || r->bytes != e->resource.bytes || r->kind != 0x270 || !r->file_extent_known ||
      r->file_extent != 5085312u || r->size < r->file_extent || !a->bytes || a->size < 0x1978)
    return 0;
  const uint8_t *p = a->bytes;
  const unsigned dep = w(p + 0x564);
  /*AT6's retained body owns MD2 even after native Mark/Unregister;
   *the common caller additionally validates the saved source epoch.*/
  if (m->work->room == 0x301 && dep == 0x20c) {
    gh_bundle_entry md;
    return m->native_identity == m && m->part_count == 33 && e->initialize.model.occurrence == 2 &&
           e->b.work == m->work && e->b.pools == m->pools && e->request.object_kind == 0x270 &&
           e->request.dependency_kind == 0x20c && !e->request.dependency_flags &&
           e->request.appearance == 6 && e->request.flags == 0x50100000u &&
           (e->request.entry_number == 5 || e->request.entry_number == 6) && h(p + 0x2fe) == 0x270 &&
           h(p + 0x640) == e->request.entry_number && p[0x1650] == 6 &&
           p[0x1651] == e->request.entry_number && w(p + 0x1648) == 0x20c && !w(p + 0x164c) &&
           gh_enemy_placement_flags_match(e->request.flags, w(p + 0x1644)) &&
           !gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", 2, &md) && md.bytes == m->script.bytes &&
           md.size == m->script.size;
  }
  /* The armed guard uses EM70 MD3. On detach its equipment may already
   * be loose and its motion retired. Validate the captured part provider. */
  if (m->work->room == 0x301 && dep == 0x229) {
    gh_bundle_entry guard;
    return m->part_count == 30 && e->initialize.model.occurrence == 3 && e->request.entry_number == 8 &&
           e->request.flags == 0x14000010u && h(p + 0x640) == 8 && h(p + 0x2fe) == 0x270 &&
           p[0x1651] == 8 && !p[0x1650] && w(p + 0x1648) == 0x202 && w(p + 0x164c) == 1 &&
           gh_enemy_placement_flags_match(e->request.flags, w(p + 0x1644)) &&
           gh_enemy_mixed_matches_runtime(&e->request, 0x301, dep) &&
           !gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", 3, &guard) &&
           guard.bytes == m->script.bytes && guard.size == m->script.size;
  }
  if (m->part_count != 37 || dep < 0x270 || dep > 0x274 || h(p + 0x2fe) != 0x270 || w(p + 0x1644) ||
      p[0x1650] || w(p + 0x1648) != e->request.dependency_kind ||
      w(p + 0x164c) != e->request.dependency_flags || h(p + 0x640) != e->request.entry_number ||
      p[0x1651] != e->request.entry_number ||
      !gh_enemy_mixed_matches_runtime(&e->request, m->work->room, dep))
    return 0;
  gh_bundle_entry md;
  return !gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", dep == 0x274, &md) &&
         md.bytes == m->script.bytes && md.size == m->script.size;
}
#include "game_actor_motion_r301_em0c_square_death.h"
/*443AC0[20C-205]->25E8D4 binds these two own MD2 death rows.
 *The emitter retains its original birth after the Take has been consumed.*/
static int r301_em0c_death_dust_bound(const gh_actor_model *model)
{
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !gh_r301_em0c_square_death_paid(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->b.model != model || m->start_frame_bits || m->blend_frames != 5 ||
      m->flags != 2u * model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(model->enemy_entry, m, 2, 1, 0))
    return 0;
  for (unsigned row = 0xacc; row <= 0xad4; row += 8) {
    if (m->motion.offset != w(m->b.resource + row) || m->sequence_offset != w(m->b.resource + row + 4) ||
        m->motion.frames != (row == 0xacc ? 56u : 61u))
      continue;
    const size_t seq = m->sequence_offset, n = m->b.resource_bytes;
    if (seq > n || n - seq < 32)
      return 0;
    const uint8_t *s = m->b.resource + seq;
    const unsigned off = h(s + 20);
    if (h(s + 22) != 1 || s[28] != 1 || off < 32 || off > n - seq || n - seq - off < 12)
      return 0;
    const uint32_t literal[3] = {UINT32_MAX, 0x58000000u | (row == 0xacc ? 28u : 42u), 0x00010002u};
    return !memcmp(s + off, literal, 12);
  }
  return 0;
}
static int standing_dust_source(const gh_actor_model *m, const gh_title_player_view *a)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  return e && a == &e->object.view && a->bytes && a->size >= 0x1978 && m == &e->initialize.model.model &&
         m->root.bytes == a->bytes && m->motion_owner && m->work && m->motion_owner->b.model == m &&
         (r301_em0c_death_dust_bound(m)||
          (m->work->room==0x303&&gh_r303_em78_square_death_bound(m->motion_owner))||
          (gh_em70_paid_death(&m->motion_owner->b)&&gh_r101_md3_square_death_row(m->motion_owner))||
          r300_standing_dust_source(m,a)||r200_ground_source(m,a)||r101_md3_ground_source(m,a)||
          gh_r204_3b7_death_resource(&m->motion_owner->b)||
          gh_r204_unarmed_death_resource(&m->motion_owner->b)||
          gh_r201_wave_death_resource(&m->motion_owner->b)||
          (gh_r205_em1a_shield_square_resource(&m->motion_owner->b) &&
           gh_r200_em1a_square_death_bound(m->motion_owner)) ||
          ((m->work->room==0x205||gh_r301_guard_death_resource(&m->motion_owner->b)) && gh_r200_em28_death_row(m->motion_owner) &&
           gh_actor_motion_matches_enemy_call(e,m->motion_owner,2,1,0))||
          (m->work->room == 0x101 && gh_effect_registered_r101_em27_short_owner(m, a) &&
           h(a->bytes + 0x640) == 9 && w(a->bytes + 0x560) == 0x3e3) ||
          (m->work->room == 0x803 && (gh_r803_native_take19_binding(&m->motion_owner->b) ||
                                      gh_r803_em1c_take19_binding(&m->motion_owner->b))) ||
          (m->work->room == 0x501 && gh_r501_em17_binding(&m->motion_owner->b)) ||
          /* R506 four EM13 owners retain their217/20E/213 MD occurrence. */
          gh_r506_native_resource(&m->motion_owner->b) ||
          (m->work->room == 0x600 && gh_r600_reinforcement_resource(&m->motion_owner->b))) &&
         !h(a->bytes + 0x54a) && (h(a->bytes + 0x2f4) == 2 || h(a->bytes + 0x2f4) == 0x202);
}
static int enemy_landing_emitter(const gh_effect_emitter_view *v)
{
 const gh_title_player_view *actor=v->actor;
 const gh_boot_work *work=v->model->work;
 if(!work||actor->size<=0x1650||actor->original_vtable214!=0x4479c8)return 0;
 const unsigned stamp=w(actor->bytes+0x640)&0xffffu,appearance=actor->bytes[0x1650];
 const uint32_t kind=w(actor->bytes+0x564),object=w(actor->bytes+0x2fc)>>16;
 const gh_enemy_entry *landing=v->model->enemy_entry;
 const int app12=work->room==0x203&&object==0x206&&appearance==12&&
    ((stamp==1&&kind==0x208)||(stamp==2&&kind==0x21c))&&landing&&
    gh_enemy_stage2_is_cem00_entry(&landing->request,work->room);
 const int wall_jump=work->room==0x604&&object==0x225&&kind==0x204&&!appearance&&landing&&
    gh_enemy225_is_r604_entry(&landing->request,work->room);
 const int boss_jump=work->room==0x202&&object==0x203&&kind==0x251&&!stamp&&appearance==11&&
    landing&&gh_enemy203_is_r202_entry(&landing->request,work->room);
 if (standing_dust_source(v->model, actor)||r200_ground_source(v->model,actor)) {
   gh_effect_view est;
   return v->initialized && landing && landing->b.effects &&
          !gh_effect_est_at_00306030(v->creator, 0x58, 2, &est) && est.bytes && est.size == 16 + 0x2f0 &&
          w(est.bytes + 4) == 1 && v->record.bytes == est.bytes + 16 && w(v->record.bytes) == 0x1e3e8010u &&
          w(v->record.bytes + 4) == 0x00c00000u && !v->record.bytes[0xbe] && !v->record.bytes[0x128] &&
          v->record.bytes[0x133] == 0x1a && !v->record.bytes[0x136] && w(v->payload + 0x110) == UINT32_MAX;
 }
 if(app12||wall_jump||boss_jump){
  const gh_enemy_entry *entry=landing;
  gh_effect_view est;
  return entry&&entry->b.work==work&&actor==&entry->object.view&&
     entry->request.entry_number==stamp&&entry->request.dependency_kind==kind&&
     gh_enemy_entry_model_has_registered_resource(v->model)&&entry->b.effects&&
     !gh_effect_est_at_00306030(entry->b.effects,0x58,2,&est)&&est.size==16+0x2f0&&
     v->record.bytes==est.bytes+16&&v->record.bytes[0x133]==0x1a&&
     w(v->record.bytes+4)==0x00c00000u&&w(v->payload+0x110)==UINT32_MAX;
 }
 if(work->room==0x100)
  return object==0x202&&kind==0x200&&stamp==3&&appearance==2&&actor->size>=0x16c8&&
     w(actor->bytes+0x16c4)==6&&w(v->payload+0x110)==UINT32_MAX&&
     v->record.bytes[0x133]==0x1a&&w(v->record.bytes+4)==0x00c00000u;
 if(work->room==0x103){
  const int boss=appearance==15&&stamp<2&&kind==0x214u+stamp;
  const int reinforcement=appearance==24&&
     ((kind==0x200&&(stamp==2||stamp==3))||(kind==0x203&&(stamp==6||stamp==7))||
      (kind==0x20a&&(stamp==4||stamp==5)));
  const int balcony=appearance==10&&kind==0x227&&(stamp==8||stamp==9)&&
     gh_enemy_entry_model_has_registered_resource(v->model)&&
     gh_enemy204_is_r103_entry(&v->model->enemy_entry->request,work->room);
  return object==0x204&&(boss||reinforcement||balcony)&&w(v->payload+0x110)==UINT32_MAX;
 }
 if(work->room==0x101&&object==0x202&&appearance==6){
  /* The authored side-arena spawns use the shared 240548 dust SEQ. */
  const int em0f=kind==0x20f&&gh_enemy202_is_r101_em0f_stamp(stamp);
  return ((kind==0x200&&(stamp==0x16||stamp==0x18))||
     (kind==0x202&&stamp==0x27)||(kind==0x203&&(stamp==0x20||stamp==0x28))||
     (kind==0x227&&gh_enemy202_is_r101_wave4_stamp(stamp))||em0f)&&
     v->record.bytes[0x133]==0x1a&&w(v->record.bytes+4)==0x00c00000u&&
     w(v->payload+0x110)==UINT32_MAX;
 }
 if(work->room==0x104)
  return r104_charge_actor(actor)&&w(v->payload+0x110)==UINT32_MAX&&
     v->record.bytes[0x133]==0x1a&&w(v->record.bytes+4)==0x00c00000u;
 if(work->room!=0x102||object!=0x202)return 0;
 if(!appearance)return stamp==7&&kind==0x200;
 static const uint16_t dependency[]={0x202,0x200,0x203};
 return appearance==6&&stamp>=0x20&&stamp<=0x22&&kind==dependency[stamp-0x20];
}


int gh_effect_stamp19_death_part_is_bound(const gh_effect_emitter_view *v)
{
 if(!v||!v->actor||!v->actor->bytes||v->actor->size<0x644||v->selector!=v->actor||
    !v->model||v->model->root.bytes!=v->actor->bytes||!v->part||v->part!=v->model->parts||
    !v->record.bytes||v->record.size!=0x2f0||!v->payload||v->payload_size!=0x260||
    w(v->payload+0x18c)!=0x00020058u||v->payload[0x1ec]||
    v->record.bytes[0xbe]||v->record.bytes[0x128]||v->record.bytes[0x136])return 0;
 if(r804_recoil_effect_emitter(v,2))return 1;
 if(v->model->motion_owner&&(gh_r302_death_binding(v->model->motion_owner)||
    late_ground_death(v->model,v->actor))){
  const emitter_metadata *m=emitter_creator_record(v);gh_effect_view est;
  const gh_object_view *r=&v->model->enemy_entry->resource;
  if(!m||!(late_ground_death(v->model,v->actor)?m->late_death:m->r302_death)||!counter_emitter_actor_live(m)||m->provider_model!=v->model||
     !m->partner_resource.file_extent_known||m->partner_resource.bytes!=r->bytes||
     m->partner_resource.file_extent!=r->file_extent||!m->partner_resource.source.owner||
     gh_game_objects_validate_source(m->partner_resource.source.owner,&m->partner_resource.source,r->bytes,r->file_extent)||
     gh_effect_est_at_00306030(v->creator,0x58,2,&est)||est.size!=16+0x2f0||w(est.bytes+4)!=1)return 0;
  return v->record.bytes==est.bytes+16&&w(v->record.bytes)==0x1e3e8010u&&w(v->record.bytes+4)==0x00c00000u&&
    v->record.bytes[0x133]==0x1a&&w(v->payload+0x110)==UINT32_MAX;
 }
 if(v->model->enemy_entry&&v->model->work&&
    gh_enemy278_is_r303_partner(&v->model->enemy_entry->request,v->model->work->room)){
  const emitter_metadata *m=emitter_creator_record(v);gh_effect_view est;
  if(!m||!m->partner_landing||!counter_emitter_actor_live(m)||!r303_partner_landing_source(v->model,v->actor,0)||
     !m->partner_resource.file_extent_known||m->partner_resource.bytes!=v->model->enemy_entry->resource.bytes||
     m->partner_resource.file_extent!=v->model->enemy_entry->resource.file_extent||
     !m->partner_resource.source.owner||gh_game_objects_validate_source(m->partner_resource.source.owner,
       &m->partner_resource.source,m->partner_resource.bytes,m->partner_resource.file_extent)||
     gh_effect_est_at_00306030(v->creator,0x58,2,&est)||est.size!=16+0x2f0||w(est.bytes+4)!=1)return 0;
  return v->record.bytes==est.bytes+16&&w(v->record.bytes)==0x1e3e8010u&&
    w(v->record.bytes+4)==0x00c00000u&&v->record.bytes[0x133]==0x1a&&w(v->payload+0x110)==UINT32_MAX;
 }
 /* The 162C landing in EM0C uses the same part-zero 58:02 row.
  * The emitter keeps the issuing model and DAT after the clip changes. */
 if (v->model->work && v->model->enemy_entry &&
     ((gh_r201_pair205_death_model(v->model) && emitter_creator_record(v) &&
       emitter_creator_record(v)->r202_escort_death) ||
      (v->model->work->room == 0x202 && gh_enemy203_is_r202_entry(&v->model->enemy_entry->request, 0x202) &&
       v->model->enemy_entry->request.entry_number) ||
      (v->model->work->room == 0x206 && gh_r202_escort_model(v->model, v->actor) &&
       emitter_creator_record(v) && emitter_creator_record(v)->r202_escort_landing))) {
   const emitter_metadata *m = emitter_creator_record(v);
   gh_effect_view est;
   if (!m || !m->r202_escort_landing || !counter_emitter_actor_live(m) ||
       !(gh_r202_escort_model(v->model, v->actor) ||
         (gh_r201_pair205_death_model(v->model) && v->actor == &v->model->enemy_entry->object.view &&
          m->r202_escort_death)) || !m->partner_resource.file_extent_known ||
       m->partner_resource.bytes != v->model->enemy_entry->resource.bytes ||
       m->partner_resource.file_extent != v->model->enemy_entry->resource.file_extent ||
       !m->partner_resource.source.owner ||
       gh_game_objects_validate_source(m->partner_resource.source.owner, &m->partner_resource.source,
                                       m->partner_resource.bytes, m->partner_resource.file_extent) ||
       gh_effect_est_at_00306030(v->creator, 0x58, 2, &est) || est.size != 16 + 0x2f0 ||
       w(est.bytes + 4) != 1)
     return 0;
   return v->record.bytes == est.bytes + 16 && w(v->record.bytes) == 0x1e3e8010u &&
          w(v->record.bytes + 4) == 0x00c00000u && v->record.bytes[0x133] == 0x1a &&
          w(v->payload + 0x110) == UINT32_MAX;
 }
 /* EM0D can also issue 58:02 from the standing death sequence.
  * Its original part-zero EST is independent of the jump emitter. */
 if (v->model->work && v->model->work->room == 0x600 && standing_dust_source(v->model, v->actor) &&
     enemy_landing_emitter(v))
   return 1;
 /* A 58:02 emitter can also come from this actor's ordinary landing.
  * Select the jump path by the captured issuer before checking the live
  * model, so a later evade cannot claim a different emitter. */
 const emitter_metadata *landing = emitter_creator_record(v);
 if (v->model->work && v->model->enemy_entry &&
     (!gh_native_evade_dust_owner(v->model, v->actor) || (landing && landing->r206_jump_landing)) &&
     /* A pure R101 MD3 identity is not an EBC issue certificate.
      * Select this new path only for its captured landing emitter;
      * ordinary standing dust continues to its existing owner below. */
     (!r101_md3_ebc_landing_source(v->model, v->actor, 0) || (landing && landing->r206_jump_landing)) &&
     /*R204 native200 also has a pure75 landing identity. A death
      *standing-death root dust is not that issue: preserve the standing EST
      *route unless this very serial captured the real jump producer. */
     (!(v->model->work->room == 0x204 && v->model->motion_owner &&
        (gh_r204_3b7_death_resource(&v->model->motion_owner->b) ||
         gh_r204_unarmed_death_resource(&v->model->motion_owner->b))) ||
      (landing && landing->r206_jump_landing)) &&
     /* The R301 pair can issue the same part-zero record at D68
      * landing and again at death. Only the landing stores this receipt. */
     ((v->model->work->room != 0x300 &&
       !(v->model->motion_owner && gh_r301_em0c_jump_resource(&v->model->motion_owner->b))) ||
      (landing && landing->r206_jump_landing)) &&
     /* This actor also has standing death dust: only the exact
      * landing birth receipt may select the new retained landing lane. */
     (!(v->model->motion_owner && gh_r302_reinforcement_resource(&v->model->motion_owner->b)) ||
      (landing && landing->r206_jump_landing)) &&
     (!(v->model->motion_owner&&gh_r403_em06_resource(&v->model->motion_owner->b,0))||
      (landing&&landing->r206_jump_landing))&&
     r206_jump_landing_source(v->model, v->actor, 0)) {
   const emitter_metadata *m = landing;
   gh_effect_view est;
   if (!m || !m->r206_jump_landing || m->provider_model != v->model || !counter_emitter_actor_live(m) ||
       !m->partner_resource.file_extent_known ||
       m->partner_resource.bytes != v->model->enemy_entry->resource.bytes ||
       m->partner_resource.file_extent != v->model->enemy_entry->resource.file_extent ||
       !m->partner_resource.source.owner ||
       gh_game_objects_validate_source(m->partner_resource.source.owner, &m->partner_resource.source,
                                       m->partner_resource.bytes, m->partner_resource.file_extent) ||
       gh_effect_est_at_00306030(v->creator, 0x58, 2, &est) || est.size != 16 + 0x2f0 ||
       w(est.bytes + 4) != 1)
     return 0;
   return v->record.bytes == est.bytes + 16 && w(v->record.bytes) == 0x1e3e8010u &&
          w(v->record.bytes + 4) == 0x00c00000u && v->record.bytes[0x133] == 0x1a &&
          w(v->payload + 0x110) == UINT32_MAX;
 }
 if(transform_root_emitter(v,2)||enemy_landing_emitter(v)||r100_west_death_owner(v->actor,v->model->work))return 1;
 /* The original default fall SEQ retains its registered part-zero owner
  * for CORE58:2 while the emitter and its children finish. */
 if(v->initialized&&gh_enemy_entry_model_is_registered(v->model)){
  const gh_enemy_entry *entry=v->model->enemy_entry;
  const unsigned dep=entry->request.dependency_kind;
  /* The 254D1C landing also issues this row from its 5C0 clip. A linked
   * MD0 has a different runtime selector even though the factory says 200.
   * Its node and children can outlive both the landing and the hit. */
  const int owner=entry->request.dependency_flags?
     (linked_md0_owner(v->model,v->actor)&&entry->resource.file_extent>=0x5c8):
     /* MD2's ABC landing issues the same part-zero row. Keep the
      * published EST bound to its original actor after the clip advances. */
     (dep==0x20b&&v->model->work&&v->model->work->room==0x203?
       (v->model->motion_owner&&gh_actor_motion_r203_em0b_binding(&v->model->motion_owner->b)):
       dep==0x20a?registered_enemy_effect_owner(v->model,v->actor,0x20a,2,0xac4):
       gh_enemy_entry_model_is_default_counter(v->model)&&(dep==0x200||dep==0x202||dep==0x203)&&
       registered_enemy_effect_owner(v->model,v->actor,dep,dep==0x202?4:dep==0x203?1:0,0x5f0));
  gh_effect_view est;
  if(owner&&
     entry->b.effects&&!gh_effect_est_at_00306030(entry->b.effects,0x58,2,&est)&&
     est.bytes&&est.size==16+0x2f0&&w(est.bytes)==0x00545345u&&w(est.bytes+4)==1&&
     v->record.bytes==est.bytes+16&&w(v->record.bytes)==0x1e3e8010u&&
     w(v->record.bytes+4)==0x00c00000u&&v->record.bytes[0x133]==0x1a&&
     w(v->payload+0x110)==UINT32_MAX)return 1;
 }
 const uint8_t *r200=v->actor->bytes;
 if(v->model->work&&v->model->work->room==0x200&&v->actor->original_vtable214==0x4479c8&&
    (w(r200+0x2fc)>>16)==0x201&&w(r200+0x564)==0x21a&&!(w(r200+0x640)&0xffffu)&&
    (w(r200+0x2f4)&0xff00ffffu)==0x02000801u&&
    w(v->payload+0x110)==UINT32_MAX&&v->record.bytes[0x133]==0x1a&&
    w(v->record.bytes)==0x1e3e8010u&&w(v->record.bytes+4)==0x00c00000u)return 1;

 const uint8_t *actor=v->actor->bytes;
 if((w(actor+0x2fc)>>16)!=0x202)return 0;
 const uint32_t dependency=w(actor+0x564);
 const unsigned stamp=w(actor+0x640)&0xffffu;
 /* The SEQ submission selects CORE 58:02. The emitter keeps the registered
  * part-zero owner while its particles finish, even if the clip changes. */
 const int charge_part=dependency==0x20a&&stamp==2&&v->actor->size>0x1650&&actor[0x1650]==5&&
    gh_enemy_entry_model_is_registered(v->model)&&v->actor==&v->model->enemy_entry->object.view&&
    v->model->enemy_entry->request.appearance==5&&v->model->enemy_entry->resource.kind==0x202;
 const int gate_death=v->model->work&&v->model->work->room==0x102&&
    ((r102_gate_guard_effect_actor(v->actor)&&actor[0x2f4]==2)||
     em00_escape_effect_room(v->actor)==0x102||r102_gate_em0a_ground_actor(v->actor)||
     r102_em03_death_actor(v->actor)||charge_part)&&
    w(v->payload+0x110)==UINT32_MAX&&v->record.bytes[0x133]==0x1a&&
    w(v->record.bytes+4)==0x00c00000u;
 return (dependency==0x203&&stamp==19)||(dependency==0x200&&stamp==20)||
    (v->model->work&&v->model->work->room==0x100&&stamp8_attack_actor(v->actor))||gate_death||
    (dependency==0x20a&&!stamp&&v->actor->size>0x1650&&actor[0x1650]==3);
}

/* Original1C9268 registers internal206; both complete authored EST rows. */
static int om3ae_effect_record(const gh_game_effects *e,uint32_t profile,gh_effect_view row)
{
 if(profile!=0x00010206u||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;if(lookup_est(e,0x206,1,&est)||est.size!=16+2*0x2f0||w(est.bytes+4)!=2)return 0;
 for(unsigned i=0;i<2;i++)if(row.bytes==est.bytes+16+i*0x2f0){
  uint64_t hash=UINT64_C(14695981039346656037);
  for(unsigned j=0;j<0x2f0;j++)hash=(hash^row.bytes[j])*UINT64_C(1099511628211);
  return hash==(i?UINT64_C(0x64d57426f49cec2a):UINT64_C(0x42dfa578b340073d));
 }
 return 0;
}
static int om3ae_captured_owner(const gh_game_effects *e,const object_effect_owner *c,
 const gh_object_source_witness *source,const gh_title_player_view *actor)
{
 if(!c||!source||!c->pools||!c->handle||!c->factory||!c->model||!actor)return 0;
 void *same=NULL;if(gh_room_object_lookup(c->pools,c->handle,GH_ROOM_OBJECT_OM,c->factory,&same)||!same)return 0;
 const gh_om_object *o=same;const gh_om_factory *f=NULL;
 if(!o->initialization||c->model!=&o->initialization->model||actor!=&o->view||
    gh_om3ae_registered_owner(c->model,&f)!=o||f!=c->factory||source->owner!=o->resource_manager||
    gh_game_objects_validate_source(source->owner,source,o->resource.bytes,o->resource.file_extent))return 0;
 return ((const gh_om382_state*)o->initialization)->pod_effects==e;
}
static int om365_effect_record(const gh_game_effects *effects,uint32_t profile,gh_effect_view row)
{
  if (profile == 0x001f00bdu) {
    if (!row.bytes || row.size != 0x2f0)
      return 0;
    gh_effect_view est;
    if (gh_effect_est_at_00306030(effects, 0xbd, 0x1f, &est) || !est.bytes || est.size != 16 + 3 * 0x2f0 ||
        w(est.bytes + 4) != 3)
      return 0;
    static const uint64_t hashes[] = {UINT64_C(0xfaf20d26ee09a381), UINT64_C(0xfaf7f5c7cde1f96e),
                                      UINT64_C(0xe8addf95507cdd1b)};
    for (unsigned i = 0; i < 3; i++)
      if (row.bytes == est.bytes + 16 + i * 0x2f0) {
        uint64_t hash = UINT64_C(14695981039346656037);
        for (unsigned j = 0; j < 0x2f0; j++)
          hash = (hash ^ row.bytes[j]) * UINT64_C(1099511628211);
        return hash == hashes[i];
      }
    return 0;
  }
 if((profile!=0x00510058u&&profile!=0x00530058u)||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;const unsigned index=profile>>16,count=index==0x51?3:1;
 if(gh_effect_est_at_00306030(effects,0x58,index,&est)||!est.bytes||est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 static const uint64_t hashes[]={UINT64_C(0x47909b26f48ab532),UINT64_C(0x0921638782a7d4c7),UINT64_C(0xe28cabd2aa1b2fa6),UINT64_C(0x3ab839260f1b385b)};
 for(unsigned i=0;i<count;i++)if(row.bytes==est.bytes+16+i*0x2f0){uint64_t hash=UINT64_C(14695981039346656037);
  for(unsigned k=0;k<0x2f0;k++)hash=(hash^row.bytes[k])*UINT64_C(1099511628211);
  return hash==hashes[(index==0x51?0:3)+i];
 }
 return 0;
}
static int om365_captured_owner(const object_effect_owner *owner,const gh_object_source_witness *source,const gh_title_player_view *actor)
{
 if(!owner||!source||!object_owner_live(owner))return 0;
 const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om_r202_dagger_owner(owner->model,&factory);
 return object&&factory==owner->factory&&object->handle==owner->handle&&actor==&object->view&&source->owner==object->resource_manager&&
  !gh_game_objects_validate_source(source->owner,source,object->resource.bytes,object->resource.file_extent);
}
static int object_effect_record(const gh_game_effects *effects,uint32_t profile,gh_effect_view record){
 if(profile==0x000600aeu)return em56_ae6_row(effects,record);
 if(profile==0x00400058u)return em0d25_projectile_row(effects,0x40,record);
 if(profile==0x001a00cdu)return om373_effect_row(effects,0x1a,record);
 if(profile==0x001900cdu)return om36a_effect_row(effects,0x19,record);
 if(profile==0x00510058u||profile==0x00530058u||profile==0x001f00bdu)return om365_effect_record(effects,profile,record);
 if(profile==0x00010206u)return om3ae_effect_record(effects,profile,record);
 if(!record.bytes||record.size!=0x2f0||(profile&0xffffu)||!(profile>>16))return 0;
 gh_effect_view est;if(lookup_est(effects,0,profile>>16,&est)||!est.bytes||est.size<16||w(est.bytes)!=0x545345)return 0;
 const uint32_t count=w(est.bytes+4);if(count>(est.size-16)/0x2f0)return 0;
 for(unsigned i=0;i<count;i++)if(record.bytes==est.bytes+16+i*0x2f0){
  const uint8_t *row=est.bytes+16+i*0x2f0;const uint32_t flags=w(row);
  if(profile==0x002d0000u&&i==0&&count==2)
   return flags==0x1e3e0010u&&w(row+4)==0x00800000u&&w(row+0xbc)==0x00ff0001u&&
      w(row+0xc0)==0x00010000u&&w(row+0x128)==0xff000000u&&
      w(row+0x130)==0x18000001u&&!w(row+0x134)&&!w(row+0x2a0)&&
      row[0x28f]==1&&row[0x290]==2&&row[0x291]==1&&row[0x292]==1&&!row[0x293];
  return !row[0x128]&&!row[0x136]&&(int8_t)row[0xbe]>=0&&
    (row[0x133]==0||row[0x133]==0x1a)&&w(row+4)==0x00c00000u&&
    (flags==0x1efe8010u||flags==0x1efe0010u||flags==0x1e3e8010u)&&
    row[0x28f]==1&&row[0x290]==2&&row[0x291]==1&&row[0x292]==1&&row[0x293]==1;
 }
 return 0;
}
static int om31f_effect_record(const gh_game_effects*effects,uint32_t profile,gh_effect_view row)
{
 if(profile!=0x10001||!row.bytes||row.size!=0x2f0)return 0;gh_effect_view est;
 if(gh_effect_est_at_00306030(effects,1,1,&est)||!est.bytes||est.size<16+0x2f0||w(est.bytes+4)!=1||row.bytes!=est.bytes+16)return 0;
 const uint8_t*r=row.bytes;return w(r)==0x1e308010&&w(r+4)==0x00800000&&r[0xbe]==0xff&&!r[0x128]&&r[0x133]==0x26&&!r[0x136]&&r[0x12e]==34&&
  !w(r+0x13c)&&w(r+0x140)==0x3d4ccccd&&!w(r+0x148)&&!w(r+0x14c)&&w(r+0x18c)==2&&!r[0x28e];
}
/* Exact two original OM1F/177:1 rows, including the ground-dust and
 * camera-shake payloads; the independent room1:1 ambient remains distinct. */
static int om31f_impact_record(const gh_game_effects *effects,uint32_t profile,gh_effect_view row)
{
 if(profile!=0x00010177u||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;if(gh_effect_est_at_00306030(effects,0x177,1,&est)||!est.bytes||
    est.size<16+2*0x2f0||w(est.bytes+4)!=2)return 0;
 for(unsigned i=0;i<2;i++)if(row.bytes==est.bytes+16+i*0x2f0){
  uint64_t hash=UINT64_C(14695981039346656037);
  for(unsigned j=0;j<0x2f0;j++)hash=(hash^row.bytes[j])*UINT64_C(1099511628211);
  return hash==(i?UINT64_C(0x20d5a22dd34a5ddb):UINT64_C(0x6f9524cde1c72fa2));
 }
 return 0;
}
/* 17EC98 owns27D:1's fifteen class0/ESP00 part0 rows. Row hashes pin the
 * supplied authored variations; registry and captured generation own lifetime. */
static int om425_effect_record(const gh_ol25_state*s,gh_effect_view row)
{
 if(!s||!row.bytes||row.size!=0x2f0||!s->effect_data.bytes)return 0;
 gh_bundle bank;gh_bundle_entry tbl;if(gh_bundle_open(s->effect_data.bytes,s->effect_data.size,&bank)||
  gh_bundle_find(&bank,"TBL",1,&tbl)||tbl.size<8)return 0;
 const uint32_t off=w(tbl.bytes+4);if(off>tbl.size||16+15*0x2f0>tbl.size-off)return 0;
 const uint8_t*est=tbl.bytes+off;if(w(est)!=0x545345||w(est+4)!=15)return 0;
 static const uint64_t hashes[]={UINT64_C(0x58977477bd62ced5),UINT64_C(0x288e8739c4c693e3),UINT64_C(0x1fefe54da3c10de3),UINT64_C(0x4d5a6dfb8cb3a363),UINT64_C(0x55f90fe7adb92963),UINT64_C(0xccfc9c575c7d669c),UINT64_C(0xafb0c7bc43ad16d1),UINT64_C(0x0fd1c6a7ba5a632a),UINT64_C(0xc842219757bb0945),UINT64_C(0x1ffbd6708044ad7e),UINT64_C(0x0dd9ba5acaedd17d),UINT64_C(0x57703cef126d12fc),UINT64_C(0x4ed19b02f1678cfc),UINT64_C(0xffe8cb0ee9f63a7c),UINT64_C(0x08876cfb0afbc07c)};
 for(unsigned i=0;i<15;i++)if(row.bytes==est+16+i*0x2f0){
  uint64_t h=UINT64_C(14695981039346656037);for(unsigned j=0;j<0x2f0;j++)h=(h^row.bytes[j])*UINT64_C(1099511628211);
  return h==hashes[i];
 }
 return 0;
}
static const gh_ol25_state *om425_captured_owner(const object_effect_owner*c,const gh_object_source_witness*source,const gh_title_player_view*actor)
{
 if(!c||!source||!c->pools||!c->handle||!c->factory||!c->model||!actor)return NULL;
 void*same=NULL;if(gh_room_object_lookup(c->pools,c->handle,GH_ROOM_OBJECT_OM,c->factory,&same)||!same)return NULL;
 const gh_om_object*o=same;if(!o->initialization||c->model!=&o->initialization->model||actor!=&o->view)return NULL;
 const gh_om_factory*f=NULL;if(gh_ol25_registered_owner(c->model,&f)!=o||f!=c->factory||
  source->owner!=o->resource_manager||gh_game_objects_validate_source(source->owner,source,o->resource.bytes,o->resource.file_extent))return NULL;
 return (const gh_ol25_state*)o->initialization;
}
static int om425_emitter_bound(const gh_game_effects*e,const gh_effect_emitter_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->initialized||!v->payload||v->payload_size!=0x260||
  !v->actor||v->actor!=v->selector||!v->model||!v->part||w(v->payload+0x18c)!=0x0001027du||
  w(v->payload+0x110)!=UINT32_MAX||v->payload[0x1ec]!=0xff||w(v->payload+0x1e8))return 0;
 const uintptr_t at=(uintptr_t)v->payload,base=(uintptr_t)e->native->emitters;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned i=(unsigned)((at-base)/0x260u);const emitter_metadata*m=e->native->slots+i;
 const gh_ol25_state*s=om425_captured_owner(&m->object,&m->source,v->actor);
 return s&&s->effects==e&&m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&m->record==v->record.bytes&&
  m->actor==v->actor&&m->selector==v->selector&&m->model==v->model&&m->object.model==v->model&&
  !m->part_index&&v->model->part_count&&v->part==v->model->parts&&m->part_handle==v->part->handle&&om425_effect_record(s,v->record)&&
  (w(e->native->emitters+0x26000+(i>>5)*4)&(UINT32_C(0x80000000)>>(i&31)));
}
static int om425_particle_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||v->type||
  !v->actor||v->actor!=v->selector||w(v->payload+0x23a)!=0x0001027du||w(v->payload+0x10c)!=UINT32_MAX)return 0;
 const uintptr_t at=(uintptr_t)v->payload,base=(uintptr_t)e->native->esp;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned i=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+i;
 const gh_ol25_state*s=om425_captured_owner(&m->object,&m->source,v->actor);
 return s&&s->effects==e&&m->associated&&!m->quiesced&&m->serial==v->serial&&m->record.bytes==v->record.bytes&&
  m->actor==v->actor&&m->selector==v->selector&&!m->type&&m->object_profile==0x0001027du&&om425_effect_record(s,v->record)&&
  (w(e->native->esp+0x100000+(i>>5)*4)&(UINT32_C(0x80000000)>>(i&31)));
}

static int om31f_captured_owner(const object_effect_owner*m,const gh_title_player_view*actor)
{
 if(!m||!m->model||!actor)return 0;const gh_om_factory*f=NULL;const gh_om_object*o=gh_om31f_registered_owner(m->model,&f);
 return o&&actor==&o->view&&m->factory==f&&m->pools==m->model->pools&&m->handle==o->handle;
}
static int om31f_emitter_bound(const gh_game_effects*effects,const gh_effect_emitter_view*v)
{
 if(!effects||!effects->native||effects->native->owner!=effects||!v||!v->initialized||!v->payload||v->payload_size!=0x260||!v->actor||v->actor!=v->selector||v->model||v->part||
  w(v->payload+0x110)!=1||!om31f_effect_record(effects,w(v->payload+0x18c),v->record))return 0;
 uintptr_t at=(uintptr_t)v->payload,base=(uintptr_t)effects->native->emitters;if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata*m=effects->native->slots+slot;
 return m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&m->record==v->record.bytes&&m->actor==v->actor&&m->selector==v->selector&&!m->model&&om31f_captured_owner(&m->object,v->actor)&&
  (w(effects->native->emitters+0x26000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}
static int om31f_impact_emitter_bound(const gh_game_effects *effects,const gh_effect_emitter_view *v)
{
 if(!effects||!effects->native||effects->native->owner!=effects||!v||!v->initialized||!v->payload||
    v->payload_size!=0x260||!v->actor||v->actor!=v->selector||!v->model||!v->part||w(v->payload+0x110)||
    !om31f_impact_record(effects,w(v->payload+0x18c),v->record))return 0;
 const uintptr_t at=(uintptr_t)v->payload,base=(uintptr_t)effects->native->emitters;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata *m=effects->native->slots+slot;
 return m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&m->record==v->record.bytes&&
  m->actor==v->actor&&m->selector==v->selector&&m->model==v->model&&m->object.model==v->model&&
  om31f_captured_owner(&m->object,v->actor)&&m->source.owner&&
  !gh_game_objects_validate_source(m->source.owner,&m->source,v->record.bytes,0x2f0)&&
  m->part_index==v->record.bytes[0xbe]&&m->part_index<v->model->part_count&&v->part==v->model->parts+m->part_index&&
  m->part_handle==v->part->handle&&
  (w(effects->native->emitters+0x26000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}
static int om31f_impact_particle_bound(const gh_game_effects *effects,const gh_effect_esp_view *v)
{
 if(!effects||!effects->native||effects->native->owner!=effects||!v||!v->payload||v->payload_size!=0x400||
    !v->actor||v->actor!=v->selector||(v->type!=0x1a&&v->type!=0x18))return 0;
 const uintptr_t at=(uintptr_t)v->payload,base=(uintptr_t)effects->native->esp;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata *m=effects->native->esps+slot;
 return m->associated&&!m->quiesced&&m->serial==v->serial&&m->record.bytes==v->record.bytes&&m->actor==v->actor&&
  m->selector==v->selector&&m->type==v->type&&v->type==v->record.bytes[0x133]&&
  m->object_profile==0x00010177u&&w(v->payload+0x23a)==m->object_profile&&!w(v->payload+0x10c)&&
  om31f_impact_record(effects,m->object_profile,v->record)&&om31f_captured_owner(&m->object,v->actor)&&
  m->source.owner&&!gh_game_objects_validate_source(m->source.owner,&m->source,v->record.bytes,0x2f0)&&
  (w(effects->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}
static int om31f_particle_bound(const gh_game_effects*effects,const gh_effect_esp_view*v)
{
 if(!effects||!effects->native||effects->native->owner!=effects||!v||!v->payload||v->payload_size!=0x400||v->type!=0x26||!v->actor||v->actor!=v->selector||w(v->payload+0x10c)!=1)return 0;
 uintptr_t at=(uintptr_t)v->payload,base=(uintptr_t)effects->native->esp;if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=effects->native->esps+slot;
 return m->associated&&!m->quiesced&&m->serial==v->serial&&m->record.bytes==v->record.bytes&&m->actor==v->actor&&m->selector==v->selector&&m->type==v->type&&m->object_profile==w(v->payload+0x23a)&&
  om31f_effect_record(effects,m->object_profile,v->record)&&om31f_captured_owner(&m->object,v->actor)&&
  (w(effects->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}
static int om359_explosion_row(const gh_game_effects *e, gh_effect_view row)
{
  gh_effect_view est;
  if (!e || !row.bytes || row.size != 0x2f0 || gh_effect_est_at_00306030(e, 0, 7, &est) || !est.bytes ||
      est.size < 16 + 4 * 0x2f0 || w(est.bytes + 4) != 4)
    return 0;
  static const uint64_t hashes[4] = {UINT64_C(0x81530336d2bb8b33), UINT64_C(0x78ba1a110515a721),
                                     UINT64_C(0x40ca6769575c9790), UINT64_C(0xfb64f43cbc6cd375)};
  for (unsigned i = 0; i < 4; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0) {
      uint64_t hash = UINT64_C(14695981039346656037);
      for (unsigned j = 0; j < 0x2f0; j++)
        hash = (hash ^ row.bytes[j]) * UINT64_C(1099511628211);
      return hash == hashes[i];
    }
  return 0;
}
static int om359_explosion_emitter(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->initialized || !v->payload ||
      v->payload_size != 0x260 || v->actor || v->selector || v->model || v->part ||
      w(v->payload + 0x18c) != 0x00070000u || w(v->payload + 0x110) != UINT32_MAX ||
      !om359_explosion_row(e, v->record))
    return 0;
  const uintptr_t base = (uintptr_t)e->native->emitters, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x260u);
  const emitter_metadata *m = e->native->slots + slot;
  return m->r201_om359_explosion && m->associated && m->initialized && !m->quiesced &&
         m->serial == v->serial && m->record == v->record.bytes && !m->actor && !m->selector && !m->model &&
         (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}
static int om359_explosion_particle(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      v->actor || v->selector || v->type || w(v->payload + 0x23a) != 0x00070000u ||
      w(v->payload + 0x10c) != UINT32_MAX || !om359_explosion_row(e, v->record))
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  return m->r201_om359_explosion && m->associated && !m->quiesced && m->serial == v->serial &&
         m->record.bytes == v->record.bytes && !m->actor && !m->selector &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}
static int om359_effect_record(const gh_game_effects *effects,uint32_t profile,gh_effect_view row)
{
 const unsigned index=profile>>16;
 const unsigned count=om359_est_count(index);
 if((profile&0xffffu)!=1||!count||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(effects,1,index,&est)||!est.bytes||est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 for(unsigned i=0;i<count;i++)if(row.bytes==est.bytes+16+i*0x2f0){
  const uint8_t *r=row.bytes;
  if (om359_sequence_index(index) || index == 10) {
    /* Disambiguate the three authored variants, including entries with
     * identical particle types but different lifetime and part data. */
    static const uint64_t hashes[15][10] = {
        [4] = {UINT64_C(0x6cb8fd48f196d448), UINT64_C(0x330f85862c4c8357), UINT64_C(0xed696d20aee5a8b9),
               UINT64_C(0x5bc17f7aafd76113), UINT64_C(0xc1cddb47017e2ffc), UINT64_C(0xe798bcc2499ab9f7),
               UINT64_C(0x3c0a4178ed93bdbe), UINT64_C(0x67ef624ae783d8df), UINT64_C(0xb0ac664b5b257440),
               UINT64_C(0x77406720e867512d)},
        [5] = {UINT64_C(0xd11de239fbc54be2), UINT64_C(0x10a74bd65d4e0fe2), UINT64_C(0x0f9eebff4b168b2b),
               UINT64_C(0x5bc17f7aafd76113), UINT64_C(0xc1cddb47017e2ffc), UINT64_C(0x8f03d75c71b655a6),
               UINT64_C(0xacf41f0e90c958fe), UINT64_C(0x88d0ca24403d2bc8), UINT64_C(0xa7dbed7b80fa0480),
               UINT64_C(0x941e06ec3252c594)},
        [6] = {UINT64_C(0xf48d42a717f13ded), UINT64_C(0xe28d3bc623a5ff70), UINT64_C(0xdcbb2e3a192b5e98),
               UINT64_C(0x5bc17f7aafd76113), UINT64_C(0xc1cddb47017e2ffc), UINT64_C(0x7b0d237cf35daf5b),
               UINT64_C(0x9e985193a0eaff56), UINT64_C(0x7ad8587f0ac42efb), UINT64_C(0x046c857c0a1d05b7),
               UINT64_C(0x9a3d66e5912c9011)},
        [7] = {UINT64_C(0xb210400330f10ed1), UINT64_C(0xbc8ff28a59a45414), UINT64_C(0x7f54c07e0446f039),
               UINT64_C(0xa1d9064b364ed9d8), UINT64_C(0x12b3103f3ed1b7cf), UINT64_C(0xa92f1766c3728f3e),
               UINT64_C(0xe358affcdf9e8aba), UINT64_C(0x875b385ee2dd9884)},
        [8] = {UINT64_C(0xc579cd0ac298ee20), UINT64_C(0x0596d4ba7c102461), UINT64_C(0x7f54c07e0446f039),
               UINT64_C(0xa1d9064b364ed9d8), UINT64_C(0x718aecbd649bfae6), UINT64_C(0x0940633ba11cd07e),
               UINT64_C(0x5e23a8e13523107a), UINT64_C(0x1f381545b27a9a44)},
        [9] = {UINT64_C(0x5f6626190f92dd97), UINT64_C(0x998931fee7dfc4fe), UINT64_C(0x7f54c07e0446f039),
               UINT64_C(0xa1d9064b364ed9d8), UINT64_C(0x213bf7f167f0db3f), UINT64_C(0x5b50d6e7ac02c766),
               UINT64_C(0xd217b15458abb012), UINT64_C(0x8c30677ab47f8587)},
        [10] = {UINT64_C(0x094bf0283133a508), UINT64_C(0xac83fac5b463a16a), UINT64_C(0x2f8e6db4944b9ee8),
                UINT64_C(0x40519990a27ca842), UINT64_C(0xb91957cc447f601b), UINT64_C(0x946ea0bc0b4333d2),
                UINT64_C(0x7c121503315cba9e), UINT64_C(0xe54f3042e538daf6)},
        [12] = {UINT64_C(0x6f1a9df93f98532f), UINT64_C(0x62e5b8e3cb515932)},
        [13] = {UINT64_C(0x6f812fbc7483ab6f), UINT64_C(0x2691ab1fcf5e5972)},
        [14] = {UINT64_C(0x839778061870e41f), UINT64_C(0x268a53346793fba5)}};
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned j = 0; j < 0x2f0; j++)
      hash = (hash ^ r[j]) * UINT64_C(1099511628211);
    return hash == hashes[index][i];
  }
  if(r[0x128]||r[0x136]||w(r+4)!=0x00800000u)return 0;
  if(index==3)return w(r)==0x1e308010u&&r[0xbe]==0xff&&r[0x133]==0x26&&r[0x12e]==37&&
    !w(r+0x13c)&&w(r+0x140)==0x3dcccccdu&&!w(r+0x148)&&!w(r+0x14c)&&w(r+0x18c)==5&&!r[0x28e];
  return w(r)==0x1efe8010u&&r[0xbe]==8+3*i&&!r[0x133]&&r[0x12e]==132&&r[0x28e]==2;
 }
 return 0;
}
static int om359_issued_mode(unsigned index, uint32_t mode)
{
  if (om359_sequence_index(index))
    return mode == (index <= 6 ? UINT32_MAX : 1u);
  return (index == 3 || index == 10 || index == 11) && mode == index;
}
static int om359_captured_owner(const object_effect_owner *captured,const gh_title_player_view *actor)
{
 if(!captured||!actor||!captured->model||!captured->handle)return 0;
 const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om359_registered_owner(captured->model,&factory);
 return object&&actor==&object->view&&object->handle==captured->handle&&factory==captured->factory&&
   captured->pools==captured->model->pools;
}
static int om359_emitter_bound(const gh_game_effects *effects,const gh_effect_emitter_view *v,int root)
{
 if(!effects||!effects->native||effects->native->owner!=effects||!v||!v->initialized||!v->payload||
    v->payload_size!=0x260||!v->actor||v->actor!=v->selector||
    !om359_effect_record(effects,w(v->payload+0x18c),v->record))return 0;
 const unsigned index=w(v->payload+0x18c)>>16;
 if(!om359_issued_mode(index,w(v->payload+0x110))||(root ? index != 3 : index == 3)||
    (root?(v->model||v->part):(!v->model||!v->part)))return 0;
 const uintptr_t base=(uintptr_t)effects->native->emitters,at=(uintptr_t)v->payload;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata *m=effects->native->slots+slot;
 return m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&m->record==v->record.bytes&&
   m->actor==v->actor&&m->selector==v->selector&&m->model==v->model&&
   om359_captured_owner(&m->object,v->actor)&&
   (root||(!root&&m->object.model==v->model&&m->part_index==v->record.bytes[0xbe]&&
      m->part_index<v->model->part_count&&v->part==v->model->parts+m->part_index&&m->part_handle==v->part->handle))&&
   (w(effects->native->emitters+0x26000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}
static int om359_particle_bound(const gh_game_effects *effects,const gh_effect_esp_view *v)
{
 if(!effects||!effects->native||effects->native->owner!=effects||!v||!v->payload||v->payload_size!=0x400||
    !v->actor||v->actor!=v->selector||!v->record.bytes||v->type!=v->record.bytes[0x133]||
    (v->type!=0&&v->type!=1&&v->type!=4&&v->type!=7&&v->type!=0x18&&v->type!=0x1a&&v->type!=0x14&&v->type!=0x26))return 0;
 const uintptr_t base=(uintptr_t)effects->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata *m=effects->native->esps+slot;
 const unsigned index=m->object_profile>>16;
 return m->associated&&!m->quiesced&&m->serial==v->serial&&m->record.bytes==v->record.bytes&&
   m->actor==v->actor&&m->selector==v->selector&&m->type==v->type&&
   m->object_profile==w(v->payload+0x23a)&&om359_issued_mode(index,w(v->payload+0x10c))&&
   om359_effect_record(effects,m->object_profile,v->record)&&om359_captured_owner(&m->object,v->actor)&&
   (w(effects->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}

/* 1A5540 SetEffect(1,2,-1,-1): the selected room EFF TBL1 owns all seven rows. */
static int om350_effect_record(const gh_game_effects*effects,uint32_t profile,gh_effect_view row)
{
  if (profile == 0x000b0001u) {
    if (!row.bytes || row.size != 0x2f0)
      return 0;
    gh_effect_view est;
    if (gh_effect_est_at_00306030(effects, 1, 0xb, &est) || !est.bytes || est.size != 16 + 7 * 0x2f0 ||
        w(est.bytes + 4) != 7)
      return 0;
    static const uint64_t hashes[] = {UINT64_C(0x9a068a1aede24dee), UINT64_C(0xe49baba01cb6257b),
                                      UINT64_C(0x776907fb5d9f140f), UINT64_C(0x07faaad24fa4fb7f),
                                      UINT64_C(0x9a3cdb44e4cf3f31), UINT64_C(0xde6e82b5a7694e07),
                                      UINT64_C(0x41203dcf0764e287)};
    for (unsigned i = 0; i < 7; i++)
      if (row.bytes == est.bytes + 16 + i * 0x2f0) {
        uint64_t hash = UINT64_C(14695981039346656037);
        for (unsigned j = 0; j < 0x2f0; j++)
          hash = (hash ^ row.bytes[j]) * UINT64_C(1099511628211);
        return hash == hashes[i];
      }
    return 0;
  }
 if(profile!=0x00020001u||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;if(gh_effect_est_at_00306030(effects,1,2,&est)||!est.bytes||est.size<16+7*0x2f0||w(est.bytes+4)!=7)return 0;
 static const uint32_t flags[]={0x1e3e0010,0x1ef60010,0x1ef60010,0x1efe8010,0x1efe8010,0x1e3e0010,0x1efe8010};
 static const uint8_t methods[]={0,7,132,7,132,0,132};
 for(unsigned i=0;i<7;i++)if(row.bytes==est.bytes+16+i*0x2f0){const uint8_t*r=row.bytes;
  return w(r)==flags[i]&&w(r+4)==(i==0||i==5?0x00802000u:0x00800000u)&&!r[0xbe]&&!r[0x128]&&!r[0x136]&&r[0x12e]==methods[i]&&r[0x133]==(i==0||i==5?0x18:0);
 }
 return 0;
}
static int om3bb_effect_record(const gh_game_effects *effects,uint32_t profile,gh_effect_view row)
{
 const unsigned index=profile>>16;
 if((profile&0xffffu)!=1||(index!=1&&index!=2)||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;const unsigned count=index==1?6:2;
 if(gh_effect_est_at_00306030(effects,1,index,&est)||!est.bytes||est.size<16+count*0x2f0||
    w(est.bytes+4)!=count)return 0;
 for(unsigned i=0;i<count;i++)if(row.bytes==est.bytes+16+i*0x2f0){
  const uint8_t *r=row.bytes;
  static const uint8_t methods[]={14,14,14,6,99,132};
  return !r[0xbe]&&!r[0x128]&&!r[0x136]&&
    r[0x133]==(index==1&&i==4?9:0)&&
    r[0x12e]==(index==1?methods[i]:i?0:132)&&
    w(r)==(index==1?(i<3?0x1efee010u:i==4?0x1e3e8010u:0x1efe8010u):0x1efe8010u)&&
    w(r+4)==(index==1?0x00880000u:0x00800000u);
 }
 return 0;
}

static int om350_effect_owner(const object_effect_owner*c,const gh_object_source_witness*source,const gh_actor_model*m,const gh_title_player_view*a)
{
 if(!c||!source||!m||!a||!object_owner_live(c)||c->model!=m)return 0;
 const gh_om_factory *ol_factory = NULL;
 const gh_om_object *ol = gh_ol0e_registered_owner(m, &ol_factory);
 if (ol)
   return m->work && m->work->room == 0x700 && ol->handle == c->handle && ol_factory == c->factory &&
          c->pools == m->pools && a == &ol->view && source->owner == ol->resource_manager &&
          source->owner_identity == ol->resource.source.owner_identity &&
          source->generation == ol->resource.source.generation && source->bytes == ol->resource.bytes &&
          !gh_game_objects_validate_source(ol->resource_manager, source, ol->resource.bytes,
                                           ol->resource.file_extent);
 const gh_om_factory*f=NULL;const gh_om_object*o=gh_om350_registered_owner(m,&f);
 if(!o||o->handle!=c->handle||f!=c->factory||c->pools!=m->pools||a!=&o->view||source->owner!=o->resource_manager||source->generation!=o->resource.source.generation||gh_game_objects_validate_source(o->resource_manager,source,o->resource.bytes,o->resource.file_extent))return 0;
 const gh_om350_state*s=(const gh_om350_state*)o->initialization;
 return s->effect.complete&&s->common.bindings->effects&&s->effect.owner==s->common.bindings->effects->storage.effects;
}
static int om350_emitter_bound(const gh_game_effects*e,const gh_effect_emitter_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->initialized||!v->payload||v->payload_size!=0x260||!v->model||!v->part||v->actor!=v->selector||
    w(v->payload+0x110)!=UINT32_MAX||v->payload[0x1ec]!=0xff||w(v->payload+0x1e8)||!om350_effect_record(e,w(v->payload+0x18c),v->record))return 0;
 const uintptr_t base=(uintptr_t)e->native->emitters,at=(uintptr_t)v->payload;if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata*m=e->native->slots+slot;
 return m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&m->record==v->record.bytes&&m->actor==v->actor&&m->selector==v->selector&&m->model==v->model&&
   !m->part_index&&v->part==v->model->parts&&m->part_handle==v->part->handle&&om350_effect_owner(&m->object,&m->source,v->model,v->actor)&&
   (w(e->native->emitters+0x26000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}
static int om350_particle_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||!v->actor||v->actor!=v->selector||!v->record.bytes||
    (v->type!=0&&v->type!=0x18&&v->type!=7)||v->type!=v->record.bytes[0x133]||w(v->payload+0x10c)!=UINT32_MAX)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 return m->associated&&!m->quiesced&&m->serial==v->serial&&m->record.bytes==v->record.bytes&&m->actor==v->actor&&m->selector==v->selector&&m->type==v->type&&
   m->object_profile==w(v->payload+0x23a)&&om350_effect_record(e,m->object_profile,v->record)&&om350_effect_owner(&m->object,&m->source,m->object.model,v->actor)&&
   (w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}
static int om3bb_effect_owner(const object_effect_owner *captured,const gh_actor_model *model,
 const gh_title_player_view *actor)
{
 if(!model||!captured||!captured->handle||captured->model!=model||!actor)return 0;
 const gh_om_factory *factory=NULL;const gh_om_object *object=gh_om3bb_registered_owner(model,&factory);
 return object&&object->handle==captured->handle&&factory==captured->factory&&
   captured->pools==model->pools&&actor==&object->view;
}

static int om3bb_emitter_bound(const gh_game_effects *effects,const gh_effect_emitter_view *v)
{
 if(!effects||!effects->native||effects->native->owner!=effects||!v||!v->initialized||
    !v->payload||v->payload_size!=0x260||v->actor!=v->selector||!v->model||!v->part||
    v->part!=v->model->parts||w(v->payload+0x110)||
    !om3bb_effect_record(effects,w(v->payload+0x18c),v->record))return 0;
 const uintptr_t base=(uintptr_t)effects->native->emitters,at=(uintptr_t)v->payload;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata *m=effects->native->slots+slot;
 return m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&
   m->record==v->record.bytes&&m->actor==v->actor&&m->selector==v->selector&&m->model==v->model&&
   !m->part_index&&m->part_handle==v->part->handle&&om3bb_effect_owner(&m->object,v->model,v->actor)&&
   (w(effects->native->emitters+0x26000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}

static int om3bb_particle_bound(const gh_game_effects *effects,const gh_effect_esp_view *v)
{
 if(!effects||!effects->native||effects->native->owner!=effects||!v||!v->payload||v->payload_size!=0x400||
    v->actor!=v->selector||!v->record.bytes||v->type!=v->record.bytes[0x133]||
    (v->type!=0&&v->type!=9)||w(v->payload+0x10c))return 0;
 const uintptr_t base=(uintptr_t)effects->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata *m=effects->native->esps+slot;
 return m->associated&&!m->quiesced&&m->serial==v->serial&&m->record.bytes==v->record.bytes&&
   m->actor==v->actor&&m->selector==v->selector&&m->type==v->type&&
   m->object_profile==w(v->payload+0x23a)&&om3bb_effect_record(effects,m->object_profile,v->record)&&
   om3bb_effect_owner(&m->object,m->object.model,v->actor)&&
   (w(effects->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}

/* Both OM3BE emitters attach three sprite rows to part zero.
 * The captured subtype selects the owning object and the original EST. */
static const gh_om_object *sprite_projectile_owner(const gh_actor_model *model,unsigned profile)
{
 if(profile==4){const gh_om_object *o=gh_om3be_em56_registered_owner(model,NULL);
  return o&&w(o->view.bytes+0x610)==26?o:NULL;}
 if(profile==3)return gh_om3be_r704_registered_owner(model,NULL);
 if (profile == 1 || profile == 5) {
   const gh_om_object *o = gh_om3be_r202_em50_registered_owner(model, NULL);
   return o && w(o->view.bytes + 0x610) == (profile == 5 ? 1u : 0u) ? o : NULL;
 }
 if(profile!=2)return NULL;
 const gh_om_object *o=gh_om3be_r801_registered_owner(model,NULL);
 return o&&w(o->view.bytes+0x610)==31?o:NULL;
}
static int sprite_projectile_row(const gh_game_effects *effects,gh_effect_view row,unsigned profile)
{
 if(profile==5)return r202_selector1_row(effects,row,UINT32_MAX);
 if(profile==4)return em56_core3c_row(effects,row);
  if (profile == 3) {
    gh_effect_view est = {0};
    if (!row.bytes || row.size != 0x2f0 || gh_effect_est_at_00306030(effects, 0xbd, 2, &est) ||
        !est.bytes || est.size < 16 + 4 * 0x2f0 || w(est.bytes + 4) != 4)
      return 0;
    for (unsigned i = 0; i < 4; i++)
      if (row.bytes == est.bytes + 16 + i * 0x2f0)
        return r704_projectile_row(row.bytes, i);
    return 0;
  }
 if(profile==2){
  gh_effect_view est={0};
  if(!row.bytes||row.size!=0x2f0||gh_effect_est_at_00306030(effects,0xc2,0xd,&est)||
     !est.bytes||est.size<16+3*0x2f0||w(est.bytes+4)!=3)return 0;
  for(unsigned i=0;i<3;i++)if(row.bytes==est.bytes+16+i*0x2f0)return r801_spread_row(row.bytes,i);
  return 0;
 }
 if(profile!=1)return 0;
 gh_effect_view est={0};if(!row.bytes||row.size!=0x2f0||
    gh_effect_est_at_00306030(effects,0xa8,0xf,&est)||!est.bytes||est.size<16+3*0x2f0||w(est.bytes+4)!=3)return 0;
 for(unsigned i=0;i<3;i++)if(row.bytes==est.bytes+16+i*0x2f0)return em03_projectile_est_row(0xf,row.bytes,i);
 return 0;
}
static const emitter_metadata *sprite_projectile_emitter(const gh_game_effects *e,const gh_effect_emitter_view *v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x260)return NULL;
 const uintptr_t base=(uintptr_t)e->native->emitters,at=(uintptr_t)v->payload;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return NULL;
 const emitter_metadata *m=e->native->slots+(at-base)/0x260u;
 return m->sprite_projectile?m:NULL;
}
static int sprite_projectile_emitter_bound(const gh_game_effects *e,const gh_effect_emitter_view *v,const emitter_metadata *m)
{
  if (m && (m->sprite_projectile == 3 || m->sprite_projectile == 4)) {
    if (!object_owner_live(&m->object))
      return 0;
    const gh_om_object *o = sprite_projectile_owner(m->object.model, m->sprite_projectile);
    if (!o || !v->record.bytes || !sprite_projectile_row(e, v->record, m->sprite_projectile) || !m->source.owner ||
        gh_game_objects_validate_source(m->source.owner, &m->source, m->source.bytes, m->source.size))
      return 0;
    const int root = v->record.bytes[0xbe] == 255;
    if (root ? (v->model || v->part || m->model)
             : (!v->model || v->model != m->object.model || !v->part || !v->model->part_count ||
                v->part != v->model->parts || m->part_index || m->part_handle != v->part->handle))
      return 0;
    return v->creator == e && v->creator_identity == e->native->identity && v->initialized &&
           m->associated && m->initialized && !m->quiesced && m->serial == v->serial &&
           m->actor == v->actor && m->selector == v->selector && v->actor == &o->view &&
           v->selector == v->actor && m->model == v->model && m->record == v->record.bytes &&
           w(v->payload + 0x18c) == (m->sprite_projectile==4?0x3c0000u:0x200bdu) && !w(v->payload + 0x110) && v->payload[0x1ec] == 255 &&
           !(w(v->payload + 0x1e8) & ~2u) &&
           (w(e->native->emitters + 0x26000 + ((unsigned)(m - e->native->slots) >> 5) * 4) &
            (UINT32_C(0x80000000) >> ((unsigned)(m - e->native->slots) & 31)));
  }
 if(!m||!object_owner_live(&m->object)||!sprite_projectile_owner(m->object.model,m->sprite_projectile)||
    (!m->source.owner||gh_game_objects_validate_source(m->source.owner,&m->source,m->source.bytes,m->source.size)))return 0;
 return v->creator==e&&v->creator_identity==e->native->identity&&v->initialized&&m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&
    m->actor==v->actor&&m->selector==v->selector&&v->actor==v->selector&&m->model==v->model&&
    v->model==m->object.model&&v->actor==&sprite_projectile_owner(m->object.model,m->sprite_projectile)->view&&
    m->record==v->record.bytes&&v->model->part_count&&v->part==v->model->parts&&
    !m->part_index&&m->part_handle==v->part->handle&&w(v->payload+0x18c)==(m->sprite_projectile==2?0xd00c2u:m->sprite_projectile==5?0x1500a8u:0xf00a8u)&&
    !w(v->payload+0x110)&&v->payload[0x1ec]==0xff&&!(w(v->payload+0x1e8)&~2u)&&
    (w(e->native->emitters+0x26000+((unsigned)(m-e->native->slots)>>5)*4)&(0x80000000u>>((unsigned)(m-e->native->slots)&31)))&&
    sprite_projectile_row(e,v->record,m->sprite_projectile);
}
static const esp_metadata *sprite_projectile_esp(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400)return NULL;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return NULL;
 const esp_metadata *m=e->native->esps+(at-base)/0x400u;
 return m->sprite_projectile?m:NULL;
}
static int sprite_projectile_esp_bound(const gh_game_effects *e,const gh_effect_esp_view *v,const esp_metadata *m)
{
  if (m && (m->sprite_projectile == 3 || m->sprite_projectile == 4)) {
    if (!object_owner_live(&m->object))
      return 0;
    const gh_om_object *o = sprite_projectile_owner(m->object.model, m->sprite_projectile);
    if (!o || !v->record.bytes || !sprite_projectile_row(e, v->record, m->sprite_projectile) || !m->source.owner ||
        gh_game_objects_validate_source(m->source.owner, &m->source, m->source.bytes, m->source.size))
      return 0;
    return v->creator_identity == e->native->identity && m->associated && !m->quiesced &&
           m->serial == v->serial && m->actor == v->actor && m->selector == v->selector &&
           v->actor == &o->view && v->selector == v->actor && m->record.bytes == v->record.bytes &&
           m->type == v->type && v->type == v->record.bytes[0x133] && (v->type == 0 || v->type == 0x14) &&
           m->object_profile == (m->sprite_projectile==4?0x3c0000u:0x200bdu) && w(v->payload + 0x23a) == m->object_profile &&
           !w(v->payload + 0x10c) &&
           (w(e->native->esp + 0x100000 + ((unsigned)(m - e->native->esps) >> 5) * 4) &
            (UINT32_C(0x80000000) >> ((unsigned)(m - e->native->esps) & 31)));
  }
 if(!m||!object_owner_live(&m->object))return 0;
 const gh_om_object *o=sprite_projectile_owner(m->object.model,m->sprite_projectile);
 if(!o||(!m->source.owner||gh_game_objects_validate_source(m->source.owner,&m->source,m->source.bytes,m->source.size)))return 0;
 return v->creator_identity == e->native->identity && m->associated && !m->quiesced &&
        m->serial == v->serial && m->actor == v->actor && m->selector == v->selector &&
        v->actor == &o->view && v->selector == v->actor && m->record.bytes == v->record.bytes &&
        v->type == m->type &&
        (m->sprite_projectile == 5 ? (v->type == 0 || v->type == 7 || v->type == 9) : !v->type) &&
        m->object_profile == (m->sprite_projectile == 2   ? 0xd00c2u
                              : m->sprite_projectile == 5 ? 0x1500a8u
                                                          : 0xf00a8u) &&
        w(v->payload + 0x23a) == m->object_profile && !w(v->payload + 0x10c) &&
        (w(e->native->esp + 0x100000 + ((unsigned)(m - e->native->esps) >> 5) * 4) &
         (0x80000000u >> ((unsigned)(m - e->native->esps) & 31))) &&
        sprite_projectile_row(e, v->record, m->sprite_projectile);
}
static int mixed803_part_owner(const mixed803_effect_owner *o, const gh_title_player_view *actor,
                               gh_effect_view row)
{
  const gh_enemy_entry *e = o ? o->entry : NULL;
  const gh_actor_model *m = o ? o->model : NULL;
  void *registered = NULL;
  if (!e || !m || !actor || !row.bytes || row.size != 0x2f0 || actor != &e->object.view ||
      m != &e->initialize.model.model || m->root.bytes != actor->bytes || !e->b.work ||
      !((e->b.work->room == 0x803 && e->request.dependency_kind == 0x244 &&
         gh_enemy_mixed_matches_runtime(&e->request, 0x803, w(actor->bytes + 0x564))) ||
        (e->b.work->room == 0x506 && o->tag == 0x12006fu && m->motion_owner &&
         gh_r506_native_resource(&m->motion_owner->b) && e->request.entry_number == 2) ||
        (e->b.work->room == 0x804 && w(actor->bytes + 0x564) == 0x279 &&
         gh_late_boss_placement(&e->request, 0x804)) ||
        (e->b.work->room == 0x700 && o->tag == 0x9a0058u && m->motion_owner &&
         m->motion_owner->b.model == m && gh_r700_wave_resource(&m->motion_owner->b)) ||
        (e->b.work->room == 0x701 && o->tag == 0x9a0058u && e->request.object_kind == 0x21d &&
         e->request.dependency_kind == 0x226 && !e->request.dependency_flags &&
         e->request.appearance == 17 && e->initialize.model.occurrence == 2 && m->part_count == 31 &&
         gh_enemy_stage7_is_cem00_entry(&e->request, 0x701))) ||
      (e->request.entry_number && e->b.work->room != 0x700 && e->b.work->room != 0x701 &&
       e->b.work->room != 0x506) ||
      !e->published || e->handle != o->handle ||
      gh_room_object_lookup(e->b.pools, o->handle, GH_ROOM_OBJECT_ENEMY, e, &registered) ||
      registered != &e->object || !gh_enemy_entry_model_has_registered_resource(m) ||
      m->root.size <= 0x17c3 || !m->parts_ready || o->resource.bytes != e->resource.bytes ||
      o->resource.file_extent != e->resource.file_extent ||
      o->resource.source.owner != e->resource.source.owner ||
      o->resource.source.generation != e->resource.source.generation || !o->resource.file_extent_known ||
      !o->resource.source.owner ||
      gh_game_objects_validate_source(o->resource.source.owner, &o->resource.source, o->resource.bytes,
                                      o->resource.file_extent) ||
      !o->est.bytes || o->est.size < 16 + 3 * 0x2f0)
    return 0;
  if(e->b.work->room==0x506)
    return o->tag==0x12006fu&&gh_r506_entry_est_row(o->est.bytes,o->est.size,row.bytes,row.size);
  if (e->b.work->room == 0x701 || e->b.work->room == 0x700) {
    static const uint64_t hashes[] = {UINT64_C(0xe2cc1bab8756ce89), UINT64_C(0xbc041cc19b0aadca),
                                      UINT64_C(0x7474a8f0068f5a7a), UINT64_C(0x8e679219d50aad47),
                                      UINT64_C(0x9ee6fd38d7a0444f)};
    if (o->tag != 0x9a0058u || w(o->est.bytes + 4) != 5 || o->est.size < 16 + 5 * 0x2f0)
      return 0;
    for (unsigned i = 0; i < 5; i++)
      if (row.bytes == o->est.bytes + 16 + i * 0x2f0) {
        uint64_t hash = UINT64_C(0xcbf29ce484222325);
        for (unsigned k = 0; k < 0x2f0; k++)
          hash = (hash ^ row.bytes[k]) * UINT64_C(0x100000001b3);
        return row.bytes[0xbe] == 0xfe && row.bytes[0x133] == (i ? 0 : 0x14) && hash == hashes[i];
      }
    return 0;
  }
  if (e->b.work->room == 0x804 && o->tag != 0x500d0u) {
    const unsigned id = o->tag >> 16;
    if ((o->tag & 0xffff) != 0xd0 || id < 1 || id > 4 || w(o->est.bytes + 4) != 3)
      return 0;
    static const uint8_t types[2][3] = {{7, 0x15, 0}, {0x12, 0x1a, 0x1a}},
                         parts[2][3] = {{0, 0, 0}, {9, 24, 0}};
    for (unsigned i = 0; i < 3; ++i)
      if (row.bytes == o->est.bytes + 16 + (size_t)i * 0x2f0)
        return row.bytes[0x133] == types[id > 2][i] && row.bytes[0xbe] == parts[id > 2][i];
    return 0;
  }
  if (o->est.size < 16 + 4 * 0x2f0)
    return 0;
  if (e->b.work->room == 0x804) {
    static const uint8_t types[] = {7, 0, 0x13, 0, 0}, parts[] = {0, 0, 0, 21, 25};
    if (o->est.size < 16 + 5 * 0x2f0 || w(o->est.bytes + 4) != 5)
      return 0;
    for (unsigned i = 0; i < 5; i++)
      if (row.bytes == o->est.bytes + 16 + (size_t)i * 0x2f0)
        return row.bytes[0x133] == types[i] && row.bytes[0xbe] == parts[i];
    return 0;
  }
  for (unsigned i = 0; i < 4; i++)
    if (row.bytes == o->est.bytes + 16 + (size_t)i * 0x2f0)
      return !row.bytes[0x133] && row.bytes[0xbe] == (i < 2 ? 0u : 4u);
  return 0;
}
static int mixed803_emitter_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x260 ||
      !v->initialized || !v->part || !v->model || v->actor != v->selector ||
      w(v->payload + 0x110) || v->payload[0x1ec] != 0xff)
    return 0;
  const uintptr_t base = (uintptr_t)e->native->emitters, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x260u);
  const emitter_metadata *m = e->native->slots + slot;
  return m->associated && m->initialized && !m->quiesced && m->serial == v->serial &&
         m->model == v->model && m->actor == v->actor && m->selector == v->selector &&
         w(v->payload+0x18c)==m->mixed803.tag && m->record == v->record.bytes && mixed803_part_owner(&m->mixed803, v->actor, v->record) &&
         m->mixed803.model == v->model && m->part_index == v->record.bytes[0xbe] &&
         m->part_index < v->model->part_count && v->part == v->model->parts + m->part_index &&
         m->part_handle == v->part->handle &&
         (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}
/*Original signed partFE is an actor-root node, not a skeleton part.
 *Reuse the existing entrance lifetime certificate without inventing a bone. */
static int r701_entrance_root_emitter_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x260 ||
      !v->initialized || v->part || v->model || !v->record.bytes || v->record.size != 0x2f0 ||
      v->record.bytes[0xbe] != 0xfe || v->actor != v->selector || w(v->payload + 0x18c) != 0x9a0058u)
    return 0;
  const uintptr_t base = (uintptr_t)e->native->emitters, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x260u);
  const emitter_metadata *m = e->native->slots + slot;
  return m->associated && m->initialized && !m->quiesced && m->serial == v->serial &&
         m->actor == v->actor && m->selector == v->selector && m->record == v->record.bytes &&
         m->mixed803.tag == 0x9a0058u && mixed803_part_owner(&m->mixed803, v->actor, v->record) &&
         (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}
static int mixed803_esp_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      !v->record.bytes||v->record.size!=0x2f0||v->type!=v->record.bytes[0x133]|| v->actor != v->selector)
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  return m->associated && !m->quiesced && m->serial == v->serial && m->type==v->type &&
         m->record.bytes == v->record.bytes && m->actor == v->actor && m->selector == v->selector &&
         mixed803_part_owner(&m->mixed803, v->actor, v->record) &&
         (!m->initialized || (w(v->payload + 0x23a) == m->mixed803.tag && !w(v->payload + 0x10c))) &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}

static int om3b8_emitter_bound(const gh_game_effects *e, const gh_effect_emitter_view *v, int root)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->initialized || !v->payload ||
      v->payload_size != 0x260 || !v->actor || v->actor != v->selector || v->payload[0x1ec] != 0xff)
    return 0;
  const uintptr_t base = (uintptr_t)e->native->emitters, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x260u);
  const emitter_metadata *m = e->native->slots + slot;
  const gh_actor_model *model = m->object.model;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om3b8_registered_owner(model, &f);
  const uint32_t profile = w(v->payload + 0x18c);
  if (!o || m->object.factory != f || m->object.handle != o->handle || m->object.pools != model->pools ||
      v->actor != &o->view || m->source.owner != o->resource.source.owner ||
      m->source.generation != o->resource.source.generation ||
      !gh_om3b8_effect_row(model, profile, v->record) ||
      w(v->payload + 0x110) != (profile == 0x40069u ? 8u : UINT32_MAX) || !m->associated ||
      !m->initialized || m->quiesced || m->serial != v->serial || m->actor != v->actor ||
      m->selector != v->selector || m->record != v->record.bytes)
    return 0;
  if (root) {
    if (v->record.bytes[0xbe] != 0xff || v->model || v->part || m->model)
      return 0;
  } else {
    const unsigned part = v->record.bytes[0xbe];
    if (part >= model->part_count || v->model != model || v->part != model->parts + part ||
        m->model != model || m->part_index != part || m->part_handle != v->part->handle)
      return 0;
  }
  return (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))) != 0;
}
static int om3b8_particle_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      !v->actor || v->actor != v->selector)
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  const gh_actor_model *model = m->object.model;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = gh_om3b8_registered_owner(model, &f);
  if (!o || m->object.factory != f || m->object.handle != o->handle || v->actor != &o->view ||
      m->source.owner != o->resource.source.owner ||
      m->source.generation != o->resource.source.generation || !m->associated || m->quiesced ||
      m->serial != v->serial || m->record.bytes != v->record.bytes || m->actor != v->actor ||
      m->selector != v->selector || m->type != v->type || v->type != v->record.bytes[0x133] ||
      !gh_om3b8_effect_row(model, m->object_profile, v->record) ||
      (m->initialized && (w(v->payload + 0x23a) != m->object_profile ||
                          w(v->payload + 0x10c) != (m->object_profile == 0x40069u ? 8u : UINT32_MAX))))
    return 0;
  return (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))) != 0;
}

int gh_effect_registered_object_emitter_is_bound(const gh_game_effects *effects,const gh_effect_emitter_view *v){
 if(r704_fx_emitter(effects,v)&&v->record.bytes[0xbe]<254)return 1;
 if(om3b8_emitter_bound(effects,v,0))return 1;
 if(mixed803_emitter_bound(effects,v))return 1;
 if(r406_attack_emitter_bound(effects,v))return 1;
 if(late_part_emitter_bound(effects,v))return 1;
 const emitter_metadata *projectile = sprite_projectile_emitter(effects, v);
 if (projectile)
   return v->record.bytes && v->record.bytes[0xbe] != 255 &&
          sprite_projectile_emitter_bound(effects, v, projectile);
 if(om425_emitter_bound(effects,v))return 1;
 if(om359_emitter_bound(effects,v,0)||om31f_impact_emitter_bound(effects,v))return 1;
 if(om350_emitter_bound(effects,v))return 1;
 if(om3bb_emitter_bound(effects,v))return 1;
 if (!effects || !effects->native || effects->native->owner != effects || !v || !v->initialized ||
     !v->payload || v->payload_size != 0x260 || !v->model || !v->part || v->actor != v->selector ||
     !v->actor ||
     w(v->payload + 0x110) !=
         ((w(v->payload+0x18c)==0x00400058u||w(v->payload+0x18c)==0x000600aeu)?0u:
         ((w(v->payload + 0x18c) == 0x00010206u || w(v->payload + 0x18c) == 0x00510058u ||
           w(v->payload + 0x18c) == 0x00530058u || w(v->payload + 0x18c) == 0x001f00bdu ||
           w(v->payload + 0x18c) == 0x001900cdu || w(v->payload + 0x18c) == 0x001a00cdu)
              ? 8u
              : UINT32_MAX)) ||
     v->payload[0x1ec] != 0xff || (w(v->payload + 0x1e8) & ~2u) ||
     !object_effect_record(effects, w(v->payload + 0x18c), v->record))
   return 0;
 const uintptr_t base=(uintptr_t)effects->native->emitters,at=(uintptr_t)v->payload;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata *m=effects->native->slots+slot;
 if ((w(v->payload + 0x18c) == 0x00510058u || w(v->payload + 0x18c) == 0x00530058u ||
      w(v->payload + 0x18c) == 0x001f00bdu) &&
     !om365_captured_owner(&m->object, &m->source, v->actor))
   return 0;
 if(w(v->payload+0x18c)==0x00400058u&&!em0d25_projectile_captured(&m->object,&m->source,v->actor))return 0;
 if(w(v->payload+0x18c)==0x000600aeu&&!em56_ae6_captured(&m->object,&m->source,v->actor))return 0;
 if(w(v->payload+0x18c)==0x001a00cdu&&!om373_captured_owner(&m->object,&m->source,v->actor))return 0;
 if(w(v->payload+0x18c)==0x001900cdu&&!om36a_captured_owner(&m->object,&m->source,v->actor))return 0;
 if(w(v->payload+0x18c)==0x00010206u&&!om3ae_captured_owner(effects,&m->object,&m->source,v->actor))return 0;
 return object_owner_live(&m->object)&&m->object.model==v->model&&m->associated&&m->initialized&&!m->quiesced&&
    m->serial==v->serial&&m->actor==v->actor&&m->selector==v->selector&&m->model==v->model&&
    m->record==v->record.bytes&&m->part_index==v->record.bytes[0xbe]&&m->part_index<v->model->part_count&&
    v->part==v->model->parts+m->part_index&&m->part_handle==v->part->handle&&
    v->actor->bytes==v->model->root.bytes&&
    (w(effects->native->emitters+0x26000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}
/* CORE2D row0 is the original unattached cNode, not a part binding.
 * Keep its creating registered object as a lifetime certificate only. */
int gh_effect_registered_object_root_emitter_is_bound(const gh_game_effects *effects,const gh_effect_emitter_view *v){
 if(om359_explosion_emitter(effects,v))return 1;
 const emitter_metadata *projectile=sprite_projectile_emitter(effects,v);
 if (projectile && (projectile->sprite_projectile == 3 || projectile->sprite_projectile == 4))
   return v->record.bytes && v->record.bytes[0xbe] == 255 &&
          sprite_projectile_emitter_bound(effects, v, projectile);
 if(r701_entrance_root_emitter_bound(effects,v))return 1;
 if(r704_fx_emitter(effects,v)&&v->record.bytes[0xbe]>=254)return 1;
 if(om3b8_emitter_bound(effects,v,1))return 1;
 if(om359_emitter_bound(effects,v,1)||om31f_emitter_bound(effects,v))return 1;
 if(!effects||!effects->native||effects->native->owner!=effects||!v||!v->initialized||
    !v->payload||v->payload_size!=0x260||v->model||v->part||!v->actor||v->actor!=v->selector||
    w(v->payload+0x110)!=UINT32_MAX||v->payload[0x1ec]!=0xff||w(v->payload+0x1e8)||
    w(v->payload+0x18c)!=0x002d0000u||!v->record.bytes||v->record.size!=0x2f0||v->record.bytes[0xbe]!=0xff||
    !object_effect_record(effects,0x002d0000u,v->record))return 0;
 const uintptr_t base=(uintptr_t)effects->native->emitters,at=(uintptr_t)v->payload;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);const emitter_metadata *m=effects->native->slots+slot;
 return object_owner_live(&m->object)&&m->object.model&&m->object.model->root.bytes==v->actor->bytes&&
    m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&
    m->actor==v->actor&&m->selector==v->selector&&!m->model&&m->record==v->record.bytes&&
    (w(effects->native->emitters+0x26000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}
int gh_effect_registered_object_esp_is_bound(const gh_game_effects *effects,const gh_effect_esp_view *v){
 if(om359_explosion_particle(effects,v))return 1;
 if(om3b8_particle_bound(effects,v))return 1;
 if(mixed803_esp_bound(effects,v))return 1;
 if(r406_attack_esp_bound(effects,v)||r704_fx_esp(effects,v))return 1;
 if(late_part_esp_bound(effects,v))return 1;
 const esp_metadata *projectile=sprite_projectile_esp(effects,v);if(projectile)return sprite_projectile_esp_bound(effects,v,projectile);
 if(om425_particle_bound(effects,v))return 1;
 if(om359_particle_bound(effects,v)||om31f_particle_bound(effects,v)||om31f_impact_particle_bound(effects,v))return 1;
 if(om350_particle_bound(effects,v))return 1;
 if(om3bb_particle_bound(effects,v))return 1;
 if(!effects||!effects->native||effects->native->owner!=effects||!v||!v->payload||v->payload_size!=0x400)return 0;
 const uintptr_t base=(uintptr_t)effects->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const esp_metadata *m=effects->native->esps+(at-base)/0x400u;
 if ((m->object_profile == 0x00510058u || m->object_profile == 0x00530058u ||
      m->object_profile == 0x001f00bdu) &&
     (!om365_captured_owner(&m->object, &m->source, v->actor) ||
      w(v->payload + 0x23a) != m->object_profile || w(v->payload + 0x10c) != 8))
   return 0;
 if(m->object_profile==0x000600aeu&&
    (!em56_ae6_captured(&m->object,&m->source,v->actor)||w(v->payload+0x23a)!=m->object_profile||w(v->payload+0x10c)))return 0;
 if(m->object_profile==0x00400058u&&
    (!em0d25_projectile_captured(&m->object,&m->source,v->actor)||
     w(v->payload+0x23a)!=m->object_profile||w(v->payload+0x10c)))return 0;
 if(m->object_profile==0x001a00cdu&&
    (!om373_captured_owner(&m->object,&m->source,v->actor)||w(v->payload+0x23a)!=m->object_profile||w(v->payload+0x10c)!=8))return 0;
 if(m->object_profile==0x001900cdu&&
    (!om36a_captured_owner(&m->object,&m->source,v->actor)||
     w(v->payload+0x23a)!=m->object_profile||w(v->payload+0x10c)!=8))return 0;
 if(m->object_profile==0x00010206u&&
    (!om3ae_captured_owner(effects,&m->object,&m->source,v->actor)||w(v->payload+0x23a)!=m->object_profile||
      w(v->payload+0x10c)!=8||(v->type==5&&v->light_part!=m->object.model->parts)))return 0;
 return object_owner_live(&m->object)&&m->associated&&!m->quiesced&&m->serial==v->serial&&
    m->record.bytes==v->record.bytes&&m->actor==v->actor&&m->selector==v->selector&&
    m->type==v->type&&v->type==v->record.bytes[0x133]&&
    object_effect_record(effects,m->object_profile,v->record)&&
    (w(effects->native->esp+0x100000+(((unsigned)((at-base)/0x400u))>>5)*4)&
      (UINT32_C(0x80000000)>>(((unsigned)((at-base)/0x400u))&31)))&&
    ((!v->actor&&!v->selector)||(v->actor&&v->actor==v->selector&&v->actor->bytes==m->object.model->root.bytes));
}

static int burst_actor_backed(const burst_owner *owner,const gh_object_source_witness *source,
 const gh_title_player_view *actor)
{
 void *object=NULL;
 const gh_enemy_entry *entry=owner->entry;
 if(!entry||!owner->pools||!owner->handle||
    gh_room_object_lookup(owner->pools,owner->handle,GH_ROOM_OBJECT_ENEMY,entry,&object)||
    object!=&entry->object)return 0;
 const gh_object_source_witness *current=&entry->resource.source;
 return entry->handle==owner->handle&&entry->b.pools==owner->pools&&actor==&entry->object.view&&
    actor->bytes&&actor->size>=0x1978&&source->owner&&
    current->owner==source->owner&&current->owner_identity==source->owner_identity&&
    current->generation==source->generation&&current->kind==source->kind&&
    current->bytes==source->bytes&&current->size==source->size&&
    entry->resource.file_extent_known&&entry->resource.bytes==entry->initialize.model.resource&&
    !gh_game_objects_validate_source(source->owner,source,entry->resource.bytes,entry->resource.file_extent);
}

static int r702_wave_live(const burst_owner *owner, const gh_object_source_witness *source,
                          const gh_actor_model *model, const gh_title_player_view *actor)
{
  if (!burst_actor_backed(owner, source, actor))
    return 0;
  const gh_enemy_entry *e = owner->entry;
  return model == &e->initialize.model.model && model->native_identity == model && model->ready &&
         model->parts_ready && model->root.bytes == actor->bytes && model->pools == owner->pools &&
         model->work == e->b.work && model->work && model->work->room == 0x702 &&
         model->script.bytes == e->initialize.model.geometry.bytes &&
         model->script.size == e->initialize.model.geometry.size &&
         gh_enemy_stage7_is_cem00_entry(&e->request, model->work->room);
}
int gh_effect_r702_wave_emitter_is_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !v || v->creator != e || !v->initialized || !v->payload || v->payload_size != 0x260 ||
      v->model || v->part || !v->actor || v->selector != v->actor || w(v->payload + 0x18c) != 0x000b0000u ||
      w(v->payload + 0x110) != UINT32_MAX || w(v->payload + 0x1e0) != 0x3fc00000u ||
      !r702_wave_row(e, v->record))
    return 0;
  const emitter_metadata *m = emitter_creator_record(v);
  return m && r702_wave_live(&m->r203_owner, &m->source, m->provider_model, v->actor);
}
int gh_effect_r702_wave_esp_is_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !e->native->esp || !v || !v->payload ||
      v->payload_size != 0x400 || v->creator_identity != e->native->identity || !v->actor ||
      v->selector != v->actor || v->type || w(v->payload + 0x23a) != 0x000b0000u ||
      w(v->payload + 0x10c) != UINT32_MAX || !r702_wave_row(e, v->record))
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const esp_metadata *m = e->native->esps + (at - base) / 0x400u;
  return m->associated && m->serial == v->serial && m->record.bytes == v->record.bytes &&
         m->actor == v->actor && m->selector == v->selector && m->type == v->type &&
         r702_wave_live(&m->r203_owner, &m->source, m->heat_model, v->actor);
}

static int burst_actor_live(const burst_owner *owner,const gh_object_source_witness *source,
 const gh_title_player_view *actor)
{
 return burst_actor_backed(owner,source,actor)&&
    transform_recoil_effect_owner(&owner->entry->initialize.model.model,actor,0);
}

/* Event release removes a living EM20 or EM21 from cEms before the next
 * 2FB310 / 2FB0E8 pass. Existing 58:03 children still borrow its
 * original room object and resource until the actual destructor. */
static int street_aura_marked(const burst_owner *owner,const gh_object_source_witness *source,
 const gh_title_player_view *actor,uint32_t tag)
{
  if (tag == 0x00b00058u) {
    if (!burst_actor_backed(owner, source, actor))
      return 0;
    const gh_enemy_entry *e = owner->entry;
    const gh_actor_model *m = &e->initialize.model.model;
    return !e->published && e->b.work && e->b.work->room == 0x301 && e->request.object_kind == 0x220 &&
           e->request.dependency_kind == 0x222 && e->request.entry_number == 0xff && !e->request.flags &&
           e->initialize.model.occurrence == 2 && m->root.bytes == actor->bytes && m->part_count == 36 &&
           e->resource.file_extent == 1240192u && actor->original_vtable214 == 0x4479c8 &&
           w(actor->bytes + 0x214) == 0x4479c8 && (w(actor->bytes + 0x250) & 0x80000002u) == 0x80000002u;
  }
 if(tag!=0x00030058u||!burst_actor_backed(owner,source,actor))return 0;
 const gh_enemy_entry *e=owner->entry;
 const uint8_t *p=actor->bytes;
 return !e->published && (gh_enemy_entry_r101_devil_matches(e, p) ||
                          gh_enemy_entry_r101_standing_survivor(e, p)) &&
    e->initialize.model.model.root.bytes==p&&h(p+0x2fe)==0x220&&
    actor->original_vtable214==0x4479c8&&w(p+0x214)==0x4479c8&&
    (int16_t)h(p+0x54a)>0&&(w(p+0x250)&0x80000002u)==0x80000002u;
}

static int devil_effect_row(const gh_game_effects *,gh_effect_view,uint32_t);
static int retiring_projectile_row(const struct gh_effect_native *n, const uint8_t *row,
                                   const uint8_t *payload)
{
  const uint32_t tag = w(payload + 0x18c), mode = w(payload + 0x110);
  for (unsigned i = 0; i < 4; i++) {
    if (tag == 0x1a00cdu && mode == 8 && row == n->om373_retiring[i])
      return 1;
    if (tag == 0x50058u && mode == 7 && row == n->om364_retiring[i])
      return 1;
    if(i<3&&tag==0xd00c2u&&!mode&&row==n->r801_spread_retiring[i])return 1;
  }
  return 0;
}

gh_effect_status gh_effect_create_emitter_at(const gh_game_effects*s,unsigned slot,gh_effect_emitter_view*out){
 if(!s||!out||slot>=256||!s->native||s->native->owner!=s)return GH_EFFECT_ARGUMENT;
 const struct gh_effect_native *n = s->native;
 const emitter_metadata *m = &n->slots[slot];
 uint32_t mask = 0x80000000u >> (slot & 31);
 if (!m->associated || !(w(n->emitters + 0x26000 + (slot >> 5) * 4) & mask))
   return GH_EFFECT_UNSUPPORTED;
 if (m->quiesced) {
   if (m->stopped_emad) {
     const unsigned row = m->stopped_emad - 1u;
     uint8_t *p = n->emitters + (size_t)slot * 0x260;
     if (row >= 3 || !(n->emad_retiring_known & (1u << row)) || !m->serial || m->record || m->model ||
         m->actor || m->selector || m->source.owner || m->source.bytes || m->first_esp_child != -1 ||
         w(p + 0xf0) != 0x44fd58u || w(p + 0x18c) != 0x000100d7u || w(p + 0x110) != UINT32_MAX ||
         !(w(p + 0x114) & 0x40000000u) || w(p + 4) || w(p + 8) || w(p + 0x10))
       return GH_EFFECT_UNSUPPORTED;
     *out = (gh_effect_emitter_view){.record = {n->emad_retiring[row], 0x2f0},
                                     .serial = m->serial,
                                     .initialized = 1,
                                     .payload = p,
                                     .payload_size = 0x260,
                                     .first_esp_child = -1,
                                     .cleanup_only = 1};
     return GH_EFFECT_OK;
   }
   const unsigned row = m->stopped_em11 - 1u;
   if (row >= 7 || !(n->em11_retiring_known & (1u << row)) || !m->serial || m->record || m->model ||
       m->actor || m->selector || m->first_esp_child != -1)
     return GH_EFFECT_UNSUPPORTED;
   uint8_t *p = n->emitters + (size_t)slot * 0x260;
   if (w(p + 0xf0) != 0x44fd58u || !(w(p + 0x114) & 0x40000000u) || w(p + 4) || w(p + 8) || w(p + 0x10) ||
       w(p + 0x18c) != (row < 2 ? 0x40069u : 0x90069u) || w(p + 0x110) != (row < 2 ? 8u : UINT32_MAX))
     return GH_EFFECT_UNSUPPORTED;
   *out = (gh_effect_emitter_view){.record = {n->em11_retiring[row], 0x2f0},
                                   .serial = m->serial,
                                   .initialized = 1,
                                   .payload = p,
                                   .payload_size = 0x260,
                                   .first_esp_child = -1,
                                   .cleanup_only = 1};
   return GH_EFFECT_OK;
 }
 if(m->object.handle&&!object_owner_live(&m->object))return GH_EFFECT_UNSUPPORTED;
 if(m->counter_handle&&!counter_emitter_actor_live(m))return GH_EFFECT_UNSUPPORTED;
 if(m->burst.handle&&!burst_actor_live(&m->burst,&m->source,m->actor)&&
    !(m->initialized&&m->actor==m->selector&&
      street_aura_marked(&m->burst,&m->source,m->actor,w(n->emitters+(size_t)slot*0x260+0x18c))))
  return GH_EFFECT_UNSUPPORTED;
 if (m->cleanup_stage == 4) {
   const uint8_t *p = n->emitters + (size_t)slot * 0x260;
   const unsigned member = h(p + 0x18e);
   if (m->actor || m->selector || m->model || !m->initialized || !m->serial || m->first_esp_child < -1 ||
       m->first_esp_child >= 1024 || h(p + 0x18c) != 0x58 || w(p + 0xf0) != 0x44fd58 || w(p + 4) ||
       w(p + 8) || w(p + 0x10) ||
       (member == 3
            ? (w(p + 0x110) != 1 || !devil_effect_row(s, (gh_effect_view){m->record, 0x2f0}, 0x30058))
            : ((member != 0xb && member != 0xc && member != 0x6d) || w(p + 0x110) != 4 ||
               !(w(p + 0x114) & 0x40000000u) ||
               !enemy_ambient_row(s, member, (gh_effect_view){m->record, 0x2f0}))))
     return GH_EFFECT_UNSUPPORTED;
   if (m->first_esp_child >= 0) {
     const esp_metadata *child = n->esps + m->first_esp_child;
     if (child->parent_emitter != (int32_t)slot || child->parent_serial != m->serial ||
         child->emitter_serial != m->serial || child->emitter_slot != slot || child->actor ||
         child->selector || !child->retired_actor.valid || !(child->retired_actor.flags & 0x80000000u) ||
         child->record.bytes != m->record ||
         (member == 3 ? !!child->burst.handle : child->enemy_ambient_member != member))
       return GH_EFFECT_UNSUPPORTED;
   }
 } else if (m->cleanup_stage) {
   /* 300628 consumes pause before destroy. Only a slot detached in
   * the pause pass can be waiting for its destroy bit. */
   const uint8_t *payload = n->emitters + (size_t)slot * 0x260;
   if (m->actor || m->selector || m->model || m->first_esp_child != -1 ||
       (m->cleanup_stage == 3
            ? !retiring_projectile_row(n, m->record, payload)
            : (!(w(n->emitters + 0x26040 + (slot >> 5) * 4) & mask) &&
               !(m->cleanup_stage == 2 && (w(n->emitters + 0x26020 + (slot >> 5) * 4) & mask)))) ||
       w(payload + 0xf0) != 0x44fd58u || !(w(payload + 0x114) & 0x40000000u) || w(payload + 4) ||
       w(payload + 8) || w(payload + 0x10))
     return GH_EFFECT_UNSUPPORTED;
 } else if (m->ambient_member && m->initialized && !ambient_emitter_actor_live(m))
   return GH_EFFECT_UNSUPPORTED;
 const gh_actor_part*part=NULL;if(m->model){if(gh_actor_model_part_at(m->model,m->part_index,&part)||part->handle!=m->part_handle)return GH_EFFECT_UNSUPPORTED;}
 uint8_t *payload=n->emitters+(size_t)slot*0x260;
 const int em6a_owner = m->provider_model && m->r203_owner.handle &&
                        (w(payload + 0x18c) == 0x000500c2u || w(payload + 0x18c) == 0x000600c2u ||
                         w(payload + 0x18c) == 0x000900c2u || w(payload + 0x18c) == 0x000f00c2u ||
                         w(payload + 0x18c) == 0x002000c2u || w(payload + 0x18c) == 0x001d00c2u ||
                         w(payload + 0x18c) == 0x001e00c2u || w(payload + 0x18c) == 0x000700c2u ||
                         w(payload + 0x18c) == 0x000c00c2u || w(payload + 0x18c) == 0x000a00c2u ||
                         w(payload + 0x18c) == 0x000b00c2u);
 const int late_part_owner=m->provider_model&&m->r203_owner.handle&&late_part_profile(w(payload+0x18c));
 const int r406_owner =
     m->provider_model && m->r203_owner.handle &&
     (r406_attack_member(w(payload + 0x18c)) ||
      (m->source.kind==0x256&&!(w(payload+0x18c)&65535u)&&
       (w(payload+0x18c)>>16)>=0x29&&(w(payload+0x18c)>>16)<=0x2b) ||
      ((w(payload + 0x18c) & 65535u) == 0xbd && r704_fx_count(w(payload + 0x18c) >> 16)));
 /* Publish the captured receipt without dereferencing a detached provider.
  * registered_knockdown_row still validates the live owner and generation. */
 const int r704_knockdown_owner = m->provider_model && m->r203_owner.handle &&
                                  w(payload + 0x18c) == 0x002f0058u && m->source.kind == 0x265;
 /* These real part0 emitters need their creator to resolve the canonical
  * EST, just as their siblings do. Publishing a creator receipt must not
  * depend on a later frame consumer already recognizing that receipt. */
 const int native_ground_owner = m->model && m->actor == m->selector && !m->part_index &&
                                 w(payload + 0x18c) == 0x00020058u &&
                                 (standing_dust_source(m->model, m->actor)||r200_ground_source(m->model,m->actor));
 /* PL37's original room1:D/E/F part-zero emitters retain their birth
 * provider. Publish that slot receipt before the consumer checks it;
 * requiring the consumer first would hide creator_identity forever. */
 const int r700_sink_owner =
     m->provider_model && m->model == m->provider_model && m->actor && m->actor == m->selector &&
     m->model->work && m->model->work->room == 0x700 && m->model->native_identity == m->model &&
     m->model->ready && m->model->parts_ready && !m->model->enemy_entry &&
     m->actor->bytes == m->model->root.bytes && !m->part_index && part == m->model->parts &&
     !w(payload + 0x110) && (w(payload + 0x18c) & 65535u) == 1 &&
     r700_sink_row(s, w(payload + 0x18c) >> 16, (gh_effect_view){m->record, 0x2f0});
 const int r700_pillar_owner =
     m->provider_model && m->model == m->provider_model && m->actor == m->selector && !m->part_index &&
     part == m->model->parts && (w(payload + 0x18c) & 65535u) == 1 && w(payload + 0x110) == UINT32_MAX &&
     r700_pillar_model(m->model, m->actor, w(payload + 0x18c) >> 16) &&
     r700_pillar_row(s, w(payload + 0x18c) >> 16, (gh_effect_view){m->record, 0x2f0});
 /* Resolve the captured native slot/factory before publishing its creator.
  * The public consumer uses that creator to resolve this same slot; asking
  * the still-unpublished public view first would make the proof circular. */
 const gh_effect_emitter_view r204_swing_view = {.record = {m->record, 0x2f0},
                                                 .actor = m->actor,
                                                 .selector = m->selector,
                                                 .model = m->model,
                                                 .part = part,
                                                 .serial = m->serial,
                                                 .initialized = m->initialized,
                                                 .payload = payload,
                                                 .payload_size = 0x260,
                                                 .first_esp_child = m->first_esp_child,
                                                 .creator = s,
                                                 .creator_identity = n->identity};
 const int r204_swing_owner = m->r204_swing_factory && r204_issued_3b7_swing_emitter(&r204_swing_view);
 const int with_owner =
     r204_swing_owner || r700_pillar_owner || r700_sink_owner || m->r501_ship.meshes ||
     (m->provider_model && !m->model && m->actor && m->actor == m->selector &&
      w(payload + 0x18c) == 0x002a00bdu && !w(payload + 0x110)) ||
     (m->provider_model && m->model == m->provider_model && m->actor == m->selector && m->model->work &&
      (w(payload + 0x18c) == 0x005c0058u ||
       (m->model->work->room == 0x700 && w(payload + 0x18c) == 0x005f0058u && !m->part_index &&
        part == m->model->parts && em0f_route_effect_row(m->record))) &&
      m->source.kind == (m->model->work->room == 0x700 ? 0x276 : m->model->work->room == 0x201 ? 0x208 : 0x270) &&
      r603_short_carrier(m->model, m->actor) && r603_c8_source_live(m->model, &m->source)) ||
     m->retired_event40_radial ||
     (m->provider_model && m->r203_owner.handle && boss_part_count(w(payload + 0x18c))) ||
     /*2EFFF0's real detached group1 emitter uses base44FD58, not
      * the actor/radial44FC98 specialization. Publish its existing native
      * slot identity only after exact original EST membership. */
     (m->initialized && !m->actor && !m->selector && !m->model &&
      ev6b_world10_child_record_bound(s, payload, (gh_effect_view){m->record, 0x2f0})) ||
     native_ground_owner || m->r501_cannon || r704_knockdown_owner ||
     (m->provider_model && m->r203_owner.handle && w(payload + 0x18c) == 0x000b0000u) ||
     (m->shield_wait.handle && m->provider_model &&
      (w(payload + 0x18c) == 0x00640058u || w(payload + 0x18c) == 0x00650058u ||
       w(payload + 0x18c) == 0x00930058u || w(payload + 0x18c) == 0x00620058u ||
       w(payload + 0x18c) == 0x00630058u || w(payload + 0x18c) == 0x00770058u ||
       w(payload + 0x18c) == 0x00780058u || w(payload + 0x18c) == 0x00940058u)) ||
     (m->initialized&&!m->actor&&!m->selector&&!m->model&&
      gh_effect_ev4a_world_row_bound(s,w(payload+0x18c),w(payload+0x110),
        (gh_effect_view){m->record,0x2f0})) ||
     gh_effect_ev6b_world_ring_bound(s, w(payload + 0x18c), w(payload + 0x110),
                                     (gh_effect_view){m->record, 0x2f0}) ||
     (w(payload + 0x18c) == 0x10001u &&
      room_400_506_radial_member(s, (gh_effect_view){m->record, 0x2f0})) ||
     r406_owner || late_part_owner || em6a_owner || m->r703_attack || m->r302_attack ||
     m->sprite_projectile || m->r202_hold || m->r202_run || m->r203_hold || m->r203_evade_member ||
     m->counter_handle || m->burst.handle || m->street_grab || m->arena_md2_recoil ||
     (m->object.handle && m->actor && m->actor == m->selector && m->model == m->object.model &&
      (w(payload + 0x18c) == 0x000a006fu || w(payload + 0x18c) == 0x000b006fu) &&
      gh_om_r506_37a_model_owner(m->model)) ||
     (m->object.handle && m->selector && m->selector != m->actor) || w(payload + 0x18c) == 0x00250000u ||
     w(payload + 0x18c) == 0x00730000u ||
     (m->provider_model &&
      (event_attached_class2_record(m->record) || r602_room1_radial_record(m->record)));
 *out=(gh_effect_emitter_view){.record={m->record,0x2f0},.actor=m->actor,.selector=m->selector,.model=m->model,.part=part,.serial=m->serial,.initialized=m->initialized,.payload=payload,.payload_size=0x260,.first_esp_child=m->first_esp_child,
   .creator=with_owner?s:NULL,.creator_identity=with_owner?n->identity:0,.cleanup_only=m->cleanup_stage!=0};return GH_EFFECT_OK;
}

/* EV7A cut 2 row 2 is a detached ESP04 with the original model-5
 * initializer. Bind the emitter and its ESP to the registered EST row
 * independently so a reused slot cannot grant a different effect. */
static int ev7a_world_model(const gh_game_effects *e, uint32_t tag, uint32_t mode, gh_effect_view row)
{
  gh_effect_view group;
  if (tag != 0x20006u || mode != 0x2501u || !event_owns_row(e, tag, row) ||
      gh_effect_est_at_00306030(e, 6, 2, &group) || group.size != 16 + 3 * 0x2f0 ||
      row.bytes != group.bytes + 16 + 2 * 0x2f0)
    return 0;
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < group.size; i++)
    hash = (hash ^ group.bytes[i]) * 16777619u;
  return hash == 0x4bb2f1cfu;
}
int gh_effect_ev7a_esp04_is_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  return v && v->type == 4 && !v->actor && !v->selector && v->payload && v->payload_size == 0x400 &&
         w(v->payload + 0x104) == 6u &&
         ev7a_world_model(e, w(v->payload + 0x23a), w(v->payload + 0x10c), v->record);
}

static int om307_esp04_row(const gh_game_effects *owner,uint32_t profile,gh_effect_view row)
{
 const unsigned index=profile>>16;
 if((profile&0xffffu)!=1||index<1||index>5||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;
 if(lookup_est(owner,1,index,&est)||!est.bytes||est.size<16||w(est.bytes)!=0x545345u)return 0;
 const unsigned count=w(est.bytes+4);
 if(count<2||count>(est.size-16)/0x2f0||
    (row.bytes!=est.bytes+16+(count-2)*0x2f0&&row.bytes!=est.bytes+16+(count-1)*0x2f0))return 0;
 const uint8_t *r=row.bytes;
 return w(r)==0x1e3e0010u&&w(r+4)==0x00800000u&&r[0xbe]==0xff&&!r[0x128]&&
    r[0x12e]==2&&r[0x133]==4&&!r[0x136]&&w(r+0x16c)==2&&!w(r+0x170);
}

int gh_effect_r100_om307_esp04_is_bound(const gh_game_effects *owner,const gh_effect_esp_view *view)
{
 return owner&&view&&view->type==4&&!view->actor&&!view->selector&&view->payload&&
    view->payload_size==0x400&&w(view->payload+0x10c)==UINT32_MAX&&
    om307_esp04_row(owner,w(view->payload+0x23a),view->record);
}

#include "game_esp25_init.inc"
static uint32_t esp_vtable(unsigned type){
 switch(type){
 case 0: return 0x44fad0u;
 case 1: return 0x44e090u;
 case 2: return 0x44e238u;
 case 3: return GH_ESP03_VTABLE;
 case 4: return GH_ESP04_VTABLE;
 case 5: return 0x44e640u;
 case 6: return 0x44e6d8u;
 case 7: return 0x44e770u;
 case 0x1f: return 0x44f448u;
 case 8: return 0x44e820u;
 case 9: return 0x44e8c8u;
 case 0x10: return 0x44eab8u;
 case 0x12: return 0x44eb70u;
 case 0x13: return 0x44ec68u;
 case 0x14: return GH_ESP14_VTABLE;
 case 0x15: return 0x44ef08u;
 case 0x16: return 0x44efa0u;
 case 0x18: return 0x44f078u;
 case 0x1a: return 0x44f270u;
 case 0x20: return 0x44f4f8u;
 case 0x24: return 0x44f6d8u;
 case 0x25: return 0x44f7d0u;
 case 0x26: return 0x44f880u;
 default: return 0;
 }
}

static void construct_esp_base(uint8_t*p,unsigned type,uint32_t vtable){
 /* 2FFBD0 ->2E81D8 ->2FBCC8 ->2FBD98 ->2B5C20(NULL). */
 for(unsigned i=0;i<4;i++)ww(p+0x20+i*4,0x3f800000);vf0(p+0x30);ww(p+0x34,0x80000000u);vf0(p+0x40);vf0(p+0xa0);identity(p+0x50);identity(p+0xb0);
 const unsigned unit[]={0x188,0x18c,0x190,0x194,0x1f8,0x1fc,0x200,0x204,0x210,0x240};for(unsigned i=0;i<sizeof(unit)/sizeof(unit[0]);i++)ww(p+unit[i],0x3f800000);
 half(p+0x238,0xffff);p[0x246]=p[0x23e]=p[0x23f]=p[0x245]=1;vf0(p+0x280);vf0(p+0x290);ww(p+0x11c,0x06000000);ww(p+0xf0,vtable);p[0x102]=(uint8_t)type;
}
/* The verified EV05 EL10 sprite rows differ in data, while all use the
 * same original 302BB4 or 302B58 attachment selected by the EST flag. */
static int ev05_el10_sprite_row(const uint8_t *record,unsigned part)
{
 static const struct {
  uint32_t header,flags,texture,timing,children;
  unsigned part;
 } known[]={
  {0x1eee8010u,0xc00000u,0x40701u,0x180000u,0x2u,4},
  {0x1e308010u,0x800000u,0xff1d0001u,0x10000u,0x1u,29},
  {0x1e3e8010u,0x800000u,0xff1d0001u,0x10000u,0x1u,29},
  {0x1eee0010u,0xc00000u,0x61d0801u,0x0u,0x2u,29},
  {0x1eee0010u,0x800000u,0x1d0801u,0x0u,0x2u,29},
  {0x1eee0010u,0xc00000u,0x40801u,0x73000fu,0x2u,4},
  {0x1eee0010u,0xc00000u,0x40801u,0xeb0000u,0x2u,4},
  {0x1eee0010u,0xc00000u,0x40002u,0x3d0037u,0x2u,4},
  {0x1eee0010u,0xc00000u,0x40201u,0x3c0032u,0x2u,4},
  {0x1eee0010u,0x800000u,0x40201u,0x3e0032u,0x2u,4},
  {0x1eae0010u,0xc00000u,0x11d0601u,0x0u,0x2u,29},
  {0x1ee60010u,0xc00000u,0x11d0101u,0x40000u,0x2u,29},
  {0x1eee0010u,0xc00000u,0x11d0101u,0x140012u,0x2u,29},
  {0x1e3e0010u,0x800000u,0xff1d0003u,0x30002u,0x1u,29},
  {0x1e3e8010u,0x800000u,0xff1d0002u,0x20001u,0x1u,29},
  {0x1e3e8010u,0x800000u,0xff1d0001u,0x40003u,0x1u,29},
  {0x1e308010u,0x800000u,0xff1d0001u,0x790078u,0x1u,29},
  {0x1e3e8010u,0x800000u,0xff1d0001u,0x790078u,0x1u,29},
  {0x1ebe8010u,0x800000u,0x1d0201u,0x7c0078u,0x1u,29},
  {0x1eee0010u,0x800000u,0x31d0801u,0xffff0085u,0x2u,29},
  {0x1eee8010u,0x800000u,0x61d0201u,0xffff0000u,0x2u,29},
  {0x1e3e8010u,0x800000u,0xff1d0002u,0x10000u,0x1u,29},
  {0x1eee0010u,0x800000u,0x41d0201u,0xffff0000u,0x2u,29},
  {0x1eee8010u,0x800000u,0x21d0201u,0x560030u,0x2u,29},
  {0x1eee8010u,0x800000u,0x61d0401u,0xffff0000u,0x2u,29},
 };
 if(w(record+0x134))return 0;
 for(unsigned i=0;i<sizeof(known)/sizeof(known[0]);++i){
  if(known[i].part==part&&known[i].header==w(record)&&known[i].flags==w(record+4)&&
     known[i].texture==w(record+0xbc)&&known[i].timing==w(record+0xc0)&&
     known[i].children==w(record+0x130))return 1;
 }
 return 0;
}

/* EV06 uses the authored EL10 and EL05 attachment points. The two
 * screen-space rows have no actor and are handled independently. */
static int authored_event_attached_row(const uint8_t *record,unsigned part,unsigned source)
{
 static const struct {
  uint32_t header,flags,texture,timing,children;
  unsigned part;
  uint16_t source;
 } rows[]={
  {0x1e308010u, 0x00800000u, 0xff1d0001u, 0x00010000u, 0x00000001u, 29, 0x610},
  {0x1e3e8010u, 0x00800000u, 0xff1d0001u, 0x00010000u, 0x00000001u, 29, 0x610},
  {0x1eee0010u, 0x00800000u, 0x001d0801u, 0xffff0000u, 0x00000002u, 29, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff0a0001u, 0x00270026u, 0x00000001u, 10, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff080001u, 0x00270026u, 0x00000001u, 8, 0x610},
  {0x1efe8010u, 0x00c00000u, 0x030a0102u, 0x002d0026u, 0x00000001u, 10, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff0a0201u, 0xffff0026u, 0x00000001u, 10, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff100001u, 0x00290028u, 0x00000001u, 16, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff0e0001u, 0x00290028u, 0x00000001u, 14, 0x610},
  {0x1efe8010u, 0x00c00000u, 0x03100102u, 0x0032002bu, 0x00000001u, 16, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff100201u, 0xffff002du, 0x00000001u, 16, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff0a0001u, 0x00010000u, 0x00000001u, 10, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff070001u, 0x00010000u, 0x00000001u, 7, 0x610},
  {0x1efe8010u, 0x00800000u, 0x050a0101u, 0x00180000u, 0x00000001u, 10, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff0a0201u, 0xffff0000u, 0x00000001u, 10, 0x610},
  {0x1efe8010u, 0x00c00000u, 0xff0a0001u, 0x00010000u, 0x00000001u, 10, 0x610},
  {0x1e3e8010u, 0x00800000u, 0xff0a0001u, 0x00060005u, 0x09000001u, 10, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff100001u, 0x00010000u, 0x00000001u, 16, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff0d0001u, 0x00010000u, 0x00000001u, 13, 0x610},
  {0x1efe8010u, 0x00800000u, 0x05100101u, 0x00180000u, 0x00000001u, 16, 0x610},
  {0x1efe8010u, 0x00800000u, 0xff100201u, 0xffff0000u, 0x00000001u, 16, 0x610},
  {0x1efe8010u, 0x00c00000u, 0xff100001u, 0x00010000u, 0x00000001u, 16, 0x610},
  {0x1e3e8010u, 0x00800000u, 0xff100001u, 0x00060005u, 0x09000001u, 16, 0x610},
  {0x1eee0010u, 0x00800000u, 0x041d0601u, 0xffff0009u, 0x00000002u, 29, 0x610},
  {0x1efe8010u, 0x00800000u, 0x050a0101u, 0x00120000u, 0x00000001u, 10, 0x610},
  {0x1efe8010u, 0x00800000u, 0x05100301u, 0x00180000u, 0x00000001u, 16, 0x610},
  {0x1e3ea010u, 0x00800000u, 0xff1d0001u, 0x00060005u, 0x1f000001u, 29, 0x610},
  {0x1eee0010u, 0x00800000u, 0x001d0401u, 0xffff000au, 0x00000002u, 29, 0x610},
  {0x1eee0010u, 0x00c00000u, 0x001d0401u, 0xffff0000u, 0x00000002u, 29, 0x610},
  {0x1e3e8010u, 0x00800000u, 0xff150001u, 0x00090008u, 0x00000001u, 21, 0x605},
  {0x1e3e8010u, 0x00800000u, 0xff140001u, 0x00090008u, 0x00000001u, 20, 0x605},
  {0x1e3e8010u, 0x00800000u, 0xff130001u, 0x00090008u, 0x00000001u, 19, 0x605},
  {0x1ebea010u, 0x00e02000u, 0xff150a01u, 0x0028000au, 0x09000001u, 21, 0x605},
  {0x1ebea010u, 0x00e02000u, 0xff141901u, 0x0028000au, 0x09000001u, 20, 0x605},
  {0x1ebea010u, 0x00e02000u, 0xff130501u, 0x0028000au, 0x09000001u, 19, 0x605},
  {0x1ebea010u, 0x00e02000u, 0xff120401u, 0x0028000au, 0x09000001u, 18, 0x605},
  {0x1efe8010u, 0x00800000u, 0x00000102u, 0x000a0000u, 0x00000001u, 0, 0x610},
  {0x1e308010u, 0x00800000u, 0xff1d0001u, 0x00010000u, 0x00000001u, 29, 0x610},
  {0x1e3e8010u, 0x00800000u, 0xff1d0001u, 0x00010000u, 0x00000001u, 29, 0x610},
  {0x1eee0010u, 0x00800000u, 0x001d0401u, 0xffff000au, 0x00000002u, 29, 0x610},
  {0x1eee0010u, 0x00c00000u, 0x00040004u, 0x00730070u, 0x00000002u, 4, 0x610},
  {0x1eee0010u, 0x00c00000u, 0x00040001u, 0x00740070u, 0x00000002u, 4, 0x610},
  {0x1e3e8010u, 0x00800000u, 0xff1d0001u, 0x004f004eu, 0x00000001u, 29, 0x610},
  {0x1eee0010u, 0x00800000u, 0x001d0301u, 0xffff000au, 0x00000002u, 29, 0x610},
  {0x1eee0010u, 0x00800000u, 0x001d0201u, 0x01630154u, 0x00000002u, 29, 0x610},
  {0x1e3e0010u, 0x00802000u, 0xff150001u, 0x00290028u, 0x07000001u, 21, 0x605},
  {0x1efe8010u, 0x00c00000u, 0x0014000cu, 0x00310030u, 0x1a000001u, 20, 0x605},
  {0x1e3e0010u, 0x00802000u, 0xff000001u, 0x000d000cu, 0x07000001u, 0, 0x610},
  /* EV08 EST06 rows bind EL00 part 1 and EL59 part 0. */
  {0x1efe8010u, 0x00800000u, 0x00010801u, 0x001e0001u, 0x1a000001u, 1, 0x600},
  {0x1e3e0010u, 0x00800000u, 0xff000001u, 0x00010000u, 0x07000001u, 0, 0x659},
  {0x1e3e8010u, 0x00800000u, 0x00000001u, 0x00070006u, 0x00000001u, 0, 0x659},
  /* EV07 original cuts 5, 6 and 8. */
  {0x1ebea010u, 0x00800000u, 0xff1d0001u, 0x00180017u, 0x1f000001u, 29, 0x610},
  {0x1efe8010u, 0x00800000u, 0x00040201u, 0x003c0014u, 0x00000001u, 4, 0x610},
  {0x1ebe8010u, 0x00c00000u, 0x001d0400u, 0x00000000u, 0x00000001u, 29, 0x612},
  {0x1ebea010u, 0x00800000u, 0xff1d0001u, 0x001f001eu, 0x1f000001u, 29, 0x610},
  {0x1ebea010u, 0x00800000u, 0xff1d0001u, 0x00510050u, 0x1f000001u, 29, 0x610},
  {0x1ebea010u, 0x00800000u, 0xff1d0001u, 0x00250024u, 0x1f000001u, 29, 0x610},
  {0x1ece0010u, 0x00800000u, 0x00040004u, 0x004f004cu, 0x00000002u, 4, 0x610},
  {0x1e3e8010u, 0x00800000u, 0xff1d0001u, 0x00310030u, 0x00000001u, 29, 0x610},
  /* EV07 original cuts 12, 14, 15 and 18. */
  {0x1ebfa010u, 0x00800000u, 0xff1d1e01u, 0xffff0000u, 0x1f000001u, 29, 0x610},
  {0x1efe8010u, 0x00800000u, 0x00190002u, 0x004f004eu, 0x00000001u, 25, 0x615},
  {0x1efe8010u, 0x00800000u, 0x00190001u, 0x004f004eu, 0x00000001u, 25, 0x615},
  {0x1e3e0010u, 0x00800000u, 0xff0a0001u, 0x000a0009u, 0x07000001u, 10, 0x620},
  {0x1efe8010u, 0x00800000u, 0x00040401u, 0x0046000au, 0x00000001u, 4, 0x610},
  {0x1efe8010u, 0x00800000u, 0x00040401u, 0x001e0000u, 0x00000001u, 4, 0x610},
  /* EV13 EST09 and EST11/15/17/18. EL16 uses part zero on the
   * attached model, with its own lifetime, even when EL15 is visible. */
  {0x1efe8010u,0x00800000u,0x00140002u,0x000a0009u,1,20,0x615},
  {0x1efe8010u,0x00800000u,0x00180002u,0x000b000au,1,24,0x615},
  {0x1e3e2010u,0x00800000u,1,0x00060005u,0x08000001u,0,0x616},
  {0x1e3e6010u,0x00800000u,1,0x0010000fu,0x08000001u,0,0x616},
  {0x1e3e2010u,0x00800000u,1,0x001a0019u,0x08000001u,0,0x616},
  {0x1e3e0010u,0x00800000u,1,0x00010000u,0x08000001u,0,0x616},
  {0x1e3e0010u,0x00800000u,1,0x00010000u,0x08000001u,0,0x615},
  {0x1e3e0010u,0x00800000u,0,0x00010000u,0x08000001u,0,0x615},
  /* EV11 EL10 hand at cut 6. */
  {0x1efe8010u, 0x00800000u, 0x00040000u, 0x005a003cu, 0x00000001u, 4, 0x610},
 };
 if(w(record+0x134))return 0;
 for(unsigned i=0;i<sizeof(rows)/sizeof(rows[0]);++i){
  if(rows[i].source==source&&rows[i].part==part&&rows[i].header==w(record)&&rows[i].flags==w(record+4)&&
     rows[i].texture==w(record+0xbc)&&rows[i].timing==w(record+0xc0)&&
     rows[i].children==w(record+0x130))return 1;
 }
 return 0;
}

/* Part -2 is the actor root itself (303FD4, 304014). It has no
 * model part handle. A part -1 row instead uses the emitter's own node. */
/* EV14's actual EL5A spark descriptors. Positive parts borrow their real
 * model node; part-1 retains only the actor lifetime and its own CNode. */
int gh_effect_event_ev14_el5a_row(gh_effect_view row)
{
 if(!row.bytes||row.size!=0x2f0)return 0;
 uint64_t hash=UINT64_C(0xcbf29ce484222325);
 for(unsigned i=0;i<0x2f0;i++)hash=(hash^row.bytes[i])*UINT64_C(0x100000001b3);
 switch(hash){
 case UINT64_C(0x602bb93439bea863):
 case UINT64_C(0x287fb543274d2b3c):
 case UINT64_C(0x72494a1ea2b2854d):
 case UINT64_C(0xde9a9f3ae9e8ba52):
 case UINT64_C(0x9949772ce1d79f8d):
 case UINT64_C(0x84036143a4ca8f0f):
 case UINT64_C(0x692fc5be247ebb5c):
 case UINT64_C(0x9126a90ea398a2ec):
 case UINT64_C(0x6e8ba4637251565f):
 return 1;
 default:return 0;
 }
}

/* R602 EFF/TBL1/EST3 is called by EV25's real EL15.303F94 treats
 * -4 as an unbound cNode (-3 alone returns false); -2 selects actor root.
 * Preserve the actor lifetime even when row2A0 is zero. */
static unsigned event_el15_room_row(gh_effect_view row,const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(!row.bytes||row.size!=0x2f0||!actor||(selector&&selector!=actor)||!actor->bytes||
    actor->size<0x30e0||actor->original_vtable214!=0x44b528u||w(actor->bytes+0x214)!=0x44b528u||
    (w(actor->bytes+0x2fc)>>16)!=0x615u)return 0;
 static const uint64_t hashes[]={UINT64_C(0xd9dfd3bea56813b7),UINT64_C(0x751cb5d8c20d3ef4),UINT64_C(0x9c94016d370ddfd8),UINT64_C(0xd06ecfb69fff1b31),UINT64_C(0x99b1ee681dd06ebd),UINT64_C(0x09c6ce91e24cf368),UINT64_C(0xe1d27cda75bd7bf7)};
 uint64_t hash=UINT64_C(14695981039346656037);for(unsigned i=0;i<0x2f0;i++){hash^=row.bytes[i];hash*=UINT64_C(1099511628211);}
 for(unsigned i=0;i<sizeof(hashes)/sizeof(hashes[0]);i++)if(hash==hashes[i])return i+1;
 return 0;
}
/* EV25 cut14's ordinary EL15/EL16 rows use the same 303F94 actor-root
 * and complete part-basis paths as the earlier cuts. Keep complete authored
 * records, actor type and row source together; registered EST ownership is
 * additionally checked by each deferred consumer. Returns original row+1. */
/* Complete EV26 cut9 EST6:9 rows0..5, all EL15/part0 ESP00.
 * Captured before EventEffect::Quit unregisters bank6. */
static unsigned ev26_el15_release_row(const uint8_t*r)
{
 if(!r)return 0;static const uint64_t hashes[]={UINT64_C(0x5db53b3144de7441),UINT64_C(0x0e3834b94058e9157),UINT64_C(0x27ebd1fb911c384a),UINT64_C(0xd1ba82a84f8675d2),UINT64_C(0xe8323f87930070eb),UINT64_C(0xe50d6274a49e0abb)};
 uint64_t h=UINT64_C(14695981039346656037);for(unsigned i=0;i<0x2f0;i++)h=(h^r[i])*UINT64_C(1099511628211);
 for(unsigned i=0;i<6;i++)if(h==hashes[i])return i+1;return 0;
}
static unsigned event_ev25_cut14_row(gh_effect_view row,const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(!row.bytes||row.size!=0x2f0||!actor||selector||!actor->bytes||actor->size<0x30e0||
    actor->original_vtable214!=0x44b528u||w(actor->bytes+0x214)!=0x44b528u)return 0;
 const uint32_t kind=w(actor->bytes+0x2fc)>>16;
 if((kind!=0x615u&&kind!=0x616u)||w(row.bytes+0x2a0)!=(kind<<16))return 0;
 static const uint64_t hashes[]={UINT64_C(0x3e7bf25629860704),UINT64_C(0x4ee076033cf997bd),UINT64_C(0x513a620f62290ad1),UINT64_C(0x58c7ceadc7a93af9),UINT64_C(0xd21bcddd08afb5a1),UINT64_C(0x75eff2623b0fa6a6),UINT64_C(0x38155217d33ebdc4),UINT64_C(0xe0b97fb9bf559741),UINT64_C(0x76c16511a4784f10),UINT64_C(0xe3067c3d3191d4bc),UINT64_C(0x9821bed3d68f5bbc),UINT64_C(0x5169da31f86707da),UINT64_C(0x1b98a669b2567922),UINT64_C(0x7f285a7fb8326a76),UINT64_C(0xa45eb2ceafb359ee),UINT64_C(0x611d9dfc251bcf23),UINT64_C(0x8be3f5a2509d61d2),UINT64_C(0x1e17357335312957)};
 uint64_t hash=UINT64_C(14695981039346656037);for(unsigned i=0;i<0x2f0;i++){hash^=row.bytes[i];hash*=UINT64_C(1099511628211);}
 for(unsigned i=1;i<sizeof(hashes)/sizeof(hashes[0]);i++)if(hash==hashes[i])return i+1;
 return 0;
}
/* The next EV25 cut retains EL16 and uses the same part/root node paths.
 * Full original row identity excludes unrelated acceleration and child modes. */
static unsigned event_ev25_cut15_row(gh_effect_view row,const gh_title_player_view*actor,const gh_title_player_view*selector)
{
 if(!row.bytes||row.size!=0x2f0||!actor||selector||!actor->bytes||actor->size<0x30e0||
    actor->original_vtable214!=0x44b528u||w(actor->bytes+0x214)!=0x44b528u||
    (w(actor->bytes+0x2fc)>>16)!=0x616u||w(row.bytes+0x2a0)!=0x06160000u)return 0;
 static const uint64_t hashes[]={UINT64_C(0xca4077d64ea06d15),UINT64_C(0x13daa2a20e334b68),UINT64_C(0x51b7c262a69be96a),UINT64_C(0x7a34d8de7f2826fd),UINT64_C(0x218875e06f08d403),UINT64_C(0xd2a6c69c7d84302d),UINT64_C(0x1e0f21226406b1e5),UINT64_C(0xcaf76265a8b344e6),UINT64_C(0x6e7f308228471fe6),UINT64_C(0xe56126623ab5aff6),UINT64_C(0xc923e9043ad5a3af)};
 uint64_t hash=UINT64_C(14695981039346656037);for(unsigned i=0;i<0x2f0;i++){hash^=row.bytes[i];hash*=UINT64_C(1099511628211);}
 for(unsigned i=2;i<11;i++)if(hash==hashes[i])return i+1;
 return 0;
}
/* EV29 cut 14 uses EL20's root transform for its eleven-copy trail.
 * Signed part -2 has no model part, the actor supplies the world basis. */
static int ev29_el20_root_copies(gh_effect_view row, const gh_title_player_view *actor,
                                 const gh_title_player_view *selector)
{
  if (!actor || selector || !actor->bytes || actor->size < 0x300 ||
      actor->original_vtable214 != 0x44b528u || (w(actor->bytes + 0x2fc) >> 16) != 0x620u || !row.bytes ||
      row.size != 0x2f0 || w(row.bytes + 0x2a0) != 0x6200000u || row.bytes[0xbe] != 0xfe ||
      row.bytes[0x133] != 0x15)
    return 0;
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < row.size; i++)
    hash = (hash ^ row.bytes[i]) * 16777619u;
  return hash == 0xc4bde727u;
}
int gh_effect_event_actor_root_is_bound(gh_effect_view row,const gh_title_player_view *actor,
 const gh_title_player_view *selector)
{
 if(ev29_el20_root_copies(row,actor,selector))return 1;
 const unsigned room1=r602_room1_shape(row,actor,selector);if(room1>=5)return 1;
 const unsigned cut15=event_ev25_cut15_row(row,actor,selector);if(cut15>=8)return 1;
 const unsigned cut14=event_ev25_cut14_row(row,actor,selector);if(cut14==2||cut14==5)return 1;
 const unsigned el15=event_el15_room_row(row,actor,selector);if(el15==2||el15==3)return 1;
 if(!row.bytes||row.size!=0x2f0||!actor||selector||!actor->bytes||actor->size<0x300||
    actor->original_vtable214!=0x44b528u)return 0;
 const uint8_t *r=row.bytes;
 const uint32_t id=w(r+0x2a0),mode=w(r+0x128),time=w(r+0xc0);
 if (r[0xbe] == 255) {
   static const uint32_t profiles[][2] = {{0x06250000u, 0xa13ed52au}, {0x06250000u, 0xe7377ba9u}};
   uint32_t hash = 2166136261u;
   for (size_t i = 0; i < row.size; i++)
     hash = (hash ^ r[i]) * 16777619u;
   for (unsigned i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
     if (profiles[i][0] == id && profiles[i][1] == hash && ((w(actor->bytes + 0x2fc) >> 16) == (id >> 16)))
       return 1;
 }

 if((w(actor->bytes+0x2fc)>>16)!=(id>>16))return 0;
 /* EV33 EL25 uses the actor world matrix for the part -2 emitters. */
 if(id==0x06250000u){
 static const uint32_t keys[][9]={
  {0x1e000010u,0x00800000u,0xfffe0001u,0x00010000u,0xff000100u,0x08000001u,0x00000000u,0x0000000au,0x06250000u},
  {0x1e0e0010u,0x00800000u,0xfffe0001u,0x00010000u,0xff000100u,0x08000001u,0x00000000u,0x0000000au,0x06250000u},
  {0x1e300010u,0x00800000u,0x00fe0000u,0x00010000u,0xff000100u,0x08000001u,0x00000000u,0x0000000au,0x06250000u},
  {0x1e300010u,0x00801000u,0x00fe0001u,0x003d003cu,0xff000100u,0x08000001u,0x00000000u,0x0000000au,0x06250000u},
  {0x1e3e0010u,0x00800000u,0xfffe0201u,0x00000000u,0xff000000u,0x14000001u,0x00000000u,0x00000000u,0x06250000u},
  {0x1e3e0010u,0x00800000u,0xfffe0214u,0x00010000u,0xff000000u,0x14000001u,0x00000000u,0x00000000u,0x06250000u},
  {0x1e3e0010u,0x00a00000u,0xfffe0201u,0x00000000u,0xff000300u,0x20000001u,0x00000000u,0x00000000u,0x06250000u},
 };
 static const unsigned offsets[]={0,4,0xbc,0xc0,0x128,0x130,0x134,0x18c,0x2a0};
 for(unsigned i=0;i<sizeof(keys)/sizeof(keys[0]);i++){unsigned j=0;
  for(;j<9;j++)if(w(r+offsets[j])!=keys[i][j])break;if(j==9)return 1;
 }return 0;
 }
 /* EV3A EST02 row 0 binds part -2 to EL5A itself. It has no ESP07
  * child. The actor-root transform is shared with EV09. */
 if(id==0x065a0000u)return w(r)==0x1e300010u&&w(r+4)==0x800000u&&
    w(r+0xbc)==0xfffe0001u&&time==0x10000u&&mode==0xff000000u&&
    w(r+0x130)==1&&!w(r+0x134);
 return w(r)==0x1e3e0010u&&w(r+4)==0x800000u&&
    w(r+0xbc)==0xfe0001u&&w(r+0x130)==0x07000001u&&!w(r+0x134)&&
    ((id==0x06340000u&&mode==0xff000000u&&time==0x1e001du)||
     (id==0x06100000u&&mode==0xff000002u&&time==0x130012u));
}

/* EST06's part -1 or -4 keeps the event actor for lifetime but uses the
 * unattached cNode transform, as in 303A30 and 302B24. */
static int final_event_nopart_row(gh_effect_view row)
{
 const uint8_t*r=row.bytes;if(!r||row.size!=0x2f0)return 0;
 static const uint32_t keys[][9]={
 {0x1e3e0010u,0x00802000u,0x00ff0001u,0x00010000u,0xff000100u,0x03000001u,0x00000000u,0x00000000u,0x06000000u},
 {0x1e3e0010u,0x00802000u,0x00ff0001u,0x00010000u,0xff000100u,0x03000001u,0x00000000u,0x00010000u,0x06000000u},
  {0x1e3e0010u,0x00800000u,0x00ff0000u,0x00010000u,0xff000100u,0x03000001u,0x00000000u,0x00010000u,0x06250000u},
  {0x1e3e0010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x03000001u,0x00000000u,0x00010000u,0x06250000u},
  {0x1e3e8010u,0x00800000u,0x00fc0002u,0x000f000eu,0xff000100u,0x00000001u,0x00000000u,0x00000000u,0x06250000u},
 {0x1ee08010u,0x00c80000u,0x00ff0001u,0x00000050u,0xff000000u,0x00000001u,0x00000000u,0x00000000u,0x06250000u},
 };
 static const unsigned offsets[]={0,4,0xbc,0xc0,0x128,0x130,0x134,0x18c,0x2a0};
 for(unsigned i=0;i<sizeof(keys)/sizeof(keys[0]);i++){unsigned j=0;
  for(;j<9;j++)if(w(r+offsets[j])!=keys[i][j])break;if(j==9)return 1;
 }return 0;
}
#include "game_effect_factory_event_attachments.inc"
#include "game_effect_r403_event_attachments.inc"
int gh_effect_event_without_part_is_bound(gh_effect_view row,const gh_title_player_view *actor,
 const gh_title_player_view *selector)
{
 if(factory_event_attachment(row,actor,selector,0))return 1;
 if(actor&&!selector&&actor->bytes&&actor->size>=0x300&&actor->original_vtable214==0x44b528u&&
    final_event_nopart_row(row)&&w(row.bytes+0x2a0)==((w(actor->bytes+0x2fc)>>16)<<16))return 1;
 const unsigned room1=r602_room1_shape(row,actor,selector);if(room1==1)return 1;
 if(event_el15_room_row(row,actor,selector)==1||gh_effect_event_actor_root_is_bound(row,actor,selector))return 1;
 if(actor&&!selector&&actor->bytes&&actor->size>=0x300&&actor->original_vtable214==0x44b528u&&
    (w(actor->bytes+0x2fc)>>16)==0x610u&&row.bytes&&row.size==0x2f0&&
    w(row.bytes+0x0)==0x1efe8010u&&
    w(row.bytes+0x4)==0x00c00000u&&
    w(row.bytes+0xbc)==0x00fc0004u&&
    w(row.bytes+0xc0)==0x00090008u&&
    w(row.bytes+0x128)==0xff000000u&&
    w(row.bytes+0x130)==0x00000001u&&
    w(row.bytes+0x134)==0x00000000u&&
    w(row.bytes+0x2a0)==0x06100000u)return 1;
 if(actor&&!selector&&actor->bytes&&actor->size>=0x300&&actor->original_vtable214==0x44b528u&&
    (w(actor->bytes+0x2fc)>>16)==0x65au&&gh_effect_event_ev14_el5a_row(row)&&row.bytes[0xbe]==0xff)return 1;
 return row.bytes&&row.size==0x2f0&&actor&&!selector&&actor->bytes&&actor->size>=0x300&&
    actor->original_vtable214==0x44b528u&&(w(actor->bytes+0x2fc)>>16)==0x610u&&
    w(row.bytes)==0x1e3e8010u&&w(row.bytes+4)==0x00800000u&&
    w(row.bytes+0xbc)==0xffff0001u&&w(row.bytes+0xc0)==0x00070003u&&
    w(row.bytes+0x128)==0xff000100u&&w(row.bytes+0x130)==1u&&!w(row.bytes+0x134)&&
    w(row.bytes+0x2a0)==0x06100000u;
}

static int el10_short_trail(gh_effect_view row)
{
 if(!row.bytes||row.size!=0x2f0)return 0;
 const uint8_t *r=row.bytes;
 const uint32_t time=w(r+0xc0);
 return w(r)==0x1ebea010u&&w(r+4)==0x00800000u&&w(r+0xbc)==0xff1d0001u&&
    (time>>16)==(time&0xffffu)+1u&&w(r+0x128)==0xff000100u&&
    w(r+0x130)==0x1f000001u&&!w(r+0x134)&&
    ((r[0x18d]==15&&r[0x18e]==5&&!r[0x197])||
     (time==0x470046u&&w(r+0x18c)==0x01020000u&&w(r+0x194)==0x01000000u))&&
    w(r+0x2a0)==0x06100000u;
}

/* EV22 final EST (41 rows): its 31 EL10 attachments use authored
 * part bases, including the two rotating positive-part sprite layouts.
 * Only EL10 sprite rows reach this compact layout comparison. */
static int ev22_final_el10_row(gh_effect_view row)
{
 const uint8_t*r=row.bytes;
 if(!r||row.size!=0x2f0||w(r+0x2a0)!=0x06100000u||w(r+0x130)!=1u)return 0;
 static const uint32_t layouts[][7]={
  {0x1e2e0010u,0x00c80000u,0xff010002u,0x00020001u,0xff000100u,0x00000001u,0x00000000u},
  {0x1e2e0010u,0x00c80000u,0xff020001u,0x00020001u,0xff000100u,0x00000001u,0x00000000u},
  {0x1e2e0010u,0x00c80000u,0xff130002u,0x00020001u,0xff000100u,0x00000001u,0x00000000u},
  {0x1e300010u,0x00c00000u,0x00000601u,0x00000008u,0xff000000u,0x00000001u,0x00000000u},
  {0x1e300010u,0x00c00000u,0x00000601u,0x00000008u,0xff000100u,0x00000001u,0x00000000u},
  {0x1e3e0010u,0x00800000u,0x00000001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u},
  {0x1e3e8010u,0x00800000u,0x00000001u,0x00010000u,0xff000100u,0x00000001u,0x00000000u},
  {0x1e3e8010u,0x00c00000u,0x00000002u,0x00010000u,0xff000100u,0x00000001u,0x00000000u},
  {0x1ebe9010u,0x00c00000u,0xff000001u,0x00000000u,0xff000100u,0x00000001u,0x00000000u},
  {0x1ece8010u,0x00800000u,0xff020601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff040601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff070601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff080601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff090601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff0a0601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff0d0601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff0e0601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff0f0601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff100601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff120601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff130601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff140601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff160601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff170601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1ece8010u,0x00800000u,0xff180601u,0x00150014u,0xff000100u,0x00000001u,0x0000050au},
  {0x1eee6010u,0x00c80000u,0xff170001u,0x00020001u,0xff000100u,0x00000001u,0x00000000u},
  {0x1efee010u,0x00a80000u,0x00010000u,0x000d000au,0xff000000u,0x00000001u,0x00000000u},
  {0x1efee010u,0x00e80000u,0x00010101u,0xffff000au,0xff000100u,0x00000001u,0x00000000u},
  {0x1efee010u,0x00e80000u,0x00010401u,0xffff000au,0xff000000u,0x00000001u,0x00000000u},
 };
 static const unsigned offsets[]={0,4,0xbc,0xc0,0x128,0x130,0x134};
 for(unsigned i=0;i<sizeof(layouts)/sizeof(layouts[0]);i++){
  unsigned j=0;for(;j<7;j++)if(w(r+offsets[j])!=layouts[i][j])break;
  if(j==7)return 1;
 }
 return 0;
}

/* EV25 EST18 binds EM63/64 through the native event factory. The
 * positive-part descriptors share existing basis/child consumers. */
static int ev25_cut18_part(gh_effect_view row,const gh_title_player_view*a,const gh_title_player_view*sel)
{
 if(!a||sel||!a->bytes||a->size!=GH_EVENT_ACTOR_BYTES||a->original_vtable214!=0x44b528u||
  w(a->bytes+0x214)!=0x44b528u||!row.bytes||row.size!=0x2f0)return 0;
 const unsigned kind=w(a->bytes+0x2fc)>>16;
 if((kind!=0x263&&kind!=0x264)||w(row.bytes+0x2a0)!=(kind<<16))return 0;
 static const uint32_t profiles[][8]={
 {0x1e3e0010u,0x800000u,0x1u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0x612u,0x80007u,0xff000002u,0x1a000001u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0x614u,0x1f001eu,0xff000000u,0x1a000001u,0x1414u,0x2640000u},
 {0x1efe8010u,0x800000u,0xff040000u,0x10000u,0xff000100u,0x1u,0x0u,0x2630000u},
 {0x1efe8010u,0x800000u,0xff030000u,0x10000u,0xff000100u,0x1u,0x0u,0x2630000u},
 {0x1efe8010u,0x800000u,0xff0c0000u,0x10000u,0xff000100u,0x1u,0x0u,0x2630000u},
 {0x1efe8010u,0x800000u,0xff120000u,0x10000u,0xff000100u,0x1u,0x0u,0x2630000u},
 {0x1efe8010u,0x800000u,0xff000001u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0xff040001u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0xff070001u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0xff0d0001u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0xff100001u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0xff130001u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0xff140001u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0xff160001u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0xff1d0001u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0xff1e0001u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 {0x1efe8010u,0x800000u,0xff200001u,0x10000u,0xff000100u,0x1u,0x0u,0x2640000u},
 };
 static const unsigned offsets[]={0,4,0xbc,0xc0,0x128,0x130,0x134,0x2a0};
 for(unsigned i=0;i<sizeof(profiles)/sizeof(*profiles);i++){
  unsigned k=0;for(;k<8;k++)if(w(row.bytes+offsets[k])!=profiles[i][k])break;
  if(k==8)return 1;
 }return 0;
}
/* Check the row against the registered EV32 cut before using actor space. */
static int ev32_member(const gh_game_effects*e,uint32_t tag,gh_effect_view row,unsigned type)
{
 const unsigned cut=tag>>16;static const uint8_t counts[]={0,5,7,22,22,24,37,41,41,45,23,21,40,13,20,10,23,18};
 if(!e||!e->event_registered_41c||e->event_data.size!=0x4cc20u||!e->event_data.bytes||
  (tag&65535u)!=6||!cut||cut>17||!row.bytes||row.size!=0x2f0||row.bytes[0x133]!=type)return 0;
 gh_effect_view est;if(lookup_est(e,6,cut,&est)||!est.bytes||est.size<16+counts[cut]*0x2f0u||w(est.bytes+4)!=counts[cut])return 0;
 const uintptr_t base=(uintptr_t)est.bytes+16,at=(uintptr_t)row.bytes;
 return at>=base&&at-base<counts[cut]*0x2f0u&&(at-base)%0x2f0u==0;
}
/* Free class 2 emitters in EV32 use 3041B8 with 15 or 25 children. */
int gh_effect_ev32_free_class2_bound(const gh_game_effects*e,const gh_effect_emitter_view*v)
{
 if(!v||!v->payload||v->payload_size!=0x260||!v->initialized||v->actor||v->selector||v->model||v->part||
  !v->record.bytes||v->record.size!=0x2f0||v->record.bytes[0x128]!=2||v->record.bytes[0xbe]!=0xff||
  w(v->payload+0x110)!=0x24ffu+(w(v->payload+0x18c)>>16)||
  !ev32_member(e,w(v->payload+0x18c),v->record,0))return 0;
 /* Free emitters have no actor. Check the live pool slot and serial. */
 if(!e->native||e->native->owner!=e)return 0;
 const uintptr_t base=(uintptr_t)e->native->emitters,at=(uintptr_t)v->payload;
 if(at<base||at-base>=256u*0x260u||(at-base)%0x260u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x260u);
 const emitter_metadata*m=e->native->slots+slot;
 return m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&m->record==v->record.bytes&&
  m->actor==v->actor&&m->selector==v->selector&&m->model==v->model&&
  (w(e->native->emitters+0x26000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}
static int ev32_part(gh_effect_view row,const gh_title_player_view*actor,const gh_title_player_view*selector)
{
 const uint8_t*r=row.bytes;
 if(!r||row.size!=0x2f0||!actor||selector||!actor->bytes||actor->size!=GH_EVENT_ACTOR_BYTES||
  actor->original_vtable214!=0x44b528u||w(actor->bytes+0x214)!=0x44b528u||
  (int8_t)r[0xbe]<0||w(r+0x2a0)!=((w(actor->bytes+0x2fc)>>16)<<16))return 0;
 static const uint32_t keys[][9]={
 {0x1e320010u,0x802000u,0xff090003u,0xe000du,0xff000400u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1e3e0010u,0x800000u,0x1u,0x10000u,0xff000100u,0x1u,0x0u,0x0u,0x60a0000u},
 {0x1e3e0010u,0x800000u,0x20001u,0x10000u,0xff000100u,0x1u,0x0u,0x0u,0x60a0000u},
 {0x1e3e0010u,0xa00000u,0x301u,0xffff0000u,0xff000700u,0x20000001u,0x0u,0x0u,0x60a0000u},
 {0x1e3e8010u,0x800000u,0x1u,0x10000u,0xff000100u,0x1u,0x0u,0x0u,0x60a0000u},
 {0x1e3e8010u,0x800000u,0x40001u,0x10000u,0xff000100u,0x1u,0x0u,0x0u,0x60a0000u},
 {0x1e3e8010u,0x802000u,0xff090001u,0x110010u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1ebe0010u,0xa00000u,0x301u,0xffff0000u,0xff000700u,0x20000001u,0x0u,0x0u,0x60a0000u},
 {0x1efe0010u,0x800000u,0x1u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0x1u,0xffff0000u,0xff000100u,0x1a000001u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0x201u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0x201u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6250000u},
 {0x1efe0010u,0x800000u,0x301u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0x301u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6250000u},
 {0x1efe0010u,0x800000u,0x401u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x60a0000u},
 {0x1efe0010u,0x800000u,0x401u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6250000u},
 {0x1efe0010u,0x800000u,0x501u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6250000u},
 {0x1efe0010u,0x800000u,0xa01u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0xc01u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0xf01u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x60a0000u},
 {0x1efe0010u,0x800000u,0x1101u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0x1501u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0x20301u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6250000u},
 {0x1efe0010u,0x800000u,0x20401u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0x20401u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6250000u},
 {0x1efe0010u,0x800000u,0x20601u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x60a0000u},
 {0x1efe0010u,0x800000u,0x20801u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0x20d01u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0x60301u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6250000u},
 {0x1efe0010u,0x800000u,0x60501u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0xc0301u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6250000u},
 {0x1efe0010u,0x800000u,0xd0501u,0xffff0000u,0xff000100u,0x1u,0x0u,0x0u,0x6000000u},
 {0x1efe0010u,0x800000u,0xf0005u,0x67005bu,0xff000100u,0x1u,0x0u,0x0u,0x6250000u},
 {0x1efe8010u,0x800000u,0xff150001u,0x10000u,0xff000100u,0x1u,0x0u,0x0u,0x60b0000u},
 {0x1efe8010u,0x800000u,0xff150001u,0xb000au,0xff000100u,0x1u,0x0u,0x0u,0x60b0000u},
 {0x1efe8010u,0x800000u,0xff170001u,0x10000u,0xff000100u,0x1u,0x0u,0x0u,0x60b0000u},
 {0x1efe8010u,0x800000u,0xff170001u,0xb000au,0xff000100u,0x1u,0x0u,0x0u,0x60b0000u}
 };
 static const unsigned offsets[]={0,4,0xbc,0xc0,0x128,0x130,0x134,0x18c,0x2a0};
 for(unsigned i=0;i<sizeof(keys)/sizeof(*keys);++i){unsigned k=0;for(;k<9;++k)if(w(r+offsets[k])!=keys[i][k])break;if(k==9)return 1;}return 0;
}
static int ev32_special_esp(const gh_game_effects*e,const gh_effect_esp_view*v,unsigned type)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||v->type!=type||
  v->creator_identity!=e->native->identity||v->selector||!v->target120_known_null||w(v->payload+0x120)||
  w(v->payload+0x104)!=6u||w(v->payload+0x10c)!=0x24ffu+(w(v->payload+0x23a)>>16)||
  !ev32_member(e,w(v->payload+0x23a),v->record,type))return 0;
 if(v->actor?!ev32_part(v->record,v->actor,v->selector):w(v->record.bytes+0x2a0)!=0)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 return m->associated&&!m->quiesced&&m->serial==v->serial&&m->type==v->type&&
  m->initialized==v->initialized&&m->record.bytes==v->record.bytes&&m->record.size==v->record.size&&
  m->actor==v->actor&&m->selector==v->selector&&m->emitter_slot==v->emitter_slot&&m->emitter_serial==v->emitter_serial&&
  m->parent_emitter==v->parent_emitter&&m->parent_serial==v->parent_serial&&
  (w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}
/* EV8A uses registered cuts 1..4 and EL25's real positive parts. */
/* EV6C's last cut uses EM74 hand part 4 followed by a free ESP09.
 * Check the mounted bank and ordinal. Another cut with the same
 * emitter type does not imply the same parent or history. */
static int ev6c_trail(const gh_game_effects *e, uint32_t tag, gh_effect_view row, unsigned type)
{
  if (!e || !e->event_registered_41c || tag != 0xc0006u || !row.bytes || row.size != 0x2f0 ||
      row.bytes[0x133] != type || (type != 0x1f && type != 9))
    return 0;
  gh_effect_view group;
  if (lookup_est(e, 6, 12, &group) || !group.bytes || group.size < 16 + 6 * 0x2f0 ||
      w(group.bytes + 4) != 6 || row.bytes != group.bytes + 16 + (type == 9 ? 3 : 0) * 0x2f0)
    return 0;
  const uint8_t *p = row.bytes;
  return type == 9 ? (w(p) == 0x1e3e0010 && w(p + 4) == 0xc00000 && w(p + 0xbc) == 0xff0001 &&
                      w(p + 0xc0) == 0x10000 && !w(p + 0x2a0))
                   : (w(p) == 0x1e0e8010 && w(p + 4) == 0x800000 && w(p + 0xbc) == 0xff040001 &&
                      w(p + 0xc0) == 0x150014 && w(p + 0x2a0) == 0x02740000);
}
static int ev8a_member(const gh_game_effects*e,uint32_t tag,gh_effect_view row,unsigned type)
{
 const unsigned cut=tag>>16;static const unsigned counts[]={0,41,38,38,52};
 if(!e||!e->event_registered_41c||(tag&65535u)!=6||cut<1||cut>4||!row.bytes||row.size!=0x2f0||row.bytes[0x133]!=type)return 0;
 gh_effect_view group;if(lookup_est(e,6,cut,&group)||!group.bytes||group.size<16+counts[cut]*0x2f0||
  w(group.bytes+4)!=counts[cut]||w(group.bytes+16+0x2a0)!=0x6250000u)return 0;
 for(unsigned i=0;i<counts[cut];i++)if(row.bytes==group.bytes+16+i*0x2f0)return 1;
 return 0;
}
static int ev8a_part(gh_effect_view row,const gh_title_player_view*a,const gh_title_player_view*selector)
{
 if(!a||selector||!a->bytes||a->size!=GH_EVENT_ACTOR_BYTES||a->original_vtable214!=0x44b528u||
  w(a->bytes+0x214)!=0x44b528u||(w(a->bytes+0x2fc)>>16)!=0x625u||
  !row.bytes||row.size!=0x2f0||w(row.bytes+0x2a0)!=0x6250000u)return 0;
 static const uint32_t profiles[][7]={
 {0x1e3e0010u,0x800000u,0x1u,0x10000u,0xff000100u,0x7000001u,0x0u},
 {0x1e3e8010u,0x800000u,0xff0d0001u,0x60005u,0xff000100u,0x1u,0x0u},
 {0x1e3e8010u,0x800000u,0xff0e0001u,0x60005u,0xff000100u,0x1u,0x0u},
 {0x1e3e8010u,0x800000u,0xff0f0001u,0x60005u,0xff000100u,0x1u,0x0u},
 {0x1e3e8010u,0x800000u,0xff100001u,0x60005u,0xff000100u,0x1u,0x0u},
 {0x1ebe8010u,0xc00000u,0x30e1401u,0xffff000au,0xff000100u,0x1f000001u,0x0u},
 {0x1ebea010u,0xc00000u,0xff0f1401u,0xffff000au,0xff000100u,0x1f000001u,0x0u},
 {0x1efe0010u,0x800000u,0x20002u,0xa0000u,0xff000100u,0x1u,0x0u},
 {0x1efe0010u,0x800000u,0x20301u,0xffff0000u,0xff000100u,0x1u,0x0u},
 {0x1efe0010u,0x800000u,0x60301u,0xffff0000u,0xff000100u,0x1u,0x0u},
 {0x1efe0010u,0x800000u,0xc0301u,0xffff0000u,0xff000100u,0x1u,0x0u},
 {0x1efe0010u,0xc00000u,0x30d0301u,0x140005u,0xff000100u,0x1u,0x0u},
 {0x1efe0010u,0xc00000u,0x30f0301u,0x140005u,0xff000100u,0x1u,0x0u},
 {0x1efe0010u,0xc00000u,0x30f0401u,0xc0005u,0xff000100u,0x1u,0x0u},
 {0x1efe8010u,0x800000u,0x20001u,0xa0000u,0xff000100u,0x1u,0x0u},
 {0x1efe8010u,0xc00000u,0x30e0301u,0x140000u,0xff000100u,0x1u,0x0u},
 {0x1efee010u,0xc00000u,0xc0e0701u,0xffff0005u,0xff000100u,0x1u,0x0u},
 {0x1efee010u,0xc00000u,0xc0f0601u,0xffff0005u,0xff000100u,0x1u,0x0u}
 };
 static const unsigned offsets[]={0,4,0xbc,0xc0,0x128,0x130,0x134};
 for(unsigned i=0;i<sizeof(profiles)/sizeof(*profiles);i++){
  unsigned k=0;for(;k<7;k++)if(w(row.bytes+offsets[k])!=profiles[i][k])break;
  if(k==7)return 1;
 }return 0;
}
#include "game_effect_event_actor_rows.inc"
/* Remaining supplied EV03 EST15..23 actor records. All fields are
 * authenticated through the complete original 2F0-byte row hash. */
static const struct ev03_actor_part_record {
  uint16_t index, count, row, kind;
  uint8_t part, type;
  uint32_t hash;
} ev03_actor_parts[] = {{15, 8, 2, 0x605, 4, 0x7, 0x6a2d36ceu},   {15, 8, 3, 0x605, 4, 0x18, 0xa41ac8d0u},
                        {15, 8, 4, 0x605, 4, 0x0, 0x9a4fe954u},   {15, 8, 5, 0x605, 4, 0x0, 0x0a73c8d3u},
                        {15, 8, 6, 0x646, 10, 0x0, 0x4fe31840u},  {15, 8, 7, 0x605, 0, 0x1a, 0x6eea2f5eu},
                        {16, 1, 0, 0x605, 0, 0x0, 0x8654ed25u},   {17, 5, 0, 0x641, 21, 0x1a, 0xcfcb80cbu},
                        {17, 5, 1, 0x641, 24, 0x1a, 0x80056eeau}, {17, 5, 4, 0x605, 0, 0x1a, 0xbd0bb309u},
                        {18, 3, 0, 0x641, 0, 0x7, 0x60e14f85u},   {18, 3, 1, 0x641, 9, 0x9, 0x89e517d6u},
                        {18, 3, 2, 0x641, 9, 0x9, 0xa1716eb4u},   {19, 3, 0, 0x605, 4, 0x7, 0x6ac606a4u},
                        {19, 3, 1, 0x605, 0, 0x1a, 0x0f318803u},  {19, 3, 2, 0x605, 0, 0x1a, 0xbe34898cu},
                        {20, 4, 2, 0x605, 0, 0x1a, 0x61446a2cu},  {20, 4, 3, 0x605, 0, 0x1a, 0xc3d71916u},
                        {21, 4, 2, 0x641, 21, 0x0, 0xb8dc78c5u},  {21, 4, 3, 0x641, 21, 0x0, 0xb11d93e2u},
                        {22, 4, 2, 0x641, 21, 0x1a, 0xe9cfc6b6u}, {22, 4, 3, 0x641, 24, 0x1a, 0x42419037u},
                        {23, 6, 2, 0x641, 21, 0x0, 0x0f49816fu},  {23, 6, 3, 0x641, 21, 0x0, 0x7824329au},
                        {23, 6, 4, 0x641, 21, 0x0, 0x8d5695eeu},  {23, 6, 5, 0x641, 24, 0x0, 0x3bb9136au}};
static int ev03_actor_part_row(gh_effect_view row, unsigned kind)
{
  if (!row.bytes || row.size != 0x2f0 || w(row.bytes + 0x2a0) != (uint32_t)kind << 16 || row.bytes[0x136])
    return 0;
  uint32_t hash = 2166136261u;
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * 16777619u;
  for (unsigned i = 0; i < sizeof(ev03_actor_parts) / sizeof(*ev03_actor_parts); i++) {
    const struct ev03_actor_part_record *r = ev03_actor_parts + i;
    if (r->kind == kind && r->part == row.bytes[0xbe] && r->type == row.bytes[0x133] && r->hash == hash)
      return 1;
  }
  return 0;
}
static int event_ev03_actor_part_member(const gh_game_effects *e, uint32_t tag, gh_effect_view row,
                                        unsigned type)
{
  if (!e || !e->event_registered_41c || (tag & 65535u) != 6 || !row.bytes || row.size != 0x2f0 ||
      row.bytes[0x133] != type || !event_owns_row(e, tag, row))
    return 0;
  const unsigned kind = w(row.bytes + 0x2a0) >> 16;
  if (!ev03_actor_part_row(row, kind))
    return 0;
  gh_effect_view est;
  if (gh_effect_est_at_00306030(e, 6, tag >> 16, &est) || !est.bytes)
    return 0;
  for (unsigned i = 0; i < sizeof(ev03_actor_parts) / sizeof(*ev03_actor_parts); i++) {
    const struct ev03_actor_part_record *r = ev03_actor_parts + i;
    if (r->index == (tag >> 16) && r->kind == kind && r->type == type &&
        est.size == 16 + (size_t)r->count * 0x2f0 && w(est.bytes + 4) == r->count &&
        row.bytes == est.bytes + 16 + (size_t)r->row * 0x2f0)
      return 1;
  }
  return 0;
}
/* EV3B/3C use EL00 and the five EM70 models. The effect's actor ID
 * retains the original source row, independent of the shared pack. */
static int deck_event_part(gh_effect_view row, const gh_title_player_view *actor)
{
  if (!actor || !actor->bytes || actor->size < 0x300 || actor->original_vtable214 != 0x44b528u ||
      !row.bytes || row.size != 0x2f0 || row.bytes[0x136])
    return 0;
  const unsigned kind = w(actor->bytes + 0x2fc) >> 16;
  if ((kind != 0x600 && (kind < 0x270 || kind > 0x274)) || w(row.bytes + 0x2a0) != (kind << 16))
    return 0;
  static const struct {
    uint32_t hash;
    uint16_t source;
  } records[] = {
      {0x286da612u, 0x600}, {0x90da80b2u, 0x600}, {0x036b4599u, 0x274}, {0xad690e9bu, 0x274},
      {0x4bf6476bu, 0x274}, {0x03c4e945u, 0x274}, {0x2e5409feu, 0x274}, {0xfaba0dc2u, 0x271},
      {0x476c7c84u, 0x271}, {0x8ad963b7u, 0x271}, {0x88ede429u, 0x272}, {0x9662824fu, 0x272},
      {0xef45a211u, 0x272}, {0x0cb876cfu, 0x270}, {0x767641a9u, 0x270}, {0x4a9aac7fu, 0x270},
      {0x63c201ddu, 0x273}, {0x700e6b1fu, 0x273}, {0x144e524eu, 0x273}, {0x576a7efcu, 0x274},
      {0xf4872f9bu, 0x273}, {0x002be61eu, 0x272}, {0x659b3547u, 0x271}, {0x20311a5cu, 0x270},
      {0x8d914540u, 0x274}, {0xe25d53c9u, 0x274}, {0x46bffc4eu, 0x273}, {0x003fb803u, 0x272},
      {0xbde74764u, 0x271}, {0xfa26308fu, 0x270}, {0x857529b8u, 0x274}, {0x9b11b767u, 0x273},
      {0x95c5355au, 0x272}, {0x27304741u, 0x271}, {0xacc2c81cu, 0x270}, {0x53ec1d81u, 0x600},
  };
  uint32_t hash = 2166136261u;
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * 16777619u;
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++)
    if (hash == records[i].hash && kind == records[i].source)
      return 1;
  return 0;
}
/* Original EV15 bank 6 attaches its trail to EL10 part 29, with
 * sparks on parts 4 and 29. Validate the entire EST row, including
 * its timing, when the event bank has already left the registry. */
/* Original EV19 bank6: all actor-bearing rows in cuts2/3/16/18.
 * The full authored row certifies timing, selected part, ESP type and
 * rendering fields; native emitter/ESP code keeps their normal behavior. */
static unsigned ev19_el10_part_row(gh_effect_view row)
{
  if (!row.bytes || row.size != 0x2f0 || w(row.bytes + 0x2a0) != 0x06100000u || row.bytes[0xbe] == 255)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * UINT64_C(1099511628211);
  static const struct {
    unsigned cut, part, type;
    uint64_t hash;
  } rows[] = {
      {2, 29, 31, UINT64_C(0x0C0E72741BA9A5AD)},  {2, 29, 0, UINT64_C(0x3F76EBCD70935E74)},
      {2, 4, 0, UINT64_C(0x6090FB2F6AA6294F)},    {3, 29, 31, UINT64_C(0x528FA5698363999B)},
      {3, 4, 0, UINT64_C(0x2A3A41C520651800)},    {16, 16, 0, UINT64_C(0x5BF08A42D381A82F)},
      {16, 16, 0, UINT64_C(0x500094F47B57F557)},  {16, 15, 0, UINT64_C(0xC26EB75CCFE61677)},
      {16, 14, 0, UINT64_C(0x7AE197588B5533A0)},  {16, 13, 0, UINT64_C(0x976FFF9302294DEB)},
      {16, 4, 0, UINT64_C(0xD374766A43305FDE)},   {16, 2, 0, UINT64_C(0x23CA586A2B908C4F)},
      {16, 10, 0, UINT64_C(0x0B3E9CF554115842)},  {16, 9, 0, UINT64_C(0xE7C9D641B95CFBAD)},
      {16, 8, 0, UINT64_C(0x3442EF3280AE41E2)},   {16, 7, 0, UINT64_C(0x9BF1BAE64CDCB9E3)},
      {16, 4, 31, UINT64_C(0x61853169808A426F)},  {16, 8, 31, UINT64_C(0x5E79DEC52C5B1C6E)},
      {16, 14, 31, UINT64_C(0xEDB307557975B290)}, {16, 16, 0, UINT64_C(0x855A5A980EF1BB68)},
      {16, 15, 0, UINT64_C(0xAC4BFDA0B4BA50F0)},  {16, 14, 0, UINT64_C(0x6D2F23539C2B845C)},
      {16, 13, 0, UINT64_C(0x0840D9B96588A402)},  {16, 4, 0, UINT64_C(0xD655E85FFCA7E558)},
      {16, 3, 0, UINT64_C(0x82C0C356C68C26E8)},   {16, 2, 0, UINT64_C(0xA585F3E8CF621461)},
      {16, 10, 0, UINT64_C(0x8DA640596380FA02)},  {16, 9, 0, UINT64_C(0x9868013E37C4FE0E)},
      {16, 8, 0, UINT64_C(0xF37C8081AC113D58)},   {16, 7, 0, UINT64_C(0x76F851169FDF768D)},
      {18, 16, 0, UINT64_C(0x17EFB2E389F08A3F)},  {18, 16, 0, UINT64_C(0x3FA9F4C86F21243D)},
      {18, 15, 0, UINT64_C(0x9BC316E78B9899E7)},  {18, 14, 0, UINT64_C(0x40D5C9DE48945422)},
      {18, 13, 0, UINT64_C(0x74A6D9D30D47BF66)},  {18, 4, 0, UINT64_C(0x717A7DFF8D88F269)},
      {18, 2, 0, UINT64_C(0xA7180C923C5DE508)},   {18, 10, 0, UINT64_C(0x38CC2AD693AED700)},
      {18, 9, 0, UINT64_C(0xFAE65A2657BE60BD)},   {18, 8, 0, UINT64_C(0xCB500C7F50217680)},
      {18, 7, 0, UINT64_C(0xE6CF852E52D4AF31)},   {18, 4, 31, UINT64_C(0xE0507ABD48D88E39)},
      {18, 8, 31, UINT64_C(0xDF6DC887B0AC0868)},  {18, 14, 31, UINT64_C(0xE62842C64ABF27E2)},
      {18, 16, 0, UINT64_C(0xCD921536B58A5926)},  {18, 15, 0, UINT64_C(0x9E7CD57D921BDD07)},
      {18, 14, 0, UINT64_C(0x5209011FF162C13E)},  {18, 13, 0, UINT64_C(0xE9B1289269CEB81A)},
      {18, 4, 0, UINT64_C(0x0D431C021C5AD237)},   {18, 3, 0, UINT64_C(0x0A542E4BE99EB3F7)},
      {18, 2, 0, UINT64_C(0x5C7FCABB04A0DBAE)},   {18, 10, 0, UINT64_C(0xB6EF2EBE84DB5008)},
      {18, 9, 0, UINT64_C(0x23AAEF790998B1C1)},   {18, 8, 0, UINT64_C(0xA5B98D28CF4DC648)},
      {18, 7, 0, UINT64_C(0x1CEE0261239D16D1)},
  };
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (rows[i].part == row.bytes[0xbe] && rows[i].type == row.bytes[0x133] && rows[i].hash == hash)
      return rows[i].cut;
  return 0;
}
/* Original EV20 positive-part rows. Full records include the native
 * part basis, timings, sprite fields and source-kind/code identity. */
static unsigned ev20_original_part_row(gh_effect_view row, const gh_title_player_view *actor)
{
  if (!row.bytes || row.size != 0x2f0 || !actor || !actor->bytes || actor->size < 0x300 ||
      actor->original_vtable214 != 0x44b528u)
    return 0;
  const unsigned kind = w(actor->bytes + 0x2fc) >> 16;
  if (w(row.bytes + 0x2a0) != (kind << 16))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * UINT64_C(1099511628211);
  static const struct {
    unsigned cut, kind, part, type;
    uint64_t hash;
  } rows[] = {
      {8, 0x625, 0, 0, UINT64_C(0x41A565F7E31AF9CD)},   {8, 0x625, 0, 0, UINT64_C(0x3C63E89FB9CAD74C)},
      {9, 0x625, 0, 0, UINT64_C(0x4B93AAE777037900)},   {9, 0x625, 0, 0, UINT64_C(0xD446F0CFF83EF41F)},
      {10, 0x60A, 21, 0, UINT64_C(0xEDC76ADF05AFF9C2)}, {10, 0x60A, 21, 0, UINT64_C(0xF40AE45283AAF3D8)},
      {10, 0x60A, 25, 0, UINT64_C(0x900E7C26FFA35D2E)}, {10, 0x60A, 25, 0, UINT64_C(0x68CB1F7AFCDC5CDC)},
      {11, 0x60A, 0, 7, UINT64_C(0x78E64258E8C7E33A)},  {16, 0x600, 10, 0, UINT64_C(0xA0359329E0B0A39A)},
  };
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (rows[i].kind == kind && rows[i].part == row.bytes[0xbe] && rows[i].type == row.bytes[0x133] &&
        rows[i].hash == hash)
      return rows[i].cut;
  return 0;
}
static int ev15_el10_part_row(gh_effect_view row)
{
  if (!row.bytes || row.size != 0x2f0 || w(row.bytes + 0x2a0) != 0x06100000u ||
      w(row.bytes + 4) != 0x800000u || (row.bytes[0xbe] != 4 && row.bytes[0xbe] != 29))
    return 0;
  uint64_t expected;
  unsigned group;
  switch (w(row.bytes + 0xc0)) {
  case 0x006f006e:
    expected = UINT64_C(0xAEF07C50CCCBD70B);
    group = 8;
    break;
  case 0x00960078:
    expected = UINT64_C(0x5370EB1D8C486A90);
    group = 8;
    break;
  case 0x005b005a:
    expected = UINT64_C(0x80DAA1602902B26B);
    group = 14;
    break;
  case 0x00830082:
    expected = UINT64_C(0x61B6765AD049080A);
    group = 14;
    break;
  case 0x00da00d7:
    expected = UINT64_C(0x6090FB2F6AA6294F);
    group = 14;
    break;
  default:
    return 0;
  }
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * UINT64_C(1099511628211);
  return hash == expected ? (int)group : 0;
}
int gh_effect_event_part_is_bound(gh_effect_view row,const gh_title_player_view *actor,
 const gh_title_player_view *selector){
 if(actor&&selector==actor&&actor->bytes&&actor->size>=0x4e0&&actor->original_vtable214==0x44b840u&&
    (w(actor->bytes+0x214)==0x44b840u||(w(actor->bytes+0x214)==0x41eca0u&&(w(actor->bytes+0x250)&0x80000000u)))&&
    (w(actor->bytes+0x2fc)>>16)==0x500u&&ev34_nested_part_row(row))return 1;

 if(r403_event_attachment_row(row,actor,selector,0,0))return 1;
 if(factory_event_attachment(row,actor,selector,1))return 1;
 if(ev40_ev5c_original_part(row,actor,selector))return 1;
 if(ev32_part(row,actor,selector))return 1;
 if(ev7b_part(row,actor,selector)||ev8a_part(row,actor,selector))return 1;
 if(ev25_cut18_part(row,actor,selector))return 1;
 const unsigned room1=r602_room1_shape(row,actor,selector);if(room1>=2&&room1<=4)return 1;
 const unsigned cut15=event_ev25_cut15_row(row,actor,selector);if(cut15==3||(cut15>=5&&cut15<=7))return 1;
 const unsigned cut14=event_ev25_cut14_row(row,actor,selector);if(cut14==3||cut14==4||cut14>=6)return 1;
 if(event_el15_room_row(row,actor,selector)>=4)return 1;
 if(!row.bytes||row.size!=0x2f0||!actor||(selector&&selector!=actor)||!actor->bytes||actor->size<0x300||
    actor->original_vtable214!=0x44b528u||row.bytes[0x136])return 0;
 unsigned kind=actor->bytes[0x2fe]|(unsigned)actor->bytes[0x2ff]<<8;
 const uint32_t row_actor=w(row.bytes+0x2a0);
 if(!selector&&kind==0x610&&ev15_el10_part_row(row))return 1;
 if(!selector&&r500_event_cut_row(row,actor))return 1;
 if(!selector&&ev20_original_part_row(row,actor))return 1;
 if(!selector&&kind==0x610&&ev19_el10_part_row(row))return 1;
 if(!selector&&deck_event_part(row,actor))return 1;
 if(!selector&&row_actor==((uint32_t)kind<<16)&&ev03_actor_part_row(row,kind))return 1;
 if(!selector&&kind==0x646&&row_actor==0x06460000u&&ev03_el46_part_row(row))return 1;
 /* EV2D bank6, EST2. Both authored ESP1A rows attach to the actual
  * EMA2 part zero. Their distinct lifetimes come from the mounted rows. */
 if (!selector && kind == 0x2a2 && row_actor == 0x02a20000u && !row.bytes[0xbe] &&
     row.bytes[0x133] == 0x1a && w(row.bytes + 4) == 0x00800000u) {
   uint32_t h = 2166136261u;
   for (unsigned i = 0; i < 0x2f0; i++)
     h = (h ^ row.bytes[i]) * 16777619u;
   return h == 0x23212591u || h == 0x6b554511u;
 }
 if ((!selector || selector == actor) && kind == 0x670 && row_actor == 0x06700000u &&
     row.bytes[0xbe] == 1) {
   uint32_t hash = 2166136261u;
   for (unsigned i = 0; i < 0x2f0; i++)
     hash = (hash ^ row.bytes[i]) * 16777619u;
   if (hash == 0xaf7d50c9u || hash == 0xb2031e55u || hash == 0x14300ed3u || hash == 0xf523d3e8u)
     return 1;
 }
 /* Exact original EV4C/EV6F part rows, including800000 attachment
  * mode as well asC00000. Mounted EST payloads remain authoritative. */
 /* R605's room bank gives the EM11 part emitter its own actor
  * as selector. Event cut emitters instead leave this field empty. */
 if (selector == actor && kind == 0x211 && row_actor == 0x02110000u && row.bytes[0xbe] < 128 &&
     !row.bytes[0x133] && w(row.bytes + 4) == 0x800000u) {
   static const uint32_t sprites[] = {0x823a8f2fu, 0xaea53c54u, 0x39e3d84eu, 0x721ef212u,
                                      0x4d2ea775u, 0x2e50bf47u, 0x2fdce7d1u, 0x5f29e945u};
   uint32_t hash = 2166136261u;
   for (size_t i = 0; i < row.size; i++)
     hash = (hash ^ row.bytes[i]) * 16777619u;
   for (unsigned i = 0; i < sizeof(sprites) / sizeof(*sprites); i++)
     if (hash == sprites[i])
       return 1;
 }
 const int second_prop=(kind==0x3b8||kind==0x3b9)&&row_actor==(((uint32_t)kind<<16)|1u);
 if (!selector && (row_actor == ((uint32_t)kind << 16) || second_prop) && row.bytes[0xbe] != 255 &&
     (w(row.bytes + 4) == 0xc00000u || w(row.bytes + 4) == 0x800000u || w(row.bytes + 4)==0x880000u ||
      (kind==0x620 && (w(row.bytes+4)==0xa00000u || w(row.bytes+4)==0x802000u)) ||
      ((kind==0x64a||kind==0x646||kind==0x641) &&
       (w(row.bytes+4)==0xc80000u||w(row.bytes+4)==0xa80000u||w(row.bytes+4)==0xe80000u)))) {
   static const uint32_t profiles[][2] = {
       /* EV29 EL20 sprites in cuts 13 and 14. */
       {0x06200000u, 0x6d83b377u},
       {0x06200000u, 0x7cc36b1au},
       {0x06200000u, 0xb9ba25b9u},
       {0x06200000u, 0xac27cc37u},
       {0x06200000u, 0x7eaa0f04u},
       {0x06200000u, 0x399d8bf6u},
       {0x06200000u, 0xf94f695du},
       {0x06200000u, 0x7586eda2u},
       {0x06200000u, 0x3971185cu},
       {0x06200000u, 0xf92c09e6u},
       {0x06200000u, 0x320009b4u},
       {0x06200000u, 0xf769cc5fu},
       {0x06200000u, 0x94650852u},
       {0x06200000u, 0xfb7aaf30u},
       {0x06200000u, 0xefed564bu},
       {0x06200000u, 0x84b7a28fu},
       {0x06200000u, 0x956efcf9u},
       {0x06200000u, 0x9d016804u},
       {0x06200000u, 0x6d089d15u},
       {0x06200000u, 0xb1545044u},
       {0x06200000u, 0x9e3d5c7du},
       {0x06200000u, 0xc75b3a68u},
       {0x06200000u, 0x93bd0ca7u},
       {0x06200000u, 0x6d90b285u},
       {0x06200000u, 0x5bbbbadau},
       {0x06200000u, 0x1b12d394u},
       {0x06200000u, 0x64a4d27bu},
       {0x06200000u, 0xafed3ab0u},
       {0x06200000u, 0x8ebcb002u},
       {0x06200000u, 0x08ecbdb4u},
       {0x06200000u, 0x01f2e052u},
       {0x06200000u, 0x16339b97u},
       {0x06200000u, 0x7e73e850u},
       {0x06200000u, 0x9d8ff32eu},
       {0x06200000u, 0x867dcfd4u},
       {0x06200000u, 0xae8f8e27u},
       {0x06200000u, 0x68ae90dau},
       {0x06200000u, 0xf9b537c5u},
       {0x06200000u, 0x9c7d683du},
       {0x06200000u, 0xa4c5deb4u},
       {0x06200000u, 0x92aeda80u},
       {0x06200000u, 0xc365f189u},
       {0x06200000u, 0xe4c502c2u},
       {0x06200000u, 0xd0dda82au},
       {0x06200000u, 0x6c7d1bf6u},
       /* EV29 EL20 trails and flashes, EL2A flash, EV7A EM1F and OM78. */
       {0x06200000u, 0x7363fbe5u},
       {0x06200000u, 0x745f9f13u},
       {0x06200000u, 0xba3f6d9du},
       {0x06200000u, 0x91b5efa2u},
       {0x06200000u, 0x777cdcd6u},
       {0x06200000u, 0x5bd00634u},
       {0x062a0000u, 0xc1d66143u},
       {0x021f0000u, 0x83e9fcbfu},
       {0x021f0000u, 0x5344f507u},
       {0x021f0000u, 0xdb069618u},
       {0x021f0000u, 0x112b2379u},
       {0x021f0000u, 0xb25071a1u},
       {0x021f0000u, 0xa1301822u},
       {0x03780000u, 0x5bd89e31u},
       {0x03780000u, 0x4bb9b5a4u},
       {0x03780000u, 0x65705116u},
       {0x03780000u, 0x827cf369u},
       /* EV6B includes both prop occurrences selected by event row ID. */
       {0x02110000u, 0x02fa0db7u},
       {0x02110000u, 0x0985dd0cu},
       {0x02110000u, 0xa74ec286u},
       {0x02110000u, 0xb1c91dd7u},
       {0x03b80000u, 0x585e27c0u},
       {0x03b80000u, 0xdc99aa16u},
       {0x03b80001u, 0x7ed6a5a1u},
       {0x03b80001u, 0xb353ccdfu},
       {0x03b90000u, 0x035fdcafu},
       {0x03b90000u, 0x2b1a01a5u},
       {0x03b90000u, 0x3d8db7b9u},
       {0x03b90000u, 0x580d5b5bu},
       {0x03b90000u, 0x7601e2bau},
       {0x03b90000u, 0x859989a5u},
       {0x03b90000u, 0x97157037u},
       {0x03b90000u, 0xa345744bu},
       {0x03b90000u, 0xe688cdf2u},
       {0x03b90000u, 0xe9153945u},
       {0x03b90000u, 0xf3149a1au},
       {0x03b90000u, 0xfe669112u},
       {0x03b90001u, 0x04d51613u},
       {0x03ba0000u, 0xae7513bcu},
       {0x03ba0000u, 0xcb031089u},
       {0x03ba0000u, 0xea1e89fcu},
       {0x06000000u, 0x18026f1cu},
       {0x06000000u, 0x3bdbe390u},
       {0x06000000u, 0x3e5d5b2du},
       {0x06000000u, 0x464d01f0u},
       {0x06000000u, 0xb64617f5u},
       /* EV6C, EL00 and the five original EM70 group actors. */
       {0x02700000u, 0x20311a5cu},
       {0x02710000u, 0x659b3547u},
       {0x02720000u, 0x002be61eu},
       {0x02730000u, 0x4bd59709u},
       {0x02730000u, 0xeb9afdc6u},
       {0x02730000u, 0xf4872f9bu},
       {0x02740000u, 0x37d803beu},
       {0x02740000u, 0x3c982f69u},
       {0x02740000u, 0x4618d175u},
       {0x02740000u, 0x57113ff7u},
       {0x02740000u, 0x576a7efcu},
       {0x02740000u, 0x58138a18u},
       {0x02740000u, 0x61eab756u},
       {0x02740000u, 0x7a6fb834u},
       {0x02740000u, 0x8e3cf227u},
       {0x02740000u, 0xa003faffu},
       {0x06000000u, 0x55b9da66u},
       {0x06000000u, 0x59a4b490u},
       {0x06000000u, 0x5ce007f9u},
       {0x06000000u, 0x98d9391du},
       {0x06000000u, 0xb3ff87f0u},
       {0x06000000u, 0xbd207b32u},
       {0x06000000u, 0xd2b64fa5u},
       {0x06000000u, 0xe6a01daeu},
       /* EV5B and EV5A. Packed enemy sources use their live actor part transforms. */
       {0x02170000u, 0x17091c43u},
       {0x02170000u, 0x1a5a514cu},
       {0x02170000u, 0xd7c0b666u},
       {0x02170000u, 0x8ee404adu},
       {0x02020000u, 0x527e590du},
       {0x02030000u, 0x1eac45dbu},
       {0x02160000u, 0x68fa21dbu},
       {0x02170000u, 0x8a611614u},
       {0x02170000u, 0x3eebc74fu},
       {0x02170000u, 0x996db1deu},
       {0x02170000u, 0x9ccdba70u},
       {0x02170000u, 0xd0df26d6u},
       {0x02170000u, 0x3d2c7e70u},
       {0x02170000u, 0x525abc13u},
       {0x02170000u, 0x610675e6u},
       {0x02170000u, 0xfc833ac7u},
       {0x02170000u, 0x4c0c0749u},
       {0x02170000u, 0xb0b41ac6u},
       {0x02170000u, 0x975d50e9u},
       {0x02170000u, 0x714b3749u},
       {0x02170000u, 0xb3f70a64u},
       {0x02170000u, 0xdc7657d2u},
       /* EV4C cut 10. EL4A, EL46 and EL41 each have the same thirteen
        * attached rows. Only the verified actor byte at +2A2 differs. */
       {0x064a0000u, 0x5624fcc8u},
       {0x064a0000u, 0xa21c267fu},
       {0x064a0000u, 0xc9373cd7u},
       {0x064a0000u, 0xcabf16a5u},
       {0x064a0000u, 0xbee64b97u},
       {0x064a0000u, 0xc525e58du},
       {0x064a0000u, 0x25ecdc96u},
       {0x064a0000u, 0xfe413320u},
       {0x064a0000u, 0x165fd557u},
       {0x064a0000u, 0x1b51210bu},
       {0x064a0000u, 0x8d0f72e5u},
       {0x064a0000u, 0xed97b52cu},
       {0x064a0000u, 0xf5bfea9au},
       {0x06250000u, 0x772e30c1u},
       {0x06250000u, 0x7f2c437cu},
       {0x06250000u, 0x225b8656u},
       {0x06250000u, 0x5a4d9558u},
       {0x06250000u, 0x9ec56cdbu},
       {0x06250000u, 0x5da0d64du},
       {0x06250000u, 0x5e73b2e5u},
       {0x06250000u, 0x2ec65e1eu},
       {0x06250000u, 0x48472c82u},
       {0x06250000u, 0x7f0abfefu},
       {0x06250000u, 0xbd6bcecbu},
       {0x06250000u, 0xf2fe17c6u},
       {0x06250000u, 0x17bd6f1eu},
       {0x064a0000u, 0x3e32c5cdu},
       {0x06410000u, 0x6bb3ab71u},
       {0x064a0000u, 0x781e1ba0u},
       {0x064a0000u, 0x85dfb451u},
       {0x064a0000u, 0x64b68750u},
       {0x064a0000u, 0xf62d758fu},
       {0x06410000u, 0x9b9460b7u},
       {0x06410000u, 0x5045ceceu},
       {0x06410000u, 0x5b8a2fe4u},
       {0x06410000u, 0xa9fb76bcu},
       {0x06250000u, 0xba182927u},
       {0x06250000u, 0xa308cdd1u},
       {0x06250000u, 0x8d834d93u},
       {0x06250000u, 0xa1cee31cu},
       {0x06250000u, 0x90e0774au},
       {0x06250000u, 0x3dd67ae9u},
       {0x06250000u, 0xae2b0da2u},
       {0x06250000u, 0x6a161c60u},
       {0x06250000u, 0x8455c1edu},
       {0x06250000u, 0x8e111934u},
       {0x06250000u, 0xb104534du},
       {0x064a0000u, 0x63de89ddu},
       {0x064a0000u, 0xcfb573f4u},
       {0x064a0000u, 0x3db72785u},
       {0x064a0000u, 0xd2625666u},
       {0x064a0000u, 0x3d31658bu},
       {0x064a0000u, 0xefc5cb27u},
       {0x06410000u, 0xe0e5318au},
       {0x06410000u, 0xd755724bu},
       {0x06410000u, 0xf9cf43f7u},
       {0x06410000u, 0x39ca161au},
       {0x06410000u, 0xfbfe75fcu},
       {0x06410000u, 0x3deed22au},
       {0x06410000u, 0x60a4da61u},
       {0x06250000u, 0xaf8528c5u},
       {0x064a0000u, 0x2839fc21u},
       {0x064a0000u, 0xa0332b2eu},
       {0x06460000u, 0x7ebc4e75u},
       {0x06410000u, 0xf9dc7a36u},
       {0x064a0000u, 0x9021a1afu},
       {0x064a0000u, 0xdcd5928au},
       {0x064a0000u, 0x51b79871u},
       {0x064a0000u, 0xb58f000cu},
       {0x06410000u, 0x9769a4a8u},
       {0x06410000u, 0x5601203du},
       {0x06410000u, 0xf4432a3bu},
       {0x06410000u, 0xacf39bd3u},
       {0x06460000u, 0xf4124e07u},
       {0x06460000u, 0x2227fd32u},
       {0x06460000u, 0xaee1397bu},
       {0x06460000u, 0x6fec0b44u},
       {0x06000000u, 0x7f14e0a7u},
       {0x06000000u, 0x2a9fa3e2u},
       {0x06000000u, 0x5fddb9e3u},
       {0x06150000u, 0x8f85364eu},
       {0x06150000u, 0x1fbad8bcu},
       {0x06000000u, 0xc125b509u},
       {0x06000000u, 0xe57beba6u},
       {0x06000000u, 0x7d22e5efu},
       {0x06000000u, 0x21f5136cu},
       {0x06150000u, 0xb1c83eadu},
       /* Actual EV6C final EM74 part4 ESP10 rows, all four times. */
       {0x02740000u, 0x3c982f69u},
       {0x02740000u, 0xa003faffu},
       {0x02740000u, 0x57113ff7u},
       {0x02740000u, 0x58138a18u}};
   uint32_t hash = 2166136261u;
   const int shared=w(row.bytes+4)==0xc80000u||w(row.bytes+4)==0xa80000u||w(row.bytes+4)==0xe80000u;
   for (size_t i = 0; i < row.size; i++)
     hash = (hash ^ (shared && i==0x2a2 ? 0x4au : row.bytes[i])) * 16777619u;
   for (unsigned i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
     if (profiles[i][0] == (shared?0x064a0000u:row_actor) && profiles[i][1] == hash)
       return 1;
 }
 if(!selector&&row_actor==((uint32_t)kind<<16)&&ev21_other_part_row(row))return 1;
 if(!selector&&row_actor==((uint32_t)kind<<16)&&final_event_part_row(row))return 1;
 if(!selector&&kind==0x610&&ev22_final_el10_row(row))return 1;
 if(!selector&&kind==0x610&&ev21_el10_part_row(row))return 1;
 /* EV22 dust and EV26's five EL15 part-zero sprite layouts. */
 if(!selector&&row_actor==(uint32_t)kind<<16&&w(row.bytes+4)==0xc00000&&!w(row.bytes+0x134)){
  const uint32_t head=w(row.bytes),tex=w(row.bytes+0xbc),when=w(row.bytes+0xc0);
  const uint32_t mode=w(row.bytes+0x128),type=w(row.bytes+0x130);
  if(kind==0x610&&head==0x1efe8010&&tex==0xa0009&&when==0xc600c5&&
     mode==0xff000000u&&type==0x1a000001)return 1;
  if(kind==0x615&&type==1){
   if(mode==0xff000000u&&((head==0x1e3e8010&&((tex==12&&when==0x10000)||
      (tex==1&&when==0xffff0000u)))||(head==0x1e3f8010&&tex==0x601&&!when)))return 1;
   if(mode==0xff000100u&&((head==0x1e3e8010&&tex==0x1400&&!when)||
      (head==0x1efe8010&&tex==0x201&&when==0xffff0000u)))return 1;
  }
 }
 if(!selector&&kind==0x610&&row_actor==0x6100000&&w(row.bytes+4)==0x800000&&!w(row.bytes+0x134)){
  const uint32_t head=w(row.bytes),tex=w(row.bytes+0xbc),when=w(row.bytes+0xc0);
  if(head==0x1e3e0010&&tex==0x1d0301&&when==0x1e0000&&w(row.bytes+0x128)==0xff000000u&&
     w(row.bytes+0x130)==0x10000001)return 1;
  if(when==0x10000&&w(row.bytes+0x128)==0xff000100u&&w(row.bytes+0x130)==1&&
     ((head==0x1e008010&&tex==0xff1d0004u)||(head==0x1e0e8010&&tex==0xff1d0001u)))return 1;
 }
 /* EV33 cut zero. Bind the opening sprites to the named EL00/EL25 parts. */
 if(!selector&&row_actor==(uint32_t)kind<<16&&w(row.bytes+0x128)==0xff000100u&&
    w(row.bytes+0x130)==1&&!w(row.bytes+0x134)){
  const uint32_t texture=w(row.bytes+0xbc),header=w(row.bytes);
  const uint32_t flags=w(row.bytes+4),time=w(row.bytes+0xc0);
  if(header==0x1efe0010&&flags==0x800000&&time==0x1900000&&
     ((kind==0x600&&(texture==0xa01||texture==0xc01||texture==0x20801))||
      (kind==0x625&&texture==0x20601)))return 1;
  if(kind==0x625){
   if(header==0x1e3e8010&&flags==0x800000&&time==0x10000&&
      (texture&0xff00ffffu)==0xff000001u&&row.bytes[0xbe]>=13&&row.bytes[0xbe]<=16)return 1;
   if(header==0x1efee010&&flags==0xc00000&&!time&&(texture==0xc0e0401||texture==0xc0f0301))return 1;
   if(header==0x1efe0010&&flags==0xc00000&&time==0x17c0000&&(texture==0x60801||texture==0xc0a01))return 1;
  }
 }
 if(kind==0x65a&&!selector&&row_actor==0x065a0000u&&row.bytes[0xbe]<0x80&&
    gh_effect_event_ev14_el5a_row(row))return 1;
 /* EV2C REL5288 passes OM B7 itself to SetEffect(bank1,EST4,mode1).
  * Unlike cut-bank rows these two original records have no actor tag:
  * 303A30 binds part4 on both rows; 302BB4 copies each part's complete basis. */
 if(kind==0x3b7&&selector==actor&&!row_actor&&
    w(row.bytes)==0x1efe8010u&&w(row.bytes+4)==0x00800000u&&
    w(row.bytes+0xc0)==0xffff0000u&&w(row.bytes+0x128)==0xff000100u&&
    w(row.bytes+0x130)==1u&&!w(row.bytes+0x134)&&
    (w(row.bytes+0xbc)==0x09040401u||w(row.bytes+0xbc)==0x08040501u))return 1;
 const unsigned source=row_actor>>16;
 const unsigned part=row.bytes[0xbe];
 if(!selector&&row_actor==(uint32_t)kind<<16&&part<0x80&&event_ev09_attached_record(row.bytes))return 1;
 if(!selector&&kind==0x65a&&row_actor==0x065a0000u&&w(row.bytes)==0x1efe8010u&&
    w(row.bytes+4)==0x800000u&&w(row.bytes+0xbc)==0x201&&w(row.bytes+0xc0)==0xffff0000u&&
    w(row.bytes+0x128)==0xff000100u&&w(row.bytes+0x130)==1&&!w(row.bytes+0x134))return 1;
 /* EV2A uses the scene actor's source kind, even when the resource
  * came from the shared EM06 pack. The floor dust attaches to part 0. */
 if(!selector&&row_actor==kind<<16&&w(row.bytes+0x128)==0xff000000u&&!w(row.bytes+0x134)){
  const uint32_t header=w(row.bytes),flags=w(row.bytes+4);
  const uint32_t texture=w(row.bytes+0xbc),children=w(row.bytes+0x130);
  if(kind==0x65a&&header==0x1efe8010u&&flags==0x800000u&&children==0x1a000001u){
   const uint32_t time=w(row.bytes+0xc0);
   return (time==0x3c0000u&&texture==0x10301u)||
       (time==0xaa006eu&&(texture==0x10301u||texture==0x20301u||texture==0x30300u||texture==0x40300u));
  }
  if(children==0x1a000001u){
   if((kind==0x208||kind==0x366)&&header==0x1efe8010u&&flags==0x800000u&&texture==3)return 1;
   if(kind==0x366&&(header==0x1ef68010u||header==0x1ef60010u)&&flags==0xc00000u&&
      (texture==0x90001u||texture==0x40001u||texture==0x40002u))return 1;
  }
  if(kind==0x634&&header==0x1efe0010u&&flags==0xc00000u&&texture==8&&children==1&&
     w(row.bytes+0xc0)==0x00240023u)return 1;
  if(kind==0x321&&header==0x1efe8010u&&flags==0x800000u&&texture==5&&children==1&&
     w(row.bytes+0xc0)==0x00680067u)return 1;
 }
 /* EV03 repeated contact rows differ in the cut frame, not attachment. */
 if(!selector&&row_actor==kind<<16&&(kind==0x605||kind==0x641||kind==0x646)&&!w(row.bytes+0x134)){
  const uint32_t header=w(row.bytes),flags=w(row.bytes+4),tex=w(row.bytes+0xbc);
  const uint32_t children=w(row.bytes+0x130),mode=w(row.bytes+0x128);
  if(mode==0xff000000u&&children==1&&flags==0xc00000u&&header==0x1efe8010u&&
     ((kind==0x605&&tex==0x150005u)||(kind==0x641&&
       (tex==0x150001u||tex==0x150201u||tex==0x180201u))))return 1;
  if(flags==0x800000u){
   if(mode==0xff000100u&&children==1){
    if(header==0x1efe8010u&&kind==0x605&&(tex==0x90002u||tex==0x100002u||tex==0x40003u))return 1;
    if(header==0x1efee010u&&((kind==0x605&&tex==0x40103u)||(kind==0x646&&tex==0xa0105u)))return 1;
   }
   if(mode==0xff000000u){
    if(header==0x1efe8010u&&kind==0x605&&tex==15&&children==1)return 1;
    if(header==0x1e3e0010u&&children==0x07000001u&&
       ((kind==0x605&&(tex==0x100001u||tex==0x40001u))||(kind==0x641&&tex==1)))return 1;
    if(header==0x1e3e0010u&&kind==0x605&&tex==0x40001u&&children==0x18000001u)return 1;
    if(header==0x1e3e8010u&&kind==0x641&&tex==0xff090001u&&children==0x09000001u)return 1;
   }
  }
 }
 /* EL10's 15-sample trail is reused in EV09/10/11. The cut supplies
  * the one-frame interval. The spring coefficients are checked by 2F5788. */
 if(!selector&&row_actor==0x06100000u&&kind==0x610&&el10_short_trail(row))return 1;
 if(!selector&&row_actor==kind<<16&&w(row.bytes+0x130)==0x1a000001u&&
    row.bytes[0x12e]==132&&w(row.bytes+0x128)==0xff000000u){
  const uint32_t header=w(row.bytes),flags=w(row.bytes+4),delay=w(row.bytes+0x134);
  if((kind==0x641||kind==0x646)&&(part==21||part==24)&&header==0x1efe8010u&&
     flags==0xc00000u&&!delay&&(row.bytes[0xbd]==6||row.bytes[0xbd]==8||row.bytes[0xbd]==10))return 1;
  if((kind==0x60a||kind==0x605)&&!part&&(header==0x1efe8010u||header==0x1eff8010u)&&
     flags==0x800000u&&(!delay||delay==0xa1eu||delay==0x810u))return 1;
 }
 /* EV03 references two OM D6 instances by index. 297C50 also resolves
  * them as EL68. The low byte selects the actor, not a second part. */
 if(!selector&&source==0x3d6&&(kind==0x3d6||kind==0x668)&&!part&&(row_actor&0xffffu)<=1&&
    w(row.bytes)==0x1e3e8010u&&w(row.bytes+4)==0x00800000u&&
    w(row.bytes+0x128)==0xff000100u&&w(row.bytes+0x130)==1u&&!w(row.bytes+0x134)){
  const unsigned code=row_actor&1u;
  const uint32_t tex=w(row.bytes+0xbc),time=w(row.bytes+0xc0);
  return (tex==0x501u&&time==(code?0xc000bu:0xd000cu))||
         (tex==0xff000501u-code&&time==0x10000u);
 }
 /* The original event lookup retries EL05 as EL00 when EL05 is absent. */
 if(!selector&&!(row_actor&0xffffu)&&((source==0x605&&(kind==0x605||kind==0x600))||
     ((source==0x600||source==0x610||source==0x612||source==0x615||source==0x616||source==0x620||source==0x659)&&source==kind))&&authored_event_attached_row(row.bytes,part,source))return 1;
 if(row_actor!=(uint32_t)kind<<16)return 0;
 const uint32_t flags=w(row.bytes+4);
 /* R002 EFF bank 1 entry 2 rows 0, 2 and 3 bind EV07 EL10 part 29.
  * The other authored row uses group 1 and is excluded by SetEffect. */
 if(kind==0x610&&part==29&&flags==0x00800000u&&!w(row.bytes+0x134)){
  const uint32_t header=w(row.bytes),texture=w(row.bytes+0xbc),timing=w(row.bytes+0xc0);
  if(header==0x1e3e0010u&&texture==0x001d0301u&&timing==0xffff0000u&&
     w(row.bytes+0x130)==0x10000001u)return 1;
  if(timing==0x00010000u&&w(row.bytes+0x130)==1u&&
     ((header==0x1e008010u&&texture==0xff1d0004u)||
      (header==0x1e0e0010u&&texture==0xff1d0001u)))return 1;
 }
 if(selector)return 0;
 /* EV02 cut 1 bank 6 entry 2 attaches to EL50 part zero (303A30).
  * Its ordinary attachment uses the selected part's entire basis (302BB4). */
 if(row.bytes[0x133]==0){
  /* EV1B bank 6 EST3/4/6/7/8/9/10 retain their original part basis. */
  if(kind==0x640||kind==0x2a2||kind==0x3bc){
   const uint32_t header=w(row.bytes),texture=w(row.bytes+0xbc),timing=w(row.bytes+0xc0);
   if(flags!=0x00800000u||w(row.bytes+0x130)!=1||w(row.bytes+0x134))return 0;
   if(kind==0x640){
    if(header==0x1e3e0010u)return texture==0xff040001u&&timing==0x00230022u;
    return header==0x1efe8010u&&(texture==0x00070401u||texture==0x000a0401u)&&
       (timing==0x002c0018u||timing==0x00140000u||!timing);
   }
   if(kind==0x2a2)return header==0x1e3e8010u&&texture==0x00030804u&&
       (timing==0x000b000au||timing==0x001b001au||timing==0x00060005u);
   return (header==0x1e3e0010u||header==0x1e3e8010u)&&texture==0xff000001u&&
       timing==0x00290028u;
  }
  if(kind==0x650)
   return flags==0x00800000u&&!part&&
      w(row.bytes)==0x1efe8010u&&w(row.bytes+0xbc)==0xff001203u&&
      w(row.bytes+0x130)==1&&w(row.bytes+0x134)==0;
  /* EV02 cut 6 bank 6 entry 7 uses EL0A root orientation and part 10
   * translation (302B58). The two orientations share the same ESP00. */
  if(kind==0x60a)
   return flags==0x00c00000u&&part==10&&
      w(row.bytes)==0x1e3e8010u&&w(row.bytes+0xbc)==0x000a0004u&&
      w(row.bytes+0x130)==1&&w(row.bytes+0x134)==0;
  if(kind==0x610&&ev05_el10_sprite_row(row.bytes,part))return 1;
  /* EV04 bank6 uses EL10 part29 with 302BB4's full part basis or
   * 302B58's root basis/part position. EL11 uses its own part4. */
  if((kind==0x610&&part==29)||(kind==0x611&&part==4)){
   const uint32_t header=w(row.bytes),texture=w(row.bytes+0xbc),child=w(row.bytes+0x130);
   if(w(row.bytes+0x134))return 0;
   if(kind==0x611)return flags==0x00800000u&&(header==0x1eee0010u||header==0x1eee8010u)&&
      texture==0x00040001u&&child==2;
   if(flags==0x00c00000u)return header==0x1eee0010u&&child==2&&
      (texture==0x031d0201u||texture==0x031d0401u);
   if(flags!=0x00800000u)return 0;
   if(header==0x1e308010u)return child==1&&texture==0xff1d0001u;
   if(header==0x1e3e8010u)return child==1&&
      (texture==0xff1d0001u||texture==0x001d0003u||texture==0x001d0002u);
   return header==0x1eee0010u&&child==2&&
      (texture==0x001d0501u||texture==0x031d0201u||texture==0x021d0501u||texture==0x031d0301u);
  }
  return kind==0x600&&flags==0x00802000u&&part==9;
 }
 /* EV04 bank6 entry5 rows5/6 use EL10 part29 and the native
  * original ESP09 trail child. Resource identity is pinned at Init. */
 if(kind==0x610&&part==29&&row.bytes[0x133]==9){
  const uint32_t timing=w(row.bytes+0xc0);
  return flags==0x00800000u&&w(row.bytes)==0x1e3e8010u&&
     w(row.bytes+0xbc)==0xff1d0001u&&w(row.bytes+0x130)==0x09000001u&&
     !w(row.bytes+0x134)&&(timing==0x000a0009u||timing==0x00070006u||timing==0x00060005u||timing==0x001f001eu||timing==0x00010000u);
 }
 /* EV05 EST05/06 retain the original ESP31 trail on EL10 part29. */
 if(kind==0x610&&part==29&&flags==0x00800000u&&row.bytes[0x133]==0x1f&&
    w(row.bytes)==0x1ebea010u&&w(row.bytes+0xbc)==0xff1d0001u&&
    w(row.bytes+0x130)==0x1f000001u&&!w(row.bytes+0x134)){
  const uint32_t timing=w(row.bytes+0xc0);
  return timing==0x001f001eu||timing==0x004c004bu||timing==0x00010000u;
 }
 /* EV05 EST03 row 6 begins at authored cut 2/frame 242. */
 if(kind==0x610&&part==2&&row.bytes[0x133]==7&&flags==0x00802000u)
  return w(row.bytes)==0x1e3e0010u&&w(row.bytes+0xbc)==0xff020001u&&
     w(row.bytes+0xc0)==0x00f300f2u&&w(row.bytes+0x130)==0x07000001u&&!w(row.bytes+0x134);
 /* EV02 cut12 EL59 trail, bank6 entry13 row1. */
 if(row.bytes[0x133]==0x20)
  return kind==0x659&&flags==0x00800000u&&!part&&
     w(row.bytes)==0x1e0e0010u&&w(row.bytes+0xbc)==0xff000001u&&
     w(row.bytes+0x130)==0x20000001u&&w(row.bytes+0x134)==0;
 /* EV02 cut18 binds EL05's part4 warp and part0 ground sprites. */
 if(kind==0x605&&flags==0x00800000u){
  if(row.bytes[0x133]==7)
   return part==4&&w(row.bytes)==0x1e3e0010u&&w(row.bytes+0xbc)==0x00040001u;
  if(row.bytes[0x133]==0x1a)
   return !part&&w(row.bytes)==0x1efe8010u&&row.bytes[0x28e]==2&&row.bytes[0x12e]==132;
 }
 if(row.bytes[0x133]!=0x1a)return 0;
 if(kind==0x600)return flags==0x00c00000u&&(part==0||part==3);
 return kind==0x60a&&flags==0x00800000u&&part==0;
}
/* The original stage bank supplies EM20's initializer, rise and ranged effects. */
static int devil_effect_row(const gh_game_effects *owner,gh_effect_view row,uint32_t tag)
{
 const uint32_t index=tag>>16;
 const unsigned combo=devil_combo_effect_rows(index),melee=street_melee_rows(index);
 const unsigned expected=index==3?8:index==0x3f?23:index==0x40?4:
    devil_melee_effect_index(index)?2:combo?combo:melee?melee:devil_ranged_effect_rows(index);
 if((tag&0xffffu)!=0x58||!expected||!row.bytes||row.size!=0x2f0||
    row.bytes[0x128]||row.bytes[0x136])return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0x58,index,&est)||!est.bytes||est.size<16)return 0;
 const unsigned count=w(est.bytes+4);
 if(count!=expected||count>(est.size-16)/0x2f0)return 0;
 for(unsigned i=0;i<count;i++)if(row.bytes==est.bytes+16+i*0x2f0)
  return combo?devil_combo_effect_row(index,row.bytes,i):melee?street_melee_row(index,row.bytes,i):
      !devil_melee_effect_index(index)||devil_melee_member_row(index,row.bytes,i);
 return 0;
}

static int devil_effect_actor(const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 return actor&&actor==selector&&actor->bytes&&actor->size>=0x568&&
    actor->original_vtable214==0x4479c8&&(w(actor->bytes+0x2fc)>>16)==0x220&&
    w(actor->bytes+0x564)==0x220;
}

static int devil_effect_binding(uint32_t tag,const gh_title_player_view *actor,
 const gh_title_player_view *selector)
{
 if(tag==0x00400058u)return actor==selector&&devil_projectile_effect_actor(actor);
 return devil_effect_actor(actor,selector);
}

/* An EST pointer has to belong to the CORE group captured by 25F690/25F6C0.
 * Row zero starts at part zero and is the only class-2 row that drops +104. */
static int transform_fade_record(const gh_game_effects *owner,gh_effect_view view,uint32_t tag)
{
 if(!owner||!view.bytes||view.size!=0x2f0||(tag!=0x003d0058u&&tag!=0x003e0058u))return 0;
 const unsigned flash=tag==0x003e0058u,count=flash?1u:14u;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0x58,tag>>16,&est)||!est.bytes||
    est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 const uint8_t *r=view.bytes;
 for(unsigned i=0;i<count;i++)if(r==est.bytes+16+i*0x2f0){
  if(flash)return !r[0x128]&&!r[0x133]&&!r[0x136]&&r[0xbe]==0xfc&&
    w(r)==0x1e3e8010u&&w(r+4)==0x00880000u;
  if(!i)return transform_burst_class2(r);
  return !r[0x128]&&!r[0x136]&&r[0x133]==(i==7?7:0)&&(int8_t)r[0xbe]>=0;
 }
 return 0;
}

static int issued_transform_emitter(const gh_game_effects *owner,const gh_effect_emitter_view *v)
{
 if(!v||!v->initialized||v->creator!=owner||!v->actor||v->actor!=v->selector)return 0;
 const emitter_metadata *m=emitter_creator_record(v);
 if(!m||!burst_actor_live(&m->burst,&m->source,m->actor)||w(v->payload+0x110)||v->payload[0x1ec]!=0xff||
    !transform_fade_record(owner,v->record,w(v->payload+0x18c)))return 0;
 const uint8_t *r=v->record.bytes;
 if(w(v->payload+0xf0)!=(r[0x128]?0x44fc98u:0x44fd58u))return 0;
 if(!v->model)return !v->part&&(r[0x128]==2||r[0xbe]==0xfc);
 const gh_actor_part *part=NULL;
 return v->model==&m->burst.entry->initialize.model.model&&m->part_index==r[0xbe]&&
    !gh_actor_model_part_at(v->model,m->part_index,&part)&&v->part==part&&part->handle==m->part_handle;
}

int gh_effect_transform_root_emitter_is_bound(const gh_game_effects *owner,const gh_effect_emitter_view *v)
{
 return v&&!v->model&&!v->part&&issued_transform_emitter(owner,v);
}

/* 304A48 handles a zero attachment clock before 3043B0 evaluates +104.
 * The first decomposition uses the full part basis. SetParent(NULL)
 * at 2B5D58 takes a second world snapshot after the three local setters.
 * Compute both before committing so a missing matrix cannot consume a tick. */
gh_effect_status gh_effect_transform_detach_00304a48(gh_game_effects *owner,unsigned slot,
 const gh_effect_emitter_view *v,const float *coeff,gh_static_transform_policy policy,uint32_t *pc)
{
 if(!pc)return GH_EFFECT_ARGUMENT;
 *pc=0x304a48;
 if(slot>=256||!issued_transform_emitter(owner,v)||!v->part||!v->part->bytes||
    v->payload!=owner->native->emitters+slot*0x260||v->first_esp_child!=-1||
    v->record.bytes[0x128]!=2||w(v->record.bytes+0x19c)||policy!=GH_STATIC_BINARY32_REFERENCE)
  return GH_EFFECT_UNSUPPORTED;
 uint8_t *p=v->payload;
 if(w(p+4)||w(p+8)||w(p+12)||w(p+16)||p[0x15]||p[0x18a]||p[0x18b]||
    w(p+0x11c)||w(p+0x120)||w(p+0x124))return GH_EFFECT_UNSUPPORTED;
 if(!coeff){*pc=0x147c88;return GH_EFFECT_ARGUMENT;}
 float pose[16],parent[16],scale[3],angles[3],position[3];
 memcpy(parent,v->part->bytes+0x80,sizeof(parent));
 memcpy(scale,p+0x20,12);memcpy(angles,p+0x30,12);memcpy(position,p+0x40,12);
 if(gh_actor_matrix_compose_00147a48(position,angles,scale,0,pose,policy,pc)||
    gh_actor_matrix_product_00147548(parent,pose,pose,policy,pc))return GH_EFFECT_UNSUPPORTED;
 for(unsigned pass=0;pass<2;pass++){
  if(gh_actor_matrix_extract_scale_00148160(pose,scale,policy,pc)||
     gh_actor_matrix_extract_euler_00147c88(pose,coeff,angles,policy,pc))return GH_EFFECT_UNSUPPORTED;
  memcpy(position,pose+12,12);
  for(unsigned i=0;i<3;++i)if(!isfinite(position[i])||!(scale[i]>0)){
   *pc=0x2b6080;return GH_EFFECT_UNSUPPORTED;
  }
  if(!pass&&gh_actor_matrix_compose_00147a48(position,angles,scale,0,pose,policy,pc))
   return GH_EFFECT_UNSUPPORTED;
 }
 /* 147C40 clears the translation before transforming this zero velocity.
  * No cNode children exist yet, so the three setters invalidate only self. */
 memcpy(p+0x50,pose,64);memcpy(p+0xb0,pose,64);
 memcpy(p+0x20,scale,12);memcpy(p+0x30,angles,12);memcpy(p+0x40,position,12);
 p[0x16]=0;ww(p+0x90,w(p+0x90)&~1u);
 emitter_metadata *m=owner->native->slots+slot;
 m->model=NULL;m->part_handle=0;m->part_index=0;
 *pc=0;return GH_EFFECT_OK;
}

int gh_effect_devil_emitter_is_bound(const gh_game_effects *owner,const gh_effect_emitter_view *v)
{
 if(!v||!v->payload||v->payload_size!=0x260||!v->initialized)return 0;
 const uint32_t tag=w(v->payload+0x18c);
 if(tag==0x003d0058u)return v->part&&issued_transform_emitter(owner,v);
 const int shared=tag==0x00030058u||((tag&0xffffu)==0x58&&street_attack_index(tag>>16));
 const emitter_metadata *m=shared&&v->creator==owner?emitter_creator_record(v):NULL;
 const int street=m&&v->actor==v->selector&&
    (burst_actor_live(&m->burst,&m->source,v->actor)||street_aura_marked(&m->burst,&m->source,v->actor,tag))&&
    w(v->actor->bytes+0x564)==m->burst.entry->request.dependency_kind&&
    (m->burst.entry->request.dependency_kind==0x221||
     ((tag==0x00030058u||tag==0x00b00058u)&&m->burst.entry->request.dependency_kind==0x222))&&
    v->model==&m->burst.entry->initialize.model.model;
 if((!street&&(street_melee_rows(tag>>16)||!devil_effect_binding(tag,v->actor,v->selector)))||!v->model||v->model->root.bytes!=v->actor->bytes||
    !devil_effect_row(owner,v->record,tag))return 0;
 const unsigned part=v->record.bytes[0xbe];
 return part<v->model->part_count&&v->part==v->model->parts+part;
}

/* 290770 unlinks the EMS slot before 2FB0E8 runs. The room pool still
 * owns the original object. 2FBED0 only pauses linked children on death.
 * Never grant publication or emission rights to an unlinked owner. */
static int burst_particle_after_unlink(const gh_game_effects *owner,unsigned slot)
{
 const struct gh_effect_native *n=owner->native;
 const esp_metadata *m=n->esps+slot;
 const uint8_t *x=n->esp+(size_t)slot*0x400;
 const unsigned off=(slot>>5)*4;
 const uint32_t mask=UINT32_C(0x80000000)>>(slot&31);
 if(!m->associated||!m->initialized||m->quiesced||!m->serial||!m->emitter_serial||
    m->emitter_slot>=256||m->actor!=m->selector||m->parent_emitter!=-1||m->parent_serial||
    m->previous!=-1||m->next!=-1||!m->target120_known_null||w(x+0x120)||
    w(x+4)||w(x+8)||w(x+12)||w(x+16)||w(x+0x10c)||w(x+0x114)||
    !(w(n->esp+0x100000+off)&mask)||!(w(x+0x11c)&0x8000u)||
    w(x+0x23a)!=0x003d0058u||!transform_fade_record(owner,m->record,0x003d0058u)||
    m->record.bytes[0x133]!=m->type||w(x+0xf0)!=esp_vtable(m->type))return 0;
 /* Type 0 uses the independent fade lane. The distortion may only
  * finish its existing pause -> hidden -> destructor traversal. */
 if(m->type==0){
  if(!(w(x+0x11c)&0x80u))return 0;
 }else if(m->type!=7||!(w(n->esp+0x100080+off)&mask))return 0;
 if(!burst_actor_backed(&m->burst,&m->source,m->actor))return 0;
 const gh_enemy_entry *e=m->burst.entry;
 const uint8_t *p=m->actor->bytes;
 return !e->published&&e->transform_owner&&(&e->transform_owner->entry==e)&&
    e->request.object_kind==0x220&&e->request.dependency_kind==0x220&&
    e->initialize.model.model.root.bytes==p&&w(p+0x2f4)==0x00040202u&&
    !h(p+0x54a)&&(w(p+0x16d4)&0x101000u)==0x100000u&&
    (w(p+0x250)&0x80008000u)==0x80000000u;
}

int gh_effect_devil_esp_is_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(!v||!v->payload||v->payload_size!=0x400)return 0;
 const uint32_t tag=w(v->payload+0x23a);
 const int street=(tag==0x00030058u||((tag&0xffffu)==0x58&&street_attack_index(tag>>16)))&&
    v->actor&&v->actor->bytes&&
    v->actor->size>=0x568&&(w(v->actor->bytes+0x564)==0x221||
      ((tag==0x00030058u||tag==0x00b00058u)&&w(v->actor->bytes+0x564)==0x222));
 const int retained=tag==0x00030058u&&v->retired_actor.valid&&!v->actor&&!v->selector&&
    (v->type==0||v->type==0x1f);
 if(street||retained||tag==0x003d0058u||tag==0x003e0058u){
  if(!owner||!owner->native||owner->native->owner!=owner||v->creator_identity!=owner->native->identity||
     !((street||retained)?devil_effect_row(owner,v->record,tag):transform_fade_record(owner,v->record,tag))||
     v->type!=v->record.bytes[0x133])return 0;
  const uintptr_t base=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
  if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
  const unsigned slot=(unsigned)((at-base)/0x400u);
  const esp_metadata *m=owner->native->esps+slot;
  return m->associated && !m->quiesced && m->serial == v->serial && m->record.bytes == v->record.bytes &&
         m->actor == v->actor && m->selector == v->selector && m->actor == m->selector &&
         (w(owner->native->esp + 0x100000 + 4 * (slot >> 5)) & (0x80000000u >> (slot & 31))) &&
         (retained
              ? (m->retired_actor.valid && !m->burst.handle && m->initialized && m->type == v->type &&
                 m->emitter_serial &&
                 ((m->parent_emitter == -1 && !m->parent_serial && m->previous == -1 && m->next == -1) ||
                  (m->parent_emitter >= 0 && m->parent_emitter < 256 &&
                   m->parent_emitter == (int32_t)m->emitter_slot && m->parent_serial == m->emitter_serial &&
                   owner->native->slots[m->parent_emitter].cleanup_stage == 4 &&
                   owner->native->slots[m->parent_emitter].serial == m->parent_serial)))
          : street ? ((burst_actor_live(&m->burst, &m->source, v->actor) ||
                       street_aura_marked(&m->burst, &m->source, v->actor, tag)) &&
                      w(v->actor->bytes + 0x564) == m->burst.entry->request.dependency_kind &&
                      (m->burst.entry->request.dependency_kind == 0x221 ||
                       ((tag == 0x00030058u||tag==0x00b00058u) && m->burst.entry->request.dependency_kind == 0x222)))
                   : (m->retired_actor.valid && !m->actor && v->retired_actor.valid && !m->burst.handle) ||
                         burst_actor_live(&m->burst, &m->source, v->actor) ||
                         burst_particle_after_unlink(owner, slot));
 }
 return !street_melee_rows(tag>>16)&&devil_effect_binding(tag,v->actor,v->selector)&&
    devil_effect_row(owner,v->record,tag)&&v->record.bytes[0x133]==v->type;
}

/* The radial emitter has already released its +104. 2FCD60 finds the
 * original part through the child's actor (+114) and EST (+BE) instead. */
/* Original 3047A4 also transfers attached sprites from the room EST.
 * Resolve the live record within that bank and retain the event actor check. */
static int ev40_room_sprite(const gh_game_effects *owner, const gh_effect_esp_view *v)
{
  gh_effect_view est;
  if (v->type || w(v->payload + 0x23a) != 0x10001u || w(v->payload + 0x104) != 2 || w(v->payload + 0x10c) ||
      !ev40_ev5c_original_part(v->record, v->actor, v->selector) || lookup_est(owner, 1, 1, &est) ||
      !est.bytes || est.size != 16 + 17 * 0x2f0 || w(est.bytes + 4) != 17)
    return 0;
  for (unsigned i = 0; i < 17; ++i)
    if (v->record.bytes == est.bytes + 16 + i * 0x2f0)
      return 1;
  return 0;
}
static int ev40_ev5c_issued_child_bound(const gh_game_effects *, const gh_effect_esp_view *);
const gh_actor_part *gh_effect_transform_burst_part(const gh_game_effects *owner,unsigned slot,uint32_t serial)
{
 gh_effect_esp_view v;
 gh_effect_emitter_view parent;
 /* Original3047A4 also applies2FCD60 to event-attached immediate
  * ESPs. Resolve the same live emitter's native part instead of
  * restricting the operation to the older transform58:3D producer. */
 if (!gh_effect_create_esp_at(owner, slot, &v) && v.initialized && v.serial == serial &&
     v.parent_emitter >= 0 && v.emitter_slot == (unsigned)v.parent_emitter &&
     v.parent_serial == v.emitter_serial && v.record.bytes && v.record.size == 0x2f0 &&
     v.record.bytes[0xbf] && v.record.bytes[0xbe] != 255 &&
     ((!v.type && (w(v.payload + 0x23a) & 65535u) == 6u &&
       event_owns_row(owner, w(v.payload + 0x23a), v.record)) ||
      (v.type == 0x14 && gh_effect_ev40_ev5c_issued_child_is_bound(owner, &v)) || ev40_room_sprite(owner, &v)) &&
     gh_effect_event_part_is_bound(v.record, v.actor, v.selector) &&
     !gh_effect_create_emitter_at(owner, v.emitter_slot, &parent) && parent.serial == v.parent_serial &&
     parent.record.bytes == v.record.bytes && parent.actor == v.actor && parent.selector == v.selector &&
     parent.model && parent.part && parent.actor && parent.model->root.bytes == parent.actor->bytes) {
   const gh_actor_part *part = NULL;
   if (!gh_actor_model_part_at(parent.model, v.record.bytes[0xbe], &part) && part == parent.part &&
       part->bytes)
     return part;
 }

 if(gh_effect_create_esp_at(owner,slot,&v)||!v.initialized||v.serial!=serial||v.type||
    v.parent_emitter<0||v.emitter_slot!=(unsigned)v.parent_emitter||v.parent_serial!=v.emitter_serial||
    w(v.payload+0x23a)!=0x003d0058u||!gh_effect_devil_esp_is_bound(owner,&v)||
    !transform_burst_class2(v.record.bytes)||v.record.bytes[0xbf]!=0xff||v.record.bytes[0xbe]||
    gh_effect_create_emitter_at(owner,v.emitter_slot,&parent)||parent.serial!=v.parent_serial||
    parent.actor!=v.actor||parent.record.bytes!=v.record.bytes||
    !gh_effect_transform_root_emitter_is_bound(owner,&parent))return NULL;
 const gh_enemy_entry *entry=owner->native->esps[slot].burst.entry;
 const gh_actor_part *part=NULL;
 if(gh_actor_model_part_at(&entry->initialize.model.model,v.record.bytes[0xbe],&part)||
    !part||!part->bytes)return NULL;
 return part;
}

/* Original2FCF08 compares the signed selector before indexing278.
 * -2 uses the actual associated object's80 matrix, not part254 and not
 * a detached/world node. Keep the same real emitter parent and serial. */
const uint8_t *gh_effect_transform_burst_matrix(const gh_game_effects *owner, unsigned slot,
                                                uint32_t serial)
{
  const gh_actor_part *part = gh_effect_transform_burst_part(owner, slot, serial);
  if (part && part->bytes)
    return part->bytes + 0x80;
  gh_effect_esp_view v;
  gh_effect_emitter_view p;
  if (!owner || !owner->native || owner->native->owner != owner ||
      gh_effect_create_esp_at(owner, slot, &v) || !v.initialized || v.serial != serial || v.type ||
      v.creator_identity != owner->native->identity || v.parent_emitter < 0 ||
      v.emitter_slot != (unsigned)v.parent_emitter || v.parent_serial != v.emitter_serial ||
      !v.record.bytes || v.record.size != 0x2f0 || v.record.bytes[0xbe] != 0xfe ||
      v.record.bytes[0xbf] != 0xff || w(v.payload + 0x23a) != 0x10001u || w(v.payload + 0x104) != 2 ||
      w(v.payload + 0x10c) != UINT32_MAX || !room_400_506_radial_member(owner, v.record) ||
      !gh_esp14_nested_sprite_is_bound(v.record, v.actor, v.selector) ||
      gh_effect_create_emitter_at(owner, v.emitter_slot, &p) || p.serial != v.parent_serial ||
      !p.initialized || p.creator != owner || p.creator_identity != owner->native->identity || p.model ||
      p.part || p.record.bytes != v.record.bytes || p.actor != v.actor || p.selector != v.selector ||
      w(p.payload + 0x18c) != 0x10001u || w(p.payload + 0x110) != UINT32_MAX || w(p.payload + 0x118) != 2)
    return NULL;
  const emitter_metadata *m = owner->native->slots + v.emitter_slot;
  const gh_actor_model *model = m->provider_model;
  if (!model || model->native_identity != model || !model->ready || !model->parts_ready ||
      model->root.bytes != v.actor->bytes || model->root.size != v.actor->size || !v.actor->bytes ||
      v.actor->size < 0xc0)
    return NULL;
  return v.actor->bytes + 0x80;
}

/* Consume the precise stopped radial receipt after delObj has retired its
 * EventActor. The remaining3041B8 clock/radius/pending-free work reads
 * only this canonical emitter; no former actor/part may be reacquired. */
int gh_effect_event_retired_radial_emitter_is_bound(const gh_game_effects *e,
                                                    const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x260 ||
      v->creator != e || v->creator_identity != e->native->identity || !v->initialized || v->actor ||
      v->selector || v->model || v->part || v->first_esp_child != -1 || !v->record.bytes ||
      v->record.size != 0x2f0)
    return 0;
  const uintptr_t base = (uintptr_t)e->native->emitters, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x260u);
  const emitter_metadata *m = e->native->slots + slot;
  const uint8_t *p = v->payload;
  return m->retired_event40_radial && m->associated && m->initialized && !m->quiesced &&
         m->serial == v->serial && m->record == v->record.bytes && m->record[0x128] == 2 && !m->actor &&
         !m->selector && !m->model && !m->part_index && !m->part_handle && m->first_esp_child == -1 &&
         w(p + 0xf0) == 0x44fc98u && (w(p + 0x114) & 0x40000000u) && w(p + 0x18c) == 0x10001u &&
         !w(p + 0x110) && w(p + 0x118) == 2 && !w(p + 4) && !w(p + 8) && !w(p + 0x10) &&
         (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}

int gh_effect_r500_drinking_emitter_is_bound(const gh_game_effects *owner,const gh_effect_emitter_view *v)
{
 if(!owner||!owner->native||owner->native->owner!=owner||!v||!v->payload||v->payload_size!=0x260||
    !v->initialized||w(v->payload+0x18c)!=0x00020001u||w(v->payload+0x110))return 0;
 const uintptr_t offset=(uintptr_t)v->payload-(uintptr_t)owner->native->emitters;
 if((uintptr_t)v->payload<(uintptr_t)owner->native->emitters||offset>=256u*0x260u||offset%0x260u)return 0;
 const unsigned slot=(unsigned)(offset/0x260u);const emitter_metadata *m=owner->native->slots+slot;unsigned row;
 if (!m->associated || !m->initialized || m->quiesced || m->serial != v->serial ||
     m->record != v->record.bytes || m->actor != v->actor || m->selector != v->selector ||
     m->model != v->model || !r500_drinking_effect_row(owner, v->record, &row))
   return 0;
 const int event = m->particle_event == 0x5d && r500_event_drink(owner, v->record, v->actor, v->selector);
 if (!event &&
     (!r500_drinking_effect_owner_live(&m->drinking) || v->actor != &m->drinking.entry->object.view))
   return 0;
 const gh_actor_model *model = event ? m->model : m->drinking.model;
 const gh_actor_part *part = NULL;
 const unsigned index = v->record.bytes[0xbe];
 return model && model->root.bytes == v->actor->bytes && v->model == model && v->selector == v->actor &&
        !gh_actor_model_part_at(model, index, &part) && part == v->part && part->handle == m->part_handle &&
        m->part_index == index &&
        (w(owner->native->emitters + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}
static int retired_world_sprite_bound(const gh_game_effects *owner, const gh_effect_esp_view *v,
                                      uint32_t tag)
{
  if (!owner || !owner->native || owner->native->owner != owner || !v || !v->payload ||
      v->payload_size != 0x400 || v->creator_identity != owner->native->identity)
    return 0;
  const uintptr_t base = (uintptr_t)owner->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = owner->native->esps + slot;
  const uint8_t *p = v->payload;
  if (!(tag == 0x005c0058u ? m->short_strike_retired : m->drinking_retired) || !m->associated ||
      m->quiesced || !m->initialized || m->serial != v->serial || m->type != 0x1a || v->type != 0x1a ||
      !m->retired_actor.valid || !v->retired_actor.valid || m->actor || m->selector || v->actor ||
      v->selector || m->heat_model || m->light_part || v->light_part || m->source.owner ||
      m->source.bytes || m->record.bytes != v->record.bytes || m->record.size != 0x2f0 ||
      v->record.size != 0x2f0 || m->parent_emitter != -1 || m->parent_serial || m->previous != -1 ||
      m->next != -1 || v->parent_emitter != -1 || v->parent_serial || v->previous != -1 || v->next != -1 ||
      !m->target120_known_null || !v->target120_known_null || !m->emitter_serial ||
      m->emitter_slot >= 256 || m->emitter_serial != v->emitter_serial ||
      m->emitter_slot != v->emitter_slot || w(p + 0xf0) != 0x44f270u || w(p + 0x23a) != tag ||
      w(p + 0x10c) || w(p + 4) || w(p + 8) || w(p + 12) || w(p + 16) || w(p + 0x114) || w(p + 0x120) ||
      !(w(owner->native->esp + 0x100000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31))))
    return 0;
  return 1;
}

int gh_effect_r500_drinking_esp_is_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(!owner||!owner->native||owner->native->owner!=owner||!v||!v->payload||v->payload_size!=0x400||
    v->type!=0x1a||w(v->payload+0x23a)!=0x00020001u||w(v->payload+0x10c))return 0;
 const uintptr_t offset=(uintptr_t)v->payload-(uintptr_t)owner->native->esp;
 if((uintptr_t)v->payload<(uintptr_t)owner->native->esp||offset>=1024u*0x400u||offset%0x400u)return 0;
 const unsigned slot=(unsigned)(offset/0x400u);const esp_metadata *m=owner->native->esps+slot;unsigned row;
 if(m->drinking_retired)
   return !m->drinking.entry&&!m->drinking.model&&!m->drinking.pools&&
     retired_world_sprite_bound(owner,v,0x00020001u)&&r500_drinking_effect_row(owner,v->record,&row);
 return m->associated&&!m->quiesced&&m->serial==v->serial&&m->record.bytes==v->record.bytes&&
   m->actor==v->actor&&m->selector==v->selector&&m->type==v->type&&
   ((m->particle_event==0x5d&&r500_event_drink(owner,v->record,v->actor,v->selector))||
    (r500_drinking_effect_owner_live(&m->drinking)&&r500_drinking_effect_row(owner,v->record,&row)&&
     v->actor==&m->drinking.entry->object.view&&v->selector==v->actor))&&
   (w(owner->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31)));
}

static int emad_actor_record(gh_effect_view row,const gh_title_player_view *actor,
 const gh_title_player_view *selector){
 return actor&&actor==selector&&actor->bytes&&actor->size>=0x568&&
    actor->original_vtable214==0x44a528&&(w(actor->bytes+0x2fc)>>16)==0x2ad&&
    w(actor->bytes+0x564)==0x2ad&&row.bytes&&row.size==0x2f0&&
    w(row.bytes+4)==0x00800000u&&!row.bytes[0xbe]&&!row.bytes[0x128]&&
    !row.bytes[0x133]&&!row.bytes[0x136];
}
static int emad_effect_binding(const gh_game_effects *owner,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0xd7,1,&est)||!est.bytes||est.size<16+3*0x2f0||
    w(est.bytes+4)!=3)return 0;
 for(unsigned i=0;i<3;i++)
    if(row.bytes==est.bytes+16+i*0x2f0)return emad_actor_record(row,actor,selector);
 return 0;
}

/* Only an already-published native slot may use its captured source after
 * logical bank removal. New creation still uses the current EST lookup. */
static int retained_emad_emitter(const gh_game_effects *owner,const gh_effect_emitter_view *v){
 if(!owner||!owner->native||owner->native->owner!=owner||!v||!v->payload)return 0;
 uintptr_t base=(uintptr_t)owner->native->emitters,p=(uintptr_t)v->payload;
 if(p<base||p-base>=256*0x260u||(p-base)%0x260u)return 0;
 const emitter_metadata *m=owner->native->slots+(p-base)/0x260u;
 return m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&
  m->record==v->record.bytes&&v->record.size==0x2f0&&m->actor==v->actor&&m->selector==v->selector&&
  m->model==v->model&&m->source.owner&&
  !gh_game_objects_validate_source(m->source.owner,&m->source,v->record.bytes,v->record.size)&&
  emad_actor_record(v->record,v->actor,v->selector);
}
static int retained_emad_esp(const gh_game_effects *owner,const gh_effect_esp_view *v){
 if(!owner||!owner->native||owner->native->owner!=owner||!v||!v->payload)return 0;
 uintptr_t base=(uintptr_t)owner->native->esp,p=(uintptr_t)v->payload;
 if(p<base||p-base>=1024*0x400u||(p-base)%0x400u)return 0;
 const esp_metadata *m=owner->native->esps+(p-base)/0x400u;
 return m->associated&&m->initialized&&!m->quiesced&&m->serial==v->serial&&m->type==v->type&&
  m->record.bytes==v->record.bytes&&m->record.size==v->record.size&&m->actor==v->actor&&m->selector==v->selector&&
  m->emitter_slot==v->emitter_slot&&m->emitter_serial==v->emitter_serial&&w(v->payload+0x23a)==0x000100d7u&&
  m->source.owner&&!gh_game_objects_validate_source(m->source.owner,&m->source,v->record.bytes,v->record.size)&&
  emad_actor_record(v->record,v->actor,v->selector);
}
int gh_effect_emad_emitter_is_bound(const gh_game_effects *owner,const gh_effect_emitter_view *v)
{
 return v&&v->initialized&&v->payload&&v->payload_size==0x260&&
    w(v->payload+0x18c)==0x000100d7u&&w(v->payload+0x110)==UINT32_MAX&&
    (emad_effect_binding(owner,v->record,v->actor,v->selector)||retained_emad_emitter(owner,v))&&
    v->model&&v->actor&&v->model->root.bytes==v->actor->bytes&&v->model->part_count&&
    v->part==v->model->parts;
}
int gh_effect_emad_esp_is_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 return v&&v->type==0&&(emad_effect_binding(owner,v->record,v->actor,v->selector)||retained_emad_esp(owner,v));
}

/* Original205368 creates the same A8:1 on dependencies250 and251. */
static int em03_spawn_row(const gh_game_effects *owner,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(!actor||actor!=selector||!actor->bytes||actor->size<0x1652||
    actor->original_vtable214!=0x4479c8||(w(actor->bytes+0x2fc)>>16)!=0x203||
    !((w(actor->bytes+0x564)==0x250&&w(actor->bytes+0x1644)==0x80000&&!actor->bytes[0x1650])||
      (w(actor->bytes+0x564)==0x251&&!w(actor->bytes+0x1644)&&actor->bytes[0x1650]==11))||
    actor->bytes[0x1651]||!row.bytes||row.size!=0x2f0||
    w(row.bytes+4)!=0x00800000u||row.bytes[0xbe]!=29||
    row.bytes[0x133]||row.bytes[0x136])return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0xa8,1,&est)||!est.bytes||
    est.size<16+3*0x2f0||w(est.bytes+4)!=3)return 0;
 for(unsigned i=0;i<3;i++)
  if(row.bytes==est.bytes+16+i*0x2f0)return 1;
 return 0;
}

static int em03_charge_row(const gh_game_effects *owner,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector,unsigned index)
{
 if(actor!=selector||(!r104_charge_actor(actor)&&!r102_charge_actor(actor))||!row.bytes||row.size!=0x2f0)return 0;
 if(index==0x1b&&!r102_charge_actor(actor))return 0;
 gh_effect_view est;
 return !gh_effect_est_at_00306030(owner,0x58,index,&est)&&est.bytes&&
    est.size>=16+0x2f0&&w(est.bytes+4)==1&&row.bytes==est.bytes+16&&
    w(row.bytes)==0x1e3e8010&&w(row.bytes+4)==0x00c00000&&!row.bytes[0xbe]&&
    row.bytes[0x133]==0x1a&&!row.bytes[0x128]&&!row.bytes[0x136];
}

static int em03_sequence_effect_bound(const gh_game_effects *owner,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector,uint32_t tag)
{
 const unsigned member=tag>>16,count=em03_sequence_effect_count(member);
 if((tag&0xffffu)!=0xa8||!count||actor!=selector||!r104_charge_actor(actor)||
    !row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0xa8,member,&est)||!est.bytes||
    est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 for(unsigned i=0;i<count;++i){
  if(row.bytes==est.bytes+16+i*0x2f0)return em03_sequence_effect_row(member,row.bytes,i);
 }
 return 0;
}

static int em03_projectile_row_bound(const gh_game_effects *owner,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(actor!=selector||!em03_projectile_effect_actor(actor)||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0xa8,0xf,&est)||!est.bytes||
    est.size<16+3*0x2f0||w(est.bytes+4)!=3)return 0;
 for(unsigned i=0;i<3;++i){
  if(row.bytes==est.bytes+16+i*0x2f0)return em03_projectile_est_row(0xf,row.bytes,i);
 }
 return 0;
}

static int em03_melee_row(const gh_game_effects *owner,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector,unsigned member)
{
 const unsigned count=em03_melee_est_lines(member);
 if(actor!=selector||!r104_charge_actor(actor)||!row.bytes||row.size!=0x2f0||!count)return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0xa8,member,&est)||!est.bytes||
    est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 for(unsigned i=0;i<count;++i)if(row.bytes==est.bytes+16+i*0x2f0)return em03_melee_est_row(member,row.bytes,i);
 return 0;
}

/* em03.dat SEQ 2DBBC0 frame 1 selects four original type-0 EST lines. */
static int em03_selector21_row(const gh_game_effects *owner,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(actor!=selector||!r104_charge_actor(actor)||!row.bytes||row.size!=0x2f0)return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(owner,0xa8,0x13,&est)||!est.bytes||
    est.size<16+4*0x2f0||w(est.bytes+4)!=4)return 0;
 for(unsigned i=0;i<4;i++)if(row.bytes==est.bytes+16+i*0x2f0)return em03_selector21_est_row(row.bytes,i);
 return 0;
}

static int r302_attack_captured(const burst_owner *owner,const gh_object_source_witness *source,const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!owner||!owner->pools||!owner->entry||!owner->handle||!source->owner)return 0;
 void *object=NULL;if(gh_room_object_lookup(owner->pools,owner->handle,GH_ROOM_OBJECT_ENEMY,owner->entry,&object)||object!=&owner->entry->object)return 0;
 const gh_enemy_entry *entry=owner->entry;const gh_object_source_witness *live=&entry->resource.source;
 return model==&entry->initialize.model.model&&entry->handle==owner->handle&&registered_enemy_resource_owner(model,actor)&&
    model->work&&gh_enemy252_is_r302_entry(&entry->request,model->work->room)&&model->part_count==39&&entry->initialize.model.occurrence==0&&
    live->owner==source->owner&&live->owner_identity==source->owner_identity&&live->generation==source->generation&&
    live->bytes==source->bytes&&live->size==source->size&&live->kind==source->kind&&
    !gh_game_objects_validate_source(source->owner,source,entry->resource.bytes,entry->resource.file_extent);
}
static int r302_attack_emitter_bound(const gh_effect_emitter_view *v)
{
 const emitter_metadata *m=emitter_creator_record(v);const gh_actor_part *part=NULL;
 return m&&m->r302_attack&&v->initialized&&v->actor==v->selector&&v->model==m->provider_model&&
    r302_attack_captured(&m->r203_owner,&m->source,m->provider_model,v->actor)&&r302_attack_row(v->creator,m->r302_attack,v->record)&&
    w(v->payload+0x18c)==((uint32_t)m->r302_attack<<16|0xaau)&&!w(v->payload+0x110)&&v->payload[0x1ec]==0xff&&
    m->part_index==v->record.bytes[0xbe]&&!gh_actor_model_part_at(v->model,m->part_index,&part)&&part==v->part&&part->handle==m->part_handle;
}
static int r302_attack_esp_bound(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||!v->record.bytes||v->record.size!=0x2f0)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata *m=e->native->esps+slot;
 return m->associated&&!m->quiesced&&m->r302_attack&&m->serial==v->serial&&m->actor==v->actor&&m->selector==v->selector&&
    v->actor==v->selector&&m->record.bytes==v->record.bytes&&m->type==v->type&&
    (!m->initialized||(w(v->payload+0x23a)==((uint32_t)m->r302_attack<<16|0xaau)&&!w(v->payload+0x10c)))&&
    v->creator_identity==e->native->identity&&
    (w(e->native->esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31)))&&
    r302_attack_captured(&m->r203_owner,&m->source,m->heat_model,v->actor)&&
    r302_attack_row(e,m->r302_attack,v->record)&&v->type==v->record.bytes[0x133];
}

static int r703_attack_captured(const burst_owner *owner, const gh_object_source_witness *source,
                                const gh_actor_model *model, const gh_title_player_view *actor)
{
  if (!owner || !owner->pools || !owner->entry || !owner->handle || !source->owner)
    return 0;
  void *object = NULL;
  if (gh_room_object_lookup(owner->pools, owner->handle, GH_ROOM_OBJECT_ENEMY, owner->entry, &object) ||
      object != &owner->entry->object)
    return 0;
  const gh_enemy_entry *entry = owner->entry;
  const gh_object_source_witness *live = &entry->resource.source;
  return model == &entry->initialize.model.model && entry->handle == owner->handle &&
         registered_enemy_resource_owner(model, actor) && model->work && model->work->room == 0x703 &&
         entry->request.object_kind == 0x21f && (gh_enemy_stage7_is_cem00_entry(&entry->request, 0x703) || gh_enemy_entry_model_is_em1f_clone(model)) &&
         model->part_count == 29 && entry->initialize.model.occurrence == 0 &&
         live->owner == source->owner && live->owner_identity == source->owner_identity &&
         live->generation == source->generation && live->bytes == source->bytes &&
         live->size == source->size && live->kind == source->kind &&
         !gh_game_objects_validate_source(source->owner, source, entry->resource.bytes,
                                          entry->resource.file_extent);
}
static int r703_attack_emitter_bound(const gh_effect_emitter_view *v)
{
  const emitter_metadata *m = emitter_creator_record(v);
  const gh_actor_part *part = NULL;
  return m && m->r703_attack && v->initialized && v->actor == v->selector &&
         v->model == m->provider_model &&
         r703_attack_captured(&m->r203_owner, &m->source, m->provider_model, v->actor) &&
         r703_attack_row(v->creator, m->r703_attack, v->record) &&
         w(v->payload + 0x18c) == ((uint32_t)m->r703_attack << 16 | 0x77u) && !w(v->payload + 0x110) &&
         v->payload[0x1ec] == 0xff && m->part_index == v->record.bytes[0xbe] &&
         !gh_actor_model_part_at(v->model, m->part_index, &part) && part == v->part &&
         part->handle == m->part_handle;
}
static int r703_attack_esp_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      !v->record.bytes || v->record.size != 0x2f0)
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  return m->associated && !m->quiesced && m->r703_attack && m->serial == v->serial &&
         m->actor == v->actor && m->selector == v->selector && v->actor == v->selector &&
         m->record.bytes == v->record.bytes && m->type == v->type &&
         (!m->initialized ||
          (w(v->payload + 0x23a) == ((uint32_t)m->r703_attack << 16 | 0x77u) && !w(v->payload + 0x10c))) &&
         v->creator_identity == e->native->identity &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31))) &&
         r703_attack_captured(&m->r203_owner, &m->source, m->heat_model, v->actor) &&
         r703_attack_row(e, m->r703_attack, v->record) && v->type == v->record.bytes[0x133];
}

static int r202_run_captured(const burst_owner *owner,const gh_object_source_witness *source,const gh_actor_model *model,const gh_title_player_view *actor)
{
 if(!owner||!owner->pools||!owner->entry||!owner->handle||!source->owner)return 0;
 void *object=NULL;if(gh_room_object_lookup(owner->pools,owner->handle,GH_ROOM_OBJECT_ENEMY,owner->entry,&object)||object!=&owner->entry->object)return 0;
 const gh_enemy_entry *entry=owner->entry;const gh_object_source_witness *live=&entry->resource.source;
 return model==&entry->initialize.model.model&&entry->handle==owner->handle&&r202_run_effect_owner(model,actor)&&
    live->owner==source->owner&&live->owner_identity==source->owner_identity&&live->generation==source->generation&&
    live->bytes==source->bytes&&live->size==source->size&&live->kind==source->kind&&
    !gh_game_objects_validate_source(source->owner,source,entry->resource.bytes,entry->resource.file_extent);
}
static int r202_run_row(const gh_game_effects *e,gh_effect_view row,unsigned member)
{
 const unsigned count=member==0x16?9:member==0x13?4:em03_sequence_effect_count(member)?em03_sequence_effect_count(member):em03_melee_est_lines(member);
 if(!count||!(member==0x14||member==0x16||member==0x13||member==0xb||member==2||member==8||member==6||member==9||member==0xa||member==0x1a||member==0x1c))return 0;
 gh_effect_view est;if(!row.bytes||row.size!=0x2f0||gh_effect_est_at_00306030(e,0xa8,member,&est)||est.size<16+count*0x2f0||w(est.bytes+4)!=count)return 0;
 for(unsigned i=0;i<count;++i)if(row.bytes==est.bytes+16+i*0x2f0)return member==0x16?em03_selector22_est_row(row.bytes,i):member==0x13?em03_selector21_est_row(row.bytes,i):em03_sequence_effect_count(member)?em03_sequence_effect_row(member,row.bytes,i):em03_melee_est_row(member,row.bytes,i);
 return 0;
}
static int r202_run_emitter_bound(const gh_effect_emitter_view *v)
{
 const emitter_metadata *m=emitter_creator_record(v);const gh_actor_part *part=NULL;
 return m&&m->r202_run&&v->initialized&&v->actor==v->selector&&v->model==m->provider_model&&
    r202_run_captured(&m->r203_owner,&m->source,m->provider_model,v->actor)&&r202_run_row(v->creator,v->record,m->r202_run)&&
    w(v->payload+0x18c)==((uint32_t)m->r202_run<<16|0xa8u)&&!w(v->payload+0x110)&&v->payload[0x1ec]==0xff&&
    m->part_index==v->record.bytes[0xbe]&&!gh_actor_model_part_at(v->model,m->part_index,&part)&&part==v->part&&part->handle==m->part_handle;
}
static int r202_run_esp_bound(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||!v->record.bytes||v->record.size!=0x2f0)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata *m=e->native->esps+slot;
 return m->associated&&!m->quiesced&&m->r202_run&&m->serial==v->serial&&m->actor==v->actor&&m->selector==v->selector&&
    v->actor==v->selector&&m->record.bytes==v->record.bytes&&m->type==v->type&&
    (!m->initialized||(w(v->payload+0x23a)==((uint32_t)m->r202_run<<16|0xa8u)&&!w(v->payload+0x10c)))&&
    v->creator_identity==e->native->identity&&
    (w(e->native->esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31)))&&
    /* Only this live emitter family owns the room-local A8 bank. Other
     * sprites can still run while its source is being retired. */
    r202_run_captured(&m->r203_owner,&m->source,m->heat_model,v->actor)&&
    r202_run_row(e,v->record,m->r202_run)&&v->type==v->record.bytes[0x133];
}

int gh_effect_em03_emitter_is_bound(const gh_game_effects *owner,const gh_effect_emitter_view *v)
{
 if(em60_attack_emitter_bound(owner,v))return 1;
 if(gh_enemy3031_em30_emitter_bound(owner,v))return 1;
 if(v&&v->creator&&v->creator->native&&v->payload){
  const uintptr_t base=(uintptr_t)v->creator->native->emitters,at=(uintptr_t)v->payload;
  if(at>=base&&at-base<256u*0x260u&&(at-base)%0x260u==0){const emitter_metadata*m=v->creator->native->slots+(at-base)/0x260u;
   if(m->r202_charge){if(owner!=v->creator)return 0;const emitter_metadata*same=emitter_creator_record(v);const burst_owner capture={m->counter_pools,m->counter_entry,m->counter_handle};
    return same==m&&v->initialized&&v->actor==v->selector&&counter_emitter_actor_live(m)&&
     r202_charge_capture_live(&capture,&m->partner_resource,m->provider_model,v->actor)&&
     (w(v->payload+0x18c)==0x1a0058||w(v->payload+0x18c)==0x1c0058)&&
     registered_em0a_charge_row(v->creator,v->record,w(v->payload+0x18c)>>16)&&v->part==v->model->parts;
   }
  }
 }
 const emitter_metadata *projectile = sprite_projectile_emitter(owner, v);
 if (projectile) {
   /* BD:2's fourth row uses an unattached model, unlike its three part 0
    * sprites. Only the registered object root path owns this row. */
   return v->record.bytes && v->record.bytes[0xbe] != 255 &&
          sprite_projectile_emitter_bound(owner, v, projectile);
 }
 if(r302_attack_emitter_bound(v)||r202_run_emitter_bound(v))return 1;
 if(!v||!v->initialized||!v->payload||v->payload_size!=0x260)return 0;
 const uint32_t tag=w(v->payload+0x18c),mode=w(v->payload+0x110);
 /* Authenticated effects retain their owner across subsequent AI phases. */
 if(tag==0x00230058u&&!mode&&r102_charge_actor(v->actor)&&v->actor==v->selector&&
    gh_effect_r102_charge_shake_row(owner,v->record.bytes)&&v->record.size==0x2f0)
  return v->model&&v->model->work&&v->model->work->room==0x102&&
    v->model->root.bytes==v->actor->bytes&&v->model->part_count&&v->part==v->model->parts;
 if((tag&0xffffu)==0x58&&v->actor==v->selector&&
    shared_charge_owner(v->model,v->actor,tag>>16)&&
    registered_em0a_charge_row(owner,v->record,tag>>16)&&
    ((tag==0x001a0058u&&(mode==UINT32_MAX||!mode))||
     ((tag==0x001b0058u||tag==0x00230058u)&&!mode)||
     (tag==0x001c0058u&&mode==UINT32_MAX)))
  return v->model->part_count&&v->part==v->model->parts;
 if(((tag==0x001a0058u&&(mode==UINT32_MAX||mode==0))||
     (tag==0x001b0058u&&!mode)||
     (tag==0x001c0058u&&mode==UINT32_MAX))&&
    em03_charge_row(owner,v->record,v->actor,v->selector,tag>>16))
  return v->model&&(!r102_charge_actor(v->actor)||(v->model->work&&v->model->work->room==0x102))&&
    v->model->root.bytes==v->actor->bytes&&v->model->part_count&&
    v->part==v->model->parts;
 if(!mode&&(em03_sequence_effect_bound(owner,v->record,v->actor,v->selector,tag)||
    ((tag&0xffffu)==0xa8&&em03_melee_row(owner,v->record,v->actor,v->selector,tag>>16))||
    (tag==0x001300a8u&&em03_selector21_row(owner,v->record,v->actor,v->selector)))){
  const unsigned part=v->record.bytes[0xbe];
  return v->model&&v->model->root.bytes==v->actor->bytes&&v->model->part_count>part&&
    v->part==v->model->parts+part;
 }
 if(tag==0x000f00a8u&&!mode&&v->model&&v->model->work&&v->model->work->room==0x104&&em03_projectile_row_bound(owner,v->record,v->actor,v->selector))
  return v->model&&v->model->root.bytes==v->actor->bytes&&v->model->part_count&&
    v->part==v->model->parts;
 return tag==0x000100a8u&&w(v->payload+0x110)==1&&
    em03_spawn_row(owner,v->record,v->actor,v->selector)&&
    v->model&&v->model->root.bytes==v->actor->bytes&&v->model->part_count>29&&
    v->part==v->model->parts+29;
}

static int em03_projectile_legacy_esp_bound(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||v->creator_identity!=e->native->identity)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const esp_metadata *m=e->native->esps+(at-base)/0x400u;
 if(m->sprite_projectile||m->object.handle)return 0;
 return m->associated&&!m->quiesced&&m->serial==v->serial&&m->actor==v->actor&&m->selector==v->selector&&
    m->record.bytes==v->record.bytes&&!v->type&&!m->type&&
    em03_projectile_row_bound(e,v->record,v->actor,v->selector);
}
static int registered_em0a_charge_esp_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(!owner||!owner->native||owner->native->owner!=owner||!v||!v->payload||
    v->payload_size!=0x400||v->actor!=v->selector)return 0;
 const uintptr_t base=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata *m=owner->native->esps+slot;
 const uint32_t tag=w(v->payload+0x23a);
 if(m->r202_charge&&(v->creator_identity!=owner->native->identity||!r202_charge_capture_live(&m->r203_owner,&m->r202_charge_resource,m->heat_model,v->actor)))return 0;
 return m->associated&&!m->quiesced&&m->serial==v->serial&&
    m->actor==v->actor&&m->selector==v->selector&&m->record.bytes==v->record.bytes&&
    m->type==v->type&&v->type==v->record.bytes[0x133]&&
    (w(owner->native->esp+0x100000+(slot>>5)*4)&(0x80000000u>>(slot&31)))&&
    (tag&0xffffu)==0x58&&shared_charge_owner(m->heat_model,v->actor,tag>>16)&&
    registered_em0a_charge_row(owner,v->record,tag>>16);
}

/* EM30's original ESP00 uses the existing particle lifecycle. Its bank,
 * resource generation and model/part remain captured after the emitter ends. */
int gh_effect_em30_esp_is_bound(const gh_game_effects *owner, const gh_effect_esp_view *v)
{
  if (!owner || !owner->native || owner->native->owner != owner || !v || !v->payload ||
      v->payload_size != 0x400 || v->type || v->creator_identity != owner->native->identity)
    return 0;
  const uintptr_t base = (uintptr_t)owner->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = owner->native->esps + slot;
  const gh_actor_model *model = m->heat_model;
  const gh_enemy_entry *entry = model ? model->enemy_entry : NULL;
  const gh_actor_part *part = NULL;
  if (!m->associated || m->quiesced || m->serial != v->serial || m->initialized != v->initialized ||
      m->type || m->object_profile != 0x20001u || m->actor != v->actor || m->selector != v->selector ||
      m->record.bytes != v->record.bytes || m->record.size != v->record.size || !entry ||
      entry->request.object_kind != 0x230 || !gh_enemy3031_model_retained(model) ||
      v->actor != &entry->object.view || v->selector != v->actor || m->r203_owner.entry != entry ||
      m->r203_owner.pools != entry->b.pools || m->r203_owner.handle != entry->handle ||
      m->source.owner != entry->resource.source.owner ||
      m->source.generation != entry->resource.source.generation ||
      gh_game_objects_validate_source(m->source.owner, &m->source, entry->resource.bytes,
                                      entry->resource.file_extent) ||
      gh_actor_model_part_at(model, 20, &part) || m->light_part != part || v->light_part != part ||
      !gh_enemy3031_em30_effect_row_bound(owner, v->record))
    return 0;
  if (m->initialized && (w(v->payload + 0x23a) != 0x20001u || w(v->payload + 0x10c)))
    return 0;
  return (w(owner->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))) != 0;
}
int gh_effect_em03_esp_is_bound(const gh_game_effects *owner,const gh_effect_esp_view *v)
{
 if(em60_attack_esp_bound(owner,v))return 1;
 if(gh_effect_em30_esp_is_bound(owner,v))return 1;
 if(owner&&owner->native&&v&&v->payload){const uintptr_t base=(uintptr_t)owner->native->esp,at=(uintptr_t)v->payload;
  if(at>=base&&at-base<1024u*0x400u&&(at-base)%0x400u==0&&owner->native->esps[(at-base)/0x400u].r202_charge)return registered_em0a_charge_esp_bound(owner,v);
 }
 const esp_metadata *projectile=sprite_projectile_esp(owner,v);if(projectile)return sprite_projectile_esp_bound(owner,v,projectile);
 if(r302_attack_esp_bound(owner,v)||r202_run_esp_bound(owner,v)||registered_em0a_charge_esp_bound(owner,v))return 1;
 return v&&((v->type==0&&(em03_spawn_row(owner,v->record,v->actor,v->selector)||
                         em03_selector21_row(owner,v->record,v->actor,v->selector)))||
    (v->type==0x18&&r102_charge_actor(v->actor)&&v->actor==v->selector&&
     v->record.size==0x2f0&&gh_effect_r102_charge_shake_row(owner,v->record.bytes)&&
     v->payload&&v->payload_size==0x400&&w(v->payload+0x23a)==0x00230058u&&!w(v->payload+0x10c))||
    (v->type==0x1a&&(em03_charge_row(owner,v->record,v->actor,v->selector,0x1a)||
                    em03_charge_row(owner,v->record,v->actor,v->selector,0x1b)||
                    em03_charge_row(owner,v->record,v->actor,v->selector,0x1c)))||
    (v->type==0&&em03_projectile_legacy_esp_bound(owner,v))||
    (v->payload&&v->payload_size==0x400&&!w(v->payload+0x10c)&&
     em03_sequence_effect_bound(owner,v->record,v->actor,v->selector,w(v->payload+0x23a))&&
     v->type==v->record.bytes[0x133]));
}

static int sprite_binding(gh_effect_view row,const gh_title_player_view *actor,
 const gh_title_player_view *selector){
 return gh_esp14_nested_sprite_is_bound(row,actor,selector)||gh_effect_event_part_is_bound(row,actor,selector)||
    gh_effect_event_without_part_is_bound(row,actor,selector)||
        gh_effect_r101_door_break_part_is_bound(row,actor,selector)||
        gh_effect_r200_catapult_part_is_bound(row,actor,selector);
}

#include "game_effect_esp_profiles.inc"
gh_effect_status gh_effect_create_esp_heat_aura_init_002e35c0(gh_game_effects *e,unsigned slot,
 uint32_t serial,uint32_t work594,uint32_t *frontier)
{
 if(!frontier)return GH_EFFECT_ARGUMENT;
 *frontier=0x2e35c0;
 gh_effect_esp_view view;
 if(gh_effect_create_esp_at(e,slot,&view)||view.serial!=serial||view.type!=3||view.initialized||
    (!ev8a_free_heat(e,&view)&&!final_event_heat_esp(e,&view)&&(w(view.payload+0x23a)!=0x00210000u||w(view.payload+0x10c)!=3||
    !gh_effect_player_attachment_esp_is_bound(e,&view)||!player_heat_active_row(view.record.bytes,5))))
  return GH_EFFECT_UNSUPPORTED;
 esp_metadata *meta=e->native->esps+slot;
 gh_effect_status status=gh_esp03_initialize_002e35c0(&meta->heat,e->native->trail_pools,work594,
    view.payload,view.record.bytes,frontier);
 if(!status)meta->initialized=1;
 return status;
}

gh_effect_status gh_effect_create_esp_heat_aura_move_002e4280(gh_game_effects *e,unsigned slot,
 uint32_t serial,gh_static_transform_policy policy,uint32_t *frontier)
{
 if(!frontier)return GH_EFFECT_ARGUMENT;
 *frontier=0x2e4280;
 gh_effect_esp_view view;
 if(gh_effect_create_esp_at(e,slot,&view)||view.serial!=serial||view.type!=3||!view.initialized||
    (!ev8a_free_heat(e,&view)&&!final_event_heat_esp(e,&view)&&!gh_effect_player_attachment_esp_is_bound(e,&view)))return GH_EFFECT_ARGUMENT;
 esp_metadata *meta=e->native->esps+slot;
 if(ev8a_free_heat(e,&view)){
  if(!meta->heat.pools||w(view.payload+0x32c)!=1)return GH_EFFECT_UNSUPPORTED;
  *frontier=0;return GH_EFFECT_OK;
 }
 if(!meta->heat_model||!view.actor||meta->heat_model->root.bytes!=view.actor->bytes)
  return GH_EFFECT_UNSUPPORTED;
 return gh_esp03_move_002e4280(&meta->heat,meta->heat_model,policy,frontier);
}

const gh_esp03_active_state *gh_effect_create_esp_heat_aura_state(
 const gh_game_effects *e,unsigned slot,uint32_t serial)
{
 gh_effect_esp_view view;
 if(gh_effect_create_esp_at(e,slot,&view)||view.serial!=serial||view.type!=3||!view.initialized||
    (!ev8a_free_heat(e,&view)&&!final_event_heat_esp(e,&view)&&!gh_effect_player_attachment_esp_is_bound(e,&view)))return NULL;
 return &e->native->esps[slot].heat;
}

gh_effect_status gh_effect_create_esp_bind_textures(gh_game_effects*e,unsigned slot,uint32_t serial,gh_effect_view texture,gh_effect_view secondary){gh_effect_esp_view v;gh_effect_status status=gh_effect_create_esp_at(e,slot,&v);if(status||v.serial!=serial)return GH_EFFECT_ARGUMENT;e->native->esps[slot].texture=texture;e->native->esps[slot].secondary_texture=secondary;return GH_EFFECT_OK;}

static gh_effect_status abort_esp_native(gh_game_effects*e,unsigned slot,uint32_t serial,int ready_allowed){gh_effect_esp_view v;gh_effect_status status=gh_effect_create_esp_at(e,slot,&v);if(status||v.serial!=serial||(!ready_allowed&&v.initialized))return GH_EFFECT_ARGUMENT;if((v.actor||v.selector)&&!sprite_binding(v.record,v.actor,v.selector)&&!gh_effect_attack_esp_is_bound(e,&v)&&!gh_effect_knockdown_esp_is_bound(e,&v)&&!gh_effect_player_attachment_esp_is_bound(e,&v)&&!gh_effect_devil_esp_is_bound(e,&v)&&!gh_effect_enemy_light_esp_is_bound(e,&v)&&(!gh_effect_emad_esp_is_bound(e,&v)&&!((gh_effect_em03_esp_is_bound(e,&v)||(gh_effect_r500_drinking_esp_is_bound(e,&v)||gh_effect_em6a_entry_esp_is_bound(e,&v)))||gh_effect_registered_object_esp_is_bound(e,&v))))return GH_EFFECT_ARGUMENT;uint32_t vtable=esp_vtable(v.type);if(!vtable||w(v.payload+0xf0)!=vtable)return GH_EFFECT_UNSUPPORTED;if(v.parent_emitter>=0){status=gh_effect_create_esp_unlink_002b5ec0(e,slot,serial);if(status)return status;}if(release_trail(e->native->esps+slot))return GH_EFFECT_ARGUMENT;unsigned off=(slot>>5)*4;uint32_t keep=~(UINT32_C(0x80000000)>>(slot&31));for(unsigned bank=0;bank<3;bank++)ww(e->native->esp+0x100000+bank*0x80+off,w(e->native->esp+0x100000+bank*0x80+off)&keep);e->native->esps[slot]=(esp_metadata){0};return GH_EFFECT_OK;}
gh_effect_status gh_effect_create_esp_abort_partial(gh_game_effects*e,unsigned slot,uint32_t serial){return abort_esp_native(e,slot,serial,0);}

gh_effect_status gh_effect_create_bind_frame_globals(gh_game_effects*e,struct gh_effects_frame_globals*g){if(!e||!e->native||e->native->owner!=e||!g||!g->initialized)return GH_EFFECT_ARGUMENT;if(e->native->frame_globals&&e->native->frame_globals!=g)return GH_EFFECT_ARGUMENT;e->native->frame_globals=g;return GH_EFFECT_OK;}
gh_effect_status gh_effect_create_esp_commit_type5(gh_game_effects *e,unsigned slot,uint32_t serial)
{
 gh_effect_esp_view view;
 if(gh_effect_create_esp_at(e,slot,&view)||view.serial!=serial||view.initialized||
    !view.light_part||!view.globals||!view.globals->world_light||
    w(view.payload+0xf0)!=esp_vtable(5)||!gh_effect_enemy_light_esp_is_bound(e,&view))
  return GH_EFFECT_ARGUMENT;
 e->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_esp_commit_base(gh_game_effects*e,unsigned slot,uint32_t serial){
 gh_effect_esp_view view;
 gh_effect_status status=gh_effect_create_esp_at(e,slot,&view);
 if(status||view.serial!=serial||(view.type>1&&view.type!=0x16)||view.initialized||
    w(view.payload+0xf0)!=esp_vtable(view.type)||!view.globals||!view.globals->initialized||
    (view.parent_emitter>=0&&!(w(view.payload+0x11c)&0x01000000u)))return GH_EFFECT_ARGUMENT;
 if(view.type==0x16&&(view.actor||view.selector||
    !gh_effect_type16_row_is_bound(e,w(view.payload+0x23a),w(view.payload+0x10c),view.record)))return GH_EFFECT_UNSUPPORTED;
 if((view.actor||view.selector)&&!sprite_binding(view.record,view.actor,view.selector)&&!gh_effect_attack_esp_is_bound(e,&view)&&!gh_effect_knockdown_esp_is_bound(e,&view)&&!gh_effect_player_attachment_esp_is_bound(e,&view)&&!gh_effect_devil_esp_is_bound(e,&view)&&
    !gh_effect_enemy_light_esp_is_bound(e,&view)&&(!gh_effect_emad_esp_is_bound(e,&view)&&!((gh_effect_em03_esp_is_bound(e,&view)||(gh_effect_r500_drinking_esp_is_bound(e,&view)||gh_effect_em6a_entry_esp_is_bound(e,&view)))||gh_effect_registered_object_esp_is_bound(e,&view))))
    return GH_EFFECT_UNSUPPORTED;
 e->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}
/* Registered Event cut rows share the original ESP02 mode0/response0.
 * Keep event attachment/data ownership separate from R203 attack provenance. */
int gh_effect_event_esp02_is_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!v||v->type!=2||!v->payload||v->payload_size!=0x400||v->record.size!=0x2f0)return 0;
 const uintptr_t base=(uintptr_t)e->esp_storage,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||((at-base)%0x400u))return 0;
 gh_effect_esp_view owned;if(gh_effect_create_esp_at(e,(unsigned)((at-base)/0x400u),&owned)||
    owned.serial!=v->serial||owned.creator_identity!=v->creator_identity||owned.record.bytes!=v->record.bytes||
    owned.type!=v->type||owned.actor!=v->actor||owned.selector!=v->selector)return 0;
 if(!gh_effect_event_part_is_bound(v->record,v->actor,v->selector)||
    !event_owns_row(e,w(v->payload+0x23a),v->record))return 0;
 const uint8_t*r=v->record.bytes;const uint32_t tag=w(v->payload+0x23a);
 return !w(r+0x16c)&&!w(r+0x170)&&!r[0x174]&&!r[0xbf]&&
   w(v->payload+0x104)==6&&w(v->payload+0x10c)==(tag>>16)+0x24ffu;
}

/* ESP02 is a collision-triggered EST producer, not a sprite alias.
 * Recover the observed original mode2 Init; virtualMove remains2E2800. */
gh_effect_status gh_effect_create_esp02_initialize_002e25b0(gh_game_effects*e,unsigned slot,uint32_t serial)
{
 gh_effect_esp_view v;if(gh_effect_create_esp_at(e,slot,&v)||v.serial!=serial||v.type!=2||v.initialized||
  w(v.payload+0xf0)!=0x44e238u||!v.globals||!v.globals->initialized||
  (!r203_evade_esp_bound(e,&v)&&!gh_effect_event_esp02_is_bound(e,&v)))return GH_EFFECT_ARGUMENT;
 const uint8_t*r=v.record.bytes;
 if(w(r+0x16c)>=3||w(r+0x170)>=4||r[0x174])return GH_EFFECT_UNSUPPORTED;
 /* Native typed cache: validate the original two EST lookups without writing
  * relocated host pointers into the original bytes at2C0/2C2. */
 for(unsigned n=0;n<2;n++){
  const int bank=(int8_t)r[0x18c+2*n];const unsigned index=r[0x18d+2*n];gh_effect_view child;
  if(bank!=-1&&(lookup_est(e,(uint32_t)bank,index+1,&child)||child.size<16||w(child.bytes)!=0x545345u))return GH_EFFECT_UNSUPPORTED;
  if(bank==-1&&!r[n?0x192:0x191])return GH_EFFECT_UNSUPPORTED;
 }
 uint8_t next[0x400];memcpy(next,v.payload,sizeof(next));
 ww(next+0x2c4,w(r+0x16c));ww(next+0x2c8,w(r+0x170));next[0x2d4]=r[0x174];
 ww(next+0x2b0,w(r+0x13c));ww(next+0x2b4,w(r+0x140));ww(next+0x2b8,0);ww(next+0x2bc,0x3f800000u);
 /* VMUL.xyz with binary32 0.1, no scalar multiply of W. */
 for(unsigned k=0;k<3;k++){float x,scale;const uint32_t tenth=0x3dcccccdu;memcpy(&x,next+0x2b0+4*k,4);memcpy(&scale,&tenth,4);volatile float value=x*scale;memcpy(next+0x2b0+4*k,(const void*)&value,4);}
 memcpy(next+0x2c0,r+0x18c,4);memcpy(next+0x2d5,r+0x190,3);
 if((int16_t)h(next+0x238)<=0&&!r[0x293]){half(next+0x238,255);ww(next+0x2cc,w(next+0x2cc)|4u);}
 if(next[0x2d5])ww(next+0x2cc,w(next+0x2cc)|4u);
 memcpy(v.payload,next,sizeof(next));e->native->esps[slot].initialized=1;return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_esp26_initialize_002f9d30(gh_game_effects *effects,unsigned slot,uint32_t serial)
{
 gh_effect_esp_view v;
 if (gh_effect_create_esp_at(effects, slot, &v) || v.serial != serial || v.type != 0x26 || v.initialized ||
     w(v.payload + 0xf0) != 0x44f880 || !v.globals || !v.globals->initialized ||
     (!om359_particle_bound(effects, &v) && !om31f_particle_bound(effects, &v) &&
      !om3b8_particle_bound(effects, &v)))
   return GH_EFFECT_ARGUMENT;
 const uint8_t *r=v.record.bytes;
 const uint32_t height=w(r+0x13c)?w(r+0x13c):0x41f00000u;
 const uint32_t near=w(r+0x148)?w(r+0x148):0x40400000u;
 /* Original2F9DA8 reloads148, not14C, on the nonzero14C arm. */
 const uint32_t far=w(r+0x14c)?w(r+0x148):0x42200000u;
 ww(v.payload+0x2b0,height);ww(v.payload+0x2b8,near);ww(v.payload+0x2bc,far);
 ww(v.payload+0x2b4,(uint32_t)(int32_t)(int8_t)r[0x18c]);
 effects->native->esps[slot].initialized=1;return GH_EFFECT_OK;
}
gh_effect_status gh_effect_create_esp26_anchor_002f9dc8(gh_game_effects *effects,unsigned slot,uint32_t serial,uint32_t *frontier)
{
 if(!frontier)return GH_EFFECT_ARGUMENT;*frontier=0;
 gh_effect_esp_view v;
 if (gh_effect_create_esp_at(effects, slot, &v) || v.serial != serial || v.type != 0x26 || !v.initialized ||
     w(v.payload + 0xf0) != 0x44f880 ||
     (!om359_particle_bound(effects, &v) && !om31f_particle_bound(effects, &v) &&
      !om3b8_particle_bound(effects, &v)))
   return GH_EFFECT_ARGUMENT;
 const unsigned part=w(v.payload+0x2b4);
 if(part!=(unsigned)(int)(int8_t)v.record.bytes[0x18c])return GH_EFFECT_UNSUPPORTED;
 const esp_metadata *m=effects->native->esps+slot;const gh_actor_part *selected=NULL;
 if(gh_actor_model_part_at(m->object.model,part,&selected)||!selected||!selected->bytes)
  return GH_EFFECT_UNSUPPORTED;
 const float zero[3]={0,0,0};
 return gh_effect_node_set_position_native(effects,0,slot,serial,zero,frontier);
}

gh_effect_status gh_effect_create_esp26_draw_source_002f9e80(gh_game_effects *effects,unsigned slot,uint32_t serial,float position[3],uint32_t *frontier)
{
 if(!position||!frontier)return GH_EFFECT_ARGUMENT;*frontier=0x2f9e80;
 gh_effect_esp_view v;
 if (gh_effect_create_esp_at(effects, slot, &v) || v.serial != serial || v.type != 0x26 || !v.initialized ||
     w(v.payload + 0xf0) != 0x44f880 ||
     (!om359_particle_bound(effects, &v) && !om31f_particle_bound(effects, &v) &&
      !om3b8_particle_bound(effects, &v)) ||
     w(v.payload + 0x2b4) != (om3b8_particle_bound(effects, &v)   ? 0u
                              : om31f_particle_bound(effects, &v) ? 2u
                                                                  : 5u) ||
     w(v.payload + 0x2b0) != 0x41f00000 || w(v.payload + 0x2b8) != 0x40400000 ||
     w(v.payload + 0x2bc) != 0x42200000)
   return GH_EFFECT_UNSUPPORTED;
 const esp_metadata *m=effects->native->esps+slot;const gh_actor_part *part=NULL;
 if(gh_actor_model_part_at(m->object.model,w(v.payload+0x2b4),&part)||!part||!part->bytes)return GH_EFFECT_UNSUPPORTED;
 float point[3];memcpy(point,part->bytes+0xb0,12);
 for(unsigned i=0;i<3;i++)if(!isfinite(point[i]))return GH_EFFECT_UNSUPPORTED;
 memcpy(position,point,12);*frontier=0;return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_esp_init_type1_002e16d8(gh_game_effects *effects,
 unsigned slot,uint32_t serial)
{
 gh_effect_esp_view view;
 if(gh_effect_create_esp_at(effects,slot,&view)||view.serial!=serial||view.type!=1||
    view.initialized||w(view.payload+0xf0)!=0x44e090u||!view.globals||!view.globals->initialized||
    view.actor||view.selector||w(view.payload+0x23a)!=0x00060058u||
    !om364_blast_shaded_row(effects,view.record.bytes))
  return GH_EFFECT_ARGUMENT;
 memcpy(view.payload+0x2b0,view.record.bytes+0x13c,16);
 ww(view.payload+0x2c0,w(view.record.bytes+0x16c));
 effects->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_esp_commit_type6(gh_game_effects*e,unsigned slot,uint32_t serial){gh_effect_esp_view v;gh_effect_status status=gh_effect_create_esp_at(e,slot,&v);if(status||v.serial!=serial||v.type!=6||v.initialized||w(v.payload+0xf0)!=0x44e6d8u||!v.globals||!v.globals->initialized||v.actor||v.selector)return GH_EFFECT_ARGUMENT;e->native->esps[slot].initialized=1;return GH_EFFECT_OK;}
/* A copied view cannot confer an attached ESP08 producer. Keep this valid
 * after its source emitter stops, until the canonical child naturally dies. */
int gh_effect_event_esp08_is_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||
    v->type!=8||v->creator_identity!=e->native->identity)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 if(!m->associated||m->quiesced||m->serial!=v->serial||m->emitter_serial!=v->emitter_serial||
    m->emitter_slot!=v->emitter_slot||m->parent_emitter!=v->parent_emitter||m->parent_serial!=v->parent_serial||
    m->initialized!=v->initialized||m->record.bytes!=v->record.bytes||m->record.size!=v->record.size||
    m->type!=v->type||m->actor!=v->actor||m->selector!=v->selector||
    !(w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))))return 0;
 const uint32_t tag=w(v->payload+0x23a);
 if(!v->actor&&!v->selector&&v->record.bytes[0xbe]==0xfc&&w(v->payload+0x104)==6&&
  w(v->payload+0x10c)==0x24ffu+(tag>>16)&&ev8a_member(e,tag,v->record,8))return 1;
 if(ev32_special_esp(e,v,8))return 1;
 if(tag==0x10001u&&w(v->payload+0x10c)==UINT32_MAX&&!v->actor&&!v->selector){
  for(unsigned i=5;i<=7;i++)if(gh_effect_r806_row_is_bound(e,v->record,i))return 1;
 }
 if(tag==0x10001u&&w(v->payload+0x104)==2u&&w(v->payload+0x10c)==1u&&
  r602_room1_shape(v->record,v->actor,v->selector)==7){
  gh_effect_view group;
  return !lookup_est(e,1,1,&group)&&group.bytes&&group.size>=16+7*0x2f0&&
   w(group.bytes+4)==7&&v->record.bytes==group.bytes+16+6*0x2f0;
 }
 return event_owns_row(e,tag,v->record)&&w(v->payload+0x104)==6u&&
    w(v->payload+0x10c)==0x24ffu+(tag>>16)&&
    ((event_world08_row(v->record)&&(gh_effect_event_part_is_bound(v->record,v->actor,v->selector)||
    gh_effect_event_actor_root_is_bound(v->record,v->actor,v->selector)))||
     free_world08(e,tag,v->record,v->actor,v->selector));
}

gh_effect_status gh_effect_create_esp_commit_8(gh_game_effects *e,unsigned slot,uint32_t serial)
{
 gh_effect_esp_view view;
 gh_effect_status status=gh_effect_create_esp_at(e,slot,&view);
 if(status||view.serial!=serial||view.type!=8||view.initialized||
    w(view.payload+0xf0)!=esp_vtable(8)||!view.globals||!view.globals->initialized||
    ((view.actor||view.selector||view.parent_emitter!=-1||!gh_effect_esp08_screen_row(view.record))&&
     !gh_effect_event_esp08_is_bound(e,&view)))
  return GH_EFFECT_ARGUMENT;
 e->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}
/* Cut index and row membership are independent of the active particle type.
 * Validate the registered EST extent before iterating over variable-length cuts. */
static int event_owns_row(const gh_game_effects *e,uint32_t tag,gh_effect_view row)
{
 gh_effect_view group;
 if(!e||!e->event_registered_41c||(uint16_t)tag!=6||row.size!=0x2f0||
    gh_effect_est_at_00306030(e,6,tag>>16,&group)||!group.bytes||group.size<16)return 0;
 const uint32_t count=w(group.bytes+4);
 if(count>(group.size-16)/0x2f0)return 0;
 for(unsigned i=0;i<count;i++)if(row.bytes==group.bytes+16+(size_t)i*0x2f0)return 1;
 return 0;
}

/* REL 5288 emits unparented EST groups from the registered event bank.
 * Verify the row identity again on Move, independently of emitter reuse. */
static int event_ev14_warp_row(uint32_t tag,gh_effect_view row)
{
 if(!row.bytes||row.size!=0x2f0)return 0;
 if(tag==0xa0006u||tag==0xb0006u){const uint8_t*r=row.bytes;
  return w(r)==0x1e3e8010u&&w(r+4)==0x800000u&&w(r+0xbc)==0xfc0001u&&
   w(r+0xc0)==(tag==0xb0006u?0x10000u:0x1fe01fdu)&&w(r+0x128)==0xff000000u&&w(r+0x130)==0x12000001u&&
   !w(r+0x134)&&!w(r+0x2a0)&&w(r+0x13c)==0x3ecccccd&&w(r+0x140)==0x3ecccccd&&
   w(r+0x144)==0x40400000u&&w(r+0x148)==0x40000000u&&w(r+0x14c)==0x40000000u&&!w(r+0x150);
 }
 uint64_t h=UINT64_C(0xcbf29ce484222325);
 for(unsigned i=0;i<0x2f0;i++)h=(h^row.bytes[i])*UINT64_C(0x100000001b3);
 return (tag == 0x40006u && h == UINT64_C(0x9b3c706d605ac592)) ||
        (tag == 0xe0006u && h == UINT64_C(0xbb76289a348b8e44)) ||
        (tag == 0xf0006u && h == UINT64_C(0x5febb5bac0572620)) ||
        (tag == 0x60006u && h == UINT64_C(0xfeec2ab8e637c2f3)) ||
        (tag == 0x90006u && h == UINT64_C(0x3e23c9a188968517)) ||
        (tag == 0x10006u && h == UINT64_C(0xd8dbf88b7e943d09)) ||
        (tag == 0xf0006u && h == UINT64_C(0x3e7bf25629860704));
}
int gh_effect_event_curve_bound(const gh_game_effects *e,uint32_t tag,uint32_t mode,gh_effect_view row)
{
 if(mode!=0x24ffu+(tag>>16)||!row.bytes||!event_owns_row(e,tag,row))return 0;
 if(gh_effect_ev4a_world_row_bound(e,tag,mode,row))return 1;
 /* EV3B cut16 closes with a world sprite, after two distortion rows. */
 if (tag == 0x100006u && row.size == 0x2f0 && row.bytes[0xbe] == 252 && row.bytes[0x133] == 0) {
   gh_effect_view est;
   if (!lookup_est(e, 6, 16, &est) && est.bytes && est.size == 16 + 6 * 0x2f0 && w(est.bytes + 4) == 6 &&
       row.bytes == est.bytes + 16 + 5 * 0x2f0) {
     uint32_t hash = 2166136261u;
     for (size_t i = 0; i < est.size; i++)
       hash = (hash ^ est.bytes[i]) * 16777619u;
     if (hash == 0xd8cecfabu)
       return 1;
   }
 }
 /* EV7A/EV29 share the framebuffer offset initializer. EV29's final
  * tag is also used in EV25, with a different row and EST extent. */
 if (tag == 0x40006u || tag == 0xe0006u || tag == 0xf0006u) {
   gh_effect_view est;
   const unsigned count = tag == 0x40006u ? 7u : tag == 0xe0006u ? 40u : 4u;
   const unsigned part = tag == 0xe0006u ? 38u : 1u;
   if (!gh_effect_est_at_00306030(e, 6, tag >> 16, &est) && est.bytes && est.size == 16 + count * 0x2f0 &&
       w(est.bytes + 4) == count && row.bytes == est.bytes + 16 + part * 0x2f0)
     return row.bytes[0x133] == 0x12 && event_ev14_warp_row(tag, row);
   if (tag == 0x40006u || tag == 0xe0006u)
     return 0;
 }
 if(tag==0xa0006u||tag==0xb0006u){gh_effect_view est;
  const unsigned count=tag==0xb0006u?24:64,part=tag==0xb0006u?0:63;
  return event_ev14_warp_row(tag,row)&&!gh_effect_est_at_00306030(e,6,tag>>16,&est)&&est.bytes&&
   est.size==16+count*0x2f0&&w(est.bytes+4)==count&&row.bytes==est.bytes+16+part*0x2f0;
 }
 /* EV25 indexes the displayed buffer directly. Its first row precedes
  * the ESP08 sprites and never requests a 3C00 capture. */
 if(tag==0x10006u||tag==0xf0006u){
  gh_effect_view est;
  const unsigned count=tag==0x10006u?5:18;
  return row.bytes[0x133]==0x12&&event_ev14_warp_row(tag,row)&&
     !gh_effect_est_at_00306030(e,6,tag>>16,&est)&&est.bytes&&
     est.size>=16+count*0x2f0&&w(est.bytes+4)==count&&row.bytes==est.bytes+16;
 }
 if(tag!=0x60006u&&tag!=0x90006u)return 0;
 const uint8_t *r=row.bytes;
 if(r[0x133]==0x12){
  gh_effect_view est;
  return event_ev14_warp_row(tag,row)&&!gh_effect_est_at_00306030(e,6,tag>>16,&est)&&
     est.bytes&&est.size>=16+10*0x2f0&&w(est.bytes+4)==10&&row.bytes==est.bytes+16+0x2f0;
 }
 if((w(r)!=0x1e3e8010u&&w(r)!=0x1e3e6010u)||w(r+4)!=0x800000u||
    w(r+0x290)!=0x10101u||w(r+0x130)!=1||w(r+0x134)||w(r+0x2a0))return 0;
 const unsigned key=w(r+0xc0);
 if(w(r+0xbc)==0x00ff0a01u&&w(r+0x128)==0xff000300u)
  return key==(tag==0x60006u?0x820064u:0x230014u);
 if(w(r+0x128)!=0xff000100u)return 0;
 if(w(r+0xbc)==0x00ff001eu)return key==(tag==0x60006u?0x830082u:0x190018u);
 return w(r+0xbc)==0x00fc0001u&&key==(tag==0x60006u?0x790078u:0x140013u);
}

/* Recheck the exact registered cut row and the same native EL10 owner.
 * A changed cut clock does not change an already-issued radial attachment. */
int gh_effect_room_free_radial_is_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  return e && v && v->creator == e && v->initialized && v->payload && v->payload_size == 0x260 &&
         w(v->payload + 0xf0) == 0x44fc98u && w(v->payload + 0x18c) == 0x10001u && !v->actor &&
         !v->selector && !v->model && !v->part && room_400_506_radial_member(e, v->record) == 0x100u;
}
int gh_effect_event_radial_emitter_is_bound(const gh_game_effects*e,const gh_effect_emitter_view*v)
{
  if (e && v && v->creator == e && v->initialized && v->payload && v->payload_size == 0x260 &&
      w(v->payload + 0xf0) == 0x44fc98u && w(v->payload + 0x18c) == 0x10001u) {
    const unsigned member = room_400_506_radial_member(e, v->record);
    const emitter_metadata *m = emitter_creator_record(v);
    if (member && member != 0x100u && m && m->provider_model && v->actor) {
      if (member == 10 || member == 13)
        return v->selector == v->actor && !v->model && !v->part &&
               m->provider_model->native_identity == m->provider_model && m->provider_model->ready &&
               m->provider_model->root.bytes == v->actor->bytes &&
               gh_esp14_nested_sprite_is_bound(v->record, v->actor, v->selector);
      const gh_actor_part *part = NULL;
      return (!v->selector || v->selector == v->actor) && event_class2_model(m->provider_model, v->actor) &&
             v->model == m->provider_model &&
             gh_effect_event_part_is_bound(v->record, v->actor, v->selector) &&
             !gh_actor_model_part_at(v->model, 1, &part) && v->part == part &&
             part->handle == m->part_handle;
    }
  }

  if (e && v && v->creator == e && v->initialized && v->payload && v->payload_size == 0x260 &&
      w(v->payload + 0xf0) == 0x44fc98u && (w(v->payload + 0x18c) & 0xffffu) == 0x64 && v->record.bytes &&
      v->record.size == 0x2f0 && v->record.bytes[0x128] == 2)
    return r203_evade_emitter_bound(v);
  if (e && v && v->creator == e && v->initialized && (!v->selector || v->selector == v->actor) &&
      v->payload && v->payload_size == 0x260 && w(v->payload + 0xf0) == 0x44fc98u &&
      w(v->payload + 0x18c) == 0x10001u && r602_room1_radial_member(e, v->record)) {
    const emitter_metadata *m = emitter_creator_record(v);
    return m && r602_room1_radial_model(m->provider_model, v->actor) && !v->model && !v->part &&
           gh_effect_event_actor_root_is_bound(v->record, v->actor, NULL);
  }
 if(!e||!v||v->creator!=e||!v->initialized||v->selector||!v->payload||v->payload_size!=0x260||
    w(v->payload+0xf0)!=0x44fc98u||(w(v->payload+0x18c)&65535u)!=6||
    !event_attached_class2_member(e,w(v->payload+0x18c)>>16,v->record))return 0;
 const emitter_metadata*m=emitter_creator_record(v);
 if(!m||!event_attached_class2_source_model(m->provider_model,v->actor,v->record.bytes))return 0;
 const int part=(int8_t)v->record.bytes[0xbe];
 if(part==-2)return !v->model&&!v->part&&gh_effect_event_actor_root_is_bound(v->record,v->actor,NULL);
 const gh_actor_part*p=NULL;
 return part>=0&&v->model==m->provider_model&&!gh_actor_model_part_at(v->model,(unsigned)part,&p)&&p==v->part&&p->handle==m->part_handle;
}

/* EV13's five parentless alpha1 distortion records share the original
 *2E9BA0/2E9C30 implementation with alpha0. Authenticate the real allocated
 * child and its immutable registered cut descriptor, not just alpha mode. */
static int event_ev13_distortion07_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||v->type!=7||!v->payload||v->payload_size!=0x400||
    v->actor||v->selector||v->record.size!=0x2f0||!v->record.bytes||
    v->creator_identity!=e->native->identity)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 if(!m->associated||m->quiesced||m->serial!=v->serial||m->emitter_serial!=v->emitter_serial||
    m->emitter_slot!=v->emitter_slot||m->parent_emitter!=v->parent_emitter||m->parent_serial!=v->parent_serial||
    m->initialized!=v->initialized||m->record.bytes!=v->record.bytes||m->record.size!=v->record.size||
    m->type!=v->type||m->actor||m->selector||
    !(w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))))return 0;
 const uint32_t tag=w(v->payload+0x23a),index=tag>>16;
 if(w(v->payload+0x104)!=6u||w(v->payload+0xf0)!=0x44e770u||
    w(v->payload+0x10c)!=0x24ffu+index||!event_owns_row(e,tag,v->record))return 0;
 static const struct{unsigned index,count,row;uint64_t hash;} profiles[]={
 {11,3,2,UINT64_C(0x09d2ad0f29dd11ab)},
 {12,1,0,UINT64_C(0x41482ff56ee9d5cb)},
 {13,1,0,UINT64_C(0x41482ff56ee9d5cb)},
 {14,1,0,UINT64_C(0x41482ff56ee9d5cb)},
 {15,3,0,UINT64_C(0x448d1e95b06d5e6b)},
 };
 uint64_t hash=UINT64_C(0xcbf29ce484222325);
 for(unsigned i=0;i<0x2f0;i++)hash=(hash^v->record.bytes[i])*UINT64_C(0x100000001b3);
 for(unsigned i=0;i<sizeof(profiles)/sizeof(*profiles);i++){
  if(index!=profiles[i].index||hash!=profiles[i].hash)continue;
  gh_effect_view est;
  return !gh_effect_est_at_00306030(e,6,index,&est)&&est.bytes&&
    est.size>=16+profiles[i].count*0x2f0&&w(est.bytes+4)==profiles[i].count&&
    v->record.bytes==est.bytes+16+profiles[i].row*0x2f0;
 }
 return 0;
}

/* 1B9624 (AE:8) and 1B967C (C2:E) copy the impact point. Both
 * issue the same world distortion as row zero. Creation verifies
 * the full row set. Recheck the slot and bank on each subsequent use. */
static int projectile_hit_distortion07_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||
  v->type!=7||v->actor||v->selector||v->record.size!=0x2f0||!v->record.bytes||
  v->creator_identity!=e->native->identity||
  w(v->payload+0x10c)!=UINT32_MAX||w(v->payload+0xf0)!=0x44e770u||
  !v->target120_known_null||w(v->payload+0x120))return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 if(!m->associated||m->quiesced||m->serial!=v->serial||m->type!=7||m->actor||m->selector||
  m->initialized!=v->initialized||m->record.bytes!=v->record.bytes||m->record.size!=v->record.size||
  m->emitter_slot!=v->emitter_slot||m->emitter_serial!=v->emitter_serial||
  m->parent_emitter!=v->parent_emitter||m->parent_serial!=v->parent_serial||
  !(w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))))return 0;
 gh_effect_view est;
 const uint32_t profile = w(v->payload + 0x23a);
 if (profile != 0xe00c2u && profile != 0x800aeu)
   return 0;
 const unsigned count = profile == 0x800aeu ? 7u : 6u;
 return !gh_effect_est_at_00306030(e, profile & 65535u, profile >> 16, &est) && est.bytes &&
        est.size >= 16 + count * 0x2f0 && w(est.bytes + 4) == count && v->record.bytes == est.bytes + 16 &&
        w(v->record.bytes) == 0x1e3e0010u && w(v->record.bytes + 4) == 0x00800000u &&
        v->record.bytes[0xbe] == 0xff && w(v->record.bytes + 0x130) == 0x07000001u &&
        w(v->record.bytes + 0x13c) == 0x42200000u && !w(v->record.bytes + 0x140) &&
        w(v->record.bytes + 0x144) == 0x40200000u && !w(v->record.bytes + 0x150) &&
        w(v->record.bytes + 0x16c) == 30 && w(v->record.bytes + 0x170) == 2;
}
/* Parentless distortion records in the final event. Validate canonical
 * bank row, mode and constructor controls before sharing ESP07 lifetime. */
static int final_event_world07_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!v||v->type!=7||!v->payload||v->payload_size!=0x400||v->actor||v->selector||
    !v->record.bytes||v->record.size!=0x2f0||w(v->record.bytes+0x2a0))return 0;
 const uint32_t tag=w(v->payload+0x23a);
 /*2EFFF0 passes literal mode=-1 to306528. The original2502/2504/
  *2508 belongs to the ESP10 source, not this detached group1 child.
  * Certify the same complete EST and exact child before accepting it. */
 if ((tag & 0xffffu) == 6u && w(v->payload + 0x104) == 6u && w(v->payload + 0x10c) == UINT32_MAX &&
     event_owns_row(e, tag, v->record)) {
   const unsigned index = tag >> 16;
   gh_effect_view est;
   if (!gh_effect_est_at_00306030(e, 6, index, &est) && ev6b_world10_burst_est(index, est) &&
       v->record.bytes == est.bytes + 16 + (index == 9 ? 1u : 2u) * 0x2f0)
     return 1;
 }
 if((tag&0xffffu)!=6u||w(v->payload+0x104)!=6u||
    (w(v->payload+0x10c)!=0x24ffu+(tag>>16)&&!(tag==0xe0006u&&w(v->payload+0x10c)==UINT32_MAX))||
    !event_owns_row(e,tag,v->record))return 0;
 static const struct{unsigned index,count,row;uint32_t keys[13];}profiles[]={
 {11,11,1,{0x1e3e0010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000000u,0x07000001u,0x00000000u,0x00000000u,0x00000000u,0x3fcccccdu,0x00000000u,0x00000000u,0x00000002u}},
 {11,11,2,{0x1e3e0010u,0x00800000u,0x00ff0001u,0x00150014u,0xff000100u,0x07000001u,0x00000000u,0x00000000u,0x00000000u,0x3fcccccdu,0x00000000u,0x00000000u,0x00000003u}},
 {12,6,0,{0x1e3e0010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x07000001u,0x00000000u,0x00000000u,0x00000000u,0x3f800000u,0x00000000u,0x00000000u,0x00000002u}},
 {14,47,9,{0x1e3e0010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000000u,0x07000001u,0x00010000u,0x00000000u,0x00000000u,0x40000000u,0x00000000u,0x00000000u,0x00000002u}},
 {14,47,10,{0x1e3e0010u,0x00800000u,0x00ff0001u,0x00010000u,0xff000100u,0x07000001u,0x00010000u,0x00000000u,0x00000000u,0x400ccccdu,0x00000000u,0x00000000u,0x00000004u}},
 };
 static const unsigned offsets[]={0,4,0xbc,0xc0,0x128,0x130,0x134,0x13c,0x140,0x144,0x150,0x16c,0x170};
 for(unsigned i=0;i<sizeof(profiles)/sizeof(profiles[0]);i++){
  if((tag>>16)!=profiles[i].index)continue;gh_effect_view est;
  if(gh_effect_est_at_00306030(e,6,profiles[i].index,&est)||!est.bytes||
     est.size!=16+profiles[i].count*0x2f0||w(est.bytes+4)!=profiles[i].count||
     v->record.bytes!=est.bytes+16+profiles[i].row*0x2f0)continue;
  unsigned j=0;for(;j<13;j++)if(w(v->record.bytes+offsets[j])!=profiles[i].keys[j])break;
  if(j==13)return 1;
 }return 0;
}
/* The original R505 distortion child keeps its cold-certified room EST
 * identity after the source emitter stops or its slot is reused. */
static int r505_electric_distortion_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || v->type != 7 || v->actor || v->selector ||
      !v->payload || v->payload_size != 0x400 || v->record.size != 0x2f0 || !v->record.bytes ||
      v->creator_identity != e->native->identity || w(v->payload + 0xf0) != 0x44e770u ||
      w(v->payload + 0x10c) != UINT32_MAX || !v->target120_known_null || w(v->payload + 0x120))
    return 0;
  const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  const unsigned id = m->r505_electric;
  if (id < 1 || id > 3 || !m->associated || m->quiesced || m->serial != v->serial || m->type != 7 ||
      m->initialized != v->initialized || m->actor || m->selector || m->record.bytes != v->record.bytes ||
      m->record.size != v->record.size || m->emitter_serial != v->emitter_serial ||
      m->emitter_slot != v->emitter_slot || m->parent_emitter != v->parent_emitter ||
      m->parent_serial != v->parent_serial || w(v->payload + 0x23a) != ((id << 16) | 1u) ||
      !(w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))))
    return 0;
  gh_effect_view est;
  return !lookup_est(e, 1, id, &est) && est.bytes && est.size >= 16 + 5 * 0x2f0 && w(est.bytes + 4) == 5 &&
         v->record.bytes == est.bytes + 16 && v->record.bytes[0x133] == 7;
}
int gh_effect_esp_type7_record_bound(const gh_game_effects *e,const gh_effect_esp_view *v)
{
  /* AA04 rows0/5 are the original attached part4 distortions. The
  * captured R302 producer already validates slot/serial, registry handle,
  * source epoch and all sixteen complete ISO rows, independently of C1. */
  if (v && v->type == 7 && v->payload && w(v->payload + 0x23a) == 0x000400aau && v->record.bytes &&
      v->record.bytes[0xbe] == 4 && r302_attack_esp_bound(e, v))
    return 1;
  if (v && v->type == 7) {
    const esp_metadata *m = sprite_projectile_esp(e, v);
    if (m && m->sprite_projectile == 5)
      return sprite_projectile_esp_bound(e, v, m);
  }
 if(v&&v->type==7&&om36a_impact_esp_bound(e,v))return 1;
 if(v&&v->type==7&&gh_effect_ev40_ev5c_issued_child_is_bound(e,v))return 1;
 if(gh_effect_r501_cannon_esp_is_bound(e,v)&&v->type==7)return 1;
 if(ev32_special_esp(e,v,7))return 1;
 if(r505_electric_distortion_bound(e,v))return 1;
 if(v&&v->type==7&&r704_fx_esp(e,v))return 1;
 if(v&&v->type==7&&om350_particle_bound(e,v)&&w(v->payload+0x23a)==0x000b0001u)return 1;
 if (v && v->type == 7 && om359_particle_bound(e, v)) {
   const uint32_t tag = w(v->payload + 0x23a);
   return (tag == 0x00040001u || tag == 0x00050001u || tag == 0x00060001u || tag == 0x000a0001u) &&
          v->record.bytes[0xbe] == 5;
 }
 /* Original EM60 B8:2 row0 is attached ESP07. Its issued receipt
  * already proves canonical native slot/serial, source epoch and EST row. */
 if(v&&v->type==7&&em60_attack_esp_bound(e,v))return 1;
 if(!v||!v->payload||v->payload_size!=0x400||v->type!=7||
    !v->record.bytes||v->record.size!=0x2f0||v->record.bytes[0x133]!=7)
    return 0;
 /* The legacy EV02 tag13/14 fallback is alpha0. Do not let a rejected
  * EV13 alpha1 child inherit that unrelated first-row acceptance. */
 const uint32_t event_tag=w(v->payload+0x23a);
 /* EV3B cut16 owns two independent world-space distortion rows. */
 if (event_tag == 0x00100006u && w(v->payload + 0x10c) == 0x250fu && !v->actor && !v->selector &&
     v->record.bytes[0xbe] == 255 && e && event_owns_row(e, event_tag, v->record)) {
   gh_effect_view est;
   if (!lookup_est(e, 6, 16, &est) && est.bytes && est.size == 16 + 6 * 0x2f0 && w(est.bytes + 4) == 6 &&
       (v->record.bytes == est.bytes + 16 + 3 * 0x2f0 || v->record.bytes == est.bytes + 16 + 4 * 0x2f0)) {
     uint32_t hash = 2166136261u;
     for (size_t i = 0; i < est.size; i++)
       hash = (hash ^ est.bytes[i]) * 16777619u;
     if (hash == 0xd8cecfabu)
       return 1;
   }
 }
 if(((event_tag&0xffffu)==0xd0||event_tag==0x12006fu)&&mixed803_esp_bound(e,v))return 1;
 if(event_tag==0x20001u&&w(v->payload+0x10c)==UINT32_MAX&&!v->actor&&!v->selector&&gh_effect_r702_row_is_bound(e,v->record,2,2))return 1;
 /* ROOM701 original EST1:1 row0 is world ESP07. Its metadata was
  * copied from the cold-hashed live emitter; check storage/serial and
  * the current canonical bank row without hashing in Move/Trans. */
 if (event_tag == 0x10001u && !v->actor && !v->selector && w(v->payload + 0x10c) == UINT32_MAX && e &&
     e->native && e->native->owner == e && v->creator_identity == e->native->identity) {
   const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
   if (at >= base && at - base < 1024u * 0x400u && !((at - base) % 0x400u)) {
     const esp_metadata *m = e->native->esps + (at - base) / 0x400u;
     gh_effect_view est;
     if (m->associated && !m->quiesced && m->r701_wave && m->serial == v->serial && m->type == 7 &&
         !m->actor && !m->selector && m->record.bytes == v->record.bytes &&
         !gh_effect_est_at_00306030(e, 1, 1, &est) && est.bytes && est.size >= 16 + 5 * 0x2f0 &&
         w(est.bytes) == 0x545345u && w(est.bytes + 4) == 5 && v->record.bytes == est.bytes + 16)
       return 1;
   }
 }
 /* EV7A and EV29 issue ESP07 directly on the selected model parts.
  * EV40 and EV5C instead use world space for their end-of-cut flash. */
 if ((event_tag & 65535u) == 6 && w(v->payload + 0x104) == 6 &&
     w(v->payload + 0x10c) == 0x24ffu + (event_tag >> 16) && event_owns_row(e, event_tag, v->record)) {
   const uint32_t source = w(v->record.bytes + 0x2a0);
   const unsigned cut = event_tag >> 16;
   if (((source == 0x21f0000u && (cut == 5 || cut == 7)) ||
        (source == 0x6200000u && (cut == 13 || cut == 14)) || (source == 0x62a0000u && cut == 15) ||
        event_ev03_actor_part_member(e,event_tag,v->record,7)) &&
       !v->selector && gh_effect_event_part_is_bound(v->record, v->actor, NULL))
     return 1;
 }
 if(final_event_world07_bound(e,v))return 1;
 if(ev34_nested_part_row(v->record)&&gh_effect_event_part_is_bound(v->record,v->actor,v->selector)&&event_owns_row(e,event_tag,v->record))return 1;
 /* Both use the recovered ESP07 constructor/Move/Trans. The attached
  * EM6A path proves its captured model and real part; screen distortion
  * proves the registered immutable event row and its original mode. */
 if(w(v->payload+0x104)==6&&w(v->payload+0x10c)==0x24ffu+(event_tag>>16)&&
  ev8a_part(v->record,v->actor,v->selector)&&ev8a_member(e,event_tag,v->record,7))return 1;
 if(gh_effect_em6a_entry_esp_is_bound(e,v))return 1;
 if(projectile_hit_distortion07_bound(e,v))return 1;
 if(event_tag==0x00120006u&&!v->actor&&!v->selector&&
    w(v->payload+0x10c)==0x2511u&&v->record.bytes[0xbe]==0xfcu&&
    w(v->record.bytes+4)==0x00800000u&&!w(v->record.bytes+0x2a0)&&
    event_owns_row(e,event_tag,v->record))return 1;
 if((event_tag&0xffffu)==6&&(event_tag>>16)>=11&&(event_tag>>16)<=15&&
    w(v->record.bytes+0x128)==0xff000100u&&v->record.bytes[0xbe]==0xff&&!w(v->record.bytes+0x2a0))
  return event_ev13_distortion07_bound(e,v);
 if(r406_attack_esp_bound(e,v)||r202_run_esp_bound(e,v)||r203_evade_esp_bound(e,v))return 1;
 const uint32_t tag=w(v->payload+0x23a);
 if (player_hold_count(tag&65535u,tag>>16)) {
   if (w(v->payload + 0x10c) || !gh_effect_player_attachment_esp_is_bound(e, v))
     return 0;
   for(unsigned i=0;i<player_hold_count(tag&65535u,tag>>16);i++)
     if (paired_hold_row(v->record.bytes, tag >> 16, i))
       return 1;
   return 0;
 }
 if(tag==0x00450000u)return !w(v->payload+0x10c)&&gh_effect_player_attachment_esp_is_bound(e,v)&&r203_shield_row(e,v->record);
 if(tag==0x003a0000u)return w(v->payload+0x10c)==UINT32_MAX&&gh_effect_player_attachment_esp_is_bound(e,v)&&r700_em0f64_hold_row(e,v->record);
 if(tag==0x003c0063u)return w(v->payload+0x10c)==UINT32_MAX&&gh_effect_player_attachment_esp_is_bound(e,v)&&r203_hold_row(e,v->record);
 if(tag==0x003d0058u){
  /* 25F690's only distortion row. Reuse 2E9BA0 / 2E9C30 and the
   * existing scene warp using the registered transform's actual group. */
  const uint8_t *r=v->record.bytes;
  return !w(v->payload+0x10c)&&v->target120_known_null&&!w(v->payload+0x120)&&
      gh_effect_devil_esp_is_bound(e,v)&&!r[0xbe]&&w(r)==0x1e3e0010u&&w(r+4)==0x00800000u&&
      w(r+0x13c)==0x41c80000u&&!w(r+0x140)&&w(r+0x144)==0x40200000u&&!w(r+0x150)&&
      w(r+0x16c)==30&&w(r+0x170)==2;
 }
 if(tag==0x000b00a8u||tag==0x001400a8u)
  return !w(v->payload+0x10c)&&em03_sequence_effect_bound(e,v->record,v->actor,v->selector,tag);
 if(tag==0x001900a8u){
  gh_effect_view est;
  return w(v->payload+0x10c)==UINT32_MAX&&gh_effect_player_attachment_esp_is_bound(e,v)&&
     r104_held_impact_row(v->record.bytes,0)&&
     !gh_effect_est_at_00306030(e,0xa8,0x19,&est)&&est.size>=16+6*0x2f0&&
     w(est.bytes+4)==6&&v->record.bytes==est.bytes+16;
 }
 if(tag==0x00380000u){
  gh_effect_view est;
  if(w(v->payload+0x10c)||!gh_effect_player_attachment_esp_is_bound(e,v)||
     !v->actor||v->selector!=v->actor||
     gh_effect_est_at_00306030(e,0,0x38,&est)||!est.bytes||
     est.size<16+7*0x2f0||w(est.bytes+4)!=7)return 0;
  /* SEQ12C6C0's two original CORE38 distortion rows. Allocation already
   * authenticated the canonical PL00 model/part2 and retained that owner. */
  for(unsigned i=0;i<2;++i)if(v->record.bytes==est.bytes+16+i*0x2f0)
   return devil_player_hold_row(v->record.bytes,i);
  return 0;
 }
 if(tag==0x004e0000u){
  gh_effect_view est;
  return v->actor&&v->selector==v->actor&&w(v->payload+0x10c)==5&&
     gh_effect_player_attachment_esp_is_bound(e,v)&&
     !gh_effect_est_at_00306030(e,0,0x4e,&est)&&est.size>=16+15*0x2f0&&
     w(est.bytes+4)==15&&(v->record.bytes==est.bytes+16||v->record.bytes==est.bytes+16+0x2f0);
 }
 if(tag==0x00090000u){
  gh_effect_view est;
  return !v->actor&&!v->selector&&w(v->payload+0x10c)==1&&v->record.bytes[0xbe]==0xfcu&&
    !gh_effect_est_at_00306030(e,0,9,&est)&&est.bytes&&est.size>=16+4*0x2f0&&
    w(est.bytes+4)==4&&(v->record.bytes==est.bytes+16+0x2f0||v->record.bytes==est.bytes+16+2*0x2f0);
 }
 if(tag==0x000f0000u||tag==0x00140000u){
  gh_effect_view est;
  const uint8_t *r=v->record.bytes;
  const unsigned index=tag>>16;
  const unsigned count=index==0xf?2:9;
  /* Original 292E80 and catapult 1B8EC4 use unattached CORE row zero. */
  return !v->actor&&!v->selector&&w(v->payload+0x10c)==UINT32_MAX&&
     w(r)==0x1e3e0010u&&w(r+4)==0x00800000u&&w(r+0xbc)==0x00ff0001u&&
     w(r+0x130)==0x07000001u&&!w(r+0x134)&&
     (index==0xf||(w(r+0x13c)==0x41400000u&&!w(r+0x140)&&
        w(r+0x144)==0x40200000u&&w(r+0x16c)==30&&w(r+0x170)==2))&&
     !gh_effect_est_at_00306030(e,0,index,&est)&&est.size>=16+count*0x2f0&&
     w(est.bytes+4)==count&&r==est.bytes+16;
 }
 if((tag&0xffffu)==6&&e&&e->event_registered_41c&&w(v->payload+0x10c)==(tag>>16)+0x24ffu){
  const uint8_t *row=v->record.bytes;
  /* EV09, EL12 part 24. The companion to the fixed-size warp
   * keeps bit 15 set. Both rows start on frame 26 of this cut. */
  if(tag==0x000f0006u&&w(row)==0x1e3e8010u&&w(row+0x130)==0x07000001u&&
     w(row+0x2a0)==0x06120000u&&row[0xbe]==24&&event_owns_row(e,tag,v->record)&&
     gh_effect_event_part_is_bound(v->record,v->actor,v->selector))return 1;
  if((gh_effect_event_actor_root_is_bound(v->record,v->actor,v->selector)||
      gh_effect_event_part_is_bound(v->record,v->actor,v->selector))&&
     w(row)==0x1e3e0010u&&w(row+0x130)==0x07000001u&&event_owns_row(e,tag,v->record))return 1;
  if(!v->actor&&!v->selector&&w(row)==0x1e3e0010u&&w(row+4)==0x00800000u&&
     w(row+0xbc)==0x00ff0001u&&w(row+0x128)==0xff000000u&&!w(row+0x2a0)&&
     w(row+0x130)==0x07000001u&&!w(row+0x134)&&event_owns_row(e,tag,v->record))return 1;
  static const struct {unsigned index,count,row;uint32_t timing;} ev07[]={
   {9,4,0,0x00010000u},{10,1,0,0x00550054u},{13,7,6,0x004f004eu},
   {14,1,0,0x00830082u},{15,2,0,0x000a0009u}
  };
  const unsigned index=tag>>16;
  const uint8_t *r=v->record.bytes;
  const int attached=index==15;
  if((attached?gh_effect_event_part_is_bound(v->record,v->actor,v->selector):!v->actor&&!v->selector)&&
     w(r)==0x1e3e0010u&&w(r+4)==0x00800000u&&w(r+0xbc)==(attached?0xff0a0001u:0x00ff0001u)&&
     w(r+0x130)==0x07000001u&&!w(r+0x134)){
   for(unsigned i=0;i<sizeof(ev07)/sizeof(*ev07);++i){
    if(index!=ev07[i].index||w(r+0xc0)!=ev07[i].timing)continue;
    gh_effect_view est;
    if(!gh_effect_est_at_00306030(e,6,index,&est)&&est.bytes&&
       est.size>=16+ev07[i].count*0x2f0&&w(est.bytes+4)==ev07[i].count&&
       r==est.bytes+16+ev07[i].row*0x2f0)return 1;
   }
  }
 }
 if(tag==0x00080006u&&e&&e->event_registered_41c&&w(v->payload+0x10c)==0x2507u){
  gh_effect_view est;
  /* EV08 cut 7 attaches its first EST row to EL59 part 0. */
  if(gh_effect_event_part_is_bound(v->record,v->actor,v->selector)&&
     !gh_effect_est_at_00306030(e,6,8,&est)&&est.bytes&&est.size>=16+2*0x2f0&&
     w(est.bytes+4)==2&&v->record.bytes==est.bytes+16)return 1;
 }
 if(tag==0x00080006u||tag==0x00090006u){
  gh_effect_view est;
  const unsigned index=tag>>16,count=index==8?10:6,row=index==8?8:0;
  if(e&&e->event_registered_41c&&gh_effect_event_part_is_bound(v->record,v->actor,v->selector)&&
     !gh_effect_est_at_00306030(e,6,index,&est)&&est.size>=16+count*0x2f0&&
     w(est.bytes+4)==count&&v->record.bytes==est.bytes+16+row*0x2f0)return 1;
 }
 if(tag==0x00030006u){
  gh_effect_view est;
  /* Original EV05 cut 2/frame 242 distortion attaches to EL10 part 2. */
  return e&&e->event_registered_41c&&gh_effect_event_part_is_bound(v->record,v->actor,v->selector)&&
     !gh_effect_est_at_00306030(e,6,3,&est)&&est.size>=16+8*0x2f0&&
     w(est.bytes+4)==8&&v->record.bytes==est.bytes+16+6*0x2f0;
 }
 if(tag==0x00150006u){
  gh_effect_view est;
  const uint8_t *r=v->record.bytes;
  /* EV04 cut20's authored screen distortion is row3 of ten. */
  return e&&e->event_registered_41c&&!v->actor&&!v->selector&&
     w(r)==0x1e3e0010u&&w(r+4)==0x00802000u&&w(r+0xbc)==0xffff0001u&&
     w(r+0xc0)==0x00040003u&&w(r+0x130)==0x07000001u&&!w(r+0x134)&&
     !gh_effect_est_at_00306030(e,6,21,&est)&&est.size>=16+10*0x2f0&&
     w(est.bytes+4)==10&&r==est.bytes+16+3*0x2f0;
 }
 if(tag==0x00060006u||tag==0x00070006u||tag==0x00080006u){
  gh_effect_view est;
  const unsigned index=tag>>16;
  const unsigned row=index==6?0:index==7?2:1;
  const unsigned count=index==6?5:index==7?3:2;
  const uint8_t *r=v->record.bytes;
  /* EV1B distortion is parentless beside the attached ESP00 rows. */
  return e&&e->event_registered_41c&&!v->actor&&!v->selector&&
     w(r)==0x1e3e0010u&&w(r+4)==0x00800000u&&w(r+0xbc)==0x00ff0001u&&
     w(r+0xc0)==(index==6?0x002d002cu:0x00010000u)&&
     w(r+0x130)==0x07000001u&&!w(r+0x134)&&
     !gh_effect_est_at_00306030(e,6,index,&est)&&est.size>=16+count*0x2f0&&
     w(est.bytes+4)==count&&r==est.bytes+16+row*0x2f0;
 }
 if(tag==0x00340058u||tag==0x005c0058u)return gh_effect_em00_attack_esp_is_bound(e,v);
 if(tag==0x003f0058u||((tag&0xffffu)==0x58&&
    street_attack_index(tag>>16)))
  return gh_effect_devil_esp_is_bound(e,v);
 if(tag==0x003b006cu||tag==0x0001006cu||tag==0x00350000u||tag==0x00420000u||tag==0x00270058u||tag==0x00590058u||
    tag==0x005d0058u||tag==0x005f0058u||tag==0x00050058u||tag==0x00170000u||tag==0x00220000u||tag==0x00280000u||tag==0x00190000u||
    tag==0x002e0000u||tag==0x00390000u||tag==0x00240000u)
  return gh_effect_player_attachment_esp_is_bound(e,v);
 if(tag==0x00130006u){
  if(!gh_effect_event_part_is_bound(v->record,v->actor,v->selector))return 0;
 }else if(v->actor||v->selector)return 0;
 switch(tag){
 case 0x00030000u: /* Player impact. */
 case 0x00060058u: /* Original OM364 blast distortion. */
 case 0x00120058u: /* Positioned amplified enemy impact. */
 case 0x000d0006u: /* EV02 cuts 12, 13, 15, 16, 17 and 25. */
 case 0x000e0006u:
 case 0x00100006u:
 case 0x00110006u:
 case 0x00120006u:
 case 0x00130006u:
 case 0x001a0006u:
  break;
 default:
  return 0;
 }
 gh_effect_view est;
 return !gh_effect_est_at_00306030(e,tag&0xffffu,tag>>16,&est)&&
    est.bytes&&est.size>=0x300&&v->record.bytes==est.bytes+16;
}

gh_effect_status gh_effect_create_esp_commit_type7(gh_game_effects *e,unsigned slot,uint32_t serial)
{
 gh_effect_esp_view v;
 if(gh_effect_create_esp_at(e,slot,&v)||v.serial!=serial||v.initialized||
    w(v.payload+0xf0)!=esp_vtable(7)||!v.globals||!v.globals->initialized||
    !gh_effect_esp_type7_record_bound(e,&v))
    return GH_EFFECT_ARGUMENT;
 e->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}
/* Both ambient and cut-local effects call the original 2F3020.
 * EV33 uses camera-relative ESP16 bursts at cuts zero and ten. */
int gh_effect_type16_row_is_bound(gh_game_effects *e,uint32_t tag,uint32_t mode,gh_effect_view row)
{
 const unsigned index=tag>>16;
 if(!e||!row.bytes||row.size!=0x2f0||row.bytes[0x133]!=0x16||row.bytes[0xbe]!=0xff)return 0;
 if(tag==0x10001u&&mode==UINT32_MAX)return gh_effect_r806_row_is_bound(e,row,8)||gh_effect_r806_row_is_bound(e,row,39);
 if(mode==0x24ffu+index&&ev8a_member(e,tag,row,0x16))return 1;
 if(mode==0x24ffu+index&&ev32_member(e,tag,row,0x16))return 1;
 if((tag&0xffffu)==3)
  return mode==0x2200u+index&&gh_effect_ambient_row_is_bound(e,index,row);
 if((tag&0xffffu)!=6||(index!=1&&index!=11)||mode!=0x24ffu+index)return 0;
 gh_effect_view group;
 const unsigned count=index==1?21:3,ordinal=index==1?0:2;
 if(gh_effect_est_at_00306030(e,6,index,&group)||!group.bytes||
    group.size<16u+count*0x2f0u||w(group.bytes+4)!=count||
    row.bytes!=group.bytes+16+ordinal*0x2f0u)return 0;
 return w(row.bytes)==(index==1?0x1e362010u:0x1e3e8010u)&&
    row.bytes[0x18c]==(index==1?50:100)&&!row.bytes[0x128]&&!row.bytes[0x136];
}

/* Original 2F3020 produces r[18C]+1 copies for 2F3090. */
unsigned gh_effect_esp_type16_copies(gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!v||!v->payload||!v->record.bytes||v->type!=0x16||v->payload_size!=0x400||v->record.size!=0x2f0||
    v->actor||v->selector||w(v->payload+0xf0)!=0x44efa0u||
    !gh_effect_type16_row_is_bound(e,w(v->payload+0x23a),w(v->payload+0x10c),v->record))return 0;
 const uint8_t*p=v->payload,*r=v->record.bytes;
 const unsigned count=(unsigned)r[0x18c]+1;
 float raw_size,raw_gain;memcpy(&raw_size,r+0x13c,4);memcpy(&raw_gain,r+0x140,4);
 volatile float size=raw_size+.5f,gain=.7f-raw_gain;
 if(r[0x133]!=0x16||w(p+0x2b0)!=count||!isfinite(size)||!isfinite(gain)||
    memcmp(p+0x2b8,(const void*)&size,4)||memcmp(p+0x2bc,(const void*)&gain,4))return 0;
 return count;
}

int gh_effect_event_ev25_trail_row(gh_effect_view row)
{
 if(!row.bytes||row.size!=0x2f0)return 0;
 uint64_t hash=UINT64_C(14695981039346656037);for(unsigned i=0;i<0x2f0;i++){hash^=row.bytes[i];hash*=UINT64_C(1099511628211);}
 return hash==UINT64_C(0x7a34d8de7f2826fd);
}
int gh_effect_event_ev25_trail_bound(const gh_game_effects*e,gh_effect_view row)
{
 gh_effect_view est;return gh_effect_event_ev25_trail_row(row)&&event_owns_row(e,0x100006u,row)&&
  !gh_effect_est_at_00306030(e,6,16,&est)&&est.bytes&&est.size>=16+11*0x2f0&&w(est.bytes+4)==11&&row.bytes==est.bytes+16+3*0x2f0;
}
int gh_effect_event_ev25_copies15_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||v->type!=0x15||!v->payload||v->payload_size!=0x400||
    v->creator_identity!=e->native->identity)return 0;
 const int el20=ev29_el20_root_copies(v->record,v->actor,v->selector);
 if(!el20&&event_ev25_cut15_row(v->record,v->actor,v->selector)!=10)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 if(!m->associated||m->quiesced||m->serial!=v->serial||m->emitter_serial!=v->emitter_serial||
    m->emitter_slot!=v->emitter_slot||m->parent_emitter!=v->parent_emitter||m->parent_serial!=v->parent_serial||
    m->initialized!=v->initialized||m->record.bytes!=v->record.bytes||m->record.size!=v->record.size||
    m->type!=v->type||m->actor!=v->actor||m->selector!=v->selector||
    !(w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))))return 0;
 const uint32_t tag=w(v->payload+0x23a);
 return tag==(el20?0xe0006u:0x100006u)&&w(v->payload+0x104)==6u&&w(v->payload+0x10c)==0x24ffu+(tag>>16)&&
  event_owns_row(e,tag,v->record)&&
  (gh_effect_event_part_is_bound(v->record,v->actor,v->selector)||gh_effect_event_without_part_is_bound(v->record,v->actor,v->selector));
}
/* Issuance hashes all original CORE0 rows once in select_est. Native
 * metadata carries that certificate into children after emitter retirement. */
static int r501_cannon_owned_row(const gh_game_effects *e, unsigned index, gh_effect_view row)
{
  /* R301 uses ROOM 5. R501 uses CORE 12 and 55. Each slot retains the
   * original tag and a pointer into its own registered effect table. */
  if (!e || (index != 5 && index != 0x12 && index != 0x55) || !row.bytes || row.size != 0x2f0)
    return 0;
  const unsigned count = index == 5 ? 7 : 8;
  gh_effect_view group;
  if (lookup_est(e, index == 5, index, &group) || !group.bytes ||
      group.size < 16 + count * 0x2f0 || w(group.bytes + 4) != count)
    return 0;
  uintptr_t first = (uintptr_t)(group.bytes + 16), at = (uintptr_t)row.bytes;
  return at >= first && at - first < count * 0x2f0 && (at - first) % 0x2f0 == 0;
}
int gh_effect_r501_cannon_emitter_is_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x260 ||
      v->actor || v->selector || v->model || v->part || v->creator_identity != e->native->identity)
    return 0;
  uintptr_t base = (uintptr_t)e->native->emitters, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 256 * 0x260 || (at - base) % 0x260)
    return 0;
  unsigned slot = (unsigned)((at - base) / 0x260);
  const emitter_metadata *m = e->native->slots + slot;
  unsigned index = m->r501_cannon;
  return m->associated && !m->quiesced && m->serial == v->serial && m->initialized == v->initialized &&
         !m->actor && !m->selector && !m->model && !m->provider_model && m->record == v->record.bytes &&
         w(v->payload + 0x18c) == ((index << 16) | (index == 5)) && w(v->payload + 0x110) == UINT32_MAX &&
         (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))) &&
         r501_cannon_owned_row(e, index, v->record);
}
int gh_effect_r501_cannon_esp_is_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      v->actor || v->selector || v->creator_identity != e->native->identity)
    return 0;
  uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 1024 * 0x400 || (at - base) % 0x400)
    return 0;
  unsigned slot = (unsigned)((at - base) / 0x400);
  const esp_metadata *m = e->native->esps + slot;
  unsigned index = m->r501_cannon;
  return m->associated && !m->quiesced && m->serial == v->serial && m->initialized == v->initialized &&
         m->type == v->type && m->record.bytes == v->record.bytes && m->record.size == v->record.size &&
         m->emitter_slot == v->emitter_slot && m->emitter_serial == v->emitter_serial &&
         m->parent_emitter == v->parent_emitter && m->parent_serial == v->parent_serial && !m->actor &&
         !m->selector && w(v->payload + 0x23a) == ((index << 16) | (index == 5)) && w(v->payload + 0x10c) == UINT32_MAX &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))) &&
         r501_cannon_owned_row(e, index, v->record) && v->type == v->record.bytes[0x133];
}

/* Shared birth/Init/Trans proof for the original BD1F linear copy row.
 * Registered-object proof authenticates its complete row hash, native
 * slot/serial,37E factory owner, resource epoch and live metadata. */
int gh_effect_r704_37e_copies15_is_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!v || v->type != 0x15 || !v->payload || v->payload_size != 0x400 || !v->record.bytes ||
      v->record.size != 0x2f0)
    return 0;
  const uint8_t *r = v->record.bytes;
  return w(v->payload + 0x23a) == 0x001f00bdu && w(v->payload + 0x10c) == 8 && !r[0xbe] && r[0xbf] == 255 &&
         w(r + 0x16c) == 1 && !w(r + 0x170) && !w(r + 0x13c) && w(r + 0x18c) == 30 &&
         gh_effect_registered_object_esp_is_bound(e, v);
}
unsigned gh_effect_esp_type15_copies(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(!v||v->type!=0x15||v->payload_size!=0x400||v->record.size!=0x2f0)return 0;
 /* Original2F28E8 adds one for mode0: authored15 means16 copies.
  * AA04 row11 FNV C23A23F4EAF409A1 is already part of the full
  * captured R302 EST proof; retain it across the2504->24EC transition. */
 if (v->payload && w(v->payload + 0x23a) == 0x000400aau && !w(v->payload + 0x10c) &&
     !v->record.bytes[0xbe] && !v->record.bytes[0xbf] && w(v->record.bytes + 0x13c) == 0x3e4ccccdu &&
     !w(v->record.bytes + 0x16c) && !w(v->record.bytes + 0x170) && w(v->record.bytes + 0x18c) == 15 &&
     r302_attack_esp_bound(e, v))
   return 16;
 if(gh_effect_r501_cannon_esp_is_bound(e,v))return w(v->record.bytes+0x18c)+1;
 /* 1CA2D4's37E uses BD1F mode1: exactly30 line copies, not31 ring points. */
 if(gh_effect_r704_37e_copies15_is_bound(e,v))return 30;
 /*All recovered EM65 BD rows use the original mode0 ring or mode1
  *line count. The immutable row hash, slot/serial and live source are
  *authenticated by r704_fx_esp before exposing the authored byte count. */
 if (r704_fx_esp(e, v) && !w(v->payload + 0x10c) && !w(v->record.bytes + 0x13c) &&
     !w(v->record.bytes + 0x170) && !v->record.bytes[0x18d]) {
   const unsigned mode = w(v->record.bytes + 0x16c), copies = v->record.bytes[0x18c];
   if (mode == 0)
     return copies + 1;
   if (mode == 1 && copies && v->record.bytes[0xbf] == 255)
     return copies;
 }

 /*2F28E8 increments copies only for mode0. Authored BD1C mode1
  *retains60 and draws the linear2F2DF8 consumer, not a61-point ring. */
 if (w(v->payload + 0x23a) == 0x001c00bdu && !w(v->payload + 0x10c) && !w(v->record.bytes + 0x13c) &&
     w(v->record.bytes + 0x16c) == 1 && !w(v->record.bytes + 0x170) && w(v->record.bytes + 0x18c) == 60 &&
     v->record.bytes[0xbf] == 255 && r704_fx_esp(e, v))
   return 60;
 if(w(v->payload+0x23a)==0x001c00bdu&&!w(v->payload+0x10c)&&
    !w(v->record.bytes+0x13c)&&!w(v->record.bytes+0x16c)&&!w(v->record.bytes+0x170)&&
    w(v->record.bytes+0x18c)==60&&r704_fx_esp(e,v))return 61;
 if(!w(v->payload+0x10c)&&!w(v->record.bytes+0x13c)&&!w(v->record.bytes+0x16c)&&!w(v->record.bytes+0x170)&&
    (((w(v->payload+0x23a)==0x001100bdu||w(v->payload+0x23a)==0x001200bdu)&&w(v->record.bytes+0x18c)==12)||
     (w(v->payload+0x23a)==0x001400bdu&&w(v->record.bytes+0x18c)==16))&&r704_fx_esp(e,v))return w(v->record.bytes+0x18c)+1;
 if(gh_effect_event_ev25_copies15_bound(e,v))return w(v->record.bytes+0x18c)+1;
 /* Nested EV5B copies retain native issuance independently of emitter
  * retirement or slot reuse. The row helper also authenticates the real
  * signed-2 OM500 target; no substitute event actor or world origin. */
 if (e && e->native && e->native->owner == e && v->creator_identity == e->native->identity &&
     gh_esp14_nested_sprite_is_bound(v->record, v->actor, v->selector) &&
     w(v->payload + 0x23a) == 0x00050006u && w(v->payload + 0x10c) == UINT32_MAX) {
   const uintptr_t base = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
   if (at >= base && at - base < 0x100000 && (at - base) % 0x400 == 0) {
     const unsigned slot = (unsigned)((at - base) / 0x400);
     const esp_metadata *m = e->native->esps + slot;
     if (m->associated && m->serial == v->serial && m->type == 0x15 && m->record.bytes == v->record.bytes &&
         m->record.size == v->record.size && m->actor == v->actor && m->selector == v->selector &&
         m->emitter_slot == v->emitter_slot && m->emitter_serial == v->emitter_serial &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31))))
       return w(v->record.bytes + 0x18c) + 1; /* Authored12/15 =>13/16 copies. */
   }
 }
 if(gh_effect_em6a_entry_esp_is_bound(e,v)||r406_attack_esp_bound(e,v)||r203_evade_esp_bound(e,v))return w(v->record.bytes+0x18c)+1;
 if(late_part_profile(w(v->payload+0x23a))>=3&&late_part_esp_bound(e,v))return w(v->record.bytes+0x18c)+1;
 const uint32_t tag=w(v->payload+0x23a),mode=w(v->payload+0x10c);
 if(tag==0x000100d0u&&!mode&&mixed803_esp_bound(e,v)&&
    r804_world_sparks_row(e,v->record,0))return 13;
 if(tag==0x000300a8u&&mode==UINT32_MAX&&!v->actor&&!v->selector&&
    r104_em03_ground_record(e,v->record,4))return 16;
 if(!gh_effect_player_attachment_esp_is_bound(e,v))return 0;
 const uint8_t *row=v->record.bytes;
 if ((tag==0x002900bdu || tag==0x002a00bdu) && !mode && paired_hold_registered_row(e,v->record,tag>>16))
   return w(row+0x18c)+1;
 if(tag==0x004600d0u&&!mode&&paired_hold_registered_row(e,v->record,0x46))return w(row+0x18c)+1;
 if(tag==0x00450000u&&!mode&&r203_shield_row(e,v->record))return w(row+0x18c)+1;
 if(tag==0x003a0000u&&mode==UINT32_MAX&&r700_em0f64_hold_row(e,v->record))return w(row+0x18c)+1;
 if(tag==0x003c0063u&&mode==UINT32_MAX&&r203_hold_row(e,v->record))return w(row+0x18c)+1;
 if(tag==0x00240000u&&!mode){
  gh_effect_view group;
  if(gh_effect_est_at_00306030(e,0,0x24,&group)||!group.bytes||group.size<16+13*0x2f0||w(group.bytes+4)!=13)return 0;
  for(unsigned i=7;i<=10;i++)
   if(row==group.bytes+16+i*0x2f0&&player_radial_row(row,i))return w(row+0x18c)+1;
  return 0;
 }
 if(tag==0x004e0000u&&mode==5&&player_attack_boost_row(row,9))return 16;
 if(tag==0x00220000u&&mode==UINT32_MAX&&player_heat_activation_row(row,20)&&w(row+0x18c)==15)return 16;
 return mode==UINT32_MAX?r103_boss_throw_sparks(tag,row):0;
}

gh_effect_status gh_effect_create_esp_commit_15(gh_game_effects *e,unsigned slot,uint32_t serial)
{
 gh_effect_esp_view v;
 if(gh_effect_create_esp_at(e,slot,&v)||v.serial!=serial||v.type!=0x15||v.initialized||
    w(v.payload+0xf0)!=esp_vtable(0x15)||!v.globals||!v.globals->initialized||
    !gh_effect_esp_type15_copies(e,&v))
  return GH_EFFECT_ARGUMENT;
 e->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}

/* EV09 EST 13 emits two model effects from EL10. EST 15 emits the
 * screen warp from EL12. Both use ordinary positive-part attachments,
 * with independent child lifetimes and the registered event bank. */
/* All downstream families consume the same canonical issuance proof;
 * no consumer recertifies from the mutable selected event/cut or emitter. */
int gh_effect_ev40_ev5c_issued_child_is_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  return ev40_ev5c_issued_child_bound(e, v);
}

int gh_effect_event_attached_child_is_bound(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(!v||!v->payload||v->payload_size!=0x400||(v->type!=0x12&&v->type!=0x14))return 0;
 if (v->type == 0x12 && w(v->payload + 0x23a) == 0x50006u && w(v->payload + 0x10c) == 0x2504u &&
     ev7b_part(v->record, v->actor, v->selector) && v->record.bytes[0x133] == 0x12 &&
     event_owns_row(e, 0x50006u, v->record)) {
   gh_effect_view est;
   const unsigned index = v->record.bytes[0xbe] == 10 ? 0 : 1;
   return !lookup_est(e, 6, 5, &est) && est.bytes && est.size == 16 + 6 * 0x2f0 && w(est.bytes + 4) == 6 &&
          v->record.bytes == est.bytes + 16 + index * 0x2f0;
 }
 if(v->type==0x14&&v->actor&&!v->selector){
  const uint32_t key=w(v->payload+0x23a),group=key>>16;
  const uint8_t*r=v->record.bytes;
  if((uint16_t)key==6&&w(v->payload+0x10c)==0x24ffu+group&&event_owns_row(e,key,v->record)&&
     w(r)==0x1e3e0010u&&w(r+4)==0x800000u&&w(r+0x128)==0xff000000u&&w(r+0x130)==0x14000001u&&
     !w(r+0x134)&&!w(r+0x18c)&&w(r+0x2a0)==0x06250000u){
   const uint32_t location=w(r+0xbc),time=w(r+0xc0);
   if(group>=8&&group<=10)return gh_effect_event_actor_root_is_bound(v->record,v->actor,NULL)&&
    ((location==0xfffe0214u&&time==0x10000u)||(location==0xfffe0201u&&!time));
   return gh_effect_event_part_is_bound(v->record,v->actor,NULL)&&
    ((group==5&&location==0x201u&&time==60)||(group==14&&location==0xff000214u&&time==0x10000u));
  }
 }
 const uint32_t tag=v->type==0x14?0xd0006u:0xf0006u;
 if(w(v->payload+0x23a)!=tag||w(v->payload+0x10c)!=(0x2500u+(tag>>16)-1)||
    !event_owns_row(e,tag,v->record)||!event_ev09_attached_record(v->record.bytes)||
    !gh_effect_event_part_is_bound(v->record,v->actor,v->selector))return 0;
 const uint8_t *r=v->record.bytes;
 if(v->type==0x14)return w(r+0x130)==0x14000001u&&w(r+0x2a0)==0x06100000u&&
    (r[0xbe]==21||r[0xbe]==25)&&r[0x12e]==5;
 return w(r+0x130)==0x12000001u&&w(r+0x2a0)==0x06120000u&&
    r[0xbe]==24&&w(r+0x18c)==0x10000u;
}

int gh_effect_ev40_ev5c_esp14_scale_is_bound(const gh_game_effects *e, const gh_effect_esp_view *view)
{
  return view && view->type == 0x14 && view->record.bytes && view->record.size == 0x2f0 &&
         view->record.bytes[0x290] == 1 && gh_effect_ev40_ev5c_issued_child_is_bound(e, view);
}

int gh_effect_model_esp_actor_is_bound(const gh_game_effects *e,const gh_effect_esp_view *view)
{
 if(view&&view->type==0x14){const esp_metadata *m=sprite_projectile_esp(e,view);
  if(m&&(m->sprite_projectile==3||m->sprite_projectile==4))return sprite_projectile_esp_bound(e,view,m);}
 if(view&&view->type==0x14&&gh_effect_ev40_ev5c_issued_child_is_bound(e,view))return 1;
 /* OM3B8 original69:9 row2: retain the canonical actor/record certificate
  * for Init, Move, model child teardown and commit through the shared ESP14. */
 if(view&&view->type==0x14&&om3b8_particle_bound(e,view))return 1;
 /* The two arm animations retain the room EST across the lifetime of the
  * model children. The parent emitter slot may have been recycled. */
 if (view && (view->type == 4 || view->type == 0x14) && om359_particle_bound(e, view)) {
   const uint32_t profile = w(view->payload + 0x23a);
   const unsigned index = profile >> 16, part = view->record.bytes[0xbe];
   return index >= 4 && index <= 9 &&
          (view->type == 4 ? part == 5 || (index >= 7 && part == 0) : index <= 6 && !part);
 }
 if(view&&view->type==0x14&&view->payload&&w(view->payload+0x23a)==0x9a0058u&&mixed803_esp_bound(e,view))return 1;
 if(view&&(view->type==4||view->type==0x14)&&r704_fx_esp(e,view))return 1;
 if(view&&view->type==4&&view->payload&&w(view->payload+0x23a)==0x002800bdu&&
    late_part_esp_bound(e,view))return 1;
 return (view&&(view->type==4||view->type==0x14)&&gh_effect_em6a_entry_esp_is_bound(e,view))||(view&&view->type==0x14&&(r203_evade_esp_bound(e,view)||gh_effect_event_attached_child_is_bound(e,view)))||gh_effect_player_attachment_esp_is_bound(e,view)||
        (view&&(view->type==4||(view->type==0x14&&view->payload&&view->payload_size==0x400&&
          w(view->payload+0x23a)==0x00140058u))&&gh_effect_em00_attack_esp_is_bound(e,view));
}

gh_effect_status gh_effect_create_esp_commit_14(gh_game_effects *e,unsigned slot,uint32_t serial){
 gh_effect_esp_view view;
 gh_effect_status status=gh_effect_create_esp_at(e,slot,&view);
 if(status||view.serial!=serial||(view.type!=4&&view.type!=0x14)||view.initialized||
    w(view.payload+0xf0)!=esp_vtable(view.type)||!view.globals||!view.globals->initialized||
    ((view.actor||view.selector)&&!gh_effect_model_esp_actor_is_bound(e,&view)))return GH_EFFECT_ARGUMENT;
 e->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}
/* Entire ISO EST identity, independent of mutable current cut/task. */
static int ev6c_last_est(gh_effect_view est)
{
  if (!est.bytes || est.size != 16 + 6 * 0x2f0 || w(est.bytes + 4) != 6)
    return 0;
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < est.size; i++)
    hash = (hash ^ est.bytes[i]) * 16777619u;
  return hash == 0xe04f4cfbu;
}
int gh_effect_event_ev6c_esp10_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !v || v->type != 0x10 || !v->payload || v->payload_size != 0x400 ||
      w(v->payload + 0x23a) != 0xc0006u || w(v->payload + 0x10c) != 0x250bu ||
      w(v->payload + 0x104) != 6u || !gh_effect_event_part_is_bound(v->record, v->actor, v->selector) ||
      !event_owns_row(e, 0xc0006u, v->record))
    return 0;
  gh_effect_view est;
  if (gh_effect_est_at_00306030(e, 6, 12, &est) || !ev6c_last_est(est))
    return 0;
  for (unsigned i = 1; i < 6; i++)
    if (i != 3 && v->record.bytes == est.bytes + 16 + i * 0x2f0)
      return 1;
  return 0;
}
/* EV6B's three original one-shot world ESP10 explosions share the
 * same group1 constructors; preserve complete per-cut resource identity. */
static int ev6b_world10_burst_est(unsigned index, gh_effect_view est)
{
  unsigned count;
  uint32_t expected;
  if (index == 3) {
    count = 8;
    expected = 0xbcd39d0cu;
  } else if (index == 5) {
    count = 8;
    expected = 0xff7e980cu;
  } else if (index == 9) {
    count = 10;
    expected = 0x90f1e4dbu;
  } else
    return 0;
  if (!est.bytes || est.size != 16 + count * 0x2f0 || w(est.bytes + 4) != count)
    return 0;
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < est.size; i++)
    hash = (hash ^ est.bytes[i]) * 16777619u;
  return hash == expected;
}
/*2EFFF0 copies its EFF_PARAM world scale to every actual group1
 * child. Full mounted EV6B group identity is shared with the parent;
 * this grants no unrelated event-bank or actorless scale domain. */
static int ev6b_world10_child_record_bound(const gh_game_effects *e, const uint8_t *p, gh_effect_view row)
{
  if (!e || !p || !row.bytes || row.size != 0x2f0 || w(p + 0xf0) != 0x44fd58u ||
      w(p + 0x110) != UINT32_MAX || w(p + 0x1e8) != 6u || w(row.bytes + 0x134) != 0x10000u)
    return 0;
  const uint32_t tag = w(p + 0x18c);
  const unsigned index = tag >> 16;
  gh_effect_view est;
  return (tag & 65535u) == 6u && !gh_effect_est_at_00306030(e, 6, index, &est) &&
         (ev6b_world10_burst_est(index,est)||ev5d_world10_burst_est(index,est))&&event_owns_row(e,tag,row);
}
int gh_effect_ev6b_world10_child_scale_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !v || v->creator != e || !v->initialized || !v->serial || !v->payload ||
      v->payload_size != 0x260 || v->actor || v->selector || v->model || v->part ||
      !emitter_creator_record(v))
    return 0;
  return ev6b_world10_child_record_bound(e, v->payload, v->record);
}
int gh_effect_event_world_esp10_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
  if (e && v && v->type == 0x10 && v->payload && v->payload_size == 0x400 && !v->actor && !v->selector &&
      w(v->payload + 0x104) == 6u) {
    const uint32_t tag = w(v->payload + 0x23a);
    const unsigned index = tag >> 16;
    gh_effect_view est;
    if ((tag & 65535u) == 6 && w(v->payload + 0x10c) == 0x24ffu + index && e->event_data.size == 0x4ea0 &&
        event_owns_row(e, tag, v->record) && !gh_effect_est_at_00306030(e, 6, index, &est) &&
        ev5d_world10_burst_est(index, est) && v->record.size == 0x2f0 &&
        v->record.bytes == est.bytes + est.size - 0x2f0)
      return 1;
    if ((tag & 65535u) == 6 && w(v->payload + 0x10c) == 0x24ffu + index &&
        !gh_effect_est_at_00306030(e, 6, index, &est) && ev6b_world10_burst_est(index, est) &&
        event_owns_row(e, tag, v->record) &&
        v->record.bytes == est.bytes + 16 + (index == 9 ? 0u : 1u) * 0x2f0)
      return 1;
  }

 if(!e||!v||v->type!=0x10||!v->payload||v->payload_size!=0x400||v->actor||v->selector||
   !v->record.bytes||v->record.size!=0x2f0||w(v->payload+0x23a)!=0xe0006u||w(v->payload+0x10c)!=0x250du)return 0;
 gh_effect_view est;const uint8_t*r=v->record.bytes;
 return !gh_effect_est_at_00306030(e,6,14,&est)&&est.bytes&&((w(est.bytes+4)==47&&est.size==16+47*0x2f0&&r==est.bytes+16+8*0x2f0&&w(r)==0x1efe8010u)||
   (w(est.bytes+4)==29&&est.size==16+29*0x2f0&&r==est.bytes+16+3*0x2f0&&w(r)==0x1e3e0010u))&&
  event_owns_row(e,0xe0006u,v->record)&&
  w(r+4)==0x800000u&&w(r+0xbc)==0xff0001u&&w(r+0xc0)==0x10000u&&
  w(r+0x128)==0xff000000u&&w(r+0x130)==0x10000001u&&!w(r+0x134)&&!w(r+0x2a0);
}
gh_effect_status gh_effect_create_esp_commit_10(gh_game_effects *e,unsigned slot,uint32_t serial)
{
 gh_effect_esp_view view;
 gh_effect_status status=gh_effect_create_esp_at(e,slot,&view);
 gh_effect_view est;
 const int r704=!status&&view.type==0x10&&view.payload&&
    w(view.payload+0x23a)==0x001100bdu&&r704_fx_esp(e,&view);
 /* R002 and R202 share the part-29 ESP10 in room bank 1. REL5288
  * selects mode 2 in EV07 and mode 0 for the same row in EV09/10/11. */
 if(status||view.serial!=serial||view.type!=0x10||view.initialized||
    w(view.payload+0xf0)!=esp_vtable(0x10)||!view.globals||!view.globals->initialized||
    (!r704&&!gh_effect_event_part_is_bound(view.record,view.actor,view.selector)&&!gh_effect_event_world_esp10_bound(e,&view)))
  return GH_EFFECT_ARGUMENT;
 if(gh_effect_event_ev6c_esp10_bound(e,&view)||r704||gh_effect_event_world_esp10_bound(e,&view)){e->native->esps[slot].initialized=1;return GH_EFFECT_OK;}
 const uint32_t tag=w(view.payload+0x23a);
 const uint32_t mode=w(view.payload+0x10c);
 unsigned count;
 /* EV22 keeps the same EL10 attachment at index one, after its trail. */
 if(tag==0x00070006u&&mode==0x2506u&&!gh_effect_est_at_00306030(e,6,7,&est)&&est.bytes&&
    est.size==16+5*0x2f0&&w(est.bytes+4)==5&&view.record.bytes==est.bytes+16+0x2f0&&
    w(view.record.bytes+0x2a0)==0x6100000){
  e->native->esps[slot].initialized=1;
  return GH_EFFECT_OK;
 }
 if(tag==0xb0006u&&mode==0x250au&&!gh_effect_est_at_00306030(e,6,11,&est)&&est.bytes&&
    est.size==16+24*0x2f0&&w(est.bytes+4)==24&&w(view.record.bytes+0x2a0)==0x2600000u&&
    (view.record.bytes==est.bytes+16+21*0x2f0||view.record.bytes==est.bytes+16+22*0x2f0||view.record.bytes==est.bytes+16+23*0x2f0)){
  e->native->esps[slot].initialized=1;return GH_EFFECT_OK;
 }
 if(tag==0x000d0006u&&mode==0x250cu)count=7;
 else if(tag==0x00070006u&&mode==0x2506u)count=8;
 else if((tag==0x00020001u&&(mode==2u||!mode))||(tag==0x00010001u&&!mode))count=4;
 else return GH_EFFECT_ARGUMENT;
 if(gh_effect_est_at_00306030(e,tag&0xffffu,tag>>16,&est)||!est.bytes||est.size<16+count*0x2f0||
    w(est.bytes+4)!=count||view.record.bytes!=est.bytes+16)
  return GH_EFFECT_ARGUMENT;
 e->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}
/* A registered parentless world warp keeps its original source/descriptor
 * through emitter unlink. It is not the attached EV09 EL12 producer. */
int gh_effect_event_ev14_el5a_esp_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||v->type||!v->payload||v->payload_size!=0x400||
    !gh_effect_event_ev14_el5a_row(v->record)||v->creator_identity!=e->native->identity)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 if(!m->associated||m->quiesced||m->serial!=v->serial||m->emitter_serial!=v->emitter_serial||
    m->emitter_slot!=v->emitter_slot||m->parent_emitter!=v->parent_emitter||m->parent_serial!=v->parent_serial||
    m->initialized!=v->initialized||m->record.bytes!=v->record.bytes||m->record.size!=v->record.size||
    m->type!=v->type||m->actor!=v->actor||m->selector!=v->selector||
    !(w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))))return 0;
 const uint32_t tag=w(v->payload+0x23a);
 return w(v->payload+0x104)==6u&&w(v->payload+0x10c)==0x24ffu+(tag>>16)&&
  event_owns_row(e,tag,v->record)&&
  (gh_effect_event_part_is_bound(v->record,v->actor,v->selector)||gh_effect_event_without_part_is_bound(v->record,v->actor,v->selector));
}

int gh_effect_event_ev14_warp_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||v->type!=0x12||!v->payload||v->payload_size!=0x400||
    v->actor||v->selector||v->retired_actor.valid||v->creator_identity!=e->native->identity)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 if(!m->associated||m->quiesced||m->serial!=v->serial||m->emitter_serial!=v->emitter_serial||
    m->emitter_slot!=v->emitter_slot||m->parent_emitter!=v->parent_emitter||m->parent_serial!=v->parent_serial||
    m->initialized!=v->initialized||m->record.bytes!=v->record.bytes||m->record.size!=v->record.size||
    m->type!=v->type||m->actor||m->selector||
    !(w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))))return 0;
 const uint32_t tag=w(v->payload+0x23a);
 return w(v->payload+0x104)==6u&&w(v->payload+0xf0)==0x44eb70u&&
    gh_effect_event_curve_bound(e,tag,w(v->payload+0x10c),v->record)&&event_ev14_warp_row(tag,v->record);
}

gh_effect_status gh_effect_create_esp_commit_12(gh_game_effects*e,unsigned slot,uint32_t serial){
 gh_effect_esp_view view;
 gh_effect_status status=gh_effect_create_esp_at(e,slot,&view);
 if(status||view.serial!=serial||view.type!=0x12||view.initialized||
    w(view.payload+0xf0)!=esp_vtable(0x12)||!view.globals||!view.globals->initialized||
    ((view.actor||view.selector||view.parent_emitter!=-1)&&
     !gh_effect_attack_esp_is_bound(e,&view)&&!gh_effect_knockdown_esp_is_bound(e,&view)&&!gh_effect_player_attachment_esp_is_bound(e,&view)&&!gh_effect_devil_esp_is_bound(e,&view)&&
     !gh_effect_event_attached_child_is_bound(e,&view)&&!gh_effect_event_ev14_warp_bound(e,&view)))return GH_EFFECT_ARGUMENT;
 e->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}
gh_effect_status gh_effect_create_esp_abort_native(gh_game_effects*e,unsigned slot,uint32_t serial){return abort_esp_native(e,slot,serial,1);}

gh_effect_status gh_effect_create_bind_frame_actors(gh_game_effects*e,gh_game_scene_tables*actors){if(!e||!e->native||e->native->owner!=e||!actors)return GH_EFFECT_ARGUMENT;if(e->native->frame_actors&&e->native->frame_actors!=actors)return GH_EFFECT_ARGUMENT;e->native->frame_actors=actors;return GH_EFFECT_OK;}
gh_effect_status gh_effect_create_esp_commit_13(gh_game_effects*e,unsigned slot,uint32_t serial){
 gh_effect_esp_view view;
 gh_effect_status status=gh_effect_create_esp_at(e,slot,&view);
 if(status||view.serial!=serial||view.type!=0x13||view.initialized||
    w(view.payload+0xf0)!=esp_vtable(0x13)||!view.globals||!view.globals->initialized||
    ((view.actor||view.selector)&&!((w(view.payload+0x23a)&0xffffu)==0xd0&&mixed803_esp_bound(e,&view))))
    return GH_EFFECT_ARGUMENT;
 e->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}
/* Original ESP18 has the same shake Init for every canonical event row.
 * Authenticate the actual allocated ESP and its registered cut record; a
 * matching copied descriptor or guest tag alone is not a producer. */
int gh_effect_event_shake18_is_bound(const gh_game_effects*e,const gh_effect_esp_view*v)
{
 if(!e||!e->native||e->native->owner!=e||!v||!v->payload||v->payload_size!=0x400||
    v->type!=0x18||v->record.size!=0x2f0||!v->record.bytes||v->creator_identity!=e->native->identity)return 0;
 const uintptr_t base=(uintptr_t)e->native->esp,at=(uintptr_t)v->payload;
 if(at<base||at-base>=1024u*0x400u||(at-base)%0x400u)return 0;
 const unsigned slot=(unsigned)((at-base)/0x400u);const esp_metadata*m=e->native->esps+slot;
 if(!m->associated||m->quiesced||m->serial!=v->serial||m->emitter_serial!=v->emitter_serial||
    m->emitter_slot!=v->emitter_slot||m->record.bytes!=v->record.bytes||m->record.size!=v->record.size||
    m->type!=v->type||m->actor!=v->actor||m->selector!=v->selector||
    !(w(e->native->esp+0x100000+(slot>>5)*4)&(UINT32_C(0x80000000)>>(slot&31))))return 0;
 const uint8_t*r=v->record.bytes;const uint32_t tag=w(v->payload+0x23a);
 if(!event_owns_row(e,tag,v->record)||w(v->payload+0x104)!=6u||
    w(v->payload+0x10c)!=0x24ffu+(tag>>16)||w(r)!=0x1e3e0010u||w(r+4)!=0x00800000u||
    r[0x128]||r[0x133]!=0x18||r[0x136]||w(r+0x130)!=0x18000001u||
    (int8_t)r[0x18c]<-1||(int8_t)r[0x18d]<-1)return 0;
 return ((int8_t)r[0xbe]==-1&&!v->actor&&!v->selector)||
    ((int8_t)r[0xbe]>=0&&gh_effect_event_part_is_bound(v->record,v->actor,v->selector));
}

gh_effect_status gh_effect_create_esp_commit_18(gh_game_effects*e,unsigned slot,uint32_t serial){
 gh_effect_esp_view view;
 gh_effect_status status=gh_effect_create_esp_at(e,slot,&view);
 if(status||view.serial!=serial||view.type!=0x18||view.initialized||
    w(view.payload+0xf0)!=esp_vtable(0x18)||!view.globals||!view.globals->initialized||
    ((view.actor||view.selector)&&!gh_effect_player_attachment_esp_is_bound(e,&view)&&!gh_effect_weapon_esp_is_bound(e,&view)&&
     !gh_effect_em00_attack_esp_is_bound(e,&view)&&!((gh_effect_em03_esp_is_bound(e,&view)||(gh_effect_r500_drinking_esp_is_bound(e,&view)||gh_effect_em6a_entry_esp_is_bound(e,&view)))||gh_effect_registered_object_esp_is_bound(e,&view)||gh_effect_event_shake18_is_bound(e,&view))))return GH_EFFECT_ARGUMENT;
 e->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}
gh_effect_status gh_effect_create_esp_commit_1a(gh_game_effects *e,unsigned slot,uint32_t serial)
{
 gh_effect_esp_view v;
 gh_effect_status status=gh_effect_create_esp_at(e,slot,&v);
 if(status||v.serial!=serial||v.type!=0x1a||v.initialized||
    w(v.payload+0xf0)!=0x44f270u||!v.globals||!v.globals->initialized||!v.scene_actors)
  return GH_EFFECT_ARGUMENT;
 if((v.actor||v.selector)&&
    !gh_esp14_nested_sprite_is_bound(v.record,v.actor,v.selector)&&
    !gh_effect_event_part_is_bound(v.record,v.actor,v.selector)&&
    !gh_effect_attack_esp_is_bound(e,&v)&&!gh_effect_knockdown_esp_is_bound(e,&v)&&
    !gh_effect_player_attachment_esp_is_bound(e,&v)&&!gh_effect_devil_esp_is_bound(e,&v)&&
    !((gh_effect_em03_esp_is_bound(e,&v)||(gh_effect_r500_drinking_esp_is_bound(e,&v)||gh_effect_em6a_entry_esp_is_bound(e,&v)))||gh_effect_registered_object_esp_is_bound(e,&v)))
  return GH_EFFECT_ARGUMENT;
 e->native->esps[slot].initialized=1;
 return GH_EFFECT_OK;
}
gh_effect_status gh_effect_create_esp_attach_emitter_002b5d58(gh_game_effects*e,unsigned slot,uint32_t serial,unsigned parent,uint32_t parent_serial){
 gh_effect_esp_view v;gh_effect_status status=gh_effect_create_esp_at(e,slot,&v);if(status||v.serial!=serial)return GH_EFFECT_ARGUMENT;esp_metadata*m=&e->native->esps[slot];
 if(m->parent_emitter>=0){gh_effect_emitter_view existing;if(gh_effect_create_emitter_at(e,(unsigned)m->parent_emitter,&existing)||existing.serial!=m->parent_serial)return GH_EFFECT_ARGUMENT;return GH_EFFECT_OK;}
 gh_effect_emitter_view p;if(gh_effect_create_emitter_at(e,parent,&p)||p.serial!=parent_serial)return GH_EFFECT_ARGUMENT;if(m->previous!=-1||m->next!=-1||w(v.payload+4)||w(v.payload+0xc)||w(v.payload+0x10)||w(p.payload+8))return GH_EFFECT_UNSUPPORTED;
 int32_t previous=-1,current=p.first_esp_child;unsigned walked=0;while(current!=-1){if(current<0||current>=1024||++walked>1024)return GH_EFFECT_ARGUMENT;gh_effect_esp_view child;if(gh_effect_create_esp_at(e,(unsigned)current,&child)||child.parent_emitter!=(int32_t)parent||child.parent_serial!=parent_serial||child.previous!=previous)return GH_EFFECT_ARGUMENT;previous=current;current=child.next;}
 m->parent_emitter=(int32_t)parent;m->parent_serial=parent_serial;m->previous=previous;m->next=-1;if(previous==-1)e->native->slots[parent].first_esp_child=(int32_t)slot;else e->native->esps[previous].next=(int32_t)slot;return GH_EFFECT_OK;
}
gh_effect_status gh_effect_create_esp_unlink_002b5ec0(gh_game_effects*e,unsigned slot,uint32_t serial){
 gh_effect_esp_view v;gh_effect_status status=gh_effect_create_esp_at(e,slot,&v);if(status||v.serial!=serial)return GH_EFFECT_ARGUMENT;if(v.parent_emitter<0)return GH_EFFECT_OK;gh_effect_emitter_view p;if(gh_effect_create_emitter_at(e,(unsigned)v.parent_emitter,&p)||p.serial!=v.parent_serial)return GH_EFFECT_ARGUMENT;
 if(v.previous< -1||v.next< -1||v.previous>=1024||v.next>=1024)return GH_EFFECT_ARGUMENT;if(v.previous==-1){if(p.first_esp_child!=(int32_t)slot)return GH_EFFECT_ARGUMENT;}else {gh_effect_esp_view previous;if(gh_effect_create_esp_at(e,(unsigned)v.previous,&previous)||previous.next!=(int32_t)slot||previous.parent_emitter!=v.parent_emitter||previous.parent_serial!=v.parent_serial)return GH_EFFECT_ARGUMENT;}
 if(v.next>=0){gh_effect_esp_view next;if(gh_effect_create_esp_at(e,(unsigned)v.next,&next)||next.previous!=(int32_t)slot||next.parent_emitter!=v.parent_emitter||next.parent_serial!=v.parent_serial)return GH_EFFECT_ARGUMENT;e->native->esps[v.next].previous=v.previous;}
 if(v.previous==-1)e->native->slots[v.parent_emitter].first_esp_child=v.next;else e->native->esps[v.previous].next=v.next;esp_metadata*m=&e->native->esps[slot];m->parent_emitter=m->previous=m->next=-1;m->parent_serial=0;return GH_EFFECT_OK;
}

/* EV09 cut 5, EST 6, rows 0/1. EL3B and EL30 use the same short
 * spring chain attached to part 4. Each link has a finite travel limit. */
static int event_short_chain(const gh_game_effects *e,const gh_effect_esp_view *v)
{
 if(!v||v->type!=0x1f||!v->payload||v->payload_size!=0x400||
    !v->record.bytes||
    !gh_effect_event_part_is_bound(v->record,v->actor,v->selector))return 0;
 const uint8_t *r=v->record.bytes;
 const uint32_t actor=w(r+0x2a0);
 const uint32_t tag = w(v->payload + 0x23a);
 const int ev09 = tag == 0x60006u && (actor == 0x063b0000u || actor == 0x06300000u) &&
                  event_owns_row(e, tag, v->record) && event_ev09_attached_record(r);
 return (ev09 || ev6c_trail(e, tag, v->record, 0x1f)) && w(r) == 0x1e0e8010u && w(r + 4) == 0x00800000u &&
        w(r + 0xbc) == 0xff040001u && w(r + 0x130) == 0x1f000001u && w(r + 0x18c) == 0x400 &&
        !w(r + 0x190) && !w(r + 0x194) && w(r + 0x13c) == 0x3d23d70au && w(r + 0x140) == 0x3dcccccdu &&
        w(r + 0x144) == 0x3e4ccccdu && !w(r + 0x148) && w(r + 0x14c) == 0xbc23d70au && !w(r + 0x150);
}

#include "game_effect_trails.inc"

/* EV25 cut0B/frame58 erases the same EL15 SetEffect1:3/mode2.
 * Room bank1 remains registered independently of the event cut bank6. */
int gh_effect_r602_room1_erase_bound(gh_game_effects *e,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 const unsigned ordinal=r602_room1_shape(row,actor,selector);
 gh_effect_view group;
 return ordinal&&selector==actor&&!lookup_est(e,1,1,&group)&&group.bytes&&
  group.size>=16+7*0x2f0&&w(group.bytes+4)==7&&row.bytes==group.bytes+16+(ordinal-1)*0x2f0;
}
int gh_effect_el15_erase_bound(gh_game_effects *e,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(!e||!actor||selector!=actor||!event_el15_room_row(row,actor,selector))return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(e,1,3,&est)||!est.bytes||est.size<16+7*0x2f0||w(est.bytes+4)!=7)return 0;
 for(unsigned i=0;i<7;i++)if(row.bytes==est.bytes+16+i*0x2f0)return 1;
 return 0;
}

/* The EV07 erasure key releases mode 2 from the same EL10 attachment.
 * The identical row layout in a different room bank is a different effect. */
int gh_effect_el10_erase_bound(gh_game_effects *e,gh_effect_view row,
 const gh_title_player_view *actor,const gh_title_player_view *selector)
{
 if(!e||!e->event_registered_41c||!actor||selector!=actor||
    !gh_effect_event_part_is_bound(row,actor,selector)||
    row.bytes[0xbe]!=29||w(row.bytes+0x2a0)!=0x06100000u)return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(e,1,2,&est)||!est.bytes||est.size<16+4*0x2f0||w(est.bytes+4)!=4)return 0;
 const uint8_t *first=est.bytes+16;
 return row.bytes==first||row.bytes==first+2*0x2f0||row.bytes==first+3*0x2f0;
}

gh_effect_status gh_effect_create_esp_pause_002fbe50(gh_game_effects*e,unsigned slot,uint32_t serial,uint32_t*f){if(!f)return GH_EFFECT_ARGUMENT;*f=0;gh_effect_esp_view v;gh_effect_status status=gh_effect_create_esp_at(e,slot,&v);if(status||v.serial!=serial||!v.initialized)return GH_EFFECT_ARGUMENT;if(!esp_vtable(v.type)||((v.actor||v.selector)&&!(w(v.payload+0x23a)==0x00020001u&&w(v.payload+0x10c)==2&&gh_effect_el10_erase_bound(e,v.record,v.actor,v.selector))&&!sprite_binding(v.record,v.actor,v.selector)&&!gh_effect_r200_catapult_part_is_bound(v.record,v.actor,v.selector)&&!gh_effect_attack_esp_is_bound(e,&v)&&!gh_effect_knockdown_esp_is_bound(e,&v)&&!gh_effect_player_attachment_esp_is_bound(e,&v)&&!gh_effect_devil_esp_is_bound(e,&v)&&!gh_effect_enemy_light_esp_is_bound(e,&v)&&(!gh_effect_emad_esp_is_bound(e,&v)&&!((gh_effect_em03_esp_is_bound(e,&v)||(gh_effect_r500_drinking_esp_is_bound(e,&v)||gh_effect_em6a_entry_esp_is_bound(e,&v)))||gh_effect_registered_object_esp_is_bound(e,&v))))){*f=0x2fbe50;return GH_EFFECT_UNSUPPORTED;}
 /* Supported constructors create no ESPchildren and the only supportedattach
  * API accepts emitterparents. Unknown rawchild/parent tokens remainstrict. */
 if(w(v.payload+4)||w(v.payload+8)||w(v.payload+0xc)||w(v.payload+0x10)){*f=0x2b5cf0;return GH_EFFECT_UNSUPPORTED;}status=gh_effect_create_esp_unlink_002b5ec0(e,slot,serial);if(status){*f=0x2b5ec0;return status;}unsigned off=(slot>>5)*4;uint32_t bit=UINT32_C(0x80000000)>>(slot&31);ww(e->native->esp+0x100080+off,w(e->native->esp+0x100080+off)|bit);return GH_EFFECT_OK;}
gh_effect_status gh_effect_create_esp_destroy_hidden_native(gh_game_effects*e,unsigned slot,uint32_t serial,uint32_t*f){if(!f)return GH_EFFECT_ARGUMENT;*f=0;gh_effect_esp_view v;gh_effect_status status=gh_effect_create_esp_at(e,slot,&v);if(status||v.serial!=serial||!v.initialized)return GH_EFFECT_ARGUMENT;unsigned off=(slot>>5)*4;uint32_t bit=UINT32_C(0x80000000)>>(slot&31);if(!(w(e->native->esp+0x100100+off)&bit))return GH_EFFECT_ARGUMENT;if(v.type==4||v.type==0x14){*f=v.type==4?0x2e6368:0x2f27e8;return GH_EFFECT_UNSUPPORTED;}if(!esp_vtable(v.type)||((v.actor||v.selector)&&!sprite_binding(v.record,v.actor,v.selector)&&!gh_effect_r200_catapult_part_is_bound(v.record,v.actor,v.selector)&&!gh_effect_attack_esp_is_bound(e,&v)&&!gh_effect_knockdown_esp_is_bound(e,&v)&&!gh_effect_player_attachment_esp_is_bound(e,&v)&&!gh_effect_devil_esp_is_bound(e,&v)&&!gh_effect_enemy_light_esp_is_bound(e,&v)&&(!gh_effect_emad_esp_is_bound(e,&v)&&!((gh_effect_em03_esp_is_bound(e,&v)||(gh_effect_r500_drinking_esp_is_bound(e,&v)||gh_effect_em6a_entry_esp_is_bound(e,&v)))||gh_effect_registered_object_esp_is_bound(e,&v))))||v.parent_emitter!=-1||v.previous!=-1||v.next!=-1||w(v.payload+4)||w(v.payload+8)||w(v.payload+0xc)||w(v.payload+0x10)){*f=0x2fbe28;return GH_EFFECT_UNSUPPORTED;}if(w(v.payload+0xf0)!=esp_vtable(v.type)){*f=0x2fbe28;return GH_EFFECT_UNSUPPORTED;}
 if((v.type==3||v.type==9||v.type==0x1f||v.type==0x20||v.type==0x24||v.type==0x25)&&release_trail(e->native->esps+slot)){
  *f=v.type==3?0x2e3500:0x2ebc50;return GH_EFFECT_ARGUMENT;
 }
 if(v.type==5&&(!v.globals||!v.actor||gh_game_world_light_remove_owned_002d9158(
      v.globals->world_light,(uint16_t)(w(v.payload+0x2b0)>>16),v.actor->bytes))){
  *f=0x2d9158;return GH_EFFECT_UNSUPPORTED;
 }
 /* Actualvirtual dtor(flags2): concreteVT ->44FAD0 ->44B310; bit1clear
  * means original30F5A0 is not called. Caller clearsactive onlyafterreturn. */
 ww(v.payload+0xf0,0x44fad0u);ww(v.payload+0xf0,0x44b310u);e->native->esps[slot].associated=0;return GH_EFFECT_OK;}

gh_effect_status gh_effect_create_esp_check_hidden_14(gh_game_effects *e,unsigned slot,uint32_t serial){
 gh_effect_esp_view v;
 if(gh_effect_create_esp_at(e,slot,&v)||v.serial!=serial||!v.initialized||(v.type!=4&&v.type!=0x14))
  return GH_EFFECT_ARGUMENT;
 unsigned off=(slot>>5)*4;
 uint32_t mask=UINT32_C(0x80000000)>>(slot&31);
 if(!(w(e->native->esp+0x100100+off)&mask))return GH_EFFECT_ARGUMENT;
 if(((v.actor||v.selector)&&!gh_effect_model_esp_actor_is_bound(e,&v))||
    v.parent_emitter!=-1||v.previous!=-1||v.next!=-1||
    w(v.payload+4)||w(v.payload+8)||w(v.payload+0xc)||w(v.payload+0x10)||
    w(v.payload+0xf0)!=esp_vtable(v.type))return GH_EFFECT_UNSUPPORTED;
 return GH_EFFECT_OK;
}
gh_effect_status gh_effect_create_esp_finish_hidden_14(gh_esp14_instance *owner,uint32_t *frontier){
 if(!frontier)return GH_EFFECT_ARGUMENT;
 *frontier=0x2fbe28;
 if(!owner||!owner->child_delete_requested||!owner->child.object.ready||
    (w(owner->child.object.view.bytes+0x250)&0x80000002u)!=0x80000002u)return GH_EFFECT_ARGUMENT;
 gh_effect_status status=gh_effect_create_esp_check_hidden_14(owner->effects,owner->slot,owner->serial);
 if(status)return status;
 struct gh_effect_native *n=owner->effects->native;
 uint8_t *payload=n->esp+(size_t)owner->slot*0x400;
 /* 2FBE28 ->2FBDD8(flags2), neither calls operator delete. */
 ww(payload+0xf0,0x44fad0u);
 ww(payload+0xf0,0x44b310u);
 n->esps[owner->slot].associated=0;
 *frontier=0;
 return GH_EFFECT_OK;
}

static int attaches_actor(const gh_title_player_view *actor,const gh_title_player_view *selector,
 const gh_title_player_view *owner)
{
 return (actor&&actor->bytes==owner->bytes)||(selector&&selector->bytes==owner->bytes);
}

/* 305B90 stops CORE00:13 before State5 retires its runtime catapult.
 * Keep the real factory/model and exact original EST row until all paused
 * children have been checked. No guest emitter or particle is freed here. */
static int stopped_catapult_emitter(const gh_game_effects *effects,
 const gh_effect_emitter_view *v)
{
 if(!v||!v->initialized||!v->model||!v->model->ready||
    v->model->native_identity!=v->model||!v->model->work||v->model->work->room!=0x200||
    !v->model->pools||!v->model->pools->initialized||!v->model->pools->objects||
    v->model->pools->object_slots>v->model->pools->object_capacity||
    !gh_effect_r200_catapult_part_is_bound(v->record,v->actor,v->selector)||
    w(v->actor->bytes+0x214)!=0x428c20||v->model->root.bytes!=v->actor->bytes||
    !v->model->part_count||v->part!=v->model->parts||!v->part->handle||
    w(v->payload+0xf0)!=0x44fd58||w(v->payload+0x110)||
    w(v->payload+0x18c)!=0x00130000u)return 0;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(effects,0,0x13,&est)||est.size<16+3*0x2f0||w(est.bytes+4)!=3)
  return 0;
 unsigned row=0;
 for(;row<3;row++)if(v->record.bytes==est.bytes+16+row*0x2f0)break;
 if(row==3)return 0;
 const gh_actor_part *part=NULL;
 if(gh_actor_model_part_at(v->model,0,&part)||part!=v->part)return 0;
 const gh_room_pools *pools=v->model->pools;
 for(size_t i=0;i<pools->object_slots;i++){
  const gh_room_object_binding *binding=pools->objects+i;
  if(binding->kind!=GH_ROOM_OBJECT_OM||!binding->owner||!binding->object)continue;
  const gh_om_factory *factory=binding->owner;
  const gh_om_object *object=binding->object;
  if(!factory->bound||factory->bindings.pools!=pools||factory->bindings.work!=v->model->work||
     !object->runtime_created||object->runtime_kind!=0x3bd||object->runtime_resource_id!=0xffff||
     object->source.bytes||object->stage!=4||!object->registered||!object->acquired||
     object->handle!=binding->handle||!object->resource_manager||
     (v->actor!=&object->view&&v->actor!=&v->model->root)||
     object->resource.kind!=0x3bd||!object->resource.bytes||!object->resource.file_extent_known||
     !object->resource.file_extent||object->resource.file_extent>object->resource.size||
     gh_game_objects_validate_source(object->resource_manager,&object->resource.source,
       object->resource.bytes,object->resource.file_extent))continue;
  gh_actor_model *model=NULL;
  if(!gh_om_factory_model_at(factory,object->handle,&model)&&model==v->model)return 1;
 }
 return 0;
}

static int stopped_catapult_particle(const gh_game_effects *effects,
 const gh_effect_esp_view *v)
{
 if(!v||v->type!=1||w(v->payload+0xf0)!=0x44e090||
    w(v->payload+0x23a)!=0x00130000u)return 0;
 gh_effect_emitter_view source;
 return !gh_effect_create_emitter_at(effects,v->emitter_slot,&source)&&
   source.serial==v->emitter_serial&&stopped_catapult_emitter(effects,&source)&&
   (w(source.payload+0x114)&0x40000000u)&&source.first_esp_child==-1&&
   source.actor==v->actor&&source.selector==v->selector&&
   source.record.bytes==v->record.bytes&&source.record.size==v->record.size;
}

/* The parent may have left the registry before its 366 is scanned.
 * In that order the weapon is still a registered object. Check its own
 * resource generation and the immutable 58:93 row without dereferencing
 * any pointer to the former parent, attachment, model or part. */
static int stopped_shield93(const gh_game_effects *effects, const r601_shield_effect_owner *o,
                            const gh_title_player_view *actor, gh_effect_view row)
{
  void *weapon = NULL, *parent = NULL;
  if (!o->pools || !o->factory || !o->parent || !o->parent_handle || !o->handle ||
      gh_room_object_lookup(o->pools, o->handle, GH_ROOM_OBJECT_ENEMY_WEAPON, o->factory, &weapon) ||
      weapon != &o->factory->object || actor != &o->factory->object.view || o->factory->kind != 0x366 ||
      o->factory->handle != o->handle || o->factory->bindings.pools != o->pools ||
      o->factory->bindings.effects != effects ||
      !r601_shield_resource_same(&o->resource, &o->factory->resource) ||
      r203_shield_effect_row_index(effects, row) != 0x93)
    return 0;
  const gh_room_pool_status st =
      gh_room_object_lookup(o->pools, o->parent_handle, GH_ROOM_OBJECT_ENEMY, o->parent, &parent);
  if (st == GH_POOL_OK)
    return r601_shield_effect_live(o);
  return st == GH_POOL_BOUNDS && o->factory->bindings.work && o->factory->bindings.work->room == 0x601;
}

/* Room death dispatch passes a local copy of the OM view. Match both
 * references to the same backing storage and the same transform. */
static int om_effect_pair(const gh_title_player_view *actor, const gh_title_player_view *selector,
                          const gh_title_player_view *owner)
{
  return actor && selector && owner && owner->bytes && owner->alias_f0 && actor->bytes == owner->bytes &&
         selector->bytes == owner->bytes && actor->alias_f0 == owner->alias_f0 &&
         selector->alias_f0 == owner->alias_f0;
}

static int r700_wave_dust_row(const gh_game_effects *e, gh_effect_view record)
{
  gh_effect_view est;
  return !gh_effect_est_at_00306030(e, 0x58, 0x5d, &est) && est.bytes && est.size >= 16 + 0x2f0 &&
         w(est.bytes + 4) == 1 && record.bytes == est.bytes + 16 && record.size == 0x2f0 &&
         em0f_route_effect_row(record.bytes);
}
static int stopped_wave_dust(const gh_game_effects *e, const gh_effect_esp_view *v,
                             const gh_title_player_view *actor)
{
  /* 58:5D leaves independent ESP1A sprites. The emitter slot can already
  * be reused. Bind the live particle to its own birth record. */
  if (!v || v->type != 0x1a || !om_effect_pair(v->actor, v->selector, actor) ||
      em0f_route_effect_room(actor) != 0x700 || w(v->payload + 0x10c) ||
      !gh_effect_player_attachment_esp_is_bound(e, v))
    return 0;
  return r700_wave_dust_row(e,v->record);
}
/* The four stopped part 1 fuse emitters still own their EST rows at 305B90. */
static int stopped_om364_fuse(const gh_game_effects *e, const gh_effect_emitter_view *v,
                              const gh_title_player_view *actor)
{
  if (!v || !om_effect_pair(v->actor, v->selector, actor) || !v->model || !gh_r700_om364_model(v->model) ||
      v->model->root.bytes != actor->bytes || v->part != v->model->parts + 1 || v->first_esp_child != -1 ||
      !v->initialized || w(v->payload + 0x18c) != 0x50058u || w(v->payload + 0x110) != 7 ||
      !(w(v->payload + 0x114) & 0x40000000u) || !gh_effect_player_attachment_emitter_is_bound(v))
    return 0;
  gh_effect_view est;
  if (gh_effect_est_at_00306030(e, 0x58, 5, &est) || !est.bytes || w(est.bytes + 4) != 4 ||
      est.size < 16 + 4 * 0x2f0)
    return 0;
  for (unsigned i = 0; i < 4; i++)
    if (v->record.bytes == est.bytes + 16 + i * 0x2f0)
      return v->record.size == 0x2f0 && om364_fuse_est(v->record.bytes, i);
  return 0;
}
static int stopped_om364_fuse_child(const gh_game_effects *e, const gh_effect_esp_view *v,
                                    const gh_title_player_view *actor)
{
  if (!v || !om_effect_pair(v->actor, v->selector, actor) || (v->type != 0 && v->type != 9) ||
      w(v->payload + 0x23a) != 0x50058u || w(v->payload + 0x10c) != 7 || v->parent_emitter != -1 ||
      v->parent_serial || v->previous != -1 || v->next != -1 || !v->target120_known_null ||
      w(v->payload + 0x120) || !v->emitter_serial)
    return 0;
  gh_effect_emitter_view source;
  return !gh_effect_create_emitter_at(e, v->emitter_slot, &source) && source.serial == v->emitter_serial &&
         source.record.bytes == v->record.bytes && source.record.size == v->record.size &&
         stopped_om364_fuse(e, &source, actor);
}
static int r700_om364_retiring_actor(const gh_game_effects *e, const gh_title_player_view *actor)
{
  if (!om364_fuse_source(actor))
    return 0;
  for (unsigned i = 0; i < 256; i++) {
    gh_effect_emitter_view v;
    if (!gh_effect_create_emitter_at(e, i, &v) && om_effect_pair(v.actor, v.selector, actor) && v.model &&
        v.model->work && v.model->work->room == 0x700)
      return gh_r700_om364_model(v.model);
  }
  return 0;
}
/* Stop and unlink are complete. Keep the flags read by 300628 and the
 * native 2FBE28 destructor state until the next ordinary Effects passes. */
static void defer_projectile_emitter(emitter_metadata *m, uint8_t *row)
{
  memcpy(row, m->record, 0x2f0);
  *m = (emitter_metadata){.serial = m->serial,
                          .associated = 1,
                          .initialized = 1,
                          .first_esp_child = -1,
                          .record = row,
                          .cleanup_stage = 3};
}
static void defer_projectile_particle(esp_metadata *m)
{
  /* ESP09 owns its arena history until the deferred 2FBE28
     * destructor. These allocations are independent of the source object. */
  *m = (esp_metadata){.serial = m->serial,
                      .associated = 1,
                      .initialized = 1,
                      .type = m->type,
                      .parent_emitter = -1,
                      .previous = -1,
                      .next = -1,
                      .trail_pools = m->trail_pools,
                      .trail = {m->trail[0], m->trail[1], m->trail[2], m->trail[3]}};
}
/* R802's own MD0 root dust has an immutable per-particle birth.
 *A detached child never derives identity from its recycled emitter slot. */
static int r802_retiring_root_particle(const gh_game_effects *effects, const gh_effect_esp_view *v,
                                       const gh_title_player_view *actor)
{
  if (!effects || !effects->native || !v || !actor || !actor->bytes || actor->size < 0x1978 ||
      actor->original_vtable214 != 0x4479c8 || w(actor->bytes + 0x214) != 0x4479c8 ||
      h(actor->bytes + 0x2fe) != 0x23a || w(actor->bytes + 0x564) != 0x23a || h(actor->bytes + 0x54a) ||
      v->actor != actor || v->selector != actor || v->type != 0x1a || v->payload_size != 0x400 ||
      w(v->payload + 0x23a) != 0x00020058u || w(v->payload + 0x10c) != UINT32_MAX ||
      !gh_effect_knockdown_esp_is_bound(effects, v))
    return 0;
  const uintptr_t base = (uintptr_t)effects->native->esp, at = (uintptr_t)v->payload;
  if (at < base || at - base >= 0x100000u || (at - base) % 0x400u)
    return 0;
  const esp_metadata *m = effects->native->esps + (at - base) / 0x400u;
  const burst_owner *owner = &m->r802_ground_owner;
  const gh_actor_model *model = m->r802_ground_model;
  const gh_object_view *r = &m->r802_ground_resource;
  const gh_enemy_entry *e = owner->entry;
  void *object = NULL;
  if (!m->r802_ground || m->ground_dependency != 0x23a || !m->associated || !m->initialized ||
      m->quiesced || m->serial != v->serial || m->record.bytes != v->record.bytes ||
      m->parent_emitter != -1 || m->parent_serial || m->previous != -1 || m->next != -1 || !owner->pools ||
      !owner->handle || !e || !model ||
      gh_room_object_lookup(owner->pools, owner->handle, GH_ROOM_OBJECT_ENEMY, e, &object) ||
      object != &e->object || e->handle != owner->handle || actor != &e->object.view ||
      model != &e->initialize.model.model || model->root.bytes != actor->bytes ||
      model->root.alias_f0 != actor->alias_f0 || model->root.size != actor->size ||
      model->pools != owner->pools || !model->work || model->work->room != 0x802 ||
      e->b.work != model->work || e->request.object_kind != 0x23a || e->request.dependency_kind != 0x23a ||
      e->request.dependency_flags || e->request.entry_number > 7 || e->request.appearance ||
      !gh_enemy_stage8_is_cem00_entry(&e->request, 0x802) || e->initialize.model.occurrence ||
      model->part_count != 30 || h(actor->bytes + 0x640) != e->request.entry_number ||
      actor->bytes[0x1651] != e->request.entry_number || actor->bytes[0x1650] ||
      w(actor->bytes + 0x1644) != e->request.flags || w(actor->bytes + 0x1648) != 0x23a ||
      w(actor->bytes + 0x164c) || !r->source.owner || !r->file_extent_known || r->kind != 0x23a ||
      r->file_extent != 5620864u || r->file_extent > r->size || r->bytes != e->resource.bytes ||
      r->file_extent != e->resource.file_extent || r->source.owner != e->resource.source.owner ||
      r->source.owner_identity != e->resource.source.owner_identity ||
      r->source.generation != e->resource.source.generation ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
    return 0;
  gh_bundle_entry md;
  gh_effect_view est;
  if (gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", 0, &md) || model->script.bytes != md.bytes ||
      model->script.size != md.size || gh_effect_est_at_00306030(effects, 0x58, 2, &est) || !est.bytes ||
      est.size != 16 + 0x2f0 || w(est.bytes + 4) != 1 || v->record.bytes != est.bytes + 16 ||
      v->record.size != 0x2f0)
    return 0;
  return w(v->record.bytes) == 0x1e3e8010u && w(v->record.bytes + 4) == 0x00c00000u &&
         !v->record.bytes[0xbe] && !v->record.bytes[0x128] && v->record.bytes[0x133] == 0x1a &&
         !v->record.bytes[0x136];
}
static gh_effect_status quiesce_actor(gh_game_effects *effects, const gh_title_player_view *actor,
                                      int defer_fuse)
{
 if(!effects||!effects->native||effects->native->owner!=effects||!actor||!actor->bytes||
    actor->size<0x300||(w(actor->bytes+0x250)&0xe0000000u)!=0xe0000000u)
  return GH_EFFECT_ARGUMENT;
 /* The placed OM35D is shorter than an enemy. Only its own stopped
  * CORE4A/CORE50 emitters and unlinked children may release these borrows. */
 const unsigned kind=w(actor->bytes+0x2fc)>>16;
 /* R608 can leave the stopped part20 emitter and several detached
  * ESP00s alive when the door closes. Verify every borrow before the
  * shared room-exit pass releases them together. */
 const int em30 = kind == 0x230;
 if (em30 && (actor->size != 0x1570 || actor->original_vtable214 != 0x447ba0 ||
              w(actor->bytes + 0x214) != 0x447ba0))
   return GH_EFFECT_ARGUMENT;
 const int shield=kind==0x366,om350=kind==0x350,om3b8=kind==0x3b8,om37a=kind==0x37a;
 const int om35d=kind==0x35d,om3be=kind==0x3be,om3bd=kind==0x3bd,om31f=kind==0x31f,om425=kind==0x425,om3ae=kind==0x3ae;
 const int om3bb=kind==0x3bb,om364=kind==0x364;
 gh_game_world_light *pod_light=NULL;
 if (shield) {
   if (actor->size < 0x790 || actor->original_vtable214 != 0x42aa98 || w(actor->bytes + 0x214) != 0x42aa98)
     return GH_EFFECT_ARGUMENT;
 } else if (om3b8 || om37a) {
   /* R605's retained runtime child, before its registered native model is
    * retired. Parent unlink does not replace its own69:4/9 source proof. */
   if (actor->size != 0x790 || actor->original_vtable214 != 0x42aa98 || w(actor->bytes + 0x214) != 0x42aa98)
     return GH_EFFECT_ARGUMENT;
 } else if (kind == 0x40e) {
   /*1728CC's already-stopped seven part-zero emitters and children
    * retain the registered OL0E resource/handle receipts checked below. */
   if (actor->size != 0xdb0 || actor->original_vtable214 != 0x420ef0 || w(actor->bytes + 0x214) != 0x420ef0)
     return GH_EFFECT_ARGUMENT;
 } else if (om364) {
   if(!om364_fuse_source(actor))return GH_EFFECT_ARGUMENT;
 } else if (om350) {
   if (actor->size != 0x8d0 || actor->original_vtable214 != 0x4272f8 || w(actor->bytes + 0x214) != 0x4272f8)
     return GH_EFFECT_ARGUMENT;
 } else if (om35d) {
   if (actor->size < 0xb00 || actor->original_vtable214 != 0x428090 || w(actor->bytes + 0x214) != 0x428090)
     return GH_EFFECT_ARGUMENT;
 } else if (om3be) {
   /* Only subtype 3 publishes 58:40 via 1BB548. The four stopped
   * emitters and all remaining children must refer to this actor. */
   if ((!devil_projectile_effect_actor(actor)&&
        !(actor->size==0x630&&actor->original_vtable214==0x4290c8&&
          (w(actor->bytes+0x610)==0x13||w(actor->bytes+0x610)==26||w(actor->bytes+0x610)==1))) ||
       w(actor->bytes + 0x214) != 0x4290c8)
     return GH_EFFECT_ARGUMENT;
 } else if (om3bb) {
   /* State5 has stopped the emitters. Preserve their validated EST index
    * for the mode-zero scan in 1B8140, which runs after this preflight. */
   if (actor->size != 0x610 || actor->original_vtable214 != 0x428b58 || w(actor->bytes + 0x214) != 0x428b58)
     return GH_EFFECT_ARGUMENT;
 } else if (om3bd) {
   if (actor->size != 0x640 || actor->original_vtable214 != 0x428c20 || w(actor->bytes + 0x214) != 0x428c20)
     return GH_EFFECT_ARGUMENT;
 } else if (om3ae) {
   if (actor->size != 0x790 || actor->original_vtable214 != 0x42aa98 || w(actor->bytes + 0x214) != 0x42aa98)
     return GH_EFFECT_ARGUMENT;
 } else if (om425) {
   if (actor->size != 0x600 || actor->original_vtable214 != 0x422240 || w(actor->bytes + 0x214) != 0x422240)
     return GH_EFFECT_ARGUMENT;
 } else if (kind == 0x359) {
   if (actor->size != 0xa00 || actor->original_vtable214 != 0x427cf0 || w(actor->bytes + 0x214) != 0x427cf0)
     return GH_EFFECT_ARGUMENT;
 } else if (om31f) {
   if (actor->size != 0xb30 || actor->original_vtable214 != 0x424b68 || w(actor->bytes + 0x214) != 0x424b68)
     return GH_EFFECT_ARGUMENT;
 } else if(kind>=0x403&&kind<=0x405){
   if(actor->size!=0x860||w(actor->bytes+0x214)!=actor->original_vtable214)
    return GH_EFFECT_ARGUMENT;
 } else if(kind==0x373||kind==0x365){
   if(actor->size!=0x790||actor->original_vtable214!=0x42aa98||w(actor->bytes+0x214)!=0x42aa98)return GH_EFFECT_ARGUMENT;
 } else if (actor->size < 0x1560)
   return GH_EFFECT_ARGUMENT;
 struct gh_effect_native *native=effects->native;
 const int jumper=(kind==0x206||kind==0x225||kind==0x20c||kind==0x210||kind==0x242||
    (kind==0x21e&&actor->size>=0x1978))&&actor->original_vtable214==0x4479c8&&
    w(actor->bytes+0x214)==0x4479c8;
 const int player=actor->original_vtable214==0x41d220u&&w(actor->bytes+0x2fc)>>16==0x100;
 unsigned emitters[256],particles[1024],emitter_count=0,particle_count=0;
 uint8_t em11_rows[256]={0},emad_rows[256]={0},heat_ready_rows[256]={0};
 for(unsigned i=0;i<256;i++){
  const unsigned off=(i>>5)*4;
  const uint32_t mask=UINT32_C(0x80000000)>>(i&31);
  if(!(w(native->emitters+0x26000+off)&mask))continue;
  const emitter_metadata *m=native->slots+i;
  if(!attaches_actor(m->actor,m->selector,actor))continue;
  gh_effect_emitter_view view;
  if(gh_effect_create_emitter_at(effects,i,&view)||view.first_esp_child!=-1||
     !(w(view.payload+0x114)&0x40000000u)||w(view.payload+4)||w(view.payload+8))
   return GH_EFFECT_UNSUPPORTED;
  /* EM20's 58:4C..4E swings can overlap the door fade. They own
   * two part-bound emitters alongside the persistent 58:03 aura. */
  const uint32_t tag = w(view.payload + 0x18c);
  /* The last flying dagger can still own a stopped mode-8 trail
   * when Area 13 changes rooms. Check the factory and EST witnesses
   * before releasing the model, even for an already detached ESP. */
  if (kind == 0x365 &&
      ((tag != 0x00530058u && tag != 0x00510058u) || view.actor != actor || view.selector != actor ||
       !gh_effect_registered_object_emitter_is_bound(effects, &view)))
    return GH_EFFECT_UNSUPPORTED;
  if (kind == 0x359 && (view.actor != actor || view.selector != actor ||
      !om359_emitter_bound(effects, &view, tag == 0x00030001u)))
    return GH_EFFECT_UNSUPPORTED;
  if(om37a&&!r506_37a_fx_emitter(&view))return GH_EFFECT_UNSUPPORTED;
  if (shield &&
      (tag != 0x00930058u || view.actor != actor || view.selector != actor || !m->associated ||
       m->quiesced || m->serial != view.serial || m->record != view.record.bytes ||
       w(view.payload + 0x110) || !stopped_shield93(effects, &m->shield_wait, actor, view.record)))
    return GH_EFFECT_UNSUPPORTED;
  if (em30 && (view.actor != actor || view.selector != actor ||
               !gh_enemy3031_em30_emitter_bound(effects, &view)))
    return GH_EFFECT_UNSUPPORTED;
  if (om350 && (tag != 0x00020001u || !view.actor || view.actor->bytes != actor->bytes ||
                !om350_emitter_bound(effects, &view)))
    return GH_EFFECT_UNSUPPORTED;
  if (om3b8 &&
      (view.actor != actor || view.selector != actor || (tag != 0x00040069u && tag != 0x00090069u) ||
       !om3b8_emitter_bound(effects, &view, view.record.bytes && view.record.bytes[0xbe] == 0xff)))
    return GH_EFFECT_UNSUPPORTED;
  if (om3b8) {
    gh_effect_view group;
    const unsigned count = tag == 0x40069u ? 2u : 5u;
    if (lookup_est(effects, 0x69, tag >> 16, &group) || !group.bytes || group.size < 16 + count * 0x2f0 ||
        w(group.bytes + 4) != count || view.record.size != 0x2f0 || w(view.payload + 0x10) ||
        w(view.payload + 0xf0) != 0x44fd58u)
      return GH_EFFECT_UNSUPPORTED;
    unsigned row = 0;
    while (row < count && view.record.bytes != group.bytes + 16 + row * 0x2f0)
      ++row;
    if (row == count)
      return GH_EFFECT_UNSUPPORTED;
    if (count == 5)
      row += 2;
    if ((native->em11_retiring_known & (1u << row)) &&
        memcmp(native->em11_retiring[row], view.record.bytes, 0x2f0))
      return GH_EFFECT_UNSUPPORTED;
    em11_rows[i] = (uint8_t)(row + 1);
  }
  const int melee = kind == 0x220 && view.actor == actor && view.selector == actor &&
                    (tag & 0xffffu) == 0x58 && devil_melee_effect_index(tag >> 16);
  const int devil = (melee || tag == (om3be ? 0x00400058u : 0x00030058u)) &&
                    gh_effect_devil_emitter_is_bound(effects, &view);
  const int em56_core3c = om3be && w(actor->bytes + 0x610) == 26 && tag == 0x003c0000u &&
                          view.actor == actor && view.selector == actor && view.model &&
                          view.part == view.model->parts &&
                          gh_effect_registered_object_emitter_is_bound(effects, &view);
  const int r202_selector1 = om3be && w(actor->bytes + 0x610) == 1 && tag == 0x1500a8u &&
                             view.actor == actor && view.selector == actor && m->sprite_projectile == 5 &&
                             sprite_projectile_emitter_bound(effects, &view, m);
  if (om3be && !em56_core3c && !r202_selector1 &&
      ((!devil && !(w(actor->bytes + 0x610) == 0x13 && tag == 0x00400058u &&
                    gh_effect_registered_object_emitter_is_bound(effects, &view))) ||
       !view.actor || !view.model || view.actor->bytes != actor->bytes || view.part != view.model->parts))
    return GH_EFFECT_UNSUPPORTED;
  if(om3ae&&(w(view.payload+0x18c)!=0x00010206u||!view.actor||view.actor->bytes!=actor->bytes||
      !gh_effect_registered_object_emitter_is_bound(effects,&view)))return GH_EFFECT_UNSUPPORTED;
  if(om3bb&&(view.actor!=actor||view.selector!=actor||!om3bb_emitter_bound(effects,&view)))
    return GH_EFFECT_UNSUPPORTED;
  if(om425&&!om425_emitter_bound(effects,&view))return GH_EFFECT_UNSUPPORTED;
  if(om31f&&(!view.actor||view.actor->bytes!=actor->bytes||
      (!om31f_emitter_bound(effects,&view)&&!om31f_impact_emitter_bound(effects,&view))))return GH_EFFECT_UNSUPPORTED;
  const int catapult=om3bd&&stopped_catapult_emitter(effects,&view);
  if(om3bd&&!catapult)return GH_EFFECT_UNSUPPORTED;
  /* The rise effect on PL00 part 27 can still be attached when a
   * door closes. Keep the same stop mask and detached-child checks. */
  const int dust=jumper&&view.actor==actor&&gh_effect_stamp19_death_part_is_bound(&view);
  const int rise=player&&w(view.payload+0x18c)==0x003e0000u&&
    gh_effect_player_attachment_emitter_is_bound(&view);
  const int stun =
      w(view.payload + 0x18c) == 0x00040000u &&
      ((player && w(view.payload + 0x110) == 4) ||
       (w(view.payload + 0x110) == 3 && registered_typed_stun_owner(view.model, view.actor))) &&
      view.payload[0x1ec] == 4 && om_effect_pair(view.actor, view.selector, actor) &&
      gh_effect_player_attachment_emitter_is_bound(&view) && gh_effect_player_stun_row(view.record);
  const int paired_hold=player&&!w(view.payload+0x110)&&view.actor==actor&&view.selector==actor&&
    player_hold_count(w(view.payload+0x18c)&65535u,w(view.payload+0x18c)>>16)&&
    gh_effect_player_attachment_emitter_is_bound(&view)&&paired_hold_registered_row(effects,view.record,w(view.payload+0x18c)>>16);
  const int heat_ready=player&&(w(view.payload+0x18c)==0x00250000u||w(view.payload+0x18c)==0x00730000u)&&
    gh_effect_player_attachment_emitter_is_bound(&view);
  heat_ready_rows[i]=(uint8_t)(heat_ready && view.actor==actor && tag==0x00250000u && w(view.payload+0x110)==3);
  const uint32_t profile=w(view.payload+0x18c);
  if(om35d&&((profile!=0x004a0000u&&profile!=0x00500000u)||!gh_effect_registered_object_emitter_is_bound(effects,&view)||
      view.actor->bytes!=actor->bytes||view.part!=view.model->parts))return GH_EFFECT_UNSUPPORTED;
  const int heat_active=player&&profile==0x00210000u&&
    (gh_effect_player_attachment_emitter_is_bound(&view)||
     gh_effect_player_heat_root_emitter_is_bound(&view));
  const int pincer =
      (profile & 0xffffu) == 0x58 &&
      ((r103_pincer_effect_rows(profile >> 16) && gh_effect_em00_attack_emitter_is_bound(&view)) ||
       (r607_attack_rows(profile >> 16) && gh_effect_r200_attack_emitter_is_bound(effects, &view)));
  const int arena_recoil = kind == 0x21e && jumper && view.actor == actor && view.selector == actor &&
                           (profile == 0x00040058u || profile == 0x00080058u) &&
                           gh_effect_knockdown_emitter_is_bound(&view);
  const int r402_attack = kind == 0x20a && view.actor == actor && view.selector == actor &&
                          (profile == 0x002c0058u || profile == 0x005a0058u) &&
                          r203_evade_emitter_bound(&view);
  /* Original5C particles retain their DAT epoch and final world transform
   * after their source-emitter slot is reused. Authenticate the captured
   * child, never recover its owner from that unrelated new emitter. */
  const int short_strike = (kind == 0x208 || kind == 0x270 || kind == 0x276) && profile == 0x005c0058u &&
                           view.actor == actor && view.selector == actor &&
                           r603_short_carrier(view.model, actor) &&
                           gh_effect_em00_attack_emitter_is_bound(&view);
  const int r204_attack = (kind == 0x205 || kind == 0x208 || kind == 0x20b) && om_effect_pair(view.actor, view.selector, actor) &&
                          (((profile == 0x002b0058u || profile == 0x002c0058u || profile == 0x00460058u ||
                             profile == 0x005a0058u) &&
                            stage2_md0_retained_trail_owner(view.model, actor) &&
                            gh_effect_em00_attack_emitter_is_bound(&view)) ||
                           ((profile == 0x00310058u || profile == 0x002b0058u || profile == 0x002c0058u ||
                             profile == 0x00460058u || profile == 0x005a0058u) &&
                            r204_retained_trail_owner(view.model, actor, 1) &&
                            gh_effect_r200_attack_emitter_is_bound(effects, &view)));
  const int fuse364 = om364 && stopped_om364_fuse(effects, &view, actor);
  if (defer_fuse && (!fuse364 || w(view.payload+0x10))) return GH_EFFECT_UNSUPPORTED;
  if (om364 && !fuse364)
    return GH_EFFECT_UNSUPPORTED;
  const int pillar = (kind >= 0x403 && kind <= 0x405) && om_effect_pair(view.actor, view.selector, actor) &&
                     r700_pillar_model(view.model, actor, kind - 0x400) &&
                     gh_effect_player_attachment_emitter_is_bound(&view) &&
                     r700_pillar_row(effects, kind - 0x400, view.record);
  const int wave_dust =
      kind == 0x276 && profile == 0x005d0058u && om_effect_pair(view.actor, view.selector, actor) &&
      em0f_route_effect_room(actor) == 0x700 && view.initialized && view.first_esp_child == -1 &&
      (w(view.payload + 0x114) & 0x40000000u) && gh_effect_player_attachment_emitter_is_bound(&view) &&
      r700_wave_dust_row(effects, view.record);
  if (!wave_dust && !fuse364 && !pillar && !short_strike && !r402_attack && !r204_attack && !paired_hold && !stun &&
      !arena_recoil && !dust && !rise &&
      !gh_effect_registered_object_root_emitter_is_bound(effects, &view) && !catapult && !devil &&
      !heat_ready && !heat_active &&
      (!gh_effect_emad_emitter_is_bound(effects, &view) &&
       !((gh_effect_em03_emitter_is_bound(effects, &view) ||
          (gh_effect_r500_drinking_emitter_is_bound(effects, &view) ||
           gh_effect_em6a_entry_emitter_is_bound(&view))) ||
         gh_effect_registered_object_emitter_is_bound(effects, &view))) &&
      !gh_effect_enemy_light_emitter_is_bound(effects, &view) && !pincer && !shield && !om350 && !em30 &&
      !om37a && !(kind == 0x21f && view.actor == actor && r703_attack_emitter_bound(&view)))
    return GH_EFFECT_UNSUPPORTED;
  if (kind == 0x2ad) {
    if (profile != 0x000100d7u || w(view.payload + 0x110) != UINT32_MAX ||
        !gh_effect_emad_emitter_is_bound(effects, &view))
      return GH_EFFECT_UNSUPPORTED;
    static const uint64_t hashes[3] = {UINT64_C(0xece041b5babc272a), UINT64_C(0xc8d4a58344b8e2a7),
                                       UINT64_C(0x329fa2d2a3791778)};
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned k = 0; k < 0x2f0; k++)
      hash = (hash ^ view.record.bytes[k]) * UINT64_C(1099511628211);
    for (unsigned k = 0; k < 3; k++)
      if (hash == hashes[k])
        emad_rows[i] = (uint8_t)(k + 1);
    if (!emad_rows[i])
      return GH_EFFECT_UNSUPPORTED;
  }
  emitters[emitter_count++]=i;
 }
 for(unsigned i=0;i<1024;i++){
  const unsigned off=(i>>5)*4;
  const uint32_t mask=UINT32_C(0x80000000)>>(i&31);
  if(!(w(native->esp+0x100000+off)&mask))continue;
  const esp_metadata *m=native->esps+i;
  if(!attaches_actor(m->actor,m->selector,actor))continue;
  gh_effect_esp_view view;
  if(gh_effect_create_esp_at(effects,i,&view)||!view.initialized||
     !((w(native->esp+0x100080+off)|w(native->esp+0x100100+off))&mask)||
     view.parent_emitter!=-1||view.previous!=-1||view.next!=-1||
     w(view.payload+4)||w(view.payload+8)||w(view.payload+0xc)||w(view.payload+0x10))
   return GH_EFFECT_UNSUPPORTED;
  const uint32_t tag = w(view.payload + 0x23a);
  if (kind == 0x365 &&
      ((tag != 0x00530058u && tag != 0x00510058u) || view.actor != actor || view.selector != actor ||
       !gh_effect_registered_object_esp_is_bound(effects, &view)))
    return GH_EFFECT_UNSUPPORTED;
  /* The timed 1:3 ESP26 can outlive its emitter. Verify its captured
   * arm, EST row and ESP serial independently of the reused source slot. */
  if (kind == 0x359 &&
      (view.actor != actor || view.selector != actor || !om359_particle_bound(effects, &view)))
    return GH_EFFECT_UNSUPPORTED;
  if(om37a&&!r506_37a_fx_esp(effects,&view))return GH_EFFECT_UNSUPPORTED;
  if (shield && (tag != 0x00930058u || view.actor != actor || view.selector != actor ||
                 (view.type != 9 && view.type != 0x1a) || !m->associated || m->quiesced ||
                 m->serial != view.serial || m->record.bytes != view.record.bytes ||
                 !stopped_shield93(effects, &m->shield_wait, actor, view.record)))
    return GH_EFFECT_UNSUPPORTED;
  if (em30 && (view.actor != actor || view.selector != actor ||
               !gh_effect_em30_esp_is_bound(effects, &view)))
    return GH_EFFECT_UNSUPPORTED;
  if (om350 && (tag != 0x00020001u || !view.actor || view.actor->bytes != actor->bytes ||
                !om350_particle_bound(effects, &view)))
    return GH_EFFECT_UNSUPPORTED;
  if (om3b8 &&
      (view.actor != actor || view.selector != actor || (tag != 0x00040069u && tag != 0x00090069u) ||
       (view.type != 0 && view.type != 0x14 && view.type != 0x1a && view.type != 0x26) ||
       !om3b8_particle_bound(effects, &view)))
    return GH_EFFECT_UNSUPPORTED;
  const int melee = kind == 0x220 && view.actor == actor && view.selector == actor &&
                    (tag & 0xffffu) == 0x58 && devil_melee_effect_index(tag >> 16) &&
                    (!view.type || view.type == 0x12);
  const int aura =
      tag == (om3be ? 0x00400058u : 0x00030058u) && (!view.type || (!om3be && view.type == 0x1f));
  const int devil = (melee || aura) && gh_effect_devil_esp_is_bound(effects, &view);
  const int em56_core3c=om3be&&w(actor->bytes+0x610)==26&&tag==0x003c0000u&&
      view.actor==actor&&view.selector==actor&&gh_effect_registered_object_esp_is_bound(effects,&view);
  const int r202_selector1 = om3be && w(actor->bytes + 0x610) == 1 && tag == 0x1500a8u &&
                             view.actor == actor && view.selector == actor && m->sprite_projectile == 5 &&
                             sprite_projectile_esp_bound(effects, &view, m);
  if (om3be && !em56_core3c && !r202_selector1 &&
      ((!devil && !(w(actor->bytes + 0x610) == 0x13 && tag == 0x00400058u && !view.type &&
                    gh_effect_registered_object_esp_is_bound(effects, &view))) ||
       !view.actor || view.actor->bytes != actor->bytes))
    return GH_EFFECT_UNSUPPORTED;
  if(om3ae){
   if(w(view.payload+0x23a)!=0x00010206u||!view.actor||view.actor->bytes!=actor->bytes||
      (view.type&&view.type!=5)||!gh_effect_registered_object_esp_is_bound(effects,&view))
    return GH_EFFECT_UNSUPPORTED;
   if(view.type==5){
    if(!view.globals||!view.globals->world_light||w(view.payload+0x2b0)>>16!=200||
       (pod_light&&pod_light!=view.globals->world_light))return GH_EFFECT_UNSUPPORTED;
    pod_light=view.globals->world_light;
   }
  }
  if(om3bb&&(view.actor!=actor||view.selector!=actor||!om3bb_particle_bound(effects,&view)))
    return GH_EFFECT_UNSUPPORTED;
  if(om425&&!om425_particle_bound(effects,&view))return GH_EFFECT_UNSUPPORTED;
  /* Root26 retains its own captured OM1F owner after the old source
   * emitter has naturally expired or its slot has been reused. */
  if(om31f&&(!view.actor||view.actor->bytes!=actor->bytes||
      (!om31f_particle_bound(effects,&view)&&!om31f_impact_particle_bound(effects,&view))))return GH_EFFECT_UNSUPPORTED;
  const int catapult=om3bd&&stopped_catapult_particle(effects,&view);
  if(om3bd&&!catapult)return GH_EFFECT_UNSUPPORTED;
  /* A particle can outlive its emitter. Match the immutable row and
   * allocation serial instead of following a recycled emitter slot. */
  const int em42_birth =
      kind != 0x242 ||
      (m->r607_ground_resource.source.owner && m->heat_model &&
       r607_jump_landing_source(m->heat_model, actor, 0) && m->r607_ground_resource.file_extent_known &&
       m->r607_ground_resource.file_extent == 4803968u && m->ground_dependency == w(actor->bytes + 0x564) &&
       !gh_game_objects_validate_source(m->r607_ground_resource.source.owner,
                                        &m->r607_ground_resource.source, m->r607_ground_resource.bytes,
                                        m->r607_ground_resource.file_extent));
  const int dust = (jumper || (kind==0x23a && r802_retiring_root_particle(effects,&view,actor))) &&
                   em42_birth && view.type == 0x1a && view.actor == actor &&
                   view.selector == actor && w(view.payload + 0x23a) == 0x00020058u &&
                   gh_effect_knockdown_esp_is_bound(effects, &view) && view.record.bytes &&
                   view.record.size == 0x2f0 && view.record.bytes[0x133] == 0x1a &&
                   !view.record.bytes[0xbe] && w(view.record.bytes + 4) == 0x00c00000u;
  const int rise=player&&w(view.payload+0x23a)==0x003e0000u&&view.type==0&&
    gh_effect_player_attachment_esp_is_bound(effects,&view)&&view.record.bytes&&
    view.record.size==0x2f0&&w(view.record.bytes+4)==0x00c00000u&&view.record.bytes[0xbe]==27&&
    !view.record.bytes[0x128]&&!view.record.bytes[0x133]&&!view.record.bytes[0x136];
  const int stun=w(view.payload+0x23a)==0x00040000u&&
    ((player&&w(view.payload+0x10c)==4)||(m->em26_stun&&w(view.payload+0x10c)==3))&&
    om_effect_pair(view.actor,view.selector,actor)&&(view.type==0||view.type==9)&&
    gh_effect_player_attachment_esp_is_bound(effects,&view)&&gh_effect_player_stun_row(view.record);
  const int paired_hold=player&&!w(view.payload+0x10c)&&view.actor==actor&&view.selector==actor&&
    player_hold_count(w(view.payload+0x23a)&65535u,w(view.payload+0x23a)>>16)&&
    gh_effect_player_attachment_esp_is_bound(effects,&view)&&paired_hold_registered_row(effects,view.record,w(view.payload+0x23a)>>16);
  const int heat_ready=player&&(w(view.payload+0x23a)==0x00250000u||w(view.payload+0x23a)==0x00730000u)&&
    (view.type==0||view.type==9)&&gh_effect_player_attachment_esp_is_bound(effects,&view);
  const uint32_t profile=w(view.payload+0x23a);
  const int travel_particle=(profile==0x004a0000u&&(view.type==0||view.type==0x1a))||
    (profile==0x00500000u&&view.type==0x1a);
  if(om35d&&(!travel_particle||
      !gh_effect_registered_object_esp_is_bound(effects,&view)||!view.actor||
      view.actor->bytes!=actor->bytes))return GH_EFFECT_UNSUPPORTED;
  const int heat_active=player&&profile==0x00210000u&&
    (view.type==0||view.type==3||view.type==0x1f)&&
    gh_effect_player_attachment_esp_is_bound(effects,&view);
  const int pincer=(profile&0xffffu)==0x58&&((r103_pincer_effect_rows(profile>>16)&&
    gh_effect_attack_esp_is_bound(effects,&view))||(r607_attack_rows(profile>>16)&&gh_effect_r200_attack_esp_is_bound(effects,&view)));
  /* 24F638 may leave both stopped dust and unlinked type 9 trails on a room exit. */
  const int arena_recoil =
      kind == 0x21e && jumper && view.actor == actor && view.selector == actor &&
      ((profile == 0x00040058u && view.type == 0x1a) || (profile == 0x00080058u && view.type == 9)) &&
      gh_effect_knockdown_esp_is_bound(effects, &view);
  const int r402_attack = kind == 0x20a && view.actor == actor && view.selector == actor &&
                          (profile == 0x002c0058u || profile == 0x005a0058u) &&
                          (view.type == 9 || view.type == 0x12 || view.type == 0x1a) &&
                          r203_evade_esp_bound(effects, &view);
  const int short_strike =
      (kind == 0x208 || kind == 0x270 || kind == 0x276) && profile == 0x005c0058u && view.actor == actor &&
      view.selector == actor && r603_short_carrier(m->heat_model, actor) && m->associated && !m->quiesced &&
      m->serial == view.serial && m->record.bytes == view.record.bytes &&
      r603_c8_source_live(m->heat_model, &m->source) && gh_effect_em00_attack_esp_is_bound(effects, &view);
  const int r204_attack = (kind == 0x205 || kind == 0x208 || kind == 0x20b) && om_effect_pair(view.actor, view.selector, actor) &&
                          (((profile == 0x002b0058u || profile == 0x002c0058u || profile == 0x00460058u ||
                             profile == 0x005a0058u) &&
                            stage2_md0_retained_trail_owner(m->heat_model, actor) &&
                            gh_effect_em00_attack_esp_is_bound(effects, &view)) ||
                           ((profile == 0x00310058u || profile == 0x002b0058u || profile == 0x002c0058u ||
                             profile == 0x00460058u || profile == 0x005a0058u) &&
                            r204_retained_trail_owner(m->heat_model, actor, 1) &&
                            gh_effect_r200_attack_esp_is_bound(effects, &view)));
  const int fuse364 = om364 && stopped_om364_fuse_child(effects, &view, actor);
  if (om364 && !fuse364)
    return GH_EFFECT_UNSUPPORTED;
  const int pillar = (kind >= 0x403 && kind <= 0x405) && om_effect_pair(view.actor, view.selector, actor) &&
                     view.type == 0 && gh_effect_player_attachment_esp_is_bound(effects, &view) &&
                     r700_pillar_row(effects, kind - 0x400, view.record);
  const int wave_dust = kind == 0x276 && profile == 0x005d0058u && stopped_wave_dust(effects, &view, actor);
  if (!wave_dust && !fuse364 && !pillar && !short_strike && !r402_attack && !r204_attack && !paired_hold && !stun &&
      !arena_recoil && !dust && !rise && !catapult && !devil && !heat_ready && !heat_active &&
      (!gh_effect_emad_esp_is_bound(effects, &view) &&
       !((gh_effect_em03_esp_is_bound(effects, &view) ||
          (gh_effect_r500_drinking_esp_is_bound(effects, &view) ||
           gh_effect_em6a_entry_esp_is_bound(effects, &view))) ||
         gh_effect_registered_object_esp_is_bound(effects, &view))) &&
      !gh_effect_enemy_light_esp_is_bound(effects, &view) && !pincer && !shield && !om350 && !em30 &&
      !om37a && !(kind == 0x21f && view.actor == actor && r703_attack_esp_bound(effects, &view)))
    return GH_EFFECT_UNSUPPORTED;
  const int known_trail =
      (kind == 0x365 && view.type == 9) ||
      (kind==0x3be&&profile==0x1500a8u&&view.type==9&&
       m->sprite_projectile==5&&sprite_projectile_esp_bound(effects,&view,m))||
      (short_strike&&(view.type==9||view.type==0x12))||
      (kind==0x373&&profile==0x001a00cdu&&view.type==9&&gh_effect_registered_object_esp_is_bound(effects,&view))||
      (kind==0x36a&&profile==0x001900cdu&&view.type==9&&
       gh_effect_registered_object_esp_is_bound(effects,&view))||
      (om3bb&&view.type==9&&om3bb_particle_bound(effects,&view))||
      (kind==0x265&&view.type==9&&(profile==0x100bdu||profile==0x500bdu||profile==0x2200bdu)&&r704_fx_esp(effects,&view))||
      (om37a&&view.type==0x12&&r506_37a_fx_esp(effects,&view))||
      (kind==0x21f&&(view.type==0x20||view.type==0x24)&&r703_attack_esp_bound(effects,&view))||
      ((profile&0xffffu)==0x58&&r607_attack_rows(profile>>16)&&gh_effect_r200_attack_esp_is_bound(effects,&view)&&(view.type==0x12||view.type==0x20))||
      (kind==0x205&&r204_retained_trail_owner(m->heat_model,actor,1)&&view.type==9&&
       gh_effect_r200_attack_esp_is_bound(effects,&view))||
      ((devil || heat_active || gh_effect_enemy_light_esp_is_bound(effects, &view)) && view.type == 0x1f) ||
      ((fuse364 || r402_attack || arena_recoil || shield || stun || heat_ready || r302_attack_esp_bound(effects, &view)) && view.type == 9);
  if(m->trail_pools&&(!known_trail||m->trail_pools!=native->trail_pools))
   return GH_EFFECT_UNSUPPORTED;
  if(m->heat.pools&&(!heat_active||view.type!=3||m->heat.pools!=native->trail_pools))
   return GH_EFFECT_UNSUPPORTED;
  particles[particle_count++]=i;
 }
 if (defer_fuse) {
   /* State4 event clear, unlike State5, can tick Effects again before reset.
    * Validate all rows and arena references before relinquishing the actor. */
   gh_effect_view est;
   if (!om364 || !emitter_count || gh_effect_est_at_00306030(effects, 0x58, 5, &est))
     return GH_EFFECT_UNSUPPORTED;
   for (unsigned j = 0; j < particle_count; j++) {
     const esp_metadata *m = native->esps + particles[j];
     if (m->light_part || m->heat.pools ||
         (m->type == 9
              ? (!m->trail_pools || !m->trail[0].pointer || !m->trail[1].pointer || !m->trail[2].pointer)
              : m->trail_pools != NULL))
       return GH_EFFECT_UNSUPPORTED;
   }
   for (unsigned j = 0; j < emitter_count; j++) {
     emitter_metadata *m = native->slots + emitters[j];
     /* stopped_om364_fuse proved the exact four-row span and alignment. */
     unsigned row = (unsigned)((m->record - (est.bytes + 16)) / 0x2f0);
     defer_projectile_emitter(m, native->om364_retiring[row]);
   }
   for (unsigned j = 0; j < particle_count; j++)
     defer_projectile_particle(native->esps + particles[j]);
   return GH_EFFECT_OK;
 }
 /* 305B90 has already stopped the emitter and unlinked its particles.
  * State5 clears original arena 754240 wholesale. Release the paused
  * trails' native allocations before that bounded arena is destroyed. */
 for(unsigned j=0;j<particle_count;j++){
  esp_metadata *m=native->esps+particles[j];
  if((m->trail_pools||m->heat.pools)&&release_trail(m))return GH_EFFECT_ARGUMENT;
 }
 /* No further 2E7750 update will remove this actor's type-5 light.
  * Other OM3AE instances share ID 200, but have separate owner keys. */
 if(pod_light&&gh_game_world_light_remove_owned_002d9158(pod_light,200,actor->bytes))
  return GH_EFFECT_ARGUMENT;
 /* State5 destroys actors and their data before State3 resets these masks.
  * These companions may no longer resolve their former source or actor. */
 for(unsigned j=0;j<emitter_count;j++){
  emitter_metadata *m=native->slots+emitters[j];
  uint32_t stage7_tag = 0;
  const uint8_t em26_stun =
      (uint8_t)(m->model && registered_typed_stun_owner(m->model, m->actor) &&
                w(native->emitters + emitters[j] * 0x260 + 0x18c) == 0x00040000u &&
                w(native->emitters + emitters[j] * 0x260 + 0x110) == 3);
  uint32_t r700_wave_tag = 0;
  if (kind == 0x276 && em0f_route_effect_room(actor) == 0x700) {
    gh_effect_emitter_view v;
    if (!gh_effect_create_emitter_at(effects, emitters[j], &v) &&
        om_effect_pair(v.actor, v.selector, actor) && v.initialized && v.first_esp_child == -1 && v.model &&
        v.model->work && v.model->work->room == 0x700 && v.model->motion_owner &&
        v.model->motion_owner->b.model == v.model && gh_r700_wave_owner(&v.model->motion_owner->b, 1) &&
        !w(v.payload + 0x110) && (w(v.payload + 0x114) & 0x40000000u) && !w(v.payload + 4) &&
        !w(v.payload + 8) && !w(v.payload + 0x10)) {
      const uint32_t tag = w(v.payload + 0x18c);
      if ((tag == 0x005c0058u && r603_short_carrier(v.model, v.actor) &&
           gh_effect_em00_attack_emitter_is_bound(&v)) ||
          (tag == 0x005d0058u && gh_effect_player_attachment_emitter_is_bound(&v) &&
           r700_wave_dust_row(effects, v.record)))
        r700_wave_tag = tag;
    }
  }
  /* 1C921C scans mode 8 after 305B90 has released the dagger.
   * Keep only the matched EST tag. No actor or DAT remains to query. */
  if (kind == 0x365)
    stage7_tag = w(native->emitters + emitters[j] * 0x260 + 0x18c);
  if (kind == 0x21e && jumper) {
    const uint32_t stopped = w(native->emitters + emitters[j] * 0x260 + 0x18c);
    if (stopped == 0x00040058u || stopped == 0x00080058u)
      stage7_tag = stopped;
  }
  if (kind == 0x265 && m->provider_model && m->r203_owner.handle &&
      r704_fx_owner(&m->r203_owner, &m->source, m->provider_model, actor)) {
    gh_effect_emitter_view v;
    if (!gh_effect_create_emitter_at(effects, emitters[j], &v) && v.actor == actor && v.selector == actor &&
        (r704_fx_emitter(effects, &v) ||
         (w(v.payload + 0x18c) == 0x002f0058u && gh_effect_knockdown_emitter_is_bound(&v)) ||
         (w(v.payload + 0x18c) == 0x002800bdu && late_part_emitter_bound(effects, &v))))
      stage7_tag = w(v.payload + 0x18c);
  }
  /* 247588's true6F:12 belongs to this same registered EM13 stamp2.
   * All links and original row identities passed the room-exit preflight.
   * Preserve a cleanup-only tag before relinquishing the live DAT/model. */
  if (kind == 0x213 && m->mixed803.tag == 0x0012006fu && m->mixed803.entry &&
      m->mixed803.entry->request.entry_number == 2 &&
      mixed803_part_owner(&m->mixed803, actor, (gh_effect_view){m->record, 0x2f0})) {
    const uint8_t *p = native->emitters + emitters[j] * 0x260;
    if (w(p + 0x18c) == 0x0012006fu && !w(p + 0x110))
      stage7_tag = 0x0012006fu;
  }
  if (kind == 0x2ad) {
    const unsigned row = emad_rows[emitters[j]] - 1u;
    memcpy(native->emad_retiring[row], m->record, 0x2f0);
    native->emad_retiring_known |= (uint8_t)(1u << row);
  }
  if (om3b8) {
    const unsigned row = em11_rows[emitters[j]] - 1u;
    memcpy(native->em11_retiring[row], m->record, 0x2f0);
    native->em11_retiring_known |= (uint8_t)(1u << row);
  }
  if (kind == 0x205 && r204_retained_trail_owner(m->model, actor, 1)) {
    /* CORE58 EST belongs to the stable bank, not the retiring EM05 DAT.
     * Continue the existing stopped emitter destructor by its own serial. */
    const unsigned slot = emitters[j], off = (slot >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (slot & 31);
    *m = (emitter_metadata){.record = m->record,
                            .serial = m->serial,
                            .associated = 1,
                            .initialized = 1,
                            .first_esp_child = -1,
                            .cleanup_stage = (w(native->emitters + 0x26040 + off) & bit) ? 1 : 2};
    continue;
  }
  *m = (emitter_metadata){.serial = m->serial,
                          .associated = 1,
                          .quiesced = 1,
                          .first_esp_child = -1,
                          .stopped_stage7_tag = stage7_tag,
                          .stopped_r700_wave_tag = r700_wave_tag,
                          .stopped_om364_fuse = (uint8_t)om364,
                          .stopped_heat_ready = heat_ready_rows[emitters[j]],
                          .stopped_om359_index = kind == 0x359 ?
                              (uint8_t)(w(native->emitters + emitters[j] * 0x260 + 0x18c) >> 16) : 0,
                          .stopped_em26_stun = em26_stun,
                          .stopped_pod = (uint8_t)om3ae,
                          .stopped_em11 = em11_rows[emitters[j]],
                          .stopped_emad = emad_rows[emitters[j]],
                          .stopped_em30 = (uint8_t)em30,
                          .stopped_om3bb_index = om3bb ?
                            (uint8_t)(w(native->emitters + emitters[j]*0x260 + 0x18c)>>16) : 0,
                          .stopped_em79 =
                              (uint8_t)(m->mixed803.entry && kind == 0x279 ? m->mixed803.tag >> 16 : 0),
                          .r703_attack = kind == 0x21f ? m->r703_attack : 0};
 }
 for(unsigned j=0;j<particle_count;j++){
  esp_metadata *m=native->esps+particles[j];
  if (om3b8) {
    /* State4 event retirement can run Effects again, unlike State5's
    * imminent arena reset. The complete scan above proved the actual
    * registered69:4/9 row, initialized type, paused/hidden mask and
    * empty links before ending any borrow. Preserve only the serial and
    * concrete destructor type, not a quiesced slot invisible to2FB0E8.
    * The original masks still perform paused -> hidden -> virtual dtor.
    * Type14 retains its separately registered native child by serial. */
    const uint32_t serial = m->serial;
    const uint8_t type = m->type;
    *m = (esp_metadata){.serial = serial,
                        .associated = 1,
                        .initialized = 1,
                        .type = type,
                        .em11_cleanup = 1,
                        .parent_emitter = -1,
                        .previous = -1,
                        .next = -1};
  } else if (kind == 0x2ad && m->type == 0) {
    /* The complete EMAD preflight above authenticated D7:1, its original
     * EST row, initialized ESP00 and paused/hidden masks with no links.
     * A State4 door transition still runs 2FB0E8 before arena reset.
     * Its base 2FBE28 destructor reads no actor, DAT or texture. End those
     * borrows now, but retain the serial/type until the original hidden
     * traversal calls the destructor and clears the active bit itself. */
    const uint32_t serial = m->serial;
    *m = (esp_metadata){.serial = serial,
                        .associated = 1,
                        .initialized = 1,
                        .type = 0,
                        .parent_emitter = -1,
                        .previous = -1,
                        .next = -1};
  } else if (kind == 0x205 && r204_retained_trail_owner(m->heat_model, actor, 1)) {
    /* The exact issued CORE58 rows and all paused/unlinked children
     * passed preflight; native trail allocations were released above.
     * State4 still runs the original hidden virtual destructor. */
    const uint32_t serial = m->serial;
    const uint8_t type = m->type;
    *m = (esp_metadata){.serial = serial,
                        .associated = 1,
                        .initialized = 1,
                        .type = type,
                        .parent_emitter = -1,
                        .previous = -1,
                        .next = -1};
  } else {
    *m = (esp_metadata){.serial = m->serial,
                        .associated = 1,
                        .quiesced = 1,
                        .parent_emitter = -1,
                        .previous = -1,
                        .next = -1};
  }
 }
 return GH_EFFECT_OK;
}


/* After the final destruction bit, 300628 calls 3028E8 directly.
 * Its stopped type-0 emitter still needs its own payload and EST row,
 * but it does not read the attached actor or model again. */
gh_effect_status gh_effect_create_quiesce_actor_room_exit(gh_game_effects *effects,
                                                          const gh_title_player_view *actor)
{
  return quiesce_actor(effects, actor, 0);
}

gh_effect_status gh_effect_om364_finish_fuse(gh_game_effects *e, const gh_title_player_view *actor)
{
  int borrowed;
  if (gh_effect_create_actor_has_live_refs(e, actor, &borrowed))
    return GH_EFFECT_ARGUMENT;
  if (!borrowed)
    return GH_EFFECT_OK;
  if (!r700_om364_retiring_actor(e, actor))
    return GH_EFFECT_UNSUPPORTED;
  return quiesce_actor(e, actor, 1);
}

static void detach_destroying_emitters(struct gh_effect_native *n,
 const gh_title_player_view *actor)
{
 for(unsigned i=0;i<256;i++){
  const unsigned off=(i>>5)*4;
  const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->emitters+0x26000+off)&w(n->emitters+0x26040+off)&bit))continue;
  emitter_metadata *m=n->slots+i;
  if(!m->associated||!m->initialized||m->quiesced||!m->record||
     m->first_esp_child!=-1||!attaches_actor(m->actor,m->selector,actor))continue;
  const uint8_t *p=n->emitters+(size_t)i*0x260;
  if(w(p+0xf0)!=0x44fd58||!(w(p+0x114)&0x40000000u)||
     w(p+4)||w(p+8)||w(p+0x10))continue;
  if(w(p+0x18c)==0x000c00c2u){
   /* EV33 retires EM6A before the next 300628 destroy pass. The
    * final child is unlinked and the emitter has its destroy bit.
    * Preserve its one immutable EST row outside the retiring bank.
    * 3028E8 still owns the slot and its serial. */
   gh_effect_emitter_view v;
   if(gh_effect_create_emitter_at(n->owner,i,&v)||!gh_effect_em6a_entry_emitter_is_bound(&v))continue;
   if(n->retiring_c2_known&&memcmp(n->retiring_c2_row,m->record,sizeof(n->retiring_c2_row)))continue;
   memcpy(n->retiring_c2_row,m->record,sizeof(n->retiring_c2_row));
   n->retiring_c2_known=1;
   *m=(emitter_metadata){.record=n->retiring_c2_row,.serial=m->serial,.associated=1,
        .initialized=1,.first_esp_child=-1,.cleanup_stage=1};
   continue;
  }
  if(m->ambient_member){
   /* Mint cleanup-only ownership while the original native part is live. */
   if(!ambient_emitter_actor_live(m))continue;
   m->cleanup_stage=1;
  }
  m->actor=NULL;
  m->selector=NULL;
  m->model=NULL;
  m->part_index=0;
  m->part_handle=0;
 }
}

/* Called only after the particle's origin and detached links have been
 * checked. Keep the original 2FB0E8/2FEC38 inputs until natural expiry. */
static int retain_actor_display(esp_metadata *m,const uint8_t *p)
{
 float tint;memcpy(&tint,p+0x24c,4);
 if(!isfinite(tint))return 0;
 m->retired_actor=(gh_effect_retired_actor){.flags=w(p+0x250),.tint_alpha=tint,
    .opacity={p[0x2b6],p[0x2b7],p[0x2bc]},.valid=1};
 m->actor=m->selector=NULL;
 return 1;
}

#include "game_effect_r200_linked_lights.inc"

/* REL1150 releases the broken tower after EV7B. Its unlinked room
 * bank sprites still own their world transforms. The emitter slot may
 * already have been reused by a different cut, so use the stored owner. */
gh_effect_status gh_effect_create_detach_ol0e_debris(gh_game_effects *e, const gh_actor_model *model)
{
  const gh_om_object *o = gh_ol0e_registered_owner(model, NULL);
  if (!o || !model->work || model->work->room != 0x700 || !e)
    return GH_EFFECT_ARGUMENT;
  if (!e->native)
    return GH_EFFECT_OK;
  if (e->native->owner != e)
    return GH_EFFECT_ARGUMENT;
  const gh_title_player_view *actor = &o->view;
  /* 172850 substate 6 clears the substate bytes and enters 173198.
   * Its normal removal can precede the last detached sprite, just as
   * an EV7B clear during the break can. Only the faded tower qualifies. */
  const int removed = w(actor->bytes + 0x2f4) == 3 && (int16_t)h(actor->bytes + 0xd94) <= 0 &&
                      (w(actor->bytes + 0x250) & 0xe0000002u) == 0xe0000002u;
  if ((w(actor->bytes + 0x250) & 0xa0000000u) != 0xa0000000u || (actor->bytes[0x2f4] != 2 && !removed))
    return GH_EFFECT_OK;
  for (unsigned i = 0; i < 1024; i++) {
    esp_metadata *m = e->native->esps + i;
    if (m->actor != actor || m->selector != actor || !m->associated || m->quiesced || !m->initialized ||
        m->type || m->object_profile != 0x000b0001u || m->object.model != model ||
        m->object.handle != o->handle || m->parent_emitter != -1 || m->parent_serial || m->previous != -1 ||
        m->next != -1 || !m->target120_known_null || m->light_part ||
        (m->heat_model && m->heat_model != model) || !m->emitter_serial)
      continue;
    gh_effect_esp_view v;
    if (gh_effect_create_esp_at(e, i, &v) || !om350_particle_bound(e, &v))
      continue;
    const uint8_t *p = v.payload;
    if (w(p + 4) || w(p + 8) || w(p + 12) || w(p + 16) || w(p + 0x114) || w(p + 0x120))
      continue;
    if (!retain_actor_display(m, actor->bytes))
      return GH_EFFECT_UNSUPPORTED;
    m->object = (object_effect_owner){0};
    m->source = (gh_object_source_witness){0};
    m->heat_model = NULL;
  }
  return GH_EFFECT_OK;
}

#include "game_effect_r406_retire.inc"

/* 290770 can release an entire living group during an event. A stopped
 * emitter already in the pause mask will never run Move again. Unlinked
 * particles keep their tint and opacity until their own final pass. */
gh_effect_status gh_effect_create_detach_event_enemy(gh_game_effects *e,const gh_actor_model *model)
{
 if(!e||!model)return GH_EFFECT_ARGUMENT;
 if(!e->native||!model->work||(model->work->room!=0x101&&model->work->room!=0x200&&
    !(model->work->room==0x204&&model->enemy_entry&&
      r204_retained_trail_owner(model,&model->enemy_entry->object.view,1)))||
    !model->enemy_entry||model->enemy_entry->published||
    !gh_enemy_entry_model_has_marked_resource(model))return GH_EFFECT_OK;
 struct gh_effect_native *n=e->native;
 if(n->owner!=e)return GH_EFFECT_ARGUMENT;
 const gh_title_player_view *actor=&model->enemy_entry->object.view;
 const uint8_t *p=actor->bytes;
 if(actor->size<0x1978||actor->original_vtable214!=0x4479c8||
    (w(p+0x250)&0xe0000002u)!=0xe0000002u||(int16_t)h(p+0x54a)<=0)return GH_EFFECT_OK;
 if (model->work->room == 0x200 && gh_enemy_entry_r101_devil_matches(model->enemy_entry, p))
   return r200_retain_aura(e, model, actor);
 const int r200_event =
     r200_marked_attack_owner(model, actor, 0) && (model->enemy_entry->request.dependency_kind == 0x200 ||
                                                   model->enemy_entry->request.dependency_kind == 0x201);
 if (model->work->room == 0x200 && !r200_event) {
   if (r200_marked_attack_owner(model, actor, 0) &&
       r200_ground_runtime(&model->enemy_entry->request, w(p + 0x564)))
     for (unsigned i = 0; i < 256; i++)
       r200_retain_linked_light(e, model, actor, i);
   return GH_EFFECT_OK;
 }
 for(unsigned i=0;i<256;i++){
  if(r200_event&&r200_retain_linked_light(e,model,actor,i))continue;
  emitter_metadata *m=n->slots+i;
  if(m->actor!=actor||m->selector!=actor||!m->initialized||m->first_esp_child!=-1)continue;
  const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  const unsigned off=4*(i>>5);
  if(!(w(n->emitters+0x26020+off)&bit))continue;
  gh_effect_emitter_view v;
  if(gh_effect_create_emitter_at(e,i,&v)||v.model!=model)continue;
  const uint8_t *x=v.payload;
  if(w(x+0xf0)!=0x44fd58u||!(w(x+0x114)&0x40000000u)||w(x+4)||w(x+8)||w(x+0x10))continue;
  const uint32_t tag=w(x+0x18c);
  if(!(((tag==0xb0058||tag==0xc0058)&&m->ambient_member&&gh_effect_enemy_light_emitter_is_bound(e,&v))||
       (tag==0x310058&&gh_effect_r200_attack_emitter_is_bound(e,&v))||
       (r200_event&&r200_marked_attack_owner(model,actor,tag>>16)&&
        gh_effect_r200_attack_emitter_is_bound(e,&v))||
       (tag==0x30058&&m->burst.handle&&gh_effect_devil_emitter_is_bound(e,&v))))continue;
  /* Retain just the metadata required by 3028E8. Do not retire the
   * slot here or let a new emitter inherit its serial. */
  *m=(emitter_metadata){.record=m->record,.serial=m->serial,.associated=1,
      .initialized=1,.first_esp_child=-1,.cleanup_stage=(w(n->emitters+0x26040+off)&bit)?1:2};
 }
 for(unsigned i=0;i<1024;i++){
  esp_metadata *m=n->esps+i;
  if(m->actor!=actor||m->selector!=actor||!m->initialized||!m->emitter_serial||
     m->emitter_slot>=256||m->parent_emitter!=-1||m->parent_serial||m->previous!=-1||
     m->next!=-1||!m->target120_known_null)continue;
  gh_effect_esp_view v;
  if(gh_effect_create_esp_at(e,i,&v))continue;
  const uint8_t *x=v.payload;
  if(w(x+4)||w(x+8)||w(x+12)||w(x+16)||w(x+0x114)||w(x+0x120))continue;
  const uint32_t tag=w(x+0x23a);
  if(!(((tag==0xb0058||tag==0xc0058||tag==0xd0058||tag==0x6d0058)&&m->enemy_ambient_member&&!m->type&&
        gh_effect_enemy_light_esp_is_bound(e,&v))||
       (tag==0x310058&&(!m->type||m->type==9||m->type==0x1a)&&gh_effect_r200_attack_esp_is_bound(e,&v))||
       (r200_event&&r200_marked_attack_esp(e,&v,model,actor))||
       (tag==0x30058&&m->burst.handle&&gh_effect_devil_esp_is_bound(e,&v))))continue;
  if(!retain_actor_display(m,p))return GH_EFFECT_UNSUPPORTED;
  if (r200_event) {
    /* Same historical row/serial, now freed from its retired EMS actor. */
    m->r200_attack_member = (uint8_t)(tag >> 16);
    m->heat_model = NULL;
  }
  m->light_part=NULL;
  m->burst=(burst_owner){0};
  m->source=(gh_object_source_witness){0};
 }
 return GH_EFFECT_OK;
}

gh_effect_status gh_effect_create_prepare_actor_retirement(gh_game_effects *e,
 const gh_title_player_view *actor)
{
 if(!e||!actor||!actor->bytes)return GH_EFFECT_ARGUMENT;
 if(!e->native||actor->size<0x254||
    (w(actor->bytes+0x250)&0xa0000000u)!=0xa0000000u)return GH_EFFECT_OK;
 struct gh_effect_native *n=e->native;
 if(n->owner!=e)return GH_EFFECT_ARGUMENT;
 /* Stop/unlink already committed; use the common paused masks and
  *destructor-owned sweep, never free or erase a live particle here.*/
 if (r700_om364_retiring_actor(e, actor) && (w(actor->bytes + 0x250) & 0xe0000000u) == 0xe0000000u)
   return gh_effect_create_quiesce_actor_room_exit(e, actor);
 detach_destroying_emitters(n,actor);
 gh_effect_status r406=detach_r406_event_sprites(e,actor);if(r406)return r406;
 /* 2908C0 can unpublish the grenade thrower while his 58:5D
  * sprites are still moving. They are independent of the stopped
  * emitter, and own a CORE row. Keep the final display inputs for
  * their remaining lifetime without consulting a recycled slot. */
 if (em0f_route_effect_room(actor) == 0x700 && (w(actor->bytes + 0x250) & 0xe0000000u) == 0xe0000000u) {
   for (unsigned i = 0; i < 1024; i++) {
     esp_metadata *m = n->esps + i;
     if (m->actor != actor || m->selector != actor || !m->associated || !m->initialized || m->quiesced ||
         !m->emitter_serial || m->emitter_slot >= 256 || m->type != 0x1a || m->parent_emitter != -1 ||
         m->parent_serial || m->previous != -1 || m->next != -1 || m->heat.pools || m->trail_pools ||
         !m->target120_known_null)
       continue;
     gh_effect_esp_view v;
     if (gh_effect_create_esp_at(e, i, &v) || w(v.payload + 0x23a) != 0x005d0058u ||
         !stopped_wave_dust(e, &v, actor))
       continue;
     const uint8_t *p = v.payload;
     if (w(p + 0xf0) != 0x44f270u || w(p + 4) || w(p + 8) || w(p + 12) || w(p + 16) || w(p + 0x114) ||
         w(p + 0x120) || (w(p + 0x11c) & 0x80u))
       continue;
     if (!retain_actor_display(m, actor->bytes))
       return GH_EFFECT_UNSUPPORTED;
     m->heat_model = NULL;
     m->light_part = NULL;
     m->source = (gh_object_source_witness){0};
   }
 }
 /* R500 releases EMA2 for EV5D. The seven room-bank 01:02 rows
  * emit world sprites with independent 30-frame lifetimes. Once the
  * native list is unlinked, only display state outlives the actor. */
 if (actor->size == 0x1610 && actor->original_vtable214 == 0x448ca0 &&
     (w(actor->bytes + 0x250) & 0xe0000000u) == 0xe0000000u) {
   for (unsigned i = 0; i < 1024; i++) {
     esp_metadata *m = n->esps + i;
     if (m->actor != actor || m->selector != actor || !m->drinking.entry || !m->initialized ||
         m->quiesced || m->type != 0x1a || m->parent_emitter != -1 || m->parent_serial ||
         m->previous != -1 || m->next != -1 || !m->target120_known_null || !m->emitter_serial ||
         m->emitter_slot >= 256 || m->heat.pools || m->trail_pools)
       continue;
     gh_effect_esp_view v;
     if (gh_effect_create_esp_at(e, i, &v) || !gh_effect_r500_drinking_esp_is_bound(e, &v) ||
         m->drinking.entry->published)
       continue;
     const uint8_t *p = v.payload;
     if (w(p + 0xf0) != 0x44f270u || w(p + 4) || w(p + 8) || w(p + 12) || w(p + 16) || w(p + 0x114) ||
         w(p + 0x120))
       continue;
     if (!retain_actor_display(m, actor->bytes))
       return GH_EFFECT_UNSUPPORTED;
     m->heat_model = NULL;
     m->light_part = NULL;
     m->source = (gh_object_source_witness){0};
     m->drinking = (r500_drinking_effect_owner){0};
     m->drinking_retired = 1;
   }
 }
 /* ReleaseEmAll/290770 can retire a still-living EM76 during the intro,
  * before the State5 room-exit pass. Detach only genuine5C world ESP1A
  * children whose native part/target/list links have already ended. */
 for (unsigned i = 0; i < 1024; i++) {
   esp_metadata *m = n->esps + i;
   const gh_actor_model *model = m->heat_model;
   if (m->actor != actor || m->selector != actor || !m->initialized || m->quiesced || m->type != 0x1a ||
       m->parent_emitter != -1 || m->parent_serial || m->previous != -1 || m->next != -1 ||
       !m->target120_known_null || !m->emitter_serial || m->emitter_slot >= 256 || !model ||
       !model->enemy_entry || model->enemy_entry->published ||
       !gh_enemy_entry_model_has_marked_resource(model) || !r603_short_carrier(model, actor) ||
       !r603_c8_source_live(model, &m->source))
     continue;
   gh_effect_esp_view view;
   if (gh_effect_create_esp_at(e, i, &view) || w(view.payload + 0x23a) != 0x005c0058u ||
       !gh_effect_em00_attack_esp_is_bound(e, &view))
     continue;
   const uint8_t *p = view.payload;
   if (w(p + 0xf0) != 0x44f270u || w(p + 0x10c) || w(p + 4) || w(p + 8) || w(p + 12) || w(p + 16) ||
       w(p + 0x114) || w(p + 0x120))
     continue;
   if (!retain_actor_display(m, actor->bytes))
     return GH_EFFECT_UNSUPPORTED;
   m->light_part = NULL;
   m->heat_model = NULL;
   m->source = (gh_object_source_witness){0};
   m->short_strike_retired = 1;
 }

 /* R603 split/erase marks an actor before its world-space C8 children
  * finish. Only already-unlinked, source-authenticated children retire the
  * actor borrow; they retain their display values and actual DAT epoch. */
 for (unsigned i = 0; i < 1024; i++) {
   esp_metadata *m = n->esps + i;
   if (!m->r603_c8_member || m->actor != actor || m->selector != actor || !m->initialized || m->quiesced ||
       m->parent_emitter != -1 || m->parent_serial || m->previous != -1 || m->next != -1 ||
       !m->target120_known_null || !m->heat_model || !m->heat_model->enemy_entry ||
       m->heat_model->enemy_entry->published || !gh_enemy_entry_model_has_marked_resource(m->heat_model))
     continue;
   gh_effect_esp_view v;
   if (gh_effect_create_esp_at(e, i, &v) || r603_c8_esp(e, &v) != 1)
     continue;
   const uint8_t *p = v.payload;
   if (w(p + 4) || w(p + 8) || w(p + 12) || w(p + 16) || w(p + 0x114) || w(p + 0x120))
     continue;
   if (!retain_actor_display(m, actor->bytes))
     return GH_EFFECT_UNSUPPORTED;
   m->light_part = NULL;
   m->heat_model = NULL;
 }

 /* EV22/EV26 can mark the dead leader before its last dust and sparks
  * expire. Unlinked particles already own their transforms. Keep the
  * original opacity inputs, but release the retired model borrow. */
 if(actor->size>=0x1978&&!h(actor->bytes+0x54a)&&w(actor->bytes+0x2f4)==0x60202u&&
    (w(actor->bytes+0x564)==0x260||w(actor->bytes+0x564)==0x264)&&
    (w(actor->bytes+0x250)&0xe0000002u)==0xe0000002u){
  for(unsigned i=0;i<1024;i++){
   esp_metadata *m=n->esps+i;
   if(m->actor!=actor||m->selector!=actor||!m->initialized||m->quiesced||
      (m->type!=0x1a&&m->type!=0x15)||late_part_profile(m->object_profile)<3||
      m->parent_emitter!=-1||m->parent_serial||m->previous!=-1||m->next!=-1||
      !m->emitter_serial||m->emitter_slot>=256||!m->target120_known_null)continue;
   gh_effect_esp_view v;
   if(gh_effect_create_esp_at(e,i,&v)||!late_part_esp_bound(e,&v))continue;
   const gh_actor_model *model=m->heat_model;
   if(model->enemy_entry->published||!gh_enemy_entry_model_has_marked_resource(model))continue;
   const uint8_t *p=v.payload;
   if(w(p+4)||w(p+8)||w(p+12)||w(p+16)||w(p+0x114)||w(p+0x120)||(w(p+0x11c)&0x80u))continue;
   if(!retain_actor_display(m,actor->bytes))return GH_EFFECT_UNSUPPORTED;
   m->light_part=NULL;m->heat_model=NULL;m->r203_owner=(burst_owner){0};
   m->source=(gh_object_source_witness){0};
  }
 }
 if(actor->size>=0x1978&&h(actor->bytes+0x2fe)==0x220&&w(actor->bytes+0x2f4)==0x00040202u){
  /* Before the backing is freed, keep the final 2FB0E8/2FEC38
   * inputs, not a raw reference to the released model or emitter slot. */
  for(unsigned i=0;i<1024;++i){
   esp_metadata *m=n->esps+i;
   if(m->actor!=actor||!m->burst.handle||!burst_particle_after_unlink(e,i))continue;
   if(!retain_actor_display(m,actor->bytes))return GH_EFFECT_UNSUPPORTED;
   m->burst=(burst_owner){0};
   m->source=(gh_object_source_witness){0};
  }
 }
 const int arena_stun=r103_em0a_effect_actor(actor)&&w(actor->bytes+0x2f4)==0x00040202u&&
    !h(actor->bytes+0x54a)&&(w(actor->bytes+0x250)&0xe0008000u)==0xe0000000u;
 const int em26_stun_actor = actor->size >= 0x1978 && actor->original_vtable214 == 0x4479c8 &&
                             w(actor->bytes + 0x214) == 0x4479c8 &&
                             ((w(actor->bytes + 0x564) == 0x226 &&
                               (h(actor->bytes + 0x2fe) == 0x276 || h(actor->bytes + 0x2fe) == 0x21d)) ||
                              (w(actor->bytes + 0x564) == 0x276 && h(actor->bytes + 0x2fe) == 0x276));
 const int side_stun=r101_side_em00_effect_actor(actor)&&w(actor->bytes+0x2f4)==0x00040202u&&
 !h(actor->bytes+0x54a)&&(w(actor->bytes+0x250)&0xe0008000u)==0xe0000000u;
if ((em26_stun_actor || arena_stun || side_stun || r101_wave4_em27_actor(actor) ||
      r102_em03_stun_effect_actor(actor)) &&
     actor->bytes[0x2f4] == 2) {
   /* 2FCB88 already detached this CORE04 trail's transform. Its world-space
   * history and lifetime remain active after 30F5A0 frees the actor. */
   for (unsigned i = 0; i < 1024; ++i) {
     const unsigned off = (i >> 5) * 4;
     const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
     if (!(w(n->esp + 0x100000 + off) & bit))
       continue;
     esp_metadata *m = n->esps + i;
     if (!m->associated || !m->initialized || !m->player_attachment ||
         (em26_stun_actor ? (!m->em26_stun || (m->type != 0 && m->type != 9)) : m->type != 9) ||
         (em26_stun_actor ? !om_effect_pair(m->actor,m->selector,actor)
                          : (m->actor != actor || m->selector != actor)) ||
         m->parent_emitter != -1 || m->previous != -1 || m->next != -1 ||
         (em26_stun_actor &&
          (m->parent_serial || !m->emitter_serial || m->emitter_slot >= 256 || !m->target120_known_null)))
       continue;
     const uint8_t *payload = n->esp + (size_t)i * 0x400;
     if (side_stun && (m->parent_serial || !m->emitter_serial || m->emitter_slot >= 256 || w(payload + 4) ||
                       !m->target120_known_null))
       continue;
     if (arena_stun &&
         (!m->arena_stun_stamp || m->arena_stun_stamp != h(actor->bytes + 0x640) || !m->emitter_serial ||
          m->emitter_slot >= 256 || w(payload + 4) || !m->target120_known_null))
       continue;
     if (w(payload + 0x23a) != 0x00040000u || w(payload + 0x10c) != 3 || !(w(payload + 0x11c) & 0x8000u) ||
         w(payload + 0x114) || w(payload + 0x120) || !gh_effect_player_stun_row(m->record))
       continue;
     if (!retain_actor_display(m, actor->bytes))
       return GH_EFFECT_UNSUPPORTED;
#ifdef GH_NATIVE_STARTUP_QA
   if(arena_stun)fprintf(stderr,"QA_R103_STUN_RETIRED_TRAIL {\"stamp\":%u,\"slot\":%u,\"serial\":%u,\"source_serial\":%u}\n",
      m->arena_stun_stamp,i,m->serial,m->emitter_serial);
   if(r102_em03_stun_effect_actor(actor))fprintf(stderr,"QA_R102_STUN_RETIRED_SPRITE slot=%u serial=%u detached=1 tag=%08X\n",i,m->serial,w(payload+0x23a));
#endif
  }
 }
 const int opening20=r100_stamp20_dead_actor(actor)&&w(actor->bytes+0x2f4)==0x00040202u;
 const int opening=opening20||(actor->size>=0x644&&actor->original_vtable214==0x4479c8&&
    (w(actor->bytes+0x2fc)>>16)==0x202&&w(actor->bytes+0x564)==0x203&&
    (w(actor->bytes+0x640)&0xffffu)==19);
 const int r102_ground=(r102_gate_guard_effect_actor(actor)||em00_escape_effect_room(actor)==0x102||
    r102_gate_em0a_ground_actor(actor)||r102_em03_death_actor(actor))&&actor->bytes[0x2f4]==2;
 /* The ESP remains authenticated by the 58:02 ground emitter at allocation. */
 const int side_em02=actor->size>0x1650&&actor->original_vtable214==0x4479c8&&
     (w(actor->bytes+0x2fc)>>16)==0x202&&w(actor->bytes+0x564)==0x202&&
     (w(actor->bytes+0x640)&0xffffu)==0x27&&actor->bytes[0x1650]==6;
 const int side_ground=(r101_side_em00_effect_actor(actor)||r101_side_em03_effect_actor(actor)||
     side_em02||r101_wave4_em27_actor(actor))&&
     actor->bytes[0x2f4]==2;
 const int em03_retained=r104_charge_actor(actor)&&actor->bytes[0x2f4]==2&&
    actor->bytes[0x2f5]==2&&actor->bytes[0x2f6]==6&&actor->bytes[0x2f7]==0&&
    (w(actor->bytes+0x250)&0xe0010000u)==0xe0010000u;
 const int md2_ground=actor->size>=0x1651&&w(actor->bytes+0x564)==0x20a;
 const int r202_ground=actor->size>=0x186c&&actor->original_vtable214==0x4479c8&&
    h(actor->bytes+0x2fe)==0x203&&w(actor->bytes+0x564)==0x251&&
    !h(actor->bytes+0x640)&&actor->bytes[0x1650]==11&&!actor->bytes[0x1651]&&
    w(actor->bytes+0x2f4)==0x60202&&!h(actor->bytes+0x54a)&&
    (w(actor->bytes+0x250)&0xe0010002u)==0xe0010002u;
 /* EV14 releases stamp zero before both 58:02 children have aged out.
  * The dependency was recorded while the original emitter was still live. */
 const int r302_ground=actor->size>=0x186c&&actor->original_vtable214==0x4479c8&&
    h(actor->bytes+0x2fe)==0x252&&w(actor->bytes+0x564)==0x252&&!h(actor->bytes+0x640)&&
    w(actor->bytes+0x1644)==0x40080000u&&w(actor->bytes+0x1648)==0x252&&!w(actor->bytes+0x164c)&&
    !h(actor->bytes+0x1650)&&w(actor->bytes+0x2f4)==0x60202&&!h(actor->bytes+0x54a)&&
    (w(actor->bytes+0x250)&0xe0010002u)==0xe0010002u;
 const int r203_ground=actor->size>=0x1978&&actor->original_vtable214==0x4479c8&&
    h(actor->bytes+0x2fe)==0x206&&w(actor->bytes+0x564)==0x21c&&
    h(actor->bytes+0x640)==2&&actor->bytes[0x1650]==12&&actor->bytes[0x1651]==2&&
    w(actor->bytes+0x2f4)==0x60202&&!h(actor->bytes+0x54a)&&
    (w(actor->bytes+0x250)&0xe0010002u)==0xe0010002u;
 /* The registry is already unpublished here. The private ESP birth
  * witness below, rather than a fresh live-enemy lookup, owns this reader. */
 const unsigned escort_stamp=actor->size>=0x1898?h(actor->bytes+0x640):0;
 const int r201_operator_ground =
     actor->size >= 0x1898 && actor->original_vtable214 == 0x4479c8 && h(actor->bytes + 0x2fe) == 0x208 &&
     w(actor->bytes + 0x564) == 0x206 && escort_stamp == 6 && !actor->bytes[0x1650] &&
     actor->bytes[0x1651] == 6 && !w(actor->bytes + 0x1644) && w(actor->bytes + 0x1648) == 0x206 &&
     !w(actor->bytes + 0x164c) && w(actor->bytes + 0x2f4) == 0x40202u && !h(actor->bytes + 0x54a) &&
     w(actor->bytes + 0x17ac) && w(actor->bytes + 0x17ac) <= w(actor->bytes + 0x17b4) &&
     (w(actor->bytes + 0x17b4) == 3 || w(actor->bytes + 0x17b4) == 4) && !actor->bytes[0x17c3] &&
     (w(actor->bytes + 0x250) & 0xe0010000u) == 0xe0010000u;
 const int r202_escort_ground =
     r201_operator_ground ||
     (actor->size >= 0x1898 && actor->original_vtable214 == 0x4479c8 &&
      ((h(actor->bytes + 0x2fe) == 0x203 && (escort_stamp == 1 || escort_stamp == 2) &&
        !actor->bytes[0x1650] && w(actor->bytes + 0x1644) == 0x04000000u) ||
       (h(actor->bytes + 0x2fe) == 0x208 && (escort_stamp == 2 || escort_stamp == 3) &&
        actor->bytes[0x1650] == 14 && w(actor->bytes + 0x1644) == 0x40020000u)) &&
      w(actor->bytes + 0x564) == 0x205 && actor->bytes[0x1651] == escort_stamp &&
      w(actor->bytes + 0x1648) == 0x205 && !w(actor->bytes + 0x164c) &&
      w(actor->bytes + 0x2f4) == 0x40202u && !h(actor->bytes + 0x54a) && w(actor->bytes + 0x17ac) &&
      w(actor->bytes + 0x17ac) <= w(actor->bytes + 0x17b4) &&
      (w(actor->bytes + 0x17b4) == 3 ||
       (w(actor->bytes + 0x17b4) == 4 && h(actor->bytes + 0x2fe) == 0x208)) &&
      !actor->bytes[0x17c3] && (w(actor->bytes + 0x250) & 0xe0010000u) == 0xe0010000u);
 /* The 58:02 children of R102 EMS04 already own their world transform.
  * The per-particle ground_dependency below was certified at live birth;
  * do not inspect its now-reused emitter slot to recover an owner. */
 const int r102_exchange_ground=actor->size>=0x186c&&actor->original_vtable214==0x4479c8&&
    h(actor->bytes+0x2fe)==0x202&&w(actor->bytes+0x564)==0x227&&h(actor->bytes+0x640)==4&&
    !actor->bytes[0x1650]&&actor->bytes[0x1651]==4&&!w(actor->bytes+0x1644)&&
    w(actor->bytes+0x1648)==0x200&&w(actor->bytes+0x164c)==1&&
    w(actor->bytes+0x2f4)==0x40202&&!h(actor->bytes+0x54a)&&
    actor->bytes[0x17b9]==2&&actor->bytes[0x17ba]==2&&actor->bytes[0x17bb]==1&&
    actor->bytes[0x17bc]==2&&actor->bytes[0x17bd]==2;
 const int registered_ground=actor->size>=0x1651&&actor->original_vtable214==0x4479c8&&
    (w(actor->bytes+0x2fc)>>16)==0x202&&
    (r102_exchange_ground||md2_ground||(w(actor->bytes+0x564)==0x227&&h(actor->bytes+0x640)==2&&!actor->bytes[0x1650]&&
      w(actor->bytes+0x2f4)==0x40202)||(w(actor->bytes+0x564)>=0x200&&w(actor->bytes+0x564)<=0x203))&&
    !(w(actor->bytes+0x548)>>16)&&actor->bytes[0x2f4]==2;
 const int legacy=opening||r102_ground||em03_retained||side_ground;
 /* Unpublished R400: canonical placement/TXE below and per-particle
  * dependency retain the immutable qualification captured at live birth. */
 const int r400_ground =
     actor->size >= 0x1978 && actor->original_vtable214 == 0x4479c8 && h(actor->bytes + 0x2fe) == 0x210 &&
     !actor->bytes[0x1650] && !w(actor->bytes + 0x1644) && w(actor->bytes + 0x2f4) == 0x40202u &&
     !h(actor->bytes + 0x54a) && w(actor->bytes + 0x17ac) && w(actor->bytes + 0x17ac) <= 3 &&
     w(actor->bytes + 0x17b4) == 3 && (w(actor->bytes + 0x250) & 0xe0010000u) == 0xe0010000u;
 /* Room/player-failure exit can mark a living EM42 while its original
  * unlinked landing dust still owns tint/opacity. Each particle below
  * must carry the immutable real R607 resource captured before unlink. */
 const int r607_ground =
     actor->size >= 0x1978 && actor->original_vtable214 == 0x4479c8 && h(actor->bytes + 0x2fe) == 0x242;
 /* 25EA54/25EAF0 leave unlinked CORE58:02 sprites alive after the
  * EMS unpublishes the receiver. Validate the saved birth on each sprite. */
 const int r702_ground = actor->size >= 0x1978 && actor->original_vtable214 == 0x4479c8 &&
                         h(actor->bytes + 0x2fe) == 0x21e && w(actor->bytes + 0x2f4) == 0x40202 &&
                         !h(actor->bytes + 0x54a) && (w(actor->bytes + 0x16d4) & 0x101002u) == 2u &&
                         actor->bytes[0x531] == 0xff && (h(actor->bytes + 0x62c) & 4u);
 /* R701 keeps the source EM1D wall C1 after successful25FE30. Its
  * immutable birth and resource below own these world-space58:02 children. */
 const unsigned r701_stamp = actor->size >= 0x1978 ? h(actor->bytes + 0x640) : 0;
 const int r701_ground =
     actor->size >= 0x1978 && actor->original_vtable214 == 0x4479c8 && h(actor->bytes + 0x2fe) == 0x21d &&
     w(actor->bytes + 0x2f4) == 0x40202u && !h(actor->bytes + 0x54a) && w(actor->bytes + 0x560) == 0x3e3 &&
     ((w(actor->bytes + 0x564) == 0x22a && (r701_stamp == 1 || r701_stamp == 6)) ||
      (w(actor->bytes + 0x564) == 0x225 && r701_stamp == 5)) &&
     !(w(actor->bytes + 0x16d0) & 0x200u) && (w(actor->bytes + 0x16d4) & 0x101002u) == 2u &&
     actor->bytes[0x531] == 0xff && (h(actor->bytes + 0x62c) & 4u);
 /* R802 standing deaths release the emitter before its unlinked dust.
  * Validate the live MD0 source at birth and the final actor at teardown. */
 const int r802_ground =
     actor->size >= 0x1978 && actor->original_vtable214 == 0x4479c8 && h(actor->bytes + 0x2fe) == 0x23a &&
     w(actor->bytes + 0x564) == 0x23a && !h(actor->bytes + 0x54a) &&
     ((w(actor->bytes + 0x2f4) == 0x40202 && actor->bytes[0x531] == 0xff &&
       (h(actor->bytes + 0x62c) & 4u)) ||
      /*Room-death dispatch can retire the real falling corpse
                           *before fade: actual state10102, actor markE0000022. */
      (w(actor->bytes + 0x2f4) == 0x10102u && (w(actor->bytes + 0x250) & 0xe0000022u) == 0xe0000022u));
 /* The dust can outlive the enemy manager slot that created it.
  * The particle birth/resource witness below supplies exact ownership. */
 const int standing_dust =
     actor->size >= 0x1978 && actor->original_vtable214 == 0x4479c8 && !h(actor->bytes + 0x54a) &&
     (h(actor->bytes + 0x2f4) == 2 || h(actor->bytes + 0x2f4) == 0x202) &&
     ((h(actor->bytes + 0x2fe) == 0x270 && w(actor->bytes + 0x564) == 0x20c &&
       w(actor->bytes + 0x1648) == 0x20c && !w(actor->bytes + 0x164c) &&
       gh_enemy_placement_flags_match(0x50100000u, w(actor->bytes + 0x1644)) &&
       (h(actor->bytes + 0x640) == 5 || h(actor->bytes + 0x640) == 6) && actor->bytes[0x1650] == 6 &&
       actor->bytes[0x1651] == h(actor->bytes + 0x640) && w(actor->bytes + 0x17ac) &&
       w(actor->bytes + 0x17ac) <= w(actor->bytes + 0x17b4) &&
       (w(actor->bytes + 0x17b4) == 3 || w(actor->bytes + 0x17b4) == 6)) ||
      (h(actor->bytes + 0x2fe) == 0x270 && w(actor->bytes + 0x564) == 0x229 &&
       w(actor->bytes + 0x1648) == 0x202 && w(actor->bytes + 0x164c) == 1 &&
       w(actor->bytes + 0x1644) == 0x04000010u && h(actor->bytes + 0x640) == 8 &&
       actor->bytes[0x1651] == 8 && !actor->bytes[0x1650] && w(actor->bytes + 0x17ac) &&
       w(actor->bytes + 0x17ac) <= w(actor->bytes + 0x17b4) &&
       (w(actor->bytes + 0x17b4) == 3 || w(actor->bytes + 0x17b4) == 6)) ||
      (h(actor->bytes + 0x2fe) == 0x270 && w(actor->bytes + 0x564) >= 0x270 &&
       w(actor->bytes + 0x564) <= 0x274 && !w(actor->bytes + 0x1644) && h(actor->bytes + 0x640) <= 4 &&
       w(actor->bytes + 0x17ac) && w(actor->bytes + 0x17ac) <= w(actor->bytes + 0x17b4)) ||
      (h(actor->bytes + 0x2fe) == 0x278 && w(actor->bytes + 0x564) == 0x278 &&
       w(actor->bytes + 0x1648) == 0x278 && !w(actor->bytes + 0x164c) && !w(actor->bytes + 0x1644) &&
       !h(actor->bytes + 0x640) && !actor->bytes[0x1650] && !actor->bytes[0x1651] &&
       w(actor->bytes + 0x17ac) > 0 && w(actor->bytes + 0x17ac) <= w(actor->bytes + 0x17b4) &&
       (w(actor->bytes + 0x17b4) == 3 || w(actor->bytes + 0x17b4) == 4 || w(actor->bytes + 0x17b4) == 6)) ||
      (h(actor->bytes + 0x2fe) == 0x20b &&
       ((w(actor->bytes + 0x564) == 0x200 && w(actor->bytes + 0x1648) == 0x200 &&
         !w(actor->bytes + 0x164c)) ||
        (w(actor->bytes + 0x564) == 0x245 && w(actor->bytes + 0x1648) == 0x245 &&
         !w(actor->bytes + 0x164c)) ||
        (w(actor->bytes + 0x564) == 0x21e && w(actor->bytes + 0x1648) == 0x21e &&
         !w(actor->bytes + 0x164c)) ||
        (w(actor->bytes + 0x564) == 0x22f && w(actor->bytes + 0x1648) == 0x21e &&
         w(actor->bytes + 0x164c) == 1) ||
        (w(actor->bytes + 0x564) == 0x22b && w(actor->bytes + 0x1648) == 0x204 &&
         w(actor->bytes + 0x164c) == 1)) &&
       actor->bytes[0x1651] == h(actor->bytes + 0x640) && w(actor->bytes + 0x17ac) > 0 &&
       w(actor->bytes + 0x17ac) <= w(actor->bytes + 0x17b4) &&
       (w(actor->bytes + 0x17b4) == 3 || w(actor->bytes + 0x17b4) == 4 || w(actor->bytes + 0x17b4) == 6)) ||
      (h(actor->bytes + 0x2fe) == 0x208 && !actor->bytes[0x1650] &&
       ((h(actor->bytes + 0x640) == 4 && w(actor->bytes + 0x564) == 0x202) ||
        (h(actor->bytes + 0x640) == 5 && w(actor->bytes + 0x564) == 0x200)) &&
       actor->bytes[0x1651] == h(actor->bytes + 0x640) && w(actor->bytes + 0x1644) == 0x40000000u &&
       w(actor->bytes + 0x1648) == w(actor->bytes + 0x564) && !w(actor->bytes + 0x164c) &&
       w(actor->bytes + 0x17ac) > 0 && w(actor->bytes + 0x17ac) <= w(actor->bytes + 0x17b4) &&
       (w(actor->bytes + 0x17b4) == 3 || w(actor->bytes + 0x17b4) == 4)) ||
      (h(actor->bytes + 0x2fe) == 0x205 &&
       ((w(actor->bytes + 0x564) == 0x202 && !h(actor->bytes + 0x640)) ||
        (w(actor->bytes + 0x564) == 0x200 &&
         (h(actor->bytes + 0x640) == 3 || h(actor->bytes + 0x640) == 4 || h(actor->bytes + 0x640) == 6)) ||
        (w(actor->bytes + 0x564) == 0x20a && h(actor->bytes + 0x640) == 5) ||
        (w(actor->bytes + 0x564) == 0x20c && h(actor->bytes + 0x640) == 7)) &&
       !actor->bytes[0x1650] && actor->bytes[0x1651] == h(actor->bytes + 0x640) &&
       w(actor->bytes + 0x1648) == w(actor->bytes + 0x564) &&
       w(actor->bytes + 0x164c) == (h(actor->bytes + 0x640) == 5) && w(actor->bytes + 0x17ac) > 0 &&
       w(actor->bytes + 0x17ac) <= 3 &&
       (w(actor->bytes + 0x17b4) == 3 ||
        (w(actor->bytes + 0x564) == 0x200 && h(actor->bytes + 0x640) != 6 &&
         w(actor->bytes + 0x17b4) == 6))) ||
      (h(actor->bytes + 0x2fe) == 0x201 && !actor->bytes[0x1650] &&
       actor->bytes[0x1651] == h(actor->bytes + 0x640)) ||
      (h(actor->bytes + 0x2fe) == 0x202 && w(actor->bytes + 0x564) == 0x20f && actor->bytes[0x1650] == 6 &&
       gh_enemy202_is_r101_em0f_stamp(h(actor->bytes + 0x640)) &&
       actor->bytes[0x1651] == h(actor->bytes + 0x640) && !w(actor->bytes + 0x1644) &&
       w(actor->bytes + 0x1648) == 0x20f && !w(actor->bytes + 0x164c)) ||
      (h(actor->bytes + 0x2fe) == 0x244 &&
       (w(actor->bytes + 0x564) == 0x244 || w(actor->bytes + 0x564) == 0x22c ||
        w(actor->bytes + 0x564) == 0x21c)) ||
      gh_r600_wave_actor_fields(h(actor->bytes + 0x2fe), w(actor->bytes + 0x1644), h(actor->bytes + 0x640),
                                actor->bytes[0x1650], w(actor->bytes + 0x564)) ||
      (h(actor->bytes + 0x2fe) == 0x217 &&
       (w(actor->bytes + 0x564) == 0x217 || w(actor->bytes + 0x564) == 0x202 ||
        w(actor->bytes + 0x564) == 0x203 || w(actor->bytes + 0x564) == 0x216)) ||
      /* The private particle birth witness below owns
                              * this EM13 after registry unlink, before storage free. */
      (h(actor->bytes + 0x2fe) == 0x213 && h(actor->bytes + 0x640) < 4 &&
       actor->bytes[0x1651] == h(actor->bytes + 0x640) &&
       w(actor->bytes + 0x564) == (h(actor->bytes + 0x640) == 0   ? 0x217u
                                   : h(actor->bytes + 0x640) == 1 ? 0x20eu
                                                                  : 0x213u) &&
       actor->bytes[0x1650] == (h(actor->bytes + 0x640) == 2 ? 31 : 0)));
 /* Live room-exit as well as death can retire the disguised EM0F.
  *Each child below must carry the actual MD3/resource birth receipt. */
 const unsigned wave_dep = actor->size >= 0x1978 ? w(actor->bytes + 0x564) : 0;
 const int r700_ground = (wave_dep == 0x20f || wave_dep == 0x226) &&
                         actor->original_vtable214 == 0x4479c8 && h(actor->bytes + 0x2fe) == 0x276 &&
                         w(actor->bytes + 0x1644) == 0x40000000u && w(actor->bytes + 0x1648) == wave_dep &&
                         !w(actor->bytes + 0x164c);
 /* Both short R103 waves finish 25F1F0 before EMS teardown. Validate the
  * saved live owner below, even after the manager has unlinked it. */
 const int r103_ground = actor->size >= 0x1978 && actor->original_vtable214 == 0x4479c8 &&
                         h(actor->bytes + 0x2fe) == 0x204 &&
                         ((w(actor->bytes + 0x564) == 0x200 &&
                           (h(actor->bytes + 0x640) == 2 || h(actor->bytes + 0x640) == 3)) ||
                          (w(actor->bytes + 0x564) == 0x203 &&
                           (h(actor->bytes + 0x640) == 6 || h(actor->bytes + 0x640) == 7))) &&
                         w(actor->bytes + 0x2f4) == 0x40202u && !h(actor->bytes + 0x54a) &&
                         /* EMS marks the actual corpse E0210020. Preserve the shared
     * marked/hidden bits; low bit2 is not required by this destructor. */
                         (w(actor->bytes + 0x250) & 0xe0010000u) == 0xe0010000u;
 /* The R101 key carrier retires while its world-space CORE 58:02
  * particles are still alive. Their birth record owns the original MD0
  * identity after EMS has unpublished the actor. */
 const int card_ground =
     actor->size >= 0x1978 && actor->original_vtable214 == 0x4479c8 && h(actor->bytes + 0x2fe) == 0x202 &&
     h(actor->bytes + 0x640) == 9 && actor->bytes[0x1650] == 4 && actor->bytes[0x1651] == 9 &&
     w(actor->bytes + 0x564) == 0x227 && w(actor->bytes + 0x1648) == 0x200 &&
     (w(actor->bytes + 0x164c) & 1u) && !w(actor->bytes + 0x1644) && !h(actor->bytes + 0x54a) &&
     w(actor->bytes + 0x2f4) == 0x40202u && (w(actor->bytes + 0x250) & 0xe0010000u) == 0xe0010000u;
 const int retained_ground = card_ground || r103_ground || r700_ground || standing_dust || r802_ground ||
                             r702_ground || r701_ground || r607_ground || r400_ground || r302_ground ||
                             r203_ground || r202_ground || r202_escort_ground;
 /* The original EM13 MD2 falling corpse reaches60202 phase6 with
  * bit8000 retained (e0218422), before its detached58:2 dust expires.
  * Admit only that typed death domain to the birth/resource/EST checks
  * below; never follow its possibly recycled source-emitter slot. */
 const int r506_md2_corpse = standing_dust && h(actor->bytes + 0x2fe) == 0x213 &&
                             h(actor->bytes + 0x640) == 1 && actor->bytes[0x1651] == 1 &&
                             !actor->bytes[0x1650] && w(actor->bytes + 0x564) == 0x20e &&
                             w(actor->bytes + 0x1648) == 0x20e && !w(actor->bytes + 0x164c) &&
                             w(actor->bytes + 0x1644) == 0x440a0000u &&
                             w(actor->bytes + 0x2f4) == 0x60202u && w(actor->bytes + 0x250) == 0xe0218422u;
 if ((!legacy && !registered_ground && !retained_ground) ||
     (w(actor->bytes + 0x250) & 0xa0008000u) != (r506_md2_corpse ? 0xa0008000u : 0xa0000000u))
   return GH_EFFECT_OK;
 gh_effect_view est={0};
 unsigned rows=0;
 for(unsigned i=0;i<1024;i++){
  esp_metadata *m=n->esps+i;
  const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->esp+0x100000+(i>>5)*4)&bit)||!m->associated||!m->initialized||
     ((r202_escort_ground||
       (standing_dust&&h(actor->bytes+0x2fe)==0x208)||
       (standing_dust&&h(actor->bytes+0x2fe)==0x201&&m->standing_dust_model&&
        m->standing_dust_model->work&&m->standing_dust_model->work->room==0x205)||
       (standing_dust&&h(actor->bytes+0x2fe)==0x202&&w(actor->bytes+0x564)==0x20f))?
       !om_effect_pair(m->actor,m->selector,actor):(m->actor!=actor||m->selector!=actor))||
     m->parent_emitter!=-1||m->previous!=-1||m->next!=-1)
   continue;
  /* The canonical registry is already unpublished at this point. Preserve
   * the immutable birth qualification from the live MD/resource owner;
   * never query a reused emitter slot or reinterpret a raw actor as native. */
  if(retained_ground&&m->parent_serial)continue;
  if (r802_ground && (!m->r802_ground || m->ground_dependency != 0x23a))
    continue;
  if (r802_ground && w(actor->bytes + 0x2f4) == 0x10102u) {
    const burst_owner *saved = &m->r802_ground_owner;
    void *registered = NULL;
    if (!saved->pools || !saved->entry || !saved->handle ||
        gh_room_object_lookup(saved->pools, saved->handle, GH_ROOM_OBJECT_ENEMY, saved->entry, &registered))
      continue;
    const gh_enemy_entry *entry = saved->entry;
    const gh_actor_model *model = m->r802_ground_model;
    const gh_object_view *r = &m->r802_ground_resource;
    gh_bundle_entry md;
    if (registered != &entry->object || actor != &entry->object.view ||
        model != &entry->initialize.model.model || !model->work || model->work->room != 0x802 ||
        model->pools != saved->pools || model->root.bytes != actor->bytes ||
        entry->handle != saved->handle || entry->request.object_kind != 0x23a ||
        entry->request.dependency_kind != 0x23a ||
        !gh_enemy_stage8_is_cem00_entry(&entry->request, 0x802) || entry->initialize.model.occurrence ||
        model->part_count != 30 || !r->source.owner || !r->file_extent_known ||
        r->file_extent != 5620864u || r->file_extent > r->size || r->bytes != entry->resource.bytes ||
        r->file_extent != entry->resource.file_extent ||
        gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent) ||
        gh_enemy_bundle_find(r->bytes, r->file_extent, "MD", 0, &md) || model->script.bytes != md.bytes ||
        model->script.size != md.size)
      continue;
  }
  if (r103_ground) {
    const gh_actor_model *model = m->r802_ground_model;
    const gh_object_view *saved = &m->r802_ground_resource;
    const burst_owner *owner = &m->r802_ground_owner;
    const gh_enemy_entry *entry = model ? model->enemy_entry : NULL;
    void *registered = NULL;
    if (!entry || !owner->pools || owner->entry != entry || owner->handle != entry->handle ||
        gh_room_object_lookup(owner->pools, owner->handle, GH_ROOM_OBJECT_ENEMY, entry, &registered) ||
        registered != &entry->object || entry->published || actor != &entry->object.view ||
        model != &entry->initialize.model.model || model->root.bytes != actor->bytes || !model->work ||
        !r103_wave_ground_owner(model) || m->ground_dependency != entry->request.dependency_kind ||
        w(actor->bytes + 0x564) != entry->request.dependency_kind ||
        h(actor->bytes + 0x640) != entry->request.entry_number ||
        actor->bytes[0x1651] != entry->request.entry_number ||
        actor->bytes[0x1650] != entry->request.appearance ||
        /* 14000000 is the authored deferred placement request; the real
        * entered actor has already cleared10000000 to04000000. */
        w(actor->bytes + 0x1644) != (entry->request.flags & ~0x10000000u) ||
        w(actor->bytes + 0x1648) != entry->request.dependency_kind ||
        w(actor->bytes + 0x164c) != entry->request.dependency_flags ||
        !saved->source.owner || !saved->file_extent_known || saved->kind != 0x204 ||
        saved->file_extent != 5274560u || saved->file_extent > saved->size ||
        saved->bytes != entry->resource.bytes || saved->file_extent != entry->resource.file_extent ||
        gh_game_objects_validate_source(saved->source.owner, &saved->source, saved->bytes,
                                        saved->file_extent))
      continue;
  }
  if (card_ground) {
    const gh_actor_model *model = m->standing_dust_model;
    const gh_object_view *saved = &m->standing_dust_resource;
    const gh_enemy_entry *entry = model ? model->enemy_entry : NULL;
    if (!m->standing_dust || m->ground_dependency != 0x227 || !entry || !model->work ||
        model->work->room != 0x101 || entry->b.work != model->work || model->root.bytes != actor->bytes ||
        model != &entry->initialize.model.model || actor != &entry->object.view ||
        entry->request.entry_number != 9 || entry->request.dependency_kind != 0x200 ||
        entry->request.dependency_flags != 1 || entry->request.flags || entry->request.appearance != 4 ||
        entry->initialize.model.occurrence || !saved->source.owner || !saved->file_extent_known ||
        saved->kind != 0x202 || saved->file_extent != 4681920u || saved->file_extent > saved->size ||
        saved->bytes != entry->resource.bytes || saved->file_extent != entry->resource.file_extent ||
        gh_game_objects_validate_source(saved->source.owner, &saved->source, saved->bytes,
                                        saved->file_extent))
      continue;
  }
  if (standing_dust) {
    const gh_actor_model *model = m->standing_dust_model;
    const gh_object_view *saved = &m->standing_dust_resource;
    if (!m->standing_dust || !m->ground_dependency || m->ground_dependency != w(actor->bytes + 0x564) ||
        !model || model->root.bytes != actor->bytes || !model->work ||
        (model->work->room != 0x101 && model->work->room != 0x803 && model->work->room != 0x501 &&
         model->work->room != 0x506 && model->work->room != 0x600 && model->work->room != 0x200 &&
         model->work->room != 0x204 && model->work->room != 0x201 && model->work->room != 0x205 &&
         model->work->room != 0x300 && model->work->room != 0x303 && model->work->room!=0x301 && model->work->room!=0x603) ||
        ((model->work->room==0x301||model->work->room==0x603)&&!em70_saved_dust(model,actor,saved)) ||
        (model->work->room == 0x300 && !r300_saved_death_dust_source(model,actor,saved)) ||
        (model->work->room == 0x303 && !r303_saved_death_dust_source(model,actor,saved)) ||
        (model->work->room == 0x205 &&
         (!model->enemy_entry || model != &model->enemy_entry->initialize.model.model ||
          !gh_enemy_stage2_is_cem00_entry(&model->enemy_entry->request, 0x205) ||
          model->enemy_entry->request.object_kind != 0x201 ||
          model->enemy_entry->request.entry_number > 1 ||
          model->enemy_entry->request.entry_number != h(actor->bytes + 0x640) ||
          model->enemy_entry->request.dependency_flags != 1 || w(actor->bytes + 0x164c) != 1 ||
          model->enemy_entry->request.dependency_kind != (h(actor->bytes + 0x640) ? 0x201u : 0x202u) ||
          w(actor->bytes + 0x1648) != model->enemy_entry->request.dependency_kind ||
          m->ground_dependency != (h(actor->bytes + 0x640) ? 0x228u : 0x229u) ||
          model->enemy_entry->initialize.model.occurrence != (h(actor->bytes + 0x640) ? 1u : 4u) ||
          saved->bytes != model->enemy_entry->resource.bytes ||
          saved->file_extent != model->enemy_entry->resource.file_extent)) ||
        (model->work->room == 0x201 &&
         (!model->enemy_entry || model->enemy_entry->request.object_kind != 0x208 ||
          !gh_enemy_stage2_is_cem00_entry(&model->enemy_entry->request, 0x201) ||
          model->enemy_entry->request.entry_number != h(actor->bytes + 0x640) ||
          model->enemy_entry->request.flags != 0x40000000u || model->enemy_entry->request.appearance ||
          model->enemy_entry->request.dependency_flags || saved->kind != 0x208 ||
          model->enemy_entry->request.dependency_kind != m->ground_dependency ||
          model->enemy_entry->initialize.model.occurrence != (m->ground_dependency == 0x202 ? 1u : 0u) ||
          saved->bytes != model->enemy_entry->resource.bytes ||
          saved->file_extent != model->enemy_entry->resource.file_extent)) ||
        (model->work->room == 0x204 &&
         (!model->enemy_entry || !gh_enemy205_is_r204_entry(&model->enemy_entry->request, 0x204) ||
          model->enemy_entry->request.entry_number != h(actor->bytes + 0x640) ||
          model->enemy_entry->request.dependency_kind != w(actor->bytes + 0x564) ||
          model->enemy_entry->initialize.model.occurrence != (m->ground_dependency == 0x202   ? 4u
                                                              : m->ground_dependency == 0x20a ? 2u
                                                              : m->ground_dependency == 0x20c ? 3u
                                                                                              : 0u) ||
          model->enemy_entry->request.dependency_flags != w(actor->bytes + 0x164c) ||
          m->ground_dependency != model->enemy_entry->request.dependency_kind ||
          saved->bytes != model->enemy_entry->resource.bytes ||
          saved->file_extent != model->enemy_entry->resource.file_extent)) ||
        (model->work->room == 0x200 &&
         (saved->kind != 0x201 || !model->enemy_entry ||
          !gh_enemy201_is_r200_entry(&model->enemy_entry->request, 0x200) ||
          model->enemy_entry->request.entry_number != h(actor->bytes + 0x640) ||
          !r200_ground_runtime(&model->enemy_entry->request, m->ground_dependency))) ||
        !saved->source.owner || !saved->file_extent_known || saved->kind != h(actor->bytes + 0x2fe) ||
        saved->file_extent != (model->work->room == 0x201                                   ? 4093120u
                               : model->work->room == 0x204                                 ? 5064320u
                               : (model->work->room == 0x200 || model->work->room == 0x205) ? 5101120u
                               : (model->work->room==0x301||model->work->room==0x603) ? 5085312u
                               : model->work->room == 0x303                                 ? 2935232u
                               : model->work->room == 0x300                                 ? 5366464u
                               : model->work->room == 0x101                                 ? 4681920u
                               : model->work->room == 0x803                                 ? 5387008u
                               : model->work->room == 0x600                                 ? 5121344u
                               : model->work->room == 0x506                                 ? 4078464u
                                                                                            : 4801920u) ||
        saved->file_extent > saved->size ||
        gh_game_objects_validate_source(saved->source.owner, &saved->source, saved->bytes,
                                        saved->file_extent))
      continue;
  }
  if (standing_dust && m->standing_dust_model && m->standing_dust_model->work->room == 0x101) {
    const gh_actor_model *model = m->standing_dust_model;
    const gh_enemy_entry *entry = model->enemy_entry;
    const gh_object_view *saved = &m->standing_dust_resource;
    void *registered = NULL;
    gh_bundle_entry md;
    if (!entry || entry->published || model->native_identity != model ||
        model != &entry->initialize.model.model || model->pools != entry->b.pools ||
        model->root.bytes != actor->bytes || model->root.alias_f0 != actor->alias_f0 ||
        model->root.size != actor->size || entry->object.view.bytes != actor->bytes ||
        entry->object.view.alias_f0 != actor->alias_f0 || !entry->handle ||
        gh_room_object_lookup(entry->b.pools, entry->handle, GH_ROOM_OBJECT_ENEMY, entry, &registered) ||
        registered != &entry->object || entry->request.object_kind != 0x202 ||
        entry->request.dependency_kind != 0x20f || entry->request.appearance != 6 || entry->request.flags ||
        entry->request.dependency_flags || !gh_enemy202_is_r101_em0f_stamp(entry->request.entry_number) ||
        !gh_enemy202_is_room_supported_profile(&entry->request, 0x101) ||
        entry->initialize.model.occurrence != 3 || model->part_count != 29 ||
        h(actor->bytes + 0x640) != entry->request.entry_number ||
        actor->bytes[0x1651] != entry->request.entry_number || m->ground_dependency != 0x20f ||
        saved->bytes != entry->resource.bytes || saved->file_extent != entry->resource.file_extent ||
        gh_enemy_bundle_find(saved->bytes, saved->file_extent, "MD", 3, &md) ||
        model->script.bytes != md.bytes || model->script.size != md.size)
      continue;
  }
  if (r700_ground) {
    const gh_actor_model *model = m->heat_model;
    const gh_enemy_entry *entry = model ? model->enemy_entry : NULL;
    const gh_object_view *saved = &m->r700_ground_resource;
    if (m->ground_dependency != wave_dep || !entry || actor != &entry->object.view ||
        model != &entry->initialize.model.model || model->root.bytes != actor->bytes || !model->work ||
        model->work->room != 0x700 || model->part_count != (wave_dep == 0x226 ? 31u : 29u) ||
        entry->initialize.model.occurrence != (wave_dep == 0x226 ? 2u : 3u) ||
        entry->request.object_kind != 0x276 || entry->request.dependency_kind != wave_dep ||
        h(actor->bytes + 0x640) != entry->request.entry_number ||
        actor->bytes[0x1651] != entry->request.entry_number ||
        actor->bytes[0x1650] != entry->request.appearance || !saved->source.owner ||
        !saved->file_extent_known || saved->kind != 0x276 || saved->file_extent != 5777856u ||
        saved->file_extent > saved->size || saved->bytes != entry->resource.bytes ||
        saved->file_extent != entry->resource.file_extent ||
        gh_game_objects_validate_source(saved->source.owner, &saved->source, saved->bytes,
                                        saved->file_extent))
      continue;
  }
  if(r702_ground && (!m->r702_ground||!m->ground_dependency))continue;
  if (r701_ground) {
    const gh_actor_model *model = m->r802_ground_model;
    const gh_object_view *saved = &m->r802_ground_resource;
    const burst_owner *owner = &m->r802_ground_owner;
    const gh_enemy_entry *entry = model ? model->enemy_entry : NULL;
    void *registered = NULL;
    if (!m->r702_ground || m->ground_dependency != w(actor->bytes + 0x564) || !entry ||
        actor != &entry->object.view || entry->published || model != &entry->initialize.model.model ||
        !model->work || model->work->room != 0x701 || entry->request.object_kind != 0x21d ||
        !gh_enemy_stage7_is_cem00_entry(&entry->request, 0x701) ||
        !gh_enemy_entry_model_has_r702_death_tail_resource(model) || !owner->pools ||
        owner->entry != entry || owner->handle != entry->handle ||
        gh_room_object_lookup(owner->pools, owner->handle, GH_ROOM_OBJECT_ENEMY, entry, &registered) ||
        registered != &entry->object || !saved->source.owner || !saved->file_extent_known ||
        saved->kind != 0x21d || saved->file_extent != 5155392u || saved->file_extent > saved->size ||
        saved->bytes != entry->resource.bytes || saved->file_extent != entry->resource.file_extent ||
        gh_game_objects_validate_source(saved->source.owner, &saved->source, saved->bytes,
                                        saved->file_extent))
      continue;
  }
  if (r607_ground) {
    const gh_actor_model *model = m->heat_model;
    const gh_enemy_entry *entry = model ? model->enemy_entry : NULL;
    const gh_object_view *saved = &m->r607_ground_resource;
    if (!entry || actor != &entry->object.view || model != &entry->initialize.model.model ||
        model->root.bytes != actor->bytes || !model->work || model->work->room != 0x607 ||
        !gh_enemy_stage6_is_cem00_entry(&entry->request, 0x607) ||
        !(gh_enemy_entry_model_has_registered_resource(model) ||
          gh_enemy_entry_model_has_marked_resource(model)) ||
        !saved->source.owner || !saved->file_extent_known || saved->file_extent != 4803968u ||
        saved->file_extent > saved->size || saved->bytes != entry->resource.bytes ||
        saved->file_extent != entry->resource.file_extent ||
        gh_game_objects_validate_source(saved->source.owner, &saved->source, saved->bytes,
                                        saved->file_extent) ||
        h(actor->bytes + 0x640) != entry->request.entry_number ||
        actor->bytes[0x1651] != entry->request.entry_number ||
        actor->bytes[0x1650] != entry->request.appearance ||
        w(actor->bytes + 0x1648) != entry->request.dependency_kind ||
        w(actor->bytes + 0x164c) != entry->request.dependency_flags)
      continue;
  }
  if (r400_ground) {
    const gh_actor_model *model = m->heat_model;
    const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
    if (!e || actor != &e->object.view || model != &e->initialize.model.model ||
        model->root.bytes != actor->bytes || !model->work || model->work->room != 0x400 ||
        e->request.flags || !gh_enemy_r400_em10_model(&e->request, w(actor->bytes + 0x564), NULL) ||
        h(actor->bytes + 0x640) != e->request.entry_number ||
        actor->bytes[0x1651] != e->request.entry_number ||
        w(actor->bytes + 0x1648) != e->request.dependency_kind ||
        w(actor->bytes + 0x164c) != e->request.dependency_flags)
      continue;
  }
  if(r202_escort_ground&&(!m->r202_escort_death||!m->r202_death_resource.source.owner||
     !m->r202_death_resource.file_extent_known||m->r202_death_resource.file_extent>m->r202_death_resource.size||
     gh_game_objects_validate_source(m->r202_death_resource.source.owner,&m->r202_death_resource.source,
       m->r202_death_resource.bytes,m->r202_death_resource.file_extent)))continue;
  if(!legacy&&(m->ground_dependency!=w(actor->bytes+0x564)||!m->emitter_serial||
     m->emitter_slot>=256||w(n->esp+(size_t)i*0x400+4)||!m->target120_known_null))continue;
  /* The emitter may already be gone or its slot reused. Admission was
   * captured from the SAME canonical R100 source at original allocation. */
  if(opening20&&(!m->r100_stamp20_death||!m->emitter_serial||m->emitter_slot>=256))continue;
  const uint8_t *payload=n->esp+(size_t)i*0x400;
  if(opening20&&(w(payload+4)||!m->target120_known_null))continue;
  if((w(payload+0x11c)&0x80u)||w(payload+0x120))continue;
  /* R104 standing25E908 also leaves the same original unlinked58:02
   * death sprites. Validate their realEST row in the shared arm below. */
  const int em03_death_dust=em03_retained&&m->type==0x1a&&
      w(payload+0x23a)==0x00020058u;
  if((em03_retained&&!em03_death_dust)||(r202_ground&&!m->type)){
   const uint32_t tag=w(payload+0x23a);
   const int spawn=m->type==0&&tag==0x000100a8u&&em03_spawn_row(e,m->record,actor,actor);
   /* 24F638 also leaves unlinked, ordinarily timed 58:04 recoil dust. */
   const int recoil_dust=m->type==0x1a&&tag==0x00040058u&&m->knockdown;
   if(!spawn&&!recoil_dust)continue;
  }else{
   if(m->type!=0x1a||!m->knockdown||w(payload+0x23a)!=0x00020058u||
      w(payload+0x10c)!=UINT32_MAX)continue;
   if(!est.bytes){
    if(gh_effect_est_at_00306030(e,0x58,2,&est)||!est.bytes||est.size<16||w(est.bytes)!=0x545345u)
     return GH_EFFECT_UNSUPPORTED;
    rows=w(est.bytes+4);
    if(rows>(est.size-16)/0x2f0)return GH_EFFECT_BOUNDS;
   }
   unsigned row=0;
   while(row<rows&&m->record.bytes!=est.bytes+16+(size_t)row*0x2f0)row++;
   if(row==rows)continue;
  }
  /* 2FBED0 pauses on actor death only for a linked particle. These
   * unlinked sprites retain their original update and lifetime. Copy the
   * last 2FB0E8/2FEC38 actor inputs before 30F5A0 frees that actor. */
  if(!retain_actor_display(m,actor->bytes))return GH_EFFECT_UNSUPPORTED;
  if(r202_escort_ground){m->heat_model=NULL;m->r202_death_resource=(gh_object_view){0};}
  if (r103_ground || r700_ground || standing_dust || r400_ground || r607_ground || r702_ground || r802_ground || r701_ground)
    m->heat_model = NULL;
  if(r700_ground)m->r700_ground_resource=(gh_object_view){0};
  if(standing_dust||card_ground){m->standing_dust_model=NULL;m->standing_dust_resource=(gh_object_view){0};}
  if (r802_ground || r701_ground || r103_ground) {
    m->r802_ground_model = NULL;
    m->r802_ground_owner = (burst_owner){0};
    m->r802_ground_resource = (gh_object_view){0};
  }
  if(r607_ground)m->r607_ground_resource=(gh_object_view){0};
#ifdef GH_NATIVE_STARTUP_QA
  if(opening20){
   const uint8_t *p=actor->bytes;
   const unsigned source=m->emitter_slot;
   const int source_live=(w(n->emitters+0x26000+(source>>5)*4)&
       (UINT32_C(0x80000000)>>(source&31)))!=0;
   fprintf(stderr,"QA_R100_DEATH_SPRITE_RETAIN {\"slot\":%u,\"serial\":%u,\"source_emitter\":%u,\"source_serial\":%u,\"source_live\":%d,\"source_current_serial\":%u,\"source_record_match\":%u,\"source_flags\":%u,\"tag\":%u,\"node4\":%u,\"target120\":%u,\"actor_flags\":%u,\"tint_bits\":%u,\"opacity\":[%u,%u,%u]}\n",
    i,m->serial,source,m->emitter_serial,source_live,n->slots[source].serial,
    n->slots[source].record==m->record.bytes,w(n->emitters+(size_t)source*0x260+0x114),
    w(payload+0x23a),w(payload+4),w(payload+0x120),m->retired_actor.flags,w(p+0x24c),
    p[0x2b6],p[0x2b7],p[0x2bc]);
  }
#endif
 }
 return GH_EFFECT_OK;
}

#include "game_effect_event_retire.inc"
gh_effect_status gh_effect_create_detach_stopped_event_effects(gh_game_effects *e,
 const gh_title_player_view *actor,int event)
{
 if(!e||!actor||!actor->bytes||actor->size<0x300||actor->original_vtable214!=0x44b528u)
  return GH_EFFECT_ARGUMENT;
 const unsigned kind=w(actor->bytes+0x2fc)>>16;
 const int prop=kind==0x3b7;
 /* REL5288 selects mode 0 for EL10 in EV09/10/11/15. The same bank 1:2
  * is mode 2 in EV07. Release only after the quit sweep, even if a
  * stopped ESP10 and its detached children share a final frame. */
 const int part29=kind==0x610&&(event==9||event==0x10||event==0x11||event==0x15||event==0x21);
 const int ev34_intro=event==0x34&&(kind==0x600||kind==0x26a||kind==0x26b);
 const int ev6b=event==0x6b&&kind==0x211;
 const int ev40=event==0x40&&(kind==0x600||kind==0x670);
 const int ev6c=(event==0x6c||event==0x3b||event==0x3c)&&(kind==0x600||(kind>=0x270&&kind<=0x274));
 const int ev4c=event==0x4c&&(kind==0x64a||kind==0x646||kind==0x641||kind==0x625);
 const int ev03=event==3&&(kind==0x605||kind==0x641||kind==0x646);
 const int ev2d=event==0x2d&&kind==0x2a2;
 const int rescue=((event==0x5d||event==0x5e)&&kind==0x2a2)||(event==0x5f&&kind==0x634);
 const int ev20=event==0x20&&(kind==0x600||kind==0x60a||kind==0x625);
 const int ev19=event==0x19&&kind==0x610;
 const int ev37=event==0x37&&(kind==0x275||kind==0x65e);
 if(!rescue&&!ev20&&!ev19&&!ev37&&!ev03&&!ev2d&&!ev40&&!ev6b&&!ev6c&&!ev4c&&!ev34_intro&&!part29&&!(kind==0x610&&event==7)&&!(prop&&event==0x2c)&&
    !(kind==0x321&&event==0x2b)&&!(kind==0x615&&event==0x26)&&!(kind==0x610&&event==0x22)&&!((kind==0x263||kind==0x264)&&event==0x25)&&
    !(kind==0x600&&event==0x32)&&!((kind==0x600||kind==0x602)&&event==0x33)&&!(kind==0x625&&event==0x8a))return GH_EFFECT_ARGUMENT;
 if(!e->native)return GH_EFFECT_OK;
 struct gh_effect_native *n=e->native;
 if(n->owner!=e)return GH_EFFECT_ARGUMENT;
 if(ev03)return detach_event_particles(e,actor,3);
 if(ev37)return detach_ev37_stopped(e,actor);
 if(ev19)return detach_ev19_stopped(e,actor);
 if(ev20||rescue)return detach_stopped_cut_rows(e,actor,event);
 if(ev2d)return detach_event_particles(e,actor,0x2d);
 if(ev40)return detach_ev40_stopped(e,actor);
 if(ev6b)return detach_ev6b_room_em11(e,actor);
 if(kind==0x321)return detach_ev2b_prop(e,actor);
 if(kind==0x615&&event==0x26)return detach_ev26_el15(e,actor);
 if((kind==0x263||kind==0x264)&&event==0x25)return detach_event_particles(e,actor,0x25);
 if(kind==0x610&&event==0x22)return detach_ev22_el10(e,actor);
 if(kind==0x625&&event==0x8a)return detach_event_particles(e,actor,0x8a);
 if(kind==0x600&&event==0x32)return detach_event_particles(e,actor,0x32);
 if((kind==0x600||kind==0x602)&&event==0x33)return detach_event_particles(e,actor,0x33);
 if(ev34_intro)return detach_event_particles(e,actor,0x34);
 if(ev6c)return detach_event_particles(e,actor,event);
 if(ev4c)return detach_event_particles(e,actor,0x4c);
 const unsigned index=prop?4:event==0x21?1:2,rows=prop?2:4,mode=prop?1:part29?0:2;
 const uint32_t tag=(index<<16)|1u;
 gh_effect_view est;
 if(gh_effect_est_at_00306030(e,1,index,&est)||!est.bytes||
    est.size<16+rows*0x2f0||w(est.bytes+4)!=rows)return GH_EFFECT_ARGUMENT;
 unsigned emitters[256],particles[1024],emitter_count=0,particle_count=0;
 for(unsigned i=0;i<256;i++){
  const unsigned off=(i>>5)*4;
  const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  emitter_metadata *m=n->slots+i;
  if(!(w(n->emitters+0x26000+off)&bit)||!attaches_actor(m->actor,m->selector,actor))continue;
  const uint8_t *p=n->emitters+i*0x260;
  /* The final EV09 cut also leaves the long-lived bank-6 part-29
   * emitter stopped until the next frame. It owns no linked children. */
  if(part29&&event==9&&w(p+0x18c)==0x00120006u){
   if(!m->associated||!m->initialized||m->quiesced||m->first_esp_child!=-1||
      !(w(p+0x114)&0x40000000u)||w(p+0x118)!=6u||w(p+0x110)!=0x2511u||
      w(p+0xf0)!=0x44fd58u||w(p+4)||w(p+8)||w(p+0x10)||
      m->actor!=actor||m->selector||m->part_index!=29||!m->model||
      m->model->root.bytes!=actor->bytes||!m->ev09_final)
    return GH_EFFECT_UNSUPPORTED;
   emitters[emitter_count++]=i;
   continue;
  }
  if(!m->associated||!m->initialized||m->quiesced||m->first_esp_child!=-1||
     !(w(p+0x114)&0x40000000u)||w(p+0x118)!=2u||w(p+0x18c)!=tag||
     w(p+0x110)!=mode||w(p+0xf0)!=0x44fd58u||w(p+4)||w(p+8)||w(p+0x10)||
     (part29&&(m->actor!=actor||m->selector!=actor||m->part_index!=29||!m->model||
       m->model->root.bytes!=actor->bytes))||
     (prop?(m->actor!=actor||m->selector!=actor||m->part_index!=4||!m->model||
       m->model->root.bytes!=actor->bytes||(m->record!=est.bytes+16&&m->record!=est.bytes+16+0x2f0)):
      m->record!=est.bytes+16&&m->record!=est.bytes+16+2*0x2f0&&m->record!=est.bytes+16+3*0x2f0))
   return GH_EFFECT_UNSUPPORTED;
  emitters[emitter_count++]=i;
 }
 for(unsigned i=0;i<1024;i++){
  const unsigned off=(i>>5)*4;
  const uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  esp_metadata *m=n->esps+i;
  if(!(w(n->esp+0x100000+off)&bit)||!attaches_actor(m->actor,m->selector,actor))continue;
  const uint8_t *p=n->esp+i*0x400;
  const int group=part29&&m->type==0x10;
  if(!m->associated||!m->initialized||m->quiesced||(m->type&&!group)||
     (part29&&(m->actor!=actor||m->selector!=actor||w(p+0xf0)!=esp_vtable(m->type)))||
     !((w(n->esp+0x100080+off)|w(n->esp+0x100100+off))&bit)||
     m->parent_emitter!=-1||m->previous!=-1||m->next!=-1||
     w(p+0x104)!=2u||w(p+0x23a)!=tag||w(p+0x10c)!=mode||
     w(p+4)||w(p+8)||w(p+0xc)||w(p+0x10)||
     (group?m->record.bytes!=est.bytes+16:
      prop?(m->actor!=actor||m->selector!=actor||
       (m->record.bytes!=est.bytes+16&&m->record.bytes!=est.bytes+16+0x2f0)):
      m->record.bytes!=est.bytes+16+2*0x2f0&&m->record.bytes!=est.bytes+16+3*0x2f0))
   return GH_EFFECT_UNSUPPORTED;
  particles[particle_count++]=i;
 }
 for(unsigned i=0;i<emitter_count;i++){
  emitter_metadata *m=n->slots+emitters[i];
  m->actor=NULL;m->selector=NULL;m->model=NULL;
  m->part_index=0;m->part_handle=0;
 }
 for(unsigned i=0;i<particle_count;i++){
  esp_metadata *m=n->esps+particles[i];
  m->actor=NULL;m->selector=NULL;
 }
 return GH_EFFECT_OK;
}

#ifdef GH_NATIVE_STARTUP_QA
void gh_effect_create_trace_actor_refs_qa(const gh_game_effects *e,
 const gh_title_player_view *actor,const char *where,uint32_t handle)
{
 if(!e||!actor||!actor->bytes||!e->native||e->native->owner!=e)return;
 const struct gh_effect_native *n=e->native;
 uint16_t owner570=0xffff;
 if(actor->size>=0x572)memcpy(&owner570,actor->bytes+0x570,2);
 for(unsigned i=0;i<256;i++){
  const emitter_metadata *m=n->slots+i;
  if(!(w(n->emitters+0x26000+(i>>5)*4)&(UINT32_C(0x80000000)>>(i&31))))continue;
  const int actor_ref=m->actor&&m->actor->bytes==actor->bytes;
  const int selector_ref=m->selector&&m->selector->bytes==actor->bytes;
  if(!actor_ref&&!selector_ref&&i!=owner570)continue;
  const uint8_t *p=n->emitters+(size_t)i*0x260;
  fprintf(stderr,"QA_R100_RETIRE_EFFECT {\"where\":\"%s\",\"handle\":%u,\"emitter\":1,\"slot\":%u,\"serial\":%u,\"associated\":%u,\"initialized\":%u,\"quiesced\":%u,\"actor_ref\":%d,\"selector_ref\":%d,\"owner570\":%u,\"owner570_slot\":%d,\"vtable\":%u,\"flags\":%u,\"mode\":%u,\"kind\":%u,\"tag\":%u,\"first_child\":%d,\"model_present\":%u,\"part_index\":%u,\"part_handle\":%u}\n",
   where,handle,i,m->serial,m->associated,m->initialized,m->quiesced,actor_ref,selector_ref,
   owner570,i==owner570,w(p+0xf0),w(p+0x114),w(p+0x110),w(p+0x118),w(p+0x18c),
   m->first_esp_child,m->model!=NULL,m->part_index,m->part_handle);
 }
 for(unsigned i=0;i<1024;i++){
  const esp_metadata *m=n->esps+i;
  if(!(w(n->esp+0x100000+(i>>5)*4)&(UINT32_C(0x80000000)>>(i&31))))continue;
  const int actor_ref=m->actor&&m->actor->bytes==actor->bytes;
  const int selector_ref=m->selector&&m->selector->bytes==actor->bytes;
  if(!actor_ref&&!selector_ref)continue;
  const uint8_t *p=n->esp+(size_t)i*0x400;
  const unsigned source=m->emitter_slot;
  const int source_live=source<256&&(w(n->emitters+0x26000+(source>>5)*4)&
      (UINT32_C(0x80000000)>>(source&31)))!=0;
  fprintf(stderr,"QA_R100_RETIRE_EFFECT {\"where\":\"%s\",\"handle\":%u,\"emitter\":0,\"slot\":%u,\"serial\":%u,\"associated\":%u,\"initialized\":%u,\"quiesced\":%u,\"actor_ref\":%d,\"selector_ref\":%d,\"type\":%u,\"vtable\":%u,\"flags\":%u,\"mode\":%u,\"tag\":%u,\"parent\":%d,\"parent_serial\":%u,\"previous\":%d,\"next\":%d,\"source_emitter\":%u,\"source_serial\":%u,\"source_live\":%d,\"source_current_serial\":%u,\"source_record_match\":%u,\"source_flags\":%u,\"retire_provenance20\":%u,\"node4\":%u,\"target120\":%u,\"target120_known_null\":%u}\n",
   where,handle,i,m->serial,m->associated,m->initialized,m->quiesced,actor_ref,selector_ref,
   m->type,w(p+0xf0),w(p+0x11c),w(p+0x10c),w(p+0x23a),m->parent_emitter,
   m->parent_serial,m->previous,m->next,m->emitter_slot,m->emitter_serial,source_live,
   source<256?n->slots[source].serial:0,source<256&&n->slots[source].record==m->record.bytes,
   source<256?w(n->emitters+(size_t)source*0x260+0x114):0,m->r100_stamp20_death,
   w(p+4),w(p+0x120),m->target120_known_null);
 }
}
#endif

gh_effect_status gh_effect_create_actor_has_live_refs(const gh_game_effects *e,
 const gh_title_player_view *actor,int *borrowed){
 if(!e||!actor||!actor->bytes||!borrowed)return GH_EFFECT_ARGUMENT;
 *borrowed=0;
 if(!e->native)return GH_EFFECT_OK;
 const struct gh_effect_native *n=e->native;
 if(n->owner!=e)return GH_EFFECT_ARGUMENT;
 for(unsigned i=0;i<256;i++){
  const emitter_metadata *m=&n->slots[i];
  uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->emitters+0x26000+(i>>5)*4)&bit))continue;
  if(!m->associated)return GH_EFFECT_UNSUPPORTED;
  if((m->actor&&m->actor->bytes==actor->bytes)||(m->selector&&m->selector->bytes==actor->bytes)){
   *borrowed=1;return GH_EFFECT_OK;
  }
 }
 for(unsigned i=0;i<1024;i++){
  const esp_metadata *m=&n->esps[i];
  uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->esp+0x100000+(i>>5)*4)&bit))continue;
  if(!m->associated)return GH_EFFECT_UNSUPPORTED;
  if((m->actor&&m->actor->bytes==actor->bytes)||(m->selector&&m->selector->bytes==actor->bytes)){
   *borrowed=1;return GH_EFFECT_OK;
  }
 }
 return GH_EFFECT_OK;
}


static int contains_source(uintptr_t base,size_t bytes,const void *source){
 uintptr_t at=(uintptr_t)source;
 return source&&at>=base&&at-base<bytes;
}
gh_effect_status gh_effect_create_source_has_live_refs(const gh_game_effects*e,
 const void*source,size_t bytes,int*borrowed){
 if(!e||!source||!bytes||!borrowed||(uintptr_t)source>UINTPTR_MAX-bytes)return GH_EFFECT_ARGUMENT;
 const uintptr_t base=(uintptr_t)source;
 *borrowed=contains_source(base,bytes,e->event_data.bytes);
 if(*borrowed||!e->native)return GH_EFFECT_OK;
 const struct gh_effect_native*n=e->native;
 if(n->owner!=e)return GH_EFFECT_ARGUMENT;
 for(unsigned i=0;i<256;i++){
  uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->emitters+0x26000+(i>>5)*4)&bit))continue;
  const emitter_metadata*m=n->slots+i;
  if(!m->associated)return GH_EFFECT_UNSUPPORTED;
  if(contains_source(base,bytes,m->record)){*borrowed=1;return GH_EFFECT_OK;}
 }
 for(unsigned i=0;i<1024;i++){
  uint32_t bit=UINT32_C(0x80000000)>>(i&31);
  if(!(w(n->esp+0x100000+(i>>5)*4)&bit))continue;
  const esp_metadata*m=n->esps+i;
  if(!m->associated)return GH_EFFECT_UNSUPPORTED;
  if(contains_source(base,bytes,m->record.bytes)||contains_source(base,bytes,m->texture.bytes)||
     contains_source(base,bytes,m->secondary_texture.bytes)){*borrowed=1;return GH_EFFECT_OK;}
 }
 return GH_EFFECT_OK;
}

#include "game_effect_em11_retire.inc"
#include "game_effect_om373_retire.inc"
#include "game_effect_r801_spread_retire.inc"

#ifndef GH_ACTOR_MOTION_R701_EM26_H
#define GH_ACTOR_MOTION_R701_EM26_H
#include "game_actor_motion_r702_native.h"
#include "game_enemy_r700_wall_debit.h"
static inline int gh_r701_em26_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || m->work != b->work || e->b.work != b->work || b->work->room != 0x701 ||
      e->request.object_kind != 0x21d || e->request.dependency_kind != 0x226 ||
      e->request.dependency_flags || (e->request.appearance != 0 && e->request.appearance != 17) ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) || m != &e->initialize.model.model ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 || m->part_count != 31 ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->resource.kind != 0x21d ||
      !e->resource.file_extent_known || e->resource.file_extent != 5155392u ||
      b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent ||
      b->borrowed_resource_owner || b->borrowed_resource_entry || b->borrowed_resource_pools ||
      b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return (gh_r702_word(p + 0x2fc) >> 16) == 0x21d && gh_r702_word(p + 0x564) == 0x226 &&
         gh_r702_word(p + 0x1648) == 0x226 && !gh_r702_word(p + 0x164c) &&
         p[0x640] == e->request.entry_number && !p[0x641] && p[0x1650] == e->request.appearance &&
         p[0x1651] == e->request.entry_number;
}
/* REL1ED8 and Area9 use the same 244CF8 appearance as the next room.
 * EM76 retains its own MD2 or MD3 and its own D78/D7C pair. */
static inline int gh_r700_wave_owner(const gh_actor_motion_bindings *b,int retiring)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || m->work != b->work || b->work != e->b.work || b->work->room != 0x700 ||
      e->request.object_kind != 0x276 || e->request.appearance != 17 ||
      !gh_enemy_stage7_is_cem00_entry(&e->request, 0x700) || m != &e->initialize.model.model ||
      !m->root.bytes || m->root.bytes != e->object.view.bytes || m->root.size < 0x1898 ||
      !(gh_enemy_entry_model_has_registered_resource(m) ||
        (retiring && gh_enemy_entry_model_has_marked_resource(m))) || e->resource.kind != 0x276 ||
      !e->resource.file_extent_known || e->resource.file_extent != 5777856u ||
      e->resource.file_extent > e->resource.size || !b->resource || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const unsigned dep = e->request.dependency_kind;
  const uint8_t *p = m->root.bytes;
  return (dep == 0x226 || dep == 0x20f) && m->part_count == (dep == 0x226 ? 31u : 29u) &&
         e->initialize.model.occurrence == (dep == 0x226 ? 2u : 3u) &&
         (gh_r702_word(p + 0x2fc) >> 16) == 0x276 && gh_r702_word(p + 0x564) == dep &&
         gh_r702_word(p + 0x1648) == dep && !gh_r702_word(p + 0x164c) &&
         p[0x640] == e->request.entry_number && !p[0x641] && p[0x1650] == 17 &&
         p[0x1651] == e->request.entry_number;
}
/* Original 213310/213928/213974 walking family, owning the real wave MD. */
static inline int gh_r700_wave_resource(const gh_actor_motion_bindings *b)
{
  return gh_r700_wave_owner(b, 0);
}
static inline int gh_r700_wave_walk_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r700_wave_resource(b))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  return (e->request.dependency_kind == 0x20f || e->request.dependency_kind == 0x226) &&
         !e->request.dependency_flags && !gh_r702_word(p + 0x6e4) && !gh_r702_word(p + 0x6e8) &&
         !gh_r702_word(p + 0x6ec) && !gh_r702_word(p + 0x6f0) && !gh_r702_word(p + 0x708);
}
static inline int gh_wave_244cf8_resource(const gh_actor_motion_bindings *b)
{
  return gh_r700_wave_resource(b) ||
         (gh_r701_em26_resource(b) && b->model->enemy_entry->initialize.model.occurrence == 2);
}
/* 244F08 issues the same D78/D7C motion and CORE58:9A in both rooms.
 * Resource identity outlives this specific motion invocation. */
static inline int gh_wave_244cf8_issued(const gh_actor_motion *m, const gh_enemy_entry *e)
{
  if (!m || !e || !gh_wave_244cf8_resource(&m->b) || m->b.model != &e->initialize.model.model ||
      e->request.appearance != 17 || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->blend_frames || m->flags ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  const uint8_t *p = m->b.model->root.bytes, *r = e->resource.bytes;
  return !p[0x17c3] && gh_r702_word(p + 0x2f4) == 0x38700u && m->motion.offset == gh_r702_word(r + 0xd78) &&
         m->sequence_offset == gh_r702_word(r + 0xd7c) &&
         m->sequence_offset <= e->resource.file_extent - 0x58;
}
/* Only226 shares21CAD4;20F goes21CAB8 to the distinct DB0 pair. */
static inline int gh_r700_em26_attack_resource(const gh_actor_motion_bindings *b)
{
  return gh_r700_wave_walk_binding(b) && b->model->enemy_entry->request.dependency_kind == 0x226;
}
static inline int gh_r701_em26_attack_pair(const gh_actor_motion *m)
{
  if (!m || (!gh_r701_em26_resource(&m->b) && !gh_r700_em26_attack_resource(&m->b)) || m->blend_frames != 10 ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const unsigned rows[] = {0xe24, 0xe30, 0xe00, 0xdf4};
  for (unsigned i = 0; i < 4; i++)
    if (m->motion.offset == gh_r702_word(m->b.resource + rows[i]) &&
        (m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 4) ||
         m->sequence_offset == gh_r702_word(m->b.resource + rows[i] + 8)))
      return 1;
  return 0;
}
/* 435940/435B40 dispatch on emNo, independent of EM76's container.
 * 20F alone reads the variant. The positive turn is the next pair. */
static inline unsigned gh_r700_turn_pair(const gh_actor_motion_bindings *b)
{
  if (!b || !b->work || b->work->room != 0x700 ||
      (!gh_r700_wave_resource(b) && !gh_r700_em24_recovery_binding(b)))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r702_word(p + 0x2f4) & 0xffffu) != 0x800 || p[0x2f6] > 1 || p[0x2f7] > 1 || p[0x17c3] > 1 ||
      gh_r702_word(p + 0x6ec))
    return 0;
  switch (gh_r702_word(p + 0x564)) {
  case 0x224:
    return 0x1594;
  case 0x226:
    return 0xd40;
  case 0x20f:
    return p[0x2f7] ? 0xd40 : 0xd28;
  default:
    return 0;
  }
}
/* The R101 EMS appearance6 MD3 uses the same original2359EC
 * arg4/2367C0 captor and PL0C directory as the arena EM0F. */
static inline int gh_r101_em0f_pair_resource(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x101 || m->work != b->work || e->b.work != b->work ||
      m != &e->initialize.model.model || !e->published ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->request.object_kind != 0x202 ||
      e->request.dependency_kind != 0x20f || e->request.appearance != 6 || e->request.flags ||
      e->request.dependency_flags || !gh_enemy202_is_r101_em0f_stamp(e->request.entry_number) ||
      !gh_enemy202_is_room_supported_profile(&e->request, 0x101) || e->initialize.model.occurrence != 3 ||
      m->root.bytes != e->object.view.bytes || !m->motion_owner || m->motion_owner->b.model != m ||
      e->resource.kind != 0x202 || !e->resource.file_extent_known || e->resource.file_extent < 0x1034 ||
      e->resource.file_extent > e->resource.size || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_handle ||
      b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  return (gh_r702_word(p + 0x2fc) >> 16) == 0x202 && gh_r702_word(p + 0x564) == 0x20f &&
         gh_r702_word(p + 0x1648) == 0x20f && !gh_r702_word(p + 0x164c) && !gh_r702_word(p + 0x1644) &&
         p[0x640] == e->request.entry_number && !p[0x641] && p[0x1650] == 6 &&
         p[0x1651] == e->request.entry_number;
}
static inline int gh_em0f_hold4f_binding(const gh_actor_motion_bindings *b)
{
  if (!gh_r701_em26_resource(b) && !gh_r700_wave_walk_binding(b) && !gh_r101_em0f_pair_resource(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return !gh_r702_word(p + 0x6e4) && !gh_r702_word(p + 0x6e8) && !gh_r702_word(p + 0x6ec) &&
         !gh_r702_word(p + 0x6f0) && !gh_r702_word(p + 0x708);
}
/* 257948 issues the same mirrored get-up after a direct recoil
 * and after the wall tail. The move checks the retained hit and wall
 * receipts before issuing C1. Recheck the visible operands here. */
static inline int gh_r700_em0f_getup_paid(const gh_actor_motion_bindings *b)
{
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = gh_r702_word(p + 0x548) >> 16;
  const unsigned before = gh_r702_word(p + 0x17ac);
  const unsigned power = gh_r702_word(p + 0x17b4);
  if (gh_r702_word(p + 0x564) != 0x20f || !hp || power != 10)
    return 0;
  if (before == hp + power)
    return 1;
  const unsigned wall = gh_enemy_wall_debit(((const uint8_t *)b->work)[0x5b1]);
  return wall && before == hp + power + wall && before <= (gh_r702_word(p + 0x548) & 0xffffu) &&
         gh_r702_word(p + 0x17a4) >= power && gh_r702_word(p + 0x17a8) >= power;
}
static inline int gh_r701_em26_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (gh_r700_wave_walk_binding(b) && (gh_r702_word(b->model->root.bytes + 0x2f4) & 0xffffu) == 0x4b00u) {
    const uint8_t *p = b->model->root.bytes;
    return !start && blend == 10 && !flags && !p[0x17c3] && !p[0x2f7] && p[0x2f6] <= 1 &&
           gh_r702_pair(b, mot, seq, 0xfec);
  }
  if (gh_r700_wave_walk_binding(b)) {
    const uint8_t *p = b->model->root.bytes;
    /*211C08's own CF8 idle and both D18/D20 turns retain276468's mirror. */
    if (!(gh_r702_word(p + 0x2f4) & 0xffffu) && p[0x2f6] <= 3 && !p[0x2f7] && p[0x17c3] <= 1 && !start &&
        blend == 10 && flags == 2u * p[0x17c3])
      return gh_r702_pair(b, mot, seq, 0xcf8) || gh_r702_pair(b, mot, seq, 0xd18) ||
             gh_r702_pair(b, mot, seq, 0xd20);
    /*442A60[20F/226-205]=258FC8: one parity draw selects F24/F2C.*/
    if ((gh_r702_word(p + 0x2f4) & 0xffffu) == 0x1101 && !p[0x2f7] && p[0x2f6] <= 1 && p[0x17c3] <= 1 &&
        !start && blend == 3 && flags == 2u * p[0x17c3])
      return gh_r702_pair(b, mot, seq, 0xf24) || gh_r702_pair(b, mot, seq, 0xf2c);
    if ((gh_r702_word(p + 0x2f4) & 0xffffu) == 0x0d01 && !p[0x2f7] && p[0x2f6] <= 1 && p[0x17c3] <= 1 &&
        (!p[0x17c3] || gh_r700_em26_attack_resource(b) ||
         gh_r700_em0f_getup_paid(b)) &&
        !start && blend == 10 && flags == 2u * p[0x17c3])
      return gh_r702_pair(b, mot, seq, (gh_r702_word(p + 0x3ac) & 0x200u) ? 0xf34 : 0xf3c);
  }
  if (gh_em0f_hold4f_binding(b) && (gh_r702_word(b->model->root.bytes + 0x2f4) & 0xffffu) == 0x4f00u) {
    const uint8_t *p = b->model->root.bytes;
    const unsigned phase = p[0x2f6];
    const unsigned row = phase < 2 ? 0x100c : phase < 4 ? 0xff4 : phase < 6 ? 0x1004 : 0xffc;
    return phase <= 7 && !p[0x2f7] && !p[0x17c3] && !start && !flags && blend == (phase >= 4 ? 3u : 0u) &&
           gh_r702_pair(b, mot, seq, row);
  }
  if (!start && blend == 5) {
    const unsigned row = gh_r700_turn_pair(b);
    if (row && flags == 2u * b->model->root.bytes[0x17c3])
      return gh_r702_pair(b, mot, seq, row) || gh_r702_pair(b, mot, seq, row + 8);
  }
  if (!start && !blend && gh_r700_wave_resource(b)) {
    const uint8_t *p = b->model->root.bytes;
    return (gh_r702_word(p + 0x2f4) & 0xffff) == 0x8700 && !p[0x2f7] && p[0x2f6] <= 3 && p[0x17c3] <= 1 &&
           flags == 2u * p[0x17c3] && mot == gh_r702_word(b->resource + 0xd78) &&
           seq == (p[0x2f6] <= 1 ? SIZE_MAX : gh_r702_word(b->resource + 0xd7c));
  }
  if (gh_r700_wave_walk_binding(b) && b->model->enemy_entry->request.dependency_kind == 0x20f) {
    const uint8_t *p = b->model->root.bytes;
    const unsigned state = gh_r702_word(p + 0x2f4) & 0xffffu;
    /*239B88's four own pairs, raw t1=0; the pending caller proves that receipt. */
    if (state == 0x6300u && p[0x2f6] <= 7 && !p[0x2f7] && p[0x17c3] <= 1 && !start &&
        blend == (p[0x2f6] < 2 ? 5u : 3u) && flags == 2u * p[0x17c3])
      return gh_r702_pair(b, mot, seq, 0x1034u + 8u * (p[0x2f6] >> 1));
    /*435D60[20F-202] ->214AFC: own D18/D20. Direction is
     *selected once by the original optional parity and mirror. */
    if (!start && blend == 10 && p[0x17c3] <= 1 && flags == 2u * p[0x17c3] && state == 0x900u &&
        p[0x2f6] <= 1 && p[0x2f7] <= 2) {
      const unsigned side = (p[0x2f7] == 1) ^ (p[0x17c3] != 0);
      return gh_r702_pair(b, mot, seq, gh_enemy_sidestep_row(0x20f, side, 0)) ||
             (p[0x2f7] == 2 && gh_r702_pair(b, mot, seq, gh_enemy_sidestep_row(0x20f, !side, 0)));
    }
    /*22ACE0/22B358 own EM0F throw/held-throw C1s. Raw t1=1
     *retains the previous SEQ, unlike the ordinary blend10 attacks. */
    if (!start && blend == 3 && !p[0x17c3] && !flags) {
      unsigned row = 0, delta = 4;
      if (state == 0x3400u && p[0x2f6] <= 1 && p[0x2f7] <= 1) {
        row = p[0x2f7] ? 0xdd0 : 0xdc4;
        if (row == 0xdc4 && seq == gh_r702_word(b->resource + row + 8))
          delta = 8;
      } else if (state == 0x3600u && p[0x2f6] <= 5 && !p[0x2f7])
        row = 0xddc + 4u * (p[0x2f6] & ~1u);
      if (row)
        return mot == gh_r702_word(b->resource + row) && seq == gh_r702_word(b->resource + row + delta);
    }
    /*43AC50/43AEE0[20F-202] share226's fixed F94, zero RNG.*/
    if (!start && blend == 10 && flags == 2u * p[0x17c3] && p[0x17c3] <= 1 && !p[0x2f7] && p[0x2f6] <= 1 &&
        (state == 0x6b00u || state == 0x6c00u))
      return gh_r702_pair(b, mot, seq, 0xf94);
    if (!start && blend == 10 && p[0x17c3]<=1 && flags==2u*p[0x17c3] && !p[0x2f7] && p[0x2f6] <= 1 &&
        (gh_r702_word(p + 0x2f4) & 0xffffu) == 0x1500u)
      return mot == gh_r702_word(b->resource + 0xdb0) &&
             (seq == gh_r702_word(b->resource + 0xdb4) || seq == gh_r702_word(b->resource + 0xdb8));
    return 0;
  }
  if ((!gh_r701_em26_resource(b) &&
       !(gh_r700_em26_attack_resource(b) &&
         ((gh_r702_word(b->model->root.bytes + 0x2f4) & 0xffffu) == 0x1500u ||
          (gh_r702_word(b->model->root.bytes + 0x2f4) & 0xffffu) == 0x6b00u ||
          (gh_r702_word(b->model->root.bytes + 0x2f4) & 0xffffu) == 0x6c00u ||
          (gh_r702_word(b->model->root.bytes + 0x2f4) & 0xffffu) == 0x4b00u))) ||
      start)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r702_word(p + 0x2f4) & 65535u;
  /*23513C: unlike the common rank5 choice this EM0F-family pair
   *always retains FF0. Original235670 t1=0 releases the old SEQ. */
  if (mode == 0x4b00 && p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] && !flags && blend == 10)
    return gh_r702_pair(b, mot, seq, 0xfec);
  if (mode == 0x900 && p[0x2f6] <= 1 && p[0x2f7] <= 2 && !p[0x17c3] && !flags && blend == 10)
    return (p[0x2f7] != 1 && gh_r702_pair(b, mot, seq, gh_enemy_sidestep_row(0x226, 0, 0))) ||
           (p[0x2f7] != 0 && gh_r702_pair(b, mot, seq, gh_enemy_sidestep_row(0x226, 1, 0)));
  if (p[0x17c3] > 1 || p[0x2f7] || flags != 2u * p[0x17c3])
    return 0;
  if (mode == 0x1500 && p[0x2f6] <= 1 && blend == 10) {
    const unsigned rows[] = {0xe24, 0xe30, 0xe00, 0xdf4};
    for (unsigned i = 0; i < 4; i++)
      if (mot == gh_r702_word(b->resource + rows[i]) && (seq == gh_r702_word(b->resource + rows[i] + 4) ||
                                                         seq == gh_r702_word(b->resource + rows[i] + 8)))
        return 1;
    return 0;
  }
  if ((mode == 0x6b00 || mode == 0x6c00) && p[0x2f6] <= 1 && blend == 10)
    return gh_r702_pair(b, mot, seq, 0xf94);
  if (mode != 0x8700 || p[0x2f6] > 3 || blend || mot != gh_r702_word(b->resource + 0xd78))
    return 0;
  return p[0x2f6] <= 1 ? seq == SIZE_MAX : seq == gh_r702_word(b->resource + 0xd7c);
}
#endif

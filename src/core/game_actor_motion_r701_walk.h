#ifndef GH_GAME_ACTOR_MOTION_R701_WALK_H
#define GH_GAME_ACTOR_MOTION_R701_WALK_H
#include "game_actor_motion_r701_native.h"
#include "game_actor_motion_r702_native.h"
#include "game_actor_motion_r701_em26.h"
#include "game_actor_motion_r605_em11.h"
#include "game_actor_motion_r805_arrival.h"
#include "game_actor_motion_r802_take19.h"
#include "game_enemy_recovery_rows.h"
#include "game_actor_motion_r205_em1a.h"
#include "game_enemy_r600_wave_identity.h"
#include "game_enemy_placement_flags.h"
#include "game_actor_motion_r201_wave456.h"
#include "game_actor_motion_r301_cannon_wait.h"
#include "game_actor_motion_r301_cannon_turn.h"
#include "game_actor_motion_r301_cannon_step.h"
#include "game_actor_motion_r301_cannon_grab.h"
#include "game_actor_motion_r301_armed_move.h"
#include "game_actor_motion_r301_armed47.h"
/* R501's original rewritten EMS[1] four, owning EM17 MD0..3.
 * This certificate authenticates the actual resource, registration and row;
 * each behavior still proves its original state/call and motion selectors. */
static inline int gh_r501_em17_resource_state(const gh_actor_motion_bindings *b, int marked)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x501 || e->b.work != b->work || m->work != b->work ||
      e->request.object_kind != 0x217 || e->request.entry_number > 3 || e->request.appearance ||
      e->request.flags != 0x44080000u || e->request.dependency_flags ||
      !gh_enemy_stage5_is_cem00_entry(&e->request, 0x501) || m != &e->initialize.model.model ||
      !m->root.bytes || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->part_count != 30 || e->resource.kind != 0x217 || !e->resource.file_extent_known ||
      e->resource.file_extent != 4801920u || e->resource.file_extent > e->resource.size ||
      !(marked ? gh_enemy_entry_model_has_r501_death_tail_resource(m) :
                  gh_enemy_entry_model_has_registered_resource(m)) || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_handle || b->borrowed_resource_pools ||
      b->borrowed_resource_snapshot_known)
    return 0;
  static const uint16_t dependencies[4] = {0x217, 0x202, 0x203, 0x216};
  const unsigned stamp = e->request.entry_number, dep = dependencies[stamp];
  unsigned md = 0;
  if (e->request.dependency_kind != dep || gh_enemy_model_occurrence_002ddea0(0x217, dep, &md) ||
      e->initialize.model.occurrence != md)
    return 0;
  const uint8_t *p = m->root.bytes;
  return gh_r701_word(p + 0x564) == dep && (gh_r701_word(p + 0x2fc) >> 16) == 0x217 && p[0x640] == stamp &&
         !p[0x641] && !p[0x1650] && p[0x1651] == stamp && p[0x17c3] <= 1 &&
         gh_r701_word(p + 0x1644) == e->request.flags && gh_r701_word(p + 0x1648) == dep &&
         !gh_r701_word(p + 0x164c);
}
static inline int gh_r501_em17_resource(const gh_actor_motion_bindings *b)
{
  return gh_r501_em17_resource_state(b, 0);
}
static inline int gh_r501_em17_marked_resource(const gh_actor_motion_bindings *b)
{
  return gh_r501_em17_resource_state(b, 1);
}
static inline int gh_r501_em17_binding(const gh_actor_motion_bindings *b)
{
  return gh_r501_em17_resource(b) && !b->model->root.bytes[0x17c3];
}
/* Original R600 REL13C8 six retain EM0D MD0/MD4, including21A TXE22C. */
/* The original second1A7F58 wave keeps appearance6 after its landing.
 *201 with DF1 becomes runtime228 but still owns MD0 and its default rows. */
static inline int gh_r600_reinforcement_resource_state(const gh_actor_motion_bindings *b,int marked)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work->room != 0x600 || e->b.work != b->work || m->work != b->work ||
      !gh_r600_wave_request(&e->request) || m != &e->initialize.model.model ||
      !m->root.bytes || m->root.bytes != e->object.view.bytes || m->root.size < 0x1978 ||
      m->part_count != 30 || e->resource.kind != 0x20d || !e->resource.file_extent_known ||
      e->resource.file_extent != 5121344u || e->resource.file_extent > e->resource.size ||
      !(marked?gh_enemy_entry_model_has_r600_death_tail_resource(m):
               gh_enemy_entry_model_has_registered_resource(m)) || b->resource != e->resource.bytes ||
      b->resource_bytes != e->resource.file_extent || b->borrowed_resource_owner ||
      b->borrowed_resource_entry || b->borrowed_resource_handle || b->borrowed_resource_pools ||
      b->borrowed_resource_snapshot_known)
    return 0;
  /* 44D620 EM0D uses MD0 for201 and MD4 for21A. TXE changes the
  * live dependency to22C while retaining the authored MD4 selection. */
  unsigned occurrence = 0;
  if (gh_enemy_model_occurrence_002ddea0(e->request.object_kind, e->request.dependency_kind, &occurrence) ||
      e->initialize.model.occurrence != occurrence)
    return 0;
  const uint8_t *p = m->root.bytes;
  return gh_r600_wave_runtime_matches(&e->request,gh_r701_word(p + 0x564)) &&
         (gh_r701_word(p + 0x2fc) >> 16) == 0x20d && p[0x640] == e->request.entry_number && !p[0x641] &&
         p[0x1650] == e->request.appearance && p[0x1651] == e->request.entry_number && p[0x17c3] <= 1 &&
         (gh_r701_word(p + 0x1644) == e->request.flags ||
          (gh_r600_initial_wave_request(&e->request) &&
           gh_enemy_placement_flags_match(e->request.flags,gh_r701_word(p + 0x1644)))) &&
         gh_r701_word(p + 0x1648) == e->request.dependency_kind &&
         gh_r701_word(p + 0x164c) == e->request.dependency_flags;
}
/*276468 may choose either native recoil mirror after a real Take.
 *Navigation/attack retains its original nonmirrored binding guard. */
static inline int gh_r600_reinforcement_resource(const gh_actor_motion_bindings *b)
{
  return gh_r600_reinforcement_resource_state(b, 0);
}
static inline int gh_r600_reinforcement_marked_resource(const gh_actor_motion_bindings *b)
{
  return gh_r600_reinforcement_resource_state(b, 1);
}
static inline int gh_r600_reinforcement_binding(const gh_actor_motion_bindings *b)
{
  return gh_r600_reinforcement_resource(b) && !b->model->root.bytes[0x17c3];
}
static inline unsigned gh_r600_turn_row(unsigned dep, int positive)
{
  return gh_r600_md0_dependency(dep) ? (positive ? 0xe4u : 0xdcu) : (positive ? 0x10d4u : 0x10ccu);
}
static inline int gh_r701_walk_binding(const gh_actor_motion_bindings *b)
{
  /* 20C and 24F also select paired rows at 213218 and 213830. */
  return gh_r301_cannon_wait_resource(b) || gh_r205_em1a_resource(b) || gh_r700_em24_recovery_binding(b) ||
         gh_r501_em17_binding(b) || gh_r605_em11_resource(b) || gh_r600_reinforcement_binding(b) ||
         gh_r802_take19_binding(b) || gh_r701_em1d_binding(b) || gh_r701_em26_resource(b) ||
         gh_r201_solo_resource(b) || gh_r700_wave_walk_binding(b) || gh_r805_arrival_row(b);
}
static inline unsigned gh_r701_walk_row(uint32_t dep, unsigned state)
{
  /*4352E0/435500:216/22A ->2131A8/2137A4;224 ->213228/213840;
  *225/24D ->2131E8/213800. Reuse home/chase selectors for all pairs. */
  /*4352E0[226-202]->213310 uses D00.435500[226-202]
   *->213974 emits local6, then binds D38/D3C, not chase+8. */
  /*4352E0[211-202]->213310 selects EM11 D00 slow walk. */
  if(dep==0x211)return state==0x500?0xd00u:0;
  if(dep==0x20f)return state==0x500?0xd00u:state==0x600?0xd10u:0;
  if(dep==0x226)return state==0x500?0xd00u:state==0x600?0xd38u:0;
  return state == 0x500   ? gh_enemy_home_row(dep, 1, 0, 0)
         : state == 0x600 ? (unsigned)gh_enemy_chase_motion_row_00213ea8(dep) + 8u
                          : 0;
}
static inline int gh_r701_walk_pair(const gh_actor_motion_bindings *b, size_t mot, size_t seq, unsigned row)
{
  return row && row + 8 <= b->resource_bytes && mot == gh_r701_word(b->resource + row) &&
         seq == gh_r701_word(b->resource + row + 4);
}
/* 43C240/43C420:201 uses104/10C;21A and TXE22C use110C/1114. */
/* Original Give07 retains the standing source C1 through28FB88.
 * Use the same actual MD0/MD4 rows as the native Move selectors. */
static inline int gh_r600_square_call(const gh_actor_motion *m)
{
  if (!m || !gh_r600_reinforcement_resource(&m->b) || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->flags != 2u * m->b.model->root.bytes[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 1, 0))
    return 0;
  const int md0 = gh_r600_md0_dependency(gh_r701_word(m->b.model->root.bytes + 0x564));
  if (m->blend_frames == 5)
    return gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, md0 ? 0xdc : 0x10cc) ||
           gh_r701_walk_pair(&m->b, m->motion.offset, m->sequence_offset, md0 ? 0xe4 : 0x10d4);
  if (m->blend_frames != 10)
    return 0;
  static const unsigned md0rows[] = {0x98,  0xa0,  0xa8,  0xb0,  0xb8,  0xc0,  0x414, 0x41c,
                                     0x424, 0x42c, 0x434, 0x43c, 0x12c, 0x144, 0x150, 0x18c,
                                     0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc, 0x50c};
  static const unsigned md4rows[] = {0x10a8, 0x10b0, 0x10b8, 0x10c0, 0x10e4, 0x10ec,
                                     0x13e8, 0x13f0, 0x1134, 0x114c, 0x1158, 0x1164};
  const unsigned *rows = md0 ? md0rows : md4rows;
  unsigned count = md0 ? sizeof md0rows / sizeof *md0rows : sizeof md4rows / sizeof *md4rows;
  for (unsigned i = 0; i < count; i++) {
    unsigned row = rows[i];
    const uint8_t *r = m->b.resource;
    if (m->motion.offset == gh_r701_word(r + row) &&
        (m->sequence_offset == gh_r701_word(r + row + 4) ||
         ((row == 0x50c || row == 0x144 || row == 0x18c || row == 0x19c || row == 0x21c || row == 0x22c ||
           row == 0x1fc || row == 0x1134 || row == 0x114c || row == 0x1158 || row == 0x1164) &&
          m->sequence_offset == gh_r701_word(r + row + 8))))
      return 1;
  }
  return 0;
}
static inline int gh_r600_jump75_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                            uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r600_reinforcement_binding(b) || start || blend != 3 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  /*23FA88's201 branch uses F4/FC/10C, retaining each real SEQ.
   * Both the jump74 and jump75 paths bind start0/blend3/release. */
  if ((gh_r701_word(p + 0x2f4) & 65535u) == 0x7400 && gh_r600_md0_dependency(gh_r701_word(p + 0x564)) && p[0x2f6] <= 5 &&
      !p[0x2f7])
    return gh_r701_walk_pair(b, mot, seq, 0xf4u + (p[0x2f6] >= 4 ? 24u : p[0x2f6] >= 2 ? 8u : 0u));
  if ((gh_r701_word(p + 0x2f4) & 65535u) != 0x7500 || p[0x2f6] > 3 || p[0x2f7])
    return 0;
  const unsigned base = gh_r600_md0_dependency(gh_r701_word(p + 0x564)) ? 0x104u : 0x110cu;
  return gh_r701_walk_pair(b, mot, seq, base + (p[0x2f6] >= 2 ? 8u : 0u));
}
/* 435940/435B40 send all four real EM17 dependencies to214388/214534,
 * the684/67C pair; the original2146C4 call is start0/blend5/flags0. */
static inline int gh_r501_turn_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r501_em17_binding(b) || start || blend != 5 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return (gh_r701_word(p + 0x2f4) & 65535u) == 0x800 && p[0x2f6] <= 1 && p[0x2f7] <= 1 &&
         (gh_r701_walk_pair(b, mot, seq, 0x67c) || gh_r701_walk_pair(b, mot, seq, 0x684));
}
/*21A628's201 underflow selects original21A654, not MD1's69C group. */
static inline int gh_r600_em01_attack_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r600_reinforcement_binding(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned dep = gh_r701_word(p + 0x564);
  if ((dep != 0x201 && dep != 0x21a && dep != 0x22c) || (gh_r701_word(p + 0x2f4) & 65535u) != 0x1500 || p[0x2f6] > 1 ||
      p[0x2f7])
    return 0;
  /*437150[21A/22C-202] selects21BA1C's own four MD4 rows, both SEQ ranks. */
  if (dep == 0x21a || dep == 0x22c) {
    const unsigned rows[] = {0x1134, 0x114c, 0x1158, 0x1164};
    for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
      if (mot == gh_r701_word(b->resource + rows[i]) && (seq == gh_r701_word(b->resource + rows[i] + 4) ||
                                                         seq == gh_r701_word(b->resource + rows[i] + 8)))
        return 1;
    return 0;
  }
  const unsigned rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac, 0x21c, 0x22c, 0x1fc};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (mot == gh_r701_word(b->resource + rows[i]) &&
        (seq == gh_r701_word(b->resource + rows[i] + 4) || seq == gh_r701_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
static inline int gh_r600_turn_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r600_reinforcement_binding(b) || start || blend != 5 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned dep = gh_r701_word(p + 0x564);
  return (gh_r701_word(p + 0x2f4) & 65535u) == 0x800 && p[0x2f6] <= 1 && p[0x2f7] <= 1 &&
         (gh_r701_walk_pair(b, mot, seq, gh_r600_turn_row(dep, 0)) ||
          gh_r701_walk_pair(b, mot, seq, gh_r600_turn_row(dep, 1)));
}
static inline int gh_r701_walk_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  /* Original218F0C/219358, own R700 tower runtime224 return-home.
   * The live selector2/6 and original release1 call own1578/157C. */
  if (gh_r700_em24_recovery_binding(b) && !start && blend == 10) {
    const uint8_t *p = b->model->root.bytes;
    const unsigned mode = gh_r701_word(p + 0x16c4);
    if ((mode == 2 || mode == 6) && (gh_r701_word(p + 0x2f4) & 65535u) == 0x1300 && p[0x2f6] <= 1 &&
        !p[0x2f7] && p[0x17c3] <= 1 && flags == 2u * p[0x17c3])
      return gh_r701_walk_pair(b, mot, seq, 0x1578);
  }
  if (!gh_r701_walk_binding(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r701_word(p + 0x2f4) & 65535u;
  return p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 && flags == 2u * p[0x17c3] &&
         gh_r701_walk_pair(b, mot, seq, gh_r701_walk_row(gh_r701_word(p + 0x564), state));
}
static inline int gh_r802_step_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  /* 2149E4 selects the MD1 pair 1584/158C for R700 dependency 224. */
  if ((!gh_r802_take19_binding(b) && !gh_r700_em24_recovery_binding(b) && !gh_r700_wave_walk_binding(b) &&
       !gh_r600_reinforcement_binding(b)&&!gh_r301_cannon_attack_resource(b)) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r701_word(p + 0x2f4) & 65535u) != 0x900 || p[0x2f6] > 1 || p[0x2f7] > 2 || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  const unsigned dep = gh_r701_word(p + 0x564);
  const unsigned side = (p[0x2f7] == 1) ^ p[0x17c3];
  return gh_r701_walk_pair(b, mot, seq, gh_enemy_sidestep_row(dep, side, 0)) ||
         (p[0x2f7] == 2 && gh_r701_walk_pair(b, mot, seq, gh_enemy_sidestep_row(dep, !side, 0)));
}
static inline int gh_r802_recovery_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                              uint32_t start, unsigned blend, uint16_t flags)
{
  /* 23C344 and 23D134 install the chosen recovery with blend 10.
   * REL13C8 uses either the default EM01 sequence or the MD4 pair. */
  const int reinforcement = gh_r600_reinforcement_resource(b);
  if ((!reinforcement && !gh_r802_take19_binding(b)) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r701_word(p + 0x2f4) & 65535u, dep = gh_r701_word(p + 0x564);
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] > 1 || p[0x2f7] || p[0x17c3] > 1 ||
      flags != 2u * p[0x17c3])
    return 0;
  if (reinforcement && dep != 0x201)
    return gh_r701_walk_pair(b,mot,seq,0x13e8) || gh_r701_walk_pair(b,mot,seq,0x13f0);
  if (dep == 0x242 || dep == 0x243)
    return gh_r701_walk_pair(b, mot, seq, 0x36b8);
  for (unsigned i = 0; i < (state == 0x6c00 ? DEFAULT_6C_COUNT : DEFAULT_6C_COUNT - 1); i++)
    if (gh_r701_walk_pair(b, mot, seq, state == 0x6c00 ? default_6c_rows[i] : default_6b_row(i)))
      return 1;
  return 0;
}
static inline int gh_r802_grab_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                          uint32_t start, unsigned blend, uint16_t flags)
{
  const int r600=gh_r600_reinforcement_binding(b)&&gh_r600_md0_dependency(gh_r701_word(b->model->root.bytes+0x564));
  if ((!gh_r802_take19_binding(b)&&!r600) || start ||
      (!r600&&gh_r701_word(b->model->root.bytes + 0x564) != 0x23au) ||
      b->model->enemy_entry->initialize.model.occurrence || b->model->part_count != 30)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = gh_r701_word(p + 0x2f4) & 65535u;
  if (p[0x2f7] || p[0x2f6] > 1 || p[0x17c3] > 1)
    return 0;
  if (state == 0x4b00 && blend == 10 && flags == 2u * p[0x17c3])
    return mot == gh_r701_word(b->resource + 0x50c) &&
           (seq == gh_r701_word(b->resource + 0x510) || seq == gh_r701_word(b->resource + 0x514));
  return state == 0x4d00 && !blend && !flags && gh_r701_walk_pair(b, mot, seq, 0x518);
}
static inline int gh_r802_pickup_walk_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r802_take19_binding(b) || start || blend != 10)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned dep = gh_r701_word(p + 0x564);
  return (dep == 0x242 || dep == 0x243) && gh_r701_word(p + 0x16c4) == 8 &&
         (gh_r701_word(p + 0x2f4) & 65535u) == 0x1300 && p[0x2f6] <= 1 && !p[0x2f7] && p[0x17c3] <= 1 &&
         flags == 2u * p[0x17c3] && gh_r701_walk_pair(b, mot, seq, 0x35e4);
}
#endif

#ifndef GH_ENEMY_R704_H
#define GH_ENEMY_R704_H
#include "game_enemy_entry.h"
#include "game_actor_motion.h"
#include <string.h>
static inline int gh_enemy_r704_is_265_entry(const gh_enemy_request *r, uint16_t room)
{
  return r && room == 0x704 && r->object_kind == 0x265 && r->dependency_kind == 0x265 && !r->entry_number &&
         !r->appearance && !r->dependency_flags && r->flags == 0x440a0000u;
}
/* The split and float converge on the same 3818 fall. The split's
 * behavior bit may already be clear while its status bit persists.
 * Callers remove only the transient bits specific to their phase. */
static inline int gh_enemy_r704_fall_flags(uint32_t behavior, uint32_t status)
{
  return (behavior == 0x24000002u && (status == 0x20001000u || status == 0x28001000u)) ||
         (behavior == 0x24200002u && status == 0x28001000u);
}
static inline int gh_enemy_r704_model(const gh_actor_model *m)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  return e && m->work && m->work == e->b.work && gh_enemy_r704_is_265_entry(&e->request, m->work->room) &&
         m == &e->initialize.model.model && m->root.bytes == e->object.view.bytes &&
         e->resource.kind == 0x265 && e->resource.file_extent_known &&
         e->resource.file_extent == 2102208u && gh_enemy_entry_model_has_registered_resource(m);
}
/* 23A300 slots 2E and 2F bind PL00 against the attacker's DAT. */
static inline unsigned gh_em65_hold_row(unsigned phase)
{
  return phase == 0 ? 0x39ec : phase == 2 ? 0x39f4 : 0;
}
static inline int gh_em65_lender(const gh_enemy_entry *e, const gh_boot_work *work)
{
  return e && e->published && e->handle && work && e->b.work == work &&
         gh_enemy_r704_model(&e->initialize.model.model) && e->object.view.size >= 0x770 &&
         e->resource.bytes && e->resource.size >= e->resource.file_extent;
}
static inline int gh_enemy_r704_parameters(const gh_actor_motion_bindings *b, size_t motion,
                                           size_t candidate, uint32_t start, unsigned blend, uint16_t flags)
{
  /*2133D0: fixed3734, normal3738 / distance-and-MT selected373C. */
  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && blend == 10 && !flags &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint16_t state;
    uint32_t pair[3];
    memcpy(&state, p + 0x2f4, 2);
    memcpy(pair, e->resource.bytes + 0x3734, sizeof(pair));
    if (state == 0x500 && p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] && b->resource == e->resource.bytes &&
        b->resource_bytes == e->resource.file_extent && motion == pair[0] &&
        (candidate == pair[1] || candidate == pair[2]))
      return 1;
  }
  /*21E3A0 shares21F658's own-resource release1/blend10 invocation. */
  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && blend == 10 && !flags &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint32_t state;
    memcpy(&state, p + 0x2f4, 4);
    if ((state & 0xffffu) == 0x1500u && p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] &&
        b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent) {
      static const unsigned rows[] = {0x37a0, 0x37d0, 0x37dc, 0x38f0, 0x38fc, 0x391c};
      for (unsigned i = 0; i < 6; i++) {
        uint32_t pair[3];
        memcpy(pair, b->resource + rows[i], sizeof(pair));
        if (motion == pair[0] && (candidate == pair[1] || (i != 1 && candidate == pair[2])))
          return 1;
      }
    }
  }

  /*2350F4: fixed39D0, rank5 keeps the original alternate SEQ. */
  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && blend == 10 && !flags &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint16_t state;
    memcpy(&state, p + 0x2f4, 2);
    uint32_t pair[3];
    memcpy(pair, e->resource.bytes + 0x39d0, sizeof(pair));
    if (state == 0x4b00 && p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] && b->resource == e->resource.bytes &&
        b->resource_bytes == e->resource.file_extent && motion == pair[0] &&
        (candidate == pair[1] || candidate == pair[2]))
      return 1;
  }

  /*230B90 owns3908 (alternate) /380C (normal), both heat SEQs.
   * The original230CF8 passes blend3, flags0 and t1=0 (release previous). */
  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && blend == 3 && !flags &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint16_t state, hp;
    uint32_t route;
    memcpy(&state, p + 0x2f4, 2);
    memcpy(&hp, p + 0x54a, 2);
    memcpy(&route, p + 0x16d4, 4);
    if (state == 0x1700 && hp && p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] &&
        b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent) {
      const unsigned row = (route & 0x20000000u) ? 0x3908 : 0x380c;
      uint32_t pair[3];
      memcpy(pair, b->resource + row, sizeof(pair));
      return motion == pair[0] && (candidate == pair[1] || candidate == pair[2]);
    }
  }

  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && !flags && blend == 5 &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint16_t state, hp;
    uint32_t previous, power;
    memcpy(&state, p + 0x2f4, 2);
    memcpy(&hp, p + 0x54a, 2);
    memcpy(&previous, p + 0x17ac, 4);
    memcpy(&power, p + 0x17b4, 4);
    if ((state == 0x701 || state == 0x102) && p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] && !hp && previous && previous <= 12 &&
        power == 12 && b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent) {
      uint32_t pair[2];
      memcpy(pair, b->resource + 0x3818, sizeof(pair));
      return motion == pair[0] && candidate == pair[1];
    }
  }

  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && !flags && blend == 10 &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint16_t state;
    memcpy(&state, p + 0x2f4, 2);
    if (state == 0x9c00 && p[0x2f6] <= 5 && p[0x2f7] <= 1 && !p[0x17c3] &&
        b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent) {
      uint32_t pair[2];
      memcpy(pair, b->resource + 0x38b8, sizeof(pair));
      return motion == pair[0] && candidate == pair[1];
    }
  }

  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && !flags &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint16_t state;
    memcpy(&state, p + 0x2f4, 2);
    if (state == 0x9a00 && p[0x2f6] <= 3 && !p[0x2f7] && !p[0x17c3] && b->resource == e->resource.bytes &&
        b->resource_bytes == e->resource.file_extent) {
      const unsigned row = p[0x2f6] < 2 ? 0x38b0 : 0x3778;
      uint32_t pair[2];
      memcpy(pair, b->resource + row, sizeof(pair));
      return blend == (p[0x2f6] < 2 ? 0u : 3u) && motion == pair[0] && candidate == pair[1];
    }
  }

  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && blend == 3 && !flags &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint16_t state;
    memcpy(&state, p + 0x2f4, 2);
    if (state == 0x3000 && p[0x2f6] <= 11 && !p[0x2f7] && !p[0x17c3] && b->resource == e->resource.bytes &&
        b->resource_bytes == e->resource.file_extent) {
      const unsigned phase = p[0x2f6], row = phase <= 1   ? 0x3758
                                             : phase <= 3 ? 0x37ac
                                             : phase <= 5 ? 0x37b8
                                             : phase <= 7 ? 0x37c0
                                             : phase <= 9 ? 0x37c8
                                                          : 0x3760;
      uint32_t pair[3];
      memcpy(pair, b->resource + row, sizeof(pair));
      return motion == pair[0] && (candidate == pair[1] || (row == 0x37ac && candidate == pair[2]));
    }
  }
  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && !flags && blend == 10 &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint16_t state;
    memcpy(&state, p + 0x2f4, 2);
    if (state == 0x9e00 && p[0x2f6] <= 1 && p[0x2f7] <= 1 && !p[0x17c3] &&
        b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent) {
      const unsigned row = p[0x2f7] ? 0x38e0 : 0x38c8;
      uint32_t pair[2];
      memcpy(pair, b->resource + row, sizeof(pair));
      return motion == pair[0] && candidate == pair[1];
    }
  }
  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && !flags && blend == 3 &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint16_t state;
    memcpy(&state, p + 0x2f4, 2);
    if (state == 0x3100 && p[0x2f6] <= 1 && !p[0x2f7] && !p[0x17c3] && b->resource == e->resource.bytes &&
        b->resource_bytes == e->resource.file_extent) {
      uint32_t pair[2];
      memcpy(pair, b->resource + 0x3914, sizeof(pair));
      return motion == pair[0] && candidate == pair[1];
    }
    if (state == 0x9f00 && p[0x2f6] <= 3 && p[0x2f7] <= 1 && !p[0x17c3] &&
        b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent) {
      const unsigned row = p[0x2f6] < 2 ? (p[0x2f7] ? 0x3978 : 0x3990) : (p[0x2f7] ? 0x3980 : 0x3998);
      uint32_t pair[2];
      memcpy(pair, b->resource + row, sizeof(pair));
      return motion == pair[0] && candidate == pair[1];
    }
  }
  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && !flags && blend == 5 &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint16_t state, hp;
    uint32_t status;
    memcpy(&state, p + 0x2f4, 2);
    memcpy(&hp, p + 0x54a, 2);
    memcpy(&status, p + 0x16d4, 4);
    if (state == 0x800 && hp && p[0x2f6] <= 1 && p[0x2f7] <= 1 && !p[0x17c3] &&
        b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent) {
      const unsigned base = (status & 0x20000000u) ? 0x38d0 : 0x3748;
      for (unsigned i = 0; i < 2; i++) {
        uint32_t pair[2];
        memcpy(pair, b->resource + base + 8 * i, sizeof(pair));
        if (motion == pair[0] && candidate == pair[1])
          return 1;
      }
    }
  }
  if (b && gh_enemy_r704_model(b->model) && b->work == b->model->work && !start && !flags && blend == 10 &&
      !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_handle &&
      !b->borrowed_resource_pools && !b->borrowed_resource_snapshot_known) {
    const gh_enemy_entry *e = b->model->enemy_entry;
    const uint8_t *p = b->model->root.bytes;
    uint16_t state, hp;
    memcpy(&state, p + 0x2f4, 2);
    memcpy(&hp, p + 0x54a, 2);
    if (state == 0x900 && hp && p[0x2f6] <= 1 && p[0x2f7] <= 2 && !p[0x17c3] &&
        b->resource == e->resource.bytes && b->resource_bytes == e->resource.file_extent) {
      uint32_t pair[2];
      memcpy(pair, b->resource + 0x3724, sizeof(pair));
      return motion == pair[0] && candidate == pair[1];
    }
  }
  if (!b || !gh_enemy_r704_model(b->model) || b->work != b->model->work || start ||
      (blend != 0 && blend != 10) || flags || b->borrowed_resource_owner || b->borrowed_resource_handle ||
      b->borrowed_resource_entry || b->borrowed_resource_pools || b->borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  uint16_t state;
  memcpy(&state, p + 0x2f4, 2);
  if (b->resource != e->resource.bytes || b->resource_bytes != e->resource.file_extent || p[0x2f6] > 3 ||
      p[0x2f7] || p[0x17c3] || (state != 0x100 && state != 0x300 && state != 0x600 && state != 0x6b00 && state != 0x6c00) ||
      ((state == 0x6b00 || state == 0x6c00) && p[0x2f6] > 1) || (blend == 0 && (state != 0x100 || p[0x2f6] != 0)))
    return 0;
  uint32_t wait_flags;
  memcpy(&wait_flags, p + 0x16d4, 4);
  if (state == 0x600) {
    uint32_t pair[3];
    memcpy(pair, b->resource + 0x3734, sizeof(pair));
    return p[0x2f6] <= 1 && blend == 10 && motion == pair[0] &&
           (candidate == pair[1] || candidate == pair[2]);
  }
  if (state == 0x6c00 && !(wait_flags & 0x20000000u)) {
    uint32_t pair[2];
    memcpy(pair, b->resource + 0x3768, sizeof(pair));
    if (blend == 10 && motion == pair[0] && candidate == pair[1])
      return 1;
  }
  const unsigned row = (state == 0x6b00 || state == 0x6c00) ? ((wait_flags & 0x20000000u) ? 0x3770 : 0x372c)
                       : state == 0x300 && p[0x2f6] >= 2    ? 0x3734
                                                            : 0x3724;
  uint32_t pair[2];
  memcpy(pair, b->resource + row, sizeof(pair));
  return motion == pair[0] && candidate == pair[1];
}
#endif

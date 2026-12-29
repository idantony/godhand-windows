#ifndef GH_GAME_ACTOR_MOTION_R104_WALL_H
#define GH_GAME_ACTOR_MOTION_R104_WALL_H
#include "game_actor_motion.h"
#include "game_actor_motion_arena_boss.h"
#include "game_enemy_entry.h"
#include "game_enemy_model.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r104_wall_word(const uint8_t *p)
{uint32_t v;memcpy(&v,p,4);return v;}
static inline unsigned gh_r104_wall_half(const uint8_t *p)
{return p[0]|(unsigned)p[1]<<8;}
/* The actual203/250 constructor owns EM03's MD. No stamp-only admission,
 * borrowed C1, substituted resource, or retained-power rescaling. */
static inline int gh_actor_motion_r104_wall_resource(const gh_actor_motion_bindings *b)
{
 if(!b||!b->model||!b->work||!gh_enemy_entry_model_has_registered_resource(b->model))return 0;
 const gh_enemy_entry *e=b->model->enemy_entry;
 const uint8_t *p=e->object.view.bytes;const gh_object_view *r=&e->resource;
 return gh_enemy203_is_r104_entry(&e->request,b->work->room)&&b->work==e->b.work&&
    b->model==&e->initialize.model.model&&b->model->root.bytes==p&&e->object.view.size>=0x17d0&&
    e->object.view.original_vtable214==0x4479c8&&gh_r104_wall_word(p+0x214)==0x4479c8&&
    gh_r104_wall_half(p+0x2fe)==0x203&&gh_r104_wall_word(p+0x564)==0x250&&
    !e->request.dependency_flags&&r->kind==0x203&&r->file_extent_known&&r->file_extent>=0xa60&&
    b->resource==r->bytes&&b->resource_bytes==r->file_extent&&p[0x17c3]<=1&&
    !b->borrowed_resource_owner&&!b->borrowed_resource_entry&&!b->borrowed_resource_pools&&
    !b->borrowed_resource_handle&&!b->borrowed_resource_snapshot_known&&
    !gh_r104_wall_word(p+0x6ec)&&!gh_r104_wall_word(p+0x6f0)&&!gh_r104_wall_word(p+0x6f4)&&
    !gh_r104_wall_word(p+0x708)&&!gh_r104_wall_word(p+0x730)&&!gh_r104_wall_word(p+0x738)&&
    ((const uint8_t *)b->work)[0x5b1]<=1; /* 28FCF8 uses unity gain for both. */
}
static inline int gh_actor_motion_r104_wall_ledger(const gh_actor_motion_bindings *b,unsigned extra)
{
 if(!gh_actor_motion_r104_wall_resource(b))return 0;
 /* 2721C4 debits ten through the same receiver without overwriting the
  * saved HP and power of the shockwave or the doubled Give19. */
 const uint8_t *p = b->model->root.bytes;
 const unsigned prior = gh_r104_wall_word(p + 0x17ac), power = gh_r104_wall_word(p + 0x17b4);
 if (extra && extra != 10)
   return 0;
 const unsigned action = gh_r104_wall_half(p + 0x2f4);
 const int stunned = power == 10 &&
                     (action == 0x301u || action == 0x401u || (action == 0xd01u && extra == 10)) &&
                     (gh_r104_wall_word(p + 0x16d0) & 0x80u);
 if (power != 80 && !((power == 20 || stunned) && prior > power + extra))
   return 0;
 return gh_enemy_paid_hit_with_extra(p, power, extra);
}
/* 257948 and the EM50 footstep may follow a direct landing or a
 * wall hit. Both consume the same positive-HP heavy recoil ledger. */
static inline int gh_r104_skill37_recovery(const gh_actor_motion *m)
{
  if (!m || !gh_actor_motion_r104_wall_resource(&m->b))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  /* 2508D8 has written 0D01 before the terrain tail. The ten-point
   * stunned reaction paid a separate ten on the wall. Check the last
   * landing or the new rise before accepting that two-part debit. */
  if (gh_r104_wall_word(p + 0x17b4) == 10 && gh_r104_wall_half(p + 0x2f4) == 0xd01 && !p[0x2f7] &&
      p[0x2f6] <= 1 && gh_actor_motion_r104_wall_ledger(&m->b, 10)) {
    const int rising = p[0x2f6] == 1;
    const size_t first = rising ? 0xb04 : 0xa38;
    const size_t last = rising ? 0xb14 : 0xa58;
    if (m->b.resource_bytes < last + 8 || m->flags != 2u * p[0x17c3] ||
        m->blend_frames != (rising ? 10 : 3) ||
        !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, !rising, 0))
      return 0;
    for (size_t row = first; row <= last; row += rising ? 8u : 0x20u)
      if (m->motion.offset == gh_r104_wall_word(m->b.resource + row) &&
          m->sequence_offset == gh_r104_wall_word(m->b.resource + row + 4))
        return 1;
    return 0;
  }
  /* A second Give19 during the retained B0C replaces the initial
   * heavy debit. Only that issued rise can continue at power10. */
  if (gh_r104_wall_word(p + 0x17b4) == 10) {
    const unsigned hp = gh_r104_wall_half(p + 0x54a);
    return gh_r104_wall_word(p + 0x2f4) == 0x10d01u && hp && hp + 10u <= gh_r104_wall_half(p + 0x548) &&
           gh_r104_wall_word(p + 0x17ac) == hp + 10u && m->motion.frames == 76 && m->blend_frames == 10 &&
           m->flags == 2u * p[0x17c3] && m->b.resource_bytes >= 0xb14 &&
           m->motion.offset == gh_r104_wall_word(m->b.resource + 0xb0c) &&
           m->sequence_offset == gh_r104_wall_word(m->b.resource + 0xb10) &&
           gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry, m, 2, 0, 0);
  }
  return gh_r104_wall_half(p + 0x2f4) == 0xd01 && !p[0x2f7] && p[0x2f6] <= 1 &&
         gh_r104_wall_word(p + 0x17b4) == 20 &&
         (gh_actor_motion_r104_wall_ledger(&m->b, 0) || gh_actor_motion_r104_wall_ledger(&m->b, 10));
}

static inline int gh_actor_motion_r104_wall_call(const gh_actor_motion *m,unsigned blend)
{
 if(!m||!gh_actor_motion_r104_wall_resource(&m->b)||!m->bound||!m->complete||!m->sequence_valid||
    m->b.model->motion_owner!=m||m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||
    m->start_frame_bits||m->blend_frames!=blend||m->flags!=2u*m->b.model->root.bytes[0x17c3])return 0;
 const gh_actor_motion_invocation *c=&m->original_call;
 return c->complete&&c->release_previous&&c->model==m->b.model&&c->work==m->b.work&&
    c->resource==m->b.resource&&c->resource_bytes==m->b.resource_bytes&&
    c->motion_offset==m->motion.offset&&c->candidate_offset==m->sequence_offset&&
    !c->start_frame_bits&&c->blend_frames==blend&&c->flags==m->flags;
}
static inline int gh_actor_motion_r104_wall_row(const gh_actor_motion *m,size_t row)
{
  return m && m->b.resource && row <= m->b.resource_bytes && m->b.resource_bytes - row >= 8 &&
         m->motion.offset == gh_r104_wall_word(m->b.resource + row) &&
         m->sequence_offset == gh_r104_wall_word(m->b.resource + row + 4);
}
/*259C30 selects the same original EM03 B2C/B34 after a paid fall.
 *This is separate from the 80-point heavy-recoil/get-up certificate. */
/*20B630's successful grounded recovery refunds the just-paid12,
 * clears1866, sets54C=5 and selects1401 before the oldABC C1 ends.
 * Keep this refund distinct from the existing paid-flip ledger. */
static inline int gh_r104_refunded_ground_flip(const gh_actor_motion_bindings *b)
{
  if (!gh_actor_motion_r104_wall_resource(b) || b->resource_bytes < 0xb3c ||
      b->model->root.size <= 0x1866 || b->model->enemy_entry->object.view.size <= 0x1866)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const gh_actor_motion *m = b->model->motion_owner;
  const unsigned hp = gh_r104_wall_half(p + 0x54a);
  if (!m || m->b.model != b->model || m->b.resource != b->resource ||
      gh_r104_wall_half(p + 0x2f4) != 0x1401 || p[0x2f6] > 1 || p[0x2f7] || !hp || hp >= 0x8000 ||
      hp > gh_r104_wall_half(p + 0x548) || gh_r104_wall_word(p + 0x17ac) != hp ||
      gh_r104_wall_word(p + 0x17b4) != 12 || p[0x1866] || gh_r104_wall_word(p + 0x17c4) != UINT32_MAX ||
      gh_r104_wall_half(p + 0x17c8) || gh_r104_wall_word(p + 0x16d0) != 0x24200002u ||
      gh_r104_wall_word(p + 0x16d4) != 0x08001000u)
    return 0;
  /* Once259E70 has committed its own C1, it replaces the old Take
  * lifetime. Keep that real call through later samples and cue retries. */
  if (gh_actor_motion_r104_wall_call(m, 3) &&
      ((m->motion.frames == 71 && gh_actor_motion_r104_wall_row(m, 0xb2c)) ||
       (m->motion.frames == 77 && gh_actor_motion_r104_wall_row(m, 0xb34))))
    return 1;
  if (p[0x2f6] || !m->bound || !m->complete || !m->sequence_valid || m->motion.frames != 55 ||
      m->start_frame_bits || m->blend_frames != 5 || (m->flags & ~2u) ||
      !gh_actor_motion_matches_enemy_call(b->model->enemy_entry, m, m->flags, 0, 0) ||
      (!gh_actor_motion_r104_wall_row(m, 0xabc) && !gh_actor_motion_r104_wall_row(m, 0xac4)) ||
      !gh_r104_wall_word(p + 0x54c) || gh_r104_wall_word(p + 0x54c) > 0x40a00000u)
    return 0;
  uint16_t count, flags;
  float next;
  const uint8_t *interval = gh_twin_sample_intervals(m, p, 1, &count, &flags);
  return interval && count == 3 && flags == 0x218 &&
         gh_actor_sequence_interval_mask(interval, count, m->sequence_time, m->sequence_window) == 0x218 &&
         gh_twin_next_cursor(m, &next) && !memcmp(p + 0x430, &next, 4);
}

static inline int gh_r104_triangle_flip_resource(const gh_actor_motion_bindings *b)
{
  if (!gh_actor_motion_r104_wall_resource(b) || b->resource_bytes < 0xb3c)
    return 0;
  if(gh_r104_refunded_ground_flip(b))return 1;
  const uint8_t *p = b->model->root.bytes;
  const unsigned hp = gh_r104_wall_half(p + 0x54a), power = gh_r104_wall_word(p + 0x17b4);
  return gh_r104_wall_half(p + 0x2f4) == 0x1401 && p[0x2f6] <= 1 && !p[0x2f7] && hp && hp < 0x8000 &&
         (power == 12 || power == 24) && gh_r104_wall_word(p + 0x17ac) == hp + power &&
         gh_r104_wall_word(p + 0x17ac) <= gh_r104_wall_half(p + 0x548) &&
         gh_r104_wall_word(p + 0x16d0) == 0x24200002u && gh_r104_wall_word(p + 0x16d4) == 0x08001000u;
}
static inline int gh_r104_triangle_flip_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  if (!gh_r104_triangle_flip_resource(b) || start || blend != 3 ||
      flags != 2u * b->model->root.bytes[0x17c3])
    return 0;
  const unsigned row = (gh_r104_wall_half(b->model->root.bytes + 0x3ac) & 0x200u) ? 0xb2cu : 0xb34u;
  return mot == gh_r104_wall_word(b->resource + row) && seq == gh_r104_wall_word(b->resource + row + 4);
}
/* The body Take is cleared on the next frame. The paid amount survives
 * into 25E600, the death motion and its two sound requests. 28FB88
 * clamps HP, while 17B4 keeps the full normal or doubled attack power. */
static inline int gh_r104_fatal_contact(const uint8_t *p)
{
  const uint32_t power = gh_r104_wall_word(p + 0x17b4);
  const uint32_t before = gh_r104_wall_word(p + 0x17ac);
  return !gh_r104_wall_half(p + 0x54a) && before && before <= gh_r104_wall_half(p + 0x548) &&
         before <= power && (power == 3 || power == 4 || power == 6 || power == 8 || power == 12);
}
/* 25E908/25EBA4 standing death keeps ACC/AD4 under original bit8. */
static inline int gh_actor_motion_bound_r104_square_death(const gh_actor_motion *m)
{
 if(!gh_actor_motion_r104_wall_call(m,5))return 0;
 const uint8_t *p=m->b.model->root.bytes;
 return gh_r104_wall_word(p+0x2f4)==0x10002&&gh_r104_fatal_contact(p)&&
  m->b.resource_bytes>=0xadc && p[0x17c3]<=1&&
  (gh_actor_motion_r104_wall_row(m,0xacc)||gh_actor_motion_r104_wall_row(m,0xad4));
}

/* The original 24FFAC heavy recoil can follow a doubled Give19.
 * Its two attached effects are created before 2F6 advances to one. */
static inline int gh_r104_critical_recoil(const gh_actor_motion *m)
{
  if (!gh_actor_motion_r104_wall_call(m, 2))
    return 0;
  const uint8_t *p = m->b.model->root.bytes;
  return gh_r104_wall_half(p + 0x2f4) == 0x301 && p[0x2f6] <= 2 && !p[0x2f7] &&
         gh_r104_wall_word(p + 0x17b4) != 80 && gh_actor_motion_r104_wall_ledger(&m->b, 0) &&
         (gh_actor_motion_r104_wall_row(m, 0x9f8) || gh_actor_motion_r104_wall_row(m, 0xa00) ||
          gh_actor_motion_r104_wall_row(m, 0xa08));
}

static inline int gh_actor_motion_r104_wave_wall_contact(const gh_actor_motion *m)
{
 if(!gh_actor_motion_r104_wall_call(m,2)||!gh_actor_motion_r104_wall_ledger(&m->b,0))return 0;
 const uint8_t *p=m->b.model->root.bytes;
 return gh_r104_wall_half(p+0x2f4)==0x0301&&(p[0x2f6]==1||p[0x2f6]==2)&&!p[0x2f7]&&
    (gh_actor_motion_r104_wall_row(m,0x9f8)||gh_actor_motion_r104_wall_row(m,0xa00)||
     gh_actor_motion_r104_wall_row(m,0xa08));
}
static inline int gh_actor_motion_bound_r104_wall(const gh_actor_motion *m)
{
 if(!m||!gh_actor_motion_r104_wall_ledger(&m->b,10))return 0;
 const uint8_t *p=m->b.model->root.bytes;const unsigned step=p[0x2f6];
 if(gh_r104_wall_half(p+0x2f4)!=0x0401||p[0x2f7]>1||step<2||step>5)return 0;
 if(!gh_actor_motion_r104_wall_call(m,step==2?2:3))return 0;
 if(step==2)return gh_actor_motion_r104_wall_row(m,0x9f8)||gh_actor_motion_r104_wall_row(m,0xa00)||
    gh_actor_motion_r104_wall_row(m,0xa08);
 const gh_enemy_entry *e = m->b.model->enemy_entry;
 const unsigned row = gh_enemy_wall_row(e->b.boot_elf, e->b.boot_elf_bytes, p, m->b.work->room, step == 5);
 return row && gh_actor_motion_r104_wall_row(m, row);
}
/* 226260 keeps MOT1990; rank5 changes only SEQ1998/199C. */
static inline int gh_r104_attack20_bound(const gh_actor_motion *m)
{
  if (!gh_actor_motion_r104_wall_call(m, 10) || m->b.resource_bytes < 0x19a0)
    return 0;
  const uint8_t *p = m->b.model->root.bytes, *r = m->b.resource;
  if (gh_r104_wall_half(p + 0x2f4) != 0x2000 || p[0x2f6] != 1 || p[0x2f7] != 1 ||
      !gh_r104_wall_half(p + 0x54a) || m->motion.frames != 79 ||
      m->motion.offset != gh_r104_wall_word(r + 0x1990))
    return 0;
  return m->sequence_offset == gh_r104_wall_word(r + 0x1994) ||
         m->sequence_offset == gh_r104_wall_word(r + 0x1998) ||
         m->sequence_offset == gh_r104_wall_word(r + 0x199c);
}
#endif

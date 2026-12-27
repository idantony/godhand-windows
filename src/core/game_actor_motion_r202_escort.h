#ifndef GH_GAME_ACTOR_MOTION_R202_ESCORT_H
#define GH_GAME_ACTOR_MOTION_R202_ESCORT_H
#include "game_actor_motion_r202_entry.h"
#include "game_actor_motion_r702_native.h"
#include <math.h>
static inline int gh_r206_wall_md2_model(const gh_actor_model *, const gh_title_player_view *);
/*436530 selects216078 for native224 as well as legacy205. The four
 * clips use276468 flags and their own normal SEQ, never a hot+8 substitute. */
static inline int gh_r700_em24_0c_owner(const gh_actor_motion_bindings *b)
{
  if (!gh_r700_em24_recovery_binding(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  return p[0x17c3] <= 1 && (int16_t)(gh_r202_entry_word(p + 0x548) >> 16) > 0;
}
static inline int gh_r700_em24_0c_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r700_em24_0c_owner(b))
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r202_entry_word(p + 0x2f4) & 65535u) != 0xc00 || p[0x2f6] > 7 || p[0x2f7] || start ||
      blend != 3 || flags != 2u * p[0x17c3] || b->resource_bytes < 0x163c)
    return 0;
  const unsigned row = 0x161c + 8u * (p[0x2f6] / 2u);
  return mot == gh_r202_entry_word(b->resource + row) && seq == gh_r202_entry_word(b->resource + row + 4);
}

/*216760 uses276468 flags on all four nativeEM24 clips. Only164C
 *has the original Heat5 sequence column; opening and finish keep +4. */
static inline int gh_r700_em24_0d_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r700_em24_0c_owner(b) || start || blend != 3 || b->resource_bytes < 0x1660)
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
  if ((gh_r202_entry_word(p + 0x2f4) & 65535u) != 0xd00 || p[0x2f6] > 7 || p[0x2f7] ||
      flags != 2u * p[0x17c3])
    return 0;
  const unsigned phase = p[0x2f6], row = phase < 2   ? 0x1644u
                                         : phase < 4 ? 0x164cu
                                         : phase < 6 ? 0x1658u
                                                     : 0x15c4u;
  return mot == gh_r202_entry_word(r + row) && (seq == gh_r202_entry_word(r + row + 4) ||
                                                (row == 0x164c && seq == gh_r202_entry_word(r + row + 8)));
}
/*The completed1658 C1 remains the source while its SEQ10 writes phase6.
 *A published PL00 Take may therefore be consumed on either phase. */
static inline int gh_r700_em24_0d_strike(const gh_actor_model *m, const gh_title_player_view *a)
{
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!t || !a || !m->enemy_entry || a != &m->enemy_entry->object.view || !gh_r700_em24_0c_owner(&t->b) ||
      t->b.model != m || m->root.bytes != a->bytes)
    return 0;
  const uint8_t *p = a->bytes, *r = t->b.resource;
  if ((gh_r202_entry_word(p + 0x2f4) & 65535u) != 0xd00 || p[0x2f6] < 5 || p[0x2f6] > 6 || p[0x2f7] ||
      !t->bound || !t->complete || !t->sequence_valid || t->motion.bytes != r ||
      t->motion.size != t->b.resource_bytes || t->motion.offset != gh_r202_entry_word(r + 0x1658) ||
      t->sequence_offset != gh_r202_entry_word(r + 0x165c) || t->start_frame_bits || t->blend_frames != 3 ||
      t->flags != 2u * p[0x17c3] || !gh_actor_motion_matches_enemy_call(m->enemy_entry, t, 2, 1, 0))
    return 0;
  for (unsigned off = 0x1870; off <= 0x1884; off += 0x14)
    if (gh_r202_entry_word(p + off) || gh_r202_entry_word(p + off + 4) != 5 ||
        gh_r202_entry_word(p + off + 8) != 0x3d || gh_r202_entry_word(p + off + 12) ||
        (gh_r202_entry_word(p + off + 16) & 65535u) != 0xf0)
      return 0;
  return 1;
}

/* Runtime205 retains the actual constructor203 MD2 resource. This stable
 * owner is independent of the later action; capture its resource at birth. */
static inline int gh_r202_escort_model(const gh_actor_model*m,const gh_title_player_view*a)
{
  if (m && m->work && m->work->room == 0x206)
    return gh_r206_wall_md2_model(m, a) && m->enemy_entry->request.entry_number == 6 &&
           m->enemy_entry->resource.file_extent == 5574336u &&
           /* EM0C DAT occurrence 1 dispatches motion set 2. */
           m->enemy_entry->initialize.model.occurrence == 1;
  if (!gh_enemy_entry_model_has_registered_resource(m) || !a || a != &m->enemy_entry->object.view)
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *p = a->bytes;
  return a->size >= 0x1898 && m == &e->initialize.model.model && m->root.bytes == p &&
         m->work == e->b.work && gh_enemy203_is_r202_entry(&e->request, m->work->room) &&
         e->request.entry_number && e->initialize.model.occurrence == 2 && m->parts_ready &&
         m->part_count && a->original_vtable214 == 0x4479c8 && gh_r202_entry_word(p + 0x214) == 0x4479c8 &&
         (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x203 && gh_r202_entry_word(p + 0x564) == 0x205 &&
         gh_r202_entry_word(p + 0x1644) == 0x04000000u && gh_r202_entry_word(p + 0x1648) == 0x205 &&
         !gh_r202_entry_word(p + 0x164c) && !p[0x1650] && p[0x1651] == e->request.entry_number &&
         (uint16_t)gh_r202_entry_word(p + 0x640) == e->request.entry_number;
}
/* The R206 wall entrant owns EM0C's DAT. Its runtime 205 selects
 * 436550's same MD2 jump and landing sequence after 218C48. */
static inline int gh_r206_wall_md2_model(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!gh_enemy_entry_model_has_registered_resource(m) || !m->enemy_entry || !a ||
      a != &m->enemy_entry->object.view)
    return 0;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *p = a->bytes;
  return a->size >= 0x1898 && m == &e->initialize.model.model && m->root.bytes == p && m->work &&
         m->work == e->b.work && m->work->room == 0x206 &&
         gh_enemy_stage2_is_cem00_entry(&e->request, 0x206) && e->request.object_kind == 0x20c &&
         e->request.dependency_kind == 0x205 && e->request.appearance == 6 && m->parts_ready &&
         m->part_count && gh_r202_entry_word(p + 0x214) == a->original_vtable214 &&
         (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x20c && gh_r202_entry_word(p + 0x564) == 0x205 &&
         gh_r202_entry_word(p + 0x1644) == e->request.flags && gh_r202_entry_word(p + 0x1648) == 0x205 &&
         gh_r202_entry_word(p + 0x164c) == e->request.dependency_flags && p[0x1650] == 6 &&
         p[0x1651] == e->request.entry_number &&
         (uint16_t)gh_r202_entry_word(p + 0x640) == e->request.entry_number &&
         gh_r202_entry_word(p + 0x16c4) == 2;
}
/* Native R206 EM0C occurrence1 retains runtime205 after landing.
 * 436120[205-205] is215124:15A4, four ticks, scale1;2151E8
 * alone chooses frame0/4 from variant1/0. */
static inline int gh_r206_wall_evade_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!b || !b->model || !b->model->enemy_entry || !b->work || b->work->room != 0x206 ||
      !gh_r202_escort_model(b->model, &b->model->enemy_entry->object.view))
    return 0;
  const gh_enemy_entry *e = b->model->enemy_entry;
  const uint8_t *p = b->model->root.bytes;
  const gh_object_view *r = &e->resource;
  return b->resource == r->bytes && b->resource_bytes == r->file_extent && r->file_extent >= 0x15ac &&
         !b->borrowed_resource_owner && !b->borrowed_resource_entry && !b->borrowed_resource_pools &&
         !b->borrowed_resource_handle && !b->borrowed_resource_snapshot_known &&
         (gh_r202_entry_word(p + 0x2f4) & 65535u) == 0xa00 && p[0x2f6] <= 1 && p[0x2f7] <= 1 &&
         !p[0x17c3] && !gh_r202_entry_word(p + 0x6ec) && !gh_r202_entry_word(p + 0x6f0) &&
         start == (p[0x2f7] ? 0u : 0x40800000u) && blend == 3 && flags == 0x40 &&
         mot == gh_r202_entry_word(r->bytes + 0x15a4) && seq == gh_r202_entry_word(r->bytes + 0x15a8);
}
static inline int gh_r206_wall_jump_model(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!gh_r206_wall_md2_model(m, a))
    return 0;
  const uint8_t *p = a->bytes;
  return !p[0x17c3] && !gh_r202_entry_word(p + 0x6ec) && !gh_r202_entry_word(p + 0x6f0) &&
         (gh_r202_entry_word(p + 0x548) >> 16) && (gh_r202_entry_word(p + 0x2f4) & 0xffff) == 0xd00;
}
/* MD2 uses the same local attack sound on the standing punch and the
 * close finish of 216760. Both publish an unsplit Take through PL00. */
static inline int gh_r202_escort_strike(const gh_actor_model*m,const gh_title_player_view*a)
{
 if(!gh_r202_escort_model(m,a)&&!gh_r206_wall_jump_model(m,a))return 0;
 const gh_enemy_entry*e=m->enemy_entry;
 const gh_actor_motion*t=m->motion_owner;
 const uint8_t*p=a->bytes;
 const uint32_t state=gh_r202_entry_word(p+0x2f4);
 const int punch=state==0x11500;
 const size_t row=punch?0x15dc:0x1658;
 const gh_object_view*r=&e->resource;
 return (punch||state==0x50d00)&&!p[0x17c3]&&!gh_r202_entry_word(p+0x6ec)&&
   t&&t->b.model==m&&t->b.work==m->work&&t->b.resource==r->bytes&&t->b.resource_bytes==r->file_extent&&
   r->file_extent>=row+8&&t->motion.offset==gh_r202_entry_word(r->bytes+row)&&
   t->sequence_offset==gh_r202_entry_word(r->bytes+row+4)&&!t->start_frame_bits&&
   t->blend_frames==(punch?10:3)&&gh_actor_motion_matches_enemy_call(e,t,0,1,0);
}
/* 2289B8 uses consecutive MD2 clips. The Heat-5 sequence lives in
 * the third column of each row. Both publish Give37 with no override. */
/* Original228A38/228C24 retain276468's mirror for both native
 * EM24 clips. The registered EM76 MD1 owns its15F8/1604 directories. */
static inline int gh_r700_em24_combo_parameters(const gh_actor_motion_bindings *b, size_t mo, size_t se,
                                                uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r700_em24_recovery_binding(b) || start)
    return 0;
  const uint8_t *p = b->model->root.bytes, *r = b->resource;
  const unsigned state = gh_r202_entry_word(p + 0x2f4) & 65535u;
  if (state != 0x2b00 || p[0x2f6] > 3 || p[0x2f7] || p[0x17c3] > 1 || flags != 2u * p[0x17c3])
    return 0;
  const unsigned row = p[0x2f6] >= 2 ? 0x1604u : 0x15f8u;
  return blend == (p[0x2f6] >= 2 ? 1u : 3u) && mo == gh_r202_entry_word(r + row) &&
         (se == gh_r202_entry_word(r + row + 4) || se == gh_r202_entry_word(r + row + 8));
}

static inline int gh_r202_escort_combo(const gh_actor_model*m,const gh_title_player_view*a,int second)
{
  if (m && m->motion_owner && a && m->enemy_entry && a == &m->enemy_entry->object.view &&
      gh_r700_em24_recovery_binding(&m->motion_owner->b)) {
    const gh_actor_motion *t = m->motion_owner;
    const uint8_t *r = t->b.resource;
    const unsigned row = second ? 0x1604u : 0x15f8u;
    return t->b.model == m && !t->start_frame_bits && t->blend_frames == (second ? 1u : 3u) &&
           t->flags == 2u * a->bytes[0x17c3] &&
           gh_actor_motion_matches_enemy_call(m->enemy_entry, t, 2, 1, 0) &&
           t->motion.offset == gh_r202_entry_word(r + row) &&
           (t->sequence_offset == gh_r202_entry_word(r + row + 4) ||
            t->sequence_offset == gh_r202_entry_word(r + row + 8));
  }
 if(!gh_r202_escort_model(m,a)&&
    !(m&&m->motion_owner&&a&&m->root.bytes==a->bytes&&m->enemy_entry&&
      a==&m->enemy_entry->object.view&&gh_actor_motion_r203_em08_owner(&m->motion_owner->b)))return 0;
 const gh_actor_motion*t=m->motion_owner;
 const gh_enemy_entry*e=m->enemy_entry;
 const size_t row=second?0x1604:0x15f8;
 const uint8_t*r=e->resource.bytes;
 return !a->bytes[0x17c3]&&!gh_r202_entry_word(a->bytes+0x6ec)&&
   gh_actor_motion_matches_enemy_call(e,t,0,1,0)&&t->blend_frames==(second?1:3)&&
   t->b.resource_bytes>=row+12&&t->motion.offset==gh_r202_entry_word(r+row)&&
   (t->sequence_offset==gh_r202_entry_word(r+row+4)||t->sequence_offset==gh_r202_entry_word(r+row+8));
}
/* The Take overwrites 2F4 before the death or hurt motion binds.
 * Keep checking the actual interrupted MD2 call after that write. */
static inline int gh_r202_escort_attack_clip(const gh_actor_model *model,const gh_title_player_view *actor,int post)
{
 if(!gh_r202_escort_model(model,actor))return 0;
 const gh_actor_motion *m=model->motion_owner;
 const gh_enemy_entry *e=model->enemy_entry;
 const uint32_t mode=gh_r202_entry_word(actor->bytes+0x2f4);
 if(!m||m->b.model!=model||m->start_frame_bits||m->flags||
    !gh_actor_motion_matches_enemy_call(e,m,0,1,0))return 0;
 if((post||mode==0x11500)&&m->blend_frames==10&&m->b.resource_bytes>=0x15e4&&
    m->motion.offset==gh_r202_entry_word(e->resource.bytes+0x15dc)&&
    m->sequence_offset==gh_r202_entry_word(e->resource.bytes+0x15e0))return 1;
 return (post||mode==0x12b00)&&gh_r202_escort_combo(model,actor,0);
}
/* CORE58:2 attaches to part zero at frame 19 of 15A8 or the first
 * recovery sample of 15C8 (rush) and 1630 (knife throw). */
/* The D08 EL70 and15A4 EM08 evades issue the same original58:02
 * part-zero dust. Separate stable resource ownership from the queued SEQ
 * sample so the real emitter/particle may outlive its actor's next action. */
static inline int gh_native_evade_dust_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || !a || a != &e->object.view || m != &e->initialize.model.model ||
      m->root.bytes != a->bytes || !a->bytes || a->size < 0x1978 || m->root.size != a->size || !m->work ||
      m->work != e->b.work ||
      !(gh_enemy_entry_model_has_registered_resource(m)||
        (m->work->room==0x301&&gh_enemy_entry_model_has_marked_resource(m))) || t->b.model != m ||
      t->b.work != m->work || t->b.resource != e->resource.bytes ||
      t->b.resource_bytes != e->resource.file_extent || t->b.borrowed_resource_owner ||
      t->b.borrowed_resource_entry || t->b.borrowed_resource_pools || t->b.borrowed_resource_handle ||
      t->b.borrowed_resource_snapshot_known)
    return 0;
  if(m->work->room==0x206&&gh_r202_escort_model(m,a))return 1;
  if(gh_r700_em24_recovery_binding(&t->b))return 1;
  if (gh_actor_motion_r203_em08_binding(&t->b))
    return 1;
  const uint8_t *p = a->bytes;
  const unsigned dep = gh_r202_entry_word(p + 0x564);
  /* R301 EMS0..4: texture exchange is original1/2/4, not zero.
   * This is the persistent own-MD identity, never a dust birthday. */
  if (m->work->room == 0x301 && e->request.object_kind == 0x270 && e->request.entry_number <= 4 &&
      gh_enemy_mixed_matches_runtime(&e->request, 0x301, dep))
    return dep >= 0x270 && dep <= 0x274 && m->part_count == 37 && m->parts_ready &&
           e->initialize.model.occurrence == (dep == 0x274 ? 1u : 0u) && e->resource.kind == 0x270 &&
           e->resource.file_extent_known && e->resource.file_extent == 5085312u &&
           e->resource.file_extent <= e->resource.size &&
           gh_r202_entry_word(p + 0x1644) == e->request.flags &&
           gh_r202_entry_word(p + 0x1648) == e->request.dependency_kind &&
           gh_r202_entry_word(p + 0x164c) == e->request.dependency_flags &&
           (gh_r202_entry_word(p + 0x2fc) >> 16) == 0x270 &&
           (gh_r202_entry_word(p + 0x640) & 65535u) == e->request.entry_number &&
           p[0x1650] == e->request.appearance && p[0x1651] == e->request.entry_number;
  return m->work->room == 0x603 && dep >= 0x270 && dep <= 0x274 &&
         gh_enemy_mixed_matches_runtime(&e->request, e->b.work->room, dep) && m->part_count == 37 && m->parts_ready &&
         e->initialize.model.occurrence == (dep == 0x274 ? 1u : 0u) && e->resource.file_extent == 5085312 &&
         !gh_r202_entry_word(p + 0x1644) && gh_r202_entry_word(p + 0x1648) == e->request.dependency_kind &&
         !gh_r202_entry_word(p + 0x164c) && !p[0x17c3];
}
/* 1608/160C's one literal effect is frame19, CORE58:02, root0;
 * 0013 is the frame field, not an effect index. Retain the same sampled
 * own C1 and copied queue as the original14FB48 invocation. */
static inline const uint8_t *gh_r700_em24_combo_dust_record(const gh_actor_model *m,
                                                            const gh_title_player_view *a)
{
  if (!m || !m->motion_owner || !a || !m->enemy_entry || a != &m->enemy_entry->object.view ||
      !gh_r700_em24_recovery_binding(&m->motion_owner->b) || !gh_r202_escort_combo(m, a, 1))
    return NULL;
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = a->bytes, *r = t->b.resource;
  const size_t n = t->b.resource_bytes, se = t->sequence_offset;
  if ((gh_r202_entry_word(p + 0x2f4) & 65535u) != 0x2b00 || p[0x2f6] != 3 || p[0x2f7] ||
      t->sequence_stage || !t->sequence_effect_gate || !(p[0x410] & 0x80) ||
      (gh_r202_entry_word(p + 0x3ac) >> 16) != 1 || gh_r202_entry_word(p + 0x3b0) != 0x258 ||
      gh_r202_entry_word(p + 0x3b4) != UINT32_MAX || gh_r202_entry_word(p + 0x3b8) != 0x100 ||
      memcmp(p + 0x41c, &t->sequence_time, 4) || !isfinite(t->sequence_time) ||
      !isfinite(t->sequence_window) || t->sequence_window <= 0 || t->sequence_time < 19 ||
      t->sequence_time >= 19 + t->sequence_window || se > n || n - se < 32)
    return NULL;
  const uint8_t *s = r + se;
  const unsigned off = s[20] + 256u * s[21], count = s[22] + 256u * s[23];
  static const uint8_t literal[12] = {255, 255, 255, 255, 19, 0, 0, 0x58, 2, 0, 1, 0};
  if (memcmp(s, "SEQ\0", 4) || s[28] != 1 || count != 1 || off < 32 || off > n - se || n - se - off < 12 ||
      memcmp(s + off, literal, 12))
    return NULL;
  return s + off;
}

/* Slot consumers call this only after a strict issued-record birth.
 *Keep actual handle/source-epoch checks in the slot, independent of later
 *weapons, HP and AI; publication may have advanced to the normal mark. */
static inline int gh_r700_em24_issued_effect_owner(const gh_actor_model *m, const gh_title_player_view *a)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  return e && a && m == &e->initialize.model.model && a->bytes == m->root.bytes &&
         a->alias_f0 == m->root.alias_f0 && a->size == m->root.size && m->work && m->work == e->b.work &&
         m->work->room == 0x700 && e->request.object_kind == 0x276 && e->request.dependency_kind == 0x224 &&
         !e->request.flags && !e->request.appearance && !e->request.dependency_flags &&
         e->request.entry_number >= 3 && e->request.entry_number <= 6 && m->part_count == 30 &&
         e->resource.file_extent == 5777856u &&
         (gh_enemy_entry_model_has_registered_resource(m) || gh_enemy_entry_model_has_marked_resource(m));
}
static inline const uint8_t *gh_r700_em24_0d_dust_record(const gh_actor_model *m,
                                                         const gh_title_player_view *a)
{
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!t || !a || !m->enemy_entry || a != &m->enemy_entry->object.view || !gh_r700_em24_0c_owner(&t->b) ||
      !t->bound || !t->complete || !t->sequence_valid)
    return NULL;
  const uint8_t *p = a->bytes, *r = t->b.resource;
  const size_t se = t->sequence_offset, n = t->b.resource_bytes;
  if ((gh_r202_entry_word(p + 0x2f4) & 65535u) != 0xd00 || p[0x2f6] != 7 || p[0x2f7] ||
      t->start_frame_bits || t->blend_frames != 3 || t->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(m->enemy_entry, t, 2, 1, 0) ||
      t->motion.offset != gh_r202_entry_word(r + 0x15c4) || se != gh_r202_entry_word(r + 0x15c8) ||
      t->motion.bytes != r || t->motion.size != n || se > n || n - se < 32 || t->sequence_stage ||
      !t->sequence_effect_gate || !(p[0x410] & 0x80) || (gh_r202_entry_word(p + 0x3ac) >> 16) != 1 ||
      gh_r202_entry_word(p + 0x3b0) != 0x258 || gh_r202_entry_word(p + 0x3b4) != UINT32_MAX ||
      gh_r202_entry_word(p + 0x3b8) != 0x100 || memcmp(p + 0x41c, &t->sequence_time, 4) ||
      !isfinite(t->sequence_time) || !isfinite(t->sequence_window) || t->sequence_window <= 0 ||
      t->sequence_time < 0 || t->sequence_time >= t->sequence_window)
    return NULL;
  const uint8_t *s = r + se;
  const unsigned off = s[20] + 256u * s[21];
  static const uint8_t literal[12] = {255, 255, 255, 255, 0, 0, 0, 0x58, 2, 0, 1, 0};
  return !memcmp(s, "SEQ\0", 4) && s[28] == 1 && (s[22] + 256u * s[23]) == 1 && off >= 32 &&
                 off <= n - se && n - se - off >= 12 && !memcmp(s + off, literal, 12)
             ? s + off
             : NULL;
}

static inline const uint8_t *gh_r700_em24_0c_dust_record(const gh_actor_model *m,
                                                         const gh_title_player_view *a)
{
  if (!m || !m->motion_owner || !a || !m->enemy_entry || a != &m->enemy_entry->object.view ||
      !gh_r700_em24_0c_owner(&m->motion_owner->b))
    return NULL;
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = a->bytes, *r = t->b.resource;
  const size_t n = t->b.resource_bytes, se = t->sequence_offset;
  if ((gh_r202_entry_word(p + 0x2f4) & 65535u) != 0xc00 || p[0x2f6] != 5 || p[0x2f7] || !t->bound ||
      !t->complete || !t->sequence_valid || t->start_frame_bits || t->blend_frames != 3 ||
      t->flags != 2u * p[0x17c3] || !gh_actor_motion_matches_enemy_call(m->enemy_entry, t, 2, 1, 0) ||
      t->motion.offset != gh_r202_entry_word(r + 0x162c) || se != gh_r202_entry_word(r + 0x1630) ||
      t->sequence_stage || !t->sequence_effect_gate || !(p[0x410] & 0x80) ||
      (gh_r202_entry_word(p + 0x3ac) >> 16) != 1 || gh_r202_entry_word(p + 0x3b0) != 0x258 ||
      gh_r202_entry_word(p + 0x3b4) != UINT32_MAX || gh_r202_entry_word(p + 0x3b8) != 0x100 ||
      memcmp(p + 0x41c, &t->sequence_time, 4) || !isfinite(t->sequence_time) ||
      !isfinite(t->sequence_window) || t->sequence_window <= 0 || t->sequence_time < 0 ||
      t->sequence_time >= t->sequence_window || se > n || n - se < 32)
    return NULL;
  const uint8_t *s = r + se;
  const unsigned off = s[20] + 256u * s[21], count = s[22] + 256u * s[23];
  static const uint8_t literal[12] = {255, 255, 255, 255, 0, 0, 0, 0x58, 2, 0, 1, 0};
  if (memcmp(s, "SEQ\0", 4) || s[28] != 1 || count != 1 || off < 32 || off > n - se || n - se - off < 12 ||
      memcmp(s + off, literal, 12))
    return NULL;
  return s + off;
}

static inline const uint8_t *gh_native_evade_dust_record(const gh_actor_model *m,
                                                         const gh_title_player_view *a)
{
  const uint8_t *finish = gh_r700_em24_0d_dust_record(m, a);
  if (finish)
    return finish;
  const uint8_t *landing = gh_r700_em24_0c_dust_record(m, a);
  if (landing)
    return landing;
  const uint8_t *combo = gh_r700_em24_combo_dust_record(m, a);
  if (combo)
    return combo;
  if (!gh_native_evade_dust_owner(m, a))
    return NULL;
  const gh_actor_motion *t = m->motion_owner;
  const gh_enemy_entry *e = m->enemy_entry;
  const uint8_t *p = a->bytes, *r = e->resource.bytes;
  const size_t n = e->resource.file_extent;
  const int el70 = (m->work->room == 0x603 || m->work->room == 0x301);
  const int r301_chase = m->work->room == 0x301 && p[0x2f5] == 7;
  const size_t row = el70 ? 0xd08 : 0x15a4;
  const int native24 = gh_r700_em24_recovery_binding(&t->b);
  /*215460 can choose the successor before its authored19 root dust.
   *Retain the issued0/4-frame15A4 invocation, not the new action byte. */
  const uint32_t start = r301_chase ? 0u : native24 ? t->start_frame_bits : p[0x2f7] ? 0u : el70 ? 0x40c00000u : 0x40800000u;
  const uint16_t call_flags = r301_chase ? 0u : (uint16_t)(0x40u | (native24 ? 2u * p[0x17c3] : 0u));
  const float frame = el70 ? 21.0f : 19.0f;
  if ((!native24 &&
       (gh_r202_entry_word(p + 0x2f4) != ((r301_chase ? 0x10700u : 0x10a00u) | ((uint32_t)p[0x2f7] << 24)) || p[0x2f7] > 1)) ||
      (native24 && start && start != 0x40800000u) || (native24 ? p[0x17c3] > 1 : p[0x17c3] != 0) ||
      !t->bound || !t->complete || !t->sequence_valid || t->motion.bytes != r || t->motion.size != n ||
      n < row + 8 || t->motion.offset != gh_r202_entry_word(r + row) ||
      t->sequence_offset != gh_r202_entry_word(r + row + 4) ||
      !gh_actor_motion_matches_enemy_call(e, t, call_flags, 1, start) ||
      t->start_frame_bits != start || t->blend_frames != (r301_chase ? 10u : 3u) ||
      t->flags != call_flags || gh_r202_entry_word(p + 0x6ec) ||
      gh_r202_entry_word(p + 0x6f0) || !(gh_r202_entry_word(p + 0x548) >> 16) || t->sequence_stage ||
      !t->sequence_effect_gate || !(p[0x410] & 0x80) || (gh_r202_entry_word(p + 0x3ac) >> 16) != 1 ||
      gh_r202_entry_word(p + 0x3b0) != 0x258 || gh_r202_entry_word(p + 0x3b4) != UINT32_MAX ||
      gh_r202_entry_word(p + 0x3b8) != 0x100 || memcmp(p + 0x41c, &t->sequence_time, 4) ||
      !isfinite(t->sequence_time) || !isfinite(t->sequence_window) || t->sequence_window <= 0 ||
      t->sequence_time < frame || t->sequence_time >= frame + t->sequence_window ||
      t->sequence_offset > n || n - t->sequence_offset < 32)
    return NULL;
  const uint8_t *s = r + t->sequence_offset;
  const unsigned off = (unsigned)s[20] + 256u * s[21];
  const unsigned count = (unsigned)s[22] + 256u * s[23];
  const uint8_t record[12] = {
      255, 255, 255, 255, (uint8_t)(el70 ? 21 : 19), 0, (uint8_t)(el70 ? 0 : 0x80), 0x58, 2, 0, 1, 0};
  if (memcmp(s, "SEQ", 4) || s[0x1c] != 1 || count != 1 || off < 32 || off > n - t->sequence_offset ||
      n - t->sequence_offset - off < 12 || memcmp(s + off, record, 12))
    return NULL;
  return s + off;
}
static inline int gh_r202_escort_evade_root(const gh_actor_model*m,const gh_title_player_view*a)
{
 if(gh_native_evade_dust_record(m,a))return 1;
 if(!gh_r202_escort_model(m,a)&&!gh_r206_wall_jump_model(m,a))return 0;
 const gh_actor_motion*t=m->motion_owner;const gh_enemy_entry*e=m->enemy_entry;const gh_object_view*r=&e->resource;const uint8_t*p=a->bytes;
 const uint32_t state=gh_r202_entry_word(p+0x2f4);
 const int recovery=state==0x70d00u||state==0x50c00u;
 if(!recovery&&state!=0x01010a00u&&state!=0x10a00u)return 0;
 const size_t row=state==0x50c00u?0x162c:recovery?0x15c4:0x15a4;
 const unsigned flags=recovery?0u:0x40u;
 const float frame=recovery?0.0f:19.0f;
 if(!t||t->b.model!=m||t->b.work!=e->b.work||!t->bound||!t->complete||!t->sequence_valid||
  t->b.resource!=r->bytes||t->b.resource_bytes!=r->file_extent||t->motion.bytes!=r->bytes||t->motion.size!=r->file_extent||
  r->file_extent<row+8||t->motion.offset!=gh_r202_entry_word(r->bytes+row)||t->sequence_offset!=gh_r202_entry_word(r->bytes+row+4)||
  !gh_actor_motion_matches_enemy_call(e,t,0x40,1,state==0x10a00u?0x40800000u:0u)||t->blend_frames!=3||t->flags!=flags||
  p[0x17c3]||gh_r202_entry_word(p+0x6ec)||gh_r202_entry_word(p+0x6f0)||
  !(gh_r202_entry_word(p+0x548)>>16)||
  t->b.borrowed_resource_owner||t->b.borrowed_resource_entry||t->b.borrowed_resource_pools||t->b.borrowed_resource_handle||t->b.borrowed_resource_snapshot_known||
  t->sequence_offset>r->file_extent||r->file_extent-t->sequence_offset<0x20)return 0;
 const uint8_t*s=r->bytes+t->sequence_offset;uint16_t off,count;memcpy(&off,s+0x14,2);memcpy(&count,s+0x16,2);
 if(memcmp(s,"SEQ\0",4)||s[0x1c]!=1||count!=1||off<0x20||off>r->file_extent-t->sequence_offset||r->file_extent-t->sequence_offset-off<12)return 0;
 static const uint8_t record[]={255,255,255,255,19,0,0x80,0x58,2,0,1,0};
 static const uint8_t landing[]={255,255,255,255,0,0,0,0x58,2,0,1,0};
 return !memcmp(s+off,recovery?landing:record,12)&&!t->sequence_stage&&t->sequence_effect_gate&&(p[0x410]&0x80)&&
  (gh_r202_entry_word(p+0x3ac)>>16)==1&&gh_r202_entry_word(p+0x3b0)==0x258&&gh_r202_entry_word(p+0x3b4)==UINT32_MAX&&gh_r202_entry_word(p+0x3b8)==0x100&&
  !memcmp(p+0x41c,&t->sequence_time,4)&&isfinite(t->sequence_time)&&isfinite(t->sequence_window)&&t->sequence_window>0&&t->sequence_time>=frame&&t->sequence_time<frame+t->sequence_window;
}
#endif

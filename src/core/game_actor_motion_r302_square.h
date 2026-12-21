#ifndef GH_GAME_ACTOR_MOTION_R302_SQUARE_H
#define GH_GAME_ACTOR_MOTION_R302_SQUARE_H
#include "game_actor_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_row2.h"
#include <string.h>
static inline uint32_t gh_r302_square_word(const uint8_t *p){uint32_t n;memcpy(&n,p,4);return n;}
static inline unsigned gh_r302_square_half(const uint8_t *p){return p[0]|(unsigned)p[1]<<8;}
/* 24C62C/24DD10 select EM52's own weak/strong MD0 hurt pairs.
 * Retained3/6 debit outlives the hit area's four-frame producer lifetime. */
static inline int gh_r302_square_binding(const gh_actor_motion_bindings *b)
{
 const gh_actor_model *model=b?b->model:NULL;const gh_enemy_entry *e=model?model->enemy_entry:NULL;
 if(!e||!b->work||!gh_enemy252_is_r302_entry(&e->request,b->work->room)||
  model!=&e->initialize.model.model||model->native_identity!=model||!model->ready||!model->parts_ready||
  b->work!=e->b.work||model->root.bytes!=e->object.view.bytes||model->root.size<0x186c||
  e->initialize.model.occurrence||!gh_enemy_entry_model_has_registered_resource(model)||
  b->resource!=e->resource.bytes||!e->resource.file_extent_known||b->resource_bytes!=e->resource.file_extent||
  b->resource_bytes<0x24fc||b->resource_bytes>e->resource.size||b->borrowed_resource_owner||b->borrowed_resource_entry||
  b->borrowed_resource_pools||b->borrowed_resource_handle||b->borrowed_resource_snapshot_known)return 0;
 const uint8_t *p=model->root.bytes;const unsigned hp=gh_r302_square_half(p+0x54a),saved=gh_r302_square_word(p+0x17ac),power=gh_r302_square_word(p+0x17b4);
 return hp&&hp<0x8000&&(power==3||power==6)&&saved==hp+power&&saved<=gh_r302_square_half(p+0x548)&&
  gh_r302_square_word(p+0x1644)==e->request.flags&&gh_r302_square_word(p+0x1648)==0x252&&!gh_r302_square_word(p+0x164c)&&
  gh_r302_square_word(p+0x564)==0x252&&!gh_r302_square_half(p+0x640)&&!p[0x1650]&&!p[0x1651]&&!p[0x17c3]&&
  !memcmp(p+0x17b8,(const uint8_t[]){2,3,0,1,0,2},6)&&!gh_r302_square_word(p+0x6ec)&&!gh_r302_square_word(p+0x6f0)&&
  (gh_r302_square_word(p+0x16d4)&0x1000u)&&!p[0x2f7];
}
/* EM10 and EM52 share the two 24C62C rows. Validate the specific
 * owner and its damage record before accepting either motion. */
static inline int gh_r400_square_binding(const gh_actor_motion_bindings *b)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || b->work != e->b.work || b->work->room != 0x400 || e->request.object_kind != 0x210 ||
      e->request.entry_number || e->request.dependency_kind != 0x248 ||
      !gh_enemy_stage4_is_cem00_entry(&e->request, 0x400) || m != &e->initialize.model.model ||
      m->native_identity != m || !m->ready || !m->parts_ready || !m->root.bytes ||
      m->root.bytes != e->object.view.bytes || m->root.size < 0x186c ||
      e->initialize.model.occurrence != 1 || !gh_enemy_entry_model_has_registered_resource(m) ||
      !b->resource || b->resource != e->resource.bytes || !e->resource.file_extent_known ||
      b->resource_bytes != e->resource.file_extent || b->resource_bytes < 0x1248 ||
      b->resource_bytes > e->resource.size || b->borrowed_resource_owner || b->borrowed_resource_entry ||
      b->borrowed_resource_pools || b->borrowed_resource_handle || b->borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned hp = gh_r302_square_half(p + 0x54a);
  return hp && hp < 0x8000 && gh_r302_square_word(p + 0x17b4) == 3 &&
         gh_r302_square_word(p + 0x17ac) == hp + 3u && hp + 3u <= gh_r302_square_half(p + 0x548) &&
         !gh_r302_square_word(p + 0x1644) && gh_r302_square_word(p + 0x1648) == 0x248 &&
         !gh_r302_square_word(p + 0x164c) && gh_r302_square_word(p + 0x564) == 0x248 &&
         !gh_r302_square_half(p + 0x640) && !p[0x1650] && !p[0x1651] && !p[0x17c3] && !p[0x2f7] &&
         !gh_r302_square_word(p + 0x6ec) && !gh_r302_square_word(p + 0x6f0) &&
         !memcmp(p + 0x17b8, (const uint8_t[]){1, 1, 0, 1, 0, 1}, 6);
}
static inline int gh_front_hit_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t sequence,
                                          uint32_t start, uint32_t blend, uint16_t flags)
{
  if ((!gh_r302_square_binding(b) && !gh_r400_square_binding(b)) || start || blend != 2 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned mode = gh_r302_square_half(p + 0x2f4), power = gh_r302_square_word(p + 0x17b4);
  if (p[0x2f6] > 1 || mode != (power == 6 ? 0x101u : 1u))
    return 0;
  const size_t row = power == 6 ? 0x1248u : 0x1238u;
  return (motion == gh_r302_square_word(b->resource + row) &&
          sequence == gh_r302_square_word(b->resource + row + 4)) ||
         (motion == gh_r302_square_word(b->resource + row + 8) &&
          sequence == gh_r302_square_word(b->resource + row + 12));
}
static inline int gh_actor_motion_bound_front_hit(const gh_actor_motion *m)
{
 if(!m||(!gh_r302_square_binding(&m->b)&&!gh_r400_square_binding(&m->b))||!m->bound||!m->complete||!m->sequence_valid||
  m->motion.bytes!=m->b.resource||m->motion.size!=m->b.resource_bytes||m->start_frame_bits||m->blend_frames!=2||m->flags||
  !gh_actor_motion_matches_enemy_call(m->b.model->enemy_entry,m,2,1,0))return 0;
 const size_t row=gh_r302_square_word(m->b.model->root.bytes+0x17b4)==6?0x1248u:0x1238u;
 return (m->motion.offset==gh_r302_square_word(m->b.resource+row)&&m->sequence_offset==gh_r302_square_word(m->b.resource+row+4))||
  (m->motion.offset==gh_r302_square_word(m->b.resource+row+8)&&m->sequence_offset==gh_r302_square_word(m->b.resource+row+12));
}
/* Original23547C uses MD0's near/far pairs; no damage debit is involved. */
static inline int gh_r302_grab_parameters(const gh_actor_motion_bindings *b, size_t motion, size_t sequence,
                                          uint32_t start, uint32_t blend, uint16_t flags)
{
  const gh_actor_model *m = b ? b->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !b->work || !gh_enemy252_is_r302_entry(&e->request, b->work->room) ||
      m != &e->initialize.model.model || m->native_identity != m || !m->ready || !m->parts_ready ||
      b->work != e->b.work || m->root.bytes != e->object.view.bytes || m->root.size < 0x186c ||
      e->initialize.model.occurrence || !gh_enemy_entry_model_has_registered_resource(m) ||
      b->resource != e->resource.bytes || !e->resource.file_extent_known ||
      b->resource_bytes != e->resource.file_extent || b->resource_bytes < 0x24fc ||
      b->resource_bytes > e->resource.size || b->borrowed_resource_owner || b->borrowed_resource_entry ||
      b->borrowed_resource_pools || b->borrowed_resource_handle || b->borrowed_resource_snapshot_known ||
      start || blend != 10 || flags)
    return 0;
  const uint8_t *p = m->root.bytes;
  const unsigned hp = gh_r302_square_half(p + 0x54a);
  if (!hp || hp >= 0x8000 || gh_r302_square_half(p + 0x2f4) != 0x4b00 || p[0x2f6] > 1 || p[0x2f7] > 1 ||
      gh_r302_square_word(p + 0x1644) != e->request.flags || gh_r302_square_word(p + 0x1648) != 0x252 ||
      gh_r302_square_word(p + 0x164c) || gh_r302_square_word(p + 0x564) != 0x252 ||
      gh_r302_square_half(p + 0x640) || p[0x1650] || p[0x1651] || p[0x17c3] ||
      gh_r302_square_word(p + 0x6ec) || gh_r302_square_word(p + 0x6f0))
    return 0;
  const size_t row = p[0x2f7] ? 0x1494 : 0x1460;
  return motion == gh_r302_square_word(b->resource + row) &&
         (sequence == gh_r302_square_word(b->resource + row + 4) ||
          sequence == gh_r302_square_word(b->resource + row + 8));
}
#endif

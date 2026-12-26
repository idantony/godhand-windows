#ifndef GH_GAME_ACTOR_MOTION_R202_ESCORT11_H
#define GH_GAME_ACTOR_MOTION_R202_ESCORT11_H
#include "game_actor_motion_r202_escort.h"
/*217560/276468 use either original side pair and the fixed1668 throw.
 *Mirror swaps the side pair; it does not select an alternate SEQ. */
static inline int gh_r700_em24_11_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                             uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r700_em24_0c_owner(b) || start || blend != 3 || b->resource_bytes < 0x1678)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r202_entry_word(p + 0x2f4) & 65535u) != 0x1100 || p[0x2f6] > 3 || p[0x2f7] ||
      flags != 2u * p[0x17c3])
    return 0;
  if (p[0x2f6] >= 2)
    return mot == gh_r202_entry_word(b->resource + 0x1668) &&
           seq == gh_r202_entry_word(b->resource + 0x166c);
  return (mot == gh_r202_entry_word(b->resource + 0x1660) &&
          seq == gh_r202_entry_word(b->resource + 0x1664)) ||
         (mot == gh_r202_entry_word(b->resource + 0x1670) &&
          seq == gh_r202_entry_word(b->resource + 0x1674));
}
static inline int gh_r202_escort11_clip(const gh_actor_model*m,const gh_title_player_view*a,unsigned phase)
{
  if (m && m->motion_owner && m->enemy_entry && a == &m->enemy_entry->object.view &&
      gh_r700_em24_0c_owner(&m->motion_owner->b)) {
    const gh_actor_motion *t = m->motion_owner;
    const uint8_t *r = t->b.resource;
    if ((phase != 1 && phase != 3) || t->blend_frames != 3 || t->start_frame_bits ||
        t->flags != 2u * a->bytes[0x17c3] ||
        !gh_actor_motion_matches_enemy_call(m->enemy_entry, t, 2, 1, 0) || t->b.resource_bytes < 0x1678)
      return 0;
    return phase == 3 ? (t->motion.offset == gh_r202_entry_word(r + 0x1668) &&
                         t->sequence_offset == gh_r202_entry_word(r + 0x166c))
                      : ((t->motion.offset == gh_r202_entry_word(r + 0x1660) &&
                          t->sequence_offset == gh_r202_entry_word(r + 0x1664)) ||
                         (t->motion.offset == gh_r202_entry_word(r + 0x1670) &&
                          t->sequence_offset == gh_r202_entry_word(r + 0x1674)));
  }
 if(!gh_r202_escort_model(m,a)||a->bytes[0x17c3]||gh_r202_entry_word(a->bytes+0x6ec)||gh_r202_entry_word(a->bytes+0x6f0))return 0;
 const gh_actor_motion*t=m->motion_owner;const gh_enemy_entry*e=m->enemy_entry;
 if(!gh_actor_motion_matches_enemy_call(e,t,0,1,0)||t->blend_frames!=3||t->b.resource_bytes<0x1678)return 0;
 const uint8_t*r=e->resource.bytes;
 return phase==3?(t->motion.offset==gh_r202_entry_word(r+0x1668)&&t->sequence_offset==gh_r202_entry_word(r+0x166c)):
  ((t->motion.offset==gh_r202_entry_word(r+0x1660)&&t->sequence_offset==gh_r202_entry_word(r+0x1664))||
   (t->motion.offset==gh_r202_entry_word(r+0x1670)&&t->sequence_offset==gh_r202_entry_word(r+0x1674)));
}
#endif

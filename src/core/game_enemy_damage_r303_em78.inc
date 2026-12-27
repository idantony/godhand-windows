#include "game_actor_motion_r303_em78_attack.h"
/* 20A178 sees the previous completed attack sample. An exhausted
 * receiver goes to 431620[6] before any live selector3 counter.
 * 20A6D8 also queues 1:2A for both EM78 and EM79. */
/*21A538's seven actual EM78 attack pairs share20BB80 at an exhausted
 *ordinary Give07. Only sampledSEQ0/800 reaches this standing death;
 *100 amplification and the other airborne/guard bits keep their own gates. */
static int r303_em78_ordinary_attack_sample(const gh_actor_motion *m, const uint8_t *p)
{
  const unsigned flags = half(p + 0x3ac);
  if (flags != 0 && flags != 0x800u)
    return 0;
  const unsigned rows[] = {0x93c, 0x8cc, 0xcc8, 0x908, 0x930, 0x8e4, 0x200c};
  const unsigned counts[] = {4, 5, 5, 4, 4, 7, 5};
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i)
    if (arena_motion_sample_pair(m, p, rows[i], rows[i] + 4, 10, 0, counts[i], flags) ||
        arena_motion_sample_pair(m, p, rows[i], rows[i] + 8, 10, 0, counts[i], flags))
      return 1;
  return 0;
}
static int r303_em78_attack_square(const gh_enemy_actor *enemy, const gh_title_player_view *player,
                                   int debit)
{
  if (!enemy || !player || !enemy->entry.b.work || enemy->entry.b.work->room != 0x303)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  const gh_hitarea_object *body = &enemy->hitareas.units[0];
  static const uint8_t selectors[] = {2, 3, 0, 1, 0, 1};
  if (!registered_player_take(enemy, body, player, 0x278) || !square_combo_packet(body) ||
      word(body->bytes + 0x4c) != 3 || !owned_reaction_invocation(enemy) || !gh_r303_em78_attack_pair(m) ||
      e->request.entry_number || e->request.appearance || !p || word(p + 0x560) != 0x3d9 ||
      memcmp(p + 0x17b8, selectors, 6) || !r303_em78_ordinary_attack_sample(m,p) ||
      half(p + 0x17ca) != (debit ? 10u : 0u))
    return 0;
  const unsigned before = word(p + 0x17ac), hp = half(p + 0x54a);
  if (debit == 2)
    return word(p + 0x2f4) == 2 && !hp && before && before <= 3 && before <= half(p + 0x548) &&
           word(p + 0x17b4) == 3;
  return word(p + 0x2f4) == 0x11500u && hp && hp <= 3 && hp <= half(p + 0x548) &&
         (!debit || before == hp) && word(p + 0x16d0) == 0x04200002u && word(p + 0x16d4) == 0x08001400u;
}

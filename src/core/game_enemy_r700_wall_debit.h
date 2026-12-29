#ifndef GH_GAME_ENEMY_R700_WALL_DEBIT_H
#define GH_GAME_ENEMY_R700_WALL_DEBIT_H
/* 28FB88 applies the current stage multiplier to a 10-point wall hit.
 * The move and later consumers must agree on the saved debit. */
static inline unsigned gh_enemy_wall_debit(unsigned stage)
{
  static const unsigned char amount[] = {10, 10, 13, 16, 20, 23, 26, 30, 33};
  return stage < sizeof(amount) ? amount[stage] : 0;
}
#endif

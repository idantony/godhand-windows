#ifndef GH_GAME_ACTOR_MOTION_R408_BRIDGE_COMBAT_H
#define GH_GAME_ACTOR_MOTION_R408_BRIDGE_COMBAT_H
#include "game_actor_motion_r408_bridge_home.h"
/*437150[240-202]=21A654; TXE240 lies above437350's23A maximum,
 *so21A860's optional followup leaves the six original short pairs intact.
 *It does not select200's21C or201/228's22C family. */
static inline int gh_r408_bridge_attack_parameters(const gh_actor_motion_bindings *b, size_t mot,
                                                   size_t seq, uint32_t start, unsigned blend,
                                                   uint16_t flags)
{
  if (!gh_r408_bridge_em0a_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r408_home_word(p + 0x2f4) & 0xff00ffffu) != 0x1500u || p[0x2f6] > 1 ||
      gh_r408_home_word(p + 0x16c4))
    return 0;
  static const uint16_t rows[] = {0x12c, 0x144, 0x150, 0x18c, 0x19c, 0x1ac};
  for (unsigned i = 0; i < 6; i++)
    if (mot == gh_r408_home_word(b->resource + rows[i]) &&
        (seq == gh_r408_home_word(b->resource + rows[i] + 4) ||
         seq == gh_r408_home_word(b->resource + rows[i] + 8)))
      return 1;
  return 0;
}
/*434670/434870/434A70 retain the same98/B0 own pairs after
 *2141EC/214184 returns the actualB8 chase to native idle. */
static inline int gh_r408_bridge_idle_parameters(const gh_actor_motion_bindings *b,
 size_t mot,size_t seq,uint32_t start,unsigned blend,uint16_t flags)
{
  if (!gh_r408_bridge_em0a_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r408_home_word(p + 0x2f4) & 0xff00ffffu) || (p[0x2f6] != 0 && p[0x2f6] != 2) ||
      gh_r408_home_word(p + 0x16c4))
    return 0;
  const unsigned row = p[0x2f6] >= 2 ? 0xb0 : 0x98;
  return mot == gh_r408_home_word(b->resource + row) && seq == gh_r408_home_word(b->resource + row + 4);
}
/*435D60[240-202]=21487C: ownCC/D4;435F60 reaches214C94.
 *The existing typed controller owns variant2's single draw, original
 *turn/sample/root calls and106/109 return/near-choice receipts. */
static inline int gh_r408_bridge_step_parameters(const gh_actor_motion_bindings *b,
 size_t mot,size_t seq,uint32_t start,unsigned blend,uint16_t flags)
{
  if (!gh_r408_bridge_em0a_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  if ((gh_r408_home_word(p + 0x2f4) & 0x00ffffffu) != 0x900u || p[0x2f7] > 2 ||
      gh_r408_home_word(p + 0x16c4))
    return 0;
  for (unsigned i = 0; i < 2; i++) {
    const unsigned row = i ? 0xd4 : 0xcc;
    if (mot == gh_r408_home_word(b->resource + row) && seq == gh_r408_home_word(b->resource + row + 4))
      return 1;
  }
  return 0;
}
/*43AC50/43AEE0[240-202] use the unchanged default MD0 tables:
 *23B9EC one MT modulo5;23C6A4 one MT modulo6, raw t1=0. */
static inline int gh_r408_bridge_wait_parameters(const gh_actor_motion_bindings *b, size_t mot, size_t seq,
                                                 uint32_t start, unsigned blend, uint16_t flags)
{
  if (!gh_r408_bridge_em0a_resource(b) || start || blend != 10 || flags)
    return 0;
  const uint8_t *p = b->model->root.bytes;
  const unsigned state = (p[0x2f4] | (unsigned)p[0x2f5] << 8);
  if ((state != 0x6b00 && state != 0x6c00) || p[0x2f6] > 1 || p[0x2f7] || gh_r408_home_word(p + 0x16c4) ||
      gh_r408_home_word(p + 0x6ec))
    return 0;
  for (unsigned row = 0x3c4; row <= 0x3ec; row += 8) {
    if (state == 0x6b00 && row == 0x3e4)
      continue;
    if (mot == gh_r408_home_word(b->resource + row) && seq == gh_r408_home_word(b->resource + row + 4))
      return 1;
  }
  return 0;
}

#endif

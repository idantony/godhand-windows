/* Original R301 REL1418..181C: two independent six-item shuffles.
 * Resolve all real named objects before drawing, so a suspended lookup cannot
 * consume the original MT draws twice. Missing original objects are optional. */
static int room_r301_treasure_1418(gh_game_services *s, uint32_t *pc)
{
  static const char *names[14] = {"box00",  "box01",  "box02",  "box03",  "box04",  "box05", "taru08",
                                  "taru09", "taru10", "taru11", "taru12", "taru13", "tre00", "tre01"};
  gh_om_object *objects[14] = {0};
  if (!s || !pc || !s->b.work || s->b.work->room != 0x301) {
    if (pc)
      *pc = 0x1418;
    return 1;
  }
  for (unsigned i = 0; i < 14; i++) {
    gh_r100_om_view view = {0};
    if (gh_r100_find_om_0014fd98(&s->pools, room_r100_om_view, s, names[i], &view, pc))
      return 1;
    if (view.identity) {
      objects[i] = room_registered_om(s, &view);
      if (!objects[i] || !objects[i]->view.bytes || objects[i]->view.size < 0x564) {
        *pc = 0x14fd98;
        return 1;
      }
    }
  }
  uint32_t rewards[2][6] = {{0x9c0, 0x9c1, 0xffff, 0xffff, 0xffff, 0xffff},
                            {0x9c0, 0x9c0, 0x9c1, 0x9c1, 0xffff, 0xffff}};
  for (unsigned group = 0; group < 2; group++) {
    for (unsigned i = 0; i < 6; i++) {
      uint32_t a, b;
      if (gh_game_mt_next_0030f348(&s->b.init->random, &a) ||
          gh_game_mt_next_0030f348(&s->b.init->random, &b)) {
        *pc = 0x31cfe0;
        return 1;
      }
      const unsigned j = ((a % 100u) + (b % 50u)) % 6u;
      const uint32_t value = rewards[group][i];
      rewards[group][i] = rewards[group][j];
      rewards[group][j] = value;
    }
    for (unsigned i = 0; i < 6; i++)
      if (objects[group * 6 + i])
        w32(objects[group * 6 + i]->view.bytes + 0x560, rewards[group][i]);
  }
  if (objects[12])
    w32(objects[12]->view.bytes + 0x560, 0x3d9);
  if (objects[13])
    w32(objects[13]->view.bytes + 0x560, 0x90a);
  *pc = 0;
  return 0;
}

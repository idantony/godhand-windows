/* Ship and interlude cut effects belong to event bank 6. EV5D also drives room
 * 01:02 via three sequence keys. That bank has its own selector and
 * survives the event, so always distinguish it from a cut record. */
static int r500_event_actor(const gh_title_player_view *actor, unsigned kind)
{
  return actor && actor->bytes && actor->size >= 0x300 && actor->original_vtable214 == 0x44b528u &&
         w(actor->bytes + 0x214) == 0x44b528u && (w(actor->bytes + 0x2fc) >> 16) == kind;
}
static unsigned r500_event_cut_row(gh_effect_view row, const gh_title_player_view *actor)
{
  if (!row.bytes || row.size != 0x2f0 || !actor || actor->original_vtable214 != 0x44b528u)
    return 0;
  const unsigned kind = w(row.bytes + 0x2a0) >> 16;
  if ((kind != 0x2a2 && kind != 0x634 && kind != 0x600 && kind != 0x60a && kind != 0x659 &&
       kind != 0x3c7 && (kind < 0x63a || kind > 0x63c)) || !r500_event_actor(actor, kind))
    return 0;
  static const struct {
    uint8_t event, index, part, type;
    uint64_t hash;
  } rows[] = {
      /* EV28 attaches particle and light records to EL3B/3C/3A.
       * The world-space burst in each of these ESTs is independent. */
      {0x28, 8, 0, 0, UINT64_C(0x9faf408db241a3d7)},
      {0x28, 8, 0, 18, UINT64_C(0xccb81f161f710405)},
      {0x28, 11, 0, 0, UINT64_C(0x24cb85ed1d0eb63e)},
      {0x28, 11, 0, 18, UINT64_C(0xa605d6919cc98d24)},
      {0x28, 15, 0, 0, UINT64_C(0xc373fdde29f5ac3e)},
      {0x28, 15, 0, 0, UINT64_C(0x8755d71c81e52ae6)},
      {0x28, 15, 0, 0, UINT64_C(0x9eb5eba63584c01c)},
      {0x28, 15, 0, 0, UINT64_C(0xb69149ca5a7c336e)},
      {0x28, 15, 0, 18, UINT64_C(0x2e568ac7c50f367a)},
      /* EV24 on the way to R600. */
      {0x24, 3, 3, 26, UINT64_C(0x8811661c66747b43)},
      {0x24, 4, 3, 26, UINT64_C(0x862d4ce7360bee47)},
      {0x24, 4, 10, 0, UINT64_C(0x2f6581ebda693617)},
      {0x24, 4, 9, 26, UINT64_C(0xcb9269c4a3f30eeb)},
      {0x24, 4, 0, 16, UINT64_C(0x3efb58ffdf2f54cd)},
      {0x24, 4, 255, 0, UINT64_C(0xff02f9b7aeb3e858)},
      {0x24, 5, 9, 26, UINT64_C(0x4f208ef174fd32a8)},
      {0x24, 5, 9, 26, UINT64_C(0xdcd4abe5a548cd77)},
      {0x24, 9, 24, 0, UINT64_C(0x3b7f8e99a6dcb576)},
      {0x24, 9, 19, 26, UINT64_C(0x7b2c463fdb592218)},
      {0x24, 9, 20, 26, UINT64_C(0xe5b341af39c0c2d6)},
      {0x24, 9, 23, 26, UINT64_C(0xa5134a9f97a60cea)},
      {0x24, 11, 3, 26, UINT64_C(0x657a9d8c46c9a1c1)},
      {0x24, 11, 9, 26, UINT64_C(0x6a9ee24bcb11a208)},
      {0x24, 11, 10, 0, UINT64_C(0xe56b80fdacbb75ce)},
      {0x24, 11, 10, 16, UINT64_C(0x7d8dc5cd64949ccd)},
      {0x24, 11, 255, 0, UINT64_C(0x01effd93fed8a6f6)},
      {0x24, 11, 0, 7, UINT64_C(0x94116399aa608870)},
      {0x24, 11, 0, 0, UINT64_C(0xa251faa91a8c0481)},
      {0x24, 13, 0, 7, UINT64_C(0x69c9a072c1e8cf84)},
      {0x24, 14, 3, 26, UINT64_C(0xcbeeb7f1f42cd7e2)},
      {0x24, 14, 10, 26, UINT64_C(0xb4911deea692881b)},
      {0x24, 14, 10, 26, UINT64_C(0xfbf40c2692ed1128)},
      {0x5d, 6, 4, 26, UINT64_C(0xc4baee6131e868a0)},
      {0x5d, 6, 4, 26, UINT64_C(0xafeb365bfce9cec1)},
      {0x5e, 1, 4, 26, UINT64_C(0xba46be04ff39336a)},
      {0x5e, 1, 4, 26, UINT64_C(0x643cadb6e1fea66a)},
      {0x5e, 1, 4, 26, UINT64_C(0x38c262ed8c88a3a6)},
      {0x5e, 1, 10, 26, UINT64_C(0x32aed02fce09e04f)},
      {0x5e, 1, 15, 26, UINT64_C(0x7cf4397c55be8e8b)},
      {0x5e, 1, 4, 26, UINT64_C(0x1df45f940ef7f492)},
      {0x5e, 1, 4, 26, UINT64_C(0xad8c860126a2847c)},
      {0x5e, 1, 10, 26, UINT64_C(0xc871aaac5bab33f8)},
      {0x5e, 1, 15, 26, UINT64_C(0xc6363d9047ed4a7b)},
      {0x5e, 1, 4, 26, UINT64_C(0x6fc7e5bfd7afea35)},
      {0x5e, 3, 10, 26, UINT64_C(0xae9f061f4936e6ed)},
      {0x5e, 3, 16, 26, UINT64_C(0x3a68ae270269d96e)},
      {0x5e, 3, 4, 26, UINT64_C(0x8ecba26906095408)},
      {0x5e, 3, 4, 26, UINT64_C(0xe13117ed719bb1ff)},
      {0x5e, 3, 1, 26, UINT64_C(0xf5a881604b6a8cf8)},
      {0x5e, 3, 4, 26, UINT64_C(0x3130ec360c177350)},
      {0x5e, 4, 10, 0, UINT64_C(0xb77ba0c01d461f1f)},
      {0x5e, 4, 10, 0, UINT64_C(0x67192059c95e8755)},
      {0x5e, 5, 2, 26, UINT64_C(0x9fe45ae1a93fb10f)},
      {0x5e, 5, 10, 0, UINT64_C(0xe976bc0cc00ae2bc)},
      {0x5e, 7, 4, 26, UINT64_C(0xc9640429a9da9e6b)},
      {0x5e, 7, 4, 26, UINT64_C(0x85dad171d1bb3557)},
      {0x5e, 7, 4, 26, UINT64_C(0x1953b013b6954ca9)},
      {0x5e, 7, 4, 26, UINT64_C(0x1f74fa5190b4bce9)},
      {0x5e, 7, 10, 26, UINT64_C(0xf5f6b7139161bb2b)},
      {0x5e, 7, 16, 26, UINT64_C(0xe12696b607085856)},
      {0x5e, 7, 0, 26, UINT64_C(0x2c750c3ebcd542b6)},
      {0x5e, 7, 10, 26, UINT64_C(0xea1849d39ab72f05)},
      {0x5e, 7, 16, 26, UINT64_C(0x39dbbf099fba6694)},
      {0x5e, 7, 0, 26, UINT64_C(0xecba8f4ed70ab3ee)},
      {0x5f, 1, 10, 26, UINT64_C(0x6643d58400f5d77e)},
      {0x5f, 1, 15, 26, UINT64_C(0xbfef3062bb1c6c68)},
      {0x5f, 1, 4, 26, UINT64_C(0x99ad9872ee6c8ad5)},
      {0x5f, 1, 4, 26, UINT64_C(0x25898950ca7ace34)},
      {0x5f, 1, 8, 26, UINT64_C(0x5c5334dbd889fcf6)},
      {0x5f, 1, 15, 26, UINT64_C(0x3d6a250bc532de01)},
      {0x5f, 1, 4, 26, UINT64_C(0x2a09fc4dbec67b52)},
      {0x5f, 1, 4, 0, UINT64_C(0x8ee86d163be39e98)},
      {0x5f, 1, 4, 0, UINT64_C(0x50ecdbcd7d7be2ae)},
      {0x5f, 1, 4, 0, UINT64_C(0x9f1d0d75ba3f5f77)},
      {0x5f, 2, 8, 26, UINT64_C(0x03476a2c41401509)},
      {0x5f, 2, 10, 26, UINT64_C(0xe38f33caeb067dda)},
      {0x5f, 2, 10, 26, UINT64_C(0x85c054facd534d69)},
      {0x5f, 2, 10, 26, UINT64_C(0xfddca818f54a77b9)},
      {0x5f, 2, 10, 26, UINT64_C(0xfec62b3fa0d29f23)},
  };
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * UINT64_C(1099511628211);
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (rows[i].part == row.bytes[0xbe] && rows[i].type == row.bytes[0x133] && rows[i].hash == hash)
      return ((unsigned)rows[i].event << 16) | rows[i].index;
  return 0;
}
static int r500_event_drink(const gh_game_effects *e, gh_effect_view row, const gh_title_player_view *actor,
                            const gh_title_player_view *selector)
{
  unsigned ordinal;
  return actor == selector && r500_event_actor(actor, 0x2a2) && r500_drinking_effect_row(e, row, &ordinal);
}
/* EV24 also uses REL5288 on the room table. Its first row controls
 * timing, row 1 follows part 3, the last three use the EL0A root. */
static unsigned ev24_el0a_room_row(gh_effect_view row, const gh_title_player_view *actor,
                                   const gh_title_player_view *selector)
{
  if (!r500_event_actor(actor, 0x60a) || actor != selector || !row.bytes || row.size != 0x2f0)
    return 0;
  static const uint64_t hash[] = {UINT64_C(0x425fb36a404fb8dd), UINT64_C(0x947f642c0475570a),
                                  UINT64_C(0x3f8a0932b968508e), UINT64_C(0x018af3fc0f126e43),
                                  UINT64_C(0x12c8b1d57ece7a34)};
  uint64_t h = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < row.size; ++i)
    h = (h ^ row.bytes[i]) * UINT64_C(1099511628211);
  for (unsigned i = 0; i < 5; ++i)
    if (hash[i] == h)
      return i + 1;
  return 0;
}
static int ev24_el0a_room_bound(const gh_game_effects *e, gh_effect_view row,
                                const gh_title_player_view *actor, const gh_title_player_view *selector)
{
  const unsigned n = ev24_el0a_room_row(row, actor, selector);
  gh_effect_view est;
  return n && !gh_effect_est_at_00306030(e, 1, 1, &est) && est.bytes && est.size >= 16 + 5 * 0x2f0 &&
         w(est.bytes + 4) == 5 && row.bytes == est.bytes + 16 + (n - 1) * 0x2f0;
}
static unsigned r500_event_birth(const gh_effect_create_call *c, const gh_effect_create_bindings *b,
                                 const uint8_t *r, const emitter_metadata *m)
{
  const gh_game_effects *e = c->owner;
  if (!b->work || (b->work->room != 0x500 && b->work->room != 4) || !m->actor || !e->event_registered_41c || !e->event_data.bytes)
    return 0;
  const gh_effect_view row = {r, 0x2f0};
  if (b->work->room == 4 && c->configuration_05288 && c->request.bank == 1 && c->request.index == 1 &&
      !c->request.mode && c->request.selector == -1 && e->event_data.size == 0x6c60 &&
      ev24_el0a_room_bound(e, row, m->actor, m->selector))
    return 0x24;
  if (b->work->room == 0x500 && c->configuration_05288 && c->request.bank == 1 && c->request.index == 2 &&
      !c->request.mode && c->request.selector == -1 && e->event_data.size == 0x4ea0 &&
      r500_event_drink(e, row, m->actor, m->selector))
    return 0x5d;
  if (!c->configuration_2fa158 || c->request.bank != 6 || m->selector || !c->request.index ||
      c->request.mode != 0x24ff + (int32_t)c->request.index)
    return 0;
  const unsigned pair = r500_event_cut_row(row, m->actor), event = pair >> 16;
  if (!pair || (event==0x24||event==0x28)!=(b->work->room==4) || (pair & 65535) != c->request.index ||
      e->event_data.size != (event == 0x28 ? 0xb8e0u : event == 0x24 ? 0x6c60u : event == 0x5d   ? 0x4ea0u
                             : event == 0x5e ? 0x7de0u
                                             : 0x42e0u) ||
      !event_owns_row(e, ((uint32_t)c->request.index << 16) | 6u, row))
    return 0;
  return event;
}

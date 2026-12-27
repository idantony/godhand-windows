/* Independent EV4A/4B authored attachments. The normal event resolver
 * supplies the registered factory/model and exact skeleton part. */
static int r403_event_attachment_row(gh_effect_view row, const gh_title_player_view *actor,
                                     const gh_title_player_view *selector, unsigned tag, unsigned event)
{
  if (!row.bytes || row.size != 0x2f0 || !actor || !actor->bytes || actor->size < 0x300 ||
      (selector && selector != actor) || actor->original_vtable214 != 0x44b528u ||
      w(actor->bytes + 0x214) != 0x44b528u)
    return 0;
  const uint8_t *r = row.bytes;
  const unsigned kind = w(actor->bytes + 0x2fc) >> 16;
  if (w(r + 0x2a0) != (kind << 16) || r[0xbe] >= 128 || r[0x136])
    return 0;
  static const struct {
    unsigned event, cut, kind, part, type;
    uint64_t hash;
  } rows[] = {
      {0x4a, 3, 0x366, 9, 0x1a, UINT64_C(0x96efaba9d88fa52d)},
      {0x4a, 3, 0x366, 4, 0x1a, UINT64_C(0x5f7bead97d51e8ea)},
      {0x4a, 3, 0x366, 4, 0x1a, UINT64_C(0x3af54a4465f8e53f)},
      {0x4a, 3, 0x366, 4, 0x1a, UINT64_C(0xfb8bbd9c2f9c4ac0)},
      {0x4b, 5, 0x20b, 1, 0x1a, UINT64_C(0x50707556e9b14b44)},
      {0x4b, 5, 0x21c, 1, 0x1a, UINT64_C(0x531ce6b433e7678b)},
      {0x4b, 6, 0x20b, 1, 0x1a, UINT64_C(0x557d0b03bb9aced3)},
      {0x4b, 6, 0x208, 1, 0x1a, UINT64_C(0x3142b10e04a17bec)},
      {0x4b, 6, 0x21c, 1, 0x1a, UINT64_C(0x3789ce3094c5fd65)},
      {0x4b, 7, 0x20b, 1, 0x1a, UINT64_C(0x557d0b03bb9aced3)},
      {0x4b, 7, 0x21c, 1, 0x1a, UINT64_C(0x70b680f6c12e8578)},
      {0x4b, 7, 0x65f, 0, 0x0, UINT64_C(0x312b9f88413dcf4a)},
      {0x4b, 8, 0x601, 4, 0x9, UINT64_C(0xf82c78e5f9c5c31b)},
      {0x4b, 8, 0x601, 4, 0x0, UINT64_C(0xf0829b8e1f3ef62d)},

  };
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ r[i]) * UINT64_C(0x100000001b3);
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if ((!event || event == rows[i].event) && (!tag || tag == ((rows[i].cut << 16) | 6u)) &&
        rows[i].kind == kind && rows[i].part == r[0xbe] && rows[i].type == r[0x133] && rows[i].hash == hash)
      return 1;
  return 0;
}

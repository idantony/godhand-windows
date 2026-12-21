/* Original R702 ordinary EMS entries. The three appearance24 arrivals
 * are separate controllers and are intentionally not admitted here. */
int gh_enemy_stage7_is_cem00_entry(const gh_enemy_request *r, uint16_t room)
{
  if (!r || room != 0x702 || r->appearance)
    return 0;
  static const struct {
    uint16_t kind, dependency;
    uint8_t stamp, exchange;
    uint32_t flags;
  } rows[] = {
      {0x21E, 0x201, 0x03, 1, 0x54000001u}, {0x21E, 0x225, 0x04, 0, 0x54000000u},
      {0x21E, 0x224, 0x05, 0, 0x54000000u}, {0x21E, 0x201, 0x06, 0, 0x54000000u},
      {0x21E, 0x225, 0x07, 0, 0x54000000u}, {0x21E, 0x224, 0x08, 0, 0x54000000u},
      {0x21E, 0x201, 0x09, 1, 0x54000000u}, {0x21E, 0x225, 0x0A, 1, 0x54000000u},
      {0x209, 0x209, 0x0B, 0, 0x40000000u},
  };
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (r->object_kind == rows[i].kind && r->entry_number == rows[i].stamp)
      return r->dependency_kind == rows[i].dependency && r->dependency_flags == rows[i].exchange &&
             r->flags == rows[i].flags;
  return 0;
}

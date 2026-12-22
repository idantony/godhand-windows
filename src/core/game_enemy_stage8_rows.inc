/* Original R802 EMS after SetEm consumes bit31; scenery remains separate. */
int gh_enemy_stage8_is_cem00_entry(const gh_enemy_request *r, uint16_t room)
{
  /* Original R805 REL2F0 calls SetEm for all three real EMS rows.
   * The loader consumes bit31, preserving44080000/44000000. */
  if (r && room == 0x805 && r->object_kind == 0x24f && (r->appearance == 34 || r->appearance == 0) && !r->dependency_flags)
    return (r->entry_number == 0 && r->dependency_kind == 0x24f && r->flags == 0x44080000u) ||
           ((r->entry_number == 1 || r->entry_number == 2) && r->dependency_kind == 0x20c &&
            r->flags == 0x44000000u);
  if (!r || room != 0x802 || r->object_kind != 0x23a)
    return 0;
  static const struct {
    uint8_t stamp;
    uint16_t dependency;
    uint8_t appearance;
    uint32_t flags, exchange;
  } rows[] = {
      {0x00, 0x242, 0, 0x44020000u, 0x00000001}, {0x01, 0x242, 0, 0x44020000u, 0x00000000},
      {0x02, 0x242, 0, 0x44020000u, 0x00000000}, {0x03, 0x23A, 0, 0x44020000u, 0x00000000},
      {0x04, 0x23A, 0, 0x44020000u, 0x00000000}, {0x05, 0x23A, 0, 0x44020000u, 0x00000000},
      {0x06, 0x23A, 0, 0x44020000u, 0x00000000}, {0x07, 0x23A, 0, 0x44020000u, 0x00000000},
      {0x08, 0x204, 0, 0x48020000u, 0x00000000}, {0x09, 0x204, 0, 0x44020000u, 0x00000001},
      {0x0A, 0x23A, 6, 0x54120000u, 0x00000000}, {0x0B, 0x23A, 6, 0x54120040u, 0x00000000},
      {0x0C, 0x23A, 6, 0x54120000u, 0x00000000}, {0x0D, 0x225, 6, 0x54120000u, 0x00000001},
      {0x0E, 0x225, 6, 0x54120000u, 0x00000000}, {0x0F, 0x225, 6, 0x54120000u, 0x00000001},
  };
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); ++i)
    if (r->entry_number == rows[i].stamp)
      return r->dependency_kind == rows[i].dependency && r->appearance == rows[i].appearance &&
             r->flags == rows[i].flags && r->dependency_flags == rows[i].exchange;
  return 0;
}

/* EM03.DAT original TBL1 A8:15, seven complete authored records.
 * The launch callback owns issuance; later updates keep the factory handle
 * and bank epoch independently of the shooter's current action. */
static int r202_selector1_row(const gh_game_effects *effects, gh_effect_view row, unsigned index)
{
  static const uint64_t hashes[] = {UINT64_C(0x4d298b3bba2484ba), UINT64_C(0xe2cb0842ffccae6f),
                                    UINT64_C(0x028aba9fc73d7d63), UINT64_C(0x33ea17586a015c58),
                                    UINT64_C(0x38f0346ae62b6707), UINT64_C(0x8e9af3c7c960f512),
                                    UINT64_C(0x2f11a5291d738a86)};
  gh_effect_view est = {0};
  if (!row.bytes || row.size != 0x2f0 || gh_effect_est_at_00306030(effects, 0xa8, 0x15, &est) ||
      !est.bytes || est.size < 16 + 7 * 0x2f0 || w(est.bytes) != 0x545345u || w(est.bytes + 4) != 7)
    return 0;
  unsigned i;
  for (i = 0; i < 7; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0)
      break;
  if (i == 7 || (index != UINT32_MAX && index != i))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned k = 0; k < 0x2f0; k++)
    hash = (hash ^ row.bytes[k]) * UINT64_C(1099511628211);
  return hash == hashes[i];
}

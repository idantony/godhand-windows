/* 109AA0 keeps PL00 as positional owner. 2CBA48 resolves logical bank1
 * through its separate native Take source before this PCM admission.
 * CORE112 is shared above; this is EM70/74's original20h/21h pair. */
static int r603_player_take_local(const struct voice *v, int16_t bank, int16_t program, const uint8_t *d,
                                  const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  if (!v->source_owner || !v->direct_request || v->part_index != -1 || !m || !m->work ||
      (m->work->room != 0x603 && m->work->room != 0x301) || m->native_identity != m || !m->bound || !m->ready || !m->parts_ready ||
      m->part_count != 32 || !m->root.bytes || m->root.size < GH_TITLE_PLAYER_BYTES ||
      m->root.original_vtable214 != 0x41d220 || w(m->root.bytes + 0x214) != 0x41d220 ||
      h(m->root.bytes + 0x2fe) != 0x100 || v->requested_bank < 1 || bank != v->requested_bank ||
      v->info.bank != bank || v->requested_program != 32 || v->variants != 1 ||
      (program != 32 && program != 33) || v->info.program != program ||
      w(d) != ((uint32_t)(uint16_t)program << 16 | (uint16_t)bank))
    return 0;
  static const uint64_t fingerprints[2][2] = {{UINT64_C(0xC772D2CBB913DC60), UINT64_C(0xAE60F180F2B04F56)},
                                              {UINT64_C(0x3ABB22520A0E862D), UINT64_C(0xA6D13475904A6EC4)}};
  static const uint32_t samples[2][2][4] = {
      {{0x2f830u, 0x3e80u, 0x5fcb80ffu, 0x0u}, {0x2fff0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {{0x1b070u, 0x3e80u, 0x5fcb80ffu, 0x0u}, {0x1b830u, 0x3e80u, 0x5fcb80ffu, 0x0u}}};
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ d[j]) * UINT64_C(0x100000001b3);
  for (unsigned family = 0; family < 2; family++)
    if (hash == fingerprints[family][program - 32])
      return !sample || !memcmp(sample, samples[family][program - 32], 16);
  return 0;
}

/* Original EM60 second EFF at own directory3030, canonical B8:6..15.
 * Capture native provenance once; later AI changes do not invent a row. */
static unsigned em60_attack_count(unsigned index)
{
  if(index==2)return 19;
  if(index>=0x11&&index<=0x13)return index==0x13?8:6;
  if(index==3)return 11;
  static const uint8_t counts[] = {8, 8, 4, 4, 21, 21, 14, 14, 3, 3};
  return index >= 6 && index <= 15 ? counts[index - 6] : 0;
}
static int em60_attack_row(const gh_game_effects *owner, unsigned index, gh_effect_view row)
{
  if(index==3)return em60_ranged_projectile_row(owner,3,row);
  unsigned count = em60_attack_count(index);
  if (!count || !row.bytes || row.size != 0x2f0)
    return 0;
  gh_effect_view est;
  if (lookup_est(owner, 0xb8, index, &est) || !est.bytes || est.size != 16 + count * 0x2f0 ||
      w(est.bytes + 4) != count)
    return 0;
  unsigned j = 0;
  for (; j < count; j++)
    if (row.bytes == est.bytes + 16 + j * 0x2f0)
      break;
  if (j == count)
    return 0;
  static const uint64_t hashes[10][21] = {
      {UINT64_C(0x4725d6dfc6e131ca), UINT64_C(0x77f871a433f7b57a), UINT64_C(0x228363ce3448fba),
       UINT64_C(0xa167e5031e087453), UINT64_C(0x58aba4de640166d1), UINT64_C(0xc6ae765190872827),
       UINT64_C(0xfa3d44c85a72b053), UINT64_C(0x3bff5a01c8910c0f)},
      {UINT64_C(0x12672fd864fd5e7e), UINT64_C(0x568dc53ebf559586), UINT64_C(0xffd36c2ed7c665d6),
       UINT64_C(0x8b472524ba252006), UINT64_C(0x78d1dea73d24fc4a), UINT64_C(0x4fe27fb5c70d94ef),
       UINT64_C(0x90bb29397004b1e3), UINT64_C(0x756a516413979287)},
      {UINT64_C(0xf37bc8ebdfe5c22f), UINT64_C(0x35114d55da08b33d), UINT64_C(0xc93e483cb682d91),
       UINT64_C(0xdd308bbabb930c22)},
      {UINT64_C(0x75c0892584cd6f7d), UINT64_C(0x35114d55da08b33d), UINT64_C(0x5d85076cc3885b28),
       UINT64_C(0x39f3a68d1417c79a)},
      {UINT64_C(0x634a494b8d120601), UINT64_C(0xd0ef4b5613957fca), UINT64_C(0x86db35669a80d2db),
       UINT64_C(0x76d4021359579ffa), UINT64_C(0x8f9fb4ff1c920051), UINT64_C(0xef33f948d04b59dc),
       UINT64_C(0x5199352323249676), UINT64_C(0x472ba8c05895cd3d), UINT64_C(0xfad798e2f8d25adf),
       UINT64_C(0x9c003c6e431442cc), UINT64_C(0xd3eb7be0852f1df6), UINT64_C(0x6b7d63b44b714f78),
       UINT64_C(0xaeda2b857fee8cd8), UINT64_C(0x4f2bdc6aa2056419), UINT64_C(0xaa0f0a7a360121e3),
       UINT64_C(0x78029447d173774),  UINT64_C(0x707ce6612f4e372d), UINT64_C(0xcd0fe9fe77faf6da),
       UINT64_C(0x1edd5536d80f7025), UINT64_C(0x550e0d1e1838b18c), UINT64_C(0x4876d5f8511ecf47)},
      {UINT64_C(0x634a494b8d120601), UINT64_C(0xd0ef4b5613957fca), UINT64_C(0x86db35669a80d2db),
       UINT64_C(0x76d4021359579ffa), UINT64_C(0x8f9fb4ff1c920051), UINT64_C(0xef33f948d04b59dc),
       UINT64_C(0x5199352323249676), UINT64_C(0x472ba8c05895cd3d), UINT64_C(0x6c4402cb0c9ffd2f),
       UINT64_C(0x16602ff9ce7d691c), UINT64_C(0xf72ac3e816fc7f46), UINT64_C(0x37e67f5a84971e68),
       UINT64_C(0x2aea99b1cc220c18), UINT64_C(0x3cb4f2406376adf1), UINT64_C(0xd6ac54634093a313),
       UINT64_C(0xf991685af1ff0ac4), UINT64_C(0x1517927d023f5eb9), UINT64_C(0x118a2a25552f6f4a),
       UINT64_C(0x495cbb49387fb761), UINT64_C(0x9e22cb9d947a136c), UINT64_C(0xe24bc767e620dabf)},
      {UINT64_C(0x8ff5775a9bf1d0fc), UINT64_C(0x7f18e8b1d63f7a4c), UINT64_C(0x5201b415015f3e19),
       UINT64_C(0x59d7d77327cf1dce), UINT64_C(0x4448bb8cb9531271), UINT64_C(0x3fe1eae24041936b),
       UINT64_C(0xcdfe3e71dbe031c2), UINT64_C(0x772eab3b262e1712), UINT64_C(0x1f905edd20b4a711),
       UINT64_C(0xa549978d11328000), UINT64_C(0x4eb627bafd706863), UINT64_C(0x1a99f6cbc5d6270),
       UINT64_C(0x761f214e01049d65), UINT64_C(0xcc5d783c113aa8db)},
      {UINT64_C(0xfcb20dca8a8a923b), UINT64_C(0x46a729eebb64d66e), UINT64_C(0xf547ea488a363ad5),
       UINT64_C(0x59d7d77327cf1dce), UINT64_C(0x7611333017085a11), UINT64_C(0xe1403dc18470ff0b),
       UINT64_C(0xe26c20fda1279a86), UINT64_C(0x6c06fe014a85f968), UINT64_C(0x9040ccdcb595acb1),
       UINT64_C(0x6c810b7e0f88bdc2), UINT64_C(0x84112cea81eba9a9), UINT64_C(0xdd0b1220f0483966),
       UINT64_C(0xcbb04310401f17d5), UINT64_C(0xe44ed2931dc8b1b5)},
      {UINT64_C(0x9b356223eea4a63c), UINT64_C(0x21362c79c12fb80a), UINT64_C(0xe55eb4c9e8cf0715)},
      {UINT64_C(0xcb845a15b0447256), UINT64_C(0xf65e62ea74d4f5a3), UINT64_C(0x8406d8e5a35f50a)}};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned k = 0; k < 0x2f0; k++)
    hash = (hash ^ row.bytes[k]) * UINT64_C(1099511628211);
  if (index == 2) {
    static const uint64_t heavy[19] = {
        UINT64_C(0x1e1bd61de44be11a), UINT64_C(0x5b1f10ce1db7f92a), UINT64_C(0x53f0c6b67145d968),
        UINT64_C(0x0da54441f9a5f6bf), UINT64_C(0x1872eed99ced72ba), UINT64_C(0x2a9905d710787727),
        UINT64_C(0x0e9adb9b9d6615d7), UINT64_C(0x5872e35af1e9e0ee), UINT64_C(0x23dd8f2fbd6cff62),
        UINT64_C(0x93f8fa188236ea97), UINT64_C(0x933c467758d99eaf), UINT64_C(0x43637ab84c4f735d),
        UINT64_C(0xf32e4e466461f924), UINT64_C(0x2a31c9c196f2dcd8), UINT64_C(0x9c2effcf2604fb16),
        UINT64_C(0x0228f46410fd8596), UINT64_C(0x2471cd3e507c2d0d), UINT64_C(0x28f8bd7a6f419588),
        UINT64_C(0x8884bb0ab7bc64e7)};
    return hash == heavy[j];
  }
  /* B8:11..13 are the launch, running loop and recovery of 224220. */
  if (index >= 0x11 && index <= 0x13) {
    static const uint64_t charge[3][8] = {
        {UINT64_C(0xe539ad4b1f2a475b), UINT64_C(0x3ef2b1eb7c044ac4), UINT64_C(0x7b20fd5617562a6e),
         UINT64_C(0x902e6d899074800), UINT64_C(0x6b6148c119de7fc9), UINT64_C(0xcb72c4346c66215f)},
        {UINT64_C(0xc026ad1d1ba0b19e), UINT64_C(0x703b584e9d3104f4), UINT64_C(0x78e3ed3013e73c6a),
         UINT64_C(0xe9b0a36abab2d26d), UINT64_C(0x9062923b97059c4b), UINT64_C(0x4eebadf64f9daa1f)},
        {UINT64_C(0x3c60a549ae867da8), UINT64_C(0xe154c5cc5ce585e7), UINT64_C(0xe0cc2358a1ea061c),
         UINT64_C(0x44f2ebe5f6a5c277), UINT64_C(0x907c0f00c4efefa5), UINT64_C(0x41843b28736a38bc),
         UINT64_C(0xf44760b07f1c919e), UINT64_C(0x11ab4f1e337b154a)}};
    return hash == charge[index - 0x11][j];
  }
  return hash == hashes[index - 6][j];
}
static unsigned boss_part_count(unsigned tag)
{
  if ((uint16_t)tag == 0xbc) {
    const unsigned member = tag >> 16;
    return member == 0x1b ? 8u : member == 8 || member == 9 ? 2u : member >= 10 && member <= 15 ? 3u :
           member >= 0x12 && member <= 0x15 ? 5u : member >= 0x21 && member <= 0x23 ? 6u : 0u;
  }
  if ((uint16_t)tag == 0xb8)
    return em60_attack_count(tag >> 16);
  if ((uint16_t)tag != 0xcd)
    return 0;
  const unsigned index = tag >> 16;
  switch (index) {
  case 1:
  case 3:
    return 8;
  case 5:
    return 13;
  case 7:
  case 8:
    return 9;
  case 0xf:
    return 15;
  case 0x1b:
  case 0x1c:
    return 5;
  case 9:
    return 12;
  case 0xd:
    return 27;
  case 0xb:
  case 0xc:
    return 6;
  case 0x10:
  case 0x11:
    return 10;
  default:
    break;
  }
  return index == 0x12 ? 17 : index == 0x15 ? 10 : index == 0x17 ? 13 : index == 0x18 ? 16 : 0;
}
static int boss_part_row(const gh_game_effects *e, unsigned tag, gh_effect_view row,
                         const gh_actor_model *model)
{
  if ((uint16_t)tag == 0xbc) {
    const gh_enemy_entry *owner = model ? model->enemy_entry : NULL;
    if (!owner || !model->work || model->work->room != 0x602 || owner->request.dependency_kind != 0x264 ||
        owner->resource.kind != 0x264 || !owner->resource.file_extent_known ||
        owner->resource.file_extent != 1579712u || owner->resource.file_extent > owner->resource.size ||
        !owner->resource.bytes || !row.bytes || row.size != 0x2f0)
      return 0;
    static const uint32_t groups[][4] = {
        {8, 0x11afd0, 2, 0x85815d89},    {9, 0x11b5c0, 2, 0x07050e59},    {10, 0x11bbb0, 3, 0x31448839},
        {11, 0x11c490, 3, 0x36de98cb},   {0x21, 0x132670, 6, 0x23681296}, {0xc, 0x11cd70, 3, 0x57467c6b},
        {0xd, 0x11d650, 3, 0x29e4a219},  {0xe, 0x11df30, 3, 0x57467c6b},  {0xf, 0x11e810, 3, 0xc1f59483},
        {0x12, 0x122bd0, 5, 0x7c4fe37b}, {0x13, 0x123a90, 5, 0x63c9fa63}, {0x14, 0x124950, 5, 0xef989022},
        {0x15, 0x125810, 5, 0xe1ad5f2e}, {0x22, 0x133820, 6, 0x154a784e}, {0x23, 0x1349d0, 6, 0xad4c9ee6},
        {0x1b, 0x12a7c0, 8, 0x8cc7ca38}};
    for (unsigned g = 0; g < sizeof(groups) / sizeof(*groups); g++)
      if ((tag >> 16) == groups[g][0]) {
        const uint8_t *r = owner->resource.bytes;
        gh_effect_view est;
        if (w(r + 0x3268) != 0x10eb80 || w(r + 0x10eb80 + 8) != 0x8a0 ||
            lookup_est(e, 0xbc, tag >> 16, &est) || est.bytes != r + groups[g][1] ||
            est.size != 16 + groups[g][2] * 0x2f0 || w(est.bytes) != 0x545345u ||
            w(est.bytes + 4) != groups[g][2])
          return 0;
        uint32_t hash = 2166136261u;
        for (size_t i = 0; i < est.size; i++)
          hash = (hash ^ est.bytes[i]) * 16777619u;
        if (hash != groups[g][3])
          return 0;
        for (unsigned i = 0; i < groups[g][2]; i++)
          if (row.bytes == est.bytes + 16 + i * 0x2f0)
            return row.bytes[0xbe] < model->part_count && !row.bytes[0x128] && !row.bytes[0x136];
        return 0;
      }
    return 0;
  }
  if ((uint16_t)tag == 0xb8)
    return em60_attack_row(e, tag >> 16, row);
  const unsigned count = boss_part_count(tag), index = tag >> 16;
  const gh_enemy_entry *owner = model ? model->enemy_entry : NULL;
  /* The EM75 and EM76 directories have identical CD tables but
   * live at different offsets in their own model resources. */
  const int em75 = owner && model->work && model->work->room == 0x401 &&
                   owner->request.object_kind == 0x275 && owner->request.dependency_kind == 0x275 &&
                   !owner->request.entry_number && gh_late_boss_placement(&owner->request, 0x401);
  const size_t extent = em75 ? 2764480u : 5777856u;
  const size_t directory = em75 ? 0x217840u : 0x4f7340u;
  if (!count || !owner || (!em75 && owner->request.dependency_kind != 0x276) ||
      !owner->resource.file_extent_known || owner->resource.file_extent != extent ||
      owner->resource.size < extent || !owner->resource.bytes || !row.bytes || row.size != 0x2f0 ||
      row.bytes[0xbe] >= model->part_count)
    return 0;
  /* The 2270 EFF directory owns the live EST table. Only the selected
  * row of that same mounted bank may supply the child. */
  const uint8_t *r = owner->resource.bytes;
  if (w(r + 0x2270) != directory || w(r + directory + 8) != 0x8a0)
    return 0;
  const size_t table_offset = directory + 0x8a0;
  const uint8_t *table = r + table_offset;
  gh_effect_view group;
  if (lookup_est(e, 0xcd, index, &group) || !group.bytes || group.size != 16 + count * 0x2f0 ||
      w(table + index * 4) > extent - table_offset - group.size ||
      group.bytes != table + w(table + index * 4) || w(group.bytes) != 0x545345u ||
      w(group.bytes + 4) != count)
    return 0;
  for (unsigned i = 0; i < count; i++)
    if (row.bytes == group.bytes + 16 + 0x2f0 * i)
      return 1;
  return 0;
}

static int em60_attack_emitter_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->initialized || !v->payload ||
      v->payload_size != 0x260 || v->creator != e || v->creator_identity != e->native->identity ||
      v->actor != v->selector || !v->model || !v->part || !v->record.bytes || v->record.size != 0x2f0)
    return 0;
  unsigned tag = w(v->payload + 0x18c);
  if (!boss_part_count(tag))
    return 0;
  uintptr_t at = (uintptr_t)v->payload, base = (uintptr_t)e->native->emitters;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const emitter_metadata *m = e->native->slots + (at - base) / 0x260u;
  return m->associated && m->initialized && !m->quiesced && m->serial == v->serial &&
         m->record == v->record.bytes && m->actor == v->actor && m->selector == v->selector &&
         m->model == v->model && m->provider_model == v->model &&
         late_part_owner_live(&m->r203_owner, &m->source, m->provider_model, v->actor, (uint16_t)tag==0xbc?3:(uint16_t)tag==0xcd?7:4) &&
         m->part_index == v->record.bytes[0xbe] && m->part_index < v->model->part_count &&
         v->part == v->model->parts + m->part_index && v->part->handle == m->part_handle &&
         boss_part_row(e, tag, v->record,m->provider_model);
}
static int em60_attack_esp_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      v->creator_identity != e->native->identity)
    return 0;
  uintptr_t at = (uintptr_t)v->payload, base = (uintptr_t)e->native->esp;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const esp_metadata *m = e->native->esps + (at - base) / 0x400u;
  unsigned tag = m->object_profile;
  return boss_part_count(tag) && m->associated && !m->quiesced &&
         m->serial == v->serial && m->actor == v->actor && m->selector == v->selector &&
         v->actor == v->selector && m->record.bytes == v->record.bytes && m->type == v->type &&
         v->record.bytes && v->type == v->record.bytes[0x133] &&
         late_part_owner_live(&m->r203_owner, &m->source, m->heat_model, v->actor, (uint16_t)tag==0xbc?3:(uint16_t)tag==0xcd?7:4) &&
         boss_part_row(e, tag, v->record,m->heat_model) && (!m->initialized || w(v->payload + 0x23a) == tag);
}

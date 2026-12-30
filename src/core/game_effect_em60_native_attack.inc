/* B8 is the second EFF of EM60. Follow its one-based TBL1 directory.
 * The bank mounted in the effect system must resolve exactly this group,
 * even when the actor has changed clips since emission. */
static int em60_attack_row(const gh_game_effects *owner, unsigned index, gh_effect_view row,
                           const gh_actor_model *model)
{
  const gh_enemy_entry *enemy = model ? model->enemy_entry : NULL;
  if (!owner || !enemy || enemy->resource.kind != 0x260 || !enemy->resource.file_extent_known ||
      !enemy->resource.bytes || enemy->resource.file_extent > enemy->resource.size ||
      enemy->resource.file_extent < 0x3034 || !index || !row.bytes || row.size != 0x2f0)
    return 0;
  if (index == 3)
    return em60_ranged_projectile_row(owner, index, row);
  const gh_effect_view bank = enemy->initialize.second_effect_bank;
  const size_t start = w(enemy->resource.bytes + 0x3030);
  if (start > enemy->resource.file_extent || bank.size > enemy->resource.file_extent - start ||
      bank.bytes != enemy->resource.bytes + start || bank.size < 16)
    return 0;
  const size_t base = w(bank.bytes + 8), end = w(bank.bytes + 12);
  if (end > bank.size || base > end || end - base < 4)
    return 0;
  const uint8_t *table = bank.bytes + base;
  const unsigned entries = w(table);
  if (entries > (end - base - 4) / 4 || index > entries)
    return 0;
  const size_t offset = w(table + (size_t)index * 4);
  gh_effect_view group;
  if (offset < 4 + 4 * (size_t)entries || offset > end - base || lookup_est(owner, 0xb8, index, &group) ||
      group.bytes != table + offset || group.size > end - base - offset || group.size < 16 ||
      w(group.bytes) != 0x545345u)
    return 0;
  const unsigned count = w(group.bytes + 4);
  if (!count || count > (group.size - 16) / 0x2f0 || group.size != 16 + (size_t)count * 0x2f0)
    return 0;
  unsigned i = 0;
  while (i < count && row.bytes != group.bytes + 16 + (size_t)i * 0x2f0)
    ++i;
  if (i == count || row.bytes[0xbe] >= model->part_count || row.bytes[0x128] || row.bytes[0x136])
    return 0;
  /* Types with native ESP setup, update and retirement on this path. */
  switch (row.bytes[0x133]) {
  case 0:
  case 4:
  case 7:
  case 0x12:
  case 0x14:
  case 0x15:
  case 0x18:
  case 0x1a:
    return 1;
  default:
    return 0;
  }
}
static unsigned boss_part_count(unsigned tag)
{
  if ((uint16_t)tag == 0xbc) {
    const unsigned member = tag >> 16;
    return member == 0x1b ? 8u : member == 8 || member == 9 ? 2u : member >= 10 && member <= 15 ? 3u :
           member >= 0x12 && member <= 0x15 ? 5u : member >= 0x21 && member <= 0x23 ? 6u : 0u;
  }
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
    return em60_attack_row(e, tag >> 16, row, model);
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
  if ((uint16_t)tag != 0xb8 && !boss_part_count(tag))
    return 0;
  uintptr_t at = (uintptr_t)v->payload, base = (uintptr_t)e->native->emitters;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const emitter_metadata *m = e->native->slots + (at - base) / 0x260u;
  return m->boss_sequence_tag == tag && m->associated && m->initialized && !m->quiesced && m->serial == v->serial &&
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
  return m->boss_sequence_tag == tag && ((uint16_t)tag == 0xb8 || boss_part_count(tag)) &&
         m->associated && !m->quiesced &&
         m->serial == v->serial && m->actor == v->actor && m->selector == v->selector &&
         v->actor == v->selector && m->record.bytes == v->record.bytes && m->type == v->type &&
         v->record.bytes && v->type == v->record.bytes[0x133] &&
         late_part_owner_live(&m->r203_owner, &m->source, m->heat_model, v->actor, (uint16_t)tag==0xbc?3:(uint16_t)tag==0xcd?7:4) &&
         boss_part_row(e, tag, v->record,m->heat_model) && (!m->initialized || w(v->payload + 0x23a) == tag);
}

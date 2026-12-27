/* EV24 ESP10 keeps its bank/index; group1 is exactly world row5. */
static int ev24_nested_est(unsigned index, gh_effect_view est)
{
  const unsigned count = index == 4 ? 6u : index == 11 ? 8u : 0u;
  if (!count || !est.bytes || est.size != 16 + count * 0x2f0 || w(est.bytes) != 0x545345u ||
      w(est.bytes + 4) != count)
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (size_t i = 0; i < est.size; i++)
    hash = (hash ^ est.bytes[i]) * UINT64_C(0x100000001b3);
  return hash == (index == 4 ? UINT64_C(0xd5dd79705f6728ff) : UINT64_C(0xd70bc2e4abd49342));
}
/* EV28 has free-space ESP10 instead of EL0A. For all three cuts the
 * parent immediately precedes the final five sprites and one trail. */
static int ev28_world_est(unsigned index, gh_effect_view est)
{
  const unsigned count = index == 8 || index == 11 ? 11 : index == 15 ? 14 : 0;
  if (!count || !est.bytes || est.size != 16 + count * 0x2f0 || w(est.bytes) != 0x545345u ||
      w(est.bytes + 4) != count)
    return 0;
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < est.size; i++)
    hash = (hash ^ est.bytes[i]) * 16777619u;
  return hash == (index == 8 ? 0x73654f5au : index == 11 ? 0x13a04088u : 0x6400e8c0u);
}
static int r004_nested_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  if (!c || !b || !b->work || b->work->room != 4 || c->configuration_esp10_parent != b->storage.effects ||
      !c->configuration_esp10_parent || !c->configuration_esp10 || !c->configuration_positioned ||
      c->configuration_model || c->request.bank != 6 ||
      (c->request.index != 4 && c->request.index != 11 && c->request.index != 8 &&
       c->request.index != 15) ||
      c->request.actor || c->request.mode != -1 || c->request.selector != -1 ||
      c->configuration_nested_group != 1 || c->configuration_nested_flags != 6)
    return 0;
  gh_effect_esp_view parent;
  return !gh_effect_create_esp_at(c->configuration_esp10_parent, c->configuration_esp10_parent_slot,
                                  &parent) &&
         parent.serial == c->configuration_esp10_parent_serial &&
         (gh_effect_event_ev24_esp10_bound(c->configuration_esp10_parent, &parent) ||
          gh_effect_event_ev28_esp10_bound(c->configuration_esp10_parent, &parent)) &&
         w(parent.payload + 0x23a) == ((c->request.index << 16) | 6u);
}
gh_effect_status gh_effect_create_r004_nested_002effec(gh_effect_create_call *c, gh_game_effects *e,
                                                       unsigned slot, uint32_t serial,
                                                       const float position[3], const float rotation[3],
                                                       const float color[4], float scale)
{
  gh_effect_esp_view parent;
  gh_effect_view est;
  if (!c || !e || !position || !rotation || !color || !isfinite(scale) ||
      gh_effect_create_esp_at(e, slot, &parent) || parent.serial != serial ||
      (!gh_effect_event_ev24_esp10_bound(e, &parent) && !gh_effect_event_ev28_esp10_bound(e, &parent)) || w(parent.payload + 0x2b0) != UINT32_MAX ||
      w(parent.payload + 0x2b4) != 1 || w(parent.payload + 0x2b8) || h(parent.payload + 0x2bc) ||
      parent.payload[0x2be] || parent.payload[0x2bf] || parent.payload[0x2c0])
    return GH_EFFECT_UNSUPPORTED;
  const unsigned index = w(parent.payload + 0x23a) >> 16;
  if (gh_effect_est_at_00306030(e, 6, index, &est) || !((ev24_nested_est(index, est) && parent.record.bytes == est.bytes + 16 + 4 * 0x2f0) ||
       (ev28_world_est(index,est) && parent.record.bytes==est.bytes+est.size-7*0x2f0)))
    return GH_EFFECT_UNSUPPORTED;
  for (unsigned i = 0; i < 3; i++)
    if (!isfinite(position[i]) || !isfinite(rotation[i]))
      return GH_EFFECT_ARGUMENT;
  for (unsigned i = 0; i < 4; i++)
    if (!isfinite(color[i]))
      return GH_EFFECT_ARGUMENT;
  uint32_t bits[3];
  memcpy(bits, position, 12);
  gh_effect_status status = positioned_begin(c, 6, index, bits, 0);
  if (status)
    return status;
  c->configuration_esp10 = 1;
  c->configuration_nested_group = 1;
  c->configuration_nested_flags = 6;
  c->configuration_esp10_parent = e;
  c->configuration_esp10_parent_slot = slot;
  c->configuration_esp10_parent_serial = serial;
  memcpy(&c->configuration_nested_scale, &scale, 4);
  memcpy(c->configuration_esp10_rotation, rotation, 12);
  memcpy(c->configuration_esp10_color, color, 16);
  return GH_EFFECT_OK;
}

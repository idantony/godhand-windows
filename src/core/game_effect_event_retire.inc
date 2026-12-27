/* Once the event bank has gone, never read the old EST or dereference
 * its emitter slot. Only the already paused, unlinked 2FBE50 children
 * can drop the last model borrow. The regular sweep owns their memory. */
static gh_effect_status detach_ev2b_prop(gh_game_effects *e, const gh_title_player_view *actor)
{
  if (e->event_registered_41c)
    return GH_EFFECT_UNSUPPORTED;
  struct gh_effect_native *n = e->native;
  for (unsigned i = 0; i < 256; i++) {
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    const emitter_metadata *m = n->slots + i;
    if ((w(n->emitters + 0x26000 + (i >> 5) * 4) & bit) && attaches_actor(m->actor, m->selector, actor))
      return GH_EFFECT_UNSUPPORTED;
  }
  unsigned pending[1024], count = 0;
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    const esp_metadata *m = n->esps + i;
    if (!(w(n->esp + 0x100000 + off) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const uint8_t *p = n->esp + i * 0x400;
    if (!m->associated || !m->initialized || m->quiesced || m->type || !m->ev2b_prop || m->actor != actor ||
        m->selector || !m->target120_known_null || !m->emitter_serial || m->emitter_slot >= 256 ||
        !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) || m->parent_emitter != -1 ||
        m->parent_serial || m->previous != -1 || m->next != -1 || w(p + 0x104) != 6 ||
        w(p + 0x23a) != 0x60006 || w(p + 0x10c) != 0x2505 || w(p + 4) || w(p + 8) || w(p + 0xc) ||
        w(p + 0x10) || w(p + 0x114) || w(p + 0x120))
      return GH_EFFECT_UNSUPPORTED;
    pending[count++] = i;
  }
  for (unsigned i = 0; i < count; i++)
    n->esps[pending[i]].actor = NULL;
  return GH_EFFECT_OK;
}

/* ISO EV6C: exact actor-bearing EST rows. Capture origin before bank6
 * unregisters; Quit leaves paused nodes for the ordinary effect sweep. */
static int ev6c_release_row(gh_effect_view row, const gh_title_player_view *actor)
{
  if (!row.bytes || row.size != 0x2f0 || !actor || !actor->bytes || actor->size < 0x300 ||
      actor->original_vtable214 != 0x44b528u || !gh_effect_event_part_is_bound(row, actor, NULL))
    return 0;
  const unsigned kind = w(actor->bytes + 0x2fc) >> 16;
  if (kind != 0x600 && (kind < 0x270 || kind > 0x274))
    return 0;
  uint32_t hash = 2166136261u;
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * 16777619u;
  static const uint32_t hashes[] = {
      0x59a4b490u, 0xb3ff87f0u, 0x4bd59709u, 0xeb9afdc6u, 0x576a7efcu, 0xf4872f9bu, 0x002be61eu,
      0x659b3547u, 0x20311a5cu, 0x5ce007f9u, 0xbd207b32u, 0x7a6fb834u, 0x8e3cf227u, 0xd2b64fa5u,
      0x55b9da66u, 0x61eab756u, 0x4618d175u, 0xe6a01daeu, 0x98d9391du, 0x61eab756u, 0x4618d175u,
      0x37d803beu, 0x3c982f69u, 0xa003faffu, 0x57113ff7u, 0x58138a18u};
  for (unsigned i = 0; i < sizeof(hashes) / sizeof(*hashes); i++)
    if (hash == hashes[i])
      return 1;
  return 0;
}
static int ev6c_release_est(const gh_game_effects *e, unsigned cut, gh_effect_view row,
                            const gh_title_player_view *actor)
{
  if (!e || !e->event_registered_41c || !ev6c_release_row(row, actor) ||
      !event_owns_row(e, (cut << 16) | 6u, row))
    return 0;
  static const uint32_t identities[][3] = {{1, 0x58bdc03eu, 4},  {2, 0xc2bfbcf7u, 5}, {6, 0xce3fc784u, 2},
                                           {7, 0x8c9879e4u, 2},  {8, 0x88f5e4bcu, 2}, {9, 0xf72879e8u, 2},
                                           {10, 0x00ba6865u, 4}, {12, 0xe04f4cfbu, 6}};
  gh_effect_view est;
  if (lookup_est(e, 6, cut, &est) || !est.bytes)
    return 0;
  for (unsigned j = 0; j < sizeof(identities) / sizeof(*identities); j++)
    if (cut == identities[j][0]) {
      if (est.size != 16 + identities[j][2] * 0x2f0 || w(est.bytes + 4) != identities[j][2])
        return 0;
      uint32_t hash = 2166136261u;
      for (size_t i = 0; i < est.size; i++)
        hash = (hash ^ est.bytes[i]) * 16777619u;
      return hash == identities[j][1];
    }
  return 0;
}

/* EV03's original Quit stops/unlinks its surviving nodes before delObj.
 * Authenticate each submitted row, even after its emitter slot is reused. */
static const struct ev03_release_record {
  uint16_t index, count, row, kind;
  uint8_t part, type;
  uint32_t hash;
} ev03_release_records[] = {
    {5, 5, 3, 0x641, 21, 0x1a, 0x2697f3c7u},   {5, 5, 4, 0x641, 24, 0x1a, 0x4bb14452u},
    {6, 3, 2, 0x605, 0, 0x1a, 0xa468b0b8u},    {8, 4, 3, 0x605, 21, 0x0, 0x7513d69au},
    {10, 6, 2, 0x641, 21, 0x1a, 0x5f6eeebeu},  {10, 6, 3, 0x641, 24, 0x1a, 0x09e0b3f7u},
    {10, 6, 4, 0x646, 21, 0x1a, 0x8de84e7du},  {10, 6, 5, 0x646, 24, 0x1a, 0x8688cdb4u},
    {12, 15, 0, 0x646, 21, 0x1a, 0x1977ea0au}, {12, 15, 1, 0x646, 24, 0x1a, 0x3f2e8bd7u},
    {12, 15, 4, 0x605, 16, 0x7, 0x01981b9du},  {12, 15, 5, 0x605, 9, 0x0, 0xb31391bbu},
    {12, 15, 6, 0x605, 9, 0x0, 0x5054e7acu},   {12, 15, 7, 0x605, 9, 0x0, 0x00334ba2u},
    {12, 15, 8, 0x605, 9, 0x0, 0xe3ab0102u},   {12, 15, 9, 0x605, 9, 0x0, 0x2ba8d85cu},
    {12, 15, 10, 0x605, 9, 0x0, 0x652c5ebcu},  {12, 15, 11, 0x605, 16, 0x0, 0xd3924555u},
    {12, 15, 12, 0x605, 16, 0x0, 0x5586dc5bu}, {12, 15, 13, 0x605, 16, 0x0, 0xf9a24fc5u},
    {12, 15, 14, 0x605, 16, 0x0, 0x65eaf595u}, {14, 6, 4, 0x646, 32, 0x1f, 0x2b8f99a5u},
    {14, 6, 5, 0x646, 32, 0x1f, 0x23adc5b4u},  {15, 8, 2, 0x605, 4, 0x7, 0x6a2d36ceu},
    {15, 8, 3, 0x605, 4, 0x18, 0xa41ac8d0u},   {15, 8, 4, 0x605, 4, 0x0, 0x9a4fe954u},
    {15, 8, 5, 0x605, 4, 0x0, 0x0a73c8d3u},    {15, 8, 6, 0x646, 10, 0x0, 0x4fe31840u},
    {15, 8, 7, 0x605, 0, 0x1a, 0x6eea2f5eu},   {16, 1, 0, 0x605, 0, 0x0, 0x8654ed25u},
    {17, 5, 0, 0x641, 21, 0x1a, 0xcfcb80cbu},  {17, 5, 1, 0x641, 24, 0x1a, 0x80056eeau},
    {17, 5, 4, 0x605, 0, 0x1a, 0xbd0bb309u},   {18, 3, 0, 0x641, 0, 0x7, 0x60e14f85u},
    {18, 3, 1, 0x641, 9, 0x9, 0x89e517d6u},    {18, 3, 2, 0x641, 9, 0x9, 0xa1716eb4u},
    {19, 3, 0, 0x605, 4, 0x7, 0x6ac606a4u},    {19, 3, 1, 0x605, 0, 0x1a, 0x0f318803u},
    {19, 3, 2, 0x605, 0, 0x1a, 0xbe34898cu},   {20, 4, 2, 0x605, 0, 0x1a, 0x61446a2cu},
    {20, 4, 3, 0x605, 0, 0x1a, 0xc3d71916u},   {21, 4, 2, 0x641, 21, 0x0, 0xb8dc78c5u},
    {21, 4, 3, 0x641, 21, 0x0, 0xb11d93e2u},   {22, 4, 2, 0x641, 21, 0x1a, 0xe9cfc6b6u},
    {22, 4, 3, 0x641, 24, 0x1a, 0x42419037u},  {23, 6, 2, 0x641, 21, 0x0, 0x0f49816fu},
    {23, 6, 3, 0x641, 21, 0x0, 0x7824329au},   {23, 6, 4, 0x641, 21, 0x0, 0x8d5695eeu},
    {23, 6, 5, 0x641, 24, 0x0, 0x3bb9136au}};
static int ev03_release_row(gh_effect_view row, const gh_title_player_view *actor)
{
  if (!row.bytes || row.size != 0x2f0 || !actor || !actor->bytes || actor->size < 0x300 ||
      actor->original_vtable214 != 0x44b528u)
    return 0;
  const unsigned kind = w(actor->bytes + 0x2fc) >> 16;
  if (w(row.bytes + 0x2a0) != ((uint32_t)kind << 16))
    return 0;
  uint32_t hash = 2166136261u;
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * 16777619u;
  for (unsigned i = 0; i < sizeof(ev03_release_records) / sizeof(*ev03_release_records); i++) {
    const struct ev03_release_record *r = ev03_release_records + i;
    if (r->kind == kind && r->part == row.bytes[0xbe] && r->type == row.bytes[0x133] && r->hash == hash)
      return 1;
  }
  return 0;
}
static int event_ev03_release_member(const gh_game_effects *e, uint32_t tag, gh_effect_view row)
{
  if (!e || !e->event_registered_41c || (tag & 65535u) != 6 || !row.bytes || row.size != 0x2f0 ||
      !event_owns_row(e, tag, row))
    return 0;
  /* The complete final EST disambiguates this bank from another cut with
  * a byte-identical EL row; it is still the mounted original resource. */
  gh_effect_view last, est;
  if (gh_effect_est_at_00306030(e, 6, 23, &last) || !last.bytes || last.size != 16 + 6 * 0x2f0 ||
      w(last.bytes + 4) != 6)
    return 0;
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < last.size; i++)
    hash = (hash ^ last.bytes[i]) * 16777619u;
  if (hash != 0x7fc7f631u)
    return 0;
  if (gh_effect_est_at_00306030(e, 6, tag >> 16, &est) || !est.bytes)
    return 0;
  hash = 2166136261u;
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * 16777619u;
  for (unsigned i = 0; i < sizeof(ev03_release_records) / sizeof(*ev03_release_records); i++) {
    const struct ev03_release_record *r = ev03_release_records + i;
    if (r->index == (tag >> 16) && est.size == 16 + (size_t)r->count * 0x2f0 &&
        w(est.bytes + 4) == r->count && row.bytes == est.bytes + 16 + (size_t)r->row * 0x2f0 &&
        w(row.bytes + 0x2a0) == ((uint32_t)r->kind << 16) && row.bytes[0xbe] == r->part &&
        row.bytes[0x133] == r->type && hash == r->hash)
      return 1;
  }
  return 0;
}
static int final_particle_row(unsigned event, gh_effect_view row, const gh_title_player_view *actor)
{
  if (!row.bytes || row.size != 0x2f0)
    return 0;
  switch (event) {
  case 3:
    return ev03_release_row(row, actor);
  case 0x2d:
    return w(row.bytes + 0x2a0) == 0x02a20000u && gh_effect_event_part_is_bound(row, actor, NULL);
  case 0x3b:
  case 0x3c:
    return deck_event_part(row, actor);
  case 0x6c:
    return ev6c_release_row(row, actor);
  case 0x22:
    return ev22_final_el10_row(row);
  case 0x4c:
    return gh_effect_event_part_is_bound(row, actor, NULL);
  case 0x25:
    return ev25_cut18_part(row, actor, NULL);
  case 0x26:
    return ev26_el15_release_row(row.bytes);
  case 0x8a:
    return ev8a_part(row, actor, NULL);
  case 0x32:
    return row.bytes[0x133] == 0 && ev32_part(row, actor, NULL);
  case 0x34:
  case 0x33:
    if (row.bytes[0x133] == 3)
      return final_event_nopart_row(row) && gh_effect_event_without_part_is_bound(row, actor, NULL);
    return final_event_part_row(row) && gh_effect_event_part_is_bound(row, actor, NULL);
  default:
    return 0;
  }
}

/* Quit releases bank 6 before Extra destruction (2FA0E8 -> 312778).
 * A stopped survivor retains its immutable original row and particle_event
 * birth receipt; do not ask the now-unregistered table to mint it again. */
static int ev03_stopped_release_row(uint32_t tag, gh_effect_view row, const gh_title_player_view *actor)
{
  if ((tag & 65535u) != 6 || !ev03_release_row(row, actor))
    return 0;
  uint32_t hash = 2166136261u;
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * 16777619u;
  for (unsigned i = 0; i < sizeof(ev03_release_records) / sizeof(*ev03_release_records); i++) {
    const struct ev03_release_record *r = ev03_release_records + i;
    if (r->index == (tag >> 16) && r->kind == (w(actor->bytes + 0x2fc) >> 16) &&
        r->part == row.bytes[0xbe] && r->type == row.bytes[0x133] && r->hash == hash)
      return 1;
  }
  return 0;
}
static gh_effect_status detach_event_particles(gh_game_effects *e, const gh_title_player_view *actor,
                                               unsigned event)
{
  const int deck = event == 0x3b || event == 0x3c;
  unsigned cut, extra_type = 0;
  switch (event) {
  case 3:
    cut = 0;
    extra_type = 0x1a;
    break;
  case 0x2d:
    cut = 2;
    extra_type = 0x1a;
    break;
  case 0x3b:
  case 0x3c:
  case 0x6c:
    cut = 0;
    extra_type = 0x1a;
    break;
  case 0x22:
    cut = 10;
    break;
  case 0x4c:
    cut = 10;
    extra_type = 0x1a;
    break;
  case 0x25:
    cut = 18;
    extra_type = 0x1a;
    break;
  case 0x26:
    cut = 9;
    break;
  case 0x8a:
    cut = 4;
    extra_type = 0x1f;
    break;
  case 0x32:
    cut = 17;
    break;
  case 0x33:
    cut = 18;
    extra_type = 0x1f;
    break;
  case 0x34:
    cut = 1;
    extra_type = 0x1f;
    break;
  default:
    return GH_EFFECT_ARGUMENT;
  }
  const unsigned tag = (cut << 16) | 6u, mode = 0x24ffu + cut;
  struct gh_effect_native *n = e->native;
  unsigned emit[256], esp[1024], ne = 0, np = 0;
  /* Validate every surviving borrow before clearing the first one. */
  for (unsigned i = 0; i < 256; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    const emitter_metadata *m = n->slots + i;
    const uint8_t *p = n->emitters + i * 0x260;
    if (!(w(n->emitters + 0x26000 + off) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const unsigned tag6c = w(p + 0x18c), mode6c = w(p + 0x110);
    if ((event == 3 || event == 0x6c || deck) &&
        ((tag6c & 0xffffu) != 6 || mode6c != 0x24ffu + (tag6c >> 16)))
      return GH_EFFECT_UNSUPPORTED;
    if (event == 3 && !ev03_stopped_release_row(tag6c, (gh_effect_view){m->record, 0x2f0}, actor))
      return GH_EFFECT_UNSUPPORTED;
    if (!m->associated || !m->initialized || m->quiesced || m->particle_event != event ||
        m->first_esp_child != -1 || m->actor != actor || m->selector || !m->model ||
        m->model->root.bytes != actor->bytes || !m->record ||
        m->part_index != (event == 0x26 ? 0u : m->record[0xbe]) || !m->part_handle ||
        !final_particle_row(event, (gh_effect_view){m->record, 0x2f0}, actor) ||
        !(w(p + 0x114) & 0x40000000u) || w(p + 0xf0) != 0x44fd58u || w(p + 0x118) != 6 ||
        (event != 3 && event != 0x6c && !deck && (w(p + 0x18c) != tag || w(p + 0x110) != mode)) ||
        w(p + 4) || w(p + 8) || w(p + 0x10))
      return GH_EFFECT_UNSUPPORTED;
    emit[ne++] = i;
  }
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    const esp_metadata *m = n->esps + i;
    const uint8_t *p = n->esp + i * 0x400;
    if (!(w(n->esp + 0x100000 + off) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const unsigned tag6c = w(p + 0x23a), mode6c = w(p + 0x10c);
    if ((event == 3 || event == 0x6c || deck) &&
        ((tag6c & 0xffffu) != 6 || mode6c != 0x24ffu + (tag6c >> 16)))
      return GH_EFFECT_UNSUPPORTED;
    if (event == 3 && !ev03_stopped_release_row(tag6c, m->record, actor))
      return GH_EFFECT_UNSUPPORTED;
    if (!m->associated || !m->initialized || m->quiesced ||
        (m->type && m->type != extra_type && !(event == 0x4c && m->type == 7) &&
         !((event == 0x33 || event == 0x34) && (m->type == 3 || m->type == 7)) &&
         !(event == 3 && (m->type == 7 || m->type == 9 || m->type == 0x18 || m->type == 0x1f)) &&
         !(event == 0x3b && m->type == 7) && !(event == 0x6c && (m->type == 0x1f || m->type == 0x10))) ||
        m->particle_event != event || m->actor != actor || m->selector || !m->target120_known_null ||
        !m->emitter_serial || m->emitter_slot >= 256 || !final_particle_row(event, m->record, actor) ||
        !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) || m->parent_emitter != -1 ||
        m->parent_serial || m->previous != -1 || m->next != -1 || w(p + 0xf0) != esp_vtable(m->type) ||
        w(p + 0x104) != 6 ||
        (event != 3 && event != 0x6c && !deck && (w(p + 0x23a) != tag || w(p + 0x10c) != mode)) ||
        w(p + 4) || w(p + 8) || w(p + 0xc) || w(p + 0x10) || w(p + 0x114) || w(p + 0x120))
      return GH_EFFECT_UNSUPPORTED;
    esp[np++] = i;
  }
  for (unsigned i = 0; i < ne; i++) {
    emitter_metadata *m = n->slots + emit[i];
    m->actor = NULL;
    m->selector = NULL;
    m->model = NULL;
    m->part_index = 0;
    m->part_handle = 0;
  }
  for (unsigned i = 0; i < np; i++) {
    esp_metadata *m = n->esps + esp[i];
    m->actor = NULL;
    m->selector = NULL;
  }
  return GH_EFFECT_OK;
}

static gh_effect_status detach_ev22_el10(gh_game_effects *e, const gh_title_player_view *actor)
{
  return detach_event_particles(e, actor, 0x22);
}
static gh_effect_status detach_ev26_el15(gh_game_effects *e, const gh_title_player_view *actor)
{
  return detach_event_particles(e, actor, 0x26);
}

/* EventEffect::Quit has stopped the emitters and unlinked their ESP00
 * children. Detach the event model before 312778 deletes it. The room
 * retains both the EST rows and the stopped nodes for the ordinary sweep.
 * Validate the whole set before changing the first reference. */
/* EV6B leaves R605 room EST 1:1's EM11 part-3 emitter stopped.
 * 302918 only sets bit 30; the ordinary sweep still owns this node.
 * Preserve the guest node and remove its native model borrow before delObj. */
static gh_effect_status detach_ev6b_room_em11(gh_game_effects *e, const gh_title_player_view *actor)
{
  gh_effect_view est;
  if (gh_effect_est_at_00306030(e, 1, 1, &est) || !est.bytes || est.size != 16 + 8 * 0x2f0 ||
      w(est.bytes + 4) != 8)
    return GH_EFFECT_UNSUPPORTED;
  uint32_t hash = 2166136261u;
  for (size_t i = 0; i < est.size; i++)
    hash = (hash ^ est.bytes[i]) * 16777619u;
  if (hash != 0x315da504u ||
      !gh_effect_event_part_is_bound((gh_effect_view){est.bytes + 16, 0x2f0}, actor, actor))
    return GH_EFFECT_UNSUPPORTED;
  struct gh_effect_native *n = e->native;
  unsigned pending[256], count = 0;
  for (unsigned i = 0; i < 256; i++) {
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    emitter_metadata *m = n->slots + i;
    if (!(w(n->emitters + 0x26000 + (i >> 5) * 4) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const uint8_t *p = n->emitters + i * 0x260;
    unsigned row = 0;
    while (row < 8 && m->record != est.bytes + 16 + (size_t)row * 0x2f0)
      row++;
    const gh_actor_part *part = NULL;
    if (row == 8 || !m->model || !m->model->parts_ready ||
        gh_actor_model_part_at(m->model, est.bytes[16 + (size_t)row * 0x2f0 + 0xbe], &part) || !part ||
        m->part_handle != part->handle)
      return GH_EFFECT_UNSUPPORTED;
    if (!m->associated || !m->initialized || m->quiesced || m->particle_event || m->actor != actor ||
        m->selector != actor || !m->model || m->model->root.bytes != actor->bytes ||
        m->part_index != est.bytes[16 + (size_t)row * 0x2f0 + 0xbe] || !m->part_handle ||
        m->first_esp_child != -1 || w(p + 0xf0) != 0x44fd58u || w(p + 0x18c) != 0x10001u || w(p + 0x110) ||
        w(p + 0x114) != 0x41800000u || w(p + 0x118) != 2 || w(p + 4) || w(p + 8) || w(p + 0x10))
      return GH_EFFECT_UNSUPPORTED;
    pending[count++] = i;
  }
  unsigned particles[1024], particle_count = 0;
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    const esp_metadata *m = n->esps + i;
    if (!(w(n->esp + 0x100000 + off) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const uint8_t *p = n->esp + i * 0x400;
    unsigned row = 0;
    while (row < 8 && m->record.bytes != est.bytes + 16 + (size_t)row * 0x2f0)
      row++;
    if (row == 8 || m->record.size != 0x2f0 || !m->associated || !m->initialized || m->quiesced ||
        m->particle_event || m->type || m->actor != actor || m->selector != actor ||
        !m->target120_known_null || !m->emitter_serial || m->emitter_slot >= 256 ||
        !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) || m->parent_emitter != -1 ||
        m->parent_serial || m->previous != -1 || m->next != -1 || w(p + 0xf0) != 0x44fad0u ||
        w(p + 0x23a) != 0x10001u || w(p + 0x10c) || w(p + 0x104) != 2 || w(p + 4) || w(p + 8) ||
        w(p + 0xc) || w(p + 0x10) || w(p + 0x114) || w(p + 0x120))
      return GH_EFFECT_UNSUPPORTED;
    unsigned source = 0;
    while (source < count && pending[source] != m->emitter_slot)
      source++;
    if (source == count || n->slots[m->emitter_slot].serial != m->emitter_serial ||
        n->slots[m->emitter_slot].record != m->record.bytes)
      return GH_EFFECT_UNSUPPORTED;
    particles[particle_count++] = i;
  }
  /* Quit has unlinked and paused the sprites. Keep their original node,
  * record, RNG and source provenance for ordinary reclamation. */
  for (unsigned i = 0; i < count; i++) {
    emitter_metadata *m = n->slots + pending[i];
    m->actor = NULL;
    m->selector = NULL;
    m->model = NULL;
    m->part_index = 0;
    m->part_handle = 0;
  }
  for (unsigned i = 0; i < particle_count; i++) {
    esp_metadata *m = n->esps + particles[i];
    m->actor = NULL;
    m->selector = NULL;
  }
  return GH_EFFECT_OK;
}

/* EV40 Quit has already stopped the original emitters and paused/unlinked
 * their children. EL00's final ground particles and EL70's ROOM1 sprites/
 * model children keep their own node and resource lifetimes; delObj retires
 * only the EventActor. Validate the complete native borrow set first. */
static gh_effect_status detach_ev40_stopped(gh_game_effects *e, const gh_title_player_view *actor)
{
  struct gh_effect_native *n = e->native;
  const unsigned kind = h(actor->bytes + 0x2fe);
  if ((kind != 0x600 && kind != 0x670) || w(actor->bytes + 0x214) != 0x44b528u)
    return GH_EFFECT_ARGUMENT;
  gh_effect_view est = {0};
  if (kind == 0x670) {
    if (lookup_est(e, 1, 1, &est) || !est.bytes || est.size != 16 + 17 * 0x2f0 || w(est.bytes + 4) != 17)
      return GH_EFFECT_UNSUPPORTED;
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < est.size; i++)
      hash = (hash ^ est.bytes[i]) * 16777619u;
    if (hash != 0x1d1bf48eu)
      return GH_EFFECT_UNSUPPORTED;
  }
  unsigned emitters[256], particles[1024], ne = 0, np = 0;
  for (unsigned i = 0; i < 256; i++) {
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    emitter_metadata *m = n->slots + i;
    if (!(w(n->emitters + 0x26000 + (i >> 5) * 4) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const uint8_t *p = n->emitters + i * 0x260;
    if (kind != 0x670)
      return GH_EFFECT_UNSUPPORTED;
    unsigned row = 0;
    while (row < 17 && m->record != est.bytes + 16 + row * 0x2f0)
      row++;
    const gh_actor_part *part = NULL;
    if (kind != 0x670 || row == 17 || !m->associated || !m->initialized || m->quiesced ||
        m->particle_event || m->actor != actor || m->selector != actor || !m->model ||
        m->model->root.bytes != actor->bytes || m->model->native_identity != m->model || !m->model->ready ||
        !m->model->parts_ready ||
        !ev40_ev5c_original_part((gh_effect_view){m->record, 0x2f0}, actor, actor) ||
        m->part_index != m->record[0xbe] || gh_actor_model_part_at(m->model, m->part_index, &part) ||
        !part || part->handle != m->part_handle || (m->provider_model && m->provider_model != m->model) ||
        m->first_esp_child != -1 || w(p + 0xf0) != (m->record[0x128] == 2 ? 0x44fc98u : 0x44fd58u) ||
        w(p + 0x18c) != 0x10001u || w(p + 0x110) || w(p + 0x118) != 2 || w(p + 0x114) != 0x41800000u ||
        w(p + 4) || w(p + 8) || w(p + 0x10))
      return GH_EFFECT_UNSUPPORTED;
    emitters[ne++] = i;
  }
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    esp_metadata *m = n->esps + i;
    if (!(w(n->esp + 0x100000 + off) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const uint8_t *p = n->esp + i * 0x400;
    if (!m->associated || !m->initialized || m->quiesced || m->particle_event || m->actor != actor ||
        !m->target120_known_null || !m->emitter_serial || m->emitter_slot >= 256 || !m->record.bytes ||
        m->record.size != 0x2f0 || !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) ||
        m->parent_emitter != -1 || m->parent_serial || m->previous != -1 || m->next != -1 ||
        w(p + 0xf0) != esp_vtable(m->type) || w(p + 4) || w(p + 8) || w(p + 0xc) || w(p + 0x10) ||
        w(p + 0x114) || w(p + 0x120))
      return GH_EFFECT_UNSUPPORTED;
    if (kind == 0x600) {
      if (m->type != 0x1a || m->selector || !ev40_el00_class2_record(m->record.bytes) ||
          !ev40_ev5c_original_part(m->record, actor, NULL) || w(p + 0x23a) != 0x70006u ||
          w(p + 0x10c) != 0x2506u || w(p + 0x104) != 6)
        return GH_EFFECT_UNSUPPORTED;
    } else {
      unsigned row = 0;
      while (row < 17 && m->record.bytes != est.bytes + 16 + row * 0x2f0)
        row++;
      if (row == 17 || (m->type && m->type != 0x14) || m->selector != actor ||
          !ev40_ev5c_original_part(m->record, actor, actor) || w(p + 0x23a) != 0x10001u || w(p + 0x10c) ||
          w(p + 0x104) != 2)
        return GH_EFFECT_UNSUPPORTED;
      unsigned source = 0;
      while (source < ne && emitters[source] != m->emitter_slot)
        source++;
      if (source == ne || n->slots[m->emitter_slot].serial != m->emitter_serial ||
          n->slots[m->emitter_slot].record != m->record.bytes)
        return GH_EFFECT_UNSUPPORTED;
      if (m->type == 0x14) {
        gh_effect_esp_view v;
        if (gh_effect_create_esp_at(e, i, &v) || !gh_effect_ev40_ev5c_issued_child_is_bound(e, &v))
          return GH_EFFECT_UNSUPPORTED;
      }
    }
    particles[np++] = i;
  }
  /* No guest flag, list, packet, allocation, RNG or resource count changes.
  * The normal sweeps and ESP14's real child destructors still own retirement. */
  for (unsigned i = 0; i < ne; i++) {
    emitter_metadata *m = n->slots + emitters[i];
    if (m->record[0x128] == 2)
      m->retired_event40_radial = 1;
    m->actor = NULL;
    m->selector = NULL;
    m->model = NULL;
    m->part_index = 0;
    m->part_handle = 0;
  }
  for (unsigned i = 0; i < np; i++) {
    esp_metadata *m = n->esps + particles[i];
    m->actor = NULL;
    m->selector = NULL;
  }
  return GH_EFFECT_OK;
}

/* EV37 Quit: retain original nodes and their immutable row/serial receipts;
 * release only paused, unlinked native model borrows before delObj. */
static int ev37_stopped_row(uint32_t tag, gh_effect_view row, const gh_title_player_view *actor)
{
  if ((tag & 65535u) != 6 || !row.bytes || row.size != 0x2f0 || !actor || !actor->bytes ||
      actor->size < 0x300 || actor->original_vtable214 != 0x44b528u ||
      !gh_effect_event_part_is_bound(row, actor, NULL))
    return 0;
  const unsigned kind = w(actor->bytes + 0x2fc) >> 16;
  if ((kind != 0x275 && kind != 0x65e) || w(row.bytes + 0x2a0) != (kind << 16))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++)
    hash = (hash ^ row.bytes[i]) * UINT64_C(1099511628211);
  static const struct {
    unsigned cut, kind, part, type;
    uint64_t hash;
  } rows[] = {
      {1, 0x275, 0, 0, UINT64_C(0x949D99AA03C9D9DD)},  {1, 0x275, 0, 0, UINT64_C(0x4ABC3A5DD0099398)},
      {1, 0x275, 0, 0, UINT64_C(0x8E95F2B2C4712C82)},  {1, 0x275, 0, 0, UINT64_C(0x54EC788E147A7D01)},
      {1, 0x275, 0, 0, UINT64_C(0xAB97353F588A52C1)},  {1, 0x275, 0, 0, UINT64_C(0x9B2EABA8872BC02E)},
      {1, 0x275, 0, 7, UINT64_C(0x2E51652E740C918A)},  {2, 0x275, 0, 0, UINT64_C(0xC50F688174000FEF)},
      {2, 0x275, 9, 0, UINT64_C(0x6D421EA7B5C4B370)},  {2, 0x275, 15, 0, UINT64_C(0x4651A9DC2E49E683)},
      {2, 0x275, 0, 0, UINT64_C(0x78A879B936BA0B67)},  {2, 0x275, 0, 0, UINT64_C(0x104529EAA412AFD7)},
      {2, 0x275, 0, 0, UINT64_C(0xB7A1B9B817F47C53)},  {2, 0x275, 0, 0, UINT64_C(0x4B0480104A214424)},
      {2, 0x275, 0, 7, UINT64_C(0x1EE6871278270345)},  {2, 0x275, 1, 0, UINT64_C(0xA1CB2E50141497A6)},
      {3, 0x275, 1, 0, UINT64_C(0x88733387F64BABEF)},  {3, 0x275, 4, 9, UINT64_C(0xEDD34866768FA9F9)},
      {3, 0x275, 4, 9, UINT64_C(0x6833BD8140F987FC)},  {4, 0x275, 1, 0, UINT64_C(0x33FDA18B723BD335)},
      {4, 0x275, 10, 0, UINT64_C(0x5A3FEA3CD81D9524)}, {4, 0x275, 19, 0, UINT64_C(0xFAD5D34DD4CE6749)},
      {5, 0x275, 1, 0, UINT64_C(0x6CA80FE3AFB2B5C6)},  {5, 0x275, 19, 0, UINT64_C(0xFAD5D34DD4CE6749)},
      {5, 0x65E, 0, 0, UINT64_C(0xD28803D04275A65A)},  {5, 0x65E, 0, 0, UINT64_C(0x8C4C89DCDABB573E)},
      {5, 0x65E, 0, 0, UINT64_C(0xC05046F6AE4F2DB6)},  {5, 0x65E, 0, 0, UINT64_C(0xB06501BD2F24C4A7)},
      {5, 0x65E, 0, 0, UINT64_C(0xD6792877218B6767)},  {5, 0x65E, 0, 0, UINT64_C(0x10B302EAD05B9904)},
      {5, 0x65E, 0, 9, UINT64_C(0x31732414710EBF7F)},  {6, 0x275, 1, 0, UINT64_C(0xE4CCDEC04E9CEAB5)},
      {6, 0x275, 19, 0, UINT64_C(0xFAD5D34DD4CE6749)}, {6, 0x65E, 0, 0, UINT64_C(0xD28803D04275A65A)},
      {6, 0x65E, 0, 0, UINT64_C(0x8C4C89DCDABB573E)},  {6, 0x65E, 0, 0, UINT64_C(0xC05046F6AE4F2DB6)},
      {6, 0x65E, 0, 0, UINT64_C(0xB06501BD2F24C4A7)},  {6, 0x65E, 0, 0, UINT64_C(0xD6792877218B6767)},
      {6, 0x65E, 0, 0, UINT64_C(0x10B302EAD05B9904)},  {6, 0x65E, 0, 9, UINT64_C(0x31732414710EBF7F)},
      {6, 0x275, 3, 0, UINT64_C(0x45FCBFC87A6B742F)},  {6, 0x275, 0, 0, UINT64_C(0x8D4BA67D771D7D27)},
      {6, 0x275, 9, 0, UINT64_C(0xF87D49D55766C04D)},  {6, 0x275, 0, 0, UINT64_C(0x78A879B936BA0B67)},
      {6, 0x275, 0, 0, UINT64_C(0x104529EAA412AFD7)},  {6, 0x275, 0, 7, UINT64_C(0x83984B67B30723C8)},
      {6, 0x65E, 0, 0, UINT64_C(0x2A834C560033E247)},  {6, 0x65E, 0, 0, UINT64_C(0x978750FFA12E64B6)},
      {6, 0x65E, 0, 0, UINT64_C(0xDA44586C4E839134)},  {7, 0x275, 1, 0, UINT64_C(0x2F53082D791F7CF7)},
      {7, 0x275, 3, 0, UINT64_C(0x3F74BE1C01AA853B)},  {7, 0x275, 9, 0, UINT64_C(0x67FBC27FD4FB8282)},
      {7, 0x275, 9, 0, UINT64_C(0x0BC7780812F963FF)},  {7, 0x275, 0, 7, UINT64_C(0xA02B4B348F52DCF5)},
      {8, 0x65E, 0, 0, UINT64_C(0xCAAEEFEA144A1C53)},  {8, 0x65E, 0, 0, UINT64_C(0x11A7706E2E13C9FF)},
      {8, 0x65E, 0, 0, UINT64_C(0xFFA85FB15DFDA057)},  {8, 0x65E, 0, 0, UINT64_C(0xF96CC12DE33BD096)},
      {8, 0x65E, 0, 0, UINT64_C(0x0FB6638E9B173B56)},  {8, 0x65E, 0, 0, UINT64_C(0xAF6770FF5E969D5D)},
      {8, 0x65E, 0, 9, UINT64_C(0x2AB828C4E2F1D0E2)},  {8, 0x275, 0, 0, UINT64_C(0x78A879B936BA0B67)},
      {8, 0x65E, 0, 0, UINT64_C(0xB0A3EC5CDD59784F)},  {8, 0x65E, 0, 0, UINT64_C(0x8BC26A4442CE44DC)},
      {8, 0x65E, 0, 0, UINT64_C(0xF1879B8193FA575F)},  {8, 0x65E, 0, 7, UINT64_C(0x86BE1775BF468E3E)},
      {9, 0x65E, 0, 0, UINT64_C(0xD28803D04275A65A)},  {9, 0x65E, 0, 0, UINT64_C(0x8C4C89DCDABB573E)},
      {9, 0x65E, 0, 0, UINT64_C(0xC05046F6AE4F2DB6)},  {9, 0x65E, 0, 0, UINT64_C(0xB06501BD2F24C4A7)},
      {9, 0x65E, 0, 0, UINT64_C(0xD6792877218B6767)},  {9, 0x65E, 0, 0, UINT64_C(0x10B302EAD05B9904)},
      {9, 0x65E, 0, 9, UINT64_C(0x31732414710EBF7F)},  {9, 0x275, 1, 0, UINT64_C(0x73779DFAC95DF527)},
      {9, 0x275, 1, 0, UINT64_C(0x1570E7FA2C21C719)},  {9, 0x275, 19, 0, UINT64_C(0xBD7F4AC80889B649)},
  };
  for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++)
    if (rows[i].cut == (tag >> 16) && rows[i].kind == kind && rows[i].part == row.bytes[0xbe] &&
        rows[i].type == row.bytes[0x133] && rows[i].hash == hash)
      return 1;
  return 0;
}
/* Immutable EV19 birth receipt survives bank6 Quit/unregister. */
static int ev19_stopped_row(uint32_t tag, gh_effect_view row, const gh_title_player_view *actor)
{
  if ((tag & 65535u) != 6 || !actor || !actor->bytes || actor->size < 0x300 ||
      actor->original_vtable214 != 0x44b528u || (w(actor->bytes + 0x2fc) >> 16) != 0x610 ||
      !gh_effect_event_part_is_bound(row, actor, NULL))
    return 0;
  return ev19_el10_part_row(row) == (tag >> 16);
}
static gh_effect_status detach_ev19_stopped(gh_game_effects *e, const gh_title_player_view *actor)
{
  struct gh_effect_native *n = e->native;
  unsigned emit[256], esp[1024], ne = 0, np = 0;
  for (unsigned i = 0; i < 256; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    const emitter_metadata *m = n->slots + i;
    const uint8_t *p = n->emitters + i * 0x260;
    if (!(w(n->emitters + 0x26000 + off) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const uint32_t tag = w(p + 0x18c);
    /* REL5288's authored bank1:2 effect is independent of bank6 cuts.
   * EV19 uses mode0 and the real EL10 part29, just like EV11/15. */
    if (tag == 0x00020001u) {
      gh_effect_view est;
      if (gh_effect_est_at_00306030(e, 1, 2, &est) || !est.bytes || est.size < 16 + 4 * 0x2f0 ||
          w(est.bytes + 4) != 4 || !m->associated || !m->initialized || m->quiesced || m->particle_event ||
          m->first_esp_child != -1 || m->actor != actor || m->selector != actor || !m->model ||
          m->model->root.bytes != actor->bytes || m->part_index != 29 || !m->part_handle ||
          !(w(p + 0x114) & 0x40000000u) || w(p + 0xf0) != 0x44fd58u || w(p + 0x118) != 2 || w(p + 0x110) ||
          w(p + 4) || w(p + 8) || w(p + 0x10) ||
          (m->record != est.bytes + 16 && m->record != est.bytes + 16 + 2 * 0x2f0 &&
           m->record != est.bytes + 16 + 3 * 0x2f0))
        return GH_EFFECT_UNSUPPORTED;
      emit[ne++] = i;
      continue;
    }
    if (!m->associated || !m->initialized || m->quiesced || m->particle_event != 0x19 ||
        m->first_esp_child != -1 || m->actor != actor || m->selector || !m->model ||
        m->model->root.bytes != actor->bytes || !m->record || m->part_index != m->record[0xbe] ||
        !m->part_handle || !ev19_stopped_row(tag, (gh_effect_view){m->record, 0x2f0}, actor) ||
        !(w(p + 0x114) & 0x40000000u) || w(p + 0xf0) != 0x44fd58u || w(p + 0x118) != 6 ||
        w(p + 0x110) != 0x24ffu + (tag >> 16) || w(p + 4) || w(p + 8) || w(p + 0x10))
      return GH_EFFECT_UNSUPPORTED;
    emit[ne++] = i;
  }
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    const esp_metadata *m = n->esps + i;
    const uint8_t *p = n->esp + i * 0x400;
    if (!(w(n->esp + 0x100000 + off) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const uint32_t tag = w(p + 0x23a);
    if (tag == 0x00020001u) {
      gh_effect_view est;
      const int group = m->type == 0x10;
      if (gh_effect_est_at_00306030(e, 1, 2, &est) || !est.bytes || est.size < 16 + 4 * 0x2f0 ||
          w(est.bytes + 4) != 4 || !m->associated || !m->initialized || m->quiesced || m->particle_event ||
          (m->type && !group) || m->actor != actor || m->selector != actor || !m->target120_known_null ||
          !m->emitter_serial || m->emitter_slot >= 256 ||
          !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) || m->parent_emitter != -1 ||
          m->parent_serial || m->previous != -1 || m->next != -1 || w(p + 0xf0) != esp_vtable(m->type) ||
          w(p + 0x104) != 2 || w(p + 0x10c) || w(p + 4) || w(p + 8) || w(p + 0xc) || w(p + 0x10) ||
          w(p + 0x120) || m->record.size != 0x2f0 ||
          (group ? m->record.bytes != est.bytes + 16
                 : m->record.bytes != est.bytes + 16 + 2 * 0x2f0 &&
                       m->record.bytes != est.bytes + 16 + 3 * 0x2f0))
        return GH_EFFECT_UNSUPPORTED;
      esp[np++] = i;
      continue;
    }
    if (!m->associated || !m->initialized || m->quiesced || (m->type && m->type != 0x1f) ||
        m->particle_event != 0x19 || m->actor != actor || m->selector || !m->target120_known_null ||
        !m->emitter_serial || m->emitter_slot >= 256 || !ev19_stopped_row(tag, m->record, actor) ||
        !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) || m->parent_emitter != -1 ||
        m->parent_serial || m->previous != -1 || m->next != -1 || w(p + 0xf0) != esp_vtable(m->type) ||
        w(p + 0x104) != 6 || w(p + 0x10c) != 0x24ffu + (tag >> 16) || w(p + 4) || w(p + 8) || w(p + 0xc) ||
        w(p + 0x10) || w(p + 0x114) || w(p + 0x120))
      return GH_EFFECT_UNSUPPORTED;
    esp[np++] = i;
  }
  for (unsigned i = 0; i < ne; i++) {
    emitter_metadata *m = n->slots + emit[i];
    m->actor = NULL;
    m->selector = NULL;
    m->model = NULL;
    m->part_index = 0;
    m->part_handle = 0;
  }
  for (unsigned i = 0; i < np; i++) {
    esp_metadata *m = n->esps + esp[i];
    m->actor = NULL;
    m->selector = NULL;
  }
  return GH_EFFECT_OK;
}

/* Quit detaches only stopped/unlinked nodes with the actual EV20 birth
 * receipt. Original nodes, RNG, resources and ordinary sweep are unchanged. */
/* When EventEffect::Quit has paused the native producers, validate the
 * entire attachment set before dropping any model or selector references.
 * REL5288 sets config flags 2 for room 01:02. The independent cut
 * records set flags 6. 303EFC copies these flags separately from the tag. */
static int stopped_cut_row(const gh_game_effects *e, unsigned event, uint32_t tag, uint32_t mode,
                           gh_effect_view row, const gh_title_player_view *actor,
                           const gh_title_player_view *selector)
{
  if (event == 0x30)
    return !selector && (tag & 65535) == 6 && (tag >> 16) && mode == 0x24ffu + (tag >> 16) &&
           /* The event bank has already quit. Ownership was recorded at
            * birth. Verify its saved cut and full row before detaching. */
           ev30_el20_part(row, actor, tag >> 16);
  if (event==0x24 && tag==0x10001u)return !mode && ev24_el0a_room_bound(e,row,actor,selector);
  if (event == 0x5d && tag == 0x20001u)
    return !mode && r500_event_drink(e, row, actor, selector);
  const unsigned index = tag >> 16;
  if (selector || (tag & 65535u) != 6 || !index || mode != 0x24ffu + index)
    return 0;
  return event == 0x20 ? ev20_original_part_row(row, actor) == index
                       : r500_event_cut_row(row, actor) == ((event << 16) | index);
}
static gh_effect_status detach_stopped_cut_rows(gh_game_effects *e, const gh_title_player_view *actor,
                                                unsigned event)
{
  struct gh_effect_native *n = e->native;
  unsigned emit[256], esp[1024], ne = 0, np = 0;
  for (unsigned i = 0; i < 256; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    const emitter_metadata *m = n->slots + i;
    const uint8_t *p = n->emitters + i * 0x260;
    if (!(w(n->emitters + 0x26000 + off) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const uint32_t tag = w(p + 0x18c);
    if (!m->associated || !m->initialized || m->quiesced || m->particle_event != event ||
        m->first_esp_child != -1 || m->actor != actor || !m->record ||
        (event == 0x24 && tag == 0x10001u && m->record[0xbe] == 0xff
             ? (m->model || m->part_handle || m->selector != actor)
             : (!m->model || m->model->root.bytes != actor->bytes || m->part_index != m->record[0xbe] ||
                !m->part_handle)) ||
        !stopped_cut_row(e, event, tag, w(p + 0x110), (gh_effect_view){m->record, 0x2f0}, actor,
                         m->selector) ||
        !(w(p + 0x114) & 0x40000000u) || w(p + 0xf0) != 0x44fd58u ||
        w(p + 0x118) != (tag == 0x20001u || tag == 0x10001u ? 2u : 6u) || w(p + 4) || w(p + 8) ||
        w(p + 0x10))
      return GH_EFFECT_UNSUPPORTED;
    emit[ne++] = i;
  }
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    const esp_metadata *m = n->esps + i;
    const uint8_t *p = n->esp + i * 0x400;
    if (!(w(n->esp + 0x100000 + off) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const uint32_t tag = w(p + 0x23a);
    if (!m->associated || !m->initialized || m->quiesced ||
        ((event == 0x24 || event == 0x30) ? (!m->record.bytes || m->record.size != 0x2f0 || m->type != m->record.bytes[0x133])
                       : m->type && m->type != (event == 0x20 ? 7 : 0x1a)) || m->particle_event != event ||
        m->actor != actor || !m->target120_known_null || !m->emitter_serial || m->emitter_slot >= 256 ||
        !stopped_cut_row(e, event, tag, w(p + 0x10c), m->record, actor, m->selector) ||
        !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) || m->parent_emitter != -1 ||
        m->parent_serial || m->previous != -1 || m->next != -1 || w(p + 0xf0) != esp_vtable(m->type) ||
        w(p + 0x104) != (tag == 0x20001u || tag == 0x10001u ? 2u : 6u) || w(p + 4) || w(p + 8) || w(p + 0xc) || w(p + 0x10) ||
        w(p + 0x114) || w(p + 0x120))
      return GH_EFFECT_UNSUPPORTED;
    esp[np++] = i;
  }
  for (unsigned i = 0; i < ne; i++) {
    emitter_metadata *m = n->slots + emit[i];
    m->actor = NULL;
    m->selector = NULL;
    m->model = NULL;
    m->part_index = 0;
    m->part_handle = 0;
  }
  for (unsigned i = 0; i < np; i++) {
    esp_metadata *m = n->esps + esp[i];
    m->actor = NULL;
    m->selector = NULL;
  }
  return GH_EFFECT_OK;
}

static gh_effect_status detach_ev37_stopped(gh_game_effects *e, const gh_title_player_view *actor)
{
  struct gh_effect_native *n = e->native;
  unsigned emit[256], esp[1024], ne = 0, np = 0;
  for (unsigned i = 0; i < 256; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    const emitter_metadata *m = n->slots + i;
    const uint8_t *p = n->emitters + i * 0x260;
    if (!(w(n->emitters + 0x26000 + off) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const uint32_t tag = w(p + 0x18c);
    if (!m->associated || !m->initialized || m->quiesced || m->particle_event != 0x37 ||
        m->first_esp_child != -1 || m->actor != actor || m->selector || !m->model ||
        m->model->root.bytes != actor->bytes || !m->record || m->part_index != m->record[0xbe] ||
        !m->part_handle || !ev37_stopped_row(tag, (gh_effect_view){m->record, 0x2f0}, actor) ||
        !(w(p + 0x114) & 0x40000000u) || w(p + 0xf0) != 0x44fd58u || w(p + 0x118) != 6 ||
        w(p + 0x110) != 0x24ffu + (tag >> 16) || w(p + 4) || w(p + 8) || w(p + 0x10))
      return GH_EFFECT_UNSUPPORTED;
    emit[ne++] = i;
  }
  for (unsigned i = 0; i < 1024; i++) {
    const unsigned off = (i >> 5) * 4;
    const uint32_t bit = UINT32_C(0x80000000) >> (i & 31);
    const esp_metadata *m = n->esps + i;
    const uint8_t *p = n->esp + i * 0x400;
    if (!(w(n->esp + 0x100000 + off) & bit) || !attaches_actor(m->actor, m->selector, actor))
      continue;
    const uint32_t tag = w(p + 0x23a);
    if (!m->associated || !m->initialized || m->quiesced || (m->type && m->type != 7 && m->type != 9) ||
        m->particle_event != 0x37 || m->actor != actor || m->selector || !m->target120_known_null ||
        !m->emitter_serial || m->emitter_slot >= 256 || !ev37_stopped_row(tag, m->record, actor) ||
        !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & bit) || m->parent_emitter != -1 ||
        m->parent_serial || m->previous != -1 || m->next != -1 || w(p + 0xf0) != esp_vtable(m->type) ||
        w(p + 0x104) != 6 || w(p + 0x10c) != 0x24ffu + (tag >> 16) || w(p + 4) || w(p + 8) || w(p + 0xc) ||
        w(p + 0x10) || w(p + 0x114) || w(p + 0x120))
      return GH_EFFECT_UNSUPPORTED;
    esp[np++] = i;
  }
  for (unsigned i = 0; i < ne; i++) {
    emitter_metadata *m = n->slots + emit[i];
    m->actor = NULL;
    m->selector = NULL;
    m->model = NULL;
    m->part_index = 0;
    m->part_handle = 0;
  }
  for (unsigned i = 0; i < np; i++) {
    esp_metadata *m = n->esps + esp[i];
    m->actor = NULL;
    m->selector = NULL;
  }
  return GH_EFFECT_OK;
}

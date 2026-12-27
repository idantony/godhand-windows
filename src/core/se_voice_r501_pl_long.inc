/* PL00 long-grab audio retains the real R501 EM17 lender independently
 * of the captor's later C1. No global player-vocal or foreign MD admission. */
static int r501_pl_long_parameters(const struct voice *v, const uint8_t *sample)
{
  if (!v || !v->model || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank)
    return 0;
  const unsigned base = (unsigned)v->requested_program, bank = (unsigned)v->info.bank,
                 p = (unsigned)v->info.program;
  if (base == 0xcf) {
    if (bank != 3 || p != 7 || v->variants)
      return 0;
  } else if (base == 0xce) {
    if (bank != 3 || p != 6 || v->variants)
      return 0;
  } else if (base == 0xa) {
    if (bank || v->variants != 8 || p < 0xa || p > 0x12)
      return 0;
  } else if (base == 0x29) {
    if (bank || p != 0x29 || v->variants)
      return 0;
  } else if (base == 0x46) {
    if (bank || v->variants != 1 || p < 0x46 || p > 0x47)
      return 0;
  } else
    return 0;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{0u, 0xau, UINT64_C(0xe2847937c552ebdc), {0x31220u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {0u, 0xbu, UINT64_C(0x88a845044fbbbc98), {0x82bc0u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {0u, 0xcu, UINT64_C(0xa3ec603296a9887f), {0x841f0u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {0u, 0xdu, UINT64_C(0xc4d68cacf3f9333e), {0x56490u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {0u, 0xeu, UINT64_C(0xca4a5c1294cd0a98), {0x54300u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {0u, 0xfu, UINT64_C(0xe6bbe794c0a9a101), {0x878b0u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {0u, 0x10u, UINT64_C(0x4af3847f232d91db), {0x88600u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {0u, 0x11u, UINT64_C(0x3a0c218e80fceaa3), {0x854b0u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {0u, 0x12u, UINT64_C(0xd6cdfd9492602f71), {0x86830u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {0u, 0x29u, UINT64_C(0x65176afab8f87389), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {0u, 0x46u, UINT64_C(0xdc6414793993851d), {0x89480u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {0u, 0x47u, UINT64_C(0x85f039da3bde9d51), {0x89af0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {3u, 0x6u, UINT64_C(0x33ff34beb8c41bce), {0xccf0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {3u, 0x7u, UINT64_C(0x88e68d37f4994edf), {0xd370u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(1099511628211);
  for (unsigned j = 0; j < sizeof(profiles) / sizeof(*profiles); j++)
    if (profiles[j].bank == bank && profiles[j].program == p && w(v->descriptor) == (p << 16 | bank) &&
        hash == profiles[j].hash && (!sample || !memcmp(sample, profiles[j].pcm, 16)))
      return 1;
  return 0;
}
static int r501_pl_long_live(const struct voice *v, const uint8_t *data, size_t bytes)
{
  const gh_enemy_entry *e = v->r501_pl_long_entry;
  const gh_actor_model *pl = v->model;
  void *same = NULL;
  if (!e || !pl || !v->r501_pl_long_pools || !v->r501_pl_long_handle ||
      gh_room_object_lookup(v->r501_pl_long_pools, v->r501_pl_long_handle, GH_ROOM_OBJECT_ENEMY, e,
                            &same) ||
      same != &e->object)
    return 0;
  const gh_actor_model *owner = &e->initialize.model.model;
  return e->handle == v->r501_pl_long_handle && e->b.pools == v->r501_pl_long_pools &&
         owner->motion_owner && gh_r501_em17_resource(&owner->motion_owner->b) && pl->work == owner->work &&
         pl->native_identity == pl && pl->ready && pl->parts_ready &&
         pl->root.bytes == v->r501_pl_long_root && pl->root.size >= GH_TITLE_PLAYER_BYTES &&
         pl->root.original_vtable214 == 0x41d220 && w(pl->root.bytes + 0x214) == 0x41d220 &&
         (w(pl->root.bytes + 0x2fc) >> 16) == 0x100 && data == e->resource.bytes &&
         bytes == e->resource.file_extent && v->finite_source_known &&
         same_finite_source(&v->finite_source, &e->resource.source) &&
         !gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, data, bytes);
}
static const gh_enemy_entry *r501_pl_long_birth(const struct voice *v, const gh_sequence_sound_proof *o)
{
  const gh_actor_model *pl = v ? v->model : NULL;
  const gh_actor_motion *m = pl ? pl->motion_owner : NULL;
  const gh_enemy_entry *e = m ? m->b.borrowed_resource_entry : NULL;
  void *same = NULL;
  if (!o || !e || !m->b.borrowed_resource_pools || !m->b.borrowed_resource_handle ||
      gh_room_object_lookup(m->b.borrowed_resource_pools, m->b.borrowed_resource_handle,
                            GH_ROOM_OBJECT_ENEMY, e, &same) ||
      same != &e->object || !r501_pl_long_parameters(v, NULL) || !e->initialize.model.model.motion_owner ||
      !gh_r501_em17_binding(&e->initialize.model.model.motion_owner->b) ||
      !gh_enemy_entry_model_is_long_grab_lender(&e->initialize.model.model) || pl->enemy_entry ||
      pl->native_identity != pl || !pl->ready || !pl->parts_ready || !pl->root.bytes ||
      pl->root.size < GH_TITLE_PLAYER_BYTES || pl->root.original_vtable214 != 0x41d220 ||
      w(pl->root.bytes + 0x214) != 0x41d220 || (w(pl->root.bytes + 0x2fc) >> 16) != 0x100 ||
      pl->work != e->b.work || pl->work->room != 0x501 || m->b.model != pl || m->b.work != pl->work ||
      m->b.borrowed_resource_owner != &e->initialize.model.model ||
      m->b.borrowed_resource_handle != e->handle || m->b.borrowed_resource_pools != e->b.pools ||
      m->b.borrowed_resource_snapshot_known || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.size)
    return NULL;
  const uint8_t *p = pl->root.bytes, *r = e->resource.bytes;
  const unsigned phase = p[0x2f6];
  const unsigned row = phase == 1 ? 0x808u : phase == 3 ? 0x7f8u : phase == 7 ? 0x800u : 0;
  const gh_actor_motion_invocation *c = &m->original_call;
  if (!row || h(p + 0x2f4) != 0xb01 || p[0x2f7] || !m->bound || !m->complete || !m->sequence_valid ||
      m->start_frame_bits || m->flags || m->blend_frames != (phase == 7 ? 3u : 0u) ||
      m->motion.offset != w(r + row) || m->sequence_offset != w(r + row + 4) || !c->complete ||
      !c->release_previous || c->model != pl || c->work != pl->work || c->resource != r ||
      c->resource_bytes != e->resource.size || c->motion_offset != m->motion.offset ||
      c->candidate_offset != m->sequence_offset || c->start_frame_bits || c->flags ||
      c->blend_frames != m->blend_frames || v->request_key != &m->pending_sound || o->model != pl ||
      o->resource != r || o->resource_bytes != e->resource.size ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->source_bank ||
      o->bank || o->program != v->requested_program || o->source_program != (unsigned)v->requested_program)
    return NULL;
  static const struct {
    unsigned row, index;
    uint32_t literal[3];
  } records[] = {{0x808, 0, {0xcf0002, 0, 0}}, {0x7f8, 0, {0x0a0004, 0, 0}}, {0x7f8, 1, {0xce0006, 0, 0}},
                 {0x800, 0, {0xce0006, 0, 0}}, {0x800, 1, {0x290004, 0, 0}}, {0x800, 2, {0x46000c, 0, 0}},
                 {0x800, 3, {0x460018, 0, 0}}, {0x800, 4, {0x460020, 0, 0}}, {0x800, 5, {0x460032, 0, 0}},
                 {0x800, 6, {0x460038, 0, 0}}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++)
    if (records[i].row == row && records[i].index == o->record_index &&
        literal_pending_sound_row_at(m, 0x20,
                                     phase == 1   ? 1u
                                     : phase == 3 ? 2u
                                                  : 7u,
                                     o->record_index, records[i].literal))
      return e;
  return NULL;
}
static int r501_pl_long_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                              const uint8_t *sample)
{
  if (!r501_pl_long_parameters(v, sample))
    return 0;
  return v->registered_finite_voice ? v->r501_pl_long_entry != NULL : r501_pl_long_birth(v, o) != NULL;
}

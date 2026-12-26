#include "game_effect_r704_attack.h"
static int r704_knockdown_birth(const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!gh_enemy_r704_model(m) || !a || a != &m->enemy_entry->object.view || !m->motion_owner)
    return 0;
  const uint8_t *p = a->bytes, *r = m->enemy_entry->resource.bytes;
  const gh_actor_motion *c = m->motion_owner;
  return w(p + 0x2f4) == 0x701 && !h(p + 0x54a) && w(p + 0x17ac) > 0 && w(p + 0x17ac) <= 12 &&
         w(p + 0x17b4) == 12 && (w(p + 0x16d4) & 0x20000000u) && !p[0x17c3] && c->bound && c->complete &&
         c->sequence_valid && !c->flags && c->blend_frames == 5 && c->motion.offset == w(r + 0x3818) &&
         c->sequence_offset == w(r + 0x381c) &&
         gh_actor_motion_matches_enemy_call(m->enemy_entry, c, 0, 1, 0);
}

static unsigned r704_fx_count(unsigned member)
{
  return member == 0x11   ? 14
         : member == 0x12 ? 18
         : member == 0x14 ? 7
         : member == 0x18 ? 31
         : member == 0x19 ? 3
         : member == 0x1a ? 5
         : member == 0x1c ? 13
         : (member == 0x26 || member == 0x27) ? 14
                          : 0;
}
static int r704_fx_row(const gh_game_effects *e, unsigned member, gh_effect_view row)
{
  const unsigned n = r704_fx_count(member);
  gh_effect_view est;
  if (!n || !row.bytes || row.size != 0x2f0 || lookup_est(e, 0xbd, member, &est) || !est.bytes ||
      est.size != 16 + n * 0x2f0u || w(est.bytes + 4) != n)
    return 0;
  unsigned index = 0;
  while (index < n && row.bytes != est.bytes + 16 + index * 0x2f0u)
    index++;
  if (index == n)
    return 0;
  uint64_t h = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 0x2f0; i++) {
    h ^= row.bytes[i];
    h *= UINT64_C(1099511628211);
  }
  static const uint64_t rows11[] = {
      UINT64_C(0x1aa5398e151e4f21), UINT64_C(0x2bfe5b9402049598), UINT64_C(0xb7c1a2e79ce8752c),
      UINT64_C(0x2de729842a467621), UINT64_C(0x0e7332fd10c10076), UINT64_C(0xb081819ea49d6787),
      UINT64_C(0x8e2130b471a74703), UINT64_C(0x38d45067466a3033), UINT64_C(0xeda284b235bc3463),
      UINT64_C(0x2e655091b096c606), UINT64_C(0xf93124ca63da08f0), UINT64_C(0x339df47d89704efc),
      UINT64_C(0x728deeff69bd5005), UINT64_C(0x476db44c57b13c1d)};
  static const uint64_t rows12[] = {
      UINT64_C(0xebe71e7168def47b), UINT64_C(0x242b5c11eaed3ddd), UINT64_C(0x289713227a4e6294),
      UINT64_C(0x4e8ef493a944df6d), UINT64_C(0xda1bfb34634d4b1c), UINT64_C(0x3715b6656c99847e),
      UINT64_C(0x5dcf304223935d3c), UINT64_C(0x202e93be2b8c396c), UINT64_C(0x2dbcc7dbe2287226),
      UINT64_C(0x4435d94ff26ab006), UINT64_C(0x273a2012460b4436), UINT64_C(0x388c258a2f424e83),
      UINT64_C(0x95953e7eead083fd), UINT64_C(0x2f71fc9b4408527b), UINT64_C(0x35aecb3031c2a04a),
      UINT64_C(0x6daae76a93d5a6f7), UINT64_C(0xcb934ac6723be19c), UINT64_C(0x9cdd9c462f15a151)};
  static const uint64_t rows14[] = {UINT64_C(0xaa5bdbddab6d7dfc), UINT64_C(0xdbbc0aaea39d8acb),
                                    UINT64_C(0x54ad1278c426a1f2), UINT64_C(0xe4f3568208f7c65b),
                                    UINT64_C(0xa6a0da7ade13036d), UINT64_C(0x6f5d72a6e4a6a8af),
                                    UINT64_C(0x193668cd6d5b6f39)};
  static const uint64_t rows18[] = {
      UINT64_C(0x22b311d11caa99ab), UINT64_C(0x8cc7a24e36d9ad8e), UINT64_C(0x1b6e6e10ddc047b5),
      UINT64_C(0xf740d7adcb43e949), UINT64_C(0x4dc63536cbcf6391), UINT64_C(0xf16d9b1418eebb76),
      UINT64_C(0x882f0ada3556d1ff), UINT64_C(0x74d1807a84fea6fb), UINT64_C(0x32b6774b5acac63a),
      UINT64_C(0x02852a6b09c53fed), UINT64_C(0x4d68deaea59c62c3), UINT64_C(0xfb1558b15ed81201),
      UINT64_C(0x63da2f35bee42109), UINT64_C(0x3940583298e2577e), UINT64_C(0x243eedfa7dd944df),
      UINT64_C(0xefa069321f8083be), UINT64_C(0xb8729c9fc63825c7), UINT64_C(0x4d8eab642feb345b),
      UINT64_C(0x8d93db49a280aafc), UINT64_C(0x50a3a1449bf22fe3), UINT64_C(0x317ba8af537a5d7f),
      UINT64_C(0x20a2ba12698d9de6), UINT64_C(0x24b79a9c3fb0ed30), UINT64_C(0xe9480fed3ce3ac1d),
      UINT64_C(0x3b9a2946604c69b2), UINT64_C(0xb1e07bc59cd2e4cd), UINT64_C(0x873807228290d0fa),
      UINT64_C(0x740cc9b014f68963), UINT64_C(0x3aaddbb924817464), UINT64_C(0x59069d2d4c22ae31),
      UINT64_C(0xe200ab3420765721)};
  static const uint64_t rows1a[] = {UINT64_C(0xef05f345896fb925), UINT64_C(0x03fc0b0f102d725c),
                                    UINT64_C(0x227137592eab40ed), UINT64_C(0xbeabdee81833b86d),
                                    UINT64_C(0x3a4a1076e39400be)};
  static const uint64_t rows26[] = {
      UINT64_C(0x83911132e5b9aa10), UINT64_C(0x1467ab024bb260d1), UINT64_C(0xb273809b4482a0bd),
      UINT64_C(0x40dd14cb7086c70b), UINT64_C(0x111fde3464a6a89a), UINT64_C(0x4c2d598e7c7fa449),
      UINT64_C(0xe603f80a156804ae), UINT64_C(0xa21d1d8313624f85), UINT64_C(0x55133b6b0ab3ef73),
      UINT64_C(0x15a763c3680f9179), UINT64_C(0x3fd984d92fd99a6a), UINT64_C(0xb1d4faa6581052e3),
      UINT64_C(0x38c730dcf4f61771), UINT64_C(0x7cbfe652c9e37c64)};
  static const uint64_t rows27[] = {
      UINT64_C(0x6832bbf29338bba4), UINT64_C(0xb9e60487a63e6061), UINT64_C(0x29b00f9aab838981),
      UINT64_C(0x757b467136d457bb), UINT64_C(0xb9ed443eacccc7de), UINT64_C(0xf332d44c6d9c0d15),
      UINT64_C(0x746cd7f706c6384a), UINT64_C(0x330a8594dc68d099), UINT64_C(0x9d1b85f9245ed8e3),
      UINT64_C(0x8952a9ca35280f4d), UINT64_C(0xdca91ef33141b116), UINT64_C(0xeb182d5974ba7e97),
      UINT64_C(0xae6fb5e368310115), UINT64_C(0x128b8f328aa5b4f0)};
  static const uint64_t rows19[] = {UINT64_C(0xb55b944246b9f79b), UINT64_C(0x025937b4db47ff1a),
                                    UINT64_C(0x7d38c55e79c26a56)};
  static const uint64_t rows1c[] = {
      UINT64_C(0xf9c5297b39e7af6f), UINT64_C(0xa4b1860823138eb9), UINT64_C(0x944b46d9e26b307f),
      UINT64_C(0xa48e1c002fccb3e7), UINT64_C(0x3f1c4fc0620c2bf9), UINT64_C(0xfa1f5caca7148d50),
      UINT64_C(0x73d550c6e5200d17), UINT64_C(0x7aa3de9f9e80b535), UINT64_C(0x02cdb507895472e3),
      UINT64_C(0xb6857fa0b4af7d23), UINT64_C(0x346b7d714874068d), UINT64_C(0xadace62bf7717ff6),
      UINT64_C(0xcb57f0bd4d1471a9)};
  return h == (member == 0x11   ? rows11
               : member == 0x12 ? rows12
               : member == 0x14 ? rows14
               : member == 0x18 ? rows18
               : member == 0x1a ? rows1a
               : member == 0x1c ? rows1c
               : member == 0x26 ? rows26
               : member == 0x27 ? rows27
                                : rows19)[index];
}
gh_effect_status gh_effect_create_r704_attack(gh_effect_create_call *c, const gh_effect_create_request *q,
                                              const gh_actor_model *m)
{
  if (!gh_enemy_r704_effect_source(m, c, q))
    return GH_EFFECT_UNSUPPORTED;
  gh_effect_status status = gh_effect_create_begin(c, q);
  if (!status) {
    c->configuration_model = m;
    c->configuration_nested_scale = w(m->root.bytes + 0x114);
    if (!q->mode && (m->root.bytes[0x434] & 2))
      c->configuration_nested_flags = 0x80;
  }
  return status;
}
static int r704_fx_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  return c && b && b->model && b->work == b->model->work && c->configuration_model == b->model &&
         c->configuration_nested_scale == w(b->model->root.bytes + 0x114) && !c->attachment_selector &&
         !c->configuration_sequence_part_plus_one && !c->configuration_positioned &&
         gh_enemy_r704_effect_source(b->model, c, &c->request);
}
static int r704_fx_owner(const burst_owner *o, const gh_object_source_witness *source,
                         const gh_actor_model *m, const gh_title_player_view *a)
{
  if (!o || !m || !a || !source || !source->owner || !o->pools || !o->entry || !o->handle)
    return 0;
  void *object = NULL;
  if (gh_room_object_lookup(o->pools, o->handle, GH_ROOM_OBJECT_ENEMY, o->entry, &object) ||
      object != &o->entry->object)
    return 0;
  const gh_enemy_entry *e = o->entry;
  return gh_enemy_r704_model(m) && m->enemy_entry == e && m->pools == o->pools && e->b.pools == o->pools &&
         e->handle == o->handle && a == &e->object.view && m->root.bytes == a->bytes &&
         source->owner == e->resource.source.owner &&
         source->owner_identity == e->resource.source.owner_identity &&
         source->generation == e->resource.source.generation && source->bytes == e->resource.bytes &&
         !gh_game_objects_validate_source(source->owner, source, e->resource.bytes,
                                          e->resource.file_extent);
}
static int r704_fx_emitter(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x260 ||
      !v->initialized || v->creator != e || v->creator_identity != e->native->identity)
    return 0;
  const uintptr_t at = (uintptr_t)v->payload, base = (uintptr_t)e->native->emitters;
  if (at < base || at - base >= 256u * 0x260u || (at - base) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x260u);
  const emitter_metadata *m = e->native->slots + slot;
  if (!m->associated || !m->initialized || m->quiesced || m->serial != v->serial || !m->record ||
      m->record != v->record.bytes || v->record.size != 0x2f0)
    return 0;
  const uint32_t tag = w(v->payload + 0x18c);
  if ((tag & 65535u) != 0xbd || !r704_fx_count(tag >> 16))
    return 0;
  const int world = tag == 0x001100bdu && w(v->payload + 0x110) == UINT32_MAX && !v->actor &&
                    !v->selector && v->record.bytes[0x136] == 1;
  if (m->actor != v->actor || m->selector != v->selector ||
      v->actor != v->selector || m->model != v->model ||
      !r704_fx_owner(&m->r203_owner, &m->source, m->provider_model,
                     world && m->r203_owner.entry ? &m->r203_owner.entry->object.view : v->actor) ||
      !r704_fx_row(e, tag >> 16, v->record) ||
      (!world && w(v->payload + 0x110) != ((tag >> 16) == 0x19 ? 1u : 0u)) ||
      (world && w(v->payload + 0x1e8)) || (!world && (w(v->payload + 0x1e8) & ~0x82u)) ||
      v->payload[0x1ec] != 255)
    return 0;
  if (v->record.bytes[0xbe] >= 254) {
    if (v->model || v->part)
      return 0;
  } else {
    const gh_actor_part *part = NULL;
    if (m->provider_model != v->model || m->part_index != v->record.bytes[0xbe] || !v->part ||
        gh_actor_model_part_at(v->model, m->part_index, &part) ||
        part != v->part || m->part_handle != part->handle)
      return 0;
  }
  return !!(w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31)));
}
int gh_effect_r704_split_class2_emitter_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!v || !v->payload || !v->record.bytes || v->record.bytes[0x133] != 0x1a ||
      v->record.bytes[0x128] != 2 || v->record.bytes[0xbe] || v->record.bytes[0x136])
    return 0;
  const uint32_t tag = w(v->payload + 0x18c);
  /* BD1A row1 is the same original304DB0 radial class: six children,
   * interval2, part0, radius1. Its complete row hash was captured at birth. */
  return (tag == 0x001800bdu || tag == 0x001900bdu || tag == 0x001a00bdu) && r704_fx_emitter(e, v);
}
static int r704_fx_esp(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      v->creator_identity != e->native->identity)
    return 0;
  const uintptr_t at = (uintptr_t)v->payload, base = (uintptr_t)e->native->esp;
  if (at < base || at - base >= 1024u * 0x400u || (at - base) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - base) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  const uint32_t tag = m->object_profile;
  if ((tag & 65535u) != 0xbd || !r704_fx_count(tag >> 16))
    return 0;
  const int world = tag == 0x001100bdu && w(v->payload + 0x10c) == UINT32_MAX && !v->actor &&
                    !v->selector && v->record.bytes[0x136] == 1;
  return m->associated && !m->quiesced && m->serial == v->serial && m->type == v->type &&
         m->type == v->record.bytes[0x133] && m->actor == v->actor && m->selector == v->selector &&
         v->actor == v->selector && m->record.bytes == v->record.bytes &&
         r704_fx_owner(&m->r203_owner, &m->source, m->heat_model,
                       world && m->r203_owner.entry ? &m->r203_owner.entry->object.view : v->actor) &&
         r704_fx_row(e, tag >> 16, v->record) &&
         (!m->initialized ||
          (w(v->payload + 0x23a) == tag && w(v->payload + 0x10c) == (world                 ? UINT32_MAX
                                                                     : (tag >> 16) == 0x19 ? 1u
                                                                                           : 0u))) &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31)));
}
int gh_effect_r704_native_emitter_is_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  return r704_fx_emitter(e, v);
}
int gh_effect_r704_native_esp_is_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  return r704_fx_esp(e, v);
}
int gh_effect_r704_actor_root_emitter_bound(const gh_game_effects*e,const gh_effect_emitter_view*v)
{return v&&v->record.bytes&&v->record.bytes[0xbe]==254&&v->payload&&
 w(v->payload+0x18c)==0x001800bdu&&r704_fx_emitter(e,v);}
int gh_effect_r704_esp10_nested_emitter_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  return v && v->payload && w(v->payload + 0x18c) == 0x001100bdu && w(v->payload + 0x110) == UINT32_MAX &&
         !v->actor && !v->selector && !v->model && !v->part && v->record.bytes &&
         v->record.bytes[0x136] == 1 && r704_fx_emitter(e, v);
}
int gh_effect_r704_esp10_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  return v && v->type == 0x10 && v->initialized && v->payload && w(v->payload + 0x23a) == 0x001100bdu &&
         r704_fx_esp(e, v);
}
static int r704_nested_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  if (!c || !b || !c->configuration_esp10_parent || c->configuration_esp10_parent != b->storage.effects ||
      !gh_enemy_r704_model(c->configuration_model) || c->configuration_model->work != b->work ||
      !c->configuration_esp10 || !c->configuration_positioned || c->configuration_nested_group != 1 ||
      c->configuration_nested_flags || c->request.bank != 0xbd || c->request.index != 0x11 ||
      c->request.actor || c->request.mode != -1 || c->request.selector != -1)
    return 0;
  gh_effect_esp_view parent;
  return !gh_effect_create_esp_at(c->configuration_esp10_parent, c->configuration_esp10_parent_slot,
                                  &parent) &&
         parent.serial == c->configuration_esp10_parent_serial &&
         gh_effect_r704_esp10_bound(c->configuration_esp10_parent, &parent) &&
         parent.actor == &c->configuration_model->enemy_entry->object.view;
}
gh_effect_status gh_effect_create_r704_esp10_nested(gh_effect_create_call *c, gh_game_effects *e,
                                                    unsigned slot, uint32_t serial, const float position[3],
                                                    const float rotation[3], const float color[4],
                                                    float scale)
{
  gh_effect_esp_view parent;
  if (!c || !e || gh_effect_create_esp_at(e, slot, &parent) || parent.serial != serial ||
      !gh_effect_r704_esp10_bound(e, &parent) || w(parent.payload + 0x104) ||
      w(parent.payload + 0x2b0) != UINT32_MAX || w(parent.payload + 0x2b4) != 1 ||
      w(parent.payload + 0x2b8) || h(parent.payload + 0x2bc) || parent.payload[0x2be] ||
      parent.payload[0x2bf] || parent.payload[0x2c0] || !position || !rotation || !color ||
      !isfinite(scale))
    return GH_EFFECT_UNSUPPORTED;
  for (unsigned i = 0; i < 3; i++)
    if (!isfinite(position[i]) || !isfinite(rotation[i]))
      return GH_EFFECT_ARGUMENT;
  for (unsigned i = 0; i < 4; i++)
    if (!isfinite(color[i]))
      return GH_EFFECT_ARGUMENT;
  uint32_t bits[3];
  memcpy(bits, position, 12);
  gh_effect_status status = positioned_begin(c, 0xbd, 0x11, bits, 0);
  if (status)
    return status;
  const esp_metadata *owner = e->native->esps + slot;
  c->configuration_model = owner->heat_model;
  c->configuration_esp10 = 1;
  c->configuration_nested_group = 1;
  c->configuration_esp10_parent = e;
  c->configuration_esp10_parent_slot = slot;
  c->configuration_esp10_parent_serial = serial;
  memcpy(&c->configuration_nested_scale, &scale, 4);
  memcpy(c->configuration_esp10_rotation, rotation, 12);
  memcpy(c->configuration_esp10_color, color, 16);
  return GH_EFFECT_OK;
}

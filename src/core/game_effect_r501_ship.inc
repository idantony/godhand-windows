/* R501 REL1D78 ->306900: original ship-root smoke, five ESP00 rows.
 * The scroll object/heap/registry and current room EST stay canonical through
 * both original KillEffect and the deferred slot destructors. */
static int r501_ship_mesh(const gh_scene_meshes *meshes, uint32_t handle, const gh_title_player_view *actor,
                          const gh_scene_mesh_object **out)
{
  const gh_scene_mesh_object *mesh = NULL;
  gh_title_player_view view;
  if (out)
    *out = NULL;
  if (!meshes || !meshes->work || meshes->work->room != 0x501 || !actor || !actor->bytes ||
      gh_scene_meshes_registered_root(meshes, handle, &mesh, &view) || !mesh ||
      actor->bytes != view.bytes || actor->size != view.size || actor->alias_f0 != view.alias_f0 ||
      actor->alias_d0 != view.alias_d0 || actor->original_vtable214 || view.size != 0x360 ||
      actor->bytes[0x2fd] != 80 || mesh->descriptor.mesh.layer != 80)
    return 0;
  const gh_model_view *script = &mesh->descriptor.script;
  size_t off = mesh->descriptor.mesh.descriptor_offset;
  if (!script->bytes || off > script->size || script->size - off < 0x34)
    return 0;
  if (out)
    *out = mesh;
  return 1;
}
static int r501_ship_is_first(const gh_scene_meshes *meshes, const gh_scene_mesh_object *mesh)
{
  /* Acquisition records controller order; retirement uses the captured root. */
  for (size_t i = 0; i < meshes->constructed_count; i++) {
    const gh_scene_mesh_object *candidate = NULL;
    if (gh_scene_meshes_object_at(meshes, i, &candidate) || !candidate || !candidate->allocation.pointer)
      return 0;
    if (((const uint8_t *)candidate->allocation.pointer)[0x2fd] == 80)
      return candidate == mesh;
  }
  return 0;
}

static int r501_ship_est(const gh_game_effects *e, gh_effect_view *out)
{
  gh_effect_view est;
  if (!e || !e->ready || lookup_est(e, 1, 1, &est) || !est.bytes || est.size != 16 + 5 * 0x2f0u ||
      w(est.bytes + 4) != 5)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < est.size; i++)
    hash = (hash ^ est.bytes[i]) * UINT64_C(1099511628211);
  if (hash != UINT64_C(0x690a44c5e0caabf4))
    return 0;
  if (out)
    *out = est;
  return 1;
}
static unsigned r501_ship_row(const gh_game_effects *e, gh_effect_view row)
{
  gh_effect_view est;
  if (!row.bytes || row.size != 0x2f0 || !r501_ship_est(e, &est))
    return 0;
  for (unsigned i = 0; i < 5; i++)
    if (row.bytes == est.bytes + 16 + i * 0x2f0u)
      return i + 1;
  return 0;
}
static int r501_ship_owner_live(const r501_ship_effect_owner *o, const gh_title_player_view *actor)
{
  const gh_scene_mesh_object *mesh = NULL;
  return o && o->meshes && o->scp.bytes == o->meshes->scp.bytes && o->scp.size == o->meshes->scp.size &&
         r501_ship_mesh(o->meshes, o->handle, actor, &mesh) && mesh == o->mesh && mesh->node == o->node &&
         mesh->node_handle == o->node_handle && mesh->allocation.pointer == o->allocation.pointer &&
         mesh->allocation.owner == o->allocation.owner && w(actor->bytes + 0x2fc) == o->actor_serial;
}
static int r501_ship_capture(const gh_effect_create_call *c, r501_ship_effect_owner *out)
{
  const gh_scene_mesh_object *mesh = NULL;
  if (!c || !c->active || c->identity != c || c->request.bank != 1 || c->request.index != 1 ||
      c->request.mode != -1 || c->request.selector != -1 || !c->configuration_r501_ship ||
      !c->configuration_r501_meshes ||
      !r501_ship_mesh(c->configuration_r501_meshes, c->configuration_r501_mesh_handle, c->request.actor,
                      &mesh) ||
      !r501_ship_is_first(c->configuration_r501_meshes, mesh) || (c->config_flags & ~2u) ||
      c->configuration_model || c->configuration_positioned || c->configuration_2fa158 ||
      c->configuration_305e88 || c->configuration_esp10 || c->configuration_nested_group ||
      c->configuration_nested_flags || c->attachment_selector || c->configuration_part4_stun ||
      c->configuration_death_part_zero || c->configuration_held_impact_part_zero ||
      c->configuration_sequence_part_plus_one != 255 || !c->configuration_scale_explicit ||
      c->configuration_nested_scale != 0x3f800000u || c->configuration_positioned_yaw)
    return 0;
  const uint8_t *descriptor = mesh->descriptor.script.bytes + mesh->descriptor.mesh.descriptor_offset;
  for (unsigned i = 0; i < 3; i++) {
    const uint32_t initial = w(descriptor + 0x28 + i * 4);
    if ((initial & 0x7f800000u) == 0x7f800000u ||
        c->configuration_positioned_position[i] != (initial ^ 0x80000000u))
      return 0;
  }
  if (out) {
    *out = (r501_ship_effect_owner){
        .meshes = c->configuration_r501_meshes,
        .mesh = mesh,
        .scp = {c->configuration_r501_meshes->scp.bytes, c->configuration_r501_meshes->scp.size},
        .allocation = mesh->allocation,
        .node = mesh->node,
        .handle = mesh->handle,
        .node_handle = mesh->node_handle,
        .actor_serial = w(c->request.actor->bytes + 0x2fc),
        .config_flags = c->config_flags};
    memcpy(out->offset, c->configuration_positioned_position, 12);
  }
  return 1;
}
static int r501_ship_request(const gh_effect_create_call *c, const gh_effect_create_bindings *b)
{
  return b && !b->model && b->storage.effects && c && c->configuration_r501_ship &&
         c->configuration_r501_meshes && b->work == c->configuration_r501_meshes->work &&
         r501_ship_capture(c, NULL) && r501_ship_est(b->storage.effects, NULL);
}
gh_effect_status gh_effect_create_r501_ship_parts_begin_00306900(gh_effect_create_call *call,
                                                                 const gh_scene_meshes *meshes,
                                                                 uint32_t handle,
                                                                 const gh_title_player_view *actor,
                                                                 const float initial[3])
{
  const gh_scene_mesh_object *mesh = NULL;
  if (!call || !initial || !r501_ship_mesh(meshes, handle, actor, &mesh))
    return GH_EFFECT_ARGUMENT;
  const uint8_t *descriptor = mesh->descriptor.script.bytes + mesh->descriptor.mesh.descriptor_offset;
  if (memcmp(initial, descriptor + 0x28, 12))
    return GH_EFFECT_UNSUPPORTED;
  const gh_effect_create_request request = {
      .bank = 1, .index = 1, .actor = actor, .mode = -1, .selector = -1};
  gh_effect_status status = gh_effect_create_begin(call, &request);
  if (status)
    return status;
  call->configuration_r501_ship = 1;
  call->configuration_r501_meshes = meshes;
  call->configuration_r501_mesh_handle = handle;
  call->configuration_sequence_part_plus_one = 255;
  call->configuration_scale_explicit = 1;
  call->configuration_nested_scale = 0x3f800000u;
  for (unsigned i = 0; i < 3; i++)
    call->configuration_positioned_position[i] = w(descriptor + 0x28 + i * 4) ^ 0x80000000u;
  return r501_ship_capture(call, NULL) ? GH_EFFECT_OK : GH_EFFECT_UNSUPPORTED;
}
int gh_effect_r501_ship_root_emitter_is_bound(const gh_game_effects *e, const gh_effect_emitter_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || v->creator != e ||
      v->creator_identity != e->native->identity || !v->initialized || !v->payload ||
      v->payload_size != 0x260 || !v->actor || v->selector != v->actor || v->model || v->part)
    return 0;
  const uintptr_t begin = (uintptr_t)e->native->emitters, at = (uintptr_t)v->payload;
  if (at < begin || at - begin >= 256u * 0x260u || (at - begin) % 0x260u)
    return 0;
  const unsigned slot = (unsigned)((at - begin) / 0x260u);
  const emitter_metadata *m = e->native->slots + slot;
  const uint8_t *p = v->payload;
  if (!m->associated || !m->initialized || m->quiesced || m->serial != v->serial ||
      m->record != v->record.bytes || m->actor != v->actor || m->selector != v->selector || m->model ||
      m->provider_model || m->first_esp_child != v->first_esp_child ||
      !r501_ship_owner_live(&m->r501_ship, v->actor) || !r501_ship_row(e, v->record) ||
      w(p + 0xf0) != 0x44fd58u || w(p + 0x18c) != 0x10001u || w(p + 0x110) != UINT32_MAX ||
      p[0x1ec] != 254 || w(p + 0x1e0) != 0x3f800000u || w(p + 0x1e8) != m->r501_ship.config_flags ||
      w(p + 0x1b0) || w(p + 0x1b4) || w(p + 0x1b8) || memcmp(p + 0x1c0, m->r501_ship.offset, 12))
    return 0;
  return (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31))) != 0;
}
int gh_effect_r501_ship_esp_is_bound(const gh_game_effects *e, const gh_effect_esp_view *v)
{
  if (!e || !e->native || e->native->owner != e || !v || !v->payload || v->payload_size != 0x400 ||
      v->type || v->creator_identity != e->native->identity)
    return 0;
  const uintptr_t begin = (uintptr_t)e->native->esp, at = (uintptr_t)v->payload;
  if (at < begin || at - begin >= 1024u * 0x400u || (at - begin) % 0x400u)
    return 0;
  const unsigned slot = (unsigned)((at - begin) / 0x400u);
  const esp_metadata *m = e->native->esps + slot;
  if (!m->r501_ship.meshes || !m->associated || m->quiesced || m->serial != v->serial || m->type ||
      m->initialized != v->initialized || !v->actor || v->selector != v->actor || m->actor != v->actor ||
      m->selector != v->selector || m->record.bytes != v->record.bytes ||
      m->record.size != v->record.size || !r501_ship_row(e, v->record) ||
      m->emitter_serial != v->emitter_serial || m->emitter_slot != v->emitter_slot || !m->emitter_serial ||
      m->emitter_slot >= 256 || m->parent_emitter != v->parent_emitter ||
      m->parent_serial != v->parent_serial || m->previous != v->previous || m->next != v->next ||
      !m->target120_known_null || m->heat_model || m->light_part || m->retired_actor.valid ||
      !r501_ship_owner_live(&m->r501_ship, v->actor) ||
      (m->initialized &&
       (w(v->payload + 0xf0) != 0x44fad0u || w(v->payload + 0x23a) != 0x10001u ||
        w(v->payload + 0x10c) != UINT32_MAX || w(v->payload + 0x104) != (m->r501_ship.config_flags & ~8u))))
    return 0;
  if (m->parent_emitter >= 0) {
    gh_effect_emitter_view parent;
    if ((unsigned)m->parent_emitter != m->emitter_slot || m->parent_serial != m->emitter_serial ||
        gh_effect_create_emitter_at(e, m->emitter_slot, &parent) || parent.serial != m->emitter_serial ||
        !gh_effect_r501_ship_root_emitter_is_bound(e, &parent))
      return 0;
  } else if (m->parent_serial || m->previous != -1 || m->next != -1)
    return 0;
  return (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (0x80000000u >> (slot & 31))) != 0;
}
/* State5 resets the effect arena after static-scroll retirement. End only
 * stopped, already-unlinked host borrows; leave original payloads and masks. */
static int r501_ship_attaches(const gh_title_player_view *a, const gh_title_player_view *b,
                              const gh_title_player_view *root)
{
  return (a && a->bytes == root->bytes) || (b && b->bytes == root->bytes);
}
gh_effect_status gh_effect_r501_ship_release_scroll_borrows(gh_game_effects *e,
                                                            const gh_scene_meshes *meshes, uint32_t handle,
                                                            const gh_title_player_view *actor)
{
  if (!e || !meshes || !actor || !actor->bytes || actor->size != 0x360 ||
      (w(actor->bytes + 0x250) & 0xe0000000u) != 0xe0000000u)
    return GH_EFFECT_ARGUMENT;
  if (!e->native)
    return GH_EFFECT_OK;
  if (e->native->owner != e)
    return GH_EFFECT_ARGUMENT;
  struct gh_effect_native *n = e->native;
  unsigned emitters[256], particles[1024], ne = 0, np = 0;
  for (unsigned i = 0; i < 256; i++) {
    const uint32_t mask = 0x80000000u >> (i & 31);
    const unsigned off = (i >> 5) * 4;
    if (!(w(n->emitters + 0x26000 + off) & mask))
      continue;
    const emitter_metadata *m = n->slots + i;
    if (!r501_ship_attaches(m->actor, m->selector, actor))
      continue;
    gh_effect_emitter_view v;
    if (m->r501_ship.meshes != meshes || m->r501_ship.handle != handle ||
        gh_effect_create_emitter_at(e, i, &v) || !gh_effect_r501_ship_root_emitter_is_bound(e, &v) ||
        !(w(v.payload + 0x114) & 0x40000000u) || v.first_esp_child != -1 || w(v.payload + 4) ||
        w(v.payload + 8) || w(v.payload + 0x10))
      return GH_EFFECT_UNSUPPORTED;
    emitters[ne++] = i;
  }
  for (unsigned i = 0; i < 1024; i++) {
    const uint32_t mask = 0x80000000u >> (i & 31);
    const unsigned off = (i >> 5) * 4;
    if (!(w(n->esp + 0x100000 + off) & mask))
      continue;
    const esp_metadata *m = n->esps + i;
    if (!r501_ship_attaches(m->actor, m->selector, actor))
      continue;
    gh_effect_esp_view v;
    if (m->r501_ship.meshes != meshes || m->r501_ship.handle != handle ||
        gh_effect_create_esp_at(e, i, &v) || !v.initialized || !gh_effect_r501_ship_esp_is_bound(e, &v) ||
        !((w(n->esp + 0x100080 + off) | w(n->esp + 0x100100 + off)) & mask) || v.parent_emitter != -1 ||
        v.parent_serial || v.previous != -1 || v.next != -1 || m->trail_pools || m->trail[0].pointer ||
        m->trail[1].pointer || m->trail[2].pointer || m->trail[3].pointer || w(v.payload + 4) ||
        w(v.payload + 8) || w(v.payload + 0xc) || w(v.payload + 0x10) || w(v.payload + 0x114) ||
        w(v.payload + 0x120))
      return GH_EFFECT_UNSUPPORTED;
    particles[np++] = i;
  }
  for (unsigned j = 0; j < ne; j++) {
    emitter_metadata *m = n->slots + emitters[j];
    *m = (emitter_metadata){.serial = m->serial, .associated = 1, .quiesced = 1, .first_esp_child = -1};
  }
  for (unsigned j = 0; j < np; j++) {
    esp_metadata *m = n->esps + particles[j];
    *m = (esp_metadata){.serial = m->serial,
                        .associated = 1,
                        .quiesced = 1,
                        .parent_emitter = -1,
                        .previous = -1,
                        .next = -1};
  }
  return GH_EFFECT_OK;
}

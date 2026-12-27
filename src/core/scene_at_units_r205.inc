/* R205 REL0C58: embedded work9C unit, local ZeroVec/radius2/height2,
 * priority1 attached to the actual stamp10 root, message1002/action14. */
gh_scene_at_status gh_scene_at_add_r205_escape_message_002c2f90(
    gh_scene_at_manager *s, gh_r207_allocation memory, const gh_title_player_view *actor, uint32_t handle,
    void *context, gh_at_parent_matrix parent, gh_at_native_unit *out)
{
  if (!s || !s->ready || !s->native_units || !out || !memory.pointer || !memory.owner || !context ||
      !parent || (actor ? (!actor->bytes || actor->size < 0x1610 || !handle) : handle != 0))
    return GH_AT_ARGUMENT;
  struct gh_scene_at_units *t = s->native_units;
  size_t bytes = 0;
  if (t->room != 0x205 || !t->reference || t->count >= t->capacity ||
      gh_heap_allocation_bytes(t->heap, memory, &bytes) || bytes != 0x9c ||
      (actor && (actor->original_vtable214 != 0x448ca0 || w(actor->bytes + 0x214) != 0x448ca0 ||
                 h(actor->bytes + 0x2fe) != 0x2a3 || w(actor->bytes + 0x564) != 0x2a7 ||
                 h(actor->bytes + 0x640) != 10)))
    return fail(s, 0x2c2f90, 0, GH_AT_UNSUPPORTED);
  uint8_t *p = memory.pointer;
  for (size_t i = 0; i < t->count; i++)
    if (t->nodes[i].view.bytes == p)
      return GH_AT_ARGUMENT;
  memset(p, 0, 0x9c);
  p[4] = p[5] = 1;
  wf(p + 12, 2);
  wf(p + 16, 2);
  static const float xz[] = {-2, -2, -2, 2, 2, 2, 2, -2};
  for (unsigned i = 0; i < 8; i++)
    wf(p + 20 + 4 * i, xz[i]);
  p[0x34] = 3;
  p[0x35] = 4;
  wh(p + 0x36, 0xffff);
  p[0x38] = p[0x39] = 1;
  p[0x3a] = 14;
  p[0x3b] = 8;
  ww(p + 0x48, handle);
  wh(p + 0x4c, 0xffff);
  p[0x54] = 0x31;
  wh(p + 0x5e, 0x1002);
  node *n = &t->nodes[t->count++];
  memset(n, 0, sizeof(*n));
  n->parent_context = handle ? context : NULL;
  n->parent_matrix = handle ? parent : NULL;
  n->view = (gh_at_native_unit){p, 0x9c, (uint32_t)t->count};
  insert(s, n, 1);
  *out = n->view;
  return GH_AT_OK;
}

gh_scene_at_status gh_scene_at_unlink_r205_escape_message_002c2fd8(gh_scene_at_manager *s,
                                                                   gh_at_native_unit u)
{
  if (!s || !s->native_units || s->native_units->room != 0x205 || !own(s, u) || u.bytes[0x35] != 4 ||
      h(u.bytes + 0x5e) != 0x1002 || u.bytes[0x39] != 1 || u.bytes[0x3a] != 14)
    return GH_AT_ARGUMENT;
  node *n = resolve(s->native_units, u.handle);
  if (!n->linked)
    return GH_AT_OK;
  gh_at_link *link = &s->heads[1];
  size_t visited = 0;
  while (link->kind == GH_AT_LINK_UNIT) {
    if (++visited > s->native_units->count)
      return GH_AT_BOUNDS;
    node *current = resolve(s->native_units, link->index);
    if (!current || !current->linked)
      return GH_AT_BOUNDS;
    if (current == n) {
      *link = n->next;
      n->linked = 0;
      n->next = (gh_at_link){GH_AT_LINK_END, 0};
      return GH_AT_OK;
    }
    link = &current->next;
  }
  return GH_AT_BOUNDS;
}

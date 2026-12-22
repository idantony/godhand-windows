/* Captured only after the existing environment_hit debit, following the
 * separately certified #4 Give2E -> #3 OM361/6C contact. */
static void r702_armed_body_capture(gh_enemy_actor *a, const gh_title_player_view *source)
{
  const gh_enemy_entry *sender = registered_body_sender(&a->entry, source);
  if (!sender)
    return;
  const uint8_t *p = a->entry.object.view.bytes;
  a->r702_armed_body.resource = a->entry.resource.source;
  a->r702_armed_body.sender_handle = sender->handle;
  a->r702_armed_body.before = word(p + 0x17ac);
  a->r702_armed_body.power = word(p + 0x17b4);
  a->r702_armed_body.ledger_a = word(p + 0x17a4);
  a->r702_armed_body.ledger_b = word(p + 0x17a8);
  a->r702_armed_body.valid = 1;
}
int gh_enemy_r702_armed_body_retained(const gh_enemy_actor *a)
{
  if (!a || a->stage != 13 || !a->r702_armed_body.valid || !a->r702_armed_body.sender_handle ||
      !gh_r702_armed_binding(&a->motion.motion.b) ||
      a->motion.motion.b.model != &a->entry.initialize.model.model)
    return 0;
  const gh_object_view *r = &a->entry.resource;
  const gh_object_source_witness *x = &a->r702_armed_body.resource, *y = &r->source;
  const uint8_t *p = a->entry.object.view.bytes;
  return x->owner && x->owner == y->owner && x->owner_identity == y->owner_identity &&
         x->generation == y->generation && x->bytes == y->bytes && x->size == y->size &&
         x->kind == y->kind && !gh_game_objects_validate_source(x->owner, x, r->bytes, r->file_extent) &&
         !half(p + 0x54a) && a->r702_armed_body.before > 0 && a->r702_armed_body.before <= 10 &&
         a->r702_armed_body.before <= half(p + 0x548) && a->r702_armed_body.power == 10 &&
         word(p + 0x17ac) == a->r702_armed_body.before && word(p + 0x17b4) == 10 &&
         word(p + 0x17a4) == a->r702_armed_body.ledger_a && word(p + 0x17a4) >= 10 &&
         word(p + 0x17a8) == a->r702_armed_body.ledger_b && word(p + 0x17a8) >= 10;
}

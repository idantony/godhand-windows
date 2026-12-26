/* The actor keeps its own Give2E receipt when the frame-local Move
 * ends. The sender may already have retired when the drop is issued. */
static void capture_collateral_hit(gh_enemy_actor *a, uint32_t handle)
{
  const uint8_t *p = a->entry.object.view.bytes;
  a->r702_body_hit.resource = a->entry.resource.source;
  a->r702_body_hit.sender_handle = handle;
  a->r702_body_hit.before = word(p + 0x17ac);
  a->r702_body_hit.power = word(p + 0x17b4);
  a->r702_body_hit.ledger_a = word(p + 0x17a4);
  a->r702_body_hit.ledger_b = word(p + 0x17a8);
  a->r702_body_hit.valid = 1;
}
static void r702_body_capture(gh_enemy_actor *a, const gh_title_player_view *source)
{
  const gh_enemy_entry *sender = registered_body_sender(&a->entry, source);
  if (!sender)
    return;
  capture_collateral_hit(a,sender->handle);
}
int gh_enemy_r702_body_retained(const gh_enemy_actor *a)
{
  if (!a || a->stage != 13 || !a->r702_body_hit.valid || !a->r702_body_hit.sender_handle ||
      (!gh_r702_native_binding(&a->motion.motion.b)&&!gh_r802_take19_binding(&a->motion.motion.b)&&
       !gh_r803_native_take19_binding(&a->motion.motion.b)&&!gh_r803_em1c_take19_binding(&a->motion.motion.b)&&
       !gh_r501_em17_resource(&a->motion.motion.b)&&!gh_r600_reinforcement_resource(&a->motion.motion.b)) ||
      a->motion.motion.b.model != &a->entry.initialize.model.model)
    return 0;
  const gh_object_view *r = &a->entry.resource;
  const gh_object_source_witness *x = &a->r702_body_hit.resource, *y = &r->source;
  const uint8_t *p = a->entry.object.view.bytes;
  return x->owner && x->owner == y->owner && x->owner_identity == y->owner_identity &&
         x->generation == y->generation && x->bytes == y->bytes && x->size == y->size &&
         x->kind == y->kind && !gh_game_objects_validate_source(x->owner, x, r->bytes, r->file_extent) &&
         !half(p + 0x54a) && a->r702_body_hit.before > 0 && a->r702_body_hit.before <= 10 &&
         a->r702_body_hit.before <= half(p + 0x548) && a->r702_body_hit.power == 10 &&
         word(p + 0x17ac) == a->r702_body_hit.before && word(p + 0x17b4) == 10 &&
         word(p + 0x17a4) == a->r702_body_hit.ledger_a && word(p + 0x17a4) >= 10 &&
         word(p + 0x17a8) == a->r702_body_hit.ledger_b && word(p + 0x17a8) >= 10;
}
int gh_enemy_r702_armed_body_retained(const gh_enemy_actor *a)
{
  return gh_enemy_r702_body_retained(a) && gh_r702_armed_binding(&a->motion.motion.b);
}

/*2501C4's real EM26 Give5/2E/10 can strike another native EM76 MD.
 *Capture the receiver's paid ledger before the sender changes or retires. */
/* Physical EM76 retains each native MD occurrence independently. An
 * EM0D counter is still a genuine cEm00 receiver for the live Give5 body. */
static int r700_body_receiver_resource(const gh_actor_motion_bindings *b)
{
  return gh_r700_live_recoil19(b);
}
static int r700_collateral_retained(const gh_enemy_actor *a,unsigned expected_power)
{
  if (!a || a->stage != 13 || !a->r702_body_hit.valid || !a->r702_body_hit.sender_handle ||
      !r700_body_receiver_resource(&a->motion.motion.b)||a->motion.motion.b.model!=&a->entry.initialize.model.model)
    return 0;
  const gh_object_view *r = &a->entry.resource;
  const gh_object_source_witness *x = &a->r702_body_hit.resource, *y = &r->source;
  const uint8_t *p = a->entry.object.view.bytes;
  const unsigned before = a->r702_body_hit.before, power = a->r702_body_hit.power;
  return x->owner && x->owner == y->owner && x->owner_identity == y->owner_identity &&
         x->generation == y->generation && x->bytes == y->bytes && x->size == y->size &&
         x->kind == y->kind && !gh_game_objects_validate_source(x->owner, x, r->bytes, r->file_extent) &&
         power == expected_power && before > 0 && before <= half(p + 0x548) &&
         half(p + 0x54a) == (before > power ? before - power : 0) && word(p + 0x17ac) == before &&
         word(p + 0x17b4) == power && word(p + 0x17a4) == a->r702_body_hit.ledger_a &&
         word(p + 0x17a8) == a->r702_body_hit.ledger_b && a->r702_body_hit.ledger_a >= power &&
         a->r702_body_hit.ledger_b >= power;
}
int gh_enemy_r700_wave_body_retained(const gh_enemy_actor *a)
{
  return r700_collateral_retained(a, 10);
}
int gh_enemy_r700_grenade_retained(const gh_enemy_actor *a)
{
  /*20F is a distinct native EM76/MD3 receiver of the same Give30.
   *Keep the original50-point debit and captured OM handle/resource epoch;
   *its own airborne directory is selected by254450, never EM24's1710. */
  return r700_collateral_retained(a, 50) &&
         (gh_r700_em24_recovery_binding(&a->motion.motion.b) ||
          (a->entry.request.dependency_kind == 0x20f && !a->entry.request.dependency_flags &&
           gh_r700_wave_resource(&a->motion.motion.b)));
}
static int r700_wave_falling_body_take(const gh_enemy_actor *a, const gh_hitarea_object *body,
                                       const gh_title_player_view *source)
{
  if (!a || a->stage != 13 || !source || body != &a->hitareas.units[0] || !a->hitareas.created[0] ||
      !body->bytes || body->size < 0x64 || body->fallback || body->group != 2 ||
      body->state != a->entry.b.init || word(body->bytes + 0x40) != UINT32_MAX ||
      word(body->bytes + 0x44) != 0x002e0000u || word(body->bytes + 0x4c) != 10 ||
      word(body->bytes + 0x60) != 3 || !r700_body_receiver_resource(&a->motion.motion.b)||!owned_reaction_invocation(a))return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *published = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &a->entry.object.view ||
      gh_hitarea_object_last_hit_actor(body, &published) || published != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(&a->entry, source);
  if (!sender || sender == &a->entry || sender->b.init != a->entry.b.init)
    return 0;
  /* A later genuine sender can touch during the original cooldown.
  *The old paid receipt authenticates only its own sender; otherwise prove
  *the new live Give below and let20A340 test the actual cooldown. */
  if (gh_enemy_r700_wave_body_retained(a) && sender->handle == a->r702_body_hit.sender_handle)
    return 1;
  const gh_actor_model *model = &sender->initialize.model.model;
  const gh_actor_motion *m = model->motion_owner;
  const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
  if (!m || from->stage != 13 || m != &from->motion.motion || !gh_r700_live_recoil19(&m->b) ||
      !gh_enemy_late_boss_19_retained(from, from->late19.source) || !gh_r702_19_bound_recoil(m) ||
      half(source->bytes + 0x2f4) != 0x301 || source->bytes[0x2f6] < 1 || source->bytes[0x2f6] > 2 ||
      source->bytes[0x2f7] || !from->hitareas.created[5])
    return 0;
  const gh_hitarea_object *give = &from->hitareas.units[5];
  gh_title_player_view *giver = NULL;
  return give->bytes && give->size >= 0x50 && !give->fallback && give->group == 1 &&
         give->state == body->state && !gh_hitarea_object_actor(give, &giver) && giver == source &&
         word(give->bytes + 0x40) == UINT32_MAX && word(give->bytes + 0x44) == 0x002e0000u &&
         word(give->bytes + 0x4c) == 10;
}

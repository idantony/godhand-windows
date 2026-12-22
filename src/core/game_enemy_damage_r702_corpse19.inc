#include "game_actor_motion_r702_lethal19_death.h"
static int r702_corpse19_owner(const gh_enemy_actor *a)
{
  if (!a || a->stage != 13 || !a->entry.object.view.bytes || a->entry.object.view.size < 0x1978 ||
      !gh_r702_em24_binding(&a->motion.motion.b) ||
      a->motion.motion.b.model != &a->entry.initialize.model.model ||
      half(a->entry.object.view.bytes + 0x640) != 8)
    return 0;
  return !half(a->entry.object.view.bytes + 0x54a);
}
/* The first lethal receipt and its resource generation are independent of
 * this second hit's original17AC=0 accounting. Old assertions stay intact. */
int gh_enemy_r702_corpse19_retained(const gh_enemy_actor *a, const gh_title_player_view *player)
{
  if (!r702_corpse19_owner(a) || !player || !player->bytes || player->size < 0x15f8 ||
      player->original_vtable214 != 0x41d220 || (word(player->bytes + 0x2fc) >> 16) != 0x100 ||
      !a->late19.valid || a->late19.source != player || a->late19.source_bytes != player->bytes ||
      !a->late19.before || a->late19.before > a->late19.power || a->late19.power != 10 ||
      !a->r702_corpse19.stage || a->r702_corpse19.stage > 2)
    return 0;
  const gh_enemy_entry *e = &a->entry;
  const gh_object_source_witness *x = &a->late19.resource, *y = &e->resource.source;
  const uint8_t *p = e->object.view.bytes;
  return gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) && x->owner &&
         x->owner == y->owner && x->owner_identity == y->owner_identity && x->generation == y->generation &&
         x->bytes == y->bytes && x->size == y->size && x->kind == y->kind &&
         !gh_game_objects_validate_source(x->owner, x, e->resource.bytes, e->resource.file_extent) &&
         a->late19.before <= half(p + 0x548) && !word(p + 0x17ac) && word(p + 0x17b4) == 10 &&
         a->r702_corpse19.ledger_a >= 10 && a->r702_corpse19.ledger_b >= 10 &&
         word(p + 0x17a4) == a->r702_corpse19.ledger_a + 10u &&
         word(p + 0x17a8) == a->r702_corpse19.ledger_b + 10u;
}
static int r702_corpse19_packet(const gh_enemy_actor *a, const gh_title_player_view *player)
{
  if (!r702_corpse19_owner(a) || !player || !player->bytes || player->size < 0x15f8)
    return 0;
  const gh_hitarea_object *b = &a->hitareas.units[0];
  return registered_player_take(a, b, player, 0x21e) && word(player->bytes + 0x5e8) == 37 &&
         half(b->bytes + 0x46) == 0x19 && half(b->bytes + 0x44) == 10 && word(b->bytes + 0x4c) == 10;
}
static int r702_corpse19_post(const gh_enemy_actor *a, const gh_title_player_view *player)
{
  if (!r702_corpse19_packet(a, player) || !gh_enemy_r702_corpse19_retained(a, player) ||
      a->r702_corpse19.stage != 2)
    return 0;
  const uint8_t *p = a->entry.object.view.bytes;
  return word(p + 0x2f4) == 0x1301u && half(p + 0x17ca) == 10 && word(p + 0x54c) == 0x40400000u;
}
static gh_actor_motion_status r702_corpse19_take(gh_enemy202_hit_call *c, gh_enemy_actor *a,
                                                 const gh_title_player_view *player, unsigned rank,
                                                 uint32_t *frontier)
{
  if (rank != 1 || !r702_corpse19_packet(a, player))
    return stop(frontier, 0x20a178);
  uint8_t *p = a->entry.object.view.bytes;
  const gh_actor_motion *m = &a->motion.motion;
  if (c->phase == 5)
    return c->reacted && c->effect == 0x19 && r702_corpse19_post(a, player) ? GH_ACTOR_MOTION_OK
                                                                            : stop(frontier, 0x20a178);
  if (!c->phase) {
    if (isfinite(number(p + 0x54c)) && number(p + 0x54c) > 0)
      return GH_ACTOR_MOTION_OK;
    uint16_t count = 0, flags = 0;
    const uint8_t *records = gh_twin_sample_intervals(m, p, 1, &count, &flags);
    if (c->reacted || a->r702_corpse19.stage || word(p + 0x2f4) != 0x10102u || half(p + 0x3ac) != 8 ||
        !gh_enemy_late_boss_19_retained(a, player) || !gh_r702_19_bound_death(m) ||
        !owned_reaction_invocation(a) || !records || !isfinite(m->sequence_time) ||
        !isfinite(m->sequence_window) || m->sequence_window < 0 || flags != 8 ||
        gh_actor_sequence_interval_mask(records, count, m->sequence_time, m->sequence_window) != flags ||
        (word(p + 0x16d0) & 0x846020u) || (word(p + 0x16d4) & 0x04140040u) ||
        !isfinite(number(p + 0x54c)) || number(p + 0x54c) > 0 || !isfinite(number(p + 0x770)) ||
        number(p + 0x770) > 0 || !isfinite(number(p + 0x1734)) || number(p + 0x1734) > 0 ||
        !isfinite(number(p + 0x1740)) || number(p + 0x1740) > 0 || !isfinite(number(p + 0x17cc)) ||
        number(p + 0x17cc) > 0)
      return stop(frontier, 0x20a394);
    /*20A498 passes0 Heat for HP0. Preserve the real service call. */
    uint32_t heat_pc = 0;
    const gh_init_status heat_status = gh_game_heat_gain_parameters_002a9978(
        a->entry.b.init, a->entry.b.work, a->entry.b.save, 0, 0.0f, NULL, &heat_pc);
    if (heat_status)
      return stop(frontier, heat_pc ? heat_pc : 0x2a9978);
    gh_actor_motion_status status = GH_ACTOR_MOTION_OK;
    /* Preview the real power backend before publishing the raw savedHP0. */
    int32_t damage = 0;
    status = prospective_player_power_0028fb88(p, player, a->entry.b.init, 10, 0, &damage, frontier);
    if (status)
      return status;
    a->r702_corpse19.ledger_a = word(p + 0x17a4);
    a->r702_corpse19.ledger_b = word(p + 0x17a8);
    put_half(p + 0x17ca, 10);
    put(p + 0x17ac, 0);
    status = take_player_power_0028fb88(p, player, a->entry.b.init, 10, 0, frontier);
    if (status)
      return status;
    put(p + 0x17a4, a->r702_corpse19.ledger_a + 10u);
    put(p + 0x17a8, a->r702_corpse19.ledger_b + 10u);
    put(p + 0x17b4, 10);
    put(p + 0x1940, 0xbd4ccccdu);
    put(p + 0x54c, 0x40400000u);
    put(p + 0x16dc, 0);
    a->r702_corpse19.stage = 1;
    c->effect = 0x19;
    c->phase = 60;
  }
  if (c->phase != 60 || c->reacted || c->effect != 0x19 || word(p + 0x2f4) != 0x10102u ||
      half(p + 0x3ac) != 8 || !gh_enemy_r702_corpse19_retained(a, player) || a->r702_corpse19.stage != 1)
    return stop(frontier, 0x20b644);
  /*430FB0[224-204] ->20B644: exactly one draw, even though savedHP0
  * makes the20B6A4 refund impossible. Rank1 has no second draw. */
  uint32_t draw;
  if (gh_game_mt_next_0030f348(&a->entry.b.init->random, &draw))
    return stop(frontier, 0x31cfe0);
  a->r702_corpse19.counter_draw = draw;
  a->r702_corpse19.stage = 2;
  /*4311A0[19-1] ->20B778, HP0 ->20B784 ->20CA90. */
  put(p + 0x2f4, 0x1301u);
  c->reacted = 1;
  c->phase = 5;
  return GH_ACTOR_MOTION_OK;
}

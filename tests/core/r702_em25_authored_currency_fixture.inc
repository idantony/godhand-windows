/* Selected-drop query component, not a modeled combat replay: retain the
 * actual stamp10 EMS/model/resource, open each original native death pair,
 * and establish the two controlled, already-released producer checkpoints. */
static void verify_r702_em25_authored_currency(gh_enemy_actor *a)
{
  gh_enemy_entry *e = &a->entry;
  uint8_t *p = e->object.view.bytes;
  C(e->b.work->room == 0x702 && e->request.entry_number == 10 && word(p + 0x564) == 0x24d);
  gh_enemy_actor *old = malloc(sizeof(*old));
  uint8_t *raw = malloc(e->object.view.size);
  C(old && raw);
  *old = *a;
  memcpy(raw, p, e->object.view.size);
  gh_game_title_player player = {0};
  int present = 0;
  C(!gh_game_player_construct_00312f00(&player, e->b.pools, e->b.work, &present) && present);
  /* The constructor installs the real player vtable but leaves the runtime
   * kind unset. This component supplies the initialized PL100 identity used
   * by the retained-source query, not an active combat input packet. */
  put(player.view.bytes + 0x2fc, 0x01000000u);
  const gh_game_mt random = e->b.init->random;
  for (unsigned trial = 0; trial < 4; trial++) {
    *a = *old;
    e = &a->entry;
    p = e->object.view.bytes;
    memcpy(p, raw, e->object.view.size);
    gh_actor_motion *m = &a->motion.motion;
    const gh_actor_motion_bindings bindings = m->b;
    const int body = trial >= 2;
    const unsigned row = (body ? 0x1338u : 0x1390u) + 8u * (trial & 1u);
    /* Currency itself is a controlled input to this read-only query. The
   * constructor's real exchange flags and native TXE24D remain unchanged. */
    e->exchange_item = 0x3c3;
    put(p + 0x560, 0x3c3);
    p[0x54a] = p[0x54b] = 0;
    put(p + 0x17ac, 1);
    put(p + 0x17b4, 10);
    put(p + 0x17a4, 10);
    put(p + 0x17a8, 10);
    p[0x17c3] = 0;
    memset(&a->late19, 0, sizeof(a->late19));
    memset(&a->r702_body_hit, 0, sizeof(a->r702_body_hit));
    if (body) {
      /* Immutable producer snapshot: its sender may have retired already. */
      a->r702_body_hit.resource = e->resource.source;
      a->r702_body_hit.sender_handle = 1;
      a->r702_body_hit.before = 1;
      a->r702_body_hit.power = 10;
      a->r702_body_hit.ledger_a = a->r702_body_hit.ledger_b = 10;
      a->r702_body_hit.valid = 1;
    } else {
      a->late19.source = &player.view;
      a->late19.source_bytes = player.view.bytes;
      a->late19.resource = e->resource.source;
      a->late19.before = 1;
      a->late19.power = 10;
      a->late19.valid = 1;
    }
    put(p + 0x2f4, body ? 2u : 0x102u);
    *m = (gh_actor_motion){0};
    C(!gh_actor_motion_begin_parameters_002a8578(m, &bindings, word(e->resource.bytes + row),
                                                 word(e->resource.bytes + row + 4), 0, 5, 0) &&
      m->motion.frames && !(m->motion.flags & 1u));
    /* The query consumes the completed terminal checkpoint, rather than
   * exercising unrelated SEQ sound/FX consumers in this small regression. */
    const float terminal = (float)(m->motion.frames - 1);
    memcpy(p + 0x430, &terminal, 4);
    p[0x436] = 1;
    gh_actor_motion_call release = {0};
    C(!gh_actor_motion_call_open_release_002a84a8(&release, m, m->b.effect, m->b.context) &&
      !gh_actor_motion_call_release_step_002a84a8(&release) && release.complete &&
      !m->original_call.complete);
    put(p + 0x2f4, 0x202u);
    put(p + 0x16d4, (word(p + 0x16d4) & ~0x101000u) | 2u);
    p[0x531] = 0xff;
    p[0x62c] |= 4;
    gh_enemy202_move move = {.enemy = a,
                             .player = &player.view,
                             .stage = 8,
                             .dispatch_pc = 0x25e600,
                             .pending_ai_pc = 0x25f1f0,
                             .death_phase = 1,
                             .death_fade_phase = 16,
                             .death_item = 0x3c3,
                             .wait_resource = e->resource.source};
    move.runtime.entry = e;
    move.runtime.motion = m;
    move.runtime.timers = &a->timers;
    move.runtime.bindings = &a->b;
    move.runtime.nodes = &a->nodes;
    move.runtime.hitareas = &a->hitareas;
    /* Fail at the missing producer checkpoint rather than at the final
     * compound query if this focused fixture ever drifts again. */
    C(body ? gh_enemy_r702_body_retained(a) : gh_enemy_late_boss_19_retained(a, &player.view));
    C(gh_enemy_r702_take19_selected_drop(&move, a, 0x3c3));
    if (!body) {
      move.player = NULL;
      C(!gh_enemy_r702_take19_selected_drop(&move, a, 0x3c3));
      move.player = &player.view;
      put(player.view.bytes + 0x2fc, 0);
      C(!gh_enemy_r702_take19_selected_drop(&move, a, 0x3c3));
      put(player.view.bytes + 0x2fc, 0x01000000u);
    }
    /* Denials must retain the source/path distinction and exact item/owner. */
    C(!gh_enemy_r702_take19_selected_drop(&move, a, 0x3c4));
    e->exchange_item = 0x9c1;
    C(!gh_enemy_r702_take19_selected_drop(&move, a, 0x3c3));
    e->exchange_item = 0x3c3;
    e->resource.source.generation++;
    C(!gh_enemy_r702_take19_selected_drop(&move, a, 0x3c3));
    e->resource.source.generation--;
    const size_t seq = m->sequence_offset;
    m->sequence_offset++;
    C(!gh_enemy_r702_take19_selected_drop(&move, a, 0x3c3));
    m->sequence_offset = seq;
    if (body)
      a->r702_body_hit.valid = 0;
    else
      a->late19.valid = 0;
    C(!gh_enemy_r702_take19_selected_drop(&move, a, 0x3c3));
    if (body)
      a->r702_body_hit.valid = 1;
    else
      a->late19.valid = 1;
    C(gh_enemy_r702_take19_selected_drop(&move, a, 0x3c3) &&
      !memcmp(&random, &e->b.init->random, sizeof(random)));
  }
  *a = *old;
  memcpy(a->entry.object.view.bytes, raw, a->entry.object.view.size);
  C(!gh_game_title_player_release(&player));
  free(raw);
  free(old);
}

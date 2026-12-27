/* Original runtime export CannonGameMode__4pl00Ui ->0010BCC0.
 * Include after room_soft_end_clear and the gh_game_services definition.
 * This entry does not advance the cannon controller, synthesize a shot,
 * acknowledge a target, or manufacture any minigame completion signal. */
static int room_r301_cannon_player(gh_game_services *s, unsigned enable, uint32_t *pc)
{
  if (!pc)
    return 1;
  *pc = 0;
  if (!s || !s->b.work || s->b.work->room != 0x301 || !s->module.bound || s->module.room != 0x301 ||
      !s->title_player.ready || !s->player_factory.complete || !s->player_factory.handle ||
      s->player_factory.b.player != &s->title_player || s->player_factory.b.pools != &s->pools ||
      s->player_factory.b.work != s->b.work) {
    *pc = 0x10bcc0;
    return 1;
  }
  const gh_title_player_view *registered = NULL;
  if (gh_game_player_factory_scalar_view(&s->player_factory, s->player_factory.handle, &registered) ||
      registered != &s->title_player.view || !registered->bytes ||
      registered->size != GH_TITLE_PLAYER_BYTES || registered->original_vtable214 != 0x41d220 ||
      registered->original_kind4ac != 0x41b800 || u32(registered->bytes + 0x214) != 0x41d220 ||
      u32(registered->bytes + 0x4ac) != 0x41b800 || (u32(registered->bytes + 0x2fc) >> 16) != 0x100 ||
      !s->player_model.ready || s->player_model.native_identity != &s->player_model ||
      s->player_model.work != s->b.work || s->player_model.pools != &s->pools ||
      s->player_model.root.bytes != registered->bytes ||
      s->player_model.root.alias_f0 != registered->alias_f0 ||
      s->player_model.motion_owner != &s->player_motion) {
    *pc = 0x10bcc0;
    return 1;
  }
  if (enable) {
    /* 10BCCC..10BCEC. Original tests nonzero, not enable==1. */
    uint8_t *p = s->title_player.view.bytes;
    p[0x2f4] = 6;
    w32(p + 0x54c, 0x40a00000u);
    p[0x2f7] = p[0x2f5] = p[0x2f6] = 0;
    return 0;
  }
  /* 10BCF0 calls12C418. Reuse the real abort/normal own-C1 open, sample,
  * hierarchy and camera restoration transaction, including its frontier.
  * Do not replace it with clearing the four mode bytes. */
  if (room_soft_end_clear(s, &s->title_player.view, pc)) {
    if (!*pc)
      *pc = 0x12c418;
    return 1;
  }
  return 0;
}

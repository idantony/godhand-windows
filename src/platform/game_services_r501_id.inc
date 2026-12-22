/* R501 REL3C4..474: original idSt5Cannon bank18 and Base at Work+2F0.
 * Pointer-bearing Base state lives in this one native companion, not raw
 * guest pointer tokens. The immutable IDD remains owned until Base release. */
static uint32_t room_r501_id_random(void *context)
{
  uint32_t value = 0;
  (void)gh_game_mt_next_0030f348(context, &value);
  return value;
}
static int room_r501_cannon_id(gh_game_services *s, uint32_t *pc)
{
  static const char *const paths[] = {"id/idSt5Cannon.idd",
                                      "id/local/US/idSt5Cannon_US.idd",
                                      "id/local/EN/idSt5Cannon_EN.idd",
                                      "id/local/FR/idSt5Cannon_FR.idd",
                                      "id/local/GE/idSt5Cannon_GE.idd",
                                      "id/local/IT/idSt5Cannon_IT.idd",
                                      "id/local/SP/idSt5Cannon_SP.idd"};
  if (!s || !pc || !s->b.work || s->b.work->room != 0x501 || !s->r501_work.pointer || !s->b.id ||
      !s->b.runtime || !*s->b.runtime || !s->b.init || !s->b.assets || !s->b.assets->dvd ||
      !s->b.assets->dvd->disc || !s->b.assets->heap) {
    if (pc)
      *pc = 0x3c4;
    return 1;
  }
  *pc = 0;
  gh_dvd_jobs *dvd = s->b.assets->dvd;
  if (!s->r501_cannon_id_stage) {
    if (s->r501_cannon_idd.pointer || s->b.id->pair[0x18].bound) {
      *pc = 0x2accf8;
      return 1;
    }
    ((uint8_t *)s->r501_work.pointer)[0x38c] = 0;
    w32((uint8_t *)s->r501_work.pointer + 0x394, 0);
    w32((uint8_t *)s->b.work + 0x5ec, u32((uint8_t *)s->b.work + 0x5ec) | 0xc0000000u);
    size_t index;
    const unsigned language = (unsigned)s->b.work->language;
    const char *path = paths[language < 7 ? language : 0];
    gh_disc_error found = gh_disc_find(dvd->disc, path, &index);
    if (found == GH_DISC_NOT_FOUND && path != paths[0]) {
      path = paths[0];
      found = gh_disc_find(dvd->disc, path, &index);
    }
    if (found) {
      *pc = 0x2acfa8;
      return 1;
    }
    gh_disc_entry entry;
    if (gh_disc_entry_at(dvd->disc, index, &entry) || entry.size > SIZE_MAX) {
      *pc = 0x200cb0;
      return 1;
    }
    gh_id_base_clear_002a9df8(&s->r501_cannon_base);
    s->r501_cannon_id_bytes = (size_t)entry.size;
    s->r501_cannon_id_job =
        gh_dvd_read_alloc(dvd, path, &s->r501_cannon_idd, s->b.assets->heap, 0, 0, 0, 0);
    if (!s->r501_cannon_id_job) {
      *pc = 0x200cb0;
      return 1;
    }
    s->r501_cannon_id_stage = 1;
  }
  if (s->r501_cannon_id_stage == 1) {
    while (gh_dvd_check(dvd, s->r501_cannon_id_job))
      if (gh_dvd_pump(dvd) != GH_DVD_OK) {
        *pc = 0x201160;
        return 1;
      }
    if (dvd->failed_id == s->r501_cannon_id_job || !s->r501_cannon_idd.pointer) {
      *pc = 0x201160;
      return 1;
    }
    s->r501_cannon_id_stage = 2;
  }
  if (s->r501_cannon_id_stage == 2) {
    if (s->b.id->pair[0x18].bound) {
      *pc = 0x2accf8;
      return 1;
    }
    const gh_bundle_entry image = {.bytes = s->r501_cannon_idd.pointer, .size = s->r501_cannon_id_bytes};
    if (gh_id_set_data_002accf8(s->b.id, 0x18, &image)) {
      *pc = 0x2accf8;
      return 1;
    }
    s->r501_cannon_pair = s->b.id->pair[0x18];
    s->r501_cannon_pair_bound = 1;
    s->r501_cannon_id_stage = 3;
  }
  if (s->r501_cannon_id_stage >= 3) {
    const gh_id_pair *bound = &s->b.id->pair[0x18], *owner = &s->r501_cannon_pair;
    if (!s->r501_cannon_pair_bound || !bound->bound || bound->data.bytes != owner->data.bytes ||
        bound->data.size != owner->data.size || bound->texture_data.bytes != owner->texture_data.bytes ||
        bound->texture_data.size != owner->texture_data.size) {
      *pc = 0x2accf8;
      return 1;
    }
  }
  if (s->r501_cannon_id_stage == 3) {
    if (s->r501_cannon_base.entries || s->r501_cannon_base.owns_run) {
      /* A genuinely unsupported partial Initialize retains its real run and
    * first dependency; never allocate twice or reroll its source records. */
      *pc = s->r501_cannon_base.first_unported ? s->r501_cannon_base.first_unported : 0x2a9ea0;
      return 1;
    }
    int original = 0;
    gh_id_error status = gh_id_base_initialize_002a9ea0(*s->b.runtime, &s->r501_cannon_base, 0x18, 0,
                                                        room_r501_id_random, &s->b.init->random, &original);
    if (status || original != 1) {
      *pc = s->r501_cannon_base.first_unported ? s->r501_cannon_base.first_unported : 0x2a9ea0;
      return 1;
    }
    s->r501_cannon_id_stage = 4;
  }
  if (s->r501_cannon_id_stage == 4) {
    if (gh_id_base_restart_anim(&s->r501_cannon_base, room_r501_id_random, &s->b.init->random)) {
      *pc = s->r501_cannon_base.first_unported ? s->r501_cannon_base.first_unported : 0x2abbe8;
      return 1;
    }
    s->r501_cannon_id_stage = 5;
  }
  return 0;
}

/* R301 REL4238..49EC: one original bank17 Base and six CustomIDWork owners.
 * Packed source/texture views remain borrowed until Base release/compaction. */
static int room_r301_cannon_id_live(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc || !s->b.work || s->b.work->room != 0x301 || !s->r301_cannon.constructed || !s->b.id ||
      !s->b.runtime || !*s->b.runtime || s->r301_cannon_id.stage != 5 || !s->r301_cannon.id.entries ||
      !s->r301_cannon.id.owns_run) {
    if (pc)
      *pc = 0x4238;
    return 0;
  }
  const gh_id_pair *a = &s->b.id->pair[0x17], *b = &s->r301_cannon_id.pair;
  if (!a->bound || a->data.bytes != b->data.bytes || a->data.size != b->data.size ||
      a->texture_data.bytes != b->texture_data.bytes || a->texture_data.size != b->texture_data.size) {
    *pc = 0x2accf8;
    return 0;
  }
  return 1;
}
int room_r301_cannon_id_4428(gh_game_services *s, unsigned index, unsigned value, uint32_t *pc)
{
  if (!room_r301_cannon_id_live(s, pc))
    return 1;
  if (index > 6 || value > 1) {
    *pc = 0x4428;
    return 1;
  }
  for (unsigned i = index == 6 ? 0 : index; i < (index == 6 ? 6 : index + 1); i++) {
    gh_id_entry *e = s->r301_cannon.custom[i].entry;
    if (!e) {
      *pc = 0x2aa410;
      return 1;
    }
    if (value)
      e->flags &= ~UINT32_C(0x20000000);
    else
      e->flags |= UINT32_C(0x20000000);
  }
  *pc = 0;
  return 0;
}
int room_r301_cannon_id_4238(gh_game_services *s, uint32_t *pc)
{
  static const char *const paths[] = {"id/idst3cannon.idd",
                                      "id/local/US/idst3cannon_US.idd",
                                      "id/local/EN/idst3cannon_EN.idd",
                                      "id/local/FR/idst3cannon_FR.idd",
                                      "id/local/GE/idst3cannon_GE.idd",
                                      "id/local/IT/idst3cannon_IT.idd",
                                      "id/local/SP/idst3cannon_SP.idd"};
  if (!s || !pc || !s->b.work || s->b.work->room != 0x301 || !s->r301_cannon.constructed || !s->b.assets ||
      !s->b.assets->dvd || !s->b.assets->heap || !s->b.init || !s->b.id || !s->b.runtime ||
      !*s->b.runtime) {
    if (pc)
      *pc = 0x4238;
    return 1;
  }
  gh_dvd_jobs *dvd = s->b.assets->dvd;
  if (!s->r301_cannon_id.stage) {
    if (s->b.id->pair[0x17].bound || s->r301_cannon.id.owns_run) {
      *pc = 0x2accf8;
      return 1;
    }
    const unsigned language = (unsigned)s->b.work->language;
    if (language >= sizeof(paths) / sizeof(paths[0])) {
      *pc = 0x2acfa8;
      return 1;
    }
    size_t index;
    gh_disc_entry file;
    if (gh_disc_find(dvd->disc, paths[language], &index) || gh_disc_entry_at(dvd->disc, index, &file) ||
        file.size > SIZE_MAX) {
      *pc = 0x2acfa8;
      return 1;
    }
    s->r301_cannon_id.image.size = (size_t)file.size;
    s->r301_cannon_id.job = gh_dvd_read_alloc(dvd, paths[language], &s->r301_cannon_id.allocation,
                                              s->b.assets->heap, 0, 0, 0, 0);
    if (!s->r301_cannon_id.job) {
      *pc = 0x200cb0;
      return 1;
    }
    s->r301_cannon_id.stage = 1;
  }
  if (s->r301_cannon_id.stage == 1) {
    while (gh_dvd_check(dvd, s->r301_cannon_id.job))
      if (gh_dvd_pump(dvd) != GH_DVD_OK) {
        *pc = 0x201160;
        return 1;
      }
    if (dvd->failed_id == s->r301_cannon_id.job) {
      *pc = 0x201160;
      return 1;
    }
    s->r301_cannon_id.image.bytes = s->r301_cannon_id.allocation.pointer;
    if (gh_id_set_data_002accf8(s->b.id, 0x17, &s->r301_cannon_id.image)) {
      *pc = 0x2accf8;
      return 1;
    }
    s->r301_cannon_id.pair = s->b.id->pair[0x17];
    s->r301_cannon_id.stage = 2;
  }
  if (s->r301_cannon_id.stage == 2) {
    int original;
    gh_id_error error = gh_id_base_initialize_002a9ea0(*s->b.runtime, &s->r301_cannon.id, 0x17, 0,
                                                       room_results_random, &s->b.init->random, &original);
    if (error || original != 1) {
      *pc = s->r301_cannon.id.first_unported ? s->r301_cannon.id.first_unported : 0x2a9ea0;
      return 1;
    }
    s->r301_cannon_id.stage = 3;
  }
  if (s->r301_cannon_id.stage == 3) {
    if (gh_id_base_restart_anim(&s->r301_cannon.id, room_results_random, &s->b.init->random)) {
      *pc = s->r301_cannon.id.first_unported ? s->r301_cannon.id.first_unported : 0x2abbe8;
      return 1;
    }
    s->r301_cannon_id.stage = 4;
  }
  if (s->r301_cannon_id.stage == 4) {
    while (s->r301_cannon_id.entry_cursor < 6) {
      unsigned i = s->r301_cannon_id.entry_cursor;
      gh_id_entry *entry = NULL;
      int fallback;
      if (gh_id_base_get_work_002aa410(*s->b.runtime, &s->r301_cannon.id, (int)i, &entry, &fallback) ||
          fallback) {
        *pc = 0x2aa410;
        return 1;
      }
      /* Custom Initialize copies the current position, color and draw layer.
    * It neither allocates an alternate work nor reinitializes its source. */
      s->r301_cannon.custom[i].base = s->r301_cannon.custom[i].entry = entry;
      s->r301_cannon_id.animation[i].base_x = entry->pos_x;
      s->r301_cannon_id.animation[i].base_y = entry->pos_y;
      s->r301_cannon_id.animation[i].base_color = entry->color_base;
      s->r301_cannon_id.animation[i].base_layer = entry->layer;
      ++s->r301_cannon_id.entry_cursor;
    }
    s->r301_cannon.custom[5].entry->message = 0x1004;
    s->r301_cannon_id.stage = 5;
    s->r301_cannon_id.sound = room_r301_cannon_id_sound;
    if (room_r301_cannon_id_4428(s, 6, 0, pc))
      return 1;
    s->r301_cannon_id.countdown_phase = 0;
  }
  *pc = 0;
  return 0;
}
int room_r301_cannon_id_49b0(gh_game_services *s, unsigned value, uint32_t *pc)
{
  if (room_r301_cannon_id_4428(s, 4, value, pc))
    return 1;
  return room_r301_cannon_id_4428(s, 5, value, pc);
}
int room_r301_cannon_id_44a8(gh_game_services *s, unsigned value, uint32_t *pc)
{
  if (!room_r301_cannon_id_live(s, pc))
    return 1;
  if (value) {
    s->r301_cannon_id.flags |= 1u;
    s->r301_cannon_id.countdown_phase = 0;
  } else {
    for (unsigned i = 0; i < 4; i++)
      if (room_r301_cannon_id_4428(s, i, 0, pc))
        return 1;
    s->r301_cannon_id.flags &= ~1u;
  }
  *pc = 0;
  return 0;
}
static void room_r301_cannon_id_animation(gh_game_services *s, unsigned index, int fade)
{
  s->r301_cannon_id.animation[index].color_from = fade ? 0x80808080u : 0x00808080u;
  s->r301_cannon_id.animation[index].color_to = fade ? 0x00808080u : 0x80808080u;
  s->r301_cannon_id.animation[index].color_count = (uint16_t)(fade ? 10 : 20);
  s->r301_cannon_id.animation[index].color_frame = 0;
  if (!fade) {
    s->r301_cannon_id.animation[index].scale_from = 6.0f;
    s->r301_cannon_id.animation[index].scale_to = 1.5f;
    s->r301_cannon_id.animation[index].scale_count = 15;
    s->r301_cannon_id.animation[index].scale_frame = 0;
  }
}
/* The positioned B0/B1 callback receives the real UI phase/timer as its
 * synchronous witness. It must use pCamWork+210, never a player/actor alias.
 * Until that consumer is bound the exact native SeCall frontier is retained. */
int room_r301_cannon_id_4520(gh_game_services *s, uint32_t *pc)
{
  if (!room_r301_cannon_id_live(s, pc))
    return 1;
  if (!(s->r301_cannon_id.flags & 1u)) {
    *pc = 0;
    return 0;
  }
  unsigned phase = s->r301_cannon_id.countdown_phase;
  int16_t timer = (int16_t)s->r301_cannon_id.countdown_timer;
  if (phase > 6) {
    *pc = 0x4520;
    return 1;
  }
  if (phase == 0) {
    room_r301_cannon_id_animation(s, 3, 0);
    if (room_r301_cannon_id_4428(s, 3, 1, pc))
      return 1;
    s->r301_cannon_id.countdown_phase = 1;
    s->r301_cannon_id.countdown_timer = 30;
  } else if (phase < 4) {
    if (!timer) {
      if (room_r301_cannon_id_4428(s, 4 - phase, 0, pc))
        return 1;
      if (phase < 3)
        room_r301_cannon_id_animation(s, 3 - phase, 0);
      if (room_r301_cannon_id_4428(s, 3 - phase, 1, pc))
        return 1;
      s->r301_cannon_id.countdown_phase = (uint16_t)(phase + 1);
      s->r301_cannon_id.countdown_timer = 30;
    } else {
      if (timer == 15) {
        if (!s->r301_cannon_id.sound) {
          *pc = 0x2cb968;
          return 1;
        }
        if (s->r301_cannon_id.sound(s, 0xb0, pc))
          return 1;
      }
      s->r301_cannon_id.countdown_timer = (uint16_t)(timer - 1);
    }
  } else if (phase == 4) {
    if (!timer) {
      room_r301_cannon_id_animation(s, 0, 1);
      s->r301_cannon_id.countdown_phase = 5;
      s->r301_cannon_id.countdown_timer = 10;
    } else {
      if (timer == 20) {
        if (!s->r301_cannon_id.sound) {
          *pc = 0x2cb968;
          return 1;
        }
        if (s->r301_cannon_id.sound(s, 0xb1, pc))
          return 1;
      }
      s->r301_cannon_id.countdown_timer = (uint16_t)(timer - 1);
    }
  } else if (phase == 5) {
    if (!timer) {
      if (room_r301_cannon_id_4428(s, 0, 0, pc))
        return 1;
      s->r301_cannon_id.flags &= ~1u;
      ++s->r301_cannon_id.countdown_phase;
    } else
      s->r301_cannon_id.countdown_timer = (uint16_t)(timer - 1);
  }
  *pc = 0;
  return 0;
}
static float room_r301_id_lerp(float from, float to, float ratio)
{
  volatile float delta = to - from;
  volatile float product = delta * ratio;
  volatile float value = from + product;
  return value;
}
int room_r301_cannon_id_43a8(gh_game_services *s, uint32_t *pc)
{
  if (!room_r301_cannon_id_live(s, pc))
    return 1;
  if (!s->r301_cannon_id.move_stage) {
    if (room_r301_cannon_id_4520(s, pc))
      return 1;
    fenv_t env;
    if (feholdexcept(&env)) {
      *pc = 0x2d5de0;
      return 1;
    }
    if (fesetround(FE_TOWARDZERO)) {
      (void)fesetenv(&env);
      *pc = 0x2d5de0;
      return 1;
    }
    for (unsigned i = 0; i < 6; i++) {
      gh_id_entry *entry = s->r301_cannon.custom[i].entry;
      if (s->r301_cannon_id.animation[i].color_count) {
        const unsigned frame = ++s->r301_cannon_id.animation[i].color_frame;
        volatile float ratio = (float)frame / (float)s->r301_cannon_id.animation[i].color_count;
        uint32_t color = 0;
        for (unsigned c = 0; c < 4; c++) {
          const float from = (float)((s->r301_cannon_id.animation[i].color_from >> (c * 8)) & 255u);
          const float to = (float)((s->r301_cannon_id.animation[i].color_to >> (c * 8)) & 255u);
          color |= ((uint32_t)(int32_t)room_r301_id_lerp(from, to, ratio) & 255u) << (c * 8);
        }
        entry->color_base = color;
        if (frame >= s->r301_cannon_id.animation[i].color_count)
          s->r301_cannon_id.animation[i].color_count = 0;
      }
      if (s->r301_cannon_id.animation[i].scale_count) {
        const unsigned frame = ++s->r301_cannon_id.animation[i].scale_frame;
        volatile float ratio = (float)frame / (float)s->r301_cannon_id.animation[i].scale_count;
        const float scale = room_r301_id_lerp(s->r301_cannon_id.animation[i].scale_from,
                                              s->r301_cannon_id.animation[i].scale_to, ratio);
        entry->scale_x = entry->scale_y = scale;
        if (frame >= s->r301_cannon_id.animation[i].scale_count)
          s->r301_cannon_id.animation[i].scale_count = 0;
      }
    }
    if (fesetenv(&env)) {
      *pc = 0x2d5de0;
      return 1;
    }
    s->r301_cannon_id.move_stage = 1;
  }
  gh_id_frontier detail = {0};
  if (gh_id_jobs_move(&s->r301_cannon.id, NULL, NULL, &detail)) {
    *pc = detail.address ? detail.address : 0x2aaa40;
    return 1;
  }
  s->r301_cannon_id.move_stage = 0;
  *pc = 0;
  return 0;
}
int room_r301_cannon_id_4408(gh_game_services *s, uint32_t *pc)
{
  if (!room_r301_cannon_id_live(s, pc))
    return 1;
  gh_id_base *base = &s->r301_cannon.id;
  if (!s->r301_cannon_id.draw_stage) {
    base->room_messages = (gh_id_view){0};
    if (s->scene_ui.ready && s->scene_ui.root == s->b.menu) {
      const gh_bundle_entry *bank = &s->scene_ui.room_data;
      base->room_messages = (gh_id_view){bank->bytes, bank->size, bank->offset};
    }
    gh_id_frontier detail = {0};
    if (gh_id_jobs_collect_visible(base, s->r301_cannon_id.draws, 6, &s->r301_cannon_id.draw_count,
                                   &detail)) {
      *pc = detail.address ? detail.address : 0x2aac28;
      return 1;
    }
    s->r301_cannon_id.draw_next = 0;
    s->r301_cannon_id.draw_stage = 1;
  }
  const gh_r020_move_callbacks *callbacks = &s->b.title_callbacks;
  while (s->r301_cannon_id.draw_next < s->r301_cannon_id.draw_count) {
    const gh_id_draw_job *job = s->r301_cannon_id.draws + s->r301_cannon_id.draw_next;
    *pc = job->consumer_address;
    if (!callbacks->draw_entry || callbacks->draw_entry(callbacks->context, base, job, pc))
      return 1;
    ++s->r301_cannon_id.draw_next;
  }
  s->r301_cannon_id.draw_stage = 0;
  *pc = 0;
  return 0;
}
int room_r301_cannon_id_4378(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc) {
    if (pc)
      *pc = 0x4378;
    return 1;
  }
  if (s->r301_cannon.id.entries || s->r301_cannon.id.owns_run) {
    int original, reclaimed;
    if (!s->b.runtime || !*s->b.runtime ||
        gh_id_base_release_002aa078(*s->b.runtime, &s->r301_cannon.id, &original, &reclaimed)) {
      *pc = 0x2aa078;
      return 1;
    }
  }
  if (s->r301_cannon_id.pair.bound) {
    const gh_id_pair *a = &s->b.id->pair[0x17], *b = &s->r301_cannon_id.pair;
    if (!a->bound || a->data.bytes != b->data.bytes || a->data.size != b->data.size ||
        a->texture_data.bytes != b->texture_data.bytes || a->texture_data.size != b->texture_data.size) {
      *pc = 0x2accf8;
      return 1;
    }
    s->b.id->pair[0x17] = (gh_id_pair){0};
    s->r301_cannon_id.pair = (gh_id_pair){0};
  }
  if (s->r301_cannon_id.allocation.pointer) {
    if (gh_dvd_check(s->b.assets->dvd, s->r301_cannon_id.job)) {
      *pc = 0x201160;
      return 1;
    }
    if (gh_heap_release(s->b.assets->heap, s->r301_cannon_id.allocation) != GH_MEM_OK) {
      *pc = 0x2a9680;
      return 1;
    }
  }
  memset(s->r301_cannon.custom, 0, sizeof(s->r301_cannon.custom));
  memset(&s->r301_cannon_id, 0, sizeof(s->r301_cannon_id));
  gh_id_base_clear_002a9df8(&s->r301_cannon.id);
  *pc = 0;
  return 0;
}

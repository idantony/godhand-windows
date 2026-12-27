/* R007 Poker 1D70D0 / REL468. No BlackJack state or display indices.
 * Native wallet changes occur before the persisted UI/sound retry phase. */
static void room_r007_poker_display(gh_r007_poker_native *p)
{
  static const uint8_t visible[] = {1,  2,  4,  7,  11, 13, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26,
                                    27, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44};
  for (unsigned i = 0; i < 77; ++i)
    gh_custom_id_display_002d6490(&p->custom[i], 0);
  for (unsigned i = 0; i < sizeof(visible); ++i)
    gh_custom_id_display_002d6490(&p->custom[visible[i]], 1);
}
static void room_r007_poker_group(gh_r007_poker_native *p, unsigned state, unsigned mode)
{
  unsigned first = state == 1 ? 3 : state == 2 ? 6 : state == 3 ? 9 : 12;
  gh_custom_id_display_002d6490(&p->custom[first], mode == 0);
  gh_custom_id_display_002d6490(&p->custom[first + 1], mode != 2);
  gh_custom_id_display_002d6490(&p->custom[first + 2], 1);
}
static int room_r007_poker_pulse(gh_r007_poker_native *p, unsigned state, int on)
{
  unsigned first = state == 1 ? 3 : state == 2 ? 6 : state == 3 ? 9 : 12;
  if (!on) {
    gh_custom_id_color_reset_002d6948(&p->custom[first]);
    return 0;
  }
  return !gh_custom_id_color_loop_002d6910(&p->custom[first], 0x50606060, 0x80a0a0a0, 3);
}
static void room_r007_poker_numbers(gh_game_services *s)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  gh_custom_id_integer_002d6548(&p->custom[18], (uint32_t)r->wager.amount);
  gh_custom_id_integer_002d6548(&p->custom[16],
                                (uint32_t)gh_core_save_get_gold_001fa710(s->b.save, s->b.work));
  for (unsigned i = 0; i < 8; ++i) {
    uint32_t n = gh_elf_le32(p->rules.payout + 4 * i);
    if (r->wager.amount)
      n *= (uint32_t)r->wager.amount;
    gh_custom_id_integer_002d6548(&p->custom[29 + i], n);
  }
}
#include "game_services_r007_poker_deal_hold.inc"
static int room_r007_poker_ui(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  if (!p->ui_phase) {
    if (room_r007_poker_ui_clocks(p, pc))
      return 1;
    for (unsigned i = 0; i < 77; ++i)
      if (!gh_custom_id_move_002d5de0(&p->custom[i], pc))
        return 1;
    gh_id_frontier f = {0};
    if (gh_id_jobs_move(&r->base, NULL, NULL, &f)) {
      *pc = f.address ? f.address : 0x2aaa40;
      return 1;
    }
    p->ui_phase = 1;
  }
  if (p->ui_phase == 1) {
    for (unsigned i = 0; i < 17; ++i)
      if (!gh_custom_id_move_002d5de0(&p->help_custom[i], pc))
        return 1;
    gh_id_frontier f = {0};
    if (gh_id_jobs_move(&p->help, NULL, NULL, &f)) {
      *pc = f.address ? f.address : 0x2aaa40;
      return 1;
    }
    p->ui_phase = 2;
  }
  if (p->ui_phase == 2) {
    if (!s->b.r007_background ||
        !s->b.r007_background(s->b.r007_background_context, &r->base, &r->pair.texture_data, pc)) {
      if (!*pc)
        *pc = 0x15bcf0;
      return 1;
    }
    p->ui_phase = 3;
  }
  for (unsigned group = 0; group < 2; ++group) {
    unsigned phase = 3 + group * 2;
    gh_id_base *b = group ? &p->help : &r->base;
    if (p->ui_phase == phase) {
      b->room_messages = (gh_id_view){s->scene_ui.room_data.bytes, s->scene_ui.room_data.size,
                                      s->scene_ui.room_data.offset};
      gh_id_frontier f = {0};
      if (gh_id_jobs_collect_visible(b, p->draws, 77, &p->draw_count, &f)) {
        *pc = f.address ? f.address : 0x2aac28;
        return 1;
      }
      p->draw_cursor = 0;
      p->ui_phase = (uint8_t)(phase + 1);
    }
    if (p->ui_phase == phase + 1) {
      while (p->draw_cursor < p->draw_count) {
        const gh_id_draw_job *j = &p->draws[p->draw_cursor];
        const gh_r020_move_callbacks *c = &s->b.title_callbacks;
        if (!c->draw_entry || c->draw_entry(c->context, b, j, pc)) {
          if (!*pc)
            *pc = j->consumer_address;
          return 1;
        }
        ++p->draw_cursor;
      }
      p->ui_phase = (uint8_t)(phase + 2);
    }
  }
  p->ui_phase = 0;
  p->anim_sampled = 0;
  return 0;
}
static int room_r007_poker_deal(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  if (p->substate == 1) {
    unsigned id = p->hand[0];
    if (id >= 52 || !gh_om_card_resource(r->cards[id].object)) {
      *pc = 0x1d864c;
      return 1;
    }
    gh_om_object *o = r->cards[id].object;
    w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) & ~2u);
    gh_actor_model *m = &o->initialization->model;
    uint32_t ignored = 0;
    r->sound = (gh_motion_sound_request){.model = m, .actor = &m->root, .bank = 2, .program = 0};
    const gh_motion_sound_request *previous = o->r007_card_sound;
    o->r007_card_sound = &r->sound;
    gh_actor_motion_status status = om_break_sound(s, &r->sound, &ignored, pc);
    o->r007_card_sound = previous;
    if (status) {
      if (!*pc)
        *pc = 0x2cba48;
      return 1;
    }
    p->timer = 10;
    p->substate = 2;
    return 0;
  }
  if (p->substate)
    return room_r007_poker_deal_continue(s, pc);
  /* 1DBEB0 is performed once before any draw; persist each consumed MT. */
  if (!p->deal_cursor) {
    for (unsigned i = 0; i < 52; ++i) {
      gh_om_object *o = r->cards[i].object;
      if (!gh_om_card_resource(o)) {
        *pc = 0x1dbeb0;
        return 1;
      }
      r->cards[i].flags = 9;
      w32(o->view.bytes + 0x104, 0);
      w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) | 2u);
    }
    memset(p->hand, 0xff, sizeof(p->hand));
    p->deal_cursor = 1;
  }
  while (p->deal_cursor <= 5) {
    unsigned available = 0;
    uint32_t flags[52];
    for (unsigned i = 0; i < 52; ++i) {
      flags[i] = r->cards[i].flags;
      available += (flags[i] & 1) != 0;
    }
    if (!available) {
      *pc = 0x1dbe18;
      return 1;
    }
    uint32_t word;
    if (gh_game_mt_next_0030f348(&s->b.init->random, &word)) {
      *pc = 0x31cfe0;
      return 1;
    }
    /* 1DCE68: 61A990 is Main world_time, not the input/frame clock. */
    uint32_t seed = s->b.init->world_time;
    seed += (uint32_t)(gh_core_save_get_gold_001fa710(s->b.save, s->b.work) / 100);
    seed += word;
    unsigned slot = 52;
    if (gh_poker_take_available_001dbe18(flags, seed % available, &slot) != 1) {
      *pc = 0x1dbe18;
      return 1;
    }
    r->cards[slot].flags = flags[slot];
    p->hand[p->deal_cursor - 1] = (uint8_t)slot;
    ++p->deal_cursor;
  }
  /* 1D8558 five immediate face-down calls, then original deck position. */
  const float position[4] = {0.238f, 0.184f, 0, 1};
  for (unsigned i = 0; i < 5; ++i) {
    gh_blackjack_card_slot *slot = &r->cards[p->hand[i]];
    if (slot->flags & 8u) {
      w32(slot->object->view.bytes + 0x104, 0x40490fdb);
      slot->flags &= ~8u;
    }
    if (room_r007_card_position(slot->object, position, pc))
      return 1;
  }
  /* HelpId state0 is a separate UI program, not a blackjack display alias. */
  p->help_state = 0;
  p->substate = 1;
  return 0;
}
static int room_r007_poker_main(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  gh_r007_poker_native *p = &r->poker;
  uint64_t press, repeat;
  memcpy(&press, (const uint8_t *)s->b.work + 0x1a0, 8);
  memcpy(&repeat, (const uint8_t *)s->b.work + 0x1b0, 8);
  if (!p->main_phase) {
    unsigned old = p->state, next = old, cue = 0;
    int moved = 0;
    if (!old) {
      if (r->count != 52) {
        *pc = 0x1dbeb0;
        return 1;
      }
      for (unsigned i = 0; i < 52; ++i) {
        gh_om_object *o = r->cards[i].object;
        if (!gh_om_card_resource(o)) {
          *pc = 0x1dbeb0;
          return 1;
        }
        r->cards[i].flags = 9;
        w32(o->view.bytes + 0x104, 0);
        w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) | 2u);
      }
      r->wager.amount = 0;
      p->award = 0;
      memset(p->hand, 0xff, sizeof(p->hand));
      room_r007_poker_display(p);
      p->state = (p->flags & 8u) ? 2 : 1;
      p->flags = 0;
      p->substate = 0;
    } else if (old <= 4) {
      if (old == 1 && (u32((const uint8_t *)s->b.work + 0x58c) & 0x200u) &&
          (press & UINT64_C(0x80000000000)))
        p->flags ^= 2u;
      if (p->flags & 2u)
        press = repeat = 0;
      if (!p->substate) {
        room_r007_poker_group(p, old, 0);
        if (room_r007_poker_pulse(p, old, 1)) {
          *pc = 0x2d6910;
          return 1;
        }
        p->substate = 1;
      }
      const int limit = gh_card_table_limit(GH_CARD_POKER, r->entry.type);
      if (repeat & UINT64_C(0x0cc0000c000000)) {
        moved = 1;
        next = old == 1   ? (r->wager.amount ? 3 : 4)
               : old == 2 ? 4
               : old == 3 ? (r->wager.amount < limit ? 1 : 3)
                          : (r->wager.amount < limit ? 2 : 4);
      } else if (repeat & UINT64_C(0x03300003000000)) {
        moved = 1;
        next = old == 1 ? 2 : old == 2 ? 1 : old == 3 ? 4 : (r->wager.amount ? 3 : 1);
      }
      if (moved) {
        cue = 0x15f;
        if (next != old) {
          room_r007_poker_group(p, old, 1);
          room_r007_poker_pulse(p, old, 0);
          p->state = (uint8_t)next;
          p->substate = 0;
        }
      } else if (press & UINT64_C(0x10000000)) {
        if (old == 4) {
          if (gh_card_table_wager_cancel(&r->wager, s->b.save, s->b.work) == GH_CARD_WAGER_ERROR) {
            *pc = 0x1fa750;
            return 1;
          }
          p->state = 21;
          p->substate = 0;
          cue = 0x15e;
        } else if (old == 3) {
          room_r007_poker_pulse(p, 3, 0);
          room_r007_poker_group(p, 1, 2);
          room_r007_poker_group(p, 2, 2);
          room_r007_poker_group(p, 4, 2);
          p->state = 5;
          p->substate = 0;
          p->deal_cursor = 0;
          cue = 0x15e;
        } else {
          int32_t before = r->wager.amount;
          do {
            if (r->wager.amount >= limit || gh_core_save_get_gold_001fa710(s->b.save, s->b.work) < 100)
              break;
            if (!gh_core_save_sub_gold_001fa870(s->b.save, s->b.work, 100)) {
              *pc = 0x1fa870;
              return 1;
            }
            r->wager.amount += 100;
          } while (old == 2);
          if (before != r->wager.amount) {
            if (old == 2)
              p->flags |= 8u;
            else
              p->flags &= ~8u;
          }
          if (r->wager.amount) {
            room_r007_poker_group(p, 3, 1);
            for (unsigned i = 37; i <= 44; ++i)
              gh_custom_id_display_002d6490(&p->custom[i], 0);
            if (old == 2 || r->wager.amount >= limit) {
              room_r007_poker_group(p, 1, 2);
              room_r007_poker_group(p, 2, 2);
              room_r007_poker_pulse(p, old, 0);
              p->state = 3;
              p->substate = 0;
            }
          }
          cue = 0x15e;
        }
      } else if (press & UINT64_C(0x20000000)) {
        if (r->wager.amount) {
          if (!gh_core_save_add_gold_001fa750(s->b.save, s->b.work, 100, 0)) {
            *pc = 0x1fa750;
            return 1;
          }
          r->wager.amount -= 100;
          if (old >= 3) {
            room_r007_poker_group(p, 1, 1);
            room_r007_poker_group(p, 2, 1);
          }
          if (!r->wager.amount) {
            room_r007_poker_group(p, 3, 2);
            for (unsigned i = 37; i <= 44; ++i)
              gh_custom_id_display_002d6490(&p->custom[i], 1);
            if (old == 3) {
              room_r007_poker_pulse(p, old, 0);
              p->state = 1;
              p->substate = 0;
            }
          }
        } else {
          room_r007_poker_group(p, old, 1);
          room_r007_poker_pulse(p, old, 0);
          p->state = old == 4 ? 21 : 4;
          p->substate = 0;
        }
        cue = 0x161;
      }
      if (cue) {
        p->cue = (uint16_t)cue;
        p->pending_cue = 1;
      }
    } else if (old == 5) {
      if (room_r007_poker_deal(s, pc))
        return 1;
    } else if (old == 6) {
      if (room_r007_poker_hold(s, press, repeat, pc))
        return 1;
    } else if (old == 7) {
      if (room_r007_poker_exchange(s, pc))
        return 1;
    } else if (old >= 8) {
      if (room_r007_poker_result_dispatch(s, press, repeat, pc))
        return 1;
    } else {
      *pc = old == 21 ? 0x1dbdf0 : 0x1d8b98;
      return 1;
    }
    if (p->state <= 5)
      room_r007_poker_numbers(s);
    else
      gh_custom_id_integer_002d6548(&p->custom[16],
                                    (uint32_t)gh_core_save_get_gold_001fa710(s->b.save, s->b.work));
    p->main_phase = 1;
  }
  if (p->main_phase == 1) {
    if (p->pending_cue) {
      if (room_r007_origin(s, p->cue, pc))
        return 1;
      p->pending_cue = 0;
    }
    while (p->queue_cursor < p->queue_count) {
      if (room_r007_origin(s, p->queue[p->queue_cursor], pc))
        return 1;
      ++p->queue_cursor;
    }
    p->queue_cursor = p->queue_count = 0;
    p->main_phase = 2;
  }
  if (p->main_phase == 2) {
    if (room_r007_poker_card_tick(r, pc))
      return 1;
    p->main_phase = 3;
  }
  if (room_r007_poker_ui(s, pc))
    return 1;
  p->main_phase = 0;
  return 0;
}
static void room_r007_poker_task(void *context, int32_t argument)
{
  (void)argument;
  gh_game_services *s = context;
  gh_r007_native_state *r = &s->r007;
  uint32_t pc = 0;
  if (!s->b.fade || !s->b.display || !s->b.init) {
    r->frontier = 0x468;
    return;
  }
  if (!r->task_stage) {
    uint8_t *w = (uint8_t *)s->b.work;
    w32(w + 0x5e0, u32(w + 0x5e0) | 0xde200000u);
    w32(w + 0x5d8, u32(w + 0x5d8) | 0x80000000u);
    room_r007_poker_display(
        &r->poker); /* R007 +578/+884 copy SP+0 (Z=1) to the eye, SP+10 (Z=0) to the target. */
    const float eye[3] = {0, 0, 1}, target[3] = {0, 0, 0};
    if (gh_game_camera_bind_fixed_00138eb8(&s->fixed_camera, s->b.init, eye, target, &pc)) {
      r->frontier = pc ? pc : 0x1dfb18;
      return;
    }
    w[0x569] = 1;
    gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(w + 0x564),
                                   u32(w + 0x5e0)};
    if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0xff000000, 0, 15)) {
      r->frontier = 0x307208;
      return;
    }
    r->task_stage = 1;
  }
  while (r->task_stage == 1) {
    if (gh_screen_fade_status_00307718(s->b.fade) & 4u) {
      r->task_stage = 2;
      break;
    }
    if (room_r007_poker_ui(s, &pc)) {
      r->frontier = pc;
      return;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  while (r->task_stage == 2) {
    if (r->poker.flags & 1u) {
      uint8_t *w = (uint8_t *)s->b.work;
      gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin, u32(w + 0x564),
                                     u32(w + 0x5e0)};
      if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, 10, 0, 0, 0xff000000, 15)) {
        r->frontier = 0x307208;
        return;
      }
      r->task_stage = 3;
      break;
    }
    if (room_r007_poker_main(s, &pc)) {
      r->frontier = pc;
      return;
    }
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  while (r->task_stage == 3) {
    if (room_r007_poker_finish(s, &pc)) {
      r->frontier = pc;
      return;
    }
    if (r->task_stage != 3)
      break;
    if (gh_task_threads_sleep(s->scenario_threads, 1) != GH_THREAD_OK)
      return;
  }
  if (r->task_stage >= 4 && r->task_stage < 8 && room_r007_poker_finish(s, &pc))
    r->frontier = pc;
}
static gh_scene_status room_r007_poker_id_initialize(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  if (!s->b.id || !s->b.runtime || !*s->b.runtime || !s->b.assets || !s->b.assets->dvd || !s->b.init) {
    *pc = 0x1d4df0;
    return GH_SCENE_ARGUMENT;
  }
  gh_dvd_jobs *dvd = s->b.assets->dvd;
  if (!r->id_stage) {
    /* 2ACFA8 uses the original language directory. No invented fallback file. */
    const char *path = s->b.work->language == 0   ? "id/idpoker.idd"
                       : s->b.work->language == 1 ? "id/local/us/idpoker_us.idd"
                                                  : NULL;
    if (!path) {
      *pc = 0x2acfa8;
      return GH_SCENE_UNSUPPORTED;
    }
    if (s->b.id->pair[0x12].bound) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
    size_t index;
    gh_disc_entry file;
    if (gh_disc_find(dvd->disc, path, &index) || gh_disc_entry_at(dvd->disc, index, &file) ||
        file.size > SIZE_MAX) {
      *pc = 0x2acfa8;
      return GH_SCENE_CALLEE;
    }
    r->image.size = (size_t)file.size;
    r->job = gh_dvd_read_alloc(dvd, path, &r->idd, s->b.assets->heap, 0, 0, 0, 0);
    if (!r->job) {
      *pc = 0x200cb0;
      return GH_SCENE_CALLEE;
    }
    r->id_stage = 1;
  }
  if (r->id_stage == 1) {
    while (gh_dvd_check(dvd, r->job))
      if (gh_dvd_pump(dvd) != GH_DVD_OK) {
        *pc = 0x201160;
        return GH_SCENE_CALLEE;
      }
    if (dvd->failed_id == r->job || !r->idd.pointer) {
      *pc = 0x201160;
      return GH_SCENE_CALLEE;
    }
    r->image.bytes = r->idd.pointer;
    if (gh_id_set_data_002accf8(s->b.id, 0x12, &r->image)) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
    r->pair = s->b.id->pair[0x12];
    r->id_stage = 2;
  }
  if (r->id_stage >= 2) {
    const gh_id_pair *p = &s->b.id->pair[0x12];
    if (!p->bound || p->data.bytes != r->pair.data.bytes || p->data.size != r->pair.data.size ||
        p->texture_data.bytes != r->pair.texture_data.bytes ||
        p->texture_data.size != r->pair.texture_data.size) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
  }
  if (r->id_stage == 2) {
    int original = 0;
    if (r->base.entries || r->base.owns_run) {
      *pc = r->base.first_unported ? r->base.first_unported : 0x2a9ea0;
      return GH_SCENE_CALLEE;
    }
    if (gh_id_base_initialize_002a9ea0(*s->b.runtime, &r->base, 0x12, 0, room_results_random,
                                       &s->b.init->random, &original) ||
        original != 1) {
      *pc = r->base.first_unported ? r->base.first_unported : 0x2a9ea0;
      return GH_SCENE_CALLEE;
    }
    r->id_stage = 3;
  }
  if (r->id_stage == 3) {
    if (gh_id_base_restart_anim(&r->base, room_results_random, &s->b.init->random)) {
      *pc = r->base.first_unported ? r->base.first_unported : 0x2abbe8;
      return GH_SCENE_CALLEE;
    }
    r->id_stage = 4;
  }
  if (r->id_stage == 4) {
    while (r->poker.entry_cursor < 77) {
      unsigned i = r->poker.entry_cursor;
      int fallback = 0;
      if (gh_id_base_get_work_002aa410(*s->b.runtime, &r->base, (int32_t)i, &r->poker.entries[i],
                                       &fallback) ||
          fallback) {
        *pc = 0x2aa410;
        return GH_SCENE_CALLEE;
      }
      gh_custom_id_construct_002d5d60(&r->poker.custom[i]);
      if (!gh_custom_id_initialize_002d5da8(&r->poker.custom[i], r->poker.entries[i])) {
        *pc = 0x2d5da8;
        return GH_SCENE_CALLEE;
      }
      ++r->poker.entry_cursor;
    }
    if (!r->poker.help.owns_run) {
      int original = 0;
      if (gh_id_base_initialize_002a9ea0(*s->b.runtime, &r->poker.help, 0x12, 1, room_results_random,
                                         &s->b.init->random, &original) ||
          original != 1) {
        *pc = r->poker.help.first_unported ? r->poker.help.first_unported : 0x2a9ea0;
        return GH_SCENE_CALLEE;
      }
      if (gh_id_base_restart_anim(&r->poker.help, room_results_random, &s->b.init->random)) {
        *pc = 0x2abbe8;
        return GH_SCENE_CALLEE;
      }
    }
    while (r->poker.help_cursor < 17) {
      unsigned i = r->poker.help_cursor;
      int fallback = 0;
      if (gh_id_base_get_work_002aa410(*s->b.runtime, &r->poker.help, (int32_t)i, &r->poker.help_entries[i],
                                       &fallback) ||
          fallback) {
        *pc = 0x2aa410;
        return GH_SCENE_CALLEE;
      }
      gh_custom_id_construct_002d5d60(&r->poker.help_custom[i]);
      if (!gh_custom_id_initialize_002d5da8(&r->poker.help_custom[i], r->poker.help_entries[i])) {
        *pc = 0x2d5da8;
        return GH_SCENE_CALLEE;
      }
      gh_custom_id_display_002d6490(&r->poker.help_custom[i], 0);
      ++r->poker.help_cursor;
    }
    r->poker.help_entries[7]->message = 0x1000;
    r->poker.help_entries[9]->message = 0x1001;
    r->poker.help_entries[10]->message = 0x1002;
    for (unsigned i = 0; i < 5; ++i)
      r->poker.win_scale_base[i] = r->poker.entries[72 + i]->scale_x;
    room_r007_poker_display(&r->poker);
    room_r007_poker_numbers(s);
    r->id_stage = 5;
  }
  *pc = 0;
  return GH_SCENE_OK;
}
static gh_scene_status room_r007_poker_initialize(gh_game_services *s, uint32_t *pc)
{
  gh_r007_native_state *r = &s->r007;
  if (r->entry.game != GH_CARD_POKER || r->entry.type > 3) {
    *pc = 0x22c;
    return GH_SCENE_ARGUMENT;
  }
  if (!r->poker.rules.payout &&
      gh_poker_rules_from_elf(&r->poker.rules, s->b.boot_elf, s->b.boot_elf_bytes)) {
    *pc = 0x1dcda8;
    return GH_SCENE_CALLEE;
  }
  if (r->init_stage == 1) {
    if (bind_scene_om_factory(s)) {
      *pc = s->frontier ? s->frontier : 0x30fa98;
      return GH_SCENE_CALLEE;
    }
    r->init_stage = 2;
  }
  while (r->init_stage == 2 && r->attempt < 52) {
    const unsigned suit = r->attempt / 13, rank = r->attempt % 13;
    gh_om_object *o = NULL;
    gh_scene_placement_status e =
        gh_om_factory_create_0030fa98(&s->om_factory, &r->create, (uint16_t)(0x3e5 + suit), UINT16_MAX, &o);
    if (e) {
      *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x30fa98;
      return GH_SCENE_CALLEE;
    }
    if (o) {
      int result = 0;
      e = gh_om_factory_initialize_runtime_card_001c8ff0(&s->om_factory, o, rank, &result);
      if (e || !result) {
        *pc = s->om_factory.frontier ? s->om_factory.frontier : 0x1c8ff0;
        return GH_SCENE_CALLEE;
      }
      const float position[4] = {0, 0, 0, 1};
      if (room_r007_card_position(o, position, pc))
        return GH_SCENE_CALLEE;
      const uint32_t scale = 0x3fb1eb85;
      for (unsigned k = 0; k < 3; k++)
        memcpy(o->view.bytes + 0x110 + 4 * k, &scale, 4);
      w32(o->view.bytes + 0x250, u32(o->view.bytes + 0x250) | 2u);
      r->cards[r->count++] = (gh_blackjack_card_slot){o, 9};
    }
    ++r->attempt;
    r->create = (gh_om_runtime_create){0};
  }
  if (r->init_stage == 2)
    r->init_stage = 3;
  if (r->init_stage == 3) {
    gh_scene_status e = room_r007_poker_id_initialize(s, pc);
    if (e)
      return e;
    r->init_stage = 4;
  }
  if (r->init_stage == 4) {
    if (room_r206_schedule(s, room_r007_poker_task, -1, pc))
      return GH_SCENE_CALLEE;
    r->init_stage = 5;
  }
  if (!s->b.screen_state_5cae40) {
    *pc = 0x3f8;
    return GH_SCENE_ARGUMENT;
  }
  *s->b.screen_state_5cae40 = 15;
  *pc = 0;
  return GH_SCENE_OK;
}

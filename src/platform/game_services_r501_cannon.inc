/* Original R501 CannonTask1178 active branch12A0..1704. Controllers and
 * ID owners stay typed; no guest stack pointers are stored in room bytes. */
static int room_r501_cannon_id_work(gh_game_services *s, int id, gh_id_entry **out, uint32_t *pc)
{
  int fallback;
  if (!s->b.runtime || !*s->b.runtime ||
      gh_id_base_get_work_002aa410(*s->b.runtime, &s->r501_cannon_base, id, out, &fallback) || !*out) {
    *pc = 0x2aa410;
    return 1;
  }
  return 0;
}
static int room_r501_cannon_intro_6160(gh_game_services *s, uint32_t *pc)
{
  /* Original REL constructor2CF8..2D2C fills7920/7930 before6160.
  * CamManager+C90 is the same real fixed/sub-scroll camera owner. */
  const float eye[3] = {0, room_r501_first_float(0x40aa8f5c), room_r501_first_float(0x41c28f5c)};
  const float target[3] = {0, room_r501_first_float(0x40aa3d71), room_r501_first_float(0x420b147b)};
  return gh_game_camera_bind_fixed_00138eb8(&s->fixed_camera, s->b.init, eye, target, pc) != 0;
}
#include "game_services_r501_aim.inc"
static int room_r501_cannon_battle_4ee8(gh_game_services *s, uint32_t *pc)
{
  gh_r501_cannon_task *c = &s->r501_cannon;
  c->hud[0]->flags |= 0x08000000u;
  c->hud[1]->flags |= 0x08000000u;
  c->hud[14]->flags |= 0x08000000u;
  /* Original4F78/6094 termination predicate. */
  while (!s->r501_first_ship.battle_ended98)
    if (r501_cannon_battle_frame(s, pc))
      return 1;
  s->r501_first_ufo.stop91 = 1;
  /* Actual60C0..6104 retires each shot, preserving the shared OM3B2. */
  for (unsigned i = 0; i < 15; i++)
    if (c->projectile[i].pointer) {
      uint8_t *p = c->projectile[i].pointer;
      uint32_t handle = u32(p);
      gh_om_object *shot = handle ? r501_cannon_shot_object(s, handle) : NULL;
      if (handle && !shot) {
        *pc = 0x60d0;
        return 1;
      }
      if (shot)
        memset(shot->view.alias_f0, 0, 12);
      p[0x24] = 1;
      if (gh_heap_release(s->b.assets->heap, c->projectile[i])) {
        *pc = 0x60f4;
        return 1;
      }
      c->projectile[i] = (gh_r207_allocation){0};
    }
  return 0;
}
static void room_r501_cannon_alpha(gh_id_entry *entry, int alpha)
{
  entry->color_base = (entry->color_base & 0x00ffffffu) | ((uint32_t)(uint8_t)alpha << 24);
}
static int room_r501_cannon_ui_frame(gh_game_services *s, uint32_t *pc)
{
  gh_id_frontier detail = {0};
  gh_id_base *base = &s->r501_cannon_base;
  /* 2AEA5C publishes cMenu+4 before every original ID consumer. This
   * task draws via title_callbacks, bypassing scene_cockpit_trans. Borrow
   * the canonical current room table here too; never use the IDD as MSD. */
  base->room_messages = (gh_id_view){0};
  if (s->scene_ui.ready && s->scene_ui.root == s->b.menu) {
    const gh_bundle_entry *bank = &s->scene_ui.room_data;
    base->room_messages = (gh_id_view){bank->bytes, bank->size, bank->offset};
  }
  if (gh_id_jobs_move_reference_rotation(base, NULL, NULL, &detail)) {
    *pc = detail.address ? detail.address : 0x2aaa40;
    return 1;
  }
  gh_id_draw_job jobs[128];
  size_t count;
  if (gh_id_jobs_collect_visible(base, jobs, 128, &count, &detail)) {
    *pc = detail.address ? detail.address : 0x2aac28;
    return 1;
  }
  const gh_r020_move_callbacks *callbacks = &s->b.title_callbacks;
  for (size_t i = 0; i < count; i++) {
    *pc = jobs[i].consumer_address;
    if (!callbacks->draw_entry || callbacks->draw_entry(callbacks->context, base, jobs + i, pc))
      return 1;
  }
  return room_script_sleep(s, 1, pc);
}
static int room_r501_cannon_award_1fa750(gh_game_services *s, int value, uint32_t *pc)
{
  if (!s->b.save.bytes || s->b.save.size < 0x68) {
    *pc = 0x1fa764;
    return 1;
  }
  uint8_t *save = s->b.save.bytes;
  int32_t count = (int32_t)u32(save + 0x24);
  if (count < 0) {
    *pc = 0x1fa770;
    return 1;
  }
  if (count < 16) {
    w32(save + 0x28 + (unsigned)count * 4, (uint32_t)value);
    w32(save + 0x24, (uint32_t)(count + 1));
  }
  int32_t gold = (int32_t)(u32(save + 0x20) + (uint32_t)value);
  if (gold > 999999)
    gold = 999999;
  if (gold < 0)
    gold = 0;
  if (u32((uint8_t *)s->b.work + 0x594) & 0x02000000u)
    gold = 0x02000000;
  w32(save + 0x20, (uint32_t)gold);
  return 0;
}
static int room_r501_cannon_results_4800(gh_game_services *s, uint32_t *pc)
{
  gh_r501_cannon_task *c = &s->r501_cannon;
  gh_r501_first_ship_state *ship = &s->r501_first_ship;
  c->aim[0]->flags |= 0x08000000u;
  int destroyed = ship->destroyed94;
  if (destroyed < 0)
    destroyed = 0;
  if (destroyed > 15)
    destroyed = 15;
  unsigned level;
  if (gh_core_save_game_level_001fa010(s->b.save, s->b.boot_elf, s->b.boot_elf_bytes, &level)) {
    *pc = 0x1fa010;
    return 1;
  }
  int rate = 100, base_award = 2000, bonus = 1000;
  if (level == 2) {
    base_award = 4000;
    bonus = 2000;
  } else if (level == 3) {
    base_award = 10000;
    bonus = 5000;
  } else if (level >= 4) {
    rate = 300;
    base_award = 20000;
    bonus = 10000;
  }
  if (s->r501_first_ufo.escape_count60 < 2)
    base_award = 0;
  if (!ship->dead9a)
    bonus = 0;
  c->result_score = destroyed * rate + base_award + bonus;
  unsigned state = ship->dead9a == 1 ? 1 : 0;
  int timer = 0, count = 0, fade = 0;
  gh_id_entry **h = c->hud;
  for (;;) {
    int confirm = (u32((uint8_t *)s->b.work + 8) & 0xf0u) != 0, done = 0;
    switch (state) {
    case 0:
      h[0]->flags &= ~0x08000000u;
      h[1]->flags &= ~0x08000000u;
      room_r501_cannon_alpha(h[1], 0);
      {
        static const unsigned hidden[] = {10, 6, 4, 5, 11, 7, 12, 8, 13, 9};
        for (unsigned i = 0; i < sizeof(hidden) / sizeof(hidden[0]); i++)
          h[hidden[i]]->flags |= 0x08000000u;
      }
      count = 0;
      state = 5;
      /* original4A80 falls through to4B60 */
      /* fall through */
    case 5:
      count += 4;
      room_r501_cannon_alpha(h[1], count);
      if (count >= 128)
        state = 6;
      break;
    case 1:
      h[14]->flags &= ~0x08000000u;
      timer = 60;
      count = 0;
      state = 2;
      /* fall through */
    case 2:
      count = (count * 85 + 1920) / 100;
      room_r501_cannon_alpha(h[14], count);
      if (--timer <= 0)
        state = 3;
      break;
    case 3:
      timer = 60;
      count = 0;
      state = 4;
      /* fall through */
    case 4: {
      count += 6;
      int alpha = 128 - count;
      if (alpha < 0)
        alpha = 0;
      if (alpha > 128)
        alpha = 128;
      room_r501_cannon_alpha(h[14], alpha);
      float scale = room_r501_first_add(1, (float)count / 320);
      h[14]->scale_x = h[14]->scale_y = scale;
      if (--timer <= 0) {
        h[14]->flags |= 0x08000000u;
        state = 0;
      }
      break;
    }
    case 6:
      h[10]->flags &= ~0x08000000u;
      h[6]->flags &= ~0x08000000u;
      h[4]->flags &= ~0x08000000u;
      h[5]->flags &= ~0x08000000u;
      h[4]->seed = (uint32_t)rate;
      h[5]->seed = h[6]->seed = 0;
      timer = 1;
      count = 0;
      state = 7;
      /* fall through */
    case 7:
      if (--timer <= 0) {
        timer = 2;
        if (count < destroyed) {
          ++count;
          h[5]->seed = (uint32_t)count;
          h[6]->seed = (uint32_t)(count * rate);
        } else
          state = 8;
      }
      break;
    case 8:
      timer = 30;
      state = 9;
      /* fall through */
    case 9:
      if (--timer <= 0)
        state = 10;
      break;
    case 10:
      h[11]->flags &= ~0x08000000u;
      h[7]->flags &= ~0x08000000u;
      h[7]->seed = 0;
      timer = 30;
      count = 0;
      state = 11;
      /* fall through */
    case 11:
      count = (count * 800 + base_award * 200) / 1000;
      h[7]->seed = (uint32_t)count;
      if (--timer <= 0) {
        h[7]->seed = (uint32_t)base_award;
        state = 12;
      }
      break;
    case 12:
      timer = 30;
      state = 13;
      /* fall through */
    case 13:
      if (--timer <= 0)
        state = 14;
      break;
    case 14:
      h[12]->flags &= ~0x08000000u;
      h[8]->flags &= ~0x08000000u;
      h[8]->seed = (uint32_t)bonus;
      timer = 30;
      state = 15;
      /* fall through */
    case 15:
      if (--timer <= 0)
        state = 16;
      break;
    case 16:
      h[13]->flags &= ~0x08000000u;
      h[9]->flags &= ~0x08000000u;
      h[9]->seed = 0;
      timer = 30;
      count = 0;
      state = 17;
      /* fall through */
    case 17:
      count = (count * 80 + c->result_score * 20) / 100;
      h[9]->seed = (uint32_t)count;
      if (--timer <= 0) {
        h[9]->seed = (uint32_t)c->result_score;
        state = 18;
      }
      break;
    case 18:
      timer = 90;
      state = 19;
      /* fall through */
    case 19:
      if (confirm) {
        done = 1;
        if (ship->dead9a == 1) {
          if (!s->b.fade || !s->b.display) {
            *pc = 0x4e04;
            return 1;
          }
          const uint8_t *work = (uint8_t *)s->b.work;
          const gh_screen_fade_context context = {s->b.display->screen_width, s->b.display->gs_y_origin,
                                                  u32(work + 0x564), u32(work + 0x5e0)};
          if (gh_screen_fade_start_00307208(s->b.fade, &context, 0, 10, 0, 0, 0xff000000u, 15)) {
            *pc = 0x307208;
            return 1;
          }
          fade = 1;
        }
      }
      break;
    default:
      *pc = 0x497c;
      return 1;
    }
    if (done)
      break;
    if (room_r501_cannon_ui_frame(s, pc))
      return 1;
  }
  if (fade) {
    while (!(gh_screen_fade_status_00307718(s->b.fade) & 4u))
      if (room_script_sleep(s, 1, pc))
        return 1;
    c->outcome = 1;
  }
  if (!s->b.save.bytes || s->b.save.size < 0x12) {
    *pc = 0x1fa6c0;
    return 1;
  }
  uint16_t clears = (uint16_t)(s->b.save.bytes[0x10] | (unsigned)s->b.save.bytes[0x11] << 8);
  return room_r501_cannon_award_1fa750(s, c->result_score * (clears ? 2 : 1), pc);
}
static int room_r501_cannon_12a0(gh_game_services *s, uint32_t *pc)
{
  gh_r501_cannon_task *c = &s->r501_cannon;
  uint8_t *work = s->r501_work.pointer;
  memset(c, 0, sizeof(*c));
  c->selected = -1;
  if (room_r100_start_soft(s, &c->soft_start, 0, pc))
    return 1;
  c->started = 1;
  c->stage = 1;
  if (u32(work + 0x380) != R501_FIRST_SHIP_TOKEN || !s->r501_first_ship.published ||
      u32(work + 0x384) != R501_FIRST_UFO_TOKEN || !s->r501_first_ufo.published) {
    *pc = 0x12ac;
    return 1;
  }
  c->pitch = room_r501_first_float(0xbd567750);
  c->cooldown = c->shot_delay = 5;
  for (unsigned i = 0; i < 3; i++)
    if (room_r501_cannon_id_work(s, 5 + (int)i, c->aim + i, pc))
      return 1;
  c->aim_scale[0] = c->aim_scale[1] = 1;
  c->aim_step = room_r501_first_float(0x3d4ccccd);
  c->aim_alpha = (float)(c->aim[0]->color_base >> 24) * .0078125f;
  c->aim[0]->flags &= ~0x08000000u;
  static const int ids[15] = {9, 33, 2, 3, 18, 20, 24, 25, 26, 27, 13, 32, 11, 10, 8};
  for (unsigned i = 0; i < 15; i++)
    if (room_r501_cannon_id_work(s, ids[i], c->hud + i, pc))
      return 1;
  c->hud[10]->message = 0x1002;
  c->hud[12]->message = 0x1003;
  c->hud[13]->message = 0x1004;
  uint8_t *cannon = NULL, *dai = NULL;
  if (room_scroll_by_name(s, "Cannon", &cannon, pc) || room_scroll_by_name(s, "dai", &dai, pc))
    return 1;
  for (size_t i = 0; i < s->meshes.constructed_count; i++) {
    const gh_scene_mesh_object *o;
    if (gh_scene_meshes_object_at(&s->meshes, i, &o)) {
      *pc = 0x14d8;
      return 1;
    }
    if (o->allocation.pointer == cannon)
      c->cannon = o->handle;
    if (o->allocation.pointer == dai)
      c->dai = o->handle;
  }
  if (cannon)
    cannon[0x140] = 4;
  /* Original155C controller+A0 enables this minigame; state1/timer90.
  * This is not the unknown initial bit at controller+88. */
  s->r501_first_ship.cannon_enabled_a0 = 1;
  s->r501_first_ship.state = 1;
  s->r501_first_ship.timer = 90;
  if (room_r501_cannon_id_work(s, 0, &c->base0, pc))
    return 1;
  c->base0->flags |= 0x20000000u;
  if (c->cannon && c->dai) {
    if (!s->b.sound_control) {
      *pc = 0x15b8;
      return 1;
    }
    s->b.sound_control->bgm_state_13c = 3;
    if (room_r501_cannon_intro_6160(s, pc))
      return 1;
    c->stage = 2;
    /* R501_CANNON_REAL_BATTLE_CONDITION */
    if (room_r501_cannon_battle_4ee8(s, pc))
      return 1;
    c->stage = 3;
    s->b.sound_control->bgm_state_13c = 0;
    if (room_r501_cannon_results_4800(s, pc))
      return 1;
    c->stage = 4;
    if (!s->r501_first_ship.dead9a) {
      gh_r501_first_ship_state *ship = &s->r501_first_ship;
      memcpy(ship->target_offset, ship->initial_position, 12);
      memcpy(ship->offset, ship->initial_position, 12);
      ship->offset[2] = 110;
      memset(ship->rotation, 0, 12);
      ship->speed = room_r501_first_float(0x3f666666);
      ship->state = 5;
      ship->scale = 1;
      ship->opacity = 0;
      ship->complete9b = 1;
    }
  }
  if (!c->outcome && room_r100_end_live_soft(s, &c->soft_end, pc))
    return 1;
  work[0x38c] = 1;
  work[0x399] = c->outcome;
  for (unsigned i = 0; i < 15; i++)
    if (c->projectile[i].pointer) {
      *pc = 0x16cc;
      return 1;
    }
  c->stage = 5;
  *pc = 0;
  return 0;
}

/* Same original Slot2 body, admitted only by its real room-owned member. */
static gh_slot2_native *room_slot2_current_owner(gh_game_services *s)
{
  if (!s || !s->b.work || !s->module.bound)
    return NULL;
  if (s->b.work->room == 5) {
    if (s->module.room != 5 || s->module.init_offset != 0x1a0 || s->module.move_offset != 0x240 ||
        s->module.input.file_bytes != 5318 || s->r005_stage != 9 || !s->r005_work.pointer ||
        !s->r005.constructed || !s->r005.bound || s->r005.size != 0xa90 ||
        s->r005.bytes != s->r005_work.pointer)
      return NULL;
    return &s->r005;
  }
  return s->b.work->room == 6 ? room_r006_vip_slot2_owner(s) : NULL;
}
/* Actual Slot HUD1E71B8: real ID17 group1 (R005 Slot2) and group2
 * help, each owning its own ID run. No ROM ID records are embedded. */
static gh_scene_status room_r005_ui_initialize(gh_game_services *s,uint32_t *pc)
{
  gh_r005_slot_ui *u = &s->r005_ui;
  gh_slot2_native *slot = room_slot2_current_owner(s);
  if (!slot || !pc)
    return GH_SCENE_ARGUMENT;
  if (u->stage && u->owner != slot) {
    *pc = 0x1e71b8;
    return GH_SCENE_ARGUMENT;
  }
  if (!u->stage)
    u->owner = slot;
  if (!pc || !s->b.id || !s->b.runtime || !*s->b.runtime || !s->b.assets || !s->b.assets->dvd ||
      !s->b.init) {
    if (pc)
      *pc = 0x1e71b8;
    return GH_SCENE_ARGUMENT;
  }
  gh_dvd_jobs *dvd = s->b.assets->dvd;
  if (!u->stage) {
    const char *path = s->b.work->language == 0   ? "id/idslot.idd"
                       : s->b.work->language == 1 ? "id/local/us/idslot_us.idd"
                                                  : NULL;
    *pc = 0x2acfa8;
    if (!path)
      return GH_SCENE_UNSUPPORTED;
    if (s->b.id->pair[0x11].bound) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
    size_t index;
    gh_disc_entry file;
    if (gh_disc_find(dvd->disc, path, &index) || gh_disc_entry_at(dvd->disc, index, &file) ||
        file.size > SIZE_MAX)
      return GH_SCENE_CALLEE;
    u->image.size = (size_t)file.size;
    u->job = gh_dvd_read_alloc(dvd, path, &u->idd, s->b.assets->heap, 0, 0, 0, 0);
    if (!u->job) {
      *pc = 0x200cb0;
      return GH_SCENE_CALLEE;
    }
    u->stage = 1;
  }
  if (u->stage == 1) {
    while (gh_dvd_check(dvd, u->job))
      if (gh_dvd_pump(dvd) != GH_DVD_OK) {
        *pc = 0x201160;
        return GH_SCENE_CALLEE;
      }
    if (dvd->failed_id == u->job || !u->idd.pointer) {
      *pc = 0x201160;
      return GH_SCENE_CALLEE;
    }
    u->image.bytes = u->idd.pointer;
    if (gh_id_set_data_002accf8(s->b.id, 0x11, &u->image)) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
    u->pair = s->b.id->pair[0x11];
    u->stage = 2;
  }
  if (u->stage >= 2) {
    const gh_id_pair *p = &s->b.id->pair[0x11];
    if (!p->bound || p->data.bytes != u->pair.data.bytes || p->data.size != u->pair.data.size ||
        p->texture_data.bytes != u->pair.texture_data.bytes ||
        p->texture_data.size != u->pair.texture_data.size) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
  }
  if (u->stage == 2) {
    int result = 0;
    if (gh_id_base_initialize_002a9ea0(*s->b.runtime, &slot->hud, 0x11, 1, room_results_random,
                                       &s->b.init->random, &result) ||
        result != 1) {
      *pc = slot->hud.first_unported ? slot->hud.first_unported : 0x2a9ea0;
      return GH_SCENE_CALLEE;
    }
    u->stage = 3;
  }
  if (u->stage == 3) {
    if (gh_id_base_restart_anim(&slot->hud, room_results_random, &s->b.init->random)) {
      *pc = slot->hud.first_unported ? slot->hud.first_unported : 0x2abbe8;
      return GH_SCENE_CALLEE;
    }
    u->cursor = 0;
    u->stage = 4;
  }
  if (u->stage == 4) {
    while (u->cursor < 10) {
      unsigned i = u->cursor;
      int fallback = 0;
      if (gh_id_base_get_work_002aa410(*s->b.runtime, &slot->hud, (int32_t)i, &u->entry[i], &fallback) ||
          fallback) {
        *pc = 0x2aa410;
        return GH_SCENE_CALLEE;
      }
      if (!gh_custom_id_initialize_002d5da8(&slot->hud_work[i], u->entry[i])) {
        *pc = 0x2d5da8;
        return GH_SCENE_CALLEE;
      }
      u->cursor++;
    }
    u->stage = 5;
  }
  if (u->stage == 5) {
    int result = 0;
    if (gh_id_base_initialize_002a9ea0(*s->b.runtime, &slot->help, 0x11, 2, room_results_random,
                                       &s->b.init->random, &result) ||
        result != 1) {
      *pc = slot->help.first_unported ? slot->help.first_unported : 0x2a9ea0;
      return GH_SCENE_CALLEE;
    }
    u->stage = 6;
  }
  if (u->stage == 6) {
    if (gh_id_base_restart_anim(&slot->help, room_results_random, &s->b.init->random)) {
      *pc = slot->help.first_unported ? slot->help.first_unported : 0x2abbe8;
      return GH_SCENE_CALLEE;
    }
    u->cursor = 0;
    u->stage = 7;
  }
  if (u->stage == 7) {
    while (u->cursor < 2) {
      unsigned i = u->cursor;
      int fallback = 0;
      if (gh_id_base_get_work_002aa410(*s->b.runtime, &slot->help, (int32_t)i, &u->help[i], &fallback) ||
          fallback) {
        *pc = 0x2aa410;
        return GH_SCENE_CALLEE;
      }
      if (!gh_custom_id_initialize_002d5da8(&slot->help_work[i], u->help[i])) {
        *pc = 0x2d5da8;
        return GH_SCENE_CALLEE;
      }
      u->cursor++;
    }
    /*2D6560 writes IDWORK+90 (message), not the integer+84 seed. */
    u->help[1]->message = 0x1001;
    gh_custom_id_integer_002d6548(&slot->hud_work[0], 0);
    for (unsigned i = 0; i < 10; i++)
      gh_custom_id_display_002d6490(&slot->hud_work[i], 0);
    for (unsigned i = 0; i < 2; i++)
      gh_custom_id_display_002d6490(&slot->help_work[i], 0);
    gh_custom_id_display_002d6490(&slot->hud_work[0], 1);
    gh_custom_id_display_002d6490(&slot->hud_work[9], 1);
    u->stage = 8;
  }
  *pc = 0;
  return GH_SCENE_OK;
}
static int room_r005_ui_frame(gh_game_services *s,uint32_t *pc)
{
 gh_r005_slot_ui *u=&s->r005_ui;gh_slot2_native *slot=u->owner;
 if(!slot||slot!=room_slot2_current_owner(s)){*pc=0x1e73c0;return 1;}
  if (u->stage != 8) {
    *pc = 0x1e71b8;
    return 1;
  }
  if (!u->frame_stage) {
    while (u->frame_cursor < 2) {
      if (!gh_custom_id_move_002d5de0(&slot->help_work[u->frame_cursor], pc))
        return 1;
      u->frame_cursor++;
    }
    u->frame_cursor = 0;
    u->frame_stage = 1;
  }
  if (u->frame_stage == 1) {
    gh_id_frontier f = {0};
    if (gh_id_jobs_move_reference_rotation(&slot->help,NULL,NULL,&f)) {
      *pc = f.address ? f.address : 0x2aaa40;
      return 1;
    }
    u->frame_stage = 2;
  }
  if (u->frame_stage == 2) {
    while (u->frame_cursor < 10) {
      if (!gh_custom_id_move_002d5de0(&slot->hud_work[u->frame_cursor], pc))
        return 1;
      u->frame_cursor++;
    }
    u->frame_cursor = 0;
    u->frame_stage = 3;
  }
  if (u->frame_stage == 3) {
    gh_id_frontier f = {0};
    if (gh_id_jobs_move_reference_rotation(&slot->hud,NULL,NULL,&f)) {
      *pc = f.address ? f.address : 0x2aaa40;
      return 1;
    }
    u->draw_group = 0;
    u->frame_stage = 4;
  }
  while (u->draw_group < 2) {
    gh_id_base *b = u->draw_group ? &slot->hud : &slot->help;
    if (u->frame_stage == 4) {
      b->room_messages = (gh_id_view){s->scene_ui.room_data.bytes, s->scene_ui.room_data.size,
                                      s->scene_ui.room_data.offset};
      gh_id_frontier f = {0};
      if (gh_id_jobs_collect_visible(b, u->draws, 10, &u->draw_count, &f)) {
        *pc = f.address ? f.address : 0x2aac28;
        return 1;
      }
      u->draw_cursor = 0;
      u->frame_stage = 5;
    }
    while (u->draw_cursor < u->draw_count) {
      const gh_id_draw_job *job = &u->draws[u->draw_cursor];
      const gh_r020_move_callbacks *c = &s->b.title_callbacks;
      if (!c->draw_entry || c->draw_entry(c->context, b, job, pc)) {
        if (!*pc)
          *pc = job->consumer_address;
        return 1;
      }
      u->draw_cursor++;
    }
    u->draw_group++;
    u->frame_stage = 4;
  }
  u->frame_stage = u->frame_cursor = u->draw_group = 0;
  return 0;
}
static gh_game_services_status release_r005_slot_ui(gh_game_services *s)
{
  gh_r005_slot_ui *u = &s->r005_ui;
 if(!u->stage&&!u->idd.pointer){*u=(gh_r005_slot_ui){0};return GH_SERVICES_OK;}
  if (u->job && gh_dvd_check(s->b.assets->dvd, u->job))
    return fail(s, GH_SERVICES_BUSY, 0x201160, 0);
 if(!u->owner)return fail(s,GH_SERVICES_BUSY,0x1e7368,0);
 gh_id_base *bases[]={&u->owner->help,&u->owner->hud};
  for (unsigned i = 0; i < 2; i++)
    if (bases[i]->initialized || bases[i]->owns_run || bases[i]->entries) {
      int result, reclaimed;
      if (!s->b.runtime || !*s->b.runtime ||
          gh_id_base_release_002aa078(*s->b.runtime, bases[i], &result, &reclaimed))
        return fail(s, GH_SERVICES_BUSY, 0x2aa078, 0);
    }
  if (u->stage >= 2) {
    gh_id_pair *p = &s->b.id->pair[0x11];
    if (p->data.bytes != u->pair.data.bytes || p->data.size != u->pair.data.size ||
        p->texture_data.bytes != u->pair.texture_data.bytes ||
        p->texture_data.size != u->pair.texture_data.size)
      return fail(s, GH_SERVICES_BUSY, 0x2accf8, 0);
    *p = (gh_id_pair){0};
  }
  if (u->idd.pointer) {
    if (!s->b.stage || !s->b.stage->textures)
      return fail(s, GH_SERVICES_ASSET, 0x2a94f0, 0);
    gh_stage_status e =
        gh_stage_texture_forget_source_range(s->b.stage->textures, u->idd.pointer, u->image.size);
    if (e)
      return fail(s, GH_SERVICES_ASSET, 0x2a94f0, e);
    if (gh_heap_release(s->b.assets->heap, u->idd))
      return fail(s, GH_SERVICES_MEMORY, 0x2a94f0, 0);
  }
  *u = (gh_r005_slot_ui){0};
  return GH_SERVICES_OK;
}

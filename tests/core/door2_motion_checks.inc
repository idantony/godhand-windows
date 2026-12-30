/* Door2 commands share the same sub-motion across derived objects. */
static void check_door2_motion(gh_om_object *o, const gh_om_factory *factory,
                               const gh_object_move_request *request, const gh_boot_work *work,
                               const gh_om_frame_runtime *runtime, const gh_object_opacity_environment *env)
{
  uint8_t *a = o->view.bytes;
  uint32_t frontier = 0;
  float original_pos[3], height;
  memcpy(original_pos, o->view.alias_f0, 12);
  memcpy(&height, a + 0x770, 4);
  int moving = -1;
  C(!gh_om_door2_is_moving_001bdd98(o, &moving, &frontier) && !moving &&
    !gh_om_door2_set_height_001bdd88(o, height, &frontier));
  C(!gh_om_door2_set_open_fix_001bdc48(o, &frontier) && a[0x774] == 1 && !w(a + 0x2f4));
  float y;
  memcpy(&y, o->view.alias_f0 + 4, 4);
  C(y == original_pos[1] + height && (w(a + 0x5b8) & 0x10) && !memcmp(a + 0x490, o->view.alias_f0, 12));
  uint8_t open[0x780];
  memcpy(open, a, sizeof(open));
  C(!gh_om_door2_set_open_fix_001bdc48(o, &frontier) && !memcmp(open, a, sizeof(open)));
  int isopen = 0;
  C(!gh_om_door2_is_open_001bdd90(o, &isopen, &frontier) && isopen == 1);
  C(!gh_om_door2_set_open_type_001bdda0(o, 1, &frontier) && w(a + 0x778) == 1 && a[0x774] == 1);
  memcpy(&y, o->view.alias_f0 + 4, 4);
  C(fabsf(y - (original_pos[1] - height)) < .00001f);
  C(!gh_om_door2_set_close_fix_001bdce8(o, &frontier) && !a[0x774]);
  memcpy(&y, o->view.alias_f0 + 4, 4);
  C(fabsf(y - original_pos[1]) < .00001f);
  C(!gh_om_door2_set_open_type_001bdda0(o, 0, &frontier) && !w(a + 0x778));

  /* Only Open (1BD780) requests BA. Keep the caller's missing audio service. */
  C(!runtime->origin_sound);
  C(!gh_om_door2_set_open_001bdbf8(o, &frontier) && a[0x2f4] == 1);
  gh_om_frame_state blocked = {0};
  C(!gh_om_frame_bind_runtime(&blocked, runtime) && !gh_om_frame_bind_environment(&blocked, env));
  C(gh_om_frame_move(&blocked, factory, request, work, GH_STATIC_BINARY32_REFERENCE, &frontier) ==
        GH_OBJSTEP_UNSUPPORTED &&
    frontier == 0x1bd780 && !blocked.complete);
  C(!gh_om_door2_set_open_fix_001bdc48(o, &frontier) && !gh_om_door2_set_close_001bdc20(o, &frontier) &&
    a[0x2f4] == 2);

  /* 1BD8C8 advances a falling door without sound. Require motion and its
   * actual endpoint before exercising the ordinary idle/world updates. */
  gh_om_frame_state close = {0};
  C(!gh_om_frame_bind_runtime(&close, runtime) && !gh_om_frame_bind_environment(&close, env));
  unsigned tick = 0;
  while (a[0x2f4] && tick < 120) {
    if (tick)
      C(!gh_om_frame_next_call(&close));
    gh_object_step_status status =
        gh_om_frame_move(&close, factory, request, work, GH_STATIC_BINARY32_REFERENCE, &frontier);
    if (status)
      fprintf(stderr, "Close tick %u status %d pc %X phase %u\n", tick, status, frontier, close.phase);
    C(!status && close.complete && close.opacity_complete);
    if (!tick)
      C(a[0x2f4] == 2 && a[0x2f5] == 1 && a[0x774] && a[0x775]);
    ++tick;
  }
  memcpy(&y, o->view.alias_f0 + 4, 4);
  if (a[0x2f4] || fabsf(y - original_pos[1]) > .00001f)
    fprintf(stderr, "close tick %u mode %u y %g expected %g\n", tick, a[0x2f4], y, original_pos[1]);
  C(tick > 1 && !w(a + 0x2f4) && !a[0x774] && !a[0x775]);
  C(fabsf(y - original_pos[1]) < .00001f);
  C(!gh_om_door2_is_moving_001bdd98(o, &moving, &frontier) && !moving);
  C(!gh_om_door2_is_open_001bdd90(o, &isopen, &frontier) && !isopen);
}

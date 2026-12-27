/* R301 REL4010/40B0. Both original cVec parameters are by value.
 * a1 is eye -> shared CamManager+C90+210; a2 target -> +200.
 * W is not copied. The ordinary fixed-camera Move/GS projection consumes
 * these canonical vectors; this bridge is not a renderer acknowledgement. */
int room_r301_camera_4010(gh_game_services *s, const float eye[4], const float target[4], uint32_t *pc)
{
  if (!pc)
    return 1;
  *pc = 0x138eb8;
  if (!s || !eye || !target || !s->b.init || !s->b.work || s->b.work->room != 0x301 || !s->module.bound ||
      s->module.room != 0x301 || s->module.init_offset != 0x1a0 || s->r301_init_stage != 12 ||
      !s->r301_cannon.constructed)
    return 1;
  /* Snapshot the by-value ABI before setSubScrCamera can reset its base.
  * This also preserves calls whose source is a current canonical vector. */
  float eye_xyz[3], target_xyz[3];
  memcpy(eye_xyz, eye, 12);
  memcpy(target_xyz, target, 12);
  for (unsigned i = 0; i < 3; i++)
    if (!isfinite(eye_xyz[i]) || !isfinite(target_xyz[i]))
      return 1;
  gh_camera_status status =
      gh_game_camera_bind_fixed_00138eb8(&s->fixed_camera, s->b.init, eye_xyz, target_xyz, pc);
  if (status) {
    if (s->fixed_camera.camera.failed_entry)
      *pc = s->fixed_camera.camera.failed_entry;
    if (!*pc)
      *pc = 0x138eb8;
    return 1;
  }
  /* Original+60 is a borrowed CamManager+C90, never an owned camera.
  * Mode10 keeps the original manager no-op while still writing this base. */
  s->r301_cannon.camera = &s->fixed_camera;
  *pc = 0;
  return 0;
}
int room_r301_camera_40b0(gh_game_services *s, uint32_t *pc)
{
  if (!pc)
    return 1;
  *pc = 0x138d40;
  if (!s || !s->b.init || !s->b.work || s->b.work->room != 0x301 || !s->module.bound ||
      s->module.room != 0x301 || !s->r301_cannon.constructed)
    return 1;
  /* Exact setPlCamera(0): restore the native player camera, not the saved
  * previous-camera swap138F40. Do not reset projection or clear original+60. */
  if (gh_game_camera_restore_00138d40(s->b.init))
    return 1;
  *pc = 0;
  return 0;
}

#include "game_om_frame.h"
#include "om33f_r203_break_audio_fixture.inc"
/* Reuse the existing realOM3F factory, test only the observed fade seam.
 * No second placement/factory test and no synthetic item award. */
static void check_om33f_registered_fade(gh_disc *disc, gh_om_factory *factory, gh_om_object *object,
                                        gh_game_init_state *init, gh_boot_work *work)
{
  gh_om33f_state *fragments = (gh_om33f_state *)object->initialization;
  gh_actor_model *model = &fragments->common.model;
  uint8_t *p = object->view.bytes;
  const size_t n = object->view.size;
  uint8_t *saved = malloc(n);
  C(saved);
  memcpy(saved, p, n);
  const gh_object_view resource = object->resource;
  const unsigned old_room = work->room;
  const gh_game_mt random = init->random;
  uint32_t old_rate, old_work_rate;
  memcpy(&old_rate, init->enemies + 0x548, 4);
  memcpy(&old_work_rate, (uint8_t *)work + 0x574, 4);
  work->room = 0x203;
  memcpy(p + 0x2f4, &(uint32_t){0x202}, 4);
  memcpy(p + 0x654, &(uint16_t){15}, 2);
  memcpy(init->enemies + 0x548, &(uint32_t){0x3f800000}, 4);
  memcpy((uint8_t *)work + 0x574, &(uint32_t){0x3f800000}, 4);
  C(gh_om33f_break_factory(model) == factory);
  if (disc)
    check_om33f_r203_break_audio(disc, model);
  ++object->resource.source.generation;
  C(!gh_om33f_break_factory(model));
  object->resource = resource;
  uint8_t *segments = fragments->segments;
  fragments->segments = p + 0x620;
  C(!gh_om33f_break_factory(model));
  fragments->segments = segments;
  model->part_count = 12;
  C(!gh_om33f_break_factory(model));
  model->part_count = 13;
  const gh_object_move_request request = {
      .handle = object->handle, .actor = object->view, .original_entry = 0x19f378};
  float rate = 1;
  gh_game_collision_solids solids = {0};
  const gh_om_frame_runtime runtime = {.init = init, .canonical_rate = &rate, .solids = &solids};
  for (unsigned tick = 0; tick < 16; tick++) {
    gh_om_frame_state frame = {.phase = 2, .opacity_complete = 1};
    uint32_t pc = 0;
    C(!gh_om_frame_bind_runtime(&frame, &runtime));
    gh_object_step_status status =
        gh_om_frame_move(&frame, factory, &request, work, GH_STATIC_BINARY32_REFERENCE, &pc);
    /* A later unrelated model tail may remain unsupported in this component;
   * phase4 proves the original fade and shared13-record tick completed. */
    C(frame.phase >= 4 && (!status || pc != 0x19f588) && !memcmp(&random, &init->random, sizeof(random)));
    if (tick < 15) {
      const unsigned remaining = 14 - tick;
      const unsigned timer = (unsigned)p[0x654] | (unsigned)p[0x655] << 8;
      C(timer == remaining && p[0x2f4] == 2 && p[0x2f5] == (remaining ? 2 : 3));
      float opacity;
      memcpy(&opacity, p + 0x24c, 4);
      C(opacity >= 0 && opacity <= 1);
      if (!tick)
        C(w(p + 0x24c) == 0x3f6eeeef);
    } else
      C(p[0x2f4] == 3 && !p[0x2f5] && !p[0x2f6] && !p[0x2f7]);
  }
  C(gh_om33f_break_factory(model) == factory && object->registered);
  memcpy(p, saved, n);
  work->room = old_room;
  memcpy(init->enemies + 0x548, &old_rate, 4);
  memcpy((uint8_t *)work + 0x574, &old_work_rate, 4);
  free(saved);
  puts(
      "PASS registered OM33F room203 real13-record retained fade15->0 then3, no respawn/noMT; foreign source, wrongrecord and part-count certificates rejected");
}

/* Original1D4FD0 background, before this same object's2AAC28 ID draw. */
#include "../core/game_r007_background.h"
static int r007_background_0015bcf0(void *context, const gh_id_base *base, const gh_bundle_entry *table,
                                    uint32_t *pc)
{
  gh_startup_host *h = context;
  if (!pc)
    return 0;
  *pc = 0x15bcf0;
  int live = 0;
  if (!h || !base || !base->initialized ||
      !((h->work.room == 7 && (base->resource_number == 19 || base->resource_number == 18)) ||
        (h->work.room == 0 && base->resource_number == 20)) ||
      (base->id && !(h->work.room == 0 && base->resource_number == 20 && base->id == 1 && base->entry_count == 29)) || !table || !h->id_global ||
      !h->id_runtime || gh_id_runtime_base_is_live(h->id_runtime, base, &live) || !live ||
      table->bytes != h->id_global->pair[base->resource_number].texture_data.bytes ||
      table->size != h->id_global->pair[base->resource_number].texture_data.size || !table->bytes ||
      table->size < 4 || !h->game_stage.textures || !h->display.initialized)
    return 0;
  const uint8_t *b = table->bytes;
  const uint32_t count = (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24;
  if (!count || count > (table->size - 4) / 4)
    return 0;
  uint32_t offset = 0;
  memcpy(&offset, b + 4, 4);
  size_t end = table->size;
  if (offset < 4 + (size_t)count * 4 || offset >= end)
    return 0;
  for (unsigned i = 1; i <= count; i++) {
    uint32_t at;
    memcpy(&at, b + 4 * i, 4);
    if (at && (at < 4 + (size_t)count * 4 || at > table->size))
      return 0;
    if (at > offset && at < end)
      end = at;
  }
  const gh_stage_material *material = NULL;
  if (gh_stage_r007_background_resolve(h->game_stage.textures, b + offset, end - offset, &material))
    return 0;
  gh_effect_trans_packet packet = {.order = {.bank = 0, .depth = 5},
                                   .original_callee = 0x15bcf0,
                                   .kind = GH_EFFECT_PASS_SPRITE,
                                   .source = GH_EFFECT_SURFACE_MATERIAL,
                                   .destination = GH_EFFECT_SURFACE_SCENE_COLOR,
                                   .prim = 0x54,
                                   .alpha = UINT64_C(0x8000000044),
                                   .test = 0x3001d,
                                   .tex0 = material->source_tex0,
                                   .writes_tex0 = 1,
                                   .quad_count = 1,
                                   .writes_clamp = 1,
                                   .writes_tex1 = 1,
                                   .tex1 = 0x60,
                                   .inherits_scene_target = 1,
                                   .material = material};
  packet.quads[0].vertex_count = 4;
  for (unsigned i = 0; i < 4; i++) {
    gh_effect_trans_vertex *v = &packet.quads[0].vertices[i];
    const int x = (i & 1) ? 513 : -1, y = (i & 2) ? 448 : -1;
    v->x12_4 = (2048 - h->display.screen_width / 2 + x) * 16;
    v->y12_4 = ((int)h->display.gs_y_origin + y) * 16;
    v->rgba = 0x80808080u;
    v->q = 1;
    v->s = (i & 1) ? 1.f : 0.f;
    v->t = (i & 2) ? .875f : 0.f;
  }
  if (!gh_r007_background_packet(&packet))
    return 0;
  *pc = 0x31a650;
  if (!h->effect_emit || h->effect_emit(h->effect_context, &packet))
    return 0;
  *pc = 0;
  return 1;
}

#include "game_effect_r702.h"
/* ESP25's original 2F8F30 is the 18-point, eight-cell world ring.
 * Typed allocations remain owned by ESP Init/Move/Exit. No host pointer is
 * recovered from original 32-bit 2BC/360/364/368 payload words. */
static gh_effect_status esp25_packet(gh_game_effects_trans *s, const gh_effect_esp_view *v)
{
  const uint8_t *p = v->payload;
  gh_effect_esp25_geometry *g = gh_effect_esp25_buffers(s->b.storage.effects, v);
  if (!g || !v->initialized || v->type != 0x25 || v->payload_size != 0x400 || word(p + 0xf0) != 0x44f7d0u ||
      !g->ring || !g->uv || !g->a || !g->b || v->actor || v->selector || word(p + 0x114) ||
      word(p + 0x2bc) || word(p + 0x360) || word(p + 0x364) || word(p + 0x368) || word(p + 0x300) != 18 ||
      word(p + 0x304) != 48 || word(p + 0x308) != 16 || word(p + 0x30c) != 8 || word(p + 0x310) != 1 ||
      p[0x101])
    return fail(s, 0x2f8f30, GH_EFFECT_UNSUPPORTED);
  const uint32_t flags = word(p + 0x11c);
  if (flags & 0x800000u)
    return GH_EFFECT_OK;
  if (number(p + 0x254) != 0 || !s->b.display || !s->b.display->initialized || !s->b.camera || !s->b.init ||
      !s->b.camera->constructed || s->b.camera->identity != s->b.init->active_camera ||
      s->b.camera->policy != GH_CAMERA_NATIVE_BINARY32_REFERENCE ||
      s->b.policy != GH_STATIC_BINARY32_REFERENCE || s->b.cvt_policy != GH_FRAME_CHOP_REFERENCE)
    return fail(s, 0x2f94dc, GH_EFFECT_UNSUPPORTED);
  const gh_stage_material *material = NULL;
  uint32_t pc = 0;
  gh_effect_status status =
      gh_effect_sprite_material_00151398(s->b.textures, v->texture, 1, &material, &pc);
  if (status)
    return fail(s, pc ? pc : 0x151398, status);
  const unsigned cols = p[0x245], rows = p[0x246];
  const int frame = (int8_t)p[0x244];
  if (!material || !material->width || !material->height || !cols || !rows || frame < 0 ||
      (unsigned)frame >= cols * rows || p[0x247] > 10)
    return fail(s, 0x2f93b8, GH_EFFECT_UNSUPPORTED);
  float du = divide((float)(material->width / cols), (float)material->width);
  float dv = divide((float)(material->height / rows), (float)material->height);
  float u = multiply((float)((unsigned)frame % cols), du),
        t = multiply((float)((unsigned)frame / cols), dv);
  if (flags & 0x10000000u) {
    u = add(u, du);
    du = -du;
  }
  if (flags & 0x08000000u) {
    t = add(t, dv);
    dv = -dv;
  }
  uint32_t rgba = 0;
  for (unsigned j = 0; j < 4; j++) {
    float c = multiply(number(p + 0x188 + 4 * j), 128);
    if (!isfinite(c))
      return fail(s, 0x2f918c, GH_EFFECT_UNSUPPORTED);
    if (c < 0)
      c = 0;
    else if (c > 255)
      c = 255;
    if (j == 3 && p[0x24c])
      c = multiply(c, divide((float)((int)p[0x24c] - (int)p[0x24d]), (float)p[0x24c]));
    if (!isfinite(c) || c < 0 || c > 255)
      return fail(s, 0x2f92f8, GH_EFFECT_UNSUPPORTED);
    rgba |= (uint32_t)c << (8 * j);
  }
  float head[4], center[3], matrix[16];
  memcpy(matrix, s->b.camera->fields, 64);
  status = gh_effect_node_world_position_native(s->b.storage.effects, 0, s->esp_index, v->serial, head,
                                                s->b.policy, &pc);
  if (status)
    return fail(s, pc ? pc : 0x2b6160, status);
  memcpy(center, head, 12);
  if (gh_scene_at_apply_world_001508d8(matrix, center, head))
    return fail(s, 0x30a2b0, GH_EFFECT_UNSUPPORTED);
  /* The head supplies OT depth only. 2F9680/2F97AC/2F9924/2F9AB0
  * pass each vertex W to the original 30A468. */
  float depth = head[3] < 1 ? 1 : head[3];
  if (!isfinite(depth) || depth >= 2147483520.0f)
    return fail(s, 0x2f95e8, GH_EFFECT_UNSUPPORTED);
  static const uint64_t alpha[] = {0x8000000044, 0x8000000048, 0x80000000a1, 0x8000000041,
                                   0x8000000049, 0x8000000068, 0x8000000009, 0x8000000046,
                                   0x80000000a4, 0x8000000042, 0x8000000006};
  const unsigned bank = (flags & 0x1000000u) ? 2 : 4;
  gh_effect_trans_packet packet = {0};
  packet.order =
      (gh_ui_order_group){.bank = bank,
                          .depth = bank == 2 ? (depth > 1020 ? 1020u : (unsigned)depth) : 10u,
                          .identity = ((uint64_t)v->serial << 32) | ((uint64_t)s->esp_index << 8)};
  packet.original_callee = 0x2f8f30;
  packet.slot = s->esp_index;
  packet.serial = v->serial;
  packet.kind = GH_EFFECT_PASS_SPRITE;
  packet.source = GH_EFFECT_SURFACE_MATERIAL;
  packet.destination = GH_EFFECT_SURFACE_SCENE_COLOR;
  packet.prim = 0x5b;
  packet.alpha = alpha[p[0x247]];
  packet.test = (flags & 0x1000u) ? 0x3000c : 0x5000c;
  packet.zbuf = UINT64_C(0x10a0000f8);
  packet.restore_zbuf = 0x0a0000f8;
  packet.writes_tex0 = 1;
  packet.tex0 = material->source_tex0;
  packet.material = material;
  packet.inherited_sampler = 1;
  packet.writes_clamp = 1;
  packet.restores_scene_target = 1;
  packet.frame_mask = (word(v->record.bytes + 4) & 0x1000u) ? 0 : 0xff000000u;
  const gh_display_state *d = s->b.display;
  for (unsigned cell = 0; cell < 8; cell++) {
    gh_effect_trans_vertex corners[4];
    unsigned rejected = 0;
    static const unsigned offsets[] = {0, 0x90, 0x10, 0xa0};
    const float st[4][2] = {{u, t}, {u, add(t, dv)}, {add(u, du), t}, {add(u, du), add(t, dv)}};
    for (unsigned k = 0; k < 4; k++) {
      float xyz[3], clip[4];
      memcpy(xyz, g->uv + cell * 16 + offsets[k], 12);
      if (gh_scene_at_apply_world_001508d8(matrix, xyz, clip))
        return fail(s, 0x30a2b0, GH_EFFECT_UNSUPPORTED);
      float q;
      if (!gh_static_vu_reciprocal(clip[3], &q))
        return fail(s, 0x30a468, GH_EFFECT_UNSUPPORTED);
      static const unsigned scratch_index[] = {0, 2, 1, 3};
      const float uv_q = s->b.globals->sprite_uv_q_61b7a8[scratch_index[k]];
      if (!isfinite(uv_q))
        return fail(s, 0x2f9758, GH_EFFECT_UNSUPPORTED);
      int32_t fixed[3];
      for (unsigned axis = 0; axis < 3; axis++)
        if (!gh_static_vu_ftoi4(multiply(clip[axis], q), fixed + axis))
          return fail(s, 0x30a570, GH_EFFECT_UNSUPPORTED);
      const int x = fixed[0] >> 4, y = fixed[1] >> 4;
      if (fixed[2] < 0 || x < 1024 - d->screen_width / 2 ||
          x > 3072 + d->screen_width - d->screen_width / 2 || y < d->gs_y_origin - 1024 ||
          y > d->gs_y_origin + d->screen_lines + 1024)
        rejected = 1;
      corners[k] = (gh_effect_trans_vertex){.x12_4 = fixed[0],
                                            .y12_4 = fixed[1],
                                            .z = (uint32_t)fixed[2] >> 4,
                                            .rgba = rgba,
                                            .q = 1,
                                            .s = multiply(st[k][0], uv_q),
                                            .t = multiply(st[k][1], uv_q)};
    }
    if (!rejected) {
      /* Original 2F986C..2F9BAC emits A,B,C,B,C,D. */
      static const unsigned indices[] = {0, 1, 2, 1, 2, 3};
      gh_effect_trans_quad *out = packet.quads + packet.quad_count++;
      out->vertex_count = 6;
      for (unsigned j = 0; j < 6; j++)
        out->vertices[j] = corners[indices[j]];
    }
  }
  s->packet = packet;
  s->pending = 1;
  return GH_EFFECT_OK;
}

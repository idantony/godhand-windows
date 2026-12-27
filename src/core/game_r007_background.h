#ifndef GH_R007_BACKGROUND_H
#define GH_R007_BACKGROUND_H
#include "game_effects_trans.h"
static inline int gh_r007_background_material(const gh_stage_material *m)
{
  return m && m->source && m->rgba_gs && m->cache_id && m->source_bytes == 0x405e0 &&
         m->rgba_bytes == 512u * 512u * 4u && m->source_tex0 == UINT64_C(0x20039e0265323800) &&
         m->width == 512 && m->height == 512 && m->record_mode == 1 && m->cache_pool == 3 && m->psm == 19 &&
         !m->draw_tcc && !m->draw_tfx;
}
static inline int gh_r007_background_packet(const gh_effect_trans_packet *p)
{
  if (!p || p->original_callee != 0x15bcf0 || p->order.bank || p->order.depth != 5 ||
      p->kind != GH_EFFECT_PASS_SPRITE || p->source != GH_EFFECT_SURFACE_MATERIAL ||
      p->destination != GH_EFFECT_SURFACE_SCENE_COLOR || p->prim != 0x54 || p->test != 0x3001d ||
      p->alpha != UINT64_C(0x8000000044) || !p->material || !p->writes_tex0 ||
      p->tex0 != p->material->source_tex0 || p->material->source_bytes != 0x405e0 ||
      p->material->cache_pool != 3 || p->material->width != 512 || p->material->height != 512 ||
      p->material->psm != 19 || !p->writes_clamp || p->clamp || !p->writes_tex1 || p->tex1 != 0x60 ||
      !p->inherits_scene_target || p->inherited_sampler || p->frame_mask || p->zbuf ||
      p->restores_scene_target || p->quad_count != 1 || p->quads[0].vertex_count != 4)
    return 0;
  for (unsigned i = 0; i < 4; i++) {
    const gh_effect_trans_vertex *v = &p->quads[0].vertices[i];
    if (v->rgba != 0x80808080u || v->z || v->q != 1 || v->u12_4 || v->v12_4 ||
        v->s != ((i & 1) ? 1.f : 0.f) || v->t != ((i & 2) ? .875f : 0.f))
      return 0;
  }
  return p->quads[0].vertices[1].x12_4 - p->quads[0].vertices[0].x12_4 == 514 * 16 &&
         p->quads[0].vertices[2].y12_4 - p->quads[0].vertices[0].y12_4 == 449 * 16 &&
         p->quads[0].vertices[0].x12_4 == p->quads[0].vertices[2].x12_4 &&
         p->quads[0].vertices[1].x12_4 == p->quads[0].vertices[3].x12_4 &&
         p->quads[0].vertices[0].y12_4 == p->quads[0].vertices[1].y12_4 &&
         p->quads[0].vertices[2].y12_4 == p->quads[0].vertices[3].y12_4;
}
#endif

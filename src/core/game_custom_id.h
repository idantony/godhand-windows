#ifndef GH_GAME_CUSTOM_ID_H
#define GH_GAME_CUSTOM_ID_H
#include "id_layout_rotation.h"
#include <fenv.h>
#include <math.h>
#include <string.h>

/* CustomIDWork owns animation clocks only. IDBase owns the entry and
 * computes its final per-frame draw values after the custom updates. */
typedef struct {
  gh_id_entry *entry;
  float base_x, base_y;
  uint32_t base_color;
  int8_t base_layer;
  uint32_t offset_flags, color_flags, scale_flags;
  float offset_from, offset_to, scale_from, scale_to;
  uint32_t color_from, color_to;
  uint16_t offset_count, offset_frame, color_count, color_frame, scale_count, scale_frame;
} gh_custom_id_work;

static inline void gh_custom_id_construct_002d5d60(gh_custom_id_work *w)
{
  if (w)
    memset(w, 0, sizeof(*w));
}

static inline int gh_custom_id_initialize_002d5da8(gh_custom_id_work *w, gh_id_entry *entry)
{
  if (!w || !entry)
    return 0;
  w->entry = entry;
  w->base_x = entry->pos_x;
  w->base_y = entry->pos_y;
  w->base_color = entry->color_base;
  w->base_layer = entry->layer;
  return 1;
}

static inline void gh_custom_id_display_002d6490(gh_custom_id_work *w, unsigned show)
{
  if (!w || !w->entry)
    return;
  if (show == 1)
    w->entry->flags &= ~UINT32_C(0x20000000);
  else
    w->entry->flags |= UINT32_C(0x20000000);
}

static inline void gh_custom_id_integer_002d6548(gh_custom_id_work *w, uint32_t value)
{
  if (w && w->entry)
    w->entry->seed = value;
}

static inline int gh_custom_id_offset_x_002d66d0(gh_custom_id_work *w, int32_t x)
{
  if (!w || !w->entry)
    return 0;
  w->offset_flags = 0;
  w->entry->off_x = (float)x;
  return 1;
}

static inline int gh_custom_id_offset_y_002d66f8(gh_custom_id_work *w, int32_t y)
{
  if (!w || !w->entry)
    return 0;
  w->offset_flags = 0;
  w->entry->off_y = (float)y;
  return 1;
}

/* Both axes share one clock. Unlike color/scale these setters do not
 * replace zero duration with one. Refuse it before the original DIV.S. */
static inline int gh_custom_id_lerp_x_002d6768(gh_custom_id_work *w, int32_t from, int32_t to,
                                               uint16_t frames)
{
  if (!w || !w->entry || !frames)
    return 0;
  w->offset_flags = 3;
  w->offset_from = (float)from;
  w->offset_to = (float)to;
  w->offset_count = frames;
  w->offset_frame = 0;
  return 1;
}

/* Original2D67B0/2D6838 periodic offsets share the original phase clock. */
static inline int gh_custom_id_sine_x_002d67b0(gh_custom_id_work *w, int32_t amplitude, uint16_t step)
{
  if (!w || !w->entry)
    return 0;
  w->offset_flags = 5;
  w->offset_from = (float)amplitude;
  w->offset_count = step;
  w->offset_frame = 0;
  return 1;
}
static inline int gh_custom_id_sine_y_002d6838(gh_custom_id_work *w, int32_t amplitude, uint16_t step)
{
  if (!w || !w->entry)
    return 0;
  w->offset_flags = 17;
  w->offset_to = (float)amplitude;
  w->offset_count = step;
  w->offset_frame = 0;
  return 1;
}
static inline void gh_custom_id_offset_reset_002d6870(gh_custom_id_work *w)
{
  if (w && w->entry) {
    w->offset_flags = 0;
    w->entry->off_x = w->entry->off_y = 0;
  }
}
static inline int gh_custom_id_lerp_y_002d67f0(gh_custom_id_work *w, int32_t from, int32_t to,
                                               uint16_t frames)
{
  if (!gh_custom_id_lerp_x_002d6768(w, from, to, frames))
    return 0;
  w->offset_flags = 9;
  return 1;
}

static inline int gh_custom_id_color_lerp_002d68d8(gh_custom_id_work *w, uint32_t from, uint32_t to,
                                                   uint16_t frames)
{
  if (!w || !w->entry)
    return 0;
  w->color_flags = 3;
  w->color_from = from;
  w->color_to = to;
  w->color_count = frames ? frames : 1;
  w->color_frame = 0;
  return 1;
}

static inline int gh_custom_id_color_loop_002d6910(gh_custom_id_work *w, uint32_t from, uint32_t to,
                                                   uint16_t step)
{
  if (!gh_custom_id_color_lerp_002d68d8(w, from, to, step))
    return 0;
  w->color_flags = 5;
  return 1;
}

static inline void gh_custom_id_color_reset_002d6948(gh_custom_id_work *w)
{
  if (w && w->entry) {
    w->color_flags = 0;
    w->entry->color_base = w->base_color;
  }
}

static inline int gh_custom_id_scale_lerp_002d6968(gh_custom_id_work *w, float from, float to,
                                                   uint16_t frames)
{
  if (!w || !w->entry || !isfinite(from) || !isfinite(to))
    return 0;
  w->scale_flags = 3;
  w->scale_from = from;
  w->scale_to = to;
  w->scale_count = frames ? frames : 1;
  w->scale_frame = 0;
  return 1;
}

static inline float gh_custom_id_lerp(float a, float b, float t)
{
  volatile float diff = b - a;
  volatile float offset = diff * t;
  return a + offset;
}

/* 2D5DE0..2D6488. The original advances before sampling. Compute into a
 * local state so an unsupported sine or a rejected clock cannot consume
 * a second offset frame on retry. */
static inline int gh_custom_id_move_002d5de0(gh_custom_id_work *w, uint32_t *pc)
{
  if (!w || !pc)
    return 0;
  *pc = 0;
  if (!w->entry || !(w->offset_flags | w->color_flags | w->scale_flags))
    return 1;
  if (w->offset_flags &&
      ((w->offset_flags != 3 && w->offset_flags != 9 && w->offset_flags != 5 && w->offset_flags != 17) ||
       ((w->offset_flags == 3 || w->offset_flags == 9) && w->offset_frame >= w->offset_count))) {
    *pc = 0x2d5ea8;
    return 0;
  }
  if (w->color_flags && ((w->color_flags != 3 && w->color_flags != 5) || !w->color_count ||
                         (w->color_flags == 3 && w->color_frame >= w->color_count))) {
    *pc = 0x2d6044;
    return 0;
  }
  if (w->scale_flags && (w->scale_flags != 3 || w->scale_frame >= w->scale_count)) {
    *pc = 0x2d6330;
    return 0;
  }
  fenv_t prior;
  *pc = 0x2d5de0;
  if (feholdexcept(&prior))
    return 0;
  if (fesetround(FE_TONEAREST)) {
    (void)fesetenv(&prior);
    return 0;
  }
  gh_custom_id_work next = *w;
  float offset = 0, scale = 0;
  uint32_t color = 0;
  int ok = 1;
  if (w->offset_flags) {
    if (w->offset_flags == 5 || w->offset_flags == 17) {
      next.offset_frame = (uint16_t)(w->offset_frame + w->offset_count);
      if (next.offset_frame >= 180)
        next.offset_frame -= 180;
      const uint32_t bits = 0x3c8efa35;
      float radians, sine, cosine;
      memcpy(&radians, &bits, 4);
      if (gh_id_sincos_reference((float)next.offset_frame * radians, &sine, &cosine)) {
        *pc = 0x1f7ef0;
        ok = 0;
      } else
        offset = sine * (w->offset_flags == 5 ? w->offset_from : w->offset_to);
    } else {
      ++next.offset_frame;
      offset = gh_custom_id_lerp(w->offset_from, w->offset_to, (float)next.offset_frame / w->offset_count);
      if (next.offset_frame >= w->offset_count)
        next.offset_flags = 0;
    }
  }
  if (w->color_flags) {
    float t = 0;
    if (w->color_flags == 5) {
      /* EE narrows to 16 bits and subtracts 180 at most once. */
      next.color_frame = (uint16_t)(w->color_frame + w->color_count);
      if (next.color_frame >= 180)
        next.color_frame -= 180;
      const uint32_t bits = 0x3c8efa35;
      float radians, unused;
      memcpy(&radians, &bits, sizeof(radians));
      if (gh_id_sincos_reference((float)next.color_frame * radians, &t, &unused)) {
        *pc = 0x1f7ef0;
        ok = 0;
      }
    } else {
      ++next.color_frame;
      t = (float)next.color_frame / w->color_count;
      if (next.color_frame >= w->color_count)
        next.color_flags = 0;
    }
    for (unsigned shift = 0; ok && shift < 32; shift += 8) {
      const int a = (int)((w->color_from >> shift) & 255u);
      const int b = (int)((w->color_to >> shift) & 255u);
      const float channel = gh_custom_id_lerp((float)a, (float)b, t);
      if (!isfinite(channel) || channel <= -2147483648.0f || channel >= 2147483648.0f) {
        *pc = 0x2d6228;
        ok = 0;
      } else {
        color |= (uint32_t)(uint8_t)(int32_t)channel << shift;
      }
    }
  }
  if (w->scale_flags) {
    ++next.scale_frame;
    scale = gh_custom_id_lerp(w->scale_from, w->scale_to, (float)next.scale_frame / w->scale_count);
    if (!isfinite(scale))
      ok = 0;
    if (next.scale_frame >= w->scale_count)
      next.scale_flags = 0;
  }
  if (fesetenv(&prior) || !ok)
    return 0;
  if (w->offset_flags == 3 || w->offset_flags == 5)
    w->entry->off_x = offset;
  if (w->offset_flags == 9 || w->offset_flags == 17)
    w->entry->off_y = offset;
  if (w->color_flags)
    w->entry->color_base = color;
  if (w->scale_flags)
    w->entry->scale_x = w->entry->scale_y = scale;
  *w = next;
  *pc = 0;
  return 1;
}
#endif

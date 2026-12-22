#include "skinned_mesh_transform2.h"
#include "skinned_mesh_blend.h"
#include <string.h>
#include <math.h>
#include <fenv.h>
#include <float.h>
#include <limits.h>
static float mul(float a,float b){volatile float n=a*b;return n;}
static float add(float a,float b){volatile float n=a+b;return n;}
static float sub(float a,float b){volatile float n=a-b;return n;}
static float divide(float a,float b){volatile float n=a/b;return n;}
static int finite(const float*p,size_t n){for(size_t i=0;i<n;i++)if(!isfinite(p[i]))return 0;return 1;}
static gh_static_mesh_status bad(gh_static_transform_frontier*f,uint32_t pc){if(f){f->ee_entry=0x154e98;f->vu_byte_pc=pc;}return GH_STATIC_UNSUPPORTED;}
static void transform(const float*m,const float*p,float*out){for(unsigned r=0;r<4;r++){float n=mul(m[r],p[0]);n=add(n,mul(m[4+r],p[1]));n=add(n,mul(m[8+r],p[2]));out[r]=add(n,m[12+r]);}}
/* VU FTOI4 saturates before the host integer conversion. A projected
 * multiply that overflows to signedInf has the same known integer result
 * whether the VU FMAC overflow mode preservesInf or clampsfiniteMax. */
static int fixed(float n,int32_t*out){if(isnan(n))return 0;if(n>=134217728.0f){*out=INT32_MAX;return 1;}if(n<=-134217728.0f){*out=INT32_MIN;return 1;}n=mul(n,16);*out=(int32_t)n;return 1;}
static int negative(float n){uint32_t bits;memcpy(&bits,&n,4);return (int)(bits>>31);}
/* Finite VU CLIP treats a zero/subnormal W as an exponent-zero boundary:
 * only a normal-magnitude XYZ component lies outside. Ordinary abs comparisons
 * would wrongly clip tiny denormal XYZ against zero. */
static uint8_t clip_flags(const float*p){uint8_t bits=0;float w=fabsf(p[3]);int tiny=w==0||fpclassify(w)==FP_SUBNORMAL;for(unsigned k=0;k<3;k++){int outside=tiny?fpclassify(p[k])==FP_NORMAL:fabsf(p[k])>w;if(outside)bits|=(uint8_t)(1u<<(k*2+(signbit(p[k])?1:0)));}return bits;}
/* Program 32, VU 04A8..0578. ERLENG is modeled as the reciprocal
 * of a binary32 Euclidean length, like the other finite CPU references. */
static int normalize32(float v[3])
{
  float sum = add(add(mul(v[0], v[0]), mul(v[1], v[1])), mul(v[2], v[2]));
  if (!isfinite(sum) || fpclassify(sum) != FP_NORMAL || sum <= 0)
    return 0;
  float inv = divide(1.0f, sqrtf(sum));
  for (unsigned i = 0; i < 3; i++)
    v[i] = mul(v[i], inv);
  return finite(v, 3);
}
static gh_static_mesh_status reflect32(const float camera[3], const float position[3],
                                       const float normal[3], float stq[3], gh_static_transform_frontier *f)
{
  float view[3], r[3];
  for (unsigned k = 0; k < 3; k++)
    view[k] = sub(camera[k], position[k]);
  if (!normalize32(view))
    return bad(f, 0x4b8);
  /* VU uses the blended normal directly, even with multiple skin weights. */
  float dot = add(add(mul(normal[0], view[0]), mul(normal[1], view[1])), mul(normal[2], view[2]));
  float twice = add(dot, dot);
  for (unsigned k = 0; k < 3; k++)
    r[k] = sub(mul(normal[k], twice), view[k]);
  if (!normalize32(r))
    return bad(f, 0x508);
  stq[0] = add(mul(0.5f, r[0]), 0.5f);
  stq[1] = sub(0, add(mul(0.5f, r[1]), 0.5f));
  stq[2] = 1;
  return GH_STATIC_OK;
}
static gh_static_mesh_status calculate(const float *camera, const gh_skinned_mesh_stream *s,
                                       const gh_skinned_mesh_batch *b, const gh_skinned_program2_inputs *in,
                                       gh_static_gs_vertex *out, uint32_t *indices,
                                       gh_static_geometry_result *result, gh_static_transform_frontier *f)
{
  float history[26][3], palette[42][16];
  uint8_t history_finite[26];
  size_t triangles = 0;
  memcpy(palette, in->palette, in->part_count * 64);
  for (size_t i = 0; i < b->logical_vertices; i++) {
    gh_skinned_mesh_vertex raw;
    gh_static_mesh_status e = gh_skinned_mesh_vertex_at(s, b->first_vertex + i, &raw);
    if (e)
      return e;
    gh_skinned_blend_result blended;
    uint32_t pc = 0;
    e = gh_skinned_mesh_blend_program2(&raw, palette, in->part_count, GH_STATIC_BINARY32_REFERENCE,
                                       &blended, &pc);
    if (e) {
      if (f) {
        f->ee_entry = 0x154e98;
        f->vu_byte_pc = pc;
      }
      return e;
    }
    /* ERLENG writes P at238, but this actual program never reads P. The
   * shared blend helper preserves original unnormalized signed8 normals. */
    const float *position = blended.position, *skin_normal = blended.normal;
    float screen[4], clip[4];
    transform(in->screen, position, screen);
    transform(in->clip, position, clip);
    if (!finite(screen, 4) || !finite(clip, 4) || !finite(skin_normal, 3))
      return bad(f, 0x290);
    /* No positive-W branch exists in either source program. DIV uses1/W.
   * Zero denominator yields signedfiniteMax in the pinned VU reference.
   * Subnormal/other overflow division domains remain explicit boundaries. */
    if (fpclassify(screen[3]) == FP_SUBNORMAL)
      return bad(f, 0x290);
    float q = screen[3] == 0 ? copysignf(FLT_MAX, screen[3]) : divide(1, screen[3]);
    if (!isfinite(q) || fpclassify(q) == FP_SUBNORMAL)
      return bad(f, 0x290);
    gh_static_gs_vertex vertex = {0};
    vertex.raw_control = (uint16_t)raw.raw_control;
    vertex.clip_flags = clip_flags(clip);
    vertex.adc = (vertex.raw_control & 0x8000u) != 0;
    history_finite[i] = 1;
    for (unsigned k = 0; k < 3; k++) {
      history[i][k] = mul(screen[k], q);
      if (k < 2 && !isfinite(history[i][k]))
        history_finite[i] = 0;
      if (!fixed(history[i][k], vertex.xyz_fixed4 + k))
        return bad(f, 0x418);
    }
    if (camera) {
      e = reflect32(camera, position, skin_normal, vertex.stq, f);
      if (e)
        return e;
    } else {
      for (unsigned k = 0; k < 2; k++) {
        vertex.stq[k] = mul(add(divide((float)raw.uv[k], 4096), in->uv[k]), q);
        if (!isfinite(vertex.stq[k]))
          return bad(f, 0x460);
      }
      vertex.stq[2] = q;
    }
    float response[4] = {0, 0, 0, 1};
    for (unsigned r = 0; r < 3; r++) {
      float n = mul(in->normal_light[r], skin_normal[0]);
      n = add(n, mul(in->normal_light[4 + r], skin_normal[1]));
      response[r] = add(n, mul(in->normal_light[8 + r], skin_normal[2]));
      if (response[r] < 0)
        response[r] = 0;
    }
    float light[4];
    transform(in->light_color, response, light);
    for (unsigned k = 0; k < 4; k++) {
      float color = mul(camera ? mul((float)raw.color[k], 1.0f / 128) : ((float)raw.color[k]),
                        in->normal_light[12 + k]);
      color = mul(color, k == 3 ? in->light_color[15] : light[k]);
      if (!isfinite(color))
        return bad(f, camera ? 0x618 : 0x458);
      if (camera) {
        /* 0520..0640 scales RGBA by 1/128 before tinting. The last MINI
      * limits all channels to one, while MAXx floors alpha alone. */
        if (k == 3 && color < 0)
          color = 0;
        if (color > 1)
          color = 1;
        color = mul(color, 128.0f);
      } else if (color > 255)
        color = 255;
      /* VU 4B8 converts signed, then 4D8 writes a PACKED RGBAQ lane.
    * The GIF consumes the low byte of each converted word. */
      const int32_t packed = color <= -2147483648.0f ? INT32_MIN : (int32_t)color;
      vertex.rgba[k] = (uint8_t)packed;
    }
    int32_t fog;
    if (!fixed(in->fog, &fog) || fog < 0 || fog > 4080)
      return bad(f, 0x418);
    vertex.fog_fixed4 = (uint16_t)fog;
    if (i >= 2) {
      vertex.triangle_tested = 1;
      /* FCAND combines all last3 CLIP results. RawADC or anyclip already
    * proves no GS triangle kick; its projected-cross sign cannot alter
    * that result and is not carried into the next triangle's new MACz. */
      if (vertex.adc || vertex.clip_flags || out[i - 1].clip_flags || out[i - 2].clip_flags)
        vertex.adc = 1;
      else {
        if (!history_finite[i] || !history_finite[i - 1] || !history_finite[i - 2])
          return bad(f, (vertex.raw_control & 0x7fffu) ? 0x4a8 : 0x490);
        float a[2], c[2];
        for (unsigned k = 0; k < 2; k++) {
          a[k] = sub(history[i - 2][k], history[i - 1][k]);
          c[k] = sub(history[i][k], history[i - 1][k]);
        }
        float area = (vertex.raw_control & 0x7fffu) ? sub(mul(c[0], a[1]), mul(c[1], a[0]))
                                                    : sub(mul(a[0], c[1]), mul(a[1], c[0]));
        if (!isfinite(area))
          return bad(f, (vertex.raw_control & 0x7fffu) ? 0x4a8 : 0x490);
        if (negative(area))
          vertex.adc = 1;
      }
      if (!vertex.adc) {
        uint32_t first = (uint32_t)i - 2, second = (uint32_t)i - 1;
        if (i & 1u) {
          uint32_t swap = first;
          first = second;
          second = swap;
        }
        indices[triangles * 3] = first;
        indices[triangles * 3 + 1] = second;
        indices[triangles * 3 + 2] = (uint32_t)i;
        triangles++;
      }
    }
    out[i] = vertex;
  }
  *result = (gh_static_geometry_result){b->logical_vertices, triangles, s->material,
                                        (uint16_t)((b->gif_strip[0] >> 47) & 0x7ff)};
  return GH_STATIC_OK;
}
static gh_static_mesh_status transform_skinned_batch(const gh_skinned_mesh_stream *s, size_t batch,
                                                     const gh_skinned_program2_inputs *in,
                                                     const float *camera, gh_static_transform_policy policy,
                                                     gh_static_gs_vertex *vertices, size_t capacity,
                                                     uint32_t *indices, size_t index_capacity,
                                                     gh_static_geometry_result *result,
                                                     gh_static_transform_frontier *f)
{
  if (f)
    *f = (gh_static_transform_frontier){0};
  if (!s || !in || !vertices || !indices || !result || !in->palette || !in->part_count ||
      in->part_count > 42 || policy != GH_STATIC_BINARY32_REFERENCE)
    return GH_STATIC_ARGUMENT;
  if (in->palette_bytes < in->part_count * 64 || !finite(in->screen, 16) || !finite(in->clip, 16) ||
      !finite(in->normal_light, 16) || !finite(in->light_color, 16) ||
      (camera ? !finite(camera, 3) : !finite(in->uv, 2)) || !isfinite(in->fog))
    return GH_STATIC_ARGUMENT;
  gh_skinned_mesh_batch b;
  gh_static_mesh_status e = gh_skinned_mesh_batch_at(s, batch, &b);
  if (e)
    return e;
  if (b.logical_vertices > 26)
    return GH_STATIC_BOUNDS;
  if (capacity < b.logical_vertices ||
      index_capacity < (b.logical_vertices > 2 ? (b.logical_vertices - 2) * 3 : 0))
    return GH_STATIC_BOUNDS;
  gh_static_gs_vertex output[26];
  uint32_t triangles[72];
  gh_static_geometry_result done;
  fenv_t env;
  if (feholdexcept(&env))
    return bad(f, 0);
  if (fesetround(FE_TONEAREST)) {
    fesetenv(&env);
    return bad(f, 0);
  }
  e = calculate(camera, s, &b, in, output, triangles, &done, f);
  if (fesetenv(&env))
    return bad(f, 0);
  if (!e) {
    memcpy(vertices, output, done.vertices * sizeof(*output));
    memcpy(indices, triangles, done.triangles * 3 * sizeof(*triangles));
    *result = done;
  }
  return e;
}
gh_static_mesh_status gh_skinned_transform_program2_batch(
    const gh_skinned_mesh_stream *s, size_t batch, const gh_skinned_program2_inputs *in,
    gh_static_transform_policy policy, gh_static_gs_vertex *vertices, size_t capacity, uint32_t *indices,
    size_t index_capacity, gh_static_geometry_result *result, gh_static_transform_frontier *f)
{
  return transform_skinned_batch(s, batch, in, NULL, policy, vertices, capacity, indices, index_capacity,
                                 result, f);
}
gh_static_mesh_status
gh_skinned_transform_program32_batch(const gh_skinned_mesh_stream *s, size_t batch,
                                     const gh_skinned_program2_inputs *in, const float camera[3],
                                     gh_static_transform_policy policy, gh_static_gs_vertex *vertices,
                                     size_t capacity, uint32_t *indices, size_t index_capacity,
                                     gh_static_geometry_result *result, gh_static_transform_frontier *f)
{
  if (!camera)
    return GH_STATIC_ARGUMENT;
  return transform_skinned_batch(s, batch, in, camera, policy, vertices, capacity, indices, index_capacity,
                                 result, f);
}

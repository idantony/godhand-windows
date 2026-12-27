#ifndef GH_MODEL_RENDERER_H
#define GH_MODEL_RENDERER_H
#include "../assets/static_mesh_transform.h"
#include "../core/game_stage.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct gh_model_renderer gh_model_renderer;
typedef enum {GH_MODEL_GPU_OK,GH_MODEL_GPU_ARGUMENT,GH_MODEL_GPU_UNSUPPORTED,GH_MODEL_GPU_MEMORY,GH_MODEL_GPU_FAILURE} gh_model_gpu_error;
/* Explicit bounded native raster reference. It consumes recovered post-VU
 * PACKED XYZF2 values, not a guest DMA stream or a PS2 instruction runtime.
 * Float interpolation is a native reference, not a hardware-bitexact claim. */
typedef struct {
 uint64_t test,alpha,tex1,clamp;
 uint32_t xy_offset_x16,xy_offset_y16,fog_rgb;
 uint16_t primitive;
 uint8_t frame_psm,zbuf_psm,z_write,colclamp,dthe,fba,pabe;
 uint8_t native_float_reference;
 /* TEX0 TCC1 profile:0 MODULATE,3 HIGHLIGHT2. Other functions are strict.
  * The selector belongs to this draw, not the cached texture image. */
 uint8_t texture_function;
 /* FFFFFFFF preserves all framebuffer channels while running alpha and Z
  * tests. FF000000 preserves destination alpha for the flat strip and warp. */
 uint32_t frame_mask;
} gh_model_draw_state;
gh_model_gpu_error gh_model_renderer_create(unsigned width,unsigned height,gh_model_renderer **);
void gh_model_renderer_destroy(gh_model_renderer *);
/* Actual decoded TM3 material, raw GS alpha. A successful call creates a real
 * D3D texture/view; cache_id is the same stage owner's nonrecycled identity. */
gh_model_gpu_error gh_model_renderer_upload(gh_model_renderer *,const gh_stage_material *,uint32_t *texture);
/* Dedicated original R00715BCF0 TCC0 member; generic sprite admission stays TCC1. */
gh_model_gpu_error gh_model_renderer_upload_r007_background(gh_model_renderer *, const gh_stage_material *,
                                                            uint32_t *texture);
gh_model_gpu_error gh_model_renderer_draw_r007_background(gh_model_renderer *, const gh_model_draw_state *,
                                                          uint32_t texture,
                                                          const gh_static_gs_vertex vertices[4]);
void gh_model_renderer_reset_resources(gh_model_renderer *);
gh_model_gpu_error gh_model_renderer_begin(gh_model_renderer *,uint32_t clear_rgb,uint32_t clear_z);
/* Triangle-list indices are the original post-VU strip/fan equivalent, in
 * original kick order. Caller preserves original OT group/setup traversal.
 * All referenced inputs validate before GPU mutation; failures never acknowledge
 * draws. Carry vertices unused by the recovered indices are not consumed.
 * Known CT32 / Z16S surface, no dither, CLAMP0 repeat, TFX0or3/TCC1, MXL0 and
 * matching base min/mag filtering (including mip modes clamped to level0).
 * HIGHLIGHT2 adds vertex alpha to modulatedRGB and keeps texture alpha.
 * XYZF2 extracts low16XY, bits4..27 Z and bits4..11 fog. */
/* Full packed16 XY minus the actual16-bit offsets is retained; exact wide
 * integer edge tests preserve coverage for large/offscreen triangles. */
gh_model_gpu_error gh_model_renderer_draw(gh_model_renderer *,const gh_model_draw_state *,uint32_t texture,
 const gh_static_gs_vertex *,size_t vertex_count,const uint32_t *indices,size_t index_count);
/* 15BCF0 and 2FEC38 use XYZ2 with a full unsigned Z at each corner of the strip.
 * Only XY, STQ and RGBA use the shared model vertex fields here. */
gh_model_gpu_error gh_model_renderer_draw_xyz2_sprite(gh_model_renderer *,const gh_model_draw_state *,
 uint32_t texture,const gh_static_gs_vertex vertices[4],const uint32_t xyz2_z[4]);
/* TEX0=0 samples the 1x1 CT32 view at GS display base zero. TCC0 uses
 * the vertex alpha for MODULATE, alpha testing and blending. */
gh_model_gpu_error gh_model_renderer_draw_display_texel(gh_model_renderer *,
 const gh_model_draw_state *,uint32_t tex0_zero_rgba,
 const gh_static_gs_vertex *,size_t vertex_count,const uint32_t *indices,size_t index_count);
/* The mode1 warp samples a 256x224 capture in the 256x256 CT24
 * texture with TEXA TA0=128 and AEM=0. Draw the original four fan triangles
 * using the same scene color, depth and rasterization as world packets. */
gh_model_gpu_error gh_model_renderer_draw_scene_warp(gh_model_renderer *,
 const gh_model_draw_state *, const uint8_t *captured_rgba, size_t bytes, uint64_t texa,
 const gh_static_gs_vertex vertices[6]);
/* Base-zero CT24. The previous display copy owns rows0..447 and the live
 * scene FRAME FBP0x70 aliases rows448..511 at FBW8. */
gh_model_gpu_error gh_model_renderer_draw_display_warp(gh_model_renderer *,
 const gh_model_draw_state *, const uint8_t *captured_rgba, size_t bytes, uint64_t texa,
 const gh_static_gs_vertex vertices[6]);
/* ADC-filtered PRIM54 trail triangles already in original packet order. */
gh_model_gpu_error gh_model_renderer_draw_trail(gh_model_renderer *,const gh_model_draw_state *,
 uint32_t texture,const gh_static_gs_vertex *,size_t vertex_count,const uint32_t *indices);
/* Packed RGBA8 in top-to-bottom row order. Pass NULL and zero for color-only readback. */
gh_model_gpu_error gh_model_renderer_readback(gh_model_renderer *,uint8_t *rgba,size_t rgba_bytes,uint32_t *z,size_t z_count);
/* Opt-in bounded observational audit; never skips GPU work. site must have static lifetime. */
void gh_model_renderer_audit_context(gh_model_renderer *,uint64_t tick,uint64_t frame,const char *site,uint32_t pc,uint32_t kind,uint32_t source,uint32_t destination);
/* Replace the active scene color with a complete packed RGBA8 image. All
 * four channels are raw bytes, including GS alpha. Subsequent draws use the
 * existing color UAV, depth, and cached material handles. Call after begin
 * on the renderer's owning thread. */
gh_model_gpu_error gh_model_renderer_replace_color(gh_model_renderer *,const uint8_t *rgba,size_t rgba_bytes);
/* Replace both active scene planes after begin on the owning thread.
 * The buffers must hold full packed RGBA8 and one raw uint32 depth per pixel. */
gh_model_gpu_error gh_model_renderer_replace_surface(gh_model_renderer *, const uint8_t *rgba,
 size_t rgba_bytes, const uint32_t *depth, size_t depth_count);
#ifdef __cplusplus
}
#endif
#endif

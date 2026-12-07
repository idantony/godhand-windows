#ifndef GH_GAME_ACTOR_MODEL_NODES_H
#define GH_GAME_ACTOR_MODEL_NODES_H
#include "game_actor_packets.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {size_t header_offset[2],constants_offset[2],palette_offset[2],part_table_offset,bytes;
 uint32_t object_program[2],node_selector[2],palette_unpack,fog_rgb;
 uint64_t dma_constants,cycle,gif,gs_fog_register,dma_palette,ret;
 uint32_t flush,direct,mscnt;const gh_actor_part *parts;size_t part_count;uint8_t ready;
 /* Explicit native factory witness, default UNKNOWN. Not inferred by setupModel. */
 const gh_actor_model *auxiliary_owner;uint8_t auxiliary_constructor_bound,auxiliary_absent_mask;
} gh_actor_object_packets;
/* Caller explicitly certifies original1495A0 constructor path; no reset of
 * an already-published positive/unknown auxiliary owner is allowed. */
gh_actor_model_status gh_actor_model_aux_bind_constructor_empty_001495a0(gh_actor_model *);

gh_actor_model_status gh_actor_model_object_packet(const gh_actor_model *,const gh_actor_object_packets **);
/* SAME object packet allocation; returned span is borrowed until model release.
 * Does not allocate, resolve guest pointers, or acknowledge DMA execution. */
gh_actor_model_status gh_actor_model_object_span(gh_actor_model *,size_t offset,size_t bytes,uint8_t **);
/* Same node program-ref owner. HIGH80000000 suppresses the MPG upload,
 * independently of the low8 program identity. This never executes a kernel. */
gh_actor_model_status gh_actor_model_node_program_get(const gh_actor_model *,unsigned,unsigned parity,uint32_t *);
gh_actor_model_status gh_actor_model_node_program_set(gh_actor_model *,unsigned,unsigned parity,uint32_t);
gh_actor_model_status gh_actor_model_object_program_reset(gh_actor_model *,unsigned parity);
/* Narrow originalconsumer flag writes, onlynode380/410, SAMEreadyowner. */
gh_actor_model_status gh_actor_model_node_or_flags(gh_actor_model *,unsigned index,uint16_t offset,uint32_t value);
/* Same bounded node owner, for original visibility bit set/clear consumers. */
gh_actor_model_status gh_actor_model_node_mask_flags(gh_actor_model *,unsigned index,uint16_t offset,uint32_t and_mask,uint32_t or_mask);
/* Bounded original node RGB consumer; preserves node alpha at +3AC. */
gh_actor_model_status gh_actor_model_node_set_rgb(gh_actor_model *,unsigned index,const uint32_t rgb_bits[3]);
/* Actual REL3258 no-secondary path: same native nodes' four tint words. */
gh_actor_model_status gh_actor_model_set_all_node_tints(gh_actor_model *, const uint32_t rgba_bits[4]);
/* Shared149738 continuation. Public callers use initialize, not a second init. */
gh_actor_model_status gh_actor_model_build_nodes(gh_actor_model *,gh_static_transform_policy,int *);
gh_actor_model_status gh_actor_model_release_nodes(gh_actor_model *);
gh_actor_model_status gh_actor_model_packet_at(const gh_actor_model *,unsigned,const gh_actor_node_packets **);
typedef struct {
 gh_actor_model *owner;
 size_t node;
 unsigned part;
 uint8_t stage,node_started,part_started;
} gh_actor_model_retirement;
/* Ordered 1496C0 for complete PL00, PL01, and admitted R100 OM models. Original object packet, each node,
 * then each part, all on the existing owners. Holds position on a failed free. */
gh_actor_model_status gh_actor_model_retire_pl00_001496c0(gh_actor_model *,
 gh_actor_model_retirement *,uint32_t *frontier);
gh_actor_model_status gh_actor_model_retire_001496c0(gh_actor_model *,
 gh_actor_model_retirement *,uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif

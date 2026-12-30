/* Original EMA5 28AC58 model and 2897F0 prefix. Included only by
 * game_enemy_2a2_init.c; shared storage does not select EMA2 behavior. */
#include "game_enemy_row2.h"
#include "game_actor_model_material.h"

static gh_actor_model_status ema5_model_0028ac58(gh_enemy_model *s, gh_title_player_view *root,
                                                 const gh_object_view *resource,
                                                 const gh_enemy2a2_init_bindings *b, int *original_return)
{
  *original_return = 0;
  s->frontier = 0;
  uint16_t kind;
  memcpy(&kind, root->bytes + 0x2fe, sizeof kind);
  unsigned occurrence;
  gh_actor_model_status status =
      gh_enemy_model_occurrence_002ddea0(kind, word(root->bytes + 0x564), &occurrence);
  if (status) {
    s->frontier = 0x2ddea0;
    return status;
  }
  if (s->stage && (s->resource != resource->bytes || s->occurrence != occurrence ||
                   (s->model.bound && s->model.root.bytes != root->bytes)))
    return GH_ACTOR_MODEL_BUSY;
  if (!s->stage) {
    /* 28AC84:1595E8(a1=0), independent of the MD occurrence. */
    put(root->bytes + 0x424, 0);
    gh_bundle_error error =
        gh_enemy_bundle_find(resource->bytes, resource->file_extent, "MD", occurrence, &s->geometry);
    if (error && error != GH_BUNDLE_NOT_FOUND) {
      s->frontier = 0x31ccf0;
      return GH_ACTOR_MODEL_BOUNDS;
    }
    error = gh_enemy_bundle_find(resource->bytes, resource->file_extent, "TM3", occurrence, &s->texture);
    if (error && error != GH_BUNDLE_NOT_FOUND) {
      s->frontier = 0x31ccf0;
      return GH_ACTOR_MODEL_BOUNDS;
    }
    const uint32_t dep = word(root->bytes + 0x564), flags = word(root->bytes + 0x155c);
    unsigned txe_index = dep == 0x2a7 ? 0u : dep == 0x2a9 ? 1u : 2u;
    const unsigned mask = dep == 0x2ab ? flags & 3u : (dep == 0x2a7 || dep == 0x2a9) ? flags & 1u : 0u;
    if (mask) {
      gh_bundle_entry txe = {0};
      error = gh_enemy_bundle_find(resource->bytes, resource->file_extent, "TXE", txe_index, &txe);
      if (error && error != GH_BUNDLE_NOT_FOUND) {
        s->frontier = 0x31ccf0;
        return GH_ACTOR_MODEL_BOUNDS;
      }
      /* The original uses these directory offsets, not another TXE tag
       * occurrence which merely happens to contain equivalent names. */
      if (txe.bytes &&
          (resource->file_extent < 0x50 || txe.offset != word(resource->bytes + 0x44 + 4u * txe_index))) {
        s->frontier = 0x149ad8;
        return GH_ACTOR_MODEL_UNSUPPORTED;
      }
      for (unsigned row = 0; row < 2; ++row) {
        if (!(mask & (1u << row)))
          continue;
        put(root->bytes + 0x254, word(root->bytes + 0x254) | 0x10000000u);
        uint8_t mapped[16];
        int applied = 0;
        status = gh_actor_texture_exchange_00149ad8(&s->texture, &txe, row, mapped, &applied);
        if (status) {
          s->frontier = 0x149ad8;
          return status;
        }
        /* Original149B64 clears all sixteen slots on each successful
         * exchange. A second 2AB row replaces, rather than merges, row0. */
        if (applied)
          memcpy(root->bytes + 0x2d4, mapped, sizeof mapped);
      }
    }
    s->resource = resource->bytes;
    s->occurrence = occurrence;
    s->stage = 1;
  }
  if (!s->texture.bytes) {
    s->stage = 2; /* 28ADDC: genuine original NULL-texture return. */
    return GH_ACTOR_MODEL_OK;
  }
  status = gh_actor_model_bind_packet_inputs(&s->model, b->packet_heap, b->fog);
  if (status)
    return status;
  status = gh_actor_model_initialize_00149738(&s->model, root, b->work, b->pools,
                                              s->geometry.bytes ? &s->geometry : NULL, &s->texture, 0, 0,
                                              b->policy, original_return);
  s->frontier = s->model.frontier;
  if (!status)
    s->stage = 2;
  return status;
}

gh_actor_model_status gh_enemy_ema5_initialize_prefix_002897f0(
    gh_enemy2a2_init *s, gh_title_player_view *root, const gh_enemy_request *request, uint32_t argument,
    const gh_object_view *resource, const gh_enemy2a2_init_bindings *bindings, int *original_return)
{
  if (!s || !root || !root->bytes || root->size < 0x1600u || !request || !resource || !bindings ||
      !bindings->work || !bindings->pools || !bindings->packet_heap || !bindings->fog ||
      !bindings->cockpit || !bindings->random || !original_return)
    return GH_ACTOR_MODEL_ARGUMENT;
  *original_return = 0;
  uint8_t *p = root->bytes;
  uint16_t kind;
  memcpy(&kind, p + 0x2fe, sizeof kind);
  if (!gh_enemy_ema5_is_entry(request, bindings->work->room) || kind != 0x2a5 ||
      request->object_kind != kind || root->original_vtable214 != 0x448e20 ||
      root->original_kind4ac != 0x448db0 || word(p + 0x214) != 0x448e20 || word(p + 0x4ac) != 0x448db0) {
    s->frontier = 0x2897f0;
    return GH_ACTOR_MODEL_UNSUPPORTED;
  }
  if (resource->kind != kind || !resource->bytes || !resource->file_extent_known ||
      resource->file_extent > resource->size || resource->file_extent != 1501120u)
    return GH_ACTOR_MODEL_ARGUMENT;
  if (s->stage &&
      (s->root != root || !gh_enemy_request_equal(&s->request, request) || s->argument != argument ||
       !same_bindings(&s->bindings, bindings) || s->resource.bytes != resource->bytes ||
       s->resource.file_extent != resource->file_extent || s->resource.kind != resource->kind ||
       s->resource.size != resource->size || s->resource.source.owner != resource->source.owner ||
       s->resource.source.owner_identity != resource->source.owner_identity ||
       s->resource.source.generation != resource->source.generation))
    return GH_ACTOR_MODEL_BUSY;
  s->frontier = 0;
  if (!s->stage) {
    s->root = root;
    s->request = *request;
    s->argument = argument;
    s->resource = *resource;
    s->bindings = *bindings;
    put(p + 0x1530, request->object_kind);
    memcpy(p + 0x1540, request->position_xyz, 12);
    put(p + 0x1550, request->yaw_bits);
    put(p + 0x1554, request->flags);
    put(p + 0x1558, request->dependency_kind);
    put(p + 0x155c, request->dependency_flags);
    p[0x1560] = request->appearance;
    p[0x1561] = request->entry_number;
    put(p + 0x564, request->dependency_kind);
    s->stage = REQUEST_WRITTEN;
  }
  if (s->stage == REQUEST_WRITTEN) {
    int model_return = 0;
    gh_actor_model_status status =
        ema5_model_0028ac58(&s->model, root, &s->resource, &s->bindings, &model_return);
    if (status) {
      s->frontier = s->model.frontier ? s->model.frontier : 0x28ac58;
      return status;
    }
    s->stage = model_return ? MODEL_READY : ORIGINAL_FALSE;
  }
  if (s->stage == ORIGINAL_FALSE)
    return GH_ACTOR_MODEL_OK;
  if (s->stage == MODEL_READY) {
    int base_return = 0;
    gh_actor_model_status status = gh_enemy_base_initialize_0028ebf0(
        &s->base, root, &s->request, argument, bindings->cockpit, bindings->random, &base_return);
    if (status) {
      s->frontier = s->base.frontier ? s->base.frontier : 0x28ebf0;
      return status;
    }
    /* 289898 ignores the base return value. */
    s->stage = BASE_READY;
  }
  if (s->stage == BASE_READY) {
    const uint16_t hp = 500;
    p[0x616] = 1;
    put(p + 0x110, 0x3f8ccccdu);
    put(p + 0x114, 0x3f8ccccdu);
    put(p + 0x118, 0x3f8ccccdu);
    memcpy(p + 0x548, &hp, sizeof hp);
    memcpy(p + 0x54a, &hp, sizeof hp);
    p[0x531] = 0;
    put(p + 0x2f4, 0);
    s->stage = HP_WRITTEN;
  }
  if (s->stage == HP_WRITTEN) {
    const uint32_t dep = word(p + 0x564);
    const size_t row = dep == 0x2a7 || dep == 0x2ab ? 0x78u : 0x50u;
    if (resource->file_extent < row + 8) {
      s->frontier = 0x289928;
      return GH_ACTOR_MODEL_BOUNDS;
    }
    s->motion_offset = word(resource->bytes + row);
    s->sequence_offset = word(resource->bytes + row + 4);
    s->stage = MOTION_SELECTED;
  }
  if (s->stage == MOTION_SELECTED) {
    gh_actor_motion_bindings motion = {.model = &s->model.model,
                                       .resource = s->resource.bytes,
                                       .resource_bytes = s->resource.file_extent,
                                       .work = s->bindings.work,
                                       .ik_globals = s->bindings.ik};
    /* First 2A8578 has no previous bound motion. Constructor begin
     * releases +570 and writes +574 before installing the first SEQ. */
    gh_actor_motion_status status =
        gh_actor_motion_begin_002a8578(&s->motion, &motion, s->motion_offset, s->sequence_offset, 0);
    if (status) {
      s->frontier = s->motion.frontier ? s->motion.frontier : 0x2a8578;
      return status == GH_ACTOR_MOTION_ARGUMENT ? GH_ACTOR_MODEL_ARGUMENT
             : status == GH_ACTOR_MOTION_BOUNDS ? GH_ACTOR_MODEL_BOUNDS
             : status == GH_ACTOR_MOTION_BUSY   ? GH_ACTOR_MODEL_BUSY
                                                : GH_ACTOR_MODEL_UNSUPPORTED;
    }
    s->stage = MOTION_READY;
  }
  if (s->stage != MOTION_READY) {
    s->frontier = 0x2897f0;
    return GH_ACTOR_MODEL_UNSUPPORTED;
  }
  /* Prefix completion only. The virtual initializer has yet to run the
   * real 157C18 / pose / hit-area / solid / mesh and final loot stages. */
  s->frontier = 0x157c18;
  *original_return = 1;
  return GH_ACTOR_MODEL_OK;
}

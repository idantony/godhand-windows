#include "game_actor_motion_r701_em26_pair.h"
#include "game_actor_sequence.h"
typedef struct {
  const gh_enemy_entry *lender;
  unsigned calls;
} stage78_em26_extent_probe;
static gh_actor_motion_status stage78_em26_extent_sound(void *opaque, const gh_motion_sound_request *r,
                                                        uint32_t *handle, uint32_t *pc)
{
  stage78_em26_extent_probe *seen = opaque;
  gh_sequence_sound_proof proof;
  gh_actor_motion *m = (gh_actor_motion *)r->sequence_owner;
  C(m && m->b.resource_bytes == seen->lender->resource.size &&
    m->original_call.resource_bytes == seen->lender->resource.size);
  C(gh_actor_motion_sequence_sound_proof(r, &proof) && proof.resource == seen->lender->resource.bytes &&
    proof.resource_bytes == seen->lender->resource.file_extent &&
    proof.resource_bytes <= m->b.resource_bytes && !proof.record_index && proof.source_program == 206 &&
    proof.program == 206 && !proof.bank && proof.sequence_offset == m->sequence_offset);
  const gh_actor_motion_invocation call = m->original_call;
  m->original_call.resource_bytes = seen->lender->resource.size + 1;
  C(!gh_actor_motion_sequence_sound_proof(r, &proof));
  m->original_call = call;
  const size_t allocated = m->b.resource_bytes;
  m->b.resource_bytes = allocated + 1;
  C(!gh_actor_motion_sequence_sound_proof(r, &proof));
  m->b.resource_bytes = allocated;
  gh_motion_sound_request copied = *r;
  C(!gh_actor_motion_sequence_sound_proof(&copied, &proof));
  C(gh_actor_motion_sequence_sound_proof(r, &proof) && !proof.record_index &&
    proof.resource_bytes == seen->lender->resource.file_extent);
  ++seen->calls;
  *handle = 0;
  *pc = 0;
  return GH_ACTOR_MOTION_OK;
}

/*Reuse stage78's actual EMS/factory EM26 and a real PL00 model prefix.
 *No copied enemy, resource rows, guest pointer or synthesized MOT/SEQ. */
static void stage78_check_em26_player_pair(gh_disc *disc, gh_enemy_actor *a, const gh_motion_ik_globals *ik)
{
  if (word(a->entry.object.view.bytes + 0x564) != 0x226)
    return;
  const gh_enemy_entry *e = &a->entry;
  C(gh_r701_em26_pair_lender(e, e->b.work));
  size_t bytes;
  uint8_t *pl = load(disc, "pl/pl00.dat", &bytes);
  const uint64_t pl_hash = hash(pl, bytes), enemy_hash = hash(e->resource.bytes, e->resource.file_extent);
  gh_bundle bundle;
  gh_bundle_entry md, tm;
  C(!gh_bundle_open(pl, bytes, &bundle) && !gh_bundle_find(&bundle, "MD", 0, &md) &&
    !gh_bundle_find(&bundle, "TM3", 0, &tm));
  uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
  gh_title_player_view view;
  C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &view));
  put(raw + 0x2fc, 0x01000000);
  put(raw + 0x2f4, 0xc01);
  raw[0x570] = raw[0x571] = 255;
  gh_actor_model model = {0};
  int original = 0;
  C(gh_actor_model_initialize_00149738(&model, &view, e->b.work, e->b.pools, &md, &tm, 0, 0,
                                       GH_STATIC_BINARY32_REFERENCE,
                                       &original) == GH_ACTOR_MODEL_UNSUPPORTED &&
    model.parts_ready && model.native_identity == &model);
  gh_actor_motion_bindings b = {.model = &model,
                                .work = e->b.work,
                                .resource = e->resource.bytes,
                                .resource_bytes = e->resource.size,
                                .ik_globals = ik,
                                .borrowed_resource_owner = &e->initialize.model.model,
                                .borrowed_resource_entry = e,
                                .borrowed_resource_pools = e->b.pools,
                                .borrowed_resource_handle = e->handle};
  /*EM26 uses the live registered lender path; MD1's retirement snapshot
  *is intentionally not manufactured for this MD2 pair. */
  C(!gh_actor_motion_capture_borrowed_resource(&b, &e->initialize.model.model) &&
    !b.borrowed_resource_snapshot_known);
  /*Both call phases and their retained sample phases use the same authored pair. */
  const unsigned rows[] = {0x102c, 0x1014, 0x1024, 0x101c};
  for (unsigned phase = 0; phase < 8; phase++) {
    raw[0x2f6] = (uint8_t)phase;
    const unsigned row = rows[phase / 2], start = phase >= 4 ? 0x3f800000u : 0u,
                   blend = phase >= 4 ? 3u : 0u;
    const size_t mot = word(e->resource.bytes + row), seq = word(e->resource.bytes + row + 4);
    C(gh_r701_em26_pair_parameters(&b, mot, seq, start, blend, 0));
    C(gh_actor_motion_parameters_supported(&b, mot, seq, start, blend, 0));
    C(!gh_r701_em26_pair_parameters(&b, mot, seq + 1, start, blend, 0));
    C(!gh_r701_em26_pair_parameters(&b, mot, seq, start, blend, 2));
  }
  raw[0x2f6] = 0;
  const size_t mot = word(e->resource.bytes + 0x102c), seq = word(e->resource.bytes + 0x1030);
  const uint64_t before = hash(raw, sizeof(raw));
  gh_actor_motion_bindings denied = b;
  denied.borrowed_resource_owner = &model; /*Valid native PL00 is not this registered lender. */
  C(!gh_r701_em26_pair_parameters(&denied, mot, seq, 0, 0, 0) &&
    !gh_actor_motion_parameters_supported(&denied, mot, seq, 0, 0, 0));
  denied = b;
  denied.borrowed_resource_handle = UINT32_MAX;
  C(!gh_r701_em26_pair_parameters(&denied, mot, seq, 0, 0, 0) &&
    !gh_actor_motion_parameters_supported(&denied, mot, seq, 0, 0, 0));
  C(hash(raw, sizeof(raw)) == before && hash(e->resource.bytes, e->resource.file_extent) == enemy_hash);
  /*The silent15-frame opening can exercise the real borrow/C1 without audio or
  *camera mocks. Re-enter via2A8578's existing release/call cursor. */
  gh_actor_motion motion = {0};
  C(!gh_actor_motion_begin_parameters_002a8578(&motion, &b, mot, seq, 0, 0, 0) && motion.complete &&
    motion.motion.frames == 15 && motion.sequence_offset == seq);
  gh_actor_motion_call call = {0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&call, &motion, &b, mot, seq, 0, 0, 0, 1) &&
    !gh_actor_motion_call_step_002a8578(&call) && call.complete && motion.original_call.complete &&
    motion.original_call.release_previous == 1 && motion.original_call.resource == e->resource.bytes &&
    motion.original_call.motion_offset == mot && motion.original_call.candidate_offset == seq);
  /* Real PL0C phase4 C1 retains the allocation; its phase5 sound proof
   * reports file_extent, including exactly aligned fixture resources.
   * Record index zero is a valid first record. */
  C(e->resource.size >= e->resource.file_extent);
  stage78_em26_extent_probe extent_probe = {e, 0};
  raw[0x2f6] = 4;
  b.sound = stage78_em26_extent_sound;
  b.sound_context = &extent_probe;
  call = (gh_actor_motion_call){0};
  C(!gh_actor_motion_call_open_parameters_002a8578(&call, &motion, &b, word(e->resource.bytes + 0x1024),
                                                   word(e->resource.bytes + 0x1028), 0x3f800000u, 3, 0,
                                                   1) &&
    !gh_actor_motion_call_step_002a8578(&call) && call.complete);
  raw[0x2f6] = 5;
  uint32_t proof_pc = 0;
  /* Process the actual start-frame1 first. This publishes +3A8 from
   * the SEQ speed, as normal sampling does before frame2's cue. */
  C(word(raw + 0x430) == 0x3f800000u);
  C(!gh_actor_motion_sequence_002c7fd0(&motion, 1, GH_STATIC_BINARY32_REFERENCE, &proof_pc) && !proof_pc &&
    !extent_probe.calls);
  put(raw + 0x430, 0x40000000u);
  C(!gh_actor_motion_sequence_002c7fd0(&motion, 1, GH_STATIC_BINARY32_REFERENCE, &proof_pc) && !proof_pc &&
    extent_probe.calls == 1);
  C(!gh_actor_model_release(&model));
  C(hash(pl, bytes) == pl_hash && hash(e->resource.bytes, e->resource.file_extent) == enemy_hash);
  free(pl);
}

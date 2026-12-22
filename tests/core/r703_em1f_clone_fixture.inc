#include "game_enemy_em1f_clone.h"
#include "game_enemy_row2.h"
/* Real R703 EMS primary and real disc MD0; no fabricated actor publication.
 * Exercise260890's child2905D0 construction call independently of EMS Move. */
static void verify_r703_em1f_clone_entry(gh_enemy_actor *parent, const gh_enemy_actor_bindings *b)
{
  gh_enemy_entry *e = &parent->entry;
  gh_game_init_state *init = b->entry.init;
  const gh_game_mt original_random = init->random;
  const uint8_t original_serial = *b->entry.factory_serial;
  C(gh_enemy_entry_is_em1f_primary(e) && !gh_enemy_entry_model_is_em1f_clone(&e->initialize.model.model));
  gh_enemy_em1f_parent witness = {.pools = e->b.pools,
                                  .entry = e,
                                  .object = &e->object,
                                  .view = &e->object.view,
                                  .init = e->b.init,
                                  .work = e->b.work,
                                  .source = e->resource.source,
                                  .handle = e->handle};
  gh_enemy_request request = {.object_kind = 0x21f,
                              .dependency_kind = 0x21f,
                              .flags = 0x040c0000u,
                              .appearance = 18,
                              .entry_number = 0xff};
  memcpy(request.position_xyz, e->object.view.alias_f0, 12);
  request.yaw_bits = word(e->object.view.bytes + 0x104);
  C(gh_enemy_em1f_clone_request(&request, 0x703));
  for (unsigned bad = 0; bad < 8; bad++) {
    gh_enemy_request wrong = request;
    uint16_t room = 0x703;
    switch (bad) {
    case 0:
      wrong.object_kind = 0x21e;
      break;
    case 1:
      wrong.dependency_kind = 0x21e;
      break;
    case 2:
      wrong.flags ^= 1;
      break;
    case 3:
      wrong.dependency_flags = 1;
      break;
    case 4:
      wrong.entry_number = 0;
      break;
    case 5:
      wrong.appearance = 17;
      break;
    case 6:
      wrong.appearance = 23;
      break;
    default:
      room = 0x702;
      break;
    }
    C(!gh_enemy_em1f_clone_request(&wrong, room));
  }
  gh_enemy_entry proof = {0};
  proof.b = b->entry;
  proof.request = request;
  proof.argument = witness.handle;
  proof.em1f_parent = witness;
  proof.initialize.entry_parent = witness.view;
  C(gh_enemy_em1f_clone_parent(&proof) == &e->object.view);
  for (unsigned bad = 0; bad < 8; bad++) {
    const gh_enemy_em1f_parent saved = proof.em1f_parent;
    const uint32_t argument = proof.argument;
    switch (bad) {
    case 0:
      proof.argument ^= 1;
      break;
    case 1:
      proof.em1f_parent.handle ^= 1;
      break;
    case 2:
      proof.em1f_parent.view = NULL;
      break;
    case 3:
      proof.em1f_parent.pools = NULL;
      break;
    case 4:
      proof.em1f_parent.init = NULL;
      break;
    case 5:
      proof.em1f_parent.work = NULL;
      break;
    case 6:
      proof.em1f_parent.source.generation++;
      break;
    default:
      proof.em1f_parent.source.owner_identity = 0;
      break;
    }
    C(!gh_enemy_em1f_clone_parent(&proof));
    proof.argument = argument;
    proof.em1f_parent = saved;
    C(gh_enemy_em1f_clone_parent(&proof) == &e->object.view);
  }
  /* A live registry handle alone cannot turn an ordinary or clone actor
   * into the designated original primary. Restore every field immediately. */
  gh_game_title_player *primary = init->enemy_em1f_primary;
  init->enemy_em1f_primary = NULL;
  C(!gh_enemy_entry_is_em1f_primary(e) && !gh_enemy_em1f_clone_parent(&proof));
  init->enemy_em1f_primary = primary;
  uint8_t *p = e->object.view.bytes;
  const uint8_t role = p[0x615];
  p[0x615] = 0;
  C(!gh_enemy_entry_is_em1f_primary(e) && !gh_enemy_em1f_clone_parent(&proof));
  p[0x615] = role;
  const uint32_t route = word(p + 0x16d4);
  put(p + 0x16d4, route | 0x100000u);
  C(!gh_enemy_entry_is_em1f_primary(e) && !gh_enemy_em1f_clone_parent(&proof));
  put(p + 0x16d4, route);
  C(gh_enemy_entry_is_em1f_primary(e) && gh_enemy_em1f_clone_parent(&proof) == &e->object.view);
  /* Reject an otherwise exact dynamic request before allocation if it has
   * no typed parent source. This is the real entry failure, not a predicate. */
  {
    gh_enemy_entry denied = {0};
    denied.b = b->entry;
    denied.request = request;
    const size_t used = gh_heap_used(b->entry.room_heap);
    const gh_game_mt random = init->random;
    const uint8_t serial = *b->entry.factory_serial;
    int ready = 1;
    C(gh_enemy_entry_002905d0(&denied, &b->entry, &request, 0, witness.handle, &ready) ==
          GH_ACTOR_MODEL_UNSUPPORTED &&
      !ready && denied.frontier == 0x2905d0 && !denied.object.allocation.pointer &&
      used == gh_heap_used(b->entry.room_heap) && serial == *b->entry.factory_serial &&
      !memcmp(&random, &init->random, sizeof(random)));
  }
  for (unsigned index = 0; index < 5; index++) {
    request.appearance = (uint8_t)(18 + index);
    gh_enemy_actor *child = calloc(1, sizeof(*child));
    C(child);
    child->entry.b = b->entry;
    child->entry.request = request;
    child->entry.argument = witness.handle;
    child->entry.em1f_parent = witness;
    child->entry.initialize.entry_parent = witness.view;
    uint32_t refs[64];
    for (unsigned k = 0; k < 64; k++)
      refs[k] = b->entry.effects->resources[k].references;
    gh_game_title_player *object = NULL;
    gh_actor_motion_status status =
        gh_enemy_actor_enter_002905d0(child, b, &request, 0, witness.handle, &object);
    if (status)
      fprintf(stderr, "EM1F clone%u entry status%d pc%X stage%u\n", index, status, child->frontier,
              child->stage);
    C(!status && object == &child->entry.object && child->stage == 13 && child->final.complete &&
      gh_enemy_entry_model_is_em1f_clone(&child->entry.initialize.model.model) &&
      !gh_enemy_entry_is_em1f_primary(&child->entry) &&
      gh_enemy_em1f_clone_parent(&child->entry) == &e->object.view && init->enemy_em1f_primary == primary);
    uint8_t *cp = object->view.bytes;
    C(word(cp + 0x628) == witness.handle && word(cp + 0x1644) == 0x040c0000u && cp[0x1650] == 18 + index &&
      cp[0x1651] == 0xff && word(cp + 0x2f4) == (0x00028b00u | index << 24) &&
      (word(cp + 0x16d4) & 0x100002u) == 0x100002u && child->entry.resource.bytes == e->resource.bytes &&
      child->entry.initialize.model.occurrence == 0 &&
      child->motion.motion.motion.offset == word(e->resource.bytes + 0x3538) &&
      child->motion.motion.sequence_offset == word(e->resource.bytes + 0x3540) &&
      child->motion.motion.start_frame_bits == 0x42200000u && !child->motion.motion.blend_frames &&
      !child->motion.motion.flags);
    const uint32_t handle = child->entry.handle;
    const size_t used = gh_heap_used(b->entry.room_heap);
    const uint8_t serial = *b->entry.factory_serial;
    const gh_game_mt random = init->random;
    uint32_t entered_refs[64];
    for (unsigned k = 0; k < 64; k++)
      entered_refs[k] = b->entry.effects->resources[k].references;
    gh_game_title_player *again = NULL;
    C(!gh_enemy_actor_enter_002905d0(child, b, &request, 0, witness.handle, &again) && again == object &&
      child->entry.handle == handle && used == gh_heap_used(b->entry.room_heap) &&
      serial == *b->entry.factory_serial && !memcmp(&random, &init->random, sizeof(random)));
    gh_enemy_request changed = request;
    changed.appearance = (uint8_t)(18 + (index + 1) % 5);
    again = object;
    C(gh_enemy_actor_enter_002905d0(child, b, &changed, 0, witness.handle, &again) ==
          GH_ACTOR_MOTION_BUSY &&
      !again && used == gh_heap_used(b->entry.room_heap) && serial == *b->entry.factory_serial &&
      !memcmp(&random, &init->random, sizeof(random)));
    for (unsigned k = 0; k < 64; k++)
      C(entered_refs[k] == b->entry.effects->resources[k].references);
    put(cp + 0x628, handle);
    C(!gh_enemy_entry_model_is_em1f_clone(&child->entry.initialize.model.model));
    put(cp + 0x628, witness.handle);
    const gh_object_source_witness source = child->entry.em1f_parent.source;
    child->entry.em1f_parent.source.generation++;
    C(!gh_enemy_em1f_clone_parent(&child->entry) &&
      !gh_enemy_entry_model_is_em1f_clone(&child->entry.initialize.model.model));
    child->entry.em1f_parent.source = source;
    C(gh_enemy_entry_model_is_em1f_clone(&child->entry.initialize.model.model));
    gh_enemy_entry nested = {0};
    nested.b = b->entry;
    nested.request = request;
    nested.argument = handle;
    nested.em1f_parent = (gh_enemy_em1f_parent){.pools = e->b.pools,
                                                .entry = &child->entry,
                                                .object = object,
                                                .view = &object->view,
                                                .init = init,
                                                .work = e->b.work,
                                                .source = child->entry.resource.source,
                                                .handle = handle};
    C(!gh_enemy_em1f_clone_parent(&nested));
    C(!gh_enemy_actor_shutdown_native(child) && init->enemy_em1f_primary == primary &&
      gh_enemy_entry_is_em1f_primary(e));
    void *registered = NULL;
    C(gh_room_object_lookup(e->b.pools, handle, GH_ROOM_OBJECT_ENEMY, &child->entry, &registered) != 0);
    for (unsigned k = 0; k < 64; k++)
      C(refs[k] == b->entry.effects->resources[k].references);
    free(child);
  }
  /* Keep the pre-existing public firstMove/update regression's seed and
   * serial independent of these five additional entry/shutdown cases. */
  init->random = original_random;
  *b->entry.factory_serial = original_serial;
  puts(
      "PASS R703 real primary/source negatives + five clone appearances/native entry/reentry/BUSY + stale source/handle/nested-parent refusal + shutdown refs");
}

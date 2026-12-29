#ifndef GH_GAME_OM_BREAK_H
#define GH_GAME_OM_BREAK_H
#include "game_actor_model.h"
#include "game_object_step.h"

#ifdef __cplusplus
extern "C" {
#endif

int gh_om_is_core7_fragment(unsigned kind);

/* Actual VT+A4 leaf. Authenticates the live factory/resource and this
 * owner's original ELF dispatch pair. Marks a request, never completion. */
gh_object_step_status gh_om_start_break_001c3b98(gh_actor_model *, uint32_t *frontier);

#ifdef __cplusplus
}
#endif
#endif

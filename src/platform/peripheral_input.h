#ifndef GH_PERIPHERAL_INPUT_H
#define GH_PERIPHERAL_INPUT_H
#include "native_input.h"
#include "../core/dvd_jobs.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef enum {GH_INPUT_POLL_OK,GH_INPUT_POLL_UNAVAILABLE,GH_INPUT_POLL_FAILED,
              GH_INPUT_POLL_CLOSED} gh_input_poll_status;
/* Read one fresh sample from the SAME source/mapping state used by ordinary
 * frame input. Do not tick game/tasks/RNG, advance a frame tape, inject keys,
 * or change any audio volume. QA must bind an independent sample to tick and
 * ordinal; absent coverage returns UNAVAILABLE, never a cached/neutral pad. */
typedef gh_input_poll_status (*gh_input_poll_source)(void *,uint64_t tick,uint64_t ordinal,
 const gh_boot_work *,gh_native_input_snapshot *);
typedef struct {gh_input_poll_source sample;void *context;uint64_t completed;} gh_peripheral_input;
typedef enum {GH_PERIPHERAL_OK,GH_PERIPHERAL_NO_SAMPLE,GH_PERIPHERAL_INPUT_ERROR,
 GH_PERIPHERAL_DISC_ERROR,GH_PERIPHERAL_CLOSED} gh_peripheral_status;
/* Native 2BE200 subset: actual fixed-media gate then one real input update.
 * Missing/malformed providers leave Work untouched. No GlobalTask is called. */
gh_peripheral_status gh_peripheral_input_poll_002be200(gh_peripheral_input *,const gh_dvd_jobs *,
 gh_boot_work *,uint64_t tick,int *detail,uint32_t *frontier);
#ifdef __cplusplus
}
#endif
#endif

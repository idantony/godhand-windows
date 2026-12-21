#ifndef GH_PLATFORM_DISPLAY_FIELD_REACQUIRE_H
#define GH_PLATFORM_DISPLAY_FIELD_REACQUIRE_H
/* Internal deterministic policy; the native adapter alone supplies real DWM
 * observations/QPC. This is not a recorded-sample or synthetic-clock provider. */
#include "display_field.h"
typedef struct {
  uint64_t refresh, qpc;
  uint32_t numerator, denominator;
} gh_field_observation;
typedef struct {
  uint64_t start, budget;
  gh_field_observation first;
  gh_display_field_status fault;
  unsigned anchored;
} gh_field_reacquire;
enum { GH_FIELD_POLL_AGAIN = 5 };
static inline int gh_field_reacquire_observe(gh_field_reacquire *s, const gh_field_observation *now,
                                             uint64_t clock, gh_display_field_sample *out)
{
  if (!s || !out || !s->budget)
    return GH_FIELD_ARGUMENT;
  if (clock < s->start)
    return GH_FIELD_UNAVAILABLE;
  /* The deadline is from the original call, never from a restarted anchor.
  * Check it before accepting a pair which arrived too late. */
  if (clock - s->start >= s->budget)
    return s->fault == GH_FIELD_DISCONTINUITY ? GH_FIELD_DISCONTINUITY
           : s->fault == GH_FIELD_UNAVAILABLE ? GH_FIELD_UNAVAILABLE
                                              : GH_FIELD_TIMEOUT;
  if (!now || !now->numerator || !now->denominator || !now->qpc) {
    s->anchored = 0;
    if (s->fault != GH_FIELD_DISCONTINUITY)
      s->fault = GH_FIELD_UNAVAILABLE;
    return GH_FIELD_POLL_AGAIN;
  }
  if (!s->anchored) {
    s->first = *now;
    s->anchored = 1;
    return GH_FIELD_POLL_AGAIN;
  }
  const gh_field_observation *first = &s->first;
  if (now->refresh < first->refresh || now->qpc < first->qpc || now->numerator != first->numerator ||
      now->denominator != first->denominator) {
    /* Discard both the old epoch and this discontinuous observation. Two
   * subsequent valid observations must establish the replacement pair. */
    s->anchored = 0;
    s->fault = GH_FIELD_DISCONTINUITY;
    return GH_FIELD_POLL_AGAIN;
  }
  if (now->refresh > first->refresh && now->qpc > first->qpc) {
    *out = (gh_display_field_sample){first->refresh, now->refresh,     first->qpc,          now->qpc,
                                     now->numerator, now->denominator, GH_FIELD_DWM_DESKTOP};
    return GH_FIELD_OK;
  }
  return GH_FIELD_POLL_AGAIN;
}
#endif

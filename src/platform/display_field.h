#ifndef GH_PLATFORM_DISPLAY_FIELD_H
#define GH_PLATFORM_DISPLAY_FIELD_H
#include "../core/boot.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Native progressive double-buffer mapping, NOT a PS2 CSR FIELD measurement.
 * The recorded form must retain these actual source counters in QA evidence. */
typedef enum {GH_FIELD_DWM_DESKTOP=1,GH_FIELD_RECORDED_DWM=2} gh_field_source;
typedef struct gh_display_field_sample {
 uint64_t refresh_before,refresh_after,qpc_before_vblank,qpc_vblank;
 uint32_t rate_numerator,rate_denominator;
 gh_field_source source;
} gh_display_field_sample;
typedef enum {GH_FIELD_OK,GH_FIELD_ARGUMENT,GH_FIELD_UNAVAILABLE,GH_FIELD_TIMEOUT,
 GH_FIELD_DISCONTINUITY} gh_display_field_status;
/* No window is created or focused. Optional HWND must belong to caller thread.
 * DWM timing requires NULL hwnd on modernWindows. This mapping deliberately
 * uses the whole-desktop composition counter even on multiple monitors; it is
 * NOT a claim of window-output hardware vblank or interlaced scanout parity.
 * Waits up to one second for cRefresh to advance. QPC bounds the wait.
 * A transient provider/rate/counter reset discards the old pair and reacquires
 * two fresh valid observations before the original deadline.
 * Failure leaves output untouched. Call on the owning window thread. */
gh_display_field_status gh_display_field_wait(uintptr_t window,gh_display_field_sample *);
/* Original30ACE4/30ACF0 consumer: only Work+214 is written, after a validated
 * sample. InterMode!=1 returns original1; InterMode1 uses nativecounter parity.
 * CPU QA must supply an explicit recorded sample; no tick/time fallback. */
gh_display_field_status gh_display_field_latch_0030acf0(gh_boot_work *,int16_t inter_mode,
 const gh_display_field_sample *);
#ifdef __cplusplus
}
#endif
#endif

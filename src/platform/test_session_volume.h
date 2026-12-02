#ifndef GH_TEST_SESSION_VOLUME_H
#define GH_TEST_SESSION_VOLUME_H
#include <stdint.h>
#include <wchar.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Explicit test-child opt-in only. No variable => no COM calls or volume change.
 * Uses Windows ISimpleAudioVolume, never a second mastering/waveOut gain. */
typedef enum {GH_TEST_SESSION_VOLUME_OK,GH_TEST_SESSION_VOLUME_ARGUMENT,
 GH_TEST_SESSION_VOLUME_CONFIG,GH_TEST_SESSION_VOLUME_PLATFORM,
 GH_TEST_SESSION_VOLUME_NOT_FOUND} gh_test_session_volume_status;
typedef struct {uint32_t pid,requested_percent,matched_sessions,readback_count,muted_sessions;
 float session_gain,min_session_gain,max_session_gain;int32_t native_hresult;uint8_t configured,not_device;} gh_test_session_volume_observation;
int gh_test_session_volume_parse(const wchar_t *,unsigned *);
/* Link-time seam: ordinary default is false. Only the explicit CPU QA sink
 * substitutes a classifier for handles it owns. Never infer a sink from errors. */
int gh_test_session_volume_is_cpu_winmm_sink(uintptr_t);
gh_test_session_volume_status gh_test_session_volume_before_waveout(const char *backend,
 uintptr_t native_handle,gh_test_session_volume_observation *);
/* Call only after opening a real output device, BEFORE queueing PCM. Failure
 * is a test configuration/platform error; caller must close without playback. */
gh_test_session_volume_status gh_test_session_volume_before_play(const char *backend,
 gh_test_session_volume_observation *);
#ifdef __cplusplus
}
#endif
#endif

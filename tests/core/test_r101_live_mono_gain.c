/* Device-free transport from test_game_om324_started_pitch.c.
 * Real CORE0 4C -> 4D descriptor/PCM; actor fields come from the archived observer.
 * Compile se_voice.c with the five existing recording-transport renames. */
#include "audio_startup.h"
#include "game_actor_model.h"
#include "se_voice.h"
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x)                                                                                       \
    do                                                                                             \
    {                                                                                              \
        if (!(x))                                                                                  \
        {                                                                                          \
            fprintf(stderr, "FAIL %d %s\n", __LINE__, #x);                                         \
            exit(1);                                                                               \
        }                                                                                          \
    } while (0)
/* Read-only observer r101-live-4d-voice-observer-20261202/trial-traced,
 * stderr SHA53af8b4f45ff65f972edf056d76d8e98087b72d9b73b1308ccfded565cd83610.
 * Only fields actually consumed by the audio model interface are populated. */
#define OBS_ROOT_SIZE 0x1690
#define OBS_ALIAS_OFFSET 0xb0
#define OBS_VTABLE 0x41d220
#define OBS_DEBUG58C 0
#define OBS_VARIANT_WORD 1
static void observed_actor(uint8_t *raw, size_t size)
{
    C(size == OBS_ROOT_SIZE);
    memcpy(raw + 0x2fe, &(const uint16_t){0x100}, 2);
    memcpy(raw + 0x5a8, &(const uint32_t){0x3f800000}, 4);
    /* Finite identity homogeneous source; no gameplay update is executed. */
    memcpy(raw + OBS_ALIAS_OFFSET, &(const float[4]){0, 0, 0, 1}, 16);
}
static struct
{
    unsigned plays, gains, stops, pitches, fail_gain;
    float left, right;
    size_t nonzero;
    uint64_t hash;
    size_t frames;
    unsigned live, extra_channels;
} rec;
static gh_se_attached_environment environment;
static unsigned random_calls;
gh_voice_status __wrap_gh_audio_output_play(gh_audio_output *out, const gh_adpcm_pcm *pcm,
                                            uint32_t rate, float left, float right,
                                            uint32_t *handle)
{
    C(out == (gh_audio_output *)&rec && pcm && pcm->samples && pcm->frames && rate == 48000 &&
      rec.plays <= rec.extra_channels);
    rec.plays++;
    rec.frames = pcm->frames;
    rec.hash = UINT64_C(14695981039346656037);
    rec.left = left;
    rec.right = right;
    for (size_t i = 0; i < pcm->frames; i++){
        rec.nonzero += pcm->samples[i] != 0;
        const uint16_t value=(uint16_t)pcm->samples[i];
        rec.hash=(rec.hash^(value&255))*UINT64_C(1099511628211);
        rec.hash=(rec.hash^(value>>8))*UINT64_C(1099511628211);
    }
    C(rec.nonzero > 0);
    rec.live |= 1u << (rec.plays - 1);
    *handle = rec.plays;
    return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_active(gh_audio_output *out, uint32_t handle, int *active,
                                              uint64_t *played)
{
    C(out == (gh_audio_output *)&rec && handle && handle <= rec.plays);
    *active = !!(rec.live & (1u << (handle - 1)));
    *played = 1;
    return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_stop(gh_audio_output *out, uint32_t handle)
{
    C(out == (gh_audio_output *)&rec && handle && handle <= rec.plays);
    C(rec.live & (1u << (handle - 1)));
    rec.stops++;
    rec.live &= ~(1u << (handle - 1));
    return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_voice_gain(gh_audio_output *out, uint32_t handle, float left,
                                                  float right)
{
    C(out == (gh_audio_output *)&rec && handle == 1 && rec.live && left == right);
    rec.gains++;
    if (rec.fail_gain)
    {
        rec.fail_gain = 0;
        return GH_VOICE_PLATFORM;
    }
    rec.left = left;
    rec.right = right;
    return GH_VOICE_OK;
}
gh_voice_status __wrap_gh_audio_output_voice_pitch_ratio(gh_audio_output *out, uint32_t handle,
                                                         uint16_t target, uint16_t submitted)
{
    (void)out;
    (void)handle;
    (void)target;
    (void)submitted;
    rec.pitches++;
    return GH_VOICE_UNSUPPORTED;
}
static gh_voice_status probe(void *ctx, const float position[4], int seh,
                             gh_se_attached_environment *env, uint32_t *frontier)
{
    (void)ctx;
    (void)position;
    (void)seh;
    *env = environment;
    *frontier = 0;
    return GH_VOICE_OK;
}
static gh_voice_status random_word(void *ctx, uint32_t *word, uint32_t *frontier)
{
    (void)ctx;
    random_calls++;
    *word = OBS_VARIANT_WORD;
    *frontier = 0;
    return GH_VOICE_OK;
}
static void defaults(void)
{
    memset(&rec, 0, sizeof(rec));
    random_calls = 0;
    environment = (gh_se_attached_environment){
        .output_mode = 1,
        .gain64_bits = 0x3f800000,
        .se_level_q8 = 0x5a00,
        .debug58c = OBS_DEBUG58C,
        .listener_matrix_d0 = {0x3f800000, 0, 0, 0, 0, 0x3f800000, 0, 0, 0, 0, 0x3f800000, 0, 0, 0,
                               0, 0x3f800000}};
}
static unsigned command_level(unsigned command)
{
    return (0x5a00u * command / 127u) / 2u;
}
static void same_voice(gh_se_voice_engine *engine, uint32_t handle, const gh_se_voice_info *initial,
                       unsigned level)
{
    gh_se_voice_info now;
    C(!gh_se_voice_query(engine, handle, &now) && now.native_voice == initial->native_voice &&
      !now.pending && now.pitch_q12 == initial->pitch_q12 && now.frames == initial->frames &&
      now.sample_slot == initial->sample_slot && now.left_q14 == level && now.right_q14 == level &&
      now.level_q14 == level);
    C(rec.plays == 1 && !rec.pitches && rec.left == (float)level / 16384.0f &&
      rec.right == rec.left);
}
static void run_case(gh_audio_registry *registry, gh_disc *disc, const uint8_t descriptor[48],
                     int pending_negative)
{
    defaults();
    gh_boot_work work = {.room = 0x101};
    uint8_t raw[OBS_ROOT_SIZE] = {0};
    observed_actor(raw, sizeof(raw));
    gh_actor_model model = {.bound = 1,
                            .parts_ready = 1,
                            .work = &work,
                            .root = {.bytes = raw,
                                     .size = sizeof(raw),
                                     .alias_f0 = raw + OBS_ALIAS_OFFSET,
                                     .original_vtable214 = OBS_VTABLE}};
    model.native_identity = &model;
    gh_se_mix mix;
    gh_se_voice_engine *engine;
    C(!gh_se_mix_boot_defaults_002c9e78(&mix, 0, GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
    C(!gh_se_voice_create(registry, (gh_audio_output *)&rec, &mix, &engine) &&
      !gh_se_voice_bind_pitch_reference(engine, disc));
    uint32_t handle = 0;
    C(!gh_se_voice_request_attached(engine, &model, &handle, &model, -1, 0, 0x4c, 0, 0, probe, NULL,
                                    random_word, NULL, &handle) &&
      handle && random_calls == 1);
    gh_se_voice_info info;
    C(!gh_se_voice_query(engine, handle, &info) && info.pending && info.program == 0x4d &&
      info.bank == 0 && info.position_mode == 0 && !rec.plays);
    if (pending_negative)
    {
        environment.system_flags_5e4 = 0x08000000;
        environment.gain64_bits = 0x3f000000;
        C(gh_se_voice_update(engine) == GH_VOICE_UNSUPPORTED && !rec.plays &&
          gh_se_voice_frontier(engine) == 0x2ce588);
        C(!gh_se_voice_abort_attached_owner(engine, &model) && !model.sound_borrowers);
        gh_se_voice_destroy(engine);
        return;
    }
    gh_voice_status started = gh_se_voice_update(engine);
    C(!gh_se_voice_query(engine, handle, &info));
    fprintf(stderr,
            "START status=%u frontier=%08x pending=%u source=%u plays=%u pitch=%u sample=%u "
            "frames=%u level=%u left=%u right=%u\n",
            started, gh_se_voice_frontier(engine), info.pending, info.native_voice, rec.plays,
            info.pitch_q12, info.sample_slot, info.frames, info.level_q14, info.left_q14,
            info.right_q14);
    /* A fresh SDK pitch stream has a different history from the observed live
     * process. Capture its actual source pitch, then require it stay unchanged. */
    C(!started && !info.pending && info.native_voice == 1 && rec.plays == 1 && info.pitch_q12 &&
      info.sample_slot == 54 && info.frames && info.level_q14 == 3628 &&
      rec.left == (float)3628 / 16384.0f && rec.right == rec.left);
    const uint16_t authored = (uint16_t)(descriptor[0x10] | (unsigned)descriptor[0x11] << 8);
    C(authored == (descriptor[0x12] | (unsigned)descriptor[0x13] << 8));
    C(authored == 40 && info.level_q14 == command_level(40));
    environment.system_flags_5e4 = 0x08000000;
    environment.gain64_bits = 0x3f666666;
    /* Actual observed ratio 0.9. */
    /* The new authentication must retain its observed source/room/speed scope. */
    memcpy(raw + 0x2fe, &(const uint16_t){0x202}, 2);
    C(gh_se_voice_update(engine) == GH_VOICE_UNSUPPORTED &&
      gh_se_voice_frontier(engine) == 0x2ce588 && !rec.gains);
    memcpy(raw + 0x2fe, &(const uint16_t){0x100}, 2);
    work.room = 0x100;
    C(gh_se_voice_update(engine) == GH_VOICE_UNSUPPORTED &&
      gh_se_voice_frontier(engine) == 0x2ce588 && !rec.gains);
    work.room = 0x101;
    memcpy(raw + 0x5a8, &(const float){.75f}, 4);
    C(gh_se_voice_update(engine) == GH_VOICE_UNSUPPORTED &&
      gh_se_voice_frontier(engine) == 0x2ce588 && !rec.gains);
    memcpy(raw + 0x5a8, &(const float){1}, 4);
    rec.fail_gain = 1;
    /* Old production fails here at 2CE588. Candidate must reach transport,
     * report its real gain error, then retry the SAME uncommitted command. */
    gh_voice_status failed = gh_se_voice_update(engine);
    fprintf(stderr, "FADE status=%u frontier=%08x gain_calls=%u\n", failed,
            gh_se_voice_frontier(engine), rec.gains);
    C(failed == GH_VOICE_PLATFORM && gh_se_voice_frontier(engine) == 0x374f30 && rec.gains == 1);
    gh_se_voice_info unchanged;
    C(!gh_se_voice_query(engine, handle, &unchanged) &&
      unchanged.native_voice == info.native_voice && unchanged.pitch_q12 == info.pitch_q12 &&
      unchanged.level_q14 == info.level_q14 && unchanged.left_q14 == info.left_q14 &&
      unchanged.right_q14 == info.right_q14 && rec.left == (float)command_level(40) / 16384.0f &&
      rec.right == rec.left);
    C(!gh_se_voice_update(engine) && rec.gains == 2);
    same_voice(engine, handle, &info, command_level(36));
    environment.gain64_bits = 0x3f800000;
    C(!gh_se_voice_update(engine));
    same_voice(engine, handle, &info, command_level(40));
    environment.gain64_bits = 0x3f000000;
    const unsigned falling[] = {34, 28, 22, 20};
    for (unsigned i = 0; i < 4; i++)
    {
        C(!gh_se_voice_update(engine));
        same_voice(engine, handle, &info, command_level(falling[i]));
    }
    C(rec.plays == 1 && !rec.stops);
    /* Existing output-mode error remains guarded; no command or source change. */
    environment.output_mode = 2;
    unsigned commands = rec.gains;
    C(gh_se_voice_update(engine) == GH_VOICE_UNSUPPORTED &&
      gh_se_voice_frontier(engine) == 0x37d680 && rec.gains == commands);
    environment.output_mode = 1;
    C(!gh_se_voice_detach_actor_002ce488(engine, &model) && !model.sound_borrowers && !rec.stops);
    environment.gain64_bits = 0x3f800000;
    const unsigned rising[] = {26, 32, 38, 40};
    for (unsigned i = 0; i < 4; i++)
    {
        C(!gh_se_voice_update(engine));
        same_voice(engine, handle, &info, command_level(rising[i]));
    }
    C(rec.plays == 1 && !rec.stops);
    gh_se_voice_destroy(engine);
    C(rec.stops == 1);
}
#include "r102_live_walk_variant_fixture.inc"
int main(int argc, char **argv)
{
    C(argc == 2 && !fesetround(FE_TONEAREST));
    gh_disc *disc;
    gh_audio_registry *registry;
    C(!gh_disc_open(argv[1], &disc) && !gh_audio_registry_create(&registry) &&
      !gh_audio_startup_load(registry, disc));
    uint8_t descriptor[48];
    C(!gh_audio_get_program(registry, 0, 0x4d, 0, descriptor));
    /* Metadata only: original descriptor bytes remain in the supplied ISO. */ C(
        descriptor[4] == 54 && !descriptor[5] && descriptor[0x10] == 40 && !descriptor[0x11] &&
        descriptor[0x12] == 40 && !descriptor[0x13] && descriptor[0x14] == 64 &&
        !descriptor[0x15] && descriptor[0x20] == 5 && descriptor[0x25] == 4);
    run_case(registry, disc, descriptor, 1);
    run_case(registry, disc, descriptor, 0);
    check_r102_live_walk_variant(registry,disc);
    gh_audio_registry_destroy(registry);
    gh_disc_close(disc);
    puts("PASS actual R101 CORE0 4C->4D live mono fade, same source/pitch, failure retry, detach "
         "and pending/error guards");
    return 0;
}

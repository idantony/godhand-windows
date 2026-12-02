/* Real generated-silence PCM queue, no disc/codec/GPU needed.
 * Include the backend only in this fixture to inspect its opaque owner clock
 * and inject device failures. Its symbols precede the production archive;
 * no second video_player object is linked or exposed as a public test API. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>

static MMRESULT WINAPI observed_pause(HWAVEOUT);
static MMRESULT WINAPI observed_restart(HWAVEOUT);
#define waveOutPause observed_pause
#define waveOutRestart observed_restart
#include "../../src/platform/video_player.c"
#undef waveOutPause
#undef waveOutRestart

#define C(x) do { if (!(x)) { fprintf(stderr, "FAIL%d %s\n", __LINE__, #x); exit(1); } } while (0)
static unsigned pause_calls, restart_calls;
static int reject_pause, reject_restart;

static MMRESULT WINAPI observed_pause(HWAVEOUT output)
{
    pause_calls++;
    return reject_pause ? MMSYSERR_ERROR : waveOutPause(output);
}

static MMRESULT WINAPI observed_restart(HWAVEOUT output)
{
    restart_calls++;
    return reject_restart ? MMSYSERR_ERROR : waveOutRestart(output);
}

static gh_video_player *queued_silence(void)
{
    gh_video_player *player = calloc(1, sizeof(*player));
    C(player);
    player->owner = GetCurrentThreadId();
    C(QueryPerformanceFrequency(&player->frequency) && QueryPerformanceCounter(&player->start));
    player->pcm_bytes = 96000 * 4; /* Two seconds, stereo PCM16 at48kHz. */
    player->pcm = calloc(1, player->pcm_bytes);
    C(player->pcm);
    WAVEFORMATEX format = {0};
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 2;
    format.nSamplesPerSec = 48000;
    format.wBitsPerSample = 16;
    format.nBlockAlign = 4;
    format.nAvgBytesPerSec = 192000;
    C(waveOutOpen(&player->audio, WAVE_MAPPER, &format, 0, 0, CALLBACK_NULL) == MMSYSERR_NOERROR);
    gh_test_session_volume_observation volume;
    C(!gh_test_session_volume_before_waveout("movie",(uintptr_t)player->audio,&volume));
    player->header.lpData = (LPSTR)player->pcm;
    player->header.dwBufferLength = (DWORD)player->pcm_bytes;
    C(waveOutPrepareHeader(player->audio, &player->header, sizeof(player->header)) == MMSYSERR_NOERROR);
    player->prepared = 1;
    C(waveOutWrite(player->audio, &player->header, sizeof(player->header)) == MMSYSERR_NOERROR);
    player->started = 1;
    return player;
}

static DWORD cursor(gh_video_player *player)
{
    MMTIME position = {0};
    position.wType = TIME_SAMPLES;
    C(waveOutGetPosition(player->audio, &position, sizeof(position)) == MMSYSERR_NOERROR);
    C(position.wType == TIME_SAMPLES);
    return position.u.sample;
}

static DWORD WINAPI foreign_pause(void *player)
{
    return gh_video_set_paused(player, 1);
}

static void check_prestart_and_owner(void)
{
    C(gh_video_set_paused(NULL, 1) == GH_VIDEO_ARGUMENT);
    gh_video_player cold = {0};
    cold.owner = GetCurrentThreadId();
    C(gh_video_set_paused(&cold, 1) == GH_VIDEO_OK && cold.paused);
    C(gh_video_set_paused(&cold, 0) == GH_VIDEO_OK && !cold.paused);
    C(gh_video_set_paused(&cold, 2) == GH_VIDEO_ARGUMENT && !cold.paused);
    HANDLE thread = CreateThread(NULL, 0, foreign_pause, &cold, 0, NULL);
    DWORD code;
    C(thread && WaitForSingleObject(thread, 5000) == WAIT_OBJECT_0 &&
      GetExitCodeThread(thread, &code) && code == GH_VIDEO_ARGUMENT);
    CloseHandle(thread);
}

static void check_real_pause_and_clock(void)
{
    gh_video_player *player = queued_silence();
    Sleep(80);
    C(!(player->header.dwFlags & WHDR_DONE));
    LONGLONG original_start = player->start.QuadPart;
    C(gh_video_set_paused(player, 1) == GH_VIDEO_OK && player->paused);
    LONGLONG pause_start = player->pause_start.QuadPart;
    unsigned calls = pause_calls;
    C(gh_video_set_paused(player, 1) == GH_VIDEO_OK && pause_calls == calls &&
      player->pause_start.QuadPart == pause_start);
    Sleep(50); /* Let an already in-flight device quantum settle before measuring. */
    DWORD before = cursor(player);
    ULONGLONG began = GetTickCount64();
    Sleep(2200); /* Exceeds the complete queued recording. */
    DWORD after = cursor(player);
    C(before == after && !(player->header.dwFlags & WHDR_DONE) &&
      (player->header.dwFlags & WHDR_INQUEUE));
    gh_video_status status;
    C(gh_video_poll(player, &status) == GH_VIDEO_OK && !status.audio_done &&
      !status.complete && !status.frames_presented);
    printf("WINMM paused_ms=%llu cursor_before=%lu cursor_after=%lu done=0 in_queue=1\n",
           GetTickCount64() - began, before, after);

    LARGE_INTEGER resume_before, resume_after;
    C(QueryPerformanceCounter(&resume_before));
    C(gh_video_set_paused(player, 0) == GH_VIDEO_OK && !player->paused);
    C(QueryPerformanceCounter(&resume_after));
    LONGLONG excluded = player->start.QuadPart - original_start;
    C(excluded >= resume_before.QuadPart - pause_start &&
      excluded <= resume_after.QuadPart - pause_start);
    calls = restart_calls;
    C(gh_video_set_paused(player, 0) == GH_VIDEO_OK && restart_calls == calls);
    began = GetTickCount64();
    while (!(player->header.dwFlags & WHDR_DONE) && GetTickCount64() - began < 5000) Sleep(5);
    C(player->header.dwFlags & WHDR_DONE);
    printf("WINMM resumed_done_ms=%llu excluded_clock_seconds=%.6f\n",
           GetTickCount64() - began, (double)excluded / player->frequency.QuadPart);
    gh_video_close(player);
}

static void check_close_and_device_failures(void)
{
    gh_video_player *player = queued_silence();
    C(gh_video_set_paused(player, 1) == GH_VIDEO_OK);
    ULONGLONG began = GetTickCount64();
    gh_video_close(player);
    C(GetTickCount64() - began < 1000);
    printf("WINMM close_while_paused_ms=%llu\n", GetTickCount64() - began);

    player = queued_silence();
    reject_pause = 1;
    unsigned calls = pause_calls;
    C(gh_video_set_paused(player, 1) == GH_VIDEO_AUDIO && !player->paused && pause_calls == calls + 1);
    C(gh_video_set_paused(player, 1) == GH_VIDEO_AUDIO && pause_calls == calls + 1);
    reject_pause = 0;
    gh_video_close(player);

    player = queued_silence();
    C(gh_video_set_paused(player, 1) == GH_VIDEO_OK);
    LONGLONG saved_start = player->start.QuadPart;
    reject_restart = 1;
    calls = restart_calls;
    C(gh_video_set_paused(player, 0) == GH_VIDEO_AUDIO && player->paused &&
      player->start.QuadPart == saved_start && restart_calls == calls + 1);
    C(gh_video_set_paused(player, 0) == GH_VIDEO_AUDIO && restart_calls == calls + 1);
    reject_restart = 0;
    gh_video_close(player);
}

int main(void)
{
    check_prestart_and_owner();
    check_real_pause_and_clock();
    check_close_and_device_failures();
    puts("PASS real WinMM PCM cursor/QPC pause, resume/DONE, paused close, owner/idempotence and latched device failures");
    return 0;
}

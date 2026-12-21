#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../src/platform/video_player.h"
#include "test_scratch.h"
#include <stdio.h>
#include <stdlib.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)

typedef struct {
    gh_video_player *player;
    unsigned count;
    uint64_t last;
    int fail, pause_on_present, paused, staff;
} sink;

static int consume(void *context, const unsigned char *rgba, size_t bytes,
    unsigned width, unsigned height, uint64_t pts)
{
    sink *output = context;
    C(rgba && width == (output->staff ? 512u : 640u) && height == 448 && bytes == width * height * 4);
    C(output->count ? pts > output->last : pts == 0);
    output->last = pts;
    output->count++;
    if (output->pause_on_present && output->count == 4) {
        /* A real window wait can suspend from this in-flight presenter. Only
         * the paused poll snapshot is allowed to reenter; no decoder advances. */
        gh_video_status before, after;
        C(gh_video_set_paused(output->player, 1) == GH_VIDEO_OK);
        C(gh_video_poll(output->player, &before) == GH_VIDEO_OK);
        C(before.frames_presented == 3 && !before.video_eof && !before.audio_done);
        Sleep(2700); /* Longer than the complete 123328-frame audio recording. */
        C(gh_video_poll(output->player, &after) == GH_VIDEO_OK);
        C(after.frames_presented == before.frames_presented && !after.video_eof &&
          !after.audio_done && !after.complete);
        C(gh_video_set_paused(output->player, 0) == GH_VIDEO_OK);
        output->paused = 1;
    }
    return !output->fail;
}

static DWORD WINAPI foreign(void *player)
{
    gh_video_status status;
    return (DWORD)gh_video_poll(player, &status);
}

int main(int argc, char **argv)
{
    C(argc == 3);
    gh_video_player *player = NULL;
    gh_video_status status = {0};
    sink output = {0};
    char scratch[GH_TEST_SCRATCH_PATH_BYTES], missing_codec[GH_TEST_SCRATCH_PATH_BYTES];
    C(gh_test_scratch_open(scratch, missing_codec, "missing-codec.exe"));
    C(gh_video_open_movie0(argv[1], argv[2], NULL, &output, &player) == GH_VIDEO_ARGUMENT);
    C(gh_video_open_movie0(argv[1], missing_codec, consume, &output, &player) == GH_VIDEO_PROCESS && !player);
    C(gh_test_scratch_directory(scratch, 0));
    C(gh_video_open_movie0(argv[1], argv[2], consume, &output, &player) == GH_VIDEO_OK);
    output.player = player;
    output.pause_on_present = 1;
    C(gh_video_set_muted(player, 1) == GH_VIDEO_OK);
    HANDLE thread = CreateThread(NULL, 0, foreign, player, 0, NULL);
    DWORD code;
    C(thread && WaitForSingleObject(thread, 5000) == WAIT_OBJECT_0 &&
      GetExitCodeThread(thread, &code) && code == GH_VIDEO_ARGUMENT);
    CloseHandle(thread);
    ULONGLONG start = GetTickCount64();
    do {
        C(gh_video_poll(player, &status) == GH_VIDEO_OK);
        if (!status.complete) Sleep(1);
        C(GetTickCount64() - start < 15000);
    } while (!status.complete);
    C(output.paused && status.video_eof && status.audio_done && status.frames_presented == 90 &&
      output.count == 90 && status.audio_sample_frames == 123328 && GetTickCount64() - start >= 5700);
    gh_video_close(player);
    player = NULL;

    output = (sink){0};
    output.fail = 1;
    C(gh_video_open_movie0(argv[1], argv[2], consume, &output, &player) == GH_VIDEO_OK);
    C(gh_video_set_muted(player, 1) == GH_VIDEO_OK);
    C(gh_video_poll(player, &status) == GH_VIDEO_PRESENT && !status.complete);
    C(gh_video_poll(player, &status) == GH_VIDEO_PRESENT && output.count == 1);
    gh_video_close(player);
    player = NULL;
    C(gh_video_open_staff(argv[1], argv[2], 2, consume, &output, &player) == GH_VIDEO_ARGUMENT);
    for (int us = 0; us < 2; ++us) {
        output = (sink){0};
        output.staff = 1;
        C(gh_video_open_staff(argv[1], argv[2], us, consume, &output, &player) == GH_VIDEO_OK);
        C(gh_video_set_muted(player, 1) == GH_VIDEO_OK);
        C(gh_video_poll(player, &status) == GH_VIDEO_OK);
        C(output.count == 1 && !status.complete && status.audio_sample_frames > 160*48000 &&
          status.audio_sample_frames <= 180*48000);
        gh_video_close(player);
        player = NULL;
    }
    puts("PASS both R023 staff streams, first picture and bounded ADX audio");
    puts("PASS ISO Movie0: nested presenter pause, remaining86/90 real frames, actual PCM DONE/EOF, foreignthread/missingcodec/presenterfailure cleanup");
    return 0;
}

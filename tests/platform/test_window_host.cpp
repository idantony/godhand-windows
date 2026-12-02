#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../src/platform/window_host.h"
#include "../../src/platform/disc.h"
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <cstring>
#include <fstream>
#include <string>
#define C(x) do{if(!(x)){std::fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);std::exit(1);}}while(0)

struct SuspensionProbe {
    unsigned count = 0;
    int values[4] = {};
};

static int suspension_changed(void *context, int paused)
{
    auto &probe = *static_cast<SuspensionProbe *>(context);
    C(probe.count < 4);
    probe.values[probe.count++] = paused;
    return 1;
}

static void CALLBACK restore_or_close(HWND hwnd, UINT, UINT_PTR timer, DWORD)
{
    C(KillTimer(hwnd, timer));
    if (timer == 1) {
        C(SetWindowPos(hwnd, nullptr, 0, 0, 640, 480, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE));
    } else {
        C(PostMessageW(hwnd, WM_CLOSE, 0, 0));
    }
}

static void check_unavailable_surface(gh_window_host *window, HWND hwnd, SuspensionProbe &suspension)
{
    C(gh_window_set_output_suspension(window, suspension_changed, &suspension) == GH_WINDOW_OK);
    // A hidden, borderless client can have a true 0x0 drawing area without
    // showing a minimized window on the desktop running the test.
    SetLastError(0);
    C(SetWindowLongPtrW(hwnd, GWL_STYLE, WS_POPUP) || GetLastError() == 0);
    const UINT flags = SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED;
    C(SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, flags));
    RECT client;
    C(GetClientRect(hwnd, &client) && client.right == 0 && client.bottom == 0);
    const unsigned char next_pixel[] = {19, 83, 151, 128};
    C(gh_window_present(window, next_pixel, sizeof(next_pixel), 1, 1, 4, 3) == GH_WINDOW_MINIMIZED);
    C(SetTimer(hwnd, 1, 30, restore_or_close));
    C(gh_window_present_when_ready(window, next_pixel, sizeof(next_pixel), 1, 1, 4, 3) == GH_WINDOW_OK);
    C(suspension.count == 2 && suspension.values[0] == 1 && suspension.values[1] == 0);
    // An already drawable presentation must not repeat either transition.
    C(gh_window_present_when_ready(window, next_pixel, sizeof(next_pixel), 1, 1, 4, 3) == GH_WINDOW_OK);
    C(suspension.count == 2);
    unsigned width, height;
    std::vector<unsigned char> pixels(640 * 480 * 4);
    C(gh_window_readback(window, pixels.data(), pixels.size(), &width, &height) == GH_WINDOW_OK);
    C(width == 640 && height == 480 && !IsWindowVisible(hwnd));
    for (size_t i = 0; i < pixels.size(); i += 4)
        C(!std::memcmp(&pixels[i], next_pixel, 3) && pixels[i + 3] == 255);

    C(SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, flags));
    C(SetTimer(hwnd, 2, 30, restore_or_close));
    C(gh_window_present_when_ready(window, next_pixel, sizeof(next_pixel), 1, 1, 4, 3) == GH_WINDOW_CLOSED);
    C(suspension.count == 3 && suspension.values[2] == 1); // Close never restarts output.
}
int main(int argc,char**argv){C(argc==2||argc==3);gh_disc*d;C(gh_disc_open(argv[1],&d)==GH_DISC_OK);std::vector<unsigned char>elf((size_t)gh_disc_boot_elf_size(d));C(gh_disc_read_boot_elf(d,0,elf.data(),elf.size())==GH_DISC_OK);gh_window_config c={};c.width=640;c.height=480;c.xinput_index=-1;gh_native_input_defaults(&c.input);C(gh_native_input_map_from_elf(elf.data(),elf.size(),0,&c.map));gh_window_host*w=nullptr;C(gh_window_create(&c,&w)==GH_WINDOW_OK);HWND hwnd=(HWND)gh_window_native_handle(w);C(hwnd&&!IsWindowVisible(hwnd));
 // Only our hidden HWND receives synthetictestmessages; not userinput evidence.
 gh_native_input_snapshot input;SendMessageW(hwnd,WM_SETFOCUS,0,0);PostMessageW(hwnd,WM_KEYDOWN,'X',1);C(gh_window_poll(w,&input)==GH_WINDOW_OK&&input.raw_pressed==0x20);PostMessageW(hwnd,WM_KEYDOWN,'X',1);C(gh_window_poll(w,&input)==GH_WINDOW_OK&&!input.raw_pressed);PostMessageW(hwnd,WM_KILLFOCUS,0,0);C(gh_window_poll(w,&input)==GH_WINDOW_OK&&!input.held&&!input.pressed&&!input.repeat_menu);
 const unsigned sw=37,sh=23;std::vector<unsigned char>source(sw*sh*4),result(640*480*4);for(unsigned y=0;y<sh;y++)for(unsigned x=0;x<sw;x++){size_t i=((size_t)y*sw+x)*4;source[i]=(unsigned char)(x*7);source[i+1]=(unsigned char)(y*11);source[i+2]=(unsigned char)(x+y);source[i+3]=37;}
 C(gh_window_present(w,source.data(),source.size(),sw,sh,16,9)==GH_WINDOW_OK);unsigned rw,rh;C(gh_window_readback(w,result.data(),result.size(),&rw,&rh)==GH_WINDOW_OK&&rw==640&&rh==480);for(unsigned y=0;y<rh;y++)for(unsigned x=0;x<rw;x++){auto*p=result.data()+((size_t)y*rw+x)*4;C(p[3]==255);if(y<60||y>=420)C(!p[0]&&!p[1]&&!p[2]);else{const auto*s=source.data()+(((size_t)(y-60)*sh/360)*sw+(size_t)x*sw/640)*4;C(!std::memcmp(p,s,3));}}
 if(argc==3){std::ifstream capture(std::string(argv[2])+"/backbuffer-1.rgba",std::ios::binary);C(capture);std::vector<unsigned char> disk(result.size());capture.read((char*)disk.data(),disk.size());C(capture.gcount()==(std::streamsize)disk.size()&&capture.peek()==EOF&&disk==result);}
 gh_frame_clock clock;C(gh_frame_clock_init(&clock,30000,1001));ULONGLONG start=GetTickCount64();for(unsigned i=0;i<3;i++)C(gh_window_wait_frame(w,&clock)==GH_WINDOW_OK);C(GetTickCount64()-start>=95&&GetTickCount64()-start<1000);C(!IsWindowVisible(hwnd));SuspensionProbe suspension;check_unavailable_surface(w,hwnd,suspension);C(gh_window_poll(w,&input)==GH_WINDOW_CLOSED);gh_window_destroy(w);gh_disc_close(d);if(argc==3){std::ifstream capture(std::string(argv[2])+"/backbuffer-1.rgba",std::ios::binary);std::vector<unsigned char>disk(result.size());capture.read((char*)disk.data(),disk.size());C(capture.gcount()==(std::streamsize)disk.size()&&disk==result);}puts("PASS hidden HWND, aspect fit, input, pacing, restored-frame pixels, pause/resume transitions and close without restart");return 0;}

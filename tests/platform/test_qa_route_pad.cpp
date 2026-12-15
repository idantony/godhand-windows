#define GH_QA_WAYPOINT_PAD 1
#include "../../src/platform/startup_qa_route_pad.h"
#include <cassert>
#include <windows.h>
#include <string>

struct File {
    FILE *p=std::tmpfile();
    File(const std::string &text="") { assert(p);assert(std::fwrite(text.data(),1,text.size(),p)==text.size());std::rewind(p); }
    ~File(){std::fclose(p);}
    std::string read(){assert(!std::fflush(p));std::rewind(p);std::string s;int c;while((c=std::fgetc(p))!=EOF)s+=char(c);return s;}
};
static gh_startup_snapshot state(uint64_t tick=10) {
    gh_startup_snapshot s={};s.ticks=tick;s.current_room=258;s.game_state=4;
    s.phase=GH_HOST_RUNNING;s.player_pose_ready=1;s.player_hp=1;return s;
}
static void parser_and_bounds() {
    for(const char *bad:{"","0","-1","+1"," 1","1x","100","10000000000000000000000"}){
        QARoutePad q;assert(!q.configure(bad,"258",100));
    }
    for(const char *bad:{"","-1","+258","0x102","65536","258 "}){
        QARoutePad q;assert(!q.configure("10",bad,100));
    }
    QARoutePad none;assert(none.configure(nullptr,nullptr,100)&&!none.enabled);
    QARoutePad partial;assert(!partial.configure("10",nullptr,100));
    QARoutePad large;assert(!large.configure("10","258",100001));
    {
        QARoutePad r;assert(r.configure("10","256",20));
        assert(r.accepts_prefix(false,true)&&r.accepts_prefix(true,false));
        assert(!r.accepts_prefix(false,false)&&!r.accepts_prefix(true,true));
        QARoutePad other;assert(other.configure("10","258",20)&&!other.accepts_prefix(false,true));
        auto s=state(9);s.current_room=256;
        File in("pad 1 512 0 0 0 0 0 0 1 0\nfinish\n"),out;
        gh_native_gamepad_sample pad={};pad.buttons=25;
        assert(r.next_new_game(s,false,in.p,out.p,pad)==QARoutePad::Prefix&&pad.buttons==25);
        ++s.ticks;
        for(int event=0;event<2;++event){
            auto blocked=r;s.event_state=event;
            assert(blocked.next_new_game(s,event!=0,in.p,out.p,pad)==QARoutePad::Stop);
            assert(!std::strcmp(blocked.reason,"outside_tape_gameplay")&&out.read().empty());
        }
        s.event_state=0;
        assert(r.next_new_game(s,true,in.p,out.p,pad)==QARoutePad::Sample&&pad.buttons==512);
        ++s.ticks;
        assert(r.next_new_game(s,true,in.p,out.p,pad)==QARoutePad::Complete);
    }
    for(const std::string &bad:std::vector<std::string>{"", "finish x\n", "finish", "pad 1 0 0 0 0 0 0 0 1 0", "\n",
        "pad 0 0 0 0 0 0 0 0 1 0\n", "pad 91 0 0 0 0 0 0 0 1 0\n",
        "pad 1 65536 0 0 0 0 0 0 1 0\n", "pad 1 1 -32769 0 0 0 0 0 1 0\n",
        "pad 1 1 0 32768 0 0 0 0 1 0\n", "pad 1 1 0 0 0 0 256 0 1 0\n",
        "pad 1 1 0 0 0 0 0 256 1 0\n", "pad 1 1 0 0 0 0 0 0 2 0\n",
        "pad 1 1 0 0 0 0 0 0 1 -1\n", "pad 1 1 0 0 0 0 0 0 1 100001\n",
        "pad 1 1 0 0 0 0 0 0 1 0 extra\n", "walk 1 nan 0 .6\n", "walk 1 0 inf .6\n",
        "walk 1 1000001 0 .6\n", "walk 1 0 0 .049\n", "walk 1 0 0 4.01\n",
        "walk 1 0x1p0 0 .6\n", "walk 1 1e999 0 .6\n", "walk 1 0 0 .6 extra\n",
        std::string("finish\0\n",8),std::string("finish\x80\n",8),std::string(512,' ')+'\n'}){
        QARoutePad q;assert(q.configure("10","258",100));File in(bad),out;
        gh_native_gamepad_sample pad={};auto s=state();
        assert(q.next(s,in.p,out.p,pad)==QARoutePad::Stop);
        assert(q.stop_code==(bad.empty()?3:2));q.report_stop(s,out.p);
        const auto log=out.read();assert(log.find("QA_ROUTE_READY")!=std::string::npos&&
            log.find("QA_ROUTE_STOP")!=std::string::npos&&log.find("QA_ROUTE_COMPLETE")==std::string::npos);
    }
}
static void pad_walk_and_environment() {
    QARoutePad q;assert(q.configure("10","258",18));
    File in("pad 3 65535 -32768 32767 -32768 32767 255 255 1 2\r\nwalk 2 0 2 .1\nwalk 2 0 2 .1\npad 3 0 0 0 0 0 0 0 0 0\nfinish\n"),out;
    auto s=state(9);gh_native_gamepad_sample pad={};pad.buttons=123;
    assert(q.next(s,in.p,out.p,pad)==QARoutePad::Prefix&&pad.buttons==123&&out.read().empty());
    s.ticks=10;
    assert(!fesetround(FE_UPWARD));assert(!feraiseexcept(FE_INVALID));errno=ERANGE;
    const unsigned csr=_mm_getcsr();const auto original=s;
    assert(q.next(s,in.p,out.p,pad)==QARoutePad::Sample&&pad.buttons==65535&&pad.left_x==-32768&&pad.left_y==32767&&
        pad.right_x==-32768&&pad.right_y==32767&&pad.left_trigger==255&&pad.right_trigger==255&&pad.connected);
    assert(errno==ERANGE&&fegetround()==FE_UPWARD&&fetestexcept(FE_INVALID)&&_mm_getcsr()==csr);
    assert(!std::memcmp(&s,&original,sizeof(s)));
    s.ticks++;assert(q.next(s,in.p,out.p,pad)==QARoutePad::Sample&&!pad.buttons);
    s.ticks++;assert(q.next(s,in.p,out.p,pad)==QARoutePad::Sample&&pad.buttons==65535);
    s.ticks++;assert(q.next(s,in.p,out.p,pad)==QARoutePad::Sample&&q.segments==1&&pad.left_y==32767);
    s.ticks++;s.player_world_position[2]=2;
    // First walk reaches the point after one real sample; second is zero-frame.
    assert(q.next(s,in.p,out.p,pad)==QARoutePad::Sample&&q.segments==3&&!pad.connected);
    for(unsigned i=0;i<2;i++){s.ticks++;assert(q.next(s,in.p,out.p,pad)==QARoutePad::Sample&&!pad.buttons);}
    s.ticks++;assert(q.next(s,in.p,out.p,pad)==QARoutePad::Complete&&q.segments==4&&s.ticks==17);
    const auto text=out.read();assert(text.find("QA_ROUTE_COMPLETE {\"tick\":17,\"segments\":4}")!=std::string::npos);
    assert(errno==ERANGE&&fegetround()==FE_UPWARD&&_mm_getcsr()==csr);
    assert(!fesetround(FE_TONEAREST));assert(!feclearexcept(FE_ALL_EXCEPT));
    // Exact-cap pad and walk expiration return READY at the completed tick.
    for(const char *command:{"pad 2 1 0 0 0 0 0 0 1 0\nfinish\n","walk 2 0 10 .6\nfinish\n"}){
        QARoutePad r;assert(r.configure("10","258",12));File ri(command),ro;auto t=state();
        for(unsigned i=0;i<2;i++){assert(r.next(t,ri.p,ro.p,pad)==QARoutePad::Sample);t.ticks++;}
        assert(r.next(t,ri.p,ro.p,pad)==QARoutePad::Complete&&r.segments==1&&t.ticks==12);
        assert(ro.read().find("QA_ROUTE_READY {\"tick\":12,\"segment\":1}")!=std::string::npos);
    }
    // No stale snapshot may silently apply an additional input.
    QARoutePad r;assert(r.configure("10","258",12));File ri("pad 2 1 0 0 0 0 0 0 1 0\n"),ro;auto t=state();
    assert(r.next(t,ri.p,ro.p,pad)==QARoutePad::Sample);
    assert(r.next(t,ri.p,ro.p,pad)==QARoutePad::Stop&&!std::strcmp(r.reason,"unexpected_tick"));
}
static void stop_without_padding() {
    for(unsigned bad=0;bad<5;bad++){
        QARoutePad q;assert(q.configure("10","258",100));File in("pad 3 1 0 0 0 0 0 0 1 0\nfinish\n"),out;
        auto s=state();gh_native_gamepad_sample pad={};assert(q.next(s,in.p,out.p,pad)==QARoutePad::Sample);
        s.ticks++;
        if(bad==0)s.current_room++;if(bad==1)s.game_state=5;if(bad==2)s.player_hp=0;
        if(bad==3)s.player_pose_ready=0;if(bad==4){s.phase=GH_HOST_FRONTIER;s.unavailable_entry=0x12c0f8;}
        const auto original=s;
        assert(q.next(s,in.p,out.p,pad)==QARoutePad::Stop&&q.segments==0&&q.used==1&&
            !std::memcmp(&original,&s,sizeof(s))&&q.stop_code==(bad==4?4:3));
        q.report_stop(s,out.p);const auto text=out.read();
        assert(text.find("QA_ROUTE_STOP")!=std::string::npos&&text.find("QA_ROUTE_COMPLETE")==std::string::npos);
    }
}
static int pipe_child() {
    static char buffer[8192];assert(!std::setvbuf(stderr,buffer,_IOFBF,sizeof(buffer)));
    QARoutePad q;assert(q.configure("10","258",12));auto s=state();gh_native_gamepad_sample pad={};
    for(;;){auto result=q.next(s,stdin,stderr,pad);
        if(result==QARoutePad::Sample){++s.ticks;continue;}
        if(result==QARoutePad::Complete)return 0;
        q.report_stop(s,stderr);return q.stop_code;
    }
}
static std::string line(HANDLE pipe) {
    const DWORD started=GetTickCount();std::string text;
    for(;;){DWORD bytes=0;assert(PeekNamedPipe(pipe,nullptr,0,nullptr,&bytes,nullptr));
        if(bytes){char c;DWORD got=0;assert(ReadFile(pipe,&c,1,&got,nullptr)&&got==1);if(c!='\r')text+=c;if(c=='\n')return text;}
        else {assert(GetTickCount()-started<5000);Sleep(1);}
    }
}
static void pipe_handshake() {
    SECURITY_ATTRIBUTES sa={sizeof(sa),nullptr,TRUE};HANDLE in_read=nullptr,in_write=nullptr,out_read=nullptr,out_write=nullptr;
    assert(CreatePipe(&in_read,&in_write,&sa,0)&&CreatePipe(&out_read,&out_write,&sa,0));
    assert(SetHandleInformation(in_write,HANDLE_FLAG_INHERIT,0)&&SetHandleInformation(out_read,HANDLE_FLAG_INHERIT,0));
    char executable[32768]={};assert(GetModuleFileNameA(nullptr,executable,sizeof(executable)));
    std::string command=std::string("\"")+executable+"\" --pipe-session";
    STARTUPINFOA si={};si.cb=sizeof(si);si.dwFlags=STARTF_USESTDHANDLES;
    si.hStdInput=in_read;si.hStdOutput=out_write;si.hStdError=out_write;PROCESS_INFORMATION pi={};
    assert(CreateProcessA(nullptr,&command[0],nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,nullptr,&si,&pi));
    CloseHandle(in_read);CloseHandle(out_write);
    assert(line(out_read)=="QA_ROUTE_READY {\"tick\":10,\"segment\":0}\n");
    auto write=[&](const char *text){DWORD done=0;assert(WriteFile(in_write,text,DWORD(std::strlen(text)),&done,nullptr)&&done==std::strlen(text));};
    write("pad 2 16384 0 0 0 0 0 0 1 0\n");
    assert(line(out_read)=="QA_ROUTE_READY {\"tick\":12,\"segment\":1}\n");
    write("finish\n");assert(line(out_read)=="QA_ROUTE_COMPLETE {\"tick\":12,\"segments\":1}\n");
    assert(WaitForSingleObject(pi.hProcess,5000)==WAIT_OBJECT_0);DWORD code=99;
    assert(GetExitCodeProcess(pi.hProcess,&code)&&!code);
    CloseHandle(in_write);CloseHandle(out_read);CloseHandle(pi.hThread);CloseHandle(pi.hProcess);
}
int main(int argc,char **argv) {
    if(argc==2&&!std::strcmp(argv[1],"--pipe-session"))return pipe_child();
    parser_and_bounds();pad_walk_and_environment();stop_without_padding();pipe_handshake();
    std::puts("PASS forward-only QA route protocol: strict ASCII/cap/pad bounds, walk reuse, exact frame/segment accounting, stops, FEnv/MXCSR/errno and real buffered pipe READY/finish handshake");
}

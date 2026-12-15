#ifndef GH_STARTUP_QA_ROUTE_PAD_H
#define GH_STARTUP_QA_ROUTE_PAD_H
#if !defined(GH_QA_WAYPOINT_PAD) || GH_QA_WAYPOINT_PAD != 1
#error QA route input belongs only to the explicit waypoint probe
#endif
#include "startup_qa_waypoint_pad.h"
#include "startup_qa_pad_sample.h"
#include <string>
#if defined(__SSE__) || defined(_M_X64) || defined(_M_IX86)
#include <xmmintrin.h>
#endif

/* Forward-only physical input. No host pointer or game write API is retained. */
struct QARoutePad {
    enum Result { Prefix, Sample, Complete, Stop };
    enum Mode { Idle, Pad, Walk };
    uint64_t from=0,cap=0,segments=0,start=0,used=0,frames=0,pulse=0,last_tick=0;
    unsigned room=0;
    bool enabled=false,started=false,awaiting_tick=false,finished=false,reported=false;
    Mode mode=Idle;
    int stop_code=3;
    const char *reason=nullptr;
    gh_native_gamepad_sample held={};
    QAWaypointPad waypoint;

    struct Environment {
        int previous_errno=errno;
        fenv_t environment;
        bool held=false,valid=false;
#if defined(__SSE__) || defined(_M_X64) || defined(_M_IX86)
        unsigned mxcsr=_mm_getcsr();
#endif
        Environment() { held=feholdexcept(&environment)==0;valid=held&&fesetround(FE_TONEAREST)==0; }
        ~Environment() {
            if(held)(void)fesetenv(&environment);
#if defined(__SSE__) || defined(_M_X64) || defined(_M_IX86)
            _mm_setcsr(mxcsr);
#endif
            errno=previous_errno;
        }
    };
    static bool integer(const std::string &text,uint64_t maximum,uint64_t &out) {
        if(text.empty())return false;
        out=0;
        for(unsigned char c:text){
            if(c<'0'||c>'9'||uint64_t(c-'0')>maximum||out>(maximum-uint64_t(c-'0'))/10)return false;
            out=out*10+uint64_t(c-'0');
        }
        return out<=maximum;
    }
    static bool axis(const std::string &text,int &out) {
        const bool negative=!text.empty()&&text[0]=='-';uint64_t value=0;
        if(!integer(negative?text.substr(1):text,negative?32768:32767,value))return false;
        out=negative?-int(value):int(value);return true;
    }
    static bool scalar(const std::string &text,float &out) {
        if(text.empty())return false;
        size_t i=0;if(text[i]=='+'||text[i]=='-')++i;
        unsigned digits=0;while(i<text.size()&&text[i]>='0'&&text[i]<='9'){++i;++digits;}
        if(i<text.size()&&text[i]=='.'){++i;while(i<text.size()&&text[i]>='0'&&text[i]<='9'){++i;++digits;}}
        if(!digits)return false;
        if(i<text.size()&&(text[i]=='e'||text[i]=='E')){
            ++i;if(i<text.size()&&(text[i]=='+'||text[i]=='-'))++i;
            const size_t first=i;while(i<text.size()&&text[i]>='0'&&text[i]<='9')++i;
            if(i==first)return false;
        }
        if(i!=text.size())return false;
        char *end=nullptr;errno=0;out=std::strtof(text.c_str(),&end);
        return !errno&&end==text.c_str()+text.size()&&std::isfinite(out)&&std::fabs(out)<=1000000;
    }
    bool configure(const char *first,const char *room_text,uint64_t maximum) {
        Environment preserve;if(!preserve.valid)return false;
        if(!first&&!room_text)return true;
        uint64_t parsed_room=0;
        if(enabled||!first||!room_text||!integer(first,100000,from)||!from||
           maximum>100000||from>=maximum||!integer(room_text,65535,parsed_room))return false;
        room=unsigned(parsed_room);cap=maximum;enabled=true;return true;
    }
    bool configure(uint64_t maximum) {
        return configure(std::getenv("GODHAND_QA_ROUTE_FROM"),std::getenv("GODHAND_QA_ROUTE_ROOM"),maximum);
    }
    // The Move-indexed New Game tape and a raw prefix are mutually exclusive.
    // A CSV prefix must have sampled normal play before handing off to stdin.
    bool accepts_prefix(bool raw,bool new_game) const {
        return raw!=new_game&&(!new_game||room==0x100);
    }
    Result next_new_game(const gh_startup_snapshot &s,bool sampled,FILE *input,FILE *output,
                         gh_native_gamepad_sample &pad) {
        if(enabled&&s.ticks>=from&&s.current_room==room&&s.game_state==4&&
           s.phase==GH_HOST_RUNNING&&s.player_hp&&!s.unavailable_entry&&(!sampled||s.event_state))
            return reject("outside_tape_gameplay");
        return next(s,input,output,pad);
    }
    Result reject(const char *why,int code=3) { reason=why;stop_code=code;return Stop; }
    bool healthy(const gh_startup_snapshot &s) {
        if(s.phase==GH_HOST_FRONTIER){reason="frontier";stop_code=4;return false;}
        if(s.phase!=GH_HOST_RUNNING){reason="host_stopped";return false;}
        if(s.current_room!=room){reason="room_changed";return false;}
        if(s.game_state!=4){reason="game_state_changed";return false;}
        if(!s.player_pose_ready||!std::isfinite(s.player_yaw)||!std::isfinite(s.player_world_position[0])||
           !std::isfinite(s.player_world_position[1])||!std::isfinite(s.player_world_position[2])){
            reason="player_pose_unavailable";return false;}
        if(!s.player_hp){reason="player_dead";return false;}
        if(s.unavailable_entry){reason="frontier";stop_code=4;return false;}
        return true;
    }
    /* A newline is mandatory. EOF alone is an orderly controller disconnect;
     * a partial, binary, oversized or non-ASCII command is a protocol error. */
    static int read_line(FILE *input,std::vector<std::string> &tokens) {
        std::string line;
        for(;;){
            const int c=std::fgetc(input);
            if(c==EOF)return line.empty()&&!std::ferror(input)?0:-1;
            if(c=='\n')break;
            if(line.size()==511||c==0||c>126||(c<32&&c!='\t'&&c!='\r'))return -1;
            line.push_back(char(c));
        }
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        size_t i=0;
        while(i<line.size()){
            while(i<line.size()&&(line[i]==' '||line[i]=='\t'))++i;
            const size_t start=i;
            while(i<line.size()&&line[i]!=' '&&line[i]!='\t'){
                if(line[i]=='\r')return -1;
                ++i;
            }
            if(i!=start)tokens.push_back(line.substr(start,i-start));
        }
        return tokens.empty()?-1:1;
    }
    bool command(const std::vector<std::string> &v,const gh_startup_snapshot &s) {
        uint64_t count=0;
        if(s.ticks>cap||v.size()<2||!integer(v[1],100000,count)||!count||count>cap-s.ticks)return false;
        if(v[0]=="pad"&&v.size()==11){
            uint64_t buttons,left,right,connected,period;int x,y,rx,ry;
            if(!integer(v[2],65535,buttons)||!axis(v[3],x)||!axis(v[4],y)||!axis(v[5],rx)||!axis(v[6],ry)||
               !integer(v[7],255,left)||!integer(v[8],255,right)||!integer(v[9],1,connected)||
               !integer(v[10],100000,period)||
               !qa_make_pad_sample(unsigned(buttons),x,y,rx,ry,unsigned(left),unsigned(right),unsigned(connected),held))return false;
            pulse=period;mode=Pad;
        }else if(v[0]=="walk"&&v.size()==5){
            float x,z,radius;
            if(!scalar(v[2],x)||!scalar(v[3],z)||!scalar(v[4],radius)||radius<.05f||radius>4)return false;
            waypoint=QAWaypointPad{};waypoint.enabled=true;waypoint.from=s.ticks;waypoint.room=room;
            waypoint.radius=radius;waypoint.points.push_back({x,z});mode=Walk;
        }else return false;
        start=s.ticks;used=0;frames=count;return true;
    }
    Result next_values(const gh_startup_snapshot &s,FILE *input,FILE *output,gh_native_gamepad_sample &pad) {
        if(!enabled||s.ticks<from)return Prefix;
        if(!healthy(s))return Stop;
        if((!started&&s.ticks!=from)||(awaiting_tick&&s.ticks!=last_tick+1))return reject("unexpected_tick");
        if(finished||s.ticks>cap)return reject("unexpected_tick");
        started=true;awaiting_tick=false;
        for(;;){
            if(mode!=Idle&&used==frames){++segments;mode=Idle;}
            if(mode==Idle){
                if(std::fflush(output)||std::fprintf(output,"QA_ROUTE_READY {\"tick\":%llu,\"segment\":%llu}\n",
                    (unsigned long long)s.ticks,(unsigned long long)segments)<0||std::fflush(output))return reject("trace_io",2);
                std::vector<std::string> tokens;const int read=read_line(input,tokens);
                if(!read)return reject("input_closed");
                if(read<0)return reject("protocol_error",2);
                if(tokens.size()==1&&tokens[0]=="finish"){
                    if(std::fprintf(output,"QA_ROUTE_COMPLETE {\"tick\":%llu,\"segments\":%llu}\n",
                        (unsigned long long)s.ticks,(unsigned long long)segments)<0||std::fflush(output))return reject("trace_io",2);
                    finished=reported=true;return Complete;
                }
                if(!command(tokens,s))return reject("protocol_error",2);
            }
            if(mode==Walk){
                if(!waypoint.sample(s,pad))return reject("invalid_walk_snapshot");
                if(waypoint.index==waypoint.points.size()){++segments;mode=Idle;continue;}
            }else{
                pad=held;if(pulse&&used%pulse)pad.buttons=0;
            }
            if(s.ticks==cap)return reject("cap_reached");
            ++used;last_tick=s.ticks;awaiting_tick=true;return Sample;
        }
    }
    Result next(const gh_startup_snapshot &s,FILE *input,FILE *output,gh_native_gamepad_sample &pad) {
        Environment preserve;if(!preserve.valid)return reject("floating_environment",2);
        return next_values(s,input,output,pad);
    }
    void report_stop(const gh_startup_snapshot &s,FILE *output) {
        Environment preserve;if(!enabled||reported)return;
        if(!reason){if(!healthy(s)){}else reason="probe_stopped";}
        std::fflush(output);
        std::fprintf(output,"QA_ROUTE_STOP {\"tick\":%llu,\"segments\":%llu,\"reason\":\"%s\"}\n",
            (unsigned long long)s.ticks,(unsigned long long)segments,reason);
        std::fflush(output);reported=true;
    }
};
#endif

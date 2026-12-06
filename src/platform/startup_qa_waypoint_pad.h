#ifndef GH_STARTUP_QA_WAYPOINT_PAD_H
#define GH_STARTUP_QA_WAYPOINT_PAD_H
#include "startup_host.h"
#include <cerrno>
#include <cfenv>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

/* QA input generation only. Reuses the private R101 recorder's physical
 * steering rule. Reads a post-tick snapshot and returns ordinary pad input;
 * exported samples must pass a controller-disabled stock replay. */
struct QAWaypointPad {
    struct Point { float x,z; };
    std::vector<Point> points;
    uint64_t from=0,last_tick=0;
    unsigned room=0,index=0,turn_samples=0;
    float radius=0.6f;
    bool enabled=false;

    bool configure(const char *start,const char *room_text,const char *route,
                   const char *radius_text,uint64_t cap)
    {
        const int saved_errno=errno;
        fenv_t env;
        if(feholdexcept(&env)){errno=saved_errno;return false;}
        if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);errno=saved_errno;return false;}
        const bool valid=configure_values(start,room_text,route,radius_text,cap);
        const bool restored=fesetenv(&env)==0;
        errno=saved_errno;
        return valid&&restored;
    }
    bool configure_values(const char *start,const char *room_text,const char *route,
                          const char *radius_text,uint64_t cap)
    {
        if(!start&&!room_text&&!route&&!radius_text)return true;
        if(!start||!room_text||!route||enabled||!points.empty())return false;
        auto integer=[](const char *text,uint64_t &out){
            if(!text||*text<'0'||*text>'9')return false;
            char *end=nullptr;errno=0;out=std::strtoull(text,&end,10);
            return !errno&&end!=text&&!*end;
        };
        uint64_t parsed_room=0;
        if(!integer(start,from)||!from||from>=cap||cap>100000||
           !integer(room_text,parsed_room)||parsed_room>0xffff)return false;
        room=unsigned(parsed_room);
        if(radius_text){
            char *end=nullptr;errno=0;radius=std::strtof(radius_text,&end);
            if(errno||end==radius_text||*end||!std::isfinite(radius)||radius<0.05f||radius>4)return false;
        }
        const char *p=route;
        while(*p){
            Point point;char *end=nullptr;
            if(points.size()==32)return false;
            errno=0;point.x=std::strtof(p,&end);
            if(errno||end==p||*end!=',')return false;
            p=end+1;errno=0;point.z=std::strtof(p,&end);
            if(errno||end==p||!std::isfinite(point.x)||!std::isfinite(point.z)||
               std::fabs(point.x)>1000000||std::fabs(point.z)>1000000)return false;
            points.push_back(point);p=end;
            if(!*p)break;
            if(*p++!=';'||!*p)return false;
        }
        enabled=!points.empty();return enabled;
    }
    bool configure(uint64_t cap)
    {
        return configure(std::getenv("GODHAND_QA_WAYPOINT_FROM"),
            std::getenv("GODHAND_QA_WAYPOINT_ROOM"),
            std::getenv("GODHAND_QA_WAYPOINTS"),
            std::getenv("GODHAND_QA_WAYPOINT_RADIUS"),cap);
    }
    bool applies(const gh_startup_snapshot &s) const
    {
        return enabled&&s.ticks>=from&&s.current_room==room&&s.game_state==4;
    }
    bool sample(const gh_startup_snapshot &s,gh_native_gamepad_sample &out)
    {
        const int saved_errno=errno;
        fenv_t env;
        if(feholdexcept(&env)){errno=saved_errno;return false;}
        if(fesetround(FE_TONEAREST)){(void)fesetenv(&env);errno=saved_errno;return false;}
        out={};out.connected=1;
        bool valid=applies(s)&&s.ticks>last_tick;
        if(valid){
            last_tick=s.ticks;
            valid=s.player_pose_ready&&std::isfinite(s.player_yaw)&&
                std::isfinite(s.player_world_position[0])&&std::isfinite(s.player_world_position[2]);
        }
        if(valid){
            while(index<points.size()){
                const float dx=points[index].x-s.player_world_position[0];
                const float dz=points[index].z-s.player_world_position[2];
                if(dx*dx+dz*dz>radius*radius){
                    /* 108B0C computes angle(-work1F0,work1F1); C300/C5A8
                     * apply that signed relative angle to actor104. Holding
                     * input continuously lets the original action decide when
                     * to accept it and avoids pilot-made neutral/push edges. */
                    const float desired=std::atan2(dx,dz);
                    const float turn=std::remainder(desired-s.player_yaw,6.283185307f);
                    out.left_y=std::fabs(turn)>1.18f?5500:32767;
                    if(std::fabs(turn)>0.06f){out.left_x=turn>0?-32767:32767;++turn_samples;}
                    if((s.ticks-from)%12==0)
                        std::fprintf(stderr,"QA_WAYPOINT_CONTROL {\"tick\":%llu,\"index\":%u,\"position\":[%.6f,%.6f],"
                            "\"target\":[%.6f,%.6f],\"desired_heading\":%.6f,\"observed_yaw\":%.6f,"
                            "\"error\":%.6f,\"turn_samples\":%u,\"pad\":[%d,%d]}\n",
                            (unsigned long long)s.ticks,index,(double)s.player_world_position[0],(double)s.player_world_position[2],
                            (double)points[index].x,(double)points[index].z,(double)desired,(double)s.player_yaw,
                            (double)turn,turn_samples,int(out.left_x),int(out.left_y));
                    break;
                }
                std::fprintf(stderr,"QA_WAYPOINT_REACHED {\"tick\":%llu,\"index\":%u,\"x\":%.6f,\"z\":%.6f}\n",
                    (unsigned long long)s.ticks,index,(double)s.player_world_position[0],(double)s.player_world_position[2]);
                ++index;
            }
        }
        const bool restored=fesetenv(&env)==0;
        errno=saved_errno;
        return valid&&restored;
    }
};
#endif

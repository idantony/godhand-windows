#include "../../src/platform/startup_qa_waypoint_pad.h"
#include <cassert>
#include <string>
int main()
{
    for(const char *bad:{"", "1,2;", "nan,2", "1,inf", "1,2junk", "1,2;;3,4"}){
        QAWaypointPad q;assert(!q.configure("10","257",bad,nullptr,100));
    }
    for(const char *bad:{"-1","0","100","18446744073709551616"}){
        QAWaypointPad q;assert(!q.configure(bad,"257","1,2",nullptr,100));
    }
    std::string many="1,2";for(unsigned i=0;i<32;++i)many+=";1,2";
    QAWaypointPad too_many;assert(!too_many.configure("10","257",many.c_str(),nullptr,100));
    assert(!fesetround(FE_UPWARD));assert(!feraiseexcept(FE_INVALID));errno=ERANGE;
    QAWaypointPad q;assert(q.configure("10","257","0,0;0,2;2,2","0.1",100));
    assert(errno==ERANGE&&fegetround()==FE_UPWARD&&(fetestexcept(FE_INVALID)!=0));
    gh_startup_snapshot s={};s.ticks=10;s.current_room=257;s.game_state=4;s.player_pose_ready=1;
    const gh_startup_snapshot original=s;
    gh_native_gamepad_sample pad={};
    assert(!fesetround(FE_DOWNWARD));assert(!feraiseexcept(FE_DIVBYZERO));errno=EDOM;
    assert(q.sample(s,pad)&&q.index==1&&pad.connected&&pad.left_y==32767&&!pad.left_x&&!pad.buttons);
    assert(errno==EDOM&&fegetround()==FE_DOWNWARD&&(fetestexcept(FE_DIVBYZERO)!=0));
    assert(!std::memcmp(&s,&original,sizeof(s)));
    assert(!q.sample(s,pad)); // A repeated snapshot cannot advance the pilot.
    s.ticks++;s.player_world_position[2]=2;
    assert(q.sample(s,pad)&&q.index==2&&pad.left_x==-32767&&!pad.right_x&&!pad.buttons);
    s.ticks++;s.player_state[0]=1;s.player_state[1]=0x17;
    assert(q.sample(s,pad)&&pad.left_x==-32767&&pad.left_y&&!pad.buttons);
    s.ticks++;s.player_world_position[0]=2;
    assert(q.sample(s,pad)&&q.index==3&&!pad.left_x&&!pad.left_y&&!pad.buttons);
    s.ticks++;assert(q.sample(s,pad)&&q.index==3&&!pad.left_y);
    s.current_room=258;assert(!q.applies(s));
    s.current_room=257;s.player_world_position[0]=NAN;s.ticks++;
    assert(!q.sample(s,pad)&&!pad.left_y);
    assert(!fesetround(FE_TONEAREST));
    std::puts("PASS bounded waypoint configuration, continuous points, physical-only outputs, snapshot/FEnv/errno preserved, stale/nonfinite rejection");
}

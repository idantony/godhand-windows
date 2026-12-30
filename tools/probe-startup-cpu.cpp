#include "../src/platform/startup_qa_enemy_observation.h"
#include "../src/platform/native_enemy_observation_trace.h"
#include "../src/platform/startup_qa_display_refresh.h"
/* Developer replay of the native scheduler and packet producers. */
#include "../tests/platform/startup_cpu_sink.h"
#include "../src/platform/startup_qa_repeat_square.h"
#include "../src/platform/startup_qa_r100_pad_tape.h"
#include "../src/platform/startup_qa_r102_walk.h"
#ifdef GH_QA_WAYPOINT_PAD
#include "../src/platform/startup_qa_waypoint_pad.h"
#if GH_QA_WAYPOINT_PAD == 1
#include "../src/platform/startup_qa_route_pad.h"
#endif
#endif
#include "../src/platform/startup_qa_r102_punch.h"
#include "../src/platform/startup_qa_title.h"
#include "../src/platform/startup_qa_save_map_continue.h"
#include "../src/platform/disc.h"
#include "../src/platform/startup_qa_raw_pad_tape.h"
#include "../src/platform/startup_qa_peripheral_input.h"
#include "../src/platform/startup_qa_title_audio_hold.h"
#include "../src/platform/startup_qa_game_over.h"
#include <cerrno>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <io.h>
#include <string>
#include <thread>
#include <vector>

#ifdef GH_NATIVE_STARTUP_QA
extern "C" void gh_startup_host_qa_enable_cpu_scene_timing(gh_startup_host *host);
#endif

/* The CRT normally sends redirected stderr to disk one write at a time.
 * Keep interactive streams and pipes immediate. Flush the regular-file
 * trace every eight updates for live prefix observers. */
static bool buffered_trace=false;
static void setup_trace()
{
    static char bytes[64*1024];
    const int saved=errno;
    const intptr_t fd=_get_osfhandle(_fileno(stderr));
    if(fd>=0&&GetFileType(reinterpret_cast<HANDLE>(fd))==FILE_TYPE_DISK&&
       !std::getenv("GODHAND_TRACE_UNBUFFERED"))
        buffered_trace=std::setvbuf(stderr,bytes,_IOFBF,sizeof(bytes))==0;
    errno=saved;
}

static int fail(const char *operation)
{
    std::fprintf(stderr,"CPU replay failed during %s\n",operation);
    return 2;
}

static bool load_input_map(const char *iso,std::vector<uint8_t> &elf,gh_native_input_map &map)
{
    gh_disc *opened=nullptr;
    if(gh_disc_open(iso,&opened)!=GH_DISC_OK)return false;
    const std::unique_ptr<gh_disc,decltype(&gh_disc_close)> disc(opened,gh_disc_close);
    const uint64_t bytes=gh_disc_boot_elf_size(disc.get());
    if(!bytes||bytes>elf.max_size())return false;
    elf.resize(static_cast<size_t>(bytes));
    return gh_disc_read_boot_elf(disc.get(),0,elf.data(),elf.size())==GH_DISC_OK&&
           gh_native_input_map_from_elf(elf.data(),elf.size(),1,&map);
}

static void approach_trace(const gh_startup_snapshot &s,uint64_t room_frames)
{
    std::fprintf(stderr,"CPU_R102_APPROACH frame=%llu tick=%llu xyz=%.6f,%.6f,%.6f "
        "yaw=%.6f hp=%u state=%02X/%02X/%02X player_entry=%08X player_frontier=%08X target=%u\n",
        (unsigned long long)room_frames,(unsigned long long)s.ticks,
        (double)s.player_world_position[0],(double)s.player_world_position[1],
        (double)s.player_world_position[2],(double)s.player_yaw,s.player_hp,
        s.player_state[0],s.player_state[1],s.player_state[2],s.player_state_entry,
        s.player_update_frontier,s.player_attack_target);
}

static bool empty_card(const char *profile)
{
    WIN32_FIND_DATAA entry;
    const std::string pattern=std::string(profile)+"\\*";
    HANDLE scan=FindFirstFileA(pattern.c_str(),&entry);
    if(scan==INVALID_HANDLE_VALUE)return GetLastError()==ERROR_FILE_NOT_FOUND;
    bool empty=true;
    do{
        if(std::strcmp(entry.cFileName,".")&&std::strcmp(entry.cFileName,"..")){
            empty=false;
            break;
        }
    }while(FindNextFileA(scan,&entry));
    FindClose(scan);
    return empty;
}

struct R102CardProbe {
    bool save_selected=false,save_verified=false,title_list_seen=false;
    uint32_t phase=UINT32_MAX,subphase=UINT32_MAX;
    uint64_t last_frame=0;
    bool confirm_choice=false;

    gh_native_gamepad_sample save_pad(const gh_startup_snapshot &s,uint64_t presented)
    {
        gh_native_gamepad_sample pad={};
        pad.connected=1;
        if(!save_selected&&s.save_map_active&&s.save_map_phase==5&&s.save_map_selected==0&&
           s.scene_frame_ready&&presented&&s.scene_frame_serial==presented){
            save_selected=true;
            pad.buttons=0x1000;
            std::fprintf(stderr,"CPU_R102_SAVE_MAP_SELECT tick=%llu choice=0\n",(unsigned long long)s.ticks);
        }
        if(!save_selected||!s.mc_ui_live)return pad;
        if(phase!=s.mc_phase||subphase!=s.mc_subphase){
            if(phase!=s.mc_phase)confirm_choice=false;
            phase=s.mc_phase;
            subphase=s.mc_subphase;
            std::fprintf(stderr,"CPU_R102_SAVE_MC tick=%llu phase=%u sub=%u mask=%X done=%d error=%d\n",
                (unsigned long long)s.ticks,phase,subphase,s.mc_present_mask,s.mc_done,s.mc_error);
        }
        if(phase==14&&subphase==1&&s.mc_present_mask)save_verified=true;
        if(!s.mc_frame_ready||s.mc_frame_serial==last_frame||s.ticks%6)return pad;
        last_frame=s.mc_frame_serial;
        if((phase==6||phase==7)&&(subphase==1||subphase==2)){
            if(phase==7&&!confirm_choice){pad.buttons=0x0008;confirm_choice=true;}
            else pad.buttons=0x1000;
        }
        return pad;
    }

    gh_native_gamepad_sample load_pad(const gh_startup_snapshot &s)
    {
        gh_native_gamepad_sample pad={};
        pad.connected=1;
        if(s.mc_load_mode){
            if((s.mc_phase==3||s.mc_phase==4)&&(s.mc_subphase==1||s.mc_subphase==2)&&s.mc_present_mask){
                if(!title_list_seen)std::fprintf(stderr,"CPU_R102_TITLE_LOAD_LIST tick=%llu mask=%X\n",
                    (unsigned long long)s.ticks,s.mc_present_mask);
                title_list_seen=true;
                if(s.ticks%6==0)pad.buttons=0x1000;
            }
        }else if(s.title_live){
            if(s.title_mode==1&&s.ticks%30==0)pad.buttons=0x1000;
            else if(s.title_mode==3&&s.title_phase>=1&&s.title_phase<=3&&s.title_subphase==1&&
                    (s.title_phase==1||s.title_timer>=5)&&s.ticks%6==0){
                if(s.title_phase==1||s.title_game_selection==1)pad.buttons=0x1000;
                else if(s.title_phase==2&&s.title_game_selection==0)pad.buttons=0x0008;
            }
        }
        return pad;
    }
};


static const char *qa_nullable_bool(int value)
{
    return value < 0 ? "null" : value ? "true" : "false";
}

static int qa_trace_r102_room(gh_startup_host *host, const gh_startup_snapshot &snapshot)
{
    gh_native_r102_room_observation row = {};
    if (gh_startup_host_observe_r102_room(host, &row) != GH_HOST_OK) return 0;
    const bool known = row.room_epoch != 0;
    std::fprintf(stderr, "QA_R102_ROOM_POST {\"tick\":%llu,\"room\":%u,\"completed\":%s,\"room_known\":%s,",
        (unsigned long long)snapshot.ticks, (unsigned)snapshot.current_room,
        qa_nullable_bool(row.completed), qa_nullable_bool(known));
    if (known)
        std::fprintf(stderr, "\"epoch\":%llu,\"defeats\":%u,", (unsigned long long)row.room_epoch, row.defeats);
    else
        std::fputs("\"epoch\":null,\"defeats\":null,", stderr);
    std::fprintf(stderr, "\"dead2\":%s,\"dead16\":%s,\"door_bit29\":%s,\"area15_known\":%s,\"area15_inside\":%s}\n",
        qa_nullable_bool(row.dead2), qa_nullable_bool(row.dead16), qa_nullable_bool(known ? row.door_open : -1),
        qa_nullable_bool(row.area15_inside >= 0), qa_nullable_bool(row.area15_inside));
    return 1;
}

static int replay(gh_startup_host *host,fixture_sink &sink,const char *ffmpeg,gh_native_input &input,
    uint64_t max_ticks,bool controlled_r003,QAR100PadTape &tape,uint64_t after_victory,bool jump_r105,
    bool walk_r102,bool approach_r102,bool save_r102,bool load_r102,uint64_t load_frames,bool steer_r102,const std::vector<gh_native_gamepad_sample> *raw,gh_qa_title_audio_checkpoint audio_checkpoint,
    bool ordinary_window,QADisplayRefresh &refresh,const QAEnemyObservation &enemies,
    const QAEnemyObservation &room_observation)
{
    if(!configure_cpu_sink(host,&sink,ffmpeg))return fail("consumer setup");
    if(refresh.mode!=QADisplayRefresh::Disabled&&
       gh_startup_host_set_display_field_sampler(host,QADisplayRefresh::poll,&refresh)!=GH_HOST_OK)
        return fail("explicit DWM refresh sampler binding");
    QAPeripheralInput peripheral;
    if(!peripheral.load(&input,std::getenv("GODHAND_QA_PERIPHERAL_INPUT_TAPE"))||
       gh_startup_host_set_peripheral_input(host,QAPeripheralInput::poll,&peripheral)!=GH_HOST_OK)
        return fail("extra peripheral input source");
    const char *port_tape=ordinary_window?std::getenv("GODHAND_QA_WINDOW_PORT_TAPE"):nullptr;
    std::vector<unsigned> window_ports;
    if(port_tape){
        if(!raw)return fail("window port trace requires raw samples");
        FILE *file=std::fopen(port_tape,"rb");
        if(!file)return fail("window port trace open");
        unsigned tick=0,focused=0,connected=0;
        int parsed=0;
        bool valid=true;
        while((parsed=std::fscanf(file,"%u %u %u",&tick,&focused,&connected))==3){
            if(tick!=window_ports.size()||tick>=raw->size()||focused>1||connected>1){valid=false;break;}
            window_ports.push_back(focused|(connected<<1));
        }
        valid=valid&&parsed==EOF&&!std::ferror(file)&&window_ports.size()==raw->size();
        if(std::fclose(file)!=0||!valid)return fail("invalid window port trace");
    }
    unsigned previous_port=3;
    uint64_t port_ticks=0,port_changes=0;
    const char *over_trace_option=std::getenv("GODHAND_QA_GAME_OVER_TRACE");
    if(over_trace_option&&std::strcmp(over_trace_option,"1"))return fail("game-over trace option");
    const bool over_trace=over_trace_option!=nullptr;
    const char *retry_option=std::getenv("GODHAND_QA_GAME_OVER_RETRY");
    if(retry_option&&(std::strcmp(retry_option,"1")||!tape.enabled||raw||controlled_r003||jump_r105||load_r102))
        return fail("game-over retry requires original New Game pad tape");
    QAGameOverRetryProbe retry;retry.enabled=retry_option!=nullptr;
    bool retry_released=false;
    std::vector<gh_native_gamepad_sample> retry_post_pad;
    const char *retry_post_path=std::getenv("GODHAND_QA_RETRY_PAD_TAPE");
    if(retry_post_path&&(!retry.enabled||!qa_load_tick_pad_tape(retry_post_path,retry_post_pad)))
        return fail("post-retry tick pad tape");
    uint64_t retry_post_origin=0;size_t retry_post_applied=0;bool retry_post_complete=false;
    bool over_seen=false;int over_previous_ready=-1;uint32_t over_previous_count=UINT32_MAX,over_previous_state=0;
    QAStartupTitleProbe title;
    QASaveMapContinueProbe r002_save_map;
    R102CardProbe card;
    bool card_complete=false;
    QARepeatSquareProbe combat;
    combat.enabled=!raw&&!controlled_r003&&!tape.enabled&&!load_r102;
    combat.triangle=combat.pair=combat.continue_after_pair=combat.packet_only=true;

    gh_startup_snapshot snapshot={};
    if(gh_startup_host_snapshot(host,&snapshot)!=GH_HOST_OK)return fail("initial snapshot");
    const auto started=std::chrono::steady_clock::now();
    const char *pace_setting=std::getenv("GODHAND_QA_CPU_WINDOW_CADENCE");
    if(pace_setting&&std::strcmp(pace_setting,"1")!=0)return fail("unknown CPU cadence");
    const char *pace_from_setting=std::getenv("GODHAND_QA_CPU_WINDOW_CADENCE_FROM_TICK");
    unsigned long long pace_from=1;
    if(pace_from_setting){
        char *end=nullptr;errno=0;pace_from=std::strtoull(pace_from_setting,&end,10);
        if(pace_setting||errno||!end||*end||!pace_from||pace_from_setting[0]=='-')return fail("unknown CPU cadence start tick");
    }
    const char *pace_through_setting=std::getenv("GODHAND_QA_CPU_WINDOW_CADENCE_THROUGH_TICK");
    unsigned long long pace_through=UINT64_MAX;
    if(pace_through_setting){
        char *end=nullptr;errno=0;pace_through=std::strtoull(pace_through_setting,&end,10);
        if(!pace_from_setting||errno||!end||*end||pace_through<pace_from||
           pace_through>max_ticks||pace_through_setting[0]=='-')return fail("unknown CPU cadence end tick");
    }
    const bool window_cadence=pace_setting||pace_from_setting;
    bool fast_movie=false;
    uint64_t movie_sleeps_omitted=0;
#if defined(GH_NATIVE_STARTUP_QA) && !defined(GH_QA_WAYPOINT_PAD)
    if(raw&&!ordinary_window&&!window_cadence&&refresh.mode==QADisplayRefresh::Disabled){
        const char *option=std::getenv("GODHAND_QA_CPU_FAST_MOVIE_POLLS");
        if(option){
            const wchar_t *schedule=_wgetenv(L"GODHAND_QA_MOVIE0_POLL_SCHEDULE");
            if(std::strcmp(option,"1")||!schedule||!*schedule)return fail("bound Movie0 schedule required");
            fast_movie=true;
        }
    }
#endif
    uint64_t first_paced_tick=0,last_paced_tick=0;
    double range_seconds=0;
    uint64_t paced_ticks=0;
    auto pace_started=started;
    using WindowTick=std::chrono::duration<int,std::ratio<GH_STARTUP_RATE_DENOMINATOR,GH_STARTUP_RATE_NUMERATOR>>;
    const auto period=std::chrono::duration_cast<std::chrono::steady_clock::duration>(WindowTick{1});
    auto next_tick=started;
    uint64_t completed_frames=0,r003_handoff=0,r003_frames=0;
    uint64_t post_victory_frames=0;
    uint64_t r102_first_tick=0,r102_frames=0;
    unsigned r102_world=0,r102_actors=0;
    QAR102WalkProbe walk;
    walk.enabled=walk_r102;
    QAR102PunchProbe punch;
    punch.enabled=approach_r102;
    bool pad_complete=false;
    int r003_cut=-1,r002_cut=-2,r002_state=-1;
    bool extra_probe_complete=false;
#ifdef GH_QA_WAYPOINT_PAD
    QAWaypointPad waypoint;
    if(!waypoint.configure(max_ticks))return fail("bounded waypoint pad configuration");
    if(waypoint.enabled&&(!raw||retry.enabled||ordinary_window||walk_r102||approach_r102||save_r102||load_r102||jump_r105))
        return fail("exclusive waypoint raw pad generation");
#endif
#if defined(GH_QA_WAYPOINT_PAD) && GH_QA_WAYPOINT_PAD == 1
    QARoutePad route;
    if(!route.configure(max_ticks))return fail("bounded route input configuration");
    if(route.enabled&&(waypoint.enabled||!route.accepts_prefix(raw!=nullptr,tape.enabled)||retry.enabled||
       walk_r102||approach_r102||save_r102||load_r102||jump_r105||controlled_r003||window_cadence))
        return fail("exclusive route pad generation");
    // A recorded desktop prefix carries the original focus and connection
    // edges. Only the following pad samples may come from the QA controller.
    if(route.enabled&&ordinary_window){
        if(!port_tape||!audio_checkpoint.tick||audio_checkpoint.tick>=route.from||
           window_ports.size()<max_ticks)return fail("window route prefix");
        for(uint64_t i=route.from;i<max_ticks;++i)
            if(window_ports[static_cast<size_t>(i)]!=3)return fail("inactive window route port");
    }
    if(route.enabled&&GetFileType(reinterpret_cast<HANDLE>(_get_osfhandle(_fileno(stdin))))!=FILE_TYPE_PIPE)
        return fail("route input requires stdin pipe");
    struct RouteCleanup {
        QARoutePad &route;gh_startup_snapshot &snapshot;
        ~RouteCleanup(){route.report_stop(snapshot,stderr);}
    } route_cleanup{route,snapshot};
    int route_result=-1;
#endif
    bool finite_wait_done=false;
    // QA wall-clock attribution only. The residual includes input, observers,
    // trace IO, pacing/waits, scheduling and clock reads per tick;
    // it is not an isolated observer CPU-time measurement.
    std::chrono::steady_clock::duration host_tick_time{},snapshot_time{},observations{},movie_wait{};
    uint64_t movie_sleeps=0;
    uint64_t timed_ticks=0;
    const auto replay_started=std::chrono::steady_clock::now();
    while((snapshot.ticks<max_ticks
#if defined(GH_QA_WAYPOINT_PAD) && GH_QA_WAYPOINT_PAD == 1
           ||(route.enabled&&snapshot.ticks==max_ticks)
#endif
          )&&snapshot.phase==GH_HOST_RUNNING&&!combat.complete()&&!pad_complete&&!walk.complete&&!card_complete&&(!retry.first_reloaded_scene||(!retry_post_pad.empty()&&!retry_post_complete))){
#if defined(GH_QA_WAYPOINT_PAD) && GH_QA_WAYPOINT_PAD == 1
        gh_native_gamepad_sample route_pad={};
        const auto route_step=!route.enabled?QARoutePad::Prefix:
            tape.enabled?route.next_new_game(snapshot,tape.sampled_gameplay(),stdin,stderr,route_pad):
            route.next(snapshot,stdin,stderr,route_pad);
        if(route_step==QARoutePad::Complete){extra_probe_complete=true;break;}
        if(route_step==QARoutePad::Stop){route_result=route.stop_code;break;}
#endif
        if(audio_checkpoint.tick&&!finite_wait_done&&snapshot.ticks==audio_checkpoint.tick){
            gh_qa_finite_audio_wait observation={};
            if(gh_startup_host_qa_wait_title_finite_audio(host,audio_checkpoint,&observation)!=GH_VOICE_OK)
                return fail("bounded real finite title audio wait");
            finite_wait_done=true;
        }
        if(!ordinary_window)title.sample(snapshot,input,!raw&&!load_r102,false);
        gh_native_gamepad_sample pad=
#if defined(GH_QA_WAYPOINT_PAD) && GH_QA_WAYPOINT_PAD == 1
            // Never log a CSV sample that will not be sent to the input device.
            route_step==QARoutePad::Sample?route_pad:
#endif
            raw?raw->at(static_cast<size_t>(snapshot.ticks)):
            tape.enabled?tape.sample(snapshot):combat.sample(snapshot);

        if(jump_r105&&snapshot.current_room==0x105&&snapshot.game_state==4&&
           snapshot.scene_frame_ready&&snapshot.ticks>3326&&(snapshot.ticks&1)){
            pad.connected=1;
            pad.buttons=0x2000;
        }
        if(save_r102&&!card.save_verified&&snapshot.current_room==2&&snapshot.game_state==4&&
           (snapshot.save_map_active||(card.save_selected&&snapshot.mc_ui_live)))
            pad=card.save_pad(snapshot,completed_frames);
        else if(jump_r105&&snapshot.current_room==2&&snapshot.game_state==4&&snapshot.save_map_active)
            pad=r002_save_map.sample(snapshot,completed_frames);
        if(load_r102&&snapshot.save_map_active)pad=r002_save_map.sample(snapshot,completed_frames);
        else if(load_r102&&(snapshot.title_live||snapshot.mc_load_mode))pad=card.load_pad(snapshot);
        if(walk.applies(snapshot))pad=walk.sample(snapshot,r102_frames);
        if(punch.applies(snapshot))
            pad=steer_r102?punch.sample_live(host,snapshot,r102_frames):punch.sample(r102_frames);
#ifdef GH_QA_WAYPOINT_PAD
        if(waypoint.applies(snapshot)){
            if(!waypoint.sample(snapshot,pad))return fail("read-only waypoint pad sample");
            if(waypoint.index==waypoint.points.size()){
                extra_probe_complete=true;
                std::fprintf(stderr,"QA_WAYPOINT_COMPLETE {\"tick\":%llu,\"points\":%u}\n",
                    (unsigned long long)snapshot.ticks,waypoint.index);
                break;
            }
        }
#endif
#if defined(GH_QA_WAYPOINT_PAD) && GH_QA_WAYPOINT_PAD == 1
        if(route.enabled&&tape.enabled)qa_trace_raw_pad(snapshot.ticks,pad);
#endif
        if(raw)qa_trace_raw_pad(snapshot.ticks,pad);
        bool retry_post_sampling=false;
        if(retry.first_reloaded_scene&&!retry_post_pad.empty()){
            if(!retry_post_origin)retry_post_origin=snapshot.ticks;
            const uint64_t index=snapshot.ticks-retry_post_origin;
            if(index>=retry_post_pad.size())return fail("post-retry tape coverage");
            pad=retry_post_pad[static_cast<size_t>(index)];retry_post_sampling=true;
        }
        bool retry_confirm=false;
        if(retry.enabled){
            retry.presented(snapshot,gh_startup_host_qa_game_over_state(host),false); // observed CPU scene, not presented
            retry_confirm=retry.wants_confirm(snapshot,gh_startup_host_qa_game_over_state(host));
            if(retry_confirm)gh_native_input_key(&input,'Z',1); // existing Cross mapping, as Windows QA retry
        }
        if(port_tape){
            const unsigned port=window_ports[static_cast<size_t>(snapshot.ticks)];
            const unsigned changed=previous_port^port;
            if(changed&2)gh_native_input_connected(&input,(port>>1)&1);
            if(changed&1)gh_native_input_focus(&input,port&1);
            port_changes+=changed!=0;
            previous_port=port;
            ++port_ticks;
        }
        gh_native_input_snapshot controls={};
        if(!gh_native_input_tick_device(&input,snapshot.work,&pad,&controls)||
           gh_startup_host_set_input(host,&controls)!=GH_HOST_OK)return fail("native input");
        if(retry_post_sampling){++retry_post_applied;qa_trace_raw_pad(snapshot.ticks,pad);}
        if(retry_confirm){
            retry.record_confirm(snapshot.ticks,controls);
            std::fprintf(stderr,"QA_CPU_RETRY_INPUT {\"event\":\"press\",\"tick\":%llu,\"raw_held\":%u,\"raw_pressed\":%u,\"raw_released\":%u,\"mapped_pressed\":%llu,\"mapped_released\":%llu}\n",
                (unsigned long long)snapshot.ticks,controls.raw_held,controls.raw_pressed,controls.raw_released,
                (unsigned long long)controls.pressed,(unsigned long long)controls.released);
            if(!retry.confirm_edge)return fail("retry Cross edge");
        }else if(retry.press_tick&&snapshot.ticks==retry.press_tick+1){
            retry_released=(controls.raw_released&0x40u)&&(controls.released&0x10000000u);
            std::fprintf(stderr,"QA_CPU_RETRY_INPUT {\"event\":\"release\",\"tick\":%llu,\"raw_held\":%u,\"raw_pressed\":%u,\"raw_released\":%u,\"mapped_pressed\":%llu,\"mapped_released\":%llu}\n",
                (unsigned long long)snapshot.ticks,controls.raw_held,controls.raw_pressed,controls.raw_released,
                (unsigned long long)controls.pressed,(unsigned long long)controls.released);
            if(!retry_released)return fail("retry Cross release");
        }
        if(approach_r102&&snapshot.current_room==0x102){
            if(r102_frames==8&&pad.left_y&&controls.analog_valid)
                std::fprintf(stderr,"CPU_R102_APPROACH_ANALOG frame=%llu tick=%llu y=%d axis=%d\n",
                    (unsigned long long)r102_frames,(unsigned long long)snapshot.ticks,
                    (int)pad.left_y,(int)controls.analog.axes[1]);
            if(pad.buttons==0x4000&&(controls.raw_pressed&0x80u))
                std::fprintf(stderr,"CPU_R102_APPROACH_SQUARE frame=%llu tick=%llu pressed=%016llX\n",
                    (unsigned long long)r102_frames,(unsigned long long)snapshot.ticks,
                    (unsigned long long)controls.pressed);
        }
        const unsigned previous_world=sink.world,previous_actors=sink.actor;
        const uint32_t previous_player=snapshot.player_handle,previous_hp=snapshot.player_hp;
        sink.display_read_mask=0;
        const auto host_tick_started=std::chrono::steady_clock::now();
        gh_startup_host_tick(host);
        const auto host_tick_finished=std::chrono::steady_clock::now();
        const auto snapshot_status=gh_startup_host_snapshot(host,&snapshot);
        const auto snapshot_finished=std::chrono::steady_clock::now();
        host_tick_time+=host_tick_finished-host_tick_started;
        snapshot_time+=snapshot_finished-host_tick_finished;
        ++timed_ticks;
        if(snapshot_status!=GH_HOST_OK)return fail("scheduler snapshot");
        if(enemies.contains(snapshot.ticks))gh_native_enemy_observation_trace(host,snapshot);
        if(enemies.single_tick(snapshot.ticks))gh_native_enemy_context_trace(host,snapshot);
        const bool observe_room = room_observation.contains(snapshot.ticks);
        if (observe_room && !qa_trace_r102_room(host, snapshot))
            return fail("R102 room observation");
        peripheral.trace_input(snapshot.ticks,controls);
        bool observe_over=false;
        if(over_trace&&snapshot.player_pose_ready){
            const auto game_over=gh_startup_host_qa_game_over_state(host);
            uint32_t state_word=0;std::memcpy(&state_word,snapshot.player_state,4);
            if(!snapshot.player_hp||game_over.retry_ready||over_seen){
                observe_over=!over_seen||game_over.retry_ready!=over_previous_ready||
                    game_over.continue_count!=over_previous_count||state_word!=over_previous_state||snapshot.ticks%128==0;
                over_seen=true;over_previous_ready=game_over.retry_ready;
                over_previous_count=game_over.continue_count;over_previous_state=state_word;
            }
        }
        if(retry_post_sampling&&retry_post_applied==retry_post_pad.size())retry_post_complete=true;
        if(retry.enabled){
            const auto game_over=gh_startup_host_qa_game_over_state(host);
            retry.observe(snapshot,game_over);
            retry.presented(snapshot,game_over,false);
        }
        if(raw||observe_over||retry.enabled||observe_room){
            qa_trace_native_state(host,snapshot,controls);
            if(sink.display_read_mask)
                QA_TRACE_LINE("QA_DISPLAY_BASE0 {\"tick\":%llu,\"mask\":%u}\n",
                    (unsigned long long)snapshot.ticks,sink.display_read_mask);
        }
        punch.observe(host,snapshot,controls);
        if(buffered_trace&&!(timed_ticks&7u)&&std::fflush(stderr))return fail("writing CPU trace");
        observations+=std::chrono::steady_clock::now()-snapshot_finished;
        if(approach_r102&&snapshot.current_room==0x102&&previous_player&&
           snapshot.player_handle==previous_player&&snapshot.player_hp<previous_hp)
            std::fprintf(stderr,"CPU_R102_PLAYER_DAMAGE tick=%llu player=%u hp_before=%u hp_after=%u state=%02X/%02X\n",
                (unsigned long long)snapshot.ticks,previous_player,previous_hp,snapshot.player_hp,
                snapshot.player_state[0],snapshot.player_state[1]);
        if(jump_r105&&snapshot.current_room==2&&snapshot.game_state==4&&
           (snapshot.event_cut!=r002_cut||snapshot.event_state!=r002_state)){
            r002_cut=snapshot.event_cut;
            r002_state=snapshot.event_state;
            std::fprintf(stderr,"CPU_R002_EVENT tick=%llu number=%d state=%d cut=%d scene=%llu\n",
                (unsigned long long)snapshot.ticks,snapshot.event_number,r002_state,r002_cut,
                (unsigned long long)snapshot.scene_frame_serial);
        }
        if(controlled_r003&&!r003_handoff&&snapshot.current_room==0x20&&snapshot.game_state==5&&
           snapshot.next_room==0x100){
            if(gh_startup_host_qa_r003_title_handoff(host)!=GH_HOST_OK)return fail("R003 title handoff");
            r003_handoff=snapshot.ticks;
        }
        if(save_r102&&card.save_verified&&(snapshot.mc_done||!snapshot.mc_ui_live)){
            std::fprintf(stderr,"CPU_R102_SAVE_VERIFIED tick=%llu phase=%u mask=%X\n",
                (unsigned long long)snapshot.ticks,snapshot.mc_phase,snapshot.mc_present_mask);
            card_complete=true;
        }
        combat.observe(snapshot,controls);
        if(snapshot.phase==GH_HOST_RUNNING&&snapshot.scene_frame_ready&&snapshot.scene_frame_serial!=completed_frames){
            completed_frames=snapshot.scene_frame_serial;
            combat.presented(completed_frames);
            if(tape.victory_scene)++post_victory_frames;
            tape.presented(snapshot,completed_frames);
            pad_complete=tape.victory_scene&&post_victory_frames>=after_victory;
            if(snapshot.current_room==0x102&&snapshot.game_state==4){
                if(!r102_frames)r102_first_tick=snapshot.ticks;
                ++r102_frames;
                r102_world+=sink.world-previous_world;
                r102_actors+=sink.actor-previous_actors;
                if(load_frames&&card.title_list_seen&&r102_frames>=load_frames&&
                   r102_world&&r102_actors&&snapshot.player_pose_ready&&snapshot.player_hp){
                    card_complete=true;
                    std::fprintf(stderr,"CPU_R102_TITLE_LOAD_COMPLETE tick=%llu frames=%llu hp=%u world=%u actors=%u\n",
                        (unsigned long long)snapshot.ticks,(unsigned long long)r102_frames,
                        (unsigned)snapshot.player_hp,r102_world,r102_actors);
                }
                if(load_r102&&approach_r102&&r102_frames==1){
                    if(!card.title_list_seen)return fail("R102 title load slot");
                    std::fprintf(stderr,"CPU_R102_APPROACH_LOADED tick=%llu hp=%u\n",
                        (unsigned long long)snapshot.ticks,(unsigned)snapshot.player_hp);
                }
                walk.observe_frame(snapshot,completed_frames,r102_frames);
                if(approach_r102&&(r102_frames==1||r102_frames%32==0))
                    approach_trace(snapshot,r102_frames);
            }
            if((r003_handoff||tape.enabled)&&snapshot.current_room==3&&snapshot.game_state==4){
                ++r003_frames;
                if(snapshot.event_number==2&&snapshot.event_cut>=0&&snapshot.event_cut!=r003_cut){
                    r003_cut=snapshot.event_cut;
                    std::fprintf(stderr,"CPU_R003_CUT cut=%d scene=%llu\n",r003_cut,
                        (unsigned long long)completed_frames);
                }
            }
        }
        if(window_cadence&&snapshot.ticks>=pace_from&&snapshot.ticks<=pace_through){
            if(!paced_ticks){pace_started=std::chrono::steady_clock::now();next_tick=pace_started;}
            if(!paced_ticks)first_paced_tick=snapshot.ticks;
            last_paced_tick=snapshot.ticks;
            ++paced_ticks;
            next_tick+=period;
            const auto now=std::chrono::steady_clock::now();
            if(now>next_tick+4*period)next_tick=now;
            std::this_thread::sleep_until(next_tick);
            range_seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-pace_started).count();
        }else if(sink.movie&&!snapshot.movie_video.complete){
            // A presented first frame proves gh_video_poll loaded the schedule.
            // Scheduled reads still block on FFmpeg, including the real EOF.
            // Only the CPU sink completes the submitted PCM synchronously.
            if(fast_movie){
                if(!snapshot.movie_video.audio_done||snapshot.movie_video.video_eof||
                   snapshot.movie_video.frames_presented!=sink.movie_frame)
                    return fail("scheduled movie sink state");
                if(sink.clip_width==512)continue; // Staff roll has its own frame clock.
                ++movie_sleeps_omitted;
                continue;
            }
            const auto wait_started=std::chrono::steady_clock::now();
            Sleep(15);
            movie_wait+=std::chrono::steady_clock::now()-wait_started;
            ++movie_sleeps;
        }
    }
#if defined(GH_QA_WAYPOINT_PAD) && GH_QA_WAYPOINT_PAD == 1
    route.report_stop(snapshot,stderr);
#endif
    const auto replay_finished=std::chrono::steady_clock::now();
    if(port_tape)std::fprintf(stderr,"QA_WINDOW_PORT_TAPE {\"ticks\":%llu,\"changes\":%llu}\n",
                              (unsigned long long)port_ticks,(unsigned long long)port_changes);
    const double seconds=std::chrono::duration<double>(std::chrono::steady_clock::now()-started).count();
    const auto replay_time=replay_finished-replay_started;
    std::fprintf(stderr,"QA_CPU_REPLAY_TIMING {\"schema\":1,\"scope\":\"replay loop wall time; excludes setup and teardown\","
        "\"timed_ticks\":%llu,\"clock_reads\":%llu,\"host_tick_seconds\":%.9f,\"snapshot_seconds\":%.9f,"
        "\"input_observer_trace_wait_seconds\":%.9f,\"replay_seconds\":%.9f,"
        "\"measurement\":\"includes clock overhead and scheduling; residual includes pacing and IO\"}\n",
        (unsigned long long)timed_ticks,(unsigned long long)(4*timed_ticks+2*movie_sleeps+2),
        std::chrono::duration<double>(host_tick_time).count(),
        std::chrono::duration<double>(snapshot_time).count(),
        std::chrono::duration<double>(replay_time-host_tick_time-snapshot_time).count(),
        std::chrono::duration<double>(replay_time).count());
    std::fprintf(stderr,"QA_CPU_OBSERVATION_TIMING {\"schema\":1,\"buffered_trace\":%s,"
        "\"post_snapshot_seconds\":%.9f,\"movie_sleep_seconds\":%.9f,\"movie_sleeps\":%llu,"
        "\"scope\":\"subsets of input_observer_trace_wait_seconds\"}\n",
        buffered_trace?"true":"false",std::chrono::duration<double>(observations).count(),
        std::chrono::duration<double>(movie_wait).count(),(unsigned long long)movie_sleeps);
    if(fast_movie)std::fprintf(stderr,"QA_CPU_FAST_MOVIE_POLLS %llu\n",(unsigned long long)movie_sleeps_omitted);
    if(window_cadence)std::fprintf(stderr,
        "QA_CPU_WINDOW_CADENCE {\"numerator\":%u,\"denominator\":%u,\"ticks\":%llu,\"seconds\":%.6f}\n",
        (unsigned)GH_STARTUP_RATE_NUMERATOR,(unsigned)GH_STARTUP_RATE_DENOMINATOR,
        (unsigned long long)snapshot.ticks,seconds);
    if(pace_from_setting)std::fprintf(stderr,
        "QA_CPU_WINDOW_CADENCE_TAIL {\"from_tick\":%llu,\"paced_ticks\":%llu,\"seconds\":%.6f}\n",
        pace_from,(unsigned long long)paced_ticks,
        pace_through_setting?range_seconds:std::chrono::duration<double>(std::chrono::steady_clock::now()-pace_started).count());
    if(pace_through_setting)std::fprintf(stderr,
        "QA_CPU_WINDOW_CADENCE_RANGE {\"from_tick\":%llu,\"through_tick\":%llu,\"first_paced_tick\":%llu,\"last_paced_tick\":%llu,\"paced_ticks\":%llu,\"seconds\":%.6f}\n",
        pace_from,pace_through,(unsigned long long)first_paced_tick,
        (unsigned long long)last_paced_tick,(unsigned long long)paced_ticks,range_seconds);
    combat.report();
    tape.report("CPU_R100_PAD_TAPE");
    walk.report("CPU_R102_WALK",r102_frames);
    punch.report("CPU_R102_PUNCH");
    if(approach_r102&&snapshot.current_room==0x102)approach_trace(snapshot,r102_frames);
    const gh_se_attached_failure &voice=snapshot.attached_voice_failure;
    if(voice.frontier&&voice.frontier==snapshot.unavailable_entry)
        std::fprintf(stderr,"CPU_REPLAY_VOICE {\"bank\":%d,\"program\":%d,\"kind\":%u,\"dependency\":%u,"
            "\"flags\":%u,\"part\":%d,\"update\":%u,\"mode\":%u,"
            "\"actor_state_known\":%u,\"actor_state\":%u,\"actor_phase\":%u,\"actor_variant\":%u}\n",
            voice.bank,voice.program,
            (unsigned)voice.actor_kind,voice.actor_dependency,voice.flags,voice.part_index,
            (unsigned)voice.during_update,(unsigned)voice.position_mode,(unsigned)voice.actor_state_known,
            (unsigned)voice.actor_state,(unsigned)voice.actor_phase,(unsigned)voice.actor_variant);
    if(snapshot.effect_frontier&&snapshot.effect_frontier==snapshot.unavailable_entry)
        std::fprintf(stderr,"CPU_REPLAY_EFFECT {\"pc\":\"%08X\",\"emitter_slot\":%u,\"emitter_serial\":%u,"
            "\"mode\":%u,\"class\":%u,\"bank\":%u,\"index\":%u,\"flags\":\"%08X\","
            "\"est_flags\":\"%08X\",\"part_override\":%u,\"est_part\":%u,"
            "\"actor_kind\":%u,\"actor_dependency\":%u,\"actor_stamp\":%u,\"esp_slot\":%u,\"esp_step\":%u}\n",
            snapshot.effect_frontier,snapshot.effect_emitter_slot,snapshot.effect_emitter_serial,
            snapshot.effect_emitter_mode,snapshot.effect_emitter_class,snapshot.effect_emitter_bank,
            snapshot.effect_emitter_index,snapshot.effect_emitter_flags,snapshot.effect_emitter_est_flags,
            snapshot.effect_emitter_part_override,snapshot.effect_emitter_est_part,snapshot.effect_emitter_actor_kind,
            snapshot.effect_emitter_actor_dependency,snapshot.effect_emitter_actor_stamp,
            snapshot.effect_esp_slot,snapshot.effect_esp_step);
    if(snapshot.unavailable_entry&&snapshot.current_enemy_placement_ready)
        std::fprintf(stderr,"CPU_REPLAY_ENEMY {\"handle\":%u,\"stamp\":%u,\"dependency\":\"%04X\","
            "\"appearance\":%u,\"state\":\"%04X\",\"phase\":%u,\"variant\":%u,"
            "\"distance_xz_squared_bits\":\"%08X\",\"home_mode\":%u,\"flags_16d0\":\"%08X\",\"flags_16d4\":\"%08X\"}\n",
            snapshot.last_move_handle,snapshot.current_enemy_stamp,snapshot.current_enemy_dependency,
            snapshot.current_enemy_appearance,snapshot.current_actor_state,snapshot.current_enemy_phase,
            snapshot.current_enemy_variant,snapshot.current_enemy_distance_bits,snapshot.current_enemy_home_reason,
            snapshot.current_enemy_flags_16d0,snapshot.current_enemy_flags_16d4);
    if(approach_r102&&snapshot.current_room==0x102&&snapshot.current_enemy_placement_ready){
        for(unsigned i=0;i<snapshot.current_b_samples;i++){
            if(snapshot.current_b_group[i]!=2||snapshot.current_b_source_kind[i]!=0x100)continue;
            const uint32_t *take=snapshot.current_b_words[i];
            std::fprintf(stderr,"CPU_R102_TAKE actor=%u stamp=%u hp=%u max_hp=%u effect=%u power=%u flags=%08X\n",
                snapshot.last_move_handle,snapshot.current_enemy_stamp,snapshot.current_actor_hp54a,
                snapshot.current_actor_hp548,take[0x44/4]>>16,take[0x4c/4],take[0x60/4]);
        }
    }
    const bool retry_complete=retry.enabled&&retry.confirm_edge&&retry_released&&retry.first_reloaded_scene&&
        snapshot.phase==GH_HOST_RUNNING&&(retry_post_pad.empty()||retry_post_complete);
    if(retry_post_path)std::fprintf(stderr,"QA_CPU_RETRY_SUFFIX {\"origin_tick\":%llu,\"planned\":%zu,\"applied\":%zu,\"complete\":%s}\n",
        (unsigned long long)retry_post_origin,retry_post_pad.size(),retry_post_applied,retry_post_complete?"true":"false");
    if(retry.enabled)std::fprintf(stderr,"QA_CPU_RETRY {\"menu_scene_observed\":%llu,\"menu_epoch\":%llu,\"press_tick\":%llu,\"continue_tick\":%llu,\"handoff_tick\":%llu,\"continues_before\":%u,\"continues_after\":%u,\"first_reloaded_scene\":%llu,\"reload_epoch\":%llu,\"hp\":%u,\"released\":%s,\"complete\":%s,\"presented\":false}\n",
        (unsigned long long)retry.menu_scene,(unsigned long long)retry.menu_epoch,(unsigned long long)retry.press_tick,
        (unsigned long long)retry.continue_tick,(unsigned long long)retry.handoff_tick,retry.continues_before,retry.continues_after,
        (unsigned long long)retry.first_reloaded_scene,(unsigned long long)snapshot.ui_resource_epoch,snapshot.player_hp,
        retry_released?"true":"false",retry_complete?"true":"false");
    std::printf("{\"scope\":\"native scheduler and packets, no graphics presentation\","
        "\"ticks\":%llu,\"elapsed_seconds\":%.3f,\"room\":\"%04X\",\"next_room\":\"%04X\","
        "\"game_state\":%u,\"scene_stage\":%u,\"phase\":%u,\"frontier\":\"%08X\","
        "\"last_move\":\"%08X\",\"actor_stamp\":%u,\"actor_dependency\":%u,"
        "\"packet_frame_serial\":%llu,\"world_commands\":%u,\"actor_commands\":%u,\"effect_commands\":%u,"
        "\"r003_controlled_handoff_tick\":%llu,\"r003_packet_frames\":%llu,\"r003_last_ev02_cut\":%d,"
        "\"r102_first_frame_tick\":%llu,\"r102_packet_frames\":%llu,"
        "\"r102_world_commands\":%u,\"r102_actor_commands\":%u,"
        "\"movie_frames_decoded\":%u,\"post_victory_packet_frames\":%llu,"
        "\"probe_complete\":%s}\n",
        (unsigned long long)snapshot.ticks,seconds,(unsigned)snapshot.current_room,(unsigned)snapshot.next_room,
        (unsigned)snapshot.game_state,snapshot.scene_stage,(unsigned)snapshot.phase,snapshot.unavailable_entry,
        snapshot.last_move_entry,snapshot.current_enemy_stamp,snapshot.current_enemy_dependency,
        (unsigned long long)completed_frames,sink.world,sink.actor,sink.effects,
        (unsigned long long)r003_handoff,(unsigned long long)r003_frames,r003_cut,
        (unsigned long long)r102_first_tick,(unsigned long long)r102_frames,r102_world,r102_actors,sink.movie,
        (unsigned long long)post_victory_frames,combat.complete()||pad_complete||walk.complete||card_complete||retry_complete||extra_probe_complete?"true":"false");
    if(!peripheral.finish())return fail("unconsumed extra peripheral input samples");
#if defined(GH_QA_WAYPOINT_PAD) && GH_QA_WAYPOINT_PAD == 1
    if(route_result>=0)return route_result;
#endif
    if(combat.complete()||pad_complete||walk.complete||card_complete||retry_complete||extra_probe_complete)return 0;
    return snapshot.phase==GH_HOST_FRONTIER?4:snapshot.phase==GH_HOST_RUNNING?3:1;
}

int main(int argc,char **argv)
{
    setup_trace();
    QAEnemyObservation room_observation;
    if(!room_observation.strip(argc,argv,"--observe-r102-room"))return fail("bounded R102 room observation option");
    QAEnemyObservation enemies;
    if(!enemies.strip(argc,argv))return fail("bounded enemy observation option");
    QADisplayRefresh refresh;
    if(!refresh.strip(argc,argv))return fail("explicit DWM refresh option/tape validation");
    const bool raw_new_game=(argc==7||argc==10)&&!std::strcmp(argv[5],"--raw-new-game-tape");
    const bool ordinary_window=raw_new_game||((argc==7||argc==10)&&!std::strcmp(argv[5],"--raw-window-tape"));
    const bool raw_r200=(argc==7||argc==8||argc==10)&&!std::strcmp(argv[5],"--raw-r200-tape");
    const bool raw_input=raw_r200||ordinary_window;
    const bool wait_title_audio=raw_input&&argc>=8&&!std::strcmp(argv[7],"--qa-wait-title-finite-audio");
    if((argc==8||argc==10)&&!wait_title_audio)return fail("finite audio wait requires raw tape");
    gh_qa_title_audio_checkpoint audio_checkpoint={};
    if(wait_title_audio&&raw_r200)audio_checkpoint={583,0x200};  // Historical two-key R200 replay.
    std::vector<gh_native_gamepad_sample> raw;
    if(raw_input&&!qa_load_tick_pad_tape(argv[6],raw))return fail("raw tape validation");
    const bool walk_r102=argc==6&&!std::strcmp(argv[5],"--r102-walk");
    const bool steer_new_game=argc==6&&!std::strcmp(argv[5],"--r102-steer");
    const bool approach_new_game=steer_new_game||(argc==6&&!std::strcmp(argv[5],"--r102-approach"));
    const bool save_r102=argc==6&&!std::strcmp(argv[5],"--r102-save");
    const bool load_r102=(argc==6||argc==7)&&!std::strcmp(argv[5],"--r102-title-load");
    const bool steer_after_load=load_r102&&argc==7&&!std::strcmp(argv[6],"--r102-steer");
    const bool approach_after_load=steer_after_load||(load_r102&&argc==7&&!std::strcmp(argv[6],"--r102-approach"));
    const bool approach_r102=approach_new_game||approach_after_load;
    const bool jump_r105=save_r102||walk_r102||approach_new_game||(argc==6&&!std::strcmp(argv[5],"--r105-jump"));
    const bool controlled_r003=jump_r105||(argc==6&&!std::strcmp(argv[5],"--r003-controlled"));
    const bool post_victory=argc==9&&!std::strcmp(argv[7],"--after-victory-frames");
    const bool pad_tape=(argc==7||post_victory)&&!std::strcmp(argv[5],"--pad-tape");
    if(argc!=5&&!controlled_r003&&!pad_tape&&!load_r102&&!raw_input){
        std::fprintf(stderr,"Usage: probe-startup-cpu <ISO> <FFmpeg> <profile path> <max ticks> "
            "[--observe-enemies FIRST LAST] [--observe-r102-room FIRST LAST] [--qa-refresh-native | --qa-refresh-recorded FILE] [--raw-new-game-tape TAPE | --raw-window-tape TAPE [--qa-wait-title-finite-audio TICK ROOM] | --raw-r200-tape TAPE [--qa-wait-title-finite-audio [TICK ROOM]] | --r003-controlled | --r105-jump | --r102-walk | --r102-approach | --r102-save | --r102-title-load [frames | --r102-approach] | --pad-tape CSV [--after-victory-frames N]]\n");
        return 2;
    }
    QAR100PadTape tape;
    if(pad_tape&&!tape.load(argv[6]))return fail("pad tape validation");
    char *end=nullptr;
    errno=0;
    const uint64_t max_ticks=std::strtoull(argv[4],&end,10);
    if(argv[4][0]<'1'||argv[4][0]>'9'||errno||*end)return fail("tick-limit parsing");
    if(enemies.enabled&&enemies.last>max_ticks)return fail("enemy observation exceeds tick limit");
    if(room_observation.enabled&&room_observation.last>max_ticks)return fail("R102 room observation exceeds tick limit");
    if(raw_input&&raw.size()<max_ticks)return fail("raw tape covers tick limit");
    if(wait_title_audio&&argc==10){
        if(argv[8][0]=='0'||!gh_qa_checkpoint_number(argv[8],10,max_ticks-1,&audio_checkpoint.tick))
            return fail("title audio checkpoint tick");
        if(!gh_qa_checkpoint_room(argv[9],&audio_checkpoint.next_room))
            return fail("title audio checkpoint destination room");
    }
    uint64_t load_frames=load_r102&&!approach_after_load?120:0;
    if(load_frames&&argc==7){
        errno=0;
        load_frames=std::strtoull(argv[6],&end,10);
        if(argv[6][0]<'1'||argv[6][0]>'9'||errno||*end||load_frames>=max_ticks)
            return fail("R102 frame-count parsing");
    }
    uint64_t after_victory=0;
    if(post_victory){
        errno=0;
        after_victory=std::strtoull(argv[8],&end,10);
        if(argv[8][0]<'1'||argv[8][0]>'9'||errno||*end||after_victory>=max_ticks)
            return fail("after-victory frame count parsing");
    }
    const DWORD profile_attributes=GetFileAttributesA(argv[3]);
    if(save_r102||load_r102||raw_input){
        if(profile_attributes==INVALID_FILE_ATTRIBUTES||!(profile_attributes&FILE_ATTRIBUTE_DIRECTORY)||
           (profile_attributes&FILE_ATTRIBUTE_REPARSE_POINT))return fail("local card profile");
        if((save_r102||raw_new_game)&&!empty_card(argv[3]))return fail("empty card profile");
    }else{
        if(profile_attributes!=INVALID_FILE_ATTRIBUTES)return fail("absent profile check");
        const DWORD profile_error=GetLastError();
        if(profile_error!=ERROR_FILE_NOT_FOUND&&profile_error!=ERROR_PATH_NOT_FOUND)return fail("profile path lookup");
    }

    std::vector<uint8_t> elf;
    gh_native_input_map map={};
    if(!load_input_map(argv[1],elf,map))return fail("disc input map");
    gh_native_input input={};
    gh_native_input_config config;
    gh_native_input_defaults(&config);
    if(!gh_native_input_init(&input,&config,map))return fail("input setup");
    gh_native_input_focus(&input,1);
    gh_startup_host *host=nullptr;
    if(gh_startup_host_create_with_profile(argv[1],argv[3],1,0,64*1024*1024,&host)!=GH_HOST_OK)
        return fail("native startup creation");
#ifdef GH_NATIVE_STARTUP_QA
    gh_startup_host_qa_enable_cpu_scene_timing(host);
#endif
    if(jump_r105&&gh_startup_host_qa_enable_r105_exit_fixture(host)!=GH_HOST_OK){
        gh_startup_host_destroy(host);
        return fail("controlled R105 exit setup");
    }
    fixture_sink sink={};
    int result=replay(host,sink,argv[2],input,max_ticks,controlled_r003,tape,after_victory,jump_r105,
                            walk_r102,approach_r102,save_r102,load_r102,load_frames,steer_new_game||steer_after_load,raw_input?&raw:nullptr,audio_checkpoint,
                            ordinary_window,refresh,enemies,room_observation);
    if(!refresh.finish())result=fail("unconsumed recorded DWM refresh samples");
    if(gh_startup_host_destroy(host)!=GH_HOST_OK){
        std::fprintf(stderr,"CPU replay host cleanup failed\n");
        if(result==0)return 1;
    }else std::fprintf(stderr,"CPU replay host cleanup complete\n");
    return result;
}

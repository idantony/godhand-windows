#define GH_NATIVE_STARTUP_QA 1
#include "../../src/platform/startup_qa_enemy_observation.h"
#include "../../src/platform/native_enemy_observation_trace.h"
#include "../../src/platform/startup_qa_enemy_context.h"
#include "../../src/platform/startup_qa_resource_observation.h"
#include <cassert>
#include <string>
static bool empty=false;static unsigned resource_calls=0;
extern "C" gh_host_error gh_startup_host_observe_enemies(gh_startup_host *,
 gh_native_enemy_observer emit,void *context,uint64_t *epoch,size_t *count)
{
    *epoch=7;*count=empty?0:1;
    if(!empty){gh_native_enemy_observation row={};row.room_epoch=7;row.handle=526;
        row.kind=514;row.dependency=515;row.stamp=13;row.hp=68;row.position_bits[0]=123;
        emit(context,&row);}
    return GH_HOST_OK;
}
extern "C" gh_host_error gh_startup_host_observe_resources(gh_startup_host *,gh_native_resource_observation *out)
{
 ++resource_calls;*out={};out->known=!empty;out->heat_bits[0]=0x7fc01234;out->heat_mode=2;
 std::fesetround(FE_UPWARD);std::feraiseexcept(FE_INVALID);errno=ERANGE;
 return GH_HOST_OK;
}
extern "C" gh_host_error gh_startup_host_observe_enemy_context(gh_startup_host *,
 gh_native_enemy_context_observer emit,void *context,uint64_t *epoch,int *completed)
{
 *completed=!empty;*epoch=empty?0:7;
 if(!empty){gh_native_enemy_context r={};r.handle=526;r.room_epoch=7;r.home16c4=2;r.actor_known=1;
  emit(context,&r);}
 std::fesetround(FE_UPWARD);std::feraiseexcept(FE_INVALID);errno=ERANGE;
 return GH_HOST_OK;
}
int main(){
    static gh_game_init_state init{};gh_boot_work work{};unsigned char save[GH_CORE_SAVE_BYTES]={};
    unsigned char player_bytes[0x15f8]={};gh_title_player_view player{};player.bytes=player_bytes;player.size=sizeof(player_bytes);
    gh_native_resource_observation resources{};const uint32_t raw=0x7fa01234;
    std::memcpy(init.heat,&raw,4);std::memcpy(player_bytes+0x4f0,&raw,4);
    gh_startup_qa_read_resources(&resources,0,&init,{save,sizeof(save)},&work,&player,1);assert(!resources.known);
    gh_startup_qa_read_resources(&resources,1,nullptr,{save,sizeof(save)},&work,&player,1);assert(!resources.known);
    gh_startup_qa_read_resources(&resources,1,&init,{save,sizeof(save)-1},&work,&player,1);assert(!resources.known);
    gh_startup_qa_read_resources(&resources,1,&init,{save,sizeof(save)},&work,&player,1);
    assert(resources.known&&resources.player_known&&resources.heat_bits[0]==raw&&resources.player_event4f0==raw&&resources.money==0);
    player.size=0x15f7;gh_startup_qa_read_resources(&resources,1,&init,{save,sizeof(save)},&work,&player,1);
    assert(resources.known&&!resources.player_known&&resources.player_event4f0==0);

    unsigned char short_c4[0x17c4]={},short_cf[0x17cf]={},exact_d0[0x17d0]={};
    gh_native_enemy_context boundary={};boundary.actor_known=1;boundary.timer17cc=0xdeadbeef;
    assert(!gh_startup_qa_read_enemy_context(&boundary,short_c4,sizeof(short_c4))&&!boundary.actor_known&&boundary.timer17cc==0xdeadbeef);
    boundary.actor_known=1;
    assert(!gh_startup_qa_read_enemy_context(&boundary,short_cf,sizeof(short_cf))&&!boundary.actor_known&&boundary.timer17cc==0xdeadbeef);
    const uint32_t timer=0x89abcdef;std::memcpy(exact_d0+0x17cc,&timer,4);
    exact_d0[0x3ac]=0x34;exact_d0[0x3ad]=0x12;exact_d0[0x3ae]=0xa5;exact_d0[0x3af]=0x5a;
    assert(gh_startup_qa_read_enemy_context(&boundary,exact_d0,sizeof(exact_d0))&&boundary.actor_known&&boundary.timer17cc==timer&&boundary.seq3ac==0x1234);
    assert(!gh_startup_qa_read_enemy_context(&boundary,nullptr,sizeof(exact_d0))&&!boundary.actor_known);

    QAEnemyObservation disabled;assert(!disabled.contains(1));
    uint64_t number=0;assert(!QAEnemyObservation::number("-1",number));
    assert(!QAEnemyObservation::number("0",number));
    assert(!QAEnemyObservation::number("18446744073709551616",number));
    char a[]="cpu",b[]="--observe-enemies",c[]="9735",d[]="9765",e[]="tail";
    char *args[]={a,b,c,d,e,nullptr};int argc=5;QAEnemyObservation q;
    assert(q.strip(argc,args)&&argc==2&&args[1]==e&&args[2]==nullptr);
    assert(!q.contains(9734)&&q.contains(9735)&&q.contains(9765)&&!q.contains(9766));
    assert(!q.single_tick(9735));QAEnemyObservation one;one.enabled=true;one.first=one.last=9735;
    assert(one.single_tick(9735)&&!one.single_tick(9736));
    char *duplicate[]={a,b,c,d,b,c,d,nullptr};argc=7;QAEnemyObservation twice;
    assert(!twice.strip(argc,duplicate));
    char *reverse[]={a,b,d,c,nullptr};argc=4;QAEnemyObservation reversed;
    assert(!reversed.strip(argc,reverse));
    char *missing[]={a,b,c,nullptr};argc=3;QAEnemyObservation short_option;
    assert(!short_option.strip(argc,missing));
    gh_startup_snapshot snapshot={};snapshot.ticks=9735;snapshot.current_room=257;snapshot.player_yaw=1;
    std::FILE *file=std::tmpfile();assert(file);
    std::fesetround(FE_DOWNWARD);std::feclearexcept(FE_ALL_EXCEPT);errno=EDOM;
    gh_native_enemy_observation_trace(nullptr,snapshot,file);
    assert(std::fegetround()==FE_DOWNWARD&&!std::fetestexcept(FE_ALL_EXCEPT)&&errno==EDOM);empty=true;
    gh_native_enemy_observation_trace(nullptr,snapshot,file);std::rewind(file);
    char bytes[4096]={};const auto n=std::fread(bytes,1,sizeof(bytes)-1,file);std::fclose(file);
    const std::string text(bytes,n);assert(resource_calls==2);
    assert(text.find("\"resources\":{\"known\":true,\"heat\":{\"max_bits\":2143294004")!=std::string::npos);
    assert(text.find("\"resources\":{\"known\":false,\"heat\":null,\"save\":null,\"last_award_kind\":null,\"player_known\":false,\"player\":null}")!=std::string::npos);
    file=std::tmpfile();assert(file);empty=false;
    std::fesetround(FE_DOWNWARD);std::feclearexcept(FE_ALL_EXCEPT);errno=EDOM;
    gh_native_enemy_context_trace(nullptr,snapshot,file);
    assert(std::fegetround()==FE_DOWNWARD&&!std::fetestexcept(FE_ALL_EXCEPT)&&errno==EDOM);
    empty=true;gh_native_enemy_context_trace(nullptr,snapshot,file);std::rewind(file);
    char context_bytes[4096]={};const auto cn=std::fread(context_bytes,1,sizeof(context_bytes)-1,file);std::fclose(file);
    const std::string context_text(context_bytes,cn);
    assert(context_text.find("\"typed_known\":0,\"typed\":null")!=std::string::npos);
    assert(context_text.find("\"completed\":0,\"room_known\":0,\"room_epoch\":0")!=std::string::npos);
    std::fesetround(FE_TONEAREST);std::feclearexcept(FE_ALL_EXCEPT);
    assert(text.find("NATIVE_ENEMY_STATE {\"tick\":9735,\"room\":257,\"room_epoch\":7,\"handle\":526")!=std::string::npos);
    assert(text.find("\"player_yaw_bits\":1065353216")!=std::string::npos);
    assert(text.find("\"count\":0,\"status\":0")!=std::string::npos);
}

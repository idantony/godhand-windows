#define GH_NATIVE_STARTUP_QA 1
#include "game_services.h"
#include "game_enemy_ems.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
struct gh_game_services {gh_room_pools pools;gh_enemy_ems *enemies;uint64_t observation_room_epoch;gh_game_services_bindings b;gh_room_state room_state;
 gh_room_pack room_pack;gh_room_module module;gh_game_title_player title_player;};
static gh_game_title_player actor;
static uint32_t expected_handle=17;
static unsigned lookups,emits;
static int fail_lookup;
gh_scene_placement_status gh_enemy_ems_live_at(gh_enemy_ems *owner,uint32_t handle,gh_enemy_ems_live *out)
{
 C(owner==(gh_enemy_ems*)1);++lookups;*out=(gh_enemy_ems_live){0};
 if(fail_lookup||handle!=expected_handle)return GH_PLACE_BUSY;
 out->actor=&actor;return GH_PLACE_OK;
}
int gh_enemy_entry_model_is_registered(const gh_actor_model *model){(void)model;return 0;}
#include "../../src/platform/game_services_observation.inc"
static FILE *gate_trace_output;
#define GH_R102_GATE_TRACE_OUTPUT gate_trace_output
#include "../../src/platform/game_services_r102_gate_trace.inc"
static void check_gate_trace(void)
{
 gh_boot_work work={0},before;uint32_t clock=42;memcpy((uint8_t*)&work+0x210,&clock,4);before=work;
 gh_game_services s={.b={.work=&work},.observation_room_epoch=7};
 const char *old=getenv("GODHAND_QA_R102_GATE_TRACE");char *saved=NULL;
 if(old){saved=malloc(strlen(old)+1);C(saved);strcpy(saved,old);}
 gate_trace_output=tmpfile();C(gate_trace_output);
 const char *disabled[]={"","0","01","true"};
 for(unsigned i=0;i<4;++i){C(!_putenv_s("GODHAND_QA_R102_GATE_TRACE",disabled[i]));
  QA_R102_GATE(&s,"disabled",0,0,NULL);C(ftell(gate_trace_output)==0);}
 C(!_putenv_s("GODHAND_QA_R102_GATE_TRACE","1"));
 fenv_t env;C(!fegetenv(&env)&&!fesetround(FE_DOWNWARD)&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_DIVBYZERO));
 errno=EDOM;
 QA_R102_GATE(&s,"panels_move",0,0,",\"step\":%u,\"left_x_bits\":%u,\"right_x_bits\":%u",3u,0x80000000u,0x3f800000u);
 C(errno==EDOM&&fegetround()==FE_DOWNWARD&&fetestexcept(FE_ALL_EXCEPT)==FE_DIVBYZERO&&!memcmp(&work,&before,sizeof(work)));
 C(!fesetenv(&env));
 rewind(gate_trace_output);char line[512];C(fgets(line,sizeof(line),gate_trace_output));
 C(strstr(line,"\"event\":\"panels_move\"")&&strstr(line,"\"frame_clock\":42")&&strstr(line,"\"room_epoch\":7")&&
   strstr(line,"\"left_x_bits\":2147483648")&&strstr(line,"\"right_x_bits\":1065353216")&&strchr(line,'\n'));
 C(fgetc(gate_trace_output)==EOF&&!fclose(gate_trace_output));
 C(!_putenv_s("GODHAND_QA_R102_GATE_TRACE",saved?saved:""));free(saved);
}
static gh_native_enemy_observation last;
static void receive(void *context,const gh_native_enemy_observation *row)
{C(context==&last);last=*row;++emits;}
int main(void)
{
 check_gate_trace();
 uint8_t bytes[0x642]={0},before[sizeof bytes];float position[3]={1,2,3};
 actor.view=(gh_title_player_view){.bytes=bytes,.size=sizeof bytes,.alias_f0=(uint8_t*)position};
 bytes[0x2fe]=2;bytes[0x2ff]=2;bytes[0x564]=0x0a;bytes[0x565]=2;
 bytes[0x54a]=74;bytes[0x640]=5;bytes[0x2f4]=1;memcpy(before,bytes,sizeof bytes);
 uint32_t yaw=0xbfcccccd,flags=0x104,cooldown=0x3f800000;
 memcpy(bytes+0x104,&yaw,4);memcpy(bytes+0x250,&flags,4);memcpy(bytes+0x54c,&cooldown,4);
 memcpy(before,bytes,sizeof bytes);
 gh_room_object_binding binding={.object=&actor,.owner=(void*)7,.kind=GH_ROOM_OBJECT_ENEMY,.handle=17};
 gh_game_services s={.pools={.objects=&binding,.object_slots=1},.enemies=(gh_enemy_ems*)1,.observation_room_epoch=3};
 uint64_t epoch;size_t count;
 C(gh_game_services_observe_enemies(&s,receive,&last,&epoch,&count)==GH_SERVICES_OK);
 C(!lookups&&!emits&&!count&&epoch==3); /* uninitialized pool never scanned */
 s.pools.initialized=1;
 C(!gh_game_services_observe_enemies(&s,receive,&last,&epoch,&count));
 C(count==1&&emits==1&&last.hp==74&&last.handle==17&&last.room_epoch==3&&last.dependency==0x20a);
 C(!memcmp(before,bytes,sizeof bytes)&&!memcmp(last.position_bits,position,12));
 C(last.yaw_bits==yaw&&last.actor_flags==flags&&last.cooldown_bits==cooldown);
 fail_lookup=1;binding.object=(void*)1;
 C(!gh_game_services_observe_enemies(&s,receive,&last,&epoch,&count)&&!count&&emits==1); /* poison stale binding is never read */
 fail_lookup=0;binding.object=&actor;binding.handle=18;expected_handle=18;bytes[0x54a]=71;
 C(!gh_game_services_observe_enemies(&s,receive,&last,&epoch,&count)&&last.handle==18&&last.hp==71); /* same physical actor, new handle */
 s.observation_room_epoch=4;binding.handle=17;expected_handle=17;
 C(!gh_game_services_observe_enemies(&s,receive,&last,&epoch,&count)&&last.room_epoch==4&&last.handle==17);
 actor.view.size=0x641;C(!gh_game_services_observe_enemies(&s,receive,&last,&epoch,&count)&&!count);
 C(gh_game_services_observe_enemies(NULL,receive,&last,&epoch,&count)==GH_SERVICES_ARGUMENT);
 gh_native_resource_observation resources;
 C(!gh_game_services_observe_resources(&s,&resources)&&!resources.known);
 static gh_game_init_state init;gh_boot_work work={.room=0x102};uint8_t save[GH_CORE_SAVE_BYTES]={0},active=0;
 gh_room_record record={.room=0x102};s.b.init=&init;s.b.work=&work;s.b.save=(gh_core_save_view){save,sizeof(save)};
 s.room_state=(gh_room_state){.record=&record,.active=&active};s.room_pack.loaded=1;s.room_pack.room=0x102;
 s.module.bound=1;s.module.room=0x102;
 C(!gh_game_services_observe_resources(&s,&resources)&&resources.known&&!resources.player_known&&resources.money==0);
 s.module.room=0x101;C(!gh_game_services_observe_resources(&s,&resources)&&!resources.known);
 C(gh_game_services_observe_resources(NULL,&resources)==GH_SERVICES_ARGUMENT);
 puts("game-services-observation PASS");return 0;
}

/* Controlled relation lookups; exercise the shared production diagnostic. */
#include "../../src/core/native_player_take_summary.h"
static const gh_title_player_view *fixture_source;
static gh_title_player_view *fixture_owner;
static gh_hitarea_status relation_status;
gh_hitarea_status gh_hitarea_object_last_hit_actor(const gh_hitarea_object *take,const gh_title_player_view **out)
{(void)take;*out=fixture_source;return relation_status;}
gh_hitarea_status gh_hitarea_object_actor(const gh_hitarea_object *take,gh_title_player_view **out)
{(void)take;*out=fixture_owner;return relation_status;}
#define C(x) do{if(!(x)){fprintf(stderr,"fixture failed %u\n",(unsigned)__LINE__);return 1;}}while(0)
#define P(b,o,t,v) do{t n=(v);memcpy((b)+(o),&n,sizeof(n));}while(0)
int main(int argc,char **argv){
 C(argc==2);uint8_t p[0x1690]={0},e[0x1944]={0},h[0x64]={0};
 gh_game_title_player player={0};player.view=(gh_title_player_view){.bytes=p,.size=sizeof(p),.original_vtable214=0x41d220,.alias_f0=p+0xb0};
 gh_title_player_view enemy={.bytes=e,.size=sizeof(e),.original_vtable214=0x4479c8,.alias_f0=e+0xb0};
 P(p,0x2fe,uint16_t,0x100);P(p,0x2f4,uint32_t,0x00010b00);P(p,0x54a,uint16_t,100);P(p,0x160c,uint32_t,5);
 P(p,0x640,uint16_t,999);P(p,0x564,uint32_t,888);
 P(e,0x2fe,uint16_t,0x202);P(e,0x2f4,uint32_t,0x00011500);P(e,0x640,uint16_t,19);P(e,0x564,uint32_t,0x203);P(e,0x54a,uint16_t,50);
 P(h,0x46,uint16_t,0x42);P(h,0x4c,uint32_t,20);P(h,0x40,uint32_t,0xf6);P(h,0x44,uint16_t,7);P(h,0x60,uint32_t,3);
 gh_hitarea_object take={.bytes=h,.size=sizeof(h)};gh_boot_work work={0};work.room=0x100;
 P((uint8_t *)&work,8,uint32_t,0x12);P((uint8_t *)&work,0x5d8,uint32_t,0x2000000);
 P(p,0x3ac,uint16_t,0x70);P(p,0x15f4,uint32_t,0x20);
 p[0x61e]=1;p[0x61f]=2;p[0x621]=3;p[0x622]=4;p[0x623]=5;p[0x624]=6;p[0x627]=7;
 gh_game_player_frame s={0};s.b.player=&player;s.b.take_object=&take;s.b.take_binding_known=1;s.b.work=&work;s.stage=10;s.damage_stage=4;s.pending_damage=15;s.pending_damage_kind=0x42;
 s.damage_sound_request=(gh_motion_sound_request){.actor=&player.view,.other_actor=&enemy,.bank=-1,.program=7,.argument7=2,.argument8=3};s.hurt_phase=2;s.hurt_sample_phase=1;s.hurt_sound_program=9;
 fixture_owner=&player.view;fixture_source=&enemy;
 if(!strcmp(argv[1],"short")){player.view.size=0x2f5;enemy.size=0x2f5;take.size=0x45;s.b.work=NULL;s.damage_sound_request=(gh_motion_sound_request){0};}
 if(!strcmp(argv[1],"unknown")){s.b.player=NULL;s.b.take_object=NULL;}
 if(!strcmp(argv[1],"not_pending"))s.damage_stage=3;
 if(!strcmp(argv[1],"bad_relation"))relation_status=GH_HITAREA_ARGUMENT;
 if(!strcmp(argv[1],"player_source"))fixture_source=&player.view;
 if(!strcmp(argv[1],"effect")||!strcmp(argv[1],"effect_outside")){
  s.stage=24;s.sequence_effect_index=1;P(p,0x3ae,uint16_t,2);
  p[0x3bc]=0x58;p[0x3bd]=0x10;P(p,0x3c0,uint32_t,0xffffffff);p[0x3c4]=0xff;p[0x3c5]=7;
  if(!strcmp(argv[1],"effect_outside"))player.view.size=0x3bc;
 }
 uint8_t saved_p[sizeof(p)],saved_e[sizeof(e)],saved_h[sizeof(h)];memcpy(saved_p,p,sizeof(p));memcpy(saved_e,e,sizeof(e));memcpy(saved_h,h,sizeof(h));
 gh_game_player_frame expected=s;errno=123;
 if(!strcmp(argv[1],"success"))gh_player_take_frontier_emit(&s,0x12c0f8,0,"fixture",1590);
 else if(!strcmp(argv[1],"no_pc"))gh_player_take_frontier_emit(&s,0,4,"fixture",1590);
 else gh_player_take_frontier_emit(&s,0x12c0f8,GH_PLAYER_FRAME_UNSUPPORTED,"fixture\"call",1590);
 C(errno==123&&!memcmp(&s,&expected,sizeof(s))&&!memcmp(p,saved_p,sizeof(p))&&!memcmp(e,saved_e,sizeof(e))&&!memcmp(h,saved_h,sizeof(h)));
 puts("PASS unchanged context, actor, Take and errno");return 0;
}

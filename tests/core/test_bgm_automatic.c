#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "bgm_requests.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t word(const uint8_t*p){uint32_t n;memcpy(&n,p,4);return n;}
int main(int argc,char**argv){C(argc==2);gh_disc*d;gh_audio_registry*registry;gh_heap*heap;gh_sound_control control={0};C(!gh_disc_open(argv[1],&d)&&!gh_audio_registry_create(&registry)&&!gh_heap_create(64*1024*1024,&heap)&&!gh_audio_startup_load(registry,d)&&!gh_sound_control_from_startup(&control,d,registry));size_t size=(size_t)gh_disc_boot_elf_size(d);uint8_t*elf=malloc(size);gh_adx_key key;C(elf&&!gh_disc_read_boot_elf(d,0,elf,size)&&!gh_adx_key_from_elf(elf,size,&key));free(elf);gh_bgm_requests*s;C(!gh_bgm_requests_create(registry,&control,d,heap,&s)&&!gh_bgm_requests_enable_native(s,&key,1,GH_BGM_GAIN_NATIVE_DB_REFERENCE));gh_game_children*children;C(!gh_game_children_create(NULL,&children)&&!gh_game_children_initialize_0015fd98(children));gh_game_init_state*init=malloc(sizeof(*init));C(init);gh_game_init_state_initialize(init);gh_boot_work work={0};work.room=0x100;C(!gh_bgm_requests_scene_begin_002d0850(s,&work,children,init));int32_t selected;C(gh_bgm_requests_scene_event(s,&selected)&&selected==2);gh_bgm_automatic_state state;C(gh_bgm_requests_automatic_state(s,&state)&&state.countdown138==3&&state.children==children&&state.init==init);
 for(unsigned i=0;i<2;i++){C(!gh_bgm_requests_update_002d0938(s,&work)&&!gh_bgm_requests_active(s));C(gh_bgm_requests_automatic_state(s,&state)&&state.countdown138==2-i);}gh_bgm_status status=gh_bgm_requests_update_002d0938(s,&work);C(!status&&gh_bgm_requests_active(s)==1);gh_bgm_request_view view;C(!gh_bgm_requests_inspect(s,0,&view));C(view.event==2&&view.mode==1&&view.prepared&&view.linked&&view.transport.muted&&!view.transport.started&&view.encoded.data&&view.member_bytes);C(gh_bgm_requests_automatic_state(s,&state)&&state.current128==2&&!state.delay134&&state.countdown138==UINT32_MAX);C((control.flags_ac&0x200000)&&(control.flags_b0&0x200000));
 C(!gh_bgm_requests_update_002d0938(s,&work)&&!gh_bgm_requests_inspect(s,0,&view)&&view.transport.started&&view.transport.submitted_frames);for(unsigned spin=0;spin<200&&!view.transport.completed_frames;spin++){Sleep(10);C(!gh_bgm_requests_update_002d0938(s,&work)&&!gh_bgm_requests_inspect(s,0,&view));}C(view.transport.completed_frames>0&&gh_bgm_requests_active(s)==1);
 /* Independent real source association: AFDrow2 and AFS member2, own copy. */
 gh_sound_span row;uint64_t offset,bytes;C(!gh_audio_external_sample(registry,-1,2,&row,&offset,&bytes)&&view.member==2&&view.member_offset==offset&&view.member_bytes==bytes&&view.afd_row.data!=row.data&&!memcmp(view.afd_row.data,row.data,32));size_t file;C(!gh_disc_find(d,"bgm/bgm00.afs",&file));uint8_t block[4096];C(bytes>sizeof(block)&&!gh_disc_read(d,file,offset,block,sizeof(block))&&!memcmp(block,view.encoded.data,sizeof(block))&&!gh_disc_read(d,file,offset+bytes-sizeof(block),block,sizeof(block))&&!memcmp(block,view.encoded.data+bytes-sizeof(block),sizeof(block)));
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};for(unsigned m=0;m<4;m++){C(!fesetround(modes[m]));feclearexcept(FE_ALL_EXCEPT);feraiseexcept(FE_INVALID);int flags=fetestexcept(FE_ALL_EXCEPT);control.flags_ac|=0x400000;C(!gh_bgm_requests_update_002d0938(s,&work)&&fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==flags&&!gh_bgm_requests_inspect(s,0,&view)&&(view.request_flags&0x20000)&&!(view.request_flags&0x40000)&&word(view.original_scalars+0x18)==0x3e4ccccd&&word(view.original_scalars+0x1c)==0x41200000);control.flags_ac&=~0x400000u;C(!gh_bgm_requests_update_002d0938(s,&work)&&!gh_bgm_requests_inspect(s,0,&view)&&(view.request_flags&0x40000)&&!(view.request_flags&0x20000)&&word(view.original_scalars+0x18)==0x3f800000&&fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==flags);}C(!fesetround(FE_TONEAREST));
 /* Actual preserved request pause/reuse, not a second pool or source alias. */
 const uint8_t*owned=view.encoded.data;control.flags_ac|=0x100000;C(!gh_bgm_requests_scene_exit_begin(s));for(unsigned i=0;i<21;i++)C(!gh_bgm_requests_update_002d0938(s,&work));C(!gh_bgm_requests_inspect(s,0,&view)&&(view.request_flags&0x100000)&&view.transport.paused&&view.encoded.data==owned);C(!gh_bgm_requests_scene_exit_finalize(s));control.flags_ac&=~0x100000u;C(!gh_bgm_requests_scene_begin_002d0850(s,&work,children,init));for(unsigned i=0;i<3;i++)C(!gh_bgm_requests_update_002d0938(s,&work));C(!gh_bgm_requests_inspect(s,0,&view)&&!(view.request_flags&0x100000)&&(view.request_flags&0x400000)&&!(view.stream_flags&2)&&view.encoded.data==owned&&gh_bgm_requests_active(s)==1);C(!gh_bgm_requests_update_002d0938(s,&work)&&!gh_bgm_requests_inspect(s,0,&view)&&!view.transport.paused);
 /* Slot exit uses real2D14F8 over this already playing same BGM request. */
 {
   uint32_t ac = control.flags_ac;
   control.flags_ac |= 0x100000u;
   C(!gh_bgm_requests_battle_pause_002d1498(s, 20));
   for (unsigned i = 0; i < 21; i++)
     C(!gh_bgm_requests_update_002d0938(s, &work));
   C(!gh_bgm_requests_inspect(s, 0, &view) && (view.request_flags & 0x100000) && view.transport.paused &&
     view.encoded.data == owned);
   C(!gh_bgm_requests_battle_resume_002d14f8(s, 20) && !gh_bgm_requests_inspect(s, 0, &view));
   C(!(view.request_flags & 0x100000) && (view.request_flags & 0x400000) && !view.transport.paused &&
     !(view.stream_flags & 2) && view.encoded.data == owned &&
     word(view.original_scalars + 0x18) == 0x3f800000 && word(view.original_scalars + 0x1c) == 0x41a00000 &&
     word(view.original_scalars + 0xc8) == 0x41a00000);
   uint8_t before_resume[0xdc];
   memcpy(before_resume, view.original_scalars, sizeof before_resume);
   C(!gh_bgm_requests_battle_resume_002d14f8(s, 7) &&
     !memcmp(before_resume, view.original_scalars, sizeof before_resume));
   const float invalid_resume[] = {-1, NAN, INFINITY, -INFINITY};
   for (unsigned i = 0; i < 4; i++)
     C(gh_bgm_requests_battle_resume_002d14f8(s, invalid_resume[i]) == GH_BGM_UNSUPPORTED &&
       gh_bgm_requests_frontier(s) == 0x2cd548 &&
       !memcmp(before_resume, view.original_scalars, sizeof before_resume));
   C(gh_bgm_requests_battle_resume_002d14f8(NULL, 20) == GH_BGM_ARGUMENT);
   control.flags_ac = ac;
 }
 /* Unknown nonempty enemy predicate remains the actual2D0C10 frontier. */
 init->enemy_top=(void*)1;C(gh_bgm_requests_update_002d0938(s,&work)==GH_BGM_UNSUPPORTED&&gh_bgm_requests_frontier(s)==0x2d0c10);init->enemy_top=NULL;C(!gh_bgm_requests_update_002d0938(s,&work)); gh_bgm_requests_destroy(s);free(init);gh_game_children_destroy(children);C(!gh_heap_used(heap)&&!gh_heap_destroy(heap));gh_audio_registry_destroy(registry);gh_disc_close(d);puts("PASS actualR100 automaticBGM countdown/mode1/event2/ownedsource/realmutedPCM/sharedowners");return 0;}

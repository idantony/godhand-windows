/* Read-only host guard/service integration, no host boot, window or audio. */
#include "../../src/platform/startup_host.c"
#include <stdio.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static void blocked(gh_startup_host *h,uint32_t expected,int relative){
 int ready=1;uint32_t frontier=0;h->event_module_release=(gh_event_module_release){0};
 C(soft_reset_service(h,0x2962f0,0,&ready,&frontier)==GH_RESET_UNSUPPORTED&&!ready&&frontier==expected&&h->event_link_relative==relative);
}
static void load_module(gh_startup_host *h){
 gh_heap *selected=NULL;C(!gh_arena_default_heap(&h->default_arena,&selected)&&selected==h->heap);
 C(!gh_game_event_module_begin_00297378(&h->event_module,&h->event,&h->work,&h->dvd,selected));int done=0;
 for(unsigned i=0;i<8&&!done;i++)C(!gh_dvd_pump(&h->dvd)&&!gh_game_event_module_poll_00297428(&h->event_module,&done));C(done);
}
int main(int argc,char **argv){
 C(argc==2);gh_startup_host *h=calloc(1,sizeof(*h));C(h);h->event.initialized=1;
 C(!gh_heap_create(16*1024*1024,&h->heap));
 C(!gh_arena_default_begin_0030ecf8(&h->default_arena,h->heap,0)&&
   !gh_arena_default_finish_0030edec(&h->default_arena));
 int ready=-1;uint32_t frontier=0;
 C(!soft_reset_service(h,0x2962f0,0,&ready,&frontier)&&ready&&!frontier&&h->event_module_release.stage==3);
 h->event_timing.components=&h->event_link.components;blocked(h,0x5578,1);C(h->event_timing.components==&h->event_link.components);
 C(!gh_event_timing_abort(&h->event_timing));
 h->event_data.components=&h->event_link.components;blocked(h,0x296ef0,0);C(h->event_data.components);
 h->event_quit=(gh_event_quit){.event=&h->event,.components=&h->event_link.components,.work=&h->work,.started=1,.completed=1};
 blocked(h,0x2974f0,0);C(h->event_data.components&&h->event_quit.completed);
 h->event_data=(gh_event_data_prefix){0};h->event_module_release=(gh_event_module_release){0};
 C(!soft_reset_service(h,0x2962f0,0,&ready,&frontier)&&ready); /* inert completed Quit */
 h->event_quit=(gh_event_quit){.started=1};blocked(h,0x296ef0,0);C(h->event_quit.started&&!h->event_quit.completed);h->event_quit=(gh_event_quit){0};
 h->event.fields.flags=4;blocked(h,0x296ef0,0);C(h->event.fields.flags==4);h->event.fields.flags=0;
 h->event_actor_rows[0].handle=17;blocked(h,0x297ad0,0);C(h->event_actor_rows[0].handle==17);h->event_actor_rows[0].handle=0;
 h->event_actor_create.bindings.components=&h->event_link.components;blocked(h,0x297ad0,0);C(h->event_actor_create.bindings.components);h->event_actor_create=(gh_event_actor_create){0};
 h->event_actor_extra.retargeted=1;blocked(h,0x297ad0,0);C(h->event_actor_extra.retargeted);h->event_actor_extra.retargeted=0;
 h->game_init.active_camera=&h->event_camera.identity;blocked(h,0x4d50,1);C(h->game_init.active_camera==&h->event_camera.identity);h->game_init.active_camera=NULL;
 uint8_t marker=1;h->event_camera.motion.bytes=&marker;blocked(h,0x4d50,1);C(h->event_camera.motion.bytes==&marker);h->event_camera.motion=(gh_motion_view){0};
 gh_game_effects effects={.event_registered_41c=1};h->event_effect_play.effects=&effects;blocked(h,0x5478,1);C(effects.event_registered_41c);h->event_effect_play=(gh_event_effect_play){0};
 h->event_additional_light.link=&h->event_link;blocked(h,0x296ef0,0);C(h->event_additional_light.link);h->event_additional_light=(gh_event_additional_light){0};
 /* Original Quit restored the player but the host readers still borrow DATA.
  * Failure is atomic; successful retirement never alters evaluated results. */
 uint8_t camera_data[64]={0};gh_game_world_light world_light={0};
 h->event_resource.allocation.pointer=camera_data;
 h->event_data=(gh_event_data_prefix){.resource=&h->event_resource,.data=camera_data,.bytes=sizeof(camera_data)};
 h->event_camera.motion=(gh_motion_view){.bytes=camera_data,.size=sizeof(camera_data),.frames=2};
 h->event_camera.camera.fields[0x210]=0x5a;
 h->event_camera_quit.stage=4;
 h->event_camera_quit.bindings.motion=&h->event_camera;h->event_camera_quit.bindings.data=&h->event_data;
 h->event_additional_light=(gh_event_additional_light){.link=&h->event_link,.data=&h->event_data,.allocation=camera_data,.world_light=&world_light};
 C(event_retire_data_readers(h,&frontier)==GH_EVENT_UNSUPPORTED&&h->event_camera.motion.bytes==camera_data);
 h->event_quit.completed=1;h->game_init.active_camera=&h->event_camera.identity;
 C(event_retire_data_readers(h,&frontier)==GH_EVENT_UNSUPPORTED&&frontier==0x4d50&&h->event_additional_light.data);
 h->game_init.active_camera=&h->game_init.camera;
 h->event_camera.motion.bytes=camera_data+1;
 C(event_retire_data_readers(h,&frontier)==GH_EVENT_ARGUMENT&&h->event_additional_light.data);
 h->event_camera.motion.bytes=camera_data;h->event_additional_light.allocation=&marker;
 C(event_retire_data_readers(h,&frontier)==GH_EVENT_ARGUMENT&&frontier==0x4528&&h->event_camera.motion.bytes);
 h->event_additional_light.allocation=camera_data;
 C(!event_retire_data_readers(h,&frontier)&&!frontier&&!h->event_camera.motion.bytes&&!h->event_additional_light.data);
 C(h->event_camera.camera.fields[0x210]==0x5a&&h->game_init.active_camera==&h->game_init.camera);
 C(!event_retire_data_readers(h,&frontier));
 h->event_resource.allocation.pointer=NULL;h->event_data=(gh_event_data_prefix){0};
 h->event_camera_quit=(gh_event_camera_quit){0};h->event_quit=(gh_event_quit){0};
 /* Real same-disc image/link ownership, without constructing any scene. */
 C(!gh_disc_open(argv[1],&h->disc));gh_dvd_jobs_init(&h->dvd,h->disc);
 size_t en=(size_t)gh_disc_boot_elf_size(h->disc);uint8_t *elf=malloc(en);C(elf&&!gh_disc_read_boot_elf(h->disc,0,elf,en));
 load_module(h);C(!gh_game_event_link_002be890(&h->event_link,&h->event_module,elf,en));h->event.fields.flags=0x80;
 gh_event_module other=h->event_module;h->event_link.module=&other;blocked(h,0x2be8b0,0);C(h->event_module.allocation.pointer&&h->event_link.bound);h->event_link.module=&h->event_module;
 h->event_timing.components=&h->event_link.components;blocked(h,0x5578,1);C(h->event_module.allocation.pointer&&h->event_link.bound);C(!gh_event_timing_abort(&h->event_timing));
 /* Independent DATA storage by itself is not a module/component borrow. */
 h->event.fields.data_number=1;C(!gh_game_event_resource_begin_00297540(&h->event_resource,&h->event,&h->dvd,h->heap));int done=0;
 for(unsigned i=0;i<8&&!done;i++)C(!gh_dvd_pump(&h->dvd)&&!gh_game_event_resource_poll_002975d0(&h->event_resource,&done));C(done&&h->event_resource.loaded);
 void *data=h->event_resource.allocation.pointer;size_t data_bytes=gh_heap_used(h->heap)-h->event_module.allocated_bytes;
 h->event_module_release=(gh_event_module_release){0};C(!soft_reset_service(h,0x2962f0,0,&ready,&frontier)&&ready&&!h->event_link.bound&&!h->event_module.allocation.pointer&&h->event_resource.allocation.pointer==data&&gh_heap_used(h->heap)==data_bytes);
 load_module(h);h->event_module_release=(gh_event_module_release){0};C(!soft_reset_service(h,0x2962f0,0,&ready,&frontier)&&ready&&h->event_resource.allocation.pointer==data&&gh_heap_used(h->heap)==data_bytes);
 C(!gh_game_event_resource_abort(&h->event_resource)&&!gh_heap_used(h->heap)&&!gh_heap_destroy(h->heap));gh_disc_close(h->disc);free(elf);free(h);
 puts("PASS host2962F0 empty/inactive/linked native release; timing/data/actors/camera/effects/slot2 and incomplete Quit guards are read-only; complete inert Quit; real DATA retained");return 0;
}

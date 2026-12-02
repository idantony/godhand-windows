#include "../../src/platform/startup_host.c"
#include "startup_cpu_sink.h"
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
int main(int argc,char**argv)
{
 (void)configure_cpu_sink;C(argc==2);FILE*file=fopen(argv[1],"rb");C(file);C(!fseek(file,0,SEEK_END));long n=ftell(file);C(n>0);rewind(file);
 uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,file)==(size_t)n);fclose(file);
 gh_display_state display={0};C(!gh_display_state_from_elf(&display,elf,(size_t)n)&&!gh_display_static_initialize_002a48a8(&display,1,0xffff));
 gh_screen_textures table;memset(&table,0xa5,sizeof(table));
 C(!gh_screen_textures_initialize_0030cf10(&table,&display)&&!gh_screen_textures_validate_native(&table));
 const uint64_t tex0[5]={UINT64_C(0x624020000),UINT64_C(0x624020e00),UINT64_C(0x524a21f00),UINT64_C(0x624022800),UINT64_C(0x624021b00)};
 for(unsigned i=0;i<5;i++){
  gh_screen_texture*r=table.slot+i;C(r->tex0==tex0[i]&&r->width==512&&r->height==448&&r->preserved03==0xa5);
  C(((r->tex0>>14)&63)==8&&((r->tex0>>26)&15)==9&&((r->tex0>>20)&63)==(i==2?10u:0u));
  for(unsigned k=0;k<sizeof(r->preserved0c);k++)C(r->preserved0c[k]==0xa5);
  for(unsigned k=0;k<sizeof(r->preserved28);k++)C(r->preserved28[k]==0xa5);
 }
 gh_screen_textures before=table;display.screen_width=0;
 C(gh_screen_textures_initialize_0030cf10(&table,&display)==GH_DISPLAY_BOUNDS&&!memcmp(&table,&before,sizeof(table)));display.screen_width=512;
 const uint8_t*base=gh_elf_file_span(elf,(size_t)n,0x3c11ac,4);C(base&&gh_elf_le32(base)==display.screen_texture_base&&display.screen_texture_base==0x2800);
 /* Warm initialization consumes the live owner, not a cold image reread. */
 display.screen_texture_base=0x3000;C(!gh_screen_textures_initialize_0030cf10(&table,&display));
 C(table.slot[3].tex0==UINT64_C(0x624023000));for(unsigned i=0;i<5;i++)if(i!=3)C(table.slot[i].tex0==tex0[i]);
 before=table;display.screen_texture_base=0x13000;
 C(gh_screen_textures_initialize_0030cf10(&table,&display)==GH_DISPLAY_FORMAT&&!memcmp(&table,&before,sizeof(table)));
 display.screen_texture_base=0x2800;
 int converted=!IsThreadAFiber();void*fiber=converted?ConvertThreadToFiber(NULL):GetCurrentFiber();C(fiber);
 gh_startup_host*h=calloc(1,sizeof(*h));C(h);h->owner_thread=GetCurrentThreadId();h->owner_fiber=fiber;h->phase=GH_HOST_RUNNING;
 C(!gh_heap_create(1024,&h->heap)&&!gh_arena_default_begin_0030ecf8(&h->default_arena,h->heap,0)&&!gh_arena_default_finish_0030edec(&h->default_arena));
 h->boot_reference=elf;h->boot_reference_bytes=(size_t)n;h->display=display;
 uint32_t frontier=0;C(gh_startup_host_display_initialize_0030cf10(h,&frontier)==GH_ID_UNSUPPORTED&&frontier==0x30cf10);
 C(gh_startup_host_screen_textures(h)==&h->screen_textures&&!gh_screen_textures_validate_native(&h->screen_textures));
 fixture_sink sink={.world=12,.ui=34,.movie=56},foreign={0};
 C(!gh_startup_host_set_display_initialize(h,cpu_display_initialize,&sink)&&!gh_startup_host_set_display_initialize(h,cpu_display_initialize,&sink));
 C(gh_startup_host_set_display_initialize(h,cpu_display_initialize,&foreign)==GH_HOST_ARGUMENT);
 h->mc_frame_serial=98;h->scene_frame_serial=99;h->scene_frame_ready=1;
 C(!gh_startup_host_display_initialize_0030cf10(h,&frontier)&&!frontier&&sink.screen_textures==&h->screen_textures);
 C(!gh_startup_host_display_initialize_0030cf10(h,&frontier)&&sink.display_initializations==2);
 C(sink.world==12&&sink.ui==34&&sink.movie==56&&h->mc_frame_serial==98&&h->scene_frame_serial==99&&h->scene_frame_ready);
 h->display.screen_lines=480;C(gh_startup_host_display_initialize_0030cf10(h,&frontier)==GH_ID_UNSUPPORTED&&frontier==0x30cf10&&sink.display_initializations==2);
 C(!gh_heap_destroy(h->heap));free(h);free(elf);if(converted)C(ConvertFiberToThread());
 puts("PASS actual five screen texture descriptors/TEX0 fields, preserved unknown bytes, ELF runtime base provenance, cold/warm shared host-CPU owner and strict geometry/content boundaries; no pixels/device/present");return 0;
}

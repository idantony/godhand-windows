#include "game_player_idle_target.h"
#include "game_om307.h"
/* Original slot80/84=2A9458 and68/6C=2A93A8 come from the real ELF;
 * constructor and native handle are genuine, component positions explicit. */
typedef struct {gh_room_pools *pools;gh_title_player_view view;uint32_t handle;} height_target_fixture;
static gh_player_target_status height_resolve(void *opaque,uint32_t handle,gh_title_player_view *view,uint32_t *pc)
{
 height_target_fixture *f=opaque;void *owner=NULL;*pc=0;
 if(gh_room_object_lookup(f->pools,handle,GH_ROOM_OBJECT_OM,f,&owner)||owner!=&f->view)return GH_PLAYER_TARGET_ARGUMENT;
 *view=f->view;return GH_PLAYER_TARGET_OK;
}
static void check_attack_height_object(gh_player_idle_input_bindings *bindings,const char *iso)
{
 gh_disc *disc;C(!gh_disc_open(iso,&disc));const size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);
 uint8_t *elf=malloc(elf_size);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));gh_disc_close(disc);
 gh_player_idle_input_bindings b=*bindings;uint8_t *p=b.frame.player->view.bytes;
 uint8_t saved[GH_TITLE_PLAYER_BYTES];memcpy(saved,p,sizeof(saved));
 uint8_t object[0xce0]={0};height_target_fixture fixture={.pools=b.targets.pools};
 C(!gh_om307_construct_00188f80(object,sizeof(object),&fixture.view));
 memcpy(object+0x2fe,&(uint16_t){0x307},2);put(object+0x5b8,0x100);
 C(!gh_room_object_register(fixture.pools,&fixture.view,&fixture,GH_ROOM_OBJECT_OM,8,&fixture.handle));
 b.targets.player=&b.frame.player->view;b.targets.resolve=height_resolve;b.targets.context=&fixture;b.targets.elf=elf;b.targets.elf_bytes=elf_size;
 const gh_player_target target={.handle=fixture.handle,.view=fixture.view};
 const int old_round=fegetround(),modes[]={FE_TONEAREST,FE_TOWARDZERO,FE_UPWARD,FE_DOWNWARD};
 struct {float height,distance,angle;unsigned stick;int variant;} cases[]={
  {0,1,0,0,-1},{2,1,0,0,-1},{1.2f,1,0,1,-1},{1.200001f,1,0,1,0},
  {2,2,0,1,-1},{2,1.99999f,0,1,0},{2,1,2.35619449615478515625f,1,0},
  {2,1,2.3561947345733642578125f,1,1}};
 for(unsigned mode=0;mode<4;mode++){
  C(!fesetround(modes[mode]));
  for(unsigned test=0;test<sizeof(cases)/sizeof(cases[0]);test++){
   memcpy(p,saved,sizeof(saved));memcpy(b.frame.player->view.alias_f0,&(float[3]){0,0,0},12);
   memcpy(fixture.view.alias_f0,&(float[3]){0,cases[test].height,cases[test].distance},12);
   p[0x61f]=(uint8_t)cases[test].stick;memcpy(p+0x608,&cases[test].angle,4);
   int variant=99;uint32_t pc=0;const int except=fetestexcept(FE_ALL_EXCEPT);
   C(!gh_player_attack_height_00123d04(&b.targets,&target,&variant,&pc)&&!pc&&variant==cases[test].variant&&
     fegetround()==modes[mode]&&fetestexcept(FE_ALL_EXCEPT)==except);
  }
  /* The real idle caller must reach its normal Triangle decision when the
   * object is low/no stick, and both original airborne variants when high. */
  for(unsigned test=0;test<3;test++){
   memcpy(p,saved,sizeof(saved));memcpy(b.frame.player->view.alias_f0,&(float[3]){0,0,0},12);
   memcpy(fixture.view.alias_f0,&(float[3]){0,test?2:0,1},12);
   memset(p+0x621,0,4);p[0x622]=3;p[0x61f]=(uint8_t)(test!=0);
   memcpy(p+0x608,&(float){test==2?2.5f:0},4);memcpy(p+0x104,&(float){0},4);
   put(p+0x640,fixture.handle);p[0x648]=20;put(p+0x15f4,0x420);put(p+0x2f4,0x02010000);put(p+0x5e0,0);
   gh_player_idle_input input={.b=b,.source_bindings=&b,.phase=14,.bound=1};int result=99;
   const gh_player_frame_status status=gh_game_player_idle_input_00123938(&input,&b,&result);
   fprintf(stderr,"PLAYER HEIGHT mode%u test%u status%u pc%08X phase%u result%d state%08X target%u\n",mode,test,status,input.frontier,input.phase,result,w(p+0x2f4),w(p+0x640));
   C(!status&&result==1&&
     p[0x2f5]==(test?0x10:0x0b)&&p[0x2f7]==(test==2)&&fegetround()==modes[mode]);
  }
 }
 C(!fesetround(old_round));memcpy(p,saved,sizeof(saved));
 /* Unknown virtuals, nonzero this adjustment, stale raw VT and truncated
  * ELF stay rejected instead of inheriting the base object's semantics. */
 const uint32_t real_vt=fixture.view.original_vtable214;int variant;uint32_t pc;
 fixture.view.original_vtable214=0x123456;put(object+0x214,0x123456);
 gh_player_target bad=target;bad.view=fixture.view;
 C(gh_player_attack_height_00123d04(&b.targets,&bad,&variant,&pc));
 fixture.view.original_vtable214=real_vt;put(object+0x214,real_vt);bad.view=fixture.view;
 b.targets.elf_bytes=52;C(gh_player_attack_height_00123d04(&b.targets,&bad,&variant,&pc));b.targets.elf_bytes=elf_size;
 put(object+0x214,0);C(gh_player_attack_height_00123d04(&b.targets,&bad,&variant,&pc));put(object+0x214,real_vt);
 const size_t slot=real_vt-0xff000+0x68;const uint32_t original_slot=w(elf+slot);put(elf+slot,1);
 C(gh_player_attack_height_00123d04(&b.targets,&bad,&variant,&pc));put(elf+slot,original_slot);
 C(!gh_room_object_unregister(fixture.pools,fixture.handle,&fixture));free(elf);
 puts("PASS real OM307 virtual slots and native target ->123D04: low/no-stick Triangle fallback, strict height/radius/angle thresholds and both airborne variants, four FEnv modes, four virtual/source rejects");
}

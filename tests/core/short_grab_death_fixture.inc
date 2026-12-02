/* Original11C594 death service retry: no repeat HP/voice/rank side effects. */
typedef struct {unsigned calls;int block;} short_grab_death_probe;
static gh_player_frame_status short_grab_death_fade(void *raw,uint32_t *pc){
 short_grab_death_probe *probe=raw;probe->calls++;*pc=probe->block?0x2ca718:0;
 return probe->block?GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_OK;
}
static void check_short_grab_death(uint8_t *elf,size_t bytes){
 fenv_t environment;C(!fegetenv(&environment));
 for(unsigned mode=0;mode<4;mode++){
  static const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
  gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},enemy[GH_EM202_BYTES]={0},save[GH_CORE_SAVE_BYTES]={0};
  gh_game_title_player player={0};gh_title_player_view attacker={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view)&&
    !gh_enemy202_construct_00201fa0(enemy,sizeof(enemy),&attacker));
  put(enemy+0x564,0x200);memcpy(enemy+0x640,&(uint16_t){20},2);
  put(raw+0x548,100);put(raw+0x2f4,0x00010a01);memcpy(save+0x1c,&(uint16_t){2000},2);
  gh_boot_work work={.room=0x100};short_grab_death_probe probe={.block=1};
  gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,.elf=elf,.elf_bytes=bytes,
    .grab_attacker=&attacker,.save={save,sizeof(save)},.death_fade=short_grab_death_fade,.damage_context=&probe};
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x11c348,.hurt_phase=14};
  C(!fesetround(modes[mode]));
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2ca718);
  C(probe.calls==1&&frame.hurt_phase==14&&(w(save+0x1c)&0xffffu)==2000&&!(w(raw+0x434)&8));
  probe.block=0;
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x31bb08);
  C(probe.calls==2&&frame.hurt_phase==13&&(w(save+0x1c)&0xffffu)==1000&&(w(raw+0x434)&8));
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x31bb08);
  C(probe.calls==2&&(w(save+0x1c)&0xffffu)==1000);
  frame=(gh_game_player_frame){.b=b,.bound=1,.stage=15,.state_entry=0x11c348,.hurt_phase=7};
  (void)gh_game_player_frame_00108ab0(&frame,&b);
  C((work.flags&8)&&raw[0x2f4]==1&&raw[0x2f5]==0xa&&raw[0x2f6]==1);
  free(init);
 }
 C(!fesetenv(&environment));puts("PASS short-grab death real ELF rank1000, BGM/vibration retry order and exactly-once settlement, four rounding modes");
}

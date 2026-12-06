/* Original11BAF8 lethal phase3: the global death service is not R104-only.
 * Reuse the existing death-service probe; pause before the original suffix. */
static void check_paired_grab_death(uint8_t *elf,size_t bytes){
 fenv_t environment;C(!fegetenv(&environment));
 static const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned mode=0;mode<4;mode++){
  gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
  uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},enemy[GH_EM202_BYTES]={0},save[GH_CORE_SAVE_BYTES]={0};
  gh_game_title_player player={0};gh_title_player_view attacker={0};
  C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view)&&
    !gh_enemy202_construct_00201fa0(enemy,sizeof(enemy),&attacker));
  put(enemy+0x564,0x20a);memcpy(enemy+0x640,&(uint16_t){2},2);enemy[0x1650]=5;
  put(raw+0x548,100);memcpy(raw+0x54a,&(uint16_t){0},2);put(raw+0x2f4,0x00030801);
  memcpy(save+0x1c,&(uint16_t){2000},2);
  gh_boot_work work={.room=0x102};short_grab_death_probe probe={.block=1};
  gh_player_frame_bindings b={.player=&player,.work=&work,.init=init,.elf=elf,.elf_bytes=bytes,
    .grab_attacker=&attacker,.save={save,sizeof(save)},.death_fade=short_grab_death_fade,.damage_context=&probe};
  gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x11baf8,.hurt_phase=16};
  const gh_game_mt random=init->random;
  C(!fesetround(modes[mode]));
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x2ca718);
  C(probe.calls==1&&frame.hurt_phase==16&&(w(save+0x1c)&0xffffu)==2000&&!(w(raw+0x434)&8));
  probe.block=0;
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x31bb08);
  C(probe.calls==2&&frame.hurt_phase==18&&(w(save+0x1c)&0xffffu)==1000&&(w(raw+0x434)&8));
  C(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&frame.frontier==0x31bb08);
  C(probe.calls==2&&(w(save+0x1c)&0xffffu)==1000&&!memcmp(&random,&init->random,sizeof(random)));
  free(init);
 }
 C(!fesetenv(&environment));puts("PASS original11BAF8 paired death: global fade/retry, one rank penalty/flag, no MT, four rounding modes");
}

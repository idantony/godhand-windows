static uint32_t retained_word(const void *p){uint32_t v;memcpy(&v,p,4);return v;}
static void retained_put(void *p,uint32_t v){memcpy(p,&v,4);}
static void check_retained_fall(uint8_t *elf,size_t n,unsigned residual,unsigned expected_hp,int blocked,int latch)
{
 gh_game_init_state *init=calloc(1,sizeof(*init));C(init);gh_game_init_state_initialize(init);
 /* Heat-disabled caller branch isolates HP and the settlement latch. */
 init->heat[0x10]=1;
 uint8_t raw[GH_TITLE_PLAYER_BYTES],saved[GH_CORE_SAVE_BYTES];gh_game_title_player player={0};
 C(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 gh_core_save_view save={saved,sizeof(saved)};C(!gh_core_save_system_init(save));
 retained_put(raw+0x548,0x00640064);retained_put(raw+0x160c,residual);retained_put(raw+0x15b0,(unsigned)latch);
 memcpy(raw+0x3ac,&(uint16_t){blocked?0x20:0},2);
 gh_boot_work work={.room=0x999};
 gh_player_frame_bindings b={.player=&player,.init=init,.work=&work,.save=save,.elf=elf,.elf_bytes=n};
 gh_game_player_frame f={.b=b,.bound=1,.stage=15,.state_entry=0x11add8,.hurt_phase=12};
 if(!blocked&&latch){
  /* Malformed original-ELF header fails the real rank/HP helper. Retrying
   * the same binding after repairing those bytes must retain both fields. */
  uint8_t magic=elf[0];elf[0]=0;
  C(gh_game_player_frame_00108ab0(&f,&b)==GH_PLAYER_FRAME_ARGUMENT&&
    f.frontier==0x1fa010&&f.stage==15&&f.hurt_phase==12&&
    retained_word(raw+0x548)==0x00640064&&retained_word(raw+0x160c)==residual&&retained_word(raw+0x15b0)==1);
  elf[0]=magic;
 }
 (void)gh_game_player_frame_00108ab0(&f,&b);
 C((retained_word(raw+0x548)>>16)==expected_hp);
 if(blocked||!latch)C(retained_word(raw+0x160c)==residual);
 else C(!retained_word(raw+0x160c)&&!retained_word(raw+0x15b0));
 uint32_t hp=retained_word(raw+0x548);
 for(unsigned retry=0;retry<3;retry++){
  (void)gh_game_player_frame_00108ab0(&f,&b);C(retained_word(raw+0x548)==hp);
 }
 printf("PASS retained%u blocked%d latch%d HP%u: helper retry/once-only settlement, no source dependency\n",residual,blocked,latch,expected_hp);
 free(init);
}

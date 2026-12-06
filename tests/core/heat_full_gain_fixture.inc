/* Original2A9978 integer-exact gain vectors: independent sixteenth-unit oracle. */
static void heat_float(uint8_t *p,size_t off,float value){memcpy(p+off,&value,4);}
static void check_heat_full_gain(void)
{
 gh_game_init_state *s=calloc(1,sizeof(*s)),*before=malloc(sizeof(*s));CHECK(s&&before);
 uint8_t record[0x20]={0},player_bytes[0x500],expected_player[0x500];
 gh_core_save_view save={record,sizeof(record)};gh_title_player_view player={.bytes=player_bytes,.size=sizeof(player_bytes)};
 gh_boot_work work={0};unsigned vectors=0;const int rounds[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 const int amounts[]={-120,-4,0,4,96,120,240};const int maxima[]={0,120,270};const int currents[]={0,120,300};
 fenv_t original;CHECK(!fegetenv(&original));
 for(unsigned round=0;round<4;++round)for(unsigned profile=0;profile<4;++profile)
 for(unsigned force=0;force<2;++force)for(unsigned mode=0;mode<2;++mode)
 for(unsigned room=0;room<2;++room)for(unsigned cap=0;cap<3;++cap)
 for(unsigned cur=0;cur<3;++cur)for(unsigned gain=0;gain<7;++gain){
  memset(s,0,sizeof(*s));memset(player_bytes,0x5a,sizeof(player_bytes));memset(record,0,sizeof(record));
  record[0x1f]=(uint8_t)(profile&1);w32(record,0x14,profile&2?0x04000000:0);
  work.room=room?0x801:0x102;heat_float(s->heat,0,(float)maxima[cap]);heat_float(s->heat,4,(float)currents[cur]);
  heat_float(s->heat,8,20);heat_float(s->heat,12,120);s->heat[0x10]=(uint8_t)mode;w32(s->heat,0x14,77);
  gh_game_mt_seed_0030f2b0(&s->random,113);memcpy(before,s,sizeof(*s));memcpy(expected_player,player_bytes,sizeof(player_bytes));
  const int skip=!force&&mode&&amounts[gain]>0;int scaled=amounts[gain]*16;
  if(!profile)scaled=scaled*5/4;
  const int event=!skip&&scaled>=120*16;if(room)scaled=scaled*5/4;
  if(!skip){
   int next=currents[cur]*16+scaled;if(next>maxima[cap]*16)next=maxima[cap]*16;
   int floor=20*16;if(scaled>0){floor+=next-currents[cur]*16;if(floor>maxima[cap]*16)floor=maxima[cap]*16;}
   heat_float(before->heat,4,(float)next/16);heat_float(before->heat,8,(float)floor/16);
   const unsigned level=!maxima[cap]||next*2<maxima[cap]*16?0:next*4<=maxima[cap]*48?1:2;
   w32(before->heat,0x14,level);
  }
  if(event)w32(expected_player,0x4f0,r32(expected_player,0x4f0)|0x01000000);
  CHECK(!fesetround(rounds[round])&&!feclearexcept(FE_ALL_EXCEPT)&&!feraiseexcept(FE_INVALID));errno=ERANGE;
  uint32_t pc=~0u;CHECK(!gh_game_heat_gain_parameters_002a9978(s,&work,save,(int)force,(float)amounts[gain],&player,&pc)&&!pc);
  CHECK(fegetround()==rounds[round]&&fetestexcept(FE_ALL_EXCEPT)==FE_INVALID&&errno==ERANGE);
  if(memcmp(s,before,sizeof(*s)))fprintf(stderr,"Heat vector round%u profile%u force%u mode%u room%u cap%u cur%u gain%u got%g/%g/%u want%g/%g/%u\n",round,profile,force,mode,room,cap,cur,gain,rf(s->heat,4),rf(s->heat,8),r32(s->heat,20),rf(before->heat,4),rf(before->heat,8),r32(before->heat,20));
  CHECK(!memcmp(s,before,sizeof(*s))&&!memcmp(player_bytes,expected_player,sizeof(player_bytes)));++vectors;
 }
 CHECK(!fesetenv(&original));
 memset(s,0,sizeof(*s));memset(record,0,sizeof(record));memset(player_bytes,0,sizeof(player_bytes));
 heat_float(s->heat,0,270);heat_float(s->heat,4,10);heat_float(s->heat,8,20);work.room=0x102;
 memcpy(before,s,sizeof(*s));uint32_t pc=0;
 /* Real E2 full trigger cannot complete without the actual event target. */
 CHECK(gh_game_heat_gain_parameters_002a9978(s,&work,save,1,120,NULL,&pc)==GH_INIT_LINKS&&pc==0x2a9a18&&!memcmp(s,before,sizeof(*s)));
 player.size=0x4f3;CHECK(gh_game_heat_gain_parameters_002a9978(s,&work,save,1,120,&player,&pc)==GH_INIT_LINKS&&pc==0x2a9a18&&!memcmp(s,before,sizeof(*s)));
 player.size=sizeof(player_bytes);CHECK(!gh_game_heat_gain_parameters_002a9978(s,&work,save,-1,120,&player,&pc)&&!pc&&rf(s->heat,4)==160&&rf(s->heat,8)==170&&r32(player_bytes,0x4f0)==0x01000000);
 /* Old API still refuses full-trigger/zero/negative and keeps original mode gate. */
 CHECK(gh_game_heat_gain_002a9978(s,&work,save,120,&pc)==GH_INIT_BOUNDS&&pc==0x2a9978);
 CHECK(gh_game_heat_gain_002a9978(s,&work,save,0,&pc)==GH_INIT_ARGUMENT);
 s->heat[0x10]=1;memcpy(before,s,sizeof(*s));CHECK(!gh_game_heat_gain_parameters_002a9978(s,&work,(gh_core_save_view){0},0,120,NULL,&pc)&&!memcmp(s,before,sizeof(*s)));
 s->heat[0x10]=0;memcpy(before,s,sizeof(*s));
 CHECK(gh_game_heat_gain_parameters_002a9978(s,&work,save,1,NAN,&player,&pc)==GH_INIT_ARGUMENT&&!memcmp(s,before,sizeof(*s)));
 heat_float(s->heat,0,NAN);memcpy(before,s,sizeof(*s));CHECK(gh_game_heat_gain_parameters_002a9978(s,&work,save,1,120,&player,&pc)==GH_INIT_BOUNDS&&!memcmp(s,before,sizeof(*s)));
 /* Original zero/negative gains never read or update the floor. */
 heat_float(s->heat,0,270);heat_float(s->heat,4,160);w32(s->heat,8,0x7fc01234);
 CHECK(!gh_game_heat_gain_parameters_002a9978(s,&work,save,1,-4,&player,&pc)&&!pc&&rf(s->heat,4)==155&&r32(s->heat,8)==0x7fc01234);
 CHECK(!gh_game_heat_gain_parameters_002a9978(s,&work,save,1,0,&player,&pc)&&!pc&&rf(s->heat,4)==155&&r32(s->heat,8)==0x7fc01234);
 memcpy(before,s,sizeof(*s));CHECK(gh_game_heat_gain_parameters_002a9978(s,&work,save,1,4,&player,&pc)==GH_INIT_BOUNDS&&!memcmp(s,before,sizeof(*s)));
 free(before);free(s);printf("PASS original Heat full-force leaf: %u exact finite vectors, mode/force/easy/cheat/room801/cap/floor/level boundaries, full GameMT and FEnv/errno unchanged, real+4F0 event dependency retry, legacy API preserved\n",vectors);
}

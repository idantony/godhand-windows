#define GH_TEST_R202_MELEE_FX 1
#include "stage2_enemy_fixture.inc"
static int r202_continuous_cases(int argc,char **argv)
{r202_melee_pcm_enabled=0;r202_continuous_mode=1;static const unsigned cases[]={4,1};for(unsigned i=0;i<2;++i){r202_melee_case=cases[i];C(!run_stage2_enemy_fixture(argc,argv,verify_r202_boss_entry));}r202_continuous_mode=0;r202_live_before=NULL;return 0;}
static int r202_grab_receiver_case(int argc,char **argv)
{r202_melee_pcm_enabled=r202_continuous_mode=0;r202_grab_receiver_enabled=1;r202_melee_case=0;C(!run_stage2_enemy_fixture(argc,argv,verify_r202_boss_entry));r202_grab_receiver_enabled=0;r202_live_before=NULL;return 0;}
int main(int argc,char **argv){
 if(argc==2||(argc==3&&!strcmp(argv[2],"--dagger"))){
  r202_dagger_enabled=1;
  C(!run_stage2_enemy_fixture(2,argv,verify_r202_boss_entry));
  r202_dagger_enabled=0;
  if(argc==3)return 0;
 }
 if(argc==3&&!strcmp(argv[2],"--grab-receiver"))return r202_grab_receiver_case(2,argv);if(argc==3&&!strcmp(argv[2],"--continuous"))return r202_continuous_cases(2,argv);static const unsigned cases[]={1,4,0,2,5,6,7};for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);++i){r202_melee_case=cases[i];C(!run_stage2_enemy_fixture(argc,argv,verify_r202_boss_entry));}C(r202_melee_fx_members==((1u<<2)|(1u<<6)|(1u<<8)|(1u<<9)|(1u<<0xa)|(1u<<0x1a)|(1u<<0x1c)));r202_melee_pcm_enabled=1;r202_melee_case=3;C(!run_stage2_enemy_fixture(argc,argv,verify_r202_boss_entry));C(!r202_continuous_cases(argc,argv));return r202_grab_receiver_case(argc,argv);}

#define GH_TEST_R202_OPENING_PCM 1
#include "stage2_enemy_fixture.inc"
int main(int argc,char **argv)
{
 if(argc==2){
  const int status=run_stage2_enemy_fixture(argc,argv,verify_r202_boss_entry);if(status)return status;
 }
 if(argc==2||(argc==3&&!strcmp(argv[2],"--live"))){
  r202_live_enabled=1;
  for(r202_live_seed=0;r202_live_seed<3;++r202_live_seed){
   const int status=run_stage2_enemy_fixture(2,argv,verify_r202_boss_entry);if(status)return status;
  }
  return 0;
 }
 return 2;
}

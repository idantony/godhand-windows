#define GH_TEST_R202_OPENING_PCM 1
#define GH_TEST_R202_DEATH 1
#include "stage2_enemy_fixture.inc"
static void check_r202_death_all(gh_disc*disc,const gh_enemy_actor_bindings*b)
{
 for(r202_death_start_hp=1;r202_death_start_hp<=3;r202_death_start_hp++)
  for(r202_death_choice=0;r202_death_choice<2;r202_death_choice++)verify_r202_boss_entry(disc,b);
}
int main(int argc,char**argv){r202_ai_case=99;return run_stage2_enemy_fixture(argc,argv,check_r202_death_all);}

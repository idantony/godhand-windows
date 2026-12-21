#define GH_TEST_R202_MELEE_FX 1
#define GH_TEST_R202_ESCORT_DEATH 1
#define GH_TEST_R202_ESCORT_RETIRE 1
static unsigned r202_ed_force_drop;
#include "stage2_enemy_fixture.inc"
int main(int argc,char **argv)
{
 for(r202_ed_force_drop=0;r202_ed_force_drop<2;r202_ed_force_drop++)
  for(r202_ed_interrupt=0;r202_ed_interrupt<2;r202_ed_interrupt++)
  for(r202_ed_choice=0;r202_ed_choice<2;r202_ed_choice++)
   for(r202_ed_stamp=1;r202_ed_stamp<=2;r202_ed_stamp++)
    C(!run_stage2_enemy_fixture(argc,argv,verify_r202_boss_entry));
 return 0;
}

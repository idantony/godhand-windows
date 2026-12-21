#define GH_TEST_R202_MELEE_FX 1
#define GH_TEST_R202_PROJECTILE 1
#include "stage2_enemy_fixture.inc"
int main(int argc,char **argv){r202_melee_case=10;return run_stage2_enemy_fixture(argc,argv,verify_r202_boss_entry);}

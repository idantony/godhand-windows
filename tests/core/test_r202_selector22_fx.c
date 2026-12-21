#define GH_TEST_R202_MELEE_FX 1
#define GH_TEST_R202_BRACE_FX 1
static unsigned r202_brace_mirror;
#include "stage2_enemy_fixture.inc"
int main(int argc,char **argv){r202_melee_case=9;for(r202_brace_mirror=0;r202_brace_mirror<2;r202_brace_mirror++)C(!run_stage2_enemy_fixture(argc,argv,verify_r202_boss_entry));C(r202_melee_fx_members==(1u<<0x16));return 0;}

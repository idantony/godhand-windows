#define GH_TEST_R202_MELEE_FX 1
#define GH_TEST_R202_ATTACK_CONTACT 1
#include "stage2_enemy_fixture.inc"
int main(int argc,char **argv){for(unsigned variant=0;variant<2;variant++){r202_melee_case=2;r202_attack_early=variant!=0;for(r202_attack_mirror=0;r202_attack_mirror<2;r202_attack_mirror++)for(unsigned outcome=0;outcome<2;outcome++){r202_attack_hp=outcome?4:1;C(!run_stage2_enemy_fixture(argc,argv,verify_r202_boss_entry));}}return 0;}

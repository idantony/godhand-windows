#define GH_TEST_R202_MELEE_FX 1
#include "stage2_enemy_fixture.inc"
int main(int argc,char **argv){static const unsigned cases[]={1,4,0,2,5,6,7};for(unsigned i=0;i<sizeof(cases)/sizeof(*cases);++i){r202_melee_case=cases[i];C(!run_stage2_enemy_fixture(argc,argv,verify_r202_boss_entry));}C(r202_melee_fx_members==((1u<<2)|(1u<<6)|(1u<<8)|(1u<<9)|(1u<<0xa)|(1u<<0x1a)|(1u<<0x1c)));r202_melee_pcm_enabled=1;r202_melee_case=3;C(!run_stage2_enemy_fixture(argc,argv,verify_r202_boss_entry));r202_live_before=NULL;return 0;}

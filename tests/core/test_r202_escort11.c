#define GH_TEST_R202_ESCORT11 1
#include "disc.h"
static gh_disc*r202_escort11_disc;
#include "stage2_enemy_fixture.inc"
static void entry(gh_disc*d,const gh_enemy_actor_bindings*b){r202_escort11_disc=d;verify_r202_boss_entry(d,b);}
int main(int argc,char**argv){return run_stage2_enemy_fixture(argc,argv,entry);}

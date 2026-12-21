#define GH_TEST_R202_CHARGE 1
#include "core_bundle.h"
#include "game_room_state.h"
static const gh_bundle*r202_charge_scene;
static const gh_room_state*r202_charge_room;
#include "stage2_enemy_fixture.inc"
#include "r202_charge_fixture.inc"
static void charge_entry(gh_disc*d,const gh_enemy_actor_bindings*b){verify_r202_boss_entry(d,b);}
int main(int argc,char**argv){r202_opening_real_sound=r202_charge_literal_sound;r202_live_before=check_r202_charge;for(r202_charge_boosted=0;r202_charge_boosted<2;r202_charge_boosted++){const int status=run_stage2_enemy_fixture(argc,argv,charge_entry);if(status)return status;}return 0;}

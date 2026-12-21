#include "stage2_enemy_fixture.inc"
static void arrival(gh_disc *disc,const gh_enemy_actor_bindings *parent)
{
 verify_stage2_entry(disc,parent,0x203,0);
}
int main(int argc,char **argv)
{
 return run_stage2_enemy_fixture(argc,argv,arrival);
}

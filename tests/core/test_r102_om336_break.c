#include "registered_fragment_break_fixture.inc"
int main(int argc,char **argv){
 static const gh_fragment_break_fixture_config cfg={"st1/r102.dat","om/om36.dat",0x102,0x336,24,5,0x19dbd8,0x19da48,0};
 return gh_run_fragment_break_fixture(argc,argv,&cfg);
}

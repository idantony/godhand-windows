#include "registered_fragment_break_fixture.inc"
int main(int argc,char **argv){
 static const gh_fragment_break_fixture_config cfg={"st1/r101.dat","om/om03.dat",0x101,0x303,1,10,0x187c18,0x187a50,1};
 return gh_run_fragment_break_fixture(argc,argv,&cfg);
}

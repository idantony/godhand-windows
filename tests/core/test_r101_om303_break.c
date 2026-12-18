#include "registered_fragment_break_fixture.inc"
int main(int argc,char **argv){
 const gh_fragment_break_fixture_config upstairs[]={
  {"st1/r101.dat","om/om17.dat",0x101,0x317,30,6,0x192ef8,0x192cc0,0},
  {"st1/r101.dat","om/om18.dat",0x101,0x318,31,5,0x193180,0x192ff0,0}
 };
 for(unsigned i=0;i<sizeof(upstairs)/sizeof(upstairs[0]);++i){
  int status=gh_run_fragment_break_fixture(argc,argv,&upstairs[i]);
  if(status)return status;
 }
 static const gh_fragment_break_fixture_config cfg={"st1/r101.dat","om/om03.dat",0x101,0x303,1,10,0x187c18,0x187a50,1};
 return gh_run_fragment_break_fixture(argc,argv,&cfg);
}

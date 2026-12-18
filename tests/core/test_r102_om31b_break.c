#include "registered_fragment_break_fixture.inc"
int main(int argc,char **argv){
 const gh_fragment_break_fixture_config four={"st1/r102.dat","om/om1a.dat",0x102,0x31a,19,4,0x1933f8,0x193278,0};
 int result=gh_run_fragment_break_fixture(argc,argv,&four);
 if(result)return result;
 for(unsigned row=20;row<=21;row++){
  const gh_fragment_break_fixture_config cfg={"st1/r102.dat","om/om1b.dat",0x102,0x31b,row,5,0x1936a8,0x1934f0,0};
  int status=gh_run_fragment_break_fixture(argc,argv,&cfg);
  if(status)return status;
 }
 return 0;
}

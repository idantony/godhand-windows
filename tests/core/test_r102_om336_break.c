#include "registered_fragment_break_fixture.inc"
int main(int argc,char **argv){
 /* 19DBD8 and 19DE60 both delegate to the original 1C29D0.
  * OM337 owns six fragments and the distinct 19DCD0 destructor. */
 static const gh_fragment_break_fixture_config cases[]={
  {"st1/r104.dat","om/om2f.dat",0x104,0x32f,0,8,0x19c030,0x19beb0,0},
  {"st1/r102.dat","om/om36.dat",0x102,0x336,24,5,0x19dbd8,0x19da48,0},
  {"st1/r102.dat","om/om37.dat",0x102,0x337,25,6,0x19de60,0x19dcd0,0},
 };
 for(unsigned i=0;i<sizeof(cases)/sizeof(cases[0]);++i){
  int status=gh_run_fragment_break_fixture(argc,argv,&cases[i]);
  if(status)return status;
 }
 return 0;
}

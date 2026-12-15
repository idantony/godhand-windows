#include "registered_fragment_break_fixture.inc"

int main(int argc,char **argv)
{
 /* 19E3D8 calls the same 1C29D0 base as 338. The 19E1C0
  * constructor allocates four segments at +620. */
 for(unsigned row=6;row<=7;row++){
  const gh_fragment_break_fixture_config cfg={
   "st1/r105.dat","om/om39.dat",0x105,0x339,row,4,0x19e3d8,0x19e248,0};
  int status=gh_run_fragment_break_fixture(argc,argv,&cfg);
  if(status)return status;
 }
 return 0;
}

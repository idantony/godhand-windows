#include "../../src/platform/startup_qa_display_refresh.h"
#include <filesystem>
#include <cstdlib>
#define C(x) do{if(!(x)){std::fprintf(stderr,"line%d %s\n",__LINE__,#x);return 1;}}while(0)
static unsigned queried=0;
static gh_display_field_status unavailable(uintptr_t window,gh_display_field_sample*){if(window)std::abort();++queried;return GH_FIELD_UNAVAILABLE;}
int main(int argc,char**argv){
 C(argc==2);std::filesystem::create_directories(argv[1]);
 /* ACTUAL observed donor: warm-display-field-dec03/accepted/field-device.log.
  * Context10801/inter1 below is explicitly authored QA, not its capture tick. */
 const char*records[]={"0 10801 1 6 8 1560192477110 1560192643776 10000000 55556\n",
                       "0 10801 1 2 5 1560192310446 1560192477110 10000000 55556\n"};
 for(unsigned phase=0;phase<2;phase++){
  auto path=std::filesystem::path(argv[1])/(phase?"refresh-phase1.txt":"refresh-phase0.txt");
  {std::ofstream file(path);file<<"GODHAND_DWM_FIELD_TAPE_V1 cabc002511a80cb8243e5dc506c1cf3a7e3147be011e3854aed54e4e28aa1b85\n"<<records[phase];}
  QADisplayRefresh s;s.mode=QADisplayRefresh::Recorded;s.path=path.string();C(s.load());
  gh_display_field_sample out={};out.refresh_after=999;
  C(QADisplayRefresh::poll(&s,10800,1,&out)==GH_FIELD_UNAVAILABLE&&!s.cursor&&out.refresh_after==999);
  C(!QADisplayRefresh::poll(&s,10801,1,&out)&&s.cursor==1&&out.source==GH_FIELD_RECORDED_DWM);
  C((out.refresh_after&1)==phase&&out.qpc_vblank>out.qpc_before_vblank);
  gh_boot_work work={};C(!gh_display_field_latch_0030acf0(&work,1,&out));uint32_t value;std::memcpy(&value,(uint8_t*)&work+0x214,4);C(value==phase);
  C(QADisplayRefresh::poll(&s,10801,1,&out)==GH_FIELD_UNAVAILABLE&&s.cursor==1&&s.finish());
 }
 QADisplayRefresh native;native.mode=QADisplayRefresh::Native;native.query=unavailable;gh_display_field_sample untouched={};untouched.refresh_after=77;
 C(QADisplayRefresh::poll(&native,10801,1,&untouched)==GH_FIELD_UNAVAILABLE&&queried==1&&!native.cursor&&untouched.refresh_after==77);
 char a[]="probe",b[]="iso",c[]="ffmpeg",d[]="profile",e[]="10802",option[]="--qa-refresh-native";char*args[]={a,b,c,d,e,option};int count=6;QADisplayRefresh parsed;
 C(parsed.strip(count,args)&&count==5&&parsed.mode==QADisplayRefresh::Native);
 char recorded[]="--qa-refresh-recorded",file[]="sample";char*bad[]={a,b,c,d,e,recorded,file,option};count=8;QADisplayRefresh rejected;C(!rejected.strip(count,bad));
 std::puts("PASS explicit refresh CLI, real recorded even/odd samples, strict tick/inter/ordinal consumption, no fallback/implicit query and untouched failure output; no device query");return 0;
}

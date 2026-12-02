#ifndef GH_QA_DISPLAY_REFRESH_H
#define GH_QA_DISPLAY_REFRESH_H
#include "display_field.h"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
/* Explicit QA input, independent of the historical frame-pad tape. */
struct QADisplayRefresh {
 struct Row{uint64_t tick;int16_t inter;gh_display_field_sample sample;};
 enum Mode{Disabled,Native,Recorded} mode=Disabled;
 std::string path,source_hash;std::vector<Row> rows;size_t cursor=0;
 gh_display_field_status (*query)(uintptr_t,gh_display_field_sample*)=gh_display_field_wait;
 static bool number(const std::string&s,uint64_t limit,uint64_t&out){
  uint64_t v=0;if(s.empty())return false;for(char c:s){if(c<'0'||c>'9'||uint64_t(c-'0')>limit||v>(limit-uint64_t(c-'0'))/10)return false;v=v*10+uint64_t(c-'0');}out=v;return true;
 }
 bool strip(int&argc,char**argv){
  if(argc>1&&!std::strcmp(argv[argc-1],"--qa-refresh-native")){mode=Native;--argc;}
  else if(argc>2&&!std::strcmp(argv[argc-2],"--qa-refresh-recorded")){mode=Recorded;path=argv[argc-1];argc-=2;}
  for(int i=1;i<argc;i++)if(!std::strncmp(argv[i],"--qa-refresh-",13))return false;
  return mode!=Recorded||load();
 }
 bool load(){
  std::ifstream file(path);std::string magic,hash,line;if(!std::getline(file,line))return false;
  {std::istringstream in(line);std::string extra;if(!(in>>magic>>hash)||in>>extra||magic!="GODHAND_DWM_FIELD_TAPE_V1"||hash.size()!=64)return false;}
  for(char c:hash)if(!((c>='0'&&c<='9')||(c>='a'&&c<='f')))return false;
  std::vector<Row> staged;
  while(std::getline(file,line)){
   std::istringstream in(line);std::string token[9],extra;for(auto&t:token)if(!(in>>t))return false;if(in>>extra)return false;
   uint64_t n[9];for(unsigned i=0;i<9;i++)if(!number(token[i],i>=7?UINT32_MAX:i==2?INT16_MAX:UINT64_MAX,n[i]))return false;
   if(n[0]!=staged.size()||!n[1]||staged.size()>=4096)return false;
   gh_display_field_sample sample={n[3],n[4],n[5],n[6],uint32_t(n[7]),uint32_t(n[8]),GH_FIELD_RECORDED_DWM};
   gh_boot_work work={};if(gh_display_field_latch_0030acf0(&work,int16_t(n[2]),&sample))return false;
   staged.push_back({n[1],int16_t(n[2]),sample});
  }
  if(!file.eof()||staged.empty())return false;rows=staged;source_hash=hash;return true;
 }
 static gh_display_field_status poll(void*p,uint64_t tick,int16_t inter,gh_display_field_sample*out){
  if(!p||!out)return GH_FIELD_ARGUMENT;auto&s=*static_cast<QADisplayRefresh*>(p);
  gh_display_field_sample value={};gh_display_field_status status=GH_FIELD_UNAVAILABLE;
  if(s.mode==Native){status=s.query(0,&value);if(!status&&value.source!=GH_FIELD_DWM_DESKTOP)status=GH_FIELD_UNAVAILABLE;}
  else if(s.mode==Recorded&&s.cursor<s.rows.size()&&s.rows[s.cursor].tick==tick&&s.rows[s.cursor].inter==inter){value=s.rows[s.cursor].sample;status=GH_FIELD_OK;}
  gh_boot_work check={};if(!status)status=gh_display_field_latch_0030acf0(&check,inter,&value);
  std::fprintf(stderr,"QA_DISPLAY_REFRESH_SAMPLE {\"tick\":%llu,\"ordinal\":%llu,\"inter_mode\":%d,\"mode\":\"%s\",\"status\":%u,\"source\":%u,\"refresh_before\":%llu,\"refresh_after\":%llu,\"qpc_before_vblank\":%llu,\"qpc_vblank\":%llu,\"rate_numerator\":%u,\"rate_denominator\":%u}\n",
   (unsigned long long)tick,(unsigned long long)s.cursor,int(inter),s.mode==Native?"native-dwm":"recorded-dwm",unsigned(status),unsigned(value.source),
   (unsigned long long)value.refresh_before,(unsigned long long)value.refresh_after,(unsigned long long)value.qpc_before_vblank,(unsigned long long)value.qpc_vblank,value.rate_numerator,value.rate_denominator);
  if(status)return status;*out=value;++s.cursor;return GH_FIELD_OK;
 }
 bool finish()const{
  if(mode==Disabled)return true;
  std::fprintf(stderr,"QA_DISPLAY_REFRESH_END {\"mode\":\"%s\",\"planned\":%llu,\"consumed\":%llu,\"source_log_sha256\":\"%s\"}\n",mode==Native?"native-dwm":"recorded-dwm",(unsigned long long)rows.size(),(unsigned long long)cursor,source_hash.c_str());
  return mode!=Recorded||cursor==rows.size();
 }
};
#endif

#ifndef GH_STARTUP_QA_PERIPHERAL_INPUT_H
#define GH_STARTUP_QA_PERIPHERAL_INPUT_H
#include "peripheral_input.h"
#include "startup_qa_pad_sample.h"
#include <cstdio>
#include <vector>
/* QA-only independent extra-poll observations. Decimal 12-column rows:
 * host_tick ordinal focused port_connected buttons lx ly rx ry lt rt device_connected.
 * No row is inferred from the ordinary frame tape; absence stops at31A808. */
struct QAPeripheralInput {
 struct Row{uint64_t tick;unsigned focused,connected;gh_native_gamepad_sample pad;};
 std::vector<Row> rows;size_t cursor=0;gh_native_input *input=nullptr;
 gh_native_input_snapshot latest={};uint64_t latest_tick=0;bool enabled=false;
 bool load(gh_native_input *source,const char *path){
  input=source;enabled=path!=nullptr;if(!path)return true;
  FILE *file=std::fopen(path,"rb");if(!file)return false;
  unsigned long long tick=0,ordinal=0;unsigned focused=0,port=0,buttons=0,left=0,right=0,connected=0;
  int lx=0,ly=0,rx=0,ry=0,parsed=0;bool valid=true;
  while((parsed=std::fscanf(file,"%llu %llu %u %u %u %d %d %d %d %u %u %u",
   &tick,&ordinal,&focused,&port,&buttons,&lx,&ly,&rx,&ry,&left,&right,&connected))==12){
   gh_native_gamepad_sample pad={};
   if(!tick||tick>100000||ordinal!=rows.size()||rows.size()>=100000||focused>1||port>1||
      (!rows.empty()&&tick<rows.back().tick)||
      !qa_make_pad_sample(buttons,lx,ly,rx,ry,left,right,connected,pad)){valid=false;break;}
   rows.push_back({tick,focused,port,pad});
  }
  valid=valid&&parsed==EOF&&!std::ferror(file)&&!rows.empty();
  return std::fclose(file)==0&&valid;
 }
 static gh_input_poll_status poll(void *context,uint64_t tick,uint64_t ordinal,
                                  const gh_boot_work *work,gh_native_input_snapshot *out){
  auto &s=*static_cast<QAPeripheralInput*>(context);
  if(!s.input||s.cursor>=s.rows.size()||ordinal!=s.cursor||s.rows[s.cursor].tick!=tick)
   return GH_INPUT_POLL_UNAVAILABLE;
  const auto &row=s.rows[s.cursor];gh_native_input staged=*s.input;
  if(staged.snapshot.connected!=int(row.connected))gh_native_input_connected(&staged,row.connected);
  if(staged.snapshot.focused!=int(row.focused))gh_native_input_focus(&staged,row.focused);
  if(!gh_native_input_tick_device(&staged,work,&row.pad,out))return GH_INPUT_POLL_FAILED;
  *s.input=staged;s.latest=*out;s.latest_tick=tick;++s.cursor;
  std::fprintf(stderr,"QA_PERIPHERAL_INPUT %llu %llu %u %u %u %d %d %d %d %u %u %u\n",
   (unsigned long long)tick,(unsigned long long)ordinal,row.focused,row.connected,
   (unsigned)row.pad.buttons,(int)row.pad.left_x,(int)row.pad.left_y,(int)row.pad.right_x,
   (int)row.pad.right_y,(unsigned)row.pad.left_trigger,(unsigned)row.pad.right_trigger,(unsigned)row.pad.connected);
  return GH_INPUT_POLL_OK;
 }
 bool finish()const{return !enabled||cursor==rows.size();}
 void trace_input(uint64_t tick,gh_native_input_snapshot &out)const{if(latest_tick==tick)out=latest;}
};
#endif

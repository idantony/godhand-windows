#include "../../src/platform/startup_qa_sound_exit_tape.h"
#include <assert.h>
static gh_qa_sound_exit_row row(uint64_t tick,int ready){
 return (gh_qa_sound_exit_row){tick,1,32,256,5,2,ready,ready?0:1,ready};
}
static gh_qa_sound_exit_tape tape(gh_qa_sound_exit_row r){
 gh_qa_sound_exit_tape t={0};t.initialized=t.enabled=1;
 t.rows=malloc(sizeof(r));assert(t.rows);t.rows[0]=r;t.count=1;return t;
}
int main(void){
 gh_qa_sound_exit_row r;
 assert(gh_qa_sound_exit_parse("471 1 32 256 5 2 1 0 1\n",&r));
 assert(gh_qa_sound_exit_parse("471  1 32 256 5 2 1 0 1\r\n",&r));
 const char *bad[]={"","471 1 32 256 5 2 1 0 1","471 1 32 256 5 2 1 0 1 9\n","471 1 32 256 5 2 0 0 1\n","471 1 32 256 5 2 1 1 1\n","471 0 32 256 5 2 1 0 1\n","-1 1 32 256 5 2 1 0 1\n","18446744073709551616 1 32 256 5 2 1 0 1\n","471\t1 32 256 5 2 1 0 1\n","471 1 65536 256 5 2 1 0 1\n","471 1 32 256 5 2 1 4294967296 1\n"};
 for(unsigned i=0;i<sizeof(bad)/sizeof(*bad);i++)assert(!gh_qa_sound_exit_parse(bad[i],&r));
 int out;gh_qa_sound_exit_row actual=row(471,1);
 gh_qa_sound_exit_tape t=tape(row(471,0));
 assert(gh_qa_sound_exit_apply(&t,&actual,1,&out)&&out==0);assert(gh_qa_sound_exit_finish(&t));
 t=tape(row(471,1));actual=row(471,0);
 assert(!gh_qa_sound_exit_apply(&t,&actual,0,&out));assert(!gh_qa_sound_exit_finish(&t));
 for(unsigned field=0;field<6;field++){
  t=tape(row(471,1));actual=row(471,1);
  switch(field){case 0:actual.tick++;break;case 1:actual.epoch++;break;case 2:actual.room++;break;case 3:actual.next_room++;break;case 4:actual.state++;break;case 5:actual.phase++;break;}
  assert(!gh_qa_sound_exit_apply(&t,&actual,1,&out));assert(!gh_qa_sound_exit_finish(&t));
 }
 t=tape(row(471,1));assert(!gh_qa_sound_exit_finish(&t)); /* missing tail */
 t=tape(row(471,1));actual=row(471,1);assert(gh_qa_sound_exit_apply(&t,&actual,1,&out));
 actual.tick++;assert(!gh_qa_sound_exit_apply(&t,&actual,1,&out));assert(!gh_qa_sound_exit_finish(&t));
 t=tape(row(471,1));t.extend=1;actual=row(471,1);assert(gh_qa_sound_exit_apply(&t,&actual,1,&out));
 actual=row(500,0);actual.epoch=2;assert(gh_qa_sound_exit_apply(&t,&actual,0,&out)&&out==0);assert(gh_qa_sound_exit_finish(&t));
 t=(gh_qa_sound_exit_tape){0};assert(gh_qa_sound_exit_load(&t,NULL));assert(gh_qa_sound_exit_apply(&t,&actual,0,&out)&&out==0);assert(gh_qa_sound_exit_finish(&t));
 const char *path="qa-sound-exit-test.tmp";
 FILE *f=fopen(path,"wb");assert(f);fputs("471 1 32 256 5 2 1 0 1\n470 1 32 256 5 2 1 0 1\n",f);fclose(f);
 t=(gh_qa_sound_exit_tape){0};assert(!gh_qa_sound_exit_load(&t,path));assert(!gh_qa_sound_exit_finish(&t));
 f=fopen(path,"wb");assert(f);fputs("471 1 32 256 5 2 1 0 1\n",f);fclose(f);
 t=(gh_qa_sound_exit_tape){0};assert(gh_qa_sound_exit_load(&t,path));actual=row(471,1);assert(gh_qa_sound_exit_apply(&t,&actual,1,&out)&&out==1);assert(gh_qa_sound_exit_finish(&t));
 f=fopen(path,"wb");assert(f);fputs("471 1 32 256 5 2 1 0 1",f);fclose(f);
 t=(gh_qa_sound_exit_tape){0};assert(!gh_qa_sound_exit_load(&t,path));assert(!gh_qa_sound_exit_finish(&t));remove(path);
 puts("qa sound exit transcript passed");return 0;
}

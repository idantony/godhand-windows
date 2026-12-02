#ifndef GH_STARTUP_QA_SOUND_EXIT_TAPE_H
#define GH_STARTUP_QA_SOUND_EXIT_TAPE_H
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/* QA transcript, never a device completion mechanism. All fields are unsigned
 * ASCII decimal; no header, comments, blank lines or partial final lines. */
typedef struct {uint64_t tick,epoch,room,next_room,state,phase,bgm_ready,se_nodes,exposed_ready;} gh_qa_sound_exit_row;
typedef struct {gh_qa_sound_exit_row *rows;size_t count,cursor,extra;int initialized,enabled,failed,extend;const char *error;} gh_qa_sound_exit_tape;
static inline int gh_qa_sound_exit_parse(const char *line,gh_qa_sound_exit_row *out)
{
    uint64_t v[9]={0};const unsigned char *p=(const unsigned char *)line;
    if(!line||!out)return 0;
    for(unsigned i=0;i<9;i++){
        if(*p<'0'||*p>'9')return 0;
        do {unsigned d=*p++-'0';if(v[i]>(UINT64_MAX-d)/10)return 0;v[i]=v[i]*10+d;}while(*p>='0'&&*p<='9');
        if(i<8){if(*p++!=' ')return 0;while(*p==' ')p++;}
    }
    if(*p=='\r')p++;
    if(*p++!='\n'||*p)return 0;
    if(!v[1]||v[2]>65535||v[3]>65535||v[4]>255||v[5]>255||v[6]>1||v[7]>UINT32_MAX||v[8]>1)return 0;
    if(v[8]&&(!v[6]||v[7]))return 0;
    *out=(gh_qa_sound_exit_row){v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7],v[8]};return 1;
}
static inline int gh_qa_sound_exit_load(gh_qa_sound_exit_tape *t,const char *path)
{
    if(!t||t->initialized)return 0;t->initialized=1;
    if(!path)return 1;
    t->enabled=1;if(!*path){t->failed=1;return 0;}
    FILE *f=fopen(path,"rb");if(!f){t->failed=1;return 0;}
    char line[256];int ok=1;
    while(fgets(line,sizeof(line),f)){
        gh_qa_sound_exit_row row;
        if(!gh_qa_sound_exit_parse(line,&row)||t->count>=1000000){ok=0;break;}
        if(t->count&&(row.tick<=t->rows[t->count-1].tick||row.epoch<t->rows[t->count-1].epoch)){ok=0;break;}
        void *q=realloc(t->rows,(t->count+1)*sizeof(row));if(!q){ok=0;break;}
        t->rows=(gh_qa_sound_exit_row *)q;t->rows[t->count++]=row;
    }
    if(ferror(f))ok=0;fclose(f);if(!ok)t->failed=1;return ok;
}
/* Raw device conditions deliberately need not equal the recording: only the
 * context and exposed result are replayed. Never make a false raw result true. */
static inline int gh_qa_sound_exit_apply(gh_qa_sound_exit_tape *t,const gh_qa_sound_exit_row *actual,int raw_ready,int *out)
{
    if(!t||!actual||!out||!t->initialized||t->failed||raw_ready<0||raw_ready>1)return 0;
    if(raw_ready!=(actual->bgm_ready&&!actual->se_nodes))return 0;
    *out=raw_ready;if(!t->enabled)return 1;
    if(t->cursor>=t->count){if(t->extend){t->extra++;return 1;}t->failed=1;t->error="extra-poll";return 0;}
    const gh_qa_sound_exit_row *r=&t->rows[t->cursor];
    if(r->tick!=actual->tick||r->epoch!=actual->epoch||r->room!=actual->room||r->next_room!=actual->next_room||r->state!=actual->state||r->phase!=actual->phase){t->failed=1;t->error="context";return 0;}
    if(r->exposed_ready&&!raw_ready){t->failed=1;t->error="device-unready";return 0;}
    *out=(int)r->exposed_ready;t->cursor++;return 1;
}
static inline int gh_qa_sound_exit_finish(gh_qa_sound_exit_tape *t)
{
    if(!t)return 0;int ok=!t->failed&&(!t->enabled||t->cursor==t->count);
    free(t->rows);t->rows=NULL;t->count=t->cursor=0;if(!ok)t->failed=1;return ok;
}
#endif

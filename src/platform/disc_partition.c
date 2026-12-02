/* Proven archive-0 consumer: actual ELF 001FFBF0 / 322AF8 / 323000.
 * Native local I/O replaces DMA; original AFS offsets/sizes stay unmodified. */
#include "disc_partition.h"
#include <stdlib.h>
#include <string.h>
struct gh_disc_partition {
    gh_disc_file *reader;uint8_t *directory;size_t directory_bytes,loaded;
    gh_disc_partition_view view;
};
static uint32_t le(const uint8_t *p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|
 (uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static void retire(gh_disc_partition *p){
    gh_disc_file_close(&p->reader);free(p->directory);p->directory=NULL;
    p->loaded=p->directory_bytes=0;
}
gh_disc_error gh_disc_partition_create(gh_disc_partition **out){
    if(!out)return GH_DISC_ARGUMENT;*out=calloc(1,sizeof(**out));
    if(!*out)return GH_DISC_MEMORY;(*out)->view.state=GH_PARTITION_IDLE;return GH_DISC_OK;
}
void gh_disc_partition_release(gh_disc_partition *p){
    if(!p)return;
    if(p->view.state==GH_PARTITION_IDLE)return;
    uint64_t generation=p->view.generation;retire(p);
    p->view=(gh_disc_partition_view){0};p->view.state=GH_PARTITION_IDLE;
    p->view.generation=generation==UINT64_MAX?UINT64_MAX:generation+1;
}
void gh_disc_partition_destroy(gh_disc_partition **owner){
    if(!owner||!*owner)return;retire(*owner);free(*owner);*owner=NULL;
}
gh_disc_error gh_disc_partition_request(gh_disc_partition *p,gh_disc *disc,unsigned id,
                                       const char *path,gh_disc_partition_token *token){
    if(!p||!disc||id>=256||!path||!path[0]||!token||
       p->view.state==GH_PARTITION_LOADING||p->view.generation==UINT64_MAX)return GH_DISC_ARGUMENT;
    uint64_t generation=p->view.generation+1;retire(p);
    p->view=(gh_disc_partition_view){0};p->view.generation=generation;
    p->view.partition_id=id;p->view.state=GH_PARTITION_FAILED;
    *token=(gh_disc_partition_token){p,generation};
    gh_disc_error error=gh_disc_file_open_root(disc,path,&p->reader);
    p->view.error=error;if(error)return error;
    p->view.archive_bytes=gh_disc_file_size(p->reader);
    p->view.state=GH_PARTITION_LOADING;return GH_DISC_OK;
}
static gh_disc_error failed(gh_disc_partition *p,gh_disc_error error){
    retire(p);p->view.state=GH_PARTITION_FAILED;p->view.error=error;return error;
}
static gh_disc_error validate(const gh_disc_partition *p){
    for(uint32_t i=0;i<p->view.members;i++){
        uint64_t off=le(p->directory+8+(size_t)i*8),n=le(p->directory+12+(size_t)i*8);
        if(off>p->view.archive_bytes||n>p->view.archive_bytes-off||
           (n&&off<p->directory_bytes))return GH_DISC_BOUNDS;
        for(uint32_t j=0;n&&j<i;j++){
            uint64_t other=le(p->directory+8+(size_t)j*8),length=le(p->directory+12+(size_t)j*8);
            if(length&&off<other+length&&other<off+n)return GH_DISC_FORMAT;
        }
    }
    return GH_DISC_OK;
}
gh_disc_error gh_disc_partition_poll(gh_disc_partition *p,unsigned id,gh_disc_partition_state *state){
    if(!p||!state||id!=p->view.partition_id||p->view.state==GH_PARTITION_IDLE)return GH_DISC_ARGUMENT;
    *state=p->view.state;
    if(p->view.state!=GH_PARTITION_LOADING)return p->view.error;
    uint8_t first[2048];void *buffer;size_t bytes;
    if(!p->directory){bytes=p->view.archive_bytes<sizeof(first)?(size_t)p->view.archive_bytes:sizeof(first);buffer=first;}
    else {bytes=p->directory_bytes-p->loaded;if(bytes>2048)bytes=2048;buffer=p->directory+p->loaded;}
    gh_disc_error error=gh_disc_file_read(p->reader,p->loaded,buffer,bytes);
    p->view.polls++;if(error){*state=GH_PARTITION_FAILED;return failed(p,error);}
    p->view.bytes_read+=bytes;
    if(!p->directory){
        if(bytes<8||memcmp(first,"AFS\0",4)){*state=GH_PARTITION_FAILED;return failed(p,GH_DISC_FORMAT);}
        p->view.members=le(first+4);
        if(!p->view.members||p->view.members>65535){*state=GH_PARTITION_FAILED;return failed(p,GH_DISC_FORMAT);}
        p->directory_bytes=8+(size_t)p->view.members*8;
        if(p->directory_bytes>p->view.archive_bytes){*state=GH_PARTITION_FAILED;return failed(p,GH_DISC_BOUNDS);}
        p->directory=malloc(p->directory_bytes);
        if(!p->directory){*state=GH_PARTITION_FAILED;return failed(p,GH_DISC_MEMORY);}
        if(bytes>p->directory_bytes)bytes=p->directory_bytes;
        memcpy(p->directory,first,bytes);
    }
    p->loaded+=bytes;
    if(p->loaded==p->directory_bytes){
        error=validate(p);if(error){*state=GH_PARTITION_FAILED;return failed(p,error);}
        gh_disc_file_close(&p->reader);p->view.state=GH_PARTITION_READY;
    }
    *state=p->view.state;return GH_DISC_OK;
}
int gh_disc_partition_snapshot(const gh_disc_partition *p,gh_disc_partition_view *out){
    if(!p||!out)return 0;*out=p->view;out->reader_open=p->reader!=NULL;return 1;
}
gh_disc_error gh_disc_partition_member(const gh_disc_partition *p,gh_disc_partition_token token,
                                       uint32_t member,uint64_t *offset,uint64_t *size){
    if(!p||!offset||!size||token.owner!=p||token.generation!=p->view.generation)return GH_DISC_ARGUMENT;
    if(p->view.state!=GH_PARTITION_READY)return GH_DISC_NOT_FOUND;
    if(member>=p->view.members)return GH_DISC_BOUNDS;
    *offset=le(p->directory+8+(size_t)member*8);*size=le(p->directory+12+(size_t)member*8);return GH_DISC_OK;
}

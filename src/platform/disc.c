/* Independent native implementation of verified ISO9660/AFS/FST layouts.
 * Format evidence: LucasPicoli/god-hand-decomp scripts/afs.py (MIT), commit
 * eaae18d0dfab1f9a0df276ae5ca1581ad326faf3. No upstream parser code copied.
 * Local evidence: analysis/asset-layout.json and reference/GODHAND.FST.
 * FST size_hint is not authoritative: sizes always come from AFS slots. */
#define _FILE_OFFSET_BITS 64
#define _POSIX_C_SOURCE 200809L
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#ifdef _WIN32
#include <windows.h>
#include <io.h>
#define SEEK64 _fseeki64
#define TELL64 _ftelli64
#else
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#define SEEK64 fseeko
#define TELL64 ftello
#endif

struct gh_disc {
    FILE *file;
    uint64_t size, afs_base, afs_size,boot_offset,boot_size;
    uint32_t slots;
    unsigned char *afs, *fst, *visited;
    size_t fst_size, string_start, entry_start, count, capacity;
    gh_disc_entry *entries;
};
static uint32_t le32(const unsigned char *p) {
    return (uint32_t)p[0] | (uint32_t)p[1]<<8 | (uint32_t)p[2]<<16 | (uint32_t)p[3]<<24;
}
static uint32_t be32(const unsigned char *p) {
    return (uint32_t)p[3] | (uint32_t)p[2]<<8 | (uint32_t)p[1]<<16 | (uint32_t)p[0]<<24;
}
static int fits(uint64_t off, uint64_t len, uint64_t total) {
    return off <= total && len <= total-off;
}
static gh_disc_error read_at(gh_disc *d, uint64_t off, void *buf, size_t n) {
    if (!fits(off,n,d->size) || off > INT64_MAX) return GH_DISC_BOUNDS;
    if (SEEK64(d->file,(int64_t)off,SEEK_SET)) return GH_DISC_IO;
    return fread(buf,1,n,d->file)==n ? GH_DISC_OK : GH_DISC_IO;
}
static int safe_path(const char *p) {
    const char *start;
    if (!p || !*p) return 0;
    start=p;
    for (;;) {
        unsigned char c=(unsigned char)*p;
        if (c==':' || (c && c<32)) return 0;
        if (!c || c=='/' || c=='\\') {
            size_t n=(size_t)(p-start);
            if (!n || (n==1 && start[0]=='.') || (n==2 && start[0]=='.' && start[1]=='.')) return 0;
            if (!c) return 1;
            start=p+1;
        }
        ++p;
    }
}
static unsigned char canon(unsigned char c) {
    if (c=='\\') return '/';
    return c>='A' && c<='Z' ? (unsigned char)(c+32) : c;
}
static int same_path(const char *a,const char *b) {
    while (*a && *b && canon((unsigned char)*a)==canon((unsigned char)*b)) {++a;++b;}
    return !*a && !*b;
}
static gh_disc_error add_entry(gh_disc *d,const char *path,uint32_t slot) {
    size_t i,n=strlen(path)+1;
    char *copy;
    gh_disc_entry *e;
    uint32_t off,len;
    if (slot>=d->slots) return GH_DISC_BOUNDS;
    for (i=0;i<d->count;i++) if(same_path(path,d->entries[i].path)) return GH_DISC_FORMAT;
    if(d->count==d->capacity) {
        size_t cap=d->capacity?d->capacity*2:128;
        void *p;
        if(cap>100000) return GH_DISC_FORMAT;
        p=realloc(d->entries,cap*sizeof(*d->entries));
        if(!p) return GH_DISC_MEMORY;
        d->entries=p;d->capacity=cap;
    }
    copy=malloc(n);if(!copy)return GH_DISC_MEMORY;memcpy(copy,path,n);
    off=le32(d->afs+8+slot*8);len=le32(d->afs+12+slot*8);
    e=&d->entries[d->count++];e->path=copy;e->afs_index=slot;e->iso_offset=d->afs_base+off;e->size=len;
    return GH_DISC_OK;
}
static gh_disc_error walk(gh_disc *d,uint32_t start,const char *prefix,unsigned depth) {
    size_t pos=start,table_size=d->fst_size-d->entry_start;
    if(depth>16 || start%12 || !fits(start,12,table_size))return GH_DISC_FORMAT;
    for(;;pos+=12) {
        const unsigned char *e;
        const char *name,*end;
        uint32_t no,val;
        char path[4096];
        size_t pn=strlen(prefix),nn;
        gh_disc_error err;
        if(!fits(pos,12,table_size) || d->visited[pos/12])return GH_DISC_FORMAT;
        d->visited[pos/12]=1;e=d->fst+d->entry_start+pos;
        if(e[0]==3)return GH_DISC_OK;
        if(e[0]!=1 && e[0]!=2)return GH_DISC_FORMAT;
        no=le32(e+4);val=le32(e+8);
        if(no>=d->entry_start-d->string_start)return GH_DISC_BOUNDS;
        name=(const char*)d->fst+d->string_start+no;
        end=memchr(name,0,d->entry_start-d->string_start-no);
        if(!end)return GH_DISC_FORMAT;
        nn=(size_t)(end-name);
        if(!safe_path(name) || strchr(name,'/') || strchr(name,'\\'))return GH_DISC_UNSAFE_PATH;
        if(pn+nn+2>sizeof(path))return GH_DISC_BOUNDS;
        memcpy(path,prefix,pn);if(pn)path[pn++]='/';memcpy(path+pn,name,nn+1);
        err=e[0]==1?walk(d,val,path,depth+1):add_entry(d,path,val);
        if(err)return err;
    }
}
void gh_disc_close(gh_disc *d) {
    size_t i;if(!d)return;
    if(d->file)fclose(d->file);
    for(i=0;i<d->count;i++)free((void*)d->entries[i].path);
    free(d->entries);free(d->afs);free(d->fst);free(d->visited);free(d);
}
gh_disc_error gh_disc_open(const char *path,gh_disc **out) {
    gh_disc *d;
    unsigned char pvd[2048],head[8],*root=NULL;
    uint64_t root_off=0,fst_off=0;
    uint32_t root_size=0;
    size_t pos,i;
    int64_t total;
    gh_disc_error err=GH_DISC_FORMAT;
    if(!out)return GH_DISC_ARGUMENT;
    *out=NULL;
    if(!path || !*path)return GH_DISC_ARGUMENT;
    d=calloc(1,sizeof(*d));if(!d)return GH_DISC_MEMORY;
#ifdef _WIN32
    {
        int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,path,-1,NULL,0);
        wchar_t *wide=n>0?malloc((size_t)n*sizeof(*wide)):NULL;
        if(!wide){err=n>0?GH_DISC_MEMORY:GH_DISC_ARGUMENT;goto fail;}
        MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,path,-1,wide,n);
        d->file=_wfopen(wide,L"rb");free(wide);
    }
#else
    d->file=fopen(path,"rb");
#endif
    if(!d->file){err=GH_DISC_IO;goto fail;}
    if(SEEK64(d->file,0,SEEK_END) || (total=TELL64(d->file))<0){err=GH_DISC_IO;goto fail;}
    d->size=(uint64_t)total;
    for(i=16;i<80;i++) {
        err=read_at(d,i*2048,pvd,sizeof(pvd));if(err)goto fail;
        if(pvd[0]==1 && !memcmp(pvd+1,"CD001",5))break;
    }
    err=GH_DISC_FORMAT;
    if(i==80 || pvd[128]!=0 || pvd[129]!=8 || pvd[130]!=8 || pvd[131]!=0)goto fail;
    if(pvd[156]<34)goto fail;
    root_off=(uint64_t)le32(pvd+158)*2048;root_size=le32(pvd+166);
    if(le32(pvd+158)!=be32(pvd+162) || root_size!=be32(pvd+170) || root_size>32*1024*1024)goto fail;
    root=malloc(root_size);if(!root){err=GH_DISC_MEMORY;goto fail;}
    err=read_at(d,root_off,root,root_size);if(err)goto fail;
    for(pos=0;pos<root_size;) {
        unsigned n=root[pos],nl;
        const unsigned char *r=root+pos;
        uint32_t lba,len;
        char name[256];char *semi;
        if(!n){pos=(pos/2048+1)*2048;continue;}
        err=GH_DISC_FORMAT;
        if(n<34 || !fits(pos,n,root_size) || n>2048-pos%2048)goto fail;
        nl=r[32];if(nl>n-33)goto fail;
        lba=le32(r+2);len=le32(r+10);
        if(lba!=be32(r+6)||len!=be32(r+14))goto fail;
        if(!fits((uint64_t)lba*2048,len,d->size)){err=GH_DISC_BOUNDS;goto fail;}
        if(!(r[25]&2)) {
            memcpy(name,r+33,nl);name[nl]=0;semi=strchr(name,';');if(semi)*semi=0;
            if(same_path(name,"_DATA.AFS") || same_path(name,"GODHAND.FST") || same_path(name,"SLUS_215.03")) {
                if(r[25]&0x80)goto fail;
                if(same_path(name,"_DATA.AFS")) {
                    if(d->afs_base)goto fail;
                    d->afs_base=(uint64_t)lba*2048;d->afs_size=len;
                }else if(same_path(name,"GODHAND.FST")) {
                    if(fst_off)goto fail;fst_off=(uint64_t)lba*2048;d->fst_size=len;
                }else {
                    if(d->boot_offset)goto fail;
                    d->boot_offset=(uint64_t)lba*2048;d->boot_size=len;
                }
            }
        }
        pos+=n;
    }
    free(root);root=NULL;err=GH_DISC_FORMAT;
    if(!d->afs_base || !fst_off || d->fst_size<16 || d->fst_size>4*1024*1024)goto fail;
    err=read_at(d,d->afs_base,head,8);if(err)goto fail;
    err=GH_DISC_FORMAT;
    if(memcmp(head,"AFS\0",4) || !(d->slots=le32(head+4)) || d->slots>100000)goto fail;
    if(!fits(0,8+(uint64_t)d->slots*8,d->afs_size)){err=GH_DISC_BOUNDS;goto fail;}
    d->afs=malloc(8+(size_t)d->slots*8);d->fst=malloc(d->fst_size);
    if(!d->afs||!d->fst){err=GH_DISC_MEMORY;goto fail;}
    err=read_at(d,d->afs_base,d->afs,8+(size_t)d->slots*8);if(err)goto fail;
    for(i=0;i<d->slots;i++) {
        uint32_t off=le32(d->afs+8+i*8),len=le32(d->afs+12+i*8);
        size_t j;
        if(!fits(off,len,d->afs_size) || (len && off<8+d->slots*8)){err=GH_DISC_BOUNDS;goto fail;}
        for(j=0;len && j<i;j++) {
            uint32_t other=le32(d->afs+8+j*8),other_len=le32(d->afs+12+j*8);
            if(other_len && (uint64_t)off<(uint64_t)other+other_len &&
               (uint64_t)other<(uint64_t)off+len){err=GH_DISC_FORMAT;goto fail;}
        }
    }
    err=read_at(d,fst_off,d->fst,d->fst_size);if(err)goto fail;
    err=GH_DISC_FORMAT;
    if(memcmp(d->fst,"FST\0",4)||le32(d->fst+4)!=0x3f800000)goto fail;
    d->string_start=le32(d->fst+8);d->entry_start=le32(d->fst+12);
    if(d->string_start<16 || d->string_start>=d->entry_start || d->entry_start>d->fst_size)goto fail;
    d->visited=calloc((d->fst_size-d->entry_start)/12+1,1);
    if(!d->visited){err=GH_DISC_MEMORY;goto fail;}
    err=walk(d,0,"",0);if(err)goto fail;
    *out=d;return GH_DISC_OK;
fail:
    free(root);gh_disc_close(d);return err;
}
size_t gh_disc_count(const gh_disc *d){return d?d->count:0;}
uint64_t gh_disc_boot_elf_size(const gh_disc *d){return d?d->boot_size:0;}
gh_disc_error gh_disc_read_boot_elf(gh_disc *d,uint64_t offset,void *buffer,size_t bytes) {
    if(!d || (!buffer && bytes))return GH_DISC_ARGUMENT;
    if(!d->boot_offset)return GH_DISC_NOT_FOUND;
    if(!fits(offset,bytes,d->boot_size))return GH_DISC_BOUNDS;
    return bytes?read_at(d,d->boot_offset+offset,buffer,bytes):GH_DISC_OK;
}

static gh_disc_error iso_regular_file(gh_disc*d,const char*path,uint64_t*out_off,uint64_t*out_size){
    unsigned char pvd[2048];if(!d||!out_off||!out_size)return GH_DISC_ARGUMENT;
    if(!safe_path(path))return GH_DISC_UNSAFE_PATH;
    gh_disc_error err=read_at(d,16*2048,pvd,sizeof(pvd));if(err)return err;
    if(pvd[0]!=1||memcmp(pvd+1,"CD001",5)||pvd[6]!=1||pvd[156]<34)return GH_DISC_FORMAT;
    uint64_t off=(uint64_t)le32(pvd+158)*2048;uint32_t bytes=le32(pvd+166);
    if(le32(pvd+158)!=be32(pvd+162)||bytes!=be32(pvd+170))return GH_DISC_FORMAT;
    const char*part=path;unsigned depth=0;
    for(;;){
        const char*end=part;while(*end&&*end!='/'&&*end!='\\')end++;size_t length=(size_t)(end-part);
        if(length>255||++depth>32)return GH_DISC_BOUNDS;
        if(!bytes||bytes>32*1024*1024||!fits(off,bytes,d->size))return GH_DISC_BOUNDS;
        unsigned char*dir=malloc(bytes);if(!dir)return GH_DISC_MEMORY;err=read_at(d,off,dir,bytes);if(err){free(dir);return err;}
        int found=0;uint64_t next_off=0;uint32_t next_size=0;unsigned flags=0;
        for(size_t pos=0;pos<bytes;){unsigned n=dir[pos];if(!n){pos=(pos/2048+1)*2048;continue;}const unsigned char*r=dir+pos;
            if(n<34||!fits(pos,n,bytes)||n>2048-pos%2048||r[32]>n-33){err=GH_DISC_FORMAT;break;}
            uint32_t lba=le32(r+2),size=le32(r+10);if(lba!=be32(r+6)||size!=be32(r+14)){err=GH_DISC_FORMAT;break;}
            if(!fits((uint64_t)lba*2048,size,d->size)){err=GH_DISC_BOUNDS;break;}
            unsigned name_size=r[32];if(name_size&&r[33]>1){for(unsigned j=0;j<name_size;j++)if(r[33+j]==';'){name_size=j;break;}
                if(name_size==length){size_t j;for(j=0;j<length&&canon(r[33+j])==canon((unsigned char)part[j]);j++){}
                    if(j==length){if(found){err=GH_DISC_FORMAT;break;}found=1;next_off=(uint64_t)lba*2048;next_size=size;flags=r[25];}}
            }pos+=n;
        }
        free(dir);if(err)return err;if(!found)return GH_DISC_NOT_FOUND;if(flags&0x80)return GH_DISC_FORMAT;
        if(!*end){if(flags&2)return GH_DISC_NOT_FOUND;*out_off=next_off;*out_size=next_size;return GH_DISC_OK;}
        if(!(flags&2))return GH_DISC_NOT_FOUND;off=next_off;bytes=next_size;part=end+1;
    }
}
gh_disc_error gh_disc_iso_file_size(gh_disc*d,const char*path,uint64_t*size){uint64_t off,n;if(!size)return GH_DISC_ARGUMENT;gh_disc_error e=iso_regular_file(d,path,&off,&n);if(!e)*size=n;return e;}
gh_disc_error gh_disc_read_iso_file(gh_disc*d,const char*path,uint64_t offset,void*buffer,size_t bytes){if(!buffer&&bytes)return GH_DISC_ARGUMENT;uint64_t off,n;gh_disc_error e=iso_regular_file(d,path,&off,&n);if(e)return e;if(!fits(offset,bytes,n))return GH_DISC_BOUNDS;return bytes?read_at(d,off+offset,buffer,bytes):GH_DISC_OK;}
gh_disc_error gh_disc_entry_at(const gh_disc *d,size_t i,gh_disc_entry *out) {
    if(!d||!out)return GH_DISC_ARGUMENT;
    if(i>=d->count)return GH_DISC_BOUNDS;
    *out=d->entries[i];return GH_DISC_OK;
}
gh_disc_error gh_disc_find(const gh_disc *d,const char *path,size_t *index) {
    size_t i;if(!d||!index)return GH_DISC_ARGUMENT;
    if(!safe_path(path))return GH_DISC_UNSAFE_PATH;
    for(i=0;i<d->count;i++)if(same_path(path,d->entries[i].path)){*index=i;return GH_DISC_OK;}
    return GH_DISC_NOT_FOUND;
}
gh_disc_error gh_disc_read(gh_disc *d,size_t i,uint64_t off,void *buffer,size_t n) {
    if(!d||(!buffer&&n))return GH_DISC_ARGUMENT;
    if(i>=d->count || !fits(off,n,d->entries[i].size))return GH_DISC_BOUNDS;
    if(!n)return GH_DISC_OK;
    return read_at(d,d->entries[i].iso_offset+off,buffer,n);
}
const char *gh_disc_error_string(gh_disc_error e) {
    static const char *const names[]={"success","invalid argument","file I/O failure","unsupported or malformed disc format","offset or index out of bounds","resource not found","allocation failed","unsafe resource path"};
    return (unsigned)e<sizeof(names)/sizeof(names[0])?names[e]:"unknown disc error";
}
gh_disc_error gh_disc_read_blocks(gh_disc *d,size_t i,uint64_t block_offset,void *buffer,size_t block_count) {
    gh_disc_entry *entry;
    uint64_t blocks,rounded,start;
    size_t j;
    if(!d || (!buffer && block_count))return GH_DISC_ARGUMENT;
    if(i>=d->count)return GH_DISC_BOUNDS;
    entry=&d->entries[i];
    blocks=(entry->size+2047)/2048;
    if(!fits(block_offset,block_count,blocks) || block_count>SIZE_MAX/2048)return GH_DISC_BOUNDS;
    if(!block_count)return GH_DISC_OK;
    rounded=blocks*2048;start=entry->iso_offset-d->afs_base;
    if(entry->iso_offset%2048 || !fits(start,rounded,d->afs_size) || !fits(entry->iso_offset,rounded,d->size))return GH_DISC_BOUNDS;
    for(j=0;j<d->slots;++j) {
        uint32_t other=le32(d->afs+8+j*8),length=le32(d->afs+12+j*8);
        if(j!=entry->afs_index && length && other>=start && (uint64_t)other<start+rounded)return GH_DISC_BOUNDS;
    }
    return read_at(d,entry->iso_offset+block_offset*2048,buffer,block_count*2048);
}

/* A real separately owned reader for an ISO region. Windows ReOpenFile binds
 * the existing file object (no path race) and OVERLAPPED offsets avoid shared
 * CRT/kernel positions. POSIX dup+pread retains the inode without moving it. */
struct gh_disc_file {
    uint64_t offset,size;
#ifdef _WIN32
    HANDLE file,event;
#else
    int fd;
#endif
};
void gh_disc_file_close(gh_disc_file **owner) {
    if(!owner||!*owner)return;
    gh_disc_file *f=*owner;*owner=NULL;
#ifdef _WIN32
    if(f->event)CloseHandle(f->event);
    if(f->file!=INVALID_HANDLE_VALUE)CloseHandle(f->file);
#else
    if(f->fd>=0)close(f->fd);
#endif
    free(f);
}
uint64_t gh_disc_file_size(const gh_disc_file *f){return f?f->size:0;}
gh_disc_error gh_disc_file_open_root(gh_disc *d,const char *path,gh_disc_file **out){
    if(!out)return GH_DISC_ARGUMENT;*out=NULL;
    uint64_t off,size;
    gh_disc_error error=iso_regular_file(d,path,&off,&size);if(error)return error;
    gh_disc_file *f=calloc(1,sizeof(*f));if(!f)return GH_DISC_MEMORY;
    f->offset=off;f->size=size;
#ifdef _WIN32
    f->file=INVALID_HANDLE_VALUE;
    HANDLE parent=(HANDLE)_get_osfhandle(_fileno(d->file));
    BY_HANDLE_FILE_INFORMATION before,after;
    if(parent==INVALID_HANDLE_VALUE||GetFileType(parent)!=FILE_TYPE_DISK||
       !GetFileInformationByHandle(parent,&before))goto failed;
    f->file=ReOpenFile(parent,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
                       FILE_FLAG_OVERLAPPED|FILE_FLAG_RANDOM_ACCESS);
    if(f->file==INVALID_HANDLE_VALUE||!GetFileInformationByHandle(f->file,&after)||
       before.dwVolumeSerialNumber!=after.dwVolumeSerialNumber||
       before.nFileIndexHigh!=after.nFileIndexHigh||before.nFileIndexLow!=after.nFileIndexLow||
       before.nFileSizeHigh!=after.nFileSizeHigh||before.nFileSizeLow!=after.nFileSizeLow)goto failed;
    f->event=CreateEventW(NULL,TRUE,FALSE,NULL);if(!f->event)goto failed;
#else
    f->fd=-1;
    struct stat before,after;
    int parent=fileno(d->file);
    if(fstat(parent,&before)||!S_ISREG(before.st_mode))goto failed;
    f->fd=dup(parent);
    if(f->fd<0||fstat(f->fd,&after)||before.st_dev!=after.st_dev||before.st_ino!=after.st_ino||
       before.st_size!=after.st_size)goto failed;
#endif
    *out=f;return GH_DISC_OK;
failed:
    gh_disc_file_close(&f);return GH_DISC_IO;
}
gh_disc_error gh_disc_file_read(gh_disc_file *f,uint64_t off,void *buffer,size_t bytes){
    if(!f||(!buffer&&bytes))return GH_DISC_ARGUMENT;
    if(!fits(off,bytes,f->size)||f->offset>INT64_MAX||off>INT64_MAX-f->offset)return GH_DISC_BOUNDS;
    unsigned char *target=buffer;uint64_t position=f->offset+off;
    while(bytes){
#ifdef _WIN32
        DWORD count=bytes>0x40000000u?0x40000000u:(DWORD)bytes,got=0;
        OVERLAPPED operation={0};operation.Offset=(DWORD)position;
        operation.OffsetHigh=(DWORD)(position>>32);operation.hEvent=f->event;
        if(!ResetEvent(f->event))return GH_DISC_IO;
        if(!ReadFile(f->file,target,count,&got,&operation)){
            if(GetLastError()!=ERROR_IO_PENDING||!GetOverlappedResult(f->file,&operation,&got,TRUE))return GH_DISC_IO;
        }
        if(got!=count)return GH_DISC_IO;
#else
        size_t count=bytes>0x40000000u?0x40000000u:bytes;
        ssize_t got=pread(f->fd,target,count,(off_t)position);
        if(got<0||(size_t)got!=count)return GH_DISC_IO;
#endif
        position+=count;target+=count;bytes-=count;
    }
    return GH_DISC_OK;
}

gh_disc_error gh_disc_check_fixed_media(const gh_disc *d){
    if(!d||!d->file)return GH_DISC_ARGUMENT;
#ifdef _WIN32
    HANDLE file=(HANDLE)_get_osfhandle(_fileno(d->file));BY_HANDLE_FILE_INFORMATION info;
    if(file==INVALID_HANDLE_VALUE||GetFileType(file)!=FILE_TYPE_DISK||
       !GetFileInformationByHandle(file,&info))return GH_DISC_IO;
    uint64_t size=((uint64_t)info.nFileSizeHigh<<32)|info.nFileSizeLow;
#else
    struct stat info;if(fstat(fileno(d->file),&info)||!S_ISREG(info.st_mode)||info.st_size<0)return GH_DISC_IO;
    uint64_t size=(uint64_t)info.st_size;
#endif
    return size==d->size?GH_DISC_OK:GH_DISC_IO;
}

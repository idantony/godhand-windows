#include "../../src/platform/disc_partition.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static void le(unsigned char *p,uint32_t v){for(unsigned i=0;i<4;i++)p[i]=(unsigned char)(v>>(i*8));}
static uint32_t word(const unsigned char *p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static void dual(unsigned char *p,uint32_t v){le(p,v);for(unsigned i=0;i<4;i++)p[4+i]=(unsigned char)(v>>((3-i)*8));}
static size_t record(unsigned char *p,const char *name,uint32_t lba,uint32_t bytes){
 size_t n=strlen(name),total=33+n+!(n&1);memset(p,0,total);p[0]=(unsigned char)total;
 dual(p+2,lba);dual(p+10,bytes);p[32]=(unsigned char)n;memcpy(p+33,name,n);return total;
}
/* Small authored fixture, not copied disc content. BAD.AFS has an out-of-range
 * pair while the canonical AFS/FST stay valid, so the actual reader must fail. */
static void fixture(const char *path,unsigned marker){
 size_t bytes=40*2048;unsigned char *b=calloc(1,bytes);C(b);
 unsigned char *v=b+16*2048,*root=b+20*2048,*fst=b+21*2048,*afs=b+22*2048,*bad=b+24*2048;
 v[0]=1;memcpy(v+1,"CD001",5);v[6]=1;v[129]=v[130]=8;
 v[156]=34;dual(v+158,20);dual(v+166,2048);
 size_t at=record(root,"_DATA.AFS;1",22,4096);at+=record(root+at,"GODHAND.FST;1",21,44);
 record(root+at,"BAD.AFS;1",24,2048);
 memcpy(fst,"FST\0",4);le(fst+4,0x3f800000);le(fst+8,16);le(fst+12,20);
 fst[16]='x';fst[20]=2;fst[32]=3;
 memcpy(afs,"AFS\0",4);le(afs+4,1);le(afs+8,2048);le(afs+12,4);afs[2048]=(unsigned char)marker;
 memcpy(bad,"AFS\0",4);le(bad+4,1);le(bad+8,2047);le(bad+12,2);
 FILE *f=fopen(path,"wb");C(f&&fwrite(b,1,bytes,f)==bytes&&!fclose(f));free(b);
}
static gh_disc_partition_view view(gh_disc_partition *p){gh_disc_partition_view v;C(gh_disc_partition_snapshot(p,&v));return v;}
static void finish(gh_disc_partition *p){
 gh_disc_partition_state state=GH_PARTITION_LOADING;
 for(unsigned i=0;state==GH_PARTITION_LOADING&&i<16;i++)C(gh_disc_partition_poll(p,0,&state)==GH_DISC_OK);
 C(state==GH_PARTITION_READY&&!view(p).reader_open);
}
int main(int argc,char **argv){
 C(argc==3);gh_disc *d=NULL;gh_disc_file *a=NULL,*b=NULL;gh_disc_partition *p=NULL,*other=NULL;
 uint8_t expected[2048],actual[2048],directory[11568];uint64_t offset,size;gh_disc_partition_state state;
 C(gh_disc_open(argv[2],&d)==GH_DISC_OK);
 C(gh_disc_file_open_root(d,"_DATA.AFS",&a)==GH_DISC_OK);
 C(gh_disc_file_open_root(d,"_DATA.AFS",&b)==GH_DISC_OK);
 for(unsigned i=0;i<6;i++){
  uint64_t pos=(uint64_t)i*2048;
  C(gh_disc_read_iso_file(d,"_DATA.AFS",pos,expected,sizeof(expected))==GH_DISC_OK);
  C(gh_disc_file_read(a,pos,actual,sizeof(actual))==GH_DISC_OK&&!memcmp(actual,expected,sizeof(actual)));
  C(gh_disc_file_read(b,pos,actual,71)==GH_DISC_OK&&!memcmp(actual,expected,71));
 }
 gh_disc_file_close(&a);gh_disc_file_close(&a);
 C(gh_disc_read_iso_file(d,"_DATA.AFS",0,expected,sizeof(expected))==GH_DISC_OK);
 C(gh_disc_file_read(b,0,actual,sizeof(actual))==GH_DISC_OK&&!memcmp(actual,expected,sizeof(actual)));
 C(gh_disc_file_read(b,gh_disc_file_size(b),actual,1)==GH_DISC_BOUNDS);
 C(gh_disc_file_read(b,UINT64_MAX,actual,1)==GH_DISC_BOUNDS);
 C(gh_disc_file_read(b,0,NULL,1)==GH_DISC_ARGUMENT);
 C(gh_disc_read_iso_file(d,"_DATA.AFS",0,directory,sizeof(directory))==GH_DISC_OK);
 C(gh_disc_partition_create(&p)==GH_DISC_OK&&gh_disc_partition_create(&other)==GH_DISC_OK);
 gh_disc_partition_token token,old;
 C(gh_disc_partition_request(p,d,0,"_DATA.AFS",&token)==GH_DISC_OK);
 C(view(p).state==GH_PARTITION_LOADING&&view(p).reader_open&&view(p).bytes_read==0);
 C(gh_disc_partition_member(p,token,0,&offset,&size)==GH_DISC_NOT_FOUND);
 C(gh_disc_partition_request(p,d,1,"_DATA.AFS",&old)==GH_DISC_ARGUMENT);
 C(gh_disc_partition_poll(p,1,&state)==GH_DISC_ARGUMENT&&view(p).polls==0);
 gh_disc_close(d);d=NULL; /* Both bounded handles survive the parent. */
 C(gh_disc_file_read(b,0,actual,sizeof(actual))==GH_DISC_OK&&!memcmp(actual,expected,sizeof(actual)));
 gh_disc_file_close(&b);finish(p);
 for(unsigned i=0;i<1445;i++){
  C(gh_disc_partition_member(p,token,i,&offset,&size)==GH_DISC_OK);
  C(offset==word(directory+8+i*8)&&size==word(directory+12+i*8));
 }
 C(view(p).members==1445&&view(p).polls==6&&view(p).bytes_read==11568);
 C(gh_disc_partition_member(p,token,1221,&offset,&size)==GH_DISC_OK&&size==1720);
 printf("DISC_PARTITION_REAL {\"members\":%u,\"polls\":%u,\"bytes_read\":%llu,\"member1221_offset\":%llu,\"member1221_bytes\":%llu,\"reader_closed\":true}\n",
  view(p).members,view(p).polls,(unsigned long long)view(p).bytes_read,(unsigned long long)offset,(unsigned long long)size);
 C(gh_disc_partition_member(other,token,0,&offset,&size)==GH_DISC_ARGUMENT);
 C(gh_disc_partition_member(p,token,1445,&offset,&size)==GH_DISC_BOUNDS);
 old=token;C(gh_disc_open(argv[2],&d)==GH_DISC_OK);
 C(gh_disc_partition_request(p,d,0,"_DATA.AFS",&token)==GH_DISC_OK);
 C(token.generation!=old.generation&&gh_disc_partition_member(p,old,0,&offset,&size)==GH_DISC_ARGUMENT);
 finish(p);
 C(gh_disc_file_open_root(d,"_DATA.AFS",&a)==GH_DISC_OK);
 C(gh_disc_partition_member(p,token,1221,&offset,&size)==GH_DISC_OK);
 C(gh_disc_file_read(a,offset,actual,4)==GH_DISC_OK&&!memcmp(actual,"SNR2",4));gh_disc_file_close(&a);
 gh_disc_partition_release(p);uint64_t generation=view(p).generation;
 gh_disc_partition_release(p);C(view(p).generation==generation);
 C(gh_disc_partition_member(p,token,0,&offset,&size)==GH_DISC_ARGUMENT);
 C(gh_disc_partition_request(p,d,0,"GODHAND.FST",&token)==GH_DISC_OK);
 C(gh_disc_partition_poll(p,0,&state)==GH_DISC_FORMAT&&state==GH_PARTITION_FAILED&&!view(p).reader_open);
 C(gh_disc_partition_poll(p,0,&state)==GH_DISC_FORMAT); /* Stable failure, no unconditional ready. */
 C(gh_disc_partition_request(p,d,0,"missing.afs",&token)==GH_DISC_NOT_FOUND&&!view(p).reader_open);
 C(gh_disc_partition_request(p,d,256,"_DATA.AFS",&token)==GH_DISC_ARGUMENT);
 gh_disc_close(d);d=NULL;
 char path[4096],moved[4096];C(snprintf(path,sizeof(path),"%s/disc-partition-fixture.iso",argv[1])>0);
 C(snprintf(moved,sizeof(moved),"%s/disc-partition-fixture-old.iso",argv[1])>0);
 remove(moved);fixture(path,0x51);C(gh_disc_open(path,&d)==GH_DISC_OK);
 C(gh_disc_partition_request(p,d,0,"BAD.AFS",&token)==GH_DISC_OK);
 C(gh_disc_partition_poll(p,0,&state)==GH_DISC_BOUNDS&&state==GH_PARTITION_FAILED&&!view(p).reader_open);
 C(gh_disc_file_open_root(d,"_DATA.AFS",&a)==GH_DISC_OK);gh_disc_close(d);d=NULL;
 C(!rename(path,moved));fixture(path,0xa7); /* Same path now names different bytes. */
 C(gh_disc_file_read(a,2048,actual,1)==GH_DISC_OK&&actual[0]==0x51);gh_disc_file_close(&a);
 C(gh_disc_open(path,&d)==GH_DISC_OK&&gh_disc_file_open_root(d,"_DATA.AFS",&a)==GH_DISC_OK);
 C(gh_disc_file_read(a,2048,actual,1)==GH_DISC_OK&&actual[0]==0xa7);
 gh_disc_file_close(&a);C(gh_disc_read_iso_file(d,"_DATA.AFS",2048,actual,1)==GH_DISC_OK&&actual[0]==0xa7);
 C(gh_disc_partition_request(p,d,0,"_DATA.AFS",&token)==GH_DISC_OK);gh_disc_partition_release(p);
 C(!view(p).reader_open&&view(p).state==GH_PARTITION_IDLE);
 C(gh_disc_partition_request(p,d,0,"_DATA.AFS",&token)==GH_DISC_OK);
 gh_disc_close(d);d=NULL;
 gh_disc *media=NULL;C(gh_disc_open(path,&media)==GH_DISC_OK&&gh_disc_check_fixed_media(media)==GH_DISC_OK);
 FILE *truncated=fopen(path,"wb");C(truncated&&!fclose(truncated));
 C(gh_disc_check_fixed_media(media)==GH_DISC_IO);gh_disc_close(media);
 C(gh_disc_partition_poll(p,0,&state)==GH_DISC_IO&&state==GH_PARTITION_FAILED&&!view(p).reader_open);
 gh_disc_close(d);gh_disc_partition_destroy(&p);gh_disc_partition_destroy(&p);gh_disc_partition_destroy(&other);
 C(!p&&!other);puts("disc partition: PASS (real ISO, interleaved readers, independent close, pathname replacement, lifecycle/errors)");return 0;
}

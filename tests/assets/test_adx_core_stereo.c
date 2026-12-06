#include "adx.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d: %s\n",__LINE__,#x);return 1;}}while(0)
static uint32_t le32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
int main(int argc,char**argv)
{
 C(argc==2||argc==4);gh_disc*disc=NULL;size_t afs;uint8_t dir[24];gh_adx_key key;
 C(!gh_disc_open(argv[1],&disc)&&!gh_disc_find(disc,"se/core.afs",&afs));
 C(!gh_disc_read(disc,afs,0,dir,sizeof(dir))&&!memcmp(dir,"AFS\0",4));
 size_t elfn=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(elfn);C(elf);
 C(!gh_disc_read_boot_elf(disc,0,elf,elfn)&&!gh_adx_key_from_elf(elf,elfn,&key));free(elf);
 const uint32_t bytes[]={80734,141322},frames[]={71689,125551},rates[]={24000,48000};
 /* Independently decoded vgmstream r2168 complete PCM16LE hashes, not host-generated expectations. */
 const uint64_t expected[]={UINT64_C(0xc2099acb3874ece7),UINT64_C(0xa118f50d4921c1b6)};
 for(unsigned i=0;i<2;i++){
  C(le32(dir+12+i*8)==bytes[i]);uint8_t*src=malloc(bytes[i]);C(src);
  C(!gh_disc_read(disc,afs,le32(dir+8+i*8),src,bytes[i]));gh_adx_decoder*d=NULL;
  C(gh_adx_open(src,40+((frames[i]+31u)/32u)*36u-1,&key,&d)==GH_ADX_BOUNDS&&!d);
  gh_adx_key bad=key;bad.start^=0x2000;C(gh_adx_open(src,bytes[i],&bad,&d)==GH_ADX_KEY&&!d);
  uint8_t rate[4];memcpy(rate,src+8,4);src[8]=0;src[9]=0;src[10]=0x7d;src[11]=0; /* 32000 remains unknown. */
  C(gh_adx_open(src,bytes[i],&key,&d)==GH_ADX_UNSUPPORTED&&!d);memcpy(src+8,rate,4);
  if(!i){src[7]=1;C(gh_adx_open(src,bytes[i],&key,&d)==GH_ADX_UNSUPPORTED&&!d);src[7]=2;}
  C(!gh_adx_open(src,bytes[i],&key,&d));gh_adx_info info;C(!gh_adx_inspect(d,&info));
  C(info.channels==2&&info.sample_rate==rates[i]&&info.sample_count==frames[i]&&info.data_offset==40&&!info.loop_enabled);
  int16_t*pcm=malloc((size_t)frames[i]*4);C(pcm);size_t n;
  for(size_t at=0;at<frames[i];){size_t take=1+at%1031;if(take>frames[i]-at)take=frames[i]-at;
   C(!gh_adx_decode(d,pcm+at*2,take,&n)&&n==take);at+=n;}
  C(!gh_adx_decode(d,pcm,1,&n)&&!n);uint64_t hash=UINT64_C(14695981039346656037);
  for(size_t j=0;j<(size_t)frames[i]*4;j++){hash^=((uint8_t*)pcm)[j];hash*=UINT64_C(1099511628211);}C(hash==expected[i]);
  int16_t seek[130];C(!gh_adx_seek(d,31)&&!gh_adx_decode(d,seek,65,&n)&&n==65&&!memcmp(seek,pcm+62,sizeof(seek)));
  C(!gh_adx_seek(d,frames[i]-1)&&!gh_adx_decode(d,seek,1,&n)&&n==1&&!memcmp(seek,pcm+(frames[i]-1)*2,4));
  int16_t untouched=123;C(gh_adx_decode_mono(d,&untouched,1,&n)==GH_ADX_UNSUPPORTED&&!n&&untouched==123);
  if(argc==4){FILE*f=fopen(argv[2+i],"rb");uint8_t h[12];C(f&&fread(h,1,12,f)==12&&!memcmp(h,"RIFF",4)&&!memcmp(h+8,"WAVE",4));
   for(;;){uint8_t ch[8];C(fread(ch,1,8,f)==8);uint32_t count=le32(ch+4);if(!memcmp(ch,"data",4)){C(count==frames[i]*4);break;}C(!_fseeki64(f,(int64_t)count+(count&1),SEEK_CUR));}
   for(size_t at=0;at<frames[i];){size_t take=frames[i]-at;if(take>65)take=65;C(fread(seek,4,take,f)==take&&!memcmp(seek,pcm+at*2,take*4));at+=take;}C(!fclose(f));}
  printf("PASS actual CORE AFS member%u stereo ADX %uHz/%uframes/%ubytes coefficient%d/%d fullPCM FNV%016llx; independent vgmstream, partial reads/seek/tail/bad-key/truncation/rate-domain\n",i,rates[i],frames[i],bytes[i],info.coefficient[0],info.coefficient[1],(unsigned long long)hash);
  gh_adx_close(d);free(pcm);free(src);
 }
 gh_disc_close(disc);return 0;
}

#include "../../src/assets/tm3.h"
#include "../../src/core/game_stage.h"
#include "../../src/core/game_enemy_model.h"
#include "../../src/platform/disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static unsigned bit(size_t a,unsigned n){return (unsigned)(a>>n)&1u;}
static unsigned char*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));unsigned char*b=malloc((size_t)e.size);C(b&&!gh_disc_read(d,i,0,b,(size_t)e.size));*n=(size_t)e.size;return b;}
/* Independent transfer-forward / sample-inverse oracle. Production directly
 * combines the opposite transformations and never constructs this VRAM view. */
static void oracle(const gh_tm3_picture*p,unsigned char*out){
 size_t pixels=(size_t)p->width*p->height;unsigned char*vram=calloc(pixels/2,1),*seen=calloc(pixels,1);C(vram&&seen);
 unsigned pitch=p->width/128;
 if(p->transfer_kind==6){unsigned uw=p->width/2,uh=p->height/4;
  for(unsigned y=0;y<uh;y++)for(unsigned x=0;x<uw;x++){
   unsigned bx=(x%64)/8,by=(y%32)/8,cx=x%8,cy=y%8;
   unsigned block=bx%2+2*(by%2)+4*((bx/2)%2)+8*(by/2)+16*(bx/4);
   unsigned column=cx%2+2*(cy%2)+4*((cx/2)%2)+8*(cx/4)+16*((cy/2)%2)+32*(cy/4);
   size_t a=(((size_t)(y/32)*pitch+x/64)*2048+block*64+column)*4;C(a+4<=pixels/2);memcpy(vram+a,p->image+((size_t)y*uw+x)*4,4);
  }
  for(size_t a=0;a<pixels;a++){
   unsigned x=bit(a,3)|(bit(a,5)<<1)|((bit(a,6)^bit(a,0)^bit(a,7))<<2)|(bit(a,1)<<3)|(bit(a,2)<<4)|(bit(a,10)<<5)|(bit(a,12)<<6);
   unsigned y=bit(a,4)|(bit(a,0)<<1)|(bit(a,7)<<2)|(bit(a,8)<<3)|(bit(a,9)<<4)|(bit(a,11)<<5)|(bit(a,13)<<6);
   x+=(unsigned)((a/16384)%pitch)*128;y+=(unsigned)((a/16384)/pitch)*128;C(x<p->width&&y<p->height&&!seen[(size_t)y*p->width+x]);seen[(size_t)y*p->width+x]=1;
   unsigned index=vram[a/2]>>((a&1)*4)&15;memcpy(out+((size_t)y*p->width+x)*4,p->clut+index*4,4);
  }
 }else for(size_t i=0;i<pixels;i++){unsigned index=p->image[i/2]>>(i%2?4:0)&15;memcpy(out+i*4,p->clut+index*4,4);}
 free(seen);free(vram);
}
static void verify_event_texture(const uint8_t *raw,size_t bytes,gh_stage_textures *manager){
 gh_bundle el0d;
 gh_bundle_entry texture;
 gh_tm3_bundle tm3;
 gh_tm3_picture picture;
 C(!gh_bundle_open(raw,bytes,&el0d)&&!gh_bundle_find(&el0d,"TM3",0,&texture));
 C(!gh_tm3_open(texture.bytes,texture.size,&tm3)&&tm3.count==1&&!gh_tm3_member(&tm3,0,&picture));
 C(picture.width==128&&picture.height==128&&picture.transfer_kind==6&&((picture.tex0>>20)&63)==19);
 C(picture.image_bytes==16384&&picture.clut_bytes==1024);
 uint8_t *expected=malloc(65536),*seen=calloc(16384,1);
 C(expected&&seen);
 /* Invert the physical byte addresses independently of the forward decoder. */
 for(size_t address=0;address<16384;address++){
  unsigned x=bit(address,2)|(bit(address,4)<<1)|((bit(address,5)^bit(address,0)^bit(address,6))<<2)|
   (bit(address,1)<<3)|(bit(address,8)<<4)|(bit(address,10)<<5)|(bit(address,12)<<6);
  unsigned y=bit(address,3)|(bit(address,0)<<1)|(bit(address,6)<<2)|(bit(address,7)<<3)|
   (bit(address,9)<<4)|(bit(address,11)<<5)|(bit(address,13)<<6);
  size_t word=address/4;
  unsigned upload_x=bit(word,0)|(bit(word,2)<<1)|(bit(word,3)<<2)|(bit(word,6)<<3)|(bit(word,8)<<4)|(bit(word,10)<<5);
  unsigned upload_y=bit(word,1)|(bit(word,4)<<1)|(bit(word,5)<<2)|(bit(word,7)<<3)|(bit(word,9)<<4)|(bit(word,11)<<5);
  C(x<128&&y<128&&upload_x<64&&upload_y<64&&!seen[y*128+x]);
  seen[y*128+x]=1;
  unsigned index=picture.image[(upload_y*64+upload_x)*4+address%4];
  unsigned palette=index%8+16*((index/8)%2)+8*((index/16)%2)+32*(index/32);
  memcpy(expected+(y*128+x)*4,picture.clut+palette*4,4);
 }
 const gh_stage_material *material,*again;
 C(!gh_stage_tm3_resolve(manager,texture.bytes,texture.size,0,0,&material)&&material->psm==19);
 C(material->rgba_bytes==65536&&!memcmp(material->rgba_gs,expected,65536));
 C(!gh_stage_tm3_resolve(manager,texture.bytes,texture.size,0,0,&again)&&again==material);
 free(seen);free(expected);
}
static void verify_el01_direct(const uint8_t *raw,size_t bytes,gh_stage_textures *manager){
 gh_bundle el01;
 gh_bundle_entry texture;
 gh_tm3_bundle tm3;
 gh_tm3_picture picture;
 C(!gh_bundle_open(raw,bytes,&el01)&&!gh_bundle_find(&el01,"TM3",0,&texture));
 C(!gh_tm3_open(texture.bytes,texture.size,&tm3)&&tm3.count==3&&!gh_tm3_member(&tm3,0,&picture));
 C(picture.width==64&&picture.height==64&&!picture.transfer_kind&&picture.tex0==UINT64_C(0x199308000));
 C(picture.image_bytes==4096&&picture.clut_bytes==1024);
 uint8_t expected[64*64*4];
 unsigned rearranged=0;
 for(size_t i=0;i<4096;i++){
  unsigned index=picture.image[i];
  unsigned palette=index%8+16*((index/8)%2)+8*((index/16)%2)+32*(index/32);
  rearranged+=palette!=index;
  memcpy(expected+i*4,picture.clut+palette*4,4);
 }
 C(rearranged);
 const gh_stage_material *material,*again;
 C(!gh_stage_tm3_resolve(manager,texture.bytes,texture.size,0,1,&material));
 C(material->source==picture.source&&material->cache_pool==1&&material->psm==19&&
   material->rgba_bytes==sizeof(expected)&&!memcmp(material->rgba_gs,expected,sizeof(expected)));
 C(!gh_stage_tm3_resolve(manager,texture.bytes,texture.size,0,1,&again)&&again==material);
}
static void verify_el10_wide(const uint8_t *raw,size_t bytes,gh_stage_textures *manager){
 gh_bundle el10;
 gh_bundle_entry texture;
 gh_tm3_bundle tm3;
 gh_tm3_picture picture;
 C(!gh_bundle_open(raw,bytes,&el10)&&!gh_bundle_find(&el10,"TM3",0,&texture));
 C(!gh_tm3_open(texture.bytes,texture.size,&tm3)&&tm3.count==8&&!gh_tm3_member(&tm3,0,&picture));
 C(picture.width==512&&picture.height==256&&picture.transfer_kind==6&&
   picture.tex0==UINT64_C(0x225420000)&&picture.image_bytes==65536&&picture.clut_bytes==64);
 const size_t pixels=(size_t)picture.width*picture.height, rgba_bytes=pixels*4;
 uint8_t *expected=malloc(rgba_bytes);
 C(expected);
 oracle(&picture,expected);
 const gh_stage_material *material,*again;
 C(!gh_stage_tm3_resolve(manager,texture.bytes,texture.size,0,2,&material));
 C(material->source==picture.source&&material->cache_pool==2&&material->psm==20&&
   material->rgba_bytes==rgba_bytes&&!memcmp(material->rgba_gs,expected,rgba_bytes));
 C(!gh_stage_tm3_cached(manager,texture.bytes,texture.size,0,2,&again)&&again==material);
 C(gh_tm3_rgba_gs(&picture,expected,rgba_bytes-1)==GH_TM3_CAPACITY);
 free(expected);
 puts("PASS EV04 EL10 actual 512x256 PSMT4 direct native RGBA vs independent CT32 transfer oracle");
}
static void verify_r302_square(gh_disc*d){
 size_t bytes;
 uint8_t *raw=load(d,"st3/r302.dat",&bytes);
 gh_bundle room,scp;gh_bundle_entry entry;gh_tm3_bundle tm3;gh_tm3_picture picture;
 C(!gh_bundle_open(raw,bytes,&room)&&!gh_bundle_find(&room,"SCP",0,&entry));
 C(!gh_bundle_open(entry.bytes,entry.size,&scp)&&!gh_bundle_find(&scp,"TM3",0,&entry));
 C(!gh_tm3_open(entry.bytes,entry.size,&tm3)&&tm3.count==17&&!gh_tm3_member(&tm3,0,&picture));
 C(picture.width==512&&picture.height==512&&picture.transfer_kind==6&&
   picture.tex0==UINT64_C(0x265420000)&&picture.image_bytes==131072&&picture.clut_bytes==64);
 const size_t rgba_bytes=(size_t)picture.width*picture.height*4;
 uint8_t *expected=malloc(rgba_bytes);C(expected);oracle(&picture,expected);
 gh_stage_textures *manager;const gh_stage_material *material,*again;
 C(!gh_stage_textures_create(&manager)&&!gh_stage_tm3_resolve(manager,entry.bytes,entry.size,0,3,&material));
 C(material->cache_pool==0&&material->psm==20&&material->rgba_bytes==rgba_bytes&&
   !memcmp(material->rgba_gs,expected,rgba_bytes));
 C(!gh_stage_tm3_cached(manager,entry.bytes,entry.size,0,3,&again)&&again==material);
 C(gh_tm3_rgba_gs(&picture,expected,rgba_bytes-1)==GH_TM3_CAPACITY);
 gh_stage_textures_destroy(manager);free(expected);free(raw);
 puts("PASS R302 SCP actual 512x512 PSMT4 vs independent CT32 transfer oracle, mode3 pool0");
}
/* qa11633 reaches 151398 with a valid EM02 occurrence2 TM3 after
 * 1024 distinct native material identities. Use those actual 15 authored
 * members, preserving outstanding views across growth and range retirement. */
static void verify_native_cache_growth(const char *iso,gh_stage_textures *manager)
{
 gh_disc *disc=NULL;C(!gh_disc_open(iso,&disc));size_t size=0;uint8_t *em02=load(disc,"em/em02.dat",&size);gh_disc_close(disc);gh_bundle_entry texture;
 C(!gh_enemy_bundle_find(em02,size,"TM3",2,&texture)&&texture.size==89216);
 gh_tm3_bundle tm3;C(!gh_tm3_open(texture.bytes,texture.size,&tm3)&&tm3.count==15);
 enum {copies=70,members=15,total=copies*members};
 uint8_t *arena=malloc(copies*texture.size);const gh_stage_material **views=calloc(total,sizeof(*views));C(arena&&views);
 gh_stage_texture_cursor before,after;C(!gh_stage_texture_cursor_get(manager,&before));uint64_t last=0;
 for(unsigned copy=0;copy<copies;copy++){
  uint8_t *bytes=arena+copy*texture.size;memcpy(bytes,texture.bytes,texture.size);
  for(unsigned member=0;member<members;member++){
   const unsigned index=copy*members+member;const gh_stage_material *material=NULL;
   const gh_stage_status status=gh_stage_tm3_resolve(manager,bytes,texture.size,member,1,&material);
   if(status)fprintf(stderr,"native TM3 growth index%u member%u status%u\n",index,member,status);
   C(!status&&material&&material->cache_pool==1&&material->cache_id>last);last=material->cache_id;views[index]=material;
  }
 }
 C(total>1024);const gh_stage_material *same=NULL;
 for(unsigned index=0;index<total;index++)C(!gh_stage_tm3_cached(manager,arena+(index/members)*texture.size,texture.size,index%members,1,&same)&&same==views[index]);
 gh_tm3_picture picture;C(!gh_tm3_member(&tm3,3,&picture));size_t bytes=(size_t)picture.width*picture.height*4;
 uint8_t *pixels=malloc(bytes);C(pixels&&!gh_tm3_rgba_gs(&picture,pixels,bytes));
 C(views[3]->rgba_bytes==bytes&&!memcmp(views[3]->rgba_gs,pixels,bytes)&&!memcmp(views[total-members+3]->rgba_gs,pixels,bytes));
 const gh_stage_material *pool0=NULL,*pool2=NULL;
 C(!gh_stage_tm3_resolve(manager,arena,texture.size,3,0,&pool0)&&pool0!=views[3]&&pool0->cache_pool==0&&pool0->cache_id>last);last=pool0->cache_id;
 C(!gh_stage_tm3_resolve(manager,arena,texture.size,3,3,&same)&&same==pool0);
 C(!gh_stage_tm3_resolve(manager,arena,texture.size,3,2,&pool2)&&pool2!=pool0&&pool2!=views[3]&&pool2->cache_pool==2&&pool2->cache_id>last);last=pool2->cache_id;
 C(!gh_stage_texture_forget_source_range(manager,arena,(copies/2)*texture.size));
 C(gh_stage_tm3_cached(manager,arena,texture.size,3,1,&same)==GH_STAGE_UNAVAILABLE&&!same);
 C(gh_stage_tm3_cached(manager,arena,texture.size,3,0,&same)==GH_STAGE_UNAVAILABLE&&!same);
 C(gh_stage_tm3_cached(manager,arena,texture.size,3,2,&same)==GH_STAGE_UNAVAILABLE&&!same);
 C(!gh_stage_tm3_cached(manager,arena+(copies-1)*texture.size,texture.size,3,1,&same)&&same==views[total-members+3]&&!memcmp(same->rgba_gs,pixels,bytes));
 C(!gh_stage_tm3_resolve(manager,arena,texture.size,3,1,&same)&&same->cache_id>last&&!memcmp(same->rgba_gs,pixels,bytes));
 C(!gh_stage_texture_forget_source_range(manager,arena,copies*texture.size));
 C(gh_stage_tm3_cached(manager,arena+(copies-1)*texture.size,texture.size,3,1,&same)==GH_STAGE_UNAVAILABLE&&!same);
 C(!gh_stage_texture_cursor_get(manager,&after)&&!memcmp(&before,&after,sizeof(before)));
 free(pixels);free(views);free(arena);free(em02);puts("PASS real EM02 TM3 1050 stable views + pools0/2, same-source hits, selective source retirement/reload, no cursor reset");
}
static void check_casino_direct8(gh_disc *disc)
{
  size_t bytes;
  unsigned char *file = load(disc, "st0/r000.dat", &bytes);
  gh_bundle room, scp;
  gh_bundle_entry entry;
  gh_tm3_bundle bundle;
  gh_tm3_picture picture;
  C(!gh_bundle_open(file, bytes, &room) && !gh_bundle_find(&room, "SCP", 0, &entry));
  C(!gh_bundle_open(entry.bytes, entry.size, &scp) && !gh_bundle_find(&scp, "TM3", 0, &entry));
  C(entry.size == 472896 && !gh_tm3_open(entry.bytes, entry.size, &bundle));
  C(bundle.count == 67 && !gh_tm3_member(&bundle, 32, &picture));
  C(picture.transfer_kind == 0 && picture.width == 64 && picture.height == 128);
  C(picture.image_bytes == 8192 && picture.clut_bytes == 1024);
  unsigned char rgba[8192 * 4];
  C(gh_tm3_rgba_gs(&picture, rgba, sizeof(rgba) - 1) == GH_TM3_CAPACITY);
  C(!gh_tm3_rgba_gs(&picture, rgba, sizeof(rgba)));
  /* Direct transfer preserves row order. CSM1 swaps bits 3 and 4. */
  for (size_t i = 0; i < 8192; i++) {
    unsigned p = picture.image[i];
    unsigned slot = (p & 0xe7u) | ((p & 8u) << 1) | ((p & 16u) >> 1);
    C(!memcmp(rgba + 4 * i, picture.clut + 4 * slot, 4));
  }
  free(file);
}

static void check_em6b_direct4(gh_disc *disc)
{
 size_t bytes;
 unsigned char *file=load(disc,"em/em6b.dat",&bytes);
 gh_bundle_entry entry;
 C(!gh_enemy_bundle_find(file,bytes,"TM3",0,&entry));
 gh_tm3_bundle bundle;
 gh_tm3_picture picture;
 C(!gh_tm3_open(entry.bytes,entry.size,&bundle)&&bundle.count==6);
 C(!gh_tm3_member(&bundle,5,&picture)&&picture.width==64&&picture.height==128);
 C(!picture.transfer_kind&&picture.image_bytes==4096&&picture.clut_bytes==64);
 unsigned char rgba[64*128*4];
 C(gh_tm3_rgba_gs(&picture,rgba,sizeof(rgba)-1)==GH_TM3_CAPACITY);
 C(!gh_tm3_rgba_gs(&picture,rgba,sizeof(rgba)));
 for(size_t i=0;i<picture.image_bytes;i++){
  const unsigned byte=picture.image[i];
  C(!memcmp(rgba+8*i,picture.clut+(byte&15)*4,4));
  C(!memcmp(rgba+8*i+4,picture.clut+(byte>>4)*4,4));
 }
 free(file);
}
int main(int argc, char **argv)
{
  C(argc == 2);
  gh_disc *d;
  C(!gh_disc_open(argv[1], &d));
  check_em6b_direct4(d);
  check_casino_direct8(d);
  size_t room_bytes, core_bytes, el0d_bytes, el01_bytes;
  unsigned char *raw = load(d, "st1/r100.dat", &room_bytes), *core = load(d, "etc/core.dat", &core_bytes),
                *el0d = load(d, "el/el0d.dat", &el0d_bytes);
  unsigned char *el01 = load(d, "el/el01.dat", &el01_bytes);
  size_t el10_bytes;
  unsigned char *el10 = load(d, "el/el10.dat", &el10_bytes);
  verify_r302_square(d);
  gh_disc_close(d);
  gh_bundle room, scp;
  gh_bundle_entry entry;
  C(!gh_bundle_open(raw, room_bytes, &room) && !gh_bundle_find(&room, "SCP", 0, &entry) &&
    !gh_bundle_open(entry.bytes, entry.size, &scp) && !gh_bundle_find(&scp, "TM3", 0, &entry));
  gh_tm3_bundle tm3;
  C(!gh_tm3_open(entry.bytes, entry.size, &tm3) && tm3.count == 69);
  unsigned normal = 0, fast = 0;
  size_t pixels = 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 69; i++) {
    gh_tm3_picture p;
    C(!gh_tm3_member(&tm3, i, &p));
    size_t bytes = (size_t)p.width * p.height * 4;
    unsigned char *rgba = malloc(bytes), *expected = malloc(bytes);
    C(rgba && expected && !gh_tm3_rgba_gs(&p, rgba, bytes));
    oracle(&p, expected);
    C(!memcmp(rgba, expected, bytes));
    for (size_t j = 0; j < bytes; j++)
      hash = (hash ^ rgba[j]) * UINT64_C(1099511628211);
    pixels += bytes / 4;
    if (p.transfer_kind == 6)
      fast++;
    else
      normal++;
    C(gh_tm3_rgba_gs(&p, rgba, bytes - 1) == GH_TM3_CAPACITY);
    free(expected);
    free(rgba);
  }
  C(normal == 45 && fast == 24);
  gh_tm3_picture p;
  C(!gh_tm3_member(&tm3, 37, &p) && p.width == 32 && p.height == 32 && p.image_bytes == 512 &&
    p.tex0 == UINT64_C(0x155408000));
  unsigned char indices[512], palette[64] = {0}, rgba[4096];
  memset(indices, 0x21, sizeof(indices));
  palette[4] = 1;
  palette[5] = 2;
  palette[6] = 3;
  palette[7] = 129;
  palette[8] = 4;
  palette[9] = 5;
  palette[10] = 6;
  palette[11] = 128;
  gh_tm3_picture known = p;
  known.image = indices;
  known.clut = palette;
  C(!gh_tm3_rgba_gs(&known, rgba, sizeof(rgba)) && !memcmp(rgba, palette + 4, 4) &&
    !memcmp(rgba + 4, palette + 8, 4));
  C(gh_tm3_member(&tm3, 69, &p) == GH_TM3_BOUNDS);
  unsigned char *flag = (unsigned char *)tm3.bytes + 5;
  unsigned char saved = *flag;
  *flag = 0xff;
  gh_tm3_bundle bad;
  C(gh_tm3_open(tm3.bytes, tm3.size, &bad) == GH_TM3_BOUNDS);
  *flag = saved;
  gh_stage_textures *manager;
  C(!gh_stage_textures_create(&manager) && !gh_stage_core_textures(manager, core, core_bytes));
  gh_stage_texture_cursor before, after;
  gh_stage_channel global;
  uint32_t pixel_before, pixel_after;
  C(!gh_stage_texture_cursor_get(manager, &before) && !gh_stage_texture_channel(manager, 0, &global) &&
    !gh_stage_vram_ct32(manager, global.base, 1, 0, 0, &pixel_before));
  verify_native_cache_growth(argv[1], manager);
  verify_event_texture(el0d, el0d_bytes, manager);
  verify_el01_direct(el01, el01_bytes, manager);
  verify_el10_wide(el10, el10_bytes, manager);
  const gh_stage_material *a, *b, *c;
  C(!gh_stage_tm3_resolve(manager, tm3.bytes, tm3.size, 37, 1, &a) && a->width == 32 && a->height == 32 &&
    a->record_mode == 1 && a->cache_pool == 1);
  C(!gh_stage_tm3_resolve(manager, tm3.bytes, tm3.size, 37, 1, &b) && a == b);
  C(!gh_stage_tm3_resolve(manager, tm3.bytes, tm3.size, 37, 3, &c) && c != a && c->cache_pool == 0 &&
    c->cache_id > a->cache_id);
  C(!gh_stage_tm3_resolve(manager, tm3.bytes, tm3.size, 37, 0, &b) && b == c);
  uint64_t last = c->cache_id;
  unsigned char *copy = malloc(tm3.size);
  C(copy);
  memcpy(copy, tm3.bytes, tm3.size);
  const gh_stage_material *outside;
  C(!gh_stage_tm3_resolve(manager, copy, tm3.size, 37, 1, &outside));
  uint64_t outside_id = outside->cache_id;
  last = outside_id;
  C(gh_stage_texture_forget_source_range(manager, (void *)(UINTPTR_MAX - 2), 8) == GH_STAGE_BOUNDS);
  C(!gh_stage_texture_forget_source_range(manager, tm3.bytes, tm3.size));
  C(!gh_stage_texture_cursor_get(manager, &after) && !memcmp(&before, &after, sizeof(before)) &&
    !gh_stage_texture_channel(manager, 0, &global) &&
    !gh_stage_vram_ct32(manager, global.base, 1, 0, 0, &pixel_after) && pixel_before == pixel_after);
  C(!gh_stage_tm3_resolve(manager, copy, tm3.size, 37, 1, &b) && b == outside && b->cache_id == outside_id);
  C(!gh_stage_tm3_resolve(manager, tm3.bytes, tm3.size, 37, 1, &a) && a->cache_id > last);
  C(gh_stage_tm3_resolve(manager, tm3.bytes, tm3.size, 37, 4, &b) == GH_STAGE_UNSUPPORTED && !b);
  C(!gh_stage_texture_forget_source_range(manager, core, core_bytes) &&
    gh_stage_texture_channel(manager, 0, &global) == GH_STAGE_UNAVAILABLE);
  C(!gh_stage_texture_cursor_get(manager, &after) && !memcmp(&before, &after, sizeof(before)));
  gh_stage_textures_destroy(manager);
  free(copy);
  free(el10);
  free(el01);
  free(el0d);
  free(core);
  free(raw);
  printf(
      "PASS actualR100TM3 69 materials(%u direct/%u CT32-fast),%zu pixels independenttransfer/sampleinverse RGBA-GS hash%016llx; EL0D fast PSMT8 16384 pixels and EL01 direct PSMT8 4096 pixels; rawalpha129 retained, modecacheidentity/rangeforget/coreVRAM/lifecycle\n",
      normal, fast, pixels, (unsigned long long)hash);
  return 0;
}

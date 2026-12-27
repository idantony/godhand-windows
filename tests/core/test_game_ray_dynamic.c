#include "game_ray_dynamic.h"
#include "game_scene_dynamic_geometry.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t w(const void*p){uint32_t n;memcpy(&n,p,4);return n;}
static uint32_t bits(float f){uint32_t n;memcpy(&n,&f,4);return n;}
static void setup(gh_scene_ray_state*q,float x,float y,float z,float X,float Y,float Z){memset(q,0,sizeof(*q));float a[]={x,y,z},b[]={X,Y,Z};float distance=0;for(unsigned k=0;k<3;k++){q->frome0[k]=bits(a[k]);q->tof0[k]=bits(b[k]);q->directiond0[k]=bits(b[k]-a[k]);q->bounds_min90[k]=bits(a[k]<b[k]?a[k]:b[k]);q->bounds_maxa0[k]=bits(a[k]>b[k]?a[k]:b[k]);distance+=(b[k]-a[k])*(b[k]-a[k]);q->hit_position120[k]=0x42c60000;}q->distance188=bits(distance);q->mask174=1;}
int main(int argc,char**argv){C(argc==2);FILE*f=fopen(argv[1],"rb");C(f&&!fseek(f,0,SEEK_END));long n=ftell(f);C(n>52&&!fseek(f,0,SEEK_SET));uint8_t*elf=malloc((size_t)n);C(elf&&fread(elf,1,(size_t)n,f)==(size_t)n);fclose(f);const uint8_t*attr=NULL;uint32_t ph=w(elf+28);for(unsigned i=0;i<(elf[44]|(unsigned)elf[45]<<8);i++){const uint8_t*p=elf+ph+i*(elf[42]|(unsigned)elf[43]<<8);uint32_t base=w(p+8),off=w(p+4),size=w(p+16);if(w(p)==1&&base<=0x429290&&(uint64_t)0x429290+96<=(uint64_t)base+size){C((uint64_t)off+size<=(uint64_t)n);attr=elf+off+0x429290-base;}}C(attr);gh_dynamic_corner_tables corners={0};C(!gh_dynamic_corners_from_elf(&corners,elf,(size_t)n)&&!gh_dynamic_corners_initialize_00133670(&corners,1,0xffff));
 gh_game_scene_tables tables={0};gh_heap*heap;C(!gh_heap_create(1600,&heap));gh_scene_dynamic_owner owner={0};C(!gh_scene_dynamic_bind(&owner,&tables,heap));uint8_t raw[0x8f0]={0};gh_title_player_view actor;C(!gh_game_object_construct_002a7338(raw,sizeof(raw),&actor));memset(raw+0x80,0,64);for(unsigned k=0;k<4;k++){uint32_t one=0x3f800000;memcpy(raw+0x80+k*20,&one,4);}float zero[]={0,0,0},size[]={2,2,2};struct gh_scene_dynamic_box*box;int original;C(!gh_scene_dynamic_box_create_0012ead8(&owner,&actor,raw+0x80,zero,zero,size,attr,&box,&original));uint32_t pc;gh_scene_ray_request request={0};setup(&tables.ray,-3,0,0,3,0,0);C(gh_scene_ray_dynamic_00130700(&owner,&request,&pc)==GH_RAY_UNSUPPORTED&&pc==0x12dcb8);C(!gh_scene_dynamic_box_update_0012dcb8(&owner,box,&corners,GH_STATIC_BINARY32_REFERENCE,&pc));
 /* A second constructor has defined zero bounds and vertices, but no geometry
    update yet. Original AABB/attribute rejection must not demand that update.
    A surviving face at an inclusive boundary still reports the real frontier. */
 struct gh_scene_dynamic_box*unready;C(!gh_scene_dynamic_box_create_0012ead8(&owner,&actor,raw+0x80,zero,zero,size,attr,&unready,&original));
 gh_scene_dynamic_box_view unready_view;C(!gh_scene_dynamic_box_view_at(&owner,unready,&unready_view)&&!unready_view.world_ready);
 uint8_t*unready_copy=malloc(unready_view.size);C(unready_copy);memcpy(unready_copy,unready_view.bytes,unready_view.size);
 int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned m=0;m<4;m++){
  C(!fesetround(FE_TONEAREST));
  for(unsigned axis=0;axis<3;axis++)for(unsigned side=0;side<2;side++){
   float a[3]={-3,-3,-3},z[3]={3,3,3};if(side)a[axis]=1;else z[axis]=-1;
   setup(&tables.ray,a[0],a[1],a[2],z[0],z[1],z[2]);
   C(!fesetround(modes[m]));feclearexcept(FE_ALL_EXCEPT);feraiseexcept(FE_INVALID);int exceptions=fetestexcept(FE_ALL_EXCEPT);
   C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc)&&!pc&&fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==exceptions);
   C(!fesetround(FE_TONEAREST));
  }
  setup(&tables.ray,-3,0,0,3,0,0);tables.ray.mask174=0;C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc)&&!pc&&!tables.ray.hit_kind180);
  setup(&tables.ray,-3,0,0,3,0,0);tables.ray.flags178=UINT32_MAX;C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc)&&!pc&&!tables.ray.hit_kind180);
  setup(&tables.ray,-3,0,0,0,0,0);C(gh_scene_ray_dynamic_00130700(&owner,&request,&pc)==GH_RAY_UNSUPPORTED&&pc==0x12dcb8);
  C(!memcmp(unready_copy,unready_view.bytes,unready_view.size));
 }
 free(unready_copy);C(!gh_scene_dynamic_box_abort(&owner,unready));
 const void*ids[2]={0};uint32_t count=99;gh_ray_dynamic_reports dynamic={ids,2,&count};gh_scene_ray_report reports[8]={0};for(unsigned m=0;m<4;m++){C(!fesetround(FE_TONEAREST));setup(&tables.ray,-3,0,0,3,0,0);request.dynamic_reports=&dynamic;request.native_reports=reports;request.report_limit=8;tables.ray.report_limit140=8;tables.ray.reports18c=reports;C(!fesetround(modes[m]));feclearexcept(FE_ALL_EXCEPT);feraiseexcept(FE_INVALID);int exceptions=fetestexcept(FE_ALL_EXCEPT);int status=gh_scene_ray_dynamic_00130700(&owner,&request,&pc);C(!status&&!pc&&tables.ray.hit_kind180&&tables.ray.hit_position120[0]==bits(-1)&&tables.ray.hit_normal130[0]==bits(-1)&&count==1&&ids[0]==raw&&tables.ray.triangle17c==1&&reports[0].triangle_index==UINT16_MAX&&reports[0].attribute_bytes==16&&fegetround()==modes[m]&&fetestexcept(FE_ALL_EXCEPT)==exceptions);}
 C(!fesetround(FE_TONEAREST));setup(&tables.ray,-3,0,0,-1,0,0);C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc)&&tables.ray.hit_kind180&&tables.ray.hit_position120[0]==0x42c60000);setup(&tables.ray,-3,0,0,3,0,0);tables.ray.mask174=0;C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc)&&!tables.ray.hit_kind180&&count==0);setup(&tables.ray,-3,0,0,3,0,0);tables.ray.flags178=UINT32_MAX;C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc)&&!tables.ray.hit_kind180);
 setup(&tables.ray,-3,0,0,3,0,0);tables.ray.reports18c=reports;tables.ray.report_limit140=1;request.native_reports=NULL;C(gh_scene_ray_dynamic_00130700(&owner,&request,&pc)==GH_RAY_UNSUPPORTED&&pc==0x130700);request.native_reports=reports;setup(&tables.ray,-3,0,0,3,0,0);tables.ray.mode181=1;tables.ray.reports18c=reports;request.report_limit=0;C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc)&&tables.ray.tof0[0]==bits(-1)&&count==1);request.report_limit=8;
 /* Original top/bottom table has same winding: upward ray has no frontface. */
 setup(&tables.ray,0,-3,0,0,3,0);tables.ray.mask174=6;C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc)&&!tables.ray.hit_kind180);setup(&tables.ray,0,3,0,0,-3,0);tables.ray.mask174=6;C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc)&&tables.ray.hit_kind180&&tables.ray.hit_position120[1]==bits(1));
 /* Same actor attached to two boxes deduplicates output allocation identity. */
 struct gh_scene_dynamic_box*second;float offset[]={4,0,0};C(!gh_scene_dynamic_box_create_0012ead8(&owner,&actor,raw+0x80,offset,zero,size,attr,&second,&original));setup(&tables.ray,-3,0,0,7,0,0);C(gh_scene_ray_dynamic_00130700(&owner,&request,&pc)==GH_RAY_UNSUPPORTED&&pc==0x12dcb8);C(!gh_scene_dynamic_box_update_0012dcb8(&owner,second,&corners,GH_STATIC_BINARY32_REFERENCE,&pc));setup(&tables.ray,-3,0,0,7,0,0);tables.ray.reports18c=reports;tables.ray.report_limit140=8;C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc)&&count==1&&tables.ray.triangle17c==2&&tables.ray.hit_position120[0]==bits(-1)&&reports[0].attributes!=reports[1].attributes);setup(&tables.ray,-3,0,0,7,0,0);tables.ray.reports18c=reports;tables.ray.report_limit140=1;C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc)&&tables.ray.triangle17c==1&&!tables.ray.report_limit140);
 /* 1307A8 uses one attribute at A8, the quad's own C0 array and the
  * original 41D630 winding. The ray misses both boxes at x=8. */
 struct gh_scene_dynamic_box *quad;
 float offset_quad[] = {8, 0, 0};
 uint8_t qa[16] = {0, 0, 0, 0x80, 0x40};
 C(!gh_scene_dynamic_quad_create_0012e990(&owner, &actor, raw + 0x80, offset_quad, zero, 2, 2, qa, &quad,
                                          &original) &&
   original);
 setup(&tables.ray, 0, 0, 3, 0, 0, -3);
 tables.ray.mask174 = 0;
 C(!gh_scene_ray_dynamic_00130700(&owner, &request, &pc) && !tables.ray.hit_kind180);
 tables.ray.mask174 = 0x8000;
 C(gh_scene_ray_dynamic_00130700(&owner, &request, &pc) == GH_RAY_UNSUPPORTED && pc == 0x12d1a8);
 C(!gh_scene_dynamic_quad_update_0012d1a8(&owner, quad, &corners, GH_STATIC_BINARY32_REFERENCE, &pc));
 gh_scene_dynamic_box_view qview;
 C(!gh_scene_dynamic_box_view_at(&owner, quad, &qview));
 setup(&tables.ray, 8, 0, 3, 8, 0, -3);
 tables.ray.mask174 = 0x8000;
 tables.ray.flags178 = 0x40;
 C(!gh_scene_ray_dynamic_00130700(&owner, &request, &pc) && !tables.ray.hit_kind180);
 setup(&tables.ray, 8, 0, -3, 8, 0, 3);
 tables.ray.mask174 = 0x8000;
 C(!gh_scene_ray_dynamic_00130700(&owner, &request, &pc) && !tables.ray.hit_kind180);
 for (unsigned mode = 0; mode < 2; mode++) {
   setup(&tables.ray, 8, 0, 3, 8, 0, -3);
   tables.ray.mask174 = 0x8000;
   tables.ray.mode181 = (uint8_t)mode;
   tables.ray.reports18c = reports;
   tables.ray.report_limit140 = 1;
   C(!gh_scene_ray_dynamic_00130700(&owner, &request, &pc) && tables.ray.hit_kind180);
   C(tables.ray.hit_position120[0] == bits(8) && tables.ray.hit_position120[2] == bits(0));
   C(tables.ray.hit_normal130[2] == bits(1) && tables.ray.distance188 == bits(9));
   C(tables.ray.tof0[2] == bits(mode ? 0 : -3) && count == 1 && ids[0] == raw);
   C(tables.ray.triangle17c == 1 && reports[0].attributes == qview.bytes + 0xa8 &&
     reports[0].attribute_bytes == 16);
 }
 /* Unknown active kind never silently misses, inactive original gate can skip. */
 gh_scene_dynamic_box_view view;C(!gh_scene_dynamic_box_view_at(&owner,second,&view));uint32_t saved=w(view.bytes+4),unknown=1;memcpy(view.bytes+4,&unknown,4);setup(&tables.ray,2,0,0,7,0,0);C(gh_scene_ray_dynamic_00130700(&owner,&request,&pc)==GH_RAY_UNSUPPORTED&&pc==0x130700);uint32_t inactive=4;memcpy(view.bytes+8,&inactive,4);C(!gh_scene_ray_dynamic_00130700(&owner,&request,&pc));memcpy(view.bytes+4,&saved,4);inactive=5;memcpy(view.bytes+8,&inactive,4);gh_scene_dynamic_owner copied=owner;C(gh_scene_ray_dynamic_00130700(&copied,&request,&pc)==GH_RAY_UNSUPPORTED&&pc==0x130700);owner.update_active=1;C(gh_scene_ray_dynamic_00130700(&owner,&request,&pc)==GH_RAY_UNSUPPORTED&&pc==0x12e840);gh_scene_dynamic_cancel_update(&owner);C(!gh_scene_dynamic_release(&owner)&&!gh_heap_destroy(heap));free(elf);puts("PASS actual ELF corners/door attributes +130700 positive/mask/flags/backface/strict-endpoint/report/identity/segmented/foreign/update/FEnv");return 0;}

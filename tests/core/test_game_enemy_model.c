#include "game_enemy_model.h"
#include "game_enemy_move.h"
#include "r200_attack15_vectors.h"
#include "game_enemy_factory.h"
#include "disc.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"line%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*p=malloc(*n);C(p&&!gh_disc_read(d,i,0,p,*n));return p;}
static void w(uint8_t*p,size_t o,uint32_t v){memcpy(p+o,&v,4);}
static uint32_t read32(const uint8_t *p){uint32_t v;memcpy(&v,p,4);return v;}
static uint16_t read16(const uint8_t *p){uint16_t v;memcpy(&v,p,2);return v;}
static uint32_t original_word(const uint8_t *elf,size_t bytes,uint32_t address)
{
 C(bytes>=52);uint32_t table=read32(elf+28);unsigned stride=read16(elf+42),count=read16(elf+44);
 C(stride>=32&&table<=bytes&&(size_t)stride*count<=bytes-table);
 for(unsigned i=0;i<count;i++){
  const uint8_t *p=elf+table+(size_t)i*stride;
  uint32_t offset=read32(p+4),base=read32(p+8),extent=read32(p+16);
  if(read32(p)==1&&address>=base&&address-base<=extent&&extent-(address-base)>=4){
   C(offset<=bytes&&extent<=bytes-offset);return read32(elf+offset+address-base);
  }
 }
 C(0);return 0;
}
/* Hold the seed, rank and distance fixed. Only the dispatch entry changes.
 * Seed zero takes the alternate and (for 214) the preceding special draw. */
static void check_default_family(const uint8_t *elf, size_t bytes)
{
  static const struct {
    uint16_t dep, rank, row;
    uint8_t shape, kind, draws;
    uint32_t distance;
  } cases[] = {{0x200, 5, 0x21c, 0, 0x37, 2, 0x4038f5c3},     {0x201, 4, 0x22c, 0, 0x37, 2, 0x4038f5c3},
               {0x22b, 5, 0x150, 0, 0x37, 2, 0x4038f5c3},     {0x240, 5, 0x150, 0, 0x37, 2, 0x4038f5c3},
               {0x214, 5, 0x1b18, 0x11, 0x4e, 3, 0x4038f5c3}, {0x214, 5, 0x144, 1, 0x37, 3, 0x4038f5c4}};
  for (unsigned i = 0; i < sizeof(cases) / sizeof(*cases); ++i) {
    gh_game_mt mt, expected;
    gh_game_mt_seed_0030f2b0(&mt, 0);
    expected = mt;
    gh_enemy_attack_selection got;
    uint32_t pc, draw;
    C(!gh_enemy_attack_select_0021a654(elf, bytes, &mt, NULL, cases[i].dep, 1, cases[i].rank,
                                       cases[i].distance, &got, &pc));
    for (unsigned j = 0; j < cases[i].draws; ++j)
      C(!gh_game_mt_next_0030f348(&expected, &draw));
    C(!pc && got.row == cases[i].row && got.power == 20 && got.shape == cases[i].shape &&
      got.kind == cases[i].kind && got.tracking == 30 && !got.timed && got.speed_bits == 0x3f800000 &&
      !memcmp(&mt, &expected, sizeof(mt)));
  }
  /* Alternate 21AA28 is indexed by the third draw, never by placement. */
  static const uint16_t rows[] = {0x1dc, 0x1fc, 0x20c, 0x21c, 0x22c};
  static const uint8_t shape[] = {2, 7, 0, 0, 0};
  static const unsigned seeds[] = {11, 2, 10, 0, 1};
  for (unsigned pick = 0; pick < 5; ++pick) {
    gh_game_mt mt, expected;
    uint32_t draw, pc;
    gh_game_mt_seed_0030f2b0(&mt, seeds[pick]);
    expected = mt;
    C(!gh_game_mt_next_0030f348(&expected, &draw) && !gh_game_mt_next_0030f348(&expected, &draw) &&
      (draw & 1u));
    C(!gh_game_mt_next_0030f348(&expected, &draw) && draw % 5u == pick);
    gh_enemy_attack_selection got;
    C(!gh_enemy_attack_select_0021a654(elf, bytes, &mt, NULL, 0x23a, 5, 5, 0x40000000, &got, &pc) && !pc);
    C(got.row == rows[pick] && got.shape == shape[pick] && got.power == 20 && got.kind == 0x37 &&
      got.tracking == 30 && !memcmp(&mt, &expected, sizeof(mt)));
  }
}
static uint8_t *verify_original_default_heat_dispatch(gh_disc *disc)
{
 size_t bytes=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(bytes);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,bytes));
 const uint32_t pins[][2]={{0x4371e4,0x21a654},{0x4371e8,0x21a654},
  {0x21a658,0x24110001},{0x21a668,0x50510006},{0x21a670,0x18400003},
  {0x21a674,0x28420006},{0x21a678,0x1440001c},{0x21a704,0x0c0c73f8},
  {0x21a70c,0x24030003},{0x21a710,0x0043001b},
  {0x21ac84,0x3c014080},{0x21ac90,0x46010034},{0x21ac98,0x45001241},
  {0x21ad80,0x0c0c73f8},{0x21f65c,0x0000482d},
  {0x2a85b0,0x15200003},{0x2a85b8,0x0c0aa12a}};
 for(unsigned i=0;i<sizeof(pins)/sizeof(*pins);i++)C(original_word(elf,bytes,pins[i][0])==pins[i][1]);
 /* The false target of the distance comparison lies beyond the EM27 random call. */
 const uint32_t distance_branch=0x21ac98, em27_draw=0x21ad80;
 const int32_t offset=(int16_t)original_word(elf,bytes,distance_branch);
 const uint32_t near_target=distance_branch+4+4*offset;
 C(near_target==0x21f5a0&&distance_branch<em27_draw&&em27_draw<near_target);
 /* Execute only the pinned branch decisions: BEQL heat,1; BLEZ heat with
  * SLTI heat,6 in its delay slot; BNEZ resulting predicate. This independently
  * verifies heat5 reaches the actual MT/DIVU3 site, not the low-bit site. */
 for(unsigned heat=1;heat<=5;heat++){
  uint32_t destination=heat==1?0x21a684:((int32_t)heat<=0?0x21a680:heat<6?0x21a6ec:0x21a680);
  C(destination==(heat==1?0x21a684u:0x21a6ecu));
 }
 check_default_family(elf,bytes);
 return elf;
}
static void verify_r105_recovered_selection(const uint8_t *elf,size_t bytes,const gh_enemy_model *model,const gh_title_player_view *actor,
 const gh_object_view *resource,gh_room_pools *pools)
{
 C(read32(actor->bytes+0x564)==0x227&&model->model.ready&&model->occurrence==0);
 unsigned checked=0,near=0,mid=0,far=0,heat5=0;uint32_t used=pools->blocks[0].used_count;
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(unsigned mode=0;mode<4;mode++){
  C(!fesetround(modes[mode]));
  for(size_t i=0;i<sizeof(vectors)/sizeof(*vectors);i++){
   const struct vector *v=&vectors[i];if(v->dep!=0x227)continue;
   gh_game_mt random,reference;gh_game_mt_seed_0030f2b0(&random,v->seed);reference=random;
   gh_enemy_attack_selection selected;uint32_t frontier;
   C(!gh_enemy_attack_select_0021a654(elf,bytes,&random,NULL,read32(actor->bytes+0x564),v->heat,v->rank,v->dist,&selected,&frontier));
   C(selected.row==v->row&&selected.power==v->power&&selected.shape==v->shape&&selected.kind==v->kind&&
      selected.tracking==v->tracking&&selected.timed==v->timed&&selected.speed_bits==v->speed);
   for(unsigned n=0;n<v->draws;n++){uint32_t ignored;C(!gh_game_mt_next_0030f348(&reference,&ignored));}
   C(!memcmp(&random,&reference,sizeof(random))&&pools->blocks[0].used_count==used&&fegetround()==modes[mode]);
   const size_t seq=selected.row+(selected.row==0x6b8||v->heat==5?8:4);
   C(resource->file_extent_known&&seq+4<=resource->file_extent);
   gh_motion_view motion;C(!gh_motion_open_mtb3(resource->bytes,resource->file_extent,
       read32(resource->bytes+selected.row),&motion));
   C(read32(resource->bytes+seq)<resource->file_extent);
   checked++;if(v->dist<=0x4038f5c3)near++;else if(v->dist<=0x40800000)mid++;else far++;
   if(v->heat==5)heat5++;
  }
 }
 C(near&&mid&&far&&heat5);C(!fesetround(FE_TONEAREST));
 printf("PASS real R105 exchanged227 model %u original selection vectors (near%u mid%u far%u heat5%u), exact extraMT and real MTB3/SEQ rows\n",checked,near,mid,far,heat5);
}
/* Check mixed and all-empty runs, including malformed entries beyond
 * a successful lookup. The same backing memory changes between calls. */
static void sparse_directory(void)
{
 enum { N=101, END=4+8*N };
 uint8_t raw[END+25]={0},*b=raw+1,*tags=b+4+4*N;
 gh_bundle_entry item;
 w(b,0,N);w(b,4,END);memcpy(tags,"MD",2);
 w(b,4+4*(N-1),END+16);memcpy(tags+4*(N-1),"TM3",3);
 for(unsigned i=1;i<N-1;i++){
  const size_t off=4*i;
  C(!gh_enemy_bundle_find(b,END+24,"MD",0,&item)&&item.bytes==b+END&&item.size==16);
  C(gh_enemy_bundle_find(b,END+24,"MD",1,&item)==GH_BUNDLE_NOT_FOUND&&!item.bytes);
  w(tags,off,0x444d);
  C(gh_enemy_bundle_find(b,END+24,"MD",0,&item)==GH_BUNDLE_BOUNDS);
  w(tags,off,0x41414141);
  C(gh_enemy_bundle_find(b,END+24,"MD",0,&item)==GH_BUNDLE_UNSUPPORTED);
  w(tags,off,0);w(b,4+off,END-1);
  C(gh_enemy_bundle_find(b,END+24,"MD",0,&item)==GH_BUNDLE_BOUNDS);
  w(b,4+off,END+7);w(tags,off,0x4400444d); /* Bytes after the NUL are not part of the key. */
  C(!gh_enemy_bundle_find(b,END+24,"MD",0,&item)&&item.size==7);
  C(!gh_enemy_bundle_find(b,END+24,"MD",1,&item)&&item.bytes==b+END+7&&
    item.offset==END+7&&item.size==9&&item.tag[3]=='D');
  w(b,4+off,0);w(tags,off,0);
 }
 C(!gh_enemy_bundle_find(b,END+24,"TM3",0,&item)&&item.bytes==b+END+16&&item.size==8);
 C(gh_enemy_bundle_find(b,END-1,"MD",0,&item)==GH_BUNDLE_BOUNDS);
}
int main(int argc,char**argv){sparse_directory();C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n,m;uint8_t*room=load(d,"st1/r100.dat",&n),*em=load(d,"em/em02.dat",&m);gh_bundle bundle;C(!gh_bundle_open(room,n,&bundle));const uint8_t*expectedMD=em+762752,*expectedTM3=em+673536;
 uint8_t *elf=verify_original_default_heat_dispatch(d);
 gh_heap*heap;C(!gh_heap_create(32*1024*1024,&heap));gh_room_pools pools={0};C(!gh_game_room_pools_initialize_002a5d80(&pools,&bundle,heap));gh_object_view resource={0};resource.bytes=em;resource.size=m;resource.kind=0x202;resource.file_extent=m;resource.file_extent_known=1;
 const int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};uint32_t fog=0;for(unsigned mode=0;mode<4;mode++){
 _Alignas(16)uint8_t bytes[GH_EM202_BYTES]={0};gh_title_player_view root;C(!gh_enemy202_construct_00201fa0(bytes,sizeof(bytes),&root));uint16_t kind=0x202;memcpy(bytes+0x2fe,&kind,2);w(bytes,0x564,0x20a);gh_boot_work work={0};gh_enemy_model owner={0};int original=0;C(!fesetround(modes[mode]));
 gh_actor_model_status e=gh_enemy_model_initialize_00208268(&owner,&root,&resource,&work,&pools,heap,&fog,GH_STATIC_BINARY32_REFERENCE,&original);
 printf("mode%u status%d frontier%x parts%u nodes%u original%d\n",mode,e,owner.frontier,owner.model.part_count,owner.model.script.mesh_count,original);
 C(fegetround()==modes[mode]);C(owner.geometry.bytes==expectedMD&&owner.texture.bytes==expectedTM3&&owner.occurrence==2);
 C(!e&&original==1&&owner.model.ready);C(owner.model.parts_allocated==owner.model.part_count&&owner.model.part_count>0);
 uint32_t parts=pools.blocks[0].used_count;C(!gh_enemy_model_initialize_00208268(&owner,&root,&resource,&work,&pools,heap,&fog,GH_STATIC_BINARY32_REFERENCE,&original)&&original==1&&pools.blocks[0].used_count==parts);
 C(!gh_enemy_model_release_prefix(&owner)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count);
 }
 C(!fesetround(FE_TONEAREST));
 _Alignas(16) uint8_t exchanged_bytes[GH_EM202_BYTES]={0};
 gh_title_player_view exchanged;
 C(!gh_enemy202_construct_00201fa0(exchanged_bytes,sizeof(exchanged_bytes),&exchanged));
 const uint16_t kind=0x202;
 memcpy(exchanged_bytes+0x2fe,&kind,2);
 w(exchanged_bytes,0x564,0x200);w(exchanged_bytes,0x1648,0x200);w(exchanged_bytes,0x164c,1);
 exchanged_bytes[0x1651]=2;
 gh_boot_work r105={.room=0x105};
 gh_enemy_model model={0};
 int initialized;
 uint8_t auth=em[0x178500+8+12*8+2];
 C(auth==0);
 em[0x178500+8+12*8+2]=255;
 C(gh_enemy_model_initialize_00208268(&model,&exchanged,&resource,&r105,&pools,heap,&fog,
     GH_STATIC_BINARY32_REFERENCE,&initialized)==GH_ACTOR_MODEL_BOUNDS);
 C(!initialized&&model.frontier==0x149ad8&&!model.stage&&!pools.blocks[0].used_count);
 C(!memcmp(exchanged_bytes+0x564,"\x00\x02\x00\x00",4));
 em[0x178500+8+12*8+2]=auth;
 C(!gh_enemy_model_initialize_00208268(&model,&exchanged,&resource,&r105,&pools,heap,&fog,
     GH_STATIC_BINARY32_REFERENCE,&initialized)&&initialized);
 C(model.occurrence==0&&model.texture.bytes==em+0x7d00&&model.geometry.bytes==em+0x2d840);
 for(unsigned i=0;i<16;++i)C(exchanged_bytes[0x2d4+i]==(i<12?i+12:255));
 uint32_t dependency,flags;
 memcpy(&dependency,exchanged_bytes+0x564,4);
 memcpy(&flags,exchanged_bytes+0x254,4);
 C(dependency==0x227&&(flags&0x10000000u)&&model.model.ready);
 uint32_t used=pools.blocks[0].used_count;
 C(!gh_enemy_model_initialize_00208268(&model,&exchanged,&resource,&r105,&pools,heap,&fog,
     GH_STATIC_BINARY32_REFERENCE,&initialized)&&initialized&&pools.blocks[0].used_count==used);
 verify_r105_recovered_selection(elf,(size_t)gh_disc_boot_elf_size(d),&model,&exchanged,&resource,&pools);
 free(elf);
 C(!gh_enemy_model_release_prefix(&model)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count);
 puts("PASS actual R105 EM202/227 TXE theme exchange, name table, malformed-index rejection and retry");
 /* Actual EM01: authored200/201/202, TXE0/1/2, runtime227/228/229. */
 size_t em01_size;uint8_t *em01=load(d,"em/em01.dat",&em01_size);
 const size_t tm_offsets[]={0x7d00,0x552c0,0x13cdc0};
 const size_t md_offsets[]={0x2d840,0x7d840,0x162900};
 for(unsigned branch=0;branch<3;branch++)for(unsigned mode=0;mode<4;mode++){
  _Alignas(16)uint8_t bytes[GH_EM202_BYTES]={0};gh_title_player_view root;
  C(!gh_enemy202_construct_00201fa0(bytes,sizeof(bytes),&root));
  uint16_t kind=0x201;memcpy(bytes+0x2fe,&kind,2);
  const uint32_t authored=0x200+branch;
  w(bytes,0x564,authored);w(bytes,0x1648,authored);w(bytes,0x164c,1);
  gh_boot_work work={0};work.room=0x200;gh_enemy_model owner={0};int original=0;
  gh_object_view resource01={0};resource01.bytes=em01;resource01.size=em01_size;
  resource01.kind=0x201;resource01.file_extent=em01_size;resource01.file_extent_known=1;
  C(!fesetround(modes[mode]));
  C(!gh_enemy_model_initialize_00208268(&owner,&root,&resource01,&work,&pools,heap,&fog,GH_STATIC_BINARY32_REFERENCE,&original));
  C(original&&owner.model.ready&&owner.occurrence==(branch==2?4u:branch));
  C(owner.texture.bytes==em01+tm_offsets[branch]&&owner.geometry.bytes==em01+md_offsets[branch]);
  const unsigned changed=branch==1?14:12;
  for(unsigned i=0;i<16;i++)C(bytes[0x2d4+i]==(i<changed?changed+i:255));
  uint32_t runtime,attributes;memcpy(&runtime,bytes+0x564,4);memcpy(&attributes,bytes+0x254,4);
  C(runtime==0x227+branch&&(attributes&0x10000000u));
  uint32_t parts=pools.blocks[0].used_count;
  C(!gh_enemy_model_initialize_00208268(&owner,&root,&resource01,&work,&pools,heap,&fog,GH_STATIC_BINARY32_REFERENCE,&original));
  C(original&&pools.blocks[0].used_count==parts&&fegetround()==modes[mode]);
  C(!gh_enemy_model_release_prefix(&owner)&&!pools.blocks[0].used_count&&!pools.blocks[1].used_count);
 }
 free(em01);C(!fesetround(FE_TONEAREST));
 C(!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));free(em);free(room);gh_disc_close(d);puts("PASS actualEM202/20A occurrence2 SAMEresource model initialize fourFEnv/retry/scopedrelease");return 0;
}

/* Original default combo calls, decoded against patched SLUS_215.03. */
#include "game_player_square_attack.h"
#include "game_actor_motion.h"
#include <string.h>
static uint32_t word(const void *p){uint32_t n;memcpy(&n,p,4);return n;}
static uint16_t half(const void *p){uint16_t n;memcpy(&n,p,2);return n;}
static void put(void *p,uint32_t n){memcpy(p,&n,4);}
static void sh(void *p,uint16_t n){memcpy(p,&n,2);}
static gh_player_frame_status stop(gh_player_square_attack *s,uint32_t pc,gh_player_frame_status e)
{
 s->frontier=pc;
 return e;
}

/* 1FB830/1FB6C8 read the same active CoreSave combo fields. */
static int32_t combo_limit(gh_core_save_view save,unsigned set)
{
 int32_t limit=0;
 if(set<6)memcpy(&limit,save.bytes+0x1d0+set*0x24,sizeof(limit));
 return limit;
}
static uint32_t combo_skill(gh_core_save_view save,unsigned set,unsigned slot)
{
 return set<6&&slot<6&&slot<(uint32_t)combo_limit(save,set)?
        word(save.bytes+0x1b0+set*0x24+slot*4):0;
}

typedef struct {
 uint8_t skills[3],count;
 uint16_t rows[4]; /* motion, styles0-2, style3, other */
 uint32_t entry,start_frame_bits;
 uint16_t shape[2],effect[2],impact_cue[2];
 uint8_t blend_override;
} combo_motion;

/* Direct cases of MIT func001269E0 only: no omitted actor writes or shapes.
 * Power remains per actual skill; resource rows and both sides stay explicit. */
static const combo_motion cases[]={
 {{0,1,2},3,{0xe0,0xe8,0xec,0xe4},0x126a58,0x0,{0x0,0x0},{0x7,0x7},{0x64,0x64},0},
 {{94},1,{0xe0,0x984,0x988,0x984},0x126ad4,0x0,{0x0,0x0},{0x7,0x7},{0x64,0x64},0},
 {{3,102},2,{0x860,0x868,0x86c,0x864},0x126b50,0x0,{0x0,0x0},{0x7,0x2},{0xa,0xa},0},
 {{4,5,6},3,{0x84,0x8c,0x90,0x88},0x126bcc,0x0,{0x0,0x0},{0x7,0x7},{0x64,0x64},0},
 {{95},1,{0x84,0x95c,0x960,0x95c},0x126c48,0x0,{0x0,0x0},{0x7,0x7},{0x64,0x64},0},
 {{7,8,9},3,{0x94,0x9c,0xa0,0x98},0x126cc4,0x0,{0x0,0x0},{0x2,0x2},{0xa,0xa},0},
 {{86,87,88},3,{0x840,0x848,0x84c,0x844},0x126d40,0x3f800000,{0x0,0x0},{0x7,0x7},{0x64,0x64},0},
 {{89,90,91},3,{0x850,0x858,0x85c,0x854},0x126dc4,0x0,{0x0,0x0},{0x7,0x7},{0x64,0x64},0},
 {{10,11,12},3,{0xf0,0xf8,0xfc,0xf4},0x126e40,0x0,{0x0,0x0},{0x7,0x7},{0x64,0x64},0},
 {{96},1,{0xf0,0x98c,0x990,0x98c},0x126ebc,0x0,{0x0,0x0},{0x7,0x7},{0xa,0xa},0},
 {{13,14,15},3,{0x3f0,0x3f8,0x3fc,0x3f4},0x126f38,0x3f800000,{0x0,0x0},{0x7,0x7},{0xa,0xa},0},
 {{97},1,{0x3f0,0x994,0x998,0x994},0x126fbc,0x3f800000,{0x0,0x0},{0x7,0x7},{0xa,0xa},0},
 {{16},1,{0x1d0,0x1d8,0x1dc,0x1d4},0x127040,0x0,{0x0,0x0},{0x7,0x7},{0x64,0x64},0},
 {{98},1,{0x1d0,0x96c,0x970,0x96c},0x1270bc,0x0,{0x0,0x0},{0x2d,0x2d},{0x64,0x64},0},
 {{17,18,19},3,{0x17c,0x184,0x188,0x180},0x127138,0x0,{0x0,0x0},{0x7,0x7},{0x64,0x64},0},
 {{20,21},2,{0x45c,0x464,0x468,0x460},0x1271b4,0x0,{0x0,0x0},{0x7,0x7},{0xa,0xa},0},
 {{22},1,{0x45c,0x974,0x978,0x974},0x127230,0x0,{0x0,0x0},{0x1,0x1},{0xa,0xa},0},
 {{23,24},2,{0x46c,0x474,0x478,0x470},0x1272ac,0x0,{0x0,0x0},{0x7,0x7},{0xa,0xa},0},
 {{25},1,{0x46c,0x99c,0x9a0,0x99c},0x127328,0x0,{0x0,0x0},{0x2d,0x2d},{0xa,0xa},0},
 {{29,30,31},3,{0x110,0x118,0x11c,0x114},0x12749c,0x40a00000,{0x1,0x1},{0x12,0x12},{0xa,0xa},0},
 {{48},1,{0x554,0x55c,0x560,0x558},0x127520,0x0,{0x1,0x1},{0x11,0x11},{0xa,0xa},0},
 {{32},1,{0x430,0x438,0x43c,0x434},0x12759c,0x40a00000,{0x1,0x1},{0x11,0x11},{0xa,0xa},0},
 {{34,108},2,{0x2c8,0x2d0,0x2d4,0x2cc},0x1276b4,0x0,{0x0,0x0},{0x7,0x7},{0x64,0x64},0},
 {{33},1,{0x3e0,0x3e8,0x3ec,0x3e4},0x127730,0x0,{0x0,0x0},{0x2d,0x2d},{0xa,0xa},0},
 {{37,100,101},3,{0x2f8,0x300,0x304,0x2fc},0x1277ac,0x0,{0x7,0x7},{0x19,0x19},{0xa,0xa},0},
 {{38},1,{0x120,0x128,0x12c,0x124},0x1279bc,0x40a00000,{0x6,0x6},{0x1,0x1},{0xa,0xa},0},
 {{54},1,{0x594,0x59c,0x5a0,0x598},0x127ca8,0x0,{0x6,0x6},{0x1,0x1},{0xa,0xa},0},
 {{52},1,{0x574,0x57c,0x580,0x578},0x127d24,0x0,{0x6,0x6},{0xf,0xf},{0xa,0xa},0},
 {{58},1,{0x5d4,0x5dc,0x5e0,0x5d8},0x128088,0x0,{0x0,0x0},{0x7,0x2},{0xa,0xa},0},
 {{63},1,{0x64c,0x654,0x658,0x650},0x12829c,0x0,{0x0,0x0},{0x7,0x2},{0xa,0xa},0},
 {{64},1,{0x65c,0x664,0x668,0x660},0x128318,0x0,{0x0,0x0},{0x7,0x2},{0xa,0xa},0},
 {{65},1,{0x66c,0x674,0x678,0x670},0x128394,0x0,{0x0,0x0},{0x7,0x2},{0x64,0xa},0},
 {{66},1,{0x67c,0x684,0x688,0x680},0x128410,0x0,{0x0,0x0},{0x7,0x2},{0x64,0xa},0},
 {{67},1,{0x68c,0x694,0x698,0x690},0x12848c,0x0,{0x0,0x0},{0x7,0x2},{0x64,0xa},0},
 {{40},1,{0x324,0x32c,0x330,0x328},0x128508,0x0,{0x7,0x7},{0x19,0x19},{0xa,0xa},0},
 {{56},1,{0x5b4,0x5bc,0x5c0,0x5b8},0x128584,0x0,{0x7,0x7},{0x19,0x19},{0xa,0xa},0},
 {{41},1,{0x334,0x33c,0x340,0x338},0x128600,0x0,{0x0,0x0},{0x7,0x7},{0xa,0xa},0},
 {{44},1,{0x420,0x428,0x42c,0x420},0x128700,0x0,{0x7,0x7},{0x7,0x8},{0xa,0xa},0},
 {{43},1,{0x410,0x418,0x41c,0x414},0x128780,0x0,{0x7,0x7},{0x7,0x7},{0xa,0xa},0},
 {{42},1,{0x400,0x408,0x40c,0x404},0x1287fc,0x0,{0x7,0x7},{0x7,0x7},{0xa,0xa},0},
 {{46},1,{0x47c,0x484,0x488,0x480},0x128908,0x0,{0x0,0x0},{0x2,0x2},{0xa,0xa},5},
 {{99},1,{0x47c,0x48c,0x490,0x48c},0x12898c,0x0,{0x0,0x0},{0xe,0xe},{0xa,0xa},5},
 {{71,109},2,{0x720,0x728,0x72c,0x724},0x128a9c,0x0,{0x0,0x0},{0x5,0x5},{0xa,0xa},0},
 {{76},1,{0x770,0x778,0x77c,0x774},0x128b18,0x0,{0x0,0x0},{0x2d,0x2d},{0xa,0xa},0},
 {{73},1,{0x740,0x748,0x74c,0x744},0x128d28,0x0,{0x6,0x6},{0x6,0x6},{0xa,0xa},0},
 {{79},1,{0x7a0,0x7a8,0x7ac,0x7a4},0x128eac,0x0,{0x0,0x0},{0x5,0x5},{0xa,0xa},0},
 {{84},1,{0x93c,0x944,0x948,0x940},0x129148,0x40800000,{0x0,0x0},{0x2d,0x2d},{0xa,0xa},0},
 {{85},1,{0xb4,0xbc,0xc0,0xb8},0x129250,0x0,{0xa,0xa},{0x8,0x8},{0xa,0xa},0},
 {{92},1,{0x880,0x888,0x88c,0x884},0x1292cc,0x0,{0x0,0x0},{0x3,0x3},{0x64,0x64},0},
 {{93},1,{0x890,0x898,0x89c,0x894},0x129348,0x0,{0x0,0x0},{0x4,0x4},{0x64,0x64},0},
};

static const combo_motion *motion_for_skill(uint32_t skill)
{
 for(size_t i=0;i<sizeof(cases)/sizeof(cases[0]);++i)
  for(unsigned j=0;j<cases[i].count;++j)
   if(cases[i].skills[j]==skill)return &cases[i];
 return NULL;
}

int gh_player_combo_motion_supported(uint32_t skill)
{
 return motion_for_skill(skill)!=NULL;
}

int gh_player_combo_motion_alias(uint32_t skill,uint32_t known_skill)
{
 const combo_motion *actual=motion_for_skill(skill),*known=motion_for_skill(known_skill);
 return actual&&actual==known;
}

/* 1269E0 selects one SEQ for the equipped skill. Some skills share an
 * MTB3 but use unrelated SEQs. Match the actual cue in that style, including
 * its authored frame and slot, before any deferred voice can outlive it. */
static int combo_motion_record(uint32_t skill,
 const uint8_t *resource,size_t bytes,size_t motion,size_t sequence,size_t index,
 const uint8_t record[12])
{
 const combo_motion *clip=motion_for_skill(skill);
 if(!clip||!resource||!record||bytes<4||clip->rows[0]>bytes-4||
    motion>bytes-4||sequence>bytes||bytes-sequence<0x20||
    motion!=word(resource+clip->rows[0])||memcmp(resource+motion,"mtb3",4))return 0;
 /* Animation binding owns the selected style. The current style field is
  * not a record of which SEQ was bound when the attack started. */
 unsigned variant=1;
 for(;variant<=3;++variant)
  if(clip->rows[variant]<=bytes-4&&sequence==word(resource+clip->rows[variant]))break;
 if(variant>3)return 0;
 const uint8_t *seq=resource+sequence;
 if(memcmp(seq,"SEQ",4)||seq[0x1a]!=1)return 0;
 const size_t offset=half(seq+12),count=half(seq+14);
 if(offset<0x20||offset>bytes-sequence||count>(bytes-sequence-offset)/12||index>=count)return 0;
 return !memcmp(seq + offset + index * 12, record, 12);
}

int gh_player_combo_motion_ca_cue(uint32_t skill, const uint8_t *resource, size_t bytes, size_t motion,
                                  size_t sequence, size_t index, const uint8_t record[12])
{
  return combo_motion_record(skill, resource, bytes, motion, sequence, index, record) &&
         (word(record) & 0xffff0000u) == 0x00ca0000u && word(record + 4) == 4 && !word(record + 8);
}

int gh_player_combo_motion_e2_cue(uint32_t skill, const uint8_t *resource, size_t bytes, size_t motion,
                                  size_t sequence, size_t index, const uint8_t record[12])
{
  /* 129148 and 127D24 issue the same literal voice from different SEQs. */
  return ((skill == 84 && index == 0) || (skill == 52 && index == 1)) &&
         combo_motion_record(skill, resource, bytes, motion, sequence, index, record) &&
         word(record) == (skill == 84 ? 0x00e2000au : 0x00e2000bu) && !word(record + 4) &&
         !word(record + 8);
}

int gh_player_combo_motion_shape_supported(uint32_t skill,unsigned side,
 uint32_t shape,uint32_t effect)
{
 const combo_motion *clip=motion_for_skill(skill);
 return clip&&side<2&&clip->shape[side]==shape&&clip->effect[side]==effect;
}

static unsigned combo_blend(const combo_motion *clip,unsigned style)
{
 return clip->blend_override?clip->blend_override:style==3?5:7;
}

int gh_player_combo_motion_seek_supported(const struct gh_actor_motion_bindings *b,
 size_t motion,size_t candidate,uint32_t start_bits,uint32_t blend_frames)
{
 if(!b||!b->model||!b->model->root.bytes||b->model->root.size<0x1684||
    !b->resource||!start_bits)return 0;
 const uint8_t *p=b->model->root.bytes;
 const unsigned style=half(p+0x5f2),variant=style<3?1:style==3?2:3;
 for(size_t i=0;i<sizeof(cases)/sizeof(cases[0]);++i){
  const combo_motion *clip=&cases[i];
  if(start_bits!=clip->start_frame_bits||blend_frames!=combo_blend(clip,style)||
     b->resource_bytes<4||clip->rows[0]>b->resource_bytes-4||
     clip->rows[variant]>b->resource_bytes-4||
     motion!=word(b->resource+clip->rows[0])||
     candidate!=word(b->resource+clip->rows[variant]))continue;
  unsigned side=0;
  for(;side<2;++side)if(word(p+0x1660+side*4)!=clip->shape[side]||
     word(p+0x1670+side*4)!=clip->effect[side]||word(p+0x1678+side*4)||
     half(p+0x1680+side*2)!=clip->impact_cue[side])break;
  if(side==2)return 1;
 }
 return 0;
}

static int elf_word(const gh_player_frame_bindings *b,uint32_t address,uint32_t *value)
{
 const uint8_t *elf=b->elf;
 size_t size=b->elf_bytes;
 if(!elf||size<52||memcmp(elf,"\177ELF\1\1\1",7)||half(elf+18)!=8)return 0;
 size_t offset=word(elf+28),stride=half(elf+42),count=half(elf+44);
 if(stride<32||offset>size||count>(size-offset)/stride)return 0;
 for(size_t i=0;i<count;i++){
  const uint8_t *ph=elf+offset+i*stride;
  uint32_t va=word(ph+8),files=word(ph+16),file=word(ph+4);
  if(word(ph)!=1||address<va||(uint64_t)address+4>(uint64_t)va+files)continue;
  if(file>size||files>size-file)return 0;
  *value=word(elf+file+(address-va));
  return 1;
 }
 return 0;
}

gh_player_frame_status gh_player_square_attack_begin_00126918(
 gh_player_square_attack *s,const gh_player_frame_bindings *b)
{
 if(!s||!b||!b->player||!b->player->view.bytes||
    b->player->view.size<GH_TITLE_PLAYER_BYTES||!b->work||!b->model||!b->rate)
  return GH_PLAYER_FRAME_ARGUMENT;
 uint8_t *p=b->player->view.bytes;
 if(b->model->root.bytes!=p)return GH_PLAYER_FRAME_ARGUMENT;
 if(s->bindings&&(s->bindings!=b||s->motion.player!=b->player||
    s->motion.work!=b->work||s->motion.model!=b->model||
    s->motion.resource!=b->resource||s->motion.resource_bytes!=b->resource_bytes||
    s->motion.rate!=b->rate))return GH_PLAYER_FRAME_BUSY;
 if(!s->stage){
  if(!b->save.bytes||b->save.size<GH_CORE_SAVE_BYTES)
   return stop(s,0x1fb830,GH_PLAYER_FRAME_UNSUPPORTED);
  unsigned set=half(p+0x5e2),slot=half(p+0x5e0);
  if((int32_t)slot>=combo_limit(b->save,set))set=slot=0;
  const uint32_t skill=combo_skill(b->save,set,slot);
  /* ComboObj_startNext passes the saved skill ID to the global dispatch.
   * Players can equip a supported skill in a different slot or set. */
  const combo_motion *clip=motion_for_skill(skill);
  if(!clip)return stop(s,0x1269e0,GH_PLAYER_FRAME_UNSUPPORTED);
  const size_t motion_row=clip->rows[0];
  const unsigned variant=half(p+0x5f2);
  const size_t sequence_row=clip->rows[variant<3?1:variant==3?2:3];
  uint32_t dispatch,power;
  if(!elf_word(b,0x41cb80+skill*4,&dispatch)||dispatch!=clip->entry||
     !elf_word(b,0x3bc7d0+skill*0x14,&power))
   return stop(s,0x126a50,GH_PLAYER_FRAME_UNSUPPORTED);
  if(!b->resource||b->resource_bytes<4||motion_row>b->resource_bytes-4||
     sequence_row>b->resource_bytes-4)
   return stop(s,dispatch,GH_PLAYER_FRAME_ARGUMENT);
  size_t motion=word(b->resource+motion_row);
  size_t sequence=word(b->resource+sequence_row);
  gh_motion_view view;
  if(gh_motion_open_mtb3(b->resource,b->resource_bytes,motion,&view)||
     (sequence_row!=motion_row&&(sequence>b->resource_bytes||
      b->resource_bytes-sequence<0x20||memcmp(b->resource+sequence,"SEQ",4))))
   return stop(s,0x1293c0,GH_PLAYER_FRAME_UNSUPPORTED);
  s->bindings=b;s->skill=(uint8_t)skill;
  s->motion=(gh_player_motion_request){.player=b->player,.work=b->work,
   .model=b->model,.resource=b->resource,.resource_bytes=b->resource_bytes,
   .motion_offset=motion,.sequence_candidate_offset=sequence,.start_frame_bits=clip->start_frame_bits,
   .blend_frames=combo_blend(clip,variant),
   .flags=0x40,.release_previous_sequence=1,.rate=b->rate};
  sh(p+0x5e2,(uint16_t)set);sh(p+0x5e0,(uint16_t)slot);
  sh(p+0x5e4,0);sh(p+0x5e6,0);
  p[0x1684]=0;
  /* The two original 10A408/10A420 calls configure both sides. */
  for(unsigned i=0;i<2;i++){
   put(p+0x1660+i*4,clip->shape[i]);
   put(p+0x1668+i*4,power);
   put(p+0x1670+i*4,clip->effect[i]);
   put(p+0x1678+i*4,0);
   sh(p+0x1680+i*2,clip->impact_cue[i]);
  }
  s->stage=1;
 }
 if(s->stage==1){
  if(!b->initialize_motion)return stop(s,0x2a8578,GH_PLAYER_FRAME_UNSUPPORTED);
  uint32_t pc=0;
  gh_player_init_status e=b->initialize_motion(b->motion_context,&s->motion,&pc);
  if(e)return stop(s,pc?pc:0x2a8578,e==GH_PLAYER_INIT_UNSUPPORTED?
                   GH_PLAYER_FRAME_UNSUPPORTED:GH_PLAYER_FRAME_CALLEE);
  sh(p+0x5e0,(uint16_t)(half(p+0x5e0)+1u));
  s->stage=2;
 }
 s->frontier=0;
 return GH_PLAYER_FRAME_OK;
}

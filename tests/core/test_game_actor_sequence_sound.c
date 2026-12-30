#include "game_actor_motion_call.h"
#include "game_actor_motion_ik.h"
#include "game_actor_motion_step.h"
#include "game_actor_sequence.h"
#include "game_effect_release.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t rd(const uint8_t*p){uint32_t x;memcpy(&x,p,4);return x;}
static void wr(uint8_t*p,uint32_t x){memcpy(p,&x,4);}
static uint8_t*load(gh_disc*d,const char*path,size_t*n){size_t i;gh_disc_entry e;C(!gh_disc_find(d,path,&i)&&!gh_disc_entry_at(d,i,&e));*n=(size_t)e.size;uint8_t*b=malloc(*n);C(b&&!gh_disc_read(d,i,0,b,*n));return b;}
/* 2C8864 tests both the inclusive authored interval and the
 * half-open first-frame window. A 1.2-frame step can carry bit 1
 * past frame 19. Read the original alternate EM04 track. */
static void sequence_interval_fixture(gh_disc *disc)
{
 size_t n;uint8_t *resource=load(disc,"em/em04.dat",&n);
 C(n>=0x144);
 const size_t off=rd(resource+0x140);
 C(off<=n&&n-off>=0x1c&&!memcmp(resource+off,"SEQ",4));
 const uint8_t *seq=resource+off;
 const unsigned table=rd(seq+0x10)&0xffffu,count=rd(seq+0x10)>>16;
 C(seq[0x1b]==1&&count==8&&table<=n-off&&count*8<=n-off-table);
 const uint8_t *rows=seq+table;
 C(gh_actor_sequence_interval_mask(rows,count,17.999998f,1.2f)==0x9c0);
 C(gh_actor_sequence_interval_mask(rows,count,18,1.2f)==0x9c1);
 C(gh_actor_sequence_interval_mask(rows,count,19,0)==0x9c1);
 C(gh_actor_sequence_interval_mask(rows,count,19.199999f,1.2f)==0x9c1);
 C(gh_actor_sequence_interval_mask(rows,count,19.199999f,1)==0x9c0);
 C(gh_actor_sequence_interval_mask(rows,count,19.2f,1.2f)==0x9c0);
 free(resource);
}

static void rejected_effect_queue(const gh_actor_motion *motion, const gh_title_player_view *actor)
{
  gh_sequence_effect_queue out, before;
  memset(&out, 0xa5, sizeof(out));
  memcpy(&before, &out, sizeof(out));
  C(!gh_actor_sequence_effect_queue(motion, actor, &out) && !memcmp(&out, &before, sizeof(out)));
}

static void multi_effect_queue_fixture(void)
{
  uint8_t resource[0x100] = {0}, actor[GH_TITLE_PLAYER_BYTES] = {0};
  gh_actor_model model = {.root = {.bytes = actor, .size = sizeof(actor)}};
  gh_boot_work work = {0};
  gh_actor_motion motion = {
      .b = {.model = &model, .resource = resource, .resource_bytes = sizeof(resource), .work = &work},
      .bound = 1,
      .complete = 1,
      .sequence_valid = 1,
      .sequence_offset = 0x20};
  uint8_t *seq = resource + 0x20, *records = seq + 0x20;
  memcpy(seq, "SEQ\0", 4);
  seq[0x14] = 0x20;
  seq[0x1c] = 1;
  /* The real sampler admits frames1/2 at t2.5/window2, skips0/3,
  * and preserves source order rather than sorting equal-frame records. */
  static const unsigned frames[] = {0, 1, 2, 3, 2, 1, 2, 1, 2, 1};
  for (unsigned scenario = 0; scenario < 4; scenario++) {
    memset(actor, 0, sizeof(actor));
    memset(actor + 0x3b0, 0xa5, 8 * 12);
    seq[0x16] = (uint8_t)(scenario == 1 ? 11 : scenario == 2 ? 0 : scenario == 3 ? 1 : 10);
    for (unsigned i = 0; i < 11; i++) {
      uint8_t *r = records + 12 * i;
      memset(r, 0, 12);
      wr(r, 0x10203000u + i);
      r[4] = (uint8_t)(scenario == 1 ? 2 : scenario == 3 ? 0 : i < 10 ? frames[i] : 2);
      r[7] = 0x63;
      r[8] = (uint8_t)(0x30 + i);
      r[9] = 0xff;
      r[10] = 1;
    }
    wr(actor + 0x3a8, 0x3f800000);
    wr(actor + 0x440, 0x3f800000);
    wr(actor + 0x444, 0x40000000);
    memcpy(actor + 0x430, &(float){2.5f}, 4);
    wr(actor + 0x41c, UINT32_MAX);
    uint32_t frontier = 0;
    C(!gh_actor_motion_sequence_002c7fd0(&motion, 1, GH_STATIC_BINARY32_REFERENCE, &frontier) && !frontier);
    if (scenario >= 2) {
      C(!actor[0x3ae]);
      rejected_effect_queue(&motion, &model.root);
      continue;
    }
    gh_sequence_effect_queue queue = {0};
    C(actor[0x3ae] == 8 && gh_actor_sequence_effect_queue(&motion, &model.root, &queue) &&
      queue.count == 8);
    static const unsigned selected[] = {1, 2, 4, 5, 6, 7, 8, 9};
    for (unsigned i = 0; i < 8; i++)
      C(queue.records[i] == records + 12 * (scenario == 1 ? i : selected[i]));
    uint8_t saved[8 * 12];
    memcpy(saved, actor + 0x3b0, sizeof(saved));
    uint8_t first[12];
    memcpy(first, actor + 0x3b0, 12);
    memcpy(actor + 0x3b0, actor + 0x3b0 + 7 * 12, 12);
    memcpy(actor + 0x3b0 + 7 * 12, first, 12);
    rejected_effect_queue(&motion, &model.root);
    memcpy(actor + 0x3b0, saved, sizeof(saved));
    actor[0x3b0 + 7 * 12 + 9] ^= 1;
    rejected_effect_queue(&motion, &model.root);
    memcpy(actor + 0x3b0, saved, sizeof(saved));
    actor[0x417] &= 0x7f;
    rejected_effect_queue(&motion, &model.root);
    actor[0x417] |= 0x80;
    actor[0x3ae] = 9;
    rejected_effect_queue(&motion, &model.root);
    actor[0x3ae] = 8;
    for (unsigned i = 0; i < 8; i++) {
      actor[0x3b0 + i * 12 + 2] ^= 0x11;
      actor[0x3b0 + i * 12 + 3] ^= 0x22;
      actor[0x3b0 + i * 12 + 10] ^= 0x33;
      actor[0x3b0 + i * 12 + 11] ^= 0x44;
    }
    C(gh_actor_sequence_effect_queue(&motion, &model.root, &queue) && queue.count == 8);
    seq[0x1c] = 0;
    rejected_effect_queue(&motion, &model.root);
    seq[0x1c] = 1;
    const size_t bytes = motion.b.resource_bytes;
    motion.b.resource_bytes = 0x40 + 11 * 12 - 1;
    if (scenario == 1)
      rejected_effect_queue(&motion, &model.root);
    motion.b.resource_bytes = bytes;
  }
  puts(
      "PASS real SEQ producer queue: ordered cross-window records, skipped frames, cap8, atomic rejection and untouched padding");
}

static void sequence_effect_fixture(gh_disc *disc)
{
 size_t size;
 uint8_t *resource=load(disc,"em/em02.dat",&size);
 uint8_t actor[GH_TITLE_PLAYER_BYTES]={0};
 gh_actor_model model={.root={.bytes=actor,.size=sizeof(actor)}};
 gh_boot_work work={0};
 const size_t sequence=0x297300;
 gh_actor_motion motion={.b={.model=&model,.resource=resource,.resource_bytes=size,.work=&work},
    .bound=1,.complete=1,.sequence_valid=1,.sequence_offset=sequence};
 const uint8_t record[]={0,0,0,0,1,0,0,0x58,0x2d,0xff,3,0};
 C(size>=sequence+0xec && !memcmp(resource+sequence+0xe0,record,sizeof(record)));
 memset(actor+0x3b0,0xa5,12);
 wr(actor+0x3a8,0x3f800000);wr(actor+0x440,0x3f800000);wr(actor+0x444,0x3f800000);
 uint32_t frontier;
 const uint32_t frame[]={0,0x3f800000,0x40000000};
 for(unsigned i=0;i<3;i++){
  wr(actor+0x430,frame[i]);wr(actor+0x41c,frame[i]);
  C(!gh_actor_motion_sequence_002c7fd0(&motion,1,GH_STATIC_BINARY32_REFERENCE,&frontier)&&!frontier);
  C(actor[0x3ae]==(i==1) && actor[0x3af]==0 && actor[0x410]==(i==1?0x80:0));
  if(i==0)C(actor[0x3b0]==0xa5);
  if(i==1){
   const uint8_t expected[]={0x58,0x2d,0xa5,0xa5,0,0,0,0,0xff,3,0xa5,0xa5};
   C(!memcmp(actor+0x3b0,expected,sizeof(expected)));
   gh_sequence_effect_queue queue = {0};
   C(gh_actor_sequence_effect_queue(&motion, &model.root, &queue) && queue.count == 1 &&
     queue.records[0] == resource + sequence + 0xe0);
   const gh_actor_motion valid = motion;
   const unsigned written[] = {0, 1, 4, 5, 6, 7, 8, 9};
   for (unsigned byte = 0; byte < 8; byte++) {
     actor[0x3b0 + written[byte]] ^= 1;
     rejected_effect_queue(&motion, &model.root);
     actor[0x3b0 + written[byte]] ^= 1;
   }
   for (unsigned bad = 0; bad < 8; bad++) {
     motion = valid;
     if (bad == 0)
       motion.bound = 0;
     if (bad == 1)
       motion.complete = 0;
     if (bad == 2)
       motion.sequence_valid = 0;
     if (bad == 3)
       motion.sequence_stage = 1;
     if (bad == 4)
       motion.sequence_pending = 1;
     if (bad == 5)
       motion.sequence_time += 2;
     if (bad == 6)
       motion.sequence_window = 0;
     if (bad == 7) {
       gh_title_player_view other = model.root;
       other.bytes++;
       rejected_effect_queue(&motion, &other);
       continue;
     }
     rejected_effect_queue(&motion, &model.root);
   }
   motion = valid;
  } else
    rejected_effect_queue(&motion, &model.root);
 }
 free(resource);
}
/* The model belongs to PL00 while 11BAF8 borrows the live EM02 resource.
 * This fixture authenticates provenance only, without acknowledging audio. */
typedef struct {gh_object_view source;const gh_actor_motion *expected;int absent;} borrowed_owner;
static const gh_object_view *borrowed_resource(void *context,const gh_actor_motion *motion)
{
 borrowed_owner *owner=context;C(motion==owner->expected);
 return owner->absent?NULL:&owner->source;
}
static void borrowed_grab_sound_proof_fixture(gh_disc *disc)
{
 size_t extent;uint8_t *original=load(disc,"em/em02.dat",&extent);
 const size_t capacity=extent+32;
 uint8_t *resource=calloc(1,capacity);C(resource);memcpy(resource,original,extent);free(original);
 uint8_t actor[GH_TITLE_PLAYER_BYTES]={0};gh_boot_work work={.room=0x102};
 gh_actor_model model={.root={.bytes=actor,.size=sizeof(actor),.original_vtable214=0x41d220},
    .work=&work,.bound=1,.parts_ready=1};model.native_identity=&model;
 wr(actor+0x214,0x41d220);wr(actor+0x2f4,0x00030801);actor[0x2ff]=1;
 const size_t motion_offset=rd(resource+0xc88),sequence=rd(resource+0xc8c);
 C(motion_offset==0x3c08c0&&sequence==0x3c2e40);
 const unsigned table=resource[sequence+12]|(unsigned)resource[sequence+13]<<8;
 const size_t record_offset=sequence+table;
 const uint8_t expected_record[]={25,0,0x1c,1,0,0,0,0,0,0,0,0};
 C(record_offset+12<=extent&&!memcmp(resource+record_offset,expected_record,12));
 borrowed_owner owner={.source={.bytes=resource,.size=capacity,.kind=0x202,
    .file_extent=extent,.file_extent_known=1}};
 gh_actor_motion motion={.b={.model=&model,.resource=resource,.resource_bytes=capacity,
    .work=&work,.context=&owner,.borrowed_sequence_resource=borrowed_resource},
    .motion={.bytes=resource,.size=capacity,.offset=motion_offset},.sequence_offset=sequence,
    .bound=1,.complete=1,.sequence_valid=1,.sequence_stage=1,.sequence_pending=4};
 owner.expected=&motion;model.motion_owner=&motion;
 motion.pending_sound=(gh_motion_sound_request){.model=&model,.actor=&model.root,
    .program=0x11c,.sequence_owner=&motion};
 memcpy(motion.pending_sound.sequence_record,expected_record,12);
 gh_motion_sound_request *request=&motion.pending_sound;gh_sequence_sound_proof proof;
 C(gh_actor_motion_sequence_sound_proof(request,&proof)&&proof.borrowed_grab_impact&&
    proof.model==&model&&proof.resource==resource&&proof.resource_bytes==extent&&
    proof.sequence_offset==sequence&&!proof.record_index&&proof.source_program==0x11c&&
    !proof.source_bank&&!proof.variations&&proof.program==0x11c&&!proof.bank);
 owner.absent=1;C(!gh_actor_motion_sequence_sound_proof(request,&proof));owner.absent=0;
 motion.b.borrowed_sequence_resource=NULL;C(!gh_actor_motion_sequence_sound_proof(request,&proof));motion.b.borrowed_sequence_resource=borrowed_resource;
 owner.source.kind=0x200;C(!gh_actor_motion_sequence_sound_proof(request,&proof));owner.source.kind=0x202;
 owner.source.bytes=resource+1;C(!gh_actor_motion_sequence_sound_proof(request,&proof));owner.source.bytes=resource;
 owner.source.size=extent;C(!gh_actor_motion_sequence_sound_proof(request,&proof));owner.source.size=capacity;
 owner.source.file_extent_known=0;C(!gh_actor_motion_sequence_sound_proof(request,&proof));owner.source.file_extent_known=1;
 owner.source.file_extent=capacity+1;C(!gh_actor_motion_sequence_sound_proof(request,&proof));
 /* A complete record ending exactly at the known file boundary is admitted;
  * one missing byte must fail even though allocated pad contains that byte. */
 owner.source.file_extent=record_offset+12;C(gh_actor_motion_sequence_sound_proof(request,&proof));
 owner.source.file_extent=record_offset+11;C(!gh_actor_motion_sequence_sound_proof(request,&proof));owner.source.file_extent=extent;
 wr(actor+0x2f4,0x00020801);C(!gh_actor_motion_sequence_sound_proof(request,&proof));wr(actor+0x2f4,0x00030801);
 work.room=0x103;C(!gh_actor_motion_sequence_sound_proof(request,&proof));work.room=0x102;
 motion.motion.offset++;C(!gh_actor_motion_sequence_sound_proof(request,&proof));motion.motion.offset--;
 motion.sequence_offset++;C(!gh_actor_motion_sequence_sound_proof(request,&proof));motion.sequence_offset--;
 request->sequence_record[2]++;C(!gh_actor_motion_sequence_sound_proof(request,&proof));request->sequence_record[2]--;
 /* Matching forged record bytes do not establish the authored frame25 cue. */
 resource[record_offset]=24;request->sequence_record[0]=24;
 C(!gh_actor_motion_sequence_sound_proof(request,&proof));resource[record_offset]=25;request->sequence_record[0]=25;
 request->program=0x11d;C(!gh_actor_motion_sequence_sound_proof(request,&proof));request->program=0x11c;
 model.motion_owner=NULL;C(!gh_actor_motion_sequence_sound_proof(request,&proof));model.motion_owner=&motion;
 C(gh_actor_motion_sequence_sound_proof(request,&proof)&&proof.borrowed_grab_impact);
 free(resource);
}

typedef struct {gh_effect_release_bindings effects;unsigned calls,completed,block42,block53;int32_t kinds[8];uint32_t modes[8];} bridge;
static gh_actor_motion_status release_effect(void*ctx,const gh_title_player_view*actor,int32_t kind,uint32_t mode,uint32_t*f){bridge*b=ctx;b->calls++;if((kind==42&&b->block42)||(kind==53&&b->block53)){if(kind==42)b->block42=0;else b->block53=0;*f=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 unsigned slot=0;gh_effect_status e=gh_game_effect_release_00306200(&b->effects,actor,kind,mode,f,&slot);if(e)return GH_ACTOR_MOTION_CALLEE;C(b->completed<8);b->kinds[b->completed]=kind;b->modes[b->completed++]=mode;return GH_ACTOR_MOTION_OK;}

typedef struct {unsigned calls,completed;int block_second;int16_t expected;const gh_actor_model*model;uint32_t handles[8];} sound_observer;
static gh_actor_motion_status sound_fixture(void*o,const gh_motion_sound_request*r,uint32_t*handle,uint32_t*f){sound_observer*s=o;
 static int proof_checked;
 if(!proof_checked){
  gh_sequence_sound_proof proof;
  C(gh_actor_motion_sequence_sound_proof(r,&proof));
  C(proof.model==r->model&&proof.source_program==0x1e);
  gh_motion_sound_request copy=*r;C(!gh_actor_motion_sequence_sound_proof(&copy,&proof));
  gh_actor_motion *motion=(gh_actor_motion *)r->sequence_owner;
  gh_actor_motion clone=*motion;clone.pending_sound.sequence_owner=&clone;
  C(!gh_actor_motion_sequence_sound_proof(&clone.pending_sound,&proof));
  size_t bytes=motion->b.resource_bytes;motion->b.resource_bytes=motion->sequence_offset+16;
  C(!gh_actor_motion_sequence_sound_proof(r,&proof));motion->b.resource_bytes=bytes;
  const uint8_t *script=r->model->script.bytes;r->model->script.bytes=script+1;
  C(!gh_actor_motion_sequence_sound_proof(r,&proof));r->model->script.bytes=script;
  C(gh_actor_motion_sequence_sound_proof(r,&proof));proof_checked=1;
 }
 s->calls++;C(r->model==s->model&&r->actor==&s->model->root&&!r->other_actor&&!r->part&&r->bank==0&&r->program==s->expected&&!r->argument7&&!r->argument8);if(s->calls==2&&s->block_second){s->block_second=0;*f=0x2cdd18;return GH_ACTOR_MOTION_UNSUPPORTED;}*handle=s->completed?100+s->completed:0;s->handles[s->completed++]=*handle;return GH_ACTOR_MOTION_OK;}
int main(int argc, char **argv)
{
  C(argc == 2);
  gh_disc *d;
  C(!gh_disc_open(argv[1], &d));
  sequence_interval_fixture(d);
  sequence_effect_fixture(d);
  multi_effect_queue_fixture();
  borrowed_grab_sound_proof_fixture(d);
  size_t rn, n, cn;
  uint8_t *r = load(d, "st1/r100.dat", &rn), *data = load(d, "pl/pl00.dat", &n),
          *core = load(d, "etc/core.dat", &cn);
  size_t en = (size_t)gh_disc_boot_elf_size(d);
  uint8_t *elf = malloc(en);
  C(elf && !gh_disc_read_boot_elf(d, 0, elf, en));
  gh_disc_close(d);
  gh_bundle room, bundle;
  gh_bundle_entry md, texture;
  C(!gh_bundle_open(r, rn, &room) && !gh_bundle_open(data, n, &bundle) &&
    !gh_bundle_find(&bundle, "MD", 0, &md) && !gh_bundle_find(&bundle, "TM3", 0, &texture));
  gh_heap *heap;
  C(!gh_heap_create(16 * 1024 * 1024, &heap));
  gh_room_pools pools = {0};
  C(!gh_game_room_pools_initialize_002a5d80(&pools, &room, heap));
  uint8_t raw[GH_TITLE_PLAYER_BYTES] = {0};
  gh_title_player_view view;
  C(!gh_title_player_construct_00107e40(raw, sizeof(raw), &view));
  gh_boot_work work = {0};
  gh_actor_model model = {0};
  int original;
  C(gh_actor_model_initialize_00149738(&model, &view, &work, &pools, &md, &texture, 0, 0,
                                       GH_STATIC_BINARY32_REFERENCE,
                                       &original) == GH_ACTOR_MODEL_UNSUPPORTED &&
    model.parts_ready);
  gh_game_effects *effects = calloc(1, sizeof(*effects));
  uint8_t *a = calloc(1, 0x100180), *b = calloc(1, 0x26060);
  C(a && b && effects &&
    !gh_game_effects_initialize_00305a68(effects, a, 0x100180, b, 0x26060, core, cn, &room));
  bridge observer = {
      .effects = {
          .effects = effects, .esp = a, .esp_bytes = 0x100180, .emitters = b, .emitter_bytes = 0x26060}};
  gh_motion_ik_globals globals = {0};
  C(!gh_motion_ik_globals_from_elf(&globals, elf, en));
  gh_actor_motion current = {0};
  gh_actor_motion_bindings bindings = {.model = &model,
                                       .resource = data,
                                       .resource_bytes = n,
                                       .work = &work,
                                       .effect = release_effect,
                                       .context = &observer,
                                       .ik_globals = &globals};
  size_t motion = rd(data + 0x28), seq = rd(data + 0x2c);
  C(!gh_actor_motion_begin_002a8578(&current, &bindings, motion, motion, 0) && current.complete &&
    !current.sequence_valid && observer.completed == 1); /* cold570kind0 realcold306200 scan */

  uint8_t save[GH_CORE_SAVE_BYTES] = {0};
  sound_observer sounds = {.block_second = 1, .expected = 0x1e, .model = &model};
  bindings.save = (gh_core_save_view){save, sizeof(save)};
  bindings.save_binding_known = 1;
  bindings.sound = sound_fixture;
  bindings.sound_context = &sounds;
  raw[0x2fe] = 0;
  raw[0x2ff] = 1;
  gh_actor_motion_call call = {0};
  size_t alternate = rd(data + 0x2b8), candidate = rd(data + 0x2bc);
  C(!gh_actor_motion_call_open_parameters_002a8578(&call, &current, &bindings, alternate, candidate, 0, 10,
                                                   0, 1) &&
    !gh_actor_motion_call_step_002a8578(&call));
  unsigned sound_table = data[candidate + 12] | (unsigned)data[candidate + 13] << 8;
  uint8_t original_records[48];
  memcpy(original_records, data + candidate + sound_table, 48);
  data[candidate + sound_table + 12] = 8;
  data[candidate + sound_table + 13] = 0;
  uint32_t pc;
  int ended;
  for (unsigned i = 0; i < 8; i++)
    C(!gh_actor_motion_step_00157c18(&current, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
  C(!sounds.calls && rd(raw + 0x430) == 0x41000000 && rd(raw + 0x438) == 0x40000000);
  C(gh_actor_motion_step_00157c18(&current, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) ==
        GH_ACTOR_MOTION_UNSUPPORTED &&
    pc == 0x2cdd18 && sounds.calls == 2 && sounds.completed == 1 && sounds.handles[0] == 0 &&
    current.sequence_stage == 1 && current.sequence_index == 1 && current.sequence_pending == 4 &&
    !current.step_stage && rd(raw + 0x430) == 0x41000000 && rd(raw + 0x438) == 0x40000000);
  C(gh_actor_motion_call_open_parameters_002a8578(&call, &current, &bindings, motion, seq, 0, 10, 0, 1) ==
    GH_ACTOR_MOTION_BUSY);
  C(gh_actor_motion_step_00157c18(&current, .5f, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) ==
        GH_ACTOR_MOTION_BUSY &&
    sounds.calls == 2);
  /* MutateONLY privatefixture afterarguments were captured. Retrying original
  * secondrecord mustnot re-read these nor re-emit firstcompletedrecord. */
  data[candidate + sound_table + 12 + 2] = 0x4a;
  save[0xae] = 4;
  wr(raw + 0x474, 3);
  raw[0x410] = 0x5a;
  C(!gh_actor_motion_step_00157c18(&current, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) &&
    sounds.calls == 3 && sounds.completed == 2 && !current.sequence_stage && !current.sequence_pending &&
    raw[0x410] == 0x5a && rd(raw + 0x430) == 0x41100000 && rd(raw + 0x438) == 0x3f800000);
  memcpy(data + candidate + sound_table, original_records, 48);
  /* Actualfour originalrecords: noISO edits, firstone is frame8 program1E.
  * Independently selected floors/costume demonstrate originalpuremapping. */
  const unsigned floors[] = {2, 4, 0, 0, 3, 0}, costumes[] = {0, 0, 4, 5, 0, 4},
                 programs[] = {0x48, 0x52, 0x109, 0x109, 0x57, 0x10b},
                 source_programs[] = {0x1e, 0x1e, 0x1e, 0x1e, 0x4a, 0x4a};
  const int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  for (unsigned k = 0; k < 6; k++) {
    data[candidate + sound_table + 2] = (uint8_t)source_programs[k];
    C(!fesetround(modes[k % 4]));
    feclearexcept(FE_ALL_EXCEPT);
    feraiseexcept(FE_DIVBYZERO);
    int exceptions = fetestexcept(FE_ALL_EXCEPT);
    sounds = (sound_observer){.model = &model, .expected = (int16_t)programs[k]};
    save[0xae] = (uint8_t)costumes[k];
    wr(raw + 0x474, floors[k]);
    bindings.save = k == 1 ? (gh_core_save_view){0} : (gh_core_save_view){save, sizeof(save)};
    C(!gh_actor_motion_call_open_parameters_002a8578(&call, &current, &bindings, alternate, candidate, 0,
                                                     10, 0, 1) &&
      !gh_actor_motion_call_step_002a8578(&call));
    for (unsigned i = 0; i < 9; i++)
      C(!gh_actor_motion_step_00157c18(&current, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
    C(sounds.calls == 1 && sounds.completed == 1 && sounds.handles[0] == 0 &&
      rd(raw + 0x430) == 0x41100000 && fegetround() == modes[k % 4] &&
      fetestexcept(FE_ALL_EXCEPT) == exceptions);
  }
  C(!fesetround(FE_TONEAREST));
  memcpy(data + candidate + sound_table, original_records, 48);
  save[0xae] = 0;
  wr(raw + 0x474, 0);
  bindings.save = (gh_core_save_view){save, sizeof(save)};
  sounds = (sound_observer){.model = &model, .expected = 0x1e};
  C(!gh_actor_motion_call_open_parameters_002a8578(&call, &current, &bindings, alternate, candidate, 0, 10,
                                                   0, 1) &&
    !gh_actor_motion_call_step_002a8578(&call));
  for (unsigned i = 0; i < 8; i++)
    C(!gh_actor_motion_step_00157c18(&current, 1, GH_STATIC_BINARY32_REFERENCE, &ended,
                                     &pc)); /* Explicitnumeric faultAFTERthe genuineSEQ callback path. */
  wr(raw + 0x438, 0x7fc00000);
  C(gh_actor_motion_step_00157c18(&current, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) ==
        GH_ACTOR_MOTION_UNSUPPORTED &&
    pc == 0x157c18 && current.step_stage == 4 && !current.sequence_stage && sounds.calls == 1);
  wr(raw + 0x438, 0x40000000);
  raw[0x410] = 0x77;
  C(!gh_actor_motion_step_00157c18(&current, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) &&
    sounds.calls == 1 && raw[0x410] == 0x77 && rd(raw + 0x430) == 0x41100000);
  sounds = (sound_observer){.model = &model, .expected = 0x1e};
  data[candidate + sound_table + 4] = 2;
  C(!gh_actor_motion_call_open_parameters_002a8578(&call, &current, &bindings, alternate, candidate, 0, 10,
                                                   0, 1) &&
    !gh_actor_motion_call_step_002a8578(&call));
  for (unsigned i = 0; i < 8; i++)
    C(!gh_actor_motion_step_00157c18(&current, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc));
  C(gh_actor_motion_step_00157c18(&current, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) ==
        GH_ACTOR_MOTION_UNSUPPORTED &&
    pc == 0x31cef8 && current.sequence_pending == 3 && current.sequence_variations == 2 && !sounds.calls);
  data[candidate + sound_table + 4] = 0;
  C(gh_actor_motion_step_00157c18(&current, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) ==
        GH_ACTOR_MOTION_UNSUPPORTED &&
    pc == 0x31cef8 && current.sequence_variations == 2 && !sounds.calls);
  memcpy(data + candidate + sound_table, original_records, 48);
  C(!gh_actor_model_release(&model) && !gh_game_room_pools_release(&pools) && !gh_heap_destroy(heap));
  free(effects);
  free(a);
  free(b);
  free(r);
  free(data);
  free(core);
  free(elf);
  puts(
      "PASS actualPL00 altSEQ frame8 typedattachedrequest,sameSaveAE/floor remap,costume4/5/nullrecord, originalhandle0 accepted; explicittwoeventfixture firstcomplete+secondfail retriesONLYpendingoriginalargs; rate/newcallblocked. Consumer isfixture, NOTaudio playbackproof");
  return 0;
}

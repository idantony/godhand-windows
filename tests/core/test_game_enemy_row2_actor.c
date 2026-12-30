#include "game_enemy_request.h"
#include "game_enemy_move.h"
#include "game_enemy_row2.h"
#include "game_enemy_attack_choice.h"
#include "game_enemy_grab.h"
#include "game_camera_envelope.h"
#include "game_world_light.h"
#include "game_ray_static.h"
#include "disc.h"
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(expr) do { if (!(expr)) { fprintf(stderr,"line %d: %s\n",__LINE__,#expr); return 1; } } while (0)

static uint8_t *load(gh_disc *disc,const char *path,size_t *size)
{
    size_t index;
    gh_disc_entry file;
    if (gh_disc_find(disc,path,&index) || gh_disc_entry_at(disc,index,&file)) return NULL;
    uint8_t *data=malloc((size_t)file.size);
    if (!data || gh_disc_read(disc,index,0,data,(size_t)file.size)) {free(data);return NULL;}
    *size=(size_t)file.size;
    return data;
}

static uint32_t word(const uint8_t *bytes)
{
    uint32_t value;
    memcpy(&value,bytes,4);
    return value;
}

static uint32_t body_radius_oracle(uint32_t scale_bits,uint32_t radius_bits)
{
    float scale,radius;
    memcpy(&scale,&scale_bits,4);
    memcpy(&radius,&radius_bits,4);
    double exact=(double)scale*(double)radius;
    float narrowed=(float)exact;
    if ((double)narrowed>exact) narrowed=nextafterf(narrowed,0);
    uint32_t bits;
    memcpy(&bits,&narrowed,4);
    return bits;
}

/* Check both independent jump tables against the disc. The two
 * underflow selectors enter the original default directly. */
static int check_grab_directory(const uint8_t *elf, size_t size)
{
  const uint8_t *moves = gh_elf_file_span(elf, size, 0x439dc0, 125 * 4);
  const uint8_t *captures = gh_elf_file_span(elf, size, 0x439fe0, 125 * 4);
  CHECK(moves && captures);
  CHECK(!gh_enemy_grab_target_00234da8(elf, 52, 0x202));
  CHECK(!gh_enemy_grab_capture_0023587c(elf, 52, 0x202, 0, 0).action);
  CHECK(!gh_enemy_grab_target_00234da8(elf, size, 0x1ff));
  CHECK(!gh_enemy_grab_capture_0023587c(elf, size, 0x27f, 0, 0).action);
  unsigned short_rows = 0, long_rows = 0, split = 0;
  for (unsigned dep = 0x200; dep < 0x27f; dep++) {
    const unsigned move = dep < 0x202 ? 0x234de0 : word(moves + 4 * (dep - 0x202));
    const unsigned dest = dep < 0x202 ? 0x2358a8 : word(captures + 4 * (dep - 0x202));
    const uint32_t grab_target = gh_enemy_grab_target_00234da8(elf, size, dep);
    CHECK(grab_target == move);
    const gh_enemy_grab_start start = gh_enemy_grab_layout(grab_target, 1, 0, 0);
    CHECK(start.row && start.tracking);
    unsigned row = gh_enemy_default_grab_row(grab_target);
    if (row)
      CHECK(start.row == row && start.tracking == 20 && !start.brace && !start.fixed_sequence);
    CHECK(row == (move == 0x234de0 ? 0x50cu : move == 0x234e24 ? 0x7ccu : 0u));
    short_rows += row == 0x50c;
    long_rows += row == 0x7cc;
    gh_enemy_grab_capture hit = gh_enemy_grab_capture_0023587c(elf, size, dep, 0, 0);
    CHECK(hit.action && hit.player_argument <= 27);
    CHECK(gh_enemy_grab_continues(hit) == (dest == 0x235a18 || dest == 0x235a44 ||
                                           dest == 0x235a70 || dest == 0x235a9c));
    if (row) {
      CHECK(dest == 0x2358a8 || dest == 0x2358d4);
      CHECK(hit.action == (dest == 0x2358a8 ? 0x4d : 0x4e));
      CHECK(hit.player_argument == (dest == 0x2358a8 ? 2 : 3));
      split += row == 0x50c && hit.action == 0x4e;
    }
  }
  CHECK(short_rows == 62 && long_rows == 8 && split == 2);
  CHECK(!gh_enemy_grab_followup_00235cd0(0x204, 2, 0, 0x10));
  CHECK(!gh_enemy_grab_followup_00235cd0(0x250, 3, 1, 0x10));
  CHECK(!gh_enemy_grab_followup_00235cd0(0x250, 5, 0, 3));
  CHECK(gh_enemy_grab_followup_00235cd0(0x250, 3, 0, 0x10) == 0x262aa8);
  CHECK(gh_enemy_grab_followup_00235cd0(0x222, 1, 1, 0) == 0x271148);
  CHECK(gh_enemy_grab_followup_00235cd0(0x223, 3, 0, 0x10) == 0x262aa8);
  CHECK(gh_enemy_grab_followup_00235cd0(0x264, 1, 1, 0x10) == 0x271298);
  CHECK(!gh_enemy_grab_followup_00235cd0(0x264, 5, 0, 3));
  /* Independent class/substate results from 129758..129980. */
  static const uint8_t actions[] = {8,  9,  10, 11, 12, 13, 14, 15, 16, 26, 27, 28, 17, 18,
                                    19, 20, 21, 22, 23, 24, 25, 29, 30, 31, 32, 33, 34, 35,
                                    56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 36, 37};
  for (unsigned arg = 0; arg < sizeof(actions); ++arg) {
    const unsigned state = gh_player_grab_state_00129718(elf, size, arg);
    CHECK(state == (((unsigned)actions[arg] << 8) | (arg < 28 || arg >= 40)));
  }
  CHECK(!gh_player_grab_state_00129718(elf, 52, 0));
  CHECK(!gh_player_grab_state_00129718(elf, size, 42));
  CHECK(!gh_enemy_grab_layout(0, 0, 0, 0).row);
  CHECK(gh_enemy_grab_layout(0x2352a0, 3.99f, 0, 0).row == 0x2400);
  CHECK(gh_enemy_grab_layout(0x2352a0, 4, 0, 0).row == 0x2414);
  CHECK(gh_enemy_grab_layout(0x235444, 9, 3, 0).row == 0x1460);
  CHECK(gh_enemy_grab_layout(0x235444, 9, 4, 0).row == 0x1494);
  CHECK(gh_enemy_grab_layout(0x23547c, 9, 3, 0).row == 0x1494);
  CHECK(gh_enemy_grab_layout(0x234f38, 9, 3, 1).row == 0x20cc);
  CHECK(gh_enemy_grab_layout(0x234f38, 9, 3, 0).row == 0x20f0);
  CHECK(gh_enemy_grab_layout(0x234f38, 10, 3, 1).row == 0x210c);
  const gh_enemy_grab_start timed = gh_enemy_grab_layout(0x235044, 1, 0, 0);
  CHECK(timed.row == 0x1a58 && timed.tracking == 40 && timed.brace == 30 && !timed.fixed_sequence);
  CHECK(gh_enemy_grab_layout(0x23513c, 1, 0, 0).fixed_sequence);
  gh_enemy_grab_capture near_pair = gh_enemy_grab_capture_0023587c(elf, size, 0x22c, 0, 0);
  gh_enemy_grab_capture far_pair = gh_enemy_grab_capture_0023587c(elf, size, 0x22c, 1, 0);
  CHECK(near_pair.action == 0x61 && near_pair.player_argument == 26);
  CHECK(far_pair.action == 0x59 && far_pair.player_argument == 17);
  CHECK(gh_enemy_grab_capture_0023587c(elf, size, 0x21a, 0, 0).player_argument == 16);
  CHECK(gh_enemy_grab_capture_0023587c(elf, size, 0x279, 0, 0).player_argument == 12);
  CHECK(gh_enemy_grab_capture_0023587c(elf, size, 0x279, 0, 1).player_argument == 14);
  CHECK(gh_enemy_grab_capture_0023587c(elf, size, 0x278, 0, 1).player_argument == 13);
  return 0;
}

/* Compare the native selector with every entry in this disc's jump table. */
static int check_attack_directory(const uint8_t *elf, size_t size)
{
  unsigned total = 0, doubles = 0, far = 0;
  gh_enemy_attack_2638b4 plan;
  gh_enemy_attack_result result;
  CHECK(!gh_enemy_attack_family_002638b4(elf, 52, 0x200, &plan));
  for (unsigned dep = 0x200; dep <= 0x27e; dep++) {
    if (!gh_enemy_attack_family_002638b4(elf, size, dep, &plan))
      continue;
    total++;
    doubles += plan.second_draw;
    far += plan.far_step;
    /* 0 and 1 temper to low bits 0 and 1. The first draw's
         * successful grab skips the optional second selection. */
    gh_game_mt mt = {0};
    CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 1, 1, 0.1f, 0, 0, 0, &mt, &result));
    CHECK(result.action == 0x4b && !result.delay && mt.index == 1);
    mt = (gh_game_mt){.words = {0, 1}};
    CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 1, 1, 0.125f, 0, 0, 0, &mt, &result));
    CHECK(result.action == (plan.second_draw ? 0x16u : 0x15u) && !result.delay &&
          mt.index == (plan.second_draw ? 2u : 1u));
    mt = (gh_game_mt){0};
    CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 1, 4, 0, 0, 0, 0, &mt, &result));
    CHECK(!result.action && !result.delay && !mt.index);
    CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 2, 6.25f, 0, 2, 0, 0, &mt, &result));
    CHECK(!result.action && !result.delay && !mt.index);
  }
  CHECK(total == 10 && doubles == 6 && far == 1);
  CHECK(!gh_enemy_attack_family_002638b4(elf, size, 0x214, NULL));
  CHECK(!gh_enemy_attack_family_002638b4(elf, size, 0x215, NULL));
  CHECK(gh_enemy_attack_family_002638b4(elf, size, 0x22b, &plan));
  gh_game_mt mt = {0};
  CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 2, 10, 0, 0.785398185f, 0, 0, &mt, &result));
  CHECK(!result.action && !result.delay && !mt.index);
  CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 3, 10, 0, 0.785398185f, 0, 0, &mt, &result));
  CHECK(result.action == 0x17 && result.delay == 300 && !mt.index);
  CHECK(gh_enemy_attack_family_002638b4(elf, size, 0x24a, &plan));
  CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 2, 16, 0, 0, 0, 0, &mt, &result) && !result.action);
  CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 2, 17, 0, 0, 0, 0, &mt, &result) &&
        result.action == 0x17);
  CHECK(gh_enemy_attack_family_002638b4(elf, size, 0x228, &plan));
  CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 2, 14, 0, 0, 8, 0, &mt, &result));
  CHECK(!result.action && result.delay == 30 && mt.index == 1);
  mt = (gh_game_mt){.words = {1}};
  CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 2, 14, 0, 0, 8, 0, &mt, &result));
  CHECK(result.action == 0x17 && result.delay == 300 && mt.index == 1);
  CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 1, 14, 0, 0, 8, 0, &mt, &result));
  CHECK(result.action == 0x10 && result.delay == 300 && mt.index == 1);
  CHECK(!gh_enemy_attack_after_peer_00263c64(&plan, 1, 14, 0, 0, 0, 0, &mt, &result));
  CHECK(result.action == 0x0f && result.delay == 300 && mt.index == 1);
  return 0;
}

static int check_chase_directory(const uint8_t *elf,size_t size)
{
    CHECK(size>=52);
    size_t header=word(elf+28);
    CHECK(header<=size&&size-header>=32&&word(elf+header)==1);
    uint32_t base=word(elf+header+8);
    size_t offset=word(elf+header+4),length=word(elf+header+16);
    CHECK(offset<=size&&length<=size-offset&&base<=0x213f68u);
    CHECK((uint64_t)base+length>=0x435720u+125u*4);
    for(unsigned dep=0x200;dep<=0x27f;dep++){
        unsigned index=dep-0x202u;
        uint32_t address=index<125?word(elf+offset+(0x435720u-base)+index*4):0x213f68;
        CHECK(address>=0x213f68&&address<=0x214108);
        uint32_t row=0,next=0;
        for(unsigned step=4;step<=20;step+=4){
            uint32_t instruction=word(elf+offset+(address-base)+step);
            if(instruction>>16==0x8c44u)row=instruction&0xffffu;
            if(instruction>>16==0x8c43u){next=instruction&0xffffu;break;}
        }
        CHECK(row&&next==row+4&&gh_enemy_chase_motion_row_00213ea8(dep)==row);
    }
    return 0;
}

/* Compare all pack/dependency combinations with the independently
 * evaluated 2DDEA0 switch. Encode its -1 result as FF. Resolve each
 * distinct selection against the original sparse model directory. */
static int check_model_packs(gh_disc *disc)
{
    uint64_t result = UINT64_C(14695981039346656037);
    unsigned packs = 0, loaded = 0, absent = 0;
    for (unsigned kind = 0x200; kind < 0x2aa; ++kind) {
        unsigned slots = 0;
        for (unsigned dep = 0x200; dep < 0x300; ++dep) {
            unsigned slot = 0xff;
            gh_actor_model_status status = gh_enemy_model_occurrence_002ddea0(kind, dep, &slot);
            if (status) {
                CHECK(status == GH_ACTOR_MODEL_UNSUPPORTED && slot == 0xff);
            } else {
                CHECK(slot < 8);
                slots |= 1u << slot;
            }
            result = (result ^ slot) * UINT64_C(1099511628211);
        }
        if (!slots)
            continue;
        char path[24];
        snprintf(path, sizeof(path), "em/em%02x.dat", kind - 0x200);
        size_t size = 0;
        uint8_t *data = load(disc, path, &size);
        CHECK(data);
        ++packs;
        for (unsigned i = 0; i < 8; ++i) {
            if (!(slots & (1u << i)))
                continue;
            gh_bundle_entry md, texture;
            gh_bundle_error model = gh_enemy_bundle_find(data, size, "MD", i, &md);
            gh_bundle_error tm3 = gh_enemy_bundle_find(data, size, "TM3", i, &texture);
            /* 2DE850 selects the second pair for dep 20F. The US EM79
             * actually contains just one. Never substitute its first MD. */
            if (kind == 0x279 && i == 1) {
                CHECK(model == GH_BUNDLE_NOT_FOUND && tm3 == GH_BUNDLE_NOT_FOUND);
                ++absent;
            } else {
                CHECK(!model && !tm3 && md.size && texture.size);
                ++loaded;
            }
        }
        free(data);
    }
    unsigned slot = 17;
    CHECK(gh_enemy_model_occurrence_002ddea0(0x200, 0x200, NULL) == GH_ACTOR_MODEL_ARGUMENT);
    CHECK(gh_enemy_model_occurrence_002ddea0(0x1ff, 0x200, &slot) == GH_ACTOR_MODEL_UNSUPPORTED && slot == 17);
    CHECK(gh_enemy_model_occurrence_002ddea0(0x2aa, 0x200, &slot) == GH_ACTOR_MODEL_UNSUPPORTED && slot == 17);
    CHECK(result == UINT64_C(0xa92098bf3a5fb9ab));
    CHECK(packs == 64 && loaded == 226 && absent == 1);
    puts("PASS original enemy model selector, 43520 queries, 64 packs, 226 asset pairs, missing EM79 pair");
    return 0;
}

#include "r701_wave_position_contract.inc"

int main(int argc,char **argv)
{
    CHECK(!check_r701_wave_position_contract());
    CHECK(argc==2);
    gh_disc *disc;
    CHECK(!gh_disc_open(argv[1],&disc));
    CHECK(!check_model_packs(disc));
    size_t room_size,model_size,language_size;
    uint8_t *room_data=load(disc,"st1/r100.dat",&room_size);
    uint8_t *model_data=load(disc,"em/em02.dat",&model_size);
    uint8_t *language_data=load(disc,"etc/core_usa.bin",&language_size);
    CHECK(room_data&&model_data&&language_data);
    /* 2DE46C uses matching MD/TM3 occurrences in em20 for the two
     * transform dependencies. Reject mismatched flags before entry. */
    {
        size_t length=0;
        uint8_t *em20=load(disc,"em/em20.dat",&length);
        const size_t md_offsets[]={0x19cc0,0x4ee40},tm3_offsets[]={0x7d00,0x3b940};
        CHECK(em20&&length==1240192);
        gh_enemy_request transform={.object_kind=0x220,.entry_number=0xff,.flags=0x01000000};
        for(unsigned alt=0;alt<2;alt++){
            unsigned occurrence=99;
            transform.dependency_kind=0x220+alt;
            CHECK(gh_enemy220_transform_request(&transform,0x101));
            CHECK(!gh_enemy_model_occurrence_002ddea0(0x220,transform.dependency_kind,&occurrence)&&occurrence==alt);
            gh_bundle_entry md,tm3;
            CHECK(!gh_enemy_bundle_find(em20,length,"MD",occurrence,&md)&&md.offset==md_offsets[alt]);
            CHECK(!gh_enemy_bundle_find(em20,length,"TM3",occurrence,&tm3)&&tm3.offset==tm3_offsets[alt]);
        }
        CHECK(!gh_enemy220_transform_request(&transform,0x100));
        transform.flags=0x03000000;CHECK(!gh_enemy220_transform_request(&transform,0x101));
        transform.flags=0x02000000;CHECK(gh_enemy220_transform_request(&transform,0x101));
        CHECK(gh_enemy220_transform_request(&transform,0x105));
        transform.entry_number=20;CHECK(!gh_enemy220_transform_request(&transform,0x101));
        transform.entry_number=0xff;transform.flags=0;CHECK(gh_enemy220_transform_request(&transform,0x101));
        transform.flags=0x01000000;transform.dependency_flags=1;CHECK(!gh_enemy220_transform_request(&transform,0x101));
        transform.dependency_flags=0;transform.dependency_kind=0x222;CHECK(!gh_enemy220_transform_request(&transform,0x101));
        /* Constructor reachability at each unsigned room/chapter boundary.
         * Historical requests remain valid after rank changes; no MT is used. */
        static const struct {
          uint16_t room;
          unsigned mask;
        } domains[] = {{0, 3},     {0xff, 3},  {0x100, 1}, {0x101, 3}, {0x105, 3}, {0x106, 3},
                       {0x1ff, 3}, {0x200, 3}, {0x2ff, 3}, {0x300, 7}, {0x301, 7}, {0xffff, 7}};
        static const uint32_t flags[] = {0,           0x01000000u, 0x02000000u, 0x00400000u, 1u,
                                         0x03000000u, 0x01400000u, 0x02400000u, 0xffffffffu};
        for (unsigned room = 0; room < sizeof(domains) / sizeof(*domains); room++) {
          CHECK(gh_transform_dependency_mask(domains[room].room) == domains[room].mask);
          for (unsigned f = 0; f < sizeof(flags) / sizeof(*flags); f++)
            for (unsigned dep = 0x21f; dep <= 0x223; dep++) {
              transform.dependency_kind = (uint16_t)dep;
              transform.flags = flags[f];
              const int expected =
                  f < 4 && dep >= 0x220 && dep <= 0x222 && !!(domains[room].mask & (1u << (dep - 0x220)));
              CHECK(gh_enemy220_transform_request(&transform, domains[room].room) == expected);
            }
        }
        CHECK(gh_transform_select_dependency(0x100, 5, 2) == 0x220);
        CHECK(gh_transform_select_dependency(0x101, 5, 0) == 0x221);
        CHECK(gh_transform_select_dependency(0x105, 1, 2) == 0x220);
        CHECK(gh_transform_select_dependency(0x106, 5, 2) == 0x221);
        CHECK(gh_transform_select_dependency(0x2ff, 1, 2) == 0x221);
        CHECK(gh_transform_select_dependency(0x300, 1, 2) == 0x222);
        CHECK(gh_transform_select_dependency(0xffff, 5, UINT32_MAX) == 0x220);
        transform =
            (gh_enemy_request){.object_kind = 0x220, .dependency_kind = 0x222, .entry_number = 0xff};
        CHECK(gh_enemy220_transform_request(&transform, 0x300));
        transform.object_kind = 0x221;
        CHECK(!gh_enemy220_transform_request(&transform, 0x300));
        transform.object_kind = 0x220;
        transform.appearance = 1;
        CHECK(!gh_enemy220_transform_request(&transform, 0x300));
        transform.appearance = 0;
        transform.dependency_flags = 1;
        CHECK(!gh_enemy220_transform_request(&transform, 0x300));
        transform.dependency_flags = 0;
        transform.entry_number = 0;
        CHECK(!gh_enemy220_transform_request(&transform, 0x300));
        free(em20);
    }
    /* Actual R101 row 0 uses the original dependency-203 appearance-1 pair. */
    size_t r101_bytes;
    uint8_t *r101=load(disc,"st1/r101.dat",&r101_bytes);
    gh_bundle r101_bundle;
    gh_bundle_entry r101_ems;
    CHECK(r101&&!gh_bundle_open(r101,r101_bytes,&r101_bundle)&&!gh_bundle_find(&r101_bundle,"EMS",0,&r101_ems));
    CHECK(word(r101_ems.bytes+4)==35);
    gh_bundle_entry r101_records=r101_ems;
    r101_records.bytes+=12;r101_records.size-=12;
    uint8_t r101_save[0x60c]={0};
    gh_room_state r101_page={.active=r101_save,.size=sizeof(r101_save)};
    uint32_t r101_frontier;
    CHECK(!gh_em_room_table_write_002bede8(&r101_page,35,&r101_records,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&r101_frontier));
    gh_enemy_request r101_req;
    int r101_spawn;int16_t r101_hp;
    CHECK(!gh_enemy_request_from_room_00294ca0(&r101_page,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
        &r101_req,&r101_spawn,&r101_hp,&r101_frontier)&&r101_spawn);
    CHECK(r101_req.entry_number==0&&r101_req.appearance==1&&r101_req.dependency_kind==0x203);
    CHECK(gh_enemy202_is_room_supported_profile(&r101_req,0x101)&&!gh_enemy202_is_room_supported_profile(&r101_req,0x100));
    const gh_object_view r101_model={.bytes=model_data,.size=model_size,.file_extent=model_size,.file_extent_known=1,.kind=0x202};
    /* Decode the actual R100 final pair, retaining SetEm's placement bit. */
    {
      gh_bundle bundle;
      gh_bundle_entry ems;
      CHECK(!gh_bundle_open(room_data, room_size, &bundle) && !gh_bundle_find(&bundle, "EMS", 0, &ems));
      const unsigned count = word(ems.bytes + 4);
      CHECK(count <= 64 && ems.size >= 12 + count * 64);
      ems.bytes += 12;
      ems.size -= 12;
      uint8_t saved[0x60c] = {0};
      gh_room_state page = {.active = saved, .size = sizeof(saved)};
      uint32_t frontier = 0;
      CHECK(!gh_em_room_table_write_002bede8(&page, count, &ems, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
                                             &frontier));
      unsigned found = 0;
      for (unsigned row = 0; row < count; row++) {
        const uint8_t *record = page.active + 12 + row * 24;
        if (record[0x13] != 0x21 && record[0x13] != 0x22)
          continue;
        const unsigned second = record[0x13] == 0x22;
        CHECK(word(record + 8) == 0x84000000u);
        CHECK(!gh_enemy_set_data_flags_00295498(&page, record[0x13], 0x04000000u));
        gh_enemy_request request;
        int spawn;
        int16_t hp;
        CHECK(!gh_enemy_request_from_room_00294ca0(&page, row, GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
                                                   &request, &spawn, &hp, &frontier) &&
              spawn);
        CHECK(request.object_kind == 0x202 && request.appearance == 6 &&
              request.dependency_kind == (second ? 0x20a : 0x203) && !request.dependency_flags &&
              request.flags == 0x04000000u);
        gh_enemy_initial_motion_selection selected;
        CHECK(gh_enemy202_is_room_supported_profile(&request, 0x100) &&
              gh_enemy202_is_room_supported_profile(&request, 0x105));
        CHECK(!gh_enemy202_appearance6_select_00203c78(&request, &r101_model, &selected));
        const size_t directory = second ? 0x828 : 0x648;
        CHECK(selected.motion_offset == word(model_data + directory) &&
              selected.sequence_offset == word(model_data + directory + 4) && !selected.main_state &&
              selected.substate == 2 && !selected.phase && !selected.phase_detail);
        unsigned occurrence = 99;
        CHECK(!gh_enemy_model_occurrence_002ddea0(0x202, request.dependency_kind, &occurrence) &&
              occurrence == (second ? 2u : 1u));
        gh_bundle_entry md, tm3;
        CHECK(!gh_enemy_bundle_find(model_data, model_size, "MD", occurrence, &md) &&
              !gh_enemy_bundle_find(model_data, model_size, "TM3", occurrence, &tm3));
        ++found;
      }
      CHECK(found == 2);
      const uint16_t dependencies[] = {0x200, 0x202, 0x203, 0x20a};
      for (unsigned i = 0; i < 4; i++)
        for (unsigned flags = 0; flags < 2; flags++) {
          gh_enemy_request request = {.object_kind = 0x202,
                                      .dependency_kind = dependencies[i],
                                      .appearance = 6,
                                      .entry_number = 63,
                                      .flags = flags ? 0x04000000u : 0};
          gh_enemy_initial_motion_selection selected;
          CHECK(gh_enemy202_is_room_supported_profile(&request, 0x105) &&
                !gh_enemy202_appearance6_select_00203c78(&request, &r101_model, &selected));
          const size_t directory = i == 0 ? 0x98 : i == 3 ? 0x828 : 0x648;
          CHECK(selected.motion_offset == word(model_data + directory) &&
                selected.sequence_offset == word(model_data + directory + 4) && selected.substate == 2);
          gh_object_view short_resource = r101_model;
          short_resource.file_extent = directory + 7;
          CHECK(gh_enemy202_appearance6_select_00203c78(&request, &short_resource, &selected) ==
                GH_ACTOR_MODEL_BOUNDS);
          gh_enemy_request bad = request;
          bad.entry_number = 64;
          CHECK(!gh_enemy202_is_room_supported_profile(&bad, 0x105));
          CHECK(gh_enemy202_appearance6_select_00203c78(&bad, &r101_model, &selected) ==
                GH_ACTOR_MODEL_UNSUPPORTED);
          bad = request;
          bad.dependency_flags = 1;
          CHECK(!gh_enemy202_is_room_supported_profile(&bad, 0x105));
          CHECK(gh_enemy202_appearance6_select_00203c78(&bad, &r101_model, &selected) ==
                GH_ACTOR_MODEL_UNSUPPORTED);
          bad = request;
          bad.object_kind = 0x203;
          CHECK(gh_enemy202_appearance6_select_00203c78(&bad, &r101_model, &selected) ==
                GH_ACTOR_MODEL_UNSUPPORTED);
          bad = request;
          bad.dependency_kind = 0x20b;
          CHECK(gh_enemy202_appearance6_select_00203c78(&bad, &r101_model, &selected) ==
                GH_ACTOR_MODEL_UNSUPPORTED);
          for (unsigned bit = 0; bit < 32; bit++)
            if (bit != 26) {
              bad = request;
              bad.flags |= UINT32_C(1) << bit;
              CHECK(!gh_enemy202_is_room_supported_profile(&bad, 0x105));
              CHECK(gh_enemy202_appearance6_select_00203c78(&bad, &r101_model, &selected) ==
                    GH_ACTOR_MODEL_UNSUPPORTED);
            }
        }
    }
    gh_enemy_initial_motion_selection r101_motion;
    CHECK(!gh_enemy202_appearance1_select_00203a9c(&r101_req,&r101_model,&r101_motion));
    CHECK(r101_motion.motion_offset==word(model_data+0x3fc)&&r101_motion.sequence_offset==word(model_data+0x400)&&
        r101_motion.substate==1&&r101_motion.phase_detail==2);
    static const unsigned expected_rows[]={0,2,4,7,8,9};
    static const unsigned expected_stamps[]={0,5,9,12,13,15};
    unsigned eligible=0;
    for(unsigned row=0;row<35;++row){
        CHECK(!gh_enemy_request_from_room_00294ca0(&r101_page,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
            &r101_req,&r101_spawn,&r101_hp,&r101_frontier));
        if(!r101_spawn)continue;
        CHECK(eligible<sizeof(expected_rows)/sizeof(*expected_rows)&&row==expected_rows[eligible]&&
            r101_req.entry_number==expected_stamps[eligible++]&&gh_enemy202_is_room_supported_profile(&r101_req,0x101));
        if(r101_req.appearance==4){
            CHECK(!gh_enemy202_appearance4_select_00203a18(&r101_req,&r101_model,&r101_motion));
            CHECK(r101_motion.motion_offset==word(model_data+0x40c)&&r101_motion.sequence_offset==word(model_data+0x410)&&
                r101_motion.substate==1&&r101_motion.phase_detail==1);
        }
    }
    CHECK(eligible==sizeof(expected_rows)/sizeof(*expected_rows));
    /* Decode wave three through the actual R101 EMS table, including
     * the two trailing members of each four-actor group. Keep the
     * saved page intact for the other deferred request checks below. */
    unsigned members=0,equipped=0;
    for(unsigned row=0;row<35;row++){
        const uint8_t *record=r101_page.active+12+row*24;
        unsigned stamp=record[0x13];
        const int md3=record[0x10]==6&&record[0x11]==0xf;
        CHECK(!!gh_enemy202_is_r101_em0f_stamp(stamp)==md3);
        /* Fourth-wave stamp 31 is a level-dependent member of the
         * equipped set. The EMS request is still EM00, before exchange. */
        const int wave4=record[0x10]==6&&!record[0x11]&&word(record+12)==1;
        CHECK(!!gh_enemy202_is_r101_wave4_stamp(stamp)==wave4);
        if(wave4){
            CHECK(stamp>=30&&stamp<=38&&!(equipped&(1u<<(stamp-30))));
            equipped|=1u<<(stamp-30);
            const uint32_t flags=word(record+8);
            CHECK(flags==0x80000000u&&!gh_enemy_set_data_flags_00295498(&r101_page,stamp,0));
            gh_enemy_request request={0};
            CHECK(!gh_enemy_request_from_room_00294ca0(&r101_page,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
                &request,&r101_spawn,&r101_hp,&r101_frontier)&&r101_spawn);
            CHECK(request.entry_number==stamp&&request.appearance==6&&request.dependency_kind==0x200&&
                  request.dependency_flags==1&&gh_enemy202_is_room_supported_profile(&request,0x101));
            request.dependency_flags=0;
            /* Plain EM00 uses the ordinary appearance6 constructor too. */
            CHECK(gh_enemy202_is_room_supported_profile(&request,0x101));
            request.dependency_flags=1;request.dependency_kind=0x227;
            CHECK(!gh_enemy202_is_room_supported_profile(&request,0x101));
            CHECK(!gh_enemy_set_data_flags_00295498(&r101_page,stamp,flags)&&word(record+8)==flags);
        }
        if(!md3)continue;
        CHECK(stamp>=26&&stamp<38&&!(members&(1u<<(stamp-26))));
        members|=1u<<(stamp-26);
        const uint32_t saved_flags=word(record+8);
        CHECK(saved_flags==0x80000000u&&!gh_enemy_set_data_flags_00295498(&r101_page,stamp,0));
        gh_enemy_request request={0};
        CHECK(!gh_enemy_request_from_room_00294ca0(&r101_page,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
            &request,&r101_spawn,&r101_hp,&r101_frontier)&&r101_spawn);
        CHECK(request.entry_number==stamp&&request.appearance==6&&request.dependency_kind==0x20f&&
              gh_enemy202_is_room_supported_profile(&request,0x101)&&
              !gh_enemy202_is_room_supported_profile(&request,0x102));
        unsigned occurrence=0;
        CHECK(!gh_enemy_model_occurrence_002ddea0(request.object_kind,request.dependency_kind,&occurrence)&&occurrence==3);
        request.dependency_flags=1;
        CHECK(!gh_enemy202_is_room_supported_profile(&request,0x101));
        request.dependency_flags=0;request.entry_number=33;
        CHECK(!gh_enemy202_is_room_supported_profile(&request,0x101));
        CHECK(!gh_enemy_set_data_flags_00295498(&r101_page,stamp,saved_flags)&&word(record+8)==saved_flags);
    }
    CHECK(members==0xf0fu&&!gh_enemy202_is_r101_em0f_stamp(UINT32_MAX));
    CHECK(equipped==0x103u&&!gh_enemy202_is_r101_wave4_stamp(UINT32_MAX));
    for(unsigned i=0;i<256;i++){
        CHECK(!!gh_enemy202_is_r101_em0f_stamp(i)==((i>=26&&i<=29)||(i>=34&&i<=37)));
        CHECK(!!gh_enemy202_is_r101_wave4_stamp(i)==(i==30||i==31||i==38));
    }
    /* Decode all four actual deferred requests via the original RoomSave
     * setter/quantizer. No R100 same-stamp request is substituted. */
    gh_enemy_request deferred_requests[4];
    static const uint8_t deferred_stamps[]={18,20,19,21};
    for(unsigned i=0;i<4;++i){
        unsigned row=0;for(;row<35&&r101_page.active[12+row*24+0x13]!=deferred_stamps[i];++row){}
        CHECK(row<35&&word(r101_page.active+12+row*24+8)==0x80000000u);
        CHECK(!gh_enemy_set_data_flags_00295498(&r101_page,deferred_stamps[i],0));
        CHECK(!gh_enemy_request_from_room_00294ca0(&r101_page,row,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,
            deferred_requests+i,&r101_spawn,&r101_hp,&r101_frontier)&&r101_spawn);
        CHECK(!deferred_requests[i].appearance&&!deferred_requests[i].flags&&
            deferred_requests[i].dependency_kind==(i==1?0x20au:i==2?0x203u:0x200u)&&
            deferred_requests[i].dependency_flags==(i==3?1u:0u));
    }
    free(r101);

    size_t r102_bytes;
    uint8_t *r102=load(disc,"st1/r102.dat",&r102_bytes);
    gh_bundle r102_bundle;
    gh_bundle_entry r102_ems;
    CHECK(r102&&!gh_bundle_open(r102,r102_bytes,&r102_bundle)&&
        !gh_bundle_find(&r102_bundle,"EMS",0,&r102_ems)&&word(r102_ems.bytes+4)==34);
    r102_ems.bytes+=12;
    r102_ems.size-=12;
    uint8_t r102_save[0x60c]={0};
    gh_room_state r102_page={.active=r102_save,.size=sizeof(r102_save)};
    const gh_em_numeric_policy numeric=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE;
    CHECK(!gh_em_room_table_write_002bede8(&r102_page,34,&r102_ems,numeric,&r101_frontier));
    struct r102_motion_case {
        unsigned row, stamp, appearance, dependency, flags, dependency_flags;
        size_t motion, sequence;
        uint8_t substate, detail;
    };
    static const struct r102_motion_case r102_cases[]={
        {2,2,5,0x20a,0x10000000u,0,0x393d40,0x395140,1,3},
        {3,3,1,0x200,0,0,0x20ce40,0x20e000,1,2},
        {4,4,0,0x200,0,1,0x1792c0,0x17bd00,1,0},
        {13,15,2,0x200,0,1,0x212e00,0x2154c0,0x71,0},
        {16,18,0,0x20f,0x10000000u,0,0x44b080,0x44b080,1,0},
    };
    gh_enemy_request runner_request={0};
    for(size_t i=0;i<sizeof(r102_cases)/sizeof(r102_cases[0]);++i){
        const struct r102_motion_case *expected=&r102_cases[i];
        gh_enemy_request req;
        int spawn;
        int16_t hp;
        CHECK(!gh_enemy_request_from_room_00294ca0(&r102_page,expected->row,numeric,
            &req,&spawn,&hp,&r101_frontier)&&spawn);
        CHECK(req.entry_number==expected->stamp&&req.appearance==expected->appearance&&
            req.dependency_kind==expected->dependency&&req.flags==expected->flags&&
            req.dependency_flags==expected->dependency_flags);
        /* The plain EM00/df1 packet shares the original constructor across
         * rooms; the other authored appearance/feature profiles stay scoped. */
        CHECK(gh_enemy202_is_room_supported_profile(&req,0x102)&&
            gh_enemy202_is_room_supported_profile(&req,0x105)==(expected->stamp==4));
        gh_enemy_initial_motion_selection motion;
        gh_actor_model_status status;
        switch(req.appearance){
        case 0: status=gh_enemy202_appearance0_select_0020393c(&req,&r101_model,&motion); break;
        case 1: status=gh_enemy202_appearance1_select_00203a9c(&req,&r101_model,&motion); break;
        case 2: status=gh_enemy202_appearance2_select_00203c38(&req,&r101_model,&motion); break;
        default: status=gh_enemy202_appearance5_select_00203b3c(&req,&r101_model,&motion); break;
        }
        CHECK(!status&&motion.motion_offset==expected->motion&&motion.sequence_offset==expected->sequence&&
            !motion.main_state&&motion.substate==expected->substate&&!motion.phase&&motion.phase_detail==expected->detail);
        if(expected->stamp==18)runner_request=req;
    }
    gh_enemy_request mount_requests[3];
    for(unsigned i=0;i<3;i++){
        const unsigned row=29+i;
        const uint8_t stamp=(uint8_t)(0x20+i);
        const uint16_t dependency[]={0x202,0x200,0x203};
        uint8_t *record=r102_page.active+12+row*24;
        CHECK(record[0x13]==stamp&&record[0x10]==6&&(word(record+8)&0x80000000u));
        CHECK(!gh_enemy_set_data_flags_00295498(&r102_page,stamp,0));
        gh_enemy_request *req=mount_requests+i;
        int spawn;
        int16_t hp;
        CHECK(!gh_enemy_request_from_room_00294ca0(&r102_page,row,numeric,req,&spawn,&hp,&r101_frontier)&&spawn);
        CHECK(req->entry_number==stamp&&req->dependency_kind==dependency[i]&&req->appearance==6&&
            gh_enemy202_is_room_supported_profile(req,0x102)&&gh_enemy202_is_room_supported_profile(req,0x105));
        gh_enemy_initial_motion_selection selected;
        CHECK(!gh_enemy202_appearance6_select_00203c78(req,&r101_model,&selected));
        const size_t offset=i==1?0x98:0x648;
        CHECK(selected.motion_offset==word(model_data+offset)&&selected.sequence_offset==word(model_data+offset+4)&&
            !selected.main_state&&selected.substate==2&&!selected.phase&&!selected.phase_detail);
        const float ground[3]={4.25f,-1.5f,-72.0f};
        CHECK(!gh_enemy_set_data_position_00295380(&r102_page,stamp,ground)&&
            !gh_enemy_set_data_appearance_00295458(&r102_page,stamp,0));
        CHECK(word(record)==0xffe20055u&&(uint16_t)word(record+4)==(uint16_t)-1440);
        gh_enemy_request reloaded;
        CHECK(!gh_enemy_request_from_room_00294ca0(&r102_page,row,numeric,&reloaded,&spawn,&hp,&r101_frontier)&&
            spawn&&!reloaded.appearance&&gh_enemy202_is_room_supported_profile(&reloaded,0x102));
    }
    gh_bundle room_bundle,language;
    gh_bundle_entry ems,idd;
    CHECK(!gh_bundle_open(room_data,room_size,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems));
    CHECK(!gh_bundle_open(language_data,language_size,&language)&&!gh_id_find_language_data(&language,&idd));
    size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);
    uint8_t *elf=malloc(elf_size);
    CHECK(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));
    CHECK(!check_chase_directory(elf,elf_size));
    CHECK(!check_grab_directory(elf,elf_size));
    CHECK(!check_attack_directory(elf,elf_size));

    gh_heap *heap;
    gh_room_pools pools={0};
    gh_game_init_state *init=calloc(1,sizeof(*init));
    gh_id_state *id=calloc(1,sizeof(*id));
    gh_enemy_actor *first=calloc(1,sizeof(*first)),*second=calloc(1,sizeof(*second));
    CHECK(init&&id&&first&&second&&!gh_heap_create(64*1024*1024,&heap));
    CHECK(!gh_game_room_pools_initialize_002a5d80(&pools,&room_bundle,heap));
    gh_game_init_state_initialize(init);
    uint32_t frontier;
    CHECK(!gh_hitarea_objects_construct_001fde00(init,&frontier));
    gh_boot_work work={.room=0x100,.phase569=2};
    /* Original Work bit disables enemy SE in this CPU-only fixture. */
    memcpy((uint8_t *)&work+0x5e4,&(uint32_t){0x20000000},4);
    uint8_t save_bytes[GH_CORE_SAVE_BYTES],game_state=0;
    gh_core_save_view save={save_bytes,sizeof(save_bytes)};
    float rate=1;
    CHECK(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&game_state,&rate,save));
    gh_id_runtime *runtime;
    gh_game_cockpit *cockpit;
    CHECK(!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&runtime));
    CHECK(!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
    CHECK(!gh_game_cockpit_create(runtime,id,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));

    gh_game_math_globals math={0};
    gh_motion_ik_globals ik={0};
    gh_camera_envelope camera={0};
    gh_enemy_node_names names={0};
    CHECK(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
    CHECK(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size)&&!gh_game_camera_envelope_from_elf(&camera,elf,elf_size,&frontier));
    CHECK(!gh_enemy_node_names_from_elf(&names,elf,elf_size));
    gh_game_world_light light={0};
    gh_game_scene_tables actors={0};
    gh_collision_pairs pairs={0};
    gh_game_collision_solids solids={0};
    CHECK(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&room_bundle,heap));
    CHECK(!gh_scene_actors_0012e670(&actors,&room_bundle));
    CHECK(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
    gh_game_collision_solids_reset_00134690(&solids);

    gh_stage_slots global_slots={0},room_slots={0};
    gh_game_objects *global,*room_objects;
    int pinned;
    CHECK(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&room_objects));
    CHECK(!gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));
    CHECK(!gh_game_objects_add_pinned_001fece0(room_objects,0x202,model_data,model_size,&pinned)&&pinned);
    CHECK(!gh_game_objects_set_file_extent(room_objects,0x202,model_data,model_size));
    gh_game_prepare prepare={0};
    gh_room_state room;
    gh_em_scene_placements em={0};
    int loaded;
    CHECK(!gh_game_prepare_002a5d40(&prepare,save,0x100,&game_state)&&!gh_room_state_select_002bebc8(&prepare,0x100,0,&room));
    CHECK(!gh_em_scene_load_native_00294b98(&em,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);
    gh_enemy_request row0,row2;
    int spawn;
    int16_t saved;
    CHECK(!gh_enemy_request_from_room_00294ca0(&room,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&row0,&spawn,&saved,&frontier)&&spawn);
    CHECK(!gh_enemy_request_from_room_00294ca0(&room,1,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&row2,&spawn,&saved,&frontier)&&!spawn);
    CHECK(!gh_enemy_request_from_room_00294ca0(&room,2,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&row2,&spawn,&saved,&frontier)&&spawn);
    CHECK(gh_enemy202_is_row2_profile(&row2)&&row2.entry_number==3);

    uint8_t scenario=0,serial=255;
    gh_enemy_actor_bindings bindings={.entry={.boot_elf=elf,.boot_elf_bytes=elf_size,.init=init,.pools=&pools,.global_objects=global,
        .room_objects=room_objects,.work=&work,.room_heap=heap,.packet_heap=heap,.fog_rgb=light.scalar+4,
        .save=save,.scenario14=&scenario,.factory_serial=&serial,.policy=GH_STATIC_BINARY32_REFERENCE},
        .cockpit=cockpit,.ik=&ik,.actors=&actors,.atan_coeff=camera.atan_coeff,.canonical_rate=&rate,
        .solids=&solids,.default_heap=heap,.node_names=&names,.shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},
        .numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE};
    size_t baseline=gh_heap_used(heap);
    gh_game_title_player *first_object,*second_object;
    CHECK(!fesetround(FE_TOWARDZERO));
    CHECK(!gh_enemy_actor_enter_002905d0(first,&bindings,&row0,0,0,&first_object)&&first_object==&first->entry.object);
    gh_actor_motion_status status=gh_enemy_actor_enter_002905d0(second,&bindings,&row2,0,0,&second_object);
    if(status) fprintf(stderr,"row2 status %d frontier %08x stage %u\n",status,second->frontier,second->stage);
    CHECK(!status&&second_object==&second->entry.object&&second->final.complete);
    const uint8_t *bytes=second_object->view.bytes;
    CHECK(second->entry.resource.bytes==first->entry.resource.bytes&&first->entry.resource.bytes==model_data);
    CHECK(second->entry.initialize.model.model.part_count==30&&second->entry.initialize.model.model.script.mesh_count==9);
    CHECK(second->entry.initialize.model.occurrence==0&&second->hp.hp==74&&bytes[0x2f5]==0x71);
    CHECK(word(bytes+0x17d0)==1&&word(bytes+0x118)==0x3f88f5c3&&second->solids.sphere->radius_bits==0x3f000000);
    CHECK(bytes[0x17b8]==1&&bytes[0x17b9]==1&&bytes[0x17ba]==1&&bytes[0x17bb]==1&&bytes[0x17bc]==1&&bytes[0x17bd]==1);
    const uint32_t expected_body[]={body_radius_oracle(0x3f88f5c3,0x3ecccccd),body_radius_oracle(0x3f88f5c3,0x3e99999a)};
    unsigned first_radius=0;
    for(unsigned i=0;i<4;i++) {
        const uint8_t *node;
        gh_collision_pair_shape shape;
        CHECK(!gh_hitarea_node_at(&second->hitareas.units[0],i,&node,&shape));
        uint32_t actual_radius=word(shape.record+0x1f0);
        CHECK(actual_radius==expected_body[0]||actual_radius==expected_body[1]);
        first_radius+=actual_radius==expected_body[0];
    }
    CHECK(first_radius==1&&fegetround()==FE_TOWARDZERO);
    CHECK(init->enemy_actors[0]==first_object&&init->enemy_actors[1]==second_object&&init->enemy_next[0]==1&&init->enemy_prev[1]==0);
    CHECK(word(init->enemies+0x508)==2&&word(init->enemies+0x50c)==1&&serial==1&&solids.unit_count==2);
    void *registered=NULL;
    CHECK(!gh_room_object_lookup(&pools,second->entry.handle,GH_ROOM_OBJECT_ENEMY,&second->entry,&registered)&&registered==second_object);
    gh_game_mt random=init->random;
    CHECK(!gh_enemy_actor_enter_002905d0(second,&bindings,&row2,0,0,&second_object)&&second_object==&second->entry.object);
    CHECK(!memcmp(&random,&init->random,sizeof(random))&&serial==1);
    gh_enemy_actor *extra=calloc(2,sizeof(*extra));
    CHECK(extra);
    const unsigned occurrences[]={4,1};
    const unsigned scales[]={0x3f87ae14,0x3f8ccccd};
    for(unsigned i=0;i<2;i++) {
        gh_enemy_request request;
        gh_game_title_player *object;
        CHECK(!gh_enemy_request_from_room_00294ca0(&room,i+3,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&request,&spawn,&saved,&frontier)&&spawn);
        CHECK(request.entry_number==i+4&&request.dependency_kind==i+0x202&&gh_enemy202_is_r100_appearance2_profile(&request));
        status=gh_enemy_actor_enter_002905d0(&extra[i],&bindings,&request,0,0,&object);
        if(status)fprintf(stderr,"row%u status %d frontier %08x stage %u\n",i+3,status,extra[i].frontier,extra[i].stage);
        CHECK(!status&&object==&extra[i].entry.object&&extra[i].final.complete);
        const uint8_t *p=object->view.bytes;
        CHECK(extra[i].entry.initialize.model.occurrence==occurrences[i]&&extra[i].hp.hp==74&&p[0x2f5]==0x71);
        CHECK(word(p+0x17d0)==i+2&&word(p+0x118)==scales[i]&&p[0x17b9]==0&&p[0x17ba]==1&&p[0x17bc]==1);
        CHECK(init->enemy_actors[i+2]==object&&init->enemy_prev[i+2]==i+1);
    }
    CHECK(word(init->enemies+0x508)==4&&solids.unit_count==4&&serial==3);
    CHECK(!gh_enemy_actor_shutdown_native(&extra[0])&&!gh_enemy_actor_shutdown_native(&extra[1]));
    CHECK(init->enemy_actors[1]==second_object&&init->enemy_next[1]==255&&solids.unit_count==2);
    free(extra);
    CHECK(!gh_enemy_actor_shutdown_native(first));
    CHECK(!init->enemy_actors[0]&&init->enemy_actors[1]==second_object&&init->enemy_top==init->enemy_last&&init->enemy_prev[1]==255);
    CHECK(word(init->enemies+0x508)==1&&word(init->enemies+0x50c)==1&&solids.unit_count==1);
    CHECK(!gh_enemy_actor_shutdown_native(second));
    CHECK(!init->enemy_top&&!init->enemy_last&&gh_collision_solid_units_empty(&solids)&&!gh_collision_pair_shapes_have_live(&pairs));
    CHECK(gh_heap_used(heap)==baseline);
    work.room=0x102;
    gh_scene_ray_triangle_state_release(&actors);
    CHECK(!gh_scene_actors_0012e670(&actors,&r102_bundle));
    gh_enemy_actor *runner=calloc(1,sizeof(*runner));
    gh_game_title_player *runner_object;
    CHECK(runner&&!gh_enemy_actor_enter_002905d0(runner,&bindings,&runner_request,0,0,&runner_object));
    CHECK(runner_object==&runner->entry.object);
    _Alignas(16) uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};
    gh_title_player_view player;
    CHECK(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
    memcpy(player.alias_f0,runner_object->view.alias_f0,12);
    uint8_t *raw=runner_object->view.bytes;
    memcpy(raw+0x16a0,runner_object->view.alias_f0,12);
    memcpy(raw+0x16b0,runner_object->view.alias_f0,12);
    memcpy(raw+0x16c4,&(uint32_t){11},4);
    memcpy(raw+0x2f4,&(uint32_t){0x1300},4);
    gh_enemy202_move runner_move={.stage=10,.pending_ai_pc=0x218c48};
    gh_game_pl_camera runner_camera={0};
    CHECK(!gh_game_camera_construct_pl_00139bc8(&runner_camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
    init->active_camera=&init->camera;
    float eye[4],watch[4];
    memcpy(eye,raw+0xb0,12);eye[1]+=4;eye[3]=1;
    memcpy(watch,eye,sizeof(watch));watch[2]+=3;
    memcpy(runner_camera.fields+0x210,eye,sizeof(eye));
    memcpy(runner_camera.fields+0x200,watch,sizeof(watch));
    gh_object_opacity_environment opacity={.init=init,.camera=&runner_camera,.current_player=&player,.player_binding_known=1};
    uint8_t runner_before[GH_EM202_BYTES];
    memcpy(runner_before,raw,sizeof(runner_before));
    const gh_actor_motion initial_motion=runner->motion.motion;
    size_t core_size;
    uint8_t *core=load(disc,"etc/core.dat",&core_size);
    gh_game_effects *effects=calloc(1,sizeof(*effects));
    uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
    CHECK(core&&effects&&esp&&emit&&
        !gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,core,core_size,&r102_bundle));
    const gh_effect_create_bindings effect_bind={
        .storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},
        .work=&work,.random=&init->random,.atan_coeff=camera.atan_coeff};
    CHECK(!gh_enemy202_move_bind_impact(&runner_move,&effect_bind)&&
          !gh_enemy202_move_bind_opacity(&runner_move,&opacity));
    status=gh_enemy202_move_00208be0(&runner_move,runner,&player,elf,elf_size);
    if(status)fprintf(stderr,"R102 stamp18 route mode11 status %u pc %08x stage %u\n",status,runner_move.frontier,runner_move.substate67_stage);
    CHECK(!status&&runner_move.original_returned&&word(raw+0x2f4)==0x1400&&!word(raw+0x16c0));
    gh_effect_view est;
    gh_effect_emitter_view attached;
    CHECK(!gh_effect_est_at_00306030(effects,0x58,0x5d,&est)&&word(est.bytes+4)==1&&
        !gh_effect_create_emitter_at(effects,0,&attached)&&attached.initialized&&
        attached.actor==&runner_object->view&&attached.record.bytes==est.bytes+16&&
        attached.model&&attached.part==attached.model->parts&&gh_effect_player_attachment_emitter_is_bound(&attached));
    CHECK((word(raw+0x3ac)>>16)==1&&word(raw+0x3b0)==0x5d58&&
        !word(raw+0x3b4)&&word(raw+0x3b8)==0x05ff);
    /* Replay each phase with the same loaded SM and sequence state. */
    memcpy(raw,runner_before,sizeof(runner_before));
    runner->motion.motion=initial_motion;
    memcpy(raw+0x2f4,&(uint32_t){0x1400},4);
    runner_move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x21a218};
    CHECK(!gh_enemy202_move_bind_impact(&runner_move,&effect_bind)&&
          !gh_enemy202_move_bind_opacity(&runner_move,&opacity));
    status=gh_enemy202_move_00208be0(&runner_move,runner,&player,elf,elf_size);
    if(status)fprintf(stderr,"R102 stamp18 wait status %u pc %08x stage %u\n",status,runner_move.frontier,runner_move.substate67_stage);
    CHECK(!status&&runner_move.original_returned&&word(raw+0x2f4)==0x11400);
    memcpy(raw,runner_before,sizeof(runner_before));
    runner->motion.motion=initial_motion;
    memcpy(raw+0x16c4,&(uint32_t){12},4);
    memcpy(raw+0x2f4,&(uint32_t){0x1300},4);
    runner_move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x218c48};
    CHECK(!gh_enemy202_move_bind_impact(&runner_move,&effect_bind)&&
          !gh_enemy202_move_bind_opacity(&runner_move,&opacity));
    status=gh_enemy202_move_00208be0(&runner_move,runner,&player,elf,elf_size);
    CHECK(!status&&runner_move.original_returned&&word(raw+0x2f4)==0x0a1300);
    memcpy(raw,runner_before,sizeof(runner_before));
    runner->motion.motion=initial_motion;
    memcpy(raw+0x16c4,&(uint32_t){12},4);
    memcpy(raw+0x2f4,&(uint32_t){0x0a1300},4);
    runner_move=(gh_enemy202_move){.stage=10,.pending_ai_pc=0x218c48};
    CHECK(!gh_enemy202_move_bind_impact(&runner_move,&effect_bind)&&
          !gh_enemy202_move_bind_opacity(&runner_move,&opacity));
    status=gh_enemy202_move_00208be0(&runner_move,runner,&player,elf,elf_size);
    CHECK(!status&&runner_move.original_returned&&word(raw+0x2f4)==0x0b1300&&
        (word(raw+0x568)&0xffffu)==149);
    gh_effect_create_forget_on_owner_destroy(effects);
    free(esp);free(emit);free(effects);free(core);
    CHECK(!gh_enemy_actor_shutdown_native(runner));
    free(runner);
    gh_enemy_actor *passenger=calloc(1,sizeof(*passenger));
    CHECK(passenger);
    for(unsigned i=0;i<3;i++){
        gh_game_title_player *object;
        gh_actor_motion_status entered=gh_enemy_actor_enter_002905d0(passenger,&bindings,mount_requests+i,0,0,&object);
        if(entered)fprintf(stderr,"R102 mount stamp %u entry status %u pc %08x\n",0x20+i,entered,passenger->frontier);
        CHECK(!entered&&object==&passenger->entry.object&&object->view.bytes[0x1650]==6&&
            word(object->view.bytes+0x2f4)==0x00000200u);
        uint8_t *passenger_bytes=object->view.bytes;
        const uint32_t flags=word(passenger_bytes+0x16d0)|0x20000000u;
        memcpy(passenger_bytes+0x16d0,&flags,4); /* Actual 272570 StartAction sets this bit. */
        gh_enemy202_move arrival={0};
        CHECK(!gh_enemy202_move_bind_opacity(&arrival,&opacity));
        gh_actor_motion_status moved=gh_enemy202_move_00208be0(&arrival,passenger,&player,elf,elf_size);
        if(moved)fprintf(stderr,"R102 mount stamp %u first Move status %u pc %08x phase %u\n",
            0x20+i,moved,arrival.frontier,arrival.substate67_stage);
        CHECK(!moved&&arrival.original_returned&&word(passenger_bytes+0x2f4)==0x00007500u&&
            word(passenger_bytes+0x6d0)==word(object->view.alias_f0)&&
            word(passenger_bytes+0x6d4)==word(passenger_bytes+0x5c4)&&
            word(passenger_bytes+0x6d8)==word(object->view.alias_f0+8)&&
            word(passenger_bytes+0x6e0)==word(passenger_bytes+0x104));
        gh_enemy202_move flight={0};
        CHECK(!gh_enemy202_move_bind_opacity(&flight,&opacity));
        moved=gh_enemy202_move_00208be0(&flight,passenger,&player,elf,elf_size);
        if(moved)fprintf(stderr,"R102 mount stamp %u airborne status %u pc %08x phase %u\n",
            0x20+i,moved,flight.frontier,flight.substate67_stage);
        CHECK(!moved&&flight.original_returned&&word(passenger_bytes+0x2f4)==0x00017500u&&
            passenger_bytes[0x617]==1&&word(passenger_bytes+0x600)==0x41e80000u&&
            word(passenger->hitareas.units[5].bytes+0x4c)==1);
        CHECK(!gh_enemy_actor_shutdown_native(passenger));
    }
    free(passenger);
    /* The route task clears stamp 12h's live flags via 295498. Re-entry
     * reads this record, then applies its saved HP after 2905D0. */
    CHECK(!gh_enemy_set_data_flags_00295498(&r102_page,0x12,0));
    memcpy(r102_page.active+12+16*24+22,&(int16_t){37},2);
    gh_enemy_request returning={0};
    int should_spawn=0;int16_t restored_hp=0;
    CHECK(!gh_enemy_request_from_room_00294ca0(&r102_page,16,numeric,&returning,
        &should_spawn,&restored_hp,&r101_frontier)&&should_spawn&&restored_hp==37&&
        returning.entry_number==0x12&&returning.dependency_kind==0x20f&&!returning.appearance&&
        !returning.flags&&!returning.dependency_flags&&
        gh_enemy202_is_room_supported_profile(&returning,0x102)&&
        !gh_enemy202_is_room_supported_profile(&returning,0x105));
    for(unsigned bad=0;bad<4;bad++){
        gh_enemy_request invalid=returning;
        if(!bad)invalid.flags=1;
        if(bad==1)invalid.dependency_flags=1;
        if(bad==2)invalid.appearance=4;
        if(bad==3)invalid.entry_number=0x13;
        CHECK(!gh_enemy202_is_room_supported_profile(&invalid,0x102));
    }
    runner=calloc(1,sizeof(*runner));
    CHECK(runner&&!gh_enemy_actor_enter_002905d0(runner,&bindings,&returning,0,0,&runner_object)&&
        runner_object==&runner->entry.object&&
        !gh_enemy_apply_saved_vitality_00294f34(runner_object,restored_hp)&&
        (word(runner_object->view.bytes+0x548)>>16)==37&&
        !word(runner_object->view.bytes+0x1644));
    CHECK(!gh_enemy_actor_shutdown_native(runner));
    free(runner);
    gh_enemy_actor *deferred=calloc(1,sizeof(*deferred));CHECK(deferred);
    for(unsigned i=0;i<5;++i){
        gh_enemy_request request=deferred_requests[i<4?i:0];
        work.room=i==4?0x105:0x101;
        if(i==4)request.entry_number=42; /* same original caller, unit variation */
        gh_game_title_player *object=NULL;
        gh_actor_motion_status entered=gh_enemy_actor_enter_002905d0(deferred,&bindings,&request,0,0,&object);
        fprintf(stderr,"canonical deferred%u stamp%u dep%03X df%u room%03X status%u pc%08X stage%u\n",
            i,request.entry_number,request.dependency_kind,request.dependency_flags,work.room,
            entered,deferred->frontier,deferred->stage);
        CHECK(!entered&&object==&deferred->entry.object&&deferred->entry.published&&
            deferred->stage==13&&deferred->final.complete&&!gh_enemy_timers_held_weapon(&deferred->timers));
        gh_actor_model *model=&deferred->entry.initialize.model.model;
        const unsigned expected_md=i==1?2:i==2?1:0;
        const uint32_t expected_dependency=i==3?0x227:request.dependency_kind;
        CHECK(deferred->entry.initialize.model.occurrence==expected_md&&gh_enemy_entry_model_is_registered(model)&&
            word(object->view.bytes+0x564)==expected_dependency&&
            deferred->motion.motion.b.resource==model_data&&deferred->motion.motion.b.resource_bytes==model_size);
        gh_enemy_request bad=request;bad.flags=2;
        CHECK(!gh_enemy202_is_room_supported_profile(&bad,work.room));
        if(request.dependency_kind!=0x20a){
            bad=request;bad.dependency_flags=2;CHECK(!gh_enemy202_is_room_supported_profile(&bad,work.room));
            bad=request;bad.entry_number=64;CHECK(!gh_enemy202_is_room_supported_profile(&bad,work.room));
        }
        const gh_actor_model *identity=model;
        CHECK(!gh_enemy_actor_shutdown_native(deferred)&&!gh_enemy_entry_model_is_registered(identity));
    }
    free(deferred);
    puts("PASS actual R101 deferred18/20/19/21 requests through full native constructors, real MD0/2/1/0 and227 texture exchange, shared room/stamp variation and scoped release");
    CHECK(gh_heap_used(heap)==baseline&&!fesetround(FE_TONEAREST));
    gh_scene_ray_triangle_state_release(&actors);
    CHECK(!gh_game_object_pool_release_001fdfa8(init,&frontier)&&!gh_collision_pairs_release(&pairs));
    CHECK(!gh_game_cockpit_destroy(cockpit));
    gh_id_runtime_destroy(runtime);
    gh_game_objects_destroy(room_objects);
    gh_game_objects_destroy(global);
    CHECK(!gh_game_world_light_release_presets(&light)&&!gh_game_room_pools_release(&pools)&&!gh_heap_used(heap)&&!gh_heap_destroy(heap));
    gh_disc_close(disc);
    free(second);free(first);free(init);free(id);free(elf);free(language_data);free(model_data);free(room_data);free(r102);
    puts("PASS ordered real EMS rows 0, 2, 3 and 4 concurrently, original returns, scaled body and non-LIFO scoped release");
    return 0;
}

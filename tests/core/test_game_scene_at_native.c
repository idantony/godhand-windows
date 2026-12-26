#include "game_scene_at_step.h"
#include "game_scene_at_geometry.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>
#include <math.h>
#define C(x)do{if(!(x)){fprintf(stderr,"FAIL%d %s\n",__LINE__,#x);exit(1);}}while(0)
static uint32_t word(const void*p){uint32_t v;memcpy(&v,p,4);return v;}
static void put(void*p,uint32_t v){memcpy(p,&v,4);}
static float value(const void*p){float v;memcpy(&v,p,4);return v;}
static void store(void*p,float v){memcpy(p,&v,4);}
static void pose(gh_title_player_view*p,float x,float y,float z){float m[16]={0,0,-1,0,0,1,0,0,1,0,0,0,x,y,z,1};memcpy(p->bytes+0x80,m,64);store(p->alias_f0,x);store(p->alias_f0+4,y);store(p->alias_f0+8,z);}
/* R506 REL0500/0588/0974 borrow three areas from ONE room work owner.
 * Use actual room tables; this fixture tests registration/lifetime, not a replay. */
static unsigned r506_linked(gh_scene_at_manager *at, const gh_at_native_unit area[3])
{
  gh_at_native_unit u;
  unsigned found = 0;
  size_t seen = 0;
  C(!gh_scene_at_first_unit_002c30c0(at, &u));
  while (u.bytes) {
    C(++seen <= gh_scene_at_native_unit_count(at));
    for (unsigned i = 0; i < 3; i++)
      if (u.bytes == area[i].bytes) {
        C(u.handle == area[i].handle);
        found |= 1u << i;
      }
    C(!gh_scene_at_next_unit_002c30c8(at, u, &u));
  }
  return found;
}
static void r506_borrowed_areas(const char *iso)
{
  gh_disc *disc;
  size_t index;
  gh_disc_entry entry;
  C(!gh_disc_open(iso, &disc) && !gh_disc_find(disc, "st5/r506.dat", &index) &&
    !gh_disc_entry_at(disc, index, &entry));
  uint8_t *raw = malloc((size_t)entry.size), *copy = malloc((size_t)entry.size);
  C(raw && copy && !gh_disc_read(disc, index, 0, raw, (size_t)entry.size));
  gh_disc_close(disc);
  memcpy(copy, raw, (size_t)entry.size);
  gh_bundle room;
  C(!gh_bundle_open(raw, (size_t)entry.size, &room));
  gh_heap *heap;
  C(!gh_heap_create(1024 * 1024, &heap));
  /* Repeat on fresh managers to catch escaped links and ownership transfer. */
  for (unsigned pass = 0; pass < 2; pass++) {
    gh_scene_at_manager at = {0};
    C(!gh_scene_at_initialize_units_002c0f90(&at, &room, heap, 0x506, 1));
    size_t base = gh_scene_at_native_unit_count(&at), bytes = 0;
    gh_r207_allocation work, bad;
    C(!gh_heap_allocate(heap, 0x1d4, 16, &work) && !gh_heap_allocate(heap, 0x9c, 16, &bad));
    memset(work.pointer, 0xa5, 0x1d4);
    uint8_t untouched[0x1d4];
    memcpy(untouched, work.pointer, sizeof(untouched));
    const float position[3] = {16, 2, -32}, invalid[3] = {NAN, 2, -32};
    gh_at_native_unit area[3] = {{0}}, out = {0};
    C(gh_scene_at_add_r506_room_area_002c2f90(&at, work, 3, position, &out) == GH_AT_ARGUMENT);
    C(gh_scene_at_add_r506_room_area_002c2f90(&at, bad, 0, position, &out) == GH_AT_UNSUPPORTED);
    C(gh_scene_at_add_r506_room_area_002c2f90(&at, work, 0, invalid, &out) == GH_AT_BOUNDS);
    C(!out.bytes && gh_scene_at_native_unit_count(&at) == base &&
      !memcmp(work.pointer, untouched, sizeof(untouched)));
    C(!gh_heap_release(heap, bad));
    const int rounding = fegetround();
    C(!fesetround(FE_DOWNWARD) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_DIVBYZERO));
    for (unsigned i = 0; i < 3; i++) {
      C(!gh_scene_at_add_r506_room_area_002c2f90(&at, work, i, position, &area[i]));
      C(fegetround() == FE_DOWNWARD && fetestexcept(FE_ALL_EXCEPT) == FE_DIVBYZERO);
      uint8_t *p = area[i].bytes;
      C(p == (uint8_t *)work.pointer + i * 0x9c && area[i].size == 0x9c);
      C(p[0x35] == 4 && p[0x39] == 1 && p[0x3b] == 8 && p[0x5e] == 3 + i && p[0x5f] == 0x10);
      C(word(p + 0x3c) == (i ? 0 : 0x720u) && p[0x44] == (i ? 0 : 0xff));
      C(value(p + 8) == 2 && value(p + 20) == 15 && value(p + 24) == -33 && value(p + 36) == 17 &&
        value(p + 40) == -31);
    }
    C(!fesetround(rounding) && !feclearexcept(FE_ALL_EXCEPT));
    C(gh_scene_at_native_unit_count(&at) == base + 3 && r506_linked(&at, area) == 7);
    uint8_t registered[0x1d4];
    memcpy(registered, work.pointer, sizeof(registered));
    C(gh_scene_at_add_r506_room_area_002c2f90(&at, work, 1, position, &out) == GH_AT_UNSUPPORTED);
    C(gh_scene_at_native_unit_count(&at) == base + 3 &&
      !memcmp(registered, work.pointer, sizeof(registered)));
    gh_at_native_unit forged = area[1];
    forged.handle = area[0].handle;
    C(gh_scene_at_unlink_r506_room_area_002c2fd8(&at, forged) == GH_AT_ARGUMENT &&
      r506_linked(&at, area) == 7);
    C(!gh_scene_at_unlink_r506_room_area_002c2fd8(&at, area[1]) && r506_linked(&at, area) == 5);
    C(!gh_scene_at_unlink_r506_room_area_002c2fd8(&at, area[1]) && r506_linked(&at, area) == 5);
    C(!gh_scene_at_unlink_r506_room_area_002c2fd8(&at, area[2]) && r506_linked(&at, area) == 1);
    if (!pass)
      C(!gh_scene_at_unlink_r506_room_area_002c2fd8(&at, area[0]) && !r506_linked(&at, area));
    else
      C(r506_linked(&at, area) == 1); /* Teardown must also tolerate a linked borrow. */
    C(gh_scene_at_native_unit_count(&at) == base + 3 &&
      !memcmp(registered, work.pointer, sizeof(registered)));
    uint32_t pc = 1;
    C(!gh_scene_at_quit_002c1270(&at, &pc) && !pc && !at.native_units);
    C(!gh_heap_allocation_bytes(heap, work, &bytes) && bytes == 0x1d4 &&
      !memcmp(registered, work.pointer, sizeof(registered)));
    C(gh_scene_at_unlink_r506_room_area_002c2fd8(&at, area[0]) == GH_AT_ARGUMENT);
    C(!gh_scene_at_units_release(&at) && !gh_heap_release(heap, work) && !gh_heap_used(heap));
  }
  C(!memcmp(raw, copy, (size_t)entry.size) && !gh_heap_destroy(heap));
  free(copy);
  free(raw);
  puts(
      "PASS R506 actual DAT borrowed work areas: invalid/duplicate atomicity, FEnv, middle/head/tail unlink, identity, retained room ownership, repeated heap0 lifetime");
}
int main(int argc, char **argv)
{
  C(argc == 2);
  r506_borrowed_areas(argv[1]);
  gh_disc *d;
  size_t i;
  gh_disc_entry e;
  C(!gh_disc_open(argv[1], &d) && !gh_disc_find(d, "st1/r100.dat", &i) && !gh_disc_entry_at(d, i, &e));
  uint8_t *raw = malloc((size_t)e.size), *backup = malloc((size_t)e.size);
  C(raw && backup && !gh_disc_read(d, i, 0, raw, (size_t)e.size));
  memcpy(backup, raw, (size_t)e.size);
  gh_disc_close(d);
  gh_bundle room;
  C(!gh_bundle_open(raw, (size_t)e.size, &room));
  gh_game_scene_tables actors = {0};
  C(!gh_scene_actors_0012e670(&actors, &room));
  gh_heap *heap;
  gh_scene_at_manager at = {0};
  C(!gh_heap_create(4096, &heap) && !gh_scene_at_initialize_units_002c0f90(&at, &room, heap, 0x100, 1));
  uint8_t memory[GH_TITLE_PLAYER_BYTES] = {0};
  gh_title_player_view player;
  C(!gh_title_player_construct_00107e40(memory, sizeof(memory), &player));
  player.initial_memory = GH_TITLE_MEMORY_ZERO_REFERENCE;
  pose(&player, 10000, 10000, 10000);
  gh_boot_work work = {0};
  int out;
  uint32_t frontier;
  const int modes[4] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  for (unsigned mode = 0; mode < 4; mode++) {
    C(!fesetround(modes[mode]) && !feclearexcept(FE_ALL_EXCEPT) && !feraiseexcept(FE_DIVBYZERO));
    C(!gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier) && !out &&
      !frontier && fegetround() == modes[mode] && fetestexcept(FE_ALL_EXCEPT) == FE_DIVBYZERO);
    C(actors.ray.mode181 == 1 && actors.ray.mask174 == 7 && value(&actors.ray.toc0[0]) == 10001 &&
      value(&actors.ray.toc0[2]) == 10000);
  }
  C(!fesetround(FE_TONEAREST));
  gh_at_native_unit u, selected = {0};
  size_t visited = 0;
  C(!gh_scene_at_first_unit_002c30c0(&at, &u));
  while (u.bytes) {
    C(++visited <= gh_scene_at_native_unit_count(&at));
    if (u.bytes[0x35] == 0 && !selected.bytes)
      selected = u;
    C(!gh_scene_at_next_unit_002c30c8(&at, u, &u));
  }
  C(visited == 25 && gh_scene_at_native_unit_count(&at) == 26 && selected.bytes);
  // Independent highprecision half-plane oracle over all24 actual SCA quads.
  for (unsigned r = 0; r < at.units[0].count; r++) {
    const uint8_t *q = at.units[0].bytes + (size_t)r * 0x9c;
    C(q[5] == 1);
    float test[3] = {0, value(q + 8) + value(q + 12) * .5f, 0};
    for (unsigned j = 0; j < 4; j++) {
      test[0] += value(q + 20 + j * 8) * .25f;
      test[2] += value(q + 24 + j * 8) * .25f;
    }
    for (unsigned sample = 0; sample < 3; sample++) {
      float x[3] = {test[0] + (sample == 1 ? 1000 : 0), test[1], test[2] + (sample == 2 ? 1000 : 0)};
      int expected = 1;
      for (unsigned edge = 0; edge < 4; edge++) {
        unsigned next = (edge + 1) % 4;
        long double ax = value(q + 20 + edge * 8), az = value(q + 24 + edge * 8),
                    bx = value(q + 20 + next * 8), bz = value(q + 24 + next * 8);
        if ((bx - ax) * ((long double)x[2] - az) - (bz - az) * ((long double)x[0] - ax) > 0)
          expected = 0;
      }
      int got;
      C(!gh_scene_at_region_contains_001f83e8(q + 4, x, &got) && got == expected);
    }
  }
  uint8_t cylinder[0x30] = {0};
  cylinder[1] = 2;
  store(cylinder + 8, 2);
  store(cylinder + 12, 1);
  const float probes[5][3] = {{0, 1, 0}, {.5f, 0, 0}, {1, 1, 0}, {0, 2, 0}, {0, 2.1f, 0}};
  const int accepts[5] = {1, 1, 0, 1, 0};
  for (unsigned j = 0; j < 5; j++) {
    int got;
    C(!gh_scene_at_region_contains_001f83e8(cylinder, probes[j], &got) && got == accepts[j]);
  }
  // Realunit geometry independently tested at its original convexquad centroid.
  uint8_t *p = selected.bytes;
  float point[3] = {0, value(p + 8) + value(p + 12) * .5f, 0};
  for (unsigned k = 0; k < 4; k++) {
    point[0] += value(p + 20 + k * 8) * .25f;
    point[2] += value(p + 24 + k * 8) * .25f;
  }
  int inside;
  C(!gh_scene_at_region_contains_001f83e8(p + 4, point, &inside) && inside);
  float oldx = point[0], oldz = point[2], oldy = point[1];
  /* Explicit runtime-unit position fixture translates ONE real mutable SCA
  * shape to the outside-grid player. Sourceasset and unitidentity unchanged. */
  for (unsigned k = 0; k < 4; k++) {
    store(p + 20 + k * 8, value(p + 20 + k * 8) + (10000 - oldx));
    store(p + 24 + k * 8, value(p + 24 + k * 8) + (10000 - oldz));
  }
  store(p + 8, value(p + 8) + (10000 - oldy));
  p[0x34] |= 1;
  p[0x38] = 0;
  p[0x35] = 0;
  p[0x3b] = 1;
  put(p + 0x3c, 0);
  put(p + 0x48, 0);
  put(p + 0x50, 0);
  C(!gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier) && !out &&
    word(p + 0x50) == 0xa2000000u);
  put(p + 0x50, word(p + 0x50) | 0x40000000u);
  C(!gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier) &&
    word(p + 0x50) == 0xc2000000u);
  pose(&player, 20000, 10000, 20000);
  C(!gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier) &&
    word(p + 0x50) == 0x52000000u);
  p[0x34] &= 0xfe;
  put(p + 0x50, 0xf0000000u);
  C(!gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier) &&
    word(p + 0x50) == 0xa0000000u);
  pose(&player, 10000, 10000, 10000);
  p[0x34] |= 1;
  p[0x35] = 1;
  put(p + 0x50, 0);
  C(gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier) ==
        GH_AT_UNSUPPORTED &&
    frontier == 0x2c2078 && (word(p + 0x50) & 0x02000000u));
  work.flags |= 8;
  C(!gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier));
  work.flags &= ~8u;
  p[0x35] = 3;
  p[0x5c] = 0;
  p[0x5d] = 1;
  p[0x5e] = 17;
  p[0x5f] = 0;
  p[0x3b] = 0x81;
  put(p + 0x50, 0);
  C(!gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier) &&
    word((uint8_t *)&work + 0x5ec) == 0x4000 && !(p[0x34] & 1));
  p[0x34] |= 1;
  p[0x35] = 0;
  p[0x3b] = 8;
  put(p + 0x50, 0);
  C(gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier) ==
        GH_AT_UNSUPPORTED &&
    frontier == 0x1f7858);
  put((uint8_t *)&work + 0x5d8, 0x02000000);
  C(!gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier));
  put((uint8_t *)&work + 0x5d8, 0);
  p[0x3b] = 1;
  put(p + 0x48, 1);
  C(gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier) ==
        GH_AT_UNSUPPORTED &&
    frontier == 0x2c1d68);
  put(p + 0x48, 0);
  gh_at_link original = at.heads[15];
  at.heads[15] = (gh_at_link){GH_AT_LINK_SLOT, 15};
  C(gh_scene_at_step_native_002c1618(&at, &actors, &player, &work, NULL, &out, &frontier) == GH_AT_BOUNDS &&
    frontier == 0x2c30c8);
  at.heads[15] = original;
  C(!memcmp(raw, backup, (size_t)e.size) && !gh_scene_at_units_release(&at) &&
    !gh_scene_actors_reset_0012e800(&actors) && !gh_heap_used(heap) && !gh_heap_destroy(heap));
  free(raw);
  free(backup);
  printf(
      "PASS actualR100 24SCA/JMP4 (25linked/26owned) two-passupdate; general90degree worldpoint/segmentedrealray/4FEnv, originalkind0zero leaf, enterleave+disabledflags, kind3Workbits, missingdoor/task/attachedunit exactfrontiers, immutableasset/identity/lifecycle. Numeric pose+one translatedunit fixture, notgameframe\n");
  return 0;
}

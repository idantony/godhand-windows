#include "game_scene_at_damage.h"
#include "disc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
static void put(void*p,uint32_t n){memcpy(p,&n,4);}
static void sf(void*p,float f){memcpy(p,&f,4);}
static void verify_region_kinds(gh_scene_at_manager *at, gh_at_native_unit first, const float *point)
{
  float xyz[3] = {3, 4, 5};
  uint32_t parameter = 7, pc;
  int hit;
  uint8_t *p = first.bytes;
  p[0x35] = 12;
  p[0x34] = 2;
  C(!gh_scene_at_type12_region_002c2638(at, point, xyz, &parameter, &hit, &pc) && !hit && !pc);
  C(xyz[0] == 3 && xyz[1] == 4 && xyz[2] == 5 && parameter == 7);
  p[0x34] = 3;
  put(p + 0x48, 1);
  C(gh_scene_at_type12_region_002c2638(at, point, xyz, &parameter, &hit, &pc) == GH_AT_UNSUPPORTED);
  C(!hit && pc == 0x2c1d68 && xyz[0] == 3 && xyz[1] == 4 && xyz[2] == 5 && parameter == 7);
  put(p + 0x48, 0);
  C(!gh_scene_at_type12_region_002c2638(at, point, NULL, NULL, &hit, &pc) && hit && !pc);
  C(!gh_scene_at_type12_region_002c2638(at, point, xyz, &parameter, &hit, &pc) && hit && !pc);
  C(xyz[0] == point[0] && xyz[1] == 0.4f && xyz[2] == point[2] && parameter == 0x3f800000u);
  C(!gh_scene_at_damage_region_002c2490(at, point, NULL, &hit, &pc) && !hit && !pc);
  p[0x34] = 0;
  p[0x35] = 13;
  C(!gh_scene_at_type13_region_002c2568(at, point, xyz, &hit, &pc) && hit && !pc);
  C(!memcmp(xyz, p + 0x5c, 12));
  p[0x34] = 1;
  p[0x35] = 11;
}
int main(int argc, char **argv)
{
  C(argc == 2);
  gh_disc *d;
  size_t index;
  gh_disc_entry file;
  C(!gh_disc_open(argv[1], &d) && !gh_disc_find(d, "st1/r100.dat", &index) &&
    !gh_disc_entry_at(d, index, &file));
  uint8_t *data = malloc((size_t)file.size), *copy = malloc((size_t)file.size);
  C(data && copy && !gh_disc_read(d, index, 0, data, (size_t)file.size));
  memcpy(copy, data, (size_t)file.size);
  gh_bundle room;
  C(!gh_bundle_open(data, (size_t)file.size, &room));
  gh_heap *heap;
  gh_scene_at_manager at = {0};
  C(!gh_heap_create(4096, &heap) && !gh_scene_at_initialize_units_002c0f90(&at, &room, heap, 0x100, 1));
  float point[] = {1000000, 1, 1000000};
  uint32_t out[3] = {77, 88, 99}, pc;
  int hit;
  C(!gh_scene_at_damage_region_002c2490(&at, point, out, &hit, &pc) && !hit && out[0] == 77);
  gh_at_native_unit first;
  C(!gh_scene_at_first_unit_002c30c0(&at, &first) && first.bytes && first.size == 0x9c);
  uint8_t saved[0x9c];
  memcpy(saved, first.bytes,
         sizeof(saved)); /* Explicit mutable-unit fixture on the actual owned identity, not sourceasset. */
  memset(first.bytes + 4, 0, 0x30);
  first.bytes[5] = 2;
  sf(first.bytes + 8, 0);
  sf(first.bytes + 12, 2);
  sf(first.bytes + 16, 1);
  sf(first.bytes + 20, 1000000);
  sf(first.bytes + 24, 1000000);
  first.bytes[0x34] = 1;
  first.bytes[0x35] = 11;
  put(first.bytes + 0x48, 0);
  put(first.bytes + 0x5c, 0xdeadbeef);
  put(first.bytes + 0x60, 0x12345678);
  put(first.bytes + 0x64, 0xabcdef12);
  verify_region_kinds(&at, first, point);
  int modes[] = {FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO};
  for (unsigned m = 0; m < 4; m++) {
    C(!fesetround(modes[m]));
    feclearexcept(FE_ALL_EXCEPT);
    feraiseexcept(FE_DIVBYZERO);
    int flags = fetestexcept(FE_ALL_EXCEPT);
    C(!gh_scene_at_damage_region_002c2490(&at, point, out, &hit, &pc) && hit && !pc &&
      out[0] == 0xdeadbeef && out[1] == 0x12345678 && out[2] == 0xabcdef12 && fegetround() == modes[m] &&
      fetestexcept(FE_ALL_EXCEPT) == flags);
  }
  C(!fesetround(FE_TONEAREST));
  point[0] += 1;
  C(!gh_scene_at_damage_region_002c2490(&at, point, out, &hit, &pc) && !hit);
  point[0] -= 1;
  first.bytes[0x34] = 0;
  C(!gh_scene_at_damage_region_002c2490(&at, point, out, &hit, &pc) && !hit);
  first.bytes[0x34] = 1;
  put(first.bytes + 0x48, 1);
  C(gh_scene_at_damage_region_002c2490(&at, point, out, &hit, &pc) == GH_AT_UNSUPPORTED && pc == 0x2c1d68);
  put(first.bytes + 0x48, 0);
  point[0] = NAN;
  C(gh_scene_at_damage_region_002c2490(&at, point, out, &hit, &pc) == GH_AT_UNSUPPORTED && pc == 0x1f83e8);
  gh_at_link original = at.heads[15];
  at.heads[15] = (gh_at_link){GH_AT_LINK_UNIT, UINT32_MAX};
  C(gh_scene_at_damage_region_002c2490(&at, point, out, &hit, &pc) == GH_AT_BOUNDS && pc == 0x2c30c0);
  at.heads[15] = original;
  memcpy(first.bytes, saved, sizeof(saved));
  C(!memcmp(data, copy, (size_t)file.size) && !gh_scene_at_units_release(&at) && !gh_heap_destroy(heap));
  free(copy);
  free(data);
  gh_disc_close(d);
  puts(
      "PASS actualR100 canonicalAT identity/no-damage-domain +explicit mutablekind11/cylinder/strictedge/disabled/unknowntransform/invalidlink/4FEnv fixture");
  return 0;
}

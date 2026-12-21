#define GH_TEST_EVENT_WORLD08 1
#define GH_TEST_EVENT_WORLD08_DRAW 1
#define main unused_event_actor_main
#include "test_game_event_actor_create.c"
#undef main
#include "game_esp08_strip.h"
/* Compare every possible cell against the original three-bit ADC history. */
static void check_cell_masks(void)
{
 const unsigned order[6]={0,1,2,2,1,3};
 for(unsigned mask=0;mask<16;mask++){
  gh_effect_trans_quad q={0};unsigned history=2,triangles=0,first=0;
  for(unsigned i=0;i<4;i++){
   q.vertices[i].rgba=i+1;
   history|=(mask>>i)&1u;
   if(!(history&7u)){if(!triangles)first=i-2;triangles++;}
   history<<=1;
  }
  gh_esp08_cell_triangles(&q,mask);
  CHECK(q.vertex_count==(triangles==2?4:triangles?3:0));
  for(unsigned j=0;j<triangles*3;j++)CHECK(q.vertices[order[j]].rgba==order[first*3+j]+1);
 }
}
int main(int argc,char**argv)
{
 check_cell_masks();CHECK(argc==2);gh_disc*disc=NULL;CHECK(!gh_disc_open(argv[1],&disc));
 const size_t n=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(n);CHECK(elf&&!gh_disc_read_boot_elf(disc,0,elf,n));
 check_authored1112_roster(disc,elf,n,2);free(elf);gh_disc_close(disc);return 0;
}

#define GH_TEST_EV14_EL5A_SPARKS 1
#define main unused_event_actor_main
#include "test_game_event_actor_create.c"
#undef main
int main(int argc,char**argv){CHECK(argc==2);gh_disc*disc=NULL;CHECK(!gh_disc_open(argv[1],&disc));const size_t n=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(n);CHECK(elf&&!gh_disc_read_boot_elf(disc,0,elf,n));check_authored1112_roster(disc,elf,n,3);free(elf);gh_disc_close(disc);return 0;}

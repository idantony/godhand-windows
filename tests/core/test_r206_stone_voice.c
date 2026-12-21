#define GH_TEST_R206_STONE_VOICE 1
#define main r206_stone_unused_existing_main
#include "test_game_om309.c"
#undef main
int main(int argc,char**argv)
{
 C(argc==2);gh_disc*disc;C(!gh_disc_open(argv[1],&disc));size_t n=(size_t)gh_disc_boot_elf_size(disc);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,n));
 check_r206_mechanism_one(disc,elf,n,12);check_r206_mechanism_one(disc,elf,n,13);free(elf);gh_disc_close(disc);return 0;
}

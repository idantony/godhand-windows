#define GH_TEST_R302_WALK05 1
#define main original_actor_main
#include "test_game_enemy_actor.c"
#undef main
int main(int argc,char**argv){C(argc==2);gh_disc*d;C(!gh_disc_open(argv[1],&d));size_t n=gh_disc_boot_elf_size(d);uint8_t*elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));check_r302_em52_case(d,elf,n,0);free(elf);gh_disc_close(d);return 0;}

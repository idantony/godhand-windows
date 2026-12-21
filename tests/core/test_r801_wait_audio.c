/* Real EM6A own C1/SEQ and 274960, actual SES and muted XAudio2 PCM. */
#define GH_TEST_R801_WAIT_AUDIO 1
#define main r801_entry_tail_original_main
#include "test_game_enemy_entry_tail.c"
#undef main
int main(int argc,char **argv){C(argc==2);gh_disc *d;C(!gh_disc_open(argv[1],&d));size_t n=(size_t)gh_disc_boot_elf_size(d);uint8_t *elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(d,0,elf,n));check_r801_6b(d,elf,n);free(elf);gh_disc_close(d);return 0;}

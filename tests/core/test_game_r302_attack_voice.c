/* Same authentic R302 Init/firstMove fixture, native SEQ and recorded PCM. */
#define GH_TEST_R302_ATTACK_VOICE 1
#define GH_TEST_R302_ATTACK_FX 1
#define GH_TEST_R302_RETAKE 1
#define main enemy_actor_original_main
#include "test_game_enemy_actor.c"
#undef main
int main(int argc,char **argv)
{
 C(argc==2);gh_disc *disc;C(!gh_disc_open(argv[1],&disc));
 size_t n=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(n);
 C(elf&&!gh_disc_read_boot_elf(disc,0,elf,n));
 for(unsigned high=0;high<2;high++)for(unsigned activation=0;activation<2;activation++)
  for(unsigned v=0;v<4;v++)check_r302_em52_case(disc,elf,n,high*8+activation*4+v);
 r302_retake_enabled=1;for(unsigned which=0;which<3;which++){r302_retake_sample=which?20:8;r302_retake_clear=which==2;check_r302_em52_case(disc,elf,n,1);}
 free(elf);gh_disc_close(disc);return 0;
}

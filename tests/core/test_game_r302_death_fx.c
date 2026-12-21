#define GH_TEST_R302_DEATH 1
#define GH_TEST_R302_DEATH_FX 1
#define GH_TEST_R302_ATTACK_VOICE 1
#define main enemy_actor_original_main
#include "test_game_enemy_actor.c"
#undef main
int main(int argc,char **argv)
{
 (void)em52_voice_resume;C(argc==2);gh_disc *disc;C(!gh_disc_open(argv[1],&disc));
 const size_t n=(size_t)gh_disc_boot_elf_size(disc);uint8_t *elf=malloc(n);C(elf&&!gh_disc_read_boot_elf(disc,0,elf,n));
 for(r302_fx_fallback=0;r302_fx_fallback<2;r302_fx_fallback++)for(r302_death_choice=0;r302_death_choice<2;r302_death_choice++)check_r302_em52_case(disc,elf,n,0);
 free(elf);gh_disc_close(disc);return 0;
}

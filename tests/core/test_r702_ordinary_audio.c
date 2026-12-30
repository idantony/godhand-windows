#define main gh_r702_unused_existing_fixture_main
#include "test_game_enemy_actor.c"
#undef main
#include "r702_ordinary_audio_fixture.inc"
int main(int argc, char **argv)
{
  C(argc == 2);
  gh_disc *disc = NULL;
  C(!gh_disc_open(argv[1], &disc));
  const size_t bytes = (size_t)gh_disc_boot_elf_size(disc);
  uint8_t *elf = malloc(bytes);
  C(elf && !gh_disc_read_boot_elf(disc, 0, elf, bytes));
  verify_r702_audio_fixture(disc, elf, bytes, 0x702, 0x21e, 2);
  verify_r702_audio_fixture(disc, elf, bytes, 0x702, 0x21e, 9);
  verify_r702_audio_fixture(disc, elf, bytes, 0x702, 0x21e, 1);
  verify_r702_audio_fixture(disc, elf, bytes, 0x702, 0x21e, 5);
  verify_r702_audio_fixture(disc, elf, bytes, 0x702, 0x21e, 8);
  verify_r702_audio_fixture(disc, elf, bytes, 0x702, 0x21e, 7);
  verify_r702_audio_fixture(disc, elf, bytes, 0x702, 0x21e, 6);
  free(elf);
  gh_disc_close(disc);
  return 0;
}

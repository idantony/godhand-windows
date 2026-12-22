#define main gh_r804_unused_existing_fixture_main
#include "test_game_enemy_actor.c"
#undef main
#include "r804_entry_audio_fixture.inc"
int main(int argc, char **argv)
{
  C(argc == 2);
  gh_disc *disc = NULL;
  C(!gh_disc_open(argv[1], &disc));
  const size_t bytes = (size_t)gh_disc_boot_elf_size(disc);
  uint8_t *elf = malloc(bytes);
  C(elf && !gh_disc_read_boot_elf(disc, 0, elf, bytes));
  verify_r804_audio_fixture(disc, elf, bytes, 0x804, 0x279);
  free(elf);
  gh_disc_close(disc);
  return 0;
}

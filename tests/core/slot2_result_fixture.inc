#include "../../src/core/game_slot2_result.h"
static void slot2_result_fixture(const char *iso)
{
  gh_disc *disc = NULL;
  uint8_t table[108], wrong[108];
  gh_slot2_result_rules rules = {0};
  C(!gh_disc_open(iso, &disc) && !gh_disc_read_boot_elf(disc, 0x32c9d8, table, sizeof table));
  gh_disc_close(disc);
  C(gh_slot2_result_rules_table(&rules, table, sizeof table));
  memcpy(wrong, table, 108);
  wrong[4] ^= 1;
  gh_slot2_result_rules saved = rules;
  C(!gh_slot2_result_rules_table(&rules, wrong, 108) && rules.patterns == saved.patterns);
  C(!gh_slot2_result_rules_table(&rules, table, 107));
  uint8_t raw[0xa90] = {0}, row[84] = {0};
  unsigned roots[4] = {0};
  gh_slot2_native slot = {0};
  const void *scroll[] = {roots, roots + 1, roots + 2};
  const uint8_t *rows[] = {row, row, row};
  const size_t sizes[] = {84, 84, 84};
  uint32_t pc;
  C(gh_slot2_construct_001e4730(&slot, raw, sizeof raw) &&
    gh_slot2_bind_001e47c0(&slot, 0, scroll, rows, sizes, 21, roots + 3));
  static const uint16_t line[5][3] = {{0x100, 0x1ec, 0x2d8},
                                      {0x108, 0x1ec, 0x2d0},
                                      {0x100, 0x1e8, 0x2d0},
                                      {0x108, 0x1f0, 0x2d8},
                                      {0x104, 0x1ec, 0x2d4}};
  for (unsigned i = 0; i < 3; i++)
    slot.reels[i].flags = 4;
  for (unsigned bet = 1; bet <= 3; bet++)
    for (unsigned l = 0; l < 5; l++)
      for (unsigned pattern = 0; pattern < 7; pattern++) {
        for (unsigned i = 0; i < 3; i++)
          for (unsigned k = 0; k < 3; k++)
            gh_casino_hall_word(raw + 0x58 + i * 0xe8 + 0xa8 + k * 4, 9);
        for (unsigned i = 0; i < 3; i++)
          memcpy(raw + line[l][i], table + pattern * 12 + i * 4, 4);
        gh_casino_hall_word(raw + 4, 3);
        gh_casino_hall_word(raw + 8, 0);
        gh_casino_hall_word(raw + 0xc, 99);
        gh_slot_machine_half(raw + 0x3d2, bet);
        /* Deliberately disagree with the RNG request: only actual final symbols decide. */
        gh_casino_hall_word(raw + 0x3d4, 9);
        raw[0x3d8] = 4;
        C(gh_slot2_result_001e58f8(&slot, &rules, &pc) && !pc && !gh_slot2_word(raw + 0xc));
        unsigned first = bet == 3   ? 0
                         : bet == 2 ? 2
                                    : 4,
                 expected = l < first     ? 5
                            : pattern < 3 ? pattern + 1
                                          : 4;
        C(gh_slot2_word(raw + 8) == expected && gh_slot2_word(raw + 0x3d4) == 9 && raw[0x3d8] == 4);
      }
  /* Upper jackpot outranks the simultaneously winning lower ticket. */
  for (unsigned i = 0; i < 3; i++)
    for (unsigned k = 0; k < 3; k++)
      gh_casino_hall_word(raw + 0x58 + i * 0xe8 + 0xa8 + k * 4, 9);
  for (unsigned i = 0; i < 3; i++)
    memcpy(raw + line[3][i], table + 12 + i * 4, 4);
  for (unsigned i = 0; i < 3; i++)
    memcpy(raw + line[2][i], table + i * 4, 4);
  gh_slot_machine_half(raw + 0x3d2, 2);
  gh_casino_hall_word(raw + 4, 3);
  gh_casino_hall_word(raw + 8, 0);
  C(gh_slot2_result_001e58f8(&slot, &rules, &pc) && gh_slot2_word(raw + 8) == 1);
  /* Wrong bet or not-yet-stopped reels cannot start settlement. */
  gh_casino_hall_word(raw + 8, 0);
  slot.reels[1].flags = 2;
  C(!gh_slot2_result_001e58f8(&slot, &rules, &pc) && !gh_slot2_word(raw + 8));
  slot.reels[1].flags = 4;
  gh_slot_machine_half(raw + 0x3d2, 0);
  C(!gh_slot2_result_001e58f8(&slot, &rules, &pc));
  gh_slot_machine_half(raw + 0x3d2, 1);
  gh_casino_hall_word(raw + 8, 5);
  gh_casino_hall_word(raw + 0xc, 0);
  C(gh_slot2_result_loss_001e66c0(&slot, &pc) && gh_slot2_word(raw + 0xc) == 1 &&
    gh_slot2_word(raw + 4) == 3);
  C(gh_slot2_result_loss_001e66c0(&slot, &pc) && gh_slot2_word(raw + 0xc) == 2 &&
    gh_slot2_word(raw + 4) == 3);
  C(gh_slot2_result_loss_001e66c0(&slot, &pc) && !gh_slot2_word(raw + 4) && !gh_slot2_word(raw + 8) &&
    !gh_slot2_word(raw + 0xc));
  puts(
      "PASS ISO Slot2 nine patterns/five lines, stake priority, actual outcome over requested symbol, loss return and refusal guards");
}

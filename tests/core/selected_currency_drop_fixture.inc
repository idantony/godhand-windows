/* A fabricated cursor is not a producer even for a registered actor. */
static int check_selected_currency_drop(gh_enemy_actor *enemy)
{
  gh_enemy_entry *e = &enemy->entry;
  gh_enemy202_move call = {.enemy = enemy,
                           .runtime = {.entry = e},
                           .stage = 8,
                           .dispatch_pc = 0x25e600,
                           .pending_ai_pc = 0x25f1f0,
                           .death_fade_phase = 7,
                           .death_item = 0x3c4};
  const gh_game_mt mt = e->b.init->random;
  CHECK(!gh_enemy202_move_has_selected_currency_drop(&call, enemy, 0x3c4));
  CHECK(!memcmp(&mt, &e->b.init->random, sizeof(mt)));
  return 0;
}

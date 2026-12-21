/* Real R400 EMS owner supplied by the existing seven-row factory test.
 * TBL/EST indices are ONE-based:6D is the two part4/type0 records. */
static void check_r400_ambient_registry(gh_enemy_actor *a)
{
  gh_enemy_entry *e = &a->entry;
  gh_actor_model *m = &e->initialize.model.model;
  uint8_t *p = e->object.view.bytes;
  const gh_game_mt before = e->b.init->random;
  C(gh_effect_enemy_ambient_member(m, &e->object.view) == 0x6d);
  gh_effect_view est = {0};
  C(!gh_effect_est_at_00306030(e->b.effects, 0x58, 0x6d, &est) && est.bytes && est.size == 16 + 2 * 0x2f0 &&
    word(est.bytes + 4) == 2);
  for (unsigned row = 0; row < 2; row++) {
    const uint8_t *r = est.bytes + 16 + row * 0x2f0;
    C(word(r) == 0x1e300010u && word(r + 4) == 0x00800000u && r[0xbe] == 4 && !r[0x128] && !r[0x133] &&
      !r[0x136] && r[0xc2] == 1 && !r[0xc3] && !r[0x28e]);
  }
  const uint64_t generation = e->resource.source.generation;
  const uint32_t dep = word(p + 0x564);
  const unsigned md = e->initialize.model.occurrence;
  e->resource.source.generation++;
  C(!gh_effect_enemy_ambient_member(m, &e->object.view));
  e->resource.source.generation = generation;
  put(p + 0x564, dep ^ 1u);
  C(!gh_effect_enemy_ambient_member(m, &e->object.view));
  put(p + 0x564, dep);
  e->initialize.model.occurrence ^= 1;
  C(!gh_effect_enemy_ambient_member(m, &e->object.view));
  e->initialize.model.occurrence = md;
  const gh_title_player_view copy = e->object.view;
  C(!gh_effect_enemy_ambient_member(m, &copy));
  C(gh_effect_enemy_ambient_member(m, &e->object.view) == 0x6d &&
    !memcmp(&before, &e->b.init->random, sizeof(before)));
  fprintf(
      stderr,
      "PASS real R400 stamp%u authored6D two part4/type0 rows, TXE/MD/source/actor-identity negatives; zeroMT\n",
      e->request.entry_number);
}

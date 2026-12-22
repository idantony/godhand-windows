/* Synthetic RoomSave only. Exercise the original position-update API
 * used before each R701 dynamic spawn, retaining flags, HP and identity. */
static int check_r701_wave_position_contract(void)
{
  uint8_t bytes[12 + 23 * 24] = {0}, before[sizeof(bytes)];
  bytes[8] = 23;
  gh_room_state page = {.active = bytes, .size = sizeof(bytes)};
  for (unsigned i = 0; i < 23; i++) {
    uint8_t *r = bytes + 12 + i * 24;
    r[0x13] = (uint8_t)i;
    r[0x10] = 24;
    r[0x11] = 1;
    r[0x12] = 0x1d;
    r[0x16] = 0x7b;
    r[0x17] = 0; /*Synthetic saved vitality, not a death mark.*/
  }
  const float position[3] = {19.5f, 0, 134.5f};
  memcpy(before, bytes, sizeof(bytes));
  CHECK(!gh_enemy_set_data_position_00295380(&page, 10, position));
  uint16_t packed[3];
  memcpy(packed, bytes + 12 + 10 * 24, 6);
  CHECK(packed[0] == 390 && !packed[1] && packed[2] == 2690);
  CHECK(!memcmp(bytes, before, 12 + 10 * 24) &&
        !memcmp(bytes + 12 + 10 * 24 + 6, before + 12 + 10 * 24 + 6, sizeof(bytes) - (12 + 10 * 24 + 6)));
  memcpy(before, bytes, sizeof(bytes));
  const float invalid[3] = {20, INFINITY, 134};
  CHECK(gh_enemy_set_data_position_00295380(&page, 11, invalid) == GH_ACTOR_MOTION_UNSUPPORTED &&
        !memcmp(before, bytes, sizeof(bytes))); /*No partial XYZ on failure.*/
  CHECK(!gh_enemy_set_data_position_00295380(&page, 0xff, position) &&
        !memcmp(before, bytes, sizeof(bytes)));
  CHECK(!gh_enemy_set_data_position_00295380(&page, 63, position) &&
        !memcmp(before, bytes, sizeof(bytes))); /*Absent stamp is native no-op.*/
  page.size--;
  CHECK(gh_enemy_set_data_position_00295380(&page, 22, position) == GH_ACTOR_MOTION_BOUNDS &&
        !memcmp(before, bytes, sizeof(bytes)));
  return 0;
}

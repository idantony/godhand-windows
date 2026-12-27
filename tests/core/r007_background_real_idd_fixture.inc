/* Original R007 TBL1 member0 in both languages and both card games.
 * Poker's four-entry texture table must not be mistaken for BJ's three. */
static void r007_real_background_stage_regression(gh_disc *disc)
{
  static const char *const paths[] = {"id/idblackjack.idd", "id/local/us/idblackjack_us.idd",
                                      "id/idpoker.idd", "id/local/us/idpoker_us.idd"};
  static const uint64_t hashes[] = {UINT64_C(0xceb92532958ed69d), UINT64_C(0xceb92532958ed69d),
                                    UINT64_C(0x0b22467c0258a869), UINT64_C(0xfa92a5348a346bce)};
  for (unsigned n = 0; n < 4; n++) {
    size_t size = 0;
    uint8_t *idd = payload(disc, paths[n], &size);
    gh_bundle bundle = {0};
    gh_bundle_entry table = {0};
    CHECK(gh_bundle_open(idd, size, &bundle) == GH_BUNDLE_OK &&
          gh_bundle_find(&bundle, "TBL", 1, &table) == GH_BUNDLE_OK);
    CHECK(table.size >= 8 && u32(table.bytes) == (n < 2 ? 3u : 4u));
    uint32_t count = u32(table.bytes), offset = u32(table.bytes + 4);
    size_t end = table.size;
    CHECK(offset >= 4 + (size_t)count * 4 && offset < table.size);
    for (unsigned i = 1; i <= count; i++) {
      uint32_t next = u32(table.bytes + 4 * i);
      CHECK(!next || (next >= 4 + (size_t)count * 4 && next <= table.size));
      if (next > offset && next < end)
        end = next;
    }
    const uint8_t *source = table.bytes + offset;
    size_t bytes = end - offset;
    CHECK(bytes == 0x405e0);
    uint64_t hash = UINT64_C(14695981039346656037);
    for (size_t i = 0; i < bytes; i++)
      hash = (hash ^ source[i]) * UINT64_C(1099511628211);
    CHECK(hash == hashes[n]);
    gh_stage_textures *owner = NULL;
    const gh_stage_material *material = NULL, *again = NULL;
    CHECK(gh_stage_textures_create(&owner) == GH_STAGE_OK);
    gh_stage_texture_cursor before = {0}, after = {0};
    CHECK(gh_stage_texture_cursor_get(owner, &before) == GH_STAGE_OK);
    CHECK(gh_stage_r007_background_resolve(owner, source, bytes, &material) == GH_STAGE_OK && material);
    CHECK(material->source == source && material->source_bytes == bytes && material->rgba_gs &&
          material->rgba_bytes == 512u * 512u * 4u && material->width == 512 && material->height == 512 &&
          material->psm == 19 && material->record_mode == 1 && material->cache_pool == 3 &&
          !material->draw_tcc && !material->draw_tfx &&
          material->source_tex0 == UINT64_C(0x20039e0265323800) && material->cache_id);
    CHECK(gh_stage_r007_background_resolve(owner, source, bytes, &again) == GH_STAGE_OK &&
          again == material);
    CHECK(gh_stage_texture_cursor_get(owner, &after) == GH_STAGE_OK &&
          !memcmp(&before, &after, sizeof before));
    /* Source copy with one changed pixel is not another accepted card game. */
    uint8_t *bad = malloc(bytes);
    CHECK(bad);
    memcpy(bad, source, bytes);
    bad[0x200] ^= 1;
    again = NULL;
    CHECK(gh_stage_r007_background_resolve(owner, bad, bytes, &again) == GH_STAGE_UNSUPPORTED && !again);
    CHECK(gh_stage_r007_background_resolve(owner, source, bytes - 1, &again) == GH_STAGE_UNSUPPORTED &&
          !again);
    free(bad);
    CHECK(gh_stage_texture_forget_source_range(owner, idd, size) == GH_STAGE_OK);
    gh_stage_textures_destroy(owner);
    free(idd);
  }
}

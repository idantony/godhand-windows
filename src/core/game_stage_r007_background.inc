/* Original1D4FD0's15BCF0->15DDF8 fixed T32 upload. No cache-channel
 * allocation: the original supplies TBP3800 and CBP1CF0 explicitly. */
gh_stage_status gh_stage_r007_background_resolve(gh_stage_textures *s, const void *raw, size_t bytes,
                                                 const gh_stage_material **out)
{
  if (!s || !raw || !out)
    return GH_STAGE_ARGUMENT;
  *out = NULL;
  const uint8_t *b = raw;
  const uint64_t tex0 = (UINT64_C(0x2000000265320000) & UINT64_C(0xfff8001fffffc000)) | UINT64_C(0x3800) |
                        (UINT64_C(0x1cf0) << 37);
  if (bytes != 0x405e0 || u32(b) != 1 || u32(b + 24) || u64(b + 32) != UINT64_C(0x2000000265320000))
    return GH_STAGE_UNSUPPORTED;
  for (stage_material_node *n = s->materials; n; n = n->next)
    if (n->view.source == b && n->view.source_bytes == bytes && n->view.cache_pool == 3 &&
        n->view.source_tex0 == tex0) {
      *out = &n->view;
      return GH_STAGE_OK;
    }
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < bytes; i++)
    hash = (hash ^ b[i]) * UINT64_C(1099511628211);
  if (hash != UINT64_C(0xceb92532958ed69d) && hash != UINT64_C(0xfa92a5348a346bce) &&
      hash != UINT64_C(0x0b22467c0258a869))
    return GH_STAGE_UNSUPPORTED;
  gh_font_slot slot = {0};
  slot.bound = 1;
  slot.mst = b;
  slot.mst_size = bytes;
  for (unsigned i = 0; i < 2; i++) {
    slot.table_offset[i] = u32(b + 8 + 4 * i);
    slot.table_count[i] = u16(b + 16 + 2 * i);
  }
  if (slot.table_count[0] != 1 || slot.table_count[1] != 1)
    return GH_STAGE_UNSUPPORTED;
  gh_font_transfer image, clut;
  if (gh_font_transfer_at(&slot, 0, 0, &image) || gh_font_transfer_at(&slot, 1, 0, &clut) || image.psm ||
      image.width != 64 || image.height != 1024 || image.buffer_width != 1 || image.destination_base ||
      clut.psm || clut.width != 16 || clut.height != 16 || clut.buffer_width != 1 || clut.destination_base)
    return GH_STAGE_UNSUPPORTED;
  if (s->material_count == SIZE_MAX || s->next_material_id == UINT64_MAX ||
      s->vram_generation == UINT64_MAX)
    return GH_STAGE_MEMORY;
  stage_material_node *n = calloc(1, sizeof(*n));
  if (!n)
    return GH_STAGE_MEMORY;
  uint8_t *candidate = malloc(VRAM_BYTES);
  n->pixels = malloc(512u * 512u * 4u);
  if (!candidate || !n->pixels) {
    free(candidate);
    free(n->pixels);
    free(n);
    return GH_STAGE_MEMORY;
  }
  memcpy(candidate, s->vram, VRAM_BYTES);
  gh_stage_status status = transfer(candidate, &image, 0x3800);
  if (!status)
    status = transfer(candidate, &clut, 0x1cf0);
  gh_stage_channel channel = {0};
  channel.valid = 1;
  channel.psm = 19;
  channel.width = channel.height = 512;
  channel.base = 0x3800;
  channel.clut_base = 0x1cf0;
  channel.tex0 = tex0;
  channel.source = b;
  if (!status) {
    /* channel_rgba reads only VRAM; restore the owner pointer before returning. */
    uint8_t *previous = s->vram;
    s->vram = candidate;
    status = channel_rgba(s, channel, n->pixels, 512u * 512u * 4u, 1);
    s->vram = previous;
  }
  if (status) {
    free(candidate);
    free(n->pixels);
    free(n);
    return status;
  }
  free(s->vram);
  s->vram = candidate;
  s->vram_generation++;
  n->vram_generation = s->vram_generation;
  n->view = (gh_stage_material){
      b, n->pixels, bytes, 512u * 512u * 4u, ++s->next_material_id, tex0, 512, 512, 1, 3, 19, 0, 0};
  n->next = s->materials;
  s->materials = n;
  s->material_count++;
  *out = &n->view;
  return GH_STAGE_OK;
}

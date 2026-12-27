/* Shared actual200CB0/201160 ->2ACCF8 casino IDD loading. Only caller's
 * original file/slot differ. The existing UI owner keeps its later stages. */
static gh_scene_status room_casino_idd_load(gh_game_services *s, unsigned slot, const char *common,
                                            const char *us, uint8_t *stage, uint32_t *job,
                                            gh_r207_allocation *allocation, gh_bundle_entry *image,
                                            gh_id_pair *captured, uint32_t *pc)
{
  if (!s || !pc || !stage || !job || !allocation || !image || !captured || slot >= 32 || !s->b.work ||
      !s->b.id || !s->b.assets || !s->b.assets->dvd || !s->b.assets->heap) {
    if (pc)
      *pc = 0x200cb0;
    return GH_SCENE_ARGUMENT;
  }
  gh_dvd_jobs *dvd = s->b.assets->dvd;
  if (!*stage) {
    const char *path = s->b.work->language == 0 ? common : s->b.work->language == 1 ? us : NULL;
    if (!path) {
      *pc = 0x2acfa8;
      return GH_SCENE_UNSUPPORTED;
    }
    if (s->b.id->pair[slot].bound) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
    size_t index;
    gh_disc_entry file;
    if (gh_disc_find(dvd->disc, path, &index) || gh_disc_entry_at(dvd->disc, index, &file) ||
        file.size > SIZE_MAX) {
      *pc = 0x2acfa8;
      return GH_SCENE_CALLEE;
    }
    image->size = (size_t)file.size;
    *job = gh_dvd_read_alloc(dvd, path, allocation, s->b.assets->heap, 0, 0, 0, 0);
    if (!*job) {
      *pc = 0x200cb0;
      return GH_SCENE_CALLEE;
    }
    *stage = 1;
  }
  if (*stage == 1) {
    while (gh_dvd_check(dvd, *job))
      if (gh_dvd_pump(dvd) != GH_DVD_OK) {
        *pc = 0x201160;
        return GH_SCENE_CALLEE;
      }
    if (dvd->failed_id == *job || !allocation->pointer) {
      *pc = 0x201160;
      return GH_SCENE_CALLEE;
    }
    image->bytes = allocation->pointer;
    if (gh_id_set_data_002accf8(s->b.id, slot, image)) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
    *captured = s->b.id->pair[slot];
    *stage = 2;
  }
  if (*stage >= 2) {
    const gh_id_pair *p = &s->b.id->pair[slot];
    if (!p->bound || p->data.bytes != captured->data.bytes || p->data.size != captured->data.size ||
        p->texture_data.bytes != captured->texture_data.bytes ||
        p->texture_data.size != captured->texture_data.size) {
      *pc = 0x2accf8;
      return GH_SCENE_CALLEE;
    }
  }
  *pc = 0;
  return GH_SCENE_OK;
}

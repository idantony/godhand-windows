/* R201 OM359 initial SEQ and OM35C's synchronous machine loop.
 * Birth uses the real caller; later consumption retains registry+DAT epoch. */
#include "game_om359.h"
#include "game_om_frame.h"
static const gh_om_object *r201_machine_voice_owner(const struct voice *v, const gh_om_factory **f)
{
  if (!v || !v->registered_r201_machine || !v->source_owner || !v->model ||
      v->part_index != ((v->registered_r201_machine == 1 || v->registered_r201_machine == 3) ? 5 : -1) || !v->model->work ||
      v->model->work->room != 0x201)
    return NULL;
  const gh_om_object *o = (v->registered_r201_machine == 1 || v->registered_r201_machine == 3) ? gh_om359_registered_owner(v->model, f)
                          : v->registered_r201_machine == 2 ? gh_om35c_registered_owner(v->model, f)
                                                            : NULL;
  const gh_object_view *r = &v->r201_machine_resource;
  return o && *f == v->object_factory && o->handle == v->object_handle && o->resource.bytes == r->bytes &&
                 o->resource.file_extent == r->file_extent && o->resource.source.owner == r->source.owner &&
                 o->resource.source.owner_identity == r->source.owner_identity &&
                 o->resource.source.generation == r->source.generation &&
                 !gh_game_objects_validate_source(o->resource_manager, &r->source, r->bytes, r->file_extent)
             ? o
             : NULL;
}
#include "se_voice_r201_machine_control.inc"
static int r201_machine_attack_literal(const gh_actor_motion *m, const gh_sequence_sound_proof *o,
                                       int16_t bank, int16_t program)
{
  if (!m || !o || !m->sequence_valid || o->model != m->b.model || o->resource != m->b.resource ||
      o->resource_bytes != m->b.resource_bytes || o->sequence_offset != m->sequence_offset ||
      o->source_bank != bank || o->bank != bank || o->source_program != program || o->program != program ||
      o->source_flags || o->variations)
    return 0;
  const unsigned row = gh_om359_motion_row(m);
  unsigned count;
  uint64_t expected;
  if (row == 0x10 || row == 0x1c || row == 0x28) {
    count = 5;
    expected = row == 0x10 ? UINT64_C(0xe4e79a8ca1b669aa) : UINT64_C(0x82c7312208f531aa);
  } else if (row == 0x18 || row == 0x24 || row == 0x30) {
    count = 3;
    expected = UINT64_C(0x0f45b88e5043de35);
  } else if (row == 0xc) {
    count = 3;
    expected = UINT64_C(0x236c734513c798c4);
  } else
    return 0;
  if (o->record_index >= count || o->resource_bytes < 0x20 + 12u * count ||
      o->sequence_offset > o->resource_bytes - (0x20 + 12u * count))
    return 0;
  const uint8_t *seq = o->resource + o->sequence_offset, *table = seq + 0x20,
                *literal = table + 12u * (unsigned)o->record_index;
  if (h(seq + 12) != 0x20 || h(seq + 14) != count ||
      memcmp(m->pending_sound.sequence_record, literal, 12) || h(literal + 2) != (unsigned)program ||
      literal[8] != (unsigned)bank)
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < 12u * count; i++)
    hash = (hash ^ table[i]) * UINT64_C(1099511628211);
  return hash == expected;
}
static unsigned r201_machine_voice_birth(const gh_actor_model *model, int32_t part, int16_t bank,
                                         int16_t program, const void *key, const gh_sequence_sound_proof *o,
                                         const gh_om_object **object, const gh_om_factory **f)
{
  if(!model||!key||(part!=-1&&part!=5)||(bank!=0&&bank!=2)|| !model->work ||
      model->work->room != 0x201)
    return 0;
  if (!o && part == 5 &&
      ((bank == 0 && program == 0x5b) || (bank == 2 && (program == 0x87 || program == 0x8c))) &&
      gh_om359_control_sound_request(model, (const gh_motion_sound_request *)key)) {
    *object = gh_om359_registered_owner(model, f);
    return *object ? 3u : 0;
  }
  if(!o&&part==-1&&bank==2&&program==0x7d&&
      gh_om35c_sound_request(model, (const gh_motion_sound_request *)key)) {
    *object = gh_om35c_registered_owner(model, f);
    return *object ? 2u : 0;
  }
  const gh_actor_motion *m = model->motion_owner;
  if (part == 5 && m && key == &m->pending_sound && r201_machine_attack_literal(m, o, bank, program)) {
    *object = gh_om359_registered_owner(model, f);
    return *object ? 1u : 0;
  }
  if (!o || part != 5 || !m || !gh_om359_initial_motion(m) || key != &m->pending_sound ||
      o->model != model || o->resource != m->b.resource || o->resource_bytes != m->b.resource_bytes ||
      o->sequence_offset != m->sequence_offset || o->source_bank != 2 || o->bank != 2 ||
      o->source_program != program || o->program != program || o->source_flags || o->variations ||
      o->record_index >= 3)
    return 0;
  static const uint8_t literal[3][12] = {{1, 0, 0x79, 0, 0, 0, 0, 0, 2, 0, 0, 0},
                                         {1, 0, 0x7b, 0, 0, 0, 0, 0, 2, 0, 0, 0},
                                         {50, 0, 0x78, 0, 0, 0, 0, 0, 2, 0, 0, 0}};
  if (memcmp(m->pending_sound.sequence_record, literal[o->record_index], 12) ||
      h(literal[o->record_index] + 2) != (unsigned)program || o->resource_bytes < 0x44 ||
      o->sequence_offset > o->resource_bytes - 0x44 ||
      memcmp(o->resource + o->sequence_offset + 0x20 + 12u * (unsigned)o->record_index,
             literal[o->record_index], 12))
    return 0;
  *object = gh_om359_registered_owner(model, f);
  return *object ? 1u : 0;
}
static int r201_machine_voice_profile(const struct voice *v, int16_t bank, int16_t program,
                                      const uint8_t *p, const uint8_t *sample)
{
  if(v&&v->registered_r201_machine==3)return r201_machine_control_profile(v,bank,program,p,sample);
  const gh_om_factory *f = NULL;
  if(!r201_machine_voice_owner(v,&f)||(bank!=0&&bank!=2)||v->requested_bank!=bank||v->info.bank!=bank||
      v->requested_program != program || v->info.program != program || v->variants)
    return 0;
  if (!bank) {
    static const uint32_t row[16] = {0x011c0000u, 0x100008eu, 0x264u,      0x220000u, 0x6e006eu, 0x5a0040u,
                                     0,           0,          0x60005u,    0,         0xffffu,   0,
                                     0xcde10u,    16000u,     0x5fc080ffu, 0};
    if (v->registered_r201_machine != 1 || v->direct_request || program != 0x11c)
      return 0;
    for (unsigned i = 0; i < 12; i++)
      if (w(p + 4 * i) != row[i])
        return 0;
    if (sample)
      for (unsigned i = 0; i < 4; i++)
        if (w(sample + 4 * i) != row[12 + i])
          return 0;
    return 1;
  }
  unsigned slot, offset, rate = 16000, gain = 100, loop = 0;
  if (v->registered_r201_machine == 1 && !v->direct_request) {
    if (program == 0x78) {
      slot = 5;
      offset = 0x10a90;
    } else if (program == 0x79) {
      slot = 6;
      offset = 0x13bc0;
    } else if(program==0x7b){slot=8;offset=0x19400;}
  else if(program==0x7a){slot=7;offset=0x16d70;gain=127;} else
      return 0;
  } else if (v->registered_r201_machine == 2 && v->direct_request && program == 0x7d) {
    slot = 9;
    offset = 0x1cca0;
    rate = 14000;
    gain = 127;
    loop = 1;
  } else
    return 0;
  return w(p) == ((unsigned)program << 16 | 2u) && w(p + 4) == (0x04140000u | slot) && w(p + 8) == 0x254u &&
         w(p + 12) == 0x00200000u && w(p + 16) == gain * 0x10001u && w(p + 20) == 0x005a0040u &&
         w(p + 24) == 0x0100ff00u && w(p + 28) == 0x00050000u && w(p + 32) == 0x00030004u &&
         w(p + 36) == 0x300u && w(p + 40) == 0xffffu && !w(p + 44) &&
         (!sample || (w(sample) == offset && w(sample + 4) == rate && w(sample + 8) == 0x5fc080ffu &&
                      w(sample + 12) == loop));
}
static int r201_machine_pcm_bank(const gh_audio_registry *registry,const struct voice *v)
{
  if(v&&v->registered_r201_machine==3)return r201_machine_control_pcm_bank(registry,v);
  gh_sound_span programs, sys, samples, afd;
  const char *path = NULL;
  uint8_t descriptor[48];
  if (!v || (v->requested_bank != 0 && v->requested_bank != 2))
    return 0;
  const int16_t bank = v->requested_bank;
  if (gh_audio_bank_views(registry, bank, &programs, &sys, &samples, &afd) ||
      gh_audio_get_program(registry, bank, v->requested_program, 0, descriptor) ||
      memcmp(descriptor, v->descriptor, 48))
    return 0;
  if (bank == 2) {
    if (gh_audio_external_path(registry, 2, &path) || strcmp(path, "se/r201.afs") ||
        programs.size != 0x1dc0 || sys.size != 0x100 || samples.size != 0x29c20 || afd.size != 0x170 ||
        w(programs.data) != 0x98 || w(programs.data + 4) != 0x20)
      return 0;
  } else if (!gh_audio_startup_ready(registry, 0, 0, 0) || programs.size != 0x4480 || sys.size != 0xc00 ||
             samples.size != 0xd1410)
    return 0;
  const unsigned slot = h(descriptor + 4);
  if (bank == 2 ? (slot != 5 && slot != 6 && slot != 7 && slot != 8 && slot != 9) : slot != 142)
    return 0;
  const unsigned extent = !bank       ? 13808u
                          : slot == 5 ? 12576u
                          : slot == 6 ? 12704u
                          : slot == 7 ? 9856u
                          : slot == 8 ? 14480u
                                      : 9392u;
  const uint64_t expected = !bank       ? UINT64_C(0xe1e0b98b189fc59b)
                            : slot == 5 ? UINT64_C(0x49b21769f79f6781)
                            : slot == 6 ? UINT64_C(0x7fbd5675a8f0213d)
                            : slot == 7 ? UINT64_C(0x5170d97fbe6746d3)
                            : slot == 8 ? UINT64_C(0xc20de027fc2c27eb)
                                        : UINT64_C(0x6ac5736e6a13dd12);
  const unsigned offset = w(sys.data + slot * 16u);
  if (offset > samples.size || extent > samples.size - offset ||
      !r201_machine_voice_profile(v, bank, v->requested_program, descriptor, sys.data + slot * 16u))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 0; i < extent; i++)
    hash = (hash ^ samples.data[offset + i]) * UINT64_C(1099511628211);
  return hash == expected;
}

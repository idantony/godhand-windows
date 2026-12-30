#ifndef GH_GAME_ENEMY_TURN_H
#define GH_GAME_ENEMY_TURN_H
#include "../assets/elf_file_span.h"
#include "game_enemy_entry.h"
#include "game_actor_motion.h"

/* The caller determines the direction after applying the mirror flag.
 * Each row contains one motion offset and its corresponding sequence. */
typedef struct {
  unsigned negative, positive;
} gh_enemy_turn_rows;

/* The two switches at 21434C and 2144F8 use the live dependency
 * after a model exchange. Decode the paired destinations once, including
 * on a resumed call. Original addresses identify data cases only. */
static inline gh_actor_motion_status gh_enemy_turn_rows_00214298(const void *elf, size_t bytes,
                                                                 uint32_t dependency, unsigned variant,
                                                                 uint32_t flags, gh_enemy_turn_rows *out)
{
  if (!out)
    return GH_ACTOR_MOTION_ARGUMENT;
  uint32_t pos = 0x214378, neg = 0x214524;
  const uint32_t index = dependency - 0x200u;
  if (index < 0x7f) {
    const uint8_t *a = gh_elf_file_span(elf, bytes, 0x435940, 0x7f * 4);
    const uint8_t *b = gh_elf_file_span(elf, bytes, 0x435b40, 0x7f * 4);
    if (!a || !b)
      return GH_ACTOR_MOTION_BOUNDS;
    pos = gh_elf_le32(a + index * 4);
    neg = gh_elf_le32(b + index * 4);
  }
  /* Most pairs have adjacent motion/sequence rows. 214418 reverses
   * the row order. The variant and linked-model leaves read live state. */
  static const struct {
    uint32_t positive_pc, negative_pc;
    gh_enemy_turn_rows rows;
  } fixed[] = {
      {0x214378, 0x214524, {0xdc, 0xe4}},     {0x214388, 0x214534, {0x67c, 0x684}},
      {0x214398, 0x214544, {0x259c, 0x25a4}}, {0x2143a8, 0x214554, {0xdc, 0xe4}},
      {0x2143b8, 0x214564, {0x10cc, 0x10d4}}, {0x2143c8, 0x214574, {0x3cb8, 0x3cc0}},
      {0x2143d8, 0x214584, {0x85c, 0x864}},   {0x2143e8, 0x214594, {0x1fe4, 0x1fec}},
      {0x2143f8, 0x2145a4, {0x1594, 0x159c}}, {0x214408, 0x2145b4, {0x3a30, 0x3a38}},
      {0x214418, 0x2145c4, {0x3454, 0x344c}}, {0x21444c, 0x2145f8, {0xd40, 0xd48}},
      {0x21445c, 0x214608, {0x1924, 0x192c}}, {0x21446c, 0x214618, {0x3068, 0x3070}},
      {0x21447c, 0x214628, {0x327c, 0x3284}}, {0x2144d8, 0x214684, {0x22a4, 0x22ac}},
      {0x2144e8, 0x214694, {0x2d5c, 0x2d64}},
  };
  if (pos == 0x214428 && neg == 0x2145d4)
    *out = variant ? (gh_enemy_turn_rows){0xd40, 0xd48} : (gh_enemy_turn_rows){0xd28, 0xd30};
  else if (pos == 0x21448c && neg == 0x214638)
    *out =
        (flags & 0x20000000u) ? (gh_enemy_turn_rows){0x38d0, 0x38d8} : (gh_enemy_turn_rows){0x3748, 0x3750};
  else {
    for (size_t i = 0; i < sizeof fixed / sizeof *fixed; ++i) {
      if (pos == fixed[i].positive_pc && neg == fixed[i].negative_pc) {
        *out = fixed[i].rows;
        return GH_ACTOR_MOTION_OK;
      }
    }
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  return GH_ACTOR_MOTION_OK;
}

/* 2143D8 and 214584 share the MD2 directory across multiple model
 * packs. The live table result identifies this pair after a model swap. */
static inline int gh_enemy_md2_turn(gh_enemy_turn_rows rows)
{
  return rows.negative == 0x85c && rows.positive == 0x864;
}

/* The pair comes from one decoded directory. Validate the SEQ and
 * motion together even if opposite directions use the same motion. */
static inline unsigned gh_enemy_turn_pair(const gh_actor_motion_bindings *b, gh_enemy_turn_rows rows,
                                          size_t motion, size_t seq)
{
  if (!b || !b->resource)
    return 0;
  for (unsigned side = 0; side < 2; ++side) {
    const unsigned row = side ? rows.positive : rows.negative;
    if (row && row <= b->resource_bytes && b->resource_bytes - row >= 8 &&
        motion == gh_elf_le32(b->resource + row) && seq == gh_elf_le32(b->resource + row + 4))
      return row;
  }
  return 0;
}

/* The caller proves ownership and the legal state first. Compare both
 * offsets in the same row, including when an issued C1 survives a state
 * change. Never borrow another model's directory or mix opposite sides. */
static inline unsigned gh_enemy_bound_turn_row(const gh_actor_motion_bindings *b, size_t motion, size_t seq)
{
  const gh_actor_model *model = b ? b->model : NULL;
  const gh_enemy_entry *entry = model ? model->enemy_entry : NULL;
  if (!entry || !model->root.bytes || model->root.size < 0x16d8 || !b->resource ||
      b->resource != entry->resource.bytes || !entry->resource.file_extent_known ||
      b->resource_bytes != entry->resource.file_extent || b->resource_bytes > entry->resource.size)
    return 0;
  const uint8_t *p = model->root.bytes;
  gh_enemy_turn_rows rows;
  if (gh_enemy_turn_rows_00214298(entry->b.boot_elf, entry->b.boot_elf_bytes, gh_elf_le32(p + 0x564),
                                  p[0x2f7], gh_elf_le32(p + 0x16d4), &rows))
    return 0;
  return gh_enemy_turn_pair(b,rows,motion,seq);
}
#endif

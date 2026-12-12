#ifndef GH_GS_INDEXED_LAYOUT_H
#define GH_GS_INDEXED_LAYOUT_H

#include <stdint.h>

/* Native coordinate mapping shared by the T32 and TIM3 upload readers. */
static inline uint64_t gh_gs_psmt8_offset(unsigned x, unsigned y, unsigned pitch) {
    unsigned block_x = (x % 128) / 16, block_y = (y % 64) / 16;
    unsigned local_x = x % 16, local_y = y % 16;
    unsigned block = (block_x & 1) ^ ((block_x & 2) << 1) ^ ((block_x & 4) << 2) ^
                     ((block_y & 1) << 1) ^ ((block_y & 2) << 2);
    unsigned column = ((local_x & 1) << 2) ^ ((local_x & 2) << 3) ^ ((local_x & 4) << 3) ^
                      ((local_x & 8) >> 2) ^ ((local_y & 1) << 3) ^
                      ((local_y & 2) ? 33 : 0) ^ ((local_y & 4) ? 96 : 0) ^ ((local_y & 8) << 4);
    return ((uint64_t)x / 128 + (uint64_t)(y / 64) * pitch) * 8192 + block * 256 + column;
}

/* PSMT4 addresses individual nibbles in 128x128 pages. */
static inline uint64_t gh_gs_psmt4_nibble_offset(unsigned x, unsigned y, unsigned pitch) {
    unsigned block_x = (x % 128) / 32, block_y = (y % 128) / 16;
    unsigned local_x = x % 32, local_y = y % 16;
    unsigned block = ((block_x & 1) << 1) ^ ((block_x & 2) << 2) ^
                     (block_y & 1) ^ ((block_y & 2) << 1) ^ ((block_y & 4) << 2);
    unsigned column = ((local_x & 1) << 3) ^ ((local_x & 2) << 4) ^
                      ((local_x & 4) << 4) ^ ((local_x & 8) >> 2) ^
                      ((local_x & 16) >> 2) ^ ((local_y & 1) << 4) ^
                      ((local_y & 2) ? 65 : 0) ^ ((local_y & 4) ? 192 : 0) ^ ((local_y & 8) << 5);
    return ((uint64_t)x / 128 + (uint64_t)(y / 128) * pitch) * 16384 + block * 512 + column;
}

/* Exact all-pixel pitch comparison for the supported indexed GS layouts.
 * Only floor(y/page_height)*pitch depends on pitch; at the first next-page
 * row (x=0), different pitches necessarily differ. Channel extents are u16
 * and TEX0-derived pitches are 0..31, so the uint64 address arithmetic cannot
 * wrap. Empty extents retain the original loop's vacuous success. */
static inline int gh_gs_indexed_pitch_addresses_equal(unsigned psm,
        unsigned width, unsigned height, unsigned first_pitch, unsigned second_pitch) {
    if (psm != 19 && psm != 20) return 0;
    return !width || !height || first_pitch == second_pitch ||
           height <= (psm == 19 ? 64u : 128u);
}

static inline unsigned gh_gs_csm1_palette256(unsigned index) {
    return (index & ~24u) | ((index & 8) << 1) | ((index & 16) >> 1);
}

#endif

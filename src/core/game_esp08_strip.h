#ifndef GH_GAME_ESP08_STRIP_H
#define GH_GAME_ESP08_STRIP_H
#include "game_effects_trans.h"

/* Send only complete rows, in reverse packet order for equal-depth OT.
 * The last packet submitted contains row zero. */
typedef struct { unsigned count, first, rows; } gh_esp08_batch;
static inline gh_esp08_batch gh_esp08_strip_batch(unsigned side,unsigned index)
{
 gh_esp08_batch batch={0};
 if(side<2||side>GH_EFFECT_TRANS_QUAD_CAPACITY+1)return batch;
 const unsigned width=side-1;
 const unsigned limit=GH_EFFECT_TRANS_QUAD_CAPACITY/width;
 batch.count=(width+limit-1)/limit;
 if(index>=batch.count)return batch;
 batch.first=(batch.count-1-index)*limit;
 const unsigned remaining=width-batch.first;
 batch.rows=remaining<limit?remaining:limit;
 return batch;
}

/* REL-independent ESP08 mesh. 2EB6A8 reduces the next ring's alpha
 * before 2EB888 clears the outside ring. The center keeps full alpha. */
static inline uint32_t gh_esp08_grid_color(uint32_t rgba,unsigned side,
    unsigned mode,unsigned x,unsigned y)
{
 if(!mode)return rgba;
 const unsigned last=side-1;
 unsigned alpha=rgba>>24;
 if(!x||!y||x==last||y==last)alpha=0;
 else if(x==1||y==1||x==last-1||y==last-1)alpha>>=mode-1;
 return (rgba&0xffffffu)|(alpha<<24);
}

/* Original 2EBA50 sets bit zero for a rejected vertex, then 2EBA58 checks
 * the low three bits before the shift at 2EBAF0. In a four-vertex cell
 * this suppresses exactly the triangles touching any rejected vertex.
 * Keep the original strip winding for a surviving second triangle. */
static inline void gh_esp08_cell_triangles(gh_effect_trans_quad *cell,unsigned rejected)
{
 const int a=!(rejected&7u),b=!(rejected&14u);
 if(!a&&b){
  cell->vertices[0]=cell->vertices[2];
  cell->vertices[2]=cell->vertices[3];
 }
 cell->vertex_count=(uint8_t)(a&&b?4:a||b?3:0);
}
#endif

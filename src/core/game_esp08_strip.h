#ifndef GH_GAME_ESP08_STRIP_H
#define GH_GAME_ESP08_STRIP_H
#include "game_effects_trans.h"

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

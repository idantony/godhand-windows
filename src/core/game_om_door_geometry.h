#ifndef GH_GAME_OM_DOOR_GEOMETRY_H
#define GH_GAME_OM_DOOR_GEOMETRY_H
#include "game_om_factory.h"
#include "game_scene_dynamic.h"
#include "../assets/static_mesh_transform.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Persistent canonical429290 mutable .data attributes; loadonceatboot, same
 * bytesborrowed byall doors/rooms. Never assume staticELFmeansconstmemory. */
typedef struct {uint8_t attributes[96];uint8_t initialized;uint8_t ranges307[12],ranges307_initialized;uint8_t ranges322[8],ranges322_initialized;uint8_t ranges323[8],ranges323_initialized;uint8_t ranges346[12],ranges346_initialized;} gh_om_door_shared;
typedef gh_om_door_shared gh_om_shared_tables;
gh_scene_placement_status gh_om_door_shared_from_elf(gh_om_door_shared *,const void *,size_t);
typedef struct {struct gh_scene_dynamic_box *box;gh_om_object *object;gh_scene_dynamic_owner *owner;uint32_t frontier;uint8_t complete;} gh_om_door_geometry;
/* Actual1BD228: size610+.1XYZ, centeredleft/halfheight offset,zeroEuler,
 * sixcanonicalattrs then real12EAD8/12D970. Original644 istypedbox above. */
gh_scene_placement_status gh_om_door_geometry_001bd228(gh_om_door_geometry *,gh_om_object *,gh_scene_dynamic_owner *,const gh_om_door_shared *,gh_static_transform_policy);
/* Original gate setters for an initialized canonical door. */
gh_scene_placement_status gh_om_door_set_lock_001bd178(gh_om_door_geometry *,int on);
gh_scene_placement_status gh_om_door_set_close_001bd120(gh_om_door_geometry *);
gh_scene_placement_status gh_om_door_set_open_001bcfb0(gh_om_door_geometry *,
    int direction,int immediate);
gh_scene_placement_status gh_om_door_rebuild_collision_001bd228(gh_om_door_geometry *,
    const gh_om_door_shared *,gh_static_transform_policy);
gh_scene_placement_status gh_om_door_release_collision_001bd3f0(gh_om_door_geometry *);
gh_scene_placement_status gh_om_door_geometry_abort(gh_om_door_geometry *);
#ifdef __cplusplus
}
#endif
#endif

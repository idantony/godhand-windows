#ifndef GH_GAME_ROOM_MODULE_H
#define GH_GAME_ROOM_MODULE_H
#include "game_room_pack.h"
#include "game_scene_setup.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef enum {GH_ROOM_MODULE_OK,GH_ROOM_MODULE_ARGUMENT,GH_ROOM_MODULE_BUSY,
 GH_ROOM_MODULE_DVD,GH_ROOM_MODULE_VERSION,GH_ROOM_MODULE_PLATFORM,
 GH_ROOM_MODULE_UNSUPPORTED} gh_room_module_status;
/* R206 static initialization owns these two mutable vectors; the REL bytes stay
 * immutable. Original1818 writes their exact IEEE words, with no calls/MT. */
typedef struct {
 float vectors_1c00_1c10[2][4];
 uint32_t constructor_calls;
 uint8_t done;
} gh_room_r206_globals;
typedef struct {
 float vectors_7900_7940[5][4];
 uint32_t constructor_calls;
} gh_room_r501_globals;
/* Native positions keyed by room and original static offset. Only one room
 * is bound at a time. Preserve R301's independent, discontiguous objects. */
typedef union {
 struct {float r301_4f80[1][4],r301_4fa0[1][4];};
 uint8_t r000_skill_list_3880[0x94];
 float r607_26c0[3][4];
 float r700_3280[37][4];
 float r701_1a80[21][4];
 float r702_1300[2][4];
} gh_room_static_vectors;
/* Native constructors run only after the complete module matches its profile.
 * Keep the original allocation alive for bounded source/asset diagnostics. */
typedef struct {
 gh_room_pack input;uint16_t room;uint8_t bound;
 gh_scene_hook hook4,hook8,hook12;
 gh_room_r206_globals r206_globals;
 gh_room_r501_globals r501_globals;
 uint32_t r022_move_line[3]; /* REL 3D00, owned independently of disc bytes. */
 gh_room_static_vectors vectors;
 uint32_t vector_constructors;
 uint32_t init_offset,move_offset,end_offset,frontier;int detail;
} gh_room_module;
/* Actual2BE708/2BE838/2BE560 load/wait portion, pinned R002/R003/R020/R021/R100–R105/R110 and stage2 profiles including R206.
 * Release aliases DebugOptimize via actual1FF858/1FFA68 FST directory policy;
 * the canonical physical path below is not a generic basename fallback.
 * R100 PreInit+4 and each profile's +8/+C remain UNRESOLVED until native
 * implementations attach. The pinned two-instruction R105 PreInit has a
 * native return. A hash match never executes REL machine code.
 * Never invokes REL instructions or substitutes an empty successful callback. */
gh_room_module_status gh_room_module_load_002be708(gh_room_module *,uint16_t);
gh_room_module_status gh_room_module_release(gh_room_module *);
/* NULL before binding, for another room, and after release. The original R206
 * Init/Move remain unresolved until their native implementations attach. */
const gh_room_r206_globals *gh_room_module_r206_globals(const gh_room_module *);
#ifdef __cplusplus
}
#endif
#endif

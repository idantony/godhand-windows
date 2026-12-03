# Registered owner and manager-only removal

The native EMS adapter owns registered object/model resources separately from
membership in the enemy manager linked list. `gh_enemy_ems_remove_00290770`
authenticates the registry owner and validates the complete manager chain before
committing an unlink. A completed call is idempotent; an already unpublished
object has no manager membership to remove. Removal does not unregister its
room object, free its model, or release its effect bank.

The existing `gh_enemy_death_mark_00312708` service already accepts registered
scenery owners, validates their model/view profile, detaches attached voices,
and applies its supported mark. The adapter now allows that existing service
to authenticate scenery rather than rejecting the owner before reaching it.
Unsupported descriptors still fail there; this does not implement a new
scenery destructor or relax any live-resource guard.

`game-enemy-2ad` uses the real native factory and read-only disc resources to
check malformed manager links, unchanged manager state
on rejection, retained registry/model/heap after successful manager-only
removal, repeated removal, and the separate live-effect destruction boundary.
The test uses no audio hardware. Runtime save I/O remains a separate contract;
passing this test does not claim a successful disk save or room transition.

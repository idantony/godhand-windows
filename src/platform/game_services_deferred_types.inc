typedef struct gh_services_deferred_enemy {
 struct gh_services_deferred_enemy *next;
 gh_enemy_deferred_2ad token;
 gh_enemy_manager_remove removal;
 gh_enemy_retire_bindings bindings;
 gh_object_sound_binding sound;
 const uint8_t *actor;
 const void *registry_owner;
 uint32_t handle,row,frontier;
 gh_actor_motion_status status;
 const gh_title_player_view *detached;
 uint8_t acknowledged;
} gh_services_deferred_enemy;

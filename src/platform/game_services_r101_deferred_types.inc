/* REL1698 owns these locals until every original2952D0 returns. */
typedef struct {
 const gh_enemy_ems *owner;
 const uint8_t *page;
 uint8_t *counter;
 gh_enemy_ems_set_call pending;
 uint32_t count;
 uint8_t started,index,complete;
} gh_services_r101_deferred;

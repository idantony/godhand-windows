#include "game_enemy_move.h"
/* Pure caller-certificate probe using the actual registered R704 entry. */
static void verify_r704_periodic_source(gh_enemy_actor *actor, gh_game_init_state *init)
{
  C(actor && init);
  gh_enemy_entry *e = &actor->entry;
  gh_actor_model *m = &e->initialize.model.model;
  uint8_t *p = e->object.view.bytes;
  gh_enemy202_move *s = calloc(1, sizeof(*s));
  C(s);
  const gh_enemy202_move *previous = e->reaction_move;
  const uint32_t flags = word(p + 0x16d4);
  const uint8_t delay = p[0x186c];
  const uint16_t hp = (uint16_t)(word(p + 0x54a) & 65535u);
  const gh_game_mt random = init->random;
  s->runtime.entry = e;
  s->runtime.motion = &actor->motion.motion;
  s->substate67_stage = 32;
  s->r704_periodic_stage = 1;
  put(p + 0x16d4, flags | 0x20000000u);
  p[0x186c] = 0;
  e->reaction_move = s;
  for (unsigned odd = 0; odd < 2; odd++) {
    s->r704_periodic_delay = odd ? 40 : 20;
    s->r704_periodic_sound = (gh_motion_sound_request){
        .model = m, .actor = &e->object.view, .bank = 1, .program = odd ? 0x1e : 0x1f};
    gh_motion_sound_request *q = &s->r704_periodic_sound;
    C(gh_enemy_r704_periodic_sound_request(m, q));
    gh_motion_sound_request copy = *q;
    C(!gh_enemy_r704_periodic_sound_request(m, &copy));
    q->bank = 0;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    q->bank = 1;
    q->argument8 = 1;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    q->argument8 = 0;
    s->r704_periodic_delay++;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    s->r704_periodic_delay--;
    p[0x186c] = 1;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    p[0x186c] = 0;
    s->r704_periodic_stage = 2;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    s->r704_periodic_stage = 1;
    put(p + 0x16d4, flags & ~0x20000000u);
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    put(p + 0x16d4, flags | 0x20000000u);
    const gh_object_source_witness source = e->resource.source;
    e->resource.source.generation++;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    e->resource.source = source;
    const uint8_t *bytes = e->resource.bytes;
    e->resource.bytes++;
    C(!gh_enemy_r704_periodic_sound_request(m, q));
    e->resource.bytes = bytes;
    C(gh_enemy_r704_periodic_sound_request(m, q));
  }
  C(!memcmp(&random, &init->random, sizeof(random)) && hp == (word(p + 0x54a) & 65535u));
  e->reaction_move = previous;
  put(p + 0x16d4, flags);
  p[0x186c] = delay;
  free(s);
}

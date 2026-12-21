#include "game_hitarea_internal.h"
#include "game_enemy_r400_wake.h"
typedef struct {
  unsigned calls;
  int allow;
  gh_motion_sound_consumer sound;
  void *context;
  unsigned *draws;
} r400_death_cue_probe;
static gh_actor_motion_status r400_death_cue(void *ctx, const gh_motion_sound_request *q, uint32_t *h,
                                             uint32_t *pc)
{
  r400_death_cue_probe *s = ctx;
  s->calls++;
  *h = 0;
  *pc = 0;
  C(gh_enemy_r400_death_sound_request(q->model, q));
  if (!s->allow) {
    *pc = 0x2cba48;
    return GH_ACTOR_MOTION_UNSUPPORTED;
  }
  return s->sound(s->context, q, h, pc);
}
static uint16_t r400_take_half(const void *p){uint16_t v;memcpy(&v,p,2);return v;}
static unsigned r400_unarmed_take_rows;
/* Actual unarmed EMS Init, original MD/TXE, native13F0 C1/sample. */
static void check_r400_wait_give07(gh_enemy_actor *a, gh_title_player_view *player, gh_scene_nearcheck *nav,
                                   gh_scene_at_manager *at, const gh_bundle *room,
                                   const gh_object_opacity_environment *opacity,
                                   const gh_effect_create_bindings *fx, const uint8_t *elf,
                                   size_t elf_bytes, unsigned *voice_draws)
{
 unsigned selected;C(!a->entry.request.flags&&!a->timers.held&&
  gh_enemy_r400_em10_model(&a->entry.request,word(a->entry.object.view.bytes+0x564),&selected)&&
  selected==a->entry.initialize.model.occurrence);r400_unarmed_take_rows|=1u<<a->entry.request.entry_number;
 gh_game_init_state *init=a->entry.b.init;gh_hitarea_object *body=&a->hitareas.units[0];
 uint8_t *p=a->entry.object.view.bytes;
 const int extra_source=a->motion.motion.motion.offset!=word(a->entry.resource.bytes+0x13f0);
 const gh_enemy_actor saved=*a;gh_game_init_state *old_init=malloc(sizeof(*init));
 uint8_t *raw=malloc(a->entry.object.view.size),*hitbytes=malloc(body->size),*pl=malloc(player->size);
 C(old_init&&raw&&hitbytes&&pl&&init->hitarea_native);
 *old_init=*init;memcpy(raw,p,a->entry.object.view.size);memcpy(hitbytes,body->bytes,body->size);memcpy(pl,player->bytes,player->size);
 gh_title_player_view *old_source=init->hitarea_native->last_hit_actors[body->index];
 for(unsigned sample=0;sample<12;sample++){
  *a=saved;*init=*old_init;memcpy(p,raw,a->entry.object.view.size);memcpy(body->bytes,hitbytes,body->size);memcpy(player->bytes,pl,player->size);
  const unsigned hp=sample<3?sample+1:sample==3?148:4;
  put(p+0x54c,0); /* Contact after the original Init invulnerability expires. */
  uint16_t life=(uint16_t)hp;memcpy(p+0x54a,&life,2);
  put(player->bytes+0x2f4,0x10b00);put(player->bytes+0x5fc,0);
  const uint16_t kind=0x100;memcpy(player->bytes+0x2fe,&kind,2);
  init->hitarea_native->last_hit_actors[body->index]=player;
  put(body->bytes+0x40,0);put(body->bytes+0x44,0x70064);put(body->bytes+0x4c,3);put(body->bytes+0x60,3);
  if(sample==4)a->entry.resource.source.generation++;
  if(sample==5)a->motion.motion.original_call.release_previous=0;
  if (sample == 6)
    a->entry.initialize.model.occurrence ^= 1u;
  if (sample == 7)
    put(p + 0x564, word(p + 0x564) ^ 1u);
  if (sample == 8)
    a->entry.request.dependency_flags ^= 1u;
  if (sample == 9)
    put(p + 0x1648, word(p + 0x1648) ^ 1u);
  if (sample == 10)
    p[0x1651] ^= 1u;
  if (sample == 11) {
    const uint16_t stamp = (uint16_t)(r400_take_half(p + 0x640) ^ 1u);
    memcpy(p + 0x640, &stamp, 2);
  }
  gh_enemy202_hit_call hit={0};uint32_t pc=0;const gh_game_mt before=init->random;
  gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,a,player,1,&pc);
  fprintf(stderr,"R400 Give07 sample%u hp%u status%d pc%X phase%u state%X hp%u saved%u power%u\n",sample,hp,status,pc,hit.phase,word(p+0x2f4),r400_take_half(p+0x54a),word(p+0x17ac),word(p+0x17b4));
  if(sample>=4||(extra_source&&sample==3)){C(status&&r400_take_half(p+0x54a)==hp&&!memcmp(&before,&init->random,sizeof(before)));continue;}
  C(r400_take_half(p+0x54a)==hp-(hp>3?3:hp)&&word(p+0x17ac)==hp&&word(p+0x17b4)==3);
  C(!status&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==(hp>3?1u:2u));
  if(hp<=3)C(!memcmp(&before,&init->random,sizeof(before)));
  C(!gh_enemy202_hit_0020a178(&hit,a,player,1,&pc));
  const gh_game_mt post=init->random;
  C(!gh_enemy202_hit_stun_0028ed28(a,&pc)&&!memcmp(&post,&init->random,sizeof(post)));
  hit.phase=9;
  C(!gh_enemy202_impact_00271810(&hit,a,player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&hit.impact.index==0x10);
  if (sample < 2) {
    r400_death_cue_probe cue = {.sound = a->motion.motion.b.sound,
                                .context = a->motion.motion.b.sound_context,
                                .draws = voice_draws};
    put(p + 0x16d0, word(p + 0x16d0) | 0x200u);
    init->enemies[0x53e] = 1;
    a->motion.motion.b.effect=stage2_release_weapon_effect;
    a->motion.motion.b.context=(void*)&fx->storage;
    a->motion.motion.b.sound = r400_death_cue;
    a->motion.motion.b.sound_context = &cue;
    gh_enemy202_move move = {0};
    C(!gh_enemy202_move_bind_navigation(&move, nav) && !gh_enemy202_move_bind_scene_jump(&move, at, room) &&
      !gh_enemy202_move_bind_opacity(&move, opacity) && !gh_enemy202_move_bind_impact(&move, fx) &&
      !gh_enemy202_move_bind_player_aux_698(&move, NULL));
    /* Original MT remainder selects the two authored8/9 voices. */
    unsigned seed = 0;
    uint32_t draw = 0, variant = 0;
    gh_game_mt expected = {0};
    for (; seed < 1000; seed++) {
      gh_game_mt_seed_0030f2b0(&expected, seed);
      C(!gh_game_mt_next_0030f348(&expected, &draw) && !gh_game_mt_next_0030f348(&expected, &variant));
      if ((variant & 1u) == sample)
        break;
    }
    C(seed < 1000);
    gh_game_mt_seed_0030f2b0(&init->random, seed);
    expected = init->random;
    C(!gh_game_mt_next_0030f348(&expected, &draw));
    gh_actor_motion_status death = gh_enemy202_move_00208be0(&move, a, player, elf, elf_bytes);
    fprintf(stderr, "R400 native death status%d pc%X phase%u row%X cue%u\n", death, move.frontier,
            move.death_phase, (unsigned)move.reaction_resource_offset, cue.calls);
    C(death == GH_ACTOR_MOTION_UNSUPPORTED && move.frontier == 0x2cba48 && move.death_phase == 4 &&
      cue.calls == 1 && !init->enemies[0x53e] &&
      move.reaction_resource_offset == 0x1338 + 8u * (draw & 1u) &&
      !memcmp(&expected, &init->random, sizeof(expected)));
    C(a->motion.motion.original_call.complete && a->motion.motion.original_call.release_previous &&
      a->motion.motion.original_call.blend_frames == 5);
    cue.allow = 1;
    const unsigned previous_draws = *voice_draws;
    const gh_actor_motion_status resumed = gh_enemy202_move_00208be0(&move, a, player, elf, elf_bytes);
    for (unsigned i = previous_draws; i < *voice_draws; i++)
      C(!gh_game_mt_next_0030f348(&expected, &draw));
    fprintf(stderr, "R400 death retry status%d pc%X phase%u cues%u ret%d state%X\n", resumed, move.frontier,
            move.death_phase, cue.calls, move.original_returned, word(p + 0x2f4));
    C(!resumed && move.original_returned && cue.calls == 2 && p[0x2f6] == 1 &&
      !memcmp(&expected, &init->random, sizeof(expected)));
  }
 }
 *a=saved;*init=*old_init;memcpy(p,raw,a->entry.object.view.size);memcpy(body->bytes,hitbytes,body->size);memcpy(player->bytes,pl,player->size);
 init->hitarea_native->last_hit_actors[body->index]=old_source;
 free(old_init);free(raw);free(hitbytes);free(pl);
 fprintf(
     stderr,
     "PASS actual R400 stamp%u MD%u unarmed native Give07 HP1/2/3 deaths, F0-only148->145; two8/9 nativePCM, generation/release/MD/TXE/immutable-source/issued-source/1651+640 stamp refusals\n",
     a->entry.request.entry_number, a->entry.initialize.model.occurrence);
}

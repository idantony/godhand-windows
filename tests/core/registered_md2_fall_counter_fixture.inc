/* Explicit phase3 component vectors on the real factory/ABC motion and
 * published PL00 Give12 ledger. HP, selectors and seeded MT below are fixture
 * inputs. This does not claim a recorded gameplay result or inject a replay. */
static int check_registered_md2_fall_counter(gh_enemy_actor *enemy,
 gh_game_title_player *player)
{
 gh_enemy_entry *entry=&enemy->entry;
 gh_game_init_state *init=entry->b.init;
 gh_hitarea_object *body=&enemy->hitareas.units[0];
 uint8_t *actor=entry->object.view.bytes,*pl=player->view.bytes;
 const size_t actor_bytes=entry->object.view.size,player_bytes=player->view.size;
 CHECK(actor&&actor_bytes>=0x1944&&pl&&player_bytes>=0x1684&&
   body->bytes&&body->size>=0x64&&init&&enemy->motion.motion.bound&&
   enemy->motion.motion.complete&&enemy->motion.motion.sequence_valid&&
   enemy->motion.motion.motion.offset==word(entry->resource.bytes+0xabc)&&
   enemy->motion.motion.sequence_offset==word(entry->resource.bytes+0xac0));
 const gh_title_player_view *hit_source=NULL;
 CHECK(!gh_hitarea_object_last_hit_actor(body,&hit_source)&&hit_source==&player->view&&
   death_half(body->bytes+0x46)==0x12&&word(body->bytes+0x4c)==12&&
   !word(body->bytes+0x40)&&death_half(body->bytes+0x44)==10&&
   word(body->bytes+0x60)==3);

 uint8_t *saved_actor=malloc(actor_bytes),*expected_actor=malloc(actor_bytes);
 uint8_t *saved_player=malloc(player_bytes),*expected_player=malloc(player_bytes);
 uint8_t *saved_body=malloc(body->size),*expected_body=malloc(body->size);
 CHECK(saved_actor&&expected_actor&&saved_player&&expected_player&&saved_body&&expected_body);
 memcpy(saved_actor,actor,actor_bytes);memcpy(saved_player,pl,player_bytes);
 memcpy(saved_body,body->bytes,body->size);
 const gh_hitarea_object original_body=*body;
 const gh_actor_motion original_motion=enemy->motion.motion;
 const gh_game_mt original_random=init->random;
 uint8_t original_heat[sizeof(init->heat)];memcpy(original_heat,init->heat,sizeof(original_heat));

 uint32_t seeds[2]={0};int found[2]={0};
 for(uint32_t seed=0;seed<1024&&(!found[0]||!found[1]);++seed){
  gh_game_mt candidate;uint32_t draw;
  gh_game_mt_seed_0030f2b0(&candidate,seed);
  CHECK(!gh_game_mt_next_0030f348(&candidate,&draw));
  const unsigned outcome=draw%6u?1u:0u;
  if(!found[outcome]){seeds[outcome]=seed;found[outcome]=1;}
 }
 CHECK(found[0]&&found[1]);

 /* Only 1 and 2 roll. Check the zero case and both ends of the
  * higher no-roll range with the same published Take. */
 static const uint8_t no_roll[] = {0, 3, 255};
 for (unsigned test = 0; test < 8 + sizeof(no_roll); ++test) {
   memcpy(actor, saved_actor, actor_bytes);
   memcpy(pl, saved_player, player_bytes);
   *body = original_body;
   memcpy(body->bytes, saved_body, body->size);
   enemy->motion.motion = original_motion;
   memcpy(init->heat, original_heat, sizeof(original_heat));
   init->heat[0x10] = 0;
   uint8_t expected_heat[sizeof(init->heat)];
   memcpy(expected_heat, init->heat, sizeof(expected_heat));

   memcpy(actor + 0x2f4, &(uint32_t){0x00010701}, 4);
   memcpy(actor + 0x3ac, &(uint16_t){4}, 2);
   memcpy(actor + 0x548, &(uint16_t){148}, 2);
   memcpy(actor + 0x54a, &(uint16_t){112}, 2);
   memcpy(actor + 0x54c, &(uint32_t){0x40400000}, 4);
   memcpy(actor + 0x17ac, &(uint32_t){124}, 4);
   memcpy(actor + 0x17b4, &(uint32_t){12}, 4);
   memcpy(actor + 0x16d0, &(uint32_t){0x04201002}, 4);
   memcpy(actor + 0x16d4, &(uint32_t){0x08000000}, 4);
   actor[0x17b8] = 1;
   memset(actor + 0x17cc, 0, 4);
   memset(actor + 0x1740, 0, 4);
   memset(pl + 0x5fc, 0, 4);
   if (test == 2)
     memcpy(actor + 0x17cc, &(uint32_t){0x3f800000}, 4);
   if (test == 3)
     memcpy(actor + 0x1740, &(uint32_t){0x3f800000}, 4);
   if (test == 4)
     memcpy(pl + 0x5fc, &(uint32_t){1}, 4);
   if (test == 5)
     enemy->motion.motion.b.resource = NULL;
   if (test == 6)
     memcpy(body->bytes + 0x4c, &(uint32_t){11}, 4);
   if (test >= 8)
     actor[0x17b8] = no_roll[test - 8];
   memcpy(expected_actor, actor, actor_bytes);
   memcpy(expected_player, pl, player_bytes);
   memcpy(expected_body, body->bytes, body->size);
   const gh_actor_motion expected_motion = enemy->motion.motion;

   gh_game_mt_seed_0030f2b0(&init->random, seeds[test == 1 ? 1 : 0]);
   gh_game_mt expected_random = init->random;
   uint32_t draw = 0;
   if (test < 2) {
     CHECK(!gh_game_mt_next_0030f348(&expected_random, &draw));
     CHECK((draw % 6u == 0) == (test == 0));
   }
   if (test == 0) {
     memcpy(expected_actor + 0x54a, &(uint16_t){124}, 2);
     memcpy(expected_actor + 0x54c, &(uint32_t){0x40000000}, 4);
     memcpy(expected_actor + 0x17c4, &(uint32_t){UINT32_MAX}, 4);
     memset(expected_actor + 0x17c8, 0, 2);
     expected_actor[0x1867] = 0;
     memcpy(expected_actor + 0x2f4, &(uint32_t){0x0901}, 4);
   }
   gh_title_player_view counterfeit = player->view;
   const gh_title_player_view *consumer = test == 7 ? &counterfeit : &player->view;
   gh_enemy202_hit_call call = {.phase = 3, .effect = 0x12};
   uint32_t pc = 0;
   const gh_actor_motion_status status = gh_enemy202_hit_0020a178(&call, enemy, consumer, 1, &pc);
   if (test < 4 || test >= 8) {
     CHECK(!status && !pc && call.phase == 5 && call.reacted == (test != 0) &&
           death_half(actor + 0x54a) == (test ? 112 : 124) &&
           word(actor + 0x2f4) == (test ? 0x00010701u : 0x0901u));
     CHECK(!gh_enemy202_hit_0020a178(&call, enemy, &player->view, 1, &pc) && !pc && call.phase == 5 &&
           call.reacted == (test != 0));
   } else {
     /* Boost is outside this certified native caller domain. It remains an
    * explicit no-write/no-draw refusal instead of widening ordinary Take. */
     CHECK(status && pc);
     if (test == 4)
       CHECK(pc == 0x20a178 || pc == 0x20a7e0);
   }
   CHECK(!memcmp(actor, expected_actor, actor_bytes) && !memcmp(pl, expected_player, player_bytes) &&
         !memcmp(body->bytes, expected_body, body->size) &&
         !memcmp(&enemy->motion.motion, &expected_motion, sizeof(expected_motion)) &&
         !memcmp(init->heat, expected_heat, sizeof(expected_heat)) &&
         !memcmp(&init->random, &expected_random, sizeof(expected_random)));
 }

 *body=original_body;memcpy(body->bytes,saved_body,body->size);
 enemy->motion.motion=original_motion;
 memcpy(actor,saved_actor,actor_bytes);memcpy(pl,saved_player,player_bytes);
 memcpy(init->heat,original_heat,sizeof(original_heat));init->random=original_random;
 CHECK(!memcmp(actor,saved_actor,actor_bytes)&&!memcmp(pl,saved_player,player_bytes)&&
   !memcmp(body->bytes,saved_body,body->size)&&
   !memcmp(&enemy->motion.motion,&original_motion,sizeof(original_motion))&&
   !memcmp(init->heat,original_heat,sizeof(original_heat))&&
   !memcmp(&init->random,&original_random,sizeof(original_random)));
 free(expected_body);free(saved_body);free(expected_player);free(saved_player);
 free(expected_actor);free(saved_actor);
 printf(
     "PASS registered MD2 fall Take phase3: selector1 seeds%u/%u recover124-0901 versus retain112-0701, exact one-draw MT/retry, stun, block and no-roll selectors, retained boost/resource/Take/source guards\n",
     seeds[0], seeds[1]);
 return 0;
}

/* 20A524 and the common tail after 28FB88. Start a new balance only
 * after the cooldown and immunity checks. The damage callee may scale
 * the HP loss, but both original running totals use the issued power. */
static void begin_damage_debit(gh_enemy_actor *enemy, uint8_t *p)
{
  if (enemy) {
    enemy->take_debit.valid = 0;
    enemy->wall_hit.valid = 0;
  }
  put(p + 0x17ac, half(p + 0x54a));
}

static void finish_damage_debit(gh_enemy_actor *enemy, uint8_t *p, uint32_t power)
{
  put(p + 0x17a4, word(p + 0x17a4) + power);
  put(p + 0x17a8, word(p + 0x17a8) + power);
  put(p + 0x17b4, power);
  if (!enemy)
    return;
  enemy->take_debit.owner_identity = enemy->entry.resource.source.owner_identity;
  enemy->take_debit.generation = enemy->entry.resource.source.generation;
  enemy->take_debit.handle = enemy->entry.handle;
  enemy->take_debit.before = word(p + 0x17ac);
  enemy->take_debit.after = half(p + 0x54a);
  enemy->take_debit.power = power;
  enemy->take_debit.total = word(p + 0x17a4);
  enemy->take_debit.chain = word(p + 0x17a8);
  enemy->take_debit.effect = 0;
  enemy->take_debit.item = word(p + 0x560);
  enemy->take_debit.valid = 1;
}

/* A completed debit can outlive the Take cursor and the original
 * collision. Match it to this actor's live ledger, including a zero
 * to zero debit where the HP difference carries no information. */
int gh_enemy_current_take_debit(const gh_enemy_actor *enemy, const uint8_t *p, unsigned power)
{
  return enemy && p && enemy->take_debit.valid && enemy->entry.object.view.bytes == p &&
         enemy->entry.object.view.size >= 0x17b8 &&
         enemy->take_debit.handle == enemy->entry.handle &&
         enemy->take_debit.owner_identity == enemy->entry.resource.source.owner_identity &&
         enemy->take_debit.generation == enemy->entry.resource.source.generation &&
         enemy->take_debit.before == word(p + 0x17ac) && enemy->take_debit.after == half(p + 0x54a) &&
         power && enemy->take_debit.power == power && word(p + 0x17b4) == power &&
         enemy->take_debit.total == word(p + 0x17a4) && enemy->take_debit.chain == word(p + 0x17a8);
}

static int paid_scenery_hit(const gh_enemy_actor *enemy, const uint8_t *p, unsigned power)
{
  if (word(p + 0x17ac))
    return gh_enemy_paid_hit(p, power);
  return !half(p + 0x54a) && gh_enemy_current_take_debit(enemy, p, power);
}

int gh_enemy_retains_take(const gh_enemy_actor *enemy, const uint8_t *p, unsigned effect, unsigned power)
{
  return effect && gh_enemy_current_take_debit(enemy, p, power) && enemy->take_debit.effect == effect &&
         paid_scenery_hit(enemy, p, power);
}

/* The native24F638/2501C0 wake recoil publishes262750(mode0)
 *Give2E10 even after its sender reached zero HP.20A3D8 tests only
 *the receiving actor's life. Authenticate the two real MD1 EMS owners. */
static int r103_wake_md1_body_contact(const gh_enemy202_hit_call *call, const gh_enemy_actor *enemy,
                                      const gh_hitarea_object *body, const gh_title_player_view *source,
                                      unsigned rank)
{
  if (!call || !enemy || !source || rank != 1 || !enemy->hitareas.created[0] ||
      !body || !body->bytes || body->size < 0x64)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  const int wall = word(body->bytes + 0x4c) == 1;
  if (!p || e->object.view.size < 0x17c4 || !e->b.init || !e->b.work || e->b.work->room != 0x103 || !e->published ||
      e->request.entry_number != 7 || e->request.appearance != 24 || e->request.object_kind != 0x204 ||
      e->request.dependency_kind != 0x203 || !gh_enemy204_is_r103_entry(&e->request, 0x103) ||
      e->initialize.model.occurrence != 1 || e->resource.kind != 0x204 || !e->resource.file_extent_known ||
      e->resource.file_extent != 5274560u || e->resource.file_extent > e->resource.size ||
      !gh_enemy_entry_model_has_registered_resource(&e->initialize.model.model) ||
      !owned_reaction_invocation(enemy) || body != &enemy->hitareas.units[0] ||
      body->fallback || body->group != 2 || body->state != e->b.init ||
      e->b.init->heat[0x10] || word(body->bytes + 0x40) != UINT32_MAX ||
      word(body->bytes + 0x44) != 0x002e0000u || (!wall && word(body->bytes + 0x4c) != 10) ||
      word(body->bytes + 0x60) != 3 || e->object.view.original_vtable214 != 0x4479c8u ||
      word(p + 0x214) != 0x4479c8u || half(p + 0x2fe) != 0x204 || word(p + 0x564) != 0x203 ||
      half(p + 0x640) != 7 || p[0x1650] != 24 || word(p + 0x16d0) != (wall?0x04200002u:0x04200402u) ||
      word(p + 0x16d4) != 0x08000000u || half(p + 0x3ac) || p[0x17bc] != 1 || p[0x17bd] != 1 || p[0x17c3] ||
      word(p + 0x6ec) || word(p + 0x6f0) || enemy->timers.held || enemy->timers.loose ||
      gh_enemy_timers_room_weapon(&enemy->timers))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *last = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &last) || last != source || source == owner)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  const gh_actor_motion *flight = sender ? sender->initialize.model.model.motion_owner : NULL;
  if (!sender || sender == e || !sender->published || !flight ||
      flight->b.model!=&sender->initialize.model.model ||
      !gh_actor_motion_r103_wake_recoil_resource(&flight->b))
    return 0;
  const unsigned hp = half(p + 0x54a);
  if (wall) {
    /* 2508D8's mode 4 can make contact again while the other MD1
     * plays its 258D80 response. Use the actual Give power and the
     * normal 20A178 cooldown test, without synthesizing a hit. */
    if (!gh_actor_motion_bound_arena_wall(flight) || word(source->bytes + 0x2f4) != 0x30401u ||
        (!arena_motion_sample_pair(m, p, 0x5f8, 0x5fc, 3, 0, 0, 0) &&
         !arena_motion_sample_pair(m, p, 0x600, 0x604, 3, 0, 0, 0)) ||
        !hp || hp >= 0x8000 || word(p + 0x17ac) > half(p + 0x548))
      return 0;
    if (!call->phase)
      return word(p + 0x2f4) == 0x11101u && word(p + 0x17b4) == 10 && word(p + 0x17ac) == hp + 10u;
    return call->phase >= 5 && call->phase <= 12 && call->reacted && call->effect == 0x2e &&
           word(p + 0x2f4) == 0x1101u && word(p + 0x17ac) == hp + 1u && word(p + 0x17b4) == 1 &&
           half(p + 0x17ca) == 10;
  }
  if (!gh_actor_motion_bound_md1_recoil(flight) ||
      !arena_motion_sample_pair(m, p, 0x658, 0x65c, 10, 0, 0, 0))
    return 0;
  if (!call->phase)
    return word(p + 0x2f4) == 0x10700u && hp > 10 && hp < 0x8000 && hp <= half(p + 0x548) &&
           !half(p + 0x17ca) && word(p + 0x17ac) == hp + 3u && word(p + 0x17b4) == 3;
  return call->phase >= 5 && call->phase <= 12 && call->reacted && call->effect == 0x2e &&
         word(p + 0x2f4) == 0x1101u && hp && word(p + 0x17ac) == hp + 10u &&
         word(p + 0x17ac) <= half(p + 0x548) && word(p + 0x17b4) == 10 && half(p + 0x17ca) == 10;
}

static int registered_breakup_wall(const gh_enemy_actor *enemy, const gh_enemy202_hit_call *call)
{
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *motion = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  const unsigned hp = half(p + 0x54a), saved = word(p + 0x17ac), power = word(p + 0x17b4);
  if (word(p + 0x16d0) != 0x04201002u || word(p + 0x16d4) != 0x08000000u || p[0x17bc] != 1 ||
      p[0x17bd] != 1 || p[0x17c3] > 1 || enemy->timers.held || enemy->timers.room_weapon_handle ||
      word(p + 0x6ec) || word(p + 0x16c4) || !owned_reaction_invocation(enemy) ||
      saved > half(p + 0x548) || !arena_motion_sample_flags(motion, p, 0x578, 3, 2u * p[0x17c3], 1, 4))
    return 0;
  if (!call->phase) {
    if (word(p + 0x2f4) != 0x30401u || word(p + 0x54c))
      return 0;
    if (e->request.dependency_kind == 0x200)
      return hp > 10 && gh_r102_wall_bound(motion);
    /* 272134 can break the prop after either debit has exhausted HP.
     * Require both the issued call and the original wall debit. */
    return e->request.dependency_kind == 0x203 && gh_actor_motion_bound_md1_wall(motion) &&
           gh_enemy_committed_wall_hit(enemy, p, power);
  }
  return call->phase <= 12 && call->effect == 0x53 && word(p + 0x54c) == 0x40400000u && power == 10 &&
         paid_scenery_hit(enemy, p, power) &&
         (call->phase < 5 ? word(p + 0x2f4) == 0x30401u : call->reacted && word(p + 0x2f4) == 0xa01u);
}

/* 20B528 tests the completed SEQ before choosing a grounded
 * counter or the air table. Both consume the same registered box.
 * The previous strike can have a different power from Give53. */
static int registered_breakup_fall(const gh_enemy_actor *enemy, const gh_enemy202_hit_call *call)
{
  if (!enemy)
    return 0;
  const gh_enemy_entry *entry = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = entry->object.view.bytes;
  const unsigned dependency = entry->request.dependency_kind;
  const unsigned hp = half(p + 0x54a), prior = word(p + 0x17ac), seq = half(p + 0x3ac);
  const int md2 = dependency == 0x20a;
  const int landing = (seq & 8u) != 0;
  const int exhausted = call->phase ? !prior : !hp;
  uint8_t selectors[6];
  if (entry->request.dependency_flags || p[0x17c3] > 1 || word(p + 0x16d4) != 0x08000000u ||
      !registered_interrupted_clip(entry, m) || !gh_enemy_behavior_selectors(entry, selectors) ||
      memcmp(p + 0x17b9, selectors + 1, 5) ||
      entry->initialize.model.occurrence != (md2 ? 2u : dependency == 0x203) || !(number(p + 0x770) <= 0) ||
      !(number(p + 0x1740) <= 0) || !(number(p + 0x1734) <= 0) || !isfinite(number(p + 0x770)) ||
      !isfinite(number(p + 0x1740)) || !isfinite(number(p + 0x1734)))
    return 0;
  /* 20B528 reads the issued SEQ, not the attacker that started
   * the fall. 253F04/254080 may still be playing 5E0/5E8 with a
   * paid player hit when the prop's new Give53 becomes active. */
  const unsigned behavior = word(p + 0x16d0);
  const int falling = seq == 4 && (dependency == 0x200 || dependency == 0x203) &&
                      (behavior & ~0x20000200u) == 0x04201002u && unarmed_reaction(enemy, p) &&
                      gh_enemy_entry_model_is_default_counter(m->b.model) && m->flags == 2u * p[0x17c3] &&
                      default_falling_sample(enemy, p);
  if (landing) {
    const unsigned side = 2u * p[0x17c3];
    /* 20B528 reads the outgoing SEQ even after HP reached zero.
     * 20B630 still takes its draw. 20B6A0 checks the HP saved by
     * this Take before it can refund a living receiver. */
    if (md2 || (seq & 0x124u) || word(p + 0x6ec) || enemy->timers.held ||
        enemy->timers.room_weapon_handle || !gh_enemy_entry_model_is_default_counter(m->b.model))
      return 0;
    if(exhausted){
      if((behavior&~0x20000200u)!=0x04200002u||!default_landed_sample_flags(m,p,side))return 0;
    }else if(behavior!=0x04201002u||!unarmed_landing_sample(m,p,side,seq))return 0;
  } else if (!falling) {
    /* Authenticate the interrupted interval, including its first
     * inactive frame. Facing does not select a different second row. */
    gh_enemy_prop_fall plan;
    if ((behavior & ~0x20000000u) != (md2 && exhausted ? 0x04210082u : 0x04210002u) ||
        !gh_enemy_prop_fall_plan(entry->b.boot_elf, entry->b.boot_elf_bytes, dependency, &plan) ||
        !gh_enemy_prop_bound_pair(&plan, 1, m->b.resource, m->b.resource_bytes, m->motion.offset,
                                  m->sequence_offset) ||
        m->blend_frames || m->flags != 2u * p[0x17c3] || (seq & ~4u) ||
        !gh_actor_sequence_completed_mask(m, p, -1, seq) || word(p + 0x17b4) != 10)
      return 0;
  }
  const unsigned initial = landing ? (exhausted?0x10102u:0x30301u) :
                           falling ? 0x10701u : 0x30a01u;
  if (!call->phase)
    return word(p + 0x2f4) == initial && !word(p + 0x54c) &&
           paid_scenery_hit(enemy, p, word(p + 0x17b4));
  if (call->effect != 0x53 || call->phase > 12 || word(p + 0x17b4) != 10)
    return 0;
  if (landing && call->phase >= 5 && !call->reacted)
    return word(p + 0x2f4) == 0x1401 && prior && prior == hp && prior <= half(p + 0x548) &&
           word(p + 0x54c) == 0x40a00000u && word(p + 0x17c4) == UINT32_MAX && !half(p + 0x17c8) &&
           !p[0x1866];
  return word(p + 0x54c) == 0x40400000u && paid_scenery_hit(enemy, p, 10) &&
         (call->phase <= 4 ? word(p + 0x2f4) == initial : call->reacted && word(p + 0x2f4) == 0xa01u);
}

static gh_actor_motion_status environment_hit_body(gh_enemy202_hit_call *call,
    const gh_enemy_entry *entry, const gh_hitarea_object *body, gh_enemy_actor *enemy,
    const gh_title_player_view *source, const gh_title_player_view *player,
    unsigned rank, uint32_t *frontier)
{
    const gh_title_player_view *actor = &entry->object.view;
    uint8_t *p = actor->bytes;
    if (!source || !source->bytes || source->size < 0x300)
        return stop(frontier, 0x20a178);
    const unsigned source_kind = half(source->bytes + 0x2fe);
    const uint32_t power = word(body->bytes + 0x4c);
    const uint16_t effect = half(body->bytes + 0x46);
    const int charge_body=effect==0x2f&&registered_em0a_body_take(enemy,effect);
    const int arena_charge=charge_body&&source_kind==0x204;
    /* 430FC8 -> 20B630 rolls once at rank one before the grounded
     * branch decides whether to recover. Give2F at 431258 rejoins 20B8C0. */
    const int charge_ground=arena_charge&&word(p+0x2f4)==0x00010d01u&&
        half(p+0x3ac)==8&&word(source->bytes+0x2f4)==0x00031a00u;
    /* 20A3C4..3EC reaches the same behavior1000 return for authenticated
     * Give2F before the ordinary rank/SEQ/reaction table is consulted. */
    const int protected_charge=charge_body&&(word(p+0x16d0)&0x1000u);
    /* The standing MD2 has no hit/dodge/counter selector. 20A7B8
     * still accumulates pressure from rank three before 20BCE8. */
    const int walking_charge=arena_charge&&rank>=2&&rank<=3&&
        word(p+0x2f4)==0x10600u&&word(source->bytes+0x2f4)==0x31a00u&&
        !p[0x17b9]&&!p[0x17ba]&&!p[0x17bc]&&p[0x17bd]==1&&
        word(p+0x16d0)==0x04200402u&&word(p+0x16d4)==0x08000000u&&
        !half(p+0x3ac)&&word(p+0x16e8)<=180;
    /* The registered 224090 body publishes Give2F independently of its limb.
     * The surviving unamplified ordinary path reaches 431838 independently
     * of the previous motion (20B394..20BB40). Keep special reaction arms out. */
    if(effect==0x2f&&(!charge_body||(!call->phase&&!protected_charge&&
       ((rank!=1&&!walking_charge)||entry->b.init->heat[0x10]||word(entry->b.init->enemies+0x514)||
        !player||!player->bytes||player->size<0x600||word(player->bytes+0x5fc)||
        (int16_t)half(p+0x54a)<=(int32_t)power||
        (half(p+0x3ac)&(charge_ground?0x124u:0x12cu))||(word(p+0x16d0)&0x806020u)||(word(p+0x16d4)&0x80040u)||
        (p[0x2f4]==1&&p[0x2f5]==0x16&&p[0x2f6]<4)||
        number(p+0x1740)>0||number(p+0x1734)>0||(arena_charge?p[0x17bd]>2:p[0x17bd]!=1)))))
        return guarded_damage_stop(frontier,0x20a178,"registered_charge.reaction",__func__,
            __LINE__,call,entry,body,source,player,rank);
    /* A 302 A-box can remain published through a 630 retake.
     * Validate its source without switching the receiver to MD2's B54. */
    /* Authenticate the producer once while the A-box is live. Borrow
     * only through this synchronous debit. No pointer crosses a yield. */
    const gh_om_object *prop = effect == 0x53 ? breakup_contact(entry, enemy, body, source) : NULL;
    const int breakup = prop != NULL;
    const int child_breakup = breakup && !enemy;
    if (child_breakup) {
      if (call->phase)
        return gh_enemy_transform_breakup_paid(call, entry) ? GH_ACTOR_MOTION_OK
                                                                  : stop(frontier, 0x20a178);
      /* 20A340 clears the retained critical before the 4309F0 lookup.
       * Restrict admission to the recovered standing lethal branch. */
      const uint16_t sequence = half(p + 0x3ac);
      const unsigned damage =
          breakup_power_0020a574(body, half(p + 0x17ca) ? sequence & ~0x100u : sequence);
      if (!rank || rank > 5 || !(word(p + 0x16d4) & 0x100000u) || (word(p + 0x16d4) & 0x80040u) ||
          (word(p + 0x16d0) & 0x84f020u) || (sequence & 0x2cu) || !half(p + 0x54a) ||
          half(p + 0x54a) > damage || number(p + 0x1740) > 0 || number(p + 0x1734) > 0 ||
          entry->b.init->heat[0x10] || word(player->bytes + 0x5fc))
        return stop(frontier, 0x20a178);
    }
    const int om_default_counter =
        breakup && gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model);
    /* A guarding MD1 takes the counter path. Retry retains the same
     * producer even after the counter changes the receiver's action. */
    const int registered_om307 =
        breakup && enemy && !(entry->request.dependency_kind == 0x203 &&
                          (word(p + 0x16d0) == 0x04210002u || word(p + 0x16d0) == 0x04201002u ||
                           word(p + 0x16d0) == 0x04202402u));
    /* A wall impact can break adjacent scenery. Its A box reaches
     * 20B9B0 on the wall SEQ4 before the next Move. The old strike's
     * power is independent of the current Give53 and its own HP debit. */
    const int wall_take = om_default_counter && rank == 1 && registered_breakup_wall(enemy, call);
    const int om_fall_retake =
        wall_take || (breakup && rank == 1 && registered_breakup_fall(enemy, call));
    /* SAME registered zero-power scenery source proof used by the existing
     * impact service; the current counter branch is certified separately. */
    const int scenery_counter_source=enemy&&effect==0x2e&&
        gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model)&&
        registered_zero_power_scenery(enemy,body,player);
    const int carrier_scenery=enemy&&rank==3&&source_kind==0x303&&
        r101_carrier_brace_scenery(enemy,p,body,player);
    const uint32_t om_behavior=word(p+0x16d0);
    const int om_counter=om_behavior==0x04202402u&&
        (call->phase||(word(p+0x2f4)==0x01016900u&&(int16_t)half(p+0x54a)>10));
    /* Actual2512 and2515: Give53 reaches the same death table even when
     * current HP is already0. A3D8's HP early-out belongs only to Give2E. */
    const int om_a01_dead_take=om_behavior==0x04210002u&&
        (call->phase||(word(p+0x2f4)==0x00030a01u&&
          (int16_t)half(p+0x54a)>=0&&(uint32_t)half(p+0x54a)<=power));
    /* 431768 ->20BC88 routes the registered MD2's fatal ordinary hit to
     * A01 before any counter RNG. During the first knockdown the original
     * cooldown can expire while the box is still published. Verify the
     * previous loss before admitting that second hit. */
    const int om_registered_repeat=word(p+0x2f4)==0x00030a01u&&om_behavior==0x04210002u&&
        gh_enemy_paid_hit(p, 10) && !word(p + 0x54c);
    const int om_registered_lethal =
        registered_om307 && !call->phase && (int16_t)half(p + 0x54a) > 0 && half(p + 0x54a) <= power &&
        ((word(p + 0x2f4) == 0x00010101u && om_behavior == 0x04200082u) || om_registered_repeat ||
         (om_default_counter && word(p + 0x2f4) == 0x00011500u && om_behavior == 0x04200002u)) &&
        (word(p + 0x16d4) == 0x08000000u || (om_default_counter && word(p + 0x16d4) == 0x08000400u)) &&
        (!half(p + 0x3ac) ||
         (om_default_counter &&
          (half(p + 0x3ac) == 0x50u || (entry->request.dependency_kind == 0x203 && half(p + 0x3ac) == 0x80u)))) &&
        number(p + 0x1740) <= 0 && number(p + 0x1734) <= 0 && number(p + 0x770) <= 0 &&
        gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model);
    const int om_registered_lethal_done=registered_om307&&call->phase>=5&&call->phase<=12&&call->reacted&&
        call->effect==0x53&&!half(p+0x54a)&&word(p+0x2f4)==0x0a01u&&
        word(p+0x17ac)>0&&word(p+0x17ac)<=power&&word(p+0x17b4)==10&&
        word(p+0x54c)==0x40400000u&&(om_behavior==0x04200082u||om_behavior==0x04210002u||(om_default_counter&&om_behavior==0x04200002u))&&
        gh_enemy_entry_model_has_registered_resource(&enemy->entry.initialize.model.model);
    if(effect==0x53&&!child_breakup&&(!breakup||(rank!=1&&(!om_a01_dead_take||rank!=2))||entry->b.init->heat[0x10]||
       !player||!player->bytes||player->size<0x600||word(player->bytes+0x5fc)||
       (!om_counter&&!om_a01_dead_take&&!registered_om307&&!om_fall_retake)||
       (!registered_om307&&word(p+0x16d4)!=0x08000000u)||
       (registered_om307&&((om_behavior&0x80e020u)||(word(p+0x16d4)&0x80040u)||
          ((int16_t)half(p+0x54a)<=0&&!om_registered_lethal_done&&!om_fall_retake)||
          (!call->phase&&half(p+0x54a)<=power&&!om_registered_lethal&&!om_fall_retake)||
          (!om_default_counter&&p[0x17bc])||(om_default_counter&&p[0x17bc]>1)||p[0x17bd]>1))||
       (!om_fall_retake&&((half(p+0x3ac)&0x12cu)||(om_a01_dead_take&&half(p+0x3ac)))))){
#ifdef GH_NATIVE_STARTUP_QA
        gh_title_player_view *qa_owner=NULL;const gh_title_player_view *qa_source=NULL;
        const int owner_status=gh_hitarea_object_actor(body,&qa_owner);
        const int source_status=gh_hitarea_object_last_hit_actor(body,&qa_source);
        fprintf(stderr,"QA_R100_OM307_TAKE_STOP {\"work_clock\":%u,\"phase\":%u,\"om307\":%u,"
            "\"effect\":%u,\"power\":%u,\"bank\":%u,\"program\":%u,\"take_flags\":%u,"
            "\"body_owner_status\":%u,\"body_owner_is_enemy\":%u,\"source_status\":%u,"
            "\"source_is_player\":%u,\"source_matches_ledger\":%u,\"source_size\":%zu,"
            "\"source_kind\":%u,\"source_vtable\":%u,\"source_raw_vtable\":%u,\"source_state\":%u,"
            "\"receiver_state\":%u,\"receiver_hp\":%u,\"rank\":%u,\"heat\":%u,\"boost\":%u,"
            "\"flags16d0\":%u,\"flags16d4\":%u,\"sequence_flags\":%u,\"cooldown_bits\":%u,"
            "\"drain_bits\":%u,\"block_bits\":%u,\"armor_bits\":%u,\"timer_bits\":%u,"
            "\"stun_timer_bits\":%u,\"saved_hp\":%u,\"counter17bc\":%u,\"pressure17bd\":%u,"
            "\"pending_bank\":%u,\"pending_program\":%u,\"take_timer\":%u,\"player_state\":%u,"
            "\"rng_index\":%u,\"rng_block\":%u}\n",
            word((const uint8_t *)entry->b.work+0x210),call->phase,(unsigned)breakup,effect,power,
            word(body->bytes+0x40),half(body->bytes+0x44),word(body->bytes+0x60),
            (unsigned)owner_status,qa_owner==actor,(unsigned)source_status,source==player,source==qa_source,
            source->size,source_kind,source->original_vtable214,word(source->bytes+0x214),word(source->bytes+0x2f4),
            word(p+0x2f4),half(p+0x54a),rank,entry->b.init->heat[0x10],
            player&&player->bytes&&player->size>=0x600?word(player->bytes+0x5fc):0,
            word(p+0x16d0),word(p+0x16d4),half(p+0x3ac),word(p+0x54c),word(p+0x770),
            word(p+0x1740),word(p+0x1734),word(p+0x173c),word(p+0x17cc),word(p+0x17ac),
            p[0x17bc],p[0x17bd],word(p+0x17c4),half(p+0x17c8),half(p+0x17ca),
            player&&player->bytes&&player->size>=0x2f8?word(player->bytes+0x2f4):0,
            entry->b.init->random.index,entry->b.init->random.words[0]);
#endif
        return stop(frontier,0x20a178);
    }
    const int barrel = enemy && effect == 0x52 && source_kind == 0x310 && source->size >= 0x920 &&
        r102_stamp2(enemy, p) && power == 80 && !half(body->bytes + 0x44) &&
        !word(source->bytes + 0x2f4);
    const int grenade=grenade_contact(enemy,source,effect,power);
    const int explosive=barrel||grenade;
    /* R200's catapult impact sphere gives the original effect 52 with power 20. */
    const int catapult = r200_catapult_contact(enemy,body,source);
    const int md1_recoil=source_kind==0x202&&entry->b.work&&entry->b.work->room==0x101&&
        entry->request.dependency_kind==0x200;
    const int counter_recoil=source_kind==0x202&&entry->request.object_kind==0x202&&
        entry->request.dependency_kind==0x203;
    const int body_source=enemy&&effect==0x2e&&source!=player&&!entry->b.init->heat[0x10]&&
        player&&player->bytes&&player->size>=0x600&&!word(player->bytes+0x5fc);
    const int impact=call->phase>=5&&call->phase<=12&&call->reacted&&call->effect==0x2e;
    const int twin=body_source&&source_kind==0x204&&entry->request.dependency_kind==0x215;
    const int twin_recoil=twin&&twin_air_recoil(enemy,call,rank,impact);
    const int protected_fall=body_source&&source_kind==0x204&&rank==5&&!call->reacted&&
        (!call->phase||(call->phase==5&&call->effect==0x2e))&&twin_5e0_collateral(enemy,body,source);
    const int protected_wall=body_source&&source_kind==0x204&&!call->phase&&twin_wall_contact(enemy,body,source);
    const int counter_pressure=(call->phase==PRESSURE_CORE_SOUND||call->phase==PRESSURE_LOCAL_SOUND)&&
        rank==5&&!call->reacted&&call->effect==0x2e;
    const int counter_body=body_source&&source_kind==0x204&&
        registered_counter_body_take(enemy,counter_pressure?2:call->phase!=0);
    const int body_recoil=protected_fall||protected_wall||twin_recoil||(!twin&&body_source&&(source_kind==0x204||md1_recoil||counter_recoil)&&
        (call->phase?(impact||(counter_pressure&&counter_body)):counter_body?rank==5:md1_recoil?rank==2:
          (source_kind==0x204&&(half(p+0x3ac)==0x80||half(p+0x3ac)==0x880||entry->request.dependency_kind==0x200))?rank==3:
          rank==1||(rank==2&&counter_recoil&&word(p+0x2f4)==0x11500u))&&
        (counter_body||registered_recoil_take(enemy,call->phase!=0)));
    const int slide_body=enemy&&source_kind==0x202&&effect==0x2e&&
        entry->b.work&&entry->b.work->room==0x101&&registered_em0a_body_take(enemy,0x2e);
    const int landed_counter=!call->phase&&body_source&&source_kind==0x204&&
        registered_counter_landed_take(enemy,body,source);
    const int r206_body=r206_jump_body_take(enemy,body,source)||r803_em44_body_take(enemy,body,source);
    const int r700_wave_body=enemy&&effect==0x2e&&r700_wave_falling_body_take(enemy,body,source);
    const int r702_armed_body=r702_armed6c_body_take(enemy,body,source);
    const int r702_body=r702_em24_falling_body_take(enemy,body,source)||r702_armed_body;
    const int r702_dead_fall = r702_dead_fall_body_take(enemy, body, source, player)||
      r701_em25_body_take(enemy,body,source);
    const int r803_body=r600_native_falling_body_take(enemy,body,source)||
        r802_falling_body_take(enemy,body,source)||r803_shield_collateral_take(enemy,body,source);
    const int wake_md1_body=r103_wake_md1_body_contact(call,enemy,body,source,rank);
    const int recoil = wake_md1_body || r803_body || r702_dead_fall || r702_body || r206_body || body_recoil || landed_counter ||
                       (enemy && (r103_heavy_recoil_collateral(enemy, source, power) ||
                                  r200_heavy_recoil_collateral(call, enemy, source, power)));
    const int arena_counter = recoil || arena_charge || (enemy && r103_counter_collateral(enemy,source,power));
    const int recoil_body=source_kind==0x202&&source!=player&&registered_r102_recoil_take(enemy,body,source);
    const int protected_body=recoil_body&&word(p+0x564)==0x20a&&(word(p+0x16d0)&0x1000u);
    /* The standing EM00 reaches the ordinary 431834 response. Its selector
     * at 17BC draws in CAC8 before 2E is rejected by the counter tables. */
    const int side_bump=recoil_body&&power==1&&word(p+0x564)==0x200&&
        ((call->phase==5&&call->reacted&&call->effect==0x2e&&word(p+0x2f4)==0x1101&&
          word(p+0x17b4)==1&&word(p+0x17ac)==half(p+0x54a)+1u)||
        (!call->phase&&word(p+0x2f4)==0x10101&&word(p+0x16d0)==0x24200002u&&
        word(p+0x16d4)==0x08000000u&&half(p+0x54a)>1&&!half(p+0x3ac)&&
        word(p+0x17ac)==half(p+0x54a)+12u&&word(p+0x17b4)==12&&p[0x17bc]==1&&p[0x17bd]==1));
    const int standing_body=recoil_body&&power==10&&word(p+0x564)==0x200&&
        ((call->phase==5&&call->reacted&&call->effect==0x2e&&word(p+0x2f4)==0x1101&&word(p+0x17b4)==10)||
        (rank==1&&
        !entry->b.init->heat[0x10]&&player&&player->bytes&&player->size>=0x600&&!word(player->bytes+0x5fc)&&
        !word(p+0x2f4)&&word(p+0x16d0)==0x04200402u&&word(p+0x16d4)==0x08000000u&&
        !half(p+0x3ac)&&(int16_t)half(p+0x54a)>10&&p[0x17bc]==1&&p[0x17bd]==1&&
        number(p+0x1740)<=0&&number(p+0x1734)<=0));
    const int devil_contact = enemy && devil_projectile_contact(enemy,source,power);
    const int r403_contact=enemy&&r403_em0b_contact_take(enemy,source);
    const int crossfire=devil_contact&&(entry->b.work->room==0x105||entry->b.work->room==0x102);
    /* A second hit after 20B798 finds a spent MD0, MD1 or MD2 fall. The
     * environment branch refreshes 17CA then returns before 28FB88. */
    const int fallen_shot=crossfire&&(word(p+0x564)==0x203||word(p+0x564)==0x200||word(p+0x564)==0x20a)&&
        word(p+0x2f4)==0x10701&&
        !half(p+0x54a)&&!word(p+0x17ac)&&word(p+0x17b4)==12&&half(p+0x17ca)<=10;
    /* 20A78C skips pressure below rank 3 for selector one. These
     * MD4 samples have no 20B528 grounded bit or Give2B source. */
    const int low_md4=crossfire&&rank==1&&word(p+0x564)==0x202&&p[0x17bd]==1;
    if(crossfire&&!call->phase&&
       ((!low_md4&&rank!=2)||entry->b.init->heat[0x10]||!player||!player->bytes||player->size<0x600||word(player->bytes+0x5fc)||
        (word(p+0x2f4)==0x10701?!fallen_shot:((int16_t)half(p+0x54a)<=20||half(p+0x17ca)))||
        number(p+0x1740)>0||number(p+0x1734)>0||
        !projectile_motion_sample(&enemy->motion.motion,p,1)))
        return stop(frontier,0x20a178);
    const uint16_t receiver_state=half(p+0x2f4);
    const int west_em0a = enemy && entry->b.work && entry->b.work->room==0x100 &&
        word(p+0x564)==0x20a && !half(p+0x640) && p[0x1650]==3 && p[0x2f6]==1 &&
        ((devil_contact && !receiver_state && !p[0x2f7]) ||
         (source_kind==0x303 && !power && ((receiver_state==0x0700 && p[0x2f7]==1) ||
                                           (receiver_state==0x1101 && !p[0x2f7]))));
    /* The summoned R100 EM20 shares the scenery Take handler and resource
     * family. Its runtime supplies the real OM303 body owner. */
    const int devil_scenery = !enemy && entry->b.work &&
        half(p + 0x2fe) == 0x220 && word(p + 0x564) == 0x220 &&
        half(p + 0x640) == 0xff && !power &&
        ((entry->b.work->room == 0x100 && source_kind == 0x303) ||
         registered_transform_scenery(entry,body,player));
    const int devil_recoil=!enemy&&r100_devils_stamp10_recoil(entry,body,source)&&
        (call->phase||(!receiver_state&&p[0x2f6]==1&&!p[0x2f7]&&rank==5));
    const uint32_t source_vtable =
        breakup                                                                                    ? source->original_vtable214
        : catapult                                                                               ? 0x428c20u
        : grenade                                                                                ? 0x4282f0u
        : barrel                                                                                 ? 0x423e48u
        : source_kind == 0x202 || arena_counter || r206_body || r702_dead_fall || r700_wave_body ? 0x4479c8u
        : devil_contact ? 0x4290c8u
                        : scenery_hit_vtable(source_kind);
    if ((effect != 0x2e && !charge_body && !explosive && !catapult && !breakup) || !source_vtable ||
        source->original_vtable214 != source_vtable || word(source->bytes + 0x214) != source_vtable ||
        actor->original_vtable214 != 0x4479c8 || word(p + 0x214) != 0x4479c8 ||
        (!devil_scenery && !devil_recoil && !child_breakup &&
         (!enemy ||
          (half(p + 0x2fe) != 0x202 && !arena_counter && !catapult && !r206_body && !r702_dead_fall &&
           !r700_wave_body && !grenade && !r403_contact) ||
          (!explosive && !catapult && !recoil && !arena_charge && !crossfire && !west_em0a &&
           !registered_om307 && !om_fall_retake && !protected_body && !slide_body && !carrier_scenery && !r700_wave_body && !r403_contact &&
           !scenery_reaction_enemy(enemy, p)))) ||
        word(body->bytes + 0x40) != UINT32_MAX)
      return guarded_damage_stop(frontier, 0x20a178, "environment_hit.source_or_receiver", __func__,
                                 __LINE__, call, entry, body, source, player, rank);
    if (source_kind == 0x202) {
        if (!devil_recoil&&(!enemy||(!r100_counter_collateral(enemy,p,source,power)&&
            !registered_em0a_body_take(enemy,0x2e)&&!charge_body&&!protected_body&&!side_bump&&!standing_body&&!body_recoil)))
            return guarded_damage_stop(frontier,0x20a178,"environment_hit.body_source",
                __func__,__LINE__,call,entry,body,source,player,rank);
    } else if (power && !r206_body && !r702_dead_fall && !r700_wave_body && !arena_counter && !explosive && !catapult && !devil_contact && !breakup) {
        return stop(frontier, 0x20a178);
    }

    if (call->phase == 0) {
        const float drain = number(p + 0x770), cooldown = number(p + 0x54c);
        const float block = number(p + 0x1740), armor = number(p + 0x1734);
        const int16_t hp = (int16_t)half(p + 0x54a);
        uint32_t behavior = word(p + 0x16d0);
        uint16_t flags = half(p + 0x3ac);
        if (!isfinite(drain) || !isfinite(cooldown) || !isfinite(block) || !isfinite(armor) ||
            (drain > 0 && hp > 0))
            return stop(frontier, 0x20a178);
        if (cooldown > 0) return GH_ACTOR_MOTION_OK;
        gh_enemy_paid_contact pending={0};
        const int retain_contact=breakup&&prepare_paid_breakup_contact(&pending,entry,prop,body,source);
        call->effect = effect;
        if (half(p + 0x17ca)) flags &= (uint16_t)~0x100u;
        if ((behavior & 0x40000u) || block > 0 || armor > 0) {
            flags |= 0x100;
            put(p + 0x16d4, word(p + 0x16d4) | 0x8000u);
        }
        put_half(p + 0x3ac, flags);
        put_half(p + 0x17ca, 10);
        if (!breakup&&(hp <= 0 || (behavior & 0x1000u))) {
            call->phase = 5;
            return GH_ACTOR_MOTION_OK;
        }
        if (flags & 0x100) {
            behavior &= ~0x800000u;
            put(p + 0x16d0, behavior);
        }
        begin_damage_debit(enemy, p);
        /* 4309F0 dispatches 53 to 20A574. 2E/2F/30/52 go straight
         * to 20A578. Keep the issued power even when HP clamps to zero. */
        const uint32_t debit = breakup ? breakup_power_0020a574(body, flags) : power;
        put_half(p + 0x54a, (uint16_t)((uint32_t)hp > debit ? (uint32_t)hp - debit : 0));
        finish_damage_debit(enemy, p, debit);
        /* A fresh committed debit consumes any previous receipt, even
         * if this contact could not mint a retained one. */
        memset(&call->paid_contact, 0, sizeof(call->paid_contact));
        if (retain_contact) {
          pending.debit_sequence_flags = flags;
          pending.before = word(p + 0x17ac);
          pending.debit_after = half(p + 0x54a);
          pending.effective_power = debit;
          pending.debited = 1;
          call->paid_contact = pending;
        }
        if((r702_body||r803_body)&&!half(p+0x54a))r702_body_capture(enemy,source);
        if(r700_wave_body)r702_body_capture(enemy,source);
        if (grenade && entry->b.work->room == 0x700) {
          /* The transient Take is overwritten on the next collision pass.
           * Retain the actual projectile handle and the paid HP pair, never
           * a native pointer into the soon-to-retire grenade. */
          const gh_room_pools *pools = entry->b.pools;
          for (size_t i = 0; i < pools->object_slots; i++) {
            const gh_room_object_binding *binding = pools->objects + i;
            if (binding->kind != GH_ROOM_OBJECT_OM || !binding->object)
              continue;
            const gh_om_object *o = binding->object;
            if (source == &o->view) {
              capture_collateral_hit(enemy, binding->handle);
              break;
            }
          }
        }
        if (barrel) {
            put(p + 0x17c4, 1);
            put_half(p + 0x17c8, 0x2a);
        }
        put(p + 0x1940, 0xbd4ccccd);
        /* Give53:430CE8 ->20A758 retains the default3 written at20A708. */
        put(p + 0x54c, breakup ? 0x40400000u : 0x41700000u);
        put(p + 0x16dc, 0);
        call->phase = 1;
    }
    if (call->phase == 1) {
        /* 20A768 skips pressure when the newly saved pre-hit HP is0. */
        if ((!breakup||word(p+0x17ac))&&
            ((p[0x17bd] == 1 && rank >= 3) || (p[0x17bd] == 2 && rank >= 2))) {
            uint32_t points = word(p + 0x16e8);
            /* 20A7FC compares the committed Give power in s3 with ten. */
            if ((int32_t)word(p + 0x16ec) < 1) points += (int32_t)word(p + 0x17b4) >= 10 ? 20 : 5;
            if ((int32_t)points > 200) {
                if (!enemy) return stop(frontier, 0x26ecd0);
                const int em03 = word(p + 0x564) == 0x203 && half(p + 0x640) == 13 &&
                    !p[0x1650] && enemy->entry.b.work && enemy->entry.b.work->room == 0x101;
                const unsigned stamp=half(p+0x640), state=half(p+0x2f4);
                const uint32_t dependency=word(p+0x564);
                const int west_patrol=entry->b.work->room==0x100&&effect==0x2e&&
                    source_kind==0x303&&!power&&p[0x1650]==5&&p[0x2f6]==1&&!p[0x2f7]&&
                    ((dependency==0x200&&stamp==10&&(state==0x1101||state==0x1300))||
                     (dependency==0x203&&stamp==11&&(state==0x1300||
                       (state==0x1101&&word(p+0x16c4)==6&&half(p+0x2fe)==0x202&&
                        source->original_vtable214==0x423230&&word(source->bytes+0x214)==0x423230&&
                        !half(body->bytes+0x44)))));
#ifdef GH_NATIVE_STARTUP_QA
                if(entry->b.work->room==0x100&&(stamp==10||stamp==11)){
                    fprintf(stderr,"QA_R100_PRESSURE_PREFLIGHT {\"work_clock\":%u,\"phase\":%u,"
                        "\"stamp\":%u,\"dependency\":%u,\"appearance\":%u,\"home\":%u,"
                        "\"state\":%u,\"rank\":%u,\"hp\":%u,\"pressure\":%u,\"next_pressure\":%u,"
                        "\"pressure_timer\":%u,\"effect\":%u,\"power\":%u,\"bank\":%u,\"program\":%u,"
                        "\"take_flags\":%u,\"source_kind\":%u,\"source_vtable\":%u,\"source_raw_vtable\":%u,"
                        "\"source_state\":%u,\"sequence_flags\":%u,\"flags16d0\":%u,\"flags16d4\":%u,"
                        "\"west_patrol\":%u}\n",
                        word((const uint8_t*)entry->b.work+0x210),call->phase,stamp,dependency,p[0x1650],
                        word(p+0x16c4),word(p+0x2f4),rank,half(p+0x54a),word(p+0x16e8),points,
                        word(p+0x16ec),effect,power,word(body->bytes+0x40),half(body->bytes+0x44),
                        word(body->bytes+0x60),source_kind,source->original_vtable214,word(source->bytes+0x214),
                        word(source->bytes+0x2f4),half(p+0x3ac),word(p+0x16d0),word(p+0x16d4),(unsigned)west_patrol);
                }
#endif
                if (!west_patrol && !em03 && !twin_recoil && !counter_body && !r101_scenery_reaction_enemy(enemy, p))
                    return stop(frontier, 0x26ecd0);
                call->phase = PRESSURE_CORE_SOUND;
            }
            put(p + 0x16e8, points);
        }
        if (!rank && (p[0x17bd] == 1 || p[0x17bd] == 2))
            return stop(frontier, 0x1fa010);
        if (call->phase == 1) call->phase = 2;
    }
    if(call->phase==PRESSURE_CORE_SOUND||call->phase==PRESSURE_LOCAL_SOUND){
        const gh_actor_motion_status status=finish_pressure_0026ecd0(call,enemy,rank,2,frontier);
        if(status)return status;
    }
    if(call->phase==WEST_COUNTER_SOUND||call->phase==WEST_COUNTER_RESET){
        if(!breakup&&!scenery_counter_source)return stop(frontier,0x20a178);
        return finish_west_counter(call,enemy,frontier);
    }
    if (call->phase == 2) {
        const uint16_t flags = half(p + 0x3ac);
        const uint32_t behavior = word(p + 0x16d0), status = word(p + 0x16d4);
        /* 20B3D4 branches away from the ordinary route only for the
         * outer1/selector16 reaction before phase4. Variant is not read. */
        const int early_reaction = p[0x2f4] == 1 && p[0x2f5] == 0x16 && p[0x2f6] < 4;
        const int grounded_barrel=barrel&&(flags&8u)&&p[0x2f4]==1&&p[0x2f5]==8&&
            p[0x2f6]==3&&p[0x2f7]==2;
        const int grounded_object = om_fall_retake && (flags & 8u);
        const int grounded = grounded_barrel || charge_ground || grounded_object;
        const int scenery_counter=scenery_counter_source&&rank==1&&p[0x17bc]==1&&
            !(flags&0x12cu)&&!body->state->heat[0x10]&&player&&player->bytes&&
            player->size>=0x600&&!word(player->bytes+0x5fc);
        /* Give2E on the live C5C brace follows 20AF20 -> 20B390 ->
         * 20B8A8. Keep the grab and its elapsed sample across recoil. */
        if(carrier_scenery&&behavior==0x04a00202u&&flags==0x800){
            recoil_angle_0026a338(p);
            call->reacted=1;
            call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }
        if((breakup||scenery_counter)&&(behavior&0x2000u)){
            /* 430ECC/430F60 ->20B05C tests the actual OM source, not PL00. */
            const float facing=number(p+0x760),timer=number(p+0x173c);
            float from[3],to[3],angle;
            if(!isfinite(facing)||!isfinite(timer)||!actor->alias_f0||!source->alias_f0)
                return stop(frontier,0x20b05c);
            memcpy(from,actor->alias_f0,sizeof(from));memcpy(to,source->alias_f0,sizeof(to));
            if(gh_player_target_angle_002da038(entry->b.boot_elf,entry->b.boot_elf_bytes,
                from,to,number(p+0x104),3.1415927f,&angle,frontier))return stop(frontier,0x2da038);
            if(fabsf(angle)<=1.5707964f&&facing<1.5707964f){
                if(timer>0){
                    /* CAC8 selector1 always draws; Give53 then returns false.
                     * Existing2000 skips274238's timer write and jitter. */
                    uint32_t draw;
                    if(gh_game_mt_next_0030f348(&body->state->random,&draw))return stop(frontier,0x31cfe0);
                    restore_counter_hp(p);
                    p[0x2f4]=p[0x2f6]=0;p[0x2f5]=0x69;p[0x2f7]=1;
                    call->phase=WEST_COUNTER_SOUND;
                    return finish_west_counter(call,enemy,frontier);
                }
                restore_counter_hp(p);
                p[0x2f4]=p[0x2f6]=p[0x2f7]=0;p[0x2f5]=0x6f;
                call->reacted=1;call->phase=5;
                return GH_ACTOR_MOTION_OK;
            }
            /* The rear arm reaches20B394. Give53's ordinary probes cannot
             * counter; its alive table4318C8 selects20C9A8 (0A01). */
        }
        /* Actual R102 registered EM0A body -> EM00 Take2E. 20B05C
         * tests the retained source, before the front-facing timer branch.
         * This rear arm reaches the existing ordinary probes below; C0 has
         * no grounded bit, so it must not use the nested26A338 table. */
        int r102_rear_body=0;
        if(enemy&&source_kind==0x202&&effect==0x2e&&call->effect==0x2e&&rank==1&&
           gh_enemy_registered_body_collateral_take(enemy)&&entry->b.init&&
           player&&player->bytes&&player->size>=0x600&&
           !entry->b.init->heat[0x10]&&!word(player->bytes+0x5fc)&&
           word(p+0x2f4)==0x01016900u&&behavior==0x04202402u&&
           status==0x08000000u&&flags==0xc0u&&half(p+0x54a)>0&&
           p[0x17bc]==1&&word(source->bytes+0x2f4)==0x00031900u&&
           actor->alias_f0&&source->alias_f0){
            float from[3],to[3],angle;
            memcpy(from,actor->alias_f0,sizeof(from));
            memcpy(to,source->alias_f0,sizeof(to));
            if(gh_player_target_angle_002da038(entry->b.boot_elf,entry->b.boot_elf_bytes,
                from,to,number(p+0x104),3.1415927f,&angle,frontier))
                return stop(frontier,0x2da038);
            r102_rear_body=fabsf(angle)>1.5707964f;
        }
        int native_body_guard_return = 0;
        if (r700_wave_body && (behavior & 0x2000u)) {
          /*430E20[Give2E-3]->20B05C. A source behind the current
           * guard, or a player-facing value outside its cone, falls
           * through20B394 without treating2000 as a rejection mask. */
          float from[3], to[3], angle;
          const float facing = number(p + 0x760);
          if (!isfinite(facing) || !actor->alias_f0 || !source->alias_f0)
            return stop(frontier, 0x20b05c);
          memcpy(from, actor->alias_f0, 12);
          memcpy(to, source->alias_f0, 12);
          if (gh_player_target_angle_002da038(entry->b.boot_elf, entry->b.boot_elf_bytes, from, to,
                                              number(p + 0x104), 3.1415927f, &angle, frontier))
            return stop(frontier, 0x2da038);
          native_body_guard_return = fabsf(angle) > 1.5707964f || !(facing < 1.5707964f);
        }
        if ((status & (grounded_barrel?0x180040u:0x80040u)) ||
            (behavior & ((breakup||scenery_counter||r102_rear_body||native_body_guard_return)?0x804020u:0x806020u)) ||
            (flags & (grounded?0x24u:om_fall_retake?0x28u:(r206_body||r700_wave_body)?0x8u:0x2cu)) || early_reaction){
#ifdef GH_NATIVE_STARTUP_QA
            if(enemy&&effect==0x2e&&source_kind==0x303){
                gh_title_player_view *qa_owner=NULL;const int owner_status=gh_hitarea_object_actor(body,&qa_owner);
                qa_stamp8_take("environment-counter",enemy,p,body,source,qa_owner,player,rank,call->phase,0,0,0,0);
                float from[3],to[3],angle=0;uint32_t angle_bits=0,qa_pc=0;
                const uintptr_t ab=(uintptr_t)actor->bytes,aa=(uintptr_t)actor->alias_f0,
                    sb=(uintptr_t)source->bytes,sa=(uintptr_t)source->alias_f0;
                const int bounded=aa>=ab&&aa-ab<=actor->size&&actor->size-(aa-ab)>=12&&
                    sa>=sb&&sa-sb<=source->size&&source->size-(sa-sb)>=12;
                fenv_t qa_env;const int saved_env=!feholdexcept(&qa_env);int angle_status=-1;
                if(saved_env&&bounded){memcpy(from,actor->alias_f0,12);memcpy(to,source->alias_f0,12);
                    angle_status=gh_player_target_angle_002da038(entry->b.boot_elf,entry->b.boot_elf_bytes,
                        from,to,number(p+0x104),3.1415927f,&angle,&qa_pc);}
                if(saved_env)fesetenv(&qa_env);memcpy(&angle_bits,&angle,4);
                fprintf(stderr,"QA_R100_ENV_COUNTER {\"tick\":%u,\"phase\":%u,\"source_kind\":%u,\"source_vtable\":%u,\"source_raw_vtable\":%u,\"source_state\":%u,\"source_bytes\":%zu,\"scenery_owner\":%u,\"default_counter_owner\":%u,\"body_owner_status\":%d,\"body_owner_same\":%u,\"positions_bounded\":%u,\"angle_status\":%d,\"angle_frontier\":%u,\"angle_bits\":%u,\"face_bits\":%u,\"counter_timer_bits\":%u}\n",
                    word((const uint8_t *)entry->b.work+0x210),call->phase,source_kind,source->original_vtable214,
                    word(source->bytes+0x214),word(source->bytes+0x2f4),source->size,
                    registered_zero_power_scenery(enemy,body,player)!=NULL,gh_enemy_entry_model_is_default_counter(&entry->initialize.model.model),
                    owner_status,qa_owner==actor,bounded,angle_status,qa_pc,angle_bits,word(p+0x760),word(p+0x173c));
            }
#endif
            return guarded_damage_stop(frontier, 0x20b394, "environment_reaction", __func__,
                __LINE__, call, entry, body, source, player, rank);
        }

        if (grounded) {
          gh_actor_motion_status result = grounded_hit(entry, call, rank, effect, 1, frontier);
          if (result || call->phase == 5)
            return result;
        }

        if(child_breakup&&exhausted_fade_0020b91c(call,p))return GH_ACTOR_MOTION_OK;
        /* Give2E and Give53 decline 20DA18 before a random draw. */
        if (((r206_body || r700_wave_body) && (flags & 0x24u)) || (om_fall_retake && (flags & 4u))) {
          if (!gh_enemy_air_reaction(entry->b.boot_elf, entry->b.boot_elf_bytes, effect, p))
            return stop(frontier, 0x20b9c0);
          call->reacted = 1;
          call->phase = 5;
          return GH_ACTOR_MOTION_OK;
        }

        /* Dead 2E uses20BB80; Give53 table431768 ->20BC88 instead
         * returns A01, before BCE8 and all ordinary counter probes. */
        const int dead=!half(p+0x54a);
        if(power&&dead&&!explosive&&!catapult){
            if (!gh_enemy_depleted_reaction(entry->b.boot_elf, entry->b.boot_elf_bytes, effect, p))
              return stop(frontier, 0x20bb54);
            call->reacted=1;
            call->phase=5;
            return GH_ACTOR_MOTION_OK;
        }

        /* A living Give53 at 630 sample zero also reaches 20BCE8.
         * Selector 1 draws once at 20CB18, then 4318C8 selects 20C9A8.
         * The remaining counter tables reject 2E/52/53 before RNG.
         * For Give30, 20CAC8 likewise draws only for 17BC==1.
         * 43237C/431F6C/4321FC point directly to the false exits
         * 20D3EC/20D11C/20D380, independent of rank and 17BB. */
        if (((effect != 0x52 && !grenade) || !dead) && p[0x17bc] == 1) {
            uint32_t random;
            if (gh_game_mt_next_0030f348(&body->state->random, &random))
                return stop(frontier, 0x31cfe0);
        }
        p[0x2f4] = 1;
        /* Live kind52 selects 20C74C, the variant2 knockdown. */
        /* Give2F -> 431838 -> 20C790. The first 431CD0 slot
         * (dependency 20A) points to 20C7BC, not the default 20C7C8. */
        p[0x2f5] = charge_body && !arena_charge ? 3 : breakup ? 0x0a : (effect == 0x52 || grenade) ? 8 : 0x11;
        p[0x2f6] = 0;
        p[0x2f7] = (effect == 0x52 || grenade) ? 2 : 0;
        call->reacted = 1;
        call->phase = 5;
    }
    return GH_ACTOR_MOTION_OK;
}

/* Preserve every original admission/retry path. Only successful completion
 * publishes the paid result; an intermediate strict stop leaves it pending. */
static gh_actor_motion_status environment_hit(gh_enemy202_hit_call *call, const gh_enemy_entry *entry,
                                              const gh_hitarea_object *body, gh_enemy_actor *enemy,
                                              const gh_title_player_view *source,
                                              const gh_title_player_view *player, unsigned rank,
                                              uint32_t *frontier)
{
  const gh_actor_motion_status status =
      environment_hit_body(call, entry, body, enemy, source, player, rank, frontier);
  gh_enemy_paid_contact *r = &call->paid_contact;
  if (!status && call->reacted && call->effect == 0x53 && call->phase == 5 && r->debited && !r->complete &&
      r->owner == entry) {
    const uint8_t *p = entry->object.view.bytes;
    r->after = half(p + 0x54a);
    r->total = word(p + 0x17a4);
    r->chain = word(p + 0x17a8);
    r->sequence_flags = half(p + 0x3ac);
    r->complete = 1;
    if (enemy)
      enemy->take_debit.effect = r->effect;
  }
  return status;
}

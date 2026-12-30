#include "game_actor_motion_arena_md2.h"

/* 21F658 leaves the 6A4 attack bound while 271D5C submits CORE01. */
static int check_r103_md1_critical(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp,gh_disc *disc)
{
 gh_game_title_player *actor=NULL,player={0};gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;gh_hitarea_object *body=&enemy->hitareas.units[0];
 const gh_object_view r=entry->resource;const gh_game_mt random=init->random;
 const gh_actor_motion old=*m;const gh_actor_model model=*live.model;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size);
 uint8_t *parts=malloc(model.part_count*0x220u),raw[GH_TITLE_PLAYER_BYTES]={0};
 uint8_t packet[0x64],heat[sizeof(init->heat)],*score=entry->b.save.bytes+0x1c;
 const uint32_t old_score=word(score);
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*previous=*source;
 CHECK(saved&&parts&&gh_enemy_entry_model_has_registered_resource(live.model)&&entry->initialize.model.occurrence==1&&
  r.file_extent>=0x6ac&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
 memcpy(saved,p,actor->view.size);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
 memcpy(raw+0x5e8,&(uint32_t){29},4);
 arena_front_probe probe={.entry=entry};
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 m->b.sound=arena_front_sound;m->b.sound_context=&probe;
 /* 236680 is shared by both MD1 stamps. Check the released 7F0
  * invocation and reject copies even when both offsets still match. */
 memcpy(p+0x2f4,&(uint32_t){0x44e00},4);
 gh_actor_motion_call finish={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&finish,m,&m->b,word(r.bytes+0x7f0),
  word(r.bytes+0x7f4),0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&finish)&&finish.complete);
 p[0x2f6]=5;
 CHECK(gh_actor_motion_bound_arena_throw(m));
 gh_actor_motion copy=*m;
 CHECK(!gh_actor_motion_bound_arena_throw(&copy));
 m->original_call.release_previous=0;CHECK(!gh_actor_motion_bound_arena_throw(m));
 m->original_call.release_previous=1;
 entry->resource.source.generation++;CHECK(!gh_actor_motion_bound_arena_throw(m));entry->resource=r;
 m->original_call.candidate_offset++;CHECK(!gh_actor_motion_bound_arena_throw(m));m->original_call.candidate_offset--;
 CHECK(gh_actor_motion_bound_arena_throw(m));
 memcpy(p+0x2f4,&(uint32_t){0x1500},4);
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+0x6a4),
  word(r.bytes+0x6a8),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 CHECK(m->motion.offset==0x2ce440&&m->sequence_offset==0x2d0280);
 p[0x2f6]=1;
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 int ended;
 for(unsigned i=0;i<30;i++)CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
 CHECK(word(p+0x3ac)==0x9c0&&word(p+0x430)==1106247680&&m->sequence_time==29);
 memcpy(p+0x548,&(uint32_t){0x0002004a},4);
 memset(p+0x54c,0,4);memset(p+0x17cc,0,4);memset(p+0x1734,0,4);memset(p+0x1740,0,4);
 memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08000400},4);
 p[0x17b9]=0;p[0x17ba]=p[0x17bb]=p[0x17bc]=p[0x17bd]=1;
 memset(p+0x760,0,4);memcpy(p+0x104,&(uint32_t){1053220717},4);
 memcpy(actor->view.alias_f0,(uint32_t[]){1096487428,1023546272,3266786375u},12);
 memcpy(player.view.alias_f0,(uint32_t[]){1096549642,1023546272,3266666838u},12);
 memcpy(body->bytes+0x46,&(uint16_t){0x12},2);memcpy(body->bytes+0x4c,&(uint32_t){12},4);
 memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x44,&(uint16_t){10},2);
 memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player.view;
 init->heat[0x10]=0;
 gh_enemy202_hit_call hit={0};
 gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player.view,1,&pc);
 if(status)fprintf(stderr,"MD1 amplified hit pc%x phase%u status%u hp%u flags%x\n",pc,hit.phase,status,word(p+0x548)>>16,word(p+0x3ac));
 CHECK(!status&&hit.reacted&&hit.phase==5&&word(p+0x2f4)==0x701&&word(p+0x17ac)==2&&
  word(p+0x17b4)==24&&!(word(p+0x548)>>16));
 hit.phase=9;
 CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player.view,&pc)&&hit.phase==10&&
  hit.impact.bank==0x58&&hit.impact.index==0x12&&hit.impact.heat_after_critical);
 const unsigned core01_before=core01_issue_components, heat_before=heat_issue_components;
 CHECK(!arena_critical_voice(enemy,disc,entry->b.boot_elf,entry->b.boot_elf_bytes));
 CHECK(core01_issue_components==core01_before+1 && heat_issue_components==heat_before+1);
 /* The follow-up's amplified samples end at 27, two frames before
  * the original 6A4 window. Drive the actual SEQ through both edges. */
 memcpy(p+0x2f4,&(uint32_t){0x1800},4);
 memcpy(p+0x548,&(uint32_t){0x000e004a},4);
 bind=(gh_actor_motion_call){0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+0x6e8),
  word(r.bytes+0x6ec),0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 for(unsigned frame=0;frame<=28;frame++){
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  CHECK(m->sequence_time==(float)frame);
  if(frame<21)continue;
  memcpy(p+0x2f4,&(uint32_t){0x701},4);memset(p+0x54a,0,2);
  memcpy(p+0x17ac,&(uint32_t){14},4);memcpy(p+0x17b4,&(uint32_t){24},4);
  CHECK(gh_actor_motion_arena_critical(m)==(frame>=22&&frame<=27));
  if(frame==27){
   CHECK(!arena_critical_voice(enemy,disc,entry->b.boot_elf,entry->b.boot_elf_bytes));
   memcpy(p+0x17ac,&(uint32_t){50},4);memcpy(p+0x54a,&(uint16_t){26},2);
   CHECK(gh_actor_motion_arena_critical(m)&&!arena_critical_voice(enemy,disc,entry->b.boot_elf,entry->b.boot_elf_bytes));
   p[0x54a]++;
   CHECK(!gh_actor_motion_arena_critical(m));
  }
  memcpy(p+0x2f4,&(uint32_t){0x11800},4);memcpy(p+0x54a,&(uint16_t){14},2);
 }
 /* 69C adds bit 1 only inside the two middle frames of 980. */
 memcpy(p+0x2f4,&(uint32_t){0x1500},4);
 bind=(gh_actor_motion_call){0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r.bytes+0x69c),
  word(r.bytes+0x6a0),0,10,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 memcpy(p+0x17ac,&(uint32_t){74},4);memcpy(p+0x54a,&(uint16_t){50},2);
 for(unsigned frame=0;frame<=64;frame++){
  memcpy(p+0x2f4,&(uint32_t){0x11500},4);
  CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
  if(frame<57)continue;
  memcpy(p+0x2f4,&(uint32_t){0x701},4);
  CHECK(gh_actor_motion_arena_critical(m)==(frame>=58&&frame<=63));
  if(frame==61){
   CHECK(!arena_critical_voice(enemy,disc,entry->b.boot_elf,entry->b.boot_elf_bytes));
   p[0x3ac]^=1;CHECK(!gh_actor_motion_arena_critical(m));p[0x3ac]^=1;
  }
 }
 *source=previous;entry->resource=r;memcpy(body->bytes,packet,sizeof(packet));memcpy(init->heat,heat,sizeof(heat));
 memcpy(score,&old_score,4);memcpy(p,saved,actor->view.size);*m=old;*live.model=model;
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 init->random=random;free(parts);free(saved);
 puts("PASS R103 MD1 6A4 Take, HP2 to zero, amplified CORE01");return 0;
}
/* t10187: MD1 stamp7 has already replaced its attack with death340;
 * 25EC50 writes samplebit8 before157C18. Use its real own C1/MD1 and
 * reject mixed borrowed/source/row proofs before any sample can advance. */
static int check_r103_md1_standing_death_sample(gh_enemy_ems *owner, gh_game_init_state *init)
{
  gh_game_title_player *actor = NULL, *foreign_actor = NULL;
  gh_enemy_ems_live live = {0}, foreign_live = {0};
  uint32_t handle = 0, foreign_handle = 0, pc = 0;
  CHECK(!gh_enemy_manager_get_00290868(init, 7, &actor) && actor &&
        !gh_enemy_ems_handle_for_actor(owner, actor, &handle) &&
        !gh_enemy_ems_live_at(owner, handle, &live) && live.enemy202);
  CHECK(!gh_enemy_manager_get_00290868(init, 2, &foreign_actor) && foreign_actor &&
        !gh_enemy_ems_handle_for_actor(owner, foreign_actor, &foreign_handle) &&
        !gh_enemy_ems_live_at(owner, foreign_handle, &foreign_live) && foreign_live.model);
  gh_enemy_actor *enemy = live.enemy202;
  gh_enemy_entry *entry = &enemy->entry;
  gh_actor_motion *m = &enemy->motion.motion;
  const gh_actor_motion old = *m;
  const gh_actor_model model = *live.model;
  const gh_object_view resource = entry->resource;
  const gh_game_mt random = init->random;
  uint8_t *p = actor->view.bytes;
  uint8_t *saved = malloc(actor->view.size), *bound = malloc(actor->view.size),
          *parts = malloc((size_t)model.part_count * 0x220u);
  CHECK(saved && bound && parts && entry->initialize.model.occurrence == 1 &&
        entry->b.work->room == 0x103 && entry->b.work->phase569 == 2 &&
        gh_actor_motion_registered_arena_deflect(&m->b));
  memcpy(saved, p, actor->view.size);
  for (unsigned i = 0; i < model.part_count; i++)
    memcpy(parts + (size_t)i * 0x220u, model.parts[i].bytes, 0x220);
  unsigned cues = 0, cases = 0;
  m->b.effect = r103_md2_release;
  m->b.context = entry->b.effects;
  m->b.sound = r103_multiclock_sound;
  m->b.sound_context = &cues;
  for (unsigned row = 0x338; row <= 0x340; row += 8) {
    memcpy(p + 0x2f4, &(uint32_t){2}, 4);
    memset(p + 0x54a, 0, 2);
    p[0x17c3] = 0;
    memcpy(p + 0x17ac, &(uint32_t){2}, 4);
    memcpy(p + 0x17b4, &(uint32_t){3}, 4);
    gh_actor_motion_call call = {0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call, m, &m->b, word(resource.bytes + row),
                                                         word(resource.bytes + row + 4), 0, 5, 0, 1) &&
          !gh_actor_motion_call_step_002a8578(&call) && call.complete);
    CHECK(m->motion.frames == (row == 0x338 ? 41u : 39u) && !m->motion.flags &&
          gh_actor_motion_matches_enemy_call(entry, m, 0, 1, 0));
    memcpy(p + 0x2f4, &(uint32_t){0x10002}, 4);
    memcpy(p + 0x434, &(uint16_t){8}, 2);
    memcpy(p + 0x444, &(float){1}, 4);
    memcpy(p + 0x3a8, &(float){1}, 4);
    const gh_actor_motion issued = *m;
    memcpy(bound, p, actor->view.size);
    for (unsigned bad = 0; bad < 8; bad++) {
      if (bad == 0)
        p[0x17c3] = 1; /* rootmirror disagrees with issuedflags0 */
      if (bad == 1)
        m->original_call.flags = 2;
      if (bad == 2) {
        const unsigned other = row == 0x338 ? 0x340 : 0x338;
        m->sequence_offset = word(resource.bytes + other + 4);
        m->original_call.candidate_offset = m->sequence_offset;
      }
      if (bad == 3)
        m->b.borrowed_resource_owner = foreign_live.model;
      if (bad == 4)
        m->original_call.model = foreign_live.model;
      if (bad == 5)
        m->b.resource_bytes--;
      if (bad == 6)
        entry->resource.source.generation++;
      if (bad == 7)
        m->original_call.release_previous = 0;
      int ended = -1;
      pc = 0;
      const uint32_t cursor = word(p + 0x430);
      CHECK(gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) ==
                GH_ACTOR_MOTION_UNSUPPORTED &&
            pc == 0x157c18 && word(p + 0x430) == cursor && !memcmp(&random, &init->random, sizeof(random)));
      *m = issued;
      memcpy(p, bound, actor->view.size);
      entry->resource = resource;
    }
    const unsigned before_cues = cues;
    for (unsigned frame = 0; frame < m->motion.frames; frame++) {
      int ended = -1;
      pc = 0;
      CHECK(!gh_actor_motion_step_00157c18(m, 1, GH_STATIC_BINARY32_REFERENCE, &ended, &pc) && !pc &&
            m->sequence_time == (float)frame && ended == (frame + 1 == m->motion.frames));
      CHECK(p[0x436] == (frame + 1 == m->motion.frames) && word(p + 0x2f4) == 0x10002u &&
            gh_actor_motion_matches_enemy_call(entry, m, 0, 1, 0) &&
            !memcmp(&random, &init->random, sizeof(random)));
    }
    CHECK(cues == before_cues + 1 && word(p + 0x430) == (row == 0x338 ? 0x42200000u : 0x42180000u));
    cases++;
  }
  CHECK(cases == 2);
  entry->resource = resource;
  memcpy(p, saved, actor->view.size);
  *m = old;
  *live.model = model;
  for (unsigned i = 0; i < model.part_count; i++)
    memcpy(model.parts[i].bytes, parts + (size_t)i * 0x220u, 0x220);
  init->random = random;
  free(parts);
  free(bound);
  free(saved);
  puts(
      "PASS R103 MD1 stamp7 death338/340 bit8: real41/39-frame progression,8 mixed-source/mirror refusals each,exact terminal sample");
  return 0;
}

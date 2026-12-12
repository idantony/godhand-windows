/* Component inputs at the 24F958 -> 271EB0 -> 2508D8 boundaries.
 * Use the live EMS owner's actual MD rows, without advancing its clock. */
static void r103_recoil_clip(gh_actor_motion *m,size_t row)
{
 m->motion.bytes=m->b.resource;
 m->motion.size=m->b.resource_bytes;
 m->motion.offset=word(m->b.resource+row);
 m->sequence_offset=word(m->b.resource+row+4);
 m->sequence_valid=m->complete=m->bound=1;
}

static int check_r103_shockwave_clips(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp)
{
 gh_game_title_player *actor=NULL;
 gh_enemy_ems_live live={0};
 uint32_t handle;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
       !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
       !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_entry *entry=&live.enemy202->entry;
 gh_actor_motion *m=&live.enemy202->motion.motion;
 CHECK(entry->request.object_kind==0x204&&entry->request.dependency_kind==(stamp<4?0x200:0x203)&&
       entry->request.entry_number==stamp&&m->b.model==&entry->initialize.model.model&&
       m->b.model->motion_owner==m&&m->b.resource_bytes>=0x5b0&&actor->view.size>=0x17c4);
 gh_actor_motion original=*m;
 uint8_t *p=actor->view.bytes;
 uint8_t *saved=malloc(actor->view.size);
 CHECK(saved);memcpy(saved,p,actor->view.size);
 memset(p+0x54a,0,2);
 memcpy(p+0x17b4,&(uint32_t){80},4);
 p[0x17c3]=1;
 memcpy(p+0x2f4,&(uint32_t){0x00010301},4);
 r103_recoil_clip(m,0x548);
 CHECK(gh_actor_motion_bound_arena_recoil(m));
 CHECK(!gh_actor_motion_bound_arena_wall(m)&&!gh_actor_motion_bound_arena_death(m));
 for(unsigned face=0;face<=1;face++){
  const size_t row=face?0x59c:0x578;
  r103_recoil_clip(m,0x548);
  memcpy(p+0x2f4,&(uint32_t){0x00020401u|(face<<24)},4);
  CHECK(!gh_actor_motion_bound_arena_recoil(m)&&gh_actor_motion_bound_arena_wall(m));
  CHECK(gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+row),
      word(m->b.resource+row+4),0,3,2));
  p[0x2f6]=3;
  CHECK(!gh_actor_motion_bound_arena_wall(m));
  r103_recoil_clip(m,row);
  CHECK(gh_actor_motion_bound_arena_wall(m));
  m->sequence_offset^=1;CHECK(!gh_actor_motion_bound_arena_wall(m));m->sequence_offset^=1;
  p[0x2f6]=4;
  CHECK(gh_actor_motion_bound_arena_wall(m));
  CHECK(gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+row+12),
      word(m->b.resource+row+16),0,3,2));
  p[0x2f6]=5;
  r103_recoil_clip(m,row+12);
  CHECK(gh_actor_motion_bound_arena_wall(m));
  p[0x2f7]=2;CHECK(!gh_actor_motion_bound_arena_wall(m));
  memcpy(p+0x2f4,&(uint32_t){0x102},4);
  CHECK(gh_actor_motion_bound_arena_death(m));
  r103_recoil_clip(m,face?0x568:0x560);
  CHECK(gh_actor_motion_bound_arena_death(m));
  p[0x54a]=1;CHECK(!gh_actor_motion_bound_arena_death(m));p[0x54a]=0;
  p[0x17b4]=79;CHECK(!gh_actor_motion_bound_arena_death(m));p[0x17b4]=80;
  m->b.resource_bytes--;CHECK(!gh_actor_motion_bound_arena_death(m));m->b.resource_bytes++;
  gh_actor_motion copy=*m;CHECK(!gh_actor_motion_bound_arena_death(&copy));
  const size_t death=face?0x380:0x370;
  memcpy(p+0x3ac,&(uint16_t){(uint16_t)(face<<9)},2);
  CHECK(gh_actor_motion_parameters_supported(&m->b,word(m->b.resource+death),
       word(m->b.resource+death+4),0,5,2));
  r103_recoil_clip(m,death);
  p[0x2f6]=1;CHECK(gh_actor_motion_bound_arena_death(m));
  p[0x2f5]=2;p[0x2f6]=4;CHECK(gh_actor_motion_bound_arena_death(m));
  p[0x2f6]=5;CHECK(!gh_actor_motion_bound_arena_death(m));
 }
 *m=original;
 memcpy(p,saved,actor->view.size);free(saved);
 return 0;
}

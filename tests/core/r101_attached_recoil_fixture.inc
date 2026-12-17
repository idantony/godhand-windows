/* 24F638 runs after the confirmed Give19 contact and the timer pass.
 * The retired 233738 C1 still identifies the old swing at phase zero. */
#include "registered_reaction_voice_rig.inc"
#include "r101_recoil_contact_fixture.inc"
typedef struct {
 gh_enemy_actor *enemy;unsigned next;uint32_t keys[3];int32_t bank;
 linked_voice_environment env;linked_voice_random random;r103_md2_voice_rig *rig;
} attached_recoil_cues;
static gh_actor_motion_status attached_recoil_sound(void *opaque,const gh_motion_sound_request *q,
 uint32_t *handle,uint32_t *pc)
{
 attached_recoil_cues *s=opaque;
 if(q->actor!=&s->enemy->entry.object.view||q->model!=&s->enemy->entry.initialize.model.model||
    s->next>2||q->bank!=(s->next==2)||q->program!=(int[]){0x2b,0x2e,12}[s->next])
    return GH_ACTOR_MOTION_ARGUMENT;
 uint32_t *key=&s->keys[s->next];
 const int bank=q->bank?s->bank:0;
 const gh_voice_status status=gh_se_voice_request_attached_sequence_resolved(s->rig->voices,s,key,
   q->model,-1,bank,q->program,0,0,linked_voice_probe,&s->env,linked_voice_draw,
   &s->random,key,q,s->rig->banks);
 if(status||!*key){
   *pc=gh_se_voice_frontier(s->rig->voices);
   fprintf(stderr,"row recoil voice bank%d cue%X status%d pc%X\n",bank,q->program,status,*pc);
   return GH_ACTOR_MOTION_UNSUPPORTED;
 }
 ++s->next;*handle=*key;*pc=0;return GH_ACTOR_MOTION_OK;
}

typedef struct {gh_effect_release_bindings *storage;unsigned attempts;} attached_recoil_release;
static gh_actor_motion_status attached_release(void *opaque,const gh_title_player_view *actor,
 int32_t kind,uint32_t mode,uint32_t *pc)
{
 attached_recoil_release *release=opaque;
 if(!release->attempts++){*pc=0x306200;return GH_ACTOR_MOTION_UNSUPPORTED;}
 return release_held_effect(release->storage,actor,kind,mode,pc);
}

#include "r101_md1_wall_fixture.inc"

static int check_r101_attached_recoil(gh_disc *disc,const gh_bundle *room_bundle,
 const gh_effect_create_bindings *effects,gh_enemy_actor *enemy,gh_game_title_player *player,
 gh_enemy_weapon_init *held,gh_enemy202_hit_call call,gh_enemy_actor *receiver)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;gh_actor_motion *m=&enemy->motion.motion;
 uint8_t *e=entry->object.view.bytes;const uint8_t *elf=entry->b.boot_elf;const size_t elf_size=entry->b.boot_elf_bytes;
 const gh_actor_motion original=*m;uint8_t saved[0x1944];memcpy(saved,e,sizeof(saved));
 const gh_game_mt original_mt=init->random;const unsigned screen=init->enemies[0x538];uint32_t draw=0;
 CHECK(original_mt.index==534&&call.effect==0x19&&call.reacted&&call.phase==10&&
    word(e+0x16d4)==0x08000400&&death_half(e+0x17ca)==10&&death_half(e+0x3ac)==0x900);
 call.phase=12;
 size_t core_size;uint8_t *core=load(disc,"etc/core.dat",&core_size);
 gh_game_effects *local=calloc(1,sizeof(*local));
 uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
 CHECK(core&&local&&esp&&emit&&!gh_game_effects_initialize_00305a68(
    local,esp,0x100180,emit,0x26060,core,core_size,room_bundle));
 gh_effect_create_bindings owned=*effects;
 owned.storage=(gh_effect_release_bindings){.effects=local,.esp=esp,.esp_bytes=0x100180,
    .emitters=emit,.emitter_bytes=0x26060};
 r103_md2_voice_rig rig={0};int32_t bank=-1;
 CHECK(!r103_md2_voice_open(&rig,disc,m->b.model)&&
   !gh_se_voice_bind_external_adx(rig.voices,disc,&rig.control,elf,elf_size)&&!gh_enemy_se_resolve_002cb418(rig.banks,0x203,&bank)&&bank>0);
 gh_enemy_se_banks *saved_banks=entry->b.banks;entry->b.banks=rig.banks;
 /* End this sequence of samples with a real detach from the 474 row. */
 const int drop=m->sequence_time==30;
 const gh_game_camera identity=init->camera;
 gh_game_pl_camera camera={0};gh_game_camera *old_camera=init->active_camera;
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 float eye[4];memcpy(eye,entry->object.view.alias_f0,12);eye[1]+=4;eye[3]=1;
 memcpy(camera.fields+0x210,eye,16);eye[2]+=3;memcpy(camera.fields+0x200,eye,16);
 gh_object_opacity_environment opacity={init,&camera,&player->view,1};
 for(int bad=11;bad>=0;bad--){
  memcpy(e,saved,sizeof(saved));*m=original;held->attach_stage=5;
  e[0x17b0]=14;e[0x17ca]=9;memcpy(e+0x16d4,&(uint32_t){0x08000000},4);
  init->enemies[0x538]=0;init->random=original_mt;
  const unsigned offset=drop?0:m->sequence_time==17?3:m->sequence_time==33?5:6;
  for(unsigned j=0;j<offset;j++)CHECK(!gh_game_mt_next_0030f348(&init->random,&draw));
  gh_game_mt expected=init->random;attached_recoil_cues sound={.enemy=enemy,.rig=&rig,.bank=bank};
  m->b.sound=attached_recoil_sound;m->b.sound_context=&sound;
  gh_enemy202_move move={.stage=8,.damage=call,.impact_bindings=owned};
  CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
  switch(bad){
    case 1:held->attach_stage=4;break;
    case 2:m->original_call.release_previous=0;break;
    case 3:m->original_call.candidate_offset++;break;
    case 4:m->sequence_time++;break;
    case 5:e[0x17ac]--;break;
    case 6:e[0x17b4]--;break;
    case 7:e[0x3ad]^=1;break;
    case 8:e[0x2f7]=1;break;
    case 9:move.damage.effect=0x12;break;
    case 10:move.damage.reacted=0;break;
    case 11:e[0x17ca]++;break;
  }
  if(drop&&!bad)enemy->b.actors->actors_ready=0;
  int result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
  if(bad){
   CHECK(result&&move.frontier==0x24c0f0&&!move.state1_phase&&!sound.next&&
    !memcmp(&expected,&init->random,sizeof(expected)));continue;
  }
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  if(drop){
   CHECK(!(draw&3u)&&result&&move.frontier==0x131e10&&!sound.next&&enemy->timers.room_weapon_drop_stage==1&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x131e10&&
    !memcmp(&expected,&init->random,sizeof(expected)));
   enemy->b.actors->actors_ready=1;e[0x17ca]--;
   CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size)&&move.frontier==0x24f638&&
    enemy->timers.room_weapon_drop_stage==1&&!memcmp(&expected,&init->random,sizeof(expected)));
   e[0x17ca]++;
   result=gh_enemy202_move_00208be0(&move,enemy,&player->view,elf,elf_size);
   CHECK(gh_enemy_timers_loose_weapon_runtime(&enemy->timers)==held&&!gh_enemy_timers_held_weapon(&enemy->timers));
  }else CHECK((draw&3u)&&(offset!=3||draw==2876676825u));
  for(unsigned j=0;j<7;j++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  /* 2740D8 only draws a new mirror when 26B228 cleared +6EC. */
  if(drop)CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&(draw&1u));
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));const unsigned row=0x548+(draw%3u)*8u;
  if(result)fprintf(stderr,"row recoil pc%X state%X phase%u timer%u row%X cues%u flags%X idx%u result%d\n",
    move.frontier,word(e+0x2f4),move.state1_phase,e[0x17ca],move.reaction_resource_offset,sound.next,death_half(e+0x434),init->random.index,result);
  CHECK(!result&&!move.frontier&&move.original_returned&&move.pending_ai_pc==0x24f638&&sound.next==3&&
     word(e+0x2f4)==0x10301&&move.reaction_resource_offset==row&&m->flags==2u*drop&&e[0x17c3]==drop&&
     move.substate67_motion.complete&&move.substate67_motion.release_previous);
  CHECK(!memcmp(&expected,&init->random,sizeof(expected)));
  if(original.sequence_time==17)CHECK(!check_r101_recoil_contact(enemy,receiver,player));
  const int update=gh_se_voice_update(rig.voices);
  if(update)fprintf(stderr,"row recoil update bank%d status%d pc%X\n",bank,update,gh_se_voice_frontier(rig.voices));
  CHECK(!update);
  for(unsigned j=0;j<3;j++){
   gh_se_voice_info info;
   CHECK(!gh_se_voice_query(rig.voices,sound.keys[j],&info)&&info.native_voice&&!info.pending&&info.frames);
  }
  CHECK(!gh_se_voice_abort_attached_owner(rig.voices,&sound)&&!m->b.model->sound_borrowers);
  if(original.sequence_time==17)CHECK(!check_r101_md1_wall(disc,enemy,player,&owned,held,&rig));
  /* The airborne C1 owns the next step, even when the original
   * 233738 contact is no longer available. */
  e[0x17ca]--;e[0x17b0]--;e[0x16d1]&=~0x10u;
  gh_enemy202_move step={.stage=8,.impact_bindings=owned};
  CHECK(!gh_enemy202_move_bind_opacity(&step,&opacity));
  m->original_call.release_previous=0;
  CHECK(gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,elf_size)&&step.frontier==0x24c0f0&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  m->original_call.release_previous=1;
  if(drop){
   held->weapon->loose_source_handle++;
   CHECK(gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,elf_size)&&step.frontier==0x24c0f0&&
     !memcmp(&expected,&init->random,sizeof(expected)));
   held->weapon->loose_source_handle--;
  }
  /* 24F664 does not require contact while the flight clip advances. */
  CHECK(e[0x2f6]==1);
  e[0x16d3]&=~4u;
  CHECK(!gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,elf_size)&&step.original_returned&&
     !memcmp(&expected,&init->random,sizeof(expected)));
  e[0x16d3]|=4u;
  const uint8_t *r=entry->resource.bytes;
  CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+row),word(r+row+4),0,2,0));
  e[0x2f6]=2;e[0x434]&=~8u;
  CHECK(gh_actor_motion_parameters_supported(&m->b,word(r+0x560),word(r+0x564),0,5,m->flags));
  if(drop){
   held->weapon->loose_source_handle++;
   CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+0x560),word(r+0x564),0,5,m->flags));
   held->weapon->loose_source_handle--;
  }
  CHECK(!gh_actor_motion_parameters_supported(&m->b,word(r+row),word(r+row+4),0,5,0)&&
    !gh_actor_motion_parameters_supported(&m->b,word(r+0x560),word(r+0x56c),0,5,0)&&
    !gh_actor_motion_parameters_supported(&m->b,word(r+0x560),word(r+0x564),0,5,m->flags^2u));
  step=(gh_enemy202_move){.stage=8,.impact_bindings=owned};
  CHECK(!gh_enemy202_move_bind_opacity(&step,&opacity));
  CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  const unsigned landing=draw%3u==2?0x568:0x560;
  /* Suspend the real 2A8578 release, invalidate the binding and retry
   * it against this fixture's actual effect owner, without redrawing. */
  owned.storage.actor_match=gh_effect_create_actor_match;owned.storage.context=local;
  attached_recoil_release release={.storage=&owned.storage};
  m->b.effect=attached_release;m->b.context=&release;
  CHECK(gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,elf_size)&&step.frontier==0x306200&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  held->attach_stage=4;
  CHECK(gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,elf_size)&&step.frontier==0x24f638&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  held->attach_stage=5;
  CHECK(release.attempts==1);
  const int landed=gh_enemy202_move_00208be0(&step,enemy,&player->view,elf,elf_size);
  if(landed)fprintf(stderr,"row landing pc%X move%X phase%u idx%u sound%u\n",step.frontier,
    word(e+0x2f4),step.state1_phase,init->random.index,sound.next);
  CHECK(!landed&&release.attempts>1&&step.original_returned&&step.reaction_resource_offset==landing&&word(e+0x2f4)==0x30301&&
    m->original_call.complete&&m->original_call.release_previous&&m->blend_frames==5&&m->flags==2u*drop&&
    m->motion.offset==word(r+landing)&&m->sequence_offset==word(r+landing+4)&&
    !memcmp(&expected,&init->random,sizeof(expected)));
  printf("PASS R101 OM361 amplified Give19 row%X -> 0301 %X/%X C1, mirror %u, real 2B/2E/0C and EST\n",
    original.motion.offset==word(r+0x474)?0x474:0x4a4,row,landing,(unsigned)drop);
 }
 init->camera=identity;init->active_camera=old_camera;
 entry->b.banks=saved_banks;CHECK(!r103_md2_voice_close(&rig));
 gh_effect_create_forget_on_owner_destroy(local);free(local);free(esp);free(emit);free(core);
 memcpy(e,saved,sizeof(saved));*m=original;init->random=original_mt;init->enemies[0x538]=(uint8_t)screen;
 return 0;
}

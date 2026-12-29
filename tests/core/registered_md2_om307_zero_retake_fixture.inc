/* A second real published OM307 box, after the first lethal Take and
 * native B54 C1/sample. The component supplies pose/cooldown boundary. */
static int check_registered_md2_om307_zero_retake(gh_enemy_actor *enemy,gh_om_object *om,gh_om307_state *state,
 gh_game_title_player *player,const gh_hitarea_frame_bindings *lb,gh_hitarea_frame *ledger)
{
 gh_enemy_entry *entry=&enemy->entry;gh_actor_model *model=&entry->initialize.model.model;gh_actor_motion *motion=&enemy->motion.motion;
 gh_game_init_state *init=entry->b.init;uint8_t *p=entry->object.view.bytes;const size_t bytes=entry->object.view.size;
 uint8_t *saved=malloc(bytes),*post=malloc(bytes),*before=malloc(bytes),*parts=malloc(0x220u*model->parts_allocated);CHECK(saved&&post&&before&&parts);
 memcpy(saved,p,bytes);for(unsigned i=0;i<model->parts_allocated;i++)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 const gh_actor_motion initial=*motion;const gh_actor_model initial_model=*model;const gh_object_view resource=entry->resource;
 uint8_t saved_wall[sizeof enemy->wall_hit], saved_debit[sizeof enemy->take_debit];
 memcpy(saved_wall, &enemy->wall_hit, sizeof saved_wall);
 memcpy(saved_debit, &enemy->take_debit, sizeof saved_debit);
 uint8_t score[4];memcpy(score,entry->b.save.bytes+0x1c,4);
 const gh_game_mt random=init->random;const uint32_t om_pose=word(om->view.bytes+0x2f4);
 uint8_t *matrix=state->common.model.parts[2].bytes+0x80;uint8_t matrix_before[64],position[12],packet[0x64];
 memcpy(matrix_before,matrix,64);memcpy(position,om->view.alias_f0,12);gh_hitarea_object *body=&enemy->hitareas.units[0];memcpy(packet,body->bytes,sizeof(packet));
 CHECK(word(p+0x2f4)==0x0a01&&!death_half(p+0x54a)&&word(p+0x17ac)==5&&gh_enemy_registered_om307_take(enemy));
 om307_fall_sound_fixture sound={.enemy=enemy};gh_actor_motion_bindings b=motion->b;b.sound=om307_fall_sound;b.sound_context=&sound;
 gh_actor_motion_call opening={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&opening,motion,&b,word(resource.bytes+0xb4c),word(resource.bytes+0xb50),0,3,0,1)&&!gh_actor_motion_call_step_002a8578(&opening));
 p[0x2f6]=2;gh_actor_motion_call issued={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&issued,motion,&b,
  word(resource.bytes+0xb54),word(resource.bytes+0xb58),0,0,0,1)&&!gh_actor_motion_call_step_002a8578(&issued));
 p[0x2f6]=3;uint32_t pc=0;int ended=0;
 for(unsigned i=0;i<3;i++)CHECK(!gh_actor_motion_step_00157c18(motion,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc));
 fprintf(stderr,"OM307_ZERO_PRIOR frame%08X SEQ%X complete%u\n",word(p+0x430),death_half(p+0x3ac),motion->original_call.complete);
 CHECK(word(p+0x430)==0x40400000u&&death_half(p+0x3ac)==4&&motion->original_call.complete);
 memcpy(p+0x16d0,&(uint32_t){0x04210082},4);memset(p+0x54c,0,4);memcpy(p+0x17cc,&(uint32_t){1108082688u},4);
 const uint8_t *node,*center;gh_collision_pair_shape shape;CHECK(!gh_hitarea_node_at(body,0,&node,&shape)&&!gh_collision_pair_shape_position(&shape,&center));
 memcpy(matrix+0x30,center,12);memcpy(om->view.alias_f0,center,12);memcpy(om->view.bytes+0x2f4,&(uint32_t){0x102},4);
 memset(body->bytes+0x60,0,4);memcpy(p+0x250,&(uint32_t){word(p+0x250)&~0x8000u},4);
 CHECK(!gh_hitarea_object_set_active_001fd668(body,1,&pc)&&!gh_collision_pairs_step_002b9d58(enemy->b.shapes.pairs,GH_STATIC_BINARY32_REFERENCE,&pc)&&
  !gh_hitarea_frame_resume_bound_001fdfd8(init,entry->b.work,1,GH_STATIC_BINARY32_REFERENCE,ledger,lb,&pc));
 const gh_title_player_view *source=NULL;CHECK(!gh_hitarea_object_last_hit_actor(body,&source)&&source==&om->view&&
  death_half(body->bytes+0x46)==0x53&&word(body->bytes+0x4c)==10&&word(body->bytes+0x60)==3);
 memcpy(post,p,bytes);const gh_actor_motion bound=*motion;const gh_game_mt before_mt=init->random;
 /* The same registered box and airborne pair also occur after a
  * nonlethal first hit. Debit exactly once, without a counter roll. */
 {
   const unsigned maximum = death_half(p + 0x548);
   CHECK(maximum > 20 && maximum <= 0x7fff);
   memcpy(p + 0x54a, &(uint16_t){(uint16_t)(maximum - 10)}, 2);
   memcpy(p + 0x17ac, &(uint32_t){maximum}, 4);
   memcpy(p + 0x16d0, &(uint32_t){0x04210002u}, 4);
   /* A failed producer check must not discard the last wall debit.
    * An accepted Take supersedes it once, even if the caller retries. */
   enemy->wall_hit.valid = 1;
   const unsigned blend = motion->original_call.blend_frames;
   motion->original_call.blend_frames = blend + 1;
   gh_enemy202_hit_call rejected = {0};
   CHECK(gh_enemy202_hit_0020a178(&rejected, enemy, &player->view, 1, &pc) && pc == 0x20a178 &&
         enemy->wall_hit.valid && !memcmp(saved_debit, &enemy->take_debit, sizeof saved_debit));
   motion->original_call.blend_frames = blend;
   gh_enemy202_hit_call live = {0};
   CHECK(!gh_enemy202_hit_0020a178(&live, enemy, &player->view, 1, &pc) && !pc && live.phase == 5 &&
         live.reacted && word(p + 0x2f4) == 0x0a01 && death_half(p + 0x54a) == maximum - 20 &&
         word(p + 0x17ac) == maximum - 10 && word(p + 0x17b4) == 10 &&
         !memcmp(&before_mt, &init->random, sizeof(before_mt)));
   CHECK(!enemy->wall_hit.valid && enemy->take_debit.valid && enemy->take_debit.power == 10 &&
         enemy->take_debit.before == maximum - 10 && enemy->take_debit.after == maximum - 20);
   memcpy(before, p, bytes);
   CHECK(!gh_enemy202_hit_0020a178(&live, enemy, &player->view, 1, &pc) && !pc &&
         !memcmp(before, p, bytes) && !memcmp(&before_mt, &init->random, sizeof(before_mt)));
 }
 memcpy(&enemy->wall_hit, saved_wall, sizeof saved_wall);
 memcpy(&enemy->take_debit, saved_debit, sizeof saved_debit);
 for(unsigned trial=0;trial<16;trial++){
  memcpy(p,post,bytes);*motion=bound;model->motion_owner=motion;entry->resource=resource;
  if(trial==1)motion->original_call.release_previous=0;if(trial==2)motion->original_call.blend_frames=1;
  if(trial==3)motion->motion.offset=word(resource.bytes+0xb4c);if(trial==4)entry->resource.source.generation++;
  if(trial==5)memcpy(p+0x17ac,&(uint32_t){0},4);if(trial==6)memcpy(p+0x17ac,&(uint32_t){11},4);
  if(trial==7)memcpy(p+0x3ac,&(uint16_t){0x14},2);if(trial==8)memcpy(p+0x16d0,&(uint32_t){0x04210002},4);
  if(trial==9)memcpy(p+0x2f4,&(uint32_t){0x00020a01},4);if(trial==10)memcpy(p+0x2f4,&(uint32_t){0x00010101},4);
  if(trial==11)motion->b.borrowed_resource_handle=1;if(trial==12)model->motion_owner=NULL;
  if(trial==13)motion->original_call.candidate_offset++;
  if(trial==14)memset(p+0x3ac,0,2);if(trial==15)memcpy(p+0x54a,&(uint16_t){0xffff},2);
  memcpy(before,p,bytes);gh_enemy202_hit_call hit={0};gh_actor_motion_status result=gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc);
  fprintf(stderr,"OM307_ZERO_RETAKE trial%u status%u pc%08X phase%u raw%08X saved%u MT%u/%u\n",trial,result,pc,hit.phase,word(p+0x2f4),word(p+0x17ac),init->random.index,before_mt.index);
  if(trial){CHECK(result&&pc==0x20a178&&!memcmp(before,p,bytes)&&!memcmp(&before_mt,&init->random,sizeof(before_mt)));continue;}
  CHECK(!result&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x0a01&&!death_half(p+0x54a)&&!word(p+0x17ac)&&
   word(p+0x17b4)==10&&word(p+0x17a4)==word(post+0x17a4)+10&&word(p+0x17a8)==word(post+0x17a8)+10&&
   word(p+0x54c)==0x40400000&&death_half(p+0x3ac)==4&&!memcmp(&before_mt,&init->random,sizeof(before_mt)));
  memcpy(before,p,bytes);CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player->view,1,&pc)&&!memcmp(before,p,bytes)&&!memcmp(&before_mt,&init->random,sizeof(before_mt)));
  /* A second real zero-to-zero debit is identifiable even though the
   * guest HP pair is unchanged. Old generations and totals are not. */
  CHECK(enemy->take_debit.valid && !enemy->take_debit.before && !enemy->take_debit.after &&
        enemy->take_debit.power == 10 && enemy->take_debit.handle == entry->handle);
  uint8_t debit[sizeof enemy->take_debit];
  memcpy(debit, &enemy->take_debit, sizeof debit);
  for (unsigned bad = 0; bad < 5; ++bad) {
    memcpy(&enemy->take_debit, debit, sizeof debit);
    switch (bad) {
    case 0:
      enemy->take_debit.valid = 0;
      break;
    case 1:
      ++enemy->take_debit.generation;
      break;
    case 2:
      ++enemy->take_debit.handle;
      break;
    case 3:
      ++enemy->take_debit.total;
      break;
    case 4:
      ++enemy->take_debit.chain;
      break;
    }
    gh_enemy202_hit_call retry = hit;
    CHECK(gh_enemy202_hit_0020a178(&retry, enemy, &player->view, 1, &pc) && pc == 0x20a178 &&
          !memcmp(before, p, bytes) && !memcmp(&before_mt, &init->random, sizeof before_mt));
  }
  memcpy(&enemy->take_debit, debit, sizeof debit);
  gh_game_mt expected=before_mt;uint32_t draw;for(unsigned i=0;i<4;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  gh_enemy202_move move={.stage=2,.damage=hit};CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
   move.frontier==0x306838&&move.damage.phase==10&&move.damage.impact.bank==0x58&&move.damage.impact.index==0x10&&
   !word(p+0x17ac)&&!word(p+0x5b4)&&word(p+0x17cc)==1108082688u&&word(p+0x16e8)==77&&
   death_half(entry->b.save.bytes+0x1c)==24&&!memcmp(&expected,&init->random,sizeof(expected)));
  memcpy(before,p,bytes);CHECK(gh_enemy202_move_00208be0(&move,enemy,&player->view,entry->b.boot_elf,entry->b.boot_elf_bytes)&&
   move.frontier==0x306838&&!memcmp(before,p,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
  for(unsigned cursor=5;cursor<=13;cursor++){
   gh_enemy202_hit_call retained=move.damage;retained.phase=(uint8_t)cursor;
   gh_actor_motion_status st=gh_enemy202_hit_0020a178(&retained,enemy,&player->view,1,&pc);
   CHECK((cursor==13?st&&pc==0x20a178:!st&&!pc)&&!memcmp(before,p,bytes)&&!memcmp(&expected,&init->random,sizeof(expected)));
  }
  init->random=before_mt;

 }
 memcpy(&enemy->wall_hit, saved_wall, sizeof saved_wall);
 memcpy(&enemy->take_debit, saved_debit, sizeof saved_debit);
 memcpy(p,saved,bytes);for(unsigned i=0;i<model->parts_allocated;i++)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);
 *motion=initial;*model=initial_model;entry->resource=resource;init->random=random;memcpy((uint8_t *)entry->b.save.bytes+0x1c,score,4);memcpy(matrix,matrix_before,64);memcpy(om->view.alias_f0,position,12);
 memcpy(om->view.bytes+0x2f4,&om_pose,4);memcpy(body->bytes,packet,sizeof(packet));free(parts);free(before);free(post);free(saved);
 puts("PASS genuine lethal OM307 -> C1 B54/frame3 SEQ4 -> fresh zeroHP Give53: savedHP0, A01, zeroMT exact-once Take/retry stun1+impact3MT retained retry and15 identity/SEQ/previous-loss rejects");return 0;
}

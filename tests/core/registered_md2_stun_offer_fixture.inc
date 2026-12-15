#include "registered_stun_offer_cases.inc"
/* Same real MD2 front C1, through the original post-pose2DCD50 caller. */
static int check_registered_md2_stun_offer(gh_enemy_actor *enemy,gh_game_title_player *player,
 const gh_effect_create_bindings *effects,const uint8_t *elf,size_t elf_size)
{
 gh_enemy_entry *entry=&enemy->entry;gh_game_init_state *init=entry->b.init;gh_actor_model *model=&entry->initialize.model.model;
 uint8_t *a=entry->object.view.bytes,*p=player->view.bytes;
 uint8_t actor[GH_EM202_BYTES],saved_player[GH_TITLE_PLAYER_BYTES],manager[sizeof(init->enemies)];
 memcpy(actor,a,sizeof(actor));memcpy(saved_player,p,sizeof(saved_player));memcpy(manager,init->enemies,sizeof(manager));
 const gh_game_mt random=init->random;const gh_actor_motion original_motion=enemy->motion.motion;
 const gh_actor_model original_model=*model;const gh_object_view resource=entry->resource;
 const gh_enemy_actor_bindings original_bindings=enemy->b;
 uint8_t *parts=malloc(model->part_count*0x220u);CHECK(parts);
 for(unsigned i=0;i<model->part_count;++i)memcpy(parts+i*0x220u,model->parts[i].bytes,0x220);
 gh_actor_motion *motion=&enemy->motion.motion;
 memcpy(a+0x2f4,&(uint32_t){0x101},4);a[0x17c3]=0;
 motion->b.effect=release_stamp19_effect;motion->b.context=(void*)effects;
 gh_actor_motion_call bind={0};CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,motion,&motion->b,
  word(resource.bytes+0x9d0),word(resource.bytes+0x9d4),0,2,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 const gh_actor_motion selected=*motion;
 CHECK(!registered_stun_offer_cases(enemy,player,elf,elf_size,0));
 entry->resource=resource;*model=original_model;*motion=selected;enemy->b=original_bindings;
 gh_actor_motion_call release={0};CHECK(!gh_actor_motion_call_open_release_002a84a8(&release,motion,release_stamp19_effect,(void*)effects)&&
  !gh_actor_motion_call_release_step_002a84a8(&release));
 memcpy(a,actor,sizeof(actor));memcpy(p,saved_player,sizeof(saved_player));memcpy(init->enemies,manager,sizeof(manager));
 *model=original_model;*motion=original_motion;init->random=random;
 for(unsigned i=0;i<model->part_count;++i)memcpy(model->parts[i].bytes,parts+i*0x220u,0x220);free(parts);
 puts("PASS registered MD2 original2DCD50: real9D0 C1/post-pose caller, radius2/3 and height.5 bounds, facing/manager/player gates, real action16 callback2DD480, source/owner/dependency refusals, full pool/ordered hysteresis and exact-once fullMT");return 0;
}

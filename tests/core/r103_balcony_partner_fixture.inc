/* Both deferred actors keep EM04 MD0 and use 227 after the exchange.
 * Replay the completed leader and the partner's interrupted C1. */
typedef struct {gh_enemy_entry *entry;unsigned count;} balcony_partner_probe;

static gh_actor_motion_status balcony_partner_sound(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 balcony_partner_probe *probe=context;
 CHECK(cue->actor==&probe->entry->object.view&&cue->model==&probe->entry->initialize.model.model&&
    cue->bank==1&&cue->program==(int16_t)word(cue->actor->bytes+0x424));
 if(!probe->count++){*pc=0x2cba48;return GH_ACTOR_MOTION_CALLEE;}
 *handle=1;*pc=0;return GH_ACTOR_MOTION_OK;
}

static int balcony_partner(gh_enemy_ems *owner,gh_game_init_state *init,gh_game_title_player *actor,
 const uint8_t *elf,size_t elf_size,unsigned mirror,unsigned row)
{
 gh_enemy_ems_live live={0};uint32_t handle=0,pc=0;
 CHECK(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
    !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;
 gh_enemy_entry *entry=&enemy->entry;
 gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion prior=*m;
 const gh_actor_model model=*live.model;
 const gh_game_mt random=init->random;
 const uint8_t *r=entry->resource.bytes;
 uint8_t *p=actor->view.bytes,*saved=malloc(actor->view.size),*parts=malloc(0x220*model.part_count);
 uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
 gh_title_player_view player={0};
 CHECK(saved&&parts&&m->b.model==live.model&&!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 memcpy(saved,p,actor->view.size);
 for(unsigned i=0;i<model.part_count;i++)memcpy(parts+0x220*i,model.parts[i].bytes,0x220);
 memcpy(raw+0x2fe,&(uint16_t){0x100},2);
 const float *rate=enemy->b.canonical_rate;
 const gh_game_camera identity=init->camera;
 gh_game_camera *old_camera=init->active_camera;
 gh_game_pl_camera camera={0};
 CHECK(!gh_game_camera_construct_pl_00139bc8(&camera,&init->camera,GH_CAMERA_NATIVE_BINARY32_REFERENCE));
 init->active_camera=camera.identity;
 memcpy(camera.fields+0x210,(float[]){0,4,-3,1},16);memcpy(camera.fields+0x200,(float[]){0,0,0,1},16);
 gh_object_opacity_environment opacity={init,&camera,&player,1};
 balcony_partner_probe probe={.entry=entry};
 m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
 m->b.sound=balcony_partner_sound;m->b.sound_context=&probe;
 p[0x17c3]=(uint8_t)mirror;
 memcpy(p+0x16c0,&(float){10},4);
 memcpy(p+0x2f4,&(uint32_t){0x600},4);
 gh_actor_motion_call bind={0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+0xc0),
    word(r+0xc4),0,10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 /* 213E48 is reachable even if 213C74 did not reset action 10600. */
 gh_enemy202_move chase={.stage=10,.pending_ai_pc=0x213710,.substate67_stage=79};
 m->original_call.candidate_offset++;
 CHECK(gh_enemy202_move_00208be0(&chase,enemy,&player,elf,elf_size)&&
    chase.frontier==0x2705d8&&word(p+0x2f4)==0x10600);
 m->original_call.candidate_offset--;
 CHECK(!gh_enemy202_move_bind_opacity(&chase,&opacity));
 CHECK(!gh_enemy202_move_00208be0(&chase,enemy,&player,elf,elf_size)&&
    chase.original_returned&&!chase.frontier&&word(p+0x2f4)==0x1300);

 /* The leader is on the last sample when 2310AC calls 2705D8. */
 if(!mirror&&row==0x1ac){
    memcpy(p+0x2f4,&(uint32_t){0x4200},4);
    bind=(gh_actor_motion_call){0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+0x1b8),
        word(r+0x1bc),0,5,0,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    p[0x2f6]=1;p[0x1864]=0;memcpy(p+0x430,&(float){60},4);
    memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    const float step=1;enemy->b.canonical_rate=&step;
    gh_enemy202_move leader={.stage=10,.pending_ai_pc=0x230f20,.substate67_stage=232};
    CHECK(!gh_enemy202_move_bind_opacity(&leader,&opacity));
    m->original_call.release_previous=0;
    CHECK(gh_enemy202_move_00208be0(&leader,enemy,&player,elf,elf_size)&&leader.frontier==0x2705d8&&
        leader.substate67_stage==233&&p[0x436]==1&&m->sequence_time==60);
    m->original_call.release_previous=1;
    p[0x3ac]^=1;
    CHECK(gh_enemy202_move_00208be0(&leader,enemy,&player,elf,elf_size)&&leader.frontier==0x2705d8);
    p[0x3ac]^=1;
    CHECK(!gh_enemy202_move_00208be0(&leader,enemy,&player,elf,elf_size)&&leader.original_returned&&
        word(p+0x2f4)==0x1300&&p[0x436]==1&&!probe.count);
    enemy->b.canonical_rate=rate;
 }
 const int high=row==0x138,guard=row==0x39c;
 const unsigned state=guard?0x01006900:high?0x1600:row==0xc0?0x600:row==0x3a4?0x26900:row==0x3ec?0x6c00:0x1500;
 memcpy(p+0x2f4,&state,4);
 bind=(gh_actor_motion_call){0};
 CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(r+row),
    word(r+row+(row==0x6b8||(high&&mirror)?8:4)),0,guard?3:10,2*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
 p[0x2f6]=1;
 memcpy(p+0x430,&(float){guard?7:high?33.6f:row==0x6b8?77:row==0x1ac?21:10},4);
 memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
 CHECK(!gh_actor_motion_sequence_002c7fd0(m,high?1.2f:1,GH_STATIC_BINARY32_REFERENCE,&pc)&&
    (word(p+0x3ac)&0xffff)==(guard?0xc0:high?0x9c0:row==0x6b8?0xdc2:row==0x1ac?0x800:0));
 memcpy(p+0x2f4,&(uint32_t){0x6500},4);
 gh_enemy202_move move={.stage=10,.pending_ai_pc=0x2311a8};
 gh_actor_motion_call *call=&move.substate67_motion;
 for(unsigned bad=0;bad<(guard?7u:4u);bad++){
    if(!bad)m->original_call.candidate_offset++;
    if(bad==1)p[0x3ac]^=1;
    if(bad==2)p[0x6ec]=1;
    if(bad==3)m->b.borrowed_resource_snapshot_known=1;
    if(bad==4)m->original_call.release_previous=0;
    if(bad==5)m->original_call.blend_frames=10;
    if(bad==6)m->sequence_time++;
    CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&
        move.frontier==0x2311a8&&!call->active&&!probe.count);
    if(!bad)m->original_call.candidate_offset--;
    if(bad==1)p[0x3ac]^=1;
    if(bad==2)p[0x6ec]=0;
    if(bad==3)m->b.borrowed_resource_snapshot_known=0;
    if(bad==4)m->original_call.release_previous=1;
    if(bad==5)m->original_call.blend_frames=3;
    if(bad==6)m->sequence_time--;
 }
 enemy->b.canonical_rate=NULL;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&
    move.frontier==0x2cba48&&probe.count==1&&word(p+0x2f4)==0x6500&&
    call->complete&&call->motion_offset==word(r+0x1c0)&&call->candidate_offset==word(r+0x1c4)&&
    call->blend_frames==10&&call->flags==2*mirror&&call->release_previous);
 m->original_call.blend_frames++;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&
    move.frontier==0x2311a8&&probe.count==1);
 m->original_call.blend_frames--;
 CHECK(gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&
    move.frontier==0x157c18&&probe.count==2&&word(p+0x2f4)==0x16500&&word(p+0x54c)==0x40000000);
 const float step=1;
 enemy->b.canonical_rate=&step;
 memcpy(p+0x430,&(float){m->motion.frames-1},4);
 CHECK(!gh_enemy202_move_bind_opacity(&move,&opacity));
 CHECK(!gh_enemy202_move_00208be0(&move,enemy,&player,elf,elf_size)&&
    move.original_returned&&!move.frontier&&word(p+0x2f4)==0x1300&&probe.count==2&&
    !memcmp(&random,&init->random,sizeof(random)));
 enemy->b.canonical_rate=rate;
 init->camera=identity;init->active_camera=old_camera;
 *m=prior;*live.model=model;
 memcpy(p,saved,actor->view.size);
 for(unsigned i=0;i<model.part_count;i++)memcpy(model.parts[i].bytes,parts+0x220*i,0x220);
 free(parts);free(saved);
 return 0;
}

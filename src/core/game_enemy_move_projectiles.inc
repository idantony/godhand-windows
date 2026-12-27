/* Original launch selectors 2 and 3 choose the mirrored hand and aim
 * within 45 degrees of the actor. Heat 5 adds the original lateral speed. */
static gh_actor_motion_status launch_devil_projectile_0026bef0(gh_enemy202_move *s,
    const uint8_t *actor_bytes,unsigned side,gh_om_object *projectile)
{
    gh_actor_model *model=&s->runtime.entry->initialize.model.model;
    const gh_title_player_view *actor=&s->runtime.entry->object.view;
    const unsigned hand=(side^(actor_bytes[0x17c3]!=0))?16:10;
    const unsigned heat=heat_category(s);
    float origin[3],target[3];
    if(!heat||!position(s->player,target))return stop(s,0x26bef0,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_actor_part *part=NULL;
    if(hand<model->part_count&&gh_actor_model_part_at(model,hand,&part))
        return stop(s,0x26c060,GH_ACTOR_MOTION_BOUNDS);
    if(part&&part->alias_f0)memcpy(origin,part->alias_f0,12);
    else{
        float matrix[16],world[4];
        const float local[3]={0,1.3f,1.2f};
        memcpy(matrix,actor_bytes+0x80,sizeof(matrix));
        if(gh_scene_at_apply_world_001508d8(matrix,local,world))
            return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
        memcpy(origin,world,12);
    }
    for(unsigned i=0;i<3;i++)if(!isfinite(origin[i]))return stop(s,0x26bef0,GH_ACTOR_MOTION_UNSUPPORTED);
    const float base=number(word(actor_bytes+0x104));
    const float pi=number(0x40490fdb),limit=number(0x3f490fdb);
    uint32_t pc=0;
    float aim;
    if(gh_game_angle_001f8180(sub(target[0],origin[0]),sub(target[2],origin[2]),
        &aim,GH_CAMERA_NATIVE_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x1f8180,GH_ACTOR_MOTION_UNSUPPORTED);
    float delta=sub(aim,base);
    if(delta>pi)delta=sub(delta,2*pi);
    if(delta<-pi)delta=add(delta,2*pi);
    if(delta>limit)delta=limit;
    if(delta<-limit)delta=-limit;
    float yaw;
    if(gh_id_angle_reference_001f7d48(add(base,delta),&yaw))
        return stop(s,0x1f7d48,GH_ACTOR_MOTION_UNSUPPORTED);
    float sine,cosine;
    if(gh_sdk_rotation_sincos_reference_0030a5d0(yaw,&sine,&cosine,GH_STATIC_BINARY32_REFERENCE,&pc))
        return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
    const float lateral=heat==5?.8f:0;
    const float velocity[3]={add(mul(cosine,lateral),mul(sine,.5f)),
        0,sub(mul(cosine,.5f),mul(sine,lateral))};
    gh_om3be_state *state=(gh_om3be_state *)projectile->initialization;
    const gh_scene_placement_status status=gh_om3be_launch_001bb548(state,actor,origin,velocity,heat,3,&s->impact_bindings);
    return status?stop(s,state->common.frontier?state->common.frontier:0x1bb548,GH_ACTOR_MOTION_UNSUPPORTED):GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status launch_em03_projectile_0026bef0(gh_enemy202_move *s,uint8_t *p)
{
    gh_om_factory *factory=s->projectile_factory;
    const unsigned selector=p[0x2f7];
    if(!factory||selector>1||(selector&&!gh_om3be_r202_em50_launch_source(s->runtime.entry)))
        return stop(s,0x26bef0,GH_ACTOR_MOTION_UNSUPPORTED);
    const unsigned heat=heat_category(s);
    if(!heat)return stop(s,0x1fa010,GH_ACTOR_MOTION_UNSUPPORTED);
    put(p+0x5f8,0);
    gh_om_object *object=NULL;
    gh_scene_placement_status placement=gh_om3be_r202_em50_launch_source(s->runtime.entry)?
        gh_om_factory_create_r202_em50_3be(factory,&s->projectile_create[0],s->runtime.entry,&object):
        gh_om_factory_create_0030fa98(factory,&s->projectile_create[0],0x3be,0xffff,&object);
    if(placement)return stop(s,factory->frontier?factory->frontier:0x30fa98,GH_ACTOR_MOTION_UNSUPPORTED);
    if(!object)return GH_ACTOR_MOTION_OK;

    float matrix[16],origin[4],sine,cosine;
    const float local[3]={0,1.3f,selector?1.2f:.3f};
    memcpy(matrix,p+0x80,sizeof(matrix));
    if(gh_scene_at_apply_world_001508d8(matrix,local,origin))
        return stop(s,0x30a2b0,GH_ACTOR_MOTION_UNSUPPORTED);
    uint32_t pc=0;
    if(gh_sdk_rotation_sincos_reference_0030a5d0(number(word(p+0x104)),&sine,&cosine,
        GH_STATIC_BINARY32_REFERENCE,&pc))return stop(s,pc?pc:0x147988,GH_ACTOR_MOTION_UNSUPPORTED);
    const float speed=selector?.1f:heat==5?1.2f:.8f;
    const float velocity[3]={mul(sine,speed),0,mul(cosine,speed)};
    placement=gh_om_factory_initialize_runtime_3be(factory,object);
    if(placement)return stop(s,factory->frontier?factory->frontier:0x1b90d0,GH_ACTOR_MOTION_UNSUPPORTED);
    const gh_title_player_view *shooter=&s->runtime.entry->object.view;
    gh_om3be_state *state=(gh_om3be_state *)object->initialization;
    placement=gh_om3be_r202_em50_launch_source(s->runtime.entry)||state->em50_issued?
        gh_om3be_launch_r202_em50_001bb548(state,s->runtime.entry,origin,velocity,heat,&s->impact_bindings):
        gh_om3be_launch_001bb548(state,shooter,origin,velocity,heat,0,&s->impact_bindings);
    return placement?stop(s,state->common.frontier?state->common.frontier:0x1bb548,
        GH_ACTOR_MOTION_UNSUPPORTED):GH_ACTOR_MOTION_OK;
}

/* 2705D8 rank-independent far decision for EM20 in R100.
 * The three room-specific selectors preceding the range check return zero. */
/* 212E78 restores the camera once, then 212F38 calls the same selector
 * as 212D98. The rise retains 1D78/1D7C until the next Move. 212F40
 * clears the camera flag only after the choice succeeds. */
gh_actor_motion_status gh_enemy_devil_choose_rise_002705d8(gh_enemy202_move *s)
{
    if(!s)return GH_ACTOR_MOTION_ARGUMENT;
    const gh_enemy_entry *e=s->runtime.entry;
    const gh_actor_motion *m=s->runtime.motion;
    if(s->enemy||!gh_enemy_entry_has_registered_transform_resource(e)||
       !registered_motion(&s->runtime)||e->b.work->room!=0x100||
       e->request.flags!=0x400000u||e->request.entry_number!=0xff||
       e->request.appearance||e->request.dependency_flags||e->resource.file_extent<0x1d80)
        return stop(s,0x2705d8,GH_ACTOR_MOTION_UNSUPPORTED);
    uint8_t *p=e->object.view.bytes;
    const gh_actor_motion_invocation *call=&m->original_call;
    if(word(p+0x2f4)!=0x30400u||!p[0x616]||!p[0x436]||
       !m->complete||m->step_stage||m->sequence_pending||m->sequence_stage||
       !own_motion_resource(&m->b)||m->b.model->motion_owner!=m||
       m->b.resource_bytes!=e->resource.file_extent||!bound_recovery_row(s,0x1d78)||
       !call->complete||!call->release_previous||call->model!=m->b.model||
       call->work!=e->b.work||call->resource!=e->resource.bytes||
       call->resource_bytes!=e->resource.file_extent||call->motion_offset!=m->motion.offset||
       call->candidate_offset!=m->sequence_offset||call->start_frame_bits||m->start_frame_bits||
       call->blend_frames||m->blend_frames||call->flags!=m->flags||(m->flags&~2u))
        return stop(s,0x2705d8,GH_ACTOR_MOTION_UNSUPPORTED);
    return choose_devil_002705d8(s,p);
}

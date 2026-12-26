int gh_enemy_r801_a9_source(const gh_actor_model*m,const gh_effect_create_call*c,const gh_effect_create_request*q)
{
 const uint8_t*r=gh_r801_a9_record(m);const gh_enemy202_move*s=m&&m->enemy_entry?m->enemy_entry->reaction_move:NULL;
 return r && s && s->enemy && s->runtime.entry == &s->enemy->entry &&
        s->runtime.motion == &s->enemy->motion.motion && s->runtime.entry == m->enemy_entry &&
        s->runtime.motion == m->motion_owner &&
        (s->pending_ai_pc == 0x24ae50 || s->pending_ai_pc == 0x24a768 || s->pending_ai_pc == 0x249ef8 ||
         s->pending_ai_pc == 0x24b3d0 || s->pending_ai_pc == 0x24abc0) &&
        c == &s->death_effect_create && !s->death_effect_cursor && q &&
        q->actor == &m->enemy_entry->object.view && q->bank == r[7] && q->index == r[8] && !q->mode &&
        q->selector == -1;
}
static gh_actor_motion_status advance_r801_a9_effect(gh_enemy202_move*s)
{
 const gh_actor_model*m=s->runtime.motion->b.model;const uint8_t*r=gh_r801_a9_record(m);
 if(!r||s->death_effect_cursor>1)return stop(s,0x14fb48,GH_ACTOR_MOTION_UNSUPPORTED);
 if(s->death_effect_cursor)return GH_ACTOR_MOTION_OK;
 gh_enemy_entry*e=s->runtime.entry;gh_effect_create_call*c=&s->death_effect_create;
 if(e->reaction_move&&e->reaction_move!=s)return stop(s,0x14fb48,GH_ACTOR_MOTION_BUSY);
 gh_effect_create_bindings b=s->impact_bindings;b.model=m;const gh_effect_create_request q={r[7],r[8],&e->object.view,0,-1};
 if(!b.work||!b.storage.effects||!b.storage.esp||!b.storage.emitters||!b.random)return stop(s,0x306528,GH_ACTOR_MOTION_UNSUPPORTED);
 e->reaction_move=s;gh_effect_status result=GH_EFFECT_OK;
 if(!c->active||c->complete)result=gh_effect_create_r801_a9_0014fb48(c,&q,m);
 if(!result)result=gh_game_effect_create_00306528(c,&b);
 e->reaction_move=NULL;
 if(result||!c->complete)return stop(s,c->frontier?c->frontier:0x14fb48,result==GH_EFFECT_UNSUPPORTED?GH_ACTOR_MOTION_UNSUPPORTED:GH_ACTOR_MOTION_CALLEE);
 s->death_effect_cursor=1;return GH_ACTOR_MOTION_OK;
}

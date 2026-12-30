/* Original readable20D140, upstream725a51ad, MIT LICENSE.upstream.
 * Byte access and typed Take replace the32-bit guest pointer at698. Existing
 * native task stacks retain this C invocation across a strict service stop.
 * This private host manager is an error continuation, not a new PS2 task or
 * gameplay sleep: run synchronously until return or a real unsupported callee,
 * then permit only an explicit retry/cancel with the retained input. */
#include "../platform/task_threads.h"
#include <stdlib.h>

struct gh_enemy_d140_invocation {
    gh_enemy_actor *enemy;
    gh_enemy202_hit_call *call;
    const gh_hitarea_object *body;
    const gh_title_player_view *player;
    const uint8_t *player_bytes;
    const uint8_t *actor_bytes;
    gh_hitarea_object body_identity;
    gh_object_view resource;
    gh_actor_motion_invocation issued;
    uint32_t handle;
    gh_task_record32 record;
    gh_task_manager manager;
    gh_task_threads *threads;
    gh_game_mt paused_random;
    uint8_t take[0x70],counter[sizeof(gh_enemy_default_counter_call)];
    uint8_t *actor_prefix;
    size_t actor_size;
    unsigned rank;
    counter_domain domain;
    gh_actor_motion_status status;
    uint32_t frontier;
    int result,completed,suspended,cancelled,failed,entered;
};

static uint32_t original_d140_draw(struct gh_enemy_d140_invocation *s)
{
    uint32_t value=0;
    if(gh_game_mt_next_0030f348(&s->enemy->entry.b.init->random,&value))s->failed=1;
    return value;
}

static void original_d140_save_prefix(struct gh_enemy_d140_invocation *s)
{
    memcpy(s->actor_prefix,s->enemy->entry.object.view.bytes,s->actor_size);
    memcpy(s->take,s->body->bytes,s->body->size);
    memcpy(s->counter,&s->call->counter,sizeof(s->counter));
    s->paused_random=s->enemy->entry.b.init->random;
}

static void original_d140_counter(struct gh_enemy_d140_invocation *s)
{
    for(;;){
        s->status=counter_cue_00274238(&s->call->counter,
            &s->enemy->entry,&s->enemy->motion.motion,s->rank,1,s->domain,&s->frontier);
        if(!s->status)return;
        original_d140_save_prefix(s);
        s->suspended=1;
        if(gh_task_threads_sleep(s->threads,1)){
            s->failed=1;
            return;
        }
        s->suspended=0;
    }
}

/* Only the selected branch can suspend. A retry resumes at the cue
 * without paying the pressure draws or crediting the same hit twice. */
static int original_d140_body(struct gh_enemy_d140_invocation *s)
{
    uint8_t *s0=s->enemy->entry.object.view.bytes;
    restore_counter_hp(s0);
    original_d140_counter(s);
    if(s->failed)return -1;
    put_half(s0+0x17c8,0);
    put(s0+0x17c4,UINT32_MAX);
    const uint32_t reset=original_d140_draw(s);
    if(s->failed)return -1;
    s0[0x17bf]=(uint8_t)(reset%3u);
    return 1;
}

static void original_d140_task(void *context,int32_t argument)
{
    struct gh_enemy_d140_invocation *s=context;
    (void)argument;
    s->entered=1;
    s->result=original_d140_body(s);
    s->completed=1;
}

static gh_actor_motion_status original_d140_unstarted_abort(gh_enemy202_hit_call *call,
    gh_enemy_actor *enemy,uint32_t *frontier)
{
    /* The caller's earlier probes may already have consumed MT. A failed
     * host allocation must not restart that caller prefix on another visit. */
    call->phase=55;
    enemy->d140_cancelled=1;
    return stop(frontier,0x20d140);
}

gh_actor_motion_status gh_enemy_d140_cancel_native(gh_enemy_actor *enemy,uint32_t *frontier)
{
    if(!enemy||!frontier)return GH_ACTOR_MOTION_ARGUMENT;
    *frontier=0;
    struct gh_enemy_d140_invocation *s=enemy->d140_invocation;
    if(!s)return GH_ACTOR_MOTION_OK;
    if(s->enemy!=enemy)return stop(frontier,0x20d140);
    if(!gh_task_threads_manager(s->threads))return stop(frontier,0x20d140);
    if(!s->completed&&gh_task_threads_cancel(s->threads,0))return stop(frontier,0x20d140);
    if(!s->completed||s->failed||s->cancelled)enemy->d140_cancelled=1;
    s->cancelled=s->completed=1;
    gh_task_threads *parent=gh_task_threads_current();
    const gh_thread_status destroyed=parent?gh_task_threads_destroy_nested(parent,s->threads):
        gh_task_threads_destroy(s->threads);
    if(destroyed)return stop(frontier,0x20d140);
    enemy->d140_invocation=NULL;
    free(s->actor_prefix);
    free(s);
    return GH_ACTOR_MOTION_OK;
}

static gh_actor_motion_status original_d140_step(gh_enemy202_hit_call *call,
    gh_enemy_actor *enemy,const gh_hitarea_object *body,const gh_title_player_view *player,
    unsigned rank,int *selected,uint32_t *frontier)
{
    *selected=0;
    const gh_title_player_view *source=NULL;
    if(!body||gh_hitarea_object_last_hit_actor(body,&source)||source!=player)
        return stop(frontier,0x20d140);
    struct gh_enemy_d140_invocation *s=enemy->d140_invocation;
    if(!s){
        const uint8_t *p=enemy->entry.object.view.bytes;
        const counter_domain domain=r803_front_native_retake_source(&enemy->entry.initialize.model.model)?COUNTER_R803_FRONT:
            r103_boss_player_strike_target(enemy,p)?COUNTER_BOSS_FRONT:
            r103_arena_em0a(enemy,p)?COUNTER_MD2_FRONT:COUNTER_ORDINARY;
        if(domain!=COUNTER_ORDINARY&&domain!=COUNTER_R803_FRONT&&!arena_front_counter_take(enemy,body,player,domain))return stop(frontier,0x20d140);
        /* D140 and 274238 read the same rank. For an ordinary Take it
         * selects a pressure threshold and a timer, never the caller. */
        const int valid_rank = domain == COUNTER_ORDINARY ? rank >= 1 && rank <= 5
                                                          : rank == (domain == COUNTER_MD2_FRONT ? 2u : 1u);
        /* The original D140 uses +17BB independently of the default
         * counter profile at +17B9. Require the issued, already paid
         * contact here. 274238 still checks its own cue ownership. */
        const int paid_skill = domain == COUNTER_ORDINARY && rank == 1 &&
                               opening_skill_take(enemy, player, half(body->bytes + 0x46), OPENING_PAID);
        if (!valid_rank || body->size > 0x70 ||
            call->counter.owner || call->counter.phase ||
            (domain == COUNTER_ORDINARY && !paid_skill && !ordinary_counter_model(&enemy->entry.initialize.model.model)) ||
            enemy->entry.b.init->random.index > 624)
          return original_d140_unstarted_abort(call, enemy, frontier);
        int chosen;
        unsigned threshold;
        const uint32_t pc = gh_enemy_pressure_0020d140(
            enemy->entry.b.boot_elf, enemy->entry.b.boot_elf_bytes, enemy->entry.object.view.bytes,
            player->bytes, enemy->entry.b.init->heat[0x10], half(body->bytes + 0x46), rank,
            &enemy->entry.b.init->random, &threshold, &chosen);
        if (pc) {
          original_d140_unstarted_abort(call, enemy, frontier);
          return stop(frontier, pc);
        }
        if (!chosen) {
          call->phase = 3;
          return GH_ACTOR_MOTION_OK;
        }
        s=calloc(1,sizeof(*s));
        if(!s)return original_d140_unstarted_abort(call,enemy,frontier);
        /* D140 refunded HP before calling 274238. Preserve the paid
         * admission across the cue and retry instead of asking the
         * restored actor to prove a debit again. */
        s->domain = paid_skill && !ordinary_counter_model(&enemy->entry.initialize.model.model)
                        ? COUNTER_PAID_SKILL
                        : domain;
        s->actor_size=enemy->entry.object.view.size;
        s->actor_bytes=enemy->entry.object.view.bytes;
        s->actor_prefix=malloc(s->actor_size);
        if(!s->actor_prefix){free(s);return original_d140_unstarted_abort(call,enemy,frontier);}
        s->enemy=enemy;s->call=call;s->body=body;s->body_identity=*body;
        s->player=player;s->player_bytes=player->bytes;s->rank=rank;
        s->resource=enemy->entry.resource;s->handle=enemy->entry.handle;
        /* The interrupted motion remains bound through 274238. Keep
         * the issued pair, even when 6900 has replaced the actor mode.
         * Some calls precede the first binding and have no such pair. */
        const gh_actor_motion *m = &enemy->motion.motion;
        const gh_actor_motion_invocation *issued = &m->original_call;
        if (s->domain == COUNTER_ORDINARY && issued->complete &&
            gh_actor_motion_matches_enemy_call(&enemy->entry, m, issued->flags, issued->release_previous,
                                               issued->start_frame_bits))
          s->issued = *issued;
        s->manager=(gh_task_manager){.records=&s->record,.capacity=1,.count=1,.current_index=-1};
        int32_t slot=-1;
        if(gh_task_threads_create(&s->manager,&s->threads)){
            free(s->actor_prefix);free(s);return original_d140_unstarted_abort(call,enemy,frontier);
        }
        enemy->d140_invocation=s;
        call->phase=55;
        original_d140_save_prefix(s);
        if(gh_task_threads_start(s->threads,0,original_d140_task,s,0,&slot)||slot!=0){
            s->failed=s->completed=1;
            (void)gh_enemy_d140_cancel_native(enemy,frontier);
            return stop(frontier,0x20d140);
        }
    }else{
        const gh_object_view *r=&enemy->entry.resource;
        const gh_actor_motion *m = &enemy->motion.motion;
        if (s->cancelled || s->call != call || call->phase != 55 || s->enemy != enemy || s->body != body ||
            s->player != player || s->player_bytes != player->bytes || rank != s->rank ||
            s->handle != enemy->entry.handle || s->actor_size != enemy->entry.object.view.size ||
            s->actor_bytes != enemy->entry.object.view.bytes ||
            (s->issued.complete &&
             (s->issued.motion_offset != m->motion.offset ||
              s->issued.candidate_offset != m->sequence_offset || s->issued.flags != m->flags ||
              s->issued.blend_frames != m->blend_frames ||
              !gh_actor_motion_matches_enemy_call(&enemy->entry, m, s->issued.flags,
                                                  s->issued.release_previous,
                                                  s->issued.start_frame_bits))) ||
            s->body_identity.bytes != body->bytes || s->body_identity.state != body->state ||
            s->body_identity.serial != body->serial || s->body_identity.generation != body->generation ||
            s->body_identity.size != body->size || s->body_identity.index != body->index ||
            s->body_identity.group != body->group || s->body_identity.fallback != body->fallback ||
            s->resource.bytes != r->bytes || s->resource.size != r->size || s->resource.kind != r->kind ||
            s->resource.file_extent != r->file_extent ||
            s->resource.file_extent_known != r->file_extent_known ||
            s->resource.source.owner != r->source.owner ||
            s->resource.source.owner_identity != r->source.owner_identity ||
            s->resource.source.generation != r->source.generation ||
            (s->resource.source.owner &&
             gh_game_objects_validate_source(s->resource.source.owner, &s->resource.source,
                                             s->resource.bytes, s->resource.file_extent)) ||
            !(s->domain == COUNTER_R803_FRONT
                  ? r803_front_native_retake_source(&enemy->entry.initialize.model.model)
              : s->domain == COUNTER_PAID_SKILL
                  ? (gh_actor_motion_registered_em0a_resource(&enemy->motion.motion.b) &&
                     registered_interrupted_clip(&enemy->entry, &enemy->motion.motion))
              : s->domain != COUNTER_ORDINARY
                  ? arena_front_counter_clip(enemy, s->domain)
                  : ordinary_counter_model(&enemy->entry.initialize.model.model)) ||
            !gh_task_threads_manager(s->threads) ||
            (!s->completed &&
             (memcmp(s->take, body->bytes, body->size) ||
              memcmp(s->counter, &call->counter, sizeof(s->counter)) ||
              ((!s->entered || s->domain != COUNTER_ORDINARY) &&
               (memcmp(s->actor_prefix, enemy->entry.object.view.bytes, s->actor_size) ||
                memcmp(&s->paused_random, &enemy->entry.b.init->random, sizeof(s->paused_random)))))))
          return stop(frontier, 0x20d140);
    }
    if(!s->completed){
        gh_task_threads *parent=gh_task_threads_current();
        const gh_task_run_result run=parent?gh_task_threads_run_nested(parent,s->threads):
            gh_tasks_run_matching_002d52a0(&s->manager);
        if(run.status)return stop(frontier,0x20d140);
    }
    if(!s->completed){
        if(!s->suspended||!s->status)return stop(frontier,0x20d140);
        *frontier=s->frontier;return s->status;
    }
    if(s->failed)return stop(frontier,0x20d140);
    *selected=s->result;
#ifdef GH_NATIVE_STARTUP_QA
    if(*selected)trace_counter_cue_complete(enemy,call->counter.sound.model==NULL);
#endif
    const gh_actor_motion_status status=gh_enemy_d140_cancel_native(enemy,frontier);
    if(status)return status;
    call->phase=*selected?5:3;
    return GH_ACTOR_MOTION_OK;
}

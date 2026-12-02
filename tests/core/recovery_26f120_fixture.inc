/* Typed leaf fixture for the existing readable upstream 26F120 function.
 * These buffers never become a runtime save or gameplay checkpoint. */
typedef struct { unsigned calls,fail; const gh_motion_sound_request *pending; } recovery_sink;
static gh_actor_motion_status recovery_sound(void *context,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *frontier)
{
    recovery_sink *sink=context;
    C(request->actor&&request->model&&request->bank==0&&request->program==0x8c);
    if(sink->pending)C(sink->pending==request);
    sink->pending=request;
    ++sink->calls;
    if(sink->fail){--sink->fail;*frontier=0x2cbf78;return GH_ACTOR_MOTION_UNSUPPORTED;}
    *handle=17;return GH_ACTOR_MOTION_OK;
}
static void recovery_26f120_fixture(void)
{
    static const uint32_t dependencies[]={0x227,0x228,0x229,0x22a,0x22b,0x23a,0x243,0x24a,0x24b,0x20a,0x226,0x22c};
    gh_actor_model model={0};
    for(unsigned seed=0;seed<8;++seed){
        for(unsigned i=0;i<sizeof(dependencies)/sizeof(*dependencies);++i){
            uint8_t bytes[0x1980]={0},before[sizeof(bytes)];
            gh_title_player_view actor={.bytes=bytes,.size=sizeof(bytes)};
            gh_enemy_recovery_call call={0};
            recovery_sink sink={0};
            gh_game_mt random,expected;
            gh_game_mt_seed_0030f2b0(&random,seed);expected=random;
            const uint32_t counter=199,dependency=dependencies[i];
            memcpy(bytes+0x5b4,&counter,4);memcpy(bytes+0x564,&dependency,4);bytes[0x621]=9;
            memcpy(before,bytes,sizeof(bytes));
            int triggered=99;uint32_t frontier=99;
            C(!gh_enemy_recovery_0026f120(&call,&actor,NULL,NULL,NULL,NULL,&triggered,&frontier));
            C(!triggered&&!frontier&&!sink.calls&&!memcmp(before,bytes,sizeof(bytes)));
            uint32_t threshold=200;memcpy(bytes+0x5b4,&threshold,4);sink.fail=1;
            C(gh_enemy_recovery_0026f120(&call,&actor,&model,recovery_sound,&sink,&random,&triggered,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED);
            C(frontier==0x2cbf78&&sink.calls==1&&call.phase==1&&bytes[0x621]==9);
            uint32_t value;memcpy(&value,bytes+0x5b4,4);C(value==0);
            memcpy(&value,bytes+0x17cc,4);C(value==0x43160000);
            C(!memcmp(&random,&expected,sizeof(random)));
            gh_title_player_view different_actor=actor;
            C(gh_enemy_recovery_0026f120(&call,&different_actor,&model,recovery_sound,&sink,&random,&triggered,&frontier)==GH_ACTOR_MOTION_ARGUMENT);
            C(sink.calls==1&&call.phase==1);
            /* Retry keeps the same request and must not repeat prefix writes. */
            threshold=17;memcpy(bytes+0x5b4,&threshold,4);
            C(!gh_enemy_recovery_0026f120(&call,&actor,&model,recovery_sound,&sink,&random,&triggered,&frontier));
            C(triggered&&!frontier&&sink.calls==2&&!call.phase);
            memcpy(&value,bytes+0x5b4,4);C(value==17);
            uint32_t draw=0;if(i<9)C(!gh_game_mt_next_0030f348(&expected,&draw));
            C(bytes[0x621]==(i<9?(draw&1):0)&&!memcmp(&random,&expected,sizeof(random)));
            C(!gh_enemy_recovery_0026f120(&call,&actor,NULL,NULL,NULL,NULL,&triggered,&frontier));
            C(!triggered&&sink.calls==2);
        }
    }
    /* A missing RNG after successful sound must retry only the RNG tail. */
    uint8_t bytes[0x1980]={0};uint32_t value=200;memcpy(bytes+0x5b4,&value,4);
    value=0x227;memcpy(bytes+0x564,&value,4);
    gh_title_player_view actor={.bytes=bytes,.size=sizeof(bytes)};
    gh_enemy_recovery_call call={0};recovery_sink sink={0};int triggered;uint32_t frontier;
    C(gh_enemy_recovery_0026f120(&call,&actor,&model,recovery_sound,&sink,NULL,&triggered,&frontier)==GH_ACTOR_MOTION_UNSUPPORTED);
    C(frontier==0x31cfe0&&call.phase==2&&sink.calls==1);
    gh_game_mt random;gh_game_mt_seed_0030f2b0(&random,77);
    C(!gh_enemy_recovery_0026f120(&call,&actor,&model,recovery_sound,&sink,&random,&triggered,&frontier));
    C(triggered&&sink.calls==1);
    /* Signed negative counters are below the threshold; no callback required. */
    value=0xffffffffu;memcpy(bytes+0x5b4,&value,4);
    C(!gh_enemy_recovery_0026f120(&call,&actor,NULL,NULL,NULL,NULL,&triggered,&frontier));
    C(!triggered&&sink.calls==1);
    actor.size=0x17cf;memcpy(bytes+0x5b4,&value,4);
    uint8_t before[sizeof(bytes)];memcpy(before,bytes,sizeof(bytes));
    C(gh_enemy_recovery_0026f120(&call,&actor,&model,recovery_sound,&sink,&random,&triggered,&frontier)==GH_ACTOR_MOTION_ARGUMENT);
    C(!memcmp(before,bytes,sizeof(bytes)));
}

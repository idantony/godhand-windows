#include "game_object_sound.h"
#include "game_enemy_counter_timer.h"
#include "game_camera.h"
#include "game_camera_projection.h"
#include "game_enemy_ems.h"
#include "game_enemy_finalize.h"
#include "game_enemy_solids.h"
#include "game_enemy_motion.h"
#include "game_enemy_entry.h"
#include "game_enemy_guard_motion.h"
#include "game_esp14.h"
#include "game_esp_trail_draw.h"
#include "game_effects_trans.h"
#include "game_player_square_frame.h"
#include "game_player_idle_input.h"
#include "game_actor_motion_ik.h"
#include "game_actor_motion_arena_boss.h"
#include "game_effects_frame.h"
#include "game_enemy_retire.h"
#include "game_object_live_trans.h"
#include "game_enemy_damage.h"
#include "game_enemy_move.h"
#include "game_enemy_request.h"
#include "native_input.h"
#include "game_om303.h"
#include "game_om_factory.h"
#include "game_om307.h"
#include "game_hitarea_internal.h"
#include "game_om_initialize.h"
#include "id_layout_rotation.h"
#include "game_effect_create.h"
#include "r100_live_tasks.h"
#include "game_effect_release.h"
#include "game_player_attack_hitarea.h"
#include "game_player_frame.h"
#include "game_actor_sequence.h"
#include "game_actor_attached_sound.h"
#include "game_player_abort.h"
#include "audio_startup.h"
#include "sound_control.h"
#include "se_voice.h"
#include "game_player_init_tail.h"
#include "game_player_child_tail.h"
#include "game_player_targets.h"
#include "game_hitarea_frame.h"
#include "game_enemy_row2.h"
#include "game_enemy_manager.h"
#include "game_camera_envelope.h"
#include "game_camera_projection.h"
#include "display_state.h"
#include "actor_world_queue.h"
#include "frame_state.h"
#include "screen_fade.h"
#include "game_world_light.h"
#include "game_ray_static.h"
#include "disc.h"
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(expr) do { if (!(expr)) { fprintf(stderr,"line %d: %s\n",__LINE__,#expr); return 1; } } while (0)

static uint8_t *load(gh_disc *disc,const char *path,size_t *size)
{
    size_t index;
    gh_disc_entry file;
    if (gh_disc_find(disc,path,&index) || gh_disc_entry_at(disc,index,&file)) return NULL;
    uint8_t *data=malloc((size_t)file.size);
    if (!data || gh_disc_read(disc,index,0,data,(size_t)file.size)) {free(data);return NULL;}
    *size=(size_t)file.size;
    return data;
}

static uint32_t word(const uint8_t *bytes)
{
    uint32_t value;
    memcpy(&value,bytes,4);
    return value;
}

#include "registered_unarmed_take_fixture.inc"

/* Pause the genuine old-sequence release, rather than claiming an effect was
 * freed. The raw-input replay separately runs the complete motion service. */
static gh_actor_motion_status paused_rear_release(void *context,
    const gh_title_player_view *actor,int32_t kind,uint32_t mode,uint32_t *pc)
{
    unsigned *calls=context;
    CHECK(actor&&actor->bytes&&kind==321&&mode==2);
    ++*calls;
    *pc=0x306200;
    return GH_ACTOR_MOTION_UNSUPPORTED;
}

/* Real registered EM14/15 owners; pause the original old-SEQ release so
 * candidate row, mirror and retry can be inspected without fabricating IO. */
static int registered_linked_turn(gh_enemy_ems *owner,gh_game_init_state *init,
    const uint8_t *elf,size_t elf_size,unsigned stamp,unsigned response)
{
    gh_game_title_player *actor=NULL;uint32_t handle;gh_enemy_ems_live live={0};
    CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
        !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint8_t *p=actor->view.bytes;
    const gh_actor_motion saved_motion=*motion;
    const gh_object_view saved_resource=enemy->entry.resource;
    const uint8_t published=enemy->entry.published;
    uint8_t saved[0x1980];CHECK(actor->view.size>=sizeof(saved));memcpy(saved,p,sizeof(saved));
    gh_game_title_player player={0};uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};
    CHECK(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view));
    for(unsigned trial=0;trial<8;++trial){
        *motion=saved_motion;memcpy(p,saved,sizeof(saved));
        enemy->entry.resource=saved_resource;enemy->entry.published=published;
        memcpy(p+0x2f4,&(uint32_t){response?0x6500:0x4200},4);
        p[0x17c3]=trial==1?255:0;
        memcpy(p+0x570,&(uint16_t){321},2);memcpy(p+0x574,&(uint32_t){2},4);
        unsigned calls=0;motion->sequence_valid=0;
        motion->b.effect=paused_rear_release;motion->b.context=&calls;
        if(trial==2)enemy->entry.published=0;
        if(trial==3)motion->b.resource++;
        if(trial==4)enemy->entry.resource.file_extent=0x1bf;
        if(trial==5)motion->b.resource_bytes--;
        if(trial==6)p[0x2f7]=1;
        if(trial==7)enemy->entry.resource.kind=0x202;
        gh_enemy202_move move={.stage=10,.pending_ai_pc=response?0x2311a8:0x230f20};
        gh_game_mt before=init->random;
        CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size));
        if(trial>=2)CHECK(!calls&&!move.substate67_motion.active);
        else{
            const gh_actor_motion_call *call=&move.substate67_motion;
            if(move.frontier!=0x306200||calls!=1)fprintf(stderr,
                "linked stamp%u trial%u pc%08X calls%u stage%u resource%zu/%zu motion%zu registered%d\n",
                stamp,trial,move.frontier,calls,move.substate67_stage,
                saved_resource.size,saved_resource.file_extent,motion->b.resource_bytes,
                gh_enemy_entry_model_is_registered(motion->b.model));
            CHECK(move.frontier==0x306200&&calls==1&&call->active&&!call->complete&&
                call->motion_offset==word(saved_resource.bytes+(response?0x1c0:0x1b8))&&
                call->candidate_offset==word(saved_resource.bytes+(response?0x1c4:0x1bc))&&
                call->start_frame_bits==0&&call->blend_frames==(response?10u:5u)&&
                call->flags==(trial==1?2:0)&&call->release_previous==1);
            CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&
                move.frontier==0x306200&&calls==2&&!call->complete);
        }
        CHECK(!memcmp(&before,&init->random,sizeof(before)));
    }
    *motion=saved_motion;memcpy(p,saved,sizeof(saved));
    enemy->entry.resource=saved_resource;enemy->entry.published=published;
    printf("PASS registered EM%X linked %s, mirror NZ, exact blend%u/release retry, six owner/resource/variant guards\n",
        word(p+0x564),response?"response 1C0/1C4":"turn 1B8/1BC",response?10:5);
    return 0;
}

#include "linked_voice_test.inc"
#include "linked_sequence_capture.inc"
#include "r103_registered_voice_fixture.inc"

/* Submit original PCM to a muted native output. The real replay separately
 * checks the caller's original MT stream; this selects all authored variants. */
static int registered_linked_voice(gh_enemy_ems *owner,gh_game_init_state *init,gh_disc *disc,unsigned stamp)
{
    gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle;
    CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
        !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;gh_actor_motion *motion=&enemy->motion.motion;
    gh_actor_model *model=motion->b.model;uint8_t *p=actor->view.bytes;
    gh_actor_motion saved_motion=*motion;uint8_t saved[0x1980];memcpy(saved,p,sizeof(saved));
    memcpy(p+0x2f4,&(uint32_t){0x6500},4);memcpy(p+0x570,&(uint16_t){0xffff},2);
    motion->sequence_valid=0;gh_actor_motion_call call={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&motion->b,
        word(enemy->entry.resource.bytes+0x1c0),word(enemy->entry.resource.bytes+0x1c4),0,10,0,1));
    CHECK(!gh_actor_motion_call_step_002a8578(&call)&&call.complete);
    gh_audio_registry *registry=NULL;gh_audio_output *output=NULL;int32_t native;
    CHECK(!gh_audio_registry_create(&registry)&&!gh_audio_startup_load(registry,disc)&&
        !gh_audio_output_create(&output,&native)&&!gh_audio_output_set_gain(output,0));
    size_t bytes;void *data=load(disc,"se/em14.ses",&bytes);gh_audio_token token;
    CHECK(data&&!gh_audio_commit_se_with_external_index(registry,1,data,bytes,disc,&token)&&
        gh_audio_token_complete(registry,token));free(data);
    gh_se_mix mix;CHECK(!gh_se_mix_boot_defaults_002c9e78(&mix,0,GH_SE_DSP_NATIVE_LINEAR_REFERENCE));
    for(unsigned selection=0;selection<3;++selection){
        gh_se_voice_engine *voices=NULL;uint32_t voice=0;
        CHECK(!gh_se_voice_create(registry,output,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
        linked_voice_random random={.selection=selection};
        linked_voice_environment environment={0};
        /* A failed owner check retains the already drawn descriptor. */
        enemy->entry.published=0;
        CHECK(gh_se_voice_request_attached(voices,enemy,&voice,model,-1,1,0,0,0,
            linked_voice_probe,&environment,linked_voice_draw,&random,&voice)==GH_VOICE_UNSUPPORTED&&
            gh_se_voice_frontier(voices)==0x2cbf78&&random.calls==1&&!voice);
        enemy->entry.published=1;
        CHECK(!gh_se_voice_request_attached(voices,enemy,&voice,model,-1,1,0,0,0,
            linked_voice_probe,&environment,linked_voice_draw,&random,&voice)&&voice&&random.calls==1);
        gh_se_voice_info info;
        CHECK(!gh_se_voice_query(voices,voice,&info)&&info.pending&&!info.native_voice&&
            info.program==(int)selection&&info.sample_slot==selection&&info.rate==11025&&
            !info.pitch_q12); /* authored range is selected by the later SDK update */
        const gh_voice_status updated=gh_se_voice_update(voices);
        if(updated)fprintf(stderr,"linked voice stamp%u variation%u update%d frontier%08X\n",
            stamp,selection,updated,gh_se_voice_frontier(voices));
        CHECK(!updated&&!gh_se_voice_query(voices,voice,&info)&&
            !info.pending&&info.native_voice&&info.frames&&info.pitch_q12&&random.calls==1);
        CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
        gh_se_voice_destroy(voices);
    }
    *motion=saved_motion;memcpy(p,saved,sizeof(saved));
    memcpy(p+0x2f4,&(uint32_t){0x00014200},4);memcpy(p+0x570,&(uint16_t){0xffff},2);
    motion->sequence_valid=0;call=(gh_actor_motion_call){0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&call,motion,&motion->b,
        word(enemy->entry.resource.bytes+0x1b8),word(enemy->entry.resource.bytes+0x1bc),0,5,0,1)&&
        !gh_actor_motion_call_step_002a8578(&call)&&call.complete);
    linked_sequence_capture observed={0};
    motion->b.sound=pause_linked_sequence;motion->b.sound_context=&observed;
    for(unsigned frame=0;frame<100&&!observed.request;++frame){
        int ended;uint32_t pc;
        const gh_actor_motion_status stepped=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        CHECK(!stepped||(stepped==GH_ACTOR_MOTION_UNSUPPORTED&&observed.request&&pc==0x2cba48));
    }
    const gh_motion_sound_request *request=observed.request;
    CHECK(request==&motion->pending_sound&&request->program==0x70&&request->bank==0);
    gh_se_voice_engine *voices=NULL;uint32_t voice=0;linked_voice_environment environment={0};
    CHECK(!gh_se_voice_create(registry,output,&mix,&voices)&&!gh_se_voice_bind_pitch_reference(voices,disc));
    gh_motion_sound_request forged=*request;forged.sequence_record[0]^=1;
    CHECK(gh_se_voice_request_attached_sequence(voices,enemy,&voice,model,-1,0,0x70,0,0,
        linked_voice_probe,&environment,NULL,NULL,&voice,&forged)&&!voice&&!model->sound_borrowers);
    CHECK(!gh_se_voice_request_attached_sequence(voices,enemy,&voice,model,-1,0,0x70,0,0,
        linked_voice_probe,&environment,NULL,NULL,&voice,request)&&voice);
    memcpy(p+0x2f4,&(uint32_t){0},4); /* queued source survives a later decision */
    CHECK(!gh_se_voice_update(voices));
    gh_se_voice_info info;CHECK(!gh_se_voice_query(voices,voice,&info)&&
        info.program==0x70&&!info.pending&&info.native_voice&&info.frames);
    observed.accepted_handle=voice;observed.request=NULL;
    memcpy(p+0x2f4,&(uint32_t){0x00014200},4);
    for(unsigned frame=0;frame<100&&!observed.request;++frame){
        int ended;uint32_t pc;
        const gh_actor_motion_status stepped=gh_actor_motion_step_00157c18(motion,
            *enemy->b.canonical_rate,GH_STATIC_BINARY32_REFERENCE,&ended,&pc);
        CHECK(!stepped||(stepped==GH_ACTOR_MOTION_UNSUPPORTED&&observed.request&&pc==0x2cba48));
    }
    request=observed.request;
    CHECK(request==&motion->pending_sound&&request->program==6&&request->bank==1);
    uint32_t local_voice=0;
    CHECK(!gh_se_voice_request_attached_sequence(voices,enemy,&local_voice,model,-1,1,6,0,0,
        linked_voice_probe,&environment,NULL,NULL,&local_voice,request)&&local_voice);
    CHECK(!gh_se_voice_update(voices)&&!gh_se_voice_query(voices,local_voice,&info)&&
        info.program==6&&info.sample_slot==5&&!info.pending&&info.native_voice&&info.frames);
    observed.accepted_local=local_voice;observed.request=NULL;
    int ended;uint32_t effect_pc;
    CHECK(!gh_actor_motion_step_00157c18(motion,*enemy->b.canonical_rate,
        GH_STATIC_BINARY32_REFERENCE,&ended,&effect_pc));
    /* Isolate the queue consumer using the actual bound authored record.
     * The CPU recording separately produces this queue at tick16857. */
    const uint8_t *seq=enemy->entry.resource.bytes+motion->sequence_offset;
    const uint8_t *authored=seq+(seq[0x14]|(unsigned)seq[0x15]<<8);
    memcpy(p+0x3ae,&(uint16_t){1},2);
    p[0x3b0]=authored[7];p[0x3b1]=authored[8];memcpy(p+0x3b4,authored,4);
    p[0x3b8]=authored[9];p[0x3b9]=authored[10];
    CHECK((p[0x3ae]|p[0x3af])==1&&p[0x3b0]==0x58&&p[0x3b1]==2&&
        word(p+0x3b4)==UINT32_MAX&&!p[0x3b8]&&p[0x3b9]==1);
    gh_enemy202_move effect={.enemy=enemy,.pending_ai_pc=0x230f20,
        .runtime={&enemy->entry,&enemy->b,&enemy->nodes,&enemy->hitareas,motion,&enemy->timers}};
    const gh_game_mt before_effect=init->random;
    const size_t actual_sequence=motion->sequence_offset;
    for(unsigned fault=0;fault<3;++fault){
        if(fault==0)p[0x3b1]=3;
        if(fault==1)motion->sequence_offset++;
        if(fault==2)enemy->entry.published=0;
        CHECK(gh_enemy_sequence_effects_0014fb48(&effect)&&effect.frontier==0x14fb48&&
            !effect.death_effect_create.active&&!memcmp(&before_effect,&init->random,sizeof(before_effect)));
        p[0x3b1]=2;motion->sequence_offset=actual_sequence;enemy->entry.published=1;
    }
    /* With exact queue/source/owner proof, the next boundary is the explicitly
     * unavailable effect storage, not fabricated particle creation. */
    CHECK(gh_enemy_sequence_effects_0014fb48(&effect)&&effect.frontier==0x306528&&
        !effect.death_effect_create.active&&!memcmp(&before_effect,&init->random,sizeof(before_effect)));
    CHECK(!gh_se_voice_abort_attached_owner(voices,enemy)&&!model->sound_borrowers);
    gh_se_voice_destroy(voices);
    gh_audio_output_destroy(output);gh_audio_registry_destroy(registry);
    *motion=saved_motion;memcpy(p,saved,sizeof(saved));
    if(stamp==1)CHECK(!registered_em15_combo_voice(enemy,disc));
    printf("PASS real EM%X linked response EM14.SES variants0/1/2 muted PCM; failed owner retry consumes one draw\n",word(p+0x564));
    puts("PASS actual linked-turn SEQ CORE70 muted PCM, forged record rejected, queued origin survives next decision");
    puts("PASS actual linked-turn SEQ58:02 queue, wrong queue/source/owner rejected before MT; valid proof reaches effect storage boundary");
    return 0;
}

static int registered_boss_rear(gh_enemy_ems *owner,gh_game_init_state *init,
    gh_boot_work *work,const uint8_t *elf,size_t elf_size,unsigned stamp)
{
    gh_game_title_player *actor=NULL;
    uint32_t handle;
    gh_enemy_ems_live live={0};
    CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
        !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;
    gh_actor_motion *motion=&enemy->motion.motion;
    uint8_t *p=actor->view.bytes;
    CHECK(gh_enemy_entry_model_is_registered(motion->b.model)&&
        word(p+0x564)==0x214+stamp);
    gh_game_title_player player={0};
    uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};
    CHECK(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player.view));
    const gh_actor_motion saved_motion=*motion;
    uint8_t saved[0x1980];CHECK(actor->view.size>=sizeof(saved));
    memcpy(saved,p,sizeof(saved));
    const int published=enemy->entry.published;
    const gh_object_view saved_resource=enemy->entry.resource;
    gh_actor_model forged_model=*motion->b.model;
    /* 24D394 selects the same pair on both dependencies. The opening
     * release can suspend after the seek draw. Check both offsets and
     * mirrors with the registered model and unchanged random stream. */
    const gh_game_mt initial=init->random;
    for(unsigned trial=0;trial<4;++trial){
        *motion=saved_motion;memcpy(p,saved,sizeof(saved));
        memcpy(p+0x2f4,&(uint32_t){0x20001},4);p[0x17c3]=(uint8_t)(trial&1u);
        memcpy(p+0x548,&(uint32_t){584u<<16|621},4);
        memcpy(p+0x17ac,&(uint32_t){590},4);memcpy(p+0x17b4,&(uint32_t){6},4);
        memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
        memcpy(p+0x570,&(uint16_t){321},2);memcpy(p+0x574,&(uint32_t){2},4);
        unsigned calls=0,seed;gh_game_mt expected;
        motion->sequence_valid=0;motion->b.effect=paused_rear_release;motion->b.context=&calls;
        for(seed=1;seed<4096;seed++){
            uint32_t draw;
            gh_game_mt_seed_0030f2b0(&expected,seed);
            CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
            if(!!(draw&3u)==(trial>=2))break;
        }
        CHECK(seed<4096);gh_game_mt_seed_0030f2b0(&init->random,seed);
        gh_enemy202_move move={.stage=8,.pending_ai_pc=0x24c3c8,.state1_phase=6};
        const uint32_t start=trial>=2?0x41200000u:0;
        const unsigned flags=p[0x17c3]?0x42:0x40;
        const size_t mot=word(saved_resource.bytes+0x1268),seq=word(saved_resource.bytes+0x126c);
        for(unsigned retry=0;retry<2;retry++){
            CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size));
            const gh_actor_motion_call *call=&move.substate67_motion;
            if(move.frontier!=0x306200)fprintf(stderr,"square rear stamp%u seed%u pc%08X phase%u count%u\n",
                stamp,seed,move.frontier,move.state1_phase,calls);
            CHECK(move.frontier==0x306200&&calls==retry+1&&call->active&&!call->complete&&
                call->motion_offset==mot&&call->candidate_offset==seq&&call->start_frame_bits==start&&
                word(p+0x608)==start&&call->blend_frames==2&&call->flags==flags&&call->release_previous&&
                !memcmp(&expected,&init->random,sizeof(expected)));
        }
        CHECK(gh_actor_motion_seek_start_for_motion(&motion->b,mot,seq,start,2,flags));
        CHECK(!gh_actor_motion_seek_start_for_motion(&motion->b,mot,seq+4,start,2,flags));
        CHECK(!gh_actor_motion_seek_start_for_motion(&motion->b,mot,seq,start^0x41200000u,2,flags));
        p[0x17ac]^=1;
        CHECK(!gh_actor_motion_seek_start_for_motion(&motion->b,mot,seq,start,2,flags));
    }
    init->random=initial;
    /* Trial 0..5 retain the original variant-one cases. Trial 6..8 seek
     * the same authored row at frame five; later variant-zero trials reject
     * forged bindings before any old-sequence release. */
    for(unsigned trial=0;trial<13;++trial){
        *motion=saved_motion;memcpy(p,saved,sizeof(saved));
        enemy->entry.resource=saved_resource;enemy->entry.published=published;
        const int seek=trial>=6;
        memcpy(p+0x2f4,&(uint32_t){0x01000a00},4);
        p[0x17c3]=(trial==1||trial==8)?255:1;
        if(seek)p[0x2f7]=0;
        memcpy(p+0x570,&(uint16_t){321},2);
        memcpy(p+0x574,&(uint32_t){2},4);
        unsigned calls=0;
        motion->sequence_valid=0;
        motion->b.effect=paused_rear_release;motion->b.context=&calls;
        if(trial==2)enemy->entry.published=0;
        if(trial==3)motion->b.resource++;
        if(trial==4)p[0x2f7]=2;
        if(trial==5||trial==6)p[0x17c3]=0;
        if(trial==9)motion->b.model=&forged_model;
        if(trial==10)enemy->entry.resource.file_extent=0xf3;
        if(trial==11)motion->b.resource_bytes--;
        if(trial==12)enemy->entry.resource.kind=0x202;
        gh_enemy202_move move={.stage=10,.pending_ai_pc=0x214de0};
        gh_game_mt before=init->random;
        CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size));
        if(trial==2||trial>=9){CHECK(!calls&&!move.substate67_motion.active);}
        else if(trial==3){CHECK(move.frontier==0x2151e4&&!calls);}
        else if(trial==4){CHECK(move.frontier==0x214de0&&!calls);}
        else{
            gh_actor_motion_call *call=&move.substate67_motion;
            if(move.frontier!=0x306200||calls!=1)fprintf(stderr,
                "rear stamp%u trial%u pc%08x calls%u active%u flags%X row%zx/%zx bound%u complete%u step%u seqstage%u\n",
                stamp,trial,move.frontier,calls,call->active,call->flags,call->motion_offset,
                call->candidate_offset,motion->bound,motion->complete,motion->step_stage,motion->sequence_stage);
            CHECK(move.frontier==0x306200&&calls==1&&call->active&&!call->complete&&
                call->motion_offset==word(enemy->entry.resource.bytes+0xec)&&
                call->candidate_offset==word(enemy->entry.resource.bytes+0xf0)&&
                call->start_frame_bits==(seek?0x40a00000u:0)&&call->blend_frames==3&&
                call->flags==((trial==5||trial==6)?0x40u:0x42u)&&call->release_previous==1&&
                word(p+0x600)==(seek?0:0x40a00000u));
            if(seek)CHECK(word(p+0x54c)==0x41700000u);
            CHECK(gh_actor_motion_seek_start_for_motion(&motion->b,call->motion_offset,
                call->candidate_offset,call->start_frame_bits,call->blend_frames,call->flags)==seek);
            CHECK(!memcmp(&before,&init->random,sizeof(before)));
            CHECK(gh_enemy202_move_00208be0(&move,enemy,&player.view,elf,elf_size)&&
                move.frontier==0x306200&&calls==2&&!call->complete&&
                !memcmp(&before,&init->random,sizeof(before)));
        }
        CHECK(!memcmp(&before,&init->random,sizeof(before)));
        enemy->entry.published=published;
    }
    *motion=saved_motion;memcpy(p,saved,sizeof(saved));
    enemy->entry.resource=saved_resource;enemy->entry.published=published;
    printf("PASS registered boss%u EC/F0 %08x/%08x variant0 frame5/cooldown15, variant1 mirror0/1/NZ release retry and owner/resource/variant2 guards\n",
        stamp,word(enemy->entry.resource.bytes+0xec),word(enemy->entry.resource.bytes+0xf0));
    (void)work;
    return 0;
}

/* Real EMS/model owners with an explicit post-Take continuation. No claim
 * that manually prepared contact fields are a physical collision producer. */
static int balcony_strike_ledger(gh_enemy_ems *owner,gh_game_init_state *init,gh_game_title_player *actor)
{
    gh_enemy_ems_live live={0};uint32_t handle;
    CHECK(!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;uint8_t *p=actor->view.bytes;
    gh_hitarea_object *body=&enemy->hitareas.units[0];
    CHECK(body->size>=0x64&&body->state==init&&actor->view.size>=0x1980);
    uint8_t saved[0x1980],saved_body[0x64],heat=init->heat[0x10];
    memcpy(saved,p,sizeof(saved));memcpy(saved_body,body->bytes,sizeof(saved_body));
    gh_title_player_view *last=init->hitarea_native->last_hit_actors[body->index];
    uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};
    CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
    memcpy(raw+0x2fe,&(uint16_t){0x100},2);
    init->heat[0x10]=0;
    /* The two deferred slots retain MD0 and use the original EC/F0
     * pair. A valid stamp alone cannot authorize a different SEQ. */
    const gh_actor_motion_bindings *b=&enemy->motion.motion.b;
    CHECK(b->model==live.model&&b->resource&&b->resource_bytes>0xf4);
    const uint32_t mtb=word(b->resource+0xec),seq=word(b->resource+0xf0);
    memcpy(p+0x2f4,&(uint32_t){0x0a00},4);
    for(unsigned mirror=0;mirror<2;mirror++){
        p[0x17c3]=(uint8_t)mirror;
        const uint16_t flags=0x40u+2*mirror;
        CHECK(gh_actor_motion_parameters_supported(b,mtb,seq,0x40a00000,3,flags));
        CHECK(!gh_actor_motion_parameters_supported(b,mtb,seq+4,0x40a00000,3,flags));
        CHECK(!gh_actor_motion_parameters_supported(b,mtb,seq,0x40a00000,3,flags^2));
    }
    /* 21F658 retains a short MOT and one of its two SEQs. Mirrors
     * must not admit the next short attack's track or 6B8/6BC. */
    CHECK(b->resource_bytes>=0x6c4);
    memcpy(p+0x2f4,&(uint32_t){0x1500},4);
    p[0x17c3]=1;
    static const uint16_t rows[]={0x12c,0x144,0x150,0x18c,0x19c,0x1ac,0x21c};
    for(unsigned i=0;i<sizeof(rows)/sizeof(*rows);i++){
        const uint8_t *row=b->resource+rows[i];
        for(unsigned v=4;v<=8;v+=4){
            CHECK(gh_actor_motion_parameters_supported(b,word(row),word(row+v),0,10,2));
            CHECK(!gh_actor_motion_parameters_supported(b,word(row),word(b->resource+rows[i?0:1]+v),0,10,2));
        }
    }
    const uint32_t long_clip=word(b->resource+0x6b8);
    CHECK(gh_actor_motion_parameters_supported(b,long_clip,word(b->resource+0x6c0),0,10,2));
    CHECK(!gh_actor_motion_parameters_supported(b,long_clip,word(b->resource+0x6bc),0,10,2));
    memcpy(p+0x2f4,&(uint32_t){0x101},4);
    CHECK(gh_actor_motion_parameters_supported(b,word(b->resource+0x2e0),word(b->resource+0x2e4),0,2,2));
    CHECK(!gh_actor_motion_parameters_supported(b,word(b->resource+0x2e0),word(b->resource+0x2ec),0,2,2));
    memcpy(p+0x2f4,&(uint32_t){0x4b00},4);
    CHECK(gh_actor_motion_parameters_supported(b,word(b->resource+0x50c),word(b->resource+0x514),0,10,2));
    CHECK(!gh_actor_motion_parameters_supported(b,word(b->resource+0x50c),word(b->resource+0x148),0,10,2));
    memcpy(p+0x2f4,&(uint32_t){0x701},4);
    CHECK(gh_actor_motion_parameters_supported(b,word(b->resource+0x5e8),word(b->resource+0x5ec),0,5,2));
    CHECK(!gh_actor_motion_parameters_supported(b,word(b->resource+0x5e0),word(b->resource+0x5e4),0,5,2));
    memcpy(p,saved,sizeof(saved));
    gh_effect_create_call marker={0};
    CHECK(gh_effect_create_registered_card_stun_part4_00306900(&marker,&player,live.model)&&!marker.active);
    CHECK(!gh_effect_create_registered_card_stun_part4_00306900(&marker,&actor->view,live.model)&&
        marker.active&&marker.configuration_part4_stun&&marker.configuration_model==live.model&&
        !marker.request.bank&&marker.request.index==4&&marker.request.mode==3&&marker.request.selector==-1);
    static const uint32_t powers[]={3,4,6,12};
    for(unsigned i=0;i<4;i++){
        const uint32_t power=powers[i];
        init->hitarea_native->last_hit_actors[body->index]=&player;
        memcpy(body->bytes+0x40,&(uint32_t){0},4);
        memcpy(body->bytes+0x44,&(uint16_t){power>=6?10:0x64},2);
        memcpy(body->bytes+0x46,&(uint16_t){power==12?0x12:7},2);
        memcpy(body->bytes+0x4c,&power,4);
        memcpy(body->bytes+0x60,&(uint32_t){3},4);
        memcpy(p+0x548,&(uint16_t){322},2);memcpy(p+0x54a,&(uint16_t){322-power},2);
        memcpy(p+0x17ac,&(uint32_t){322},4);memcpy(p+0x17b4,&power,4);
        CHECK(gh_enemy_balcony_strike_post(enemy,&player));
        if(power==4){
            /* The second Square interrupts 21A538 at rank three. Pause
             * on 7C to separate the refund and timer from the last draw. */
            const gh_game_mt saved_random=init->random;
            gh_actor_motion *m=&enemy->motion.motion;
            const gh_actor_motion_bindings binding=m->b;
            linked_sequence_capture sound={0};
            m->b.sound=pause_linked_sequence;m->b.sound_context=&sound;
            memcpy(p+0x2f4,&(uint32_t){0x11500},4);
            memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
            memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
            memcpy(p+0x3ac,&(uint16_t){0},2);
            memcpy(p+0x760,&(float){1},4);memcpy(p+0x5a8,&(float){1},4);
            memset(p+0x1740,0,4);memset(p+0x17cc,0,4);
            p[0x17b9]=p[0x17ba]=p[0x17bc]=p[0x17bd]=2;
            p[0x17bb]=1;p[0x17bf]=3;p[0x17c1]=0;
            uint32_t pc=0,probe,threshold,retry,delay,reset;
            gh_game_mt expected;
            for(unsigned seed=1;;seed++){
                CHECK(seed<1024);
                gh_game_mt_seed_0030f2b0(&init->random,seed);
                expected=init->random;
                CHECK(!gh_game_mt_next_0030f348(&expected,&probe)&&
                    !gh_game_mt_next_0030f348(&expected,&threshold)&&
                    !gh_game_mt_next_0030f348(&expected,&retry));
                if((probe&15)!=3&&(threshold&3)==1&&!(retry&3))break;
            }
            CHECK(!gh_enemy_counter_delay_00274238(GH_COUNTER_TIMER_EM27,3,&expected,&delay,&pc));
            gh_enemy202_hit_call hit={.phase=3,.effect=7};
            const int paused=gh_enemy202_hit_0020a178(&hit,enemy,&player,3,&pc);
            if(pc!=0x2cba48)fprintf(stderr,"balcony counter pc%X phase%u state%X rng%u expected%u\n",
                pc,hit.phase,word(p+0x2f4),init->random.index,expected.index);
            CHECK(paused&&pc==0x2cba48&&sound.request&&!sound.request->bank&&sound.request->program==0x7c&&
                word(p+0x2f4)==0x01006900&&(word(p+0x548)>>16)==322&&word(p+0x173c)==delay&&
                p[0x17bf]==4&&!memcmp(&expected,&init->random,sizeof(expected)));
            sound.accepted_program=0x7c;sound.accepted_voice=1;
            CHECK(!gh_game_mt_next_0030f348(&expected,&reset));
            CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,3,&pc)&&hit.phase==5&&!pc&&
                p[0x17bf]==reset%3&&word(p+0x17c4)==UINT32_MAX&&
                (word(p+0x548)>>16)==322&&!memcmp(&expected,&init->random,sizeof(expected)));
            CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,3,&pc)&&
                !memcmp(&expected,&init->random,sizeof(expected)));
            init->random=saved_random;m->b=binding;
            memcpy(p,saved,sizeof(saved));memcpy(p+0x548,&(uint16_t){322},2);
            memcpy(p+0x54a,&(uint16_t){322-power},2);
            memcpy(p+0x17ac,&(uint32_t){322},4);memcpy(p+0x17b4,&power,4);
        }
        --p[0x17ac];CHECK(!gh_enemy_balcony_strike_post(enemy,&player));++p[0x17ac];
        ++body->bytes[0x44];CHECK(!gh_enemy_balcony_strike_post(enemy,&player));--body->bytes[0x44];
        init->hitarea_native->last_hit_actors[body->index]=&actor->view;
        CHECK(!gh_enemy_balcony_strike_post(enemy,&player));
    }
    init->hitarea_native->last_hit_actors[body->index]=last;init->heat[0x10]=heat;
    memcpy(p,saved,sizeof(saved));memcpy(body->bytes,saved_body,sizeof(saved_body));
    return 0;
}

static int registered_boss_square_counter(gh_enemy_ems *owner,gh_game_init_state *init,
    const uint8_t *elf,size_t elf_size,unsigned stamp)
{
    (void)elf;(void)elf_size;
    gh_game_title_player *actor=NULL;
    gh_enemy_ems_live live={0};uint32_t handle;
    CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
        !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;
    uint8_t *p=actor->view.bytes;
    gh_hitarea_object *body=&enemy->hitareas.units[0];
    CHECK(body->size>=0x64&&body->state==init);
    uint8_t saved[0x1980],saved_body[0x64];
    memcpy(saved,p,sizeof(saved));memcpy(saved_body,body->bytes,sizeof(saved_body));
    const gh_game_mt saved_random=init->random;
    const uint8_t saved_heat=init->heat[0x10];
    gh_title_player_view *last=init->hitarea_native->last_hit_actors[body->index];
    uint8_t player_bytes[GH_TITLE_PLAYER_BYTES]={0};gh_title_player_view player={0};
    CHECK(!gh_title_player_construct_00107e40(player_bytes,sizeof(player_bytes),&player));
    memcpy(player.bytes+0x2fe,&(uint16_t){0x100},2);
    init->hitarea_native->last_hit_actors[body->index]=&player;
    unsigned counters=0,declines=0;
    uint8_t ready[0x1980];
    /* The low five bits of the first word are 5 and 3 respectively:
     * the first reaches D140, the second takes the earlier counter. */
    const unsigned rank = 2, seeds[] = {1, 5};
    for (unsigned sample = 0; sample < sizeof(seeds) / sizeof(seeds[0]); ++sample) {
      const unsigned seed = seeds[sample];
      memcpy(p, saved, sizeof(saved));
      memcpy(p + 0x2f4, &(uint32_t){0x00014b00}, 4);
      memcpy(p + 0x548, &(uint16_t){621}, 2);
      memcpy(p + 0x54a, &(uint16_t){438}, 2);
      memcpy(p + 0x17ac, &(uint32_t){441}, 4);
      memcpy(p + 0x16d0, &(uint32_t){0x04200002}, 4);
      memcpy(p + 0x16d4, &(uint32_t){0x08001400}, 4);
      memcpy(p + 0x3ac, &(uint16_t){0}, 2);
      p[0x17bd] = 1;
      p[0x17bc] = 0;
      p[0x17ba] = 2;
      p[0x17b9] = 1;
      p[0x17bb] = 1;
      p[0x17bf] = p[0x17c1] = 0;
      memcpy(p + 0x760, &(float){1}, 4);
      memcpy(p + 0x5a8, &(float){1}, 4);
      memcpy(p + 0x17cc, &(float){0}, 4);
      memcpy(p + 0x1740, &(float){0}, 4);
      memcpy(body->bytes + 0x46, &(uint16_t){7}, 2);
      memcpy(body->bytes + 0x4c, &(uint32_t){3}, 4);
      memcpy(body->bytes + 0x40, &(uint32_t){0}, 4);
      memcpy(body->bytes + 0x44, &(uint16_t){100}, 2);
      memcpy(body->bytes + 0x60, &(uint32_t){3}, 4);
      init->heat[0x10] = 0;
      gh_game_mt_seed_0030f2b0(&init->random, seed);
      gh_game_mt expected = init->random;
      uint32_t draw;
      CHECK(!gh_game_mt_next_0030f348(&expected, &draw));
      const int counter = (draw & 31u) == 3;
      if (!counter)
        CHECK(!gh_game_mt_next_0030f348(&expected, &draw)); /* existingD140 */
      memcpy(ready, p, sizeof(ready));
      gh_enemy202_hit_call call = {.phase = 3, .effect = 7};
      uint32_t pc = 0;
      const gh_actor_motion_status result = gh_enemy202_hit_0020a178(&call, enemy, &player, rank, &pc);
      if (result || pc || call.phase != 5)
        fprintf(stderr, "bossSquare stamp%u rank%u seed%u result%d pc%08x phase%u selector%u model%d\n",
                stamp, rank, seed, result, pc, call.phase, p[0x17b9],
                gh_enemy_entry_model_is_registered(&enemy->entry.initialize.model.model));
      CHECK(!result && !pc && call.phase == 5);
      CHECK(!memcmp(&expected, &init->random, sizeof(expected)));
      CHECK((p[0x54a] | (unsigned)p[0x54b] << 8) == (counter ? 441 : 438));
      CHECK(p[0x2f4] == (counter ? 0 : 1) && p[0x2f5] == (counter ? 10 : 0) && !p[0x2f6] && !p[0x2f7]);
      if (counter)
        ++counters;
      else
        ++declines;
      gh_game_mt after = init->random;
      CHECK(!gh_enemy202_hit_0020a178(&call, enemy, &player, rank, &pc) &&
            !memcmp(&after, &init->random, sizeof(after)));
    }
    CHECK(counters&&declines);
    const gh_actor_motion_bindings old_binding=enemy->motion.motion.b;
    gh_actor_model *model=&enemy->entry.initialize.model.model;
    gh_actor_model *old_identity=model->native_identity;
    for(unsigned fault=0;fault<5;++fault){
        memcpy(p,ready,sizeof(ready));
        enemy->motion.motion.b=old_binding;model->native_identity=old_identity;
        if(fault==0)model->native_identity=NULL;
        if(fault==1)enemy->motion.motion.b.resource++;
        if(fault==2)enemy->motion.motion.b.resource_bytes--;
        if(fault==3)p[0x17b9]=2;
        if(fault==4)memcpy(p+0x3ac,&(uint16_t){4},2);
        gh_game_mt_seed_0030f2b0(&init->random,7);
        gh_game_mt before=init->random;
        gh_enemy202_hit_call call={.phase=3,.effect=7};uint32_t pc=0;
        CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player,2,&pc));
        CHECK(pc==(fault<3?0x20cd00u:fault==3?0x20cac8u:0x20a7e0u)&&
            !memcmp(&before,&init->random,sizeof(before))&&
            (p[0x54a]|(unsigned)p[0x54b]<<8)==438);
    }
    enemy->motion.motion.b=old_binding;model->native_identity=old_identity;
    for(unsigned rank=3;rank<=5;++rank){
        memcpy(p,ready,sizeof(ready));
        gh_game_mt before=init->random;
        gh_enemy202_hit_call call={.phase=3,.effect=7};uint32_t pc=0;
        CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)&&pc==0x26ecd0&&
            !memcmp(&before,&init->random,sizeof(before)));
    }
    for(unsigned fault=0;fault<8;++fault){
        memcpy(p,ready,sizeof(ready));init->heat[0x10]=0;
        memcpy(player.bytes+0x5fc,&(uint32_t){0},4);
        if(fault==0)memcpy(p+0x17cc,&(float){1},4);
        if(fault==1)memcpy(p+0x1740,&(float){1},4);
        if(fault==2)init->heat[0x10]=1;
        if(fault==3)memcpy(player.bytes+0x5fc,&(uint32_t){1},4);
        if(fault==4)memcpy(p+0x3ac,&(uint16_t){0x100},2);
        if(fault==5)memcpy(p+0x760,&(float){3},4);
        if(fault==6)memcpy(p+0x5a8,&(float){.5f},4);
        if(fault==7)memcpy(p+0x17ac,&(uint32_t){0},4);
        gh_game_mt_seed_0030f2b0(&init->random,7);
        gh_game_mt expected=init->random;uint32_t draw;
        /* D224 rejects a nonpositive saved HP before the pressure draw. */
        const int pressure = fault==5 || fault==6;
        if(pressure)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        gh_enemy202_hit_call call={.phase=3,.effect=7};uint32_t pc=0;
        CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player,2,&pc)&&!pc&&call.phase==5&&
            !memcmp(&expected,&init->random,sizeof(expected))&&
            p[0x17bf]==pressure && (p[0x54a]|(unsigned)p[0x54b]<<8)==438);
    }
    /* Original Give2A rejects all three later counter kinds before their
     * selectors. Only CAC8 selector1 consumes its leading random bit. */
    memcpy(player.bytes+0x2f4,&(uint32_t){0x00010900},4);
    player.bytes[0x1684]=1;init->heat[0x10]=0;
    for(unsigned selector=0;selector<4;++selector){
        memcpy(p,ready,sizeof(ready));
        memcpy(p+0x2f4,&(uint32_t){0x00010101},4);
        memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
        memcpy(body->bytes+0x46,&(uint16_t){0x2a},2);
        memcpy(body->bytes+0x4c,&(uint32_t){5},4);
        memcpy(body->bytes+0x44,&(uint16_t){10},2);
        p[0x17bc]=(uint8_t)(selector==3?255:selector);
        p[0x17b9]=2;p[0x17ba]=3;p[0x17bb]=2;
        p[0x17bf]=7;p[0x17c1]=9;
        uint8_t selectors[10];memcpy(selectors,p+0x17b8,sizeof(selectors));
        gh_game_mt_seed_0030f2b0(&init->random,7);
        gh_game_mt expected=init->random;uint32_t draw;
        if(selector==1)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        gh_enemy202_hit_call call={.phase=3,.effect=0x2a};uint32_t pc=0;
        CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player,1,&pc)&&!pc&&call.phase==5);
        CHECK(!memcmp(&expected,&init->random,sizeof(expected))&&
            !memcmp(selectors,p+0x17b8,sizeof(selectors))&&
            word(p+0x2f4)==0x00000101u&&(p[0x54a]|(unsigned)p[0x54b]<<8)==438&&word(p+0x17ac)==441);
        gh_game_mt after=init->random;
        CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player,1,&pc)&&
            !memcmp(&after,&init->random,sizeof(after)));
        for(unsigned fault=0;fault<3;++fault){
            memcpy(p+0x2f4,&(uint32_t){0x00010101},4);
            enemy->motion.motion.b=old_binding;model->native_identity=old_identity;
            if(fault==0)model->native_identity=NULL;
            if(fault==1)enemy->motion.motion.b.resource++;
            if(fault==2)enemy->motion.motion.b.resource_bytes--;
            call=(gh_enemy202_hit_call){.phase=3,.effect=0x2a};pc=0;
            CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player,1,&pc)&&pc==0x20bce8&&
                !memcmp(&after,&init->random,sizeof(after))&&word(p+0x2f4)==0x00010101u);
        }
        enemy->motion.motion.b=old_binding;model->native_identity=old_identity;
        memcpy(p+0x2f4,&(uint32_t){0x00000101},4);
        memcpy(p+0x17b4,&(uint32_t){5},4);
        call=(gh_enemy202_hit_call){.phase=9,.effect=0x2a};pc=0;
        expected=init->random;
        for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player,&pc)&&!pc&&call.phase==10&&
            call.impact.bank==0x58&&call.impact.index==0x10&&call.impact.scale==1&&
            !memcmp(&expected,&init->random,sizeof(expected)));
        after=init->random;
        CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player,&pc)&&
            !memcmp(&after,&init->random,sizeof(after)));
        for(unsigned fault=0;fault<4;++fault){
            enemy->motion.motion.b=old_binding;model->native_identity=old_identity;
            memcpy(body->bytes+0x44,&(uint16_t){10},2);
            memcpy(body->bytes+0x4c,&(uint32_t){5},4);
            if(fault==0)model->native_identity=NULL;
            if(fault==1)enemy->motion.motion.b.resource++;
            if(fault==2)memcpy(body->bytes+0x44,&(uint16_t){11},2);
            if(fault==3)memcpy(body->bytes+0x4c,&(uint32_t){6},4);
            call=(gh_enemy202_hit_call){.phase=9,.effect=0x2a};pc=0;
            CHECK(gh_enemy202_impact_00271810(&call,enemy,&player,&pc)&&pc==0x271810&&
                !memcmp(&after,&init->random,sizeof(after)));
        }
        enemy->motion.motion.b=old_binding;model->native_identity=old_identity;
    }
    /* r2B20 tick 4160. 20A5C0 skips the Heat multiplier but keeps
     * the independent PL00 boost. The retained Give stays at five. */
    CHECK(p[0x622]==1);
    for(unsigned mode=0;mode<3;mode++){
        memcpy(p,ready,sizeof(ready));
        memcpy(p+0x2f4,&(uint32_t){0x01011700},4);
        memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
        memcpy(p+0x548,&(uint32_t){621u<<16|621},4);memset(p+0x54c,0,4);memset(p+0x17a4,0,8);
        memcpy(player.bytes+0x2f4,&(uint32_t){mode==1?0x10900:0x10800},4);
        memcpy(player.bytes+0x15f4,&(uint32_t){16},4);player.bytes[0x1684]=1;
        player.bytes[0x5fc]=(uint8_t)(mode==2);init->heat[0x10]=(uint8_t)(mode!=1);
        memcpy(body->bytes+0x46,&(uint16_t){0x2a},2);memcpy(body->bytes+0x4c,&(uint32_t){5},4);
        memcpy(body->bytes+0x44,&(uint16_t){10},2);
        const gh_game_mt before=init->random;uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
        gh_enemy202_hit_call hit={0};uint32_t pc=0;
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,2,&pc)&&!pc&&hit.phase==5&&hit.reacted);
        const unsigned hp=word(p+0x548)>>16;
        if(hp!=(mode==2?613u:616u))fprintf(stderr,"Boss Heat stamp%u mode%u HP621 to%u\n",stamp,mode,hp);
        CHECK(hp==(mode==2?613u:616u)&&word(p+0x17ac)==621&&word(p+0x17b4)==5&&
            word(p+0x17a4)==5&&word(p+0x17a8)==5&&word(p+0x2f4)==0x0101&&
            !memcmp(heat,init->heat,sizeof(heat))&&!memcmp(&before,&init->random,sizeof(before)));
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,2,&pc)&&(word(p+0x548)>>16)==hp&&
            word(p+0x17a4)==5&&!memcmp(&before,&init->random,sizeof(before)));
    }
    player.bytes[0x5fc]=0;
    printf("PASS R103 boss%u Heat activation/expiry 621 to616, PL00 boost to613, retained Give2A/5 once\n",stamp);
    /* Once the original damage prefix has reached phase3, Give2A's
     * counter-kind rejection and 20C8D8 do not inspect rank/current state. */
    const uint32_t standing_states[]={0x00010900u,0x01010800u,0x00010101u,0x00014b00u};
    memcpy(player.bytes+0x2f4,&(uint32_t){0x00010800},4);
    memcpy(player.bytes+0x15f4,&(uint32_t){16},4);init->heat[0x10]=1;
    for(unsigned rank=1;rank<=5;++rank)for(unsigned shape=0;shape<4;++shape){
        memcpy(p,ready,sizeof(ready));
        memcpy(p+0x2f4,&standing_states[shape],4);
        memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
        memcpy(body->bytes+0x46,&(uint16_t){0x2a},2);
        memcpy(body->bytes+0x4c,&(uint32_t){5},4);
        memcpy(body->bytes+0x44,&(uint16_t){10},2);
        p[0x17bc]=0;memcpy(p+0x17b4,&(uint32_t){5},4);memcpy(p+0x54a,&(uint16_t){436},2);
        gh_game_mt before=init->random;
        gh_enemy202_hit_call call={.phase=3,.effect=0x2a};uint32_t pc=0;
        CHECK(!gh_enemy202_hit_0020a178(&call,enemy,&player,rank,&pc)&&!pc&&call.phase==5&&
            word(p+0x2f4)==0x0101u&&!memcmp(&before,&init->random,sizeof(before))&&
            word(p+0x17b4)==5&&word(p+0x17ac)==441);
        call.phase=9;
        memcpy(p+0x17b4,&(uint32_t){8},4);
        CHECK(gh_enemy202_impact_00271810(&call,enemy,&player,&pc)&&pc==0x271810&&
            call.phase==9&&!memcmp(&before,&init->random,sizeof(before)));
        memcpy(p+0x17b4,&(uint32_t){5},4);
        gh_game_mt expected=init->random;uint32_t draw;
        for(unsigned i=0;i<3;++i)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        CHECK(!gh_enemy202_impact_00271810(&call,enemy,&player,&pc)&&!pc&&call.phase==10&&
            call.impact.bank==0&&call.impact.index==0x40&&call.impact.scale==1&&
            !memcmp(&expected,&init->random,sizeof(expected))&&word(p+0x17b4)==5);
    }
    for(unsigned fault=0;fault<11;++fault){
        memcpy(p,ready,sizeof(ready));
        memcpy(p+0x2f4,&(uint32_t){0x00010900},4);
        memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
        if(fault<3)memcpy(p+0x3ac,&(uint16_t){(uint16_t)(fault==2?0x20u:4u<<fault)},2);
        if(fault==3)memcpy(p+0x16d0,&(uint32_t){0x04a00002},4);
        if(fault==4)memcpy(p+0x16d0,&(uint32_t){0x04202002},4);
        if(fault==5)memcpy(p+0x16d0,&(uint32_t){0x04204002},4);
        if(fault==6)memcpy(p+0x16d4,&(uint32_t){0x08001040},4);
        if(fault==7)memcpy(p+0x16d4,&(uint32_t){0x08081000},4);
        if(fault==8)memcpy(p+0x2f4,&(uint32_t){0x00031601},4);
        if(fault==9)memcpy(p+0x54a,&(uint16_t){0},2);
        if(fault==10)memcpy(p+0x17ac,&(uint32_t){0},4);
        gh_game_mt before=init->random;
        gh_enemy202_hit_call call={.phase=3,.effect=0x2a};uint32_t pc=0;
        CHECK(gh_enemy202_hit_0020a178(&call,enemy,&player,2,&pc)&&pc==0x20bce8&&
            !memcmp(&before,&init->random,sizeof(before)));
    }
    memcpy(p,saved,sizeof(saved));memcpy(body->bytes,saved_body,sizeof(saved_body));
    init->random=saved_random;init->heat[0x10]=saved_heat;
    init->hitarea_native->last_hit_actors[body->index]=last;
    printf("PASS real registered boss%u Give07 selector1 rank2 fixed hit and miss, counter%u/decline%u exactCD00-before-D140 MT, HP restore, idempotence\n",
        stamp,counters,declines);
    return 0;
}

#include "r103_effect19_take_fixture.inc"
#include "r103_roulette_command7_fixture.inc"
static int check_r103_em27_pressure_pcm(gh_disc *,gh_enemy_actor *,const gh_motion_sound_request *,unsigned);
#include "r103_shockwave_recoil_fixture.inc"
#include "r103_md2_body_fixture.inc"
#include "r103_md1_counter_retake_fixture.inc"
#include "r103_md1_borrowed_sequence_fixture.inc"
#include "r103_md1_ordinary_counter_fixture.inc"
#include "r103_md1_front_wave_counter_fixture.inc"
#include "r103_md2_slide_take_fixture.inc"
#include "r103_md1_deflect_fixture.inc"
#include "r103_md2_flip_lethal_fixture.inc"
#include "r103_critical_voice_fixture.inc"
#include "r103_md2_amplified_fixture.inc"
#include "r103_md2_front_fixture.inc"
#include "r103_md2_timed_voice_fixture.inc"
#include "r103_md2_timed_fixture.inc"
#include "r103_md2_air_fixture.inc"
#include "r103_boss_stun_fixture.inc"
#include "r103_twin_standing_death_fixture.inc"
#include "r103_md2_retire_stun_fixture.inc"
#include "r103_boss_front_counter_fixture.inc"
#include "r103_md0_guard_retake_fixture.inc"
#include "r103_wave_em03_air_voice_fixture.inc"
#include "r103_wave_em03_fall_fixture.inc"
#include "r103_opening_md0_counter_rank2_fixture.inc"
#include "r103_md0_wake_exclusive_fixture.inc"
#include "r103_md1_critical_fixture.inc"
#include "r103_md2_mirror_fixture.inc"
#include "r103_boss_recovery_fixture.inc"
#include "r103_boss_knockdown_fixture.inc"
#include "r103_pair_recovery_death_fixture.inc"
#include "r103_boss_counter70_fixture.inc"
#include "r103_boss_amplified_fixture.inc"
#include "r103_boss_deflect_fixture.inc"
#include "r103_boss_air_fixture.inc"
#include "r103_em14_fall_take_fixture.inc"

/* PL00 11B280 wake-up strike configured by 10A408/10A420, mode zero.
 * The shape shares Give2A with Heat transitions but publishes power ten. */
typedef struct wake_grab_observation {
 const gh_actor_model *model;
 unsigned count;
} wake_grab_observation;

static gh_actor_motion_status wake_grab_cue(void *context,const gh_motion_sound_request *cue,
 uint32_t *handle,uint32_t *pc)
{
 gh_sequence_sound_proof proof;
 wake_grab_observation *observed=context;
 CHECK(cue->model==observed->model&&gh_actor_motion_sequence_sound_proof(cue,&proof)&&
  proof.resource_bytes>=0x1b58&&proof.sequence_offset==word(proof.resource+0x1b54));
 CHECK(!observed->count&&proof.record_index==0&&cue->bank==1&&cue->program==6&&
  word(cue->sequence_record)==0x00060006u);
 observed->count++;
 *handle=0;*pc=0;
 return GH_ACTOR_MOTION_OK;
}

/* Live 11B280 contacts with 1 or 12 HP. EM14 receives either
 * variant after a sweep. EM15 can also be evading,
 * starting a grab or recovering from the same sweep. */
static int registered_recovery_wake(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp,unsigned row,unsigned variant)
{
 const int grab=row==0x1b4c,evade=row==0xec,sweep=row==0x1b30;
 CHECK(stamp<=1&&variant<=1&&(sweep||(stamp&&variant&&(grab||evade))));
 gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
 CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
  !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&!gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
 gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *e=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
 const gh_actor_motion old=*m;const gh_actor_model old_model=*live.model;const gh_object_view resource=e->resource;
 const gh_game_mt random=init->random;const size_t n=actor->view.size;
 uint8_t *p=actor->view.bytes,*saved=malloc(n),*bound=malloc(n),*before=malloc(n),*parts=malloc(live.model->part_count*0x220u);
 gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64],take[0x64],heat[sizeof(init->heat)];
 CHECK(saved&&bound&&before&&parts);memcpy(saved,p,n);memcpy(packet,body->bytes,sizeof(packet));memcpy(heat,init->heat,sizeof(heat));
 for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+i*0x220u,live.model->parts[i].bytes,0x220);
 gh_title_player_view **source=&init->hitarea_native->last_hit_actors[body->index],*previous=*source;
 const uint32_t score=word(e->b.save.bytes+0x1c),manager=word(init->enemies+0x514);memset(init->enemies+0x514,0,4);
 gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},raw_bound[GH_TITLE_PLAYER_BYTES];
 CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
 for(unsigned mirror=0;mirror<2;mirror++)for(unsigned edge=0;edge<2;edge++){
  memcpy(p,saved,n);*m=old;*live.model=old_model;live.model->motion_owner=m;e->resource=resource;init->random=random;
  memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
  memcpy(e->b.save.bytes+0x1c,&(uint16_t){stamp&&sweep?4562:evade?4534:variant?4554:4214},2);
  const unsigned hp=variant?352:376;
  const uint32_t status=grab?0x08001400u:0x08001000u;
  memcpy(p+0x2f4,&(uint32_t){grab?0x4b00u:evade?0x01000a00u:0x01001700u},4);p[0x17c3]=(uint8_t)mirror;p[0x622]=1;
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&status,4);
  m->b.effect=r103_md2_release;m->b.context=e->b.effects;
  gh_actor_motion_call bind={0};int ended=0;
  CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+row),word(resource.bytes+row+(grab?8:4)),
   0,grab?10:3,(evade?0x40u:0u)|2u*mirror,1)&&!gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
  p[0x2f6]=1;memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);memcpy(p+0x440,&(float){1},4);
  memcpy(p+0x430,&(float){!sweep?0:stamp?56:variant?47:45},4);
  wake_grab_observation cue={live.model,0};
  if(grab){m->b.sound=wake_grab_cue;m->b.sound_context=&cue;}
  for(unsigned step=0;step<(grab?6u:evade?2u:1u);step++){
   CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&!ended);
   CHECK(word(p+0x3a8)==word(p+0x440));
  }
  CHECK(cue.count==(unsigned)grab);
  CHECK(word(p+0x41c)==(grab?0x40effffbu:evade?0x3fa66661u:stamp?0x42600000u:variant?0x423c0000u:0x42340000u)&&word(p+0x430)==(grab?0x410ffffdu:evade?0x40266661u:stamp?0x42640000u:variant?0x42400000u:0x42380000u)&&
   word(p+0x440)==(grab?0x3fbffffcu:evade?0x3fa66661u:0x3f800000u)&&!(word(p+0x3ac)&0xffffu)&&
   m->motion.frames==(grab?66u:evade?21u:60u)&&m->original_call.complete&&m->original_call.release_previous);
  memcpy(p+0x548,&(uint32_t){hp<<16|621u},4);memcpy(p+0x17ac,&(uint32_t){hp+12u},4);
  memcpy(p+0x17b4,&(uint32_t){12},4);memset(p+0x17a4,0,8);memset(p+0x5b4,0,8);
  memset(p+0x54c,0,4);memset(p+0x17ca,0,6);memset(p+0x1734,0,4);memset(p+0x173c,0,8);memset(p+0x770,0,4);
  memcpy(p+0x16d0,&(uint32_t){0x04200002},4);memcpy(p+0x16d4,&status,4);
  memcpy(p+0x16e8,&(uint32_t){edge?180u:variant&&!stamp?160u:120u},4);memset(p+0x16ec,0,4);
  p[0x17b9]=p[0x17bb]=p[0x17bd]=1;p[0x17ba]=2;p[0x17bc]=0;p[0x17c1]=1;
  memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){variant?0x01010401u:0x00010401u},4);
  memcpy(raw+0x548,&(uint32_t){(variant?12u:1u)<<16|100u},4);raw[0x1684]=0;
  memcpy(raw+0x5e8,&(uint32_t){29},4);memcpy(raw+0x15f4,&(uint32_t){0x20},4);memset(raw+0x5fc,0,4);
  memcpy(raw+0x1610,&(float){1},4);
  for(unsigned side=0;side<2;side++){
   memcpy(raw+0x1660+4*side,&(uint32_t){0x17},4);memcpy(raw+0x1668+4*side,&(uint32_t){10},4);
   memcpy(raw+0x1670+4*side,&(uint32_t){0x2a},4);memset(raw+0x1678+4*side,0,4);memcpy(raw+0x1680+2*side,&(uint16_t){10},2);
  }
  memcpy(body->bytes+0x40,&(uint32_t){0},4);memcpy(body->bytes+0x44,&(uint32_t){0x002a000a},4);
  memcpy(body->bytes+0x4c,&(uint32_t){10},4);memcpy(body->bytes+0x60,&(uint32_t){3},4);*source=&player;
  memcpy(bound,p,n);memcpy(raw_bound,raw,sizeof(raw));memcpy(take,body->bytes,sizeof(take));const gh_actor_motion carried=*m;
  uint8_t before_heat[sizeof(init->heat)];memcpy(before_heat,init->heat,sizeof(before_heat));
  for(unsigned bad=0;bad<(grab?26u:25u);bad++){
   if(bad==25){
    m->sequence_time=26;memcpy(p+0x41c,&m->sequence_time,4);
    float next;CHECK(gh_twin_next_cursor(m,&next));memcpy(p+0x430,&next,4);
   }
   if(bad==23)p[0x3a8]^=1;if(bad==24)p[0x440]^=1;
   if(!bad)m->original_call.release_previous=0;if(bad==1)m->original_call.candidate_offset++;
   if(bad==2)e->resource.source.generation++;if(bad==3)raw[0x166c]=5;if(bad==4)raw[0x1684]=1;
   if(bad==5)raw[0x15f4]=0;if(bad==6)raw[0x2f7]^=sweep?2:1;if(bad==7)p[0x2f7]^=1;
   if(bad==8)p[0x3ac]^=1;if(bad==9)p[0x17c3]^=1;if(bad==10)m->step_dt=sweep?1.5f:1;
   if(bad==11)p[0x430]^=1;if(bad==12)p[0x41c]^=1;if(bad==13)p[0x16d5]^=4;
   if(bad==14)p[0x16d1]^=4;if(bad==15)p[0x17bc]=1;if(bad==16)body->bytes[0x4c]=9;
   if(bad==17)raw[0x5fc]=1;if(bad==18)raw[0x1660]^=1;if(bad==19)p[0x6ec]=1;
   if(bad==20)memcpy(p+0x16e8,&(uint32_t){181},4);if(bad==21)memcpy(p+0x54a,&(uint16_t){10},2);
   if(bad==22)m->b.borrowed_resource_handle=1;
   memcpy(before,p,n);gh_enemy202_hit_call denied={0};
   CHECK(gh_enemy202_hit_0020a178(&denied,enemy,&player,5,&pc)&&pc&&!denied.phase&&
    !memcmp(before,p,n)&&!memcmp(before_heat,init->heat,sizeof(before_heat))&&!memcmp(&random,&init->random,sizeof(random)));
   memcpy(p,bound,n);memcpy(raw,raw_bound,sizeof(raw));memcpy(body->bytes,take,sizeof(take));*m=carried;e->resource=resource;
  }
  gh_enemy202_hit_call hit={0};
  CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&!pc&&hit.phase==5&&hit.reacted&&hit.effect==0x2a&&
   word(p+0x2f4)==0x101u&&(word(p+0x548)>>16)==hp-10&&word(p+0x17ac)==hp&&word(p+0x17b4)==10&&
   word(p+0x17a4)==10&&word(p+0x17a8)==10&&word(p+0x16e8)==(edge?200u:variant&&!stamp?180u:140u)&&!word(p+0x16ec)&&
   (word(raw+0x548)>>16)==(variant?12u:1u)&&!memcmp(before_heat,init->heat,sizeof(before_heat))&&!memcmp(&random,&init->random,sizeof(random)));
  memcpy(before,p,n);CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc)&&!memcmp(before,p,n));
  gh_game_mt expected=random;uint32_t draw;CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&word(p+0x5b4)==(15u<<(draw&1u))&&!memcmp(&expected,&init->random,sizeof(expected)));
  hit.phase=9;p[0x17b4]=5;
  CHECK(gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==9&&!memcmp(&expected,&init->random,sizeof(expected)));
  p[0x17b4]=10;for(unsigned i=0;i<3;i++)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
  CHECK(!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&hit.phase==10&&hit.impact.bank==0x58&&hit.impact.index==0x10&&
   !hit.impact.heat_after_critical&&!gh_enemy202_impact_00271810(&hit,enemy,&player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
 }
 *source=previous;memcpy(p,saved,n);memcpy(body->bytes,packet,sizeof(packet));e->resource=resource;*m=old;*live.model=old_model;
 for(unsigned i=0;i<live.model->part_count;i++)memcpy(live.model->parts[i].bytes,parts+i*0x220u,0x220);
 init->random=random;memcpy(init->heat,heat,sizeof(heat));memcpy(e->b.save.bytes+0x1c,&score,4);memcpy(init->enemies+0x514,&manager,4);
 free(parts);free(before);free(bound);free(saved);
 printf("PASS wake 2A/10 variant %u against EM%u row %X, HP %u to %u, both mirrors, stun and impact verified\n",
  variant,14+stamp,row,variant?352:376,variant?342:366);return 0;
}

static int registered_boss_wake_kick(gh_enemy_actor *enemy,gh_title_player_view *player,unsigned stamp,size_t row)
{
    gh_enemy_entry *entry=&enemy->entry;gh_actor_motion *m=&enemy->motion.motion;
    gh_game_init_state *init=entry->b.init;gh_hitarea_object *body=&enemy->hitareas.units[0];
    uint8_t *p=entry->object.view.bytes,*raw=player->bytes;const size_t n=entry->object.view.size;
    uint8_t *bound=malloc(n),*pre=malloc(n);CHECK(bound&&pre&&p[0x622]==1);
    const uint32_t saved_score=word(entry->b.save.bytes+0x1c);
    if(row==0x1ac)memcpy(entry->b.save.bytes+0x1c,&(uint16_t){4344},2);
    const gh_object_view resource=entry->resource;const gh_actor_motion issued=*m;
    const int approach=row==0x10c0;
    const int interrupted=row==0x1b4c||row==0x19c||row==0x150||row==0x1ac;
    const int inactive=approach||interrupted;
    const unsigned rank=inactive?5:2;
    if(inactive){
        const uint32_t status=approach?0x08001004:row==0x1b4c?0x08001000:0x08001400;
        memcpy(p+0x16d4,&status,4);p[0x17c1]=1;
        memcpy(p+0x16e8,&(uint32_t){row==0x1ac?140u:40u},4);memset(p+0x16ec,0,4);
    }
    memcpy(raw+0x15f4,&(uint32_t){approach?0:interrupted?32:16},4);memcpy(raw+0x5e8,&(uint32_t){29},4);
    memcpy(raw+0x1610,&(float){1},4);
    for(unsigned side=0;side<2;side++){
        memcpy(raw+0x1660+4*side,&(uint32_t){0x17},4);memcpy(raw+0x1668+4*side,&(uint32_t){10},4);
        memcpy(raw+0x1670+4*side,&(uint32_t){0x2a},4);memset(raw+0x1678+4*side,0,4);
        memcpy(raw+0x1680+2*side,&(uint16_t){10},2);
    }
    const int sidestep=!inactive&&row!=0x1b38;const unsigned hp=inactive?(row==0x1ac?508u:stamp?509u:586u):sidestep?585u:541u;
    memcpy(p+0x548,&(uint32_t){hp<<16|621},4);memset(p+0x5b4,0,8);
    memcpy(p+0x17ac,&(uint32_t){hp+(row==0x1ac?0u:inactive?12u:18u)},4);memcpy(p+0x17b4,&(uint32_t){12},4);
    memset(p+0x17cc,0,4);memcpy(p+0x16d0,&(uint32_t){sidestep?0x04200402:0x04200002},4);
    memcpy(body->bytes+0x46,&(uint16_t){0x2a},2);memcpy(body->bytes+0x44,&(uint16_t){10},2);
    memcpy(bound,p,n);
    for(unsigned trial=0;trial<(row==0x1ac?28u:inactive?24u:18u);trial++){
        memcpy(p,bound,n);*m=issued;entry->resource=resource;
        memcpy(raw+0x2f4,&(uint32_t){trial==1?0x10800:trial==2?0x10900:(approach^(trial==18))?0x10401:0x01010401},4);
        raw[0x1684]=(uint8_t)(trial==1||trial==2||trial==3);
        init->heat[0x10]=(uint8_t)(inactive?trial==4:trial!=2&&trial!=4);
        memcpy(body->bytes+0x4c,&(uint32_t){trial==5?5:10},4);
        if(trial==6)++m->original_call.blend_frames;
        if(trial==7)entry->resource.source.generation++;
        if(trial==8)p[0x3ad]=1;
        if(trial==9)p[0x17bc]=1;
        if(trial==10)p[0x54a]=10,p[0x54b]=0;
        if(trial==11)p[0x2f6]=2;
        if(trial==15)p[0x2f7]^=1;
        if(trial==16)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+(row==0x10e4?0x10f0:0x10e8));
        if(trial==17)p[0x16d1]^=4;
        if(trial==19)m->original_call.release_previous=approach;
        if(trial==20)memcpy(p+0x16e8,&(uint32_t){181},4);
        if(trial==21)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+row+4);
        if(trial==22)raw[0x15f4]^=0x20;
        if(trial==23)p[0x41c]^=1;
        if(trial==24)m->step_dt=1;
        if(trial==25)p[0x430]^=1;
        if(trial==26)p[0x440]^=1;
        if(trial==27){
            /* A fabricated800 mask at the native25 critical boundary
             * cannot authenticate the earlier ordinary windup. */
            m->sequence_time=25;memcpy(p+0x41c,&m->sequence_time,4);
            float next;CHECK(gh_twin_next_cursor(m,&next));memcpy(p+0x430,&next,4);
        }
        raw[0x166c]=(uint8_t)(trial==12?5:10);
        raw[0x5fc]=(uint8_t)(trial==13);
        gh_game_mt expected=init->random;uint32_t pc=0,draw;
        uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));memcpy(pre,p,n);
        gh_enemy202_hit_call hit={0};
        gh_actor_motion_status result=gh_enemy202_hit_0020a178(&hit,enemy,player,trial==14?3:rank,&pc);
        if(trial){
            CHECK(result&&pc&&!hit.phase&&!memcmp(pre,p,n)&&!memcmp(heat,init->heat,sizeof(heat))&&
                !memcmp(&expected,&init->random,sizeof(expected)));continue;
        }
        if(result)fprintf(stderr,"Boss rise stamp%u pc%08X phase%u HP%u\n",stamp,pc,hit.phase,word(p+0x548)>>16);
        CHECK(!result&&!pc&&hit.phase==5&&hit.reacted&&hit.effect==0x2a&&word(p+0x2f4)==0x0101&&
            (word(p+0x548)>>16)==hp-10&&word(p+0x17ac)==hp&&word(p+0x17b4)==10&&
            word(p+0x17a4)==10&&word(p+0x17a8)==10&&!memcmp(heat,init->heat,sizeof(heat))&&
            !memcmp(&expected,&init->random,sizeof(expected)));
        CHECK(word(p+0x54c)==0x40400000u&&(!inactive||word(p+0x16e8)==(row==0x1ac?160u:60u)));
        memcpy(pre,p,n);CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,player,rank,&pc)&&!memcmp(pre,p,n));
        CHECK(!gh_game_mt_next_0030f348(&expected,&draw)&&!gh_enemy202_hit_stun_0028ed28(enemy,&pc)&&
            word(p+0x5b4)==(15u<<(draw&1u))&&!memcmp(&expected,&init->random,sizeof(expected)));
        hit.phase=9;p[0x17b4]=5;
        CHECK(gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
        p[0x17b4]=10;for(unsigned j=0;j<3;++j)CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
        CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&hit.phase==10&&
            hit.impact.bank==(inactive?0x58:0)&&hit.impact.index==(inactive?0x10:0x40)&&
            !memcmp(&expected,&init->random,sizeof(expected)));
        CHECK(!gh_enemy202_impact_00271810(&hit,enemy,player,&pc)&&!memcmp(&expected,&init->random,sizeof(expected)));
    }
    free(pre);free(bound);memcpy(entry->b.save.bytes+0x1c,&saved_score,4);
    printf("PASS R103 boss%u wake-up %zX Give2A/10 %u to%u, stun + %s, retry and %u refusals\n",
        stamp,row,hp,hp-10,inactive?"58:10":"CORE40",row==0x1ac?27:inactive?23:17);
    return 0;
}

#include "r103_twin_pressure_fixture.inc"
#include "r103_balcony_triangle_fixture.inc"
#include "r103_balcony_partner_fixture.inc"
#include "r103_balcony_activation_fixture.inc"

/* sqB20: 23B3E4 advances the phase but the 1B80 guard clip and
 * behavior bit 2000 still own the next published Give07. */
static int registered_boss_bound_take(gh_enemy_ems *owner,gh_game_init_state *init,unsigned stamp,size_t row,unsigned mirror)
{
    gh_game_title_player *actor=NULL;gh_enemy_ems_live live={0};uint32_t handle,pc=0;
    CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&!gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
    gh_enemy_actor *enemy=live.enemy202;gh_enemy_entry *entry=&enemy->entry;
    gh_actor_motion *m=&enemy->motion.motion;const gh_actor_motion old=*m;
    const gh_actor_motion *old_owner=live.model->motion_owner;
    const gh_object_view resource=entry->resource;
    gh_hitarea_object *body=&enemy->hitareas.units[0];uint8_t packet[0x64];memcpy(packet,body->bytes,sizeof(packet));
    gh_title_player_view *last=init->hitarea_native->last_hit_actors[body->index];
    const size_t n=actor->view.size;uint8_t *p=actor->view.bytes,*saved=malloc(n),*bound=malloc(n),*pre=malloc(n);
    uint8_t *parts=malloc((size_t)live.model->part_count*0x220);CHECK(saved&&bound&&pre&&parts);
    memcpy(saved,p,n);const gh_game_mt random=init->random;
    for(unsigned i=0;i<live.model->part_count;i++)memcpy(parts+i*0x220,live.model->parts[i].bytes,0x220);
    uint8_t heat[sizeof(init->heat)];memcpy(heat,init->heat,sizeof(heat));
    m->b.effect=r103_md2_release;m->b.context=entry->b.effects;
    const int approach=row==0x10c0,sidestep=row==0x10e4||row==0x10ec,rise=row!=0x1b80;
    const int interrupted=row==0x1b4c||row==0x19c||row==0x150||row==0x1ac;
    const int fast=approach||interrupted;
    const unsigned variant=(row==0x10ec)^mirror;
    const uint32_t action=approach?0x3c00:sidestep?(variant<<24|0x0900):
        row==0x1b4c?0x4b00:interrupted?0x1500:rise?0x01001700:0x01006900;
    memcpy(p+0x2f4,&action,4);
    p[0x17c3]=(uint8_t)mirror;
    gh_actor_motion_call bind={0};
    CHECK(!gh_actor_motion_call_open_parameters_002a8578(&bind,m,&m->b,word(resource.bytes+row),
        word(resource.bytes+row+(fast?8:4)),0,sidestep||fast?10:3,mirror?2:0,!approach)&&
        !gh_actor_motion_call_step_002a8578(&bind)&&bind.complete);
    const float sample=row==0x1b4c?(stamp?0x1.37fffep+5f:0x1.97fffep+5f):
        row==0x19c?0x1.b9999cp+4f:row==0x150?0x1.7ffff8p+1f:row==0x1ac?0x1.07fff4p+4f:
        approach?23.99999f:sidestep?6:rise?61:24;
    p[0x2f6]=1;memcpy(p+0x430,&sample,4);memcpy(p+0x444,&(float){1},4);memcpy(p+0x3a8,&(float){1},4);
    int ended;
    CHECK(!gh_actor_motion_step_00157c18(m,1,GH_STATIC_BINARY32_REFERENCE,&ended,&pc)&&
        m->sequence_time==sample&&(word(p+0x3ac)&0xffffu)==(row==0x150?0x880u:row==0x1ac?0x800u:0));
    if(interrupted){
        const uint32_t next=row==0x1b4c?(stamp?0x4221ffffu:0x4251ffffu):row==0x19c?0x41e66668u:row==0x1ac?0x418ffffau:0x408ffffdu;
        CHECK(!ended&&(row==0x1ac?gh_twin_fast_span(m,29):gh_twin_fast_sample(m))&&word(p+0x430)==next);
    }else if(!approach)CHECK(word(p+0x430)==(sidestep?0x40e00000u:rise?0x42780000u:0x41c80000u));
    gh_title_player_view player={0};uint8_t raw[GH_TITLE_PLAYER_BYTES]={0};
    CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player));
    memcpy(raw+0x2fe,&(uint16_t){0x100},2);memcpy(raw+0x2f4,&(uint32_t){0x00010b00},4);
    memcpy(player.alias_f0,(uint32_t[]){0x41a2f398,0x3d0213a0,0xc2b47cfe},12);
    memcpy(actor->view.alias_f0,(uint32_t[]){0x4199ad10,0x3d0213a0,0xc2b40fd9},12);
    memcpy(p+0x104,&(uint32_t){0x3fe6b52e},4);memcpy(p+0x760,&(uint32_t){0x3d4be580},4);
    p[0x2f6]=rise?1:2;memcpy(p+0x548,&(uint32_t){617u<<16|621},4);memset(p+0x54c,0,4);
    memcpy(p+0x16d0,&(uint32_t){0x04202402},4);memcpy(p+0x16d4,&(uint32_t){0x08001000},4);
    memcpy(p+0x17cc,&(uint32_t){0xbdef7980},4);
    memset(p+0x173c,0,8);memset(p+0x600,0,4);memset(p+0x1734,0,4);memset(p+0x770,0,4);
    memset(p+0x17a4,0,8);p[0x17b9]=p[0x17bb]=p[0x17bd]=1;p[0x17ba]=2;p[0x17bc]=0;
    init->hitarea_native->last_hit_actors[body->index]=&player;
    memset(body->bytes+0x40,0,4);memcpy(body->bytes+0x46,&(uint16_t){7},2);memcpy(body->bytes+0x44,&(uint16_t){100},2);
    memcpy(body->bytes+0x60,&(uint32_t){3},4);memcpy(bound,p,n);const gh_actor_motion issued=*m;
    if(rise){CHECK(!registered_boss_wake_kick(enemy,&player,stamp,row));init->random=random;}
    else for(unsigned trial=0;trial<17;trial++){
        memcpy(p,bound,n);*m=issued;entry->resource=resource;
        memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
        memcpy(body->bytes+0x4c,&(uint32_t){trial==8?4:3},4);
        if(trial==1){p[0x2f7]=0;memcpy(p+0x173c,&(float){-0.5f},4);}
        if(trial==2)m->original_call.release_previous=0;
        if(trial==3)m->original_call.blend_frames=m->blend_frames=10;
        if(trial==4)m->sequence_offset=m->original_call.candidate_offset=word(resource.bytes+0x1b8c);
        if(trial==5)entry->resource.source.generation++;
        if(trial==6)p[0x2f7]=2;
        if(trial==7)memcpy(p+0x173c,&(float){1},4);
        if(trial==9)memcpy(p+0x600,&(float){1},4);
        if(trial==10)p[0x3ac]=4;
        if(trial==11)p[0x17bc]=1;
        if(trial==12)m->b.borrowed_resource_handle=1;
        if(trial==13)p[0x16d1]^=0x20;
        if(trial==14)p[0x16d5]^=0x20;
        if(trial==16)memcpy(p+0x760,&(float){1.5707964f},4);
        const unsigned rank=trial==15?3:trial==1?1:2;
        memcpy(pre,p,n);gh_enemy202_hit_call hit={0};
        gh_actor_motion_status result=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
        if(trial==16){
            /* 20B0D4 excludes equality. Pause after the original damage,
             * then check the retained ledger before resuming phase 3. */
            CHECK(result&&pc==0x20b390&&hit.phase==3&&(word(p+0x548)>>16)==614&&
                word(p+0x17ac)==617&&word(p+0x17a4)==3&&!memcmp(&init->random,&random,sizeof(random)));
            uint8_t paid[sizeof(heat)];memcpy(paid,init->heat,sizeof(heat));
            memcpy(p+0x760,bound+0x760,4);p[0x17b4]++;
            CHECK(gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&pc==0x20a178&&hit.phase==3);
            p[0x17b4]--;result=gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc);
            CHECK(!memcmp(paid,init->heat,sizeof(paid)));
        }else if(trial>=2){
            CHECK(result&&pc&&!hit.phase&&!memcmp(pre,p,n)&&!memcmp(heat,init->heat,sizeof(heat))&&
                !memcmp(&init->random,&random,sizeof(random)));continue;
        }
        if(result)fprintf(stderr,"Boss guard stamp%u pc%08X phase%u HP%u\n",stamp,pc,hit.phase,word(p+0x548)>>16);
        CHECK(!result&&!pc&&hit.phase==5&&hit.reacted&&word(p+0x2f4)==0x6f00&&
            (word(p+0x548)>>16)==617&&word(p+0x17ac)==617&&word(p+0x17b4)==3&&
            word(p+0x17a4)==3&&word(p+0x17a8)==3&&word(p+0x54c)==0x40400000&&
            word(p+0x16e8)==word(pre+0x16e8)&&!memcmp(&init->random,&random,sizeof(random)));
        memcpy(pre,p,n);uint8_t after[sizeof(heat)];memcpy(after,init->heat,sizeof(heat));
        CHECK(!gh_enemy202_hit_0020a178(&hit,enemy,&player,rank,&pc)&&!memcmp(pre,p,n)&&
            !memcmp(after,init->heat,sizeof(heat))&&!memcmp(&init->random,&random,sizeof(random)));
    }
    /* A live 1B80 guard restores the paid Give12 on both branches.
     * Only a positive timer takes 20B168. Retrying the 7C cue must not
     * repeat that draw or refresh a timer cleared by the first roll. */
    if(!rise)for(unsigned active=0;active<2;active++)for(unsigned timed=0;timed<2;timed++){
        memcpy(p,bound,n);*m=issued;entry->resource=resource;
        memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
        p[0x2f6]=1;memcpy(p+0x173c,&(float){timed?8:0},4);
        if(active){
            p[0x16d1]|=8;
            memcpy(p+0x16ec,&(uint32_t){173},4);memset(p+0x16e8,0,4);
        }
        memcpy(body->bytes+0x46,&(uint16_t){0x12},2);
        memcpy(body->bytes+0x44,&(uint16_t){10},2);
        memcpy(body->bytes+0x4c,&(uint32_t){12},4);
        arena_front_probe sound={entry,0};
        m->b.sound=arena_front_sound;m->b.sound_context=&sound;
        gh_enemy202_hit_call hit={0};gh_game_mt expected=random;
        gh_actor_motion_status status=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
        if(active)CHECK(!word(p+0x16e8)&&word(p+0x16ec)==173);
        if(timed){
            uint32_t roll,finish;
            CHECK(!gh_game_mt_next_0030f348(&expected,&roll));
            CHECK(status&&pc==0x2cba48&&sound.calls==1&&word(p+0x2f4)==0x01006900u&&
                !memcmp(&init->random,&expected,sizeof(expected))&&
                word(p+0x173c)==(gh_frame_unit_bits_0030f518_word(roll)<=0x3f000000u?0:0x41000000u));
            status=gh_enemy202_hit_0020a178(&hit,enemy,&player,5,&pc);
            CHECK(!gh_game_mt_next_0030f348(&expected,&finish)&&sound.calls==2&&p[0x17bf]==finish%3u);
        }else CHECK(!sound.calls&&word(p+0x2f4)==0x6f00);
        CHECK(!status&&!pc&&hit.phase==5&&(word(p+0x548)>>16)==617&&
            word(p+0x17ac)==617&&word(p+0x17b4)==12&&!memcmp(&init->random,&expected,sizeof(expected)));
        init->random=random;
    }
    if(!rise)for(unsigned i=0;i<sizeof(twin_squares)/sizeof(twin_squares[0]);i++){
        const struct twin_square_case *c=&twin_squares[i];
        if(stamp&&c->row==0x1b24)continue;
        for(int restore=c->flags!=0x208;restore<=1;restore++){
            memcpy(p,bound,n);*m=issued;entry->resource=resource;
            memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
            CHECK(!check_twin_swing_square(enemy,&player,stamp,c,restore));
            init->random=random;
        }
    }
    if(!rise)for(unsigned trial=0;trial<18;trial++){
        memcpy(p,bound,n);*m=issued;entry->resource=resource;
        memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
        CHECK(!check_pressured_twin_square(enemy,&player,3+trial/6,trial%2,trial%6>=2,trial%6>=4));
        init->random=random;
    }
    if(!rise)for(int radial=0;radial<=1;radial++)
    for(int pose=TWIN_THRUST;pose<=TWIN_IDLE;++pose){
        if(radial?pose==TWIN_IDLE:(pose>TWIN_THRUST_END&&pose!=TWIN_IDLE))continue;
        memcpy(p,bound,n);*m=issued;entry->resource=resource;
        memcpy(init->heat,heat,sizeof(heat));init->heat[0x10]=0;
        CHECK(!check_twin_roulette(enemy,&player,mirror,radial,(enum twin_roulette_pose)pose));
        init->random=random;
    }
    memcpy(p,saved,n);*m=old;entry->resource=resource;live.model->motion_owner=old_owner;
    memcpy(body->bytes,packet,sizeof(packet));init->hitarea_native->last_hit_actors[body->index]=last;
    memcpy(init->heat,heat,sizeof(heat));
    for(unsigned i=0;i<live.model->part_count;i++)memcpy(live.model->parts[i].bytes,parts+i*0x220,0x220);
    free(parts);free(pre);free(bound);free(saved);
    if(!rise)printf("PASS R103 boss%u guard exit 1B80 6900p2 Give07, restore617 enter6F00 no MT, phase3/5 retry and 14 preflight refusals\n",stamp);
    return 0;
}

/* Read the actual EM04 phase-11 charge and the two 250210 landing
 * sequences. Verify both mirrors, the overlap at sample 12, and the
 * last in-range sample. No hit packet is needed for this check. */
static int check_twin_pincer_windows(const uint8_t *r,size_t n)
{
    uint8_t p[0x17c4]={0};
    gh_actor_model model={0};model.root.bytes=p;model.root.size=sizeof(p);
    gh_actor_motion m={0};m.b.model=&model;m.b.resource=m.motion.bytes=r;
    m.b.resource_bytes=m.motion.size=n;m.bound=m.complete=m.sequence_valid=1;
    static const struct { unsigned row,frames,flags,sample; } samples[]={
        {0x1ac8,18,0x21,0},{0x1ac8,18,0x21,16},
        {0x560,42,8,11},{0x560,42,0x208,12},{0x560,42,0x218,27},{0x560,42,0x218,41},
        {0x568,40,0x208,31},{0x568,40,0x218,32},{0x568,40,0x218,39}
    };
    for(unsigned i=0;i<sizeof(samples)/sizeof(*samples);++i){
        const unsigned row=samples[i].row;
        const int landing=row!=0x1ac8;
        CHECK(n>=row+8);
        m.motion.offset=word(r+row);m.sequence_offset=word(r+row+4);
        m.motion.frames=samples[i].frames;m.sequence_time=(float)samples[i].sample;
        m.blend_frames=landing?5:0;
        memcpy(p+0x41c,&m.sequence_time,4);memcpy(p+0x3ac,&samples[i].flags,2);
        for(unsigned mirror=0;mirror<2;mirror++){
            p[0x17c3]=(uint8_t)mirror;m.flags=landing?2*mirror:0;
            CHECK(gh_twin_pincer_sample(&m,p,landing)&&!gh_twin_pincer_sample(&m,p,!landing));
            m.flags^=2;CHECK(!gh_twin_pincer_sample(&m,p,landing));m.flags^=2;
            p[0x3ac]^=1;CHECK(!gh_twin_pincer_sample(&m,p,landing));p[0x3ac]^=1;
            m.motion.frames--;CHECK(!gh_twin_pincer_sample(&m,p,landing));m.motion.frames++;
            m.sequence_offset++;CHECK(!gh_twin_pincer_sample(&m,p,landing));m.sequence_offset--;
        }
    }
    return 0;
}

/* Isolate the last-byte bounds of the two readers on real EM04 tables.
 * The registered fixtures exercise the actual C1 and ownership checks. */
static int check_twin_sample_bounds(const uint8_t *r,size_t n)
{
    uint8_t p[0x437]={0};
    gh_actor_model model={0};model.root.bytes=p;
    gh_actor_motion m={0};m.b.model=&model;m.b.resource=m.motion.bytes=r;
    m.bound=m.complete=m.sequence_valid=1;
    for(int contact=0;contact<=1;contact++){
        const size_t row=contact?0x5e0:0x144,minimum=contact?0x437:0x420;
        CHECK(n>=row+8);
        m.motion.offset=word(r+row);m.sequence_offset=word(r+row+4);
        CHECK(m.sequence_offset<=n&&n-m.sequence_offset>=0x20);
        uint16_t table[2];memcpy(table,r+m.sequence_offset+0x10,sizeof(table));
        const size_t end=m.sequence_offset+table[0]+8u*table[1];
        CHECK(end<=n&&end>m.motion.offset);
        m.sequence_time=contact?2:22;
        memcpy(p+0x41c,&m.sequence_time,4);memcpy(p+0x3ac,&(uint16_t){contact?4:0x941},2);
        CHECK(m.motion.offset+8<=n);
        const unsigned frames=word(r+m.motion.offset+4)&0xffffu;
        for(unsigned fault=0;fault<(contact?6:7);fault++){
            m.motion.frames=frames-(fault==6);
            model.root.size=minimum-(fault==1);
            m.b.resource_bytes=m.motion.size=end-(fault==2);
            m.sequence_pending=fault==3;
            m.motion.bytes=r+(fault==4);
            memcpy(p+0x41c,&m.sequence_time,4);
            if(fault==5)p[0x41c]^=1;
            const int valid=contact?gh_actor_motion_twin_retake_sample(&m,p,row):
                gh_actor_motion_twin_attack_sample(&m,p);
            CHECK(valid==(fault==0));
        }
    }
    return 0;
}

typedef struct {
    const gh_enemy_actor *owner[2];
    unsigned calls,first;
} twin_taunt_audio;

static gh_actor_motion_status twin_taunt_sound(void *opaque,const gh_motion_sound_request *cue,
    uint32_t *handle,uint32_t *pc)
{
    twin_taunt_audio *audio=opaque;
    const unsigned n=audio->calls,bank=(n/2)&1u;
    if(!n)audio->first=cue->actor==&audio->owner[1]->entry.object.view;
    const gh_enemy_actor *enemy=audio->owner[audio->first^(n>=4)];
    CHECK(n<8&&cue->model==&enemy->entry.initialize.model.model&&cue->actor==&enemy->entry.object.view&&
        cue->bank==(int)bank&&cue->program==(bank?0x14:0xf7)&&!cue->sequence_owner);
    ++audio->calls;
    if(!(n&1u)){*pc=0x2cba48;return GH_ACTOR_MOTION_UNSUPPORTED;}
    *handle=1;*pc=0;
    return GH_ACTOR_MOTION_OK;
}

/* Pause each cue separately on both sides of the manager traversal.
 * A second eligible target must not double the reward at 114588. */
static int registered_twin_taunt(gh_enemy_ems *owner,gh_game_init_state *init,gh_boot_work *work,
    gh_game_scene_tables *actors,const uint8_t *elf,size_t elf_size)
{
    gh_game_title_player *actor[8]={0},player={0};
    uint8_t raw[GH_TITLE_PLAYER_BYTES]={0},saved[2][0x1980],hp[8][2],heat[sizeof(init->heat)];
    gh_actor_motion_bindings original[2];
    gh_enemy_actor *enemy[2];
    twin_taunt_audio audio={0};
    CHECK(!gh_title_player_construct_00107e40(raw,sizeof(raw),&player.view));
    memcpy(heat,init->heat,sizeof(heat));
    for(unsigned i=0;i<8;++i){
        CHECK(!gh_enemy_manager_get_00290868(init,i,&actor[i])&&actor[i]);
        uint8_t *p=actor[i]->view.bytes;
        memcpy(hp[i],p+0x54a,2);
        if(i>=2){memset(p+0x54a,0,2);continue;}
        uint32_t handle;gh_enemy_ems_live live={0};
        CHECK(init->enemy_r103_boss[i]==actor[i]&&actor[i]->view.size>=sizeof(saved[i])&&
            !gh_enemy_ems_handle_for_actor(owner,actor[i],&handle)&&
            !gh_enemy_ems_live_at(owner,handle,&live)&&live.enemy202);
        memcpy(saved[i],p,sizeof(saved[i]));
        enemy[i]=live.enemy202;audio.owner[i]=enemy[i];
        gh_actor_motion_bindings *motion=&enemy[i]->motion.motion.b;
        original[i]=*motion;
        motion->sound=twin_taunt_sound;motion->sound_context=&audio;
    }
    for(unsigned trial=0;trial<6;++trial){
        uint8_t data[GH_CORE_SAVE_BYTES]={0};
        const int high=trial==1;
        data[0x1f]=1;
        memcpy(data+0x1c,&(uint16_t){high?4100:0},2);
        memset(init->heat,0,sizeof(init->heat));
        memcpy(init->heat,&(float){120},4);
        memcpy(raw+0x2f4,&(uint32_t){0x10a00},4);
        memcpy(raw+0x3ac,&(uint16_t){1},2);
        memcpy(raw+0x568,&(uint16_t){1},2);
        memcpy(player.view.alias_f0,(float[]){9,0,-104},12);
        memcpy(raw+0x104,&(float){0},4);
        for(unsigned i=0;i<2;++i){
            uint8_t *p=actor[i]->view.bytes;
            memcpy(p,saved[i],sizeof(saved[i]));
            memcpy(p+0x54a,&(uint16_t){100},2);
            memcpy(actor[i]->view.alias_f0,(float[]){9,0,-102+(float)i},12);
            memset(p+0x16c0,0,4);
            memcpy(p+0x16d0,&(uint32_t){trial==2&&i==1?0x40000u:0},4);
            memcpy(p+0x16ec,&(uint32_t){7},4);
            memcpy(p+0x16e8,&(uint32_t){11},4);
            memcpy(p+0x16dc,&(uint32_t){17},4);
            if(trial==3)memcpy(actor[i]->view.alias_f0+8,&(float){-106},4);
            if(trial==4)memcpy(actor[i]->view.alias_f0+4,&(float){3},4);
            if(trial==5)memcpy(actor[i]->view.alias_f0+8,&(float){-88},4);
        }
        audio.calls=0;
        const unsigned eligible=trial<2?2:trial==2?1:0;
        gh_player_frame_bindings b={.player=&player,.work=work,.init=init,.enemies=owner,
            .actors=actors,.elf=elf,.elf_bytes=elf_size,.save={data,sizeof(data)}};
        gh_game_player_frame frame={.b=b,.bound=1,.stage=15,.state_entry=0x114460,.hurt_phase=5};
        for(unsigned n=0;n<2*eligible;++n){
            CHECK(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_CALLEE&&
                frame.frontier==0x2cba48&&audio.calls==2*n+1&&!raw[0x568]&&!word(init->heat+4));
            const unsigned stamp=audio.first^(n>=2);
            CHECK(word(actor[stamp]->view.bytes+0x16ec)==7);
            if(n==1){
                init->enemy_r103_boss[stamp]=NULL;
                CHECK(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
                    frame.frontier==0x291cd8&&audio.calls==3);
                init->enemy_r103_boss[stamp]=actor[stamp];
            }
        }
        /* The input service is deliberately absent after the reward. */
        for(unsigned retry=0;retry<2;++retry){
            CHECK(gh_game_player_frame_00108ab0(&frame,&b)==GH_PLAYER_FRAME_UNSUPPORTED&&
                frame.frontier==0x123938&&audio.calls==4*eligible&&!raw[0x568]);
            CHECK(word(init->heat+4)==(eligible?(high?0x40c00000u:0x41400000u):0)&&
                (word(data+0x1c)&65535)==(high?4100:eligible?375:0));
        }
        for(unsigned i=0;i<2;++i){
            const uint8_t *p=actor[i]->view.bytes;
            CHECK(word(p+0x16ec)==(i<eligible?(high?300u:150u):7u)&&
                word(p+0x16e8)==(i<eligible?0u:11u)&&word(p+0x16dc)==(i<eligible?0u:17u));
        }
    }
    for(unsigned i=0;i<8;++i){
        if(i<2){
            enemy[i]->motion.motion.b=original[i];
            memcpy(actor[i]->view.bytes,saved[i],sizeof(saved[i]));
        }else memcpy(actor[i]->view.bytes+0x54a,hp[i],2);
    }
    memcpy(init->heat,heat,sizeof(heat));
    puts("PASS R103 paired taunt, per-owner cue retries, rank timers and a single PL00 award");
    return 0;
}

int main(int argc,char **argv)
{
    CHECK(argc==2);
    gh_disc *disc;
    CHECK(!gh_disc_open(argv[1],&disc));
    size_t room_size,model_size,language_size;
    uint8_t *room_data=load(disc,"st1/r103.dat",&room_size);
    uint8_t *model_data=load(disc,"em/em04.dat",&model_size);
    uint8_t *language_data=load(disc,"etc/core_usa.bin",&language_size);
    CHECK(room_data&&model_data&&language_data);
    CHECK(!check_twin_sample_bounds(model_data,model_size));
    CHECK(!check_twin_pincer_windows(model_data,model_size));
    gh_bundle room_bundle,language;
    gh_bundle_entry ems,idd;
    CHECK(!gh_bundle_open(room_data,room_size,&room_bundle)&&!gh_bundle_find(&room_bundle,"EMS",0,&ems));
    CHECK(!gh_bundle_open(language_data,language_size,&language)&&!gh_id_find_language_data(&language,&idd));
    size_t elf_size=(size_t)gh_disc_boot_elf_size(disc);
    uint8_t *elf=malloc(elf_size);
    CHECK(elf&&!gh_disc_read_boot_elf(disc,0,elf,elf_size));

    gh_heap *heap;
    gh_room_pools pools={0};
    gh_game_init_state *init=calloc(1,sizeof(*init));
    gh_id_state *id=calloc(1,sizeof(*id));
    CHECK(init&&id&&!gh_heap_create(64*1024*1024,&heap));
    CHECK(!gh_game_room_pools_initialize_002a5d80(&pools,&room_bundle,heap));
    gh_game_init_state_initialize(init);
    uint32_t frontier;
    CHECK(!gh_hitarea_objects_construct_001fde00(init,&frontier));
    gh_boot_work work={.room=0x103,.phase569=2,.canonical_rate574=1};
    /* Original Work bit disables enemy SE in this CPU-only fixture. */
    memcpy((uint8_t *)&work+0x5e4,&(uint32_t){0x20000000},4);
    uint8_t save_bytes[GH_CORE_SAVE_BYTES],game_state=0;
    gh_core_save_view save={save_bytes,sizeof(save_bytes)};
    float rate=1;
    CHECK(!gh_core_save_system_init(save)&&!gh_game_init_002a5b18(init,&work,&game_state,&rate,save));
    gh_id_runtime *runtime;
    gh_game_cockpit *cockpit;
    CHECK(!gh_id_system_init_002acc70(id,&idd)&&!gh_id_runtime_create(id,1,&runtime));
    CHECK(!gh_id_runtime_set_path_policy(runtime,GH_ID_PATH_REFERENCE_NEAREST));
    CHECK(!gh_game_cockpit_create(runtime,id,&init->random,&cockpit)&&!gh_game_cockpit_initialize_00140c88(cockpit,save));

    gh_game_math_globals math={0};
    gh_motion_ik_globals ik={0};
    gh_camera_envelope camera={0};
    gh_enemy_node_names names={0};
    CHECK(!gh_game_math_globals_from_elf(&math,elf,elf_size)&&!gh_game_math_static_initialize_003079c8(&math,&work,1,0xffff));
    CHECK(!gh_motion_ik_globals_from_elf(&ik,elf,elf_size)&&!gh_game_camera_envelope_from_elf(&camera,elf,elf_size,&frontier));
    CHECK(!gh_enemy_node_names_from_elf(&names,elf,elf_size));
    gh_game_world_light light={0};
    gh_game_scene_tables actors={0};
    gh_collision_scroll_mutation scroll={0};
    gh_collision_pairs pairs={0};
    gh_game_collision_solids solids={0};
    CHECK(!gh_game_world_light_construct_002d6d80(&light)&&!gh_game_world_light_initialize_with_heap_002d6f40(&light,&room_bundle,heap));
    CHECK(!gh_scene_actors_0012e670(&actors,&room_bundle));
    CHECK(!gh_collision_pairs_construct_002b8ae0(&pairs,heap)&&!gh_collision_pairs_initialize_002b8b50(&pairs));
    gh_game_collision_solids_reset_00134690(&solids);

    gh_stage_slots global_slots={0},room_slots={0};
    gh_game_objects *global,*room_objects;
    int pinned;
    CHECK(!gh_game_objects_create(&global_slots,0,&global)&&!gh_game_objects_create(&room_slots,1,&room_objects));
    CHECK(!gh_stage_slots_reset(&global_slots,heap)&&!gh_stage_slots_reset(&room_slots,heap));
    CHECK(!gh_game_objects_add_pinned_001fece0(room_objects,0x204,model_data,model_size,&pinned)&&pinned);
    CHECK(!gh_game_objects_set_file_extent(room_objects,0x204,model_data,model_size));
    gh_game_prepare prepare={0};
    gh_room_state room;
    uint8_t stop=1,scenario=0,serial=255;
    gh_em_scene_placements em={.stop_flag=&stop};
    int loaded;
    CHECK(!gh_game_prepare_002a5d40(&prepare,save,0x103,&game_state)&&!gh_room_state_select_002bebc8(&prepare,0x103,0,&room));
    CHECK(!gh_em_scene_load_native_00294b98(&em,&room,&ems,&work,0,GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,&loaded)&&loaded);

    gh_em_resource_bindings resource_bindings={
        .em=&em,.room=&room,.room_objects=room_objects,.work=&work,.scenario14=&scenario
    };
    size_t weapon_extent;
    uint8_t *weapon_data=load(disc,"om/om63.dat",&weapon_extent);
    CHECK(weapon_data);
    CHECK(!gh_game_objects_add_pinned_001fece0(global,0x363,weapon_data,weapon_extent,&pinned)&&pinned);
    gh_enemy2a2_node_names heavy_names={0};
    gh_enemy_ems_bindings bindings={.actor={
        .entry={.init=init,.pools=&pools,.global_objects=global,
            .room_objects=room_objects,.work=&work,.room_heap=heap,.packet_heap=heap,
            .fog_rgb=light.scalar+4,.save=save,.scenario14=&scenario,.factory_serial=&serial,
            .policy=GH_STATIC_BINARY32_REFERENCE},
        .cockpit=cockpit,.ik=&ik,.actors=&actors,.atan_coeff=camera.atan_coeff,
        .canonical_rate=&work.canonical_rate574,.solids=&solids,.default_heap=heap,.node_names=&names,
        .shapes={&pairs,&math,GH_STATIC_BINARY32_REFERENCE},
        .numeric_policy=GH_EM_NUMERIC_PCSX2_CHOPZERO_REFERENCE,.weapon_scroll=&scroll
    },.names_2a2=&heavy_names};
    size_t effect_bytes;
    uint8_t *effect_core=load(disc,"etc/core.dat",&effect_bytes);
    gh_game_effects *effects=calloc(1,sizeof(*effects));
    uint8_t *esp=calloc(1,0x100180),*emit=calloc(1,0x26060);
    CHECK(effect_core&&effects&&esp&&emit&&
      !gh_game_effects_initialize_00305a68(effects,esp,0x100180,emit,0x26060,effect_core,effect_bytes,&room_bundle));
    bindings.actor.entry.effects=effects;
    bindings.actor.entry.boot_elf=elf;bindings.actor.entry.boot_elf_bytes=elf_size;
    gh_enemy_ems *owner=NULL;
    gh_em_resource_prefix prefix={0};
    int detail;
    CHECK(!gh_em_resources_00294ca0(&prefix,&resource_bindings)&&prefix.stage==9&&stop==0);
    CHECK(!gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&bindings,&frontier,&detail)&&!owner&&serial==255);

    const uint8_t full_count=room.active[8];
    CHECK(full_count==10);
    room.active[8]=8; /* First registered wave; later waves have independent dependencies. */
    /* Activate the original room rows through the same saved-row flag used by
     * existing R103 factory fixtures; preserve their descriptor fields. */
    for(unsigned i=0;i<room.active[8];++i){
      uint8_t *row=room.active+12+i*24;
      memcpy(row+8,&(uint32_t){word(row+8)&0x7fffffffu},4);
    }
    size_t aux_bytes;uint8_t *aux=load(disc,"em/em20.dat",&aux_bytes);
    CHECK(aux&&!gh_game_objects_add_pinned_001fece0(room_objects,0x220,aux,aux_bytes,&pinned)&&pinned);
    CHECK(!gh_game_objects_set_file_extent(room_objects,0x220,aux,aux_bytes));
    prefix=(gh_em_resource_prefix){0};
    CHECK(gh_em_resources_00294ca0(&prefix,&resource_bindings)==GH_PLACE_UNSUPPORTED);
    CHECK(prefix.stage==5&&prefix.prefix_complete&&prefix.frontier==0x2905d0);
    CHECK(!fesetround(FE_TOWARDZERO));
    gh_scene_placement_status result=gh_enemy_ems_spawn_00294ca0(&owner,&prefix,&room,&bindings,&frontier,&detail);
    if(result)fprintf(stderr,"spawn status%d frontier%08x detail%d row%u\n",result,frontier,detail,prefix.spawn_cursor);
    CHECK(!result&&owner);
    CHECK(!registered_twin_taunt(owner,init,&work,&actors,elf,elf_size));
    for(unsigned stamp=0;stamp<2;++stamp)
        CHECK(!registered_boss_rear(owner,init,&work,elf,elf_size,stamp));
    gh_effect_create_bindings deflect_effects={
        .storage={.effects=effects,.esp=esp,.esp_bytes=0x100180,.emitters=emit,.emitter_bytes=0x26060},
        .work=&work,.random=&init->random,.atan_coeff=camera.atan_coeff};
    for(unsigned stamp=0;stamp<2;++stamp)
        CHECK(!check_r103_twin_standing_death(owner,init,elf,elf_size,effect_core,effect_bytes,&room_bundle,stamp));
    for(unsigned stamp=0;stamp<2;++stamp)
        CHECK(!check_r103_boss_counter70(owner,init,elf,elf_size,stamp,disc,effect_core,effect_bytes,&room_bundle));
    for(unsigned stamp=0;stamp<2;++stamp)
        CHECK(!check_boss_deflect_choice(owner,init,elf,elf_size,stamp));
    for(unsigned stamp=0;stamp<2;++stamp)
        for(unsigned response=0;response<2;++response)
            CHECK(!registered_linked_turn(owner,init,elf,elf_size,stamp,response));
    for(unsigned stamp=0;stamp<2;++stamp)
        CHECK(!registered_linked_voice(owner,init,disc,stamp));
    for(unsigned stamp=0;stamp<2;++stamp)
        CHECK(!registered_boss_square_counter(owner,init,elf,elf_size,stamp));
    for(unsigned stamp=4;stamp<=5;++stamp)for(size_t row=0x8cc;row<=0x8e4;row+=0x18)
        CHECK(!check_arena_front_counter(owner,init,disc,elf,elf_size,stamp,row,&deflect_effects));
    for(unsigned stamp=4;stamp<=5;++stamp)for(size_t row=0x9b0;row<=0x9c0;row+=8)
        CHECK(!check_arena_front_counter(owner,init,disc,elf,elf_size,stamp,row,&deflect_effects));
    for(unsigned stamp=0;stamp<2;++stamp)for(size_t row=0x1238;row<=0x1240;row+=8)
        CHECK(!check_arena_front_counter(owner,init,disc,elf,elf_size,stamp,row,&deflect_effects));
    CHECK(!registered_recovery_wake(owner,init,0,0x1b30,0));
    CHECK(!registered_recovery_wake(owner,init,0,0x1b30,1));
    CHECK(!registered_recovery_wake(owner,init,1,0xec,1));
    CHECK(!registered_recovery_wake(owner,init,1,0x1b4c,1));
    CHECK(!registered_recovery_wake(owner,init,1,0x1b30,1));
    for(unsigned stamp=0;stamp<2;++stamp){
        if(!stamp)CHECK(!registered_boss_bound_take(owner,init,stamp,0x10c0,0));
        const size_t interrupted[]={0x1b4c,0x19c,0x150,0x1ac};
        for(unsigned mirror=0;mirror<=1;mirror++)for(unsigned i=0;i<sizeof(interrupted)/sizeof(*interrupted);i++)
            CHECK(!registered_boss_bound_take(owner,init,stamp,interrupted[i],mirror));
        CHECK(!registered_boss_bound_take(owner,init,stamp,0x1b80,0));
        CHECK(!registered_boss_bound_take(owner,init,stamp,0x1b38,0));
        for(unsigned mirror=0;mirror<=1;mirror++)for(size_t row=0x10e4;row<=0x10ec;row+=8)
            CHECK(!registered_boss_bound_take(owner,init,stamp,row,mirror));
    }
    for(unsigned stamp=0;stamp<8;++stamp){
      gh_game_title_player *actor=NULL;uint32_t handle;
      gh_enemy_ems_live live={0};
      CHECK(!gh_enemy_manager_get_00290868(init,stamp,&actor)&&actor&&
        !gh_enemy_ems_handle_for_actor(owner,actor,&handle)&&
        !gh_enemy_ems_live_at(owner,handle,&live));
      CHECK(!!gh_enemy_ems_r103_em00_take_model(owner,&actor->view)==(stamp==2||stamp==3));
      CHECK(!gh_enemy_ems_unarmed_take_model(owner,&actor->view));
      CHECK(!!gh_enemy_ems_r103_em0a_take_model(owner,&actor->view)==(stamp==4||stamp==5));
      CHECK(!!gh_effect_registered_em0a_charge_owner(live.model,&actor->view)==(stamp==4||stamp==5));
      if(stamp==4||stamp==5){
        gh_enemy_entry *entry=&live.enemy202->entry;
        gh_title_player_view clone=actor->view;
        CHECK(!gh_effect_registered_em0a_charge_owner(live.model,&clone));
        ++entry->resource.source.generation;
        CHECK(!gh_effect_registered_em0a_charge_owner(live.model,&actor->view));
        --entry->resource.source.generation;
        entry->initialize.model.occurrence=1;
        CHECK(!gh_effect_registered_em0a_charge_owner(live.model,&actor->view));
        entry->initialize.model.occurrence=2;
        CHECK(gh_effect_registered_em0a_charge_owner(live.model,&actor->view));
        CHECK(!check_r103_pair_drop(live.enemy202));
      }
      if(stamp==2||stamp==3||stamp==6||stamp==7){
        CHECK(!check_r103_shockwave_clips(owner,init,stamp));
        CHECK(!check_r103_pair_drop(live.enemy202));
      }
      if(stamp==2||stamp==3){
        gh_enemy_entry *entry=&live.enemy202->entry;
        const gh_enemy_request request=entry->request;
        for(unsigned wrong=0;wrong<4;++wrong){
          if(wrong==0)entry->request.dependency_kind=0x20a;
          if(wrong==1)entry->request.entry_number=4;
          if(wrong==2)entry->request.appearance=0;
          if(wrong==3)entry->request.flags=0;
          CHECK(!gh_enemy_ems_r103_em00_take_model(owner,&actor->view));
          entry->request=request;
        }
      }
    }
    for(unsigned stamp=2;stamp<=3;++stamp){
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,15,0x37,UINT32_MAX,0,0x3f800000,15,93));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,15,0x37,UINT32_MAX,0,0x3fc00000,22,90));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,15,0x3d,UINT32_MAX,0,0x3f800000,15,93));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,2,30,0x3e,UINT32_MAX,0,0x3f800000,30,90));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,2,30,0x3e,UINT32_MAX,0,0x3fc00000,45,85));
    }
    for(unsigned stamp=0;stamp<2;++stamp){
      /* 21A738 authors 15. 260C4C truncates 15 * 1.5 to 22 before
       * collision. Rank 1 at normal difficulty removes 10 HP once. */
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,15,0x37,UINT32_MAX,0,0x3fc00000,22,45));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,2,30,0x3e,UINT32_MAX,0,0x3f800000,30,90));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,2,30,0x3e,UINT32_MAX,0,0x3fc00000,45,85));
    }
    for(unsigned stamp=6;stamp<=7;++stamp){
      /* 21FD50's first and second contacts use the published power even
       * if the source has already left its 6C4 clip. */
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,5,0x3d,UINT32_MAX,0,0x3f800000,5,98));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,10,0x3e,UINT32_MAX,0,0x3f800000,10,96));
    }
    /* 232A3C wide kick and 224194 charge publish 42/F6 and 42/F5.
     * Stamp4 advances its AI and loses its old multiplier before Take.
     * Stamp5 keeps the original 4500p1 or 1A00p3. */
    CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,5,0,15,0x3d,UINT32_MAX,0,0x3f800000,15,93));
    CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,4,0,20,0x37,UINT32_MAX,0,0x3f800000,20,91));
    /* The registered EM04 MD2 1500p1 publishes
     * Give20/3E/F6 (quarter retained) and Give20/3C/F6 (unsplit).
     * Stamp4 advances AI after publication; stamp5 keeps the issuing move.
     * Exercise both owners and their committed 1.5x power through real
     * Give/collision/Take, all refusals, sound retry and ELF reactions. */
    for(unsigned stamp=4;stamp<=5;++stamp){
      /* R103 EM0A retained default3E, same 15+5 split after source AI advances. */
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,20,0x3e,UINT32_MAX,0,0x3f800000,20,93));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,20,0x3c,0,0xf6,0x3f800000,20,91));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,20,0x3c,0,0xf6,0x3fc00000,30,86));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,20,0x3e,0,0xf6,0x3f800000,20,93));
      CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,20,0x3e,0,0xf6,0x3fc00000,30,90));
    }
    CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,5,0x29,20,0x42,0,0xf6,0x3f800000,20,93));
    CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,4,0x29,20,0x42,0,0xf6,0x3fc00000,30,90));
    CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,5,10,40,0x42,0,0xf5,0x3f800000,40,86));
    CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,4,10,40,0x42,0,0xf5,0x3fc00000,60,80));
    for(unsigned i=4;i<=5;i++)CHECK(!check_r103_md2_mirror(owner,init,elf,elf_size,i,disc));
    CHECK(!check_r103_ground_charge(owner,init));
    for(unsigned i=0;i<3;i++)CHECK(!check_registered_roulette(owner,init,&work,elf,elf_size,i));
    CHECK(!check_r103_effect19_take(disc,owner,&bindings.actor,elf,elf_size));
    for(unsigned i=2;i<=7;i++)CHECK(!check_r103_melee_followup(owner,init,i));
    for(unsigned i=2;i<=3;i++)CHECK(!check_r103_md0_guard_retake(owner,init,i));
    CHECK(!check_r103_wave_em03_air_pcm(owner,init,disc));
    CHECK(!check_r103_wave_em03_fall_retake(owner,init,6));
    for(unsigned i=2;i<=3;i++)CHECK(!check_r103_opening_md0_counter_rank2(owner,init,i));
    CHECK(!check_r103_md0_wake_exclusive(owner,init));
    for(unsigned i=6;i<=7;i++)CHECK(!check_r103_md1_critical(owner,init,i,disc));
    CHECK(!check_r103_md1_standing_death_sample(owner,init));
    CHECK(!check_r103_md1_counter_retake(owner,&bindings.actor));
    for(unsigned i=0;i<2;i++)for(int swing=0;swing<=1;swing++)
        CHECK(!check_arena_recoil_contact(owner,init,elf,elf_size,i,&deflect_effects,swing));
    CHECK(!check_arena_recoil_contact(owner,init,elf,elf_size,0,&deflect_effects,2));
    CHECK(!check_arena_recoil_contact(owner,init,elf,elf_size,0,&deflect_effects,3));
    CHECK(!check_r103_md1_ordinary_counter(owner,&bindings.actor));
    CHECK(!check_r103_md1_front_wave_counter(owner,&bindings.actor,elf,elf_size));
    CHECK(!check_r103_md2_reaction_take(owner,&bindings.actor,0));
    CHECK(!check_r103_md2_reaction_take(owner,&bindings.actor,1));
    CHECK(!check_r103_md2_reaction_take(owner,&bindings.actor,2));
    for(unsigned i=4;i<=5;i++){
        CHECK(!check_arena_md2_trail_retirement(owner,init,elf,elf_size,effect_core,effect_bytes,&room_bundle,i));
        CHECK(!check_r103_md2_flip_lethal(owner,init,i,&deflect_effects));
        CHECK(!check_r103_md2_amplified(owner,init,i,disc,elf,elf_size,i==4?1:2));
        if(i==4)CHECK(!check_r103_md2_amplified(owner,init,i,disc,elf,elf_size,3));
    }
    CHECK(!check_r103_md2_charge_critical(owner,init,disc,elf,elf_size));
    CHECK(!check_r103_md2_reverse_critical(owner,init,disc,elf,elf_size,effect_core,effect_bytes,&room_bundle));
    CHECK(!check_r103_md2_recoil_effect(owner,init,elf,elf_size,effect_core,effect_bytes,&room_bundle));
    CHECK(!check_r103_md2_front(owner,init,elf,elf_size,4));
    CHECK(!check_r103_md2_front(owner,init,elf,elf_size,5));
    CHECK(!check_r103_md2_timed(owner,init,elf,elf_size,&deflect_effects,disc));
    CHECK(!check_r103_md2_air(owner,init,elf,elf_size,&deflect_effects,disc,0));
    CHECK(!check_r103_md2_air(owner,init,elf,elf_size,&deflect_effects,disc,1));
    for(unsigned stamp=0;stamp<2;stamp++)for(unsigned odd=0;odd<2;odd++)
        for(unsigned mirror=0;mirror<2;mirror++)
            CHECK(!check_boss_stun(owner,init,elf,elf_size,effect_core,effect_bytes,&room_bundle,stamp,odd,mirror));
    for(unsigned stamp=0;stamp<2;stamp++)
        CHECK(!registered_em14_amplified(owner,init,disc,elf,elf_size,&deflect_effects,stamp));
    for(unsigned stamp=0;stamp<2;++stamp)
        CHECK(!registered_twin_heat_thrust(owner,init,disc,elf,elf_size,&deflect_effects,stamp));
    CHECK(!check_r103_em14_fall_take(owner,init,elf,elf_size,&deflect_effects,disc));
    /* Reopen the two original deferred rows after the first-wave checks.
     * SetEm must retain the EM04 MD0 owner while TXE0 selects EM27. */
    room.active[8]=full_count;
    for(unsigned stamp=8;stamp<10;++stamp){
        gh_enemy_ems_set_call set={0};gh_game_title_player *actor=NULL;
        CHECK(!gh_enemy_ems_set_002952d0(owner,&set,(uint8_t)stamp,&actor,&frontier)&&actor&&set.index==stamp);
        const gh_actor_model *model=gh_enemy_ems_r103_em00_take_model(owner,&actor->view);
        CHECK(model&&gh_enemy_entry_model_is_r103_balcony(model)&&word(actor->view.bytes+0x564)==0x227);
        CHECK(!gh_enemy_ems_unarmed_take_model(owner,&actor->view));
        uint8_t *p=actor->view.bytes;uint32_t drop=word(p+0x560);
        memcpy(p+0x560,&(uint32_t){0},4);
        CHECK(!gh_enemy_ems_r103_em00_take_model(owner,&actor->view));
        memcpy(p+0x560,&drop,4);
        p[0x1650]=24;
        CHECK(!gh_enemy_ems_r103_em00_take_model(owner,&actor->view));
        p[0x1650]=10;
        CHECK(!balcony_strike_ledger(owner,init,actor));
        CHECK(!check_balcony_leap_critical(disc,owner,init,actor,effect_core,effect_bytes,&room_bundle));
        for(unsigned mirror=0;mirror<2;mirror++){
            CHECK(!balcony_activation(owner,init,actor,mirror,RELEASE_GRAB,0));
            CHECK(!balcony_activation(owner,init,actor,mirror,RELEASE_RECOVERY,0));
            CHECK(!balcony_activation(owner,init,actor,mirror,RELEASE_RECOVERY,0x138));
            const enum release_track track=stamp==8?RELEASE_HIGH:RELEASE_SHORT;
            CHECK(!balcony_activation(owner,init,actor,mirror,track,0));
            CHECK(!balcony_activation(owner,init,actor,mirror,track,stamp==8?0x150:0x50c));
            CHECK(!balcony_activation(owner,init,actor,mirror,track,stamp==8?0x2e8:0x2e0));
            CHECK(!balcony_activation(owner,init,actor,mirror,RELEASE_FINISH,stamp==8?0x2e8:0x2e0));
            CHECK(!balcony_activation(owner,init,actor,mirror,track,0x5f0));
            CHECK(!balcony_activation(owner,init,actor,mirror,track,mirror?0x5e8:0x5e0));
            const unsigned partner_rows[]={0x6b8,0x138,0xc0,0x39c,0x3b4,0x3a4,0x3ec,0x1ac};
            for(unsigned i=0;i<sizeof(partner_rows)/sizeof(*partner_rows);++i)
                CHECK(!balcony_partner(owner,init,actor,elf,elf_size,mirror,partner_rows[i]));
            CHECK(!balcony_contact(disc,owner,init,actor,mirror,0x2e0,0,1));
            CHECK(!balcony_contact(disc,owner,init,actor,mirror,0x39c,0,1));
            CHECK(!balcony_contact(disc,owner,init,actor,mirror,0x39c,0,0));
            CHECK(!balcony_contact(disc,owner,init,actor,mirror,0x138,0,0));
            CHECK(!balcony_contact(disc,owner,init,actor,mirror,0x138,1,0));
            CHECK(!balcony_contact(disc,owner,init,actor,mirror,0x6b8,1,0));
            CHECK(!balcony_contact(disc,owner,init,actor,mirror,0x144,1,0));
            if(!mirror)CHECK(!balcony_contact(disc,owner,init,actor,0,0x1b8,0,0));
            CHECK(!balcony_contact(disc,owner,init,actor,mirror,0x2e8,0,0));
            CHECK(!balcony_contact(disc,owner,init,actor,mirror,0x50c,0,0));
            CHECK(!balcony_contact(disc,owner,init,actor,mirror,0x50c,1,0));
        }
        CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,2,60,0x3f,UINT32_MAX,0,0x3f800000,60,80));
        CHECK(!verify_registered_unarmed_take(owner,&bindings.actor,elf,elf_size,stamp,0,15,0x3d,UINT32_MAX,0,0x3f800000,15,93));
    }
    for(unsigned stamp=8;stamp<=9;stamp++)CHECK(!check_r103_balcony_escape(disc,owner,&bindings.actor,elf,elf_size,stamp));
    for(unsigned stamp=8;stamp<=9;stamp++)CHECK(!check_r103_escape_counter(owner,&bindings.actor,elf,elf_size,stamp,effect_core,effect_bytes,&room_bundle));
    CHECK(!registered_r103_escape_counter_voices(owner,init,disc,elf,elf_size,8));
    CHECK(!check_r103_counter_body(disc,owner,&bindings.actor,elf,elf_size,effect_core,effect_bytes,&room_bundle));
    for(unsigned stamp=8;stamp<=9;stamp++)
        CHECK(!check_r103_rear_retaken(disc,owner,init,stamp,effect_core,effect_bytes,&room_bundle));
    CHECK(!check_r103_md1_deflect(disc,owner,&bindings.actor,elf,elf_size,&deflect_effects));
    CHECK(!check_r103_md1_borrowed_sequence(disc,&owner,&bindings.actor,elf,elf_size));
    CHECK(!gh_enemy_ems_release_native(&owner,&frontier));
    puts("PASS R103 registered EM00 Take3D/15 uses existing consumer; owner/clone/parameters and repeated commit guarded");
    return 0;
}

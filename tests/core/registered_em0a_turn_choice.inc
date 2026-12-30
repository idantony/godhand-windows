#include "approach_sample_fixture.h"
/* The R102 exit guard is another registered EM0A. Exercise both sites
 * in 214298 with the two real MD2 rows and a deterministic 26B1E8
 * override. Stop at the downstream fade to inspect the chosen state. */
static int check_em0a_turn_choice(const gh_enemy_actor_bindings *bindings,
    gh_game_title_player *player,const void *elf,size_t elf_size,const gh_effect_create_bindings *effects)
{
    gh_enemy_actor_bindings b=*bindings;
    const uint16_t room=b.entry.work->room;
    const gh_game_mt random=b.entry.init->random;
    b.entry.work->room=0x102;
    b.entry.boot_elf=elf;
    b.entry.boot_elf_bytes=elf_size;
    gh_enemy_actor *enemy=calloc(1,sizeof(*enemy));
    CHECK(enemy);
    gh_enemy_request request={.object_kind=0x202,.dependency_kind=0x20a,
        .entry_number=19,.appearance=3,.position_xyz={0x447a0000,0,0x447a0000}};
    gh_game_title_player *actor=NULL;
    CHECK(!gh_enemy_actor_enter_002905d0(enemy,&b,&request,0,0,&actor)&&actor==&enemy->entry.object);
    gh_actor_motion *motion=&enemy->motion.motion;
    const gh_object_view *res=&enemy->entry.resource;
    uint8_t *p=actor->view.bytes;
    CHECK(gh_actor_motion_registered_em0a_resource(&motion->b));
    for(unsigned mirror=0;mirror<2;++mirror){
        p[0x17c3]=(uint8_t)mirror;
        const size_t row=mirror?0x864:0x85c;
        gh_actor_motion_call open={0};
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&open,motion,&motion->b,
            word(res->bytes+row),word(res->bytes+row+4),0,5,mirror?2:0,1));
        CHECK(!gh_actor_motion_call_step_002a8578(&open)&&motion->sequence_valid);
        const gh_actor_motion saved=*motion;
        for(unsigned trial=0;trial<9;++trial){
            *motion=saved;
            memcpy(p+0x2f4,&(uint32_t){0x00010800},4);
            memcpy(p+0x16d0,&(uint32_t){0x04200102},4);
            memcpy(p+0x16c0,&(uint32_t){0x3f800000},4);
            memcpy(p+0x1704,&(uint32_t){0x7fc00000},4);
            memset(p+0x16d8,0,4);
            enemy->timers.room_weapon_handle=0;
            if(trial==2)motion->original_call.complete=0;
            if(trial==3)motion->original_call.blend_frames=10;
            if(trial==4)motion->original_call.candidate_offset+=4;
            if(trial==5)motion->original_call.release_previous=0;
            if(trial==6)motion->b.borrowed_resource_handle=1;
            if(trial==7)enemy->timers.room_weapon_handle=1;
            if(trial==8)motion->original_call.flags^=2;
            gh_enemy202_move frame={.stage=10,.dispatch_pc=0x20f3c0,
                .pending_ai_pc=0x214298,.substate67_stage=trial==1?59:56};
            const gh_game_mt before=b.entry.init->random;
            gh_actor_motion_status status=gh_enemy202_move_00208be0(&frame,enemy,&player->view,elf,elf_size);
            CHECK(status&&!memcmp(&before,&b.entry.init->random,sizeof(before)));
            if(trial<2)CHECK(frame.frontier==0x26ea50&&frame.substate67_stage==5&&word(p+0x2f4)==0x1300);
            else CHECK(frame.frontier==0x262aa8&&word(p+0x2f4)==0x00010800);
        }
        *motion=saved;
    }
    /* Every caller uses the original blend10 and releases the old SEQ.
     * Retain the same resource through the actual choice and fade tail. */
    static const struct { unsigned pc,stage,mode,row; } sites[]={
        {0x211c08,46,0x10000,0x828},{0x211c08,46,0x30000,0x830},
        {0x2130c8,188,0x10500,0x830},{0x213710,79,0x10600,0x840},
        {0x213ea8,209,0x10700,0x838}
    };
    for(unsigned i=0;i<sizeof(sites)/sizeof(*sites);++i){
        const size_t row=sites[i].row;
        memcpy(p+0x2f4,&sites[i].mode,4);
        memcpy(p+0x16c0,&(uint32_t){0x3f800000},4);
        memcpy(p+0x1704,&(uint32_t){0x7fc00000},4);
        gh_actor_motion_call open={0};
        CHECK(!gh_actor_motion_call_open_parameters_002a8578(&open,motion,&motion->b,
            word(res->bytes+row),word(res->bytes+row+4),0,10,2,1));
        CHECK(!gh_actor_motion_call_step_002a8578(&open)&&motion->sequence_valid);
        if (sites[i].pc == 0x213710 || sites[i].pc == 0x211c08 || sites[i].pc == 0x2130c8)
          CHECK(sample_approach_before_choice(motion));
        const gh_game_mt before=b.entry.init->random;
        gh_enemy202_move frame={.stage=10,.dispatch_pc=0x20f3c0,
            .pending_ai_pc=sites[i].pc,.substate67_stage=sites[i].stage};
        gh_actor_motion_status status=gh_enemy202_move_00208be0(&frame,enemy,&player->view,elf,elf_size);
        if(!status||frame.frontier!=0x26ea50||word(p+0x2f4)!=0x1300)
            fprintf(stderr,"MD2 %x status %d frontier %x stage %u mode %x\n",sites[i].pc,status,
                frame.frontier,frame.substate67_stage,word(p+0x2f4));
        CHECK(status&&frame.frontier==0x26ea50&&frame.substate67_stage==5&&word(p+0x2f4)==0x1300&&
            !memcmp(&before,&b.entry.init->random,sizeof(before)));
    }
    /* 436690[2] and 4366E0[8] choose 840/844 on a registered MD2.
     * A mismatched resumed pair must not fall through to another MD. */
    const float dest[4]={1000,0,1012,1};
    memcpy(p+0x16a0,dest,16);memcpy(p+0x16b0,dest,16);
    memcpy(p+0x16c4,&(uint32_t){2},4);
    memcpy(p+0x16c0,&(float){60},4);
    memcpy(p+0x16d0,&(uint32_t){0x04008000},4);
    memcpy(p+0x2f4,&(uint32_t){0x1300},4);
    memcpy(p+0x104,&(float){0},4);
    p[0x17c3]=0;
    for(unsigned bad=0;bad<3;bad++){
        gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x218c48};
        if(!bad)motion->b.borrowed_resource_handle=1;
        if(bad==1)p[0x2f6]=1;
        if(bad==2)enemy->timers.room_weapon_handle=1;
        CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,elf_size)&&
            denied.frontier==0x218c48&&!denied.substate67_motion.active);
        p[0x2f6]=0;enemy->timers.room_weapon_handle=0;motion->b.borrowed_resource_handle=0;
    }
    gh_enemy202_move walk={.stage=10,.pending_ai_pc=0x218c48};
    const int walked=gh_enemy202_move_00208be0(&walk,enemy,&player->view,elf,elf_size);
    const gh_actor_motion_call *call=&walk.substate67_motion;
    CHECK(walked&&walk.frontier==0x26ea50&&word(p+0x2f4)==0x11300&&
        call->complete&&call->release_previous&&call->blend_frames==10&&
        call->motion_offset==word(res->bytes+0x840)&&call->candidate_offset==word(res->bytes+0x844));
    gh_enemy202_move next={.stage=10,.pending_ai_pc=0x218c48};
    CHECK(gh_enemy202_move_00208be0(&next,enemy,&player->view,elf,elf_size)&&
        next.frontier==0x26ea50&&!next.substate67_motion.active&&word(p+0x2f4)==0x11300);
    /* 436690[6] returns home through the same pair as mode 2. */
    memcpy(p+0x16c4,&(uint32_t){6},4);
    memcpy(p+0x2f4,&(uint32_t){0x1300},4);
    gh_enemy202_move home={.stage=10,.pending_ai_pc=0x218c48};
    CHECK(gh_enemy202_move_00208be0(&home,enemy,&player->view,elf,elf_size)&&
        home.frontier==0x26ea50&&word(p+0x2f4)==0x11300&&home.substate67_motion.complete&&
        home.substate67_motion.motion_offset==word(res->bytes+0x840)&&
        home.substate67_motion.candidate_offset==word(res->bytes+0x844));
    for(unsigned bad=0;bad<3;bad++){
        gh_enemy202_move denied={.stage=10,.pending_ai_pc=0x218c48};
        if(!bad)motion->original_call.blend_frames=5;
        if(bad==1)enemy->timers.room_weapon_handle=1;
        if(bad==2)motion->b.borrowed_resource_handle=1;
        CHECK(gh_enemy202_move_00208be0(&denied,enemy,&player->view,elf,elf_size)&&
            denied.frontier==0x218c48&&!denied.substate67_motion.active);
        motion->original_call.blend_frames=10;enemy->timers.room_weapon_handle=0;motion->b.borrowed_resource_handle=0;
    }
    gh_enemy202_move returning={.stage=10,.pending_ai_pc=0x218c48};
    CHECK(gh_enemy202_move_00208be0(&returning,enemy,&player->view,elf,elf_size)&&
        returning.frontier==0x26ea50&&!returning.substate67_motion.active&&word(p+0x2f4)==0x11300);
    /* 211550 and 2119AC both pass t1=0 to release via 2A85B8. Keep the
     * issued pair when the next update resumes the home animation. */
    float saved_pos[4];
    memcpy(saved_pos,player->view.alias_f0,16);
    for(unsigned turning=0;turning<2;turning++){
        const unsigned row=turning?0x830:0x828;
        const uint32_t phase=turning?0x30300:0x10300;
        const float far_target[4]={turning?1032:1000,0,turning?1000:1032,1};
        memcpy(player->view.alias_f0,far_target,16);
        memcpy(p+0x2f4,&(uint32_t){phase-0x10000},4);
        memcpy(p+0x16c0,&(float){0},4);memcpy(p+0x16ec,&(uint32_t){0},4);
        memcpy(p+0x618,&(float){1024},4);memcpy(p+0x104,&(float){0},4);
        gh_enemy202_move idle={.stage=10,.pending_ai_pc=0x2112f0};
        CHECK(gh_enemy202_move_00208be0(&idle,enemy,&player->view,elf,elf_size)&&
            idle.frontier==0x26ea50&&word(p+0x2f4)==phase&&idle.substate67_motion.complete&&
            idle.substate67_motion.release_previous&&motion->motion.offset==word(res->bytes+row)&&
            motion->sequence_offset==word(res->bytes+row+4));
        motion->original_call.release_previous=0;
        gh_enemy202_move invalid={.stage=10,.pending_ai_pc=0x2112f0};
        CHECK(gh_enemy202_move_00208be0(&invalid,enemy,&player->view,elf,elf_size)&&
            invalid.frontier==0x2112f0&&!invalid.substate67_motion.active&&word(p+0x2f4)==phase);
        motion->original_call.release_previous=1;
        gh_enemy202_move continuing={.stage=10,.pending_ai_pc=0x2112f0};
        CHECK(gh_enemy202_move_00208be0(&continuing,enemy,&player->view,elf,elf_size)&&
            continuing.frontier==0x26ea50&&!continuing.substate67_motion.active&&word(p+0x2f4)==phase);
    }
    memcpy(player->view.alias_f0,saved_pos,16);
    memcpy(p+0x16c4,&(uint32_t){2},4);
    /* 437170 -> 21CD78 for every EM0A. Select one of the four
     * variants on both sides of the distance threshold at rank one. */
    const uint16_t rows[2][4]={{0x93c,0x8d8,0x918,0x8cc},{0x8cc,0x8cc,0x924,0x930}};
    original_motion_release_fixture release={.effects=effects,.actor=&actor->view};
    motion->b.effect=original_motion_release;motion->b.context=&release;
    uint8_t saved_heat[2];
    memcpy(saved_heat,b.entry.save.bytes+0x1c,2);memset(b.entry.save.bytes+0x1c,0,2);
    for(unsigned i=0;i<8;i++){
        gh_game_mt expected;
        uint32_t draw;
        for(unsigned seed=0;;seed++){
            CHECK(seed<200);
            gh_game_mt_seed_0030f2b0(&b.entry.init->random,seed);
            expected=b.entry.init->random;
            CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
            if((draw&3)==(i&3))break;
        }
        memcpy(p+0x2f4,&(uint32_t){0x1500},4);
        memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
        memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
        memcpy(p+0x618,&(float){i<4?2.6f:2.89f},4);
        memcpy(p+0x760,&(float){0},4);
        gh_enemy202_move strike={.stage=10,.pending_ai_pc=0x21a538};
        if(!i){
            const gh_game_mt before=b.entry.init->random;
            for(unsigned bad=0;bad<4;bad++){
                if(!bad)p[0x2f7]=1;
                if(bad==1)p[0x2f6]=1; /* walk pair */
                if(bad==2)motion->b.borrowed_resource_handle=1;
                if(bad==3)enemy->timers.room_weapon_handle=1;
                gh_enemy202_move invalid={.stage=10,.pending_ai_pc=0x21a538};
                CHECK(gh_enemy202_move_00208be0(&invalid,enemy,&player->view,elf,elf_size)&&
                    invalid.frontier==0x21a538&&!invalid.substate67_motion.active&&
                    !memcmp(&before,&b.entry.init->random,sizeof(before)));
                p[0x2f7]=p[0x2f6]=0;motion->b.borrowed_resource_handle=0;enemy->timers.room_weapon_handle=0;
            }
        }
        if(i==2){
            release.reject=1;
            CHECK(gh_enemy202_move_00208be0(&strike,enemy,&player->view,elf,elf_size)&&
                strike.frontier==0x306200&&!strike.substate67_motion.complete&&
                !memcmp(&expected,&b.entry.init->random,sizeof(expected)));
        }
        const int result=gh_enemy202_move_00208be0(&strike,enemy,&player->view,elf,elf_size);
        const size_t clip=rows[i/4][i&3];
        const gh_actor_motion_call *opened=&strike.substate67_motion;
        CHECK(result&&strike.frontier==0x26ea50&&word(p+0x2f4)==0x11500&&
            opened->complete&&opened->release_previous&&opened->blend_frames==10&&
            opened->motion_offset==word(res->bytes+clip)&&opened->candidate_offset==word(res->bytes+clip+4)&&
            !memcmp(&expected,&b.entry.init->random,sizeof(expected)));
        gh_enemy202_move continuation={.stage=10,.pending_ai_pc=0x21a538};
        CHECK(gh_enemy202_move_00208be0(&continuation,enemy,&player->view,elf,elf_size)&&
            continuation.frontier==0x26ea50&&!continuation.substate67_motion.active&&
            !memcmp(&expected,&b.entry.init->random,sizeof(expected)));
    }
    CHECK(release.completed&&release.attempts==release.completed+1);
    /* 234D30 uses C5C with either original SEQ. Rank is sampled on
     * entry only. Keep the active pair when the live rank changes. */
    for(unsigned high=0;high<2;high++){
        const uint16_t heat=high?0x7fff:0;
        memcpy(b.entry.save.bytes+0x1c,&heat,2);
        memcpy(p+0x2f4,&(uint32_t){0x4b00},4);
        memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
        memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
        p[0x17c3]=(uint8_t)high;
        const gh_game_mt before=b.entry.init->random;
        if(!high)for(unsigned bad=0;bad<4;bad++){
            if(!bad)motion->b.borrowed_resource_handle=1;
            if(bad==1)p[0x2f6]=1;
            if(bad==2)p[0x2f7]=1;
            if(bad==3)enemy->timers.room_weapon_handle=1;
            gh_enemy202_move denial={.stage=10,.pending_ai_pc=0x234d30};
            CHECK(gh_enemy202_move_00208be0(&denial,enemy,&player->view,elf,elf_size)&&
                denial.frontier==0x234d30&&!denial.substate67_motion.active&&
                !memcmp(&before,&b.entry.init->random,sizeof(before)));
            p[0x2f7]=p[0x2f6]=0;motion->b.borrowed_resource_handle=0;enemy->timers.room_weapon_handle=0;
        }
        for(unsigned step=0;step<2;step++){
            if(step)memcpy(b.entry.save.bytes+0x1c,&(uint16_t){high?0:0x7fff},2);
            gh_enemy202_move grab={.stage=10,.pending_ai_pc=0x234d30};
            const int status=gh_enemy202_move_00208be0(&grab,enemy,&player->view,elf,elf_size);
            if(grab.frontier!=0x26ea50)fprintf(stderr,"MD2 grab rank%u step%u status%d pc%X phase%u state%X\n",
                high,step,status,grab.frontier,grab.substate67_stage,word(p+0x2f4));
            CHECK(status&&grab.frontier==0x26ea50&&word(p+0x2f4)==0x14b00&&
                (step?!grab.substate67_motion.active:grab.substate67_motion.complete)&&
                motion->motion.offset==word(res->bytes+0xc5c)&&motion->sequence_offset==word(res->bytes+(high?0xc64:0xc60))&&
                motion->original_call.blend_frames==10&&motion->original_call.release_previous&&
                motion->original_call.flags==2*high&&word(p+0x5f0)==(high?39u:29u)-step&&
                word(p+0x5f4)==29u-step&&(word(p+0x16d0)&0x800000)&&
                !memcmp(&before,&b.entry.init->random,sizeof(before)));
        }
    }
    puts("PASS registered MD2 C5C grab, both rank pairs, mirror and tracking through rank change");
    /* Each actual dispatch table advances MT once. Select every row
     * with bit 31 set so a signed remainder cannot silently select B84. */
    for(unsigned c=0;c<2;++c){
        const unsigned count=c?6:9,pc=c?0x23c620:0x23b968,mode=c?0x6c00:0x6b00;
        for(unsigned i=0;i<count;++i){
            gh_game_mt expected;uint32_t draw;
            for(unsigned seed=0;;++seed){
                CHECK(seed<400);
                gh_game_mt_seed_0030f2b0(&b.entry.init->random,seed);
                expected=b.entry.init->random;
                CHECK(!gh_game_mt_next_0030f348(&expected,&draw));
                if((draw>>31)&&draw%count==i)break;
            }
            const size_t row=0xb84+8*i;
            const unsigned mirror=i&1;
            memcpy(p+0x2f4,&mode,4);p[0x17c3]=(uint8_t)mirror;
            memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
            memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
            if(!i){
                gh_enemy202_move reject={.stage=10,.pending_ai_pc=pc};
                const gh_game_mt before=b.entry.init->random;
                motion->b.borrowed_resource_handle=1;
                CHECK(gh_enemy202_move_00208be0(&reject,enemy,&player->view,elf,elf_size)&&
                    reject.frontier==pc&&!reject.substate67_motion.active&&
                    !memcmp(&before,&b.entry.init->random,sizeof(before)));
                motion->b.borrowed_resource_handle=0;
            }
            for(unsigned step=0;step<2;step++){
                gh_enemy202_move wait={.stage=10,.pending_ai_pc=pc};
                const int rc=gh_enemy202_move_00208be0(&wait,enemy,&player->view,elf,elf_size);
                if(wait.frontier!=0x26ea50)fprintf(stderr,"MD2 wait %X row%zX step%u pc%X stage%u status%d\n",
                    mode,row,step,wait.frontier,wait.substate67_stage,rc);
                CHECK(rc&&wait.frontier==0x26ea50&&word(p+0x2f4)==(mode|0x10000)&&
                    (step?!wait.substate67_motion.active:wait.substate67_motion.complete)&&
                    motion->motion.offset==word(res->bytes+row)&&motion->sequence_offset==word(res->bytes+row+4)&&
                    motion->original_call.blend_frames==10&&motion->original_call.flags==2*mirror&&
                    motion->original_call.release_previous&&!memcmp(&expected,&b.entry.init->random,sizeof(expected)));
            }
        }
    }
    puts("PASS MD2 23BC30 and 23C9F8 all 15 unsigned choices, original pairs, both mirrors and continuation");
    memcpy(b.entry.save.bytes+0x1c,saved_heat,2);
    puts("PASS registered unarmed MD2 selector at both distances, release retry and continuation");
    /* Keep the outer fixture's manager slot 19. Present the R102 stamp
     * and appearance only for Move, then restore both before shutdown. */
    const gh_enemy_request previous=enemy->entry.request;
    const uint32_t saved_mode=word(p+0x16c4);
    enemy->entry.request.entry_number=2;enemy->entry.request.appearance=5;
    memcpy(p+0x640,&(uint16_t){2},2);p[0x1650]=5;memset(p+0x16c4,0,4);
    memcpy(b.entry.save.bytes+0x1c,&(uint16_t){1631},2);
    gh_game_mt_seed_0030f2b0(&b.entry.init->random,1);
    memcpy(p+0x2f4,&(uint32_t){0x1500},4);
    memcpy(p+0x16d0,&(uint32_t){0x04200002},4);
    memcpy(p+0x16d4,&(uint32_t){0x08000000},4);
    memcpy(p+0x618,&(float){2},4);
    memset(p+0x760,0,4);p[0x17c3]=0;
    gh_enemy202_move timed={.stage=10,.pending_ai_pc=0x21a538};
    const int rc=gh_enemy202_move_00208be0(&timed,enemy,&player->view,elf,elf_size);
    CHECK(rc&&timed.frontier==0x26ea50&&timed.reaction_resource_offset==0x8e4&&
        motion->original_call.complete&&motion->original_call.release_previous&&
        motion->original_call.blend_frames==10&&motion->sequence_offset==word(res->bytes+0x8e8)&&
        gh_effect_registered_md2_attack_record(&enemy->entry.initialize.model.model,&actor->view,0));
    motion->original_call.release_previous=0;
    CHECK(!gh_effect_registered_md2_attack_record(&enemy->entry.initialize.model.model,&actor->view,0));
    motion->original_call.release_previous=1;
    memcpy(b.entry.save.bytes+0x1c,saved_heat,2);
    enemy->entry.request=previous;
    memcpy(p+0x640,&(uint16_t){previous.entry_number},2);p[0x1650]=previous.appearance;
    memcpy(p+0x16c4,&saved_mode,4);
    CHECK(!gh_enemy_actor_shutdown_native(enemy));
    free(enemy);
    b.entry.work->room=room;
    b.entry.init->random=random;
    puts("PASS EM0A registered MD2 locomotion choice, idle, approach, chase, both turns and modes 2/6 walk with resume");
    return 0;
}

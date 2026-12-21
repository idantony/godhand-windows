typedef struct {uint32_t flags[2];gh_game_scene_tables empty_scene;} linked_voice_environment;
static gh_voice_status linked_voice_probe(void *context,const float position[4],int update,
    gh_se_attached_environment *env,uint32_t *pc)
{
    (void)position;(void)update;*pc=0;
    linked_voice_environment *observed=context;
    *env=(gh_se_attached_environment){.output_mode=1,.gain64_bits=0x3f800000,.se_level_q8=0x5a00,
        .listener_matrix_d0={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000},
        .sound_flags_ac=observed->flags,.sound_flags_b0=observed->flags+1,
        .scene_tables=&observed->empty_scene};
    return GH_VOICE_OK;
}
typedef struct {unsigned calls,selection;} linked_voice_random;
static inline gh_voice_status linked_voice_draw(void *context,uint32_t *draw,uint32_t *pc)
{
    linked_voice_random *random=context;++random->calls;*draw=random->selection;*pc=0;
    return GH_VOICE_OK;
}

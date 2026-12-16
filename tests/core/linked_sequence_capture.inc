typedef struct {const gh_motion_sound_request *request;uint32_t accepted_handle,accepted_local,accepted_voice;int16_t accepted_program;} linked_sequence_capture;
static gh_actor_motion_status pause_linked_sequence(void *context,const gh_motion_sound_request *request,
    uint32_t *handle,uint32_t *pc)
{
    linked_sequence_capture *observed=context;
    if(observed->accepted_voice&&request->program==observed->accepted_program){*handle=observed->accepted_voice;*pc=0;return GH_ACTOR_MOTION_OK;}
    if(request->program==0x70&&observed->accepted_handle){*handle=observed->accepted_handle;*pc=0;return GH_ACTOR_MOTION_OK;}
    if(request->program==6&&observed->accepted_local){*handle=observed->accepted_local;*pc=0;return GH_ACTOR_MOTION_OK;}
    observed->request=request;*handle=0;*pc=0x2cba48;
    return GH_ACTOR_MOTION_UNSUPPORTED;
}

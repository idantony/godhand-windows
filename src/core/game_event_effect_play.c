#include "game_event_effect_play.h"

#include <string.h>

static uint32_t word(const uint8_t *p)
{
    uint32_t value;
    memcpy(&value, p, sizeof(value));
    return value;
}

static uint16_t half(const uint8_t *p)
{
    return (uint16_t)(p[0] | (unsigned)p[1] << 8);
}

static void put(uint8_t *p, uint32_t value)
{
    memcpy(p, &value, sizeof(value));
}

static gh_game_event_status absent(const gh_event_data_prefix *data, unsigned index,
    uint32_t address, gh_event_component_view *view)
{
    if (!data || !data->components || !data->components->constructed ||
        gh_event_component_at((gh_event_components *)data->components, index, view) ||
        !view->bytes || view->original_offset != address || view->size != 0x18)
        return GH_EVENT_ARGUMENT;
    return gh_event_sequence_absent(data, index);
}

gh_game_event_status gh_event_vertex_init_absent_0000a200(const gh_event_data_prefix *data,
    uint32_t *frontier)
{
    if (!frontier) return GH_EVENT_ARGUMENT;
    *frontier = 0xb2c0;
    gh_event_component_view component;
    gh_game_event_status status = absent(data, 3, 0xda08, &component);
    if (status) return status;
    memcpy(component.bytes, "VERTEX", sizeof("VERTEX"));
    *frontier = 0;
    return GH_EVENT_OK;
}

gh_game_event_status gh_event_vertex_move_absent_0000a220(const gh_event_data_prefix *data,
    uint32_t *frontier)
{
    if (!frontier) return GH_EVENT_ARGUMENT;
    *frontier = 0xa220;
    gh_event_component_view component;
    gh_game_event_status status = absent(data, 3, 0xda08, &component);
    if (!status) *frontier = 0;
    return status;
}

static int same_bank(const gh_event_data_prefix *data, const gh_game_effects *effects)
{
    if (!effects || !effects->ready || !effects->event_registered_41c ||
        !data || !data->resource || !data->resource->loaded || !data->effect_register ||
        !data->data || data->bytes < 0x20) return 0;
    const size_t offset = word(data->data + 0x1c);
    return offset && offset < data->bytes && effects->event_data.bytes == data->data + offset &&
           effects->event_data.size <= data->bytes - offset;
}

static gh_game_event_status effect_sequence(const gh_event_data_prefix *data,
    gh_event_component_view *component, const uint8_t **row)
{
    *row = NULL;
    if (!data->components || !data->components->constructed) return GH_EVENT_ARGUMENT;
    if (data->data && data->bytes >= 0x1c && !word(data->data+0x18))
        return absent(data, 4, 0xd1e8, component);
    if (gh_event_component_at((gh_event_components *)data->components, 4, component) ||
        !component->bytes || component->original_offset != 0xd1e8 || component->size != 0x18)
        return GH_EVENT_ARGUMENT;

    gh_event_sequence_view track;
    gh_game_event_status status = gh_event_sequence_at(data, 4, &track);
    if (status) return status;
    const uint8_t *record = track.records;
    if (!record || !track.count || track.count > 7 || track.stride != 0x2c ||
        track.bytes != track.count * 0x2c || word(component->bytes+0x10) ||
        word(component->bytes+0x14) != track.count ||
        track.resource_offset != word(data->data+0x18) || track.resource_offset > data->bytes ||
        data->bytes-track.resource_offset < 0x10+track.bytes ||
        record != data->data+track.resource_offset+0x10)
        return GH_EVENT_UNSUPPORTED;
    if (track.count>3 && (data->resource->data_number!=0x25 || track.count!=7))
        return GH_EVENT_UNSUPPORTED;
    /* REL5050 walks the same 44-byte keys twice. The supported tracks
     * use subtrack zero and an identity transform. */
    for (unsigned i=0; i<track.count; ++i) {
        const uint8_t *entry=record+i*0x2c;
        const unsigned kind=half(entry), action=word(entry+0x0c), flags=word(entry+0x10);
        if (entry[2] || half(entry+4) || half(entry+6)>0x7fff || word(entry+8)!=kind ||
            word(entry+0x14) || word(entry+0x18) || word(entry+0x1c) ||
            word(entry+0x20)!=0x3f800000u || word(entry+0x24) || word(entry+0x28))
            return GH_EVENT_UNSUPPORTED;
        if (kind==0xffff) {
            if(data->resource->data_number==0x34&&action==2){
                if(track.count!=3||(i!=1&&i!=2)||entry[3]!=(i==2?13:0)||half(entry+6)||
                   flags!=(i==2?0x02010101u:0x02000101u))return GH_EVENT_UNSUPPORTED;
            }else if (action==2 && (data->resource->data_number==0x25||data->resource->data_number==0x26)) {
                if (flags!=0x02000001u && flags!=0x02010001u) return GH_EVENT_UNSUPPORTED;
            } else if (action!=1 || flags!=0x02000001u) return GH_EVENT_UNSUPPORTED;
        } else if(data->resource->data_number==0x4c&&action==2&&
                  ((i==0&&kind==0x641)||(i==1&&kind==0x646)||(i==2&&kind==0x64a))){
            if(track.count!=3||entry[3]!=9||half(entry+6)!=30||flags!=0x06010001u)return GH_EVENT_UNSUPPORTED;
        } else if (kind == 0x2a2 && action == 2) {
          /* R500 EV5D. The second key erases the existing 01:02
             * attachment. The third restarts it on the same actor. */
          if (data->resource->data_number != 0x5d || track.count != 3 || entry[3] != (i ? 5 : 0) ||
              half(entry + 6) != (i == 2   ? 64
                                  : i == 1 ? 30
                                           : 0) ||
              flags != (i == 1 ? 0x02020001u : 0x02000001u))
            return GH_EVENT_UNSUPPORTED;
        } else if (kind == 0x211 && action == 1) {
          if (data->resource->data_number != 0x6b || track.count != 1 || entry[3] != 5 || half(entry + 6) ||
              flags != 0x02000001u)
            return GH_EVENT_UNSUPPORTED;
        } else if (kind == 0x264 && action == 1) {
          if (data->resource->data_number != 0x25 || (flags != 0x02000101u && flags != 0x02010101u))
            return GH_EVENT_UNSUPPORTED;
        } else if (kind == 0x615 && action == 3) {
          if (data->resource->data_number != 0x25 || (flags != 0x02000201u && flags != 0x02010201u))
            return GH_EVENT_UNSUPPORTED;
        } else if (kind == 0x3b7) {
          if (flags != 0x101 || action != 4)
            return GH_EVENT_UNSUPPORTED;
        } else if (kind == 0x610 && action == 2) {
          if (flags != 0x02000001u && flags != 0x02000201u && flags != 0x02010201u)
            return GH_EVENT_UNSUPPORTED;
        } else if ((kind != 0x610 && kind != 0x60a && kind != 0x670) || action != 1 || flags != 0x02000001u)
          return GH_EVENT_UNSUPPORTED;
        gh_event_camera_cut camera;
        uint16_t duration;
        status=gh_event_camera_cut_at(data,entry[3],&camera);
        if (status) return status;
        status=gh_event_camera_cut_length_00004e60(data,entry[3],&duration);
        if (status) return status;
        if (!camera.primary || half(entry+6)>=duration) return GH_EVENT_UNSUPPORTED;
    }
    *row=record;
    return GH_EVENT_OK;
}

gh_game_event_status gh_event_effect_init_00005000(gh_event_effect_play *state,
    const gh_event_data_prefix *data, const gh_game_event_config *config, gh_boot_work *work,
    gh_game_effects *effects, uint32_t *frontier)
{
    if (!frontier) return GH_EVENT_ARGUMENT;
    *frontier = 0x5000;
    if (!state || state->stage || !config || !config->initialized || !work || !same_bank(data, effects) ||
        (state->effects && state->effects != effects)) return GH_EVENT_ARGUMENT;
    gh_event_component_view component;
    *frontier = 0xc728;
    const uint8_t *sequence;
    gh_game_event_status status = effect_sequence(data, &component, &sequence);
    if (status) return status;
    memcpy(component.bytes, "EFFECT", sizeof("EFFECT"));
    uint8_t *system = (uint8_t *)work + 0x5e4;
    put(system, word(system) | 0x10000u | ((config->flags & 0x200u) ? 0x4000000u : 0));
    *state = (gh_event_effect_play){.data = data, .allocation = data->resource->allocation.pointer,
                                   .effects = effects, .work = work};
    *frontier = 0;
    return GH_EVENT_OK;
}

static gh_game_event_status effect_status(gh_effect_status status)
{
    switch (status) {
        case GH_EFFECT_OK: return GH_EVENT_OK;
        case GH_EFFECT_ARGUMENT: return GH_EVENT_ARGUMENT;
        case GH_EFFECT_BOUNDS: return GH_EVENT_BOUNDS;
        default: return GH_EVENT_UNSUPPORTED;
    }
}

static gh_game_event_status sweep(const gh_effect_release_bindings *storage, unsigned *next_esp,
    uint32_t flags, int bank, int exclude, uint32_t *frontier)
{
    return effect_status(gh_game_effect_sweep_003062a8(storage,next_esp,flags,bank,exclude,frontier));
}

gh_game_event_status gh_event_effect_move_00005050(gh_event_effect_play *state,
    const gh_effect_create_bindings *bindings, const gh_effect_view *clocks,
    uint32_t *frontier, int *relative)
{
    if (!frontier || !relative) return GH_EVENT_ARGUMENT;
    *frontier = 0x5050;
    *relative = 1;
    if (!state || !bindings || !state->data || !state->data->resource ||
        state->allocation != state->data->resource->allocation.pointer ||
        !same_bank(state->data, state->effects) || state->work != bindings->work ||
        state->effects != bindings->storage.effects) return GH_EVENT_ARGUMENT;
    gh_event_component_view component, env;
    const uint8_t *sequence;
    gh_game_event_status status = effect_sequence(state->data, &component, &sequence);
    if (status) return status;
    if (gh_event_component_at((gh_event_components *)state->data->components, 0, &env) ||
        !env.bytes || env.size != 0x44 || env.original_offset != 0xd200) return GH_EVENT_ARGUMENT;
    float frame;
    memcpy(&frame, env.bytes + 0x14, sizeof(frame));
    const int play = (word(env.bytes + 0x28) & 1) != 0;
    const int cut_start = play && frame == 0;
    const unsigned count = sequence ? word(component.bytes+0x14) : 0;
    unsigned due = 0;
    if (play && sequence) {
        /* C728 -> 8378 -> 15E8 resolves the first matching actor per
         * key. Keep the source records immutable. FFFF selects the camera.
         * The signed clock byte in the file is only a placeholder. */
        gh_event_component_view camera;
        *frontier=0x4ed0;
        if (gh_event_component_at((gh_event_components *)state->data->components,1,&camera) ||
            !camera.bytes || camera.original_offset!=0xd1c8 || camera.size!=0x18)
            return GH_EVENT_ARGUMENT;
        for (unsigned i=0; i<count; ++i) {
            const uint8_t *entry=sequence+i*0x2c;
            const uint8_t *clock=camera.bytes;
            unsigned history=8;
            if (half(entry)!=0xffff) {
                *frontier=0x15e8;
                const unsigned actors=state->data->actor_count;
                if (!clocks || !clocks->bytes || clocks->size!=actors*0x48u)
                    return GH_EVENT_ARGUMENT;
                unsigned j=0;
                for (;j<actors;j++) {
                    clock=clocks->bytes+j*0x48;
                    if (word(clock+4)==half(entry) && clock[8]==entry[2]) break;
                }
                /* Missing source (-2) uses the separate 9CF8 retiming path. */
                if (j==actors || j>127) return GH_EVENT_UNSUPPORTED;
                history=0x0c;
            }
            /* A1A0 -> 83F8 selects 3610 or 4ED0. The subtrack is
             * signed, so an inactive actor at FF cannot match lane zero. */
            float selected;
            memcpy(&selected,clock+history+4,sizeof(selected));
            if (half(clock+history-2)==entry[3] && (history==8 || clock[9]==entry[4]) &&
                selected==(float)half(entry+6) &&
                (!(entry[0x13]&2) || !word(clock+history))) due|=1u<<i;
        }
    }
    if (!cut_start && !due) {
        if (state->stage) return GH_EVENT_ARGUMENT;
        *frontier = 0;
        return GH_EVENT_OK;
    }
    const uint32_t cut = word(env.bytes + 0x10);
    if (cut >= state->data->camera_count) return GH_EVENT_BOUNDS;
    const gh_effect_release_bindings *storage = &bindings->storage;
    if (!storage->esp || storage->esp_bytes < 0x100180 ||
        !storage->emitters || storage->emitter_bytes < 0x26060 ||
        (state->stage && (state->cut != cut || state->esp != storage->esp ||
                          state->emitters != storage->emitters))) return GH_EVENT_ARGUMENT;
    if (!state->stage) {
        state->cut = cut;
        state->esp = storage->esp;
        state->emitters = storage->emitters;
        state->next_esp = 0;
        state->due_mask = (uint8_t)due;
        state->sequence_index = 0;
        state->cut_start = (uint8_t)cut_start;
        state->stage = 6;
    } else if ((state->stage <= 3 && !cut_start) || state->due_mask != due ||
               (state->stage == 5 && (state->sequence_index>=count || !(due & (1u<<state->sequence_index)))) ||
               (state->stage == 6 && state->cut_start != cut_start)) {
        return GH_EVENT_ARGUMENT;
    }
    *relative = 0;
    /* REL50A0 -> 51B0 applies erase keys before a cut can spawn a new
     * effect with the same tag. Keep the cursor on a failed lookup. */
    if (state->stage == 6) {
        for (; state->sequence_index<count; ++state->sequence_index) {
            if (!(due & (1u<<state->sequence_index))) continue;
            const uint8_t *key=sequence+state->sequence_index*0x2c;
            if (!key[0x12]) continue;
            const gh_title_player_view *actor=NULL;
            if (half(key+8)!=0xffff) {
                const gh_actor_model *model=NULL;
                if (!bindings->event_actor) return GH_EVENT_UNSUPPORTED;
                gh_effect_status child=bindings->event_actor(bindings->event_actor_context,
                    half(key+8),key[0x0a],&actor,&model,frontier);
                if (child) return effect_status(child);
                if (!actor || !model) return GH_EVENT_ARGUMENT;
            }
            unsigned slot;
            gh_effect_status child=gh_game_effect_release_00306200(storage,actor,
                key[0x11],2,frontier,&slot);
            if (child) return effect_status(child);
        }
        state->sequence_index=0;
        state->stage=cut_start ? 1 : 4;
    }
    if (state->stage == 1) {
        status = sweep(storage, &state->next_esp, 4, -1, 0, frontier);
        if (status) return status;
        state->stage = 2;
    }
    if (state->stage == 2) {
        *frontier = 0x306030;
        int present;
        gh_effect_status child = gh_effect_event_cut_present_002fa128(state->effects, cut, &present);
        if (child) return effect_status(child);
        if (present) {
            *frontier = 0x306528;
            child = gh_effect_create_event_cut_begin_002fa158(&state->create, cut);
            if (child) return effect_status(child);
            state->stage = 3;
        } else {
            state->stage = 4;
        }
    }
    if (state->stage == 3) {
        gh_effect_status child = gh_game_effect_create_00306528(&state->create, bindings);
        if (child || !state->create.complete) {
            *frontier = state->create.frontier ? state->create.frontier : 0x306528;
            return child ? effect_status(child) : GH_EVENT_CALLEE;
        }
        state->stage = 4;
    }
    /* EV10 starts both a parentless effect and an attached one on the
     * same frame. Resume at the stalled lookup/create without replaying its prefix. */
    for (; state->sequence_index < count; ++state->sequence_index) {
        if (!(due & (1u << state->sequence_index))) continue;
        const uint8_t *sequence_due=sequence+state->sequence_index*0x2c;
        if (sequence_due[0x12]) continue;
        if (state->stage == 4) {
            *frontier = 0x306528;
            gh_effect_status child;
            state->sequence_model=NULL;
            const gh_title_player_view *actor=NULL;
            if (half(sequence_due+8)!=0xffff) {
                if (!bindings->event_actor) return GH_EVENT_UNSUPPORTED;
                child=bindings->event_actor(bindings->event_actor_context,half(sequence_due+8),sequence_due[0x0a],
                    &actor,&state->sequence_model,frontier);
                if (child) return effect_status(child);
                if (!actor||!state->sequence_model) return GH_EVENT_ARGUMENT;
            }
            const gh_effect_create_request request={.bank=sequence_due[0x10],.index=word(sequence_due+0x0c),
                .actor=actor,.mode=sequence_due[0x11],.selector=-1};
            child=gh_effect_create_begin(&state->create,&request);
            if (child) return effect_status(child);
            state->create.configuration_05288=1;
            state->stage = 5;
        }
        if (state->stage == 5) {
            gh_effect_create_bindings attached=*bindings;
            if (state->sequence_model) attached.model=state->sequence_model;
            gh_effect_status child = gh_game_effect_create_00306528(&state->create, &attached);
            if (child || !state->create.complete) {
                *frontier = state->create.frontier ? state->create.frontier : 0x306528;
                return child ? effect_status(child) : GH_EVENT_CALLEE;
            }
        }
        state->stage = 4;
    }
    state->sequence_index = state->due_mask = 0;
    state->stage = 0;
    *frontier = 0;
    return GH_EVENT_OK;
}


gh_game_event_status gh_event_effect_quit_00005478(gh_event_effect_quit *state,
    const gh_event_effect_play *play, const gh_effects_frame_bindings *b, uint32_t *frontier)
{
    if (!frontier) return GH_EVENT_ARGUMENT;
    *frontier = 0x2fa310;
    if (!state || !play || !b || !play->data || !play->data->resource ||
        play->allocation != play->data->resource->allocation.pointer || play->stage ||
        play->work != b->work || !play->work || play->effects != b->storage.effects || !play->effects ||
        !b->storage.esp || b->storage.esp_bytes < 0x100180 ||
        !b->storage.emitters || b->storage.emitter_bytes < 0x26060) return GH_EVENT_ARGUMENT;
    if (state->play && (state->play != play || state->esp != b->storage.esp ||
        state->emitters != b->storage.emitters)) return GH_EVENT_ARGUMENT;
    if (state->completed) {
        *frontier = 0;
        return GH_EVENT_OK;
    }
    if (!state->play) {
        state->play = play;
        state->esp = b->storage.esp;
        state->emitters = b->storage.emitters;
    }
    gh_game_effects *effects = play->effects;
    gh_game_event_status status;
    if (state->stage == 0) {
        status = sweep(&b->storage, &state->next_esp, 2, 0xd7, 1, frontier);
        if (status) return status;
        state->stage = 1;
    }
    if (state->stage == 1) {
        status = sweep(&b->storage, &state->next_esp, 0x40, -1, 0, frontier);
        if (status) return status;
        effects->field414 = 0;
        state->stage = 2;
    }
    if (state->stage == 2) {
        gh_effect_status child = gh_effects_frame_refresh_regions_00305c20(&state->region, b);
        if (child) {
            *frontier = state->region.frontier ? state->region.frontier : 0x305c20;
            return effect_status(child);
        }
        state->stage = 3;
    }
    if (state->stage == 3) {
        *frontier = 0x2fa0e8;
        if (effects->event_registered_41c != 1) state->stage = 5;
        else {
            if (!same_bank(play->data, effects)) return GH_EVENT_ARGUMENT;
            unsigned index;
            for (index = 0; index < 64 && effects->resources[index].kind != 6; ++index) {}
            if (index == 64 || !effects->resources[index].references) {
                *frontier = 0x305778;
                return GH_EVENT_UNSUPPORTED;
            }
            const gh_effect_view emd = effects->emd_tables[6];
            if (!emd.bytes || emd.size < 16 || word(emd.bytes) != 0x444d45u ||
                word(emd.bytes + 4) > 64 || word(emd.bytes + 4) > (emd.size - 16) / 4) {
                *frontier = 0x306bb0;
                return GH_EVENT_BOUNDS;
            }
            if (effects->resources[index].references == 1) {
                for (uint32_t i = 0; i < word(emd.bytes + 4); ++i) {
                    if (word(emd.bytes + 16 + 4*i)) {
                        *frontier = 0x306a48;
                        return GH_EVENT_UNSUPPORTED;
                    }
                }
            }
            effects->event_registered_41c = 0;
            if (--effects->resources[index].references) state->stage = 5;
            else {
                /* EV01 EMD has no populated pointer slots. 306BB0 clears its
                 * bank entry without clearing the shared emitter table. */
                effects->emd_tables[6] = (gh_effect_view){0};
                state->resource_slot = index;
                state->stage = 4;
            }
        }
    }
    if (state->stage == 4) {
        status = sweep(&b->storage, &state->next_esp, 0, 6, 0, frontier);
        if (status) return status;
        effects->resources[state->resource_slot] = (gh_effect_resource){.kind = 5};
        effects->event_data = (gh_effect_view){0};
        state->stage = 5;
    }
    uint8_t *system = (uint8_t *)play->work + 0x5e4;
    put(system, word(system) & ~0x10000u);
    state->completed = 1;
    *frontier = 0;
    return GH_EVENT_OK;
}

#include "peripheral_input.h"
gh_peripheral_status gh_peripheral_input_poll_002be200(gh_peripheral_input *source,const gh_dvd_jobs *dvd,
 gh_boot_work *work,uint64_t tick,int *detail,uint32_t *frontier){
 if(!source||!work||!detail||!frontier)return GH_PERIPHERAL_INPUT_ERROR;
 *detail=0;*frontier=0;unsigned gate=0;
 gh_dvd_error error=gh_dvd_fixed_media_gate_002019f8(dvd,&gate);
 if(error){*detail=error;*frontier=0x2019f8;return GH_PERIPHERAL_DISC_ERROR;}
 if(gate)return GH_PERIPHERAL_OK; /* Original gate bypasses sampling. */
 *frontier=0x31a808;
 if(!source->sample)return GH_PERIPHERAL_NO_SAMPLE;
 if(source->completed==UINT64_MAX)return GH_PERIPHERAL_INPUT_ERROR;
 gh_native_input_snapshot input={0};
 gh_input_poll_status status=source->sample(source->context,tick,source->completed,work,&input);
 *detail=(int)status;
 if(status==GH_INPUT_POLL_UNAVAILABLE)return GH_PERIPHERAL_NO_SAMPLE;
 if(status==GH_INPUT_POLL_CLOSED)return GH_PERIPHERAL_CLOSED;
 /* Existing store validates the original Work identity and every field
  * before committing; copying Work would invalidate the analog source token. */
 if(status!=GH_INPUT_POLL_OK||!gh_native_input_store_work(work,&input))return GH_PERIPHERAL_INPUT_ERROR;
 source->completed++;*frontier=0;return GH_PERIPHERAL_OK;
}

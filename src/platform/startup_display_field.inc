/* Included after the private host and owner-thread proof. */
gh_host_error gh_startup_host_set_display_field_sampler(gh_startup_host *h,gh_host_display_field_sampler sample,void *context)
{
 if(!h||!sample||h->ticks||h->phase!=GH_HOST_RUNNING)return GH_HOST_ARGUMENT;
 if(!on_owner(h))return GH_HOST_THREADS;
 if(h->display_field_sampler&&(h->display_field_sampler!=sample||h->display_field_context!=context))return GH_HOST_ARGUMENT;
 h->display_field_sampler=sample;h->display_field_context=context;return GH_HOST_OK;
}
gh_display_field_status gh_startup_host_display_sync_0030ace4(gh_startup_host *h,int16_t inter,uint32_t *frontier)
{
 if(!h||!frontier)return GH_FIELD_ARGUMENT;
 *frontier=0x395398;if(!on_owner(h))return GH_FIELD_ARGUMENT;
 if(!h->display_field_sampler)return GH_FIELD_UNAVAILABLE;
 gh_display_field_sample sample={0};
 gh_display_field_status status=h->display_field_sampler(h->display_field_context,h->ticks,inter,&sample);
 if(!status)status=gh_display_field_latch_0030acf0(&h->work,inter,&sample);
 #ifdef GH_NATIVE_STARTUP_QA
 const int trace=1;
 #else
 const char *setting=getenv("GODHAND_TRACE_NATIVE_INPUT");const int trace=setting&&!strcmp(setting,"1");
 #endif
 uint32_t work214;memcpy(&work214,(const uint8_t*)&h->work+0x214,4);
 if(trace)fprintf(stderr,"NATIVE_DISPLAY_FIELD_LATCH {\"tick\":%llu,\"ordinal\":%llu,\"inter_mode\":%d,\"status\":%u,\"source\":%u,\"refresh_before\":%llu,\"refresh_after\":%llu,\"qpc_before_vblank\":%llu,\"qpc_vblank\":%llu,\"rate_numerator\":%u,\"rate_denominator\":%u,\"native_parity\":%u,\"work214\":%u}\n",
  (unsigned long long)h->ticks,(unsigned long long)h->display_field_samples,(int)inter,(unsigned)status,(unsigned)sample.source,
  (unsigned long long)sample.refresh_before,(unsigned long long)sample.refresh_after,
  (unsigned long long)sample.qpc_before_vblank,(unsigned long long)sample.qpc_vblank,
  sample.rate_numerator,sample.rate_denominator,(unsigned)(sample.refresh_after&1u),work214);
 if(!status){h->display_field_samples++;*frontier=0;}return status;
}


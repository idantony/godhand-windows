/* Original Slot2 win music: BGM0 row32/member2F and row33/member30.
 * Real native start and stop, not replacement music or an artificial source. */
static void check_slot2_win_bgm(gh_bgm_requests *s, gh_sound_control *control, gh_heap *heap,
                                const gh_boot_work *work)
{
  for (unsigned event = 0x32; event <= 0x33; event++) {
    CHECK(!gh_bgm_requests_active(s) && !gh_bgm_requests_pending(s) && !gh_heap_used(heap));
    CHECK(gh_bgm_event_set_002d15a8(s, event, 0, 0) == GH_BGM_UNSUPPORTED);
    CHECK(gh_bgm_event_start_002d1610(s, event, 1, 0) == GH_BGM_UNSUPPORTED);
    CHECK(gh_bgm_event_start_002d1610(s, event, 0, 1) == GH_BGM_UNSUPPORTED);
    CHECK(!gh_bgm_requests_active(s) && !gh_bgm_requests_pending(s) && !gh_heap_used(heap));
    CHECK(!gh_bgm_event_start_002d1610(s, event, 0, 0));
    gh_bgm_request_view v;
    CHECK(!gh_bgm_requests_inspect(s, 0, &v) && v.linked && v.prepared && v.event == event &&
          v.logical_id == 0x80 && v.mode == 5 && v.member == (event == 0x32 ? 47 : 48) && v.rate == 48000 &&
          v.afd_channels == 1 && v.adx_channels == 2 && v.adx_version == 4 && v.adx_flags == 8);
    CHECK(v.member_offset == (event == 0x32 ? UINT64_C(413452288) : UINT64_C(413564928)) &&
          v.member_bytes == (event == 0x32 ? 112522u : 62842u));
    CHECK(v.transport.started && v.transport.muted && v.transport.submitted_frames > 0 &&
          !v.request_flags && (control->flags_ac & 0x10000000u) && (control->flags_b0 & 0x10000000u));
    CHECK(v.afd_row.size == 32 && v.afd_row.data[0] == event && v.afd_row.data[12] == 0x55 &&
          v.afd_row.data[13] == 0x44);
    CHECK(!gh_bgm_event_stop_002d1800(s, 0));
    CHECK(!(control->flags_ac & 0x10000000u) && !(control->flags_b0 & 0x10000000u));
    for (unsigned i = 0; i < 61; i++)
      CHECK(!gh_bgm_requests_update_002d0938(s, work));
    CHECK(!gh_bgm_requests_active(s) && !gh_bgm_requests_pending(s) && !gh_heap_used(heap));
  }
}

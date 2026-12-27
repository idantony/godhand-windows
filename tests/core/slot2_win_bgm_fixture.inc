/* DogRace race/win/loss and Slot2 result cues, checked against the local BGM0 AFD/AFS. */
static void check_casino_result_bgm(gh_bgm_requests *s, gh_sound_control *control, gh_heap *heap,
                                const gh_boot_work *work)
{
  static const struct {
    unsigned event, member, offset, bytes, left, right;
  } cues[] = {
      {0x23, 34, 359276544, 1300198, 0x5a, 0x48}, {0x24, 35, 360577024, 944128, 0x71, 0x5a},
      {0x25, 36, 361521152, 1462272, 0x65, 0x50}, {0x32, 47, 413452288, 112522, 0x55, 0x44},
      {0x33, 48, 413564928, 62842, 0x55, 0x44},
  };
  for (unsigned i = 0; i < sizeof cues / sizeof *cues; ++i) {
    const unsigned event = cues[i].event;
    CHECK(!gh_bgm_requests_active(s) && !gh_bgm_requests_pending(s) && !gh_heap_used(heap));
    CHECK(gh_bgm_event_set_002d15a8(s, event, 0, 0) == GH_BGM_UNSUPPORTED);
    CHECK(gh_bgm_event_start_002d1610(s, event, 1, 0) == GH_BGM_UNSUPPORTED);
    CHECK(gh_bgm_event_start_002d1610(s, event, 0, 1) == GH_BGM_UNSUPPORTED);
    CHECK(!gh_bgm_requests_active(s) && !gh_bgm_requests_pending(s) && !gh_heap_used(heap));
    CHECK(!gh_bgm_event_start_002d1610(s, event, 0, 0));
    gh_bgm_request_view v;
    CHECK(!gh_bgm_requests_inspect(s, 0, &v) && v.linked && v.prepared && v.event == event &&
          v.logical_id == 0x80 && v.mode == 5 && v.member == cues[i].member && v.rate == 48000 &&
          v.afd_channels == 1 && v.adx_channels == 2 && v.adx_version == 4 && v.adx_flags == 8);
    CHECK(v.member_offset == cues[i].offset &&
          v.member_bytes == cues[i].bytes);
    CHECK(v.transport.started && v.transport.muted && v.transport.submitted_frames > 0 &&
          !v.request_flags && (control->flags_ac & 0x10000000u) && (control->flags_b0 & 0x10000000u));
    CHECK(v.afd_row.size == 32 && v.afd_row.data[0] == event && v.afd_row.data[12] == cues[i].left &&
          v.afd_row.data[13] == cues[i].right);
    CHECK(!gh_bgm_event_stop_002d1800(s, 0));
    CHECK(!(control->flags_ac & 0x10000000u) && !(control->flags_b0 & 0x10000000u));
    for (unsigned frame = 0; frame < 61; frame++)
      CHECK(!gh_bgm_requests_update_002d0938(s, work));
    CHECK(!gh_bgm_requests_active(s) && !gh_bgm_requests_pending(s) && !gh_heap_used(heap));
  }
}

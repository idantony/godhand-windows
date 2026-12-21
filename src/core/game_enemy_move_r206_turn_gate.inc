    const int r206_turn=registered_r206_turn_owner(s,p);
    if(work->room==0x206&&word(p+0x564)==0x21a&&!r206_turn)return stop(s,0x214298,GH_ACTOR_MOTION_UNSUPPORTED);

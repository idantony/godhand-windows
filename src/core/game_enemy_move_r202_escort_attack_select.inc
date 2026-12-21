    if(s->substate67_stage==SELECT_ATTACK&&r202_escort){
        const unsigned heat=heat_category(s);static const float factors[]={0,.75f,.8f,.9f,.9f,1};fenv_t env;
        if(!heat||heat>5||!set_round(&env,FE_TOWARDZERO))return stop(s,0x21f648,GH_ACTOR_MOTION_UNSUPPORTED);
        const uint32_t ticks=(uint32_t)mul(15.0f,factors[heat]);if(fesetenv(&env))return stop(s,0x21f648,GH_ACTOR_MOTION_CALLEE);
        stamp19_attack_parameters(p,20,0,0x37);for(unsigned off=0x1870;off<=0x1884;off+=0x14){put(p+off+12,0);put_half(p+off+16,0xff);}
        put(p+0x5f0,ticks);put(p+0x5f4,0);put(p+0x5fc,0);put(p+0x604,0);put(p+0x608,0x3f800000);put(p+0x60c,0);p[0x1864]=0;
        s->reaction_resource_offset=0x15dc;s->substate67_stage=OPEN_ATTACK;
    }

#ifndef GH_STARTUP_QA_ENEMY_OBSERVATION_H
#define GH_STARTUP_QA_ENEMY_OBSERVATION_H
#include <cstdint>
#include <cstring>
struct QAEnemyObservation {
    uint64_t first=0,last=0;bool enabled=false;
    static bool number(const char *p,uint64_t &out){
        uint64_t n=0;if(!p||!*p)return false;
        for(;*p;++p){if(*p<'0'||*p>'9')return false;unsigned d=(unsigned)(*p-'0');
            if(n>(UINT64_MAX-d)/10)return false;
            n=n*10+d;
        }
        if(!n)return false;
        out=n;return true;
    }
    bool strip(int &argc,char **argv,const char *option="--observe-enemies"){
        for(int i=1;i<argc;++i){
            if(std::strcmp(argv[i],option))continue;
            if(enabled||i+2>=argc||!number(argv[i+1],first)||!number(argv[i+2],last)||first>last)return false;
            enabled=true;
            for(int j=i;j+3<argc;++j)argv[j]=argv[j+3];
            argc-=3;argv[argc]=nullptr;--i;
        }
        return true;
    }
    bool single_tick(uint64_t tick)const{return first==last&&contains(tick);}
    bool contains(uint64_t tick)const{return enabled&&first<=tick&&tick<=last;}
};
#endif

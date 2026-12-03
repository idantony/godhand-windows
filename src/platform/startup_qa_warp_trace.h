#ifndef GH_STARTUP_QA_WARP_TRACE_H
#define GH_STARTUP_QA_WARP_TRACE_H
#include <cstdint>
#include <cstddef>
#include <cstdlib>
/* Explicit inclusive scene range. Invalid or absent input records nothing. */
struct GhQaWarpTrace {
    uint64_t first=0,last=0;
    bool enabled=false;
    explicit GhQaWarpTrace(const char *s) {
        if(!s||!*s)return;
        uint64_t values[2]={};unsigned part=0;
        for(const char *p=s;*p;++p){
            if(*p==':'&&part==0&&p!=s&&p[1]){part=1;continue;}
            if(*p<'0'||*p>'9')return;
            unsigned digit=(unsigned)(*p-'0');
            if(values[part]>(UINT64_MAX-digit)/10)return;
            values[part]=values[part]*10+digit;
        }
        if(part!=1||values[0]>values[1])return;
        first=values[0];last=values[1];enabled=true;
    }
    bool contains(uint64_t scene)const{return enabled&&scene>=first&&scene<=last;}
};
/* Diagnostic identity only; not a cryptographic digest or content proof. */
inline uint64_t gh_qa_warp_fnv1a64(const unsigned char *data,size_t bytes){
    uint64_t h=UINT64_C(14695981039346656037);
    for(size_t i=0;i<bytes;++i){h^=data[i];h*=UINT64_C(1099511628211);}
    return h;
}
#endif

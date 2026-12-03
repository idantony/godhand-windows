#include "../../src/platform/startup_qa_warp_trace.h"
#include <cassert>
#include <initializer_list>
int main(){
    const char *invalid[]={nullptr,"","1","1:",":2","2:1","-1:2","1:2:3","1: 2","18446744073709551616:2"};
    for(const char *s:invalid){
        GhQaWarpTrace trace(s);assert(!trace.enabled&&!trace.contains(1));
    }
    GhQaWarpTrace t("17787:17801");assert(t.enabled&&!t.contains(17786)&&t.contains(17787)&&t.contains(17801)&&!t.contains(17802));
    GhQaWarpTrace zero("0:0");assert(zero.contains(0)&&!zero.contains(1));
    const unsigned char a[]={1,2,3},b[]={1,2,4};
    assert(gh_qa_warp_fnv1a64(a,3)==gh_qa_warp_fnv1a64(a,3));
    assert(gh_qa_warp_fnv1a64(a,3)!=gh_qa_warp_fnv1a64(b,3));
}


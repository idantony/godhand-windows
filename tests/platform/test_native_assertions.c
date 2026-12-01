#include <assert.h>
#include <stdio.h>

int main(void)
{
    int observed=0;
    assert(++observed==1);
    if(observed!=1){
        fputs("FAIL native fixture assertions were disabled\n",stderr);
        return 1;
    }
    puts("PASS native fixture assertions stay active in the optimized build");
    return 0;
}

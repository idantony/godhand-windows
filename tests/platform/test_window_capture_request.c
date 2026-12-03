#include "../../src/platform/window_capture_request.h"
#include <stdio.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(void){
 const char *good[]={"1\n","1\r\n","0001\r\n","18446744073709551615\n","18446744073709551615\r\n"};
 for(size_t i=0;i<sizeof(good)/sizeof(*good);++i){uint64_t out=0;C(gh_window_capture_request_token(good[i],strlen(good[i]),&out));C(out==(i<3?1:UINT64_MAX));}
 const char *bad[]={"","\n","\r\n","0\n","0\r\n","1","1\r","+1\n","-1\n"," 1\n","1 \n","1\n2\n","1\r\r\n","1\r2\n","1\n\n","18446744073709551616\n","18446744073709551616\r\n"};
 for(size_t i=0;i<sizeof(bad)/sizeof(*bad);++i){uint64_t out=123;C(!gh_window_capture_request_token(bad[i],strlen(bad[i]),&out));C(out==123);}
 uint64_t out=123;const char nul[]={'1',0,'\n'};char long_text[32];memset(long_text,'0',sizeof(long_text));long_text[30]='1';long_text[31]='\n';
 C(!gh_window_capture_request_token(nul,sizeof(nul),&out));C(!gh_window_capture_request_token(long_text,sizeof(long_text),&out));
 C(!gh_window_capture_request_token(NULL,2,&out));C(!gh_window_capture_request_token("1\n",2,NULL));C(out==123);
 puts("PASS LF/CRLF capture requests, uint64 boundary, malformed/truncated/multiline/overflow rejection");return 0;
}

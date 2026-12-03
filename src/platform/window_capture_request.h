#ifndef GH_WINDOW_CAPTURE_REQUEST_H
#define GH_WINDOW_CAPTURE_REQUEST_H
#include <stddef.h>
#include <stdint.h>

/* One ASCII positive uint64 token, terminated by LF or Windows CRLF.
 * Keep the diagnostic's bounded request size and leave output untouched on error. */
static inline int gh_window_capture_request_token(const char *text,size_t count,uint64_t *out){
 if(!text||!out||count<2||count>=32||text[count-1]!='\n')return 0;
 size_t end=count-1;if(end&&text[end-1]=='\r')--end;
 if(!end)return 0;uint64_t token=0;
 for(size_t i=0;i<end;++i){
  unsigned d=(unsigned char)text[i]-'0';
  if(d>9||token>(UINT64_MAX-d)/10)return 0;
  token=token*10+d;
 }
 if(!token)return 0;*out=token;return 1;
}
#endif

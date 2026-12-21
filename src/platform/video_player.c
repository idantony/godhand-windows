#define WIN32_LEAN_AND_MEAN
#include "test_session_volume.h"
#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "video_player.h"
#include "winmm_trace.h"
#include "native_media_observation.h"
enum { QA_MOVIE0_FRAMES = 90, QA_MOVIE0_MAX_POLL = 600 };
typedef struct {
    unsigned long due[QA_MOVIE0_FRAMES + 1];
    unsigned long read_at[QA_MOVIE0_FRAMES + 1];
    unsigned long poll;
    int enabled;
} qa_movie_schedule;

/* One diagnostic line per completed Movie0. Keep its real EOF separate
 * from audio completion, which can arrive on a later host update. */
static void qa_report_movie_polls(const qa_movie_schedule *schedule)
{
    gh_native_media_observe_movie(schedule->read_at,QA_MOVIE0_FRAMES+1);
}

#if defined(GH_NATIVE_STARTUP_QA)
/* Each entry is the poll index for the next real frame, followed by real EOF. */
static int qa_movie_schedule_load(qa_movie_schedule *schedule)
{
    const wchar_t *path = _wgetenv(L"GODHAND_QA_MOVIE0_POLL_SCHEDULE");
    if (!path || !*path)
        return 1;
    FILE *file = _wfopen(path, L"r");
    if (!file)
        return 0;
    int valid = 1;
    for (unsigned i = 0; i <= QA_MOVIE0_FRAMES; ++i) {
        char line[32], *end;
        if (!fgets(line, sizeof(line), file) || line[0] < '0' || line[0] > '9') {
            valid = 0;
            break;
        }
        const unsigned long poll = strtoul(line, &end, 10);
        if (strcmp(end, "\n") || poll > QA_MOVIE0_MAX_POLL ||
            (i == 0 ? poll != 0 : poll <= schedule->due[i - 1])) {
            valid = 0;
            break;
        }
        schedule->due[i] = poll;
    }
    if (fgetc(file) != EOF || ferror(file))
        valid = 0;
    fclose(file);
    schedule->enabled = valid;
    return valid;
}
#endif
typedef struct {HANDLE process,read;} stream;
struct gh_video_player {unsigned width;stream video;HWAVEOUT audio;WAVEHDR header;unsigned char *pcm,*rgba;size_t pcm_bytes;uint64_t frames;LARGE_INTEGER start,frequency,pause_start;DWORD owner;gh_video_present present;void*context;int prepared,started,eof,muted,trace_done,paused;unsigned trace_stream;uint32_t exit_code;gh_video_error error;
qa_movie_schedule qa_schedule;
};
static wchar_t *wide(const char*s){int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s,-1,NULL,0);wchar_t*w;if(!n)return NULL;w=malloc((size_t)n*sizeof(*w));if(w&&!MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s,-1,w,n)){free(w);return NULL;}return w;}
static int quote(wchar_t *out,size_t *used,const wchar_t *in){size_t i=0;if(*used+2>=32760)return 0;out[(*used)++]=L'"';while(in[i]){size_t slashes=0;while(in[i]==L'\\'){slashes++;i++;}if(in[i]==L'"'||!in[i])slashes*=2;if(*used+slashes+3>=32760)return 0;while(slashes--)out[(*used)++]=L'\\';if(in[i]==L'"')out[(*used)++]=L'\\';if(in[i])out[(*used)++]=in[i++];}out[(*used)++]=L'"';out[(*used)++]=L' ';out[*used]=0;return 1;}
static gh_video_error launch(const char*exe,const char*input,int audio,stream*out){
 const char *args_video[]={"-v","error","-nostdin","-protocol_whitelist","file,subfile,pipe","-i",input,"-map","0:v:0","-fps_mode","passthrough","-pix_fmt","rgba","-f","rawvideo","pipe:1"};
 const char *args_audio[]={"-v","error","-nostdin","-protocol_whitelist","file,subfile,pipe","-i",input,"-map","0:a:0","-ar","48000","-ac","2","-f","s16le","pipe:1"};
 const char**args=audio?args_audio:args_video;size_t count=audio?sizeof(args_audio)/sizeof(*args_audio):sizeof(args_video)/sizeof(*args_video),used=0,i;wchar_t*app=wide(exe),*cmd=calloc(32768,sizeof(wchar_t));SECURITY_ATTRIBUTES sa={sizeof(sa),NULL,TRUE};HANDLE write=NULL,nul=NULL;STARTUPINFOW startup;PROCESS_INFORMATION pi;
 if(!app||!cmd){free(app);free(cmd);return GH_VIDEO_MEMORY;}if(!quote(cmd,&used,app))goto fail;
 for(i=0;i<count;i++){wchar_t*a=wide(args[i]);int ok=a&&quote(cmd,&used,a);free(a);if(!ok)goto fail;}
 if(!CreatePipe(&out->read,&write,&sa,0)||!SetHandleInformation(out->read,HANDLE_FLAG_INHERIT,0))goto fail;
 nul=CreateFileW(L"NUL",GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,&sa,OPEN_EXISTING,0,NULL);if(nul==INVALID_HANDLE_VALUE){nul=NULL;goto fail;}
 memset(&startup,0,sizeof(startup));startup.cb=sizeof(startup);startup.dwFlags=STARTF_USESTDHANDLES;startup.hStdInput=nul;startup.hStdOutput=write;startup.hStdError=nul;memset(&pi,0,sizeof(pi));
 if(!CreateProcessW(app,cmd,NULL,NULL,TRUE,CREATE_NO_WINDOW,NULL,NULL,&startup,&pi))goto fail;CloseHandle(pi.hThread);CloseHandle(write);CloseHandle(nul);out->process=pi.hProcess;free(app);free(cmd);return GH_VIDEO_OK;
fail:if(out->read){CloseHandle(out->read);out->read=NULL;}if(write)CloseHandle(write);if(nul)CloseHandle(nul);free(app);free(cmd);return GH_VIDEO_PROCESS;
}
static void stop(stream*s){if(s->read)CloseHandle(s->read);if(s->process){if(WaitForSingleObject(s->process,0)==WAIT_TIMEOUT){TerminateProcess(s->process,1);WaitForSingleObject(s->process,1000);}CloseHandle(s->process);}memset(s,0,sizeof(*s));}
void gh_video_close(gh_video_player*p){if(!p)return;if(p->audio){waveOutReset(p->audio);if(p->prepared)waveOutUnprepareHeader(p->audio,&p->header,sizeof(p->header));waveOutClose(p->audio);}stop(&p->video);free(p->pcm);free(p->rgba);free(p);}
typedef struct movie_source {
 const char *path;
 unsigned bytes,width,pcm_seconds;
} movie_source;

static gh_video_error open_movie(const movie_source *source,const char *iso,const char *ffmpeg,
 gh_video_present present,void *context,gh_video_player **out)
{
 const size_t pcm_limit=48000u*4u*source->pcm_seconds;
 gh_disc*d=NULL;size_t index;gh_disc_entry e;gh_video_player*p=NULL;stream audio={0};char*input=NULL;size_t input_size;gh_video_error error=GH_VIDEO_MEMORY;DWORD read=0,code=0;WAVEFORMATEX format;unsigned char prefix[16384];size_t k;int sequence=0;
 if(!iso||!ffmpeg||!present||!out)return GH_VIDEO_ARGUMENT;*out=NULL;
 if(gh_disc_open(iso,&d)!=GH_DISC_OK)return GH_VIDEO_DISC;
 if(gh_disc_find(d,source->path,&index)!=GH_DISC_OK||gh_disc_entry_at(d,index,&e)!=GH_DISC_OK||gh_disc_read(d,index,0,prefix,sizeof(prefix))!=GH_DISC_OK){gh_disc_close(d);return GH_VIDEO_DISC;}gh_disc_close(d);
 if(memcmp(prefix,"\0\0\1\272",4))return GH_VIDEO_CODEC;
 for(k=0;k+8<=sizeof(prefix);k++)if(!memcmp(prefix+k,"\0\0\1\263",4)){unsigned w=((unsigned)prefix[k+4]<<4)|(prefix[k+5]>>4),h=((unsigned)(prefix[k+5]&15)<<8)|prefix[k+6];if(w!=source->width||h!=448||(prefix[k+7]&15)!=4)return GH_VIDEO_CODEC;sequence=1;break;}
 if(!sequence)return GH_VIDEO_CODEC;
 if(e.size!=source->bytes||e.iso_offset>UINT64_MAX-e.size)return GH_VIDEO_CODEC;input_size=strlen(iso)+160;input=malloc(input_size);p=calloc(1,sizeof(*p));if(!input||!p)goto fail;
 snprintf(input,input_size,"subfile,,start,%llu,end,%llu,,:%s",(unsigned long long)e.iso_offset,(unsigned long long)(e.iso_offset+e.size),iso);p->owner=GetCurrentThreadId();p->present=present;p->context=context;p->width=source->width;p->rgba=malloc(p->width*448*4);p->pcm=malloc(pcm_limit);if(!p->rgba||!p->pcm)goto fail;
 error=launch(ffmpeg,input,1,&audio);if(error)goto fail;
 for(;;){unsigned char chunk[16384];BOOL ok=ReadFile(audio.read,chunk,sizeof(chunk),&read,NULL);if(!ok&&GetLastError()!=ERROR_BROKEN_PIPE){error=GH_VIDEO_PROCESS;goto fail;}if(!read)break;if(read>pcm_limit-p->pcm_bytes){error=GH_VIDEO_CODEC;goto fail;}memcpy(p->pcm+p->pcm_bytes,chunk,read);p->pcm_bytes+=read;}
 if(WaitForSingleObject(audio.process,10000)!=WAIT_OBJECT_0||!GetExitCodeProcess(audio.process,&code)||code||!p->pcm_bytes||p->pcm_bytes%4){error=GH_VIDEO_CODEC;goto fail;}stop(&audio);
 memset(&format,0,sizeof(format));format.wFormatTag=WAVE_FORMAT_PCM;format.nChannels=2;format.nSamplesPerSec=48000;format.wBitsPerSample=16;format.nBlockAlign=4;format.nAvgBytesPerSec=192000;
 if(waveOutOpen(&p->audio,WAVE_MAPPER,&format,0,0,CALLBACK_NULL)!=MMSYSERR_NOERROR){error=GH_VIDEO_AUDIO;goto fail;}
 gh_test_session_volume_observation volume;
 if(gh_test_session_volume_before_waveout("movie",(uintptr_t)p->audio,&volume)!=GH_TEST_SESSION_VOLUME_OK){error=GH_VIDEO_AUDIO;goto fail;}
 p->header.lpData=(LPSTR)p->pcm;p->header.dwBufferLength=(DWORD)p->pcm_bytes;
 if(waveOutPrepareHeader(p->audio,&p->header,sizeof(p->header))!=MMSYSERR_NOERROR){error=GH_VIDEO_AUDIO;goto fail;}p->prepared=1;
 error=launch(ffmpeg,input,0,&p->video);if(error)goto fail;p->trace_stream=gh_winmm_trace_stream();free(input);*out=p;return GH_VIDEO_OK;
fail:stop(&audio);free(input);gh_video_close(p);return error;
}
gh_video_error gh_video_open_movie0(const char *iso,const char *ffmpeg,
 gh_video_present present,void *context,gh_video_player **out)
{
 static const movie_source logo={"movie/clover.sfd",1935360,640,10};
 return open_movie(&logo,iso,ffmpeg,present,context,out);
}

gh_video_error gh_video_open_staff(const char *iso,const char *ffmpeg,int us,
 gh_video_present present,void *context,gh_video_player **out)
{
 /* Movie constructor 2B51BC / 2B56A8, entry 1 in each table. */
 static const movie_source staff[]={
  {"movie/staff.sfd",111650816,512,180},
  {"movie/staff_us.sfd",110864384,512,180}
 };
 if(us!=0&&us!=1)return GH_VIDEO_ARGUMENT;
 return open_movie(staff+us,iso,ffmpeg,present,context,out);
}
gh_video_error gh_video_set_muted(gh_video_player*p,int muted){if(!p||GetCurrentThreadId()!=p->owner||p->started||(muted!=0&&muted!=1))return GH_VIDEO_ARGUMENT;p->muted=muted;return GH_VIDEO_OK;}
gh_video_error gh_video_set_paused(gh_video_player *p,int paused)
{
 if(!p||GetCurrentThreadId()!=p->owner||(paused!=0&&paused!=1))return GH_VIDEO_ARGUMENT;
 if(p->error)return p->error;
 if(p->paused==paused)return GH_VIDEO_OK;
 LARGE_INTEGER now;
 if(!QueryPerformanceCounter(&now))return p->error=GH_VIDEO_AUDIO;
 if(p->started){
  if(!paused&&(now.QuadPart<p->pause_start.QuadPart||
     now.QuadPart-p->pause_start.QuadPart>INT64_MAX-p->start.QuadPart))
   return p->error=GH_VIDEO_ARGUMENT;
  const MMRESULT error=paused?waveOutPause(p->audio):waveOutRestart(p->audio);
  if(error!=MMSYSERR_NOERROR)return p->error=GH_VIDEO_AUDIO;
  if(paused)p->pause_start=now;
  else p->start.QuadPart+=now.QuadPart-p->pause_start.QuadPart;
 }
 p->paused=paused;
 return GH_VIDEO_OK;
}

gh_video_error gh_video_poll(gh_video_player*p,gh_video_status*out){
 LARGE_INTEGER now;uint64_t ns,due;size_t used=0;DWORD count=0;if(!p||!out||GetCurrentThreadId()!=p->owner)return GH_VIDEO_ARGUMENT;memset(out,0,sizeof(*out));if(p->error)return p->error;
 if(p->paused){
  out->frames_presented=p->frames;out->audio_sample_frames=p->pcm_bytes/4;
  out->video_eof=p->eof;out->audio_done=p->started&&(p->header.dwFlags&WHDR_DONE)!=0;
  out->complete=p->eof&&out->audio_done;out->process_exit=p->exit_code;
  return GH_VIDEO_OK;
 }
#if defined(GH_NATIVE_STARTUP_QA)
 if(p->width==640&&!p->started&&!qa_movie_schedule_load(&p->qa_schedule))
     return p->error=GH_VIDEO_ARGUMENT;
#endif
 if(!p->started){
  gh_winmm_pcm_metrics decoded={0};
  if(p->trace_stream)decoded=gh_winmm_pcm16_stereo_metrics(p->pcm,p->pcm_bytes/4);
  QueryPerformanceFrequency(&p->frequency);QueryPerformanceCounter(&p->start);
  if(p->muted)memset(p->pcm,0,p->pcm_bytes);
  if(waveOutWrite(p->audio,&p->header,sizeof(p->header))!=MMSYSERR_NOERROR)return p->error=GH_VIDEO_AUDIO;
  if(p->trace_stream)gh_winmm_trace_submit("movie",p->trace_stream,1,p->pcm_bytes/4,48000,p->muted,
      decoded,p->muted?(gh_winmm_pcm_metrics){0}:decoded);
  p->started=1;
 }
 QueryPerformanceCounter(&now);ns=(uint64_t)(now.QuadPart-p->start.QuadPart)*1000000000/(uint64_t)p->frequency.QuadPart;due=p->frames*UINT64_C(1001000000000)/30000;
 int consume=ns>=due;
#if !defined(GH_NATIVE_STARTUP_QA)
 if(p->width==640&&!p->eof&&gh_native_media_observation_enabled()){
#else
 /* Only the CPU replay sink consumes PCM synchronously. Allow it
  * one real staff picture per poll, independent of the logo tape. */
 if(p->width==512&&p->started&&(p->header.dwFlags&WHDR_DONE)){
  const char *fast=getenv("GODHAND_QA_CPU_FAST_MOVIE_POLLS");
  if(fast&&!strcmp(fast,"1"))consume=1;
 }
 if(p->width==640&&!p->eof){
#endif
     const unsigned long poll=p->qa_schedule.poll++;
#if defined(GH_NATIVE_STARTUP_QA)
     if(p->qa_schedule.enabled){
         if(p->frames>QA_MOVIE0_FRAMES)return p->error=GH_VIDEO_CODEC;
         consume=poll==p->qa_schedule.due[p->frames];
     }
#endif
     if(consume&&p->frames<=QA_MOVIE0_FRAMES)p->qa_schedule.read_at[p->frames]=poll;
 }
 if(!p->eof&&consume){
  while(used<p->width*448*4){BOOL ok=ReadFile(p->video.read,p->rgba+used,(DWORD)(p->width*448*4-used),&count,NULL);if(!ok&&GetLastError()!=ERROR_BROKEN_PIPE)return p->error=GH_VIDEO_PROCESS;if(!count)break;used+=count;}
#if defined(GH_NATIVE_STARTUP_QA)
  if(p->qa_schedule.enabled&&((used==0)!=(p->frames==QA_MOVIE0_FRAMES)))
      return p->error=GH_VIDEO_CODEC;
#endif
  if(!used){DWORD code;if(WaitForSingleObject(p->video.process,10000)!=WAIT_OBJECT_0||!GetExitCodeProcess(p->video.process,&code))return p->error=GH_VIDEO_PROCESS;p->exit_code=code;if(code||!p->frames)return p->error=GH_VIDEO_CODEC;p->eof=1;}
  else{if(used!=p->width*448*4)return p->error=GH_VIDEO_CODEC;if(!p->present(p->context,p->rgba,used,p->width,448,due))return p->error=GH_VIDEO_PRESENT;p->frames++;}
  if(p->width==640&&p->eof&&p->frames==QA_MOVIE0_FRAMES){
#if defined(GH_NATIVE_STARTUP_QA)
   qa_report_movie_polls(&p->qa_schedule);
#else
   if(gh_native_media_observation_enabled())qa_report_movie_polls(&p->qa_schedule);
#endif
  }
 }
 out->frames_presented=p->frames;out->audio_sample_frames=p->pcm_bytes/4;out->video_eof=p->eof;out->audio_done=(p->header.dwFlags&WHDR_DONE)!=0;out->complete=p->eof&&out->audio_done;out->process_exit=p->exit_code;
 if(p->trace_stream&&out->audio_done&&!p->trace_done){
  gh_winmm_trace_complete("movie",p->trace_stream,1,out->audio_sample_frames);
  p->trace_done=1;
 }
 return GH_VIDEO_OK;
}

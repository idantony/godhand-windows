/* Explicit diagnostic only. Called after the real swapchain copy, before
 * Present can discard it. Never redraws or reads the desktop/other windows. */
static bool configure_capture(gh_window_host *p){
 DWORD n=GetEnvironmentVariableW(L"GODHAND_WINDOW_CAPTURE_DIR",nullptr,0);
 if(!n)return GetLastError()==ERROR_ENVVAR_NOT_FOUND;
 if(n>32768)return false;std::vector<wchar_t> path(n);
 if(GetEnvironmentVariableW(L"GODHAND_WINDOW_CAPTURE_DIR",path.data(),n)!=n-1)return false;
 p->capture_dir=path.data();
 if(!std::filesystem::path(p->capture_dir).is_absolute())return false;
 DWORD a=GetFileAttributesW(p->capture_dir.c_str());
 return a!=INVALID_FILE_ATTRIBUTES&&(a&FILE_ATTRIBUTE_DIRECTORY);
}
static bool capture_write_new(const std::wstring &path,const void *bytes,size_t size){
 HANDLE h=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(h==INVALID_HANDLE_VALUE)return false;DWORD written=0;
 bool ok=size<=MAXDWORD&&WriteFile(h,bytes,(DWORD)size,&written,nullptr)&&written==size;
 if(!CloseHandle(h))ok=false;if(!ok)DeleteFileW(path.c_str());return ok;
}
static void capture_backbuffer(gh_window_host *p,ID3D11Texture2D *buffer){
 if(p->capture_dir.empty())return;++p->capture_present;
 const std::wstring request=p->capture_dir+L"/request.txt";
 HANDLE file=CreateFileW(request.c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
 if(file==INVALID_HANDLE_VALUE)return;
 char text[32];DWORD count=0;bool read=ReadFile(file,text,sizeof(text),&count,nullptr)!=0;CloseHandle(file);
 uint64_t token=0;bool valid=read&&count>1&&count<sizeof(text)&&text[count-1]=='\n';
 for(DWORD i=0;valid&&i+1<count;i++){
  unsigned d=(unsigned char)text[i]-'0';if(d>9||token>(UINT64_MAX-d)/10)valid=false;else token=token*10+d;
 }
 if(!valid||!token){if(!p->capture_bad_request)std::fprintf(stderr,"NATIVE_WINDOW_CAPTURE {\"status\":\"bad-request\"}\n");p->capture_bad_request=true;return;}
 p->capture_bad_request=false;if(token<=p->capture_token)return;p->capture_token=token;
 D3D11_TEXTURE2D_DESC desc={};buffer->GetDesc(&desc);
 bool ok=desc.Width==p->width&&desc.Height==p->height&&desc.Format==DXGI_FORMAT_R8G8B8A8_UNORM&&desc.SampleDesc.Count==1;
 std::vector<unsigned char> pixels;
 D3D11_MAPPED_SUBRESOURCE map={};
 if(ok){p->context.p->CopyResource(p->staging.p,buffer);ok=SUCCEEDED(p->context.p->Map(p->staging.p,0,D3D11_MAP_READ,0,&map));}
 if(ok){pixels.resize((size_t)p->width*p->height*4);for(unsigned y=0;y<p->height;y++)std::memcpy(pixels.data()+(size_t)y*p->width*4,(unsigned char*)map.pData+(size_t)y*map.RowPitch,(size_t)p->width*4);p->context.p->Unmap(p->staging.p,0);}
 const std::wstring stem=p->capture_dir+L"/backbuffer-"+std::to_wstring(token);
 char meta[512];int n=std::snprintf(meta,sizeof(meta),"{\"status\":\"captured\",\"source\":\"swapchain-backbuffer-before-present\",\"token\":%llu,\"present_serial\":%llu,\"width\":%u,\"height\":%u,\"format\":\"RGBA8\",\"bytes\":%zu}\n",(unsigned long long)token,(unsigned long long)p->capture_present,p->width,p->height,pixels.size());
 if(ok)ok=n>0&&(size_t)n<sizeof(meta)&&capture_write_new(stem+L".rgba",pixels.data(),pixels.size())&&capture_write_new(stem+L".json",meta,(size_t)n);
 std::fprintf(stderr,"NATIVE_WINDOW_CAPTURE {\"status\":\"%s\",\"source\":\"swapchain-backbuffer-before-present\",\"token\":%llu,\"present_serial\":%llu,\"width\":%u,\"height\":%u}\n",ok?"captured":"failed",(unsigned long long)token,(unsigned long long)p->capture_present,p->width,p->height);
}

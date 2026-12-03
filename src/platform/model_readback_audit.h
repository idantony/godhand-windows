#ifndef GH_MODEL_READBACK_AUDIT_H
#define GH_MODEL_READBACK_AUDIT_H
#include <cstdint>
#include <cstddef>
#include <vector>
#include <cstring>
// Diagnostics only: fingerprints summarize actual copied bytes; repeat() additionally
// uses full byte equality, frame identity and conservative write generations.
struct ModelReadbackAudit {
 uint64_t color=0,depth=0,tick=0,frame=0,ordinal=0,last_color=0,last_depth=0,last_color_frame=0,last_depth_frame=0;
 uint32_t pc=0,kind=0,source=0,destination=0; const char *site="unspecified";
 bool enabled=false,have_color=false,have_depth=false;
 std::vector<uint8_t> previous_color,previous_depth;
 bool active()const{return enabled&&((tick>=537&&tick<=567)||(tick>=1917&&tick<=1947));}
 void write(bool c,bool d){if(c)++color;if(d)++depth;}
 static uint64_t hash(const void *data,size_t n){auto b=static_cast<const uint8_t*>(data);uint64_t h=UINT64_C(14695981039346656037);for(size_t i=0;i<n;++i){h^=b[i];h*=UINT64_C(1099511628211);}return h;}
 bool repeat(const void *data,size_t n,bool z){auto &v=z?previous_depth:previous_color;bool &have=z?have_depth:have_color;auto &last=z?last_depth:last_color;auto &last_frame=z?last_depth_frame:last_color_frame;bool same=have&&last_frame==frame&&last==(z?depth:color)&&v.size()==n&&!std::memcmp(v.data(),data,n);v.assign(static_cast<const uint8_t*>(data),static_cast<const uint8_t*>(data)+n);last=z?depth:color;last_frame=frame;have=true;return same;}
};
// Renderer-owned staging planes. No caller buffer is retained or borrowed.
// A successful Map completes a plane; every possible UAV mutation advances
// its generation, even if masks/raster coverage ultimately leave bytes equal.
struct ModelReadbackStaging {
 uint64_t color_generation=0,depth_generation=0;bool color_valid=false,depth_valid=false;
 bool reusable(bool z,uint64_t generation)const{return z?(depth_valid&&depth_generation==generation):(color_valid&&color_generation==generation);}
 void completed(bool z,uint64_t generation){if(z){depth_generation=generation;depth_valid=true;}else{color_generation=generation;color_valid=true;}}
};
#endif

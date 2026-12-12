/* Independent old loop, including its original PSMT4 address expression. */
static uint64_t pitch_oracle4(unsigned x,unsigned y,unsigned pitch){
 unsigned bx=(x%128)/32,by=(y%128)/16,cx=x%32,cy=y%16;
 unsigned block=((bx&1)<<1)^((bx&2)<<2)^(by&1)^((by&2)<<1)^((by&4)<<2);
 unsigned col=((cx&1)<<3)^((cx&2)<<4)^((cx&4)<<4)^((cx&8)>>2)^((cx&16)>>2)^((cy&1)<<4)^((cy&2)?65:0)^((cy&4)?192:0)^((cy&8)<<5);
 return ((uint64_t)x/128+(uint64_t)(y/128)*pitch)*16384+block*512+col;
}
#if defined(__GNUC__)
#define PITCH_NOINLINE __attribute__((noinline))
#else
#define PITCH_NOINLINE
#endif
static PITCH_NOINLINE int pitch_old(unsigned psm,unsigned width,unsigned height,unsigned a,unsigned b){
 if(psm!=19&&psm!=20)return 0;
 int same=1;
 for(unsigned y=0;y<height&&same;y++)for(unsigned x=0;x<width;x++){
  uint64_t first=psm==19?gh_gs_psmt8_offset(x,y,a):pitch_oracle4(x,y,a);
  uint64_t second=psm==19?gh_gs_psmt8_offset(x,y,b):pitch_oracle4(x,y,b);
  if(first!=second){same=0;break;}
 }
 return same;
}
static PITCH_NOINLINE int pitch_fast(unsigned p,unsigned w,unsigned h,unsigned a,unsigned b){
 return gh_gs_indexed_pitch_addresses_equal(p,w,h,a,b);
}
static void check_indexed_pitch_equivalence(void){
 unsigned checks=0;
 const unsigned heights[]={0,1,63,64,65,127,128,129,255,256};
 /* Every raw six-bit TBW, including odd encodings which truncate via /2. */
 for(unsigned p=19;p<=20;p++)for(unsigned a=0;a<64;a++)for(unsigned b=0;b<64;b++)
  for(unsigned i=0;i<sizeof(heights)/sizeof(*heights);i++){
   CHECK(pitch_fast(p,1,heights[i],a/2,b/2)==pitch_old(p,1,heights[i],a/2,b/2));checks++;
  }
 const unsigned widths[]={0,1,3,63,64,127,128,129,256,65535};
 for(unsigned p=19;p<=20;p++)for(unsigned i=0;i<sizeof(widths)/sizeof(*widths);i++){
  CHECK(pitch_fast(p,widths[i],0,0,31)==pitch_old(p,widths[i],0,0,31));
  CHECK(pitch_fast(p,widths[i],129,0,31)==pitch_old(p,widths[i],129,0,31));checks+=2;
 }
 uint32_t random=0x125ab9;
 for(unsigned i=0;i<1000;i++){
  random=random*1664525u+1013904223u;unsigned p=19+(random&1),w=(random>>8)%258;
  random=random*1664525u+1013904223u;unsigned h=(random>>8)%258,a=(random>>3)&31,b=(random>>15)&31;
  CHECK(pitch_fast(p,w,h,a,b)==pitch_old(p,w,h,a,b));checks++;
 }
 for(unsigned p=19;p<=20;p++){
  CHECK(pitch_fast(p,0,65535,0,31)==pitch_old(p,0,65535,0,31));
  CHECK(pitch_fast(p,1,65535,0,31)==pitch_old(p,1,65535,0,31));
  CHECK(pitch_fast(p,65535,65535,31,31));
 }
 CHECK(!pitch_fast(0,0,0,0,0)&&!pitch_fast(18,64,64,0,0)&&!pitch_fast(UINT_MAX,1,1,0,0));
 /* Runtime-selected calls and volatile accumulators prevent loop elimination.
  * This measures the exact predicate, not the whole material/scene pipeline. */
 volatile unsigned sink=0;
 const unsigned iterations=2000;
 clock_t begin=clock();
 for(unsigned i=0;i<iterations;i++)sink+=(unsigned)pitch_old(19,256,256,i&31,i&31);
 double old_seconds=(double)(clock()-begin)/CLOCKS_PER_SEC;
 begin=clock();
 for(unsigned i=0;i<iterations*1000;i++)sink+=(unsigned)pitch_fast(19,256,256,i&31,i&31);
 double fast_seconds=(double)(clock()-begin)/CLOCKS_PER_SEC;
 CHECK(sink==iterations+iterations*1000);
 printf("PITCH_BENCH oracle_checks=%u old_calls=%u old_seconds=%.9f fast_calls=%u fast_seconds=%.9f scope=integer-all-pixel-pitch-validation-only\n",checks,iterations,old_seconds,iterations*1000,fast_seconds);
}
#undef PITCH_NOINLINE

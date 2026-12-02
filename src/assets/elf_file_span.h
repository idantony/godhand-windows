#ifndef GH_ELF_FILE_SPAN_H
#define GH_ELF_FILE_SPAN_H
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static inline uint16_t gh_elf_le16(const uint8_t *p){
    return (uint16_t)(p[0]|(uint16_t)p[1]<<8);
}
static inline uint32_t gh_elf_le32(const uint8_t *p){
    return gh_elf_le16(p)|(uint32_t)gh_elf_le16(p+2)<<16;
}
/* Read-only file bytes in an ELF32 MIPS load segment. Zero-fill belongs to
 * a different reader. Match the first segment that contains the whole span. */
static inline const uint8_t *gh_elf_file_span(const void *image,size_t size,
                                              uint32_t address,size_t bytes){
    const uint8_t *b=image;
    if(!b||size<52||memcmp(b,"\177ELF\1\1",6)||gh_elf_le16(b+18)!=8)return NULL;
    size_t table=gh_elf_le32(b+28),stride=gh_elf_le16(b+42),count=gh_elf_le16(b+44);
    if(stride<32||table>size||count>(size-table)/stride)return NULL;
    for(size_t i=0;i<count;++i){
        const uint8_t *ph=b+table+i*stride;
        uint32_t start=gh_elf_le32(ph+8),file_bytes=gh_elf_le32(ph+16);
        size_t offset=gh_elf_le32(ph+4);
        if(gh_elf_le32(ph)!=1||address<start)continue;
        size_t delta=address-start;
        if(delta>file_bytes||bytes>file_bytes-delta||offset>size||
           delta>size-offset||bytes>size-offset-delta)continue;
        return b+offset+delta;
    }
    return NULL;
}
#endif

/* func_FE_062908 -- 728 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a compressed WAD file: reads and checks its header, places the archive
 * at the caller's buffer or in a new allocation, unpacks it in place and turns
 * its offsets into pointers. Returns 1 when the archive is ready.
 * The flag is ignored.
 */

typedef struct WAD_HEADER {
    char magic[4];                  /* 0x00 */
    char pad_04[0x34];
    unsigned int checksum;          /* 0x38 */
    int version;                    /* 0x3C */
    unsigned int size;              /* 0x40 */
    unsigned int packedSize;        /* 0x44 */
    char pad_48[0x78];
} WAD_HEADER;                       /* 0xC0 */

extern int *D_FE_001087F0;
extern const char D_FE_00124CA0[];
extern const char D_FE_00124E90[];
extern const char D_FE_00124EC0[];
extern const char D_FE_00124EC8[];

extern int *HIT_fopen_internal__FPCcT0(const char *name, const char *mode);
extern int HIT_fread__FPvUiUiPi(void *dst, unsigned int size, unsigned int count, int *file);
extern int HIT_fclose__FPi(int *file);
extern void *memset(void *dst, int value, unsigned int size);
extern int memcmp(const void *a, const void *b, unsigned int n);
extern void Printf__6ApeLogPCce(const char *format, ...);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);
extern unsigned int TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc(unsigned char *src, unsigned char *dst,
    unsigned int srcSize, unsigned int *checksum, unsigned char *work, unsigned char *(*refill)(unsigned char *));
extern void WAD_OffsetsToPointers__FP10WAD_HEADER(WAD_HEADER *archive);

int func_FE_062908(const char *name, WAD_HEADER **archive, unsigned char **buf, int flag)
{
    WAD_HEADER header;
    unsigned int checksum;
    unsigned int size;
    int count;
    unsigned char *mem;
    unsigned char *end;
    unsigned char *src;

    D_FE_001087F0 = HIT_fopen_internal__FPCcT0(name, D_FE_00124CA0);
    if (D_FE_001087F0 == 0) {
        return 0;
    }
    memset(&header, 0, sizeof(header));
    count = HIT_fread__FPvUiUiPi(&header, sizeof(header), 1, D_FE_001087F0);
    Printf__6ApeLogPCce(D_FE_00124E90, header.size >> 10, name);
    if (count != 1) {
        HIT_fclose__FPi(D_FE_001087F0);
        return 0;
    }
    if (memcmp(&header, D_FE_00124EC0, 4) != 0 || header.version != 7) {
        HIT_fclose__FPi(D_FE_001087F0);
        return 0;
    }

    mem = 0;
    if (buf != 0) {
        mem = *buf;
        end = mem + (header.size + sizeof(WAD_HEADER));
        *buf = (unsigned char *)(((unsigned int)end + 0x20013) & ~0xFU);
    } else {
        size = header.size + sizeof(WAD_HEADER) + 0x20004;
        Printf__6ApeLogPCce(D_FE_00124EC8, header.size >> 10, name);
        if (size != 0) {
            mem = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
        }
        end = mem + header.size + sizeof(WAD_HEADER);
    }
    if (mem == 0 || end == 0) {
        HIT_fclose__FPi(D_FE_001087F0);
        return 0;
    }

    src = mem + (header.size + sizeof(WAD_HEADER)) - header.packedSize + 0x20000;
    src = (unsigned char *)((unsigned int)src & ~0xFU);
    *(WAD_HEADER *)mem = header;
    if (HIT_fread__FPvUiUiPi(src, header.packedSize, 1, D_FE_001087F0) != 1) {
        HIT_fclose__FPi(D_FE_001087F0);
        return 0;
    }
    size = TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc(src, mem + sizeof(WAD_HEADER), header.packedSize, &checksum, 0, 0);
    *archive = (WAD_HEADER *)mem;
    if (D_FE_001087F0 != 0) {
        HIT_fclose__FPi(D_FE_001087F0);
    }
    if (size != (*archive)->size) {
        if (mem != 0) {
            _Free__6ApeMemPv10ApeMemPool(mem, 0);
        }
        return 0;
    }
    if ((*archive)->checksum != checksum) {
        return 0;
    }
    WAD_OffsetsToPointers__FP10WAD_HEADER(*archive);
    return 1;
}

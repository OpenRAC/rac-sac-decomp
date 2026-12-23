/* WAD_Load__FPCcP10WAD_HEADERPP10WAD_HEADER -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unpacks a compressed WAD image into newly allocated memory, checks its
 * size and checksum and turns its offsets into pointers.
 */

typedef struct WAD_HEADER {
    char pad_00[0x38];
    unsigned int checksum;          /* 0x38 */
    int version;                    /* 0x3C */
    unsigned int unpackedSize;      /* 0x40 */
    unsigned int packedSize;        /* 0x44 */
    char pad_48[0x78];
} WAD_HEADER;

typedef unsigned char *(*RefillFn)(unsigned char *);

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern unsigned int TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc(unsigned char *src, unsigned char *dst,
    unsigned int size, unsigned int *checksum, unsigned char *buffer, RefillFn refill);
extern void WAD_OffsetsToPointers__FP10WAD_HEADER(WAD_HEADER *wad);

static __inline__ void *Allocate(unsigned int size, int pool, int alignment)
{
    if (size != 0) {
        return _Alloc__6ApeMemUi10ApeMemPooli(size, pool, alignment);
    }
    return 0;
}

int WAD_Load__FPCcP10WAD_HEADERPP10WAD_HEADER(const char *name, WAD_HEADER *packed, WAD_HEADER **out)
{
    WAD_HEADER *wad;
    unsigned int checksum;
    unsigned int size;

    if (packed->version != 7) {
        return 0;
    }
    wad = Allocate(packed->unpackedSize + sizeof(WAD_HEADER), 0, 16);
    if (wad == 0) {
        return 0;
    }
    *wad = *packed;
    size = TJZIP_Decompress__FPUcT0UiPUiT0PFPUc_PUc((unsigned char *)(packed + 1), (unsigned char *)(wad + 1),
        packed->packedSize, &checksum, 0, 0);
    *out = wad;
    if (packed->checksum != checksum) {
        return 0;
    }
    if (size != packed->unpackedSize) {
        return 0;
    }
    WAD_OffsetsToPointers__FP10WAD_HEADER(wad);
    return 1;
}

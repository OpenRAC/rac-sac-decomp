/* VEC3_LoadFile__FPCcPP4VEC3PUi -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a file of vectors into a newly allocated array, replacing the previous
 * one. Returns whether the whole file could be read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Vec3FileHeader {
    char magic[4];                          /* 0x00 */
    int version;                            /* 0x04 */
    unsigned int count;                     /* 0x08 */
} Vec3FileHeader;

extern int *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern unsigned int HIT_fread__FPvUiUiPi(void *buffer, unsigned int size, unsigned int count, int *file);
extern int HIT_fclose__FPi(int *file);
extern int memcmp(const void *a, const void *b, unsigned int n);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern const char D_FE_00124CA0[];          /* read mode */
extern const char D_FE_00125078[];          /* "V3L " */

static __inline__ void *Alloc(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

unsigned char VEC3_LoadFile__FPCcPP4VEC3PUi(const char *name, VEC3 **vectors, unsigned int *count)
{
    Vec3FileHeader header;
    unsigned char ok = 1;
    int *file = HIT_fopen_easy__FPCcT0(name, D_FE_00124CA0);

    if (file == 0) {
        ok = 0;
    } else if (HIT_fread__FPvUiUiPi(&header, sizeof(header), 1, file) != 1) {
        ok = 0;
    } else if (memcmp(header.magic, D_FE_00125078, 4) != 0) {
        ok = 0;
    } else if (header.version != 0) {
        ok = 0;
    } else if (header.count == 0) {
        ok = 0;
    } else {
        *count = header.count;
        if (*vectors != 0) {
            _Free__6ApeMemPv10ApeMemPool(*vectors, 0);
        }
        *vectors = Alloc(header.count * sizeof(VEC3));
        if (*vectors == 0) {
            ok = 0;
        } else if (HIT_fread__FPvUiUiPi(*vectors, sizeof(VEC3), header.count, file) != header.count) {
            ok = 0;
        }
    }
    if (file != 0) {
        HIT_fclose__FPi(file);
    }
    return ok;
}

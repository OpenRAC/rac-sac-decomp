/* VEC3_WriteFile__FPCcP4VEC3Ui -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes an array of points to a file: a tagged header with the count, then the points.
 *
 * As in the original code, each failed step clears the result on its own, and the tag is
 * copied with its terminator, which the version then overwrites.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC3_FileHeader {
    char tag[4];
    int version;
    unsigned int count;
} VEC3_FileHeader;

extern const char D_FE_00125068[];
extern const char D_FE_00125078[5] __attribute__((aligned(8)));    /* "V3L " */
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern int *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern unsigned int HIT_fwrite__FPvUiUiPi(void *data, unsigned int size, unsigned int count, int *file);
extern int HIT_fclose__FPi(int *file);

static __inline__ unsigned int WriteHeader(int *file, unsigned int count)
{
    VEC3_FileHeader header;

    memcpy(header.tag, D_FE_00125078, sizeof(D_FE_00125078));
    header.version = 0;
    header.count = count;
    return HIT_fwrite__FPvUiUiPi(&header, sizeof(header), 1, file);
}

int VEC3_WriteFile__FPCcP4VEC3Ui(const char *name, VEC3 *points, unsigned int count)
{
    int *file = HIT_fopen_easy__FPCcT0(name, D_FE_00125068);
    int ok = 1;

    if (file == 0)
        ok = 0;
    else if (WriteHeader(file, count) != 1)
        ok = 0;
    else if (points == 0)
        ok = 0;
    else if (HIT_fwrite__FPvUiUiPi(points, sizeof(VEC3), count, file) != count)
        ok = 0;
    if (file != 0)
        HIT_fclose__FPi(file);
    return ok;
}

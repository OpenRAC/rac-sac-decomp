/* OSAMP_LoadFile__FPCcP18OcclSampFileHeaderPP4VEC3P16OcclSampFileGrid -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads an occlusion sample file: checks its header, then loads the sample points and
 * the grid into new memory. Returns 0 when the file is missing or not valid.
 * Every step that fails clears the result on its own.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct OcclSampFileHeader {
    char magic[4];              /* 0x00 */
    int version;                /* 0x04 */
    unsigned int numPoints;     /* 0x08 */
    unsigned int gridSize;      /* 0x0C */
    unsigned int numCells;      /* 0x10 */
    char pad_14[0x1C];
} OcclSampFileHeader;

typedef struct OcclSampFileGrid {
    int *buf_0;                 /* 0x00 */
    int *buf_1;                 /* 0x04 */
    char *buf_2;                /* 0x08 */
} OcclSampFileGrid;

extern const char D_FE_00124CA0[];
extern const char D_FE_00125070[];          /* "OSMP" */
extern int *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern unsigned int HIT_fread__FPvUiUiPi(void *data, unsigned int size, unsigned int count, int *file);
extern int HIT_fclose__FPi(int *file);
extern int memcmp(const void *a, const void *b, unsigned int n);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);

/* An empty block is no block at all. */
static __inline__ void *Allocate(unsigned int size)
{
    if (size != 0)
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    return 0;
}

/* Replaces the point array by one of the size the header asks for. */
static __inline__ VEC3 *ReplacePoints(VEC3 **points, const OcclSampFileHeader *header)
{
    if (*points != 0)
        _Free__6ApeMemPv10ApeMemPool(*points, 0);
    *points = Allocate(header->numPoints * sizeof(VEC3));
    return *points;
}

int OSAMP_LoadFile__FPCcP18OcclSampFileHeaderPP4VEC3P16OcclSampFileGrid(const char *name,
    OcclSampFileHeader *header, VEC3 **points, OcclSampFileGrid *grid)
{
    int *file = HIT_fopen_easy__FPCcT0(name, D_FE_00124CA0);
    int ok = 1;
    char *data;

    if (file == 0) {
        ok = 0;
    } else if (HIT_fread__FPvUiUiPi(header, sizeof(OcclSampFileHeader), 1, file) != 1) {
        ok = 0;
    } else if (memcmp(header, D_FE_00125070, 4) != 0) {
        ok = 0;
    } else if (header->version != 1) {
        ok = 0;
    } else if (header->numPoints == 0) {
        ok = 0;
    } else if (ReplacePoints(points, header) == 0
               || HIT_fread__FPvUiUiPi(*points, sizeof(VEC3), header->numPoints, file) != header->numPoints) {
        ok = 0;
    } else if ((data = Allocate(header->gridSize)) == 0
               || HIT_fread__FPvUiUiPi(data, 1, header->gridSize, file) != header->gridSize) {
        ok = 0;
    } else {
        grid->buf_0 = (int *)data;
        data += header->numCells * 4;
        grid->buf_1 = (int *)data;
        data += header->numCells * 4;
        grid->buf_2 = data;
    }
    if (file != 0)
        HIT_fclose__FPi(file);
    return ok;
}

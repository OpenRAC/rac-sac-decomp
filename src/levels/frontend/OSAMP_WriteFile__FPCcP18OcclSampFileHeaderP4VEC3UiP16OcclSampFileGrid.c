/* OSAMP_WriteFile__FPCcP18OcclSampFileHeaderP4VEC3UiP16OcclSampFileGrid -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes an occlusion sample file: the header, the sample points and the three arrays
 * of the grid. Returns 0 when anything could not be written.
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

extern const char D_FE_00125068[];
extern int *HIT_fopen_easy__FPCcT0(const char *name, const char *mode);
extern unsigned int HIT_fwrite__FPvUiUiPi(const void *data, unsigned int size, unsigned int count, int *file);
extern int HIT_fclose__FPi(int *file);

int OSAMP_WriteFile__FPCcP18OcclSampFileHeaderP4VEC3UiP16OcclSampFileGrid(const char *name,
    OcclSampFileHeader *header, VEC3 *points, unsigned int numPoints, OcclSampFileGrid *grid)
{
    int *file = HIT_fopen_easy__FPCcT0(name, D_FE_00125068);
    int ok = 1;
    unsigned int written;

    if (file == 0) {
        ok = 0;
    } else if (HIT_fwrite__FPvUiUiPi(header, sizeof(OcclSampFileHeader), 1, file) != 1) {
        ok = 0;
    } else if (points == 0 || HIT_fwrite__FPvUiUiPi(points, sizeof(VEC3), numPoints, file) != numPoints) {
        ok = 0;
    } else if ((written = HIT_fwrite__FPvUiUiPi(grid->buf_0, 4, header->numCells, file)) != header->numCells) {
        ok = 0;
    } else if ((written = HIT_fwrite__FPvUiUiPi(grid->buf_1, 4, header->numCells, file)) != header->numCells) {
        ok = 0;
    } else if ((written = HIT_fwrite__FPvUiUiPi(grid->buf_2, 1, header->numCells, file)) != header->numCells) {
        ok = 0;
    }
    if (file != 0)
        HIT_fclose__FPi(file);
    return ok;
}

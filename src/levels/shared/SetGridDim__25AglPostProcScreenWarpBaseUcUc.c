/* SetGridDim__25AglPostProcScreenWarpBaseUcUc -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the number of grid cells, at most fifteen each way, and rebuilds the
 * strip indices.
 *
 * As in the original code, both parameters are also stored to memory for the
 * minimum, and those copies are never read back.
 */

typedef struct AglPostProcScreenWarpBase {
    char pad_00[0x1651];
    unsigned char gridX;        /* 0x1651 */
    unsigned char gridY;        /* 0x1652 */
} AglPostProcScreenWarpBase;

extern void CreateGridIndices__25AglPostProcScreenWarpBase(AglPostProcScreenWarpBase *self);

static __inline__ unsigned char Min(const unsigned char *a, unsigned char b)
{
    return *a < b ? *a : b;
}

void SetGridDim__25AglPostProcScreenWarpBaseUcUc(AglPostProcScreenWarpBase *self, unsigned char x, unsigned char y)
{
    self->gridX = Min(&x, 15);
    self->gridY = Min(&y, 15);
    CreateGridIndices__25AglPostProcScreenWarpBase(self);
}

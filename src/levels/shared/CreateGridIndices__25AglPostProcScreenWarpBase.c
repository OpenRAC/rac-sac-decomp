/* CreateGridIndices__25AglPostProcScreenWarpBase -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the index list of the grid as one triangle strip: for each row, pairs of a vertex
 * and the one below it, then two repeated indices that lead to the next row. The last two
 * are taken off again at the end.
 */

typedef struct AglPostProcScreenWarpBase {
    char pad_0000[0x1418];
    unsigned short indices[0x11C];  /* 0x1418 */
    char pad_1650;
    unsigned char columns;          /* 0x1651 */
    unsigned char rows;             /* 0x1652 */
    unsigned short numIndices;      /* 0x1654 */
} AglPostProcScreenWarpBase;

static __inline__ void AddIndex(AglPostProcScreenWarpBase *self, unsigned short index)
{
    unsigned short *count = &self->numIndices;
    self->indices[(*count)++] = index;
}

void CreateGridIndices__25AglPostProcScreenWarpBase(AglPostProcScreenWarpBase *self)
{
    unsigned short upper = 0;
    unsigned short lower = self->columns + 1;
    unsigned char row;
    unsigned char column;

    self->numIndices = 0;
    for (row = 0; row < self->rows; row++) {
        for (column = 0; column <= self->columns; column++) {
            AddIndex(self, lower++);
            AddIndex(self, upper++);
        }
        AddIndex(self, upper - 1);
        AddIndex(self, lower);
    }
    self->numIndices -= 2;
}

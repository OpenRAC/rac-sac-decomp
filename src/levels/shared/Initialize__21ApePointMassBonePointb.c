/* Initialize__21ApePointMassBonePointb -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a point mass on its bone: the point's offset goes through the matrix of the
 * bone. When the point starts at rest, it also gets no speed.
 */

typedef struct AVec3 {
    int lanes __attribute__((mode(TI), aligned(16)));       /* 0x00 */
} AVec3;

typedef struct AMtx {
    AVec3 row[4];                   /* 0x00 */
} AMtx;

typedef struct PointMassBone {
    char pad_00[8];
    const AMtx *matrix;             /* 0x08 */
} PointMassBone;

typedef struct PointMassSkeleton {
    char pad_00[0x10];
    AMtx matrix;                    /* 0x10 */
} PointMassSkeleton;

typedef struct ApePointMassBonePoint {
    AVec3 velocity;                 /* 0x00 */
    char pad_10[0x10];
    AVec3 position;                 /* 0x20 */
    char pad_30[0x10];
    AVec3 previous;                 /* 0x40 */
    char pad_50[0x20];
    const PointMassSkeleton *skeleton;      /* 0x70 */
    char pad_74[0xC];
    AVec3 offset;                   /* 0x80 */
    const PointMassBone *bone;      /* 0x90 */
} ApePointMassBonePoint;

extern AVec3 _10AVec3Const$ZERO;
extern void Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);
extern void Mul__5AVec3RC4AMtx(AVec3 *self, const AMtx *matrix);

void Initialize__21ApePointMassBonePointb(ApePointMassBonePoint *self, int atRest)
{
    AMtx world;

    Mul__4AMtxRC4AMtxT1(&world, self->bone->matrix, &self->skeleton->matrix);
    self->previous = self->position;
    self->position = self->offset;
    Mul__5AVec3RC4AMtx(&self->position, &world);
    if (atRest) {
        self->previous = self->position;
        self->velocity = _10AVec3Const$ZERO;
    }
}

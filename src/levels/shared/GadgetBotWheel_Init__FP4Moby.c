/* GadgetBotWheel_Init__FP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the wheel record's counters and flag bytes, then copies the object's
 * 4x4 matrix into the record.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1CA418.c.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;              /* 0x00 */
    VEC4 up;                 /* 0x10 */
    VEC4 fwd;                /* 0x20 */
    VEC4 pos;                /* 0x30 */
} MATRIX4;

typedef struct Rec {
    char pad_00[0x0C];
    int w_0C;                /* 0x0C */
    int w_10;                /* 0x10 */
    char pad_14[4];
    MATRIX4 matrix;          /* 0x18 */
    char pad_58[0x40];
    int w_98;                /* 0x98 */
    unsigned char b_9C;      /* 0x9C */
    char pad_9D[3];
    int w_A0;                /* 0xA0 */
    unsigned char b_A4;      /* 0xA4 */
} Rec;

typedef struct Moby {
    MATRIX4 matrix;          /* 0x00 */
    char pad_40[0x58 - 0x40];
    Rec *rec;                /* 0x58 */
    char pad_5C[0x14];
    int w_70;                /* 0x70 */
} Moby;

static __inline__ void CopyMatrix(MATRIX4 *d, const MATRIX4 *s)
{
    d->fwd.x = s->fwd.x;
    d->fwd.y = s->fwd.y;
    d->fwd.z = s->fwd.z;
    d->fwd.w = s->fwd.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

int GadgetBotWheel_Init__FP4Moby(Moby *self)
{
    Rec *r = self->rec;

    r->w_10 = 0;
    r->w_0C = 0;
    r->b_A4 = 0;
    r->w_A0 = 0;
    r->w_98 = 0;
    r->b_9C = 0;
    CopyMatrix(&r->matrix, &self->matrix);
    self->w_70 = 0;
    return 1;
}

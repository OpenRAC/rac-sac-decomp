/* OperaAlienLarge_SpawnChildren__FP4Moby -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns two medium aliens where the large one stood, one on each side.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 fwd;                   /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct OperaSharedExposedData {
    int unk_00;                 /* 0x00 */
} OperaSharedExposedData;

typedef struct AlienState {
    char pad_00[0x24];
    OperaSharedExposedData shared; /* 0x24 */
} AlienState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x18];
    AlienState *state;          /* 0x58 */
} Moby;

extern struct Moby *OperaAlienMedium_Spawn__FP7MATRIX4P22OperaSharedExposedData(MATRIX4 *matrix, OperaSharedExposedData *shared);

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

void OperaAlienLarge_SpawnChildren__FP4Moby(Moby *self)
{
    OperaSharedExposedData *shared = &self->state->shared;
    MATRIX4 matrix;

    CopyMatrix(&matrix, &self->matrix);
    matrix.pos.x += self->matrix.right.x;
    matrix.pos.y += self->matrix.right.y;
    matrix.pos.z += self->matrix.right.z;
    OperaAlienMedium_Spawn__FP7MATRIX4P22OperaSharedExposedData(&matrix, shared);

    matrix.pos.x += self->matrix.right.x * -2.0f;
    matrix.pos.y += self->matrix.right.y * -2.0f;
    matrix.pos.z += self->matrix.right.z * -2.0f;
    OperaAlienMedium_Spawn__FP7MATRIX4P22OperaSharedExposedData(&matrix, shared);
}

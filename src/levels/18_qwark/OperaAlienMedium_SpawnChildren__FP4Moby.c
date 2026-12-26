/* OperaAlienMedium_SpawnChildren__FP4Moby -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns two small aliens from a medium one, both raised by one unit and ahead
 * of it, one to each side.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct OperaSharedExposedData OperaSharedExposedData;

typedef struct OperaAlienMediumState {
    char pad_00[0x24];
    int shared[1];                  /* 0x24 */
} OperaAlienMediumState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x58 - 0x40];
    OperaAlienMediumState *state;   /* 0x58 */
} Moby;

extern void OperaAlienSmall_Spawn__FPC7MATRIX4P4VEC3PC22OperaSharedExposedData(const MATRIX4 *matrix, VEC3 *target, const OperaSharedExposedData *shared);

/* Copies a matrix, the forward row first. */
static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Vec3Offset(VEC3 *out, float x, float y, float z)
{
    out->x += x;
    out->y += y;
    out->z += z;
}

void OperaAlienMedium_SpawnChildren__FP4Moby(Moby *moby)
{
    MATRIX4 matrix;
    VEC3 target;
    const OperaSharedExposedData *shared = (const OperaSharedExposedData *)moby->state->shared;

    CopyMatrix(&matrix, &moby->matrix);
    matrix.pos.y += 1.0f;
    Vec3Add(&target, (VEC3 *)&moby->matrix.pos, (VEC3 *)&moby->matrix.forward);
    Vec3Add(&target, &target, (VEC3 *)&moby->matrix.right);
    OperaAlienSmall_Spawn__FPC7MATRIX4P4VEC3PC22OperaSharedExposedData(&matrix, &target, shared);
    Vec3Add(&target, (VEC3 *)&moby->matrix.pos, (VEC3 *)&moby->matrix.forward);
    Vec3Offset(&target, -moby->matrix.right.x, -moby->matrix.right.y, -moby->matrix.right.z);
    OperaAlienSmall_Spawn__FPC7MATRIX4P4VEC3PC22OperaSharedExposedData(&matrix, &target, shared);
}

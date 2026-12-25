/* BOLTACTOR_StateMagnetEnter__FP15BOLTACTOR_Actor -- 728 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts pulling a bolt to its target: picks a random direction in a cone about
 * the raised direction to the target, and a random variant from 0 to 2.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

typedef struct BoltTarget {
    VEC3 pos;                               /* 0x00 */
    char pad_0C[0x1C];
} BoltTarget;

typedef struct BoltActor {
    char pad_00[0x14];
    short state;                            /* 0x14 */
    char pad_16[0x26];
    VEC3 pos;                               /* 0x3C */
    int field_48;                           /* 0x48 */
    unsigned char target;                   /* 0x4C */
    char pad_4D[3];
    void *parent;                           /* 0x50 */
    char pad_54[0xC];
    VEC3 dir;                               /* 0x60 */
    float field_6C;                         /* 0x6C */
    float field_70;                         /* 0x70 */
    int variant;                            /* 0x74 */
} BoltActor;

extern PLAYER *g_pActivePlayer;
extern const BoltTarget D_L01_003B171C[];
extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern int rand(void);
extern void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(VEC3 *dst, const VEC3 *axis, float cosine, float turn);

static __inline__ const VEC3 *GetTargetPos(int target)
{
    if (target == 0) {
        return &g_pActivePlayer->pos;
    }
    return &D_L01_003B171C[target].pos;
}

static __inline__ void VEC_Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Normalizes a vector; one without a length becomes the fallback. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float lengthSquared = in->x * in->x + in->y * in->y + in->z * in->z;

    if (lengthSquared < 9.5367432e-07f) {
        float x = fallback->x;
        float y = fallback->y;
        float z = fallback->z;

        out->x = x;
        out->y = y;
        out->z = z;
    } else {
        float inverse = 1.0f / sqrtf(lengthSquared);

        out->x = inverse * in->x;
        out->y = inverse * in->y;
        out->z = inverse * in->z;
    }
}

void BOLTACTOR_StateMagnetEnter__FP15BOLTACTOR_Actor(BoltActor *self)
{
    VEC3 delta;
    VEC3 dir;
    float cosineRand, cosineMin;
    float turnRand;

    self->state = 3;
    self->parent = 0;
    VEC_Subtract(&delta, GetTargetPos(self->target), &self->pos);
    NormalizeOr(&dir, &delta, &G_UpVector);
    self->dir = dir;
    self->dir.y += 0.5f;
    NormalizeOr(&self->dir, &self->dir, &dir);
    cosineRand = rand();
    cosineMin = 0.5f;
    turnRand = rand();
    MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(&self->dir, &self->dir,
        cosineRand * 4.656613e-10f * (0.9f - cosineMin) + cosineMin,
        turnRand * (6.2831855f * 4.656613e-10f) - 3.1415927f);
    self->field_6C = 0.0f;
    self->field_70 = 0.0f;
    self->variant = (unsigned int)rand() % 3;
}

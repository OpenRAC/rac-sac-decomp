/* Begin__10ArenaDeath -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the dying enemy towards its target, marks it as dead, counts the kill
 * and starts the usual hit reaction.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x24];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct BehaviorOwner {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} BehaviorOwner;

typedef struct ArenaDeath {
    char pad_00[0x4];
    BehaviorOwner *owner; /* 0x04 */
} ArenaDeath;

extern float sqrtf(float x);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void Arena_IncrementEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv(void);
extern void Begin__11ArenaGetHit(ArenaDeath *self);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Normalizes a vector, or takes the fallback when it is too short. */
static __inline__ void NormalizeOr(VEC3 *v, const VEC4 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
    } else {
        inv = 1.0f / sqrtf(len2);
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__10ArenaDeath(ArenaDeath *self)
{
    Moby *moby = self->owner->moby;
    VEC3 direction;

    Subtract(&direction, ENEMYTARGET_GetTargetPos__FUi(0), (const VEC3 *)&moby->matrix.pos);
    NormalizeOr(&direction, &moby->matrix.forward);
    Copy3(&moby->matrix.forward, &direction);
    Cross(&moby->matrix.right, &moby->matrix.up, &moby->matrix.forward);
    moby->flags |= 8;
    Arena_IncrementEnemyKilledByRatchetCounterGlobalForThisChallenge__Fv();
    Begin__11ArenaGetHit(self);
}

/* FireProjectile__28LizardThug_ThrowHomingBeaconPC4VEC3 -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws a homing beacon: spawns it upright at the given position, at the height of
 * the lizard thug, and remembers it. As in the retail code, the w of the right
 * and up axes is cleared twice, and the given height is stored before the
 * height of the lizard thug replaces it.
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

struct Moby;

typedef struct ThugState {
    char pad_00[0xA4];
    struct Moby *beacon;            /* 0xA4 */
} ThugState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    ThugState *state;               /* 0x58 */
} Moby;

typedef struct BehaviorOwner {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} BehaviorOwner;

typedef struct ThrowHomingBeacon {
    char pad_00[4];
    BehaviorOwner *owner;           /* 0x04 */
} ThrowHomingBeacon;

extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern Moby *ArenaLizardThugHomingbeacon_Spawn__FP7MATRIX4P4Moby(MATRIX4 *matrix, Moby *owner);

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (lengthSq < 9.53674316e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(lengthSq);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Completes an upright matrix from its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void FireProjectile__28LizardThug_ThrowHomingBeaconPC4VEC3(ThrowHomingBeacon *self, const VEC3 *position)
{
    Moby *moby = self->owner->moby;
    ThugState *state = moby->state;
    MATRIX4 matrix;

    Copy3(&matrix.forward, &G_AtVector);
    BuildBasis(&matrix, &G_UpVector);
    Copy3(&matrix.pos, position);
    matrix.pos.y = self->owner->moby->matrix.pos.y;
    SetAffine(&matrix);
    state->beacon = ArenaLizardThugHomingbeacon_Spawn__FP7MATRIX4P4Moby(&matrix, moby);
}

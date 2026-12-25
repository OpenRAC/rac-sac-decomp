/* FinalBossFightController_SetupKlunkDesiredPosition__FP4Moby -- 1076 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out where Klunk has to sit in the current suit: takes the matrix of the
 * suit's pack bone, reorders its axes, applies the seat offset and rebuilds a clean
 * basis.
 * The index of the pack bone is asked for twice, although nothing changes the suit in between.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4]; /* 0x00: right, up, forward, position */
} MATRIX4;

typedef struct BossState {
    char pad_00[0x20];
    MATRIX4 desiredMatrix; /* 0x20 */
} BossState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    BossState *state; /* 0x58 */
} Moby;

extern float sqrtf(float x);
extern Moby *FinalBossFightController_GetCurrentSuit__FP4Moby(Moby *self);
extern int FinalBossFightController_GetClankPackBoneIdx__FP4Moby(Moby *self);
extern const VEC4 *FinalBossFightController_GetClankSuitOffset__FP4Moby(Moby *self);
extern MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int flag);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int flag1, int flag2);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC4 *out, const MATRIX4 *m, const VEC4 *v);

static __inline__ VEC4 *Row(MATRIX4 *m, int i)
{
    return &m->row[i];
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Normalizes the forward axis and rebuilds the right and up axes around it. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(Row(m, 2));
    Cross(Row(m, 0), Row(m, 1), Row(m, 2));
    m->row[0].w = 0.0f;
    Normalize(Row(m, 0));
    Cross(Row(m, 1), Row(m, 2), Row(m, 0));
    m->row[1].w = 0.0f;
}

void FinalBossFightController_SetupKlunkDesiredPosition__FP4Moby(Moby *self)
{
    BossState *state = self->state;
    Moby *suit = FinalBossFightController_GetCurrentSuit__FP4Moby(self);
    MATRIX4 *bone = ANIM_GetBoneMatrix__FPC4MobyUib(self, FinalBossFightController_GetClankPackBoneIdx__FP4Moby(self), 1);

    if (bone) {
        MATRIX4 seat;
        VEC4 right;
        const VEC4 *offset;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(suit, bone, FinalBossFightController_GetClankPackBoneIdx__FP4Moby(self), 1, 1);
        seat = *bone;
        Copy3(&right, Row(&seat, 0));
        Copy3(Row(&seat, 0), Row(&seat, 1));
        Copy3(Row(&seat, 1), Row(&seat, 2));
        Copy3(Row(&seat, 2), &right);
        offset = FinalBossFightController_GetClankSuitOffset__FP4Moby(self);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&seat.row[3], &seat, offset);
        Negate(&seat.row[2], &seat.row[2]);
        Negate(&seat.row[0], &seat.row[0]);
        Orthonormalize(&seat);
        state->desiredMatrix = seat;
    }
}

/* KlunkGadgetbotAttack_Launch__FP4Moby -- 772 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the attack object: it slides along steep walls, lands on flat ground, and
 * points along its path while gravity pulls it down.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    VEC3 left;                      /* 0x00 */
    float leftW;
    VEC3 up;                        /* 0x10 */
    float upW;
    VEC3 at;                        /* 0x20 */
    float atW;
    VEC3 pos;                       /* 0x30 */
    float posW;
} MATRIX4;

typedef struct AttackState {
    VEC3 velocity;                  /* 0x00 */
    struct Moby *bots[4];           /* 0x0C */
    int timer;                      /* 0x1C */
    int current;                    /* 0x20 */
} AttackState;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    AttackState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int unk_0C;
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern float sqrtf(float x);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length,
    int flags, int arg7, int arg8, unsigned int arg9);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *at, const VEC3 *up);

#define FRAME_TIME (1.0f / 50.0f)
#define GRAVITY 40.0f

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* Unit vector along `in`; leaves `out` alone and returns 0 when it is too short. */
static __inline__ int Normalize(VEC3 *out, const VEC3 *in)
{
    float lengthSq = LengthSquared(in);
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return 0;
    scale = 1.0f / sqrtf(lengthSq);
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
    return 1;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(LengthSquared(v));
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Multiply(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *d, float scale)
{
    v->x += d->x * scale;
    v->y += d->y * scale;
    v->z += d->z * scale;
}

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ int IsMobyHit(const CollSurfaceInfo *info)
{
    return info->type == 2;
}

/* Everything stops the attack object except mobies of category 1. */
static __inline__ int IsSolid(const CollSurfaceInfo *info)
{
    int solid = 0;

    if (!IsMobyHit(info) || info->moby->type->category != 1)
        solid = 1;
    return solid;
}

void KlunkGadgetbotAttack_Launch__FP4Moby(Moby *self)
{
    AttackState *state = self->state;
    VEC3 dir;
    CollSurfaceInfo info;
    float distance;
    float speed = Length(&state->velocity);

    Multiply(&dir, &state->velocity, 1.0f / speed);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &distance, &info, &self->matrix.pos, &dir, speed, 0x28, 0, 0, 0)) {
        unsigned char solid;

        AddScaled(&self->matrix.pos, &dir, distance);
        solid = IsSolid(&info);
        if (solid) {
            if (info.normal.y < 0.7f) {
                float into = Dot(&state->velocity, &info.normal);

                if (into <= 0.0f)
                    into = -into;
                AddScaled(&state->velocity, &info.normal, into);
            } else {
                self->mode = 2;
                return;
            }
        }
    }
    AddTo(&self->matrix.pos, &state->velocity);
    Normalize(&self->matrix.up, &state->velocity);
    Negate(&self->matrix.up);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(&self->matrix.left, &self->matrix.at, &self->matrix.up);
    state->velocity.y -= GRAVITY * FRAME_TIME * FRAME_TIME;
}

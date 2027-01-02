/* TangleVineBlossom_UpdateFly__FP4Moby -- 1516 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the flying blossom, spins it, slides it along steep surfaces and makes it
 * grow where it lands.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next; /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct MoverMoby {
    char pad_00[0x70];
} MoverMoby;

typedef struct BlossomState {
    WorldGridTransientLink link;    /* 0x00 */
    VEC3 velocity;                  /* 0x18 */
    VEC3 carriedVelocity;           /* 0x24 */
    float scale;                    /* 0x30 */
    float scaleSpeed;               /* 0x34 */
    int unk_38;                     /* 0x38 */
    int unk_3C;                     /* 0x3C */
    struct AudioEvent *audio;       /* 0x40 */
    MoverMoby mover;                /* 0x44 */
    float wiltEmission;             /* 0xB4 */
    float idleEmission;             /* 0xB8 */
} BlossomState;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct BlossomState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct BlossomConfig {
    char pad_00[0x10];
    float gravity;                  /* 0x10 */
    float speed;                    /* 0x14 */
} BlossomConfig;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

struct PLAYER;

extern struct PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;
extern const BlossomConfig G_tangleVineBlossomConfig;
extern const BlossomConfig G_tangleVineBlossomConfigFP;
extern float sqrtf(float x);
extern int FIRSTPERSON_IsActive__FP6PLAYER(struct PLAYER *player);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *a, const MATRIX3 *b);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *pos, float radius, unsigned int flags);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *distance, CollSurfaceInfo *info, const VEC4 *origin, const VEC3 *direction, float length,
    int flags, int arg7, int arg8, unsigned int arg9);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *position, VEC3 *p1, VEC3 *p2, VEC3 *p3, float *depth, CollSurfaceInfo *info,
    const VEC4 *centre, float radius, int flags, int a, int b, unsigned int c, int d);
extern void MOVERMOBY_SetMoverMoby__FP9MoverMobyP4Moby(MoverMoby *mover, Moby *moby);
extern void TangleVineBlossom_Grow__FP4MobyT0(Moby *self, Moby *floor);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void MoveTo(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Move(VEC4 *v, const VEC3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ void MoveAlong(VEC4 *v, const VEC3 *direction, float distance)
{
    v->x += direction->x * distance;
    v->y += direction->y * distance;
    v->z += direction->z * distance;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *other, float scale)
{
    v->x += other->x * scale;
    v->y += other->y * scale;
    v->z += other->z * scale;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Writes the direction of a vector and returns its length. */
static __inline__ float GetDirection(VEC3 *out, const VEC3 *in)
{
    float length = sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);
    float inverse = 1.0f / length;

    Scale(out, in, inverse);
    return length;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Makes a vector one unit long, or takes another one when it is too short. */
static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *other)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (length2 < 9.5367431640625e-07f) {
        Copy(v, other);
    } else {
        float inverse = 1.0f / sqrtf(length2);

        Scale(v, v, inverse);
    }
}

/* Removes the part of a velocity that goes into a surface. */
static __inline__ void SlideAlong(VEC3 *velocity, const VEC3 *normal)
{
    float speed = Dot(velocity, normal);

    if (speed <= 0.0f) {
        AddScaled(velocity, normal, -speed);
    }
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float MinValue(float a, float b)
{
    return *Min(&a, &b);
}

static __inline__ int IsMoby(const CollSurfaceInfo *info)
{
    return info->kind == 2;
}

/* The blossom slides along any steep surface except that of one type of object, where it grows. */
static __inline__ int CanSlideAlong(const CollSurfaceInfo *info)
{
    int result = 0;

    if (!IsMoby(info) || info->moby->type->id != 0x964628F1) {
        result = 1;
    }
    return result;
}

void TangleVineBlossom_UpdateFly__FP4Moby(Moby *self)
{
    BlossomState *state = self->state;
    const BlossomConfig *config;
    VEC3 direction;
    VEC3 axis;
    MATRIX3 rotation;
    CollSurfaceInfo info;
    VEC3 position;
    VEC3 p1;
    VEC3 p2;
    VEC3 p3;
    float distance;
    float depth;
    float speed;

    if ((unsigned char)FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer)) {
        config = &G_tangleVineBlossomConfigFP;
    } else {
        config = &G_tangleVineBlossomConfig;
    }
    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    Move(&self->matrix.pos, &state->carriedVelocity);
    speed = GetDirection(&direction, &state->velocity);
    {
        float inverse = 1.0f / state->scale;

        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, inverse, inverse, inverse);
    }
    Cross(&axis, &G_UpVector, &direction);
    NormalizeOr(&axis, &G_LeftVector);
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &axis, 720.0f * 3.1415927f / 180.0f * (1.0f / 25.0f));
    VEC_MultiplyMatrix3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
    GU_DamageBreakables__FPC4VEC3fUi(&self->matrix.pos, speed, 0);
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &distance, &info, &self->matrix.pos, &direction, speed, 0x828, 0, 0, 0)) {
        MoveAlong(&self->matrix.pos, &direction, distance);
        if (info.normal.y < 0.7f && (unsigned char)CanSlideAlong(&info)) {
            SlideAlong(&state->velocity, &info.normal);
        } else {
            Moby *floor = 0;

            if (IsMoby(&info)) {
                floor = info.moby;
            }
            self->matrix.pos.y += 0.1f;
            TangleVineBlossom_Grow__FP4MobyT0(self, floor);
            if (floor != 0) {
                MOVERMOBY_SetMoverMoby__FP9MoverMobyP4Moby(&state->mover, floor);
            }
            return;
        }
    }
    Move(&self->matrix.pos, &state->velocity);
    if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
            &position, &p1, &p2, &p3, &depth, &info, &self->matrix.pos, 0.15f, 0x828, 0, 0, 0, 1)
        && info.normal.y < 0.7f) {
        MoveTo(&self->matrix.pos, &position);
        SlideAlong(&state->velocity, &info.normal);
    }
    state->velocity.y -= config->gravity;
    state->scale = MinValue(state->scale + state->scaleSpeed, 5.0f);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, state->scale, state->scale, state->scale);
}

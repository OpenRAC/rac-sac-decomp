/* OperaMothra_GetShootPos__FP4MobyUi -- 784 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses where the opera moth shoots: a point ahead of the player and to one side of him, at the
 * offsets of the given shot and kept inside the arena. The direction is that of his movement, or
 * the one he faces when he hardly moves. The end of the laser starts a twentieth of the way there.
 * As in the retail code, the height of the movement direction is read but never set.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MothraState {
    char pad_000[0x140];
    VEC3 laserStart;                /* 0x140 */
    VEC3 laserEnd;                  /* 0x14C */
    VEC3 shootPos;                  /* 0x158 */
} MothraState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    MothraState *state;             /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0xAC];
    VEC3 velocity;                  /* 0xAC */
    char pad_B8[0x1A8];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct ShootOffset {
    float side;                     /* 0x0 */
    float ahead;                    /* 0x4 */
} ShootOffset;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
/* The offsets of each shot from the player. */
extern const ShootOffset D_L18_0024CF20[];

extern float sqrtf(float x);
extern void OperaController_BoundPointTight__FP4VEC3(VEC3 *point);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = Dot(v, v);

    if (!(lengthSq < 9.5367431640625e-7f)) {
        float inverse = 1.0f / Sqrt(lengthSq);

        Scale(v, v, inverse);
    }
}

void OperaMothra_GetShootPos__FP4MobyUi(Moby *self, unsigned int index)
{
    MothraState *state = self->state;
    PLAYER *player = g_pActivePlayer;
    const VEC3 *velocity = &player->velocity;
    VEC3 forward;
    VEC3 left;
    float speedSq = velocity->x * velocity->x + velocity->z * velocity->z;

    if (speedSq >= 0.1f) {
        float inverse = 1.0f / Sqrt(speedSq);

        forward.x = inverse * velocity->x;
        forward.z = inverse * velocity->z;
        Cross(&left, &G_UpVector, &forward);
        Normalize(&left);
    } else {
        Copy(&forward, (VEC3 *)&player->moby->matrix.forward);
        Copy(&left, (VEC3 *)&player->moby->matrix.left);
    }
    Copy(&state->shootPos, (VEC3 *)&player->moby->matrix.pos);
    AddScaled(&state->shootPos, &state->shootPos, &forward, D_L18_0024CF20[index].ahead);
    AddScaled(&state->shootPos, &state->shootPos, &left, D_L18_0024CF20[index].side);
    OperaController_BoundPointTight__FP4VEC3(&state->shootPos);
    Sub(&state->laserEnd, &state->shootPos, &state->laserStart);
    AddScaled(&state->laserEnd, &state->laserStart, &state->laserEnd, 0.05f);
}

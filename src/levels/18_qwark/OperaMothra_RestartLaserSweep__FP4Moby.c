/* OperaMothra_RestartLaserSweep__FP4Moby -- 660 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the sweep of the laser again: the target goes twenty units beside the
 * player, seen from the mothra, and the laser starts at a fixed offset along
 * the axes of the mothra, pointing forward.
 * The y component of the side vector is stored and never read.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern void OperaController_BoundPointTight__FP4VEC3(VEC3 *point);

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

typedef struct MothraState {
    char pad_00[0x140];
    VEC3 laserStart;                /* 0x140 */
    VEC3 laserEnd;                  /* 0x14C */
    VEC3 target;                    /* 0x158 */
} MothraState;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 up;                        /* 0x10 */
    float pad_1C;
    VEC3 forward;                   /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xA];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    MothraState *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L18_0024CEE8;

/* Gives a vector a new length on the ground plane, unless it is almost zero, and
 * returns the length it had. The local scale holds the squared length first. */
static __inline__ float SetLengthFlat(VEC3 *v, float newLength)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.5367432e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = newLength / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

static __inline__ float NormalizeFlat(VEC3 *v)
{
    return SetLengthFlat(v, 1.0f);
}

/* out = a + b * scale on the ground plane */
static __inline__ void AddScaledFlat(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->z = a->z + b->z * scale;
}

void OperaMothra_RestartLaserSweep__FP4Moby(Moby *self)
{
    MothraState *state = self->state;
    VEC3 toPlayer;
    VEC3 side;

    toPlayer.x = g_pActivePlayer->pos.x - self->pos.x;
    toPlayer.z = g_pActivePlayer->pos.z - self->pos.z;
    toPlayer.y = 0.0f;
    NormalizeFlat(&toPlayer);
    Cross(&side, &G_UpVector, &toPlayer);
    AddScaledFlat(&state->target, &g_pActivePlayer->pos, &side, 20.0f);
    state->target.y = 0.0f;
    OperaController_BoundPointTight__FP4VEC3(&state->target);
    AddScaled(&state->laserStart, &self->pos, &self->right, D_L18_0024CEE8.x);
    AddScaled(&state->laserStart, &state->laserStart, &self->up, D_L18_0024CEE8.y);
    AddScaled(&state->laserStart, &state->laserStart, &self->forward, D_L18_0024CEE8.z);
    AddScaled(&state->laserEnd, &state->laserStart, &self->forward, 0.05f);
    self->phase = 0;
    self->timer = 0.0f;
}

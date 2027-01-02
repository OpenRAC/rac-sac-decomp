/* ZillaBotBldg_Launch__FP4Moby -- 456 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws the building at the player: works out how long it falls, the velocity that
 * brings it there, and starts its flight.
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

typedef struct MU_EstParabolaInterpolator {
    float unk_00;
    float unk_04;
} MU_EstParabolaInterpolator;

typedef struct BldgState {
    char pad_00[0x8];
    MU_EstParabolaInterpolator path; /* 0x08 */
    VEC3 velocity;                  /* 0x10 */
    char pad_1C[0xC];
    VEC3 start;                     /* 0x28 */
    float time;                     /* 0x34 */
    float speed;                    /* 0x38 */
} BldgState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    BldgState *state;               /* 0x58 */
    char pad_5C[0x8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x00 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L05_00239128;
extern float D_L05_00336CA0;
extern float sqrtf(float x);
extern void MU_EstParabolaInterpolatorReset__FP26MU_EstParabolaInterpolator(MU_EstParabolaInterpolator *path);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* Time a body takes to cover a height under a constant acceleration. */
static __inline__ float GetFallTime(float height, float speed, float gravity, float invGravity)
{
    float root = speed * speed + 2.0f * gravity * height;

    if (root < 0.0f) {
        return -1.0e30f;
    }
    return -(speed + sqrtf(root)) * invGravity;
}

void ZillaBotBldg_Launch__FP4Moby(Moby *self)
{
    BldgState *state = self->state;
    const VEC3 *target = (const VEC3 *)&g_pActivePlayer->matrix.pos;
    VEC3 velocity;
    float from;

    state->time = GetFallTime(0.0f - self->matrix.pos.y, 60.0f * (1.0f / 50.0f), D_L05_00239128.y, D_L05_00336CA0);
    velocity.y = 60.0f * (1.0f / 50.0f);
    from = self->matrix.pos.x;
    velocity.x = (from - target->x) / -state->time;
    from = self->matrix.pos.z;
    velocity.z = (from - target->z) / -state->time;
    Copy(&state->velocity, &velocity);
    state->speed = Length(&velocity);
    MU_EstParabolaInterpolatorReset__FP26MU_EstParabolaInterpolator(&state->path);
    Copy(&state->start, (const VEC3 *)&self->matrix.pos);
    self->mode = 2;
    self->flags &= ~0x10;
}

/* Arena4Sudzer_Update__FP4Mobyf -- 568 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a sudzer brush of the shower arena: while it is on it spins about its
 * resting place, bumps the mobys it touches and foams; switching it off puts it
 * back at rest.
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
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SudzerState {
    char pad_00[8];
    MATRIX4 home;                   /* 0x08 */
    float angle;                    /* 0x48 */
} SudzerState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    SudzerState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

enum {
    SUDZER_OFF,
    SUDZER_SPINNING,
    SUDZER_STOPPING,
    SUDZER_HIDDEN
};

#define PI 3.14159274f
#define SPIN_STEP (4.0f * PI * (1.0f / 50.0f))

extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(MATRIX4 *matrix, float angle);
extern void Arena4Sudzers_BumpMobys__FP4Moby(Moby *moby);
extern void Arena4Sudzers_DoEffects__FP4Moby(Moby *moby);
extern void CameraFader_Update__FP4Moby(Moby *moby);

/* Copies a matrix, the forward row first. */
static __inline__ void CopyMatrix(MATRIX4 *d, const MATRIX4 *s)
{
    d->fwd.x = s->fwd.x;
    d->fwd.y = s->fwd.y;
    d->fwd.z = s->fwd.z;
    d->fwd.w = s->fwd.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

/* Copies a position. */
static __inline__ void CopyPosition(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* Brings an angle back between two ends that are one revolution apart and
 * returns it. */
static __inline__ float WrapAngle(float *angle, float min, float max)
{
    float a = *angle;

    if (a < min)
        a = *angle = max - (min - a);
    else if (a > max)
        a = *angle = a - max + min;
    return a;
}

void Arena4Sudzer_Update__FP4Mobyf(Moby *self, float dt)
{
    SudzerState *state = self->state;

    switch (self->mode) {
    case SUDZER_OFF:
        break;
    case SUDZER_SPINNING:
        state->angle += SPIN_STEP;
        WrapAngle(&state->angle, -PI, PI);
        CopyMatrix(&self->matrix, &state->home);
        VEC_rotateMatrix4AroundY__FP7MATRIX4f(&self->matrix, state->angle);
        CopyPosition((VEC3 *)&self->matrix.pos, (VEC3 *)&state->home.pos);
        Arena4Sudzers_BumpMobys__FP4Moby(self);
        Arena4Sudzers_DoEffects__FP4Moby(self);
        break;
    case SUDZER_STOPPING:
        CopyMatrix(&self->matrix, &state->home);
        self->mode = SUDZER_OFF;
        break;
    }

    if (self->mode != SUDZER_HIDDEN)
        CameraFader_Update__FP4Moby(self);
    else
        self->flags |= 0x20;
}

/* Lvl04PistonBoss_Spin__FP4Mobyb -- 2376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the piston boss and the moby linked to it in opposite directions, optionally
 * stopping at the next sixth of a turn, and pushes the player who stands on either one.
 * Returns whether it stopped there.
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

typedef struct MATRIX3 {
    VEC4 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct PistonBossParams {
    char pad_00[0x20];
    Moby *linked;                   /* 0x20 */
} PistonBossParams;

typedef struct PistonBossState {
    char pad_00[0x18];
    MATRIX4 matrix;                 /* 0x18 */
    MATRIX4 linkedMatrix;           /* 0x58 */
    char pad_98[0x40];
    float spin;                     /* 0xD8 */
    float angle;                    /* 0xDC */
    char pad_E0[4];
    float scale;                    /* 0xE4 */
} PistonBossState;

typedef struct PLAYER {
    char pad_00[0x229];
    unsigned char onGround;         /* 0x229 */
    char pad_22A[2];
    Moby *groundMoby;               /* 0x22C */
    char pad_230[0x98];
    VEC3 push;                      /* 0x2C8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern float sqrtf(float x);
extern float fmodf(float x, float y);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *output, const MATRIX4 *input,
    const MATRIX3 *rotation);

#define PI 3.14159265f
#define SIXTH_TURN (PI / 3.0f)

static __inline__ float PositiveMod(float value, float range)
{
    float result = fmodf(value, range);

    if (result < 0.0f) {
        result += range;
    }
    return result;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > PI) {
        angle -= 2.0f * PI;
    } else if (angle < -PI) {
        angle += 2.0f * PI;
    }
    return angle;
}

static __inline__ float WrapRange(float value, float low, float high)
{
    if (value < low) {
        value = high - (low - value);
    } else if (value > high) {
        value = value - high + low;
    }
    return value;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void Scale3(VEC3 *out, const VEC3 *a, float scale)
{
    out->x = a->x * scale;
    out->y = a->y * scale;
    out->z = a->z * scale;
}

static __inline__ void ScaleBy3(VEC3 *out, float scale, const VEC3 *a)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void Add3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Cross3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize3(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inv;

    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    length = sqrtf(lengthSq);
    inv = 1.0f / length;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

/* Rebuilds an orthogonal basis around the forward axis. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize3((VEC3 *)&m->row[2]);
    Cross3((VEC3 *)&m->row[0], (VEC3 *)&m->row[1], (VEC3 *)&m->row[2]);
    m->row[0].w = 0.0f;
    Normalize3((VEC3 *)&m->row[0]);
    Cross3((VEC3 *)&m->row[1], (VEC3 *)&m->row[2], (VEC3 *)&m->row[0]);
    m->row[1].w = 0.0f;
}

int Lvl04PistonBoss_Spin__FP4Mobyb(Moby *self, int stop)
{
    PistonBossState *state = self->state;
    PistonBossParams *params = self->params;
    int stopped = 0;
    VEC3 pos;
    VEC3 linkedPos;
    MATRIX3 rotation;
    float angle;
    float next;

    angle = PositiveMod(state->angle, SIXTH_TURN);
    state->angle += state->spin;
    state->angle = WrapAngle(state->angle);

    Copy3(&pos, (VEC3 *)&self->matrix.row[3]);
    Copy3(&linkedPos, (VEC3 *)&params->linked->matrix.row[3]);
    CopyMatrix(&self->matrix, &state->matrix);
    CopyMatrix(&params->linked->matrix, &state->linkedMatrix);

    next = WrapRange(angle + state->spin, 0.0f, SIXTH_TURN);
    if (stop && next < angle) {
        stopped = 1;
        state->angle -= next;
    }

    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&self->matrix.row[2], state->angle);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
    Orthonormalize(&self->matrix);
    Scale3((VEC3 *)&self->matrix.row[2], (VEC3 *)&self->matrix.row[2], state->scale);
    Scale3((VEC3 *)&self->matrix.row[1], (VEC3 *)&self->matrix.row[1], state->scale);
    Scale3((VEC3 *)&self->matrix.row[0], (VEC3 *)&self->matrix.row[0], state->scale);
    Copy3((VEC3 *)&self->matrix.row[3], &pos);
    Copy3((VEC3 *)&state->matrix.row[3], &pos);

    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, (VEC3 *)&params->linked->matrix.row[2], -state->angle);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&params->linked->matrix, &params->linked->matrix, &rotation);
    Orthonormalize(&params->linked->matrix);
    Scale3((VEC3 *)&params->linked->matrix.row[2], (VEC3 *)&params->linked->matrix.row[2], state->scale);
    Scale3((VEC3 *)&params->linked->matrix.row[1], (VEC3 *)&params->linked->matrix.row[1], state->scale);
    Scale3((VEC3 *)&params->linked->matrix.row[0], (VEC3 *)&params->linked->matrix.row[0], state->scale);
    Copy3((VEC3 *)&params->linked->matrix.row[3], &linkedPos);
    Copy3((VEC3 *)&state->linkedMatrix.row[3], &linkedPos);

    if (state->spin < 0.0125f) {
        PLAYER *player = g_pActivePlayer;

        if (player->onGround) {
            VEC3 push;

            if (player->groundMoby == self) {
                ScaleBy3(&push, -state->spin, (VEC3 *)&state->matrix.row[0]);
                Add3(&player->push, &player->push, &push);
            } else if (player->groundMoby == params->linked) {
                ScaleBy3(&push, -state->spin, (VEC3 *)&state->linkedMatrix.row[0]);
                Add3(&player->push, &player->push, &push);
            }
        }
    }
    return stopped;
}

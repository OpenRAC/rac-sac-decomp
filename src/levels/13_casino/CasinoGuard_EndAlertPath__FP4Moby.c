/* CasinoGuard_EndAlertPath__FP4Moby -- 760 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a guard at the end of his alert path: at the last point of the curve, facing
 * along its last piece and upright, then down on the floor. The direction is
 * copied with its fourth component, which was never set and is cleared later;
 * the fourth component of the right axis is cleared twice. The result of the floor
 * clamp is not used.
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

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
    char pad_08[0xC];
    unsigned short numPoints;       /* 0x14 */
} Curve;

typedef struct CasinoGuardParams {
    char pad_00[0x40];
    Curve *path;                    /* 0x40 */
    unsigned char field_44;         /* 0x44 */
    char pad_45[0x13];
    Curve *alertPath;               /* 0x58 */
} CasinoGuardParams;

typedef struct CasinoGuardState {
    char pad_00[0x94];
    unsigned char pathEnded;        /* 0x94 */
} CasinoGuardState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    CasinoGuardParams *params;      /* 0x54 */
    CasinoGuardState *state;        /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float length2;
    float inv;

    length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (length2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(length2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy4(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void CasinoGuard_EndAlertPath__FP4Moby(Moby *self)
{
    CasinoGuardParams *params = self->params;
    VEC4 direction;

    self->state->pathEnded = 1;
    params->field_44 = 0;
    Subtract(&direction, &params->alertPath->points[params->alertPath->numPoints - 1],
             &params->alertPath->points[params->alertPath->numPoints - 2]);
    Normalize(&direction);
    Copy3(&self->matrix.pos, &params->alertPath->points[params->alertPath->numPoints - 1]);
    BuildBasis(&self->matrix, &direction, &G_UpVector);
    SetAffine(&self->matrix);
    GU_ClampToFloor__FP4VEC3fPfb(&self->matrix.pos, 0.2f, 0, 1);
    MOBY_Moved__FP4Moby(self);
}

/* ArenaLizardThugShot_UpdateCharge__FP4MobyPC4VEC3T1 -- 456 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a charging shot: moves it to a position and turns it along a direction.
 * The w components of the first two axes are cleared twice.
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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *forward, const VEC3 *up)
{
    Copy3(&m->forward, forward);
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetPosition(MATRIX4 *m, const VEC3 *pos)
{
    Copy3(&m->pos, pos);
    m->pos.w = 1.0f;
}

static __inline__ void ClearAxisW(MATRIX4 *m)
{
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->right.w = 0.0f;
}

void ArenaLizardThugShot_UpdateCharge__FP4MobyPC4VEC3T1(Moby *self, const VEC3 *pos, const VEC3 *direction)
{
    BuildBasis(&self->matrix, direction, &G_UpVector);
    SetPosition(&self->matrix, pos);
    ClearAxisW(&self->matrix);
}

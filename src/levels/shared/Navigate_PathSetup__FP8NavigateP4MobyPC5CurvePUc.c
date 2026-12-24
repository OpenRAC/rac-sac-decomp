/* Navigate_PathSetup__FP8NavigateP4MobyPC5CurvePUc -- 648 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a moby on the first point of a path, turned level towards the second one,
 * and makes that second point the target.
 */

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct Curve {
    char pad_00[0x4];
    VEC4 *points; /* 0x04 */
} Curve;

typedef struct Navigate {
    VEC2 target; /* 0x00 */
    float turnOffset; /* 0x08 */
    float turnSpeed; /* 0x0C */
    struct Trigger *trigger; /* 0x10 */
    struct Curve *curve; /* 0x14 */
    struct Moby *avoid; /* 0x18 */
    float speed; /* 0x1C */
    float acceleration; /* 0x20 */
    char pad_24[0x4];
    const struct NavigateVTable *vtable; /* 0x28 */
    void *userData; /* 0x2C */
    unsigned char unk_30; /* 0x30 */
    unsigned char mode; /* 0x31 */
} Navigate;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);

static __inline__ void SetFlat(VEC2 *out, const VEC4 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SubtractFlat(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void NormalizeFlat(VEC4 *v)
{
    float scale;

    scale = v->x * v->x + v->z * v->z;
    if (scale < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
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

/* Completes a matrix from its forward axis and an up direction. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

void Navigate_PathSetup__FP8NavigateP4MobyPC5CurvePUc(Navigate *self, Moby *moby, const Curve *path, unsigned char *index)
{
    Copy3(&moby->matrix.pos, &path->points[0]);
    SubtractFlat(&moby->matrix.forward, &path->points[1], &path->points[0]);
    moby->matrix.forward.y = 0.0f;
    NormalizeFlat(&moby->matrix.forward);
    BuildBasis(&moby->matrix, &moby->matrix.forward, &G_UpVector);
    *index = 1;
    SetFlat(&self->target, &path->points[1]);
}

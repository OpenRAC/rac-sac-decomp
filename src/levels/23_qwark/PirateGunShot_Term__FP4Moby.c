/* PirateGunShot_Term__FP4Moby -- 872 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a pirate gun shot: unless it is itself a fragment, it bursts into six
 * fragments that fly off in random directions. The w components of the right
 * and up rows are cleared twice.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                         /* 0x00 */
    VEC4 up;                            /* 0x10 */
    VEC4 forward;                       /* 0x20 */
    VEC4 pos;                           /* 0x30 */
} MATRIX4;

typedef struct PirateGunShotContent {
    struct Moby *owner;                 /* 0x00 */
    void *vtable;                       /* 0x04 */
    int field_08;                       /* 0x08 */
    float field_0C;                     /* 0x0C */
    unsigned char fragment;             /* 0x10 */
} PirateGunShotContent;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[0x18];
    PirateGunShotContent *content;      /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void PirateGunShot_Fire__FPC7MATRIX4P4Mobyb(const MATRIX4 *mtx, Moby *owner, int fragment);

static __inline__ void RandomDirection(VEC4 *out)
{
    float angle;
    float c;
    float s;
    float r;

    out->z = (float)rand() * 9.31322575e-10f - 1.0f;
    angle = (float)rand() * 2.92583624e-09f - 3.14159265f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }
    r = sqrtf(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

static __inline__ void CopyVec3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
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

static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void PirateGunShot_Term__FP4Moby(Moby *self)
{
    if (!self->content->fragment) {
        unsigned int i;

        for (i = 0; i < 6.0f; i++) {
            MATRIX4 matrix;

            RandomDirection(&matrix.forward);
            CopyVec3(&matrix.pos, &self->matrix.pos);
            BuildBasis(&matrix, &G_UpVector);
            SetAffine(&matrix);
            PirateGunShot_Fire__FPC7MATRIX4P4Mobyb(&matrix, self, 1);
        }
    }
}

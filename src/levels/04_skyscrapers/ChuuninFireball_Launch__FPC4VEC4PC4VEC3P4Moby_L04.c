/* ChuuninFireball_Launch__FPC4VEC4PC4VEC3P4Moby -- 624 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a fireball at a position, facing a direction, and gives it its
 * owner and the direction its fire whips start with. The matrix starts as
 * the identity, whose axes and position are then overwritten, and the w
 * components of the axes and the position are written again at the end.
 */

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

typedef struct ChuuninFireballContent {
    struct Moby *owner; /* 0x00 */
    char pad_04[0x18];
    VEC3 whip; /* 0x1C */
} ChuuninFireballContent;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    ChuuninFireballContent *state; /* 0x58 */
} Moby;

extern const MATRIX4 g_identityMatrix;
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int uid, const MATRIX4 *mtx, int flags);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void CopyXYZ(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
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

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC3 *up)
{
    Copy(&m->forward, forward);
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

void ChuuninFireball_Launch__FPC4VEC4PC4VEC3P4Moby(const VEC4 *direction, const VEC3 *pos, Moby *owner)
{
    MATRIX4 m;
    Moby *fireball;

    CopyMatrix(&m, &g_identityMatrix);
    m.pos.x = pos->x;
    m.pos.y = pos->y;
    m.pos.z = pos->z;
    BuildBasis(&m, direction, &G_UpVector);
    SetAffine(&m);
    fireball = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xB2DE6BBA, 0, &m, 0);
    if (fireball != 0) {
        ChuuninFireballContent *content = fireball->state;

        content->owner = owner;
        CopyXYZ(&content->whip, &fireball->matrix.up);
    }
}

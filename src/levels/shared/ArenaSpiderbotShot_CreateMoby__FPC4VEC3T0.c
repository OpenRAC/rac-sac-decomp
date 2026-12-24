/* ArenaSpiderbotShot_CreateMoby__FPC4VEC3T0 -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the moby of a shot at a position, aimed along a direction, and makes
 * it its own owner until the caller sets one.
 * As in the retail code, the last component of the right and up axes is cleared twice.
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

typedef struct OrbitPart {
    VEC3 axisA; /* 0x00 */
    VEC3 axisB; /* 0x0C */
    float sine; /* 0x18 */
    float cosine; /* 0x1C */
    float stepSine; /* 0x20 */
    float stepCosine; /* 0x24 */
} OrbitPart;

typedef struct ShotState {
    struct Moby *owner; /* 0x00 */
    const void *unk_04; /* 0x04 */
    OrbitPart parts[3]; /* 0x08 */
    float charge; /* 0x80 */
    unsigned char charging; /* 0x84 */
} ShotState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    ShotState *state; /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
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

/* Completes an upright matrix around its forward axis. */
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

Moby *ArenaSpiderbotShot_CreateMoby__FPC4VEC3T0(const VEC3 *position, const VEC3 *direction)
{
    MATRIX4 matrix;
    Moby *moby;

    Copy3(&matrix.forward, direction);
    BuildBasis(&matrix, &G_UpVector);
    Copy3(&matrix.pos, position);
    SetAffine(&matrix);
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x6E4007E0, 0x6E4007E0, &matrix, 0);
    if (moby != 0) {
        moby->state->owner = moby;
    }
    return moby;
}

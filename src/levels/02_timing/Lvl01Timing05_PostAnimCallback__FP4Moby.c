/* Lvl01Timing05_PostAnimCallback__FP4Moby -- 624 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the camera matrix of the fifth timing section towards a bone of the
 * animated moby, keeping it upright.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

struct Moby;

extern MATRIX4 *D_L02_002120C4;
extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const struct Moby *moby, VEC3 *out, unsigned int bone, int arg3, int arg4);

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
    m->forward = *forward;
    m->forward.w = 0.0f;
    Cross(&m->right, up, forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, &m->forward, up);
}


void Lvl01Timing05_PostAnimCallback__FP4Moby(struct Moby *self)
{
    MATRIX4 *camera;
    VEC4 target;

    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, (VEC3 *)&target, 2, 1, 0);
    target.w = 1.0f;
    camera = D_L02_002120C4;
    LookAt(camera, &target, &G_UpVector);
}

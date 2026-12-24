/* DogBee_Spawn__FPC4VEC3P7MATRIX4 -- 896 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a dog bee at the given position, facing along the given matrix with
 * a small random deviation sideways and upwards.
 * The w components of the right and up rows are cleared twice, as in the original
 * code: once while the basis is built and again before the bee is created.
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
    VEC4 up;    /* 0x10 */
    VEC4 fwd;   /* 0x20 */
    VEC4 pos;   /* 0x30 */
} MATRIX4;

struct MobyType;
struct Moby;

extern const VEC3 G_UpVector;
extern struct MobyType *D_L31_00248394;

extern int rand(void);
extern float sqrtf(float x);
extern struct Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid, const MATRIX4 *mtx, unsigned int flags, void *data);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return rand() * (1.0f / 2147483648.0f) * range + min;
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float s)
{
    Set(out, a->x * s, a->y * s, a->z * s);
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 0.00000095367432f)) {
        float inv = 1.0f / sqrtf(lengthSq);

        Scale(v, v, inv);
    }
}

static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross((VEC3 *)&m->right, up, (VEC3 *)&m->fwd);
    m->right.w = 0.0f;
    Normalize((VEC3 *)&m->right);
    Cross((VEC3 *)&m->up, (VEC3 *)&m->fwd, (VEC3 *)&m->right);
    m->up.w = 0.0f;
}

void DogBee_Spawn__FPC4VEC3P7MATRIX4(const VEC3 *pos, MATRIX4 *mtx)
{
    MATRIX4 m;

    Copy((VEC3 *)&m.fwd, (VEC3 *)&mtx->fwd);
    AddScaled((VEC3 *)&m.fwd, (VEC3 *)&m.fwd, (VEC3 *)&mtx->right, RandRange(-0.2f, 0.2f));
    AddScaled((VEC3 *)&m.fwd, (VEC3 *)&m.fwd, (VEC3 *)&mtx->up, RandRange(-0.1f, 0.1f));
    Normalize((VEC3 *)&m.fwd);
    BuildBasis(&m, &G_UpVector);
    m.pos.w = 1.0f;
    Set((VEC3 *)&m.pos, pos->x, pos->y, pos->z);
    m.right.w = 0.0f;
    m.up.w = 0.0f;
    m.fwd.w = 0.0f;
    MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L31_00248394, 0x1CD1134, &m, 0xFF, 0);
}

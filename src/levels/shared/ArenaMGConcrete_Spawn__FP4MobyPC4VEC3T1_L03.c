/* ArenaMGConcrete_Spawn__FP4MobyPC4VEC3T1 -- 948 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a basis facing from the owner toward the target point, creates a
 * concrete chunk moby there, sets up its launch parabola and emits debris.
 * Returns the new moby, or 0 when the target coincides with the owner.
 * The retail code itself clears the w of the first two rows twice; both
 * stores are kept.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 right;
    VEC4 up;
    VEC4 fwd;
    VEC4 pos;
} MATRIX4;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;             /* 0x30 */
    char pad_3C[0x1C];
    char *data;           /* 0x58 */
} Moby;

typedef struct {
    VEC3 center;
    float top;
    void *def;
} SphereEmitter;

extern VEC3 G_UpVector;
extern int D_L03_00294D58;
extern char D_L03_00294D98[];
extern float sqrtf(float);
extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int, unsigned int, const MATRIX4 *, unsigned char);
extern int MU_Parabola_PrepareConfig_normal__FP17MU_ParabolaConfigPC4VEC3T1f(void *, const VEC3 *, const VEC3 *, float);
extern void EmitParticles__FiPC20DEBRIS_SphereEmitteriff(int, const SphereEmitter *, int, float, float);

static inline void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float RandomRange(float scale, float base)
{
    return (float)rand() * 4.656613e-10f * scale + base;
}

static inline void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline unsigned char Normalize(VEC3 *v)
{
    float lsq = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;
    if (lsq < 9.536743e-07f)
        return 0;
    inv = 1.0f / sqrtf(lsq);
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return 1;
}

static inline void NormalizeIfLong(VEC3 *v)
{
    float lsq = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;
    if (lsq < 9.536743e-07f)
        return;
    inv = 1.0f / sqrtf(lsq);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static inline void BuildBasis(MATRIX4 *m)
{
    Cross((VEC3 *)&m->right, &G_UpVector, (VEC3 *)&m->fwd);
    m->right.w = 0.0f;
    NormalizeIfLong((VEC3 *)&m->right);
    Cross((VEC3 *)&m->up, (VEC3 *)&m->fwd, (VEC3 *)&m->right);
    m->up.w = 0.0f;
}

Moby *ArenaMGConcrete_Spawn__FP4MobyPC4VEC3T1(Moby *self, const VEC3 *target)
{
    MATRIX4 mtx;
    Moby *moby;
    char *data;
    VEC3 vel;
    SphereEmitter em;
    float s;

    Sub((VEC3 *)&mtx.fwd, target, &self->pos);
    if (!Normalize((VEC3 *)&mtx.fwd))
        return 0;
    BuildBasis(&mtx);
    mtx.pos.x = target->x;
    mtx.pos.y = target->y;
    mtx.pos.z = target->z;
    mtx.right.w = 0.0f;
    mtx.up.w = 0.0f;
    mtx.fwd.w = 0.0f;
    mtx.pos.w = 1.0f;

    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xFD849B1D, 0xFD849B1D, &mtx, 0);
    if (moby) {
        data = moby->data;
        *(Moby **)data = self;
        s = RandomRange(1.5f, 4.0f);
        vel.x = s * G_UpVector.x;
        vel.y = s * G_UpVector.y;
        vel.z = s * G_UpVector.z;
        MU_Parabola_PrepareConfig_normal__FP17MU_ParabolaConfigPC4VEC3T1f(data + 8, target, &vel, -5.0f);
        em.def = D_L03_00294D98;
        Copy(&em.center, &moby->pos);
        em.top = moby->pos.y;
        EmitParticles__FiPC20DEBRIS_SphereEmitteriff(D_L03_00294D58, &em, 20, 1.0f, 0.1f);
    }
    return moby;
}

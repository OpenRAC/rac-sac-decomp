/* BoltThiefBomb_Update__FP4Mobyf -- 1024 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a bomb of the bolt thief along its parabola: draws the marker on the target, computes
 * the next position, tests the way to it and either explodes there or turns the bomb around its
 * axis and moves it.
 *
 * When the bomb does not move, the helper that normalizes a vector takes the vector itself as the
 * fallback and copies it onto itself. No instruction is left of this copy. The retail code shows it
 * in the registers: the differences of the coordinates stay in registers of their own up to the
 * test.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct MU_ParabolaConfig {
    char pad_00[0x10];
    VEC3 target;                    /* 0x10 */
    char pad_1C[0x30];
} MU_ParabolaConfig;

typedef struct BoltThiefBombState {
    struct Moby *owner;             /* 0x00 */
    const void *vtable;             /* 0x04 */
    Reticle reticle;                /* 0x08 */
    MU_ParabolaConfig path;         /* 0x30 */
    float time;                     /* 0x7C */
    VEC3 spinAxis;                  /* 0x80 */
} BoltThiefBombState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    BoltThiefBombState *state;      /* 0x58 */
} Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

extern const VEC3 G_UpVector;
extern float g_reticle_defaultNormalOffset;
extern float sqrtf(float x);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(Reticle *reticle, const VEC3 *pos, const VEC3 *normal, float offset, unsigned int flags);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern const VEC3 *MU_Parabola__FP17MU_ParabolaConfigf(MU_ParabolaConfig *config, float time);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *distance, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *direction, float length, int mask, int a, const Moby *ignore, unsigned int b, unsigned int c);
extern void BoltThiefBomb_Explode__FP4Moby(Moby *self);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Normalizes a vector and returns its length; a null vector becomes the fallback. */
static __inline__ float NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        Copy(v, fallback);
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
    return len;
}

/* Makes the axes of a matrix perpendicular to each other and of unit length again. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

/* Tests the path of a shot for a hit, ignoring its owner. */
static __inline__ int HitsSomething(const VEC3 *from, const VEC3 *direction, float length, const Moby *owner)
{
    CollSurfaceInfo info;
    float distance;

    return MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
        &distance, &info, from, direction, length, 0x28, 0, owner, 0, 0);
}

void BoltThiefBomb_Update__FP4Mobyf(Moby *self, float dt)
{
    BoltThiefBombState *state = self->state;
    VEC3 next;
    VEC3 direction;
    float length;

    Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(&state->reticle, &state->path.target, &G_UpVector, g_reticle_defaultNormalOffset, 0);
    state->time += dt * MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv();
    Copy(&next, MU_Parabola__FP17MU_ParabolaConfigf(&state->path, state->time));
    Subtract(&direction, &next, (VEC3 *)&self->matrix.pos);
    length = NormalizeOr(&direction, &direction);
    if (length != 0.0f) {
        if (HitsSomething((VEC3 *)&self->matrix.pos, &direction, length, state->owner)) {
            BoltThiefBomb_Explode__FP4Moby(self);
        } else {
            MATRIX3 rotation;

            VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &state->spinAxis, 0.4f);
            VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
            Orthonormalize(&self->matrix);
            Copy((VEC3 *)&self->matrix.pos, &next);
        }
    }
}

/* DopplegangerMortar_Update__FP4Mobyf -- 1084 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies the mortar along its parabola: draws the target reticle, points the mortar
 * along its path, explodes it on the first hit, and leaves a smoke trail behind it.
 * The hit distance and the surface info that the ray test fills in are not used. The w
 * components of the right and up axes are set to zero and not read here.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;


typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct ParabolaConfig {
    char pad_00[0x10];
    VEC3 target; /* 0x10 */
    char pad_1C[0x30];
} ParabolaConfig;

typedef struct MortarContent {
    struct Moby *owner; /* 0x00 */
    const void *vtable; /* 0x04 */
    Reticle reticle; /* 0x08 */
    ParabolaConfig parabola; /* 0x30 */
    unsigned int sound; /* 0x7C */
    float time; /* 0x80 */
} MortarContent;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
    char pad_40[0x18];
    MortarContent *content; /* 0x58 */
} Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct FIRESMOKETRAIL_SweptSphereEmitter {
    VEC3 start; /* 0x00 */
    VEC3 end; /* 0x0C */
    float radiusStart; /* 0x18 */
    float radiusEnd; /* 0x1C */
    const void *config; /* 0x20 */
    const void *motion; /* 0x24 */
} FIRESMOKETRAIL_SweptSphereEmitter;

struct SOUND_ASSET_HANDLE;

extern const VEC3 G_UpVector;
extern float g_reticle_defaultNormalOffset;
extern int D_L19_002776A4;
extern const int D_L19_002BA888[];
extern const int D_L19_002BA8A8[];
extern struct SOUND_ASSET_HANDLE D_L19_003BB510[];

extern float sqrtf(float x);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(Reticle *reticle, const VEC3 *pos, const VEC3 *normal, float offset, unsigned int flags);
extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern const VEC3 *MU_Parabola__FP17MU_ParabolaConfigf(ParabolaConfig *config, float time);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void DopplegangerMortar_Explode__FP4Moby(Moby *self);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float distance, unsigned char b, int c);
extern void FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC33FIRESMOKETRAIL_SweptSphereEmitteriff(int system, const FIRESMOKETRAIL_SweptSphereEmitter *emitter, int count, float a, float b);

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

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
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

/* Points the matrix of a moby along a direction, keeping its up axis close. */
static __inline__ void SetForward(Moby *moby, const VEC3 *forward)
{
    Copy((VEC3 *)&moby->forward, forward);
    Cross((VEC3 *)&moby->right, (VEC3 *)&moby->up, (VEC3 *)&moby->forward);
    moby->right.w = 0.0f;
    Normalize((VEC3 *)&moby->right);
    Cross((VEC3 *)&moby->up, (VEC3 *)&moby->forward, (VEC3 *)&moby->right);
    moby->up.w = 0.0f;
}

/* Tests the path of a shot for a hit, ignoring its owner. */
static __inline__ int HitsSomething(const VEC3 *from, const VEC3 *dir, float length, const Moby *owner)
{
    CollSurfaceInfo info;
    float hit;

    return MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
        &hit, &info, from, dir, length, 40, 0, owner, 0, 0);
}

void DopplegangerMortar_Update__FP4Mobyf(Moby *self, float dt)
{
    MortarContent *content = self->content;
    VEC3 next;
    VEC3 dir;
    float len;

    Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(
        &content->reticle, &content->parabola.target, &G_UpVector, g_reticle_defaultNormalOffset, 0);
    content->time += dt * MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv();
    Copy(&next, MU_Parabola__FP17MU_ParabolaConfigf(&content->parabola, content->time));
    Subtract(&dir, &next, (VEC3 *)&self->pos);
    len = NormalizeOr(&dir, (VEC3 *)&self->forward);
    if (len != 0.0f) {
        SetForward(self, &dir);
        if (HitsSomething((VEC3 *)&self->pos, &dir, len, content->owner)) {
            if (content->sound != 0) {
                MOBY_StopSound__FUi(content->sound);
            }
            DopplegangerMortar_Explode__FP4Moby(self);
        } else {
            FIRESMOKETRAIL_SweptSphereEmitter emitter;

            if (content->sound == 0) {
                content->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
                    self, D_L19_003BB510, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
            Copy(&emitter.start, (VEC3 *)&self->pos);
            Copy(&emitter.end, &next);
            emitter.radiusStart = 0.0f;
            emitter.radiusEnd = 0.1f;
            emitter.config = D_L19_002BA8A8;
            emitter.motion = D_L19_002BA888;
            FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC33FIRESMOKETRAIL_SweptSphereEmitteriff(
                D_L19_002776A4, &emitter, 3, 0.0f, 0.0f);
            Copy((VEC3 *)&self->pos, &next);
        }
    }
}

/* Spawn__14AcidFoodSplashP7MATRIX4PC20AcidFoodSplashConfig -- 1408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the splash at a matrix: scatters its five smoke puffs around the centre, leaves
 * a decal on the ground and emits a ring of dust sized by the radius.
 * The retail code stores the height of each random direction and then replaces it by zero.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct DUST_Config {
    float size0, size1;             /* 0x00 */
    float start0, start1;           /* 0x08 */
    float unk_10[6];                /* 0x10 */
    unsigned int color;             /* 0x28 */
    float unk_2C[3];                /* 0x2C */
} DUST_Config;

typedef struct DUST_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0, radius1;         /* 0x0C */
    float height0, height1;         /* 0x14 */
    const DUST_Config *config;      /* 0x1C */
} DUST_SphereEmitter;

typedef struct AcidFoodSplashConfig {
    unsigned int life;              /* 0x00 */
    int color;                      /* 0x04 */
    float radius;                   /* 0x08 */
    float damage;                   /* 0x0C */
} AcidFoodSplashConfig;

typedef struct AcidFoodSplash {
    char pad_00[0xC];
    AcidFoodSplashConfig config;    /* 0x0C */
    MATRIX4 matrix;                 /* 0x1C */
    char pad_5C[0x20];
    float scroll;                   /* 0x7C */
    VEC3 puffs[5];                  /* 0x80 */
    unsigned int colors[5];         /* 0xBC */
    int time;                       /* 0xD0 */
    unsigned int life;              /* 0xD4 */
} AcidFoodSplash;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int unk_0C;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
    int type;                       /* 0x14 */
    int unk_18[2];                  /* 0x18 */
} CollSurfaceInfo;

typedef struct DECAL_Ramp {
    int unk_00;                     /* 0x00 */
    unsigned int color;             /* 0x04 */
} DECAL_Ramp;

typedef struct DECAL_CSRampConfig {
    char pad_00[0x10];
    const DECAL_Ramp *ramp;         /* 0x10 */
    char pad_14[0xC];
} DECAL_CSRampConfig;

extern const VEC3 G_UpVector;
extern int D_L03_00296A9C;
extern int D_L03_00296AA0;
extern DUST_Config D_L03_00296AA8;
extern DECAL_CSRampConfig D_L03_00296C90[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float floorf(float x);
extern void SpawnDecal__14AcidFoodSplashiPC4VEC3T2PC15CollSurfaceInfoUiUi(AcidFoodSplash *self, int system, const VEC3 *hitPos,
                                                                         const VEC3 *direction, const CollSurfaceInfo *surface,
                                                                         unsigned int first, unsigned int index);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float first, float step);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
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

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float cosine;
    float sine;
    float ring;

    out->z = (float)rand() * 9.31322575e-10f - 1.0f;
    angle = (float)rand() * 2.92583624e-09f - 3.14159274f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

static __inline__ float RandomRange(float low, float span)
{
    return (float)rand() * 4.65661287e-10f * span + low;
}

static __inline__ int RandomBelow(int count)
{
    return rand() % count;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float scale = length / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

/* Emits the whole particles due at `rate` per update when there are more than
 * `minimum`, and keeps the fraction left in `start`. */
static __inline__ void EmitDust(int system, const DUST_SphereEmitter *emitter, float *start, float rate, float minimum)
{
    float step = 1.0f / rate;
    float old = *start;
    float time = old + rate;
    float count = floorf(time);

    if (count > minimum) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)count, (1.0f - old) * step, step);
        *start = time - count;
    } else {
        *start = time;
    }
}

void Spawn__14AcidFoodSplashP7MATRIX4PC20AcidFoodSplashConfig(AcidFoodSplash *self, MATRIX4 *matrix, const AcidFoodSplashConfig *config)
{
    CollSurfaceInfo surface;
    VEC3 pos;
    DUST_SphereEmitter emitter;
    DUST_Config dust;
    float amount;
    int system;
    int i;

    CopyMatrix(&self->matrix, matrix);
    self->config = *config;
    self->life = self->config.life;
    self->time = 0;
    self->scroll = 0.0f;
    for (i = 0; i < 5; i++) {
        RandomDirection(&self->puffs[i]);
        self->puffs[i].y = 0.0f;
        SetLength(&self->puffs[i], RandomRange(0.1f, 2.4f) * self->config.radius);
        AddTo(&self->puffs[i], (const VEC3 *)&self->matrix.pos);
        self->colors[i] = (RandomBelow(255) << 24) | 0x1CCFF;
    }
    Copy(&surface.normal, &G_UpVector);
    Copy(&pos, (const VEC3 *)&self->matrix.pos);
    surface.type = 0;
    SpawnDecal__14AcidFoodSplashiPC4VEC3T2PC15CollSurfaceInfoUiUi(
        self, D_L03_00296A9C, &pos, (const VEC3 *)&self->matrix.right, &surface, 0, self->config.color);
    Copy(&emitter.center, (const VEC3 *)&self->matrix.pos);
    emitter.center.y += 0.53f;
    emitter.radius0 = 0.0f;
    emitter.radius1 = self->config.radius * 2.5f;
    emitter.height1 = 0.01f;
    emitter.height0 = -0.01f;
    dust = D_L03_00296AA8;
    dust.color = D_L03_00296C90[self->config.color].ramp->color;
    dust.size1 *= self->config.radius;
    dust.size0 *= self->config.radius;
    dust.start1 *= self->config.radius;
    dust.start0 *= self->config.radius;
    emitter.config = &dust;
    amount = self->config.radius * 25.0f;
    EmitDust(D_L03_00296AA0, &emitter, &amount, 1.0f, 0.0f);
}

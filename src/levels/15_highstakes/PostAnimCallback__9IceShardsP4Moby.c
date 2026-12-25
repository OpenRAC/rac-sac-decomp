/* PostAnimCallback__9IceShardsP4Moby -- 3620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the ice around a frozen enemy once its bones are placed. Early on the
 * block grows and snow swirls around the enemy; near the end the block shrinks,
 * its sound plays once and snow falls from a random bone. The block is destroyed
 * when the time is up. In both effects the same address of the particle settings is
 * stored in the global emitter a second time before the second emission.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct Moby {
    VEC4 matrix[4];                         /* 0x00 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;                   /* 0x00 */
    unsigned int word_04;                   /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct DustConfig {
    float unk_00;                           /* 0x00 */
    float unk_04;                           /* 0x04 */
    float unk_08;                           /* 0x08 */
    float unk_0C;                           /* 0x0C */
    char pad_10[0x10];
    float unk_20;                           /* 0x20 */
    char pad_24[0x14];
} DustConfig;

typedef struct DUST_SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float minRadius;                        /* 0x0C */
    float maxRadius;                        /* 0x10 */
    int unk_14;
    int unk_18;
    const DustConfig *config;               /* 0x1C */
} DUST_SphereEmitter;

typedef struct IceShardsConfig {
    unsigned int duration;                  /* 0x00 */
    float scale;                            /* 0x04 */
} IceShardsConfig;

typedef struct IceShards {
    char pad_00[0xC];
    const IceShardsConfig *config;          /* 0x0C */
    float flakeEmission;                    /* 0x10 */
    float dustEmission;                     /* 0x14 */
    unsigned char soundPlayed;              /* 0x18 */
    unsigned int timeLeft;                  /* 0x1C */
    int unk_20;
    Moby *block;                            /* 0x24 */
} IceShards;

extern int D_L15_0025A6F8;
extern int D_L15_0025A6FC;
extern DUST_SphereEmitter D_L15_0025A700;
extern DUST_SphereEmitter D_L15_0025A720;
extern const DustConfig D_L15_002998D8;
extern const DustConfig D_L15_00299910;
extern const DustConfig D_L15_00299948;
extern const DustConfig D_L15_00299980;
extern SOUND_ASSET_HANDLE D_L15_0039B478;

extern int rand(void);
extern float floorf(float x);
extern float sqrtf(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int ANIM_GetBoneCount__FPC4Moby(const Moby *moby);
extern const VEC4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int a);
extern const VEC4 *ANIM_GetParentBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int a);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const void *m, const VEC4 *v);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float time, float timeStep);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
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

static __inline__ void Add(VEC3 *v, const VEC3 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

/* Emits amount particles per frame on average, spread evenly over the time. */
static __inline__ void EmitDust(int system, const DUST_SphereEmitter *emitter, float *emission, float amount)
{
    float timeStep = amount != 0.0f ? 1.0f / amount : 0.0f;
    float previous = *emission;
    float total = previous + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)whole, (1.0f - previous) * timeStep, timeStep);
        *emission = total - whole;
    } else {
        *emission = total;
    }
}

static __inline__ const DUST_SphereEmitter *ScaleRadius(DUST_SphereEmitter *emitter, const float *scale)
{
    emitter->maxRadius *= *scale;
    emitter->minRadius *= *scale;
    return emitter;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float scale = length / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ int RandomIndex(int count)
{
    return count ? rand() % count : 0;
}

/* Emits flakes and dust in a sphere around the enemy. */
static __inline__ void EmitSwirl(IceShards *self, Moby *moby)
{
    DustConfig config;
    DUST_SphereEmitter emitter;

    CopyVec3(&D_L15_0025A720.center, (VEC3 *)&moby->matrix[3]);
    config = D_L15_00299948;
    config.unk_0C *= self->config->scale;
    config.unk_08 *= self->config->scale;
    config.unk_04 *= self->config->scale;
    config.unk_00 *= self->config->scale;
    config.unk_20 *= self->config->scale;
    D_L15_0025A720.config = &config;
    emitter = D_L15_0025A720;
    EmitDust(D_L15_0025A6FC, ScaleRadius(&emitter, &self->config->scale), &self->flakeEmission, 0.05f);

    config = D_L15_00299980;
    config.unk_0C *= self->config->scale;
    config.unk_08 *= self->config->scale;
    config.unk_04 *= self->config->scale;
    config.unk_00 *= self->config->scale;
    config.unk_20 *= self->config->scale;
    D_L15_0025A720.config = &config;
    EmitDust(D_L15_0025A6F8, &emitter, &self->dustEmission, 0.1f);
}

/* Emits flakes and dust from a random place between a random bone and its parent. */
static __inline__ void EmitFromBone(IceShards *self, Moby *moby)
{
    VEC4 pos;
    DustConfig config;
    const VEC4 *bone;
    const VEC4 *parent;
    float along;
    int index;

    index = RandomIndex(ANIM_GetBoneCount__FPC4Moby(moby));
    bone = ANIM_GetBoneMatrix__FPC4MobyUib(moby, index, 0);
    parent = ANIM_GetParentBoneMatrix__FPC4MobyUib(moby, index, 0);
    pos.w = 1.0f;
    Subtract((VEC3 *)&pos, (const VEC3 *)&bone[3], (const VEC3 *)&parent[3]);
    along = (float)rand() * (1.0f / 2147483648.0f);
    pos.x *= along;
    pos.y *= along;
    pos.z *= along;
    Add((VEC3 *)&pos, (const VEC3 *)&parent[3]);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&pos, moby, &pos);
    CopyVec3(&D_L15_0025A700.center, (VEC3 *)&pos);

    config = D_L15_002998D8;
    config.unk_0C *= self->config->scale;
    config.unk_08 *= self->config->scale;
    config.unk_04 *= self->config->scale;
    config.unk_00 *= self->config->scale;
    D_L15_0025A700.config = &config;
    EmitDust(D_L15_0025A6F8, &D_L15_0025A700, &self->flakeEmission, 0.05f);

    config = D_L15_00299910;
    config.unk_0C *= self->config->scale;
    config.unk_08 *= self->config->scale;
    config.unk_04 *= self->config->scale;
    config.unk_00 *= self->config->scale;
    config.unk_20 *= self->config->scale;
    D_L15_0025A700.config = &config;
    EmitDust(D_L15_0025A6FC, &D_L15_0025A700, &self->dustEmission, 0.05f);
}

void PostAnimCallback__9IceShardsP4Moby(IceShards *self, Moby *moby)
{
    if ((float)self->timeLeft <= 2.0f) {
        if (self->block) {
            MOBY_DestroyMoby__FP4MobybN21(self->block, 1, 1, 1);
        }
        self->block = 0;
    } else if ((float)self->timeLeft > (float)self->config->duration * 0.75f) {
        float size;

        EmitSwirl(self, moby);

        size = 0.01f;
        if ((float)self->timeLeft < (float)self->config->duration * 0.8f) {
            size = 1.01f - ((float)self->timeLeft / (float)self->config->duration - 0.75f) * 20.0f;
        }
        SetLength((VEC3 *)&self->block->matrix[2], size * self->config->scale);
        SetLength((VEC3 *)&self->block->matrix[1], size * self->config->scale);
        SetLength((VEC3 *)&self->block->matrix[0], size * self->config->scale);
    } else if ((float)self->timeLeft < (float)self->config->duration * 0.5f) {
        float size;

        if (!self->soundPlayed) {
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L15_0039B478, (VEC3 *)&moby->matrix[3], 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            self->soundPlayed = 1;
        }
        size = (float)self->timeLeft / (float)self->config->duration * 2.0f;
        SetLength((VEC3 *)&self->block->matrix[2], size * self->config->scale);
        SetLength((VEC3 *)&self->block->matrix[1], size * self->config->scale);
        SetLength((VEC3 *)&self->block->matrix[0], size * self->config->scale);

        EmitFromBone(self, moby);
    }
}

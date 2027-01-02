/* PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup -- 376 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Blows a pirate up: a sporesplosion turned to a random angle, a burst of dust
 * and the explosion sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} Moby;

typedef struct SporesplosionGroup SporesplosionGroup;

typedef struct TextureHandle {
    unsigned char bytes[8];
} TextureHandle;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;       /* 0x00 */
    unsigned int word_04;       /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct SporesplosionEmitter {
    TextureHandle texture;      /* 0x00 */
    VEC3 pos;                   /* 0x08 */
    VEC3 direction;             /* 0x14 */
    float duration;             /* 0x20 */
} SporesplosionEmitter;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                   /* 0x00 */
    float unk_0C;               /* 0x0C */
    float unk_10;               /* 0x10 */
    float unk_14;               /* 0x14 */
    float unk_18;               /* 0x18 */
    const void *config;         /* 0x1C */
} DUST_SphereEmitter;

extern const TextureHandle D_L23_00244AE8;
extern const char D_L23_00244AF0[];
extern const char D_L23_00244B30[];
extern int D_L23_0020CCC4;
extern int D_L23_0020CCC8;
extern SOUND_ASSET_HANDLE D_L23_00340C10;

extern int rand(void);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void Sporesplosion_Spawn__FPC20SporesplosionEmitterPC19SporesplosionConfigP18SporesplosionGroupUii(const SporesplosionEmitter *emitter, const void *config, SporesplosionGroup *group, unsigned int count, int system);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float a, float b);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int flag, float a, float b, float c);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void PirateShared_SpawnExplosion__FP4MobyP18SporesplosionGroup(Moby *self, SporesplosionGroup *group)
{
    SporesplosionEmitter spores;
    DUST_SphereEmitter dust;

    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(self, &spores.pos, 0, 0);
    spores.texture = D_L23_00244AE8;
    VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&spores.direction, (VEC3 *)&self->right, RandomFloat(-3.14159265f, 3.14159265f));
    spores.duration = 6.0f * (1.0f / 50.0f);
    Sporesplosion_Spawn__FPC20SporesplosionEmitterPC19SporesplosionConfigP18SporesplosionGroupUii(&spores, D_L23_00244AF0, group, 100, D_L23_0020CCC4);
    CopyVec3(&dust.pos, &spores.pos);
    dust.unk_0C = 1.0f;
    dust.unk_10 = 2.0f;
    dust.unk_14 = -1.0f;
    dust.unk_18 = 1.0f;
    dust.config = D_L23_00244B30;
    EmitParticles__FiPC18DUST_SphereEmitteriff(D_L23_0020CCC8, &dust, 15, 0.0f, 0.0f);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L23_00340C10, (VEC3 *)&self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}

/* DanceLightShard_Update__FP4Mobyf -- 496 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drops a falling light shard; when it reaches the floor it bursts into two
 * particle effects with a sound and is destroyed. Refreshes the particle
 * material every frame.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                        /* 0x00 */
    float radius;                       /* 0x0C */
    float maxRadius;                    /* 0x10 */
    float radiusStep;                   /* 0x14 */
} GENPAR_SphereVolume;

typedef struct ShardState {
    float fallSpeed;                    /* 0x00 */
} ShardState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[0x1C];
    ShardState *state;                  /* 0x58 */
} Moby;

typedef struct GENPAR_UVColorRotVelGravConfig {
    int unk_00[4];
} GENPAR_UVColorRotVelGravConfig;

extern const VEC3 G_UpVector;
extern int D_L07_0025B0E0;
extern int D_L07_0025B0E4;
extern GENPAR_UVColorRotVelGravConfig D_L07_0025B0E8;
extern int D_L07_003120AC;

extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(int system, const GENPAR_UVColorRotVelGravConfig *config, const GENPAR_SphereVolume *volume, const VEC3 *velocity, int count, float f0, float f1);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(GENPAR_UVColorRotVelGravConfig *config, unsigned int material);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void InitSphereVolume(GENPAR_SphereVolume *volume)
{
    volume->radiusStep = (volume->maxRadius - volume->radius) * (1.0f / 2147483648.0f);
}

static __inline__ void ScaleVec3(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

void DanceLightShard_Update__FP4Mobyf(Moby *self, float dt)
{
    ShardState *state = self->state;

    state->fallSpeed += 20.0f * (1.0f / 50.0f) * (1.0f / 50.0f);
    self->pos.y -= state->fallSpeed;
    if (self->pos.y <= 0.0f) {
        GENPAR_SphereVolume volume;
        VEC3 velocity;

        self->pos.y = 0.0f;
        CopyVec3(&volume.center, &self->pos);
        volume.radius = 0.0f;
        volume.maxRadius = 0.05f;
        InitSphereVolume(&volume);
        ScaleVec3(&velocity, &G_UpVector, 1.0f / 50.0f);
        GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(D_L07_0025B0E0, &D_L07_0025B0E8, &volume, &velocity, 10, 0.0f, 0.0f);
        GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(D_L07_0025B0E4, &D_L07_0025B0E8, &volume, &velocity, 10, 0.0f, 0.0f);
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xB2003919, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L07_0025B0E8,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, D_L07_003120AC, 0, 1, 1, 1, 0, 1, 10, 0));
}

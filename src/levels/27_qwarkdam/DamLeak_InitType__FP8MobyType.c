/* DamLeak_InitType__FP8MobyType -- 1080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the type of the dam's leaks: the materials and particle systems of
 * the water, the collision sphere, the health scale and the particle memory.
 */

typedef struct Vec3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} Vec3;

typedef struct CollisionSphere {
    int kind;                       /* 0x00 */
    Vec3 center;                    /* 0x04 */
    char pad_10[4];
    float radius;                   /* 0x14 */
} CollisionSphere;

typedef struct CollisionInfo {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    CollisionSphere *spheres;       /* 0x04 */
} CollisionInfo;

typedef struct MobyForm {
    char pad_00[0xC];
    CollisionInfo *solid;           /* 0x0C */
    CollisionInfo *blocksPlayer;    /* 0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;         /* 0x48 */
} MobyType;

typedef struct LeakSlot {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
} LeakSlot;

typedef struct GENPAR_DamSprayConfig GENPAR_DamSprayConfig;
typedef struct GENPAR_UVColorRotVelGravConfig GENPAR_UVColorRotVelGravConfig;

extern int g_ParticleTextureHandles[];
extern Vec3 g_zeroVec3;
extern int G_levelId;
extern int D_L27_0020B8D8[2];
extern int D_L27_0020B8E0[2];
extern int D_L27_0020B8E8[2];
extern int D_L27_0020B8F0[2];
extern int D_L27_0020B8F8[2];
extern int D_L27_0020B900[2];
extern int D_L27_0020B908[2];
extern int D_L27_0020B910;
extern int D_L27_0020B914;
extern MobyType *D_L27_0020B918;
extern float D_L27_0020B92C;
extern GENPAR_UVColorRotVelGravConfig D_L27_0020B9A0;
extern GENPAR_DamSprayConfig D_L27_0020B9F8;
extern LeakSlot D_L27_00342408[6];
extern CollisionSphere D_L27_00342468;
extern CollisionInfo D_L27_00342490;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern unsigned int DRAW_SetMaterialLayer__FUi10DRAW_Layer(unsigned int material, int layer);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int WaterSpout_RegisterStreak__FUi(unsigned int material);
extern int WaterSpout_RegisterQuad__FUi(unsigned int material);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern int SparkSpriteNew_RegisterFlatParticleSystem__FUi(unsigned int material);
extern int GENPAR_DamSprayRegister__FUi(unsigned int material);
extern void GENPAR_DamSprayRefreshConfig__FP21GENPAR_DamSprayConfigUi(GENPAR_DamSprayConfig *config,
                                                                     unsigned int material);
extern int GENPAR_UVColorRotVelGravRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(
    GENPAR_UVColorRotVelGravConfig *config, unsigned int material);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);
extern void PAR_ReserveMemory__Fi(int size);
extern void DRAW_ReserveMemory__FUiUiUi(unsigned int a, unsigned int b, unsigned int c);

#define SetMaterial DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType
#define SetMaterialLayer DRAW_SetMaterialLayer__FUi10DRAW_Layer

static __inline__ void CopyVec3(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void InitSphere(CollisionSphere *sphere, const Vec3 *center, float radius)
{
    sphere->kind = 0;
    sphere->radius = radius;
    CopyVec3(&sphere->center, center);
}

static __inline__ void InitCollision(CollisionInfo *info, CollisionSphere *spheres, int count)
{
    info->count = count;
    info->spheres = spheres;
}

static __inline__ void ClearSlots(LeakSlot *slots)
{
    unsigned int i;

    for (i = 0; i < 6; i++)
        slots[i].unk_0C = 0;
}

void DamLeak_InitType__FP8MobyType(MobyType *type)
{
    unsigned int water;
    unsigned int spark;
    unsigned int dust;
    unsigned int drops;
    unsigned int splash;
    unsigned int spray;
    unsigned int mist;
    unsigned int i;
    float health;

    water = SetMaterial(0x13, g_ParticleTextureHandles[312], 0, 0, 1, 0, 0, 1, 0, 0);
    D_L27_0020B8D8[0] = WaterSpout_RegisterStreak__FUi(water);
    D_L27_0020B8E0[0] = WaterSpout_RegisterQuad__FUi(water);
    water = SetMaterialLayer(water, 0xF);
    D_L27_0020B8D8[1] = WaterSpout_RegisterStreak__FUi(water);
    D_L27_0020B8E0[1] = WaterSpout_RegisterQuad__FUi(water);

    spark = SetMaterial(0x12, g_ParticleTextureHandles[316], 0, 0, 1, 1, 0, 3, 0, 0);
    D_L27_0020B8E8[0] = SPARK_RegisterParticleSystem__FUi(spark);
    SetMaterialLayer(spark, 0xE);
    D_L27_0020B8E8[1] = SPARK_RegisterParticleSystem__FUi(spark);

    dust = SetMaterial(0x1D, g_ParticleTextureHandles[291], 0, 0, 1, 1, 0, 3, 10, 0);
    D_L27_0020B8F0[0] = DUST_RegisterParticleSystem__FUi(dust);
    SetMaterialLayer(dust, 0xA);
    D_L27_0020B8F0[1] = DUST_RegisterParticleSystem__FUi(dust);

    drops = SetMaterial(0x11, g_ParticleTextureHandles[264], 0, 0, 0, 1, 0, 3, 0, 0);
    D_L27_0020B8F8[0] = SparkSpriteNew_RegisterFlatParticleSystem__FUi(drops);
    SetMaterialLayer(drops, 0xA);
    D_L27_0020B8F8[1] = SparkSpriteNew_RegisterFlatParticleSystem__FUi(drops);

    splash = SetMaterial(0x11, g_ParticleTextureHandles[292], 0, 0, 0, 1, 0, 1, 0, 0);
    D_L27_0020B900[0] = SparkSpriteNew_RegisterFlatParticleSystem__FUi(splash);
    SetMaterialLayer(splash, 0xA);
    D_L27_0020B900[1] = SparkSpriteNew_RegisterFlatParticleSystem__FUi(splash);

    spray = SetMaterial(0x1D, g_ParticleTextureHandles[291], 0, 0, 1, 1, 0, 3, 10, 0);
    D_L27_0020B908[0] = GENPAR_DamSprayRegister__FUi(spray);
    SetMaterialLayer(dust, 0xA);
    D_L27_0020B908[1] = GENPAR_DamSprayRegister__FUi(spray);
    GENPAR_DamSprayRefreshConfig__FP21GENPAR_DamSprayConfigUi(&D_L27_0020B9F8, spray);

    mist = SetMaterial(0x10, g_ParticleTextureHandles[163], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L27_0020B910 = GENPAR_UVColorRotVelGravRegister__FUi(mist);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L27_0020B9A0, mist);
    D_L27_0020B914 = GENPAR_UVColorRotVelGravRegister__FUi(
        DRAW_SetMaterialTexHandle__FUii(mist, g_ParticleTextureHandles[164]));

    InitSphere(&D_L27_00342468, &g_zeroVec3, 3.0f);
    InitCollision(&D_L27_00342490, &D_L27_00342468, 1);
    for (i = 0; i < type->numForms; i++) {
        type->forms[i].solid = &D_L27_00342490;
        type->forms[i].blocksPlayer = &D_L27_00342490;
    }

    ClearSlots(D_L27_00342408);

    health = ENEMYSTATS_GetHealth__FUiUib(0x40CECE24, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    D_L27_0020B92C = 1.0f / health;
    D_L27_0020B918 = type;
    PAR_ReserveMemory__Fi(0x80000);
    DRAW_ReserveMemory__FUiUiUi(0, 0x80000, 0);
}

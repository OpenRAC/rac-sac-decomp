/* Init__18LightningStormType -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the pool of the lightning storms, registers the particle systems of
 * their clouds, sets the axes of the cloud emitter and looks up their sounds.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ACTOR_Type {
    unsigned int actorOffset;       /* 0x00 */
    unsigned int actorSize;         /* 0x04 */
} ACTOR_Type;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;
    unsigned int id;
} SOUND_ASSET_HANDLE;

/* The axes a storm cloud is emitted along. */
typedef struct CloudAxes {
    VEC3 at;                        /* 0x00 */
    VEC3 left;                      /* 0x0C */
    VEC3 up;                        /* 0x18 */
} CloudAxes;

extern int D_L01_003B2CC8;          /* the pool of storms */
extern const ACTOR_Type D_L01_002AF2B0;
extern int D_L01_00325510;          /* the cloud texture */

/* The function's static materials and their "done" flags. The retail names of the
 * materials, _Q210EffectType28Init__18LightningStormType.0$cloudMat and
 * _Q210EffectType28Init__18LightningStormType.1$cloudMat2, are not C identifiers. */
extern int D_L01_00414120;
extern int D_L01_003AAD24;
extern int D_L01_00414124;
extern int D_L01_003AAD28;

extern int D_L01_0026CD68;          /* the particle systems of the cloud and its glow */
extern int D_L01_0026CDC0;
extern CloudAxes D_L01_0026CD70;
extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern SOUND_ASSET_HANDLE g_lightningStorm_SoundHandles[2];
extern const unsigned int D_L01_002AF2D8[];

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles,
    unsigned int bank, const unsigned int *ids, int count);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Init__18LightningStormType(void)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L01_003B2CC8, &D_L01_002AF2B0);
    if (!D_L01_003AAD24) {
        D_L01_00414120 =
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                11, D_L01_00325510, 0, 0, 1, 1, 0, 1, 10, 0);
        D_L01_003AAD24 = 1;
    }
    D_L01_0026CD68 = DUST_RegisterParticleSystem__FUi(D_L01_00414120);
    if (!D_L01_003AAD28) {
        D_L01_00414124 =
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                11, D_L01_00325510, 0, 0, 1, 1, 1, 3, 10, 0);
        D_L01_003AAD28 = 1;
    }
    D_L01_0026CDC0 = DUST_RegisterParticleSystem__FUi(D_L01_00414124);
    CopyVector(&D_L01_0026CD70.up, &G_UpVector);
    CopyVector(&D_L01_0026CD70.left, &G_LeftVector);
    CopyVector(&D_L01_0026CD70.at, &G_AtVector);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(g_lightningStorm_SoundHandles, 0xD526AC1A,
                                                     D_L01_002AF2D8, 2);
}

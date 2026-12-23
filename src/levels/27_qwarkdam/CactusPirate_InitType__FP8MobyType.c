/* CactusPirate_InitType__FP8MobyType -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the materials, particle systems, footprints and dirt trail of the
 * cactus pirates and looks up their two sounds.
 */

typedef struct MobyType MobyType;
typedef struct PAR_Group PAR_Group;
typedef struct GENPAR_UVColorRotVelGravConfig GENPAR_UVColorRotVelGravConfig;
typedef struct DECAL_CSRampConfig DECAL_CSRampConfig;
typedef struct DECAL_CircleVolume DECAL_CircleVolume;
typedef struct DirtTrailTroupe DirtTrailTroupe;
typedef struct DirtTrailConfig DirtTrailConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct TypePointer {
    MobyType *type;                 /* 0x00 */
} TypePointer;

extern TypePointer D_L27_0020B4AC;
extern int D_L27_0020B4B4;
extern int D_L27_0020B4B8;
extern int D_L27_0020B4BC;
extern GENPAR_UVColorRotVelGravConfig D_L27_0020B4C0;
extern GENPAR_UVColorRotVelGravConfig D_L27_0020B518;
extern GENPAR_UVColorRotVelGravConfig D_L27_0020B570;
extern DECAL_CSRampConfig D_L27_0020B638;
extern DECAL_CircleVolume D_L27_0020B658;
extern DirtTrailTroupe D_L27_003423B8;
extern const DirtTrailConfig D_L27_00242738;
extern SOUND_ASSET_HANDLE D_L27_00340F68;
extern SOUND_ASSET_HANDLE D_L27_00340F70;
extern int g_ParticleTextureHandles[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int GENPAR_UVColorRotVelGravRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(
    GENPAR_UVColorRotVelGravConfig *config, unsigned int material);
extern int Footprint_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(
    unsigned int material, DECAL_CSRampConfig *ramp, DECAL_CircleVolume *volume,
    void (*update)(PAR_Group *group));
extern int SparkSpriteNew_RegisterFlatParticleSystem__FUi(unsigned int material);
extern void DirtTrail_SystemInit__Fv(void);
extern void DirtTrail_BeginEffect__FP15DirtTrailTroupePC15DirtTrailConfig(
    DirtTrailTroupe *troupe, const DirtTrailConfig *config);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void CactusPirate_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    D_L27_0020B4AC.type = type;
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x11, g_ParticleTextureHandles[60], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L27_0020B4B4 = GENPAR_UVColorRotVelGravRegister__FUi(material);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L27_0020B4C0,
                                                                                material);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L27_0020B518,
                                                                                material);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L27_0020B570,
                                                                                material);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x10, g_ParticleTextureHandles[292], 0, 0, 1, 1, 0, 1, 6, 0);
    D_L27_0020B4B8 = Footprint_Register__FUiP18DECAL_CSRampConfigP18DECAL_CircleVolumePFP9PAR_Group_v(
        material, &D_L27_0020B638, &D_L27_0020B658, 0);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x10, g_ParticleTextureHandles[264], 0, 0, 0, 1, 0, 3, 0, 0);
    D_L27_0020B4BC = SparkSpriteNew_RegisterFlatParticleSystem__FUi(material);
    DirtTrail_SystemInit__Fv();
    DirtTrail_BeginEffect__FP15DirtTrailTroupePC15DirtTrailConfig(&D_L27_003423B8,
                                                                  &D_L27_00242738);
    LoadSound(&D_L27_00340F68, 0x6DBE0EA3, 0xFBAA85BE);
    LoadSound(&D_L27_00340F70, 0xEF76F84F, 0xDBA32AE3);
}

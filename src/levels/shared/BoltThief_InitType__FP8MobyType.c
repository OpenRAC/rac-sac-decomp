/* BoltThief_InitType__FP8MobyType -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the effects of the bolt thief, sets up its glow materials and its
 * streak particles, and looks up the sounds of the bank its first form uses.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int soundBank;     /* 0x20 */
    char pad_24[0x34 - 0x24];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
} MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern unsigned int g_boltThief_antennaGlow;
extern unsigned int g_boltThief_hatchGlow;
extern int g_ParticleTextureHandlesInternal[];
extern int D_L16_00332020;
extern struct { int system; } D_L16_00275DC8;
extern SOUND_ASSET_HANDLE D_L16_003B90E8[];
extern const unsigned int D_L16_002B7A10[];
extern const unsigned int D_L16_002B7A18[];
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *ids, int count);

void BoltThief_InitType__FP8MobyType(MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x15);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x1E);
    g_boltThief_antennaGlow = DRAW_SetMaterialTexHandle__FUii(g_boltThief_antennaGlow, g_ParticleTextureHandlesInternal[187]);
    g_boltThief_hatchGlow = DRAW_SetMaterialTexHandle__FUii(g_boltThief_hatchGlow, g_ParticleTextureHandlesInternal[277]);
    D_L16_00275DC8.system = STREAK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, D_L16_00332020, 0, 0, 1, 0, 1, 3, 5, 0));
    if (type->forms[0].soundBank == 0x0CAD4AF1) {
        LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L16_003B90E8[0], 0x0CAD4AF1, D_L16_002B7A10, 1);
    } else {
        LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L16_003B90E8[1], 0x574B54EE, D_L16_002B7A18, 1);
    }
}

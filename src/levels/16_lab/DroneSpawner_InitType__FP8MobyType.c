/* DroneSpawner_InitType__FP8MobyType -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the explosion, the glow texture, the smoke and spark particles
 * and the two sounds of the drone spawner.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct MobyType;

extern int g_ParticleTextureHandles[];
extern unsigned int D_L16_003BF100;
extern unsigned int D_L16_002762BC;
extern unsigned int D_L16_002762C0;
extern SOUND_ASSET_HANDLE D_L16_003B96E8;
extern SOUND_ASSET_HANDLE D_L16_003B96F0;

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom,
    int blend, int format, int prim);
extern unsigned int Smoke_RegisterParticleSystem__FUi(unsigned int material);
extern unsigned int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void DroneSpawner_InitType__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x15);
    D_L16_003BF100 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x18, g_ParticleTextureHandles[187], 0, 1, 1, 1, 0, 3, 10, 2);
    D_L16_002762BC = Smoke_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, g_ParticleTextureHandles[102], 0, 1, 1, 1, 0, 1, 6, 0));
    D_L16_002762C0 = SPARK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x19, g_ParticleTextureHandles[96], 0, 0, 1, 1, 0, 2, 0, 0));
    LoadSound(&D_L16_003B96E8, 0x6DBE0EA3, 0xAF2335CE);
    LoadSound(&D_L16_003B96F0, 0x6DBE0EA3, 0xD8892AF4);
}

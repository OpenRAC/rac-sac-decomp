/* Arena3SentryGunPoisonCloud_InitType__FP8MobyType -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the smoke of the poison cloud and looks up its two sounds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern int D_L25_003555B8;
extern int g_a3sgpc_poisonSmokeSystem;
extern SOUND_ASSET_HANDLE D_L25_003DAE80;
extern SOUND_ASSET_HANDLE D_L25_003DAE88;
extern int Smoke_RegisterParticleSystem__FUi(unsigned int material);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *found, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void Arena3SentryGunPoisonCloud_InitType__FP8MobyType(void *type)
{
    g_a3sgpc_poisonSmokeSystem = Smoke_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        20, D_L25_003555B8, 0, 1, 1, 1, 0, 3, 6, 0));
    LoadSound(&D_L25_003DAE80, 0x6DBE0EA3, 0x3137C708);
    LoadSound(&D_L25_003DAE88, 0x6DBE0EA3, 0xD497EE5D);
}

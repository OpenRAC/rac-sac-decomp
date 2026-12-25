/* Arena3SentryGunMissile_TypeInit__FP8MobyType -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the explosion, the dust trail and the sound of the missile.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern int D_L14_00350070;
extern int D_L14_00294A04;
extern SOUND_ASSET_HANDLE D_L14_003D5878;
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *found, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void Arena3SentryGunMissile_TypeInit__FP8MobyType(void *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(32);
    D_L14_00294A04 = DUST_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        21, D_L14_00350070, 0, 0, 1, 1, 0, 1, 10, 0));
    LoadSound(&D_L14_003D5878, 0x6DBE0EA3, 0xB9E8CDFD);
}

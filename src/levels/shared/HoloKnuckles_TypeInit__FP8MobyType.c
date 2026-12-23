/* HoloKnuckles_TypeInit__FP8MobyType -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the sounds of the holo knuckles and registers their streak material.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char bytes[8];
} SOUND_ASSET_HANDLE;

extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);

extern SOUND_ASSET_HANDLE D_L01_003ACE90[4];
extern SOUND_ASSET_HANDLE D_L01_003ACEB0;
extern const unsigned int D_L01_002AC410[4];
extern int D_L01_00325550;
extern int D_L01_0026BD60;

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void HoloKnuckles_TypeInit__FP8MobyType(struct MobyType *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L01_003ACE90, 0xE48DBA64, D_L01_002AC410, 4);
    LoadSound(&D_L01_003ACEB0, 0xAA2CD93E, 0x8FCE367C);
    D_L01_0026BD60 = STREAK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, D_L01_00325550, 0, 0, 1, 1, 1, 3, 10, 0));
}

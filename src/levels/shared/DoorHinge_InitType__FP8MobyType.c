/* DoorHinge_InitType__FP8MobyType -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the hinged doors: registers their sparks and finds their two sounds.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern int D_L16_00331D20;
extern int D_L16_002762B4;
extern SOUND_ASSET_HANDLE D_L16_003B9670[2];
extern const unsigned int D_L16_002B8A70[2];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zWrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *sounds, unsigned int bank, const unsigned int *ids, int count);

void DoorHinge_InitType__FP8MobyType(MobyType *type)
{
    D_L16_002762B4 = SPARK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, D_L16_00331D20, 0, 0, 0, 1, 0, 2, 0, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L16_003B9670, 0x6DBE0EA3, D_L16_002B8A70, 2);
}

/* SensorDog_InitType__FP8MobyType -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the sensor dog's effect material, registers its firecracker and finds
 * its sounds.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;               /* 0x00 */
    unsigned int word_04;               /* 0x04 */
} SOUND_ASSET_HANDLE;

struct FootstepSounds;

extern int D_L01_0032570C;
extern unsigned int D_L01_003B26D4;
extern SOUND_ASSET_HANDLE D_L01_003B0CF0[1];
extern const unsigned int D_L01_002ADC30[1];
extern struct FootstepSounds D_L01_003B0AB0;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);
extern void Footstep_InitSounds__FP14FootstepSoundsUiUi(struct FootstepSounds *sounds, unsigned int id, unsigned int bank);

void SensorDog_InitType__FP8MobyType(struct MobyType *type)
{
    D_L01_003B26D4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, D_L01_0032570C, 0, 1, 1, 1, 0, 1, 10, 2);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x16);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L01_003B0CF0, 0x07D02CB1, D_L01_002ADC30, 1);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L01_003B0AB0, 0x6DBE0EA3, 0x07D02CB1);
}

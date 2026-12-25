/* OmniKeyController_TypeInit__FP8MobyType -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the sounds of the minigame and the texture of its particles.
 * The parameter type is ignored.
 */

struct MobyType;

typedef struct SoundHandle { unsigned int word_00, word_04; } SoundHandle;

extern SoundHandle D_L04_003D1490[];
extern const unsigned int D_L04_002CDF40[11];
extern int D_L04_0034618C;                  /* texture handle of the particles */
extern unsigned int D_L04_003D14F8;         /* material */
extern unsigned int D_L04_003D4190;         /* particle texture */
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SoundHandle *h, unsigned int id, const unsigned int *list, int count);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);

void OmniKeyController_TypeInit__FP8MobyType(struct MobyType *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L04_003D1490, 0xD9356FC6, D_L04_002CDF40, 11);
    D_L04_003D4190 = DRAW_SetMaterialTexHandle__FUii(D_L04_003D14F8, D_L04_0034618C);
}

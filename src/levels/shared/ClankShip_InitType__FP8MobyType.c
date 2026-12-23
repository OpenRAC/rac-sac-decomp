/* ClankShip_InitType__FP8MobyType -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle system of the ship's exhaust and finds the ship's
 * sounds.
 */

struct MobyType;
struct SOUND_ASSET_HANDLE;

extern int D_L04_00346094;
extern int D_L04_00289274;
extern struct SOUND_ASSET_HANDLE D_L04_003CD558[];
extern const unsigned int D_L04_002CC088[];

extern int RatchetShipExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(int texture, int layer, int colorKey, int alphaKey, int bloom, int blend);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *list, int count);

void ClankShip_InitType__FP8MobyType(struct MobyType *type)
{
    D_L04_00289274 = RatchetShipExhaust_RegisterParticleSystem__Fi10DRAW_Layer17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(D_L04_00346094, 24, 0, 1, 0, 3);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L04_003CD558, 0x6AC859CB, D_L04_002CC088, 3);
}

/* ThrowTie_InitType__FP8MobyType -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the sparks, sounds and ribbon systems of the throwing tie and notes which
 * kinds of tie target exist in the level.
 */

typedef struct MobyType MobyType;
struct SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern int D_L01_0026CB28;              /* ribbon system */
extern int D_L01_0026CB2C;              /* second ribbon system */
extern unsigned char D_L01_0026CB24;    /* the level has gadget targets */
extern unsigned char D_L01_0026CB25;    /* the level has tethers */
extern struct SOUND_ASSET_HANDLE D_L01_003B0E00;
extern const unsigned int D_L01_002AE398[];

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles,
                                                             unsigned int id,
                                                             const unsigned int *list, int count);
extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int bloom, int blend);
extern MobyType *MOBY_GetType__FUi(unsigned int id);

static __inline__ void RegisterRibbon(int *system, int layer, int texture, int bloom, int blend)
{
    *system = RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
        layer, texture, 0, 1, 1, bloom, blend);
}

void ThrowTie_InitType__FP8MobyType(MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(14);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(43);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L01_003B0E00, 0x422D8F0B, D_L01_002AE398, 6);
    RegisterRibbon(&D_L01_0026CB28, 10, g_ParticleTextureHandles[188], 0, 1);
    RegisterRibbon(&D_L01_0026CB2C, 11, g_ParticleTextureHandles[261], 1, 3);
    if (MOBY_GetType__FUi(0xB4F8DFDF)) {
        D_L01_0026CB24 = 1;
    }
    if (MOBY_GetType__FUi(0xFC740AA3)) {
        D_L01_0026CB25 = 1;
    }
}

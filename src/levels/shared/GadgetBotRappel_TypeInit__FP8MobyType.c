/* GadgetBotRappel_TypeInit__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the gadget-bot rappel sound assets for the moby type.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GlobalSound_Init__Fv.c.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern struct SOUND_ASSET_HANDLE D_L01_003ACE68;
extern const unsigned int D_L01_002AC108[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void GadgetBotRappel_TypeInit__FP8MobyType(struct MobyType *self)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L01_003ACE68, 0x66B80B74,
        D_L01_002AC108, 2);
}

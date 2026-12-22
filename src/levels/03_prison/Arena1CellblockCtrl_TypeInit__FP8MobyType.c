/* Arena1CellblockCtrl_TypeInit__FP8MobyType -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the cellblock control's sound assets with the sound loader.
 *
 * Adapted from src/levels/19_foundry/Lvl07Elevator_TypeInit__FP8MobyType.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern char D_L03_003D5AD8[];
extern const unsigned int D_L03_002D4040[];
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h,
    unsigned int id, const unsigned int *list, int count);

void Arena1CellblockCtrl_TypeInit__FP8MobyType(struct MobyType *type)
{
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii((struct SOUND_ASSET_HANDLE *)D_L03_003D5AD8,
        0x6DBE0EA3, D_L03_002D4040, 3);
}

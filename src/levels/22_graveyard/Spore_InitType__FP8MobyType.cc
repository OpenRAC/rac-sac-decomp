/* Spore_InitType__FP8MobyType -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the effects of the spores and loads their two sounds. In level 22, starts
 * tracking the skill point of the spores when it is not yet earned.
 */

struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
    SOUND_ASSET_HANDLE();
    SOUND_ASSET_HANDLE(const SOUND_ASSET_HANDLE &other);
};

struct MobyType;

enum FIRECRACKER_SortedBuiltinID {
    FIRECRACKER_BUILTIN_5 = 5,
    FIRECRACKER_BUILTIN_8 = 8
};

extern SOUND_ASSET_HANDLE D_L22_003C2B28;
extern SOUND_ASSET_HANDLE D_L22_003C2B30;
extern int G_levelId;
extern unsigned char g_skillPointTempData[];

extern void FIRECRACKER_Register(FIRECRACKER_SortedBuiltinID id);
extern SOUND_ASSET_HANDLE LOADER_FindSound(unsigned int bank, unsigned int id);
extern unsigned int GLOBAL_GetFlagBit(unsigned int flag, unsigned char bit);

extern "C" void Spore_InitType__FP8MobyType(MobyType *type)
{
    FIRECRACKER_Register(FIRECRACKER_BUILTIN_5);
    FIRECRACKER_Register(FIRECRACKER_BUILTIN_8);
    D_L22_003C2B28 = LOADER_FindSound(0x6DBE0EA3, 0x363B72B6);
    D_L22_003C2B30 = LOADER_FindSound(0x6DBE0EA3, 0xC3BC06E6);
    if (G_levelId == 22 && !GLOBAL_GetFlagBit(29, 5))
        g_skillPointTempData[0xC] = 1;
}

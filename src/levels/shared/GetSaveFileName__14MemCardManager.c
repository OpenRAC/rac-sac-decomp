/* GetSaveFileName__14MemCardManager -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the path of the save file, which is named after the folder that holds it.
 * The pointer returned by CreateFileNameWithCurrentPath is not used.
 */

typedef struct MemCardManager {
    char pad_000[0x31D];
    char baseName[0x23];            /* 0x31D: name of the save folder */
} MemCardManager;

typedef struct MemCardManagerRef {
    MemCardManager *ptr;
} MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern char D_FE_0013F938[0x40];
extern char *CreateFileNameWithCurrentPath__14MemCardManagerPCcT1Pci(const char *folder,
    const char *name, char *out, int size);

const char *GetSaveFileName__14MemCardManager(void)
{
    CreateFileNameWithCurrentPath__14MemCardManagerPCcT1Pci(
        _14MemCardManager$s_singletonInstance.ptr->baseName,
        _14MemCardManager$s_singletonInstance.ptr->baseName, D_FE_0013F938,
        sizeof(D_FE_0013F938));
    return D_FE_0013F938;
}

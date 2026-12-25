/* GetCorruptionDetectionFileName__14MemCardManager -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the path, inside the save folder, of the file that detects corrupted data.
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
extern char D_FE_0013F978[0x40];
extern const char D_FE_0011B300[];
extern char *CreateFileNameWithCurrentPath__14MemCardManagerPCcT1Pci(const char *folder,
    const char *name, char *out, int size);

const char *GetCorruptionDetectionFileName__14MemCardManager(void)
{
    CreateFileNameWithCurrentPath__14MemCardManagerPCcT1Pci(
        _14MemCardManager$s_singletonInstance.ptr->baseName,
        D_FE_0011B300, D_FE_0013F978,
        sizeof(D_FE_0013F978));
    return D_FE_0013F978;
}

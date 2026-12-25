/* GetSaveFilePath__14MemCardManager -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the absolute path of the save folder on the memory card.
 * The length returned by Snprintf is not used.
 */

typedef struct MemCardManager {
    char pad_000[0x31D];
    char baseName[0x23];            /* 0x31D: name of the save folder */
} MemCardManager;

typedef struct MemCardManagerRef {
    MemCardManager *ptr;
} MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern char D_FE_0013F918[0x20];
extern const char D_FE_0011AF70[];
extern int Snprintf__9ApeStringPciPCce(char *out, int size, const char *format, ...);

const char *GetSaveFilePath__14MemCardManager(void)
{
    Snprintf__9ApeStringPciPCce(D_FE_0013F918, sizeof(D_FE_0013F918) - 1, D_FE_0011AF70,
                                _14MemCardManager$s_singletonInstance.ptr->baseName);
    return D_FE_0013F918;
}

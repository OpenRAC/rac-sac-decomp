/* Open__7ApeFilePCcT1 -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens a file by name. Reads are served from the file cache, then from the mounted
 * archives, then through the automatic cache, and last from the device itself.
 * The returned pointer of the separator conversion is not used.
 */

typedef struct ApeFile ApeFile;

typedef struct ApeFileCacheItem {
    char name[0x100];                       /* 0x000 */
    void *data;                             /* 0x100 */
    unsigned int size;                      /* 0x104 */
} ApeFileCacheItem;

extern int printf(const char *fmt, ...);
extern int IsReadMode__7ApeFilePCc(const char *mode);
extern char *MakeDosSeparator__7ApeFilePCcPc(const char *name, char *out);
extern ApeFileCacheItem *Find__12ApeFileCachePCcPUi(const char *name, unsigned int *index);
extern int TryToAutoCache__12ApeFileCachePCc(const char *name);
extern ApeFile *Open__10ApeRamFilePvUiPCc(void *data, unsigned int size, const char *name);
extern int QueryDevice__10ApeZipFilePCcT1(const char *name, const char *mode);
extern ApeFile *Open__10ApeZipFilePCcT1(const char *name, const char *mode);
extern ApeFile *_Open__7ApeFilePCcT1(const char *name, const char *mode);
extern const char D_FE_00130248[];
extern unsigned char D_FE_0010A508;         /* set while the automatic cache is loading a file */

ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode)
{
    if (IsReadMode__7ApeFilePCc(mode)) {
        char path[0x100];
        ApeFileCacheItem *item;

        MakeDosSeparator__7ApeFilePCcPc(name, path);
        printf(D_FE_00130248, path);
        item = Find__12ApeFileCachePCcPUi(name, 0);
        if (item != 0) {
            return Open__10ApeRamFilePvUiPCc(item->data, item->size, item->name);
        }
        if (QueryDevice__10ApeZipFilePCcT1(name, mode)) {
            return Open__10ApeZipFilePCcT1(name, mode);
        }
        if (!D_FE_0010A508) {
            D_FE_0010A508 = 1;
            item = (ApeFileCacheItem *)TryToAutoCache__12ApeFileCachePCc(name);
            D_FE_0010A508 = 0;
            if (item != 0) {
                return Open__10ApeRamFilePvUiPCc(item->data, item->size, item->name);
            }
        }
    }
    return _Open__7ApeFilePCcT1(name, mode);
}

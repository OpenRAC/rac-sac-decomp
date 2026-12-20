/* TryToAutoCache__12ApeFileCachePCc -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a file into memory and registers it in the file cache when the
 * name qualifies for automatic caching. Returns the registration result,
 * or 0 when the file is not cached.
 */

extern int IsAutoCachable__12ApeFileCachePCc(const char *name);
extern void *ReadFile__7ApeFilePCcPUi(const char *name, unsigned int *size);
extern int Register__12ApeFileCachePCcPvUi(const char *name, void *data, unsigned int size);

int TryToAutoCache__12ApeFileCachePCc(const char *name)
{
    unsigned int size;
    void *data;

    if (IsAutoCachable__12ApeFileCachePCc(name) == 0) {
        return 0;
    }
    data = ReadFile__7ApeFilePCcPUi(name, &size);
    if (data == 0) {
        return 0;
    }
    return Register__12ApeFileCachePCcPvUi(name, data, size);
}

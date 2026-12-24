/* Find__12ApeFileCachePCcPUi -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the file cache's 0x108-byte entries from the last one back to the
 * first for a name (case-insensitive). Returns the matching entry, storing its
 * index through the optional pointer, or 0 when nothing matches.
 */

typedef struct ApeFileCache ApeFileCache;

struct ApeFileCache {
    char *data;                 /* 0x00: entry array */
    unsigned short count;       /* 0x04 */
};

extern ApeFileCache *getInst__12ApeFileCache(void);
extern int Strcasecmp__9ApeStringPCcT1(const char *a, const char *b);

char *Find__12ApeFileCachePCcPUi(const char *name, unsigned int *index)
{
    int i;
    int off;
    char *entry;

    i = getInst__12ApeFileCache()->count;
    i--;
    if (i == -1) {
        return 0;
    }
    off = i * 0x108;
    do {
        entry = getInst__12ApeFileCache()->data + off;
        if (Strcasecmp__9ApeStringPCcT1(entry, name) == 0) {
            if (index != 0) {
                *index = i;
            }
            return entry;
        }
        i--;
        off -= 0x108;
    } while (i != -1);
    return 0;
}

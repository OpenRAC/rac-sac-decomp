/* FindIndex__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderRCUiRi -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac-sac-decomp src/levels/shared/FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUi.c.
 *
 * Sorts the map, then binary-searches its sorted entries for the key. The
 * last probed index is stored through the result pointer; the matching index
 * is returned, or -1 when the key is absent.
 */

struct MapEntry {
    unsigned int key;           /* 0x00 */
    void *value;                /* 0x04 */
};

struct ApeBinMap {
    unsigned short count;       /* 0x00 */
    unsigned short capacity;    /* 0x02 */
    unsigned char pad_04[0x0C]; /* 0x04 */
    struct MapEntry *items;     /* 0x10 */
    int flags;                  /* 0x14 */
};

extern void Sort__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoader(struct ApeBinMap *self);

int FindIndex__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderRCUiRi(struct ApeBinMap *self, const unsigned int *key, int *result)
{
    int lower;
    int upper;
    int middle;

    Sort__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoader(self);
    lower = 0;
    upper = self->count - 1;
    middle = 0;
    while (lower <= upper) {
        unsigned int candidate;

        middle = (lower + upper) / 2;
        candidate = self->items[middle].key;
        if (*key < candidate)
            upper = middle - 1;
        else if (candidate < *key)
            lower = middle + 1;
        else {
            *result = middle;
            return middle;
        }
    }
    *result = middle;
    return -1;
}

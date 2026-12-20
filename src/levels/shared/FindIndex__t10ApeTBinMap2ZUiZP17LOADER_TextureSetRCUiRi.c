/* FindIndex__t10ApeTBinMap2ZUiZP17LOADER_TextureSetRCUiRi -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts the map, then binary-searches its sorted entries for the key,
 * storing the last probed index in *out. Returns the matching index, or -1
 * when the key is absent.
 *
 * Adapted from rac-sac-decomp src/levels/shared/FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUi.c.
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

extern void Sort__t10ApeTBinMap2ZUiZP17LOADER_TextureSet(struct ApeBinMap *self);

int FindIndex__t10ApeTBinMap2ZUiZP17LOADER_TextureSetRCUiRi(struct ApeBinMap *self, const unsigned int *key, int *out)
{
    int lower;
    int upper;
    int middle;

    Sort__t10ApeTBinMap2ZUiZP17LOADER_TextureSet(self);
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
            *out = middle;
            return middle;
        }
    }
    *out = middle;
    return -1;
}

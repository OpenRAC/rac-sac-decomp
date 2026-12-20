/* FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUi -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts the map, then binary-searches its entries for the key and returns
 * the index of the matching entry, or -1 when the key is absent.
 */

struct ApeTBinMapEntry {
    unsigned int key;  /* 0x00 */
    void *value;       /* 0x04 */
};

struct ApeTBinMap {
    unsigned short count;             /* 0x00 */
    unsigned short capacity;          /* 0x02 */
    unsigned char pad_04[0x0C];       /* 0x04 */
    struct ApeTBinMapEntry *items;    /* 0x10 */
    int flags;                        /* 0x14 */
};

extern void Sort__t10ApeTBinMap2ZUiZP19ApeAnimationLibrary(struct ApeTBinMap *self);

int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUi(struct ApeTBinMap *self, const unsigned int *key)
{
    int lower;
    int upper;
    int middle;

    Sort__t10ApeTBinMap2ZUiZP19ApeAnimationLibrary(self);
    lower = 0;
    upper = self->count - 1;
    while (lower <= upper) {
        unsigned int candidate;

        middle = (lower + upper) / 2;
        candidate = self->items[middle].key;
        if (*key < candidate)
            upper = middle - 1;
        else if (candidate < *key)
            lower = middle + 1;
        else
            return middle;
    }
    return -1;
}

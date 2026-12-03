/* FE.REL 0x0D8010, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0D8010.
 * The guarded loop compiles to 192 bytes and the retail extent is 180.
 * Reopen when the loop's original register lifetimes and exit ordering are
 * recovered.
 */

/* Find a key in the sorted map and return the last probe index. */

struct MapEntry {
    unsigned int key;
    void *value;
};

struct ApeBinMap {
    unsigned short count;
    unsigned short capacity;
    unsigned char unknown[0x0C];
    struct MapEntry *items;
    int flags;
};

extern void Sort__t10ApeTBinMap2ZUiZP11ApeLevelDef(struct ApeBinMap *self);

int FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(
    struct ApeBinMap *self, const unsigned int *key, int *position)
{
    int lower = 0;
    int upper;
    int middle = 0;

    Sort__t10ApeTBinMap2ZUiZP11ApeLevelDef(self);
    upper = self->count - 1;
    if (upper >= 0) {
        do {
            unsigned int entryKey;

            middle = (lower + upper) / 2;
            entryKey = self->items[middle].key;
            if (*key < entryKey)
                upper = middle - 1;
            else {
                lower = middle + 1;
                if (*key <= entryKey) {
                    *position = middle;
                    return middle;
                }
            }
        } while (lower <= upper);
    }
    *position = middle;
    return -1;
}

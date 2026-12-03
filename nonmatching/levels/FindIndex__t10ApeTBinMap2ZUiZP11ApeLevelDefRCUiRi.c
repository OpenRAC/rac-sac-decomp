/* FE.REL 0x0D8010, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0D8010.
 * Recover the pre-test and the loop's midpoint and exit order from a related
 * specialization.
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
    while (lower <= upper) {
        unsigned int candidate;

        middle = (lower + upper) / 2;
        candidate = self->items[middle].key;
        if (*key < candidate)
            upper = middle - 1;
        else if (candidate < *key)
            lower = middle + 1;
        else {
            *position = middle;
            return middle;
        }
    }
    *position = middle;
    return -1;
}

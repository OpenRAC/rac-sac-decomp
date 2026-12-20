/* Add__t10ApeTBinMap2ZUiZUiRCUiUi -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/Add__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderRCUiP20ApeLevelDefXMLLoader.c, the same routine.
 */

/* Add an entry and mark the sorted map dirty. */

struct MapEntry {
    unsigned int key;
    unsigned int value;
};

struct ApeBinMap {
    unsigned short count;
    unsigned short capacity;
    unsigned char unknown[0x0C];
    struct MapEntry *items;
    int flags;
};

extern void Grow__t10ApeTBinMap2ZUiZUiUs(struct ApeBinMap *self, unsigned short capacity);

void Add__t10ApeTBinMap2ZUiZUiRCUiUi(struct ApeBinMap *self, const unsigned int *key, unsigned int value)
{
    if (self->count == self->capacity)
        Grow__t10ApeTBinMap2ZUiZUiUs(self, 2 * self->capacity);
    self->items[self->count].key = *key;
    self->items[self->count].value = value;
    ++self->count;
    self->flags |= 1;
}

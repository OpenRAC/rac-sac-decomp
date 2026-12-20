/* Remove__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUi -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the entry whose key matches, shifting later entries down by one.
 */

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

extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUi(struct ApeBinMap *self,
                                                          const unsigned int *key);

void Remove__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUi(struct ApeBinMap *self,
                                                 const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUi(self, key);

    if (index < 0)
        return;
    if (self->count > 1) {
        while (index < self->count - 1) {
            self->items[index].key = self->items[index + 1].key;
            self->items[index].value = self->items[index + 1].value;
            ++index;
        }
    }
    --self->count;
}

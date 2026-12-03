/* FE.REL 0x0D8368, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0D8370.
 * Recover the unsigned-short maximum and the storage lifetime for the new
 * capacity.
 */

/* Grow storage by at least sixteen slots and retain the old entries. */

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

extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern void BucketFree__6ApeMemPvUi(void *buffer, unsigned int size);
extern void *memcpy(void *destination, const void *source, unsigned int size);

void Grow__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderUs(struct ApeBinMap *self,
                                                unsigned short requested)
{
    unsigned int oldSize = self->capacity * sizeof(struct MapEntry);
    unsigned short capacity = self->capacity + 16;
    struct MapEntry *items;

    if (capacity < requested)
        capacity = requested;
    items = BucketAlloc__6ApeMemUi(capacity * sizeof(struct MapEntry));
    if (self->items) {
        memcpy(items, self->items, oldSize);
        BucketFree__6ApeMemPvUi(self->items, oldSize);
    }
    self->items = items;
    self->capacity = capacity;
}

/* Grow__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderUs -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes room for at least newCapacity entries: the array grows by sixteen
 * entries or more, and the old ones are copied to the new block.
 */

typedef unsigned int u32;
typedef unsigned short u16;

typedef struct BinMapEntry {
    u32 key;
    void *value;
} BinMapEntry;

typedef struct BinMap {
    u16 count;                              /* 0x00 */
    u16 capacity;                           /* 0x02 */
    char pad_04[0xC];
    BinMapEntry *entries;                   /* 0x10 */
} BinMap;

extern void *BucketAlloc__6ApeMemUi(u32 size);
extern void BucketFree__6ApeMemPvUi(void *block, u32 size);
extern void *memcpy(void *dst, const void *src, u32 size);

static __inline__ void AtLeast(u16 *value, u16 minimum)
{
    *value = *value > minimum ? *value : minimum;
}

void Grow__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderUs(BinMap *self, u16 newCapacity)
{
    u32 oldSize = self->capacity * sizeof(BinMapEntry);
    BinMapEntry *entries;

    AtLeast(&newCapacity, self->capacity + 16);

    entries = BucketAlloc__6ApeMemUi(newCapacity * sizeof(BinMapEntry));
    if (self->entries != 0) {
        memcpy(entries, self->entries, oldSize);
        BucketFree__6ApeMemPvUi(self->entries, oldSize);
    }
    self->entries = entries;
    self->capacity = newCapacity;
}

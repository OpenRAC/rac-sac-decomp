/* Append__t9ApeTArray1Z16ApeFileCacheItemRC16ApeFileCacheItem -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a copy of a file cache entry at the end of the array, which doubles its
 * capacity when it is full, and returns the index of the new entry.
 */

typedef struct ApeFileCacheItem {
    char path[256];
    void *data;                     /* 0x100 */
    unsigned int size;              /* 0x104 */
} ApeFileCacheItem;

typedef struct ApeFileCacheItemArray {
    ApeFileCacheItem *items;        /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
} ApeFileCacheItemArray;

extern void Grow__12ApeArrayBaseUi(ApeFileCacheItemArray *self, unsigned int capacity);

int Append__t9ApeTArray1Z16ApeFileCacheItemRC16ApeFileCacheItem(ApeFileCacheItemArray *self,
                                                                const ApeFileCacheItem *item)
{
    if (self->count == self->capacity)
        Grow__12ApeArrayBaseUi(self, 2 * self->capacity);
    self->items[self->count] = *item;
    self->count++;
    return self->count - 1;
}

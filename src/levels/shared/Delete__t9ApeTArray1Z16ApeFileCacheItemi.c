/* Delete__t9ApeTArray1Z16ApeFileCacheItemi -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a file cache entry from the array by moving the last entry into its place.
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

void Delete__t9ApeTArray1Z16ApeFileCacheItemi(ApeFileCacheItemArray *self, int index)
{
    self->count--;
    if (index != self->count)
        self->items[index] = self->items[self->count];
}

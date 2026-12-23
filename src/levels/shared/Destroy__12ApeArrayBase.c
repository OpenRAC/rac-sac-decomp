/* Destroy__12ApeArrayBase -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the array's item block through its allocator, then empties the
 * array.
 */

typedef struct ApeVMethod {
    short delta;                /* 0x00 */
    short index;                /* 0x02 */
    void (*func)(void *self, void *items, unsigned int size); /* 0x04 */
} ApeVMethod;

typedef struct ApeAllocator {
    const ApeVMethod *vtbl;     /* 0x00 */
} ApeAllocator;

typedef struct ApeArrayBase {
    void *items;                /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    unsigned int byteSize : 30; /* 0x08 */
    unsigned int flags : 2;
    char pad_0C[4];             /* 0x0C */
    ApeAllocator *allocator;    /* 0x10 */
} ApeArrayBase;

void Destroy__12ApeArrayBase(ApeArrayBase *self)
{
    if (self->items != 0) {
        ApeAllocator *allocator = self->allocator;
        const ApeVMethod *free = &allocator->vtbl[3];

        free->func((char *)allocator + free->delta, self->items, self->byteSize);
        self->capacity = 0;
        self->count = 0;
        self->items = 0;
    }
}

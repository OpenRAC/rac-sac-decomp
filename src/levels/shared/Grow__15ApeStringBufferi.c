/* Grow__15ApeStringBufferi -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Grows a string buffer to at least the requested size: allocates a new
 * block, copies the old contents across, releases the old block and stores
 * the new block and size.
 */

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, void *pool, int align);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);
extern void *memcpy(void *dst, const void *src, unsigned int n);

typedef struct ApeStringBuffer {
    char *data;                 /* 0x00 */
    char pad_04[0x4];
    int count;                  /* 0x08 */
    char pad_0C[0x8];
    unsigned char flag;         /* 0x14 */
} ApeStringBuffer;

void Grow__15ApeStringBufferi(ApeStringBuffer *self, int newSize)
{
    char *p;

    if (self->count < newSize) {
        if (self->flag != 0)
            p = _Alloc__6ApeMemUi10ApeMemPooli(self->count, (void *)1, 0x10);
        else
            p = _Alloc__6ApeMemUi10ApeMemPooli(newSize, 0, 0x10);
        memcpy(p, self->data, self->count);
        if (self->flag == 0) {
            if (self->data != 0)
                _Free__6ApeMemPv10ApeMemPool(self->data, 0);
        } else {
            _Free__6ApeMemPv10ApeMemPool(self->data, 1);
        }
        self->data = p;
        self->count = newSize;
    }
}

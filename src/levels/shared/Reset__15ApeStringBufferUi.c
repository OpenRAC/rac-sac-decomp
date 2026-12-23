/* Reset__15ApeStringBufferUi -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the string buffer and gives it a block of the requested size, unless
 * it already has one of that size. A running total of all buffer sizes is kept.
 */

typedef struct ApeStringBuffer {
    char *data;                 /* 0x00 */
    unsigned int length;        /* 0x04 */
    unsigned int size;          /* 0x08 */
    unsigned char unk_0C;       /* 0x0C */
    char pad_0D[3];             /* 0x0D */
    unsigned int unk_10;        /* 0x10 */
    unsigned char secondPool;   /* 0x14 */
} ApeStringBuffer;

extern struct { unsigned int bytes; } _15ApeStringBuffer$s_totalStrBufferSize;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);

static __inline__ void FreeData(ApeStringBuffer *self)
{
    if (!self->secondPool) {
        _Free__6ApeMemPv10ApeMemPool(self->data, 0);
    } else {
        _Free__6ApeMemPv10ApeMemPool(self->data, 1);
    }
    self->data = 0;
}

void Reset__15ApeStringBufferUi(ApeStringBuffer *self, unsigned int bytes)
{
    if (self->data != 0) {
        if (self->size == bytes) {
            self->length = 0;
            return;
        }
        FreeData(self);
        _15ApeStringBuffer$s_totalStrBufferSize.bytes -= self->size;
    }
    self->size = bytes;
    self->length = 0;
    self->unk_10 = 0;
    if (!self->secondPool) {
        self->data = _Alloc__6ApeMemUi10ApeMemPooli(bytes, 0, 16);
    } else {
        self->data = _Alloc__6ApeMemUi10ApeMemPooli(bytes, 1, 16);
    }
    _15ApeStringBuffer$s_totalStrBufferSize.bytes += self->size;
}

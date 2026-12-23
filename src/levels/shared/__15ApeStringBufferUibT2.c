/* __15ApeStringBufferUibT2 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor: allocates the buffer's block from the pool chosen by the last
 * flag and adds its size to the running total of all buffer sizes.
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

extern unsigned int _15ApeStringBuffer$s_totalStrBufferSize;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

ApeStringBuffer *__15ApeStringBufferUibT2(ApeStringBuffer *self, unsigned int size, int flag, int secondPool)
{
    self->unk_0C = flag;
    self->data = 0;
    self->length = 0;
    self->size = size;
    self->unk_10 = 0;
    self->secondPool = secondPool;
    if (!secondPool) {
        self->data = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    } else {
        self->data = _Alloc__6ApeMemUi10ApeMemPooli(size, 1, 16);
    }
    _15ApeStringBuffer$s_totalStrBufferSize += self->size;
    return self;
}

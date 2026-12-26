/* AllocateString__15ApeStringBufferi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a number of characters from the buffer. A full buffer grows to twice
 * its size when it is allowed to; otherwise it warns and returns 0.
 */

typedef struct ApeStringBuffer {
    char *data;                             /* 0x00 */
    int used;                               /* 0x04 */
    int size;                               /* 0x08 */
    unsigned char canGrow;                  /* 0x0C */
    int count;                              /* 0x10 */
} ApeStringBuffer;

extern const char D_FE_00130018[];
extern void Warn__6ApeLogPCce(const char *format, ...);
extern void Grow__15ApeStringBufferi(ApeStringBuffer *self, int size);

char *AllocateString__15ApeStringBufferi(ApeStringBuffer *self, int length)
{
    char *result;

    if (self->used + length >= self->size - 1) {
        if (!self->canGrow) {
            Warn__6ApeLogPCce(D_FE_00130018);
            return 0;
        }
        Grow__15ApeStringBufferi(self, self->size * 2);
    }
    result = self->data + self->used;
    self->used += length;
    self->count++;
    return result;
}

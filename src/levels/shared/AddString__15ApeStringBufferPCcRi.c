/* AddString__15ApeStringBufferPCcRi -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a string and its terminator to the buffer, growing the buffer
 * when that is allowed. Reports the offset of the string and returns its
 * address, or null when the buffer is full.
 */

typedef struct ApeStringBuffer {
    char *data;                 /* 0x00 */
    int used;                   /* 0x04 */
    int capacity;               /* 0x08 */
    unsigned char canGrow;      /* 0x0C */
    char pad_0D[0x3];
    int stringCount;            /* 0x10 */
    unsigned char field_14;     /* 0x14 */
} ApeStringBuffer;

extern void Grow__15ApeStringBufferi(ApeStringBuffer *self, int newSize);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern const char D_FE_00130018[];

char *AddString__15ApeStringBufferPCcRi(ApeStringBuffer *self, const char *str, int *offset)
{
    *offset = self->used;
    while (*str != 0 && (self->used < self->capacity - 1 || (self->canGrow && (Grow__15ApeStringBufferi(self, self->capacity * 2), 1)))) {
        self->data[self->used] = *str++;
        self->used++;
    }
    if (self->used < self->capacity) {
        self->data[self->used] = 0;
        self->used++;
        self->stringCount++;
        return &self->data[*offset];
    }
    self->data[self->capacity - 1] = 0;
    Warn__6ApeLogPCce(D_FE_00130018);
    return 0;
}

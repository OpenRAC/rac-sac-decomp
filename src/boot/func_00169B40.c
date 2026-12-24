/* func_00169B40 -- 136 bytes.
 *
 * A function of the boot executable at 0x00169B40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads from a block of memory at the current position. A request that goes
 * past the end is shortened and gives the result 22, otherwise the result is
 * 0. Stores the number of bytes copied and advances the position.
 */

typedef struct Object {
    char pad_000[0x18];
    unsigned int length;        /* 0x018 */
    char pad_01C[0x180];
    unsigned int position;      /* 0x19C */
    char *memory;               /* 0x1A0 */
} Object;

extern void *func_00184704(void *destination, const void *source, unsigned int size);

int func_00169B40(Object *self, void *buffer, unsigned int size, unsigned int *bytesRead)
{
    int result = 0;

    if (self->position + size > self->length) {
        size = self->length - self->position;
        result = 22;
    }
    func_00184704(buffer, self->memory + self->position, size);
    *bytesRead = size;
    self->position += size;
    return result;
}

/* func_00169CC8 -- 56 bytes.
 *
 * A function of the boot executable at 0x00169CC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Advances the position of the object. A step that goes past the limit is
 * shortened and gives the result 37, otherwise the result is 0. Stores the
 * size of the step. The second argument is not used.
 */

typedef struct Object {
    char pad_000[0x10];
    unsigned int limit;         /* 0x010 */
    char pad_014[0x188];
    unsigned int position;      /* 0x19C */
} Object;

int func_00169CC8(Object *self, void *buffer, unsigned int size, unsigned int *bytesDone)
{
    int result = 0;

    if (self->position + size > self->limit) {
        size = self->limit - self->position;
        result = 37;
    }
    *bytesDone = size;
    self->position += size;
    return result;
}

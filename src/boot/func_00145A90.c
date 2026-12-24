/* func_00145A90 -- 100 bytes.
 *
 * A function of the boot executable at 0x00145A90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the handle with func_00148778 and returns its result if it is not 0.
 * Otherwise writes to *enabled whether the bit with the given number is set
 * in the 16-bit mask at offset 0x24, as 1 or 0, and returns 0.
 */

typedef struct {
    char pad_00[0x24];
    unsigned short mask; /* 0x24 */
} Object;

extern int func_00148778(Object *handle, Object **out);

int func_00145A90(Object *handle, int bit, int *enabled)
{
    Object *object;
    int result = func_00148778(handle, &object);

    if (result != 0) return result;
    if (object->mask & (1 << bit)) *enabled = 1;
    else *enabled = 0;
    return 0;
}

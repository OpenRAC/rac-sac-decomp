/* func_001459C0 -- 84 bytes.
 *
 * A function of the boot executable at 0x001459C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the handle with func_00148778 and returns its result if it is not 0.
 * Otherwise writes to *enabled whether the bit 0x4 of the flags at offset
 * 0x104 is set, as 1 or 0, and returns 0.
 */

typedef struct {
    char pad_000[0x104];
    unsigned int flags; /* 0x104 */
} Object;

extern int func_00148778(Object *handle, Object **out);

int func_001459C0(Object *handle, int *enabled)
{
    Object *object;
    int result = func_00148778(handle, &object);

    if (result != 0) return result;
    if (object->flags & 0x4) *enabled = 1;
    else *enabled = 0;
    return 0;
}

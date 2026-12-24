/* func_001489A8 -- 56 bytes.
 *
 * A function of the boot executable at 0x001489A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns 78 when the word at offset 0x10 is zero, otherwise the result of
 * func_001489E0 with the arguments and the constants 1 and 0.
 */

typedef struct Object {
    char pad_00[0x10];
    void *field_10; /* 0x10 */
} Object;

extern int func_001489E0(Object *self, int arg1, int arg2, int arg3, int arg4);

int func_001489A8(Object *self, int arg1, int arg2)
{
    if (!self->field_10) return 78;
    return func_001489E0(self, arg1, 1, 0, arg2);
}

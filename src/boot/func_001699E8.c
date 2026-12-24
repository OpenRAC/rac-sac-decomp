/* func_001699E8 -- 28 bytes.
 *
 * A function of the boot executable at 0x001699E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00149D40 with the handle of the object and returns the result.
 * That function always returns 0 and does not use the handle.
 */

typedef struct Object {
    char pad_00[0x19C];
    void *handle;               /* 0x19C */
} Object;

extern int func_00149D40(void *handle);

int func_001699E8(Object *self)
{
    return func_00149D40(self->handle);
}

/* func_001699C8 -- 28 bytes.
 *
 * A function of the boot executable at 0x001699C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00149D48 with the handle of the object and the position given, and
 * returns the result.
 */

typedef struct Object {
    char pad_00[0x19C];
    void *handle;               /* 0x19C */
} Object;

extern int func_00149D48(void *handle, unsigned int position);

int func_001699C8(Object *self, unsigned int position)
{
    return func_00149D48(self->handle, position);
}

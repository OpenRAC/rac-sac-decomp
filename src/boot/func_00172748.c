/* func_00172748 -- 40 bytes.
 *
 * A function of the boot executable at 0x00172748; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls the method at +0x60 of the object's method table and returns its
 * result.
 */

struct Methods {
    char pad_00[0x60];
    short delta_60;             /* 0x60 */
    short index_62;
    int (*method_64)(void *self);
};

struct Object {
    char pad_00[0x4C];
    struct Methods *methods;    /* 0x4C */
};

int func_00172748(struct Object *self)
{
    return self->methods->method_64((char *)self + self->methods->delta_60);
}

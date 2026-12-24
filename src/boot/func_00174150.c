/* func_00174150 -- 52 bytes.
 *
 * A function of the boot executable at 0x00174150; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs an object: constructs its base part with func_001726D0, sets its
 * method table to the one at D_00203020 and returns it.
 */

struct Object {
    char pad_00[0x4C];
    const void *vtable;             /* 0x4C */
};

extern const char D_00203020[];
extern struct Object *func_001726D0(struct Object *self);

struct Object *func_00174150(struct Object *self)
{
    func_001726D0(self);
    self->vtable = D_00203020;
    return self;
}

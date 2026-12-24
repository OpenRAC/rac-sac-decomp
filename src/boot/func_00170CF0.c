/* func_00170CF0 -- 52 bytes.
 *
 * A function of the boot executable at 0x00170CF0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares an object with func_001726D0, puts the address of a table in its
 * field 0x4C and returns it.
 */

struct Object {
    char pad_00[0x4C];
    const void *table;                  /* 0x4C */
};

extern const char D_00202AE8[];
extern struct Object *func_001726D0(struct Object *object);

struct Object *func_00170CF0(struct Object *self)
{
    func_001726D0(self);
    self->table = D_00202AE8;
    return self;
}

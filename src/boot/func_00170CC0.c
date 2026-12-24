/* func_00170CC0 -- 48 bytes.
 *
 * A function of the boot executable at 0x00170CC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Puts the address of a table in field 0x4C of the object, then calls
 * func_00115858 with the object if the flag is odd.
 */

struct Object {
    char pad_00[0x4C];
    const void *table;                  /* 0x4C */
};

extern const char D_00202E70[];
extern void func_00115858(void *object);

void func_00170CC0(struct Object *self, int flags)
{
    self->table = D_00202E70;
    if (flags & 1)
        func_00115858(self);
}

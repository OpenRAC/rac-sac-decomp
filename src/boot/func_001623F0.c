/* func_001623F0 -- 48 bytes.
 *
 * A function of the boot executable at 0x001623F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Destructor: sets the object's virtual table and, when bit 0 of the second
 * argument is set, passes the object to func_00115858.
 */

typedef struct Object {
    char pad_00[0x4C];
    const void *vtable;     /* 0x4C */
} Object;

extern const char D_00202E70[];
extern void func_00115858(void *memory);

void func_001623F0(Object *self, int flags)
{
    self->vtable = D_00202E70;
    if (flags & 1) func_00115858(self);
}

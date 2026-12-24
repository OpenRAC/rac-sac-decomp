/* func_0016F268 -- 64 bytes.
 *
 * A function of the boot executable at 0x0016F268; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs an object: runs the base constructor func_0014E898, installs the
 * virtual table D_002026E8, sets the field at 0xE8 to 1 and clears the number
 * of parts. Returns the object.
 */

typedef struct Object {
    char pad_000[0xA4];
    int count;              /* 0x0A4 */
    char pad_0A8[0x40];
    int unk_E8;             /* 0x0E8 */
    char pad_0EC[0x44];
    void *vtable;           /* 0x130 */
} Object;

extern char D_002026E8[];
extern Object *func_0014E898(Object *self);

Object *func_0016F268(Object *self)
{
    func_0014E898(self);
    self->vtable = D_002026E8;
    self->unk_E8 = 1;
    self->count = 0;
    return self;
}

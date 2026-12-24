/* func_001697D0 -- 60 bytes.
 *
 * A function of the boot executable at 0x001697D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs an object on top of func_001690A0: sets the type 5 and its own
 * virtual table. Returns the object.
 */

typedef struct Object {
    char pad_00[0x24];
    int type;                   /* 0x024 */
    char pad_28[0x16C];
    const void *table;          /* 0x194 */
} Object;

extern const char D_00201EF8[];

extern Object *func_001690A0(Object *self);

Object *func_001697D0(Object *self)
{
    func_001690A0(self);
    self->table = D_00201EF8;
    self->type = 5;
    return self;
}

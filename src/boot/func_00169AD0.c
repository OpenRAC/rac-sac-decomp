/* func_00169AD0 -- 60 bytes.
 *
 * A function of the boot executable at 0x00169AD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructor: runs the base constructor func_001690A0, sets the word at
 * 0x24 to 1, installs the function table and returns the object.
 */

typedef struct Object {
    char pad_000[0x24];
    int unk_24;                 /* 0x024 */
    char pad_028[0x16C];
    const void *functions;      /* 0x194 */
} Object;

extern const char D_00201F80[];
extern Object *func_001690A0(Object *self);

Object *func_00169AD0(Object *self)
{
    func_001690A0(self);
    self->functions = D_00201F80;
    self->unk_24 = 1;
    return self;
}

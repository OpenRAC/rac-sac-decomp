/* func_00169DE8 -- 80 bytes.
 *
 * A function of the boot executable at 0x00169DE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructor: runs the base constructor func_001690A0, installs the
 * function table, clears the four callbacks, the two words behind them and
 * the word at 0x24, and returns the object.
 */

typedef struct Object {
    char pad_000[0x24];
    int unk_24;                 /* 0x024 */
    char pad_028[0x16C];
    const void *functions;      /* 0x194 */
    int unk_198;                /* 0x198 */
    void *open;                 /* 0x19C */
    void *close;                /* 0x1A0 */
    void *read;                 /* 0x1A4 */
    void *seek;                 /* 0x1A8 */
    void *handle;               /* 0x1AC */
    void *userData;             /* 0x1B0 */
} Object;

extern const char D_00202090[];
extern Object *func_001690A0(Object *self);

Object *func_00169DE8(Object *self)
{
    func_001690A0(self);
    self->functions = D_00202090;
    self->handle = 0;
    self->userData = 0;
    self->open = 0;
    self->close = 0;
    self->read = 0;
    self->seek = 0;
    self->unk_24 = 0;
    return self;
}

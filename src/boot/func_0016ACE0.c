/* func_0016ACE0 -- 72 bytes.
 *
 * A function of the boot executable at 0x0016ACE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructor: runs the base constructor func_00174C28, installs the
 * function table, clears the block of 164 bytes at 0x54 and the word at
 * 0xFC, and returns the object.
 */

typedef struct Object {
    char pad_00[0x18];
    const void *functions;      /* 0x18 */
    char pad_1C[0x38];
    int unk_54[41];             /* 0x54 */
    int unk_F8;                 /* 0xF8 */
    void *unk_FC;               /* 0xFC */
} Object;

extern const char D_00202188[];
extern Object *func_00174C28(Object *self);
extern void *func_001848AC(void *destination, int value, unsigned int size);

Object *func_0016ACE0(Object *self)
{
    func_00174C28(self);
    self->functions = D_00202188;
    func_001848AC(self->unk_54, 0, sizeof(self->unk_54));
    self->unk_FC = 0;
    return self;
}

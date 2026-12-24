/* func_001690A0 -- 72 bytes.
 *
 * A function of the boot executable at 0x001690A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs an object: calls func_0013DA78 on it, sets its virtual table and
 * calls func_001690E8 with 0 and the value of D_001B804C. Returns the object.
 */

typedef struct Object {
    char pad_00[0x194];
    const void *table;          /* 0x194 */
} Object;

extern int D_001B804C;
extern const char D_00201E68[];

extern void func_0013DA78(void *self);
extern int func_001690E8(Object *self, int value, int blockSize);

Object *func_001690A0(Object *self)
{
    int blockSize;

    func_0013DA78(self);
    blockSize = D_001B804C;
    self->table = D_00201E68;
    func_001690E8(self, 0, blockSize);
    return self;
}

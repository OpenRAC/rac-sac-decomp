/* func_0014A518 -- 72 bytes.
 *
 * A function of the boot executable at 0x0014A518; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs an object: calls func_0013DA78 and func_00145588 on it, sets
 * its table at offset 0x18 and copies the global word D_001B7E50 to offset
 * 0x14. Returns the object.
 */

typedef struct {
    char pad_00[0x14];
    void *field_14;         /* 0x14 */
    const void *table;      /* 0x18 */
} Object;

extern void *D_001B7E50;
extern const int D_00200F40[];

extern void func_0013DA78(void *self);
extern void func_00145588(void *self);

Object *func_0014A518(Object *self)
{
    func_0013DA78(self);
    func_00145588(self);
    self->table = D_00200F40;
    self->field_14 = D_001B7E50;
    return self;
}

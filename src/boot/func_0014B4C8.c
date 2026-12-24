/* func_0014B4C8 -- 48 bytes.
 *
 * A function of the boot executable at 0x0014B4C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Destroys an object: sets its table at offset 0x254 and, when bit 0 of
 * the second argument is set, releases the memory with func_00115858.
 */

typedef struct {
    char pad_000[0x254];
    const void *table;      /* 0x254 */
} Object;

extern const int D_002010C0[];

extern void func_00115858(void *memory);

void func_0014B4C8(Object *self, int flags)
{
    self->table = D_002010C0;
    if (flags & 1) func_00115858(self);
}

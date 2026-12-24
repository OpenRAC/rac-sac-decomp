/* func_0013E850 -- 148 bytes.
 *
 * A function of the boot executable at 0x0013E850; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the memory of an object to a table of totals: the object itself, its
 * name with the final zero, the head of its list of children and one more
 * block, the last three only when present. Always returns 0.
 */

typedef struct Object {
    char pad_00[0x18];
    void *unk_18;       /* 0x18 */
    char pad_1C[8];
    void *children;     /* 0x24 */
    char pad_28[0x10];
    const char *name;   /* 0x38 */
} Object;

extern void func_001494C8(int *totals, int kind, int size);
extern int func_001532B0(const char *text); /* length of a string */

int func_0013E850(Object *self, int *totals)
{
    func_001494C8(totals, 6, 104);
    if (self->name) func_001494C8(totals, 1, func_001532B0(self->name) + 1);
    if (self->children) func_001494C8(totals, 6, 104);
    if (self->unk_18) func_001494C8(totals, 14, 288);
    return 0;
}

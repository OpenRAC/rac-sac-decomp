/* func_0015CD90 -- 48 bytes.
 *
 * A function of the boot executable at 0x0015CD90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Destructor of the thread object: sets the object's virtual table and, when
 * bit 0 of the second argument is set, passes the object to func_00115858.
 */

typedef struct Thread {
    char pad_000[0x124];
    const void *vtable;     /* 0x124 */
} Thread;

extern const char D_002017C0[];
extern void func_00115858(void *memory);

void func_0015CD90(Thread *self, int flags)
{
    self->vtable = D_002017C0;
    if (flags & 1) func_00115858(self);
}

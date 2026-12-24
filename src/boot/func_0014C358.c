/* func_0014C358 -- 348 bytes.
 *
 * A function of the boot executable at 0x0014C358; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Collects the memory figures of the object: clears the counting marks with a
 * first virtual call, counts with a second one, then copies the table and
 * computes the total when they are asked for. Returns the first error or 0.
 */

typedef struct {
    short delta;
    short index;
    int (*func)();
} VirtualEntry;

typedef struct {
    int values[48];
} Usage; /* 0xC0 bytes */

typedef struct {
    char pad_000[0x254];
    VirtualEntry *vtable; /* 0x254 */
} Group;

extern Usage *func_00149470(Usage *usage);
extern int func_00149528(Usage *usage, unsigned int mask, unsigned int event_mask);

int func_0014C358(Group *self, unsigned int mask, unsigned int event_mask,
    unsigned int *total, Usage *details)
{
    Usage usage;
    int result;

    if (total)
        *total = 0;
    func_00149470(&usage);
    result = self->vtable[2].func((char *)self + self->vtable[2].delta, 0);
    if (result)
        return result;
    result = self->vtable[2].func((char *)self + self->vtable[2].delta, &usage);
    if (result)
        return result;
    if (details)
        *details = usage;
    if (total)
        *total = func_00149528(&usage, mask, event_mask);
    return 0;
}

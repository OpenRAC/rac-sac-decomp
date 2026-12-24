/* func_00149140 -- 348 bytes.
 *
 * A function of the boot executable at 0x00149140; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Collects the memory use of an object in a table of 48 words. The virtual
 * function is called without a table first and then with the table. The table is
 * copied to details if there is a place for it, and the sum of the entries that
 * the two masks select is stored in total. Returns the first error, or 0.
 */

typedef struct Usage {
    int count[48];
} Usage;

typedef struct Method {
    short delta;
    short index;
    int (*function)(void *self, Usage *usage);
} Method;

typedef struct Object {
    char pad_00[80];
    Method *methods;        /* 0x50 */
} Object;

extern Usage *func_00149470(Usage *usage);
extern int func_00149528(Usage *usage, unsigned int mask, unsigned int event_mask);

static __inline__ int CollectUsage(Object *self, Usage *usage)
{
    return self->methods[2].function((char *)self + self->methods[2].delta, usage);
}

int func_00149140(Object *self, unsigned int mask, unsigned int event_mask, int *total, Usage *details)
{
    Usage usage;
    int result;

    if (total) *total = 0;
    func_00149470(&usage);
    result = CollectUsage(self, 0);
    if (result) return result;
    result = CollectUsage(self, &usage);
    if (result) return result;
    if (details) *details = usage;
    if (total) *total = func_00149528(&usage, mask, event_mask);
    return 0;
}

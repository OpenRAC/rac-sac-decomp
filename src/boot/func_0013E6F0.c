/* func_0013E6F0 -- 348 bytes.
 *
 * A function of the boot executable at 0x0013E6F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds up the memory a group uses: calls its third method once without and
 * once with a table to fill in. Gives a copy of the table and the sum
 * func_00149528 finds for the two masks, each where there is a place for it.
 * Returns the error code of the method, otherwise 0.
 */

typedef struct Usage {
    int words[48];
} Usage;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, Usage *usage);
} Method;
typedef struct Group {
    char pad_00[0x64];
    Method *methods;
} Group;
extern void *func_00149470(Usage *usage);
extern int func_00149528(Usage *usage, unsigned int bits, unsigned int eventBits);

int func_0013E6F0(Group *self, unsigned int bits, unsigned int eventBits, int *total, Usage *details)
{
    Usage usage;
    int result;
    if (total) *total = 0;
    func_00149470(&usage);
    result = self->methods[2].call((char *)self + self->methods[2].delta, 0);
    if (result) return result;
    result = self->methods[2].call((char *)self + self->methods[2].delta, &usage);
    if (result) return result;
    if (details) *details = usage;
    if (total) *total = func_00149528(&usage, bits, eventBits);
    return 0;
}

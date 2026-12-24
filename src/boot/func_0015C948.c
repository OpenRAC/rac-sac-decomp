/* func_0015C948 -- 372 bytes.
 *
 * A function of the boot executable at 0x0015C948; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Collects the memory use of the object in a local record of 48 words:
 * func_0015AED8 is called once without a record, which goes with clearing
 * the mark at offset 0x0C, and once with the record, after which the mark is
 * set. Copies the record through details and stores the sum that
 * func_00149528 forms for the two masks through total. Both destinations may
 * be null. Returns 0 or the error of func_0015AED8.
 */

typedef struct MemoryUse {
    int values[48];
} MemoryUse;

typedef struct System {
    char pad_00[0x0C];
    int marked;
} System;

extern MemoryUse *func_00149470(MemoryUse *self);
extern int func_0015AED8(System *self, MemoryUse *use);
extern int func_00149528(MemoryUse *self, unsigned int first, unsigned int second);

static __inline__ int GetMemoryUse(System *self, MemoryUse *use)
{
    int result;

    if (use) {
        if (!self->marked) {
            result = func_0015AED8(self, use);
            if (result) return result;
            self->marked = 1;
        }
    } else {
        result = func_0015AED8(self, 0);
        if (result) return result;
        self->marked = 0;
    }
    return 0;
}

int func_0015C948(System *self, unsigned int first, unsigned int second, int *total, MemoryUse *details)
{
    MemoryUse use;
    int result;

    if (total) *total = 0;
    func_00149470(&use);
    result = GetMemoryUse(self, 0);
    if (result) return result;
    result = GetMemoryUse(self, &use);
    if (result) return result;
    if (details) *details = use;
    if (total) *total = func_00149528(&use, first, second);
    return 0;
}

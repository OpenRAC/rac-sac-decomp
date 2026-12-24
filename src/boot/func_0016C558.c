/* func_0016C558 -- 340 bytes.
 *
 * A function of the boot executable at 0x0016C558; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes down the object: for each of its three lists it asks for the count,
 * then fetches the first entry and removes it with func_0016C6B0 that many
 * times. At the end the object itself is given back to the pool. Returns the
 * first error, or 0.
 */

typedef struct {
    int unk_00;        /* 0x0 */
    void *pool;        /* 0x4 */
} GlobalState;

extern GlobalState *D_001B7E50;
extern const char D_00202428[];

extern int func_0016D6F0(void *self, int *count);
extern int func_0016D738(void *self, int *count);
extern int func_0016D780(void *self, int *count);
extern int func_0016D7C8(void *self, int index, unsigned int *id);
extern int func_0016D828(void *self, int index, unsigned int *id);
extern int func_0016D888(void *self, int index, unsigned int *id);
extern int func_0016C6B0(void *self, unsigned int id);
extern void func_00138FD8(void *pool, void *block, const char *file, int line,
                          unsigned int type);

int func_0016C558(void *self)
{
    int count;
    unsigned int first, second, third;
    int i;
    int result;

    result = func_0016D6F0(self, &count);
    if (result)
        return result;
    for (i = 0; i < count; i++) {
        func_0016D7C8(self, 0, &first);
        result = func_0016C6B0(self, first);
        if (result)
            return result;
    }

    result = func_0016D738(self, &count);
    if (result)
        return result;
    for (i = 0; i < count; i++) {
        func_0016D828(self, 0, &second);
        result = func_0016C6B0(self, second);
        if (result)
            return result;
    }

    result = func_0016D780(self, &count);
    if (result)
        return result;
    for (i = 0; i < count; i++) {
        func_0016D888(self, 0, &third);
        result = func_0016C6B0(self, third);
        if (result)
            return result;
    }

    func_00138FD8(D_001B7E50->pool, self, D_00202428, 153, 0);
    return 0;
}

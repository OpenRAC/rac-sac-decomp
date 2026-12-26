/* func_FE_00F3F0 -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts the 12-byte entry table that sits in the same object, then calls
 * the handler stored in each entry with the object pointer and the entry argument.
 */

extern char D_FE_00140E70[];
extern char func_FE_00F3C8[];
extern void qsort(void *base, unsigned int nmemb, unsigned int size, void *compar);

void func_FE_00F3F0(void)
{
    char *base = D_FE_00140E70;
    char *self = base - 0x1C0;
    char *p;
    char *end;

    qsort(base, *(int *)(self + 0x7C0), 12, func_FE_00F3C8);

    p = base;
    end = p + *(int *)(self + 0x7C0) * 12;
    for (; p != end; p += 12) {
        void (*handler)(void *, int) = *(void (**)(void *, int))p;
        handler(self, *(int *)(p + 8));
    }
}

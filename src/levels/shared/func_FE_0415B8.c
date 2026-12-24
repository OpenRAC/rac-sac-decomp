/* func_FE_0415B8 -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Duplicates a string into a fresh allocation and stores the pointer.
 *
 * The parameter context is ignored.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/SHARED/Config/config/LEVEL_01_118BD0.c.
 */

extern unsigned int strlen(const char *s);
extern void *memcpy(void *d, const void *s, unsigned int n);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

int func_FE_0415B8(const char *src, void **out, int context) {
    unsigned int n;
    void *p;

    n = strlen(src) + 1;
    p = n ? _Alloc__6ApeMemUi10ApeMemPooli(n, 0, 16) : 0;
    if (p == 0) {
        return 0;
    }
    memcpy(p, src, n);
    *out = p;
    return 1;
}

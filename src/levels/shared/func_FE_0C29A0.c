/* func_FE_0C29A0 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a 32-entry table of 64-bit results, each computed by the module
 * helper from the context pointer and the matching 64-bit input entry.
 */

extern unsigned long long func_FE_0C2968(void *ctx, unsigned long long value);

void func_FE_0C29A0(unsigned long long *dst, unsigned long long *src)
{
    unsigned long long *p = src;
    int i = 31;

    do {
        unsigned long long v = *p++;

        *dst++ = func_FE_0C2968(src, v);
    } while (--i >= 0);
}

/* func_00121EB0 -- 180 bytes.
 *
 * A function of the boot executable at 0x00121EB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates a block aligned to 64 bytes through the installed hook, or through
 * the default allocator when there is no hook or it returns 0. A hook result
 * of -1 makes the call fail. The two bytes before the block hold the kind of
 * allocator and the distance to the raw block. For a hook block the word eight
 * bytes before it holds the matching release function. Returns 0 on failure or
 * for a size of 0 or -1.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/radmalloc.c.
 */

extern void *(*D_001B67D4)(unsigned int n);
extern unsigned int D_001B67D8;
extern void *func_001877D8(unsigned int n);

void *func_00121EB0(unsigned int numbytes)
{
    unsigned int size;
    unsigned char *ptr;
    unsigned int off;
    int type;

    if (numbytes == 0 || numbytes == 0xFFFFFFFF)
        return 0;
    size = numbytes + 0x47;
    if (D_001B67D4 != 0) {
        ptr = D_001B67D4(size);
        if (ptr != 0) {
            if ((int)ptr == -1)
                return 0;
            type = 3;
            goto done;
        }
    }
    ptr = func_001877D8(size);
    if (ptr == 0)
        return 0;
    type = 0;
done:
    off = (((unsigned int)ptr + 0x47) & 0xC0) - (unsigned int)ptr;
    off &= 0xFF;
    ptr += off;
    ptr[-1] = off;
    ptr[-2] = type;
    if (type == 3)
        ((unsigned int *)ptr)[-2] = D_001B67D8;
    return ptr;
}

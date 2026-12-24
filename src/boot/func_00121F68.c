/* func_00121F68 -- 76 bytes.
 *
 * A function of the boot executable at 0x00121F68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Frees a block of the aligned allocator. The byte before the block gives the
 * distance to the raw block, and the byte before that the kind of allocator.
 * Kind 3 is released through the function stored eight bytes before the block,
 * any other kind through the default free routine.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/radfree.c.
 */

extern void func_00187828(void *);

void func_00121F68(void *p)
{
    unsigned char *b;

    if (p == 0)
        return;
    b = p;
    if (b[-2] == 3)
        ((void (**)(void *))b)[-2](b - b[-1]);
    else
        func_00187828(b - b[-1]);
}

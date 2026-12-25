/* func_0019A660 -- 52 bytes.
 *
 * A function of the boot executable at 0x0019A660; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the handler address of a system call. Copies the entry out of the
 * table of the kernel, whose address is in D_001D01C8.
 */

extern unsigned int *D_001D01C8;            /* the system call table */
extern int func_0019A5C8(void *destination, const void *source, unsigned int size);

unsigned int func_0019A660(int number)
{
    unsigned int handler;

    func_0019A5C8(&handler, D_001D01C8 + number, 4);
    return handler;
}

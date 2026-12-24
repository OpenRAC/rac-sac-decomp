/* func_0019A698 -- 252 bytes.
 *
 * A function of the boot executable at 0x0019A698; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the address of the system call table of the kernel and stores it in
 * D_001D01C8. Installs two system calls of its own, searches the kernel memory
 * for both handler addresses and repeats the search until both positions give
 * the same table start.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED8C30.c.
 */

struct KernelTableEntry {
    int slot;
    void *handler;
};

extern struct KernelTableEntry D_001D01D0[2];
extern unsigned int *D_001D01C8;            /* the system call table */
extern void func_0019A798(int slot, void *handler);
extern unsigned int *func_0019A650(void *start, void *end, void *value);
extern int func_0019A5D8();
extern unsigned int *func_0019A610();

void func_0019A698(void)
{
    unsigned int *find_slot;
    unsigned int *copy_slot;

    func_0019A798(D_001D01D0[0].slot, D_001D01D0[0].handler);
    func_0019A798(D_001D01D0[1].slot, D_001D01D0[1].handler);
    find_slot = func_0019A650((void *)0x80000000, (void *)0x80080000, func_0019A610);
    copy_slot = func_0019A650((void *)0x80000000, (void *)0x80080000, func_0019A5D8);
    while (find_slot - 0x83 != copy_slot - 0x5A) {
        if (find_slot - 0x83 < copy_slot - 0x5A)
            find_slot = func_0019A650(find_slot + 1, (void *)0x80080000, func_0019A610);
        else
            copy_slot = func_0019A650(copy_slot + 1, (void *)0x80080000, func_0019A5D8);
    }
    D_001D01C8 = find_slot - 0x83;
}

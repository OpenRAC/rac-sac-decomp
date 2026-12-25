/* func_0019CA18 -- 132 bytes.
 *
 * A function of the boot executable at 0x0019CA18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the debug handler of one exception, 1 to 13, and returns the one
 * that was set before, or -1 for any other number. The common entry point
 * func_0019D140 is installed with one system call for the exceptions 1 to 3
 * and with another for the rest. The second range check tests the lower
 * bound again, as the retail code does. The results of the system calls are
 * not used.
 */

extern void *D_001D14C0[];
extern void func_0019D140(void);
extern void *func_00190A10(int cause, void (*handler)(void));
extern void *func_00190A20(int cause, void (*handler)(void));

void *func_0019CA18(int cause, void *handler) {
    void *previous;

    if (cause < 1 || cause > 13) {
        return (void *)0xFFFFFFFF;
    }
    previous = D_001D14C0[cause];
    D_001D14C0[cause] = handler;
    if (cause >= 1 && cause <= 3) {
        func_00190A10(cause, func_0019D140);
    } else {
        func_00190A20(cause, func_0019D140);
    }
    return previous;
}

/* func_0019C9B8 -- 96 bytes.
 *
 * A function of the boot executable at 0x0019C9B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Remembers the handler it is given, installs the common entry point
 * func_0019CF00 for the exceptions 1, 2 and 3, and returns the handler.
 * The results of the three calls are not used.
 */

extern void *D_001D14B8;
extern void func_0019CF00(void);
extern void *func_00190A10(int cause, void (*handler)(void));

void *func_0019C9B8(void *handler) {
    D_001D14B8 = handler;
    func_00190A10(1, func_0019CF00);
    func_00190A10(2, func_0019CF00);
    func_00190A10(3, func_0019CF00);
    return handler;
}

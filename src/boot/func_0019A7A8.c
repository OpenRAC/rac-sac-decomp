/* func_0019A7A8 -- 84 bytes.
 *
 * A function of the boot executable at 0x0019A7A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Prepares the kernel services of the program: the system call table, alarms,
 * hardware timer 2 with the system clock, threads, program execution, the
 * address translation and the reboot notice of the I/O processor.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/_InitSys.c.
 */

extern void func_0019A558(void);
extern void func_0019A698(void);
extern void func_0019AC88(void);
extern int func_0019AE00(int clock);
extern int func_0019B040(void);
extern int func_00191B38(void);
extern void func_0019A8D0(void);
extern void func_0019CB08(void);
extern void func_0019C520(void);

void func_0019A7A8(void)
{
    func_0019A558();
    func_0019A698();
    func_0019AC88();
    func_0019AE00(2);
    func_0019B040();
    func_00191B38();
    func_0019A8D0();
    func_0019CB08();
    func_0019C520();
}

/* func_001831B0 -- 120 bytes.
 *
 * A function of the boot executable at 0x001831B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Registers the handler for command 0x80000012 with interrupts disabled, then
 * sets D_001CDA88. Always returns 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC2800.c.
 */

extern int D_001CDA64;
extern int D_001CDA88;
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_00183158(void *packet, void *arg);
extern void func_00193DF8(unsigned int id, void *handler, void *data);

int func_001831B0(void)
{
    int interrupts_enabled;

    D_001CDA64 = 1;
    interrupts_enabled = func_0019A4F0();
    func_00193DF8(0x80000012u, (void *)func_00183158, 0);
    if (interrupts_enabled)
        func_0019A540();
    D_001CDA64 = 0;
    D_001CDA88 = 1;
    return 1;
}

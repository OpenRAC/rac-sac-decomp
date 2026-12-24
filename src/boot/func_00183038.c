/* func_00183038 -- 160 bytes.
 *
 * A function of the boot executable at 0x00183038; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Ends the callback system of the disc library: hands the function number -1
 * to the callback thread if there is one, deletes the four command semaphores
 * and removes the handler of command 0x80000012 with interrupts disabled.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC2708.c.
 */

extern int D_001CDA54;
extern int D_001CDA60;
extern int D_001CDA68;
extern int D_001CDA6C;
extern int D_001CDA70;
extern int D_001CDAA0;
extern int func_00190D80(int);
extern int func_00190D70(int);
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_00193E70(unsigned int id);

void func_00183038(void)
{
    int interrupts_enabled;

    if (D_001CDA54 != 0) {
        /* A group of its own, as a statement macro leaves it: the store stays in front of the next load. */
        do {
            D_001CDAA0 = -1;
        } while (0);
        func_00190D80(D_001CDA60);
    }
    func_00190D70(D_001CDA68);
    func_00190D70(D_001CDA6C);
    func_00190D70(D_001CDA70);
    func_00190D70(D_001CDA60);
    interrupts_enabled = func_0019A4F0();
    func_00193E70(0x80000012);
    if (interrupts_enabled)
        func_0019A540();
}

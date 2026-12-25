/* func_00177DE0 -- 80 bytes.
 *
 * A function of the boot executable at 0x00177DE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Resumes the first vector unit when it has stopped before the end of its
 * microprogram (states 1 to 3): restarts it at its current program address.
 * Returns 1 when it was restarted, else 0.
 */

extern int func_00177EB0(void);
extern int func_00177F00(void);
extern void func_00177EF0(int address);

int func_00177DE0(void)
{
    int resumed = 0;
    int state = func_00177EB0();

    if (state < 4) {
        if (state > 0) {
            resumed = 1;
            func_00177EF0(func_00177F00());
        }
    }
    return resumed;
}

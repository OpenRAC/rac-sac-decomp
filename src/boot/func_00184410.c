/* func_00184410 -- 152 bytes.
 *
 * A function of the boot executable at 0x00184410; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends command 4 to the server of D_001CF5C0 and returns the first word of
 * the reply, read through the uncached address. Returns -1 when the pre-check
 * or the call fails. Releases the semaphore D_001CDA6C after the call.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceCdGetError.c.
 */

extern int func_00183848(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern int func_00190D80(int);
extern int D_001CDA6C;
extern int D_001CF5C0[];
extern int D_001CEC40[];

int func_00184410(void)
{
    int result;

    if (func_00183848(3) == 0)
        return -1;
    if (func_00194BF8(D_001CF5C0, 4, 0, 0, 0, D_001CEC40, 4, 0, 0) < 0) {
        func_00190D80(D_001CDA6C);
        return -1;
    }
    result = *(int *)((unsigned int)D_001CEC40 | 0x20000000);
    func_00190D80(D_001CDA6C);
    return result;
}

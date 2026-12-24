/* func_001845A0 -- 188 bytes.
 *
 * A function of the boot executable at 0x001845A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the real-time clock: sends command 1 to the server of D_001CF5C0,
 * copies the eight clock bytes that follow the first word of the reply and
 * returns that word. The reply is read through the uncached address. Returns 0
 * when the pre-check or the call fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceCdReadClock.c.
 */

typedef struct {
    unsigned char bytes[8];
} ClockRecord;

extern int func_00183848(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern int func_00190D80(int);
extern int D_001CDA6C;
extern int D_001CF5C0[];
extern int D_001CEC40[];

int func_001845A0(ClockRecord *clock) {
    unsigned int result;

    if (func_00183848(0xF) == 0) {
        return 0;
    }
    if (func_00194BF8(D_001CF5C0, 1, 0, 0, 0, D_001CEC40, 0x10, 0, 0) < 0) {
        func_00190D80(D_001CDA6C);
        return 0;
    }
    *clock = *(ClockRecord *)((unsigned int)(D_001CEC40 + 1) | 0x20000000);
    result = *(unsigned int *)((unsigned int)D_001CEC40 | 0x20000000);
    func_00190D80(D_001CDA6C);
    return result;
}

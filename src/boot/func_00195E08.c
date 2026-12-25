/* func_00195E08 -- 320 bytes.
 *
 * A function of the boot executable at 0x00195E08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends command 254 with a size and a count to the file server and returns its
 * answer, read through the uncached address. The size must be a multiple of 16384
 * from 16384 to 1032192 and the count from 1 to 32. Returns -0x10004 when the
 * server has the wrong signature, -16 while a file is open, -22 for a wrong
 * argument or -11 when the call fails.
 */

struct FsRequest {
    unsigned int size;
    unsigned int count;
};

extern int D_001D01A4;
extern struct FsRequest D_00291840;
extern unsigned char D_00292480[];
extern unsigned char D_00292F40[];

extern int func_00195A10(int operation);
extern void func_00195A40(void);
extern int func_00195B38(void);
extern int func_00195D40(void);
extern int func_00195398(void);
extern int func_001954A0(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument, int no_retry);

int func_00195E08(unsigned int size, unsigned int count)
{
    int result;

    func_00195A10(0xFE);
    if (D_001D01A4 == 0)
        func_00195B38();
    if (func_00195D40() != 0) {
        func_00195A40();
        return -0x10004;
    }
    if (func_00195398() != 0) {
        func_00195A40();
        return -16;
    }
    if ((size & 0x3FFF) != 0 || size == 0 || size > 0xFFFFF || count == 0 || count > 32) {
        func_00195A40();
        return -22;
    }
    D_00291840.size = size;
    D_00291840.count = count;
    if (func_001954A0(D_00292F40, 0xFE, 0, &D_00291840, 8, D_00292480, 4, 0, 0, 0) < 0) {
        func_00195A40();
        return -11;
    }
    result = *(int *)((unsigned int)D_00292480 | 0x20000000);
    func_00195A40();
    return result;
}

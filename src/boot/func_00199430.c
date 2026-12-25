/* func_00199430 -- 124 bytes.
 *
 * A function of the boot executable at 0x00199430; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends command 9 with one word, probably an address, to the heap service of
 * the I/O processor. Returns the answer, 0 when the service is not connected or
 * 0xFFFFFFFF when the call fails.
 */

extern int D_001D01BC;
extern unsigned char D_00293040[];
extern void *D_002930C0;
extern unsigned int D_00293080;
extern int func_00194BF8(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);

unsigned int func_00199430(void *address)
{
    if (D_001D01BC < 0)
        return 0;
    D_002930C0 = address;
    if (func_00194BF8(D_00293040, 9, 0, &D_002930C0, 4, &D_00293080, 4, 0, 0) < 0)
        return 0xFFFFFFFF;
    return D_00293080;
}

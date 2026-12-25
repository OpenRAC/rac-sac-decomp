/* func_001992D0 -- 112 bytes.
 *
 * A function of the boot executable at 0x001992D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends command 6, which takes no argument, to the heap service of the I/O
 * processor. Returns the answer, 0 when the service is not connected or
 * 0xFFFFFFFF when the call fails.
 */

extern int D_001D01BC;
extern unsigned char D_00293040[];
extern unsigned int D_00293080;
extern int func_00194BF8(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);

unsigned int func_001992D0(void)
{
    if (D_001D01BC < 0)
        return 0;
    if (func_00194BF8(D_00293040, 6, 0, 0, 0, &D_00293080, 4, 0, 0) < 0)
        return 0xFFFFFFFF;
    return D_00293080;
}

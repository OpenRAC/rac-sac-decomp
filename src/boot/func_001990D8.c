/* func_001990D8 -- 120 bytes.
 *
 * A function of the boot executable at 0x001990D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends command 2 with one word, probably the address of a block to free, to
 * the heap service of the I/O processor. Returns the answer of the service, 0
 * when the service is not connected or -1 when the call fails.
 */

extern int D_001D01BC;
extern unsigned char D_00293040[];
extern unsigned int D_002930C0;
extern int D_00293080;
extern int func_00194BF8(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);

int func_001990D8(unsigned int address)
{
    if (D_001D01BC < 0)
        return 0;
    D_002930C0 = address;
    if (func_00194BF8(D_00293040, 2, 0, &D_002930C0, 4, &D_00293080, 4, 0, 0) < 0)
        return -1;
    return D_00293080;
}

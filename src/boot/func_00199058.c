/* func_00199058 -- 128 bytes.
 *
 * A function of the boot executable at 0x00199058; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks the heap service of the I/O processor for memory by placement type,
 * size and address. Returns the address of the block, or 0 when the service is
 * not connected or the call fails. The meaning of the command and of its three
 * values is inferred from their use here.
 */

typedef struct {
    unsigned int size;
    int type;
    void *address;
} HeapRequest;

extern int D_001D01BC;
extern unsigned char D_00293040[];
extern HeapRequest D_002930C0;
extern void *D_00293080;
extern int func_00194BF8(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);

void *func_00199058(int type, unsigned int size, void *address)
{
    if (D_001D01BC < 0)
        return 0;
    D_002930C0.size = size;
    D_002930C0.type = type;
    D_002930C0.address = address;
    if (func_00194BF8(D_00293040, 4, 0, &D_002930C0, sizeof(D_002930C0),
                      &D_00293080, 4, 0, 0) < 0)
        return 0;
    return D_00293080;
}

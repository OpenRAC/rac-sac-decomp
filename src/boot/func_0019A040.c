/* func_0019A040 -- 236 bytes.
 *
 * A function of the boot executable at 0x0019A040; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads a byte, halfword or word (type 0, 1 or 2) from the memory of the I/O
 * processor through the module service. Returns 0, or a negative error when
 * the service cannot be reached, the type is unknown or the call fails.
 * The type is tested for 2 again after the call, although only 2 is left; the
 * retail code does the same.
 */

typedef union {
    unsigned char byte;
    unsigned short half;
    unsigned int word;
} MemoryValue;

typedef union {
    struct {
        void *address;
        int type;
    } request;
    MemoryValue value;
    unsigned char bytes[0x20];
} MemoryPacket;

extern MemoryPacket D_00293200;
extern unsigned char D_00293400[];
extern int func_001994B0(void);
extern int func_00194BF8(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);

int func_0019A040(void *address, void *output, int type)
{
    if (func_001994B0() < 0)
        return -0x10000;
    if ((unsigned int)type >= 3)
        return -0x10002;
    D_00293200.request.address = address;
    D_00293200.request.type = type;
    if (func_00194BF8(D_00293400, 3, 0, &D_00293200, sizeof(D_00293200),
                      &D_00293200, sizeof(D_00293200), 0, 0) < 0)
        return -0x10001;
    if (type == 0)
        *(unsigned char *)output = D_00293200.value.byte;
    else if (type == 1)
        *(unsigned short *)output = D_00293200.value.half;
    else if (type == 2)
        *(unsigned int *)output = D_00293200.value.word;
    else
        return -0x10002;
    return 0;
}

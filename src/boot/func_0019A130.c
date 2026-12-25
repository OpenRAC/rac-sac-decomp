/* func_0019A130 -- 220 bytes.
 *
 * A function of the boot executable at 0x0019A130; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes a byte, halfword or word (type 0, 1 or 2) to the memory of the I/O
 * processor through the module service. Returns 0, or a negative error when
 * the service cannot be reached, the type is unknown or the call fails.
 */

typedef struct {
    void *address;
    int type;
    union {
        unsigned char byte;
        unsigned short half;
        unsigned int word;
    } value;                        /* 0x08 */
    int reserved[5];
} MemoryWriteRequest;

extern MemoryWriteRequest D_00293200;
extern unsigned char D_00293400[];
extern int func_001994B0(void);
extern int func_00194BF8(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);

int func_0019A130(void *address, const void *input, int type)
{
    if (func_001994B0() < 0)
        return -0x10000;
    D_00293200.address = address;
    D_00293200.type = type;
    if (type == 0)
        D_00293200.value.byte = *(const unsigned char *)input;
    else if (type == 1)
        D_00293200.value.half = *(const unsigned short *)input;
    else if (type == 2)
        D_00293200.value.word = *(const unsigned int *)input;
    else
        return -0x10002;
    if (func_00194BF8(D_00293400, 2, 0, &D_00293200, sizeof(D_00293200),
                      &D_00293200, 0x10, 0, 0) < 0)
        return -0x10001;
    return 0;
}

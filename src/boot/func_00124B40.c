/* func_00124B40 -- 280 bytes.
 *
 * Asks the I/O processor to open a file. Waits until the link is ready,
 * copies the file name into a shared buffer, writes it back from the cache
 * and sends command 1 with the name as extra data. Returns the result of the
 * send.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/func_01EAE080.c (GPL-3.0).
 */

/* The reply handler sets the ready word D_00288BAC at
 * interrupt time and raises D_001B7908 while it runs, so both are volatile.
 */
struct OpenPacket {
    unsigned int header[3];
    int command;
    void *buffer;
};

extern volatile int D_001B7908;             /* nonzero while the reply handler runs */
extern unsigned int D_00288BA0;
extern volatile int D_00288BAC;
extern struct OpenPacket D_00288E00;
extern char D_00288E80[];
extern void *D_00288F80;
extern void func_00191658(unsigned int first, unsigned int last);
extern int func_00193FF8(int command, void *packet, int packetSize, int source, int destination, int size);
extern int func_00194038(int command, void *packet, int packetSize, int source, int destination, int size);

static __inline__ int CopyString(char *to, const char *from)
{
    char *out = to;

    while ((*out = *from) != 0) {
        from++;
        out++;
    }
    return out - to;
}

int func_00124B40(const char *name)
{
    int size;

    while (D_00288BAC == 0)
        ;
    D_00288E00.command = 1;
    D_00288E00.buffer = D_00288F80;
    size = (CopyString(D_00288E80, name) + 16) & ~15;
    func_00191658((unsigned int)D_00288E80, (unsigned int)(D_00288E80 + size - 1));
    return (D_001B7908 ? func_00194038 : func_00193FF8)(D_00288BA0, &D_00288E00, sizeof(D_00288E00),
                                                        (int)D_00288E80, (int)D_00288F80, size);
}

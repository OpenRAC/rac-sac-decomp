/* func_00184170 -- 480 bytes.
 *
 * A function of the boot executable at 0x00184170; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts reading sectors from the disc into a main memory buffer. Refuses
 * while the drive is not ready or the command interface is busy, fills the
 * request with the sector, the count, the buffer and the read mode, writes the
 * caches back and sends the request without waiting. Returns 1 when the read
 * has started and 0 otherwise.
 *
 * The callback number, the busy word, the read mode and the semaphore number
 * are volatile because the completion interrupt or library calls of other
 * threads change them.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceCdRead.c.
 */

extern volatile int D_001CDA78;
extern int D_001CDA50;
extern volatile int D_001CDAA0;
extern volatile int D_001CDA74;
extern volatile int D_001CDA68;
extern int D_001CEC00;
extern char D_001CDB40[];
extern char D_001CEB40[];
extern char D_001CEC10[];
extern const char D_00204748[];
extern const char D_00204760[];
extern int func_001836A0(void);
extern int func_00183548(int);
extern void func_001941C0(void *start, int size);
extern void func_00193810(const char *format, ...);
extern void func_00182E98(void *);
extern int func_00194BF8(void *client, int function, int mode, void *send,
                         int send_size, void *receive, int receive_size,
                         void (*end_function)(void *), void *end_parameter);
extern int func_00190D80(int);

int func_00184170(int lba, int sectors, void *buf, unsigned char *mode)
{
    char *req = D_001CDB40;
    int byte_count;

    if ((D_001CDA78 & 1) == 0) {
        if (func_001836A0() == 6)
            return 0;
    }
    if (func_00183548(4) == 0)
        return 0;

    *(int *)(req + 0x0) = lba;
    *(int *)(req + 0x4) = sectors;
    *(void **)(req + 0x8) = buf;
    req[0xC] = mode[0];
    req[0xD] = mode[1];
    req[0xE] = mode[2];
    *(void **)(req + 0x10) = D_001CEB40;
    *(void **)(req + 0x14) = &D_001CEC00;

    switch (mode[2]) {
    case 1:
        byte_count = sectors * 0x918;
        break;
    case 2:
        byte_count = sectors * 0x924;
        break;
    case 0:
    default:
        byte_count = sectors * 0x800;
        break;
    }

    D_001CEC00 = 0;
    if ((D_001CDA78 & 2) == 0)
        func_001941C0(buf, byte_count);
    func_001941C0(D_001CEB40, 0x90);
    func_001941C0(req, 0x18);
    func_001941C0(&D_001CEC00, 4);
    if (D_001CDA50 > 0)
        func_00193810(D_00204748);

    D_001CDAA0 = 1;
    D_001CDA74 = 1;
    if (func_00194BF8(D_001CEC10, 1, 1, req, 0x18, 0, 0,
                      func_00182E98, D_001CEB40) < 0) {
        D_001CDAA0 = 0;
        D_001CDA74 = 0;
        func_00190D80(D_001CDA68);
        return 0;
    }
    if (D_001CDA50 > 0)
        func_00193810(D_00204760);
    return 1;
}

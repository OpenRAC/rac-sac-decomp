/* func_00125670 -- 968 bytes.
 *
 * A function of the boot executable at 0x00125670; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the link to the I/O processor on the first call and only counts
 * later calls. Allocates up to 16 read buffers of 4096 bytes and, for flags
 * 1 and 2, two stream buffers of 2048 bytes, sends the I/O module to the
 * given I/O memory, empties the request queues, installs the command handler
 * and loads the module with the command number as its argument. Returns 1,
 * or 0 after undoing the count when the memory address is missing or not
 * aligned to 64 bytes, or when a step fails. The request states, the links
 * and the queue words are volatile because the command handler changes them
 * at interrupt time. The first buffer address is stored once before the
 * loop, which stores it again.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/RAD_IOPStartUp.c.
 */

typedef struct FileOpen {
    int fields00[6];
    struct FileOpen *volatile prev;     /* 0x18 */
    struct FileOpen *volatile next;     /* 0x1C */
} FileOpen;

typedef struct FileRead {
    volatile int state;
    volatile int result;
    int fields08[6];
    struct FileRead *volatile prev;     /* 0x20 */
    struct FileRead *volatile next;     /* 0x24 */
} FileRead;

typedef struct FileSignal {
    int fields00[4];
    struct FileSignal *volatile prev;   /* 0x10 */
    struct FileSignal *volatile next;   /* 0x14 */
} FileSignal;

typedef struct SoundCallback {
    int fields00[6];
    struct SoundCallback *volatile prev;    /* 0x18 */
    struct SoundCallback *volatile next;    /* 0x1C */
} SoundCallback;

typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} SifDmaData;

extern int D_001B7900;
extern unsigned char *D_001B7960[2];
extern unsigned int D_00288D04;
extern unsigned char *D_00288D08[16];
extern unsigned int D_00288F80;
extern unsigned int D_00288F88[2];
extern unsigned char D_001FC340[];
extern volatile int D_00288BA8;
extern volatile int D_00288BA4;
extern volatile int D_00288BAC;
extern FileOpen *volatile D_00288CC8;
extern FileRead *volatile D_00288CCC;
extern FileOpen D_00288BB8;
extern FileOpen D_00288BD8;
extern FileRead D_00288BF8;
extern FileRead D_00288C20;
extern FileSignal D_00288CD0;
extern FileSignal D_00288CE8;
extern SoundCallback D_00288C48[2];
extern SoundCallback D_00288C88[2];
extern int D_00288B90;
extern int D_00288B94;
extern int D_00288B98;
extern int D_00288B9C;
extern int D_00288BA0;
extern unsigned char D_00288AD0[];

extern void *func_00121EB0(unsigned int);
extern void func_00121F68(void *);
extern void func_00191658(void *, void *);
extern int sceSifSetDma(void *, int);
extern int func_00191100(int);
extern void func_00193B10(void);
extern int sceSifSetCmdBuffer(int, int);
extern void func_00193DF8(int, void *, void *);
extern int func_00199C48(int, int, int);
extern int func_0019A4F0(void);
extern int func_0019A540(void);
struct ReplyPacket;
extern void func_00125308(struct ReplyPacket *, void *);

static __inline__ char *IntToString(char *buffer, int value, int *length)
{
    char *out;
    int negative;

    buffer[15] = 0;
    negative = value < 0;
    if (negative)
        value = -value;
    out = buffer + 15;
    do {
        *--out = value % 10 + '0';
        value /= 10;
    } while (value != 0);
    if (negative)
        *--out = '-';
    if (length != 0)
        *length = buffer + 15 - out;
    return out;
}

int func_00125670(unsigned int buffers, int command, unsigned int iop_memory, unsigned int flags)
{
    char number[32];
    SifDmaData dma;
    int length;
    unsigned char *memory;
    unsigned int next;
    unsigned int extra;
    int id;
    unsigned int i;
    int old;
    char *arguments;

    if (++D_001B7900 == 1) {
        if (iop_memory == 0 || (iop_memory & 63) != 0)
            goto release;
        if (buffers > 16)
            buffers = 16;
        extra = 0;
        if (flags & 1)
            extra++;
        if (flags & 2)
            extra++;
        D_00288D04 = buffers;
        memory = func_00121EB0(buffers * 4096 + extra * 2048);
        if (memory == 0)
            goto fail;
        func_00191658(memory, memory + buffers * 4096 - 1);
        D_00288D08[0] = memory;
        for (i = 0; i < buffers; i++) {
            D_00288D08[i] = memory;
            memory += 4096;
        }
        D_00288F80 = iop_memory;
        next = iop_memory + 4096;
        if (flags & 1) {
            D_001B7960[0] = memory;
            D_00288F88[0] = next;
            next += 2048;
            memory += 2048;
        } else {
            D_001B7960[0] = 0;
            D_00288F88[0] = 0;
        }
        if (flags & 2) {
            D_001B7960[1] = memory;
            D_00288F88[1] = next;
        } else {
            D_001B7960[1] = 0;
            D_00288F88[1] = 0;
        }
        dma.data = (unsigned int)D_001FC340;
        dma.addr = D_00288F80;
        dma.size = 7176;
        dma.mode = 0;
        id = sceSifSetDma(&dma, 1);
        if (id == 0)
            goto release;
        D_00288BA8 = 0;
        D_00288BA4 = 0;
        D_00288CC8 = 0;
        D_00288CCC = 0;
        D_00288BB8.next = &D_00288BD8;
        D_00288BD8.prev = &D_00288BB8;
        D_00288BF8.next = &D_00288C20;
        D_00288C20.prev = &D_00288BF8;
        D_00288CD0.next = &D_00288CE8;
        D_00288CE8.prev = &D_00288CD0;
        D_00288C48[0].next = &D_00288C88[0];
        D_00288C88[0].prev = &D_00288C48[0];
        D_00288C48[1].next = &D_00288C88[1];
        D_00288C88[1].prev = &D_00288C48[1];
        D_00288B98 = -1;
        if (command == -1) {
            D_00288B9C = 1;
            func_00193B10();
            old = func_0019A4F0();
            sceSifSetCmdBuffer((int)D_00288AD0, 16);
            D_00288BA0 = 11;
        } else {
            D_00288B9C = 0;
            D_00288BA0 = command;
            old = func_0019A4F0();
        }
        func_00193DF8(D_00288BA0, func_00125308, &D_00288B94);
        if (old)
            func_0019A540();
        while (func_00191100(id) >= 0)
            ;
        arguments = IntToString(number, command, &length);
        arguments[length + 1] = (flags & 16) ? '0' : '1';
        arguments[length + 2] = 0;
        D_00288BAC = 0;
        D_00288B90 = func_00199C48(D_00288F80, length + 3, (int)arguments);
        if (D_00288B90 >= 0)
            return 1;
release:
        func_00121F68(D_00288D08[0]);
fail:
        D_001B7900--;
        return 0;
    }
    return 1;
}

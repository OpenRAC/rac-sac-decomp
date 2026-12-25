/* func_00124C58 -- 1276 bytes.
 *
 * A function of the boot executable at 0x00124C58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the next waiting request for the I/O processor when none is active.
 * Open requests go first. A read request is first served from the cache
 * pages that already hold its data; a finished one calls its completion
 * function and the search starts again. The missing page is then requested,
 * straight into the destination when the read covers a whole aligned page,
 * otherwise into the least recently used cache page. The ready word is
 * tested once more before the loop that waits for it, as in the retail code.
 * The request states, the links and the queue words are volatile because the
 * reply handler changes them at interrupt time.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EAE198.c.
 */

typedef struct OpenRequest {
    volatile int state;
    int result;
    int size;
    const char *name;
    int field10;
    void (*complete)(struct OpenRequest *request);
    struct OpenRequest *volatile previous;
    struct OpenRequest *volatile next;
} OpenRequest;

typedef struct ReadRequest {
    volatile int state;
    volatile int result;
    int offset;
    unsigned int size;
    unsigned char *destination;
    void *reader;
    int file;
    void (*complete)(struct ReadRequest *request);
    struct ReadRequest *volatile previous;
    struct ReadRequest *volatile next;
} ReadRequest;

struct ReadPacket {
    unsigned int header[3];
    int command;
    int file;
    void *destination;
    int buffer;
    int page;
};

extern int D_001B7904;
extern volatile int D_001B7908;             /* nonzero while the reply handler runs */
extern int D_001B7910[16];                  /* file of each cache page */
extern unsigned int D_001B7950;             /* counts the uses of the cache */
extern int D_001B7968;
extern int D_00288BA0;
extern volatile int D_00288BA4;             /* a request is active */
extern volatile int D_00288BAC;
extern OpenRequest D_00288BB8;
extern OpenRequest D_00288BD8;
extern ReadRequest D_00288BF8;
extern ReadRequest D_00288C20;
extern OpenRequest *volatile D_00288CC8;
extern ReadRequest *volatile D_00288CCC;
extern int D_00288D00;                      /* cache page of the active read, or -1 */
extern unsigned int D_00288D04;             /* number of cache pages */
extern unsigned char *D_00288D08[16];
extern int D_00288D48[16];                  /* page number held by each cache page */
extern unsigned int D_00288D88[16];         /* last use of each cache page */
extern struct ReadPacket D_00288E00;
extern int D_00288F80;
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern int func_00193FF8(int, void *, int, int, int, int);
extern int func_00194038(int, void *, int, int, int, int);
extern void func_001270B0(void *target, const void *source, unsigned int bytes);
extern long func_00124B40(const char *name);

static __inline__ long SendRead(int file, void *destination, int page)
{
    if (D_00288BAC == 0) {
        while (D_00288BAC == 0)
            ;
    }
    D_00288E00.command = 0;
    D_00288E00.file = file;
    D_00288E00.destination = destination;
    D_00288E00.buffer = D_00288F80;
    D_00288E00.page = page;
    return (D_001B7908 ? func_00194038 : func_00193FF8)(D_00288BA0, &D_00288E00, sizeof(D_00288E00), 0, 0, 0);
}

void func_00124C58(void)
{
    ReadRequest *done;
    unsigned char *destination;
    unsigned char *target;
    unsigned int left;
    unsigned int sector;
    unsigned int offset;
    unsigned int oldest;
    unsigned int count;
    unsigned int i;
    int page;
    int enabled;

restart:
    if (D_001B7904)
        return;
    enabled = func_0019A4F0();
    if (D_00288BA4)
        goto leave;
    if (D_00288BB8.next != &D_00288BD8) {
        D_00288BA4 = 1;
        D_00288CC8 = D_00288BB8.next;
        D_00288CC8->state = 2;
        D_00288BB8.next = D_00288BB8.next->next;
        D_00288BB8.next->previous = &D_00288BB8;
        if (enabled)
            func_0019A540();
        if (!func_00124B40(D_00288CC8->name))
            goto restart;
        return;
    }
    if (D_00288CCC) {
        if (D_00288CCC->state == 3) {
            done = D_00288CCC;
            D_00288CCC = 0;
            if (enabled)
                func_0019A540();
            if (done->complete && !D_001B7904)
                done->complete(done);
            goto restart;
        }
    } else {
        if (D_00288BF8.next == &D_00288C20)
            goto leave;
        D_00288CCC = D_00288BF8.next;
        D_00288CCC->state = 2;
        D_00288BF8.next = D_00288BF8.next->next;
        D_00288BF8.next->previous = &D_00288BF8;
    }

    destination = D_00288CCC->destination + D_00288CCC->result;
    left = D_00288CCC->size - D_00288CCC->result;
    sector = D_00288CCC->file < (int)0x81000000 ? D_00288CCC->file - (int)0x80000000 : 0;
    offset = D_00288CCC->offset + D_00288CCC->result;
    page = (((unsigned long)sector << 11) + offset) >> 12;
    offset = ((sector << 11) + offset) & 0xFFF;

    oldest = 0;
    for (i = 0; i < D_00288D04; i++) {
        if (D_001B7910[i] == D_00288CCC->file) {
            if (D_00288D48[i] == page) {
                count = 4096 - offset;
                if (count >= left) {
                    func_001270B0(destination, D_00288D08[i] + offset, left);
                    D_00288CCC->result += left;
                    done = D_00288CCC;
                    D_00288CCC = 0;
                    if (enabled)
                        func_0019A540();
                    if (done->state != 3)
                        done->state = 5;
                    if (done->complete && !D_001B7904) {
                        D_001B7968++;
                        done->complete(done);
                        D_001B7968--;
                    }
                    goto restart;
                }
                func_001270B0(destination, D_00288D08[i] + offset, count);
                destination += count;
                left -= count;
                page++;
                D_00288CCC->result += count;
                offset = 0;
            }
            oldest = i;
            break;
        }
        if (D_00288D88[i] < D_00288D88[oldest])
            oldest = i;
    }

    D_00288BA4 = 1;
    if (left < 4096 || ((unsigned int)destination & 63) || offset) {
        D_001B7950++;
        D_00288D88[oldest] = D_001B7950;
        D_00288D48[oldest] = page;
        D_001B7910[oldest] = D_00288CCC->file;
        D_00288D00 = oldest;
        target = D_00288D08[oldest];
    } else {
        D_00288D00 = -1;
        target = destination;
    }
    if (enabled)
        func_0019A540();
    if (!SendRead(D_00288CCC->file, target, page))
        goto restart;
    return;

leave:
    if (enabled)
        func_0019A540();
}

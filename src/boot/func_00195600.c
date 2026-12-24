/* func_00195600 -- 948 bytes.
 *
 * A function of the boot executable at 0x00195600; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Command handler for the end of a file operation. Copies the result from the
 * uncached reply buffer to the caller unless the request number is negative,
 * then does the work of some commands: the unaligned ends of a read, a
 * directory entry, a file status or up to 1024 bytes of control data. A
 * negative request number clears its entry in D_001D0120, any other one is a
 * semaphore that is signalled. D_001D0120 is volatile, as in func_00196440,
 * because this interrupt handler clears the entries that the callers fill.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED4F40.c.
 */

typedef struct {
    unsigned int header[3];
    int buffer;                     /* 0x0C */
} FsReplyPacket;

typedef struct {
    int head_size;
    int tail_size;                  /* 0x04 */
    unsigned char *head;            /* 0x08 */
    unsigned char *tail;            /* 0x0C */
    unsigned char head_bytes[0x40]; /* 0x10 */
    unsigned char tail_bytes[0x40]; /* 0x50 */
} FsReadEnds;

extern int D_001D01A8;
extern int D_001D01A0;
extern unsigned char D_002924C0[2][0x440];
extern volatile int D_001D0120[32];
extern void *memcpy(void *destination, const void *source, unsigned int size);
extern int func_00190D90(int semaphore);

void func_00195600(void *packet, void *argument)
{
    int request;
    int command;
    void *result;
    int result_size;
    void *destination;
    unsigned int size;
    unsigned char *reply;
    unsigned char *cached;
    unsigned char *uncached;
    FsReadEnds *ends;
    int i;

    D_001D01A0 = D_001D01A8 != 0 ? ((FsReplyPacket *)packet)->buffer : 0;
    reply = (unsigned char *)((unsigned int)D_002924C0[D_001D01A0] | 0x20000000);
    memcpy(&request, reply, 4);
    memcpy(&command, reply + 4, 4);
    memcpy(&result, reply + 8, 4);
    memcpy(&result_size, reply + 12, 4);
    if (request >= 0)
        memcpy(result, reply + 0x10, result_size);
    switch (command) {
    case 2:
        /* The ends of a read that do not fill a cache line. */
        ends = (FsReadEnds *)(reply + 0x14);
        if (ends->head_size > 0) {
            cached = ends->head;
            uncached = (unsigned char *)((unsigned int)cached | 0x20000000);
            for (i = 0; i < ends->head_size; i++)
                cached[i] = uncached[i] = ends->head_bytes[i];
        }
        if (ends->tail_size > 0) {
            cached = ends->tail;
            uncached = (unsigned char *)((unsigned int)cached | 0x20000000);
            for (i = 0; i < ends->tail_size; i++)
                cached[i] = uncached[i] = ends->tail_bytes[i];
        }
        break;
    case 11:
        if (*(int *)result > 0) {
            memcpy(&destination, reply + 0x14, 4);
            memcpy(destination, reply + 0x18, 0x144);
        }
        break;
    case 12:
        memcpy(&destination, reply + 0x14, 4);
        memcpy(destination, reply + 0x18, 0x40);
        break;
    case 23:
    case 25:
    case 26:
        memcpy(&destination, reply + 0x14, 4);
        memcpy(&size, reply + 0x18, 4);
        if (size > 0x400)
            size = 0x400;
        memcpy(destination, reply + 0x1C, size);
        break;
    }
    if (request < 0) {
        request = -request;
        for (i = 0; i < 32; i++) {
            if (D_001D0120[i] == request) {
                D_001D0120[i] = -1;
                break;
            }
        }
    } else {
        func_00190D90(request);
    }
}

/* func_00125308 -- 868 bytes.
 *
 * A function of the boot executable at 0x00125308; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Handles a reply from the I/O processor at interrupt time. Command 0 finishes
 * or fails the active read, command 1 finishes the active open request,
 * command 2 confirms a closed file, command 3 marks the link as ready, command
 * 4 runs the timers that are due and command 5 fills a sound buffer. After a
 * file reply it starts the next queued request.
 *
 * The words and fields that the main program waits for or changes are
 * volatile. The second argument is not used.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EAE848.c.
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

typedef struct Timer {
    volatile int state;
    void (*callback)(struct Timer *timer);
    unsigned int period;
    volatile unsigned int last;
    struct Timer *volatile previous;
    struct Timer *volatile next;
} Timer;

struct ReplyPacket {
    unsigned int header[3];
    unsigned int command;
    int result;
    int status;
    unsigned int address;
    int size;
};

extern int D_001B7904;
extern volatile int D_001B7908;             /* nonzero while this handler runs */
extern volatile int D_00288BA4;             /* a request is active */
extern volatile int D_00288BA8;
extern volatile int D_00288BAC;
extern volatile int D_00288BB0;
extern OpenRequest *volatile D_00288CC8;
extern ReadRequest *volatile D_00288CCC;
extern Timer D_00288CD0;
extern Timer D_00288CE8;
extern int D_00288D00;                      /* cache page of the active read, or -1 */
extern unsigned int func_00126F68(void);
extern void func_00191658(void *begin, void *end);
extern void func_00124C58(void);
extern void func_00125158(unsigned int channel, unsigned int target);

void func_00125308(struct ReplyPacket *packet, void *data)
{
    ReadRequest *done;

    D_001B7908++;
    if (packet->command < 3) {
        switch (packet->command) {
        case 2:
            D_00288BB0 = 1;
            break;
        case 0:
            D_00288BA8 = packet->status;
            func_00191658((void *)packet->address, (void *)(packet->address + 4095));
            D_00288BA4 = 0;
            if (packet->result) {
                if (D_00288D00 == -1 && D_00288CCC) {
                    D_00288CCC->result += packet->result;
                    if (D_00288CCC->result == D_00288CCC->size) {
                        done = D_00288CCC;
                        D_00288CCC = 0;
                        if (done) {
                            if (done->state != 3)
                                done->state = 5;
                            if (done->complete && !D_001B7904)
                                done->complete(done);
                        }
                    }
                }
            } else {
                done = D_00288CCC;
                D_00288CCC = 0;
                if (done) {
                    done->state = 4;
                    if (done->complete && !D_001B7904)
                        done->complete(done);
                }
            }
            func_00124C58();
            break;
        case 1:
            D_00288BA8 = packet->address;
            D_00288BA4 = 0;
            if (D_00288CC8) {
                if (D_00288CC8->state != 3)
                    D_00288CC8->state = packet->result ? 5 : 4;
                D_00288CC8->result = packet->status;
                D_00288CC8->size = packet->size;
                if (D_00288CC8->complete && !D_001B7904)
                    D_00288CC8->complete(D_00288CC8);
                D_00288CC8 = 0;
            }
            func_00124C58();
            break;
        }
    } else {
        switch (packet->command) {
        case 3:
            D_00288BAC = 1;
            break;
        case 4: {
            unsigned int now = func_00126F68();
            Timer *next = D_00288CD0.next;

            while (next != &D_00288CE8) {
                Timer *timer = next;

                next = next->next;
                while (timer->state == 2 && now - timer->last > timer->period) {
                    timer->last += timer->period;
                    if (timer->callback && !D_001B7904)
                        timer->callback(timer);
                }
            }
            break;
        }
        case 5:
            func_00125158(packet->result, packet->status);
            break;
        }
    }
    D_001B7908--;
}
